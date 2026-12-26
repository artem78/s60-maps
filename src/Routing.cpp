/*
 ============================================================================
 Name		: Routing.cpp
 Author	  : 
 Version	 : 
 Copyright   : 
 Description : CRouting implementation
 ============================================================================
 */

#include "Routing.h"
#include "S60MapsAppUi.h"
#include "ApiKeys.h"
#include <utf.h>
#include <escapeutils.h>

CRouting::CRouting(MRoutingObserver* aObserver) :
		iIsSrcSet(EFalse),
		iIsDstSet(EFalse),
		iObserver(aObserver)
	{
	}

CRouting::~CRouting()
	{
	delete iApi;
	delete iTrack;
	}

CRouting* CRouting::NewLC(MRoutingObserver* aObserver)
	{
	CRouting* self = new (ELeave) CRouting(aObserver);
	CleanupStack::PushL(self);
	self->ConstructL();
	return self;
	}

CRouting* CRouting::NewL(MRoutingObserver* aObserver)
	{
	CRouting* self = CRouting::NewLC(aObserver);
	CleanupStack::Pop(); // self;
	return self;
	}

void CRouting::ConstructL()
	{
	iTrack = CTrack::NewL();
	iApi = COrsRoutingApi::NewL(this);
	}

void CRouting::FindRoute/*L*/(TRouteProfile aProfile)
	{
	if (not iIsSrcSet or not iIsDstSet)
		return;
	
	iTrack->Reset();
	iApi->SendRequestL(iSrcCoord, iDstCoord, aProfile);
	}

void CRouting::Reset()
	{
	iIsSrcSet = EFalse;
	iIsDstSet = EFalse;
	iTrack->Reset();
	iDetails.iBounds.SetCoords(0, 0, 0, 0);
	iDetails.iDistanceInMeters = 0;
	iDetails.iDurationInSecs = 0;
	}

void CRouting::Source(TCoordinate& aSrc) const
	{
	aSrc.SetCoordinate(iSrcCoord.Latitude(), iSrcCoord.Longitude());
	}

void CRouting::SetSource(const TCoordinate& aSrc)
	{
	iSrcCoord.SetCoordinate(aSrc.Latitude(), aSrc.Longitude());
	iIsSrcSet = ETrue;
	}

void CRouting::Destination(TCoordinate& aDst) const
	{
	aDst.SetCoordinate(iDstCoord.Latitude(), iDstCoord.Longitude());
	}

void CRouting::SetDestination(const TCoordinate& aDst)
	{
	iDstCoord.SetCoordinate(aDst.Latitude(), aDst.Longitude());
	iIsDstSet = ETrue;
	}

void CRouting::OnRoutePointAddedL(const TCoordinate& aCoord)
	{
	iTrack->AddPointL(aCoord);
	}
void CRouting::OnFailedL()
	{
	iObserver->OnRouteFailedL();
	}

void CRouting::OnRouteDetailsRecieved(const TRouteDetails& aRtDetails)
	{
	iDetails = aRtDetails;
	iObserver->OnRouteFound(); // assume OnRouteDetailsRecieved called after all points recieved
	}

/*inline*/ TBool CRouting::IsRouteBuilt() const
	{
	return iTrack and iTrack->Count() > 0;
	}

void CRouting::Reverse()
	{
	if (not(HasSource() and HasDestination()))
		{
		return;
		}
	
	// swap
	TCoordinate coord1, coord2;
	Source(coord1);
	Destination(coord2);
	SetSource(coord2);
	SetDestination(coord1);
	}


// CTrack

CTrack* CTrack::NewL()
	{
	CTrack* self = new (ELeave) CTrack();
	CleanupStack::PushL(self);
	self->ConstructL();
	CleanupStack::Pop(); // self;
	return self;
	}

CTrack::CTrack()
	{
	}

void CTrack::ConstructL()
	{
	const TInt KGranularity = 50;
	
	iPoints = RArray<TCoordinate>(KGranularity);
	}

CTrack::~CTrack()
	{
	iPoints.Close();
	}

void CTrack::AddPointL(const TCoordinate& aCoord)
	{
	iPoints.AppendL(aCoord);
	}

