/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include <algorithm>

#include "CommandBuffer/OgreCbTexture.h"
#include "CommandBuffer/OgreCommandBuffer.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorNodeDef.h"
#include "Compositor/OgreCompositorWorkspace.h"
#include "Compositor/OgreCompositorWorkspaceDef.h"
#include "Compositor/Pass/PassQuad/OgreCompositorPassQuadDef.h"
#include "Compositor/Pass/PassScene/OgreCompositorPassScene.h"
#include "OgreCamera.h"
#include "OgreDepthBuffer.h"
#include "OgreException.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsSamplerblock.h"
#include "OgreMatrix3.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpuManager.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#include "pluginglueOGRENEXT_COgreNextMaterialExtension.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H
#include "pluginglueOGRENEXT_COgreNextQuadTargets.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H
#include "pluginglueOGRENEXT_COgreNextRuntimeVirtualTexture.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 FirstPassIdentifier = 0x47560000;
const UInt32 VectorsPerVolume = 9;
const char* const ExtensionProperty = "gucef_extension";
const char* const VectorsProperty = "gucef_rvt";
const char* const OutputProperty = "gucef_rvt_output";
const char* const OutputVolumeProperty = "gucef_rvt_output_first";
const char* const SampleProperty = "gucef_rvt_sample";
const char* const SurfaceProperties[ COgreNextRuntimeVirtualTexture::MaxVolumes ] = { "gucef_rvt0_surface", "gucef_rvt1_surface" };
const char* const HeightProperties[ COgreNextRuntimeVirtualTexture::MaxVolumes ] = { "gucef_rvt0_height", "gucef_rvt1_height" };
const char* const BlocksProperties[ COgreNextRuntimeVirtualTexture::MaxVolumes ] = { "gucef_rvt0_blocks", "gucef_rvt1_blocks" };
const char* const ColourNames[ COgreNextRuntimeVirtualTexture::MaxVolumes ] = { "gucefRvtColour0", "gucefRvtColour1" };
const char* const NormalNames[ COgreNextRuntimeVirtualTexture::MaxVolumes ] = { "gucefRvtNormals0", "gucefRvtNormals1" };
const char* const HeightNames[ COgreNextRuntimeVirtualTexture::MaxVolumes ] = { "gucefRvtHeights0", "gucefRvtHeights1" };
const char* const TextureSuffixes[ 3 ] = { "/Colour", "/Normal", "/Height" };

/** The part of the half width of a level before its border in which the next level is blended in */
const Float32 LevelBlendBand = 0.1f;

/** The largest side of the textures that the strips are drawn into: a larger region is drawn in parts */
const UInt32 MaxStripSize = 1024;

/** The texels along a block of the compressed formats */
const UInt32 BlockSide = 4;

/** The materials of the quads: the next mipmap, and the blocks of each part of the surface */
const char* const MaterialKinds[ 4 ] = { "/Reduce", "/Colour", "/Normal", "/RoughnessMetallic" };
const char* const MaterialDefines[ 4 ] = { "GUCEF_RVT_REDUCE=1", "GUCEF_UINT_TARGET=1,GUCEF_RVT_COLOUR=1", "GUCEF_UINT_TARGET=1,GUCEF_RVT_CHANNELS=1", "GUCEF_UINT_TARGET=1,GUCEF_RVT_CHANNELS=1,GUCEF_RVT_SECOND=1" };

/** The start of a level that is not drawn: no place is in it */
const Float32 NoOrigin = 1.0e30f;

/*-------------------------------------------------------------------------*/

/** The output of a pass of the virtual textures, -1 for another pass */
Int32
GetOutput( const Ogre::SceneManager& sceneManager, UInt32 outputCount, UInt32& volume )
{GUCEF_TRACE;

    const Ogre::CompositorPass* pass = sceneManager.getCurrentCompositorPass();
    if ( GUCEF_NULL == pass )
        return -1;
    const UInt32 index = pass->getDefinition()->mIdentifier - FirstPassIdentifier;
    volume = index / outputCount;
    return index < outputCount * COgreNextRuntimeVirtualTexture::MaxVolumes ? (Int32) ( index % outputCount ) : -1;
}

/*-------------------------------------------------------------------------*/

/** The name of the texture 'kind' with the mipmap 'mip' in the node of a volume */
CORE::CString
TargetName( UInt32 kind, UInt32 mip )
{GUCEF_TRACE;

    return "T" + CORE::ToString( kind ) + "_" + CORE::ToString( mip );
}

/*-------------------------------------------------------------------------*/

