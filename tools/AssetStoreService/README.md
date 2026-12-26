# AssetStoreService

The asset store as a remote service: serves gucefASSETSTORE to paired devices over the remote service kit (gucefDRNUTILS). The settings are documented by `config/AssetStoreService.example.json`.

The roots of `PipelineOperations` with a `diskPath` are mounted, so paired devices can work on the pack projects below them. The keys that the
tools make for pack projects are in `packkeys` of the data folder, unless `packKeyFolder` names another one. A build uses another key only when its
name is in `packReleaseKeys` (README of AssetStoreConverterHook).

The section `RemoteHost` takes `plan` (the machinery of the client links, default `throughput`) and `receiveBytesPerSecond` (README of gucefDRNUTILS).

## Dependencies and users

- Built as: executable.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, gucefCOMCORE, gucefCOM, gucefWEB, gucefAUTH, gucefDRN, gucefDRNUTILS, gucefASSETSTORE, AssetConverterLib, AssetStoreConverterHook.
- Used by: a program run on its own.
