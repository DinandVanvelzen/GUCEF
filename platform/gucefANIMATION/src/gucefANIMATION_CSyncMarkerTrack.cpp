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

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONNAMETABLE_H
#include "gucefANIMATION_CAnimationNameTable.h"
#define GUCEF_ANIMATION_CANIMATIONNAMETABLE_H
#endif /* GUCEF_ANIMATION_CANIMATIONNAMETABLE_H ? */

#include "gucefANIMATION_CSyncMarkerTrack.h"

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

CSyncMarkerTrack::CSyncMarkerTrack( void )
    : m_markers()
    , m_times()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSyncMarkerTrack::AddMarker( Float32 time, const CORE::CString& name )
{GUCEF_TRACE;

    if ( !( time >= 0.0f && time <= 1.0e9f ) )
        return false;

    SMarker marker;
    marker.time = time;
    marker.id = CAnimationGlobal::Instance()->GetNameTable().GetOrAddId( name );
    if ( CAnimationNameTable::InvalidId == marker.id )
        return false;

    size_t position = m_times.size();
    while ( position > 0 && m_times[ position-1 ] > time )
        --position;
    m_markers.insert( m_markers.begin() + position, marker );
    m_times.insert( m_times.begin() + position, time );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSyncMarkerTrack::Clear( void )
{GUCEF_TRACE;

    m_markers.clear();
    m_times.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CSyncMarkerTrack::GetMarkerCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_markers.size() );
}

/*-------------------------------------------------------------------------*/

const CSyncMarkerTrack::SMarker&
CSyncMarkerTrack::GetMarker( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_markers[ index ];
}

/*-------------------------------------------------------------------------*/

const Float32*
CSyncMarkerTrack::GetTimes( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_times.empty() ? GUCEF_NULL : &m_times[ 0 ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSyncMarkerTrack::GetMarkerName( UInt32 index ) const
{GUCEF_TRACE;

    if ( index >= m_markers.size() )
        return CORE::CString::Empty;
    return CAnimationGlobal::Instance()->GetNameTable().GetName( m_markers[ index ].id );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
