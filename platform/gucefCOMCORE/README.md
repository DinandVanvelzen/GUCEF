# gucefCOMCORE

Basic communication facilities: TCP and UDP sockets, addresses and name resolution, TLS providers, ping and round trip probes, service discovery, port mapping, the database client interface and RPC with contracts over pluggable transports.

## Main classes

`CTCPClientSocket`, `CTCPServerSocket`, `CUDPSocket`, `CUDPMasterSocket`; `CHostAddress`, `CDnsResolver`; `CPing`; `CDiscoveryManager`; `CIDatabaseClient`, `CDatabaseClientBase`; `CRpcContract`, `CRpcEndpoint`, `CRpcHost`, `CIRpcTransport`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE.
- Additionally on mswin: Ws2_32.lib, Advapi32.lib, Iphlpapi.lib.
- Used by: AncestryDotComBackup, AncestryDotComBackupLib, AssetStoreConverterHook, AssetStoreService, AssetToolsMcp, AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE and 81 more; also test applications such as AncestryDotComBackup_TestApp, AssetStoreConverterHook_TestApp, AssetWorkbenchLib_TestApp.
