# Launcher

The product launcher and updater: a rail of products, artwork and news from a signed content pack, install, update and play with progress, launch of the product and closing itself afterwards, and its own update. It composes gucefPRODMAN (catalogue, registry, update coordinator, content feed, store integration), the forms of gucefPRODMANGUI and the widgets of gucefGUI. The design is `PatcherLauncher_Design.md` (section 14 records what the code does).

## Run

```
Launcher [options]
  --config <file>                 the settings file (replaces the file of the user)
  --bootstrap <file>              the plugin list
  --log <file>                    the log file
  --language <code>               the language of the texts for this run
  --size <W>x<H>                  the size of the window, or of a capture
  --shot <state> <file.png>       draw a state on the headless software renderer, write the PNG and end
  --product <id> [--play]         select a product; with --play start it as soon as it can be
  --no-gui-update                 the launcher does not update itself in this run
  --console                       the log on the console
  --apply-self-update <target>    the helper of the update of the launcher (started by the launcher, not by hand)
  --help
```

A second start hands its command line (`--product`, `--play`) to the running launcher and ends with 0; the lock and the command file are in `$XDG_RUNTIME_DIR` (a folder of the temp directory elsewhere).

The shot states are `loading`, `product-list`, `update-available`, `downloading`, `applying`, `ready`, `running`, `failed`, `offline`, `store-managed`, `news-present`, `news-absent`. They use made up products and art written into the VFS, so no repository, catalogue or network is needed:

```
Launcher --shot downloading /tmp/downloading.png --size 1920x1080
Launcher --shot product-list /tmp/ultrawide.png --size 3440x1440
```

The shots of the tests are written to `GUCEF_TEST_SHOT_DIR` when it is set (`Launcher_TestApp`). Set `GUCEF_CONSOLE_LOGGER=none` to keep tools quiet; `--console` needs it unset.

## Files next to the program

`Launcher_bootstrap.ini` (`_d` for the debug build) lists the plugins in load order: JSON, Ed25519, zlib, the VFS plugin `vfspluginPATCHER` (release views of the repositories), the image codecs and the font, then the GUI drivers (`guidriverNull`, `guidriverRmlUIOpenGL`, `guidriverEGL`, the window and input drivers of the platform), then the optional sign in plugin and the store integrations (`prodmanpluginSTEAM`, `prodmanpluginEPIC`), all `LoadFailAllowed` where they may be missing. The private plugins with the cloud services are one more group with `LoadFailAllowed="true"` (the comment at the top of the ini has the lines), so a public build runs without them. Its `[ConfigStore]` section makes the settings of the user from `Launcher_DefaultConfig.json` on the first start, in `$APPCONFIGDIR$/Launcher/Launcher.json`.

## Settings

`Launcher_DefaultConfig.json` has every setting; the file of the user is merged over it by member, so a setting a newer version adds is there without the file changing, and a name that is not a setting is refused with its name.

| section | what |
|---|---|
| `Launcher` | `guiDriver` (`RmlUi` window, `Null` no window), window size, `fullscreen`, `frameCap`, `language` and `fallbackLanguage`, `closeAfterLaunch`, `reducedMotion`, `reducedData`, `textScalePercent`, `newsAdvanceMs`, `defaultUpdatePolicy` (`manual`, `download-only`, `automatic`), `guiUpdate`, `dataDirectory` (registry, cache of the catalogue, settings), `installBase`, `langFolder` (VFS folder of translation files), `checkIntervalMinutes` |
| `Catalogue` | `provider` (`signed`), `location` (VFS path or URI of the signed catalogue), `refreshIntervalMinutes` |
| `Content` | `artMount` (VFS path), `artDirectory` (native folder mounted there), `packFile`, `bundledPackPath`, `refreshIntervalMinutes` |
| `Repositories` | the release views to mount (`CUpdateRepositorySettings`: `id`, `type`, `source`, `mountPath`, mount settings, retry and refresh intervals) |
| `Products` | per product id: `installRoot` (native), `channel`, `updatePolicy` |
| `TrustedKeys` | `keysFile` and `keys` (Ed25519 public keys with a period of validity): they verify the catalogue, the pack and the releases |
| `Stores` | `active` (`direct` or a store id) and `arguments` (the arguments a store started the program with, for its detection) |
| `Downloads` | download and upload limit, parallel downloads, seeding, order of the sources |
| `ContentUpdate` | `trustedPackKeys` (Ed25519 public pack keys, 64 hex digits each), `channel`, `requiredProfile`, `useWorkers`: what the guppack strategy of gucefPATCHER trusts; with a key the products that hold guppacks are updated by deltas where the release has them, without one they are fetched whole |
| `SelfUpdate` | `enabled`, `installPath` (the install of the launcher; empty means no self update), `repository`, `product`, `channel`, `launchExecutable`, `healthMinimumRunningMs`, `keepCopies`, `launchCommand`, `launchOptions` |
| `Hub`, `Plugins` | kept as they are for the plugins and the service that read them |

There is no start with the OS setting: that needs a gucefCORE block (registry run key, XDG autostart, launch agent) that does not exist.

Translations are JSON files in `langFolder`: `{ "language": "de", "strings": { "launcher.settings": "Einstellungen" } }`; the keys are those of `CLauncherTexts` (`launcher.*`) and `CProductTexts` (`action.*`, ...). The language of the settings page applies at once.

## What it does

* The window opens at once; the catalogue and the content pack load on pools. The last known catalogue (kept in the data directory) is shown until a newer one arrives, with the notice Offline when the source cannot be reached; a source that is down is asked again with a growing delay.
* The shell: product rail (children under their parent), hero art with logo and accent colour, news cards (select, install, open link, store page, release notes: that set and nothing else), the status and the primary button (Install, Update, Pause, Resume, Play, Retry), the options menu (verify and repair, show folder, uninstall), downloads over the hero, settings, the account window when a sign in plugin is loaded.
* Close after launch: once the product runs (or the store address of its launch plan opened) the launcher closes on the next pulse when the setting says so.
* Store-managed (a store integration claims the install of the launcher, or `Stores.active` names a store): the launcher never updates itself, products the store manages show a badge and are not uninstalled by the launcher, and what a store owns is never written.
* Its own update: staged while it runs, applied by the helper (`--apply-self-update`, a copy of the executable outside the install) that switches the release, starts the new launcher and switches back when it does not stay up.

## Tests

`tests/Launcher_TestApp` (69 tests, headless on the null driver) compiles the classes of the tool into itself and also runs the executable as a child process. Run it from the build `bin` directory with `GUCEF_CONSOLE_LOGGER=none`.
