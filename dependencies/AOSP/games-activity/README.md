# games-activity

The native part of `androidx.games:games-activity` (AGDK): GameActivity, GameTextInput and the native app glue
(`android_app`, `android_main`), as the headers and a static library per ABI. The glue of the Android apps
(`platform/gucefANDROIDGLUE`) links it; CMake sees it as the imported target `gucef_gameactivity`, defined in
`projects/CMake/ConfigureBuild.cmake`.

The Java half (`com.google.androidgamesdk.GameActivity`) comes from Gradle as the Maven dependency
`androidx.games:games-activity`; both halves must have the same version (`gamesActivityVersion` in
`projects/Android/versions.properties`).

`update.sh [version]` replaces `include/`, `lib/` and `VERSION` with the content of the AAR on Google Maven.

Licence: Apache License 2.0, Copyright The Android Open Source Project (see the headers). A copy of the licence
is in `LICENSE`.
