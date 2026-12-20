# comcorepluginDBL

gucefCOMCORE network interface plugin for network cards with the DBL driver API.

## Main classes

`CDBLNetworkInterface`; the driver functions are declared in `comcorepluginDBL_driverapi.h`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE.
- Loaded at run time through the plugin system by the application that wants it.
