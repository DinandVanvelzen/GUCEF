# OgreNextPlugin_GucefVFS

OgreNext plugin that registers archive factories which read OgreNext resources through gucefVFS.

## Main classes

`CGucefVfsOgreNextPlugin`.

## Dependencies and users

- Built as: shared library for linux, mswin, android, osx.
- Depends on: gucefMT, gucefCORE, gucefVFS, pluginglueOGRECOMMON, OgreNext.CommonInclude, OgreNextMain.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) AssetWorkbenchStageOGRENEXT_TestApp, pluginglueOGRENEXT_TestApp.
