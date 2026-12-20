# gucefAUTHGUI

The gucefGUI forms for logging in with external identities (gucefAUTH): the login window, linked accounts, the account page of a settings form, unlocking the stored credentials and signing in to services.

## Main classes

`CLoginForm`, `CAccountsPanel`, `CAccountSettingsForm`, `CKeyringUnlockForm`, `COAuthCodeEntryForm`, `CSignInSettingsForm`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefINPUT, gucefAUDIO, gucefVIDEO, gucefGUI, gucefCOMCORE, gucefCOM, gucefWEB, gucefAUTH.
- Used by: AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT, Launcher; also test applications such as AssetWorkbenchLib_TestApp, AssetWorkbenchStageConformance_TestApp, AssetWorkbenchStageOGRENEXT_TestApp.