/** Gives a texture to the node of a workspace and adds a target pass with one pass that draws into it */
Ogre::CompositorTargetDef*
AddTarget( Ogre::CompositorWorkspaceDef& workspace, Ogre::CompositorNodeDef& node, Ogre::CompositorChannelVec& channels, Ogre::TextureGpu* texture, const CORE::CString& name, const char* depth )
{GUCEF_TRACE;

    const UInt32 channel = (UInt32) channels.size();
    node.addTextureSourceName( name.STL_String(), channel, Ogre::TextureDefinitionBase::TEXTURE_INPUT );
    workspace.connectExternal( channel, node.getName(), channel );
    channels.push_back( texture );

    const CORE::CString view = name + "View";
    Ogre::RenderTargetViewDef* target = node.addRenderTextureView( view.STL_String() );
    Ogre::RenderTargetViewEntry entry;
    entry.textureName = name.STL_String();
    target->colourAttachments.push_back( entry );
    if ( GUCEF_NULL != depth )
        target->depthAttachment.textureName = depth;
    else
        target->depthBufferId = Ogre::DepthBuffer::POOL_NO_DEPTH;
    Ogre::CompositorTargetDef* targetPass = node.addTargetPass( view.STL_String() );
    targetPass->setNumPasses( 1 );
    return targetPass;
}

/*-------------------------------------------------------------------------*/

/** The quad of a target pass, which reads the texture 'source' of the node */
Ogre::CompositorPassDef*
AddQuad( Ogre::CompositorTargetDef* target, const CORE::CString& material, const CORE::CString& source )
{GUCEF_TRACE;

    Ogre::CompositorPassQuadDef* quad = static_cast< Ogre::CompositorPassQuadDef* >( target->addPass( Ogre::PASS_QUAD ) );
    quad->setAllLoadActions( Ogre::LoadAction::DontCare );
    quad->mMaterialName = material.STL_String();
    quad->addQuadTextureSource( 0, source.STL_String() );
    return quad;
}

/*-------------------------------------------------------------------------*/

