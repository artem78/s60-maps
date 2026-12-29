/*
 ============================================================================
 Name		: S60MapsAppUi.cpp
 Author	  : artem78
 Copyright   : 
 Description : CS60MapsAppUi implementation
 ============================================================================
 */

// INCLUDE FILES
#include <avkon.hrh>
#include <aknmessagequerydialog.h>
#include <aknnotewrappers.h>
#include <stringloader.h>
#include <s32file.h>
#include <hlplch.h>

#include <S60Maps_0xED689B88.rsg>

#ifdef _HELP_AVAILABLE_
#include "S60Maps_0xED689B88.hlp.hrh"
#endif
#include "S60Maps.hrh"
#include "S60Maps.pan"
#include "S60MapsApplication.h"
#include "S60MapsAppUi.h"
#include "MapView.h"
#include "Defs.h"
#include "FileUtils.h"
//#include <eikprogi.h>
#include <epos_cposlmnearestcriteria.h>
#include <epos_cposlandmarksearch.h>
#include <apgwgnam.h>
#include <bautils.h>
#include "Utils.h"
#include "ApiKeys.h"
#include <akntitle.h>
#ifdef __WINSCW__
#include <commdbconnpref.h>
#endif


// Constants

const TInt KLightTarget = CHWRMLight::EPrimaryDisplay /*CHWRMLight::EPrimaryDisplayAndKeyboard*/;


// ============================ MEMBER FUNCTIONS ===============================


