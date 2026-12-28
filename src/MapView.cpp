/*
 * MapView.cpp
 *
 *  Created on: 07.03.2021
 *      Author: artem78
 */

#include "MapView.h"
#include "S60Maps.hrh"
#include "S60Maps.pan"
#include <S60Maps_0xED689B88.rsg>
#include "S60MapsAppUi.h"
#include "S60MapsApplication.h"
#include <e32cmn.h>
#include <avkon.hrh>
#include "GitInfo.h"
#include <aknmessagequerydialog.h>
#include <epos_cposlandmarksearch.h>
#include <aknselectionlist.h>
#include <aknquerydialog.h>
#include <aknnotewrappers.h>

// CMapView

const TInt CMapView::KSetTileProviderCommandBaseId = 0x6500;

CMapView::CMapView()
	{
	}

CMapView::~CMapView()
	{
	delete iElevation;
	delete iRouting;
	delete iUpdChecker;
	delete iSearch;
	delete iMapControl;
	}

CMapView* CMapView::NewLC()
	{
	CMapView* self = new (ELeave) CMapView();
	CleanupStack::PushL(self);
	self->ConstructL();
	return self;
	}

CMapView* CMapView::NewL()
	{
	CMapView* self = CMapView::NewLC();
	CleanupStack::Pop(); // self;
	return self;
	}

void CMapView::ConstructL()
	{
	CAknView::BaseConstructL(R_MAP_VIEW);
	
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	/*const*/ CSettings* settings = appUi->Settings();
	
	// Set initial map position
	TCoordinate position = TCoordinate(settings->GetLat(), settings->GetLon());
	TZoom zoom = settings->GetZoom();
	
	// Initialize control
	iMapControl = CMapControl::NewL(ClientRect(), position, zoom, appUi->TileProvider());
	iMapControl->MakeVisible(EFalse); // Will be shown later after settings will be loaded in CS60MapsAppUi::RestoreL
	
	// Make fullscreen
	//StatusPane()->MakeVisible(EFalse);
	//Cba()->MakeVisible(EFalse);
	iMapControl->SetRect(AppUi()/*iAvkonAppUi*/->ApplicationRect()); // Need to resize the view to fullscreen*/
	
	iMapControl->SetFollowUser(ETrue);
	
	// Initialize search
	iSearch = CSearch::NewL(this);
	
	iRouting = CRouting::NewL(this);
	
	iElevation = CElevation::NewL(this);
	}

TUid CMapView::Id() const
	{
	return TUid::Uid(EMapViewId);
	}

void CMapView::DoActivateL(const TVwsViewId& /*aPrevViewId*/,
			TUid /*aCustomMessageId*/,
			const TDesC8& /*aCustomMessage*/)
	{
	//if (iMapControl)
		AppUi()->AddToStackL(iMapControl);

	StatusPane()->MakeVisible(EFalse);
	//Cba()->MakeVisible(EFalse);
	iMapControl->MakeVisible(ETrue);
	}

void CMapView::DoDeactivate()
	{
	/*if (iMapControl)
		{
		//if (IsControlOnStack(iMapControl))*/
			AppUi()->RemoveFromStack(iMapControl);
		/*delete iMapControl;
		iMapControl = NULL;
		}*/

	const TUid KAknSgcClientStaticId = { 0x101f7674 }; // Defined in Symbian`s private sources
	TBool isGoingToExit = !CCoeEnv::Static(KAknSgcClientStaticId);
	DEBUG(_L("isGoingToExit=%d"), isGoingToExit);
	if (!isGoingToExit) // Otherwise KERN-EXEC 3 will be thrown on next line
		{
		StatusPane()->MakeVisible(ETrue); // Restore hidden status pane
		}
	//Cba()->MakeVisible(ETrue);
	iMapControl->MakeVisible(EFalse);
	}

void CMapView::HandleCommandL(TInt aCommand)
	{
	// Process tile provider change
	if (aCommand >= TileProviderIdxToCommandId(0) and aCommand <= TileProviderIdxToCommandId(KLastTileProviderIdx))
		{
		HandleTileProviderChangeL(CommandIdToTileProviderIdx(aCommand));
		return;
		}
	
	
	// Process other commands	
	switch (aCommand)
		{
		case EFindMe:
			HandleFindMeL();
			break;	
			
		case ETilesCacheStats:
			HandleTilesCacheStatsL();
			break;
			
		case EResetTilesCache:
			HandleTilesCacheResetL();
			break;
			
#ifdef _HELP_AVAILABLE_
		case EHelp:
			HandleHelpL();
			break;
#endif
			
		case EAbout:
			HandleAboutL();
			break;
			
		case EToggleLandmarksVisibility:
			HandleToggleLandmarksVisibility();
			break;

		case ECreateLandmark:
			HandleCreateLandmarkL();
			break;

		case ERenameLandmark:
			HandleRenameLandmarkL();
			break;

		case ECreateOrRenameLandmark:
			HandleCreateOrRenameLandmarkL();
			break;

		case EDeleteLandmark:
			HandleDeleteLandmarkL();
			break;
			
		case EGoto:
			// no any action required
			break;

		case EGotoLandmark:
			HandleGotoLandmarkL();
			break;

		case EGotoCoordinate:
			HandleGotoCoordinateL();
			break;
			
		case ESettings:
			HandleSettingsL();
			break;
			
		case EReloadVisibleArea:
			HandleReloadVisibleAreaL();
			break;
			
		case ESearch:
			HandleSearchL();
			break;
			
		case ETrafficCounter:
			HandleTrafficCounterL();
			break;
			
		case EClearSearchResults:
			HandleClearSearchResultsL();
			break;
			
		case EShowHotkeys:
			{
			HandleShowControlsDlgL();
			break;
			}

		case ECheckUpdates:
			{
			HandleCheckUpdatesL();
			break;
			}
			
		case EShowDataLicences:
			{
			HandleShowDataLicencesL();
			break;
			}
			
		case EShowSearchResultList:
			{
			HandleShowSearchResListL();
			break;
			}
			
		case ERouteSetSource:
			{
			HandleRouteSetSourceL();
			break;
			}
			
		case ERouteSetDestination:
			{
			HandleRouteSetDestinationL();
			break;
			}
			
		case ERouteClear:
			{
			HandleRouteClearL();
			break;
			}
			
		case ERouteShowDetails:
			{
			HandleRouteShowDetailsL();
			break;
			}
			
		case ERouteReverse:
			{
			HandleRouteReverseL();
			break;
			}
			
		case EGetElevation:
			{
			HandleGetElevationL();
			break;
			}
			
		default:
			// Let the AppUi handle unknown for view commands
			AppUi()->HandleCommandL(aCommand);
			break;
		}
	}

