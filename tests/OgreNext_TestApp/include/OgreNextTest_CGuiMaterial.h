/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#ifndef GUCEF_OGRENEXT_TESTAPP_CGUIMATERIAL_H
#define GUCEF_OGRENEXT_TESTAPP_CGUIMATERIAL_H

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
#include "Vao/OgreVertexBufferPacked.h"
#include "Vao/OgreIndexBufferPacked.h"
#include "Vao/OgreIndirectBufferPacked.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------*/

enum EGuiBlendMode
{
    GUIBLENDMODE_PREMULTIPLIED = 0, ///< colour ONE, ONE_MINUS_SOURCE_ALPHA, alpha the same
    GUIBLENDMODE_STRAIGHT           ///< colour SOURCE_ALPHA, ONE_MINUS_SOURCE_ALPHA, alpha ONE, ONE_MINUS_SOURCE_ALPHA
};

/*-------------------------------------------------------------------------*/

enum EGuiStencilMode
{
    GUISTENCILMODE_OFF = 0,     ///< no stencil test
    GUISTENCILMODE_WRITE_REF,   ///< always passes and replaces the stored value with the reference
    GUISTENCILMODE_EQUAL_REF,   ///< passes where the stored value equals the reference, keeps the stored value
    GUISTENCILMODE_NOTEQUAL_REF ///< passes where the stored value differs from the reference, keeps the stored value
};

/*-------------------------------------------------------------------------*/

/** Memory layout of one vertex in the dynamic vertex buffer: position, vertex colour, texture coordinate */
struct SGuiVertex
{
    float x;
    float y;
    GUCEF::UInt8 r;
    GUCEF::UInt8 g;
    GUCEF::UInt8 b;
    GUCEF::UInt8 a;
    float u;
    float v;
};

/*-------------------------------------------------------------------------*/

/** One entry of a table of draw commands, set up with aggregate initialisation or by a builder function of the test */
struct SGuiDrawCommand
{
    float x0;                           ///< quad in target pixels, origin top left
    float y0;
    float x1;
    float y1;
    GUCEF::UInt8 r;                     ///< vertex colour, premultiplied by the table when the blend mode is premultiplied
    GUCEF::UInt8 g;
    GUCEF::UInt8 b;
    GUCEF::UInt8 a;
    float u0;                           ///< texture coordinates of the corners (x0,y0) and (x1,y1)
    float v0;
    float u1;
    float v1;
    GUCEF::UInt32 textureIndex;         ///< 0: the white texture, 1: the texture with four colours
    GUCEF::Int32 scissorX;              ///< scissor rectangle in target pixels, origin top left
    GUCEF::Int32 scissorY;
    GUCEF::Int32 scissorWidth;          ///< 0 for the whole target
    GUCEF::Int32 scissorHeight;
    EGuiBlendMode blendMode;
    EGuiStencilMode stencilMode;
    GUCEF::UInt32 stencilRef;
    bool colourWrite;
};

/*-------------------------------------------------------------------------*/

/**
 *  A GUI material: two low-level programs (vertex colour times texture), a
 *  cache of pipeline state objects made by this class (HlmsPso), geometry in dynamic buffers of the VaoManager, draw calls
 *  through the indirect buffer path of the render system, a scissor change by beginning the current render pass
 *  descriptor again and a stencil state that is part of the pipeline state object and set per draw call.
 *  It draws between BeginDrawing() and EndDrawing(), inside a render pass that a compositor pass made current.
 */
class CGuiMaterial
{
    public:

    static const GUCEF::UInt32 MaxCommands = 32;
    static const GUCEF::UInt32 NumTextures = 2;

    CGuiMaterial( void );

    ~CGuiMaterial();

    /**
     *  Makes the programs, blocks, textures and buffers.
     *  @param language     "glsl" for GL3Plus, "glslvk" for Vulkan
     */
    bool Initialize( Ogre::RenderSystem* renderSystem, const GUCEF::CORE::CString& language, GUCEF::CORE::CString& failure );

    /** The sources of the two programs, one source for GL3Plus and Vulkan */
    static const char* GetVertexSource( void );

    static const char* GetFragmentSource( void );

    /** Releases everything that Initialize made. Needs the render system to be alive */
    void Shutdown( void );

    bool IsInitialized( void ) const;

    /**
     *  Orientation conventions of the target, found by probing the target: when true the projection (or the scissor
     *  rectangle) is mirrored in Y so that pixel coordinates with the origin at the top left land on the top of the image.
     */
    void SetOrientation( bool flipProjectionY, bool flipScissorY );

    /** Writes the quads of the commands into the dynamic buffers of the current frame and the draw records into the indirect buffer */
    bool UploadFrame( const SGuiDrawCommand* commands, GUCEF::UInt32 numCommands );

