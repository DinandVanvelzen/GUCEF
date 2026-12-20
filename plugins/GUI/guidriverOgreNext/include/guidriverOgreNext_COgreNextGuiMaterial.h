/*
 *  guidriverOgreNext: gucefGUI window backend that gives OgreNext windows on the platform windows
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

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H
#define GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreRenderSystem.h"
#include "OgreHighLevelGpuProgram.h"
#include "OgreGpuProgramParams.h"
#include "OgreMatrix4.h"
#include "OgreHlmsPso.h"
#include "OgreHlmsDatablock.h"
#include "OgreHlmsSamplerblock.h"
#include "OgreTextureGpu.h"
#include "Vao/OgreVertexArrayObject.h"
#include "Vao/OgreIndirectBufferPacked.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUIDRIVEROGRENEXT_MACROS_H
#include "guidriverOgreNext_macros.h"
#define GUIDRIVEROGRENEXT_MACROS_H
#endif /* GUIDRIVEROGRENEXT_MACROS_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H
#include "guidriverOgreNext_COgreNextGuiDrawContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The material the GUI drivers on OgreNext draw with: a vertex colour times a texture, in pixels of the GUI.
 *
 *  The programs are made from the data files of this plugin (data/shaders, mounted in the VFS as "guidriverOgreNext")
 *  for the shading language of the render system of the Root: GLSL for GL3Plus ("glsl"), GLSL for Vulkan ("glslvk",
 *  the same source) HLSL shader model 4 for Direct3D 11 and Metal. They read the vertex position (two floats), the diffuse
 *  colour (four bytes, normalised) and the first texture coordinate (two floats) by semantic, so every vertex array
 *  object with those three elements in this order works. The programs take three parameters: "projection" (pixels to
 *  clip space, set by BeginDrawing()), "transform" (a transform of the geometry before the projection, identity by
 *  default) and "translation" (pixels added to every position, the first two components).
 *
 *  A GUI draws outside the render queue, inside the render pass of the GUI pass (CIOgreNextWindowOverlay): the pipeline
 *  state objects (HlmsPso, made by this class and cached for the life of the material, one per blend mode, colour write
 *  state, stencil state, vertex layout and set of formats of the render pass), the blocks and the draw calls go to the
 *  render system directly. BeginDrawing() starts a drawing with the draw context of the overlay, then per draw call
 *  SetTexture(), SetScissor(), SetStencil(), SetTranslation() / SetTransform() and Render(), and EndDrawing() at the end.
 *  Everything is used on the render thread.
 *
 *  Blending, chosen per material:
 *      premultiplied   SBF_ONE, SBF_ONE_MINUS_SOURCE_ALPHA for colour and alpha (RmlUi)
 *      straight        SBF_SOURCE_ALPHA, SBF_ONE_MINUS_SOURCE_ALPHA for the colour, SBF_ONE,
 *                      SBF_ONE_MINUS_SOURCE_ALPHA for the alpha (Dear ImGui)
 *
 *  The scissor is changed by beginning the render pass descriptor of the GUI pass again with the new scissor rectangle
 *  (every load action of that pass is Load, so nothing is cleared). The stencil state belongs to the pipeline state
 *  object and is set per change on the render system; EndDrawing() puts it back to disabled.
 *
 *  The draw calls go through the indirect buffer path of the render system like the render queue does: the material
 *  writes the record of each draw into a dynamic indirect buffer of its own that it maps once per frame of the VAO
 *  manager and that grows when a frame holds more draws than it has room for. The vertex and index buffers of the vertex
 *  array object that Render() draws are those of the caller; when they are dynamic buffers the caller has mapped them in
 *  this frame, so that their start in the frame is the one the draw uses. Once the pipeline state objects of the formats in use
 *  exist (the first frame) a frame makes no allocation.
 */
class GUIDRIVEROGRENEXT_PUBLIC_CPP COgreNextGuiMaterial
{
    public:

    enum EBlendMode
    {
        BLENDMODE_PREMULTIPLIED = 0 ,
        BLENDMODE_STRAIGHT
    };
    typedef enum EBlendMode TBlendMode;

    enum EStencilMode
    {
        STENCILMODE_OFF = 0     ,   /**< no stencil test */
        STENCILMODE_WRITE_REF   ,   /**< always passes and replaces the stored value with the reference */
        STENCILMODE_EQUAL_REF   ,   /**< passes where the stored value equals the reference, keeps the stored value */
        STENCILMODE_NOTEQUAL_REF,   /**< passes where the stored value differs from the reference, keeps the stored value */
        STENCILMODE_EQUAL_INCREMENT /**< passes where the stored value equals the reference and increments the stored value there */
    };
    typedef enum EStencilMode TStencilMode;

    /** "guidriverOgreNext": the name the data of this plugin is mounted under in the VFS */
    static const CORE::CString DataModuleName;

    explicit COgreNextGuiMaterial( TBlendMode blendMode = BLENDMODE_PREMULTIPLIED );

    ~COgreNextGuiMaterial();

    /**
     *  Makes the programs, blocks, the white texture and the indirect buffer for the render system. Needs an initialised
     *  Root. False, with the reason in the log, when the render system has none of the shading languages, the shader files
     *  cannot be read or a program does not compile
     */
    bool Initialize( Ogre::RenderSystem* renderSystem );

    /** Lets go of everything Initialize() made. The render system has to be alive */
    void Release( void );

    bool IsInitialized( void ) const;

    /** The render system the material was made for, NULL when it is not initialised */
    Ogre::RenderSystem* GetRenderSystem( void ) const;

    TBlendMode GetBlendMode( void ) const;

    /** Point sampling (the default: pixel art stays sharp) or bilinear sampling of the textures */
    void SetNearestFiltering( bool nearest );

    bool GetNearestFiltering( void ) const;

    /**
     *  Starts drawing in the render pass descriptor that is current in the render system. The projection maps the pixels
     *  of the target (x right, y down, origin top left) to clip space; the scissor is the whole target, the stencil test is
     *  off, the colour channels are written, the transform is the identity and the translation is zero
     */
    bool BeginDrawing( const COgreNextGuiDrawContext& drawContext );

    /** Ends drawing and puts the stencil state of the render system back to the default (disabled) */
    void EndDrawing( void );

    bool IsDrawing( void ) const;

    /** Changes the projection between draw calls (for example for a capture) */
    void SetProjection( const Ogre::Matrix4& projection );

    /** The transform applied before the projection; identity when 'transform' is NULL */
    void SetTransform( const Ogre::Matrix4* transform );

    void SetTranslation( float x, float y );

    /** Writes the colour channels or not (drawing only into the stencil buffer for a clip mask); BeginDrawing() turns them on */
    void SetColourWriteEnabled( bool enabled );

    /**
     *  Binds the texture for the next draw calls; a NULL texture binds a white texture. A texture of an sRGB format shows its stored
     *  values: its texels are encoded again when the target is not of an sRGB format
     */
    void SetTexture( Ogre::TextureGpu* texture );

    /**
     *  Limits the next draw calls to the rectangle (pixels of the target, origin top left) by beginning the current render
     *  pass descriptor again, or to the whole target when 'enabled' is false. A rectangle that is the one in use costs nothing.
     */
    void SetScissor( bool enabled, Int32 x, Int32 y, Int32 width, Int32 height );

    /**
     *  Begins the current render pass descriptor again with the scissor in use. Call it after work that ends the render pass
     *  of the render system while drawing: creating a buffer or a texture and uploading its contents ends the pass on Vulkan.
     *  Nothing is cleared (every load action of the GUI pass is Load); the pipeline state object is bound again at the next draw
     */
    void RestartRenderPass( void );

