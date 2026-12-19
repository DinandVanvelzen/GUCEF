/*
 *  AssetWorkbenchStageOGRE: shadow cameras fitted to the content of a stage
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

#include <OgreCamera.h>
#include <OgreLight.h>
#include <OgreMath.h>
#include <OgreSceneNode.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "AssetWorkbenchStageOGRE_COgreBoundsShadowCameraSetup.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 SmallestRadius = 0.0001f;

/** The orientation of a camera that looks along 'direction' (unit length), with the vertical of the world as up where it can */
Ogre::Quaternion
LookAlong( const Ogre::Vector3& direction )
{
    Ogre::Vector3 up = Ogre::Vector3::UNIT_Y;
    if ( Ogre::Math::Abs( up.dotProduct( direction ) ) > 0.999f )
        up = Ogre::Vector3::UNIT_Z;
    // a camera looks along its -z
    return Ogre::Quaternion( Ogre::Math::lookRotation( -direction, up ) );
}

/** Gives the culling camera of a shadow texture the projection of the shadow camera (they share the node, so the pose) */
void
CopyProjection( const Ogre::Camera& from, Ogre::Frustum* to )
{
    if ( GUCEF_NULL == to || to == &from )
        return;
    to->setProjectionType( from.getProjectionType() );
    to->setAspectRatio( from.getAspectRatio() );
    if ( Ogre::PT_ORTHOGRAPHIC == from.getProjectionType() )
        to->setOrthoWindow( from.getOrthoWindowWidth(), from.getOrthoWindowHeight() );
    else
        to->setFOVy( from.getFOVy() );
    to->setNearClipDistance( from.getNearClipDistance() );
    to->setFarClipDistance( from.getFarClipDistance() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 COgreBoundsShadowCameraSetup::Margin = 1.02f;

/*-------------------------------------------------------------------------*/

COgreBoundsShadowCameraSetup::COgreBoundsShadowCameraSetup( void )
    : Ogre::ShadowCameraSetup()
    , m_centre( Ogre::Vector3::ZERO )
    , m_radius( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreBoundsShadowCameraSetup::~COgreBoundsShadowCameraSetup()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreBoundsShadowCameraSetup::SetBounds( const Ogre::Vector3& centre, Float32 radius )
{GUCEF_TRACE;

    m_centre = centre;
    m_radius = radius > SmallestRadius ? radius : SmallestRadius;
}

/*-------------------------------------------------------------------------*/

const Ogre::Vector3&
COgreBoundsShadowCameraSetup::GetCentre( void ) const
{GUCEF_TRACE;

    return m_centre;
}

/*-------------------------------------------------------------------------*/

Float32
COgreBoundsShadowCameraSetup::GetRadius( void ) const
{GUCEF_TRACE;

    return m_radius;
}

/*-------------------------------------------------------------------------*/

void
COgreBoundsShadowCameraSetup::getShadowCamera( const Ogre::SceneManager* /* sceneManager */ ,
                                           const Ogre::Camera* /* camera */             ,
                                           const Ogre::Viewport* /* viewport */         ,
                                           const Ogre::Light* light                     ,
                                           Ogre::Camera* textureCamera                  ,
                                           size_t /* iteration */                       ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == light || GUCEF_NULL == textureCamera || GUCEF_NULL == textureCamera->getParentSceneNode() )
        return;
    Ogre::SceneNode* node = textureCamera->getParentSceneNode();
    const Float32 radius = m_radius * Margin;

    if ( Ogre::Light::LT_DIRECTIONAL == light->getType() )
    {
        // outside of the sphere, looking along the light at its centre; the depth range is the sphere and a little
        Ogre::Vector3 direction = light->getDerivedDirection();
        direction.normalise();
        const Float32 distance = 2.0f * radius;
        node->setPosition( m_centre - direction * distance );
        node->setOrientation( LookAlong( direction ) );
        textureCamera->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
        textureCamera->setAspectRatio( 1.0f );
        textureCamera->setOrthoWindow( 2.0f * radius, 2.0f * radius );
        textureCamera->setNearClipDistance( distance - radius );
        textureCamera->setFarClipDistance( distance + radius );
    }
    else
    {
        const Ogre::Vector3 position = light->getDerivedPosition();
        Ogre::Vector3 toCentre = m_centre - position;
        const Float32 distance = toCentre.length();
        node->setPosition( position );
        textureCamera->setProjectionType( Ogre::PT_PERSPECTIVE );
        textureCamera->setAspectRatio( 1.0f );
        if ( distance > radius * 1.05f )
        {
            // the cone of rays from the light that holds the sphere
            toCentre /= distance;
            node->setOrientation( LookAlong( toCentre ) );
            textureCamera->setFOVy( Ogre::Radian( 2.0f * asinf( radius / distance ) ) );
            textureCamera->setNearClipDistance( distance - radius );
            textureCamera->setFarClipDistance( distance + radius );
        }
        else
        {
            // inside of the content: the cone of the light, as the default setup of Ogre has it
            Ogre::Vector3 direction = light->getDerivedDirection();
            direction.normalise();
            node->setOrientation( LookAlong( direction ) );
            Ogre::Degree fieldOfView( Ogre::Light::LT_SPOTLIGHT == light->getType() ? light->getSpotlightOuterAngle().valueDegrees() * 1.2f : 120.0f );
            if ( fieldOfView.valueDegrees() > 175.0f )
                fieldOfView = Ogre::Degree( 175.0f );
            textureCamera->setFOVy( fieldOfView );
            textureCamera->setNearClipDistance( 0.01f * radius );
            textureCamera->setFarClipDistance( distance + radius );
        }
    }
    CopyProjection( *textureCamera, textureCamera->getCullingFrustum() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
