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

#include <math.h>

#include "gucefANIMATION_CAnimationGraphEventData.h"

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

CAnimationGraphEventData::CAnimationGraphEventData( void )
    : CORE::CICloneable()
    , m_eventName( GUCEF_NULL )
    , m_stringValue( GUCEF_NULL )
    , m_sourceNodeId( GUCEF_NULL )
    , m_fromState( GUCEF_NULL )
    , m_toState( GUCEF_NULL )
    , m_eventId( 0 )
    , m_intValue( 0 )
    , m_floatValue( 0.0f )
    , m_sourceNode( 0 )
    , m_weight( 0.0f )
    , m_clipTime( 0.0f )
    , m_interrupted( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationGraphEventData::CAnimationGraphEventData( const CAnimationGraphEventData& src )
    : CORE::CICloneable( src )
    , m_eventName( GUCEF_NULL )
    , m_stringValue( GUCEF_NULL )
    , m_sourceNodeId( GUCEF_NULL )
    , m_fromState( GUCEF_NULL )
    , m_toState( GUCEF_NULL )
    , m_eventId( src.m_eventId )
    , m_intValue( src.m_intValue )
    , m_floatValue( src.m_floatValue )
    , m_sourceNode( src.m_sourceNode )
    , m_weight( src.m_weight )
    , m_clipTime( src.m_clipTime )
    , m_interrupted( src.m_interrupted )
{GUCEF_TRACE;

    TakeOwnership( src );
}

/*-------------------------------------------------------------------------*/

CAnimationGraphEventData::~CAnimationGraphEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationGraphEventData&
CAnimationGraphEventData::operator=( const CAnimationGraphEventData& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_eventId = src.m_eventId;
        m_intValue = src.m_intValue;
        m_floatValue = src.m_floatValue;
        m_sourceNode = src.m_sourceNode;
        m_weight = src.m_weight;
        m_clipTime = src.m_clipTime;
        m_interrupted = src.m_interrupted;
        TakeOwnership( src );
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphEventData::TakeOwnership( const CAnimationGraphEventData& src )
{GUCEF_TRACE;

    const CORE::CString* const texts[ 5 ] = { src.m_eventName, src.m_stringValue, src.m_sourceNodeId, src.m_fromState, src.m_toState };
    const CORE::CString** const targets[ 5 ] = { &m_eventName, &m_stringValue, &m_sourceNodeId, &m_fromState, &m_toState };
    for ( UInt32 i=0; i<5; ++i )
    {
        if ( GUCEF_NULL == texts[ i ] )
        {
            *targets[ i ] = GUCEF_NULL;
            continue;
        }
        m_ownedTexts[ i ] = *texts[ i ];
        *targets[ i ] = &m_ownedTexts[ i ];
    }
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAnimationGraphEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAnimationGraphEventData( *this );
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphEventData::Reset( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_eventName = m_stringValue = m_sourceNodeId = m_fromState = m_toState = GUCEF_NULL;
    m_eventId = 0;
    m_intValue = 0;
    m_floatValue = 0.0f;
    m_sourceNode = 0;
    m_weight = 0.0f;
    m_clipTime = 0.0f;
    m_interrupted = false;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphEventData::SetNotify( UInt32 eventId                      ,
                                     const CORE::CString* eventName      ,
                                     Int32 intValue                      ,
                                     Float32 floatValue                  ,
                                     const CORE::CString* stringValue    ,
                                     UInt32 sourceNode                   ,
                                     const CORE::CString* sourceNodeId   ,
                                     Float32 weight                      ,
                                     Float32 clipTime                    ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Reset();
    m_eventId = eventId;
    m_eventName = eventName;
    m_intValue = intValue;
    m_floatValue = floatValue;
    m_stringValue = stringValue;
    m_sourceNode = sourceNode;
    m_sourceNodeId = sourceNodeId;
    m_weight = weight;
    m_clipTime = clipTime;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphEventData::SetSource( UInt32 sourceNode, const CORE::CString* sourceNodeId ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Reset();
    m_sourceNode = sourceNode;
    m_sourceNodeId = sourceNodeId;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphEventData::SetStates( UInt32 stateMachineNode                 ,
                                     const CORE::CString* stateMachineId     ,
                                     const CORE::CString* fromState          ,
                                     const CORE::CString* toState            ,
                                     bool interrupted                        ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Reset();
    m_sourceNode = stateMachineNode;
    m_sourceNodeId = stateMachineId;
    m_fromState = fromState;
    m_toState = toState;
    m_interrupted = interrupted;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphEventData::GetEventId( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_eventId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationGraphEventData::GetEventName( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_eventName ? *m_eventName : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

Int32
CAnimationGraphEventData::GetIntValue( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_intValue;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationGraphEventData::GetFloatValue( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_floatValue;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationGraphEventData::GetStringValue( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_stringValue ? *m_stringValue : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphEventData::GetSourceNode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_sourceNode;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationGraphEventData::GetSourceNodeId( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_sourceNodeId ? *m_sourceNodeId : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationGraphEventData::GetWeight( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_weight;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationGraphEventData::GetClipTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_clipTime;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationGraphEventData::GetFromState( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_fromState ? *m_fromState : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationGraphEventData::GetToState( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_toState ? *m_toState : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphEventData::GetInterrupted( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_interrupted;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