void CMapView::DynInitMenuPaneL(TInt aMenuID, CEikMenuPane* aMenuPane)
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	
	switch (aMenuID)
		{
		case R_MENU:
			{
				//aMenuPane->SetItemButtonState(EFindMe,
				//		iAppView->IsFollowingUser() ? EEikMenuItemSymbolOn : EEikMenuItemSymbolIndeterminate
				//);
				aMenuPane->SetItemDimmed(EFindMe, !appUi->IsPositioningAvailableAndEnabled() || MapControl()->IsFollowingUser());
				
				TBool isVisible = iSearch->HasResults();
				aMenuPane->SetItemDimmed(EClearSearchResults, !isVisible);
				aMenuPane->SetItemDimmed(EShowSearchResultList, !isVisible);
				
				// symbian 9.1 fix: prevent display empty "go to" when "go to/landmark" is hidden
				//#if defined(__S60_30__)
				#if !defined(SYMBIAN_FLEXIBLE_ALARM) // symbian 9.1
					aMenuPane->SetItemDimmed(EGoto, not appUi->LandmarkDbIsNotEmpty());
				#endif
				
				break;
			}
			
		case R_SUBMENU_GOTO:
			{
			// hides "go to/landmark" if landmarks DB is empty
			aMenuPane->SetItemDimmed(EGotoLandmark, not appUi->LandmarkDbIsNotEmpty());
			
			break;
			}
			
		case R_SUBMENU_TILE_PROVIDERS:
			{
			// Fill list of available tiles services in menu
					
			for (TInt idx = 0; idx < appUi->AvailableTileProviders().Count(); idx++)
				{
				TInt commandId = TileProviderIdxToCommandId(idx);
				
				CEikMenuPaneItem::SData menuItem;
				menuItem.iCommandId = commandId;
				menuItem.iCascadeId = 0;
				menuItem.iFlags = EEikMenuItemCheckBox;
				menuItem.iText.Copy(appUi->AvailableTileProviders()[idx]->iTitle);
				menuItem.iExtraText.Zero();
				aMenuPane->AddMenuItemL(menuItem);
				aMenuPane->SetItemButtonState(commandId,
						/*commandId == selectedTileProviderCommId*/
						appUi->AvailableTileProviders()[idx] == appUi->TileProvider() ?
								EEikMenuItemSymbolOn : EEikMenuItemSymbolIndeterminate);				
				}
			
			break;
			}
			
		case R_SUBMENU_LANDMARKS:
			{
			aMenuPane->SetItemButtonState(EToggleLandmarksVisibility,
					appUi->Settings()->GetLandmarksVisibility() ? EEikMenuItemSymbolOn : EEikMenuItemSymbolIndeterminate
			);
			CPosLandmark* nearestLandmark = GetNearestLandmarkAroundTheCenterL();
			TBool isDisplayEditOrDeleteLandmark = appUi->Settings()->GetLandmarksVisibility() && nearestLandmark;
			delete nearestLandmark;
			aMenuPane->SetItemDimmed(ERenameLandmark, !isDisplayEditOrDeleteLandmark);
			aMenuPane->SetItemDimmed(EDeleteLandmark, !isDisplayEditOrDeleteLandmark);
			
			break;
			}
			
		case R_SUBMENU_ROUTE:
			{
			TBool isVisible = Routing()->IsRouteBuilt();
			aMenuPane->SetItemDimmed(ERouteClear, not isVisible);
			aMenuPane->SetItemDimmed(ERouteShowDetails, not isVisible);
			
			isVisible = Routing()->HasSource() and Routing()->HasDestination();
			aMenuPane->SetItemDimmed(ERouteReverse, not isVisible);
			
			break;
			}
			
		/*default:
			{
			AppUi()->DynInitMenuPaneL(aMenuID, aMenuPane);
			
			break;
			}*/
		}
	}

void CMapView::HandleFindMeL()
	{
	iMapControl->SetFollowUser(ETrue);
	}

void CMapView::HandleTileProviderChangeL(TInt aTileProviderIdx)
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	TTileProvider* tileProvider = appUi->AvailableTileProviders()[aTileProviderIdx];
	appUi->SetTileProvider(tileProvider);
	iMapControl->SetTileProviderL(tileProvider);	
	}

