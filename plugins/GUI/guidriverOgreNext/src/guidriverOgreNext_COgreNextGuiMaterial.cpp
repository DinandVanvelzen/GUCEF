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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#include <OgreRoot.h>
#include <OgreHlmsManager.h>
#include <OgreHighLevelGpuProgramManager.h>
#include <OgreResourceGroupManager.h>
#include <OgreException.h>
#include <OgreTextureGpuManager.h>
#include <OgreStagingTexture.h>
#include <OgreTextureBox.h>
#include <OgreViewport.h>
#include <OgreRenderPassDescriptor.h>
#include <Vao/OgreVaoManager.h>
#include <CommandBuffer/OgreCbDrawCall.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "guidriverOgreNext_COgreNextGuiMaterial.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextGuiMaterial::DataModuleName = "guidriverOgreNext";

static const UInt32 DefaultDrawCapacity = 2048;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextGuiMaterial::CPsoEntry::CPsoEntry( void )
    : pso( GUCEF_NULL )
    , pass()
    , vertexElements()
    , blockKey( 0 )
{GUCEF_TRACE;

    memset( &pass, 0, sizeof( pass ) );
}

/*-------------------------------------------------------------------------*/

COgreNextGuiMaterial::COgreNextGuiMaterial( TBlendMode blendMode )
    : m_blendMode( blendMode )
    , m_nearestFiltering( true )
    , m_renderSystem( GUCEF_NULL )
    , m_language()
    , m_vertexProgram()
    , m_fragmentProgram()
    , m_vertexParams()
    , m_effectProgram()
    , m_effectParams()
    , m_extraCount( 0 )
    , m_macroblock( GUCEF_NULL )
    , m_whiteTexture( GUCEF_NULL )
    , m_indirectBuffer( GUCEF_NULL )
    , m_records( GUCEF_NULL )
    , m_drawCapacity( 0 )
    , m_initialDrawCapacity( DefaultDrawCapacity )
    , m_drawsInFrame( 0 )
    , m_recordFrame( 0 )
    , m_recordFrameValid( false )
    , m_psos()
    , m_currentPso( GUCEF_NULL )
    , m_parametersDirty( true )
    , m_drawing( false )
    , m_target( GUCEF_NULL )
    , m_targetWidth( 0 )
    , m_targetHeight( 0 )
    , m_targetMip( 0 )
    , m_projection( Ogre::Matrix4::IDENTITY )
    , m_transform( Ogre::Matrix4::IDENTITY )
    , m_texture( GUCEF_NULL )
    , m_stencilMode( STENCILMODE_OFF )
    , m_stencilReference( 0 )
    , m_stencilKnown( false )
    , m_colourWrite( true )
    , m_scissorChanges( 0 )
    , m_passRestarts( 0 )
    , m_drawCalls( 0 )
    , m_growCount( 0 )
{GUCEF_TRACE;

    for ( size_t i=0; i<4; ++i )
        m_blendblocks[ i ] = GUCEF_NULL;
    for ( size_t i=0; i<2; ++i )
        m_samplerblocks[ i ] = GUCEF_NULL;
    for ( size_t i=0; i<7; ++i )
    {
        m_extraTextures[ i ] = GUCEF_NULL;
        m_extraSamplerblocks[ i ] = GUCEF_NULL;
    }
    for ( size_t i=0; i<4; ++i )
        m_translation[ i ] = 0.0f;
    for ( size_t i=0; i<4; ++i )
        m_scissor[ i ] = 0;
}

/*-------------------------------------------------------------------------*/

COgreNextGuiMaterial::~COgreNextGuiMaterial()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiMaterial::IsInitialized( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_renderSystem;
}

/*-------------------------------------------------------------------------*/

Ogre::RenderSystem*
COgreNextGuiMaterial::GetRenderSystem( void ) const
{GUCEF_TRACE;

    return m_renderSystem;
}

/*-------------------------------------------------------------------------*/

