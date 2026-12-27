/*
 ============================================================================
 Name		: Elevation.h
 Author	  : artem78
 Version	 : 
 Copyright   : 
 Description : CElevation declaration
 ============================================================================
 */

#ifndef ELEVATION_H
#define ELEVATION_H

// INCLUDES
#include <e32std.h>
#include <e32base.h>
#include <lbsposition.h>
#include "HTTPClient2.h"


// Forward declarations

class TElevationResult;
class MElevationObserver;


// CLASS DECLARATION

/**
 *  CElevation
 * 
 */
class CElevation : public CBase, public MHTTPClientObserver
	{
public:
	// Constructors and destructor

	/**
	 * Destructor.
	 */
	~CElevation();

	/**
	 * Two-phased constructor.
	 */
	static CElevation* NewL(MElevationObserver* aObserver);

	/**
	 * Two-phased constructor.
	 */
	static CElevation* NewLC(MElevationObserver* aObserver);

private:

	/**
	 * Constructor for performing 1st stage construction
	 */
	CElevation(MElevationObserver* aObserver);

	/**
	 * EPOC default constructor for performing 2nd stage construction
	 */
	void ConstructL();
	
	
	// From MHTTPClientObserver
private:		
	virtual void OnHTTPResponseDataChunkRecieved(const RHTTPTransaction aTransaction,
			const TDesC8 &aDataChunk, TInt anOverallDataSize, TBool anIsLastChunk);
	virtual void OnHTTPResponse(const RHTTPTransaction aTransaction);
	virtual void OnHTTPError(TInt aError, const RHTTPTransaction aTransaction);
	virtual void OnHTTPHeadersRecieved(const RHTTPTransaction aTransaction);
	
	
	// New members
private:
	MElevationObserver* iObserver;
	CHTTPClient2* iHttpClient;
	HBufC8* iResponseBuff;
	
	void ProcessApiResponseL();
	
public:
	void GetElevationL(const TCoordinate& aCoord);

	};

class MElevationObserver
	{
protected:
	virtual void OnElevationSuccessL(const TElevationResult& aRes) = 0;
	virtual void OnElevationFailedL(TInt aError) = 0;
	virtual void OnElevationNoDataL() = 0;
	
	friend class CElevation;
	};

class TElevationResult
	{
public:
	TCoordinate iCoord; // lat+lon
	TReal iEleInMeters;
	//TBuf<32> iDataSet;
	};

#endif // ELEVATION_H