void CMapView::HandleTilesCacheStatsL()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	CS60MapsApplication* app = static_cast<CS60MapsApplication *>(appUi->Application());
	RFs fs = iEikonEnv->FsSession();
	
	// Prepare information text
	RBuf msg;
	msg.CreateL(2048);
	msg.CleanupClosePushL();
	
	TInt filesTotal = 0, bytesTotal = 0;
	
	TFileName baseCacheDir;
	app->CacheDir(baseCacheDir);
	
	CDir* cacheSubDirs = NULL;
	TInt r = fs.GetDir(baseCacheDir, KEntryAttDir, ESortByName, cacheSubDirs);
	if (r == KErrNone && cacheSubDirs != NULL)
		{
		for (TInt i = 0; i < cacheSubDirs->Count(); i++)
			{
			const TEntry &cacheSubDir = (*cacheSubDirs)[i];
			
			// Seems that KEntryAttDir doesn`t work
			if (!cacheSubDir.IsDir())
				continue;
			
			TDirStats dirStats;
			RBuf subDirFullPath;
			subDirFullPath.Create(KMaxFileName);
			subDirFullPath.Copy(baseCacheDir);
			TParsePtr parser(subDirFullPath);
			parser.AddDir(cacheSubDir.iName);
			r = FileUtils::DirectoryStats(fs, parser.FullName(), dirStats);
			subDirFullPath.Close();
			if (r != KErrNone)
				{ // Something went wrong
				dirStats.iFilesCount = 0;
				dirStats.iSize = 0;
				}
			
			filesTotal += dirStats.iFilesCount;
			bytesTotal += dirStats.iSize;
			
			TBuf<16> sizeBuff;
			FileUtils::FileSizeToReadableString(dirStats.iSize, sizeBuff);
			
			TPtrC itemName(cacheSubDir.iName);
			for (TInt providerIdx = 0; providerIdx < appUi->AvailableTileProviders().Count(); providerIdx++)
				{
				if (appUi->AvailableTileProviders()[providerIdx]->iId == cacheSubDir.iName)
					{
					itemName.Set(appUi->AvailableTileProviders()[providerIdx]->iTitle);
					break;
					}
				}
			
			TBuf<64> buf;
			iEikonEnv->Format128(buf, R_STATS_LINE, &itemName, dirStats.iFilesCount, &sizeBuff);
			msg.Append(buf);
			msg.Append('\n');
			}
		
		delete cacheSubDirs;
		}
	
	msg.Append(_L("------------\n"));
	TBuf<16> totalSizeBuff;
	FileUtils::FileSizeToReadableString(bytesTotal, totalSizeBuff);
	TBuf<64> buf;
	iEikonEnv->Format128(buf, R_STATS_TOTAL, filesTotal, &totalSizeBuff);
	msg.Append(buf);
	
	
	
	// Show information
	CAknMessageQueryDialog* dlg = new (ELeave) CAknMessageQueryDialog();
	dlg->PrepareLC(R_QUERY_DIALOG);
	HBufC* title = iEikonEnv->AllocReadResourceLC(R_MAP_CACHE_STATS_DIALOG_TITLE);
	dlg->QueryHeading()->SetTextL(*title);
	CleanupStack::PopAndDestroy(title);
	dlg->SetMessageTextL(msg);
	//CleanupStack::PopAndDestroy(&msg);
	dlg->RunLD();
	
	CleanupStack::PopAndDestroy(&msg);
	//CleanupStack::PopAndDestroy(/*3*/2, &msg);
	}

void CMapView::HandleTilesCacheResetL()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	
	/*CAknQueryDialog* dlg = CAknQueryDialog::NewL();
	dlg->PrepareLC(R_CONFIRM_DIALOG);
	HBufC* msg = iEikonEnv->AllocReadResourceLC(R_CONFIRM_RESET_TILES_CACHE_DIALOG_TEXT);
	dlg->SetPromptL(*msg);
	CleanupStack::PopAndDestroy(); //msg
	TInt res = dlg->RunLD();
	if (res == EAknSoftkeyYes)
		{
		CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
		appUi->ClearTilesCacheL();
		}*/

	
	const TInt KGranularity = 10;
	
	TInt openedItem = 0;
	CDesCArrayFlat* arrayOfItems = new (ELeave) CDesCArrayFlat(KGranularity);
	CleanupStack::PushL(arrayOfItems);
	
	CArrayFix<TInt> *selectedItems = new (ELeave) CArrayFixFlat<TInt>(KGranularity);
	CleanupStack::PushL(selectedItems);
	
	for (TInt providerIdx = 0; providerIdx < appUi->AvailableTileProviders().Count(); providerIdx++)
		{
		TBuf<64> buf;
		buf.Append('\t');
		buf.Append(appUi->AvailableTileProviders()[providerIdx]->iTitle);
		arrayOfItems->AppendL(buf);
		
		//selectedItems->AppendL(providerIdx); // not works
		// todo: mark all items when dialog shown
		}
	
	CAknMarkableListDialog *dialog = CAknMarkableListDialog::NewL(openedItem, selectedItems, arrayOfItems,
			R_PROVIDER_MULTISELECT_DIALOG_MENUBAR);
	
	appUi->ShowStatusPaneAndHideMapControlL(/*R_TILE_PROVIDERS_TITLE*/);
	TInt result = dialog->ExecuteLD(R_PROVIDER_MULTISELECT_DIALOG);
	appUi->HideStatusPaneAndShowMapControlL();
	if (result and selectedItems->Count())
		{
		CArrayFix<TTileProvider>* selectedTileProviders = new (ELeave) CArrayFixFlat<TTileProvider>(KGranularity);
		CleanupStack::PushL(selectedTileProviders);
		for (TInt i = 0; i < selectedItems->Count(); i++)
			{
			TInt selIdx = selectedItems->At(i);
			selectedTileProviders->AppendL(*appUi->AvailableTileProviders()[selIdx]);
			}
		appUi->ClearTilesCacheL(selectedTileProviders);
		CleanupStack::PopAndDestroy(selectedTileProviders);
		}

	CleanupStack::PopAndDestroy(2, arrayOfItems);
	}