// -----------------------------------------------------------------------------
// CS60MapsAppUi::ConstructL()
// Symbian 2nd phase constructor can leave.
// -----------------------------------------------------------------------------
//
void CS60MapsAppUi::ConstructL()
	{
	// Initialise app UI with standard value.
	BaseConstructL(CAknAppUi::EAknEnableSkin);
	
	iSettings = new (ELeave) CSettings();
	
	_LIT8(KApiKeyArgFmt, "?apikey=%S");
	
	User::LeaveIfError(iSockServ.Connect());
	User::LeaveIfError(iConn.Open(iSockServ));
	//User::LeaveIfError(iConn.Start()); //will be called later on first request
	
	// Set several predefined available tiles providers
	
#ifdef DEBUG_ENABLE_TEST_TILE_PROVIDER
	// Debug tile provider for testing purposes
	// https://github.com/artem78/tilegen
	{
		_LIT(KProviderName, "!!! TEST !!!");
		_LIT(KProviderId, "test");
		_LIT8(KProviderTileUrl, "http://192.168.0.108:5050/tile/{$z}/{$x}/{$y}");
		_LIT(KProviderCopyrightShort, "");
		_LIT(KProviderCopyrightUrl, "");
		iAvailableTileProviders[ETestMapIdx] = new (ELeave) TTileProvider(
				KProviderId, KProviderName,
				KProviderTileUrl,
				0, /*18*/ 22,
				KProviderCopyrightShort, KProviderCopyrightUrl);
	}
#endif

	// OpenStreetMap standard tile layer
	// https://www.openstreetmap.org/
	_LIT(KOsmCopyrightShort, "OpenStreetMap");
	_LIT(KOsmCopyrightUrl, "https://www.openstreetmap.org/copyright");
	iAvailableTileProviders[EOpenStreetMapIdx] = new (ELeave) TTileProvider(
			_L("osm"), _L("OpenStreetMap"),
			_L8("https://tile.openstreetmap.org/{$z}/{$x}/{$y}.png"),
			0, 19,
			KOsmCopyrightShort, KOsmCopyrightUrl);
	
	// OpenCycleMap
	// https://wiki.openstreetmap.org/wiki/OpenCycleMap
	// https://www.thunderforest.com/maps/opencyclemap/
	_LIT8(KOpenCycleMapUrl, "https://tile.thunderforest.com/cycle/{$z}/{$x}/{$y}.png");
	RBuf8 openCycleMapUrl;
	openCycleMapUrl.CreateMaxL(KOpenCycleMapUrl().Length() + KApiKeyArgFmt().Length() + KThunderForestApiKey().Length());
	openCycleMapUrl.CleanupClosePushL();
	openCycleMapUrl.Copy(KOpenCycleMapUrl);
	if (KThunderForestApiKey().Length())
		{
		openCycleMapUrl.AppendFormat(KApiKeyArgFmt, &KThunderForestApiKey);
		}
	_LIT(KThunderforestCopyrightShort, "OpenStreetMap & Thunderforest");
	_LIT(KThunderforestCopyrightUrl, "https://www.thunderforest.com/");
	iAvailableTileProviders[EOpenCycleMapIdx] = new (ELeave) TTileProvider(
			_L("opencycle"), _L("OpenCycleMap"),
			openCycleMapUrl,
			0, 22,
			KThunderforestCopyrightShort, KThunderforestCopyrightUrl);
	CleanupStack::PopAndDestroy(&openCycleMapUrl);
	
	// Transport Map
	// https://wiki.openstreetmap.org/wiki/Transport_Map
	// https://www.thunderforest.com/maps/transport/
	_LIT8(KTransportMapUrl, "https://tile.thunderforest.com/transport/{$z}/{$x}/{$y}.png");
	RBuf8 transportMapUrl;
	transportMapUrl.CreateMaxL(KTransportMapUrl().Length() + KApiKeyArgFmt().Length() + KThunderForestApiKey().Length());
	transportMapUrl.CleanupClosePushL();
	transportMapUrl.Copy(KTransportMapUrl);
	if (KThunderForestApiKey().Length())
		{
		transportMapUrl.AppendFormat(KApiKeyArgFmt, &KThunderForestApiKey);
		}
	iAvailableTileProviders[ETransportMapIdx] = new (ELeave) TTileProvider(
			_L("transport"), _L("Transport Map"),
			transportMapUrl,
			0, 22,
			KThunderforestCopyrightShort, KThunderforestCopyrightUrl);
	CleanupStack::PopAndDestroy(&transportMapUrl);
	
	// Humanitarian Map
	// https://wiki.openstreetmap.org/wiki/Humanitarian_map_style
	// https://www.openstreetmap.org/?layers=H
	_LIT(KHumanCopyrightShort, "Humanitarian OpenStreetMap team");
	_LIT(KHumanCopyrightUrl, "https://www.hotosm.org/");
	iAvailableTileProviders[EHumanitarianMapIdx] = new (ELeave) TTileProvider(
			_L("humanitarian"), _L("Humanitarian"),
			_L8("https://a.tile.openstreetmap.fr/hot/{$z}/{$x}/{$y}.png"),
			0, 20,
			KHumanCopyrightShort, KHumanCopyrightUrl);
	
	// OpenTopoMap
	// https://wiki.openstreetmap.org/wiki/OpenTopoMap
	// https://opentopomap.org/
	_LIT(KOpentopoCopyrightShort, "OpenTopoMap");
	_LIT(KOpentopoCopyrightUrl, "https://opentopomap.org/");
	iAvailableTileProviders[EOpenTopoMapIdx] = new (ELeave) TTileProvider(
			_L("opentopomap"), _L("OpenTopoMap"),
			_L8("https://tile.opentopomap.org/{$z}/{$x}/{$y}.png"),
			0, /*17*/ 15 /* todo: check 15 or 17? */,
			KOpentopoCopyrightShort, KOpentopoCopyrightUrl);
	
	// OpenTopoMap - backup server
	iAvailableTileProviders[EOpenTopoMapBakIdx] = new (ELeave) TTileProvider(
			_L("opentopomap_bak"), _L("OpenTopoMap (Backup)"),
			_L8("https://backup.opentopomap.org/{$z}/{$x}/{$y}.png"),
			0, 15,
			KOpentopoCopyrightShort, KOpentopoCopyrightUrl);
	
	// Esri World Imagery
	// https://wiki.openstreetmap.org/wiki/Esri
	_LIT(KEsriCopyright, "Esri");
	_LIT(KEsriCopyrightUrl, "http://www.esri.com/");
	iAvailableTileProviders[EEsriIdx] = new (ELeave) TTileProvider(
			_L("esri"), _L(/*"Esri World Imagery"*/ "Esri"),
			_L8("https://server.arcgisonline.com/arcgis/rest/services/World_Imagery/MapServer/tile/{$z}/{$y}/{$x}"),
			0, 22,
			KEsriCopyright, KEsriCopyrightUrl);
	
	// Esri World Imagery (Clarity)
	iAvailableTileProviders[EEsriClarityIdx] = new (ELeave) TTileProvider(
			_L("esri_clarity"), _L(/*"Esri World Imagery (Clarity)"*/ "Esri (Clarity)"),
			_L8("http://clarity.maptiles.arcgis.com/arcgis/rest/services/World_Imagery/MapServer/tile/{$z}/{$y}/{$x}"),
			0, 22,
			KEsriCopyright, KEsriCopyrightUrl);
	
	// ÖPNVKarte / OpenBusMap
	// https://www.openbusmap.org/
	{
		_LIT(KProviderName, "\u00D6PNVKarte" /*"OpenBusMap"*/);
		_LIT(KProviderId, "openbusmap");
		_LIT8(KProviderTileUrl, "https://tileserver.memomaps.de/tilegen/{$z}/{$x}/{$y}.png");
		_LIT(KProviderCopyrightShort, "memomaps.de");
		_LIT(KProviderCopyrightUrl, /*"https://www.openbusmap.org/"*/ "https://memomaps.de/");
		iAvailableTileProviders[EOpenBusMapIdx] = new (ELeave) TTileProvider(
				KProviderId, KProviderName,
				KProviderTileUrl,
				0, 18,
				KProviderCopyrightShort, KProviderCopyrightUrl);
	}
	
	iActiveTileProvider = iAvailableTileProviders[EOpenStreetMapIdx]; // Use OpenStreetMap default layer
	
	
	iFileMan = CAsyncFileMan::NewL(CCoeEnv::Static()->FsSession(), this);
	
	// Connect to landmark database
	iLandmarkPartialParameters = CPosLmPartialReadParameters::NewLC();
	CleanupStack::Pop();
	iLandmarkPartialParameters->SetRequestedAttributes(
			CPosLandmark::ELandmarkName | CPosLandmark::EPosition
			/*| CPosLandmark::EIcon*/);
	//User::LeaveIfError(iLandmarkPartialParameters->SetRequestedPositionFields(...));	
	
	iLandmarksDb = CPosLandmarkDatabase::OpenL();
	if (iLandmarksDb->IsInitializingNeeded())
		{
		DEBUG(_L("Landmarks DB initialization needed"));
		
		CPosLmOperation* op = iLandmarksDb->InitializeL();
		ExecuteAndDeleteLD(op);
		
		INFO(_L("Landmarks DB initialized"));
		}
	iLandmarksDb->SetPartialReadParametersL(*iLandmarkPartialParameters);

	
	// Create view objects
	iMapView = CMapView::NewLC();
	//iMapView->MapControl()->MakeVisible(EFalse); // Will be shown later after settings will be loaded in CS60MapsAppUi::RestoreL
	AddViewL(iMapView);
	CleanupStack::Pop();
	SetDefaultViewL(*iMapView);

	iSettingsView = CSettingsView::NewLC();
	AddViewL(iSettingsView);
	CleanupStack::Pop();
	
	// Test if positioning available (todo: remake, can be moved to something like CPositionRequestor::IsPositioningAvailable() )
	CPositionRequestor* posReqTmp = NULL;
	TRAPD(err, posReqTmp = CPositionRequestor::NewL(this, /*KPosRequestorName*/ KNullDesC));
	iIsPositioningAvailable = err == KErrNone;
	delete posReqTmp;
	if (/*PositioningState() == EPositioningUnavailable*/ !IsPositioningAvailable())
		{
		// Message to user will be shown later after language will be readed from settings
		WARNING(_L("Failed to create position requestor (error: %d), continue without GPS"), err);
		}
	
	// Media keys catching
	iInterfaceSelector = CRemConInterfaceSelector::NewL();
	iCoreTarget = CRemConCoreApiTarget::NewL(*iInterfaceSelector, *this);
	iInterfaceSelector->OpenTargetL();
	
	/*// Make fullscreen
	//SetFullScreenApp(ETrue);*/
	
	// Make infinite backlight
	iLight = CHWRMLight::NewL();
	TRAP_IGNORE(EnableInfiniteBacklightL());	// sometimes on emulator iLight->ReserveLightL()
												// leaves with KErrNotReady, just ignore any errors
	//DEBUG(_L("light status=%d"), iLight->LightStatus(KLightTarget));
	
	// Prevent screensaver to be visible
	iResetInactivityTimer = CPeriodic::NewL(CActive::EPriorityStandard);
	DisableScreenSaver();
	}
