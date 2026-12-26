# gucefCOMCORE

Basic communication facilities: TCP and UDP sockets, addresses and name resolution, TLS providers, ping and round trip probes, service discovery, port mapping, the database client interface and RPC with contracts over pluggable transports.

## Main classes

`CTCPClientSocket`, `CTCPServerSocket`, `CUDPSocket`, `CUDPMasterSocket`; `CIPAddress`, `CHostAddress`, `CDnsResolver`; `CPing`; `CDiscoveryManager`; `CIDatabaseClient`, `CDatabaseClientBase`; `CRpcContract`, `CRpcEndpoint`, `CRpcHost`, `CIRpcTransport`.

## IPv4 and IPv6

`CIPAddress` holds an address of either family with its port. The sockets have members that take one next to those for `CIPv4Address`. A server that is to be reached through both families uses `CUDPSocket::OpenForBothFamilies()` or `CTCPServerSocket::ListenForBothFamilies()`, which handle IPv4 only on a system where one socket cannot do both. An IPv6 socket that is opened with an address takes IPv6 only.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE.
- Additionally on mswin: Ws2_32.lib, Advapi32.lib, Iphlpapi.lib.
- Used by: AncestryDotComBackup, AncestryDotComBackupLib, AssetStoreConverterHook, AssetStoreService, AssetToolsMcp, AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE and 81 more; also test applications such as AncestryDotComBackup_TestApp, AssetStoreConverterHook_TestApp, AssetWorkbenchLib_TestApp.