#ifdef _HELP_AVAILABLE_
void CMapView::HandleHelpL()
	{
	CArrayFix<TCoeHelpContext>* buf = CCoeAppUi::AppHelpContextL();
	HlpLauncher::LaunchHelpApplicationL(iEikonEnv->WsSession(), buf);
	}
#endif

void CMapView::HandleAboutL()
	{
	_LIT(KAuthor,	"artem78 (megabyte1024@ya.ru)");
	_LIT(KWebSite,	"<AknMessageQuery Link>https://github.com/artem78/s60-maps</AknMessageQuery Link>");
	_LIT(KThanksTo,	"baranovskiykonstantin, Symbian9, Men770, fizolas, bent, rewyuto, bovirus");
	
	CAknMessageQueryDialog* dlg = new (ELeave) CAknMessageQueryDialog();
	dlg->PrepareLC(R_QUERY_DIALOG);
	dlg->QueryHeading()->SetTextL(KProgramName());
	
	RBuf msg;
	msg.CreateL(2048);
	msg.CleanupClosePushL();
	TBuf<32> /*TVersionName*/ version;
	static_cast<TVersionEx>(KProgramVersion).Name(version);
#ifdef _DEBUG
	_LIT(KDebug, "DEBUG");
	version.Append(' ');
	version.Append(KDebug);
#endif
	TBuf<64> gitInfo;
	_LIT(KFmt,"%S (%S)");
	gitInfo.Format(KFmt, &KGITLongVersion, &KGITBranch);
	
	// Build date and time
	_LIT(KBuildDateTime, ""__DATE__"  "__TIME__);
	
	iEikonEnv->Format128/*256*/(msg, R_ABOUT_DIALOG_TEXT, &version, &KBuildDateTime,
			&gitInfo, &KAuthor, &KWebSite, &KThanksTo);	
	
	dlg->SetMessageTextL(msg);
	CleanupStack::PopAndDestroy(&msg);
	dlg->RunLD();
	}

void CMapView::HandleShowDataLicencesL()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	
	HBufC* dataLicences = iEikonEnv->AllocReadResourceLC(R_DATA_LICENCES);
	HBufC* layerFmt = iEikonEnv->AllocReadResourceLC(R_LAYER_FMT);
	HBufC* searchApi = iEikonEnv->AllocReadResourceLC(R_SEARCH_API);
	HBufC* routingApi = iEikonEnv->AllocReadResourceLC(R_ROUTING_API);
	HBufC* elevationApi = iEikonEnv->AllocReadResourceLC(R_ELEVATION_API);
	
	_LIT(KCopyrightLineFmt, "%S \u2014 (c) %S\r\n<AknMessageQuery Link>%S</AknMessageQuery Link>");
	
	const TInt KGranularity = 10;
	CDesCArray* lines = new (ELeave) CDesCArrayFlat(KGranularity);
	CleanupStack::PushL(lines);
	
	RBuf line;
	line.CreateL(512);
	CleanupClosePushL(line);

	
	// Tile providers (map layers)
	for (TInt i = 0; i < appUi->AvailableTileProviders().Count(); i++)
		{
		TTileProvider* provider = appUi->AvailableTileProviders()[i];
		TBuf<64> layerName;
		layerName.Format(*layerFmt, &provider->iTitle);
		line.Format(KCopyrightLineFmt, &layerName,
				&provider->iCopyrightText, &provider->iCopyrightUrl);
		lines->AppendL(line);
		}
	
	
	// Search
	_LIT(KNominatim, "Nominatim");
	_LIT(KNominatimUrl, "https://nominatim.openstreetmap.org");
	line.Format(KCopyrightLineFmt, &(*searchApi), &KNominatim, &KNominatimUrl);
	lines->AppendL(line);
	
	
	// Routing
	_LIT(KOrs, "Openrouteservice");
	_LIT(KOrsUrl, "https://openrouteservice.org/");
	line.Format(KCopyrightLineFmt, &(*routingApi), &KOrs, &KOrsUrl);
	lines->AppendL(line);
	
	
	// Elevation
	_LIT(KOpenEle, "Open-Elevation");
	_LIT(KOpenEleUrl, "https://open-elevation.com/");
	line.Format(KCopyrightLineFmt, &(*elevationApi), &KOpenEle, &KOpenEleUrl);
	lines->AppendL(line);
	
	
	RBuf msg;
	msg.CreateL(8 * 1024); // should be enough
	msg.CleanupClosePushL();
	
	_LIT(KEmptyLine, "\r\n\r\n");
	for (TInt i = 0; i < lines->Count(); i++)
		{
		const TBool isLastLine = i == (lines->Count() - 1);
		
		msg.Append((*lines)[i]);
		
		if (not isLastLine)
			{
			msg.Append(KEmptyLine);
			}
		}
	
	
	// Prepare and show dialog
	CAknMessageQueryDialog* dlg = new (ELeave) CAknMessageQueryDialog();
	CleanupStack::PushL(dlg);
	dlg->PrepareLC(R_QUERY_DIALOG);
	dlg->QueryHeading()->SetTextL(*dataLicences);
	dlg->SetMessageTextL(msg);
	CleanupStack::Pop(dlg);
	dlg->RunLD();
	

	CleanupStack::PopAndDestroy(8, dataLicences);
	}
	
