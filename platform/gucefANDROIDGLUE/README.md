# gucefANDROIDGLUE

Runs a GUCEF application inside an Android activity: it connects the `android_app` to the application, fires the events that the window and input plugins subscribe to and opens URLs in the browser of the device.

## Main classes

`CAndroidAppContext`, `CAndroidBrowserLauncher`.

## Dependencies and users

- Built as: shared library for android.
- Depends on: gucefMT, gucefCORE, GameActivity, android, log.
- Used by: guidriverAndroidGLES, inputdriverANDROID.
