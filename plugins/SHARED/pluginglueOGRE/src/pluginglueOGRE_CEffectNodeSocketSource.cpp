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

#include "OgreNode.h"
#include "OgreSceneNode.h"
#include "OgreEntity.h"
#include "OgreSkeletonInstance.h"
#include "OgreBone.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#include "pluginglueOGRECOMMON_SfxConversion.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H ? */

#include "pluginglueOGRE_CEffectNodeSocketSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEffectNodeSocketSource::CEffectNodeSocketSource( void )
    : SFX::CIEffectSocketSource()
    , m_sockets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectNodeSocketSource::~CEffectNodeSocketSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CEffectNodeSocketSource::SetNodeSocket( const CORE::CString& name, Ogre::Node* node, const Ogre::Vector3& offsetPosition, const Ogre::Quaternion& offsetOrientation )
{GUCEF_TRACE;

    SSocket socket;
    socket.name = name;
    socket.node = node;
    socket.entity = GUCEF_NULL;
    socket.offsetPosition = offsetPosition;
    socket.offsetOrientation = offsetOrientation;

    const UInt32 existing = FindSocket( name );
    if ( InvalidSocket != existing )
    {
        m_sockets[ existing ] = socket;
        return existing;
    }
    m_sockets.push_back( socket );
    return (UInt32) m_sockets.size() - 1;
}

/*-------------------------------------------------------------------------*/

bool
CEffectNodeSocketSource::SetBoneSocket( const CORE::CString& name, Ogre::Entity* entity, const CORE::CString& bone, const Ogre::Vector3& offsetPosition, const Ogre::Quaternion& offsetOrientation )
{GUCEF_TRACE;

    if ( GUCEF_NULL == entity || !entity->hasSkeleton() )
        return false;
    Ogre::SkeletonInstance* skeleton = entity->getSkeleton();
    if ( GUCEF_NULL == skeleton || !skeleton->hasBone( bone.STL_String() ) )
        return false;

    SSocket socket;
    socket.name = name;
    socket.node = skeleton->getBone( bone.STL_String() );
    socket.entity = entity;
    socket.offsetPosition = offsetPosition;
    socket.offsetOrientation = offsetOrientation;

    const UInt32 existing = FindSocket( name );
    if ( InvalidSocket != existing )
        m_sockets[ existing ] = socket;
    else
        m_sockets.push_back( socket );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectNodeSocketSource::Clear( void )
{GUCEF_TRACE;

    m_sockets.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectNodeSocketSource::FindSocket( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sockets.size(); ++i )
        if ( m_sockets[ i ].name == name )
            return (UInt32) i;
    return InvalidSocket;
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectNodeSocketSource::GetSocketCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sockets.size();
}

/*-------------------------------------------------------------------------*/

bool
CEffectNodeSocketSource::GetSocketWorldTransform( UInt32 socketIndex, MATH::TFloat32Vector3D& position, MATH::TFloat32Quaternion& orientation ) const
{GUCEF_TRACE;

    if ( socketIndex >= m_sockets.size() )
        return false;
    const SSocket& socket = m_sockets[ socketIndex ];
    if ( GUCEF_NULL == socket.node )
        return false;

    // the transform of the node, or of the bone relative to the entity, times the offset
    const Ogre::Quaternion nodeOrientation = socket.node->_getDerivedOrientation();
    const Ogre::Vector3 localPosition = socket.node->_getDerivedPosition() + nodeOrientation * ( socket.node->_getDerivedScale() * socket.offsetPosition );
    const Ogre::Quaternion localOrientation = nodeOrientation * socket.offsetOrientation;

    if ( GUCEF_NULL == socket.entity )
    {
        GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( localPosition, position );
        GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( localOrientation, orientation );
        return true;
    }

    Ogre::Node* parent = socket.entity->getParentNode();
    if ( GUCEF_NULL == parent )
        return false;
    const Ogre::Quaternion parentOrientation = parent->_getDerivedOrientation();
    GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( parent->_getDerivedPosition() + parentOrientation * ( parent->_getDerivedScale() * localPosition ), position );
    GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( parentOrientation * localOrientation, orientation );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