// -----------------------------------------------------------------------------
// CS60MapsAppUi::CS60MapsAppUi()
// C++ default constructor can NOT contain any code, that might leave.
// -----------------------------------------------------------------------------
//
CS60MapsAppUi::CS60MapsAppUi() :
		iResourceOffset(1531863040) // ToDo: "magic number" - where is it from?
	{
	// No implementation required
	}

// -----------------------------------------------------------------------------
// CS60MapsAppUi::~CS60MapsAppUi()
// Destructor.
// -----------------------------------------------------------------------------
//
CS60MapsAppUi::~CS60MapsAppUi()
	{
	EnableScreenSaver();
	delete iResetInactivityTimer;
	DisableInfiniteBacklight();
	delete iLight;
	
	//delete iCoreTarget;
	/* Panic KERN-EXEC 3 - Seems that there are no need to manually destroy core target,
	 because interface selector brings ownership and will delete target by itself. */
	
	/*iCacheResetProgressChecker->Cancel();
	delete iCacheResetProgressChecker;*/
	
	//delete iCacheClearingWaitDialog;
	
	delete iInterfaceSelector;
	
	delete iPosRequestor;
	
	delete iLandmarksDb;
	delete iLandmarkPartialParameters;
	
	delete iFileMan;
	
	//delete iAvailableTileProviders;
	iAvailableTileProviders.DeleteAll();
	
	/* If I correctly understand, iConn and iSockServ will be closed automatically.
	   Otherwise program fails with kern-exec 0 panic when shutdown in this place:
	   https://github.com/artem78/s60-http-client/blob/19ad9e20963f06cde954efe95d3c88e71344b5e9/HTTPClient.cpp#L24 */
	/*iConn.Close();
	iSockServ.Close();*/
	
	delete iSettings;
	
	//if (iResourceOffset != -1)
	//	{
	//	CCoeEnv::Static()->DeleteResourceFile(iResourceOffset);
	//	}
	
	delete iOriginalPaneTitle;
	}

//// -----------------------------------------------------------------------------
//// CS60MapsAppUi::HandleCommandL()
//// Takes care of command handling.
//// -----------------------------------------------------------------------------
////
//void CS60MapsAppUi::HandleCommandL(TInt aCommand)
//	{
//	switch (aCommand)
//		{
//		case EEikCmdExit:
//		case EAknSoftkeyExit:
//			HandleExitL();
//			break;
//			
//		default:
//			Panic(ES60MapsUi);
//			break;
//		}
//	}

// -----------------------------------------------------------------------------
// CS60MapsAppUi::HandleCommandL()
// Takes care of command handling.
// -----------------------------------------------------------------------------
//
void CS60MapsAppUi::HandleCommandL(TInt aCommand)
	{
	switch (aCommand)
		{
		case EEikCmdExit:
		case EAknSoftkeyExit:
			HandleExitL();
			break;
			
		default:
			Panic(ES60MapsUi);
			break;
		}
	}

// -----------------------------------------------------------------------------
//  Called by the framework when the application status pane
//  size is changed.  Passes the new client rectangle to the
//  AppView
// -----------------------------------------------------------------------------
//
void CS60MapsAppUi::HandleStatusPaneSizeChange()
	{
	if (iMapView && iMapView->MapControl())
		{
		TCoordinate coord = iMapView->MapControl()->GetCenterCoordinate();
		if (iMapView->MapControl()->IsSoftkeysShown())
			{
			iMapView->MapControl()->SetRect(/*iAvkonAppUi->*/ClientRect());
			}
		else
			{
			iMapView->MapControl()->SetRect(/*iAvkonAppUi->*/ApplicationRect());
			}
		iMapView->MapControl()->Move(coord);
		}
	}

CArrayFix<TCoeHelpContext>* CS60MapsAppUi::HelpContextL() const
	{
#warning "Please see comment about help and UID3..."
	// Note: Help will not work if the application uid3 is not in the
	// protected range.  The default uid3 range for projects created
	// from this template (0xE0000000 - 0xEFFFFFFF) are not in the protected range so that they
	// can be self signed and installed on the device during testing.
	// Once you get your official uid3 from Symbian Ltd. and find/replace
	// all occurrences of uid3 in your project, the context help will
	// work. Alternatively, a patch now exists for the versions of 
	// HTML help compiler in SDKs and can be found here along with an FAQ:
	// http://www3.symbian.com/faq.nsf/AllByDate/E9DF3257FD565A658025733900805EA2?OpenDocument
#ifdef _HELP_AVAILABLE_
	CArrayFixFlat<TCoeHelpContext>* array = new(ELeave)CArrayFixFlat<TCoeHelpContext>(1);
	CleanupStack::PushL(array);
	array->AppendL(TCoeHelpContext(KUidS60MapsApp, KGeneral_Information));
	CleanupStack::Pop(array);
	return array;
#else
	return NULL;
#endif
	}

