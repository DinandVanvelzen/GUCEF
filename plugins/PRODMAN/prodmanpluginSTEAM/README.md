# prodmanpluginSTEAM

The store integration `steam` of gucefPRODMAN. It implements the generic `CIStoreIntegration` over the Steam detection of `pluginglueSTEAM` and registers itself in the `CStoreIntegrationRegistry` of `CProdManGlobal` when the plugin loads; it takes itself out again when the plugin unloads. The module is a mapping and nothing more: where the client, its libraries, the appmanifest files and the environment of a game are looked for is the business of the glue library.

## What it provides

| member | what Steam says |
|---|---|
| `Detect` | the catalogue lists the product for the store `steam` under a Steam application id; Steam owns the install when the app is in a library of the client (an `appmanifest_<appid>.acf`, in any state except uninstalled) and its folder is the install root or is above it, or, without a manifest, when Steam started the program for that very app (`SteamAppId`, `SteamGameId`) |
| `GetOwnedComponents` | the components the catalogue marks as owned by a store (nothing is guessed) |
| `GetLaunchPlan` | the player started the launcher alone: a store URI, `steam://rungameid/<application id>`, for the caller to hand to the system. Steam started the launcher: a child process that gets the arguments of the context unchanged and `SteamAppId` and `SteamGameId` as environment, so the overlay, the entitlement checks and the arguments pass through |
| `GetStoreInfo` | `Steam`, whether the client is installed and running, and the user the client has logged in (a hint from its files, for display, never an identity) |
| `GetPurchaseAction`, `BeginPurchase` | a product that the entitlement hint of the catalogue marks purchasable is offered with the page of the catalogue entry of `steam`, and only when that page is a page of the Steam store (`https://store.steampowered.com/...`). The provider never returns another store, a payment link or another site as a purchase target; the price text stays empty |

There is no entitlement provider: the glue library cannot tell whether a player owns a product (a manifest says installed, not bought), so nothing is invented.

The application fills the environment (and the arguments) of the program that manages the install in the store install context (`CProductManager::SetStoreContext()`); the detection reads the environment of the context first and that of the machine for the rest.

## Loading it

In the bootstrap ini of the Launcher or the service, in a plugin group of the application, after `gucefPRODMAN` is there. A build without Steam runs unchanged, so the plugin may fail to load:

```ini
[Bootstrap\PluginGroup\PluginMetaData]
"Description"="gucefPRODMAN store integration for Steam"
"Path"="$MODULEDIR$"
"Filename"="prodmanpluginSTEAM_d"
"AltFilename"="prodmanpluginSTEAM"
"Type"="GucefGenericPlugin"
"LoadFailAllowed"="true"
```

The plugin loads whether or not Steam is on the machine: the integration then finds no install that Steam owns and the installs stay direct ones. The application chooses the store that sells through the launcher (`SetActiveStore` of the manager) from its settings once the plugins have loaded.

## Operating system packages

None. The plugin needs neither the Steamworks SDK nor a running Steam.

## What is verified and what is not

* The shape of the interface, the registry, the catalogue entry (store id, application id, page URL) and the launch URI form `steam://rungameid/<id>` are in the design of gucefPRODMAN (section 4). The URI form is the owner's design text and is not verified against the documentation of Steam.
* Everything the detection reads comes from `pluginglueSTEAM` and is on its list of unverified facts (header of `CSteamLaunchDetector`, design section 4.1): `SteamAppId` and `SteamGameId`, the layout of `libraryfolders.vdf` and of the manifests, the `StateFlags` bits and the running flag are observed behaviour of the client, not documented by Valve; `steam_appid.txt` is documented in the Steamworks SDK.
* The host `store.steampowered.com`, the only one the purchase filter accepts, is not verified. The owner verifies it in the Steamworks partner portal.
