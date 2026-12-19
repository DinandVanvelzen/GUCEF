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

`gucefLOADER_TestApp` needs such a tree and is left out of the test runs of the CI.
