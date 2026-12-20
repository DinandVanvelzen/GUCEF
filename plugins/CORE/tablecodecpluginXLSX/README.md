# tablecodecpluginXLSX

gucefCORE table codec for Excel `.xlsx` workbooks, with schema inference, exact decimals and limits on what is read from the package.

## Main classes

`CXlsxTableCodec`, `CXlsxWorkbook`, `CXlsxSheetParser`, `CXlsxSchemaResolver`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) tablecodecpluginXLSX_TestApp.
