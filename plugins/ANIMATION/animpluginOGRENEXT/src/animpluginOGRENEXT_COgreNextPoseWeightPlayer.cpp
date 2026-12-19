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

#ifndef GUCEF_ANIMATION_CANIMATIONPLAYER_H
#include "gucefANIMATION_CAnimationPlayer.h"
#define GUCEF_ANIMATION_CANIMATIONPLAYER_H
#endif /* GUCEF_ANIMATION_CANIMATIONPLAYER_H ? */

#include "animpluginOGRENEXT_COgreNextPoseWeightPlayer.h"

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

const Int32 COgreNextPoseWeightPlayer::InvalidWeight = -1;

/*-------------------------------------------------------------------------*/

COgreNextPoseWeightPlayer::COgreNextPoseWeightPlayer( void )
    : m_morphs()
    , m_names()
    , m_clipNames()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextPoseWeightPlayer::~COgreNextPoseWeightPlayer()
{GUCEF_TRACE;

    Detach();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPoseWeightPlayer::Attach( Ogre::Item& item, const CORE::CDataNode& morph, CORE::CString& problem )
{GUCEF_TRACE;

    Detach();
    const PLUGINGLUE::OGRENEXT::COgreNextMorphPlayer::TItemVector items( 1, &item );
    if ( !m_morphs.AddNode( CORE::CString::Empty, items, morph, problem ) )
    {
        m_morphs.Clear();
        return false;
    }
    m_morphs.GetTargetNames( CORE::CString::Empty, m_names );
    m_morphs.GetClipNames( m_clipNames );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextPoseWeightPlayer::Detach( void )
{GUCEF_TRACE;

    m_morphs.Stop();
    m_morphs.Clear();
    m_names.clear();
    m_clipNames.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPoseWeightPlayer::IsAttached( void ) const
{GUCEF_TRACE;

    return 0 != m_morphs.GetNodeCount();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextPoseWeightPlayer::GetWeightCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_names.size();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextPoseWeightPlayer::GetWeightName( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_names.size() ? m_names[ index ] : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

Int32
COgreNextPoseWeightPlayer::FindWeight( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t n=0; n<m_names.size(); ++n )
        if ( m_names[ n ] == name )
            return (Int32) n;

    const char* text = name.C_String();
    const char* tail = text;
    for ( const char* c = text; GUCEF_NULL != c && '\0' != *c; ++c )
        if ( '/' == *c || '.' == *c )
            tail = c + 1;
    if ( tail != text && '\0' != *tail )
    {
        const CORE::CString shortName( tail );
        for ( size_t n=0; n<m_names.size(); ++n )
            if ( m_names[ n ] == shortName )
                return (Int32) n;
    }
    return InvalidWeight;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPoseWeightPlayer::SetWeight( UInt32 index, Float32 weight )
{GUCEF_TRACE;

    return index < m_names.size() && m_morphs.SetWeight( CORE::CString::Empty, m_names[ index ], weight );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextPoseWeightPlayer::GetWeight( UInt32 index ) const
{GUCEF_TRACE;

    Float32 weight = 0.0f;
    if ( index < m_names.size() )
        m_morphs.GetWeight( CORE::CString::Empty, m_names[ index ], weight );
    return weight;
}

/*-------------------------------------------------------------------------*/

void
COgreNextPoseWeightPlayer::GetClipNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names = m_clipNames;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPoseWeightPlayer::HasClip( const CORE::CString& clipName ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<m_clipNames.size(); ++c )
        if ( m_clipNames[ c ] == clipName )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPoseWeightPlayer::SampleClip( const CORE::CString& clipName, Float32 time, Float32 influence )
{GUCEF_TRACE;

    return m_morphs.Sample( clipName, time, influence );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPoseWeightPlayer::Follow( const ANIMATION::CAnimationPlayer& player, Float32 influence )
{GUCEF_TRACE;

    if ( !player.IsBound() )
        return false;
    return m_morphs.Sample( player.GetBinding()->GetClip()->GetInfo().name, (Float32) player.GetTime(), influence );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
