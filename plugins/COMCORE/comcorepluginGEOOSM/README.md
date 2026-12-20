# comcorepluginGEOOSM

Geo location lookup service for gucefCOMCORE based on OpenStreetMap data, fetched with curl.

## Main classes

`COsmGeoLocationLookupService`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, curl.
- Loaded at run time through the plugin system by the application that wants it.
