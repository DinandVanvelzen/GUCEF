# gucefGUI

A uniform interface to GUI backends: forms, widgets, layout, fonts, text and drawing surfaces, input and theming. A driver plugin (`plugins/GUI`) draws the widgets; window backends provide the windows.

## Main classes

`CGUIManager`, `CGUIDriver`, `CGUIContext`, `CForm`/`CFormEx`, `CWidget` and the widget classes; `CSettingsForm` pages; `CGridView`, `CChartView`; `CDrawSurface`; `CFontRasterizerRegistry`; `CWindowContext`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefMATH, gucefGEOMETRY, gucefIMAGE, gucefVECTORGFX, gucefINPUT, gucefAUDIO, gucefVIDEO, gucefWEB.
- Used by: AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT, Launcher, OgreLineFixtureOgre, OgreLineFixtureOgreNext, assetpluginUNITY and 30 more; also test applications such as AssetWorkbenchLib_TestApp, AssetWorkbenchStageConformance_TestApp, AssetWorkbenchStageOGRENEXT_TestApp.
