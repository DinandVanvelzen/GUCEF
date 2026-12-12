# Android apps on GUCEF

A GUCEF application becomes an Android app through three parts: the glue module `platform/gucefANDROIDGLUE` (activity and
native entry), the Gradle project that ProjectGenerator generates for the app, and the platform plugins
`guidriverAndroidGLES` and `inputdriverANDROID`. Gradle with the Android Gradle Plugin drives the generated CMake project
with the NDK toolchain and packages an APK.

## How an app is started

- `GucefActivity` (Java, `extends GameActivity`) extracts the assets of the APK to `<files dir>/gucef/{bin,data}` when the
  version of the app changed, requests the runtime permissions of the manifest and goes full screen.
- `libgucefANDROIDGLUE.so` is the `android.app.lib_name` library. Its `android_main` hands the activity to
  gucefCORE (`CAndroidPlatform`), which resolves the special directories and the clipboard from it, installs the browser
  launcher (`CAndroidBrowserLauncher`, the hook `SetBrowserLauncherHandler` of gucefCORE), waits for the window, loads `lib<app>.so` (the module
  named by the manifest key `gucef.app_lib`) and calls its `GUCEF_OSMain( argc, argv )`.
- `$MODULEDIR$` is the native library directory of the APK, so plugins load from there. `$APPRESOURCEDIR$` is
  `<files dir>/gucef/bin` (the `Assets` directory of the app) and the module data directories are in
  `$APPRESOURCEDIR$/../data/<module>`. `$APPDATADIR$`, `$APPCONFIGDIR$` and `$CACHEDIR$` point into the private storage of the app.
- The event loop of gucefCORE waits in `ALooper_pollOnce` (`CAndroidLooperPulseGeneratorDriver`); the glue turns window,
  lifecycle, touch, key and text input events into events of `CAndroidAppContext`.
- The on-screen keyboard belongs to gucefGUI. `CGUIContext::ShowSoftKeyboard()` shows the first kind of
  `SetSoftKeyboardPreference()` that is available: `Builtin` (`COnScreenKeyboardForm`, themed, the same on every platform)
  and then `Platform` (the input method of the system, `CWindowContext::HasSoftKeyboard()`; `guidriverAndroidGLES` shows it
  through the activity). An app sets the order from its configuration, per platform. It shows by itself when a widget that
  is not read only gets the focus (`SetSoftKeyboardFollowMode()`, by default only in a window of a device meant to be used
  without a keyboard) and not while a physical keyboard is attached
  (`CInputController::HasHardwareKeyboard()`, `inputdriverANDROID` reports it) unless `SetSoftKeyboardWithHardwareKeyboard()`
  says otherwise; an explicit `ShowSoftKeyboard()`, for example bound to a key, always shows.

## Making a module an Android app

1. The module is an `Executable` on the other platforms. Add an entry `<Module Platform="android" Type="SharedLibrary">` with
   a dependency and linker dependency on `gucefANDROIDGLUE`, the runtime dependencies `guidriverAndroidGLES` and
   `inputdriverANDROID` (and those the app needs), and an `<Android><App ApplicationId=".." Label=".." /></Android>`
   element. The element is documented in `tools/ProjectGenerator/README.md` (Android apps).
2. The main function uses `GUCEF_OSMAIN_BEGIN` / `GUCEF_OSMAIN_END` of `gucef_osmain.h`: on Android it exports `GUCEF_OSMain`.
3. Read the configuration and data of the app from `$APPRESOURCEDIR$`, not from `$MODULEDIR$`.
4. Regenerate the build files with ProjectGenerator (`androidgradle` in its `generators`, with `androidgradlegen:VersionsFile`
   set to `projects/Android/versions.properties`). The Gradle project is written to
   `projects/Android/gradle/<Project>_exe_<Module>/` of the repository that is being generated.

`tests/gucefANDROIDGLUE_SmokeApp` is an app of this kind: window, touch, keyboard, clipboard, browser and lifecycle in one screen.

