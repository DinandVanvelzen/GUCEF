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

#include "IrradianceField/OgreIrradianceField.h"
#include "OgreHlmsCompute.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbs.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreItem.h"
#include "OgreLight.h"
#include "OgreMesh2.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "Vct/OgreVctLighting.h"
#include "Vct/OgreVctVoxelizer.h"

#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#include "pluginglueOGRENEXT_COgreNextIndirectLight.h"
#include "pluginglueOGRENEXT_COgreNextMaterialExtension.h"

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

const UInt32 EndOfVoxelQueues = 200;
const UInt32 ProbesPerFrame = 512;

// a scene that is being loaded gets its voxels again at most this often
const Float32 SecondsBetweenChecks = 1.0f;

/*-------------------------------------------------------------------------*/

Float32
GetBrightest( const Ogre::ColourValue& colour )
{GUCEF_TRACE;

    const Float32 redGreen = colour.r > colour.g ? colour.r : colour.g;
    return redGreen > colour.b ? redGreen : colour.b;
}

/*-------------------------------------------------------------------------*/

/** What the voxels and the probes need and the render system does not have, empty for nothing */
CORE::CString
FindMissing( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() || GUCEF_NULL == root->getRenderSystem()->getCapabilities() || GUCEF_NULL == root->getHlmsManager()->getComputeHlms() )
        return "initialised render system";
    if ( !root->getRenderSystem()->getCapabilities()->hasCapability( Ogre::RSC_COMPUTE_PROGRAM ) )
        return "compute shaders";
    const char* const jobs[] = { "VCT/Voxelizer", "VCT/LightInjection", "IrradianceField/Gen" };
    for ( size_t j=0; j<sizeof( jobs ) / sizeof( jobs[ 0 ] ); ++j )
    {
        if ( GUCEF_NULL == root->getHlmsManager()->getComputeHlms()->findComputeJobNoThrow( jobs[ j ] ) )
            return CORE::CString( "compute job " ) + jobs[ j ];
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** Whether the voxels can have an Item: all of it an opaque surface of the PBS that keeps its shape */
bool
IsForVoxels( const COgreNextHlmsPbs& hlms, const Ogre::Item& item )
{GUCEF_TRACE;

    if ( !item.isVisible() || !item.isAttached() || item.hasSkeleton() || item.getRenderQueueGroup() >= EndOfVoxelQueues || 0 == item.getNumSubItems() )
        return false;
    for ( size_t s=0; s<item.getNumSubItems(); ++s )
    {
        const Ogre::HlmsDatablock* datablock = item.getSubItem( s )->getDatablock();
        if ( GUCEF_NULL == datablock || datablock->getCreator() != &hlms || datablock->getBlendblock( false )->isAutoTransparent() )
            return false;
        const COgreNextMaterialExtension* extension = hlms.GetMaterialExtension( *datablock );
        if ( GUCEF_NULL != extension && 0 != extension->GetProperty( "gucef_impostor" ) )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextIndirectLight::COgreNextIndirectLight( void )
    : COgreNextHlmsPassFeature( Order )
    , m_kind( KIND_NONE )
    , m_voxelResolution( 128 )
    , m_probeResolution( 16 )
    , m_range( 64.0f )
    , m_hlms( GUCEF_NULL )
    , m_sceneManager( GUCEF_NULL )
    , m_voxelizer( GUCEF_NULL )
    , m_lighting( GUCEF_NULL )
    , m_field( GUCEF_NULL )
    , m_ambient( Ogre::ColourValue::Black )
    , m_isInvalid( true )
    , m_isReady( false )
    , m_isCubeAtCamera( false )
    , m_origin( Ogre::Vector3::ZERO )
    , m_size( 0.0f )
    , m_eye( Ogre::Vector3::ZERO )
    , m_sceneItemCount( 0 )
    , m_itemCount( 0 )
    , m_secondsSinceCheck( 0.0f )
    , m_brightestEmission( 0.0f )
    , m_lightValues()
    , m_newLightValues()
    , m_openProbes( 0 )
    , m_voxelizeCount( 0 )
    , m_lightCount( 0 )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        m_intensity[ c ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextIndirectLight::~COgreNextIndirectLight()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::IsSupported( void )
{GUCEF_TRACE;

    return FindMissing().IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetResolution( UInt32 voxels, UInt32 probes )
{GUCEF_TRACE;

    m_voxelResolution = voxels < 32 ? 32 : ( voxels > 256 ? 256 : voxels - voxels % 16 );
    m_probeResolution = 2;
    while ( m_probeResolution < 32 && m_probeResolution * 2 <= probes )
        m_probeResolution *= 2;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetRange( Float32 range )
{GUCEF_TRACE;

    if ( range > 0.0f )
        m_range = range;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::Create( COgreNextHlmsPbs& hlms, Ogre::SceneManager& sceneManager, EKind kind, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( KIND_NONE == kind )
        return true;
    const CORE::CString missing = FindMissing();
    if ( !missing.IsNULLOrEmpty() )
    {
        problem = "there is no " + missing;
        return false;
    }
    m_hlms = &hlms;
    m_sceneManager = &sceneManager;
    m_kind = kind;
    m_isInvalid = true;
    m_voxelizeCount = 0;
    m_lightCount = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::Destroy( void )
{GUCEF_TRACE;

    SetActive( false );
    delete m_field;
    m_field = GUCEF_NULL;
    delete m_lighting;
    m_lighting = GUCEF_NULL;
    delete m_voxelizer;
    m_voxelizer = GUCEF_NULL;
    m_hlms = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    m_kind = KIND_NONE;
    m_isReady = false;
    m_itemCount = 0;
    m_openProbes = 0;
    m_lightValues.clear();
}

/*-------------------------------------------------------------------------*/

COgreNextIndirectLight::EKind
COgreNextIndirectLight::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetIntensity( const Float32 intensity[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        m_intensity[ c ] = intensity[ c ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetAmbient( const Ogre::ColourValue& ambient )
{GUCEF_TRACE;

    m_ambient = ambient;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::Invalidate( void )
{GUCEF_TRACE;

    m_isInvalid = true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::CollectItems( TItemVector& items, Ogre::Vector3& lowest, Ogre::Vector3& highest )
{GUCEF_TRACE;

    m_brightestEmission = 0.0f;
    Ogre::SceneManager::MovableObjectIterator i = m_sceneManager->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME );
    while ( i.hasMoreElements() )
    {
        Ogre::Item* item = static_cast< Ogre::Item* >( i.getNext() );
        if ( !IsForVoxels( *m_hlms, *item ) )
            continue;
        const Ogre::Aabb box = item->getWorldAabbUpdated();
        const Ogre::Vector3 low = box.getMinimum(), high = box.getMaximum();
        if ( !box.mCenter.isNaN() && low.x <= high.x && box.mHalfSize.length() < 1e9f )
        {
            if ( items.empty() )
            {
                lowest = low;
                highest = high;
            }
            lowest.makeFloor( low );
            highest.makeCeil( high );
            items.push_back( item );
            for ( size_t s=0; s<item->getNumSubItems(); ++s )
            {
                const Ogre::Vector3 emission = static_cast< const Ogre::HlmsPbsDatablock* >( item->getSubItem( s )->getDatablock() )->getEmissive();
                const Float32 brightest = GetBrightest( Ogre::ColourValue( emission.x, emission.y, emission.z ) );
                m_brightestEmission = brightest > m_brightestEmission ? brightest : m_brightestEmission;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

size_t
COgreNextIndirectLight::CountItems( void ) const
{GUCEF_TRACE;

    size_t count = 0;
    Ogre::SceneManager::MovableObjectIterator i = m_sceneManager->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME );
    while ( i.hasMoreElements() )
    {
        if ( IsForVoxels( *m_hlms, *static_cast< const Ogre::Item* >( i.getNext() ) ) )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::PlaceCube( const Ogre::Vector3& lowest, const Ogre::Vector3& highest, const Ogre::Vector3& eye )
{GUCEF_TRACE;

    const Ogre::Vector3 extent = highest - lowest;
    Float32 size = extent.x > extent.y ? extent.x : extent.y;
    size = extent.z > size ? extent.z : size;
    // two voxels of room on each side for the filter
    size *= 1.0f + 4.0f / (Float32) m_voxelResolution;
    size = size > 1e-3f ? size : 1e-3f;
    m_isCubeAtCamera = size > 2.0f * m_range;
    Ogre::Vector3 centre = ( lowest + highest ) * 0.5f;
    if ( m_isCubeAtCamera )
    {
        size = 2.0f * m_range;
        for ( UInt32 a=0; a<3; ++a )
        {
            if ( extent[ a ] > size )
                centre[ a ] = eye[ a ];
        }
    }
    m_size = size;
    m_eye = eye;
    m_origin = centre - Ogre::Vector3( size * 0.5f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::Voxelize( const Ogre::Vector3& eye )
{GUCEF_TRACE;

    TItemVector items;
    Ogre::Vector3 lowest, highest;
    m_isInvalid = false;
    m_secondsSinceCheck = 0.0f;
    m_sceneItemCount = CountItems();
    CollectItems( items, lowest, highest );
    m_itemCount = (UInt32) items.size();
    m_isReady = false;
    m_lightValues.clear();
    if ( items.empty() )
        return;
    PlaceCube( lowest, highest, eye );

    if ( GUCEF_NULL == m_voxelizer )
    {
        m_voxelizer = new Ogre::VctVoxelizer( Ogre::Id::generateNewId< Ogre::VctVoxelizer >(), Ogre::Root::getSingleton().getRenderSystem(), Ogre::Root::getSingleton().getHlmsManager(), true );
        m_voxelizer->setResolution( m_voxelResolution, m_voxelResolution, m_voxelResolution );
    }
    const Ogre::Aabb cube( m_origin + Ogre::Vector3( m_size * 0.5f ), Ogre::Vector3( m_size * 0.5f ) );
    m_itemCount = 0;
    for ( size_t i=0; i<items.size(); ++i )
    {
        if ( !cube.intersects( items[ i ]->getWorldAabb() ) )
            continue;
        m_voxelizer->addItem( items[ i ], false );
        ++m_itemCount;
    }
    if ( 0 == m_itemCount )
        return;
    m_voxelizer->setRegionToVoxelize( false, cube );
    m_voxelizer->dividideOctants( 1, 1, 1 );
    m_voxelizer->build( m_sceneManager );
    // an Item can be gone before the voxels are made again
    m_voxelizer->removeAllItems();
    ++m_voxelizeCount;

    if ( GUCEF_NULL == m_lighting )
    {
        m_lighting = new Ogre::VctLighting( Ogre::Id::generateNewId< Ogre::VctLighting >(), m_voxelizer, true );
        m_lighting->setAllowMultipleBounces( true );
    }
    if ( KIND_FIELD == m_kind )
    {
        if ( GUCEF_NULL == m_field )
            m_field = new Ogre::IrradianceField( Ogre::Root::getSingletonPtr(), m_sceneManager );
        Ogre::IrradianceFieldSettings settings;
        settings.mDepthProbeResolution = 16;
        settings.mIrradianceResolution = 8;
        for ( UInt32 a=0; a<3; ++a )
            settings.mNumProbes[ a ] = m_probeResolution;
        // initialize() moves the grid one cell out: this undoes it, so that each cell of the cube has its probe in the middle
        const Float32 count = (Float32) m_probeResolution;
        const Float32 size = m_size * count / ( count + 2.0f );
        m_field->initialize( settings, m_origin + Ogre::Vector3( m_size * 0.5f / count + size / count ), Ogre::Vector3( size ), m_lighting );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::ReadLights( TFloatVector& values, Float32& brightest ) const
{GUCEF_TRACE;

    values.clear();
    Float32 sum = 0.0f, brightestLocal = 0.0f;
    const Float32 nearest = 2.0f * m_size / (Float32) m_voxelResolution;
    Ogre::SceneManager::MovableObjectIterator i = m_sceneManager->getMovableObjectIterator( Ogre::LightFactory::FACTORY_TYPE_NAME );
    while ( i.hasMoreElements() )
    {
        Ogre::Light* light = static_cast< Ogre::Light* >( i.getNext() );
        if ( !light->isAttached() || !light->getVisible() )
            continue;
        const Ogre::ColourValue colour = light->getDiffuseColour() * light->getPowerScale();
        const Ogre::Vector3 position = light->getParentNode()->_getDerivedPositionUpdated();
        const Ogre::Quaternion orientation = light->getParentNode()->_getDerivedOrientationUpdated();
        const Ogre::Vector2 size = light->getDerivedRectSize();
        const Ogre::Light::LightTypes type = light->getType();
        const Float32 entries[] = { (Float32) type, colour.r, colour.g, colour.b, position.x, position.y, position.z, orientation.w, orientation.x, orientation.y, orientation.z,
                                    light->getAttenuationRange(), light->getAttenuationLinear(), light->getAttenuationQuadric(), light->getSpotlightInnerAngle().valueRadians(),
                                    light->getSpotlightOuterAngle().valueRadians(), light->getSpotlightFalloff(), size.x, size.y };
        values.insert( values.end(), entries, entries + sizeof( entries ) / sizeof( entries[ 0 ] ) );

        Float32 strength = GetBrightest( colour );
        if ( Ogre::Light::LT_DIRECTIONAL == type )
        {
            sum += strength;
            continue;
        }
        if ( Ogre::Light::LT_POINT == type || Ogre::Light::LT_SPOTLIGHT == type )
            strength /= 0.5f + ( light->getAttenuationLinear() + light->getAttenuationQuadric() * nearest ) * nearest;
        brightestLocal = strength > brightestLocal ? strength : brightestLocal;
    }
    brightest = ( sum + brightestLocal ) / Ogre::Math::PI + m_brightestEmission;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::Update( const Ogre::Vector3& eye, Float32 deltaSeconds, CORE::CString& problem )
{GUCEF_TRACE;

    if ( KIND_NONE == m_kind )
        return true;
    try
    {
        m_secondsSinceCheck += deltaSeconds > 0.0f ? deltaSeconds : 0.0f;
        bool isFirst = !m_isReady;
        if ( !m_isInvalid && m_secondsSinceCheck >= SecondsBetweenChecks )
        {
            m_secondsSinceCheck = 0.0f;
            m_isInvalid = m_sceneItemCount != CountItems();
            for ( UInt32 a=0; a<3 && m_isCubeAtCamera; ++a )
            {
                if ( fabsf( eye[ a ] - m_eye[ a ] ) > m_size * 0.25f )
                    m_isInvalid = true;
            }
        }
        if ( m_isInvalid )
        {
            Voxelize( eye );
            isFirst = true;
        }
        if ( 0 == m_itemCount )
            return true;

        // light that changes while the probes follow the last change waits for them
        if ( 0 == m_openProbes || isFirst )
        {
            Float32 brightest = 0.0f;
            ReadLights( m_newLightValues, brightest );
            if ( isFirst || m_newLightValues != m_lightValues )
            {
                // the voxels hold values up to 1; steps of a factor two keep the scale of the probes that wait
                const Float32 multiplier = brightest > 1e-12f ? powf( 2.0f, -ceilf( log2f( brightest ) ) ) : 1.0f;
                const bool hasNewScale = isFirst || multiplier != m_lighting->getBakingMultiplier();
                m_lighting->setBakingMultiplier( multiplier );
                m_lighting->update( m_sceneManager, 1, 1.0f, false );
                ++m_lightCount;
                m_lightValues.swap( m_newLightValues );
                if ( GUCEF_NULL != m_field )
                {
                    m_field->reset();
                    m_openProbes = m_probeResolution * m_probeResolution * m_probeResolution;
                    if ( hasNewScale )
                    {
                        m_field->update( m_openProbes );
                        m_openProbes = 0;
                    }
                }
                m_isReady = true;
            }
        }
        if ( 0 < m_openProbes )
        {
            const UInt32 count = m_openProbes < ProbesPerFrame ? m_openProbes : ProbesPerFrame;
            m_field->update( count );
            m_openProbes -= count;
        }
        m_lighting->mMultiplier = ( m_intensity[ 0 ] + m_intensity[ 1 ] + m_intensity[ 2 ] ) / 3.0f;
        if ( KIND_VOXEL == m_kind )
            m_lighting->setAmbient( m_ambient, m_ambient );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
        if ( GUCEF_NULL != m_voxelizer )
            m_voxelizer->removeAllItems();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetActive( bool isActive )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_hlms )
        return;
    const bool isDrawn = isActive && m_isReady && m_intensity[ 0 ] + m_intensity[ 1 ] + m_intensity[ 2 ] > 0.0f;
    if ( KIND_FIELD == m_kind && GUCEF_NULL != m_field )
    {
        if ( isDrawn )
            m_hlms->setIrradianceField( m_field );
        else
        if ( m_hlms->getIrradianceField() == m_field )
            m_hlms->setIrradianceField( GUCEF_NULL );
    }
    if ( KIND_VOXEL == m_kind && GUCEF_NULL != m_lighting )
    {
        if ( isDrawn )
            m_hlms->setVctLighting( m_lighting );
        else
        if ( m_hlms->getVctLighting() == m_lighting )
            m_hlms->setVctLighting( GUCEF_NULL );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::IsReady( void ) const
{GUCEF_TRACE;

    return m_isReady;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextIndirectLight::GetVoxelizeCount( void ) const
{GUCEF_TRACE;

    return m_voxelizeCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextIndirectLight::GetLightCount( void ) const
{GUCEF_TRACE;

    return m_lightCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextIndirectLight::GetItemCount( void ) const
{GUCEF_TRACE;

    return m_itemCount;
}

/*-------------------------------------------------------------------------*/

const Ogre::Vector3&
COgreNextIndirectLight::GetOrigin( void ) const
{GUCEF_TRACE;

    return m_origin;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextIndirectLight::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::HasField( bool casterPass ) const
{GUCEF_TRACE;

    return !casterPass && GUCEF_NULL != m_field && GUCEF_NULL != m_hlms && m_hlms->getIrradianceField() == m_field;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& )
{GUCEF_TRACE;

    if ( !HasField( casterPass ) )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( "gucef_indirect_light", 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextIndirectLight::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return HasField( casterPass ) ? 4 * sizeof( Float32 ) : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager&, Float32* data )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        data[ c ] = m_intensity[ c ] / m_lighting->getCurrentBakingMultiplier();
    data[ 3 ] = (Float32) m_probeResolution;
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