    /** Sets the stencil state for the next draw calls; a state that is the one in use costs nothing */
    void SetStencil( TStencilMode mode, UInt32 reference );

    /**
     *  Draws with 'program' as the fragment program, in place of the one of the material, until ClearFragmentProgram().
     *  'parameters' are the parameters of the program: they are bound to the render system at every draw call. The program
     *  reads the varyings of the vertex program of the material ( guiColour, guiUv, guiEncode ). The pipeline state objects made for
     *  it are kept until ReleasePipelineStateObjects() is called with the program.
     */
    void SetFragmentProgram( const Ogre::HighLevelGpuProgramPtr& program, const Ogre::GpuProgramParametersSharedPtr& parameters );

    /** Draws with the fragment program of the material again, and without the textures of SetExtraTexture() */
    void ClearFragmentProgram( void );

    /**
     *  Binds a texture and sampler block to texture unit 1 + 'index' (the unit 0 is the texture of SetTexture()) for the next
     *  draw calls, 'index' below GetMaxExtraTextures(). A NULL texture or sampler block leaves the unit as it is.
     */
    bool SetExtraTexture( UInt32 index, Ogre::TextureGpu* texture, const Ogre::HlmsSamplerblock* samplerblock );

    /** Number of textures SetExtraTexture() takes: the texture slots of the root layout High without the first one */
    static UInt32 GetMaxExtraTextures( void );

    /** Destroys the pipeline state objects that were made for the fragment program; call it before the program is released */
    void ReleasePipelineStateObjects( const Ogre::HighLevelGpuProgramPtr& program );

    /**
     *  Draws 'indexCount' indices of the vertex array object, from index 'indexStart' of its index buffer, with vertex
     *  'vertexStart' of its vertex buffer as the first vertex. False when the material is not drawing or has no vertex array object.
     */
    bool Render( Ogre::VertexArrayObject* vao, UInt32 indexStart, UInt32 indexCount, UInt32 vertexStart );

    /**
     *  A projection for drawing in pixels of the GUI (x right, y down) on a render target of the given size: GUI pixel
     *  (x, y) lands on target pixel ( offsetX + x * scaleX, offsetY + y * scaleY ). 'flipY' is the
     *  requiresTextureFlipping() of the render pass descriptor of the target
     */
    static Ogre::Matrix4 MakeProjection( float offsetX       ,
                                         float offsetY       ,
                                         float scaleX        ,
                                         float scaleY        ,
                                         UInt32 targetWidth  ,
                                         UInt32 targetHeight ,
                                         bool flipY          );

    /** "glslvk", "hlsl", "glsl" or "metal": the shading language of the programs for the render system of the Root, empty when there is none */
    static CORE::CString GetShadingLanguage( void );

    /** The white texture bound for geometry without a texture; NULL before Initialize() */
    Ogre::TextureGpu* GetWhiteTexture( void ) const;

    /** Number of pipeline state objects made so far */
    UInt32 GetNumPipelineStateObjects( void ) const;

    /** Number of times the current render pass descriptor was begun again for a scissor change */
    UInt32 GetScissorChangeCount( void ) const;

    /** Number of times RestartRenderPass() began the current render pass descriptor again */
    UInt32 GetRenderPassRestartCount( void ) const;

    /** Number of draw calls made */
    UInt32 GetDrawCallCount( void ) const;

    /** Number of draws the indirect buffer has room for in a frame */
    UInt32 GetDrawCapacity( void ) const;

    /** Number of times the indirect buffer was made again with more room */
    UInt32 GetGrowCount( void ) const;

    /**
     *  Sets the number of draws per frame the indirect buffer is made with (default 2048), for the next Initialize(), and
     *  for a buffer that is made again when it is full the room it has now doubled
     */
    void SetInitialDrawCapacity( UInt32 capacity );

    private:

    COgreNextGuiMaterial( const COgreNextGuiMaterial& src );              /**< not implemented */
    COgreNextGuiMaterial& operator=( const COgreNextGuiMaterial& src );   /**< not implemented */

    /** One pipeline state object and what it was made for */
    class CPsoEntry
    {
        public:

        CPsoEntry( void );

        Ogre::HlmsPso* pso;
        Ogre::HlmsPassPso pass;
        Ogre::VertexElement2VecVec vertexElements;
        Ogre::HighLevelGpuProgramPtr pixelShader;
        UInt32 blockKey;
    };
    typedef GUCEF::vector< CPsoEntry > TPsoEntryVector;

    bool CreateProgram( const char* name, Ogre::GpuProgramType type, const CORE::CString& fileName, const char* entryPoint, const char* target, Ogre::HighLevelGpuProgramPtr& program );
    bool CreateWhiteTexture( void );
    bool CreateIndirectBuffer( UInt32 capacity );
    void DestroyIndirectBuffer( void );
    void CreateBlocks( void );
    void ReleaseBlocks( void );
    Ogre::HlmsPassPso MakePassPso( void ) const;
    Ogre::HlmsPso* GetPso( const Ogre::VertexArrayObject* vao, const Ogre::HighLevelGpuProgramPtr& pixelShader );
    void DestroyPso( Ogre::HlmsPso* pso );
    static bool HasVertexLayout( const Ogre::VertexArrayObject* vao, const Ogre::VertexElement2VecVec& layout );
    void BeginPassWithScissor( void );
    void PrepareDrawRecord( void );
    unsigned char* NextDrawRecord( UInt32& offsetBytes );

    private:

    TBlendMode m_blendMode;
    bool m_nearestFiltering;
    Ogre::RenderSystem* m_renderSystem;
    CORE::CString m_language;
    Ogre::HighLevelGpuProgramPtr m_vertexProgram;
    Ogre::HighLevelGpuProgramPtr m_fragmentProgram;
    Ogre::HighLevelGpuProgramPtr m_effectProgram;
    Ogre::GpuProgramParametersSharedPtr m_effectParams;
    Ogre::TextureGpu* m_extraTextures[ 7 ];
    const Ogre::HlmsSamplerblock* m_extraSamplerblocks[ 7 ];
    UInt32 m_extraCount;
    Ogre::GpuProgramParametersSharedPtr m_vertexParams;
    const Ogre::HlmsMacroblock* m_macroblock;
    const Ogre::HlmsBlendblock* m_blendblocks[ 4 ];
    const Ogre::HlmsSamplerblock* m_samplerblocks[ 2 ];
    Ogre::TextureGpu* m_whiteTexture;
    Ogre::IndirectBufferPacked* m_indirectBuffer;
    unsigned char* m_records;               /**< the records of the current frame: the mapping of the buffer, or its copy in system memory */
    UInt32 m_drawCapacity;
    UInt32 m_initialDrawCapacity;
    UInt32 m_drawsInFrame;
    UInt32 m_recordFrame;                   /**< the frame of the VAO manager that m_records belongs to */
    bool m_recordFrameValid;
    TPsoEntryVector m_psos;
    Ogre::HlmsPso* m_currentPso;
    bool m_parametersDirty;

    bool m_drawing;
    Ogre::TextureGpu* m_target;
    UInt32 m_targetWidth;
    UInt32 m_targetHeight;
    UInt8 m_targetMip;
    Ogre::Matrix4 m_projection;
    Ogre::Matrix4 m_transform;
    float m_translation[ 4 ];
    Ogre::TextureGpu* m_texture;
    Int32 m_scissor[ 4 ];
    TStencilMode m_stencilMode;
    UInt32 m_stencilReference;
    bool m_stencilKnown;
    bool m_colourWrite;

    UInt32 m_scissorChanges;
    UInt32 m_passRestarts;
    UInt32 m_drawCalls;
    UInt32 m_growCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H ? */
