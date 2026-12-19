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
#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#include "pluginglueOGRECOMMON_SfxConversion.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H ? */

#include "pluginglueOGRE_CEffectLine.h"
#include "pluginglueOGRE_CEffectNodeSocketSource.h"

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #include "OgreItem.h"
  #include "Animation/OgreSkeletonInstance.h"
  #include "Animation/OgreBone.h"
  #include "OgreMatrix4.h"
#else
  #include "OgreEntity.h"
  #include "OgreSkeletonInstance.h"
  #include "OgreBone.h"
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The transform of a bone in the space of its skeleton, as of the last update of the skeleton */
void
GetBoneTransform( const Ogre::Bone& bone, Ogre::Vector3& position, Ogre::Quaternion& orientation, Ogre::Vector3& scale )
{GUCEF_TRACE;

    #if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
    Ogre::Matrix4 transform;
    bone._getLocalSpaceTransform().store( &transform );
    transform.decomposition( position, scale, orientation );
    #else
    position = bone._getDerivedPosition();
    orientation = bone._getDerivedOrientation();
    scale = bone._getDerivedScale();
    #endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */
}

}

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
    socket.bone = GUCEF_NULL;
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
CEffectNodeSocketSource::SetBoneSocket( const CORE::CString& name, TEffectEntity* entity, const CORE::CString& bone, const Ogre::Vector3& offsetPosition, const Ogre::Quaternion& offsetOrientation )
{GUCEF_TRACE;

    if ( GUCEF_NULL == entity || !entity->hasSkeleton() )
        return false;
    #if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
    Ogre::SkeletonInstance* skeleton = entity->getSkeletonInstance();
    #else
    Ogre::SkeletonInstance* skeleton = entity->getSkeleton();
    #endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */
    if ( GUCEF_NULL == skeleton || !skeleton->hasBone( bone.STL_String() ) )
        return false;

    SSocket socket;
    socket.name = name;
    socket.node = GUCEF_NULL;
    socket.bone = skeleton->getBone( bone.STL_String() );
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
    if ( GUCEF_NULL == socket.node && GUCEF_NULL == socket.bone )
        return false;

    // the transform of the node, or of the bone relative to the entity, times the offset
    Ogre::Vector3 basePosition;
    Ogre::Quaternion baseOrientation;
    Ogre::Vector3 baseScale;
    if ( GUCEF_NULL != socket.node )
    {
        basePosition = CEffectLine::GetPosition( *socket.node );
        baseOrientation = CEffectLine::GetOrientation( *socket.node );
        baseScale = CEffectLine::GetScale( *socket.node );
    }
    else
        GetBoneTransform( *socket.bone, basePosition, baseOrientation, baseScale );
    const Ogre::Vector3 localPosition = basePosition + baseOrientation * ( baseScale * socket.offsetPosition );
    const Ogre::Quaternion localOrientation = baseOrientation * socket.offsetOrientation;

    if ( GUCEF_NULL == socket.entity )
    {
        GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( localPosition, position );
        GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( localOrientation, orientation );
        return true;
    }

    Ogre::Node* parent = socket.entity->getParentNode();
    if ( GUCEF_NULL == parent )
        return false;
    const Ogre::Quaternion parentOrientation = CEffectLine::GetOrientation( *parent );
    GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( CEffectLine::GetPosition( *parent ) + parentOrientation * ( CEffectLine::GetScale( *parent ) * localPosition ), position );
    GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( parentOrientation * localOrientation, orientation );
    return true;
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
