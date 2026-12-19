# pluginglueOGRECOMMON

Header only adapters between GUCEF and both Ogre lines. The headers are compiled into the modules that use them, such as `pluginglueOGRE`
and `pluginglueOGRENEXT`. A module that includes them depends on the Ogre of its line, and the namespaces of the classes
carry the line, so both can be in one process. It needs no operating system packages of its own.

| Header | Content |
|---|---|
| `CIOAccessToOgreDataStream`, `CVfsResourceToOgreDataStream`, `COgreDataStreamToIOAccess` | Ogre data streams over GUCEF data and the reverse |
| `COgreVfsArchive`, `COgreVfsMountedArchive`, `COgreVfsArchiveFactory` | Ogre archives over the VFS |
| `COgreIOAccessArchive`, `COgreIOAccessArchiveFactory`, `COgreArchiveListing` | Ogre archives of resources in memory, and the listing of the archives |
| `COgreLogLevelMapper` | the levels of the Ogre log in the GUCEF logs |
| `CShaderCacheFile` | a file with compiled programs that is refused when its identity or checksum does not match |
| `OgreV1Names` | the skeleton and animation classes under the same names for both lines |
| `SfxConversion` | conversions between the vectors of `gucefMATH` and of Ogre |
| `macros` | the line and the namespaces |
