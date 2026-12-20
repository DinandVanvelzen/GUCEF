# OgreNextCodec_GucefIMAGE

OgreNext plugin that decodes and encodes images for OgreNext through the codecs of gucefIMAGE.

## Main classes

`CGucefImageOgreNextPlugin`, `CGucefImageOgreNextCodec`, `CGucefImageNextConverter`.

## Dependencies and users

- Built as: shared library for linux, mswin, android, osx.
- Depends on: gucefMT, gucefCORE, gucefIMAGE, pluginglueOGRECOMMON, OgreNext.CommonInclude, OgreNextMain.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) AssetWorkbenchStageOGRENEXT_TestApp, pluginglueOGRENEXT_TestApp.
