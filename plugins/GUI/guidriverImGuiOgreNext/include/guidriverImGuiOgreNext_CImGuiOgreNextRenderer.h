/*
 *  guidriverImGuiOgreNext: gucefGUI driver drawing Dear ImGui through OgreNext, over the 3D scene of an OgreNext window
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUIDRIVERIMGUIOGRENEXT_CIMGUIOGRENEXTRENDERER_H
#define GUIDRIVERIMGUIOGRENEXT_CIMGUIOGRENEXTRENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext, which live in a build dependent namespace */

#include "imgui.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H
#include "guidriverOgreNext_COgreNextGuiMaterial.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIEFFECTS_H
#include "guidriverOgreNext_COgreNextGuiEffects.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIEFFECTS_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIEFFECTS_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H
#include "guidriverOgreNext_COgreNextGuiDrawContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H ? */

#ifndef GUIDRIVERIMGUIOGRENEXT_MACROS_H
#include "guidriverImGuiOgreNext_macros.h"
#define GUIDRIVERIMGUIOGRENEXT_MACROS_H
#endif /* GUIDRIVERIMGUIOGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERIMGUIOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Draws the draw lists of Dear ImGui through OgreNext, with batches of its own, inside the render pass of the GUI pass of
 *  a window (guidriverOgreNext).
 *
 *  Vertices and indices of a frame go into one dynamic persistent vertex buffer and one dynamic persistent index buffer of
 *  the vertex array object manager, laid out as ImDrawVert: position float2, texture coordinate float2, diffuse colour four
 *  normalised bytes. The buffers are mapped once per frame of the manager; each Render() call takes the next part of the
 *  frame, and a buffer that is too small for the part is made again with more room (the manager keeps the old one until the
 *  frames in flight are done). The indices are 16 bits wide when ImDrawIdx is, or, with SetIndexNarrowingEnabled(), while every
 *  draw list has had at most 65536 vertices; otherwise they are 32 bits wide. Each draw command of Dear ImGui is one draw call of
 *  the GUI material of guidriverOgreNext with straight alpha blending, with the scissor rectangle of its clip rectangle.
 *
 *  The textures of Dear ImGui are OgreNext textures (RGBA8) whose pointer is the ImTextureID. Textures of the application
 *  are shown with ImGui::Image() and the pointer of their TextureGpu as the id; the renderer neither owns nor changes them.
 *
 *  Texture requests (ImTextureData: create, update, destroy) are served by ServeTextureRequests() at any time; the drawing
 *  happens in Render(), in the GUI pass of a window. Creating buffers and textures end the render pass on Vulkan; Render()
 *  begins it again when that happened.
 */
class GUIDRIVERIMGUIOGRENEXT_PUBLIC_CPP CImGuiOgreNextRenderer
{
    public:

    CImGuiOgreNextRenderer( void );

    ~CImGuiOgreNextRenderer();

    /** Makes the GUI material (straight alpha) for the render system; needs an initialised Root. False, with the reason in the log, when the material cannot be made */
    bool Initialize( Ogre::RenderSystem* renderSystem );

    bool IsInitialized( void ) const;

    /** Lets go of the buffers and the material, and of the textures that are still there (DestroyTextures() first lets Dear ImGui know). The render system has to be alive */
    void Release( void );

    /**
     *  Serves the texture requests of the draw data: creates, updates (the rectangles that changed) and destroys (a texture that
     *  is not used for a frame) OgreNext textures. False when one request failed (see the log)
     */
    bool ServeTextureRequests( ImDrawData& drawData );

    /** Destroys the OgreNext textures of the Dear ImGui textures of the list that have one, whatever their state */
    void DestroyTextures( ImVector< ImTextureData* >& textures );

    /**
     *  Draws the draw data into the render pass of the draw context. The mapping of the draw data (DisplayPos,
     *  FramebufferScale) says where the logical picture lies on the target. The render state is the one of the GUI material and
     *  is given back at the end. False when nothing could be drawn. 'retiredTextures' are
     *  textures of the application that were replaced or destroyed after the draw data was made: a command that names one is not drawn
     */
    bool Render( const GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext, const ImDrawData& drawData, const GUCEF::vector< Ogre::TextureGpu* >* retiredTextures = GUCEF_NULL );

    /** True when the render system draws GUI effects (GLSL); the context is told with SetGpuEffectsSupported() */
    bool AreEffectsAvailable( void ) const;

    /** For the log: how effects are drawn, or why they are not */
    CORE::CString GetEffectNote( void ) const;

    /**
     *  Makes the program and the textures of an effect before the render pass that draws it: an effect whose program or
     *  textures are not made when the pass draws is left out. False when effects are not available or the effect cannot be made
     */
    bool PrepareEffect( GUI::CGUIContext& context, const CORE::CString& effectName, const GUI::CEffectParameters& parameters );

    /**
     *  Draws a GUI effect over a rectangle (in the coordinates of Dear ImGui) during Render(), cut to the clip rectangle of the
     *  draw command that holds the callback of the effect. Outside of Render() it does nothing
     */
    bool DrawEffect( GUI::CGUIContext& context, const CORE::CString& effect, const GUI::CEffectParameters& parameters,
                     float left, float top, float right, float bottom, float width, float height, float scale, float opacity,
                     const ImDrawCmd& command );

    /** Lets go of the textures and programs of effects of what the context no longer has; call it once a frame */
    void CollectUnusedEffects( GUI::CGUIContext& context );

    /** For tests: the programs and textures of effects that exist, and the effect draws that were left out because they were not prepared */
    UInt32 GetEffectProgramCount( void ) const;
    UInt32 GetEffectTextureCount( void ) const;
    UInt32 GetSkippedEffectDrawCount( void ) const;

