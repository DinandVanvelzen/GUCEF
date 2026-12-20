# gucefINPUT

Input devices: keyboard, mouse, touch and gamepads with a driver interface and plugins, control paths, action maps with modifiers and triggers, player bindings and haptics.

## Main classes

`CInputController`, `CInputDriver`, `CInputDriverPluginManager`; `CKeyboard`, `CMouse`, `CGamepad`, `CTouchSurface`; `CInputActionMap`, `CInputActionEvaluator`, `CInputBindingSet`, `CInputPlayerProfile`; `CGamepadMappingDatabase`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE.
- Used by: AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT, Launcher, assetcookerOGRE, assetcookerOGRECOMMON, assetcookerOGRENEXT and 24 more; also test applications such as AssetWorkbenchLib_TestApp, AssetWorkbenchStageConformance_TestApp, AssetWorkbenchStageOGRENEXT_TestApp.
