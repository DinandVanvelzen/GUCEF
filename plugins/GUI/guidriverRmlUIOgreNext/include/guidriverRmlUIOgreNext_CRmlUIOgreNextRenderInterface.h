/*
 *  guidriverRmlUIOgreNext: gucefGUI driver drawing RmlUi through OgreNext, over the 3D scene of an OgreNext window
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

#ifndef GUIDRIVERRMLUIOGRENEXT_CRMLUIOGRENEXTRENDERINTERFACE_H
#define GUIDRIVERRMLUIOGRENEXT_CRMLUIOGRENEXTRENDERINTERFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <RmlUi/Core/RenderInterface.h>

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext, which live in a build dependent namespace */
#include "OgreMatrix4.h"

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

#ifndef GUIDRIVERRMLUIOGRENEXT_MACROS_H
#include "guidriverRmlUIOgreNext_macros.h"
#define GUIDRIVERRMLUIOGRENEXT_MACROS_H
#endif /* GUIDRIVERRMLUIOGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace guidriverRmlUI { class CRmlUIEffectDraw; }
namespace GUIDRIVERRMLUIOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The render interface of RmlUi 6 on OgreNext.
 *
 *  - Geometry: every CompileGeometry() becomes an immutable vertex buffer and an immutable index buffer (32-bit indices)
 *    in a vertex array object, with the vertex elements of Rml::Vertex: position float2, diffuse colour as four normalised
 *    bytes (premultiplied), texture coordinate float2. RenderGeometry() draws it with one call of the GUI material.
 *  - Textures: GenerateTexture() makes a manual RGBA8 texture from the premultiplied pixels; LoadTexture() reads an image
 *    file of the VFS through the archive of OgreNextPlugin_GucefVFS (type GucefVFS) over its directory, decodes it with the
 *    codec of its extension (OgreNextCodec_GucefIMAGE for what gucefIMAGE decodes), converts it to RGBA8 and premultiplies
 *    it. Pixels reach the texture through a staging texture. A texture of the application can be shown without a copy
 *    (SetNextGeneratedTexture()).
 *  - Drawing state: the premultiplied GUI material of guidriverOgreNext (COgreNextGuiMaterial), point sampling as the
 *    OpenGL renderer of RmlUi in gucefGUI. Translation and SetTransform() are program parameters; the scissor region is
 *    the scissor of the material; the clip mask is drawn into the stencil buffer with the stencil modes of the material.
 *  - The clip mask has no stencil clear inside the render pass: Set and SetInverse first draw a quad over the whole target
 *    that writes the cleared value, without colour, and then the geometry of the mask. Intersect draws the geometry where
 *    the stored value equals the test value and increments the stored value there.
 *  - GUI effects (GUI::CGuiEffect): the RmlUi shader "gucef-effect" (guidriverRmlUI::CRmlUIEffectDraw) is drawn by
 *    COgreNextGuiEffects over the geometry, where the render system has GLSL (AreEffectsAvailable()).
 *  - Layers, filters and the other shaders of RmlUi are not supported: the defaults of Rml::RenderInterface apply.
 *
 *  Drawing happens between BeginFrame() and EndFrame(), on the render thread, inside the render pass of the GUI pass.
 *  RmlUi works in pixels of the frame of the GUI context; BeginFrame() says where those land on the target (offset and
 *  scale of the present rectangle). Creating buffers and uploading textures end the render pass on Vulkan: when that
 *  happens while drawing the render pass is begun again (COgreNextGuiMaterial::RestartRenderPass()), so geometry and
 *  textures may be made at any time. Textures that are needed in a frame are best made before it.
 */
class GUIDRIVERRMLUIOGRENEXT_PUBLIC_CPP CRmlUIOgreNextRenderInterface : public Rml::RenderInterface
{
    public:

    CRmlUIOgreNextRenderInterface( void );

    virtual ~CRmlUIOgreNextRenderInterface();