void CMapView::HandleToggleLandmarksVisibility()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	appUi->Settings()->SetLandmarksVisibility(!appUi->Settings()->GetLandmarksVisibility());
	}

void CMapView::HandleCreateLandmarkL()
	{
	_LIT(KDefaultLandmarkName, "Landmark");
	#define KLandmarkCategoryName KProgramName
	
	RBuf landmarkName;
	landmarkName.CreateL(KPosLmMaxTextFieldLength);
	CleanupClosePushL(landmarkName);
	landmarkName.Copy(KDefaultLandmarkName);
	
	// Create landmark
	CPosLandmark* newLandmark = CPosLandmark::NewLC();
	TLocality pos = TLocality(MapControl()->GetCenterCoordinate(), KNaN, KNaN);
	newLandmark->SetPositionL(pos);
	// Ask landmark name
	CAknTextQueryDialog* dlg = new (ELeave) CAknTextQueryDialog(landmarkName);
	dlg->SetMaxLength(KPosLmMaxTextFieldLength);
	//dlg->SetTitleL(R_CREATE_LANDMARK_DLG_TITLE); // doesn't work
	HBufC* title = iEikonEnv->AllocReadResourceLC(R_CREATE_LANDMARK_DLG_TITLE);
	dlg->SetPromptL(*title);
	if (dlg->ExecuteLD(R_LANDMARK_NAME_INPUT_QUERY) == EAknSoftkeyOk)
		{
		// Set landmark name
		newLandmark->SetLandmarkNameL(landmarkName);
		
		// Set landmark category
		CPosLandmarkDatabase* landmarkDb = static_cast<CS60MapsAppUi*>(AppUi())->LandmarkDb();
		CPosLmCategoryManager* catMgr = CPosLmCategoryManager::NewL(*landmarkDb);
		CleanupStack::PushL(catMgr);
		TPosLmItemId catId = catMgr->GetCategoryL(KLandmarkCategoryName);
		if (catId == KPosLmNullItemId)
			{ // If category didn`t found, create it
			CPosLandmarkCategory* category = CPosLandmarkCategory::NewLC();
			category->SetCategoryNameL(KLandmarkCategoryName);
			catId = catMgr->AddCategoryL(*category);	
			CleanupStack::PopAndDestroy(category);
			}
		newLandmark->AddCategoryL(catId);
		
		// Save landmark to DB
		landmarkDb->AddLandmarkL(*newLandmark);
		MapControl()->NotifyLandmarksUpdated();
		MapControl()->DrawDeferred();
		
		CleanupStack::PopAndDestroy(catMgr);
		}

	CleanupStack::PopAndDestroy(3, &landmarkName);
	}

void CMapView::HandleRenameLandmarkL()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	
	if (!appUi->Settings()->GetLandmarksVisibility())
		return;
	
	CPosLandmark* landmark = GetNearestLandmarkAroundTheCenterL(EFalse);
	if (!landmark)
		return; // Nothing to do
	CleanupStack::PushL(landmark);
	
	RBuf landmarkName;
	landmarkName.CreateL(KPosLmMaxTextFieldLength);
	CleanupClosePushL(landmarkName);
	
	TPtrC oldLandmarkName;
	landmark->GetLandmarkName(oldLandmarkName);
	landmarkName.Copy(oldLandmarkName);
	
	// Ask landmark new name
	CAknTextQueryDialog* dlg = new (ELeave) CAknTextQueryDialog(landmarkName);
	dlg->SetMaxLength(KPosLmMaxTextFieldLength);
	//dlg->SetTitleL(R_EDIT_LANDMARK_DLG_TITLE); // doesn't work
	HBufC* title = iEikonEnv->AllocReadResourceLC(R_EDIT_LANDMARK_DLG_TITLE);
	dlg->SetPromptL(*title);
	if (dlg->ExecuteLD(R_LANDMARK_NAME_INPUT_QUERY) == EAknSoftkeyOk)
		{
		// Update landmark in DB	
		landmark->SetLandmarkNameL(landmarkName);
		appUi->LandmarkDb()->UpdateLandmarkL(*landmark);
		MapControl()->NotifyLandmarksUpdated();
		MapControl()->DrawDeferred();
		}
	
	CleanupStack::PopAndDestroy(3, landmark);
	}

void CMapView::HandleCreateOrRenameLandmarkL()
	{
	CPosLandmark* landmark = GetNearestLandmarkAroundTheCenterL(ETrue);
	if (landmark /*&& iSettings->GetLandmarksVisibility()*/)
		{
		delete landmark;
		HandleRenameLandmarkL();
		}
	else
		{
		HandleCreateLandmarkL();
		}
	}

void CMapView::HandleDeleteLandmarkL()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	
	if (!appUi->Settings()->GetLandmarksVisibility())
		return;
	
	CPosLandmark* landmark = GetNearestLandmarkAroundTheCenterL(ETrue);
	if (!landmark)
		return;
	CleanupStack::PushL(landmark);
	
	// Ask for confirmation
	TPtrC landmarkName;
	landmark->GetLandmarkName(landmarkName);
	RBuf msg;
	msg.CreateL(landmarkName.Length() + 100);
	CleanupClosePushL(msg);
	iEikonEnv->Format128(msg, R_CONFIRM_LANDMARK_DELETION, &landmarkName);
	CAknQueryDialog* dlg = CAknQueryDialog::NewL();
	dlg->PrepareLC(R_CONFIRM_DIALOG);
	dlg->SetPromptL(msg);
	if (dlg->RunLD() == EAknSoftkeyYes)
		{
		// Remove landmark from DB
		appUi->LandmarkDb()->RemoveLandmarkL(landmark->LandmarkId());
		MapControl()->NotifyLandmarksUpdated();
		MapControl()->DrawDeferred();
		}
	
	CleanupStack::PopAndDestroy(2, landmark);
	}

