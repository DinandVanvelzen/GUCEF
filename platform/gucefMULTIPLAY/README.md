# gucefMULTIPLAY

Multiplayer functionality: identity, lobbies (live and asynchronous), lobby services and a lobby server, game and lobby listings, chat, matches played over a match provider with signed turns, alerts and client integrity checks.

## Main classes

`CILobby`, `CILobbyService`, `CGameBrowser`, `CIGameListingProvider`; `CGucefLobbyServer`; `CIMatchProvider`, `CMatchStore`, `CMatchBook`; `CIChatService`; `CIIdentityProvider`. Match and lobby backends such as mail or Epic Online Services are plugins (`plugins/MULTIPLAY`).

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefDRN, gucefAUTH.
- Used by: gucefGAMEGUI, gucefLOBBYSERVER, lobbyservicepluginEOS, matchprovidermail, notifysinkpluginDESKTOP; also test applications such as gucefGAMEGUI_TestApp, gucefMULTIPLAY_DesktopNotifyTestApp, gucefMULTIPLAY_EosTestApp.
