/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#include "OgreSceneNode.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CEffectLine.h"
#include "pluginglueOGRE_CEffectTarget.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEffectTarget::CEffectTarget( void )
    : baseNode( GUCEF_NULL )
    , worldPosition( Ogre::Vector3::ZERO )
    , entities()
    , boundingRadius( 1.0f )
    , sockets( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectTarget::CEffectTarget( Ogre::SceneNode* node, Float32 radius, const SFX::CIEffectSocketSource* socketSource )
    : baseNode( node )
    , worldPosition( Ogre::Vector3::ZERO )
    , entities()
    , boundingRadius( radius )
    , sockets( socketSource )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectTarget
CEffectTarget::AtWorldPosition( const Ogre::Vector3& position, Float32 radius )
{GUCEF_TRACE;

    CEffectTarget target( GUCEF_NULL, radius, GUCEF_NULL );
    target.worldPosition = position;
    return target;
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CEffectTarget::GetWorldPosition( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != baseNode ? CEffectLine::GetPosition( *baseNode ) : worldPosition;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
