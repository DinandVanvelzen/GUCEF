# httpclientpluginCURL

gucefWEB HTTP client backend on libcurl.

## Main classes

`CCurlHttpClientBackend`, `CCurlHttpClientRequest`, `CCurlMultiDriver`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefWEB, curl.
- Loaded at run time through the plugin system by the application that wants it.