    /** The OgreNext texture that an ImTextureID stands for, NULL for the invalid id */
    static Ogre::TextureGpu* GetOgreTexture( ImTextureID textureId );

    /** The ImTextureID of an OgreNext texture of the application */
    static ImTextureID GetTextureId( Ogre::TextureGpu* texture );

    /** The standard draw callbacks of the platform IO of a context drawn by this renderer */
    static void SetSamplerLinearCallback( const ImDrawList* drawList, const ImDrawCmd* command );
    static void SetSamplerNearestCallback( const ImDrawList* drawList, const ImDrawCmd* command );
    static void ResetRenderStateCallback( const ImDrawList* drawList, const ImDrawCmd* command );

    /**
     *  Narrows 32-bit indices to 16 bits for the frames whose draw lists all have at most 65536 vertices (on by default). Once a
     *  list has more vertices the indices stay 32 bits wide until this is called again, so that the buffer is not made again at every change of width
     */
    void SetIndexNarrowingEnabled( bool enabled );

    bool GetIndexNarrowingEnabled( void ) const;

    /** True when the index buffer that is in use has 16-bit indices */
    bool IsIndexBuffer16Bit( void ) const;

    UInt32 GetTexturesCreated( void ) const;
    UInt32 GetTexturesUpdated( void ) const;
    UInt32 GetTexturesDestroyed( void ) const;
    UInt32 GetTextureCount( void ) const;       /**< the textures that exist and that the renderer made */
    UInt32 GetDrawCallCount( void ) const;      /**< draw calls of the last Render() */
    UInt32 GetTotalDrawCallCount( void ) const;
    UInt32 GetVertexBufferCapacity( void ) const;
    UInt32 GetIndexBufferCapacity( void ) const;
    UInt32 GetBufferGrowCount( void ) const;    /**< times a buffer was made with more room or another index width */
    bool GetLastRenderFailed( void ) const;

    /** For tests: the GUI material the renderer draws with */
    const GUIDRIVEROGRENEXT::COgreNextGuiMaterial& GetMaterial( void ) const;

    private:

    CImGuiOgreNextRenderer( const CImGuiOgreNextRenderer& src );              /**< not implemented */
    CImGuiOgreNextRenderer& operator=( const CImGuiOgreNextRenderer& src );   /**< not implemented */

    typedef GUCEF::set< Ogre::TextureGpu* > TTextureSet;

    /** The scissor rectangle (left, top, width, height in pixels of the target) of a clip rectangle; false when nothing of it is on the target */
    static bool MakeScissor( const ImDrawData& drawData, const ImDrawCmd& command, Int32 targetWidth, Int32 targetHeight,
                             Int32& x, Int32& y, Int32& width, Int32& height );
    /** Whether the texture is in the list of retired textures */
    static bool IsRetiredTexture( Ogre::TextureGpu* texture, const GUCEF::vector< Ogre::TextureGpu* >* retiredTextures );
    bool EnsureBuffers( UInt32 vertexCount, UInt32 indexCount, bool index16 );
    bool MakeBuffers( UInt32 vertexCapacity, UInt32 indexCapacity, bool index16 );
    void ReleaseBuffers( void );
    bool UploadPixels( Ogre::TextureGpu* texture, UInt32 x, UInt32 y, UInt32 width, UInt32 height, const UInt8* rgba, size_t rowBytes );
    Ogre::TextureGpu* CreateTexture( UInt32 width, UInt32 height, const UInt8* rgba, size_t rowBytes );
    void DestroyTexture( Ogre::TextureGpu* texture );

    private:

    GUIDRIVEROGRENEXT::COgreNextGuiMaterial m_material;
    GUIDRIVEROGRENEXT::COgreNextGuiEffects m_effects;
    Ogre::RenderSystem* m_renderSystem;
    const ImDrawData* m_activeDrawData;         /**< only while Render() draws */
    Int32 m_activeTargetWidth;
    Int32 m_activeTargetHeight;
    UInt32 m_skippedEffectDraws;
    TTextureSet m_textures;
    Ogre::VertexBufferPacked* m_vertexBuffer;
    Ogre::IndexBufferPacked* m_indexBuffer;
    Ogre::VertexArrayObject* m_vao;
    UInt32 m_vertexCapacity;
    UInt32 m_indexCapacity;
    UInt32 m_verticesInFrame;
    UInt32 m_indicesInFrame;
    UInt32 m_verticesDemand;                    /**< the vertices that the Render() calls of the frame asked for, also those of buffers made again */
    UInt32 m_indicesDemand;
    UInt32 m_bufferFrame;
    bool m_bufferFrameValid;
    UInt8* m_vertices;                          /**< the mapping of the vertex buffer for the frame */
    UInt8* m_indices;                           /**< the mapping of the index buffer for the frame */
    bool m_index16;
    bool m_narrowIndices;
    bool m_wideIndicesNeeded;                   /**< a list had more than 65536 vertices: the indices stay 32 bits wide until narrowing is set again */
    bool m_passEnded;                           /**< work outside of a drawing may have ended the render pass */
    UInt32 m_textureCounter;
    UInt32 m_texturesCreated;
    UInt32 m_texturesUpdated;
    UInt32 m_texturesDestroyed;
    UInt32 m_drawCalls;
    UInt32 m_totalDrawCalls;
    UInt32 m_growCount;
    bool m_lastRenderFailed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERIMGUIOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVERIMGUIOGRENEXT_CIMGUIOGRENEXTRENDERER_H ? */