const TCoordinate& CTrack::operator[](TInt anIndex) const
	{
	return iPoints[anIndex];
	}


// COrsRoutingApi

// API Documentation:
//		https://openrouteservice.org/dev/#/api-docs/v2/directions/{profile}/get

COrsRoutingApi* COrsRoutingApi::NewL(MRoutingApiObserver* aObserver)
	{
	COrsRoutingApi* self = new (ELeave) COrsRoutingApi(aObserver);
	CleanupStack::PushL(self);
	self->ConstructL();
	CleanupStack::Pop(); // self;
	return self;
	}

COrsRoutingApi::COrsRoutingApi(MRoutingApiObserver* aObserver)
		: iObserver(aObserver)
	{
	}

void COrsRoutingApi::ConstructL()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(CCoeEnv::Static()->AppUi());
	iHttpClient = CHTTPClient2::NewL(this, appUi->iSockServ, appUi->iConn);
	}

COrsRoutingApi::~COrsRoutingApi()
	{
	delete iHttpClient;
	}

void COrsRoutingApi::SendRequestL(const TCoordinate& aSrcCoord, const TCoordinate& aDstCoord, TRouteProfile aProfile)
	{
	// Sample request:
	//	https://api.heigit.org/openrouteservice/v2/directions/driving-car?api_key=PLACE_YOUR_KEY_HERE&start=-0.077934,51.489293&end=-0.070210,51.483414
	
	TBuf8<32> srcDes, dstDes;
	
	CoordToDes8(aSrcCoord, srcDes);
	HBufC8* encodedSrc = EscapeUtils::EscapeEncodeL(srcDes, EscapeUtils::EEscapeUrlEncoded);
	CleanupStack::PushL(encodedSrc);
	
	CoordToDes8(aDstCoord, dstDes);
	HBufC8* encodedDst = EscapeUtils::EscapeEncodeL(dstDes, EscapeUtils::EEscapeUrlEncoded);
	CleanupStack::PushL(encodedDst);
	
	HBufC8* encodedApiKey = EscapeUtils::EscapeEncodeL(KORSApiKey, EscapeUtils::EEscapeUrlEncoded);
	CleanupStack::PushL(encodedApiKey);
	
	// Profile
	_LIT8(KCarProfile, "driving-car");
	_LIT8(KBicycleProfile, "cycling-regular");
	//_LIT8(KBicycleProfile, "cycling-road"); // what the difference?
	_LIT8(KFootProfile, "foot-walking");
	//_LIT8(KFootProfile, "foot-hiking"); // what the difference?
	TPtrC8 profile;
	switch (aProfile)
		{
		case ECar:
			profile.Set(KCarProfile);
			break;
			
		case EBicycle:
			profile.Set(KBicycleProfile);
			break;
			
		case EFoot:
			profile.Set(KFootProfile);
			break;
			
		default:
			profile.Set(KNullDesC8);
		};
	
	_LIT8(KApiUrlFmt, "https://api.openrouteservice.org/v2/directions/%S?api_key=%S&start=%S&end=%S");
	RBuf8 apiUrl;
	apiUrl.CreateL(KApiUrlFmt().Length() + encodedApiKey->Length() + encodedSrc->Length()
			+ encodedDst->Length() + profile.Length());
	CleanupClosePushL(apiUrl);
	
	apiUrl.Format(KApiUrlFmt, &profile, &*encodedApiKey, &*encodedSrc, &*encodedDst);
	///
	/*TInt lmax = apiUrl.MaxLength();
	TInt l = apiUrl.Length();*/
	///
	
	iHttpClient->GetL(apiUrl);
	
	CleanupStack::PopAndDestroy(4, encodedSrc);
	}

void COrsRoutingApi::CoordToDes8(const TCoordinate& aCoord, TDes8& aDes, TInt aPrecision)
	{
	TRealFormat realFmt;
	realFmt.iType = KRealFormatFixed;
	realFmt.iPlaces = /*6*/ aPrecision;
	realFmt.iPoint = '.';
	realFmt.iTriLen = 0;
	
	aDes.Zero();
	aDes.Num(aCoord.Longitude(), realFmt);
	aDes.Append(',');
	aDes.AppendNum(aCoord.Latitude(), realFmt);
	}

