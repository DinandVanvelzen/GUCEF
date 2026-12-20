/*
 *  AssetWorkbenchStageOGRENEXT: the lights of the stage of the cook target ogrenext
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

#include <OgreException.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreLight.h>
#include <OgreColourValue.h>
#include <OgreVector3.h>
#include <OgreQuaternion.h>
#include <OgreMath.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageShadows.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageLightRig.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The attenuation range of a point or spot light that has no range of its own */
const Float32 UnlimitedLightRange = 100000.0f;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 COgreNextStageLightRig::PhysicallyBasedPowerScale = 3.14159265358979f;

/*-------------------------------------------------------------------------*/

COgreNextStageLightRig::COgreNextStageLightRig( void )
    : m_sceneManager( GUCEF_NULL )
    , m_cameraNode( GUCEF_NULL )
    , m_worldNode( GUCEF_NULL )
    , m_rig()
    , m_lights()
    , m_lightNodes()
    , m_radius( 1.0f )
    , m_powerScale( PhysicallyBasedPowerScale )
    , m_shadowsAllowed( true )
    , m_shadowFarDistance( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageLightRig::~COgreNextStageLightRig()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageLightRig::Initialize( Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sceneManager )
        return false;
    try
    {
        m_cameraNode = sceneManager.getRootSceneNode()->createChildSceneNode();
        m_worldNode = sceneManager.getRootSceneNode()->createChildSceneNode();
        m_sceneManager = &sceneManager;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageLightRig: The nodes of the lights cannot be made: " << e.getFullDescription() );
    }
    Release();
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLightRig::Release( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sceneManager )
    {
        try
        {
            for ( size_t i=0; i<m_lights.size(); ++i )
            {
                m_lightNodes[ i ]->detachObject( m_lights[ i ] );
                m_sceneManager->destroyLight( m_lights[ i ] );
                m_sceneManager->destroySceneNode( m_lightNodes[ i ] );
            }
            if ( GUCEF_NULL != m_cameraNode )
                m_sceneManager->destroySceneNode( m_cameraNode );
            if ( GUCEF_NULL != m_worldNode )
                m_sceneManager->destroySceneNode( m_worldNode );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageLightRig: The lights cannot be removed: " << e.getFullDescription() );
        }
    }
    m_lights.clear();
    m_lightNodes.clear();
    m_cameraNode = GUCEF_NULL;
    m_worldNode = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLightRig::SetRig( const CStageLightRig& rig )
{GUCEF_TRACE;

    m_rig = rig;
    if ( m_rig.lights.size() > (size_t) CStageLightRig::MaxLights )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageLightRig: The rig " << m_rig.name << " has more than " << CStageLightRig::MaxLights << " lights, the others are left out" );
        m_rig.lights.erase( m_rig.lights.begin() + CStageLightRig::MaxLights, m_rig.lights.end() );
    }
    if ( GUCEF_NULL == m_sceneManager )
        return;

    try
    {
        const UInt32 count = (UInt32) m_rig.lights.size();
        while ( (UInt32) m_lights.size() < count )
        {
            Ogre::Light* light = m_sceneManager->createLight();
            Ogre::SceneNode* node = m_cameraNode->createChildSceneNode();
            node->attachObject( light );
            light->setCastShadows( false );
            m_lights.push_back( light );
            m_lightNodes.push_back( node );
        }
        while ( (UInt32) m_lights.size() > count )
        {
            m_lightNodes.back()->detachObject( m_lights.back() );
            m_sceneManager->destroyLight( m_lights.back() );
            m_sceneManager->destroySceneNode( m_lightNodes.back() );
            m_lights.pop_back();
            m_lightNodes.pop_back();
        }
        for ( UInt32 i=0; i<count; ++i )
            PlaceLight( i );
        // the PBS divides an ambient light of one colour by pi too: a white surface shows the ambient light of the rig
        const Ogre::ColourValue ambient( m_rig.ambient[ 0 ] * PhysicallyBasedPowerScale, m_rig.ambient[ 1 ] * PhysicallyBasedPowerScale, m_rig.ambient[ 2 ] * PhysicallyBasedPowerScale, 1.0f );
        m_sceneManager->setAmbientLight( ambient, ambient, Ogre::Vector3::UNIT_Y );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageLightRig: The lights of the rig " << m_rig.name << " cannot be made: " << e.getFullDescription() );
    }
}

/*-------------------------------------------------------------------------*/

const CStageLightRig&
COgreNextStageLightRig::GetRig( void ) const
{GUCEF_TRACE;

    return m_rig;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageLightRig::GetLightCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_lights.size();
}

/*-------------------------------------------------------------------------*/