//void CS60MapsAppUi::DynInitMenuPaneL(TInt aMenuID, CEikMenuPane* aMenuPane)
//	{
//	
//	}

TStreamId CS60MapsAppUi::StoreL(CStreamStore& aStore) const
	{
	RStoreWriteStream stream;
	TStreamId id = stream.CreateLC(aStore);
	stream << *this;
	stream.CommitL() ;
	CleanupStack::PopAndDestroy(&stream);
	return id;
	}

void CS60MapsAppUi::RestoreL(const CStreamStore& aStore,
		TStreamId aStreamId)
	{
	RStoreReadStream stream;
	stream.OpenLC(aStore, aStreamId);
	stream >> *this;
	CleanupStack::PopAndDestroy(&stream);
	
	DEBUG(_L("Settings restored"));
	
	// Show fully constructed view
	iMapView->MapControl()->MakeVisible(ETrue);      //   ???????
	}

void CS60MapsAppUi::ExternalizeL(RWriteStream& aStream) const
	{
	DEBUG(_L("Settings saving started"));
	
	TBytesCount totalBytesRecieved(0);
	TBytesCount totalBytesSent(0);
	GetTotalBytesTransferred(totalBytesRecieved, totalBytesSent);
	
	// Update settings
	TCoordinate coord = iMapView->MapControl()->GetCenterCoordinate();
	iSettings->SetLat(coord.Latitude());
	iSettings->SetLon(coord.Longitude());
	iSettings->SetZoom(iMapView->MapControl()->GetZoom());
	iSettings->SetTileProviderId(iActiveTileProvider->iId);
	iSettings->iTotalBytesRecieved = totalBytesRecieved;
	iSettings->iTotalBytesSent = totalBytesSent;
	
	// And save
	aStream << *iSettings;
	
	DEBUG(_L("Settings saving ended"));
	}

void CS60MapsAppUi::InternalizeL(RReadStream& aStream)
	{
	DEBUG(_L("Settings reading started"));
	
	TRAP_IGNORE(aStream >> *iSettings);
	
	// Enable position requestor if turned on
	if (IsPositioningAvailableAndEnabled())
		{
		EnablePositioningL();
		}
	
	const TCoordinate coord(iSettings->GetLat(), iSettings->GetLon());
	iMapView->MapControl()->Move(coord, iSettings->GetZoom());
	
	// Tile provider
	TTileProviderId tileProviderId(iSettings->GetTileProviderId());
	TBool isFound = EFalse;
	for (TInt idx = 0; idx < iAvailableTileProviders.Count(); idx++)
		{
		if (tileProviderId == iAvailableTileProviders[idx]->iId)
			{
			iActiveTileProvider = iAvailableTileProviders[idx];
			iMapView->MapControl()->SetTileProviderL(iAvailableTileProviders[idx]);
			isFound = ETrue;
			break;
			}
		}
	
	if (!isFound)
		{ // Set default
		iActiveTileProvider = iAvailableTileProviders[0];
		iMapView->MapControl()->SetTileProviderL(iAvailableTileProviders[0]);
		}
	
	// Language
	if (!IsLanguageExists(iSettings->iLanguage))
		{ // Wrong language fix
		iSettings->iLanguage = PreferredLanguage();
		}
	ChangeLanguageL(iSettings->iLanguage);
	
	// After localization loaded show translated message if positioning unavailable
	if (!IsPositioningAvailable())
		{
		HBufC* msg = iEikonEnv->AllocReadResourceLC(R_POSITIONING_UNAVAILABLE);
		//CAknWarningNote* note = new (ELeave) CAknWarningNote;
		CAknErrorNote* note = new (ELeave) CAknErrorNote;
		note->ExecuteLD(*msg);
		CleanupStack::PopAndDestroy(msg);
		}
	
	// Signal indicator type
	if (iSettings->iSignalIndicatorType != CSettings::ESignalIndicatorGeneralType
			and iSettings->iSignalIndicatorType != CSettings::ESignalIndicatorPerSatelliteType)
		{
		iSettings->iSignalIndicatorType = CSettings::ESignalIndicatorGeneralType;
		}
	
	// Auto check for updates on startup
	TBool doCheckForUpdate = EFalse;
	switch (iSettings->iUpdateAutoCheckInterval)
		{
		case EAutoUpdateDisabled:
			break;
		
		case EAutoUpdateEveryTime:
			doCheckForUpdate = ETrue;
			break;
		
		default:
			{
			TInt days = static_cast<TInt>(iSettings->iUpdateAutoCheckInterval);
			DEBUG(_L("days=%d"), days);
			
#ifdef _DEBUG
			TBuf<32> buf;
			_LIT(KDTFmt, "%F%D/%M/%Y %H:%T");
			this->Settings()->iLastUpdateCheck.FormatL(buf,KDTFmt);
			DEBUG(_L("last update check=%S"), &buf);
#endif
			
			TDateTime nextUpdateAfter = (iSettings->iLastUpdateCheck + TTimeIntervalDays(days)).DateTime();
			nextUpdateAfter.SetHour(0);
			nextUpdateAfter.SetMinute(0);
			nextUpdateAfter.SetSecond(0);
			nextUpdateAfter.SetMicroSecond(0);
			
#ifdef _DEBUG
			//TBuf<32> buf;
			//_LIT(KDTFmt, "%F%D/%M/%Y %H:%T");
			TTime(nextUpdateAfter).FormatL(buf,KDTFmt);
			DEBUG(_L("nextUpdateAfter=%S"), &buf);
#endif
			
			TTime now;
			now.HomeTime();
			
#ifdef _DEBUG
			//TBuf<32> buf;
			//_LIT(KDTFmt, "%F%D/%M/%Y %H:%T");
			TTime(now).FormatL(buf,KDTFmt);
			DEBUG(_L("now=%S"), &buf);
#endif
			
			if (now >= nextUpdateAfter)
				{
				doCheckForUpdate = ETrue;
				}

			break;
			}
		}
	DEBUG(_L("doCheckForUpdate=%d"), doCheckForUpdate);
	if (doCheckForUpdate)
		{
		iMapView->CheckForUpdatesL(ETrue);
		}
	
	
	DEBUG(_L("Settings reading ended"));
	}

