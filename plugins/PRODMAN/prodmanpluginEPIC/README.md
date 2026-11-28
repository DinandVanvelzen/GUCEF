# prodmanpluginEPIC

The store integration `epic` of gucefPRODMAN. It implements the generic `CIStoreIntegration` over the detection of the Epic Games launcher of `pluginglueEPIC` and registers itself in the `CStoreIntegrationRegistry` of `CProdManGlobal` when the plugin loads; it takes itself out again when the plugin unloads. The module is a mapping and nothing more: where the files of the launcher are, how they are read and how the launch arguments are split is the business of the glue library.

## What it provides

| member | what the Epic launcher says |
|---|---|
| `Detect` | the catalogue lists the product for the store `epic` under the AppName of the launcher; the launcher owns the install when its `.egstore` folder, `LauncherInstalled.dat` or an `.item` manifest names that app at the install root (or above it, in any state except not installed), or when the launcher started the program for that app (`-epicapp`). A folder of another app is not this app |
| `GetOwnedComponents` | the components the catalogue marks as owned by a store (nothing is guessed) |
| `GetLaunchPlan` | the player started the launcher alone: a store URI made from the launch URI template and the AppName. The launcher started the launcher: a child process that gets the arguments of the context exactly as they came, the exchange-code arguments (`-AUTH_LOGIN`, `-AUTH_PASSWORD`, `-AUTH_TYPE`) included |
| `GetStoreInfo` | `Epic Games`, whether the launcher has been used on this machine, whether it started this program and the user of `-epicusername` |
| `GetPurchaseAction`, `BeginPurchase` | a product that the entitlement hint of the catalogue marks purchasable is offered with the page of the catalogue entry of `epic`, and only when that page is a page of the Epic store (`https://store.epicgames.com/...`, or `https://www.epicgames.com/store...`). Epic permits other links; this provider keeps to its own store page. The price text stays empty |

There is no entitlement provider: the glue library cannot tell whether a player owns a product (an install is not a purchase), so nothing is invented.

The application fills the arguments (and the environment) of the program that manages the install in the store install context (`CProductManager::SetStoreContext()`) from its own command line; without them the child process of a launch from the launcher has no arguments to pass on. The detection reads the arguments of the context first and the command line of the machine when the context has none.

## The exchange code

The value of `-AUTH_PASSWORD` is a secret. The integration never writes an argument to a log, to the detail of a detection, a launch plan, a store info or a purchase action, or to an error. The only place the arguments go is the arguments of the launch plan, unchanged, for the product to log in with; those arguments are as sensitive as the context's and a caller does not log them (a command line that has to be logged goes through `CEpicLaunchArguments::RedactSecrets()` of the glue library). The detection that reads the arguments wipes its copies.

## Loading it

In the bootstrap ini of the Launcher or the service, in a plugin group of the application, after `gucefPRODMAN` is there and with the json data store codec plugin loaded (the files of the launcher are json). A build without the Epic launcher runs unchanged, so the plugin may fail to load:

```ini
[Bootstrap\PluginGroup\PluginMetaData]
"Description"="gucefPRODMAN store integration for the Epic Games launcher"
"Path"="$MODULEDIR$"
"Filename"="prodmanpluginEPIC_d"
"AltFilename"="prodmanpluginEPIC"
"Type"="GucefGenericPlugin"
"LoadFailAllowed"="true"
"Param"="LaunchUriTemplate=com.epicgames.launcher://apps/{app}?action=launch&silent=true"
```

The `Param` line is optional: `LaunchUriTemplate` is the URI the launcher is asked to start an app with, `{app}` standing for the AppName, which is used only when it is made of letters, digits, `.`, `_` and `-`. A template that is not usable is refused and the default stays. An empty value says that the launcher cannot be asked, and a product is then not started through it.

The plugin loads whether or not the launcher is on the machine: the integration then finds no install that the launcher owns and the installs stay direct ones.

## Operating system packages

None. The plugin needs neither the Epic Online Services SDK nor a running launcher.

## What is verified and what is not

* The shape of the interface, the registry and the catalogue entry (store id, application id, page URL) are in the design of gucefPRODMAN (section 4).
* The files, folders and arguments the detection reads come from `pluginglueEPIC` and are on its list of unverified facts (headers of `CEpicLaunchArguments` and `CEpicLauncherLocations`, design section 4.1): the use of `-epicapp` as the marker of a launch by the launcher is unverified, the files (`.egstore`, `LauncherInstalled.dat`, the `.item` manifests) are observed on installs and not documented by Epic, and the launcher has no Linux build.
* The launch URI form `com.epicgames.launcher://apps/{app}?action=launch&silent=true` is not stated anywhere in the tree (the design only says "Epic's launch URI") and is unverified. It is the default of a configurable template.
* The hosts `store.epicgames.com` and `www.epicgames.com` below `/store`, the only ones the purchase filter accepts, are not verified. The owner verifies all of these in the Epic partner portal.
