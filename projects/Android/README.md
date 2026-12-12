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

`versions.properties` pins the SDK, NDK, Gradle, Android Gradle Plugin and library versions for every script and for the generator.

- `install-android-sdk.sh`: installs what is missing (SDK, NDK, CMake of the SDK, platform tools, Gradle) and writes
  `$HOME/Android/gucef-android.env`, which the other scripts read. It downloads several GB and accepts the SDK licences.
- `build-apk.sh <gradle project dir> [debug|release]`: builds the APK of a generated Gradle project.
- `run-apk.sh <gradle project dir> [debug|release] [-- args]`: installs, starts and follows the log of the app on the
  connected device. The arguments reach `argv` of the app.
- `build-native.sh <cmake target> [arm64-v8a|x86_64] [debug|release]`: cross compiles a CMake target with the NDK, without
  Gradle, in `common/bin/android-<abi>-<type>`.
- `run-test-on-device.sh <test app target> [abi] [type]`: runs a test app built by `build-native.sh` in
  `/data/local/tmp/gucef/` on the connected device with adb and returns its exit code.

The `androidmake` generator of ProjectGenerator keeps writing the `Android.mk` files and `targets/` of the ndk-build
system; they are independent of the Gradle projects.

## Device

Developer options and USB or wireless debugging (`adb pair`, `adb connect`) are enabled on the device. With target SDK 37 an
app needs the runtime permission `android.permission.ACCESS_LOCAL_NETWORK` to connect to addresses of the local network;
`<Permission Name="android.permission.ACCESS_LOCAL_NETWORK" Runtime="true" />` declares and requests it.
