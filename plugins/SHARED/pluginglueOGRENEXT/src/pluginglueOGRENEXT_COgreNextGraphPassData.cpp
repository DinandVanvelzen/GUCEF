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

#include <OgreCamera.h>
#include <OgreControllerManager.h>
#include <OgreRenderPassDescriptor.h>
#include <OgreRenderSystem.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreTextureGpu.h>
#include <OgreViewport.h>

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H
#include "pluginglueOGRENEXT_COgreNextGraphPassData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H ? */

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

const UInt32 PassVectorCount = 12;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextGraphPassData::COgreNextGraphPassData( void )
    : COgreNextHlmsPassFeature( Order )
    , m_hasTime( false )
    , m_exposure( 1.0f )
    , m_sunDirection( Ogre::Vector3::UNIT_Y )
    , m_sunIlluminance( Ogre::Vector3::UNIT_SCALE )
{GUCEF_TRACE;

    m_time[ 0 ] = m_time[ 1 ] = m_time[ 2 ] = 0.0f;
    m_wind[ 0 ] = 1.0f;
    m_wind[ 1 ] = m_wind[ 2 ] = 0.0f;
    m_wind[ 3 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextGraphPassData::~COgreNextGraphPassData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextGraphPassData::SetTime( Float32 realTime, Float32 gameTime, Float32 gameDelta )
{GUCEF_TRACE;

    m_hasTime = true;
    m_time[ 0 ] = realTime;
    m_time[ 1 ] = gameTime;
    m_time[ 2 ] = gameDelta;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGraphPassData::SetExposure( Float32 exposure )
{GUCEF_TRACE;

    m_exposure = exposure;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGraphPassData::SetSun( const Ogre::Vector3& direction, const Ogre::Vector3& illuminance )
{GUCEF_TRACE;

    m_sunDirection = direction;
    m_sunIlluminance = illuminance;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGraphPassData::SetWind( const Ogre::Vector3& direction, Float32 strength, Float32 speed )
{GUCEF_TRACE;

    Ogre::Vector2 level( direction.x, direction.z );
    if ( level.normalise() > 0.0f )
    {
        m_wind[ 0 ] = (Float32) level.x;
        m_wind[ 1 ] = (Float32) level.y;
    }
    m_wind[ 2 ] = strength;
    m_wind[ 3 ] = speed;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGraphPassData::GetPassDataSize( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return PassVectorCount * 4 * sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGraphPassData::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager& sceneManager, Float32* data )
{GUCEF_TRACE;

    const Ogre::CamerasInProgress cameras = sceneManager.getCamerasInProgress();
    const Ogre::Camera& camera = *cameras.renderingCamera;
    const Ogre::Matrix4 view = camera.getViewMatrix( true );
    const Ogre::Matrix4 inverse = view.inverseAffine();
    for ( UInt32 row=0; row<3; ++row )
    {
        for ( UInt32 column=0; column<4; ++column )
        {
            data[ row * 4 + column ] = (Float32) view[ row ][ column ];
            data[ 12 + row * 4 + column ] = (Float32) inverse[ row ][ column ];
        }
    }

    // a graph that looks at the camera gives the same surface in the shadow maps as in the picture
    const Ogre::Vector3 position = ( GUCEF_NULL != cameras.lodCamera ? cameras.lodCamera : &camera )->getDerivedPosition();
    data[ 24 ] = (Float32) position.x;
    data[ 25 ] = (Float32) position.y;
    data[ 26 ] = (Float32) position.z;
    data[ 27 ] = m_exposure;

    if ( m_hasTime )
    {
        data[ 28 ] = m_time[ 0 ];
        data[ 29 ] = m_time[ 1 ];
        data[ 30 ] = m_time[ 2 ];
    }
    else
    {
        const Ogre::ControllerManager& controllers = Ogre::ControllerManager::getSingleton();
        data[ 28 ] = data[ 29 ] = (Float32) controllers.getElapsedTime();
        data[ 30 ] = (Float32) controllers.getFrameTimeSource()->getValue();
    }
    data[ 31 ] = 0.0f;

    // the pixels of a window of OpenGL count from below, those of all other targets from above
    Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
    const Ogre::RenderPassDescriptor* target = renderSystem->getCurrentPassDescriptor();
    const bool isFromBelow = GUCEF_NULL != target && Ogre::String::npos != renderSystem->getName().find( "OpenGL" ) && !target->requiresTextureFlipping();
    const Ogre::Viewport* viewport = sceneManager.getCurrentViewport0();
    data[ 32 ] = data[ 33 ] = 1.0f;
    data[ 34 ] = data[ 35 ] = 0.0f;
    if ( GUCEF_NULL != viewport )
    {
        data[ 32 ] = (Float32) viewport->getActualWidth();
        data[ 33 ] = (Float32) viewport->getActualHeight();
        data[ 34 ] = (Float32) viewport->getActualLeft();
        data[ 35 ] = (Float32) viewport->getActualTop();
        if ( isFromBelow && GUCEF_NULL != viewport->getCurrentTarget() )
            data[ 35 ] = (Float32) viewport->getCurrentTarget()->getHeight() - data[ 35 ] - data[ 33 ];
    }

    data[ 36 ] = (Float32) m_sunDirection.x;
    data[ 37 ] = (Float32) m_sunDirection.y;
    data[ 38 ] = (Float32) m_sunDirection.z;
    data[ 39 ] = isFromBelow ? 1.0f : 0.0f;
    data[ 40 ] = (Float32) m_sunIlluminance.x;
    data[ 41 ] = (Float32) m_sunIlluminance.y;
    data[ 42 ] = (Float32) m_sunIlluminance.z;
    data[ 43 ] = 0.0f;
    for ( UInt32 w=0; w<4; ++w )
        data[ 44+w ] = m_wind[ w ];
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