void CMapView::HandleGotoLandmarkL()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	const TInt KGranularity = 50;
	CDesCArraySeg* lmNameArray = new (ELeave) CDesCArraySeg(KGranularity);
	CleanupStack::PushL(lmNameArray);
	CArrayFixFlat<TPosLmItemId>* lmIdArray = new (ELeave) CArrayFixFlat<TPosLmItemId>(KGranularity);
	CleanupStack::PushL(lmIdArray);
	CPosLmItemIterator* lmIterator = appUi->LandmarkDb()->LandmarkIteratorL();
	CleanupStack::PushL(lmIterator);

	TPosLmItemId lmId;
	lmId = lmIterator->NextL();
	while (lmId != KPosLmNullItemId)
		{
		CPosLandmark* lm = appUi->LandmarkDb()->ReadPartialLandmarkLC(lmId);
		//if (lm->IsPositionFieldAvailable())
		TLocality pos;
		if (lm->GetPosition(pos) == KErrNone && !Math::IsNaN(pos.Latitude())
				&& !Math::IsNaN(pos.Longitude()))
			{ // Process landmarks only with position
			TPtrC lmName;
			lm->GetLandmarkName(lmName);
			TBuf<KPosLmMaxTextFieldLength + 1> buf;
			buf.Append('\t');
			buf.Append(lmName);
			lmNameArray->AppendL(buf);
			lmIdArray->AppendL(lmId);
			}
		CleanupStack::PopAndDestroy(lm);
		lmId = lmIterator->NextL();
		}

	TInt chosenItem;
	CAknSelectionListDialog* dlg = CAknSelectionListDialog::NewL(chosenItem, lmNameArray, R_LANDMARKS_QUERY_DIALOG_MENUBAR);
	appUi->ShowStatusPaneAndHideMapControlL(R_LANDMARKS);
	TInt answer = dlg->ExecuteLD(R_LANDMARKS_QUERY_DIALOG);
	appUi->HideStatusPaneAndShowMapControlL();
	
	if (EAknSoftkeyOk == answer) 
		{
		CPosLandmark* lm = appUi->LandmarkDb()->ReadLandmarkLC(lmIdArray->At(chosenItem));
		TLocality pos;
		lm->GetPosition(pos);
		MapControl()->SetFollowUser(EFalse);
		MapControl()->MoveAndZoomIn(pos);
		CleanupStack::PopAndDestroy(lm);
		}

	CleanupStack::PopAndDestroy(3, lmNameArray);
	}

void CMapView::HandleGotoCoordinateL()
	{
//#if defined(__S60_30__)
#if !defined(SYMBIAN_FLEXIBLE_ALARM) // symbian 9.1
	// todo: make this
#else // symbian >= 9.2
	TCoordinate coord = MapControl()->GetCenterCoordinate();
	TPosition pos;
	pos.SetCoordinate(coord.Latitude(), coord.Longitude());
	CAknMultiLineDataQueryDialog* dlg=CAknMultiLineDataQueryDialog::NewL(pos);
	if(dlg->ExecuteLD(R_LOCATION_QUERY_DIALOG) == EAknSoftkeyOk)
		{
		coord.SetCoordinate(pos.Latitude(), pos.Longitude());
		MapControl()->SetFollowUser(EFalse);
		MapControl()->MoveAndZoomIn(coord);
		}
#endif
	}

CPosLandmark* CMapView::GetNearestLandmarkAroundTheCenterL(TBool aPartial)
	{
	const TInt KMaxDistanceInPixels = 25;
	
	TCoordinate center = MapControl()->GetCenterCoordinate();
	TReal32 maxDistance /* in meters */, unused;
	MapMath::PixelsToMeters(center.Latitude(), MapControl()->GetZoom(),
			KMaxDistanceInPixels, maxDistance, unused);
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	return appUi->GetNearestLandmarkL(center, aPartial, maxDistance);
	}

void CMapView::HandleSettingsL()
	{
	//TVwsViewId viewId = TVwsViewId(KUidS60MapsApp, TUid::Uid(ESettingsViewId));
	//AppUi()->ActivateViewL(viewId);
	//AppUi()->ActivateViewL(iSettingsView->ViewId());
	AppUi()->ActivateLocalViewL(TUid::Uid(ESettingsViewId));
	}

void CMapView::HandleReloadVisibleAreaL()
	{
	iMapControl->ReloadVisibleAreaL();
	}

void CMapView::HandleSearchL()
	{
	DEBUG(_L("begin"));
	
	//Reset search object if previously used
	iSearch->ClearResults();
	
	TBounds bounds;
	iMapControl->Bounds(bounds);
	iSearch->SetPreferredBounds(bounds);
	iSearch->StartNewSearchL();
	
	DEBUG(_L("end"));
	}

void CMapView::OnSearchResultChosen(const TSearchResultItem &aResultData)
	{
	MapControl()->SetFollowUser(EFalse);
	MapControl()->MoveAndZoomToBounds(aResultData.iBounds);
	
	//delete iSearch;
	//iSearch = NULL;
	}

