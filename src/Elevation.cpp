/*
 ============================================================================
 Name		: Elevation.cpp
 Author	  : artem78
 Version	 : 
 Copyright   : 
 Description : CElevation implementation
 ============================================================================
 */

#include "Elevation.h"
#include "S60MapsAppUi.h"
#include <utf.h>
#include "ApiKeys.h"
#include "Utils.h"

CElevation::CElevation(MElevationObserver* aObserver)
		: iObserver(aObserver)
	{
	// No implementation required
	}

CElevation::~CElevation()
	{
	delete iHttpClient;
	}

CElevation* CElevation::NewLC(MElevationObserver* aObserver)
	{
	CElevation* self = new (ELeave) CElevation(aObserver);
	CleanupStack::PushL(self);
	self->ConstructL();
	return self;
	}

CElevation* CElevation::NewL(MElevationObserver* aObserver)
	{
	CElevation* self = CElevation::NewLC(aObserver);
	CleanupStack::Pop(); // self;
	return self;
	}

void CElevation::ConstructL()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(CCoeEnv::Static()->AppUi());
	iHttpClient = CHTTPClient2::NewL(this,appUi->iSockServ, appUi->iConn);
	}

void CElevation::GetElevationL(const TCoordinate& aCoord)
	{ // Documentation: https://www.open-elevation.com/#api-docs
	// Request sample:
	//	https://api.open-elevation.com/api/v1/lookup?dataset=auto&locations=-34.001443,18.360558&api_key=APIKEY
	
	_LIT8(KApiUrlBegin, "https://api.open-elevation.com/api/v1/lookup?dataset=auto&locations=");
	_LIT8(KApiKeyParam, "&api_key=");
	
	TBuf8<32> coordBuf;
	MiscUtils::CoordToDes8(aCoord, coordBuf, EFalse);
	
	RBuf8 url;
	url.CreateL(KApiUrlBegin().Length() + coordBuf.Length() + KApiKeyParam().Length()
			+ KOpenElevationApiKey().Length());
	CleanupClosePushL(url);
	
	url.Copy(KApiUrlBegin);
	url.Append(coordBuf);
	if (KOpenElevationApiKey().Length() > 0) // possible to work without key
		{
		url.Append(KApiKeyParam);
		url.Append(KOpenElevationApiKey);
		}
	
	iHttpClient->GetL(url);
	
	CleanupStack::PopAndDestroy(&url);
	}

void CElevation::ProcessApiResponseL()
	{
	CJsonParser* parser = new (ELeave) CJsonParser();
	CleanupStack::PushL(parser);
	
	HBufC* jsonData = CnvUtfConverter::ConvertToUnicodeFromUtf8L(*iResponseBuff);
	CleanupStack::PushL(jsonData);

	parser->StartDecodingL(*jsonData);
	
	_LIT(KLatPath, "[results][0][latitude]");
	_LIT(KLonPath, "[results][0][longitude]");
	_LIT(KElePath, "[results][0][elevation]");
	_LIT(KDsPath,  "[results][0][dataset]");

	TElevationResult result;
	
	TReal64 lat, lon;
	parser->GetParameterValueL(KLatPath, lat);
	parser->GetParameterValueL(KLonPath, lon);
	result.iCoord.SetCoordinate(lat, lon);
	
	parser->GetParameterValueL(KElePath, result.iEleInMeters);
	
	TBuf<16> dsBuf;
	dsBuf.Zero();
	parser->GetParameterValueL(KDsPath, dsBuf);
	// if (parser->IsParameterNullValue(KDsPath))
	if (!dsBuf.Length()) // "dataset" in json == null
		{
		iObserver->OnElevationNoDataL();
		}
	else
		{
		iObserver->OnElevationSuccessL(result);
		}
	
	CleanupStack::PopAndDestroy(2, parser);
	}

void CElevation::OnHTTPResponseDataChunkRecieved(const RHTTPTransaction /*aTransaction*/,
		const TDesC8 &aDataChunk, TInt anOverallDataSize, TBool /*anIsLastChunk*/)
	{
	if (iResponseBuff == NULL)
		{
		iResponseBuff = HBufC8::NewL(anOverallDataSize);
		}
	
	iResponseBuff->Des().Append(aDataChunk);
	}

void CElevation::OnHTTPResponse(const RHTTPTransaction /*aTransaction*/)
	{
	TRAP_IGNORE(ProcessApiResponseL());
	
	delete iResponseBuff;
	iResponseBuff = NULL;
	}

void CElevation::OnHTTPError(TInt aError, const RHTTPTransaction /*aTransaction*/)
	{
	delete iResponseBuff;
	iResponseBuff = NULL;
	
	TRAP_IGNORE(iObserver->OnElevationFailedL(aError));
	}

void CElevation::OnHTTPHeadersRecieved(const RHTTPTransaction /*aTransaction*/)
	{
	
	}
