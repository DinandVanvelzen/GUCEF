# ProjectGenDependsFilter

ProjectGen preprocessor plugin that uses the CSV output of a dependency inspection tool to determine which modules are used.

## Main classes

`CDependsFilter`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, ProjectGen.
- Loaded at run time through the plugin system by the application that wants it.