UInt32
Wrap( Int32 texel, UInt32 resolution )
{GUCEF_TRACE;

    // the resolution is a power of 2
    return (UInt32) texel & ( resolution - 1 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextRuntimeVirtualTexture::CVolume::CVolume( void )
    : name()
    , workspaceName()
    , volume()
    , depth( GUCEF_NULL )
    , mipCount( 1 )
    , isCompressed( false )
    , stripSize( 0 )
    , passes()
    , workspace( GUCEF_NULL )
    , regions()
{GUCEF_TRACE;

    for ( UInt32 o=0; o<OUTPUT_COUNT; ++o )
        textures[ o ] = GUCEF_NULL;
    for ( UInt32 m=0; m<MaxMipCount; ++m )
    {
        for ( UInt32 o=0; o<OUTPUT_COUNT; ++o )
            targets[ o ][ m ] = GUCEF_NULL;
        for ( UInt32 b=0; b<BLOCKS_COUNT; ++b )
            blocks[ b ][ m ] = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

COgreNextRuntimeVirtualTexture::COgreNextRuntimeVirtualTexture( void )
    : COgreNextHlmsPassFeature( Order )
    , Ogre::CompositorWorkspaceListener()
    , m_hlms( GUCEF_NULL )
    , m_sceneManager( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_samplerblock( GUCEF_NULL )
    , m_volumeCount( 0 )
    , m_visibilityMask( Ogre::VisibilityFlags::RESERVED_VISIBILITY_FLAGS )
    , m_mipCount( DefaultMipCount )
    , m_isCompressed( true )
    , m_isActive( true )
    , m_drawnTexels( 0 )
    , m_problem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextRuntimeVirtualTexture::~COgreNextRuntimeVirtualTexture()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRuntimeVirtualTexture::Create( COgreNextHlmsPbs& hlms, Ogre::SceneManager* sceneManager, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( GUCEF_NULL == sceneManager )
    {
        problem = "there is no scene manager";
        return false;
    }
    static UInt32 counter = 0;
    m_camera = sceneManager->createCamera( ( "GucefVirtualTexture" + CORE::ToString( ++counter ) ).STL_String() );
    m_camera->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
    m_camera->setFixedYawAxis( false );
    Ogre::HlmsSamplerblock samplerblock;
    samplerblock.setFiltering( Ogre::TFO_ANISOTROPIC );
    samplerblock.mMaxAnisotropy = MaxAnisotropy;
    samplerblock.setAddressingMode( Ogre::TAM_WRAP );
    m_samplerblock = Ogre::Root::getSingleton().getHlmsManager()->getSamplerblock( samplerblock );
    m_hlms = &hlms;
    m_sceneManager = sceneManager;
    m_drawnTexels = 0;
    m_hlms->GetListener().AddFeature( *this );
    Ogre::Root::getSingleton().getCompositorManager2()->addListener( this );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::Destroy( void )
{GUCEF_TRACE;

    if ( !IsCreated() )
        return;
    for ( UInt32 v=0; v<m_volumeCount; ++v )
        DestroyVolume( m_volumes[ v ] );
    m_volumeCount = 0;
    for ( UInt32 k=0; k<=BLOCKS_COUNT; ++k )
    {
        if ( !m_materialNames[ k ].IsNULLOrEmpty() )
            COgreNextQuadPass::RemoveMaterial( m_materialNames[ k ] );
        m_materialNames[ k ].Clear();
    }
    Ogre::Root::getSingleton().getCompositorManager2()->removeListener( this );
    m_hlms->GetListener().RemoveFeature( *this );
    Ogre::Root::getSingleton().getHlmsManager()->destroySamplerblock( m_samplerblock );
    m_sceneManager->destroyCamera( m_camera );
    m_samplerblock = GUCEF_NULL;
    m_camera = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    m_hlms = GUCEF_NULL;
    m_problem.Clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRuntimeVirtualTexture::IsCreated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_hlms;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::SetMipCount( UInt32 mipCount )
{GUCEF_TRACE;

    m_mipCount = std::max( (UInt32) 1, std::min( mipCount, (UInt32) MaxMipCount ) );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRuntimeVirtualTexture::GetMipCount( void ) const
{GUCEF_TRACE;

    return m_mipCount;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::SetCompressed( bool isCompressed )
{GUCEF_TRACE;

    m_isCompressed = isCompressed;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRuntimeVirtualTexture::IsCompressed( void ) const
{GUCEF_TRACE;

    return m_isCompressed;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRuntimeVirtualTexture::IsCompressionSupported( void )
{GUCEF_TRACE;

    const Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
    const Ogre::RenderSystemCapabilities* capabilities = GUCEF_NULL != renderSystem ? renderSystem->getCapabilities() : GUCEF_NULL;
    if ( GUCEF_NULL == capabilities || !capabilities->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_BC4_BC5 ) || !capabilities->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_BC6H_BC7 ) )
        return false;
    const Ogre::String& name = renderSystem->getName();
    if ( Ogre::String::npos != name.find( "Vulkan" ) )
        return true;
    // the copy of an image into one of another format
    const Ogre::DriverVersion& version = capabilities->getDriverVersion();
    return Ogre::String::npos != name.find( "OpenGL" ) && ( version.major > 4 || ( 4 == version.major && version.minor >= 3 ) );
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextRuntimeVirtualTexture::GetTextureSize( UInt32 volume, UInt64& working ) const
{GUCEF_TRACE;

    working = 0;
    if ( volume >= m_volumeCount )
        return 0;
    const CVolume& source = m_volumes[ volume ];
    UInt64 size = 0;
    for ( UInt32 o=0; o<OUTPUT_COUNT; ++o )
        size += GUCEF_NULL != source.textures[ o ] ? source.textures[ o ]->getSizeBytes() : 0;
    for ( UInt32 m=0; m<MaxMipCount; ++m )
    {
        for ( UInt32 o=0; o<OUTPUT_COUNT; ++o )
            working += GUCEF_NULL != source.targets[ o ][ m ] ? source.targets[ o ][ m ]->getSizeBytes() : 0;
        for ( UInt32 b=0; b<BLOCKS_COUNT; ++b )
            working += GUCEF_NULL != source.blocks[ b ][ m ] ? source.blocks[ b ][ m ]->getSizeBytes() : 0;
    }
    working += GUCEF_NULL != source.depth ? source.depth->getSizeBytes() : 0;
    return size;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRuntimeVirtualTexture::CreateMaterials( CORE::CString& problem )
{GUCEF_TRACE;

    static const char* const textureNames[ 1 ] = { "stripTexture" };
    for ( UInt32 k=0; k<=BLOCKS_COUNT; ++k )
    {
        if ( ( k > 0 && !m_isCompressed ) || !m_materialNames[ k ].IsNULLOrEmpty() )
            continue;
        const CORE::CString name = CORE::CString( m_camera->getName().c_str() ) + MaterialKinds[ k ];
        if ( !COgreNextQuadPass::MakeMaterial( name, "GucefVirtualTexture", textureNames, 1, MaterialDefines[ k ], "GucefBloom", problem ) )
            return false;
        m_materialNames[ k ] = name;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::SetDetail( CVolume& volume, UInt32 mipCount, bool isCompressed ) const
{GUCEF_TRACE;

    // the smallest mipmap has whole texels, and whole blocks, in every region; the regions stay small beside the resolution
    const UInt32 side = isCompressed ? BlockSide : 1;
    const UInt32 resolution = volume.volume.GetResolution();
    const UInt32 largest = std::max( resolution / 8, side );
    while ( mipCount > 1 && ( side << ( mipCount - 1 ) ) > largest )
        --mipCount;
    volume.mipCount = mipCount;
    volume.isCompressed = isCompressed;
    volume.stripSize = std::min( resolution, MaxStripSize );
    volume.volume.SetGranularity( side << ( mipCount - 1 ) );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRuntimeVirtualTexture::AddVolume( const CORE::CString& name, const COgreNextVirtualTextureVolume& volume, bool hasSurface, bool hasHeight, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !IsCreated() || FindVolume( name ) >= 0 || ( !hasSurface && !hasHeight ) )
    {
        problem = !IsCreated() ? "the virtual textures are not created" : hasSurface || hasHeight ? "there is a volume of the name " + name : CORE::CString( "the volume has neither a surface nor a height" );
        return false;
    }
    if ( m_volumeCount >= MaxVolumes )
    {
        problem = "there are " + CORE::ToString( (UInt32) MaxVolumes ) + " volumes already";
        return false;
    }
    static UInt32 counter = 0;
    CVolume& added = m_volumes[ m_volumeCount ];
    added.name = name;
    added.workspaceName = "GucefVirtualTextureVolume" + CORE::ToString( ++counter );
    added.volume = volume;
    CORE::CString materialProblem;
    const bool hasMaterials = ( m_mipCount <= 1 && !m_isCompressed ) || CreateMaterials( materialProblem );
    if ( !hasMaterials )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRuntimeVirtualTexture: the volume " << name << " has neither mipmaps nor compressed textures: " << materialProblem );
    SetDetail( added, hasMaterials ? m_mipCount : 1, hasMaterials && hasSurface && m_isCompressed && IsCompressionSupported() );
    try
    {
        CreateTextures( added, hasSurface, hasHeight );
        CreateWorkspace( added, m_volumeCount );
        ++m_volumeCount;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    DestroyVolume( added );
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::CreateTextures( CVolume& volume, bool hasSurface, bool hasHeight )
{GUCEF_TRACE;

    static const Ogre::PixelFormatGpu formats[ OUTPUT_COUNT ] = { Ogre::PFG_RGBA8_UNORM_SRGB, Ogre::PFG_RGBA8_UNORM, Ogre::PFG_RG16_UNORM };
    static const Ogre::PixelFormatGpu blockFormats[ OUTPUT_COUNT ] = { Ogre::PFG_BC7_UNORM_SRGB, Ogre::PFG_BC5_UNORM, Ogre::PFG_RG16_UNORM };
    Ogre::TextureGpuManager* manager = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    const UInt32 resolution = volume.volume.GetResolution();
    for ( UInt32 o=0; o<OUTPUT_COUNT; ++o )
    {
        if ( OUTPUT_HEIGHT == o ? !hasHeight : !hasSurface )
            continue;
        const CORE::CString name = volume.workspaceName + TextureSuffixes[ o ];
        Ogre::TextureGpu* texture = manager->createTexture( name.STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2DArray );
        volume.textures[ o ] = texture;
        texture->setResolution( resolution, resolution, volume.volume.GetLevelCount() * ( volume.isCompressed && OUTPUT_NORMAL == o ? 2 : 1 ) );
        texture->setNumMipmaps( (Ogre::uint8) volume.mipCount );
        texture->setPixelFormat( volume.isCompressed ? blockFormats[ o ] : formats[ o ] );
        texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
        for ( UInt32 m=0; m<volume.mipCount; ++m )
            volume.targets[ o ][ m ] = COgreNextQuadTargets::MakeTexture( name + "Strip" + CORE::ToString( m ), Ogre::TextureTypes::Type2D, volume.stripSize >> m, volume.stripSize >> m, 1, formats[ o ] );
    }
    for ( UInt32 b=0; b<BLOCKS_COUNT && volume.isCompressed; ++b )
        for ( UInt32 m=0; m<volume.mipCount; ++m )
        {
            const UInt32 side = ( volume.stripSize >> m ) / BlockSide;
            volume.blocks[ b ][ m ] = COgreNextQuadTargets::MakeTexture( volume.workspaceName + "/Blocks" + CORE::ToString( b ) + "_" + CORE::ToString( m ), Ogre::TextureTypes::Type2D, side, side, 1, Ogre::PFG_RGBA32_UINT );
        }
    // materials have them bound before the first texels are drawn
    Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
    Ogre::ResourceTransitionArray transitions;
    for ( UInt32 o=0; o<OUTPUT_COUNT; ++o )
        if ( GUCEF_NULL != volume.textures[ o ] )
            renderSystem->getBarrierSolver().resolveTransition( transitions, volume.textures[ o ], Ogre::ResourceLayout::Texture, Ogre::ResourceAccess::Read, 1u << Ogre::PixelShader );
    renderSystem->endRenderPassDescriptor();
    renderSystem->executeResourceTransition( transitions );
    volume.depth = COgreNextQuadTargets::MakeTexture( volume.workspaceName + "/Depth", Ogre::TextureTypes::Type2D, volume.stripSize, volume.stripSize, 1, Ogre::PFG_D32_FLOAT );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::CreateWorkspace( CVolume& volume, UInt32 index )
{GUCEF_TRACE;

    Ogre::CompositorManager2* compositor = Ogre::Root::getSingleton().getCompositorManager2();
    Ogre::CompositorNodeDef* node = compositor->addNodeDefinition( ( volume.workspaceName + "/Node" ).STL_String() );
    Ogre::CompositorWorkspaceDef* definition = compositor->addWorkspaceDefinition( volume.workspaceName.STL_String() );
    Ogre::CompositorChannelVec channels;
    channels.push_back( volume.depth );
    node->addTextureSourceName( "Depth", 0, Ogre::TextureDefinitionBase::TEXTURE_INPUT );
    definition->connectExternal( 0, node->getName(), 0 );
    node->setNumTargetPass( ( OUTPUT_COUNT + BLOCKS_COUNT ) * MaxMipCount );
    for ( UInt32 o=0; o<OUTPUT_COUNT; ++o )
    {
        if ( GUCEF_NULL == volume.targets[ o ][ 0 ] )
            continue;
        Ogre::CompositorTargetDef* targetPass = AddTarget( *definition, *node, channels, volume.targets[ o ][ 0 ], TargetName( o, 0 ), "Depth" );
        Ogre::CompositorPassSceneDef* pass = static_cast< Ogre::CompositorPassSceneDef* >( targetPass->addPass( Ogre::PASS_SCENE ) );
        pass->setAllLoadActions( Ogre::LoadAction::Clear );
        pass->setAllClearColours( Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ) );
        pass->mStoreActionDepth = Ogre::StoreAction::DontCare;
        pass->mStoreActionStencil = Ogre::StoreAction::DontCare;
        pass->mFirstRQ = 0;
        pass->mLastRQ = EndQueue;
        pass->mIdentifier = FirstPassIdentifier + index * OUTPUT_COUNT + o;
        pass->setVisibilityMask( m_visibilityMask );
        pass->mIncludeOverlays = false;
        // the levels of detail of the picture stay
        pass->mUpdateLodLists = false;
        pass->mEnableForwardPlus = false;
        volume.passes.push_back( pass );
        for ( UInt32 m=1; m<volume.mipCount; ++m )
            volume.passes.push_back( AddQuad( AddTarget( *definition, *node, channels, volume.targets[ o ][ m ], TargetName( o, m ), GUCEF_NULL ), m_materialNames[ 0 ], TargetName( o, m - 1 ) ) );
    }
    for ( UInt32 b=0; b<BLOCKS_COUNT; ++b )
        for ( UInt32 m=0; m<volume.mipCount && GUCEF_NULL != volume.blocks[ b ][ m ]; ++m )
            volume.passes.push_back( AddQuad( AddTarget( *definition, *node, channels, volume.blocks[ b ][ m ], TargetName( OUTPUT_COUNT + b, m ), GUCEF_NULL ), m_materialNames[ b + 1 ],
                                              TargetName( BLOCKS_COLOUR == b ? OUTPUT_COLOUR : OUTPUT_NORMAL, m ) ) );
    volume.workspace = compositor->addWorkspace( m_sceneManager, channels, m_camera, volume.workspaceName.STL_String(), false );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::DestroyVolume( CVolume& volume )
{GUCEF_TRACE;

    Ogre::CompositorManager2* compositor = Ogre::Root::getSingleton().getCompositorManager2();
    if ( GUCEF_NULL != volume.workspace )
        compositor->removeWorkspace( volume.workspace );
    if ( compositor->hasWorkspaceDefinition( volume.workspaceName.STL_String() ) )
        compositor->removeWorkspaceDefinition( volume.workspaceName.STL_String() );
    if ( compositor->hasNodeDefinition( ( volume.workspaceName + "/Node" ).STL_String() ) )
        compositor->removeNodeDefinition( ( volume.workspaceName + "/Node" ).STL_String() );
    for ( UInt32 o=0; o<OUTPUT_COUNT; ++o )
        COgreNextQuadTargets::RemoveTexture( volume.textures[ o ] );
    for ( UInt32 m=0; m<MaxMipCount; ++m )
    {
        for ( UInt32 o=0; o<OUTPUT_COUNT; ++o )
            COgreNextQuadTargets::RemoveTexture( volume.targets[ o ][ m ] );
        for ( UInt32 b=0; b<BLOCKS_COUNT; ++b )
            COgreNextQuadTargets::RemoveTexture( volume.blocks[ b ][ m ] );
    }
    COgreNextQuadTargets::RemoveTexture( volume.depth );
    volume = CVolume();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRuntimeVirtualTexture::GetVolumeCount( void ) const
{GUCEF_TRACE;

    return m_volumeCount;
}

/*-------------------------------------------------------------------------*/

Int32
COgreNextRuntimeVirtualTexture::FindVolume( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( UInt32 v=0; v<m_volumeCount; ++v )
        if ( m_volumes[ v ].name == name )
            return (Int32) v;
    return -1;
}

/*-------------------------------------------------------------------------*/

COgreNextVirtualTextureVolume&
COgreNextRuntimeVirtualTexture::GetVolume( UInt32 index )
{GUCEF_TRACE;

    return m_volumes[ index ].volume;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::SetVisibilityMask( UInt32 mask )
{GUCEF_TRACE;

    if ( mask == m_visibilityMask )
        return;
    m_visibilityMask = mask;
    for ( UInt32 v=0; v<m_volumeCount; ++v )
    {
        for ( size_t p=0; p<m_volumes[ v ].passes.size(); ++p )
            if ( Ogre::PASS_SCENE == m_volumes[ v ].passes[ p ]->getType() )
                static_cast< Ogre::CompositorPassSceneDef* >( m_volumes[ v ].passes[ p ] )->setVisibilityMask( mask );
        m_volumes[ v ].volume.Invalidate();
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRuntimeVirtualTexture::GetVisibilityMask( void ) const
{GUCEF_TRACE;

    return m_visibilityMask;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::SetActive( bool isActive )
{GUCEF_TRACE;

    m_isActive = isActive;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRuntimeVirtualTexture::IsActive( void ) const
{GUCEF_TRACE;

    return m_isActive && m_volumeCount > 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::Update( const Ogre::Vector3& camera, UInt32 maxLevels )
{GUCEF_TRACE;

    if ( !IsActive() )
        return;
    for ( UInt32 v=0; v<m_volumeCount; ++v )
    {
        // the texels of the last call are drawn before the levels move on
        if ( m_volumes[ v ].regions.empty() )
            m_volumes[ v ].volume.Move( camera, maxLevels, m_volumes[ v ].regions );
    }
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextRuntimeVirtualTexture::GetDrawnTexelCount( void ) const
{GUCEF_TRACE;

    return m_drawnTexels;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextRuntimeVirtualTexture::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextRuntimeVirtualTexture::GetColourTexture( UInt32 volume ) const
{GUCEF_TRACE;

    return volume < m_volumeCount ? m_volumes[ volume ].textures[ OUTPUT_COLOUR ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextRuntimeVirtualTexture::GetNormalTexture( UInt32 volume ) const
{GUCEF_TRACE;

    return volume < m_volumeCount ? m_volumes[ volume ].textures[ OUTPUT_NORMAL ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextRuntimeVirtualTexture::GetHeightTexture( UInt32 volume ) const
{GUCEF_TRACE;

    return volume < m_volumeCount ? m_volumes[ volume ].textures[ OUTPUT_HEIGHT ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::allWorkspacesBeginUpdate( void )
{GUCEF_TRACE;

    for ( UInt32 v=0; v<m_volumeCount; ++v )
    {
        CVolume& volume = m_volumes[ v ];
        if ( volume.regions.empty() )
            continue;
        try
        {
            m_problem.Clear();
            for ( size_t r=0; r<volume.regions.size(); ++r )
            {
                const COgreNextVirtualTextureVolume::CRegion& region = volume.regions[ r ];
                for ( UInt32 z=0; z<region.depth; z+=volume.stripSize )
                    for ( UInt32 x=0; x<region.width; x+=volume.stripSize )
                    {
                        COgreNextVirtualTextureVolume::CRegion part( region );
                        part.x += (Int32) x;
                        part.z += (Int32) z;
                        part.width = std::min( region.width - x, volume.stripSize );
                        part.depth = std::min( region.depth - z, volume.stripSize );
                        DrawRegion( volume, part );
                    }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            m_problem = e.getFullDescription();
            m_isActive = false;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextRuntimeVirtualTexture: the volume " << volume.name << " cannot be drawn, so the virtual textures are off: " << m_problem );
        }
        volume.regions.clear();
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::DrawRegion( CVolume& volume, const COgreNextVirtualTextureVolume::CRegion& region )
{GUCEF_TRACE;

    // the camera looks down on the strip, with x of the box to the right and z downwards in the picture
    const COgreNextVirtualTextureVolume& box = volume.volume;
    const Float32 texel = box.GetTexelSize( region.level );
    const Ogre::Real height = box.GetSize().y;
    const Ogre::Real above = std::max( height * 0.01f, (Ogre::Real) 0.01f );
    const Ogre::Vector3 local( ( (Ogre::Real) region.x + 0.5f * (Ogre::Real) region.width ) * texel, height + above, ( (Ogre::Real) region.z + 0.5f * (Ogre::Real) region.depth ) * texel );
    m_camera->setPosition( box.ToWorld( local ) );
    m_camera->setOrientation( box.GetOrientation() * Ogre::Quaternion( Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, Ogre::Vector3::UNIT_Y ) );
    m_camera->setNearClipDistance( above );
    m_camera->setFarClipDistance( above + height );
    m_camera->setOrthoWindow( (Ogre::Real) region.width * texel, (Ogre::Real) region.depth * texel );

    const float width = (float) region.width / (float) volume.stripSize;
    const float depth = (float) region.depth / (float) volume.stripSize;
    for ( size_t p=0; p<volume.passes.size(); ++p )
    {
        volume.passes[ p ]->mVpRect[ 0 ].mVpWidth = volume.passes[ p ]->mVpRect[ 0 ].mVpScissorWidth = width;
        volume.passes[ p ]->mVpRect[ 0 ].mVpHeight = volume.passes[ p ]->mVpRect[ 0 ].mVpScissorHeight = depth;
    }
    volume.workspace->_update();
    Ogre::Root::getSingleton().getRenderSystem()->endRenderPassDescriptor();
    CopyRegion( volume, region );
    m_drawnTexels += (UInt64) region.width * region.depth;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::CopyRegion( CVolume& volume, const COgreNextVirtualTextureVolume::CRegion& region )
{GUCEF_TRACE;

    // up to four pieces: the strip can go over the borders of the texture
    const UInt32 resolution = volume.volume.GetResolution();
    for ( UInt32 z=0; z<region.depth; )
    {
        const UInt32 toZ = Wrap( region.z + (Int32) z, resolution );
        const UInt32 depth = std::min( region.depth - z, resolution - toZ );
        for ( UInt32 x=0; x<region.width; )
        {
            const UInt32 toX = Wrap( region.x + (Int32) x, resolution );
            const UInt32 width = std::min( region.width - x, resolution - toX );
            const UInt32 from[ 2 ] = { x, z }, to[ 2 ] = { toX, toZ }, size[ 2 ] = { width, depth };
            for ( UInt32 m=0; m<volume.mipCount; ++m )
            {
                for ( UInt32 o=0; o<OUTPUT_COUNT; ++o )
                    if ( GUCEF_NULL != volume.textures[ o ] && ( !volume.isCompressed || OUTPUT_HEIGHT == o ) )
                        CopyPart( volume.targets[ o ][ m ], volume.textures[ o ], 1, m, region.level, from, to, size );
                if ( volume.isCompressed )
                {
                    CopyPart( volume.blocks[ BLOCKS_COLOUR ][ m ], volume.textures[ OUTPUT_COLOUR ], BlockSide, m, region.level, from, to, size );
                    CopyPart( volume.blocks[ BLOCKS_NORMAL ][ m ], volume.textures[ OUTPUT_NORMAL ], BlockSide, m, region.level, from, to, size );
                    CopyPart( volume.blocks[ BLOCKS_ROUGHNESS_METALLIC ][ m ], volume.textures[ OUTPUT_NORMAL ], BlockSide, m, region.level + volume.volume.GetLevelCount(), from, to, size );
                }
            }
            x += width;
        }
        z += depth;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::CopyPart( Ogre::TextureGpu* source, Ogre::TextureGpu* target, UInt32 blockSize, UInt32 mip, UInt32 slice, const UInt32 from[ 2 ], const UInt32 to[ 2 ], const UInt32 size[ 2 ] )
{GUCEF_TRACE;

    // the places in the target are those of texels; the size of both boxes is that in texels of the source, which is one for each block
    Ogre::TextureBox sourceBox = source->getEmptyBox( 0 );
    sourceBox.x = ( from[ 0 ] >> mip ) / blockSize;
    sourceBox.y = ( from[ 1 ] >> mip ) / blockSize;
    sourceBox.width = ( size[ 0 ] >> mip ) / blockSize;
    sourceBox.height = ( size[ 1 ] >> mip ) / blockSize;
    Ogre::TextureBox targetBox = target->getEmptyBox( (Ogre::uint8) mip );
    targetBox.x = to[ 0 ] >> mip;
    targetBox.y = to[ 1 ] >> mip;
    targetBox.sliceStart = slice;
    targetBox.numSlices = 1;
    targetBox.width = sourceBox.width;
    targetBox.height = sourceBox.height;
    source->copyTo( target, targetBox, (Ogre::uint8) mip, sourceBox, 0 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::SetSampling( COgreNextMaterialExtension& extension, Int32 volume, UInt32 parts )
{GUCEF_TRACE;

    const bool isSampling = volume >= 0 && volume < MaxVolumes;
    extension.SetProperty( SampleProperty, isSampling ? volume + 1 : 0, COgreNextMaterialExtension::PASS_COLOUR );
    extension.SetProperty( "gucef_rvt_first", isSampling ? volume * (Int32) VectorsPerVolume : 0, COgreNextMaterialExtension::PASS_COLOUR );
    extension.SetProperty( "gucef_rvt_apply_colour", isSampling && 0 != ( parts & SAMPLE_BASE_COLOUR ) ? 1 : 0, COgreNextMaterialExtension::PASS_COLOUR );
    extension.SetProperty( "gucef_rvt_apply_normal", isSampling && 0 != ( parts & SAMPLE_NORMAL ) ? 1 : 0, COgreNextMaterialExtension::PASS_COLOUR );
    extension.SetProperty( "gucef_rvt_apply_pbr", isSampling && 0 != ( parts & SAMPLE_ROUGHNESS_METALLIC ) ? 1 : 0, COgreNextMaterialExtension::PASS_COLOUR );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRuntimeVirtualTexture::HasSamplers( const COgreNextHlmsPbs& hlms )
{GUCEF_TRACE;

    COgreNextHlmsPbs::TDatablockNameVector names;
    for ( Int32 v=1; v<=MaxVolumes; ++v )
    {
        hlms.GetDatablocksWithProperty( SampleProperty, v, names );
        if ( !names.empty() )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    if ( casterPass || !IsActive() || &sceneManager != m_sceneManager )
        return;
    hlms._setProperty( VectorsProperty, (Int32) ( m_volumeCount * VectorsPerVolume ) );
    UInt32 volume = 0;
    const Int32 output = GetOutput( sceneManager, OUTPUT_COUNT, volume );
    if ( output >= 0 )
    {
        hlms._setProperty( PassFeaturesProperty, 1 );
        hlms._setProperty( OutputProperty, output + 1 );
        hlms._setProperty( OutputVolumeProperty, (Int32) ( volume * VectorsPerVolume ) );
        return;
    }
    for ( UInt32 v=0; v<m_volumeCount; ++v )
    {
        if ( GUCEF_NULL != m_volumes[ v ].textures[ OUTPUT_COLOUR ] )
            hlms._setProperty( SurfaceProperties[ v ], 1 );
        if ( m_volumes[ v ].isCompressed )
            hlms._setProperty( BlocksProperties[ v ], 1 );
        if ( GUCEF_NULL != m_volumes[ v ].textures[ OUTPUT_HEIGHT ] )
            hlms._setProperty( HeightProperties[ v ], 1 );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRuntimeVirtualTexture::GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 v=0; v<MaxVolumes; ++v )
        count += ( 0 != Ogre::Hlms::getProperty( properties, SurfaceProperties[ v ] ) ? 2 : 0 ) + ( 0 != Ogre::Hlms::getProperty( properties, HeightProperties[ v ] ) ? 1 : 0 );
    return count;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool, Int32 firstSlot )
{GUCEF_TRACE;

    // the shaders of the stock HLMS do not declare the textures
    if ( 0 == Ogre::Hlms::getProperty( properties, ExtensionProperty ) && 0 == Ogre::Hlms::getProperty( properties, PassFeaturesProperty ) )
        return;
    for ( UInt32 v=0; v<MaxVolumes; ++v )
    {
        if ( 0 != Ogre::Hlms::getProperty( properties, SurfaceProperties[ v ] ) )
        {
            hlms._setTextureReg( Ogre::PixelShader, ColourNames[ v ], firstSlot++ );
            hlms._setTextureReg( Ogre::PixelShader, NormalNames[ v ], firstSlot++ );
        }
        if ( 0 != Ogre::Hlms::getProperty( properties, HeightProperties[ v ] ) )
            hlms._setTextureReg( Ogre::PixelShader, HeightNames[ v ], firstSlot++ );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::BindTextures( Ogre::CommandBuffer& commandBuffer, bool, UInt32 firstSlot )
{GUCEF_TRACE;

    for ( UInt32 v=0; v<m_volumeCount; ++v )
        for ( UInt32 o=0; o<OUTPUT_COUNT; ++o )
            if ( GUCEF_NULL != m_volumes[ v ].textures[ o ] )
                *commandBuffer.addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) firstSlot++, m_volumes[ v ].textures[ o ], m_samplerblock );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRuntimeVirtualTexture::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& sceneManager ) const
{GUCEF_TRACE;

    return casterPass || !IsActive() || &sceneManager != m_sceneManager ? 0 : m_volumeCount * VectorsPerVolume * 4 * sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRuntimeVirtualTexture::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager&, Float32* data )
{GUCEF_TRACE;

    for ( UInt32 v=0; v<m_volumeCount; ++v )
    {
        // from the world to the box, its size, the levels, and where they start
        const COgreNextVirtualTextureVolume& box = m_volumes[ v ].volume;
        Ogre::Matrix3 axes;
        box.GetOrientation().ToRotationMatrix( axes );
        for ( UInt32 row=0; row<3; ++row )
        {
            const Ogre::Vector3 axis = axes.GetColumn( row );
            *data++ = (Float32) axis.x;
            *data++ = (Float32) axis.y;
            *data++ = (Float32) axis.z;
            *data++ = (Float32) -axis.dotProduct( box.GetCorner() );
        }
        *data++ = (Float32) box.GetSize().x;
        *data++ = (Float32) box.GetSize().y;
        *data++ = (Float32) box.GetSize().z;
        *data++ = (Float32) box.GetLevelCount();
        *data++ = box.GetLevelSide( 0 );
        *data++ = 1.0f / (Float32) box.GetResolution();
        *data++ = LevelBlendBand;
        *data++ = (Float32) ( 1u << ( m_volumes[ v ].mipCount - 1 ) );
        for ( UInt32 l=0; l<COgreNextVirtualTextureVolume::MaxLevels; ++l )
        {
            Int32 origin[ 2 ] = { 0, 0 };
            const bool isDrawn = box.IsLevelDrawn( l );
            if ( isDrawn )
                box.GetLevelOrigin( l, origin );
            *data++ = isDrawn ? (Float32) origin[ 0 ] : NoOrigin;
            *data++ = isDrawn ? (Float32) origin[ 1 ] : NoOrigin;
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */
