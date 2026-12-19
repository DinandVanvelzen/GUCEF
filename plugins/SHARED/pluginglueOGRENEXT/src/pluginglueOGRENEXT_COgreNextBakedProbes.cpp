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

#include <math.h>
#include <string.h>

#include "OgreBitwise.h"
#include "OgreCamera.h"
#include "OgreException.h"
#include "OgreHlms.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsSamplerblock.h"
#include "OgreImage2.h"
#include "OgreMatrix3.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreTextureBox.h"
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

#ifndef GUCEF_MATH_CSPHERICALHARMONICSL2_H
#include "gucefMATH_CSphericalHarmonicsL2.h"
#define GUCEF_MATH_CSPHERICALHARMONICSL2_H
#endif /* GUCEF_MATH_CSPHERICALHARMONICSL2_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#include "gucefMATERIAL_CBakedLightingData.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H ? */

#ifndef GUCEF_MATERIAL_CLIGHTPROBESAMPLER_H
#include "gucefMATERIAL_CLightProbeSampler.h"
#define GUCEF_MATERIAL_CLIGHTPROBESAMPLER_H
#endif /* GUCEF_MATERIAL_CLIGHTPROBESAMPLER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#include "pluginglueOGRENEXT_COgreNextBakedProbes.h"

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const Int32 COgreNextBakedProbes::Order;
const UInt32 COgreNextBakedProbes::MaxPassProbes;
const UInt32 COgreNextBakedProbes::MaxVolumeTexels;
const UInt32 COgreNextBakedProbes::MaxVolumeSide;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATERIAL::CBakedLightingDefinition  TDefinition;
typedef MATERIAL::CBakedLightingData        TData;

const char* const VolumeProperty = "gucef_baked_volume";
const char* const ProbesProperty = "gucef_baked_probes";
const char* const VolumeName = "gucefBakedVolume";
const char* const CubesName = "gucefBakedCubes";
const UInt32 VolumeVectorCount = 3;
const UInt32 MaxCubes = 256;

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
CreateTexture( const char* kind, Ogre::TextureTypes::TextureTypes type, UInt32 width, UInt32 height, UInt32 depth, Ogre::PixelFormatGpu format, UInt32 mipCount )
{GUCEF_TRACE;

    static UInt32 counter = 0;
    const CORE::CString name = CORE::CString( kind ) + CORE::ToString( ++counter );
    Ogre::TextureGpu* texture = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->createTexture( name.STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, type );
    texture->setResolution( width, height, depth );
    texture->setPixelFormat( format );
    texture->setNumMipmaps( (Ogre::uint8) mipCount );
    texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
    texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
    return texture;
}

/*-------------------------------------------------------------------------*/

