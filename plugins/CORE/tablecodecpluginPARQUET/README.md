# tablecodecpluginPARQUET

gucefCORE table codec "parquet": an implementation of a subset of Apache Parquet without Arrow or a Thrift library. Page compression goes through the codec registry.

## Main classes

`CParquetTableCodec`, `CParquetTableReader`, `CParquetTableWriter`, `CParquetFileMetaData`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) dbpluginVFSTABLES_TestApp, tablecodecpluginPARQUET_TestApp.