void CMapView::OnSearchDlgClosed/*L*/()
	{
	TBounds maxBounds;
	if (iSearch->AllResultsBounds(maxBounds))
		{
		MapControl()->SetFollowUser(EFalse);
		MapControl()->MoveAndZoomToBounds(maxBounds);
		}
	}

void CMapView::HandleTrafficCounterL()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
		
	HBufC* title = iEikonEnv->AllocReadResourceLC(R_TRAFFIC_COUNTER);
	HBufC* msgFmt = iEikonEnv->AllocReadResourceLC(R_TRAFFIC_COUNTER_DLG_MSG_FMT);
	
	TBytesCount sessionBytesRecieved(0);
	TBytesCount sessionBytesSent(0);
	TBytesCount totalBytesRecieved(0);
	TBytesCount totalBytesSent(0);
	appUi->GetSessionBytesTransferred(sessionBytesRecieved, sessionBytesSent);
	appUi->GetTotalBytesTransferred(totalBytesRecieved, totalBytesSent);
	TBuf<16> sessSentStr, sessRecievedStr, totalSentStr, totalRecievedStr;
	FileUtils::FileSizeToReadableString(sessionBytesSent,		sessSentStr);
	FileUtils::FileSizeToReadableString(sessionBytesRecieved,	sessRecievedStr);
	FileUtils::FileSizeToReadableString(totalBytesSent,		totalSentStr);
	FileUtils::FileSizeToReadableString(totalBytesRecieved,	totalRecievedStr);
	
	RBuf msg;
	msg.CreateL(512);
	msg.CleanupClosePushL();
	msg.Format(*msgFmt, &sessRecievedStr, &sessSentStr, &totalRecievedStr, &totalSentStr);
	
	CAknMessageQueryDialog* dlg = new (ELeave) CAknMessageQueryDialog();
	CleanupStack::PushL(dlg);
	dlg->PrepareLC(R_QUERY_DIALOG);
	dlg->QueryHeading()->SetTextL(*title);
	dlg->SetMessageTextL(msg);
	CleanupStack::Pop(dlg);
	dlg->RunLD();
	
	CleanupStack::PopAndDestroy(3, title);
	}

void CMapView::HandleClearSearchResultsL()
	{
	iSearch->ClearResults();
	}

void CMapView::HandleShowControlsDlgL()
	{
	HBufC* title = iEikonEnv->AllocReadResourceLC(R_CONTROLS);
	HBufC* msg = iEikonEnv->AllocReadResourceLC(R_CONTROLS_DLG_TEXT);
	CAknMessageQueryDialog* dlg = new (ELeave) CAknMessageQueryDialog();
	CleanupStack::PushL(dlg);
	dlg->PrepareLC(R_QUERY_DIALOG);
	dlg->QueryHeading()->SetTextL(*title);
	dlg->SetMessageTextL(*msg);
	CleanupStack::Pop(dlg);
	dlg->RunLD();
	CleanupStack::PopAndDestroy(2, title);
	}

void CMapView::CheckForUpdatesL(TBool aShowDlgOnlyIfUpdateFound)
	{
	delete iUpdChecker; // delete previous instance
	
	iSupressNoUpdatesMsg = aShowDlgOnlyIfUpdateFound;
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	appUi->Settings()->iLastUpdateCheck.HomeTime();
	
	iUpdChecker = CUpdateChecker::NewL(this);
	iUpdChecker->LoadDataL();
	}

void CMapView::HandleCheckUpdatesL()
	{
	CheckForUpdatesL(EFalse);
	}

void CMapView::OnUpdateCheckSuccessL(const TVersionEx& aLatestVersion, const /*TTime&*/ TDesC& aDateTime, 
		const TDesC& aDescription, const TDesC& aDownloadUrl)
	{
	TBool isUpdateAvailable = aLatestVersion > static_cast<TVersionEx>(KProgramVersion);
	
	if (isUpdateAvailable)
		{
		HBufC* msgFmt = iEikonEnv->AllocReadResourceLC(R_UPDATE_CHECK_SUCCESS_MSG);
		
		RBuf msg;
		msg.CreateL(2048);
		CleanupClosePushL(msg);
		
		TVersionName availableVer;
		aLatestVersion.Name(availableVer);
		
		TPtrC dateOnly(aDateTime.Left(10));
		
		TVersionName curVer;
		static_cast<TVersionEx>(KProgramVersion).Name(curVer);
		
		msg.Format(*msgFmt, &availableVer, &dateOnly, &curVer);
		msg.Append('\r');
		msg.Append('\n');
		msg.Append('\r');
		msg.Append('\n');
		msg.Append(aDescription);
		
		//HBufC* title = iEikonEnv->AllocReadResourceLC(R_...);
		CAknMessageQueryDialog* dlg = new (ELeave) CAknMessageQueryDialog();
		CleanupStack::PushL(dlg);
		dlg->PrepareLC(R_QUERY_DIALOG);
		//dlg->QueryHeading()->SetTextL(*title);
		dlg->SetMessageTextL(msg);
		CleanupStack::Pop(dlg);
		dlg->RunLD();
		CleanupStack::PopAndDestroy(2, msgFmt);
		
		
		CAknQueryDialog* dlg2 = CAknQueryDialog::NewL();
		CleanupStack::PushL(dlg2);
		dlg2->PrepareLC(R_CONFIRM_DIALOG);
		HBufC* msg2 = iEikonEnv->AllocReadResourceLC(R_DOWNLOAD_CONFIRMATION);
		dlg2->SetPromptL(*msg2);
		CleanupStack::PopAndDestroy(msg2);
		CleanupStack::Pop(dlg2);
		if (dlg2->RunLD() == EAknSoftkeyYes)
			{
			MiscUtils::OpenUrlInDefaultWebBrowserL(aDownloadUrl);
			}
		}
	else
		{
		if (not iSupressNoUpdatesMsg)
			{
			HBufC* msg = iEikonEnv->AllocReadResourceLC(R_NO_UPDATES);	
			CAknInformationNote* note = new (ELeave) CAknInformationNote;
			note->ExecuteLD(*msg);
			CleanupStack::PopAndDestroy(msg);
			}
		}
	}