    /** Makes the GUI material and the effects for the render system; needs an initialised Root. False, with the reason in the log, when the material cannot be made */
    bool Initialize( Ogre::RenderSystem* renderSystem );

    bool IsInitialized( void ) const;

    /**
     *  Starts drawing in the render pass of the draw context: GUI pixel (x, y) lands on target pixel
     *  ( offsetX + x * scaleX, offsetY + y * scaleY ). False when the material cannot draw in the current render pass
     */
    bool BeginFrame( const GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext ,
                     float offsetX                                                 ,
                     float offsetY                                                 ,
                     float scaleX                                                  ,
                     float scaleY                                                  );

    void EndFrame( void );

    bool IsDrawing( void ) const;

    /** The next GenerateTexture() call gives a texture handle for this texture instead of making one from pixels. The texture stays the one of the application */
    void SetNextGeneratedTexture( Ogre::TextureGpu* texture );

    /** The texture handle that the last GenerateTexture() made (0 when it made none) */
    Rml::TextureHandle GetLastGeneratedTexture( void ) const;

    /**
     *  Writes a rectangle of premultiplied RGBA pixels into a texture that GenerateTexture() made from pixels ('rowBytes' is the distance
     *  between the starts of rows of 'pixels'). False for a texture of the application (not ours to write) or when OgreNext refuses
     */
    bool UpdateTextureRegion( Rml::TextureHandle texture, Int32 x, Int32 y, Int32 width, Int32 height, const Rml::byte* pixels, size_t rowBytes );

    /** True when the render system draws GUI effects; the context is told with GUI::CGUIContext::SetGpuEffectsSupported() */
    bool AreEffectsAvailable( void ) const;

    /** For the log: how effects are drawn, or why they are not */
    CORE::CString GetEffectNote( void ) const;

    /**
     *  Makes the program and textures of an effect before the render pass that draws it (see COgreNextGuiEffects::Prepare()).
     *  False when effects are not available or the effect cannot be made
     */
    bool PrepareEffect( GUI::CGUIContext& context, const CORE::CString& effectName, const GUI::CEffectParameters& parameters );

    /**
     *  Makes the programs and textures of every effect draw that RmlUi compiled so far (PrepareEffect() for each of them).
     *  Call it before the render pass of a frame: an effect that is compiled while the pass draws is prepared for the next frame.
     *  Returns the number of effect draws that could not be prepared
     */
    UInt32 PrepareCompiledEffects( void );

    /** The number of effect draws that were left out since the interface was made because they were not prepared */
    UInt32 GetSkippedEffectDrawCount( void ) const;

    /** Lets go of the textures and programs of what the context no longer has; call it once a frame */
    void CollectUnused( GUI::CGUIContext& context );

    /** For tests: the programs and textures of effects that exist */
    UInt32 GetEffectProgramCount( void ) const;
    UInt32 GetEffectTextureCount( void ) const;

    /** The OgreNext texture of a texture handle, NULL for none */
    static Ogre::TextureGpu* GetOgreTexture( Rml::TextureHandle texture );

    /** For tests: the compiled geometry and the textures that exist, the draw calls since BeginFrame() */
    UInt32 GetGeometryCount( void ) const;
    UInt32 GetTextureCount( void ) const;
    UInt32 GetDrawCallCount( void ) const;

    /** For tests: the scissor rectangle on the render target, and whether it is on */
    bool GetTargetScissor( Int32& left, Int32& top, Int32& right, Int32& bottom ) const;

    /** For tests: the transform of SetTransform(), identity when there is none */
    const Ogre::Matrix4& GetTransform( void ) const;

    /** For tests: the vertex and index count of compiled geometry */
    static bool GetGeometryCounts( Rml::CompiledGeometryHandle geometry, UInt32& vertexCount, UInt32& indexCount );

    /** For tests: the GUI material the interface draws with */
    const GUIDRIVEROGRENEXT::COgreNextGuiMaterial& GetMaterial( void ) const;

