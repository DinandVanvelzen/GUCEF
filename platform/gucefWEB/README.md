# gucefWEB

Web facilities: HTTP client with pluggable backends, HTTP server with routed resources, cookies, server-sent events and WebSockets, MCP over HTTP, driving a Chromium browser through the DevTools protocol, and web views with pluggable engines.

## Main classes

`CHTTPClient`, `CIHttpClientBackend`; `CHTTPServer`, `CDefaultHTTPServerRouter`, `CCodecBasedHTTPServerResource`; `CWebSocketTransport`; `CMcpStreamableHttpTransport`; `CChromeDevToolsClient`, `CDevToolsBrowser`; `CWebViewEngineBase`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefVFS, gucefIMAGE.
- Additionally on mswin: winhttp.lib.
- Used by: AncestryDotComBackup, AncestryDotComBackupLib, AssetStoreConverterHook, AssetStoreService, AssetToolsMcp, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT and 57 more; also test applications such as AncestryDotComBackup_TestApp, AssetStoreConverterHook_TestApp, AssetWorkbenchLib_TestApp.
