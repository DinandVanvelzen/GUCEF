# gucefLOADER

Starts a GUCEF application out of an installed platform tree, in which several versions of the applications and libraries are side by side. The interface
is C (`gucefLOADER.h`), so that a small launcher needs nothing else. No third party dependency.

| Function | Role |
|---|---|
| `LoadAndRunGucefPlatformApp()` | runs the newest version of an application |
| `LoadAndRunGucefPlatformAppEx()` | runs the version that is asked for; a number below 0 means the newest |
| `SetNextGucefPlatformAppToLoadAndRun()`, `...Ex()` | names the application that runs once the current one ends |

The remaining functions of the header load and unload one module by the same rules. They are for the plugin management of gucefCORE.

The tree has these paths:

    <LoadRoot>/libs/<GroupName>/<Major>.<Minor>/<ModuleName>/<Patch>.<Release>/<ModuleFileName>
    <LoadRoot>/apps/<AppName>/<Major>.<Minor>/<Patch>.<Release>/<AppModuleFileName>

The app directory also has `LoaderConfig.txt`, with one command per line:

| Command | Meaning |
|---|---|
| `APPMODULE <name>` | the module of the application |
| `LOADMODULES <GroupName> <Major>.<Minor> <Module> <Module>(<Patch>.<Release>) ...` | libraries to load, in this order; the group `GUCEF` with `gucefCORE` is needed |
| `APPCONFIG <file> <codec>` | the config that gucefCORE loads: looked for as named, in the root, in the resource root and beside the app module |
| `GUCEFMAIN <true or false> <param> ...` | runs the main of the application object, with or without its loop |

The application gets the platform arguments, then the parameters of `GUCEFMAIN`, then `LOADERAPPDIR=`, `LOADERLIBDIR=`, `LOADERRESDIR=` and `LOADERROOTDIR=`.

`firstrun.txt` in the resource root holds `MOVEFILE <from> <to>` and `COPYFILE <from> <to>` commands with paths relative to the root. They are carried out
before the first launch; the file is then renamed to `firstrun.completed.txt`.

`gucefLOADER_TestApp` makes such a tree out of the modules of its own build.
