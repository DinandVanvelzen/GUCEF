/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#include "OgreItem.h"
#include "OgreSceneNode.h"


#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H
#include "animpluginOGRENEXT_COgreNextCrowd.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H ? */

#include "animpluginOGRENEXT_COgreNextCrowdSocketSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextCrowdSocketSource::COgreNextCrowdSocketSource( void )
    : SFX::CIEffectSocketSource()
    , m_crowd( GUCEF_NULL )
    , m_character( 0 )
    , m_sockets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextCrowdSocketSource::~COgreNextCrowdSocketSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextCrowdSocketSource::Bind( const COgreNextCrowd& crowd, UInt32 character, const ANIMATION::CSocketSet& sockets, const ANIMATION::CRigMapping* mapping )
{GUCEF_TRACE;

    Unbind();
    const CCrowdClipBaker* clips = crowd.GetClips( crowd.GetMeshSet( character ) );
    if ( GUCEF_NULL == clips )
        return false;
    CORE::CString problems;
    if ( !sockets.Resolve( *clips->GetSkeleton(), mapping, (Float32) crowd.GetItem( character )->getLocalRadius(), m_sockets, &problems ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextCrowdSocketSource: sockets are left out: " << problems );
    m_crowd = &crowd;
    m_character = character;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowdSocketSource::Unbind( void )
{GUCEF_TRACE;

    m_crowd = GUCEF_NULL;
    m_character = 0;
    m_sockets.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCrowdSocketSource::IsBound( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_crowd && m_crowd->IsCharacter( m_character );
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRENEXT::CEffectTarget
COgreNextCrowdSocketSource::MakeTarget( void ) const
{GUCEF_TRACE;

    if ( !IsBound() )
        return PLUGINGLUE::OGRENEXT::CEffectTarget();
    Ogre::Item* item = m_crowd->GetItem( m_character );
    PLUGINGLUE::OGRENEXT::CEffectTarget target( m_crowd->GetSceneNode( m_character ), (Float32) item->getLocalRadius(), this );
    target.entities.push_back( item );
    return target;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextCrowdSocketSource::FindSocket( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<m_sockets.size(); ++s )
        if ( m_sockets[ s ].name == name )
            return (UInt32) s;
    return InvalidSocket;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextCrowdSocketSource::GetSocketCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sockets.size();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCrowdSocketSource::GetSocketWorldTransform( UInt32 socketIndex, MATH::TFloat32Vector3D& position, MATH::TFloat32Quaternion& orientation ) const
{GUCEF_TRACE;

    if ( !IsBound() || socketIndex >= m_sockets.size() )
        return false;
    const ANIMATION::CSocketSet::SResolvedSocket& socket = m_sockets[ socketIndex ];
    MATH::TFloat32Transform3D model;
    if ( socket.boneIndex >= 0 && !m_crowd->GetBoneTransform( m_character, (UInt32) socket.boneIndex, model ) )
        return false;
    model = MATH::TFloat32Transform3D::Combine( model, socket.offset );

    const Ogre::SceneNode& node = *m_crowd->GetSceneNode( m_character );
    position = ToMathVector( node.getPosition() + node.getOrientation() * ( node.getScale() * Ogre::Vector3( (Ogre::Real) model.position.x, (Ogre::Real) model.position.y, (Ogre::Real) model.position.z ) ) );
    orientation = ToMathQuaternion( node.getOrientation() * ToOgreQuaternion( model.rotation ) );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