/** The axis aligned box of a field in the scene */
void
GetBounds( const TData::CProbeField& field, Float32 boundsMin[ 3 ], Float32 boundsMax[ 3 ] )
{GUCEF_TRACE;

    const bool isList = TData::BLOCKKIND_TETRAHEDRA == field.kind || TData::BLOCKKIND_SAMPLES == field.kind;
    const size_t count = isList ? field.positions.size() / 3 : 8;
    for ( size_t i=0; i<count; ++i )
    {
        Float32 point[ 3 ];
        for ( UInt32 a=0; a<3; ++a )
            point[ a ] = isList ? field.positions[ i * 3 + a ] : ( 0 != ( i & ( (size_t) 1 << a ) ) ? field.boundsMax[ a ] : field.boundsMin[ a ] );
        if ( TData::BLOCKKIND_BRICKS == field.kind )
        {
            // the bounds of the bricks are in the frame of the source
            const Float32 source[ 3 ] = { point[ 0 ], point[ 1 ], point[ 2 ] };
            for ( UInt32 a=0; a<3; ++a )
                point[ a ] = field.basis[ a * 3 ] * source[ 0 ] + field.basis[ a * 3 + 1 ] * source[ 1 ] + field.basis[ a * 3 + 2 ] * source[ 2 ];
        }
        for ( UInt32 a=0; a<3; ++a )
        {
            boundsMin[ a ] = 0 == i || point[ a ] < boundsMin[ a ] ? point[ a ] : boundsMin[ a ];
            boundsMax[ a ] = 0 == i || point[ a ] > boundsMax[ a ] ? point[ a ] : boundsMax[ a ];
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The places along each axis: those of a grid that fits, else as many as there may be, with one distance along all axes */
void
GetDimensions( const TData::CProbeField& field, const Float32 size[ 3 ], UInt32 dims[ 3 ] )
{GUCEF_TRACE;

    const UInt32 maxSide = COgreNextBakedProbes::MaxVolumeSide, maxTexels = COgreNextBakedProbes::MaxVolumeTexels;
    if ( TData::BLOCKKIND_GRID == field.kind )
    {
        UInt64 texels = 1;
        bool fits = true;
        for ( UInt32 a=0; a<3; ++a )
        {
            dims[ a ] = field.gridDims[ a ] < 1 ? 1 : (UInt32) field.gridDims[ a ];
            fits = fits && dims[ a ] <= maxSide;
            texels *= dims[ a ];
        }
        if ( fits && texels <= maxTexels )
            return;
    }
    Float32 largest = size[ 0 ] > size[ 1 ] ? size[ 0 ] : size[ 1 ];
    largest = size[ 2 ] > largest ? size[ 2 ] : largest;
    Float32 distance = largest / (Float32) ( maxSide - 1 );
    // the weight of each sample is found by going through all of them
    const UInt32 budget = TData::BLOCKKIND_SAMPLES == field.kind ? maxTexels / 8 : maxTexels;
    for ( ;; distance *= 1.1f )
    {
        for ( UInt32 a=0; a<3; ++a )
            dims[ a ] = distance > 0.0f ? (UInt32) ( size[ a ] / distance ) + 1 : 1;
        if ( dims[ 0 ] * dims[ 1 ] * dims[ 2 ] <= budget )
            return;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextBakedProbes::CProbe::CProbe( void )
    : centre( Ogre::Vector3::ZERO )
    , reach( 0.0f )
    , size( 0.0f )
    , priority( 0 )
{GUCEF_TRACE;

    memset( data, 0, sizeof( data ) );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextBakedProbes::CProbe::IsBefore( const CProbe& other ) const
{GUCEF_TRACE;

    return priority != other.priority ? priority > other.priority : size < other.size;
}

/*-------------------------------------------------------------------------*/

COgreNextBakedProbes::COgreNextBakedProbes( COgreNextHlmsPbs& hlms )
    : COgreNextHlmsPassFeature( Order )
    , m_hlms( &hlms )
    , m_sceneManager( GUCEF_NULL )
    , m_samplerblock( GUCEF_NULL )
    , m_volume( GUCEF_NULL )
    , m_cubes( GUCEF_NULL )
    , m_probes()
    , m_isMixing( false )
    , m_definitionReflection( 1.0f )
    , m_lightFactor( Ogre::Vector3::UNIT_SCALE )
    , m_reflectionFactor( 1.0f )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<3; ++a )
    {
        m_volumeMin[ a ] = 0.0f;
        m_volumeSize[ a ] = 0.0f;
        m_volumeDims[ a ] = 1;
    }
}

/*-------------------------------------------------------------------------*/

COgreNextBakedProbes::~COgreNextBakedProbes()
{GUCEF_TRACE;

    Remove();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextBakedProbes::MakeVolume( const MATERIAL::CBakedLightingData& data, UInt32 fieldOffset, CORE::CString& problem )
{GUCEF_TRACE;

    const Int32 index = data.FindFieldAt( fieldOffset );
    if ( index < 0 )
    {
        problem = "the probe field of the definition is not in the data of the probes";
        return false;
    }
    const TData::CProbeField& field = data.fields[ (size_t) index ];
    MATERIAL::CLightProbeSampler sampler;
    if ( !sampler.SetField( field, problem ) )
        return false;

    Float32 boundsMax[ 3 ] = { 0.0f, 0.0f, 0.0f };
    GetBounds( field, m_volumeMin, boundsMax );
    for ( UInt32 a=0; a<3; ++a )
        m_volumeSize[ a ] = boundsMax[ a ] - m_volumeMin[ a ];
    GetDimensions( field, m_volumeSize, m_volumeDims );

    // per place and colour the factors of the normal and 1; the three colours are above each other
    Ogre::Image2 image;
    image.createEmptyImage( m_volumeDims[ 0 ], m_volumeDims[ 1 ], m_volumeDims[ 2 ] * 3, Ogre::TextureTypes::Type3D, Ogre::PFG_RGBA16_FLOAT );
    const Ogre::TextureBox box = image.getData( 0 );
    Int32 cell = -1;
    for ( UInt32 z=0; z<m_volumeDims[ 2 ]; ++z )
    {
        for ( UInt32 y=0; y<m_volumeDims[ 1 ]; ++y )
        {
            for ( UInt32 x=0; x<m_volumeDims[ 0 ]; ++x )
            {
                const UInt32 place[ 3 ] = { x, y, z };
                Float32 position[ 3 ];
                for ( UInt32 a=0; a<3; ++a )
                    position[ a ] = m_volumeMin[ a ] + ( m_volumeDims[ a ] > 1 ? m_volumeSize[ a ] * (Float32) place[ a ] / (Float32) ( m_volumeDims[ a ] - 1 ) : 0.5f * m_volumeSize[ a ] );
                MATH::CSphericalHarmonicsL2 radiance;
                sampler.Sample( position, radiance, cell );
                for ( UInt32 i=0; i<MATH::CSphericalHarmonicsL2::CoefficientCount; ++i )
                    radiance.coefficients[ i ] = i % MATH::CSphericalHarmonicsL2::CoefficientsPerChannel < 4 ? radiance.coefficients[ i ] : 0.0f;
                Float32 constants[ 7 ][ 4 ];
                radiance.GetIrradiancePolynomial( constants );
                for ( UInt32 c=0; c<3; ++c )
                {
                    Ogre::uint16* texel = static_cast< Ogre::uint16* >( box.at( x, y, z + c * m_volumeDims[ 2 ] ) );
                    for ( UInt32 i=0; i<4; ++i )
                        texel[ i ] = Ogre::Bitwise::floatToHalf( constants[ c ][ i ] );
                }
            }
        }
    }
    m_volume = CreateTexture( VolumeName, Ogre::TextureTypes::Type3D, m_volumeDims[ 0 ], m_volumeDims[ 1 ], m_volumeDims[ 2 ] * 3, Ogre::PFG_RGBA16_FLOAT, 1 );
    image.uploadTo( m_volume, 0, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextBakedProbes::MakeProbes( const MATERIAL::CBakedLightingDefinition& definition, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    if ( definition.reflectionProbes.empty() )
        return true;
    if ( !Ogre::Root::getSingleton().getRenderSystem()->getCapabilities()->hasCapability( Ogre::RSC_TEXTURE_CUBE_MAP_ARRAY ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextBakedProbes: the renderer has no arrays of cubes, the reflection probes are left out" );
        return true;
    }

    // the cubes
    CORE::CString::StringVector names;
    GUCEF::vector< Ogre::Image2 > images;
    GUCEF::vector< Int32 > slices( definition.reflectionProbes.size(), -1 );
    images.resize( definition.reflectionProbes.size() );
    for ( size_t i=0; i<definition.reflectionProbes.size(); ++i )
    {
        const CORE::CString& cube = definition.reflectionProbes[ i ].cube;
        for ( size_t n=0; n<names.size() && slices[ i ] < 0; ++n )
            slices[ i ] = names[ n ] == cube ? (Int32) n : -1;
        if ( slices[ i ] >= 0 || names.size() >= MaxCubes )
            continue;
        const size_t slot = names.size();
        images[ slot ].load( cube.STL_String(), resourceGroup.STL_String() );
        const Ogre::Image2& image = images[ slot ];
        const Ogre::Image2& first = images[ 0 ];
        if ( Ogre::TextureTypes::TypeCube != image.getTextureType() )
        {
            problem = "the texture " + cube + " of a reflection probe is not a cube";
            return false;
        }
        if ( image.getWidth() != first.getWidth() || image.getPixelFormat() != first.getPixelFormat() || image.getNumMipmaps() != first.getNumMipmaps() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextBakedProbes: the cube " << cube << " has another size, format or number of levels than " << names[ 0 ] << ", its probe is left out" );
            continue;
        }
        slices[ i ] = (Int32) slot;
        names.push_back( cube );
    }

    const bool isUnreal = definition.source == "unreal";
    for ( size_t i=0; i<definition.reflectionProbes.size(); ++i )
    {
        const TDefinition::CReflectionProbe& entry = definition.reflectionProbes[ i ];
        const Ogre::SceneManager::SceneNodeList nodes = m_sceneManager->findSceneNodes( entry.node.STL_String() );
        if ( nodes.empty() || slices[ i ] < 0 )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextBakedProbes: the reflection probe of the node " << entry.node << " is left out, its " << ( nodes.empty() ? "node" : "cube" ) << " is not there" );
            continue;
        }
        Ogre::SceneNode* node = nodes.front();
        const Ogre::Vector3 position = node->_getDerivedPositionUpdated();
        const Ogre::Quaternion orientation = node->_getDerivedOrientationUpdated();
        const Ogre::Vector3 scale = node->_getDerivedScaleUpdated();
        const bool isBox = TDefinition::REFLECTIONSHAPE_BOX == entry.shape;
        Ogre::Matrix3 rotation;
        orientation.ToRotationMatrix( rotation );

        CProbe probe;
        const Ogre::Vector3 halfExtents = 0.5f * scale * Ogre::Vector3( entry.box[ 0 ], entry.box[ 1 ], entry.box[ 2 ] );
        const Float32 radius = entry.radius * (Float32) scale.x;
        probe.centre = isBox ? position + orientation * ( scale * Ogre::Vector3( entry.offset[ 0 ], entry.offset[ 1 ], entry.offset[ 2 ] ) ) : position;
        probe.reach = isBox ? (Float32) halfExtents.length() : radius;
        probe.size = isBox ? powf( 8.0f * (Float32) ( halfExtents.x * halfExtents.y * halfExtents.z ), 1.0f / 3.0f ) : radius;
        probe.priority = isUnreal ? 0 : entry.priority;

        // from the world into the frame of the volume
        for ( UInt32 a=0; a<3; ++a )
        {
            const Ogre::Vector3 axis = isBox ? Ogre::Vector3( rotation[ 0 ][ a ], rotation[ 1 ][ a ], rotation[ 2 ][ a ] ) : Ogre::Vector3( 0 == a ? 1.0f : 0.0f, 1 == a ? 1.0f : 0.0f, 2 == a ? 1.0f : 0.0f );
            for ( UInt32 b=0; b<3; ++b )
                probe.data[ a * 4 + b ] = (Float32) axis[ b ];
            probe.data[ a * 4 + 3 ] = (Float32) -axis.dotProduct( probe.centre );
            probe.data[ 12 + a ] = isBox ? (Float32) halfExtents[ a ] : radius;
        }
        probe.data[ 15 ] = entry.blend;

        const Ogre::Vector3 capture = position + orientation * ( scale * Ogre::Vector3( entry.captureOffset[ 0 ], entry.captureOffset[ 1 ], entry.captureOffset[ 2 ] ) );
        for ( UInt32 a=0; a<3; ++a )
        {
            // the box of the projection is that around the turned box along the axes of the world
            const Float32 extent = (Float32) ( ::fabs( rotation[ a ][ 0 ] ) * halfExtents.x + ::fabs( rotation[ a ][ 1 ] ) * halfExtents.y + ::fabs( rotation[ a ][ 2 ] ) * halfExtents.z );
            probe.data[ 16 + a ] = (Float32) capture[ a ];
            probe.data[ 20 + a ] = isBox ? (Float32) probe.centre[ a ] - extent : (Float32) position[ a ];
            probe.data[ 24 + a ] = isBox ? (Float32) probe.centre[ a ] + extent : radius;
        }
        probe.data[ 19 ] = isBox ? ( entry.boxProjection ? 1.0f : 0.0f ) : 2.0f;
        probe.data[ 23 ] = (Float32) slices[ i ];
        probe.data[ 27 ] = entry.intensity;
        probe.data[ 28 ] = entry.averageBrightness;
        probe.data[ 29 ] = (Float32) entry.mips;
        probe.data[ 30 ] = isBox ? 1.0f : 0.0f;

        // into its place
        m_probes.push_back( probe );
        for ( size_t p=m_probes.size()-1; p>0 && probe.IsBefore( m_probes[ p - 1 ] ); --p )
        {
            m_probes[ p ] = m_probes[ p - 1 ];
            m_probes[ p - 1 ] = probe;
        }
    }
    if ( m_probes.empty() )
        return true;

    m_cubes = CreateTexture( CubesName, Ogre::TextureTypes::TypeCubeArray, images[ 0 ].getWidth(), images[ 0 ].getHeight(), (UInt32) names.size() * 6, images[ 0 ].getPixelFormat(), images[ 0 ].getNumMipmaps() );
    for ( size_t i=0; i<names.size(); ++i )
        images[ i ].uploadTo( m_cubes, 0, (Ogre::uint8) ( images[ 0 ].getNumMipmaps() - 1 ), (Ogre::uint32) i * 6, 6 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextBakedProbes::Apply( Ogre::SceneManager& sceneManager, const MATERIAL::CBakedLightingDefinition& definition, const CORE::CString& resourceGroup, const MATERIAL::CBakedLightingData* data, CORE::CString& problem )
{GUCEF_TRACE;

    Remove();
    m_sceneManager = &sceneManager;
    m_isMixing = definition.source == "unreal";
    m_definitionReflection = definition.reflectionIntensity;
    Ogre::HlmsSamplerblock samplerblock;
    samplerblock.setFiltering( Ogre::TFO_TRILINEAR );
    samplerblock.setAddressingMode( Ogre::TAM_CLAMP );
    m_samplerblock = m_hlms->getHlmsManager()->getSamplerblock( samplerblock );
    bool isMade = false;
    try
    {
        if ( !definition.probeFields.empty() && GUCEF_NULL == data )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextBakedProbes: there is no data for the light probes, they are left out" );
        isMade = ( definition.probeFields.empty() || GUCEF_NULL == data || MakeVolume( *data, definition.probeFields[ 0 ].offset, problem ) ) && MakeProbes( definition, resourceGroup, problem );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    if ( !isMade || !IsApplied() )
    {
        Remove();
        return isMade;
    }
    m_hlms->GetListener().AddFeature( *this );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedProbes::Remove( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return;
    m_hlms->GetListener().RemoveFeature( *this );
    if ( GUCEF_NULL != m_volume )
        m_volume->getTextureManager()->destroyTexture( m_volume );
    if ( GUCEF_NULL != m_cubes )
        m_cubes->getTextureManager()->destroyTexture( m_cubes );
    m_volume = GUCEF_NULL;
    m_cubes = GUCEF_NULL;
    m_probes.clear();
    m_hlms->getHlmsManager()->destroySamplerblock( m_samplerblock );
    m_samplerblock = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextBakedProbes::IsApplied( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_volume || GUCEF_NULL != m_cubes;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextBakedProbes::GetReflectionProbeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_probes.size();
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextBakedProbes::GetVolume( void ) const
{GUCEF_TRACE;

    return m_volume;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedProbes::SetIntensity( const Ogre::Vector3& light, Float32 reflection )
{GUCEF_TRACE;

    m_lightFactor = light;
    m_reflectionFactor = reflection;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedProbes::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    if ( casterPass || &sceneManager != m_sceneManager )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    if ( GUCEF_NULL != m_volume )
        hlms._setProperty( VolumeProperty, 1 );
    if ( GUCEF_NULL != m_cubes )
        hlms._setProperty( ProbesProperty, 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextBakedProbes::GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool ) const
{GUCEF_TRACE;

    return ( 0 != Ogre::Hlms::getProperty( properties, VolumeProperty ) ? 1 : 0 ) + ( 0 != Ogre::Hlms::getProperty( properties, ProbesProperty ) ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedProbes::SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool, Int32 firstSlot )
{GUCEF_TRACE;

    if ( 0 != Ogre::Hlms::getProperty( properties, VolumeProperty ) )
        hlms._setTextureReg( Ogre::PixelShader, VolumeName, firstSlot++ );
    if ( 0 != Ogre::Hlms::getProperty( properties, ProbesProperty ) )
        hlms._setTextureReg( Ogre::PixelShader, CubesName, firstSlot );
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedProbes::BindTextures( Ogre::CommandBuffer& commandBuffer, bool, UInt32 firstSlot )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_volume )
        *commandBuffer.addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) firstSlot++, m_volume, m_samplerblock );
    if ( GUCEF_NULL != m_cubes )
        *commandBuffer.addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) firstSlot, m_cubes, m_samplerblock );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextBakedProbes::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& sceneManager ) const
{GUCEF_TRACE;

    if ( casterPass || &sceneManager != m_sceneManager )
        return 0;
    return ( ( GUCEF_NULL != m_volume ? VolumeVectorCount * 4 : 0 ) + ( GUCEF_NULL != m_cubes ? 4 + MaxPassProbes * ProbeFloatCount : 0 ) ) * (UInt32) sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedProbes::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager& sceneManager, Float32* data )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_volume )
    {
        // from the world to the texture: the first place is in the middle of the first texel
        for ( UInt32 a=0; a<3; ++a )
        {
            const Float32 dims = (Float32) m_volumeDims[ a ];
            const Float32 scale = m_volumeSize[ a ] > 0.0f && m_volumeDims[ a ] > 1 ? ( dims - 1.0f ) / ( dims * m_volumeSize[ a ] ) : 0.0f;
            data[ a ] = scale;
            data[ 4 + a ] = 0.5f / dims - m_volumeMin[ a ] * scale;
            data[ 8 + a ] = (Float32) m_lightFactor[ a ];
        }
        data[ 3 ] = 0.5f / (Float32) m_volumeDims[ 2 ];
        data[ 7 ] = data[ 11 ] = 0.0f;
        data += VolumeVectorCount * 4;
    }
    if ( GUCEF_NULL == m_cubes )
        return;

    // more than a pass has: the volumes nearest to the camera
    UInt32 chosen[ MaxPassProbes ];
    UInt32 count = 0;
    if ( m_probes.size() <= MaxPassProbes )
    {
        for ( ; count<(UInt32) m_probes.size(); ++count )
            chosen[ count ] = count;
    }
    else
    {
        const Ogre::Vector3 camera = sceneManager.getCamerasInProgress().renderingCamera->getDerivedPosition();
        Float32 distances[ MaxPassProbes ];
        for ( UInt32 i=0; i<(UInt32) m_probes.size(); ++i )
        {
            const Float32 distance = (Float32) camera.distance( m_probes[ i ].centre ) - m_probes[ i ].reach;
            UInt32 at = count;
            if ( MaxPassProbes == count )
            {
                at = 0;
                for ( UInt32 c=1; c<count; ++c )
                    at = distances[ c ] > distances[ at ] ? c : at;
                if ( distances[ at ] <= distance )
                    continue;
                // the others keep their order
                --count;
                for ( UInt32 c=at; c<count; ++c )
                {
                    chosen[ c ] = chosen[ c + 1 ];
                    distances[ c ] = distances[ c + 1 ];
                }
            }
            chosen[ count ] = i;
            distances[ count++ ] = distance;
        }
    }
    data[ 0 ] = (Float32) count;
    data[ 1 ] = (Float32) ( m_cubes->getNumMipmaps() - 1 );
    data[ 2 ] = m_definitionReflection * m_reflectionFactor;
    data[ 3 ] = m_isMixing ? 1.0f : 0.0f;
    data += 4;
    for ( UInt32 i=0; i<count; ++i )
        memcpy( data + i * ProbeFloatCount, m_probes[ chosen[ i ] ].data, ProbeFloatCount * sizeof( Float32 ) );
    memset( data + count * ProbeFloatCount, 0, ( MaxPassProbes - count ) * ProbeFloatCount * sizeof( Float32 ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */
