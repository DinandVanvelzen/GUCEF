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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#include "OgreRoot.h"
#include "OgreHlmsManager.h"
#include "OgreHighLevelGpuProgramManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreMatrix4.h"
#include "OgreException.h"
#include "OgreTextureGpuManager.h"
#include "OgreStagingTexture.h"
#include "OgreTextureBox.h"
#include "OgreViewport.h"
#include "OgreRenderPassDescriptor.h"
#include "Vao/OgreVaoManager.h"
#include "CommandBuffer/OgreCbDrawCall.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "OgreNextTest_CGuiMaterial.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One source for GL3Plus and Vulkan, written with the OgreNext macros: ogre_glsl_ver_330 becomes 330 or 450, vulkan_layout
 *  and vulkan( ... ) vanish on GL3Plus, and the semantic macros give the attribute locations on Vulkan. The attribute
 *  names are the ones GL3Plus binds by name.
 */
static const char* const GuiVertexSource =
    "#version ogre_glsl_ver_330\n"
    "\n"
    "vulkan_layout( OGRE_POSITION ) in vec2 vertex;\n"
    "vulkan_layout( OGRE_DIFFUSE ) in vec4 colour;\n"
    "vulkan_layout( OGRE_TEXCOORD0 ) in vec2 uv0;\n"
    "\n"
    "vulkan( layout( ogre_P0 ) uniform Params { )\n"
    "    uniform mat4 projection;\n"
    "vulkan( }; )\n"
    "\n"
    "vulkan_layout( location = 0 ) out vec4 vColour;\n"
    "vulkan_layout( location = 1 ) out vec2 vUv;\n"
    "\n"
    "out gl_PerVertex\n"
    "{\n"
    "    vec4 gl_Position;\n"
    "};\n"
    "\n"
    "void main()\n"
    "{\n"
    "    gl_Position = projection * vec4( vertex, 0.0, 1.0 );\n"
    "    vColour = colour;\n"
    "    vUv = uv0;\n"
    "}\n";

static const char* const GuiFragmentSource =
    "#version ogre_glsl_ver_330\n"
    "\n"
    "vulkan_layout( ogre_t0 ) uniform texture2D guiTexture;\n"
    "vulkan( layout( ogre_s0 ) uniform sampler guiSampler; )\n"
    "\n"
    "vulkan_layout( location = 0 ) in vec4 vColour;\n"
    "vulkan_layout( location = 1 ) in vec2 vUv;\n"
    "\n"
    "vulkan_layout( location = 0 ) out vec4 fragColour;\n"
    "\n"
    "void main()\n"
    "{\n"
    "    fragColour = vColour * texture( vkSampler2D( guiTexture, guiSampler ), vUv );\n"
    "}\n";

/*-------------------------------------------------------------------------*/

const char*
CGuiMaterial::GetVertexSource( void )
{GUCEF_TRACE;

    return GuiVertexSource;
}

/*-------------------------------------------------------------------------*/

const char*
CGuiMaterial::GetFragmentSource( void )
{GUCEF_TRACE;

    return GuiFragmentSource;
}

/*-------------------------------------------------------------------------*/

CGuiMaterial::CPsoEntry::CPsoEntry( void )
    : pso( GUCEF_NULL )
    , pass()
    , blockKey( 0 )
{GUCEF_TRACE;

    memset( &pass, 0, sizeof( pass ) );
}

/*-------------------------------------------------------------------------*/

CGuiMaterial::CGuiMaterial( void )
    : m_renderSystem( GUCEF_NULL )
    , m_language()
    , m_projection()
    , m_vertexProgram()
    , m_fragmentProgram()
    , m_vertexParams()
    , m_macroblock( GUCEF_NULL )
    , m_samplerblock( GUCEF_NULL )
    , m_vertexBuffer( GUCEF_NULL )
    , m_indexBuffer( GUCEF_NULL )
    , m_indirectBuffer( GUCEF_NULL )
    , m_vao( GUCEF_NULL )
    , m_psos()
    , m_currentPso( GUCEF_NULL )
    , m_target( GUCEF_NULL )
    , m_targetWidth( 0 )
    , m_targetHeight( 0 )
    , m_targetMip( 0 )
    , m_numCommands( 0 )
    , m_scissorChanges( 0 )
    , m_drawnFrames( 0 )
    , m_flipProjectionY( false )
    , m_flipScissorY( false )
    , m_restoreStencil( true )
    , m_replaceVersionMacro( true )
{GUCEF_TRACE;

    for ( size_t i=0; i<4; ++i )
        m_blendblocks[ i ] = GUCEF_NULL;
    for ( size_t i=0; i<NumTextures; ++i )
        m_textures[ i ] = GUCEF_NULL;
    for ( size_t i=0; i<4; ++i )
        m_scissor[ i ] = 0;
}

/*-------------------------------------------------------------------------*/

CGuiMaterial::~CGuiMaterial()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CGuiMaterial::IsInitialized( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_vao;
}

/*-------------------------------------------------------------------------*/

void
CGuiMaterial::SetOrientation( bool flipProjectionY, bool flipScissorY )
{GUCEF_TRACE;

    m_flipProjectionY = flipProjectionY;
    m_flipScissorY = flipScissorY;
}

/*-------------------------------------------------------------------------*/

void
CGuiMaterial::SetRestoreStencilState( bool restore )
{GUCEF_TRACE;

    m_restoreStencil = restore;
}

/*-------------------------------------------------------------------------*/

void
CGuiMaterial::SetReplaceVersionMacro( bool replace )
{GUCEF_TRACE;

    m_replaceVersionMacro = replace;
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CGuiMaterial::GetNumPipelineStateObjects( void ) const
{GUCEF_TRACE;

    return (GUCEF::UInt32) m_psos.size();
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CGuiMaterial::GetScissorChangeCount( void ) const
{GUCEF_TRACE;

    return m_scissorChanges;
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CGuiMaterial::GetDrawnFrameCount( void ) const
{GUCEF_TRACE;

    return m_drawnFrames;
}

/*-------------------------------------------------------------------------*/

bool
CGuiMaterial::UsesDeviceIndirectBuffers( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_renderSystem && m_renderSystem->getVaoManager()->supportsIndirectBuffers();
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CGuiMaterial::GetDrawPath( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderSystem )
        return 0;
    Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
    if ( vaoManager->supportsIndirectBuffers() )
        return 2;
    return vaoManager->supportsBaseInstance() ? 1 : 0;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
CGuiMaterial::GetTexture( GUCEF::UInt32 index ) const
{GUCEF_TRACE;

    return index < NumTextures ? m_textures[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGuiMaterial::CreateProgram( const char* name, Ogre::GpuProgramType type, const char* source, Ogre::HighLevelGpuProgramPtr& program, GUCEF::CORE::CString& failure )
{GUCEF_TRACE;

    Ogre::HighLevelGpuProgramManager& programManager = Ogre::HighLevelGpuProgramManager::getSingleton();
    program = programManager.createProgram( name, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, m_language.C_String(), type );

    // the settings that the script translator applies to the programs of low level materials
    program->setPrefabRootLayout( Ogre::PrefabRootLayout::Standard );
    program->setReplaceVersionMacro( m_replaceVersionMacro );
    program->setSource( source );
    program->load();
    if ( !program->isLoaded() || program->hasCompileError() )
    {
        failure = GUCEF::CORE::CString( "the program " ) + name + " does not compile";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiMaterial::CreateTexture( const char* name, GUCEF::UInt32 width, GUCEF::UInt32 height, const GUCEF::UInt8* rgba, Ogre::TextureGpu*& texture, GUCEF::CORE::CString& failure )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* textureManager = m_renderSystem->getTextureGpuManager();
    texture = textureManager->createTexture( name, Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2D );
    texture->setResolution( width, height );
    texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
    texture->setNumMipmaps( 1u );
    texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
    texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );

    Ogre::StagingTexture* stagingTexture = textureManager->getStagingTexture( width, height, 1u, 1u, texture->getPixelFormat() );
    stagingTexture->startMapRegion();
    Ogre::TextureBox box = stagingTexture->mapRegion( width, height, 1u, 1u, texture->getPixelFormat() );
    if ( GUCEF_NULL == box.data )
    {
        stagingTexture->stopMapRegion();
        textureManager->removeStagingTexture( stagingTexture );
        failure = GUCEF::CORE::CString( "the staging texture for " ) + name + " cannot be mapped";
        return false;
    }
    box.copyFrom( rgba, width, height, width * 4u );
    stagingTexture->stopMapRegion();
    stagingTexture->upload( box, texture, 0, GUCEF_NULL, GUCEF_NULL, true );
    textureManager->removeStagingTexture( stagingTexture );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiMaterial::CreateBlocks( void )
{GUCEF_TRACE;

    Ogre::HlmsManager* hlmsManager = Ogre::Root::getSingleton().getHlmsManager();

    // no depth check or write, no culling, the scissor test on
    Ogre::HlmsMacroblock macroblock;
    macroblock.mScissorTestEnabled = true;
    macroblock.mDepthCheck = false;
    macroblock.mDepthWrite = false;
    macroblock.mCullMode = Ogre::CULL_NONE;
    m_macroblock = hlmsManager->getMacroblock( macroblock );

    // index: blend mode * 2 + ( colour write ? 0 : 1 )
    for ( size_t i=0; i<4; ++i )
    {
        Ogre::HlmsBlendblock blendblock;
        if ( ( i / 2 ) == GUIBLENDMODE_PREMULTIPLIED )
        {
            blendblock.mSeparateBlend = false;
            blendblock.mSourceBlendFactor = Ogre::SBF_ONE;
            blendblock.mDestBlendFactor = Ogre::SBF_ONE_MINUS_SOURCE_ALPHA;
        }
        else
        {
            blendblock.mSeparateBlend = true;
            blendblock.mSourceBlendFactor = Ogre::SBF_SOURCE_ALPHA;
            blendblock.mDestBlendFactor = Ogre::SBF_ONE_MINUS_SOURCE_ALPHA;
            blendblock.mSourceBlendFactorAlpha = Ogre::SBF_ONE;
            blendblock.mDestBlendFactorAlpha = Ogre::SBF_ONE_MINUS_SOURCE_ALPHA;
        }
        if ( 0 != ( i % 2 ) )
            blendblock.mBlendChannelMask = 0;
        m_blendblocks[ i ] = hlmsManager->getBlendblock( blendblock );
    }

    // point sampling, clamped
    Ogre::HlmsSamplerblock samplerblock;
    samplerblock.mMinFilter = Ogre::FO_POINT;
    samplerblock.mMagFilter = Ogre::FO_POINT;
    samplerblock.mMipFilter = Ogre::FO_NONE;
    samplerblock.mU = Ogre::TAM_CLAMP;
    samplerblock.mV = Ogre::TAM_CLAMP;
    samplerblock.mW = Ogre::TAM_CLAMP;
    m_samplerblock = hlmsManager->getSamplerblock( samplerblock );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiMaterial::Initialize( Ogre::RenderSystem* renderSystem, const GUCEF::CORE::CString& language, GUCEF::CORE::CString& failure )
{GUCEF_TRACE;

    Shutdown();
    m_renderSystem = renderSystem;
    m_language = language;

    try
    {
        if ( !CreateProgram( "OgreNextTestGuiVertex", Ogre::GPT_VERTEX_PROGRAM, GuiVertexSource, m_vertexProgram, failure ) ||
             !CreateProgram( "OgreNextTestGuiFragment", Ogre::GPT_FRAGMENT_PROGRAM, GuiFragmentSource, m_fragmentProgram, failure ) )
        {
            return false;
        }
        m_vertexParams = m_vertexProgram->getDefaultParameters();

        CreateBlocks();

        // a white texture and one with four colours: red, green / blue, yellow
        static const GUCEF::UInt8 white[ 4 ] = { 255, 255, 255, 255 };
        static const GUCEF::UInt8 quadrants[ 16 ] = { 255, 0, 0, 255,   0, 255, 0, 255,
                                                      0, 0, 255, 255,   255, 255, 0, 255 };
        if ( !CreateTexture( "OgreNextTestGuiWhite", 1, 1, white, m_textures[ 0 ], failure ) ||
             !CreateTexture( "OgreNextTestGuiQuadrants", 2, 2, quadrants, m_textures[ 1 ], failure ) )
        {
            return false;
        }

        // one dynamic vertex buffer and one dynamic index buffer
        Ogre::VaoManager* vaoManager = renderSystem->getVaoManager();
        Ogre::VertexElement2Vec elements;
        elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_POSITION ) );
        elements.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE ) );
        elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES ) );
        if ( sizeof( SGuiVertex ) != 20 )
        {
            failure = "the vertex struct does not match the vertex declaration";
            return false;
        }
        m_vertexBuffer = vaoManager->createVertexBuffer( elements, MaxCommands * 4, Ogre::BT_DYNAMIC_PERSISTENT, GUCEF_NULL, false );
        m_indexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_16BIT, 6, Ogre::BT_DYNAMIC_PERSISTENT, GUCEF_NULL, false );
        m_indirectBuffer = vaoManager->createIndirectBuffer( MaxCommands * sizeof( Ogre::CbDrawIndexed ), Ogre::BT_DYNAMIC_PERSISTENT, GUCEF_NULL, false );

        Ogre::VertexBufferPackedVec vertexBuffers;
        vertexBuffers.push_back( m_vertexBuffer );
        m_vao = vaoManager->createVertexArrayObject( vertexBuffers, m_indexBuffer, Ogre::OT_TRIANGLE_LIST );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        failure = e.getFullDescription().c_str();
    }
    Shutdown();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGuiMaterial::Shutdown( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderSystem )
        return;

    try
    {
        for ( size_t i=0; i<m_psos.size(); ++i )
        {
            m_renderSystem->_hlmsPipelineStateObjectDestroyed( m_psos[ i ].pso );
            delete m_psos[ i ].pso;
        }
        m_psos.clear();
        m_currentPso = GUCEF_NULL;

        Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
        if ( GUCEF_NULL != m_vao )
            vaoManager->destroyVertexArrayObject( m_vao );
        m_vao = GUCEF_NULL;
        if ( GUCEF_NULL != m_indirectBuffer )
        {
            // the persistent mapping of a dynamic buffer is kept until it is released here
            if ( Ogre::MS_UNMAPPED != m_indirectBuffer->getMappingState() )
                m_indirectBuffer->unmap( Ogre::UO_UNMAP_ALL );
            vaoManager->destroyIndirectBuffer( m_indirectBuffer );
        }
        m_indirectBuffer = GUCEF_NULL;
        if ( GUCEF_NULL != m_indexBuffer )
        {
            // the persistent mapping of a dynamic buffer is kept until it is released here
            if ( Ogre::MS_UNMAPPED != m_indexBuffer->getMappingState() )
                m_indexBuffer->unmap( Ogre::UO_UNMAP_ALL );
            vaoManager->destroyIndexBuffer( m_indexBuffer );
        }
        m_indexBuffer = GUCEF_NULL;
        if ( GUCEF_NULL != m_vertexBuffer )
        {
            // the persistent mapping of a dynamic buffer is kept until it is released here
            if ( Ogre::MS_UNMAPPED != m_vertexBuffer->getMappingState() )
                m_vertexBuffer->unmap( Ogre::UO_UNMAP_ALL );
            vaoManager->destroyVertexBuffer( m_vertexBuffer );
        }
        m_vertexBuffer = GUCEF_NULL;

        Ogre::TextureGpuManager* textureManager = m_renderSystem->getTextureGpuManager();
        for ( size_t i=0; i<NumTextures; ++i )
        {
            if ( GUCEF_NULL != m_textures[ i ] )
                textureManager->destroyTexture( m_textures[ i ] );
            m_textures[ i ] = GUCEF_NULL;
        }

        Ogre::HlmsManager* hlmsManager = Ogre::Root::getSingleton().getHlmsManager();
        if ( GUCEF_NULL != m_macroblock )
            hlmsManager->destroyMacroblock( m_macroblock );
        m_macroblock = GUCEF_NULL;
        for ( size_t i=0; i<4; ++i )
        {
            if ( GUCEF_NULL != m_blendblocks[ i ] )
                hlmsManager->destroyBlendblock( m_blendblocks[ i ] );
            m_blendblocks[ i ] = GUCEF_NULL;
        }
        if ( GUCEF_NULL != m_samplerblock )
            hlmsManager->destroySamplerblock( m_samplerblock );
        m_samplerblock = GUCEF_NULL;

        m_vertexParams.reset();
        m_vertexProgram.reset();
        m_fragmentProgram.reset();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "CGuiMaterial::Shutdown: " << e.getFullDescription().c_str() );
    }
    m_renderSystem = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGuiMaterial::UploadFrame( const SGuiDrawCommand* commands, GUCEF::UInt32 numCommands )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_vao || numCommands > MaxCommands )
        return false;

    m_numCommands = numCommands;

    // the buffers are written through the mapping of the current frame; map and unmap once per frame
    SGuiVertex* vertices = reinterpret_cast< SGuiVertex* >( m_vertexBuffer->map( 0, m_vertexBuffer->getNumElements() ) );
    for ( GUCEF::UInt32 i=0; i<numCommands; ++i )
    {
        const SGuiDrawCommand& c = commands[ i ];
        SGuiVertex* quad = vertices + i * 4;
        const float xs[ 4 ] = { c.x0, c.x1, c.x1, c.x0 };
        const float ys[ 4 ] = { c.y0, c.y0, c.y1, c.y1 };
        const float us[ 4 ] = { c.u0, c.u1, c.u1, c.u0 };
        const float vs[ 4 ] = { c.v0, c.v0, c.v1, c.v1 };
        for ( size_t n=0; n<4; ++n )
        {
            quad[ n ].x = xs[ n ];
            quad[ n ].y = ys[ n ];
            quad[ n ].r = c.r;
            quad[ n ].g = c.g;
            quad[ n ].b = c.b;
            quad[ n ].a = c.a;
            quad[ n ].u = us[ n ];
            quad[ n ].v = vs[ n ];
        }
    }
    m_vertexBuffer->unmap( Ogre::UO_KEEP_PERSISTENT );

    // the six indices of a quad: every draw call adds its own base vertex
    GUCEF::UInt16* indices = reinterpret_cast< GUCEF::UInt16* >( m_indexBuffer->map( 0, m_indexBuffer->getNumElements() ) );
    static const GUCEF::UInt16 quadIndices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    memcpy( indices, quadIndices, sizeof( quadIndices ) );
    m_indexBuffer->unmap( Ogre::UO_KEEP_PERSISTENT );

    // the draw records: with a device indirect buffer it is mapped, otherwise the records are written to its system memory copy
    const bool deviceBuffer = m_renderSystem->getVaoManager()->supportsIndirectBuffers();
    unsigned char* records = deviceBuffer ? static_cast< unsigned char* >( m_indirectBuffer->map( 0, m_indirectBuffer->getNumElements() ) )
                                          : m_indirectBuffer->getSwBufferPtr();
    for ( GUCEF::UInt32 i=0; i<numCommands; ++i )
    {
        Ogre::CbDrawIndexed* record = reinterpret_cast< Ogre::CbDrawIndexed* >( records + i * sizeof( Ogre::CbDrawIndexed ) );
        record->primCount = 6;
        record->instanceCount = 1;
        record->firstVertexIndex = (GUCEF::UInt32) m_indexBuffer->_getFinalBufferStart();
        record->baseVertex = (GUCEF::UInt32) ( m_vertexBuffer->_getFinalBufferStart() + i * 4 );
        record->baseInstance = 0;
    }
    if ( deviceBuffer )
        m_indirectBuffer->unmap( Ogre::UO_KEEP_PERSISTENT );
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsPassPso
CGuiMaterial::MakePassPso( void ) const
{GUCEF_TRACE;

    // what Hlms::getPassPsoForScene makes, which is protected: formats and sample description of the current render pass descriptor
    // and the stencil state of the render system. The strong macroblock bits stay 0: the render systems do not read them and
    // the macroblock of this material has no depth check, no depth write and no culling
    const Ogre::RenderPassDescriptor* renderPassDesc = m_renderSystem->getCurrentPassDescriptor();

    Ogre::HlmsPassPso passPso;
    memset( &passPso, 0, sizeof( Ogre::HlmsPassPso ) );
    passPso.stencilParams = m_renderSystem->getStencilBufferParams();

    for ( int i=0; i<OGRE_MAX_MULTIPLE_RENDER_TARGETS; ++i )
    {
        const Ogre::RenderPassColourTarget& colourTarget = renderPassDesc->mColour[ i ];
        if ( GUCEF_NULL != colourTarget.texture )
        {
            passPso.colourFormat[ i ] = colourTarget.texture->getPixelFormat();
            passPso.sampleDescription = colourTarget.texture->getSampleDescription();
        }
        else
            passPso.colourFormat[ i ] = Ogre::PFG_NULL;

        if ( GUCEF_NULL != colourTarget.resolveTexture )
            passPso.resolveColourFormat[ i ] = colourTarget.resolveTexture->getPixelFormat();
        else
            passPso.resolveColourFormat[ i ] = Ogre::PFG_NULL;
    }

    passPso.depthFormat = Ogre::PFG_NULL;
    if ( GUCEF_NULL != renderPassDesc->mDepth.texture )
    {
        passPso.depthFormat = renderPassDesc->mDepth.texture->getPixelFormat();
        passPso.sampleDescription = renderPassDesc->mDepth.texture->getSampleDescription();
    }
    passPso.adapterId = 1;
    return passPso;
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsPso*
CGuiMaterial::GetPso( EGuiBlendMode blendMode, bool colourWrite )
{GUCEF_TRACE;

    const GUCEF::UInt32 blockKey = (GUCEF::UInt32) blendMode * 2 + ( colourWrite ? 0 : 1 );
    const Ogre::HlmsPassPso passPso = MakePassPso();

    for ( size_t i=0; i<m_psos.size(); ++i )
    {
        if ( m_psos[ i ].blockKey == blockKey && m_psos[ i ].pass == passPso )
            return m_psos[ i ].pso;
    }

    Ogre::HlmsPso* pso = new Ogre::HlmsPso();
    pso->initialize();
    pso->vertexShader = m_vertexProgram;
    pso->pixelShader = m_fragmentProgram;
    pso->clipDistances = pso->vertexShader->getNumClipDistances();
    pso->operationType = Ogre::OT_TRIANGLE_LIST;
    pso->enablePrimitiveRestart = false;
    pso->vertexElements = m_vao->getVertexDeclaration();
    pso->macroblock = m_macroblock;
    pso->blendblock = m_blendblocks[ blockKey ];
    pso->sampleMask = 0xffffffff;
    pso->pass = passPso;
    m_renderSystem->_hlmsPipelineStateObjectCreated( pso );

    CPsoEntry entry;
    entry.pso = pso;
    entry.pass = passPso;
    entry.blockKey = blockKey;
    m_psos.push_back( entry );
    return pso;
}

/*-------------------------------------------------------------------------*/

void
CGuiMaterial::SetStencil( EGuiStencilMode mode, GUCEF::UInt32 ref )
{GUCEF_TRACE;

    Ogre::StencilParams params;
    if ( GUISTENCILMODE_OFF != mode )
    {
        params.enabled = true;
        params.readMask = 0xFF;
        params.writeMask = GUISTENCILMODE_WRITE_REF == mode ? 0xFF : 0x00;

        Ogre::StencilStateOp op;
        op.stencilFailOp = Ogre::SOP_KEEP;
        op.stencilDepthFailOp = Ogre::SOP_KEEP;
        op.stencilPassOp = GUISTENCILMODE_WRITE_REF == mode ? Ogre::SOP_REPLACE : Ogre::SOP_KEEP;
        switch ( mode )
        {
            case GUISTENCILMODE_WRITE_REF:      op.compareOp = Ogre::CMPF_ALWAYS_PASS; break;
            case GUISTENCILMODE_EQUAL_REF:      op.compareOp = Ogre::CMPF_EQUAL; break;
            default:                            op.compareOp = Ogre::CMPF_NOT_EQUAL; break;
        }
        params.stencilFront = op;
        params.stencilBack = op;
    }
    m_renderSystem->setStencilBufferParams( ref, params );
}

/*-------------------------------------------------------------------------*/

void
CGuiMaterial::BeginDrawing( void )
{GUCEF_TRACE;

    Ogre::Viewport* viewport = m_renderSystem->getCurrentRenderViewports();
    m_target = viewport->getCurrentTarget();
    m_targetMip = viewport->getCurrentMip();
    m_targetWidth = m_target->getWidth() >> m_targetMip;
    m_targetHeight = m_target->getHeight() >> m_targetMip;
    m_currentPso = GUCEF_NULL;

    // the scissor of the pass is the viewport, the whole target
    m_scissor[ 0 ] = 0;
    m_scissor[ 1 ] = 0;
    m_scissor[ 2 ] = (GUCEF::Int32) m_targetWidth;
    m_scissor[ 3 ] = (GUCEF::Int32) m_targetHeight;

    // target pixels, origin top left, to clip space
    const float scaleX = 2.0f / (float) m_targetWidth;
    const float scaleY = ( m_flipProjectionY ? 2.0f : -2.0f ) / (float) m_targetHeight;
    const float offsetY = m_flipProjectionY ? -1.0f : 1.0f;
    m_projection = Ogre::Matrix4( scaleX, 0.0f,   0.0f, -1.0f,
                                  0.0f,   scaleY, 0.0f, offsetY,
                                  0.0f,   0.0f,   1.0f, 0.0f,
                                  0.0f,   0.0f,   0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

void
CGuiMaterial::SetScissor( GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::Int32 width, GUCEF::Int32 height )
{GUCEF_TRACE;

    if ( 0 == width || 0 == height )
    {
        x = 0;
        y = 0;
        width = (GUCEF::Int32) m_targetWidth;
        height = (GUCEF::Int32) m_targetHeight;
    }
    if ( m_flipScissorY )
        y = (GUCEF::Int32) m_targetHeight - y - height;

    if ( m_scissor[ 0 ] == x && m_scissor[ 1 ] == y && m_scissor[ 2 ] == width && m_scissor[ 3 ] == height )
        return;

    // the same render pass descriptor again, with the viewport it has now and the new scissor, in relative units
    Ogre::Viewport* viewport = m_renderSystem->getCurrentRenderViewports();
    const Ogre::Vector4 viewportSize( viewport->getLeft(), viewport->getTop(), viewport->getWidth(), viewport->getHeight() );
    const Ogre::Vector4 scissor( (float) x / (float) m_targetWidth, (float) y / (float) m_targetHeight,
                                 (float) width / (float) m_targetWidth, (float) height / (float) m_targetHeight );
    m_renderSystem->beginRenderPassDescriptor( m_renderSystem->getCurrentPassDescriptor(), m_target, m_targetMip, &viewportSize, &scissor, 1, false, false );
    m_renderSystem->executeRenderPassDescriptorDelayedActions();

    // a begin that has to clear ends the render encoder of Vulkan, and with it the bound pipeline state object: bind it again at the next draw
    m_currentPso = GUCEF_NULL;

    m_scissor[ 0 ] = x;
    m_scissor[ 1 ] = y;
    m_scissor[ 2 ] = width;
    m_scissor[ 3 ] = height;
    ++m_scissorChanges;
}

/*-------------------------------------------------------------------------*/

void
CGuiMaterial::DrawIndexed( GUCEF::UInt32 index )
{GUCEF_TRACE;

    const GUCEF::UInt32 path = GetDrawPath();
    void* offset = reinterpret_cast< void* >( static_cast< ptrdiff_t >( m_indirectBuffer->_getFinalBufferStart() + index * sizeof( Ogre::CbDrawIndexed ) ) );
    Ogre::CbDrawCallIndexed drawCall( (int) path, m_vao, offset );
    drawCall.numDraws = 1;

    // the three functions of the render queue: device indirect buffer, emulated with base instance, emulated without
    if ( 2 == path )
        m_renderSystem->_render( &drawCall );
    else
    if ( 1 == path )
        m_renderSystem->_renderEmulated( &drawCall );
    else
        m_renderSystem->_renderEmulatedNoBaseInstance( &drawCall );
}

/*-------------------------------------------------------------------------*/

void
CGuiMaterial::Draw( GUCEF::UInt32 index, const SGuiDrawCommand& command )
{GUCEF_TRACE;

    SetScissor( command.scissorX, command.scissorY, command.scissorWidth, command.scissorHeight );
    SetStencil( command.stencilMode, command.stencilRef );

    Ogre::HlmsPso* pso = GetPso( command.blendMode, command.colourWrite );
    if ( pso != m_currentPso )
    {
        m_renderSystem->_setPipelineStateObject( pso );
        m_vertexParams->setNamedConstant( "projection", m_projection );
        m_renderSystem->bindGpuProgramParameters( Ogre::GPT_VERTEX_PROGRAM, m_vertexParams, Ogre::GPV_ALL );
        m_currentPso = pso;
    }

    m_renderSystem->_setTexture( 0, m_textures[ command.textureIndex < NumTextures ? command.textureIndex : 0 ], false );
    m_renderSystem->_setHlmsSamplerblock( 0, m_samplerblock );

    m_renderSystem->_setVertexArrayObject( m_vao );
    m_renderSystem->_setIndirectBuffer( m_indirectBuffer );
    DrawIndexed( index );
}

/*-------------------------------------------------------------------------*/

void
CGuiMaterial::EndDrawing( void )
{GUCEF_TRACE;

    if ( m_restoreStencil )
        m_renderSystem->setStencilBufferParams( 0, Ogre::StencilParams() );
    m_currentPso = GUCEF_NULL;
    ++m_drawnFrames;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/