MFileManObserver::TControl CS60MapsAppUi::NotifyFileManStarted()
	{
	return MFileManObserver::EContinue;
	}

MFileManObserver::TControl CS60MapsAppUi::NotifyFileManOperation()
	{
	return MFileManObserver::EContinue;
	}

MFileManObserver::TControl CS60MapsAppUi::NotifyFileManEnded()
	{
	return MFileManObserver::EContinue;
	}

void CS60MapsAppUi::ClearTilesCacheL(CArrayFix<TTileProvider> *tileProviders)
	{
	TFileName cacheDir;
	static_cast<CS60MapsApplication *>(Application())->CacheDir(cacheDir);
	
	const TInt KGranularity = 10;
	CDesCArrayFlat* dirs = new (ELeave) CDesCArrayFlat(KGranularity);
	CleanupStack::PushL(dirs);
	
	for (TInt idx = 0; idx < tileProviders->Count(); idx++)
		{
		//DEBUG(_L("%S"), &tileProviders->At(idx).iId);
		TFileName cacheSubDir;
		cacheSubDir.Copy(cacheDir);
		//cacheSubDir.Append('\\');
		cacheSubDir.Append(tileProviders->At(idx).iId);
		cacheSubDir.Append('\\');
		/*DEBUG(_L("delete recursively %S"), &cacheSubDir);
		TInt r = iFileMan->Delete(cacheSubDir, CFileMan::ERecurse);
		DEBUG(_L("ret=%d"), r);*/
		
		dirs->AppendL(cacheSubDir);
		}
	
	INFO(_L("Start cleaning of cache directory"));
	iFileMan->Delete(dirs, CFileMan::ERecurse);
	
	CleanupStack::PopAndDestroy(dirs);
	
	
	
	/*// Prepare and show progress dialog
	iCacheResetProgressDialog = new (ELeave) CAknProgressDialog(
			REINTERPRET_CAST(CEikDialog**, &iCacheResetProgressDialog)
	);
	iCacheResetProgressDialog->ExecuteLD(R_PROGRESS_DIALOG);
	const KInterval = KSecond / 5;
	TCallBack callback(UpdateTilesClearingProgress, this);*/
	//iCacheResetProgressChecker->Start(0/*KInterval*/, KInterval, callback);
	
	// Prepare and show wait dialog
	iCacheClearingWaitDialog = new (ELeave) CAknWaitDialog(
			REINTERPRET_CAST(CEikDialog**, &iCacheClearingWaitDialog)
	);
	iCacheClearingWaitDialog->SetCallback(this);
	iCacheClearingWaitDialog->ExecuteLD(R_WAIT_DIALOG);
	}

void CS60MapsAppUi::OnFileManFinished(TInt aStatus)
	{
	INFO(_L("FileMan operation ended with code=%d"), aStatus);
	
	//iCacheResetProgressDialog->ProcessFinishedL();
	if (iCacheClearingWaitDialog)
		iCacheClearingWaitDialog->ProcessFinishedL();
	
	if (aStatus == KErrNone)
		{
		// Show "Done" message
		HBufC* msg = iEikonEnv->AllocReadResourceLC(R_DONE);
		CAknInformationNote* note = new (ELeave) CAknInformationNote;
		note->ExecuteLD(*msg);
		CleanupStack::PopAndDestroy(msg);
		}
	}

/*TInt CS60MapsAppUi::UpdateTilesClearingProgress(TAny* aSelfPtr)
	{
	CS60MapsAppUi* self = static_cast<CS60MapsAppUi*>(aSelfPtr);
	CEikProgressInfo* progressInfo = self->iCacheResetProgressDialog->GetProgressInfoL();
	progressInfo->SetFinalValue(self->iFileMan->TotalFiles());
	progressInfo->SetAndDraw(self->iFileMan->ProcessedFiles());
	DEBUG(_L("Progress: %d/%d"), self->iFileMan->ProcessedFiles(), self->iFileMan->TotalFiles());
	
	return ETrue;
	}*/

void CS60MapsAppUi::OnPositionUpdated()
	{
	__ASSERT_DEBUG(iPosRequestor != NULL, Panic(ES60MapsPosRequestorIsNull));
	
	const TPositionInfo* posInfo = iPosRequestor->LastKnownPositionInfo();
	TPosition pos;
	posInfo->GetPosition(pos);
	TCoordinateEx coord = pos;
	coord.SetCourse(KNaN);
	if (posInfo->PositionClassType() & EPositionCourseInfoClass)
		{
		const TPositionCourseInfo* courseInfo =
				static_cast<const TPositionCourseInfo*>(posInfo);
		TCourse course;
		courseInfo->GetCourse(course);
		
		coord.SetCourse(course.Heading());
		}
	coord.SetHorAccuracy(pos.HorizontalAccuracy());
	iMapView->MapControl()->SetUserPosition(coord);
	iMapView->MapControl()->DrawNow(); // force refresh needed for low zoom levels
	}

void CS60MapsAppUi::OnPositionPartialUpdated()
	{
	iMapView->MapControl()->DrawNow();
	}

void CS60MapsAppUi::OnPositionRestored()
	{
	}

void CS60MapsAppUi::OnPositionLost()
	{
	iMapView->MapControl()->HideUserPosition();
	}

void CS60MapsAppUi::OnPositionError(TInt /*aErrCode*/)
	{
	
	}

