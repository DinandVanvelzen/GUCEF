# dbpluginVFSTABLES

gucefCOMCORE database backend "vfstables": tables are partition files below a VFS path, read and written through the registered table codecs.

## Main classes

`CVfsTablesDatabaseClient`, `CVfsDataTable`, `CVfsTableScanSource`, `CVfsTablesStore`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefVFS.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) dbpluginVFSTABLES_TestApp.