COgreNextGuiMaterial::TBlendMode
COgreNextGuiMaterial::GetBlendMode( void ) const
{GUCEF_TRACE;

    return m_blendMode;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::SetNearestFiltering( bool nearest )
{GUCEF_TRACE;

    m_nearestFiltering = nearest;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiMaterial::GetNearestFiltering( void ) const
{GUCEF_TRACE;

    return m_nearestFiltering;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiMaterial::IsDrawing( void ) const
{GUCEF_TRACE;

    return m_drawing;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextGuiMaterial::GetWhiteTexture( void ) const
{GUCEF_TRACE;

    return m_whiteTexture;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiMaterial::GetNumPipelineStateObjects( void ) const
{GUCEF_TRACE;

    return (UInt32) m_psos.size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiMaterial::GetScissorChangeCount( void ) const
{GUCEF_TRACE;

    return m_scissorChanges;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiMaterial::GetDrawCallCount( void ) const
{GUCEF_TRACE;

    return m_drawCalls;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiMaterial::GetDrawCapacity( void ) const
{GUCEF_TRACE;

    return m_drawCapacity;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiMaterial::GetGrowCount( void ) const
{GUCEF_TRACE;

    return m_growCount;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::SetInitialDrawCapacity( UInt32 capacity )
{GUCEF_TRACE;

    m_initialDrawCapacity = capacity > 0 ? capacity : 1;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextGuiMaterial::GetShadingLanguage( void )
{GUCEF_TRACE;

    Ogre::HighLevelGpuProgramManager& programs = Ogre::HighLevelGpuProgramManager::getSingleton();
    if ( programs.isLanguageSupported( "glslvk" ) )
        return "glslvk";
    if ( programs.isLanguageSupported( "hlsl" ) )
        return "hlsl";
    if ( programs.isLanguageSupported( "glsl" ) )
        return "glsl";
    if ( programs.isLanguageSupported( "metal" ) )
        return "metal";
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

Ogre::Matrix4
COgreNextGuiMaterial::MakeProjection( float offsetX       ,
                                      float offsetY       ,
                                      float scaleX        ,
                                      float scaleY        ,
                                      UInt32 targetWidth  ,
                                      UInt32 targetHeight ,
                                      bool flipY          )
{GUCEF_TRACE;

    // target pixels, origin top left, to clip space
    const float sx = 2.0f * scaleX / (float) targetWidth;
    const float sy = ( flipY ? 2.0f : -2.0f ) * scaleY / (float) targetHeight;
    const float tx = 2.0f * offsetX / (float) targetWidth - 1.0f;
    const float ty = ( flipY ? 2.0f : -2.0f ) * offsetY / (float) targetHeight + ( flipY ? -1.0f : 1.0f );
    return Ogre::Matrix4( sx,   0.0f, 0.0f, tx,
                          0.0f, sy,   0.0f, ty,
                          0.0f, 0.0f, 1.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

/** The text of a shader file of the data of the plugin */
static bool
LoadShaderSource( const CORE::CString& fileName, Ogre::String& source )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.MountModuleData( COgreNextGuiMaterial::DataModuleName ) )
        return false;
    const CORE::CString path = COgreNextGuiMaterial::DataModuleName + "/shaders/" + fileName;
    CORE::CDynamicBuffer buffer;
    if ( !vfs.LoadFile( buffer, path ) || 0 == buffer.GetDataSize() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiMaterial: The shader file " << path << " cannot be read" );
        return false;
    }
    source.assign( static_cast< const char* >( buffer.GetConstBufferPtr() ), buffer.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiMaterial::CreateProgram( const char* name                         ,
                                     Ogre::GpuProgramType type                ,
                                     const CORE::CString& fileName            ,
                                     const char* entryPoint                   ,
                                     const char* target                       ,
                                     Ogre::HighLevelGpuProgramPtr& program    )
{GUCEF_TRACE;

    Ogre::String source;
    if ( !LoadShaderSource( fileName, source ) )
        return false;

    Ogre::HighLevelGpuProgramManager& programManager = Ogre::HighLevelGpuProgramManager::getSingleton();
    program = programManager.createProgram( name, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, m_language.C_String(), type );

    // the settings that the script translator applies to the programs of low level materials
    program->setPrefabRootLayout( Ogre::PrefabRootLayout::Standard );
    program->setReplaceVersionMacro( true );
    program->setSource( source );
    if ( GUCEF_NULL != entryPoint )
        program->setParameter( "entry_point", entryPoint );
    if ( GUCEF_NULL != target )
        program->setParameter( "target", target );
    if ( "metal" == m_language && Ogre::GPT_FRAGMENT_PROGRAM == type )
        program->setParameter( "build_parameters_from_reflection", "false" );   // it has none
    program->load();
    if ( !program->isLoaded() || program->hasCompileError() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiMaterial: The program " << name << " from " << fileName << " does not compile" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiMaterial::CreateWhiteTexture( void )
{GUCEF_TRACE;

    static const UInt8 white[ 4 ] = { 255, 255, 255, 255 };

    Ogre::TextureGpuManager* textureManager = m_renderSystem->getTextureGpuManager();
    const CORE::CString name = "GucefGuiWhite_" + CORE::PointerToString( this );
    m_whiteTexture = textureManager->createTexture( name.C_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2D );
    m_whiteTexture->setResolution( 1, 1 );
    m_whiteTexture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
    m_whiteTexture->setNumMipmaps( 1u );
    m_whiteTexture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
    m_whiteTexture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );

    Ogre::StagingTexture* stagingTexture = textureManager->getStagingTexture( 1u, 1u, 1u, 1u, m_whiteTexture->getPixelFormat() );
    stagingTexture->startMapRegion();
    Ogre::TextureBox box = stagingTexture->mapRegion( 1u, 1u, 1u, 1u, m_whiteTexture->getPixelFormat() );
    if ( GUCEF_NULL == box.data )
    {
        stagingTexture->stopMapRegion();
        textureManager->removeStagingTexture( stagingTexture );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiMaterial: The staging texture for the white texture cannot be mapped" );
        return false;
    }
    box.copyFrom( white, 1u, 1u, 4u );
    stagingTexture->stopMapRegion();
    stagingTexture->upload( box, m_whiteTexture, 0, GUCEF_NULL, GUCEF_NULL, true );
    textureManager->removeStagingTexture( stagingTexture );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::CreateBlocks( void )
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
        if ( ( i / 2 ) == (size_t) BLENDMODE_PREMULTIPLIED )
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

    // index 0: point sampling, index 1: bilinear sampling, both clamped
    for ( size_t i=0; i<2; ++i )
    {
        Ogre::HlmsSamplerblock samplerblock;
        samplerblock.mMinFilter = 0 == i ? Ogre::FO_POINT : Ogre::FO_LINEAR;
        samplerblock.mMagFilter = 0 == i ? Ogre::FO_POINT : Ogre::FO_LINEAR;
        samplerblock.mMipFilter = Ogre::FO_NONE;
        samplerblock.mU = Ogre::TAM_CLAMP;
        samplerblock.mV = Ogre::TAM_CLAMP;
        samplerblock.mW = Ogre::TAM_CLAMP;
        m_samplerblocks[ i ] = hlmsManager->getSamplerblock( samplerblock );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::ReleaseBlocks( void )
{GUCEF_TRACE;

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
    for ( size_t i=0; i<2; ++i )
    {
        if ( GUCEF_NULL != m_samplerblocks[ i ] )
            hlmsManager->destroySamplerblock( m_samplerblocks[ i ] );
        m_samplerblocks[ i ] = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiMaterial::CreateIndirectBuffer( UInt32 capacity )
{GUCEF_TRACE;

    // dynamic and persistently mapped, cache coherent: the records are written through the pointer of the mapping of the
    // frame while the pass runs, with no flush in between
    Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
    m_indirectBuffer = vaoManager->createIndirectBuffer( (size_t) capacity * sizeof( Ogre::CbDrawIndexed ), Ogre::BT_DYNAMIC_PERSISTENT_COHERENT, GUCEF_NULL, false );
    m_drawCapacity = capacity;
    m_drawsInFrame = 0;
    m_records = GUCEF_NULL;
    m_recordFrameValid = false;
    return GUCEF_NULL != m_indirectBuffer;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::DestroyIndirectBuffer( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_indirectBuffer )
    {
        Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();

        // the persistent mapping of a dynamic buffer is kept until it is released here
        if ( Ogre::MS_UNMAPPED != m_indirectBuffer->getMappingState() )
            m_indirectBuffer->unmap( Ogre::UO_UNMAP_ALL );
        vaoManager->destroyIndirectBuffer( m_indirectBuffer );
    }
    m_indirectBuffer = GUCEF_NULL;
    m_records = GUCEF_NULL;
    m_recordFrameValid = false;
    m_drawsInFrame = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiMaterial::Initialize( Ogre::RenderSystem* renderSystem )
{GUCEF_TRACE;

    Release();
    if ( GUCEF_NULL == renderSystem )
        return false;

    try
    {
        m_renderSystem = renderSystem;
        m_language = GetShadingLanguage();
        if ( m_language.IsNULLOrEmpty() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiMaterial: The render system has no shading language that the GUI programs exist in" );
            Release();
            return false;
        }

        Ogre::VaoManager* vaoManager = renderSystem->getVaoManager();
        if ( vaoManager->supportsIndirectBuffers() && !vaoManager->supportsPersistentMapping() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiMaterial: The render system has indirect buffers without persistent mapping, which the draw records need" );
            Release();
            return false;
        }

        // one name per material: the programs of several materials live in the same manager
        const CORE::CString suffix = "_" + CORE::PointerToString( this );
        const CORE::CString vertexName = "GucefGuiVertex" + suffix;
        const CORE::CString fragmentName = "GucefGuiFragment" + suffix;
        bool programsMade = false;
        if ( "hlsl" == m_language )
        {
            programsMade = CreateProgram( vertexName.C_String(), Ogre::GPT_VERTEX_PROGRAM, "GucefGui.hlsl", "GucefGuiVS", "vs_4_0", m_vertexProgram ) &&
                           CreateProgram( fragmentName.C_String(), Ogre::GPT_FRAGMENT_PROGRAM, "GucefGui.hlsl", "GucefGuiPS", "ps_4_0", m_fragmentProgram );
        }
        else
        if ( "metal" == m_language )
        {
            programsMade = CreateProgram( vertexName.C_String(), Ogre::GPT_VERTEX_PROGRAM, "GucefGui.metal", "GucefGuiVS", GUCEF_NULL, m_vertexProgram ) &&
                           CreateProgram( fragmentName.C_String(), Ogre::GPT_FRAGMENT_PROGRAM, "GucefGui.metal", "GucefGuiPS", GUCEF_NULL, m_fragmentProgram );
        }
        else
        {
            programsMade = CreateProgram( vertexName.C_String(), Ogre::GPT_VERTEX_PROGRAM, "GucefGui_vs.glsl", GUCEF_NULL, GUCEF_NULL, m_vertexProgram ) &&
                           CreateProgram( fragmentName.C_String(), Ogre::GPT_FRAGMENT_PROGRAM, "GucefGui_fs.glsl", GUCEF_NULL, GUCEF_NULL, m_fragmentProgram );
        }
        if ( !programsMade )
        {
            Release();
            return false;
        }
        m_vertexParams = m_vertexProgram->getDefaultParameters();

        CreateBlocks();
        if ( !CreateWhiteTexture() || !CreateIndirectBuffer( m_initialDrawCapacity ) )
        {
            Release();
            return false;
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiMaterial: Initialize failed: " << e.getFullDescription().c_str() );
    }
    Release();
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::Release( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderSystem )
        return;

    try
    {
        m_drawing = false;
        ClearFragmentProgram();
        for ( size_t i=0; i<m_psos.size(); ++i )
            DestroyPso( m_psos[ i ].pso );
        m_psos.clear();
        m_currentPso = GUCEF_NULL;

        DestroyIndirectBuffer();

        if ( GUCEF_NULL != m_whiteTexture )
            m_renderSystem->getTextureGpuManager()->destroyTexture( m_whiteTexture );
        m_whiteTexture = GUCEF_NULL;

        ReleaseBlocks();

        m_vertexParams.reset();
        m_vertexProgram.reset();
        m_fragmentProgram.reset();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiMaterial: Release failed: " << e.getFullDescription().c_str() );
    }
    m_renderSystem = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsPassPso
COgreNextGuiMaterial::MakePassPso( void ) const
{GUCEF_TRACE;

    // what Hlms::getPassPsoForScene makes, which is protected: formats and sample description of the current render pass
    // descriptor and the stencil state of the render system. The strong macroblock bits stay 0: the render systems do not
    // read them and the macroblock of this material has no depth check, no depth write and no culling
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

bool
COgreNextGuiMaterial::HasVertexLayout( const Ogre::VertexArrayObject* vao, const Ogre::VertexElement2VecVec& layout )
{GUCEF_TRACE;

    const Ogre::VertexBufferPackedVec& buffers = vao->getVertexBuffers();
    if ( buffers.size() != layout.size() )
        return false;
    for ( size_t i=0; i<buffers.size(); ++i )
    {
        if ( !( buffers[ i ]->getVertexElements() == layout[ i ] ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::DestroyPso( Ogre::HlmsPso* pso )
{GUCEF_TRACE;

    m_renderSystem->_hlmsPipelineStateObjectDestroyed( pso );
    delete pso;
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsPso*
COgreNextGuiMaterial::GetPso( const Ogre::VertexArrayObject* vao, const Ogre::HighLevelGpuProgramPtr& pixelShader )
{GUCEF_TRACE;

    // the programs of effects give premultiplied colours, whatever the material blends otherwise
    const TBlendMode blendMode = pixelShader.get() == m_effectProgram.get() ? BLENDMODE_PREMULTIPLIED : m_blendMode;
    const UInt32 blockKey = (UInt32) blendMode * 2 + ( m_colourWrite ? 0 : 1 );
    const Ogre::HlmsPassPso passPso = MakePassPso();

    for ( size_t i=0; i<m_psos.size(); ++i )
    {
        if ( m_psos[ i ].blockKey == blockKey && m_psos[ i ].pixelShader.get() == pixelShader.get() && m_psos[ i ].pass == passPso && HasVertexLayout( vao, m_psos[ i ].vertexElements ) )
            return m_psos[ i ].pso;
    }

    CPsoEntry entry;
    entry.pso = new Ogre::HlmsPso();
    entry.pso->initialize();
    entry.pso->vertexShader = m_vertexProgram;
    entry.pso->pixelShader = pixelShader;
    entry.pixelShader = pixelShader;
    entry.pso->clipDistances = entry.pso->vertexShader->getNumClipDistances();
    entry.pso->operationType = vao->getOperationType();
    entry.pso->enablePrimitiveRestart = false;
    entry.vertexElements = vao->getVertexDeclaration();
    entry.pso->vertexElements = entry.vertexElements;
    entry.pso->macroblock = m_macroblock;
    entry.pso->blendblock = m_blendblocks[ blockKey ];
    entry.pso->sampleMask = 0xffffffff;
    entry.pso->pass = passPso;
    entry.pass = passPso;
    entry.blockKey = blockKey;
    try
    {
        m_renderSystem->_hlmsPipelineStateObjectCreated( entry.pso );
    }
    catch ( ... )
    {
        delete entry.pso;
        throw;
    }
    m_psos.push_back( entry );
    return entry.pso;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::SetProjection( const Ogre::Matrix4& projection )
{GUCEF_TRACE;

    m_projection = projection;
    m_parametersDirty = true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::SetTransform( const Ogre::Matrix4* transform )
{GUCEF_TRACE;

    m_transform = GUCEF_NULL != transform ? *transform : Ogre::Matrix4::IDENTITY;
    m_parametersDirty = true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::SetTranslation( float x, float y )
{GUCEF_TRACE;

    if ( m_translation[ 0 ] != x || m_translation[ 1 ] != y )
    {
        m_translation[ 0 ] = x;
        m_translation[ 1 ] = y;
        m_parametersDirty = true;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::SetColourWriteEnabled( bool enabled )
{GUCEF_TRACE;

    m_colourWrite = enabled;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::SetTexture( Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    m_texture = texture;
    // a texture of the sRGB format is read in linear light: a target that takes the values of the display gets them encoded again
    const bool encode = GUCEF_NULL != texture && Ogre::PixelFormatGpuUtils::isSRgb( texture->getPixelFormat() ) &&
                        GUCEF_NULL != m_target && !Ogre::PixelFormatGpuUtils::isSRgb( m_target->getPixelFormat() );
    if ( encode != ( 0.0f != m_translation[ 2 ] ) )
    {
        m_translation[ 2 ] = encode ? 1.0f : 0.0f;
        m_parametersDirty = true;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiMaterial::BeginDrawing( const COgreNextGuiDrawContext& drawContext )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderSystem || m_renderSystem != drawContext.GetRenderSystem() || GUCEF_NULL == m_renderSystem->getCurrentPassDescriptor() )
        return false;

    Ogre::Viewport* viewport = m_renderSystem->getCurrentRenderViewports();
    m_target = viewport->getCurrentTarget();
    if ( GUCEF_NULL == m_target )
        return false;
    m_targetMip = viewport->getCurrentMip();
    m_targetWidth = m_target->getWidth() >> m_targetMip;
    m_targetHeight = m_target->getHeight() >> m_targetMip;
    if ( 0 == m_targetWidth || 0 == m_targetHeight )
        return false;

    m_drawing = true;
    m_currentPso = GUCEF_NULL;
    m_parametersDirty = true;
    m_stencilKnown = false;
    m_colourWrite = true;
    m_texture = GUCEF_NULL;
    m_transform = Ogre::Matrix4::IDENTITY;
    m_translation[ 0 ] = 0.0f;
    m_translation[ 1 ] = 0.0f;
    m_translation[ 2 ] = 0.0f;

    // the scissor of the pass is the viewport, the whole target
    m_scissor[ 0 ] = 0;
    m_scissor[ 1 ] = 0;
    m_scissor[ 2 ] = (Int32) m_targetWidth;
    m_scissor[ 3 ] = (Int32) m_targetHeight;

    m_projection = MakeProjection( 0.0f, 0.0f, 1.0f, 1.0f, m_targetWidth, m_targetHeight, m_renderSystem->getCurrentPassDescriptor()->requiresTextureFlipping() );
    SetStencil( STENCILMODE_OFF, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::EndDrawing( void )
{GUCEF_TRACE;

    if ( !m_drawing )
        return;
    m_renderSystem->setStencilBufferParams( 0, Ogre::StencilParams() );
    m_stencilKnown = false;
    m_currentPso = GUCEF_NULL;
    m_drawing = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::SetScissor( bool enabled, Int32 x, Int32 y, Int32 width, Int32 height )
{GUCEF_TRACE;

    if ( !m_drawing )
        return;

    if ( !enabled || width <= 0 || height <= 0 )
    {
        x = 0;
        y = 0;
        width = (Int32) m_targetWidth;
        height = (Int32) m_targetHeight;
    }

    // the rectangle stays inside the target
    if ( x < 0 )
    {
        width += x;
        x = 0;
    }
    if ( y < 0 )
    {
        height += y;
        y = 0;
    }
    if ( x + width > (Int32) m_targetWidth )
        width = (Int32) m_targetWidth - x;
    if ( y + height > (Int32) m_targetHeight )
        height = (Int32) m_targetHeight - y;
    if ( width < 1 || height < 1 )
    {
        // nothing is visible: one pixel at the corner keeps the scissor valid
        x = 0;
        y = 0;
        width = 1;
        height = 1;
    }

    if ( m_scissor[ 0 ] == x && m_scissor[ 1 ] == y && m_scissor[ 2 ] == width && m_scissor[ 3 ] == height )
        return;

    m_scissor[ 0 ] = x;
    m_scissor[ 1 ] = y;
    m_scissor[ 2 ] = width;
    m_scissor[ 3 ] = height;
    BeginPassWithScissor();
    ++m_scissorChanges;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::BeginPassWithScissor( void )
{GUCEF_TRACE;

    // the same render pass descriptor again, with the viewport it has now and the scissor in use, in relative units of the
    // target, origin top left: the render systems convert to their own origin
    Ogre::Viewport* viewport = m_renderSystem->getCurrentRenderViewports();
    const Ogre::Vector4 viewportSize( viewport->getLeft(), viewport->getTop(), viewport->getWidth(), viewport->getHeight() );
    const Ogre::Vector4 scissor( (float) m_scissor[ 0 ] / (float) m_targetWidth, (float) m_scissor[ 1 ] / (float) m_targetHeight,
                                 (float) m_scissor[ 2 ] / (float) m_targetWidth, (float) m_scissor[ 3 ] / (float) m_targetHeight );
    m_renderSystem->beginRenderPassDescriptor( m_renderSystem->getCurrentPassDescriptor(), m_target, m_targetMip, &viewportSize, &scissor, 1, false, false );
    m_renderSystem->executeRenderPassDescriptorDelayedActions();

    // a begin that has to end the render encoder of Vulkan ends the bound pipeline state object with it: bind it again at the next draw
    m_currentPso = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::RestartRenderPass( void )
{GUCEF_TRACE;

    if ( !m_drawing )
        return;
    BeginPassWithScissor();
    ++m_passRestarts;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiMaterial::GetRenderPassRestartCount( void ) const
{GUCEF_TRACE;

    return m_passRestarts;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::SetStencil( TStencilMode mode, UInt32 reference )
{GUCEF_TRACE;

    if ( !m_drawing )
        return;
    if ( m_stencilKnown && m_stencilMode == mode && ( STENCILMODE_OFF == mode || m_stencilReference == reference ) )
        return;

    Ogre::StencilParams params;
    if ( STENCILMODE_OFF != mode )
    {
        params.enabled = true;
        params.readMask = 0xFF;
        params.writeMask = ( STENCILMODE_WRITE_REF == mode || STENCILMODE_EQUAL_INCREMENT == mode ) ? 0xFF : 0x00;

        Ogre::StencilStateOp op;
        op.stencilFailOp = Ogre::SOP_KEEP;
        op.stencilDepthFailOp = Ogre::SOP_KEEP;
        op.stencilPassOp = Ogre::SOP_KEEP;
        if ( STENCILMODE_WRITE_REF == mode )
            op.stencilPassOp = Ogre::SOP_REPLACE;
        else
        if ( STENCILMODE_EQUAL_INCREMENT == mode )
            op.stencilPassOp = Ogre::SOP_INCREMENT;
        switch ( mode )
        {
            case STENCILMODE_WRITE_REF:     op.compareOp = Ogre::CMPF_ALWAYS_PASS; break;
            case STENCILMODE_EQUAL_REF:
            case STENCILMODE_EQUAL_INCREMENT: op.compareOp = Ogre::CMPF_EQUAL; break;
            default:                        op.compareOp = Ogre::CMPF_NOT_EQUAL; break;
        }
        params.stencilFront = op;
        params.stencilBack = op;
    }
    m_renderSystem->setStencilBufferParams( reference, params );
    m_stencilMode = mode;
    m_stencilReference = reference;
    m_stencilKnown = true;
}

/*-------------------------------------------------------------------------*/

unsigned char*
COgreNextGuiMaterial::NextDrawRecord( UInt32& offsetBytes )
{GUCEF_TRACE;

    Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
    const bool deviceBuffer = vaoManager->supportsIndirectBuffers();

    // a new frame of the VAO manager: the buffer is mapped once, with the slice of this frame
    const UInt32 frame = vaoManager->getFrameCount();
    if ( !m_recordFrameValid || m_recordFrame != frame )
    {
        m_recordFrame = frame;
        m_recordFrameValid = true;
        m_drawsInFrame = 0;
        if ( deviceBuffer )
        {
            m_records = static_cast< unsigned char* >( m_indirectBuffer->map( 0, m_indirectBuffer->getNumElements() ) );
            m_indirectBuffer->unmap( Ogre::UO_KEEP_PERSISTENT );
        }
        else
            m_records = m_indirectBuffer->getSwBufferPtr();
    }

    // more draws than the buffer has room for in this frame: a buffer with twice the room takes the rest of the frame, the
    // draws that are recorded stay valid as the manager lets a destroyed buffer live until the frames in flight are done
    if ( m_drawsInFrame >= m_drawCapacity )
    {
        const UInt32 capacity = m_drawCapacity * 2;
        DestroyIndirectBuffer();
        CreateIndirectBuffer( capacity );
        ++m_growCount;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiMaterial: The indirect buffer has room for " << capacity << " draws per frame now" );
        return NextDrawRecord( offsetBytes );
    }

    offsetBytes = m_drawsInFrame * (UInt32) sizeof( Ogre::CbDrawIndexed );
    ++m_drawsInFrame;
    return m_records + offsetBytes;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::SetFragmentProgram( const Ogre::HighLevelGpuProgramPtr& program, const Ogre::GpuProgramParametersSharedPtr& parameters )
{GUCEF_TRACE;

    m_effectProgram = program;
    m_effectParams = parameters;
    if ( GUCEF_NULL == m_effectProgram.get() || GUCEF_NULL == m_effectParams.get() )
        ClearFragmentProgram();
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::ClearFragmentProgram( void )
{GUCEF_TRACE;

    m_effectProgram.reset();
    m_effectParams.reset();
    for ( size_t i=0; i<7; ++i )
    {
        m_extraTextures[ i ] = GUCEF_NULL;
        m_extraSamplerblocks[ i ] = GUCEF_NULL;
    }
    m_extraCount = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiMaterial::SetExtraTexture( UInt32 index, Ogre::TextureGpu* texture, const Ogre::HlmsSamplerblock* samplerblock )
{GUCEF_TRACE;

    if ( index >= GetMaxExtraTextures() )
        return false;
    m_extraTextures[ index ] = texture;
    m_extraSamplerblocks[ index ] = samplerblock;
    if ( index >= m_extraCount )
        m_extraCount = index + 1;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiMaterial::GetMaxExtraTextures( void )
{GUCEF_TRACE;

    return 7;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiMaterial::ReleasePipelineStateObjects( const Ogre::HighLevelGpuProgramPtr& program )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderSystem || GUCEF_NULL == program.get() )
        return;
    for ( TPsoEntryVector::iterator i = m_psos.begin(); i != m_psos.end(); )
    {
        if ( (*i).pixelShader.get() != program.get() )
        {
            ++i;
            continue;
        }
        if ( m_currentPso == (*i).pso )
            m_currentPso = GUCEF_NULL;
        DestroyPso( (*i).pso );
        i = m_psos.erase( i );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiMaterial::Render( Ogre::VertexArrayObject* vao, UInt32 indexStart, UInt32 indexCount, UInt32 vertexStart )
{GUCEF_TRACE;

    if ( !m_drawing || GUCEF_NULL == vao || GUCEF_NULL == vao->getIndexBuffer() || vao->getVertexBuffers().empty() || 0 == indexCount )
        return false;

    const bool effect = GUCEF_NULL != m_effectProgram.get();
    Ogre::HlmsPso* pso = GetPso( vao, effect ? m_effectProgram : m_fragmentProgram );
    if ( pso != m_currentPso )
    {
        m_renderSystem->_setPipelineStateObject( pso );
        m_currentPso = pso;
        m_parametersDirty = true;
    }
    if ( m_parametersDirty )
    {
        m_vertexParams->setNamedConstant( "projection", m_projection );
        m_vertexParams->setNamedConstant( "transform", m_transform );
        m_vertexParams->setNamedConstant( "translation", Ogre::Vector4( m_translation[ 0 ], m_translation[ 1 ], m_translation[ 2 ], 0.0f ) );
        m_renderSystem->bindGpuProgramParameters( Ogre::GPT_VERTEX_PROGRAM, m_vertexParams, Ogre::GPV_ALL );
        m_parametersDirty = false;
    }

    m_renderSystem->_setTexture( 0, GUCEF_NULL != m_texture ? m_texture : m_whiteTexture, false );
    m_renderSystem->_setHlmsSamplerblock( 0, m_samplerblocks[ m_nearestFiltering ? 0 : 1 ] );
    if ( effect )
    {
        for ( UInt32 i=0; i<m_extraCount; ++i )
        {
            if ( GUCEF_NULL == m_extraTextures[ i ] || GUCEF_NULL == m_extraSamplerblocks[ i ] )
                continue;
            m_renderSystem->_setTexture( (size_t) ( 1 + i ), m_extraTextures[ i ], false );
            m_renderSystem->_setHlmsSamplerblock( (Ogre::uint8) ( 1 + i ), m_extraSamplerblocks[ i ] );
        }
        m_renderSystem->bindGpuProgramParameters( Ogre::GPT_FRAGMENT_PROGRAM, m_effectParams, Ogre::GPV_ALL );
    }
    m_renderSystem->_setVertexArrayObject( vao );

    // the draw record of the call
    UInt32 recordOffset = 0;
    unsigned char* recordPtr = NextDrawRecord( recordOffset );
    Ogre::CbDrawIndexed* record = reinterpret_cast< Ogre::CbDrawIndexed* >( recordPtr );
    record->primCount = indexCount;
    record->instanceCount = 1;
    record->firstVertexIndex = (UInt32) vao->getIndexBuffer()->_getFinalBufferStart() + indexStart;
    record->baseVertex = (UInt32) vao->getVertexBuffers()[ 0 ]->_getFinalBufferStart() + vertexStart;
    record->baseInstance = 0;

    // the three draw functions of the render queue: device indirect buffer, emulated with base instance, emulated without
    Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
    const int path = vaoManager->supportsIndirectBuffers() ? 2 : ( vaoManager->supportsBaseInstance() ? 1 : 0 );
    void* offset = reinterpret_cast< void* >( static_cast< ptrdiff_t >( m_indirectBuffer->_getFinalBufferStart() + recordOffset ) );
    Ogre::CbDrawCallIndexed drawCall( path, vao, offset );
    drawCall.numDraws = 1;

    m_renderSystem->_setIndirectBuffer( m_indirectBuffer );
    if ( 2 == path )
        m_renderSystem->_render( &drawCall );
    else
    if ( 1 == path )
        m_renderSystem->_renderEmulated( &drawCall );
    else
        m_renderSystem->_renderEmulatedNoBaseInstance( &drawCall );
    ++m_drawCalls;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
