# gucefCOM

Implementations of standardized protocols on top of gucefCOMCORE: e-mail (SMTP, POP3, IMAP with SASL), IRC, the Model Context Protocol and JSON-RPC, DNS messages, ICMP probing and a MySQL client.

## Main classes

`CSmtp`/`CImapClient` and the other `CEMail...` classes; `CIrcClient`; `CMcpClient`, `CIMcpTool`, `CIMcpTransport`, `CMcpCallGate`; `CJsonRpcEndpoint`; `CDnsMessage`; `CMySQLClient`; `CPHUDPSocket`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE.
- Used by: AncestryDotComBackupLib, AssetStoreConverterHook, AssetStoreService, AssetToolsMcp, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT, FilePusher and 53 more; also test applications such as AssetStoreConverterHook_TestApp, AssetWorkbenchLib_TestApp, AssetWorkbenchStageConformance_TestApp.