void COrsRoutingApi::OnHTTPResponseDataChunkRecieved(const RHTTPTransaction aTransaction,
		const TDesC8 &aDataChunk, TInt anOverallDataSize, TBool anIsLastChunk)
	{
	if (iResponseBuff == NULL)
		{
		iResponseBuff = HBufC8::NewL(anOverallDataSize);
		}
	
	iResponseBuff->Des().Append(aDataChunk);
	
//	if (anIsLastChunk)
//		{
//		/*// Close wait dialog
//		iWaitDialog->ProcessFinishedL();
//		iWaitDialog = NULL;*/
//		
//		//ProcessApiResponseAndShowResultDlgL();
//		
//		delete iResponseBuff;
//		iResponseBuff = NULL;
//		}
	}

void COrsRoutingApi::OnHTTPResponse(const RHTTPTransaction aTransaction)
	{
	TRAP_IGNORE(ProcessApiReponseL());
	
	delete iResponseBuff;
	iResponseBuff = NULL;
	}

void COrsRoutingApi::OnHTTPError(TInt aError, const RHTTPTransaction aTransaction)
	{
	delete iResponseBuff;
	iResponseBuff = NULL;
	
	/*// Close wait dialog
	iWaitDialog->ProcessFinishedL();
	iWaitDialog = NULL;*/
	
	TRAP_IGNORE(iObserver->OnFailedL());
	}

void COrsRoutingApi::OnHTTPHeadersRecieved(const RHTTPTransaction aTransaction)
	{
	
	}

void COrsRoutingApi::ProcessApiReponseL()
	{
	CJsonParser* parser = new (ELeave) CJsonParser();
	CleanupStack::PushL(parser);
	
	HBufC* jsonData = CnvUtfConverter::ConvertToUnicodeFromUtf8L(*iResponseBuff);
	CleanupStack::PushL(jsonData);

	parser->StartDecodingL(*jsonData);
	
	_LIT(KCoordsPath, "[features][0][geometry][coordinates]");
	TInt itemsCount = parser->GetParameterCount(KCoordsPath);
	
	_LIT(KLonPathFmt, "[features][0][geometry][coordinates][%d][0]");
	_LIT(KLatPathFmt, "[features][0][geometry][coordinates][%d][1]");
	
	// read route points
	TReal64 lat, lon;
	TBuf<64> path;
	for (TInt i = 0; i < itemsCount; i++)
		{
		// read longitude
		path.Format(KLonPathFmt, i);
		parser->GetParameterValueL(path, lon);
		
		// read latitude
		path.Format(KLatPathFmt, i);
		parser->GetParameterValueL(path, lat);
		
		iObserver->OnRoutePointAddedL(TCoordinate(lat, lon));
		}
	// ...->Compress();
	
	// read bounds (bbox)
	enum TBoundsArrIdx {ELon1, ELat1, ELon2, ELat2};
	_LIT(KBBoxPathFmt, "[features][0][bbox][%d]");
	TReal64 bBoxLat1, bBoxLat2, bBoxLon1, bBoxLon2;
	
	path.Format(KBBoxPathFmt, ELon1);
	parser->GetParameterValueL(path, bBoxLon1);
	
	path.Format(KBBoxPathFmt, ELat1);
	parser->GetParameterValueL(path, bBoxLat1);
	
	path.Format(KBBoxPathFmt, ELon2);
	parser->GetParameterValueL(path, bBoxLon2);
	
	path.Format(KBBoxPathFmt, ELat2);
	parser->GetParameterValueL(path, bBoxLat2);
	
	TRouteDetails rtDetails;
	rtDetails.iBounds.SetCoords(bBoxLat1, bBoxLon1, bBoxLat2, bBoxLon2);
	
	// read total distance
	_LIT(KDistPath, "[features][0][properties][summary][distance]");
	parser->GetParameterValueL(KDistPath, rtDetails.iDistanceInMeters);
	
	// read duration
	_LIT(KDurPath, "[features][0][properties][summary][duration]");
	parser->GetParameterValueL(KDurPath, rtDetails.iDurationInSecs);
	
	iObserver->OnRouteDetailsRecieved(rtDetails);
	
	CleanupStack::PopAndDestroy(2, parser);
	}


