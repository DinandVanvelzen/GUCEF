/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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

#include <math.h>
#include "OgreHlmsComputeJob.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsSamplerblock.h"
#include "OgreLight.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreTextureGpuManager.h"
#include "CommandBuffer/OgreCbTexture.h"
#include "CommandBuffer/OgreCommandBuffer.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINSHADOW_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrainShadow.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINSHADOW_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINSHADOW_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ShadowProperty = "gucef_terrain_shadow";
const char* const ShadowTextureName = "gucefTerrainShadowMap";
const char* const JobSource = "GucefTerrainShadow_cs";
const char* const JobPieces = "GucefTerrainShadow_piece_cs.any";
const UInt32 PassVectorCount = 3;
const UInt32 WalkThreads = 64;
const UInt32 BlurThreads = 8;
const Float32 BorderShare = 0.985f;     // what is left of the lower height after a texel
const Float32 LeastTurn = 1.0e-4f;

// bit n is set while the number n + 1 is in use
UInt32 UsedIds = 0;

}

/*-------------------------------------------------------------------------*/

COgreNextTerrainShadow::COgreNextTerrainShadow( void )
    : COgreNextHlmsPassFeature( Order )
    , m_sceneManager( GUCEF_NULL )
    , m_light( GUCEF_NULL )
    , m_map( GUCEF_NULL )
    , m_blurred( GUCEF_NULL )
    , m_samplerblock( GUCEF_NULL )
    , m_transitions()
    , m_name()
    , m_id( 0 )
    , m_quadsPerTexel( 1 )
    , m_metresPerTexel( 1.0f )
    , m_hasMap( false )
    , m_isActive( true )
    , m_isInPass( false )
{GUCEF_TRACE;

    for ( UInt32 j=0; j<JOB_COUNT; ++j )
        m_jobs[ j ] = GUCEF_NULL;
    m_place[ 0 ] = m_place[ 1 ] = m_place[ 2 ] = m_place[ 3 ] = 0.0f;
    m_range[ 0 ] = m_range[ 1 ] = 0.0f;
    m_direction[ 0 ] = m_direction[ 1 ] = m_direction[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextTerrainShadow::~COgreNextTerrainShadow()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrainShadow::IsSupported( void )
{GUCEF_TRACE;

    Ogre::Root* const root = Ogre::Root::getSingletonPtr();
    const Ogre::RenderSystemCapabilities* const capabilities = GUCEF_NULL != root && GUCEF_NULL != root->getRenderSystem() ? root->getRenderSystem()->getCapabilities() : GUCEF_NULL;
    return GUCEF_NULL != capabilities && capabilities->hasCapability( Ogre::RSC_COMPUTE_PROGRAM ) && capabilities->hasCapability( Ogre::RSC_UAV );
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextTerrainShadow::MakeTexture( const CORE::CString& name, UInt32 width, UInt32 height ) const
{GUCEF_TRACE;

    static const Ogre::PixelFormatGpu formats[] = { Ogre::PFG_RGBA16_UNORM, Ogre::PFG_RGBA16_FLOAT, Ogre::PFG_R10G10B10A2_UNORM, Ogre::PFG_RGBA8_UNORM };
    const size_t formatCount = sizeof( formats ) / sizeof( formats[ 0 ] );
    Ogre::TextureGpuManager* const manager = m_sceneManager->getDestinationRenderSystem()->getTextureGpuManager();
    size_t format = 0;
    while ( format + 1 < formatCount && !manager->checkSupport( formats[ format ], Ogre::TextureTypes::Type2D, Ogre::TextureFlags::Uav ) )
        ++format;
    Ogre::TextureGpu* const texture = manager->createTexture( name.C_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::Uav, Ogre::TextureTypes::Type2D );
    texture->setResolution( width, height );
    texture->setPixelFormat( formats[ format ] );
    texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    return texture;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainShadow::MakeJob( EJob job, Ogre::TextureGpu* source, Ogre::TextureGpu* target )
{GUCEF_TRACE;

    static const char* const names[ JOB_COUNT ] = { "/walk", "/along", "/across" };
    Ogre::HlmsCompute* const compute = Ogre::Root::getSingleton().getHlmsManager()->getComputeHlms();
    const CORE::CString name = m_name + names[ job ];
    Ogre::StringVector pieces;
    pieces.push_back( JobPieces );
    Ogre::HlmsComputeJob* const made = compute->createComputeJob( name.C_String(), name.C_String(), JobSource, pieces );
    m_jobs[ job ] = made;
    made->setInformHlmsOfTextureData( true );
    if ( JOB_WALK == job )
        made->setThreadsPerGroup( WalkThreads, 1, 1 );
    else
    {
        made->setThreadsPerGroup( BlurThreads, BlurThreads, 1 );
        made->setNumThreadGroups( ( target->getWidth() + BlurThreads - 1 ) / BlurThreads, ( target->getHeight() + BlurThreads - 1 ) / BlurThreads, 1 );
        made->setProperty( "gucef_terrain_blur", 1 );
    }
    made->setNumTexUnits( 1 );
    Ogre::DescriptorSetTexture2::TextureSlot texture( Ogre::DescriptorSetTexture2::TextureSlot::makeEmpty() );
    texture.texture = source;
    made->setTexture( 0, texture );
    made->setNumUavUnits( 1 );
    Ogre::DescriptorSetUav::TextureSlot uav( Ogre::DescriptorSetUav::TextureSlot::makeEmpty() );
    uav.texture = target;
    uav.access = Ogre::ResourceAccess::Write;
    made->_setUavTexture( 0, uav );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrainShadow::Create( Ogre::SceneManager& sceneManager, const CTerrainHeightField& field, Ogre::TextureGpu* heights, UInt32 maxSize, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( !IsSupported() )
    {
        problem = "the render system has no compute shaders";
        return false;
    }
    if ( field.GetColumns() < 2 || field.GetRows() < 2 || GUCEF_NULL == heights )
    {
        problem = "the terrain has no heights";
        return false;
    }
    UInt32 bit = 0;
    while ( bit < 32 && 0 != ( UsedIds & ( 1u << bit ) ) )
        ++bit;
    if ( bit == 32 )
    {
        problem = "there are too many terrains with a shadow";
        return false;
    }
    static UInt32 counter = 0;
    m_id = bit + 1;
    UsedIds |= 1u << bit;
    m_name = "GucefTerrainShadow" + CORE::ToString( ++counter );
    m_sceneManager = &sceneManager;
    const UInt32 columns = field.GetColumns() - 1, rows = field.GetRows() - 1;
    const UInt32 limit = maxSize > 2 ? maxSize : 2;
    m_quadsPerTexel = 1;
    while ( ( columns > rows ? columns : rows ) / m_quadsPerTexel + 1 > limit )
        m_quadsPerTexel *= 2;
    try
    {
        m_map = MakeTexture( m_name + "/map", columns / m_quadsPerTexel + 1, rows / m_quadsPerTexel + 1 );
        m_blurred = MakeTexture( m_name + "/blurred", m_map->getWidth(), m_map->getHeight() );
        MakeJob( JOB_WALK, heights, m_map );
        MakeJob( JOB_BLUR_ALONG, m_map, m_blurred );
        MakeJob( JOB_BLUR_ACROSS, m_blurred, m_map );
        Ogre::HlmsSamplerblock samplerblock;
        samplerblock.setFiltering( Ogre::TFO_BILINEAR );
        samplerblock.setAddressingMode( Ogre::TAM_CLAMP );
        m_samplerblock = Ogre::Root::getSingleton().getHlmsManager()->getSamplerblock( samplerblock );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the shadow of the terrain cannot be made: " + CORE::CString( e.getFullDescription().c_str() );
        Destroy();
        return false;
    }
    SetGround( field );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainShadow::Destroy( void )
{GUCEF_TRACE;

    if ( !IsCreated() )
        return;
    Ogre::HlmsManager* const manager = Ogre::Root::getSingleton().getHlmsManager();
    for ( UInt32 j=0; j<JOB_COUNT; ++j )
    {
        if ( GUCEF_NULL != m_jobs[ j ] )
            manager->getComputeHlms()->destroyComputeJob( m_jobs[ j ]->getName() );
        m_jobs[ j ] = GUCEF_NULL;
    }
    Ogre::TextureGpuManager* const textures = m_sceneManager->getDestinationRenderSystem()->getTextureGpuManager();
    if ( GUCEF_NULL != m_map )
        textures->destroyTexture( m_map );
    m_map = GUCEF_NULL;
    if ( GUCEF_NULL != m_blurred )
        textures->destroyTexture( m_blurred );
    m_blurred = GUCEF_NULL;
    if ( GUCEF_NULL != m_samplerblock )
        manager->destroySamplerblock( m_samplerblock );
    m_samplerblock = GUCEF_NULL;
    UsedIds &= ~( 1u << ( m_id - 1 ) );
    m_id = 0;
    m_name.Clear();
    m_sceneManager = GUCEF_NULL;
    m_light = GUCEF_NULL;
    m_hasMap = false;
    m_isInPass = false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrainShadow::IsCreated( void ) const
{GUCEF_TRACE;

    return 0 != m_id;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainShadow::SetGround( const CTerrainHeightField& field )
{GUCEF_TRACE;

    if ( !IsCreated() )
        return;
    // the middle of the first texel is the first vertex
    m_metresPerTexel = field.GetSpacing() * (Float32) m_quadsPerTexel;
    const Float32 width = (Float32) m_map->getWidth(), height = (Float32) m_map->getHeight();
    m_place[ 0 ] = 1.0f / ( m_metresPerTexel * width );
    m_place[ 1 ] = 1.0f / ( m_metresPerTexel * height );
    m_place[ 2 ] = 0.5f / width - field.GetX() * m_place[ 0 ];
    m_place[ 3 ] = 0.5f / height - field.GetZ() * m_place[ 1 ];
    m_range[ 0 ] = field.GetRange() > 0.0f ? 1.0f / field.GetRange() : 0.0f;
    m_range[ 1 ] = -field.GetY() * m_range[ 0 ];
    m_hasMap = false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrainShadow::Update( const Ogre::Light* light, CORE::CString& problem )
{GUCEF_TRACE;

    m_light = light;
    if ( !IsCreated() )
    {
        problem = "the shadow of the terrain is not created";
        return false;
    }
    if ( GUCEF_NULL == light )
        return true;
    const Ogre::Vector3 direction = const_cast< Ogre::Light* >( light )->getDerivedDirectionUpdated().normalisedCopy();
    if ( m_hasMap && fabsf( (Float32) direction.x - m_direction[ 0 ] ) + fabsf( (Float32) direction.y - m_direction[ 1 ] ) + fabsf( (Float32) direction.z - m_direction[ 2 ] ) < LeastTurn )
        return true;
    try
    {
        Draw( direction );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the shadow of the terrain cannot be drawn: " + CORE::CString( e.getFullDescription().c_str() );
        m_hasMap = false;
        return false;
    }
    m_direction[ 0 ] = (Float32) direction.x;
    m_direction[ 1 ] = (Float32) direction.y;
    m_direction[ 2 ] = (Float32) direction.z;
    m_hasMap = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainShadow::SetJobValues( EJob job, const Float32 walk[ 4 ], Int32 directionX, Int32 directionZ )
{GUCEF_TRACE;

    static const char* const names[ 4 ] = { "terrain_walk", "terrain_size", "terrain_direction", "terrain_spacing" };
    Ogre::ShaderParams& parameters = m_jobs[ job ]->getShaderParams( "default" );
    for ( UInt32 p=0; p<4; ++p )
    {
        Ogre::ShaderParams::Param* parameter = parameters.findParameter( names[ p ] );
        if ( GUCEF_NULL == parameter )
        {
            Ogre::ShaderParams::Param added;
            added.isAutomatic = false;
            added.isDirty = true;
            added.name = names[ p ];
            parameters.mParams.push_back( added );
            parameter = &parameters.mParams.back();
        }
        const Ogre::int32 size[ 2 ] = { (Ogre::int32) m_map->getWidth(), (Ogre::int32) m_map->getHeight() };
        const Ogre::int32 direction[ 2 ] = { directionX, directionZ };
        switch ( p )
        {
            case 0: parameter->setManualValue( walk, 4 ); break;
            case 1: parameter->setManualValue( size, 2 ); break;
            case 2: parameter->setManualValue( direction, 2 ); break;
            default: parameter->setManualValue( (Ogre::int32) m_quadsPerTexel ); break;
        }
    }
    parameters.setDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainShadow::Draw( const Ogre::Vector3& direction )
{GUCEF_TRACE;

    const Float32 alongX = fabsf( (Float32) direction.x ), alongZ = fabsf( (Float32) direction.z );
    const bool isMainlyZ = alongZ > alongX;
    const Float32 main = isMainlyZ ? (Float32) direction.z : (Float32) direction.x;
    const Float32 side = isMainlyZ ? (Float32) direction.x : (Float32) direction.z;
    const Float32 length = fabsf( main ) > 1.0e-6f ? fabsf( main ) : 1.0e-6f;
    const Int32 count = (Int32) ( isMainlyZ ? m_map->getHeight() : m_map->getWidth() );
    const Int32 width = (Int32) ( isMainlyZ ? m_map->getWidth() : m_map->getHeight() );
    // the lines begin beside the picture on the side that the light comes from
    const Float32 slope = side / length;
    const Int32 beside = (Int32) ceilf( fabsf( slope ) * (Float32) count ) + 1;
    Float32 sinking = -(Float32) direction.y / length * m_metresPerTexel * m_range[ 0 ];
    sinking = sinking > 1.0f ? 1.0f : ( sinking < -1.0f ? -1.0f : sinking );
    const Float32 walk[ 4 ] = { slope, sinking, slope > 0.0f ? (Float32) -beside : 0.0f, BorderShare };
    SetJobValues( JOB_WALK, walk, isMainlyZ ? 1 : 0, main < 0.0f ? 1 : 0 );
    m_jobs[ JOB_WALK ]->setNumThreadGroups( ( (UInt32) ( width + beside ) + WalkThreads - 1 ) / WalkThreads, 1, 1 );
    SetJobValues( JOB_BLUR_ALONG, walk, 1, 0 );
    SetJobValues( JOB_BLUR_ACROSS, walk, 0, 1 );

    Ogre::RenderSystem* const renderSystem = m_sceneManager->getDestinationRenderSystem();
    Ogre::HlmsCompute* const compute = Ogre::Root::getSingleton().getHlmsManager()->getComputeHlms();
    renderSystem->endRenderPassDescriptor();
    for ( UInt32 j=0; j<JOB_COUNT; ++j )
    {
        m_jobs[ j ]->analyzeBarriers( m_transitions );
        renderSystem->executeResourceTransition( m_transitions );
        compute->dispatch( m_jobs[ j ], GUCEF_NULL, GUCEF_NULL );
    }
    m_transitions.clear();
    renderSystem->getBarrierSolver().resolveTransition( m_transitions, m_map, Ogre::ResourceLayout::Texture, Ogre::ResourceAccess::Read, 1u << Ogre::GPT_FRAGMENT_PROGRAM );
    renderSystem->executeResourceTransition( m_transitions );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainShadow::SetActive( bool isActive )
{GUCEF_TRACE;

    m_isActive = isActive;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrainShadow::IsEnabled( void ) const
{GUCEF_TRACE;

    return m_isActive;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrainShadow::IsActive( void ) const
{GUCEF_TRACE;

    return m_isActive && m_hasMap && GUCEF_NULL != m_light;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextTerrainShadow::GetMap( void ) const
{GUCEF_TRACE;

    return m_map;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainShadow::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    m_isInPass = !casterPass && IsActive() && &sceneManager == m_sceneManager && 0 == hlms._getProperty( ShadowProperty );
    if ( !m_isInPass )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( ShadowProperty, (Int32) m_id );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextTerrainShadow::GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool ) const
{GUCEF_TRACE;

    return 0 != m_id && (Int32) m_id == Ogre::Hlms::getProperty( properties, ShadowProperty ) ? 1 : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainShadow::SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot )
{GUCEF_TRACE;

    if ( GetTextureCount( properties, casterPass ) > 0 )
        hlms._setTextureReg( Ogre::PixelShader, ShadowTextureName, firstSlot );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainShadow::BindTextures( Ogre::CommandBuffer& commandBuffer, bool, UInt32 firstSlot )
{GUCEF_TRACE;

    *commandBuffer.addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) firstSlot, m_map, m_samplerblock );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextTerrainShadow::GetPassDataSize( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return m_isInPass ? PassVectorCount * 4 * sizeof( Float32 ) : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainShadow::WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool, bool, Ogre::SceneManager& sceneManager, Float32* data )
{GUCEF_TRACE;

    if ( !m_isInPass )
        return;
    for ( UInt32 i=0; i<4; ++i )
        data[ i ] = m_place[ i ];
    data[ 4 ] = m_range[ 0 ];
    data[ 5 ] = m_range[ 1 ];
    data[ 6 ] = data[ 7 ] = 0.0f;
    const Ogre::Light* lights[ MaxDirectionalLights ];
    const UInt32 count = GetDirectionalLights( shadowNode, sceneManager, lights, MaxDirectionalLights );
    data[ 8 ] = -1.0f;
    data[ 9 ] = data[ 10 ] = data[ 11 ] = 0.0f;
    for ( UInt32 i=0; i<count; ++i )
        if ( lights[ i ] == m_light )
            data[ 8 ] = (Float32) i;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