void CMapView::OnUpdateCheckFailedL()
	{
	HBufC* msg = iEikonEnv->AllocReadResourceLC(R_UPDATE_CHECK_FAILED);
	CAknErrorNote* note = new (ELeave) CAknErrorNote;
	note->ExecuteLD(*msg);
	CleanupStack::PopAndDestroy(msg);
	}

void CMapView::HandleShowSearchResListL()
	{
	iSearch->ShowResultDlgL();
	}

void CMapView::HandleRouteSetSourceL()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	const CSettings* settings = appUi->Settings();
	
	iRouting->SetSource(MapControl()->GetCenterCoordinate());
	iRouting->FindRoute(settings->iRouteProfile);
	}

void CMapView::HandleRouteSetDestinationL()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	const CSettings* settings = appUi->Settings();
	
	iRouting->SetDestination(MapControl()->GetCenterCoordinate());
	iRouting->FindRoute(settings->iRouteProfile);
	}

void CMapView::HandleRouteClearL()
	{
	iRouting->Reset();
	}

void CMapView::OnRouteFound()
	{
	TRouteDetails details;
	iRouting->Details(details);
	MapControl()->SetFollowUser(EFalse);
	MapControl()->MoveAndZoomToBounds(details.iBounds);
	}

void CMapView::OnRouteFailedL()
	{
	HBufC* msg = iEikonEnv->AllocReadResourceLC(R_ROUTING_FAILED);
	CAknErrorNote* note = new (ELeave) CAknErrorNote;
	note->ExecuteLD(*msg);
	CleanupStack::PopAndDestroy(msg);
	}

void CMapView::HandleRouteShowDetailsL()
	{
	TBuf<128> msg;
	
	TRouteDetails rtDetails;
	iRouting->Details(rtDetails);
	TBuf<32> distDes, timeDes;
	MiscUtils::MetersToDesL(rtDetails.iDistanceInMeters, distDes);
	MiscUtils::SecondsToDesL(rtDetails.iDurationInSecs, timeDes);
	HBufC* msgFmt = iEikonEnv->AllocReadResourceLC(R_ROUTE_DETAILS_FMT);
	msg.Format(*msgFmt, &distDes, &timeDes);
	
	/*DEBUG(_L("%.1f m => %S"), rtDetails.iDistanceInMeters, &distDes);
	DEBUG(_L("%.1f s => %S"), rtDetails.iDurationInSecs, &timeDes);*/
	
	CAknMessageQueryDialog* dlg = new (ELeave) CAknMessageQueryDialog();
	CleanupStack::PushL(dlg);
	dlg->PrepareLC(R_QUERY_DIALOG);
	dlg->SetMessageTextL(msg);
	CleanupStack::Pop(dlg);
	dlg->RunLD();
	
	CleanupStack::PopAndDestroy(msgFmt);
	}

void CMapView::HandleRouteReverseL()
	{
	CS60MapsAppUi* appUi = static_cast<CS60MapsAppUi*>(AppUi());
	const CSettings* settings = appUi->Settings();
	
	iRouting->Reverse();
	iRouting->FindRoute(settings->iRouteProfile);
	}

void CMapView::HandleGetElevationL()
	{
	iElevation->GetElevationL(iMapControl->GetCenterCoordinate());
	}

void CMapView::OnElevationSuccessL(const TElevationResult& aRes)
	{
	TBuf<32> msg;	
	_LIT(KMsgFmt, "%.1f %S");
	HBufC* m = iEikonEnv->AllocReadResourceLC(R_METERS_UNIT_SHORT);
	HBufC* ele = iEikonEnv->AllocReadResourceLC(R_ELEVATION);
	msg.Format(KMsgFmt, aRes.iEleInMeters, &*m);
	
	CAknMessageQueryDialog* dlg = new (ELeave) CAknMessageQueryDialog();
	CleanupStack::PushL(dlg);
	dlg->PrepareLC(R_QUERY_DIALOG);
	dlg->QueryHeading()->SetTextL(*ele);
	dlg->SetMessageTextL(msg);
	CleanupStack::Pop(dlg);
	dlg->RunLD();
	
	CleanupStack::PopAndDestroy(2,m);
	}

void CMapView::OnElevationFailedL(TInt /*aError*/)
	{
	HBufC* msg = iEikonEnv->AllocReadResourceLC(R_GET_ELEVATION_FAILED);
	CAknErrorNote* note = new (ELeave) CAknErrorNote;
	note->ExecuteLD(*msg);
	CleanupStack::PopAndDestroy(msg);
	}

void CMapView::OnElevationNoDataL()
	{
	HBufC* msg = iEikonEnv->AllocReadResourceLC(/*R_NO_DATA*/ R_NO_RESULTS);
	CAknErrorNote* note = new (ELeave) CAknErrorNote;
	note->ExecuteLD(*msg);
	CleanupStack::PopAndDestroy(msg);
	}
