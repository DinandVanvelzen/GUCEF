# pubsubpluginWEB

gucefPUBSUB backend `WEB`: an approximation of publish and subscribe over HTTP, with a REST resource for published messages.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefVFS, gucefWEB, gucefPUBSUB.
- Loaded at run time through the plugin system by the application that wants it.