Ogre::Light*
COgreNextStageLightRig::GetLight( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_lights.size() ? m_lights[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextStageLightRig::GetPowerScale( void ) const
{GUCEF_TRACE;

    return m_powerScale;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLightRig::SetShadowsAllowed( bool allowed )
{GUCEF_TRACE;

    if ( allowed == m_shadowsAllowed )
        return;
    m_shadowsAllowed = allowed;
    for ( UInt32 i=0; i<(UInt32) m_lights.size(); ++i )
        PlaceLight( i );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLightRig::SetShadowFarDistance( Float32 distance )
{GUCEF_TRACE;

    if ( distance == m_shadowFarDistance )
        return;
    m_shadowFarDistance = distance;
    for ( size_t i=0; i<m_lights.size(); ++i )
        m_lights[ i ]->setShadowFarDistance( distance );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLightRig::SetFocus( const Float32 target[ 3 ], const Float32 centre[ 3 ], Float32 radius )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return;
    m_cameraNode->setPosition( target[ 0 ], target[ 1 ], target[ 2 ] );
    m_worldNode->setPosition( centre[ 0 ], centre[ 1 ], centre[ 2 ] );
    if ( radius != m_radius )
    {
        // point and spot lights are placed and fade in units of the radius of the content
        m_radius = radius;
        for ( UInt32 i=0; i<(UInt32) m_lights.size(); ++i )
            PlaceLight( i );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageLightRig::TurnCameraRig( Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return false;
    const Ogre::Quaternion orientation( w, x, y, z );
    if ( m_cameraNode->getOrientation() == orientation )
        return false;
    m_cameraNode->setOrientation( orientation );
    bool turned = false;
    for ( size_t i=0; i<m_lightNodes.size(); ++i )
    {
        if ( m_lightNodes[ i ]->getParentSceneNode() == m_cameraNode )
        {
            m_lightNodes[ i ]->_getFullTransformUpdated();
            turned = true;
        }
    }
    return turned;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageLightRig::HasLocalCameraLight( void ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_rig.lights.size(); ++i )
        if ( m_rig.lights[ i ].enabled && SStageLight::LIGHTTYPE_DIRECTIONAL != m_rig.lights[ i ].type && SStageLight::LIGHTSPACE_WORLD != m_rig.lights[ i ].space )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLightRig::PlaceLight( UInt32 index )
{GUCEF_TRACE;

    if ( index >= (UInt32) m_lights.size() || index >= (UInt32) m_rig.lights.size() )
        return;
    const SStageLight& setting = m_rig.lights[ index ];
    Ogre::Light* light = m_lights[ index ];
    Ogre::SceneNode* node = m_lightNodes[ index ];

    Ogre::SceneNode* parent = SStageLight::LIGHTSPACE_WORLD == setting.space ? m_worldNode : m_cameraNode;
    if ( node->getParentSceneNode() != parent )
    {
        node->getParentSceneNode()->removeChild( node );
        parent->addChild( node );
    }

    const bool directional = SStageLight::LIGHTTYPE_DIRECTIONAL == setting.type;
    light->setType( directional ? Ogre::Light::LT_DIRECTIONAL : ( SStageLight::LIGHTTYPE_SPOT == setting.type ? Ogre::Light::LT_SPOTLIGHT : Ogre::Light::LT_POINT ) );

    Ogre::Vector3 from( 0.0f, 0.0f, 1.0f );
    setting.GetFromVector( from.x, from.y, from.z );
    node->setPosition( directional ? Ogre::Vector3::ZERO : from.normalisedCopy() * ( setting.distance * m_radius ) );
    // the light shines along -z of its node: a directional light travels away from where it comes from, a spot aims at the origin
    // of the rig. The orientation is that in the space of the rig, whichever way the rig is turned just now
    node->setOrientation( Ogre::Vector3::NEGATIVE_UNIT_Z.getRotationTo( ( -from ).normalisedCopy() ) );

    const Ogre::ColourValue colour( setting.colour[ 0 ], setting.colour[ 1 ], setting.colour[ 2 ] );
    light->setPowerScale( m_powerScale );
    light->setDiffuseColour( colour * setting.intensity );
    light->setSpecularColour( colour * ( setting.specularFactor * setting.intensity ) );
    if ( !directional )
        light->setAttenuation( setting.range > 0.0f ? setting.range * m_radius : UnlimitedLightRange, 1.0f, 0.0f, 0.0f );
    if ( SStageLight::LIGHTTYPE_SPOT == setting.type )
        light->setSpotlightRange( Ogre::Degree( setting.spotInnerDegrees ), Ogre::Degree( setting.spotOuterDegrees ), 1.0f );
    light->setVisible( setting.enabled );
    light->setCastShadows( m_shadowsAllowed && COgreNextStageShadows::IsShadowCaster( m_rig, setting ) );
    if ( !directional && setting.enabled && !light->getCastShadows() )
    {
        // a point or spot light without a shadow map is only drawn by Forward+: 16 x 8 cells of the view in 24 slices
        if ( GUCEF_NULL == m_sceneManager->getForwardPlus() )
            m_sceneManager->setForwardClustered( true, 16, 8, 24, 96, 4, 4, 1.0f, 500.0f );
    }
    if ( m_shadowFarDistance > 0.0f )
        light->setShadowFarDistance( m_shadowFarDistance );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