void CS60MapsAppUi::MrccatoCommand(TRemConCoreApiOperationId aOperationId,
		TRemConCoreApiButtonAction aButtonAct)
	{
	//TRequestStatus status;
	
	if (aButtonAct == ERemConCoreApiButtonClick)
		{
		switch (aOperationId)
			{
			case ERemConCoreApiVolumeUp:
				{
				//DEBUG(_L("VolumeUp pressed\n"));
				iMapView->MapControl()->ZoomIn();
				
				/*iCoreTarget->VolumeUpResponse(status, KErrNone);
				User::WaitForRequest(status);*/
				}
			break;
			
			case ERemConCoreApiVolumeDown:
				{
				//DEBUG(_L("VolumeDown pressed\n"));
				iMapView->MapControl()->ZoomOut();
				
				/*iCoreTarget->VolumeDownResponse(status, KErrNone);
				User::WaitForRequest(status);*/
				}
			break;
			
			default:
			break;
			}
		}
	}

void CS60MapsAppUi::DialogDismissedL(TInt aButtonId)
	{
	if (aButtonId != EAknSoftkeyCancel)
		return;
	
	iFileMan->Cancel();
	
	INFO(_L("Clearing cache operation cancelled"));
	}

/*void CS60MapsAppUi::PrepareToExit()
	{
	// Save all changes before exit
	TRAP_IGNORE(SaveL());
	
	CAknAppUi::PrepareToExit();
	}*/

void CS60MapsAppUi::SaveAndExitL()
	{
	SaveL();
	Exit();
	}

void CS60MapsAppUi::SendAppToBackground()
	{
	TApaTask task(iEikonEnv->WsSession());
	task.SetWgId(CEikonEnv::Static()->RootWin().Identifier());
	task.SendToBackground();
	}

CPosLandmark* CS60MapsAppUi::GetNearestLandmarkL(const TCoordinate &aCoord,
		TBool aPartial, TReal32 aMaxDistance)
	{
	CPosLandmark* landmark = NULL; // Returned value
	
	DEBUG(_L("Start nearest landmark queing (max distance = %f m.)"), aMaxDistance);
	
	CPosLandmarkSearch* landmarkSearch = CPosLandmarkSearch::NewL(*iLandmarksDb);
	CleanupStack::PushL(landmarkSearch);
	landmarkSearch->SetMaxNumOfMatches(1);
	CPosLmNearestCriteria* nearestCriteria = CPosLmNearestCriteria::NewLC(aCoord);
	nearestCriteria->SetMaxDistance(aMaxDistance);
	CPosLmOperation* landmarkOp = landmarkSearch->StartLandmarkSearchL(*nearestCriteria, EFalse);
	ExecuteAndDeleteLD(landmarkOp);
	if (landmarkSearch->NumOfMatches())
		{		
		CPosLmItemIterator* landmarkIter = landmarkSearch->MatchIteratorL();
		CleanupStack::PushL(landmarkIter);
		
		landmarkIter->Reset();
		TPosLmItemId landmarkId = landmarkIter->NextL();
		if (landmarkId == KPosLmNullItemId)
			User::Leave(KErrNotFound);
		
		if (aPartial)
			landmark = iLandmarksDb->ReadPartialLandmarkLC(landmarkId);
		else
			landmark = iLandmarksDb->ReadLandmarkLC(landmarkId);
		
		CleanupStack::Pop(); // landmark
		
		CleanupStack::PopAndDestroy(landmarkIter);		
		}
		
	CleanupStack::PopAndDestroy(2, landmarkSearch);
	
	DEBUG(_L("End nearest landmark queing"));
	
	if (!landmark)
		{
		DEBUG(_L("Nothing found"));
		}
	
	return landmark;
	}

void CS60MapsAppUi::HandleExitL()
	{
	// FixMe: Called twice if "No" key pressed in confirm dialog
	
	RWsSession& session = CEikonEnv::Static()->WsSession();
	TInt WgId = session.GetFocusWindowGroup();
	CApaWindowGroupName* Wgn = CApaWindowGroupName::NewL(session, WgId);
	TUid forgroundApp = Wgn->AppUid();
	delete Wgn;
	const TUid KAppUid = {_UID3};
	//If application is in background Symbian OS will show its own quit confirmation.
	if(forgroundApp == KAppUid)
		{
		CAknQueryDialog* dlg = CAknQueryDialog::NewL();
		dlg->PrepareLC(R_CONFIRM_DIALOG);
		HBufC* msg = iEikonEnv->AllocReadResourceLC(R_CONFIRM_EXIT_DIALOG_TEXT);
		dlg->SetPromptL(*msg);
		CleanupStack::PopAndDestroy(); //msg
		TInt res = dlg->RunLD();
		if (res != EAknSoftkeyYes)
			{
			return;
			}
		}
	
	// Send window to background to increase visible speed of shutdown
	SendAppToBackground();

	SaveAndExitL();
	}

