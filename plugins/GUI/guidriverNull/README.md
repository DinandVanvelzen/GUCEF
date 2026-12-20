# guidriverNull

GUI driver that keeps the widgets and their layout but draws nothing and needs no window, for tests and tools.

## Main classes

`CNullGUIDriver`, `CNullGUIContext`, `CNullWidgetHandler`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefGUI.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) gucefGUI_TestApp.
