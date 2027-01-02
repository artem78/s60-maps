/*
 * ApiKeys.h
 *
 *  Created on: 08.03.2022
 *      Author: artem78
 */

/* =====  API Keys =====
 *
 * This file contains keys, which required for several API requests. Keys
 * used in release build are not present here due to confidential reasons.
 * But you can get all of these keys for FREE. Register with provided links
 * and replace all PLACE_YOUR_KEY_HERE occurrences with your keys.
 *
**/

#ifndef APIKEYS_H_
#define APIKEYS_H_

#ifndef _DEBUG
#error Todo: Don't forget to set API keys for release build! Otherwise some features can't work properly.
#endif

/* === ThunderForest ===
Used for Cycle and Transport map layers.
https://manage.thunderforest.com/
Choose free "Hobby Project" plan.
*/
_LIT8(KThunderForestApiKey, "PLACE_YOUR_KEY_HERE");

/* === OpenRouteService ===
Used for route planning between given points.
https://account.heigit.org/signup
*/
_LIT8(KORSApiKey, "PLACE_YOUR_KEY_HERE");

/* === Open-Elevation ===
Used for calculate real terrain elevation for given coordinates.
https://www.open-elevation.com/dashboard.html
Note: You can leave this API key as empty, but using personal key 
will give you higher request limit.
*/
_LIT8(KOpenElevationApiKey, "" /* <-- place your key here or leave empty */);


#endif /* APIKEYS_H_ */