    /** Texture 'index' of the material, for the resource transitions of the pass */
    Ogre::TextureGpu* GetTexture( GUCEF::UInt32 index ) const;

    /** Starts drawing in the render pass descriptor that is current in the render system */
    void BeginDrawing( void );

    /** Sets the scissor rectangle (target pixels, origin top left) by beginning the current render pass descriptor again. Width 0 is the whole target */
    void SetScissor( GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::Int32 width, GUCEF::Int32 height );

    /** Sets the scissor, the stencil state, the pipeline state object, the texture and draws the quad of command 'index' of the uploaded frame */
    void Draw( GUCEF::UInt32 index, const SGuiDrawCommand& command );

    /** Ends drawing and puts the stencil state of the render system back to the default (disabled) */
    void EndDrawing( void );

    /** Number of pipeline state objects made so far */
    GUCEF::UInt32 GetNumPipelineStateObjects( void ) const;

    /** Number of times the current render pass descriptor was begun again for a scissor change */
    GUCEF::UInt32 GetScissorChangeCount( void ) const;

    /** Number of EndDrawing() calls: the frames in which the material drew */
    GUCEF::UInt32 GetDrawnFrameCount( void ) const;

    /** Whether the draw calls go through the indirect buffer of the device (false: emulated from system memory) */
    bool UsesDeviceIndirectBuffers( void ) const;

    /** Selects the draw call function the way the render queue does: 2 indirect buffer, 1 emulated with base instance, 0 emulated without */
    GUCEF::UInt32 GetDrawPath( void ) const;

    /** When false EndDrawing() leaves the stencil state of the last draw call in place, for the case that shows why it must be restored */
    void SetRestoreStencilState( bool restore );

    /**
     *  Whether the programs are made with setReplaceVersionMacro( true ). Takes effect at the next Initialize(). Without it
     *  the "ogre_glsl_ver_" macro of the version line stays in the source and the shader compiler rejects the program.
     */
    void SetReplaceVersionMacro( bool replace );

    private:

    CGuiMaterial( const CGuiMaterial& src );
    CGuiMaterial& operator=( const CGuiMaterial& src );

    class CPsoEntry
    {
        public:

        CPsoEntry( void );

        Ogre::HlmsPso* pso;
        Ogre::HlmsPassPso pass;
        GUCEF::UInt32 blockKey;
    };

    typedef GUCEF::vector< CPsoEntry > TPsoEntryVector;

    bool CreateProgram( const char* name, Ogre::GpuProgramType type, const char* source, Ogre::HighLevelGpuProgramPtr& program, GUCEF::CORE::CString& failure );
    bool CreateTexture( const char* name, GUCEF::UInt32 width, GUCEF::UInt32 height, const GUCEF::UInt8* rgba, Ogre::TextureGpu*& texture, GUCEF::CORE::CString& failure );
    bool CreateBlocks( void );
    Ogre::HlmsPassPso MakePassPso( void ) const;
    Ogre::HlmsPso* GetPso( EGuiBlendMode blendMode, bool colourWrite );
    void SetStencil( EGuiStencilMode mode, GUCEF::UInt32 ref );
    void DrawIndexed( GUCEF::UInt32 index );

    private:

    Ogre::RenderSystem* m_renderSystem;
    GUCEF::CORE::CString m_language;
    Ogre::Matrix4 m_projection;
    Ogre::HighLevelGpuProgramPtr m_vertexProgram;
    Ogre::HighLevelGpuProgramPtr m_fragmentProgram;
    Ogre::GpuProgramParametersSharedPtr m_vertexParams;
    const Ogre::HlmsMacroblock* m_macroblock;
    const Ogre::HlmsBlendblock* m_blendblocks[ 4 ];
    const Ogre::HlmsSamplerblock* m_samplerblock;
    Ogre::TextureGpu* m_textures[ NumTextures ];
    Ogre::VertexBufferPacked* m_vertexBuffer;
    Ogre::IndexBufferPacked* m_indexBuffer;
    Ogre::IndirectBufferPacked* m_indirectBuffer;
    Ogre::VertexArrayObject* m_vao;
    TPsoEntryVector m_psos;
    Ogre::HlmsPso* m_currentPso;
    Ogre::TextureGpu* m_target;
    GUCEF::UInt32 m_targetWidth;
    GUCEF::UInt32 m_targetHeight;
    GUCEF::UInt8 m_targetMip;
    GUCEF::Int32 m_scissor[ 4 ];
    GUCEF::UInt32 m_numCommands;
    GUCEF::UInt32 m_scissorChanges;
    GUCEF::UInt32 m_drawnFrames;
    bool m_flipProjectionY;
    bool m_flipScissorY;
    bool m_restoreStencil;
    bool m_replaceVersionMacro;
};

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CGUIMATERIAL_H ? */
