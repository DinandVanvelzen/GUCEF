# gucefAUTH

Authentication of players and services through external identity providers: login providers and their descriptors, OAuth 2.0, OpenID Connect and OpenID 2.0 flows, token keeping, account linking and stored credentials.

## Main classes

`CAuthManager`, `CIAuthProvider`, `CAuthProviderRegistry`; `COAuth2Engine`, `COAuth2Flow`; `CAccessTokenKeeper`; `CJwks`, `CJwt`; `CFileCredentialStore`, `CKeyringSession`; `CWebSessionSignIn`; `CAccountRef`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB.
- Used by: AssetStoreConverterHook, AssetStoreService, AssetToolsMcp, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT, GUPPatchingService, Launcher and 18 more; also test applications such as AssetStoreConverterHook_TestApp, AssetWorkbenchLib_TestApp, AssetWorkbenchStageConformance_TestApp.
