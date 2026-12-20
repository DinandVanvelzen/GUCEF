# guidriverRmlUIOgreNext

The GUI driver `RmlUiOgreNext` (`CRmlUIOgreNextGuiDriver`, the plugin `guidriverRmlUIOgreNext`) and the render interface of RmlUi on OgreNext (`CRmlUIOgreNextRenderInterface`). The driver makes `CRmlUIOgreNextContext` objects in windows of the window backend `OgreNext` (`guidriverOgreNext`); a context is an overlay of its window in the order of its layer. `CRmlUIOgreNextRenderContext::SetOgreNextTexture()` shows an `Ogre::TextureGpu` of the application in a `RenderContext` widget without a copy. The driver name seen by layouts is `RmlUi`, the registration name `RmlUiOgreNext`. It draws with the GUI material of `guidriverOgreNext` inside the GUI pass of an OgreNext window, and lives beside `guidriverRmlUIOgre` of the Ogre 1.x line: both share one RmlUi through `guidriverRmlUI`, and each context draws through the render interface of its own line.

| RmlUi | OgreNext |
|---|---|
| `CompileGeometry` | immutable vertex and index buffers (32-bit indices) in a vertex array object |
| `RenderGeometry` | `COgreNextGuiMaterial::Render()` with the translation as a program parameter |
| `LoadTexture` | `GucefVFS` archive, image codec of the extension, RGBA8, premultiplied, staging texture upload |
| `GenerateTexture`, `UpdateTextureRegion` | RGBA8 texture and staging texture upload |
| `EnableScissorRegion`, `SetScissorRegion` | `COgreNextGuiMaterial::SetScissor()` |
| `RenderToClipMask` | stencil modes of the material; a quad over the target writes the cleared value for `Set` and `SetInverse`, `Intersect` increments |
| `CompileShader`, `RenderShader` | `COgreNextGuiEffects` |

`CaptureFrame()` of a context gives the picture of the context alone at its render size (`COgreNextWindowContext::CaptureOverlay()`), `CapturePresentedFrame()` the picture of the window, read back before it is presented. GUI effects are prepared before the render pass of a frame (`PrepareCompiledEffects()`); one that RmlUi compiles during the pass is prepared at once and drawn in the same frame.

Creating buffers and uploading textures while the render pass is open ends the pass on Vulkan; the render interface begins it again (`COgreNextGuiMaterial::RestartRenderPass()`).

Tests: `tests/guidriverRmlUIOgreNext_TestApp`, on GL3Plus and Vulkan, headless or on an X server for tests such as Xvfb (`GUCEF_TEST_X11_WINDOWS=1`).
