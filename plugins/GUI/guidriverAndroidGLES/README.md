# guidriverAndroidGLES

Window backend for Android: an OpenGL ES 3 context on the native window of the activity.

## Main classes

`CAndroidWindowManagerImp`, `CAndroidGLESWindowContext`.

## Dependencies and users

- Built as: shared library for Android.
- Depends on: gucefGUI, gucefCORE, gucefMT, gucefANDROIDGLUE, GameActivity, EGL, GLESv3, android.
- Loaded at run time through the plugin system by the application that wants it.