## Tools

`versions.properties` pins the SDK, NDK, Gradle, Android Gradle Plugin and the versions of the Java libraries (appcompat, core) for every script and for the generator.

`GameActivity` (AGDK `androidx.games:games-activity`, the native glue and GameTextInput) is a package of the feed `google-maven`:
the definition is the module `GameActivity` in `dependencies/external/ModuleInfo.xml`, with the exact version. The generator
locks and fetches it into `dependencies/external/google-maven/androidx.games_games-activity` when a module depends on
`GameActivity`, and the same version is the Maven dependency of the Gradle project. `build-native.sh` and `build-apk.sh` fetch
the packages the lock file pins (`projects/CI/scripts/gucef_packages.sh fetch`) before they build. A change of the version
is a change of the definition and a regeneration.

- `install-android-sdk.sh`: installs what is missing (SDK, NDK, CMake of the SDK, platform tools, Gradle) and writes
  `$HOME/Android/gucef-android.env`, which the other scripts read. It downloads several GB and accepts the SDK licences.
- `build-apk.sh <gradle project dir> [debug|release|relWithDebInfo] [--bundle]`: builds the APK of a generated Gradle project, with `--bundle` also the Android App Bundle (`.aab`, the upload format of Google Play). Both hold every ABI of `versions.properties`. The variants are those of the PC builds: `debug` (debuggable, CMake `Debug`), `release` (CMake `Release`, native libraries stripped) and `relWithDebInfo` (as release with CMake `RelWithDebInfo`, native libraries keep their symbols: crash stack traces resolve with them). A release or relWithDebInfo build is signed with the keystore named by `GUCEF_ANDROID_KEYSTORE`, `GUCEF_ANDROID_KEYSTORE_PASSWORD`, `GUCEF_ANDROID_KEY_ALIAS` (and `GUCEF_ANDROID_KEY_PASSWORD`), else with the debug key of the SDK: such a build installs by side-loading, a store rejects it.
- `run-apk.sh <gradle project dir> [debug|release|relWithDebInfo] [-- args]`: installs, starts and follows the log of the app on the
  connected device. The arguments reach `argv` of the app.
- `build-native.sh <cmake target> [arm64-v8a|x86_64] [debug|release]`: cross compiles a CMake target with the NDK, without
  Gradle, in `common/bin/android-<abi>-<type>`.
- `run-test-on-device.sh <test app target> [abi] [type]`: runs a test app built by `build-native.sh` in
  `/data/local/tmp/gucef/` on the connected device with adb and returns its exit code.

## Outputs and CI

One build gives every ABI of `versions.properties` in both outputs: the APK installs by side-loading, the Android App Bundle
(`.aab`) is what Google Play takes, which then serves each device the parts for its ABI. The CI job of the workflow
(`cihelpergen:Matrix:AndroidPackages`, `projects/CI/scripts/ci_android.sh`) builds both for every application in the variants `release`, `relWithDebInfo` and `debug`, and uploads them to the
generic package registry of Forgejo. The release key comes from the repository secrets `ANDROID_KEYSTORE_BASE64`,
`ANDROID_KEYSTORE_PASSWORD`, `ANDROID_KEY_ALIAS` and `ANDROID_KEY_PASSWORD` and is used on the push branches only; without it the files
are signed with the debug key and named `-debugkey`. The matrix toolchains `android-arm64` and `android-x86_64` cross compile the
products with the NDK and, in test mode, run the test applications on the device that adb reaches.

The `androidmake` generator of ProjectGenerator keeps writing the `Android.mk` files and `targets/` of the ndk-build
system; they are independent of the Gradle projects.

## Device

Developer options and USB or wireless debugging (`adb pair`, `adb connect`) are enabled on the device. With target SDK 37 an
app needs the runtime permission `android.permission.ACCESS_LOCAL_NETWORK` to connect to addresses of the local network;
`<Permission Name="android.permission.ACCESS_LOCAL_NETWORK" Runtime="true" />` declares and requests it.
