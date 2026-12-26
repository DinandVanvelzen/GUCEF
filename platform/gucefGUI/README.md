# gucefGUI

A uniform interface to GUI backends: forms, widgets, layout, fonts, text and drawing surfaces, input and theming. A driver plugin (`plugins/GUI`) draws the widgets; window backends provide the windows.

## Main classes

`CGUIManager`, `CGUIDriver`, `CGUIContext`, `CForm`/`CFormEx`, `CWidget` and the widget classes; `CSettingsForm` pages; `CGridView`, `CChartView`; `CDrawSurface`; `CFontRasterizerRegistry`; `CWindowContext`; `CDiagramCanvas` and `CDiagramForm`, which show and edit a board of gucefVECTORGFX.

### Diagrams

`CDiagramCanvas` is a drawing surface that shows a `CBoardController` and passes input to it. It draws only when the board, the view or a state changes, and spreads the making of meshes over frames. `RunAction` runs an action by name, for menus and tool bars; a key that the canvas does not use is offered with `UnusedKeyEvent`. `SetLayoutTransition` lets elements move to their new places after a layout; it is off by default.

`CDiagramForm` puts a tool bar, a palette, a layer list, an inspector and a problem list around a canvas; each can be left out with `CDiagramFormOptions`. `CDiagramNodeSearchForm` lists the node types that fit at a place or at an open connection.

The drawings of a canvas are registered as private vector drawings of its `CGUIContext`, so that they do not appear among the drawings of the application.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefMATH, gucefGEOMETRY, gucefIMAGE, gucefVECTORGFX, gucefINPUT, gucefAUDIO, gucefVIDEO, gucefWEB.
- Used by: AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT, Launcher, OgreLineFixtureOgre, OgreLineFixtureOgreNext, assetpluginUNITY and 30 more; also test applications such as AssetWorkbenchLib_TestApp, AssetWorkbenchStageConformance_TestApp, AssetWorkbenchStageOGRENEXT_TestApp.