void CS60MapsAppUi::ChangeLanguageL(TLanguage aLang)
	{
	__ASSERT_DEBUG(iResourceOffset == 1531863040, Panic(ES60MapsInvalidResourceOffset));
	
	INFO(_L("Set language to %d"), (TInt) aLang);
	
	// Close previous opened resource file first
	CCoeEnv::Static()->DeleteResourceFile(iResourceOffset);
	
	TParse parser;
	TFileName appFullName(RProcess().FileName());
	parser.Set(appFullName, NULL, NULL);
	
	//_LIT(KResFilePathFmt, "%S\\resource\\apps\\%S.r%02d");
	//TFileName resFileFullName;
	//resFileFullName.Format(KResFilePathFmt, &parser.Drive(), &parser.Name(), (TInt) aLang); // FixMe: truncates 3-digits codes
	
	_LIT(KResFilePathFmt, "%S\\resource\\apps\\%S.rsc");
	TFileName resFileFullName;
	resFileFullName.Format(KResFilePathFmt, &parser.Drive(), &parser.Name());
	BaflUtils::SetIdealLanguage(aLang);
	TLanguage lang;
	BaflUtils::NearestLanguageFile(CCoeEnv::Static()->FsSession(), resFileFullName, lang);
	DEBUG(_L("Found language %d"), lang);
	
	DEBUG(_L("Trying to load file \"%S\""), &resFileFullName);
	// ToDo: Check file exists
	iResourceOffset = CCoeEnv::Static()->AddResourceFileL(resFileFullName);
	
	// Update strings for scale bar layer
	iMapView->MapControl()->HandleLanguageChangedL();
	
	// Update copyright strings
	HBufC* osmContributors = iEikonEnv->AllocReadResourceLC(R_OSM_CONTRIBUTORS);
	HBufC* mapData = iEikonEnv->AllocReadResourceLC(R_MAP_DATA);
	HBufC* mapStyle = iEikonEnv->AllocReadResourceLC(R_MAP_STYLE);
	TBuf<128> buff;
	
	AvailableTileProviders()[EOpenStreetMapIdx]->iCopyrightText = *osmContributors;
	
	_LIT(KCopyrightFmt, "%S: %S, %S: %S");
	_LIT(KOsm, "OpenStreetMap");
	_LIT(KThunderforest, "Thunderforest");
	buff.Format(KCopyrightFmt, &*mapData, &KOsm, &*mapStyle, &KThunderforest);
	AvailableTileProviders()[EOpenCycleMapIdx]->iCopyrightText = buff;
	AvailableTileProviders()[ETransportMapIdx]->iCopyrightText = buff;
	
	_LIT(KHum, "Humanitarian OpenStreetMap team");
	buff.Format(KCopyrightFmt, &*mapData, &KOsm, &*mapStyle, &KHum);
	AvailableTileProviders()[EHumanitarianMapIdx]->iCopyrightText = buff;
	
	_LIT(KOpenTopo, "OpenTopoMap");
	buff.Format(KCopyrightFmt, &*mapData, &KOsm, &*mapStyle, &KOpenTopo);
	AvailableTileProviders()[EOpenTopoMapIdx]->iCopyrightText = buff;
	AvailableTileProviders()[EOpenTopoMapBakIdx]->iCopyrightText = buff;
	
	_LIT(KMemoMaps, "memomaps.de");
	buff.Format(KCopyrightFmt, &*mapData, &KOsm, &*mapStyle, &KMemoMaps);
	AvailableTileProviders()[EOpenBusMapIdx]->iCopyrightText = buff;
	
	CleanupStack::PopAndDestroy(3, osmContributors);
	}

TBool CS60MapsAppUi::IsLanguageExists(TLanguage aLang)
	{
	TLanguage oldIdealLang = BaflUtils::IdealLanguage();
	
	TParse parser;
	TFileName appFullName(RProcess().FileName());
	parser.Set(appFullName, NULL, NULL);
	
	_LIT(KResFilePathFmt, "%S\\resource\\apps\\%S.rsc");
	TFileName resFileFullName;
	resFileFullName.Format(KResFilePathFmt, &parser.Drive(), &parser.Name());
	BaflUtils::SetIdealLanguage(aLang);
	TLanguage foundLang;
	BaflUtils::NearestLanguageFile(CCoeEnv::Static()->FsSession(), resFileFullName, foundLang);
	TBool res = foundLang == aLang;
	DEBUG(_L("Language %d found? - %d"), (TInt) aLang, res);
	
	// Restore previous ideal language value
	BaflUtils::SetIdealLanguage(oldIdealLang);
	
	return res;
	}

void CS60MapsAppUi::AvailableLanguagesL(RArray<TLanguage> &aLangArr)
	{
	aLangArr.Reset();
	
	TParse parser;
	TFileName appFullName(RProcess().FileName());
	parser.Set(appFullName, NULL, NULL);
	
	_LIT(KResFilePathFmt, "%S\\resource\\apps\\%S.r*");
	TFileName resFilePath;
	resFilePath.Format(KResFilePathFmt, &parser.Drive(), &parser.Name());
	
	CDir* files = NULL;
	User::LeaveIfError(CCoeEnv::Static()->FsSession().GetDir(resFilePath, KEntryAttNormal, ESortNone, files));
	if (files)
		{
		CleanupStack::PushL(files);
		for (TInt i = 0; i < files->Count(); i++)
			{
			parser.Set((*files)[i].iName, NULL, NULL);
			TInt langCode;
			if (MathUtils::ParseInt(parser.Ext(), langCode) == KErrNone)
				{
				aLangArr.Append(static_cast<TLanguage>(langCode));
				DEBUG(_L("lang=%d"), (TInt) langCode);
				}
			}
		CleanupStack::PopAndDestroy(files);
		}
	}

TLanguage CS60MapsAppUi::PreferredLanguage()
	{
	// ToDo: Try to get preffered languange depends on system language
	return ELangEnglish;
	}

TInt CS60MapsAppUi::ResetInactivityTimer(TAny* /*aPtr*/)
	{
	//DEBUG(_L("reset inactivity timer"));
	
	User::ResetInactivityTime();
	return ETrue;
	}

void CS60MapsAppUi::HandleForegroundEventL(TBool aForeground)
	{
	DEBUG(_L("HandleForegroundEventL aForeground=%d"), aForeground);
	if (aForeground)
		{
		DisableScreenSaver();
		}
	else
		{
		EnableScreenSaver();
		}
	}

void CS60MapsAppUi::EnableInfiniteBacklightL()
	{
	if (!iLight)
		{
		return;
		}
	
	iLight->ReserveLightL(KLightTarget);
	iLight->LightOnL(KLightTarget);
	
	DEBUG(_L("Infinite backlight enabled"));
	}

void CS60MapsAppUi::DisableInfiniteBacklight()
	{
	if (!iLight)
		{
		return;
		}
	
	iLight->ReleaseLight(KLightTarget);
	
	DEBUG(_L("Infinite backlight disabled"));
	}

