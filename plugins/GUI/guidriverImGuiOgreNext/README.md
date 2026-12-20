# guidriverImGuiOgreNext

The GUI driver `ImGuiOgreNext`: Dear ImGui on OgreNext. `CImGuiOgreNextDriver` registers as `ImGuiOgreNext` (property `Renderer`: the render system of OgreNext) and refuses windows that are not windows of the window backend OgreNext. `CImGuiOgreNextContext` is a context of `guidriverImGui` that is an overlay of its window: it builds its frame on the redraw event of the window, serves the texture requests and prepares the effects of the frame outside of a render pass, and draws in the GUI pass of the window in the order of its layer. `CImGuiOgreNextRenderContext::SetOgreNextTexture()` shows an OgreNext texture of the application (for example the render target of a workspace) in a `DrawSurface` widget without a copy; textures that other passes render into are made readable before the GUI pass draws. `CaptureFrame()` gives the picture of the context alone at its render size (`COgreNextWindowContext::CaptureOverlay()`); `CapturePresentedFrame()` reads the window back, so the 3D scene of the window is in the picture. GUI effects are drawn by `COgreNextGuiEffects` of `guidriverOgreNext` where the render system has GLSL.

The renderer (`CImGuiOgreNextRenderer`) draws with the GUI material of `guidriverOgreNext` inside the GUI pass of an OgreNext window, and lives beside `guidriverImGuiOgre` of the Ogre 1.x line: both share one Dear ImGui through `guidriverImGui`, and each context draws through the renderer of its own line.

| Dear ImGui | OgreNext |
|---|---|
| `ImTextureStatus_WantCreate` | `TextureGpuManager::createTexture` (manual, RGBA8) and a staging texture upload; the `ImTextureID` is the `TextureGpu` pointer |
| `ImTextureStatus_WantUpdates` | one staging texture upload for each rectangle that changed |
| `ImTextureStatus_WantDestroy` | `TextureGpuManager::destroyTexture` |
| draw lists | one dynamic persistent vertex buffer and one dynamic persistent index buffer of the `VaoManager`, mapped once per frame, grown when a frame needs more |
| 16-bit and 32-bit indices | `IT_16BIT` when `ImDrawIdx` is 16 bits wide, or when it is 32 bits wide and every draw list has at most 65536 vertices (`SetIndexNarrowingEnabled()`); `IT_32BIT` otherwise |
| `ImDrawCmd::ClipRect` | `COgreNextGuiMaterial::SetScissor()` |
| straight alpha blending | `BLENDMODE_STRAIGHT` of `COgreNextGuiMaterial` |

Creating buffers and uploading textures while the render pass is open ends the pass on Vulkan; the renderer begins it again (`COgreNextGuiMaterial::RestartRenderPass()`).

Tests: `tests/guidriverImGuiOgreNext_TestApp`, on GL3Plus and Vulkan, headless or on an X server for tests such as Xvfb (`GUCEF_TEST_X11_WINDOWS=1`).
