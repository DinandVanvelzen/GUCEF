/*
 *  AssetWorkbenchStageOGRENEXT: one view of the stage of the cook target ogrenext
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
#include <OgreCamera.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageViewSlot.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageViewSlot::COgreNextStageViewSlot( void )
    : m_sceneManager( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_cameraName()
    , m_left( 0 )
    , m_top( 0 )
    , m_width( 0 )
    , m_height( 0 )
    , m_cameraState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageViewSlot::~COgreNextStageViewSlot()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageViewSlot::Initialize( Ogre::SceneManager& sceneManager, const CORE::CString& cameraName )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_camera )
        return false;

    try
    {
        Ogre::Camera* camera = sceneManager.createCamera( cameraName.STL_String() );
        camera->setAutoAspectRatio( false );
        // OgreNext attaches a new camera to the root node: the camera moves on a node of its own so that it does not move the content
        camera->detachFromParent();
        Ogre::SceneNode* node = sceneManager.getRootSceneNode()->createChildSceneNode();
        node->attachObject( camera );
        m_sceneManager = &sceneManager;
        m_camera = camera;
        m_node = node;
        m_cameraName = cameraName;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageViewSlot: The camera " << cameraName << " cannot be made: " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageViewSlot::Release( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sceneManager )
    {
        try
        {
            if ( GUCEF_NULL != m_node && GUCEF_NULL != m_camera )
                m_node->detachObject( m_camera );
            if ( GUCEF_NULL != m_camera )
                m_sceneManager->destroyCamera( m_camera );
            if ( GUCEF_NULL != m_node )
                m_sceneManager->destroySceneNode( m_node );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageViewSlot: The camera " << m_cameraName << " cannot be removed: " << e.getFullDescription() );
        }
    }
    m_sceneManager = GUCEF_NULL;
    m_camera = GUCEF_NULL;
    m_node = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageViewSlot::IsInitialized( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_camera;
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
COgreNextStageViewSlot::GetCamera( void ) const
{GUCEF_TRACE;

    return m_camera;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreNextStageViewSlot::GetNode( void ) const
{GUCEF_TRACE;

    return m_node;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextStageViewSlot::GetCameraName( void ) const
{GUCEF_TRACE;

    return m_cameraName;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageViewSlot::SetRect( UInt32 left, UInt32 top, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_left = left;
    m_top = top;
    m_width = width;
    m_height = height;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageViewSlot::GetLeft( void ) const
{GUCEF_TRACE;

    return m_left;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageViewSlot::GetTop( void ) const
{GUCEF_TRACE;

    return m_top;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageViewSlot::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageViewSlot::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextStageViewSlot::GetAspect( void ) const
{GUCEF_TRACE;

    return 0 == m_height ? 1.0f : (Float32) m_width / (Float32) m_height;
}

/*-------------------------------------------------------------------------*/

ASSETWORKBENCH::CStageCameraState&
COgreNextStageViewSlot::GetCameraState( void )
{GUCEF_TRACE;

    return m_cameraState;
}

/*-------------------------------------------------------------------------*/

const ASSETWORKBENCH::CStageCameraState&
COgreNextStageViewSlot::GetCameraState( void ) const
{GUCEF_TRACE;

    return m_cameraState;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
