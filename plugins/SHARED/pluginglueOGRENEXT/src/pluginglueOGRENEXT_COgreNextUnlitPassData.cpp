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

#include "OgreCamera.h"
#include "OgreMatrix4.h"
#include "OgreRenderPassDescriptor.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"

#include "pluginglueOGRENEXT_COgreNextUnlitPassData.h"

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

COgreNextUnlitPassData::COgreNextUnlitPassData( void )
    : COgreNextHlmsPassFeature( Order )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextUnlitPassData::~COgreNextUnlitPassData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextUnlitPassData::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return casterPass ? 0 : 3 * 4 * sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextUnlitPassData::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager& sceneManager, Float32* data )
{GUCEF_TRACE;

    // the projection of HlmsUnlit::preparePassHash()
    Ogre::Matrix4 projection = sceneManager.getCamerasInProgress().renderingCamera->getProjectionMatrixWithRSDepth();
    const Ogre::RenderPassDescriptor* target = Ogre::Root::getSingleton().getRenderSystem()->getCurrentPassDescriptor();
    if ( GUCEF_NULL != target && target->requiresTextureFlipping() )
    {
        for ( UInt32 column=0; column<4; ++column )
            projection[ 1 ][ column ] = -projection[ 1 ][ column ];
    }
    const Ogre::Matrix4 inverse = projection.inverse();
    for ( UInt32 row=0; row<3; ++row )
    {
        for ( UInt32 column=0; column<4; ++column )
            data[ row * 4 + column ] = (Float32) inverse[ row ][ column ];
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

/*-------------------------------------------------------------------------*/