    virtual Rml::CompiledGeometryHandle CompileGeometry( Rml::Span< const Rml::Vertex > vertices, Rml::Span< const int > indices ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void RenderGeometry( Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation, Rml::TextureHandle texture ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ReleaseGeometry( Rml::CompiledGeometryHandle geometry ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Rml::TextureHandle LoadTexture( Rml::Vector2i& textureDimensions, const Rml::String& source ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Rml::TextureHandle GenerateTexture( Rml::Span< const Rml::byte > source, Rml::Vector2i sourceDimensions ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ReleaseTexture( Rml::TextureHandle texture ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void EnableScissorRegion( bool enable ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetScissorRegion( Rml::Rectanglei region ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void EnableClipMask( bool enable ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void RenderToClipMask( Rml::ClipMaskOperation operation, Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetTransform( const Rml::Matrix4f* transform ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Rml::CompiledShaderHandle CompileShader( const Rml::String& name, const Rml::Dictionary& parameters ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void RenderShader( Rml::CompiledShaderHandle shader, Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation, Rml::TextureHandle texture ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ReleaseShader( Rml::CompiledShaderHandle shader ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CRmlUIOgreNextRenderInterface( const CRmlUIOgreNextRenderInterface& src );              /**< not implemented */
    CRmlUIOgreNextRenderInterface& operator=( const CRmlUIOgreNextRenderInterface& src );   /**< not implemented */

    /** Compiled geometry: the buffers and the vertex array object that draws them */
    class CGeometry
    {
        public:

        CGeometry( void );

        Ogre::VertexBufferPacked* vertexBuffer;
        Ogre::IndexBufferPacked* indexBuffer;
        Ogre::VertexArrayObject* vao;
        UInt32 vertexCount;
        UInt32 indexCount;
    };

    /** A texture handle: an OgreNext texture, owned by the render interface or by the application */
    class CTexture
    {
        public:

        CTexture( void );

        Ogre::TextureGpu* texture;
        bool owned;
    };

    typedef GUCEF::set< guidriverRmlUI::CRmlUIEffectDraw* > TCompiledSet;

    void ApplyScissor( void );
    void ApplyStencil( void );
    void DrawGeometryWithoutTexture( const CGeometry& geometry );
    void ClearStencil( UInt8 value );
    Rml::TextureHandle MakeTexture( Ogre::TextureGpu* texture, bool owned );
    Ogre::TextureGpu* CreateTexture( UInt32 width, UInt32 height, const UInt8* rgba, size_t rowBytes );
    bool UploadPixels( Ogre::TextureGpu* texture, UInt32 x, UInt32 y, UInt32 width, UInt32 height, const UInt8* rgba, size_t rowBytes );
    bool MakeClearQuad( void );
    void DestroyClearQuad( void );
    void RestartPassIfDrawing( void );

    private:

    GUIDRIVEROGRENEXT::COgreNextGuiMaterial m_material;
    GUIDRIVEROGRENEXT::COgreNextGuiEffects m_effects;
    TCompiledSet m_compiled;
    Ogre::RenderSystem* m_renderSystem;
    UInt32 m_targetWidth;
    UInt32 m_targetHeight;
    float m_offsetX;
    float m_offsetY;
    float m_scaleX;
    float m_scaleY;
    bool m_scissorEnabled;
    Rml::Rectanglei m_scissorRegion;
    bool m_clipMaskEnabled;
    UInt32 m_stencilTestValue;
    Ogre::Matrix4 m_transform;
    Ogre::TextureGpu* m_nextTexture;
    CGeometry m_clearQuad;
    UInt32 m_geometryCount;
    UInt32 m_textureCount;
    UInt32 m_drawCalls;
    UInt32 m_skippedEffectDraws;
    UInt32 m_textureCounter;
    Rml::TextureHandle m_lastGenerated;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERRMLUIOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVERRMLUIOGRENEXT_CRMLUIOGRENEXTRENDERINTERFACE_H ? */