void CS60MapsAppUi::EnableScreenSaver()
	{
	if (!iResetInactivityTimer)
		{
		return;
		}
	
	if (iResetInactivityTimer->IsActive())
		{
		iResetInactivityTimer->Cancel();
		DEBUG(_L("Screensaver enabled"));
		}
	}

void CS60MapsAppUi::DisableScreenSaver()
	{
	if (!iResetInactivityTimer)
		{
		return;
		}
	
	const TInt KMinScreenSaverTimeout = 5 * KSecond; // 5 seconds is minimal value on my phone
												// ToDo: Is there system constant for this value?
	TCallBack callback(ResetInactivityTimer, NULL);
	if (iResetInactivityTimer->IsActive())
		{
		iResetInactivityTimer->Cancel();
		}
	iResetInactivityTimer->Start(0, KMinScreenSaverTimeout - KSecond, callback);
	DEBUG(_L("Screensaver disabled"));
	}

void CS60MapsAppUi::ShowStatusPaneAndHideMapControlL(TInt aTitleResourceId)
	{
	CEikStatusPane* statusPane = iAvkonAppUi->StatusPane();
	CAknTitlePane* titlePane = (CAknTitlePane*) statusPane->ControlL(TUid::Uid(EEikStatusPaneUidTitle));
	
	// Save original pane title
	iOriginalPaneTitle = titlePane->Text()->AllocL();
	
	if (aTitleResourceId)
		{
		// Set new pane title
		HBufC* title = iEikonEnv->AllocReadResourceL(aTitleResourceId);
		titlePane->SetText(title);
		}
	else
		{
		titlePane->SetTextL(KNullDesC);
		}
	
	// Toggle visibility
	MapView()->MapControl()->MakeVisible(EFalse);
	statusPane->MakeVisible(ETrue);
	}

void CS60MapsAppUi::HideStatusPaneAndShowMapControlL()
	{
	CEikStatusPane* statusPane = iAvkonAppUi->StatusPane();
	CAknTitlePane* titlePane = (CAknTitlePane*) statusPane->ControlL(TUid::Uid(EEikStatusPaneUidTitle));
	
	// Toggle visibility
	MapView()->MapControl()->MakeVisible(ETrue);
	statusPane->MakeVisible(EFalse);
	
	// Restore original pane title
	titlePane->SetText(iOriginalPaneTitle);
	iOriginalPaneTitle = NULL;
	}

void CS60MapsAppUi::EnablePositioningL()
	{
	if (iPosRequestor)
		{ // Positioning already started
		return;
		}
	
	iPosRequestor = CPositionRequestor::NewL(this, KProgramName);
	iPosRequestor->Start();
	}

void CS60MapsAppUi::DisablePositioning()
	{
	delete iPosRequestor;
	iPosRequestor = NULL;
	}

TBool CS60MapsAppUi::IsNetworkConnected()
	{
	/*TUint cnt = 0;
	TInt r = iConn.EnumerateConnections(cnt);
	return (r == KErrNone && cnt > 0);*/
	return iIsNetworkConnected;
	}

void CS60MapsAppUi::StartNetworkConnection()
	{
#ifdef __WINSCW__
	// Disable asking access point on emulator (always connect to winsock)
	TCommDbConnPref connPref;
	connPref.SetIapId(0);
	connPref.SetDialogPreference(ECommDbDialogPrefDoNotPrompt);
	if (iConn.Start(connPref) == KErrNone)
#else
	//User::LeaveIfError(iConn.Start());
	if (iConn.Start() == KErrNone)
#endif
		{
		iIsNetworkConnected = ETrue;
		}
	/*else
		{
		iIsOfflineMode = ETrue;
		}*/
	}

TInt CS60MapsAppUi::GetSessionBytesTransferred(TBytesCount &aBytesRecieved, TBytesCount &aBytesSent) const
	{
	// fixme: also takes into account traffic from other applications via the same connection
	
	TPckg<TUint> sentBytesPckg(0);
	TPckg<TUint> recievedBytesPckg(0);
	TRequestStatus status;
	
	(const_cast<CS60MapsAppUi*>(this))->iConn.DataTransferredRequest(sentBytesPckg, recievedBytesPckg, status);
	User::WaitForRequest(status);
	if (status.Int() == KErrNone)
		{
		aBytesRecieved = recievedBytesPckg();
		aBytesSent = sentBytesPckg();
		}
	else // error
		{
		aBytesRecieved = 0;
		aBytesSent = 0;
		}
	return status.Int();
	}

TInt CS60MapsAppUi::GetTotalBytesTransferred(TBytesCount &aBytesRecieved, TBytesCount &aBytesSent) const
	{
	TInt r = GetSessionBytesTransferred(aBytesRecieved, aBytesSent);
	if (r == KErrNone)
		{
		aBytesRecieved += iSettings->iTotalBytesRecieved;
		aBytesSent += iSettings->iTotalBytesSent;
		}
	else // error
		{
		aBytesRecieved	= /*0*/ iSettings->iTotalBytesRecieved;
		aBytesSent		= /*0*/ iSettings->iTotalBytesSent;
		}
	return r;
	}

TBool CS60MapsAppUi::LandmarkDbIsNotEmptyL()
	{	
	User::LeaveIfNull(iLandmarksDb);
	CPosLmItemIterator* landmarkIterator = LandmarkDb()->LandmarkIteratorL();
	User::LeaveIfNull(landmarkIterator);
	CleanupStack::PushL(landmarkIterator);
	TBool res = landmarkIterator->NumOfItemsL() > 0;
	CleanupStack::PopAndDestroy(/*landmarkIterator*/);
	
	return res;
	}

TBool CS60MapsAppUi::LandmarkDbIsNotEmpty()
	{
	TBool res;
	TRAPD(r, res = LandmarkDbIsNotEmptyL());
	if (KErrNone != r)
		{
		return EFalse;
		}
	
	return res;
	}

// End of File

