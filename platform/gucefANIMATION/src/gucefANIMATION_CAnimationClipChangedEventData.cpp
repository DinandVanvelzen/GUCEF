/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include "gucefANIMATION_CAnimationClipChangedEventData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationClipChangedEventData::CAnimationClipChangedEventData( void )
    : CORE::CICloneable()
    , m_clip()
    , m_targets()
    , m_hasRange( false )
    , m_from( 0.0f )
    , m_to( 0.0f )
    , m_infoChanged( false )
    , m_undo( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationClipChangedEventData::CAnimationClipChangedEventData( const CAnimationClipChangedEventData& src )
    : CORE::CICloneable( src )
    , m_clip( src.m_clip )
    , m_targets( src.m_targets )
    , m_hasRange( src.m_hasRange )
    , m_from( src.m_from )
    , m_to( src.m_to )
    , m_infoChanged( src.m_infoChanged )
    , m_undo( src.m_undo )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationClipChangedEventData::~CAnimationClipChangedEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationClipChangedEventData&
CAnimationClipChangedEventData::operator=( const CAnimationClipChangedEventData& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_clip = src.m_clip;
        m_targets = src.m_targets;
        m_hasRange = src.m_hasRange;
        m_from = src.m_from;
        m_to = src.m_to;
        m_infoChanged = src.m_infoChanged;
        m_undo = src.m_undo;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAnimationClipChangedEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAnimationClipChangedEventData( *this );
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipChangedEventData::Reset( void )
{GUCEF_TRACE;

    m_targets.clear();
    m_hasRange = false;
    m_from = 0.0f;
    m_to = 0.0f;
    m_infoChanged = false;
    m_undo = false;
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipChangedEventData::AddChange( const CORE::CString& target, Float32 from, Float32 to )
{GUCEF_TRACE;

    if ( !target.IsNULLOrEmpty() )
        m_targets.insert( target );
    if ( from > to )
    {
        const Float32 swap = from;
        from = to;
        to = swap;
    }
    if ( !m_hasRange )
    {
        m_from = from;
        m_to = to;
        m_hasRange = true;
        return;
    }
    m_from = from < m_from ? from : m_from;
    m_to = to > m_to ? to : m_to;
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipChangedEventData::SetInfoChanged( void )
{GUCEF_TRACE;

    m_infoChanged = true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipChangedEventData::SetClip( const TAnimationClipPtr& clip )
{GUCEF_TRACE;

    m_clip = clip;
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipChangedEventData::SetUndo( bool undo )
{GUCEF_TRACE;

    m_undo = undo;
}

/*-------------------------------------------------------------------------*/

const TAnimationClipPtr&
CAnimationClipChangedEventData::GetClip( void ) const
{GUCEF_TRACE;

    return m_clip;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CAnimationClipChangedEventData::GetTargets( void ) const
{GUCEF_TRACE;

    return m_targets;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipChangedEventData::HasTimeRange( void ) const
{GUCEF_TRACE;

    return m_hasRange;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationClipChangedEventData::GetFrom( void ) const
{GUCEF_TRACE;

    return m_from;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationClipChangedEventData::GetTo( void ) const
{GUCEF_TRACE;

    return m_to;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipChangedEventData::IsInfoChanged( void ) const
{GUCEF_TRACE;

    return m_infoChanged;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipChangedEventData::IsUndo( void ) const
{GUCEF_TRACE;

    return m_undo;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
