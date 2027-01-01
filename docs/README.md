[![GitHub release (latest by date)](https://img.shields.io/github/v/release/artem78/s60-maps?style=plastic)](https://github.com/artem78/s60-maps/releases/latest)
&nbsp;
[![GitHub license](https://img.shields.io/github/license/artem78/s60-maps?style=plastic)](https://github.com/artem78/s60-maps/blob/master/LICENSE.txt)
&nbsp;
![GitHub All Releases](https://img.shields.io/github/downloads/artem78/s60-maps/total?style=plastic)
&nbsp;
![GitHub last commit](https://img.shields.io/github/last-commit/artem78/s60-maps?style=plastic)

![icon](images/program_logo.png)
# S60Maps

Map and navigation app for [*Symbian OS 9.x*](https://en.wikipedia.org/wiki/Symbian#Version_comparison) smartphones powered by [*Series S60 3rd/5th Edition*](https://en.wikipedia.org/wiki/S60_%28software_platform%29#Versions_and_supported_devices).

----

## Features

- Several map layers available:
  - [OpenStreetMap Standard layer](https://wiki.openstreetmap.org/wiki/Standard_tile_layer)
  - [Cycle Map layer](https://wiki.openstreetmap.org/wiki/OpenCycleMap)
  - [Transport Map layer](https://wiki.openstreetmap.org/wiki/Transport_Map)
  - [Humanitarian Map layer](https://wiki.openstreetmap.org/wiki/Humanitarian_map_style)
  - [OpenTopoMap](https://wiki.openstreetmap.org/wiki/OpenTopoMap)
  - [Esri World Imagery](https://wiki.openstreetmap.org/wiki/Esri)
  - [ÖPNVKarte (OpenBusMap)](https://wiki.openstreetmap.org/wiki/%C3%96PNVKarte)
- Show phone location on the map using GPS
- Can work without GPS (no positioning)
- Map tiles caching (you can see previously viewed area without network connection)
- Display and edit landmarks
- Search
- Routing from one place to another (walking/driving/cycling)
- Show terrain elevation
- Multilanguage (**[we need help with translations!](/docs/CONTRIBUTING.md#localization)**):
  - English
  - Castilian/Spanish (Spain)
  - Galician
  - Portuguese
  - Russian
  - Polish
  - Hebrew
  - Spanish (Hispanoamérica)
  - Ukrainian
  - Catalan
  - Italian
  - Finnish
  - Arabic
  - Chinese (Simplified)
- Both keypad and touch ui supports
- Proxyfication of HTTPS requests if needed
- Free and Open Source software

## Controls

### Keys

- Move: <kbd>←</kbd>/<kbd>↑</kbd>/<kbd>→</kbd>/<kbd>↓</kbd> (or <kbd>2</kbd>/<kbd>4</kbd>/<kbd>6</kbd>/<kbd>8</kbd>)
- Zoom in: <kbd>▲</kbd> volume key (or <kbd>3</kbd>)
- Zoom out: <kbd>▼</kbd> volume key (or <kbd>1</kbd>)
- Landmarks:
  - Create or rename: <kbd>5</kbd>
  - Delete: <kbd>C</kbd> (clear key)
- Search: <kbd>0</kbd>

### Touchscreen
- Touch *top* / *bottom* / *left* / *right side of the screen* — to move *up* / *down* / *left* / *right*
- Touch *and hold* — to move continuously
- Swipe *left* / *right* — to *zoom out* / *zoom in*
- Swipe *up* / *down* — to *show* / *hide softkeys* (on-screen <kbd>Options</kbd> & <kbd>Exit</kbd>)

```
+---------------------+ 
|                     |
|      Move Up        | 1/4
|                     |
+----------+----------+ 
|          |          |
|          |          |
|  Move    |   Move   | 2/4
|  Left    |   Right  |
|          |          |
|          |          |
+---1/2----+---1/2----+
|                     |
|     Move Down       | 1/4
|                     |
+---------------------+
```

## Screenshots

![](images/demo_video.gif "Demo")
![](images/layers.gif "Different map layers")
![](images/position_and_landmarks.png "Main view with landmarks")
![](images/menu.png "Main menu")
![](images/landmarks_list.png "List of landmarks with filter")
![](images/settings.png "Settings window")
![](images/search.gif "Search")
![](images/search_details.png "Search results on the map")
![](images/routing.gif "Route planning")
![](images/elevation.gif "Terrain elevation")

![](images/from_vyacheslav/Screenshot0004.jpg)
![](images/from_vyacheslav/Screenshot0005.jpg)
![](images/from_vyacheslav/Screenshot0007.jpg)

[<img src="images/s60v30_emulator.png" alt="Running in emulator for S60v3.0 in Windows" height="300">](images/s60v30_emulator.png)
[<img src="images/s60v5_emulator.png" alt="Running in emulator for S60v5 in Windows" height="300">](images/s60v5_emulator.png)

## Supported devices

This software was tested on:

- Smarthones:
  - `OK` [Nokia 808](https://en.wikipedia.org/wiki/Nokia_808_PureView) (thanks to [WunderWungiel](https://github.com/WunderWungiel)) 
  - `OK` [Nokia 5530 XM](https://en.wikipedia.org/wiki/Nokia_5530_XpressMusic) (thanks to [Baranovskiy Konstantin](https://github.com/baranovskiykonstantin))
  - `OK` [Nokia 5800](https://en.wikipedia.org/wiki/Nokia_5800_XpressMusic) (thanks to [fedor4ever](https://github.com/fedor4ever))
  - `OK` [Nokia 6120c](https://en.wikipedia.org/wiki/Nokia_6120_classic) (thanks to [simone-85](https://github.com/simone-85))
  - `OK` [Nokia C5-00 5MP](https://en.wikipedia.org/wiki/Nokia_C5-00) (thanks to [Men770](https://github.com/Men770))
  - `OK` [Nokia E5-00](https://en.wikipedia.org/wiki/Nokia_E5-00) (thanks to Вячеслав Бессонoв)
  - `OK` [Nokia E7-00](https://en.wikipedia.org/wiki/Nokia_E7-00) (thanks to [maksimkaXclusive](https://github.com/maksimkaXclusive))
  - `OK` [Nokia E52](https://en.wikipedia.org/wiki/Nokia_E52/E55) (thanks to [Fizolas](https://github.com/fizolas))
  - `OK` [Nokia E63](https://en.wikipedia.org/wiki/Nokia_E63) (thanks to [Fizolas](https://github.com/fizolas))
  - `OK` [Nokia E71](https://en.wikipedia.org/wiki/Nokia_E71) (thanks to [misheu12](https://github.com/misheu12))
  - `OK` [Nokia E72](https://en.wikipedia.org/wiki/Nokia_E72) (thanks to [Fizolas](https://github.com/fizolas))
  - `OK` [Nokia N8](https://en.wikipedia.org/wiki/Nokia_N8) (thanks to Alistair Inglis)
  - `OK` [Nokia N86](https://en.wikipedia.org/wiki/Nokia_N86) (thanks to [maksimkaXclusive](https://github.com/maksimkaXclusive))
  - `OK` [Nokia N95 8GB](https://en.wikipedia.org/wiki/Nokia_N95#Variations) (my phone)
  - `OK` [Nokia N97](https://en.wikipedia.org/wiki/Nokia_N97) (thanks to [maksimkaXclusive](https://github.com/maksimkaXclusive))
  - `OK` [Samsung SGH-i550](https://www.phonearena.com/phones/Samsung-SGH-i550_id2345) (thanks to [Ilya Vysotsky](https://github.com/Computershik73))
- Emulators:
  - `FAILED` [EKA2L1](https://github.com/EKA2L1/EKA2L1) (here is [issue thread](https://github.com/EKA2L1/EKA2L1/issues/231))

> **NOTE:** If you can test it works (or not) on other Series S60 devices or emulators, let me know. Also send me some screenshots in order to check a look on different sizes/orientations.

## Download and install

Download and install latest package file `S60Maps_vX_XX.sis` from [release page](../../../releases/latest/). Your phone need to be unlocked ('rooted') and you need to use ROM Patcher Plus with Install Server patch for installation process.

![](images/rom_patcher_plus.png "")

## Technical details

All data stored in directory `E:\Data\S60Maps\` (**note:** E drive used regardless of on which drive program installed). Map cache located in `E:\Data\S60Maps\cache\_PAlbTN\<map service>\` directory.

Settings store in `store.dat` file. If you have problems with application to run, try to delete this file and run again.

S60Maps uses phone's landmark database and all of them will be accessed within the application. New landmarks will be added to `S60Maps` category.

## Possible problems

### OpenTopoMap doesn't work

If you have any throubles viewing OpenTopoMap map layer try to change to additional reserve server - **OpenTopoMap (backup)**.

## SSL/TLS/HTTPS

Some map providers (Humanitarian and OpenTopoMap) for download tiles and search api require SSL/TLS encryption. This is a problem for legacy Symbian devices, but there are 2 solutions.

### (1) Enable TLS support on system level

Not so long ago (2024 year) one person make TLS 1.2/1.3 support for Symbian 9.1 and later. Got to https://nnproject.cc/tls/ for more info and installation instructions.

After patch installed you need to **disable** "HTTPS proxy" option in s60maps settings.

### (2) Use https proxy

This solution is easier to use and enabled by default. All http**S** requests pass via http proxy server. Although in this case HTTP queries may be a little slower than directly. For enabling using proxyfication make sure option "HTTPS proxy" is **enabled** in s60maps settings.

You may check proxy status [here](http://s60maps.publicvm.com:8088/proxy/status).

If you have any problems using https proxy open program settings and try to set ip address instead of hostname in proxy url:
```
http://37.77.105.179:8088/proxy?url=
```

## How to build

Read [docs/COMPILING.md](/docs/COMPILING.md)

## Roadmap

- [x] Add support for other map layers and WMS services (like OSM bicycle, OSM humanitarian, OpenTopoMap, etc...) 
- [ ] Add ability to define custom map layers providing tile\`s URLs
- [x] Update old cached tiles **(done: manually for viewed area)**
- [x] Display and edit landmarks
- [x] Search (using [Nominatim](https://nominatim.openstreetmap.org/))
- [x] Show satellites info (amount, signal strength, etc...)
- [ ] Offline maps (zipped set of PNGs)
- [ ] Implement automatic tile refreshing using [HTTP ETag](https://en.wikipedia.org/wiki/HTTP_ETag)

## License

This is Open Source software licensed under [GNU GPL v3.0](/LICENSE.txt)

## Donate

Keep our [HTTPS-proxy server](http://s60maps.publicvm.com:8088/proxy/status) alive or help the project develop!

- PayPal: megabyte1024@yandex.com
- ETH Ethereum / Tether USDT: 0xB14C877b2eAF7E3b4b49df25039122C0545edA74
- Webmoney WMZ: [Z598881055273](https://pay.web.money/d/kgfx)
- Sberbank card: 5469 4009 8490 5476
- ЮMoney (yoomoney): [4100 1195 0619 6001](https://yoomoney.ru/to/4100119506196001)

## See also

- [About OpenStreetMap](https://wiki.openstreetmap.org/wiki/About_OpenStreetMap)
  - [Symbian software on OpenStreetMap Wiki](https://wiki.openstreetmap.org/wiki/Symbian)
- [GPS Track recorder for Symbian OS](https://github.com/artem78/s60-gps-tracker#readme)
- [Accuracy of GNSS data](https://wiki.openstreetmap.org/wiki/Accuracy_of_GNSS_data)
- [MahoMaps - Yandex.Maps client for Symbian OS](https://github.com/mahomaps/mm-v1)

