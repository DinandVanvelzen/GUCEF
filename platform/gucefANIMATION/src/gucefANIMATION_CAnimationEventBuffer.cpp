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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefANIMATION_CAnimationEventBuffer.h"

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

CAnimationEventBuffer::SRecord::SRecord( void )
    : clip( GUCEF_NULL )
    , eventIndex( 0 )
    , id( 0 )
    , time( 0.0f )
    , intValue( 0 )
    , floatValue( 0.0f )
    , stringIndex( -1 )
    , weight( 0.0f )
    , source( 0 )
{
}

/*-------------------------------------------------------------------------*/

CAnimationEventBuffer::CAnimationEventBuffer( UInt32 capacity )
    : m_records( capacity )
    , m_count( 0 )
    , m_overflow( 0 )
    , m_totalOverflow( 0 )
    , m_overflowLogged( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationEventBuffer::CAnimationEventBuffer( const CAnimationEventBuffer& src )
    : m_records( src.m_records )
    , m_count( src.m_count )
    , m_overflow( src.m_overflow )
    , m_totalOverflow( src.m_totalOverflow )
    , m_overflowLogged( src.m_overflowLogged )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationEventBuffer::~CAnimationEventBuffer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationEventBuffer&
CAnimationEventBuffer::operator=( const CAnimationEventBuffer& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_records = src.m_records;
        m_count = src.m_count;
        m_overflow = src.m_overflow;
        m_totalOverflow = src.m_totalOverflow;
        m_overflowLogged = src.m_overflowLogged;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CAnimationEventBuffer::SetCapacity( UInt32 capacity )
{GUCEF_TRACE;

    m_records.resize( capacity );
    m_count = 0;
    m_overflow = 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationEventBuffer::GetCapacity( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_records.size() );
}

/*-------------------------------------------------------------------------*/

void
CAnimationEventBuffer::Clear( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_count = 0;
    m_overflow = 0;
}

/*-------------------------------------------------------------------------*/

void
CAnimationEventBuffer::CountOverflow( UInt32 events ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( 0 == events )
        return;
    m_overflow = m_overflow + events < m_overflow ? 0xFFFFFFFFU : m_overflow + events;
    m_totalOverflow += events;
    if ( !m_overflowLogged )
    {
        // once per buffer: the only work here that is not realtime-safe, and it marks a capacity that is set too low
        m_overflowLogged = true;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AnimationEventBuffer: More events in one update than its capacity of " << GetCapacity() <<
            "; events are dropped. Raise the capacity of the buffer" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAnimationEventBuffer::Add( const SRecord& record ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_count >= m_records.size() )
    {
        CountOverflow( 1 );
        return false;
    }
    m_records[ m_count ] = record;
    ++m_count;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationEventBuffer::AddEvent( const CAnimationClip& clip, UInt32 eventIndex, Float32 weight, UInt32 source ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const CAnimationEventTrack& events = clip.GetEvents();
    if ( eventIndex >= events.GetEventCount() )
        return false;
    const CAnimationEventTrack::SEvent& event = events.GetEvent( eventIndex );
    SRecord record;
    record.clip = &clip;
    record.eventIndex = eventIndex;
    record.id = event.id;
    record.time = event.time;
    record.intValue = event.intValue;
    record.floatValue = event.floatValue;
    record.stringIndex = event.stringIndex;
    record.weight = weight;
    record.source = source;
    return Add( record );
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationEventBuffer::GetCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_count;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationEventBuffer::IsFull( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_count >= m_records.size();
}

/*-------------------------------------------------------------------------*/

const CAnimationEventBuffer::SRecord&
CAnimationEventBuffer::GetRecord( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( index < m_count );
    return m_records[ index ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationEventBuffer::GetString( const SRecord& record ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == record.clip || record.stringIndex < 0 )
        return CORE::CString::Empty;
    return record.clip->GetEvents().GetEventString( record.eventIndex );
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationEventBuffer::GetOverflowCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_overflow;
}

/*-------------------------------------------------------------------------*/

UInt64
CAnimationEventBuffer::GetTotalOverflowCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_totalOverflow;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
