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

CElevation::CElevation(MElevationObserver* aObserver)
		: iObserver(aObserver)
	{
	// No implementation required
	}

CElevation::~CElevation()
	{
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

	}

void CElevation::GetElevationL(const TCoordinate& aCoord)
	{
	////
	TElevationResult res;
	res.iCoord.SetCoordinate(aCoord.Latitude(), aCoord.Latitude());
	res.iEleInMeters = 123.45;
	iObserver->OnElevationSuccess(res);
	/////
	}
