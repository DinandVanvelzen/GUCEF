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

#include "gucefANIMATION_CAnimationEventTrack.h"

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

CAnimationEventTrack::CAnimationEventTrack( void )
    : m_events()
    , m_times()
    , m_strings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAnimationEventTrack::AddEvent( Float32 time                     ,
                                const CORE::CString& name        ,
                                Int32 intValue                   ,
                                Float32 floatValue               ,
                                const CORE::CString& stringValue )
{GUCEF_TRACE;

    if ( !( time >= 0.0f && time <= 1.0e9f ) || !( 0.0f == floatValue - floatValue ) )
        return false;

    SEvent event;
    event.time = time;
    event.id = CAnimationGlobal::Instance()->GetNameTable().GetOrAddId( name );
    if ( CAnimationNameTable::InvalidId == event.id )
        return false;
    event.intValue = intValue;
    event.floatValue = floatValue;
    if ( !stringValue.IsNULLOrEmpty() )
    {
        size_t i = 0;
        while ( i < m_strings.size() && !( m_strings[ i ] == stringValue ) )
            ++i;
        if ( i == m_strings.size() )
            m_strings.push_back( stringValue );
        event.stringIndex = static_cast< Int32 >( i );
    }

    size_t position = m_times.size();
    while ( position > 0 && m_times[ position-1 ] > time )
        --position;
    m_events.insert( m_events.begin() + position, event );
    m_times.insert( m_times.begin() + position, time );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationEventTrack::Clear( void )
{GUCEF_TRACE;

    m_events.clear();
    m_times.clear();
    m_strings.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationEventTrack::GetEventCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_events.size() );
}

/*-------------------------------------------------------------------------*/

const CAnimationEventTrack::SEvent&
CAnimationEventTrack::GetEvent( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_events[ index ];
}

/*-------------------------------------------------------------------------*/

const Float32*
CAnimationEventTrack::GetTimes( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_times.empty() ? GUCEF_NULL : &m_times[ 0 ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationEventTrack::GetEventName( UInt32 index ) const
{GUCEF_TRACE;

    if ( index >= m_events.size() )
        return CORE::CString::Empty;
    return CAnimationGlobal::Instance()->GetNameTable().GetName( m_events[ index ].id );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationEventTrack::GetEventString( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( index >= m_events.size() || m_events[ index ].stringIndex < 0 )
        return CORE::CString::Empty;
    return m_strings[ m_events[ index ].stringIndex ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
