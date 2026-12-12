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

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#include "gucefANIMATION_CAnimationStateMachineDefinition.h"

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

static bool
ReadNumber( const CORE::CDataNode& node, const char* name, Float64& value )
{GUCEF_TRACE;

    const CORE::CVariant& member = node.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    if ( member.IsNULLOrEmpty() )
        return false;
    value = member.AsFloat64( 1.0e300, true );
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
HasMember( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return GUCEF_NULL != node.GetAttribute( CORE::CString( name ) ) || GUCEF_NULL != node.FindChild( CORE::CString( name ) );
}

/*-------------------------------------------------------------------------*/

CAnimationStateMachineDefinition::SState::SState( void )
    : id()
    , node()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CAnimationStateMachineDefinition::STransition::STransition( void )
    : from( AnyState )
    , to( 0 )
    , conditions()
    , hasExitTime( false )
    , exitTime( 0.0f )
    , hasExitRemaining( false )
    , exitRemaining( 0.0f )
    , duration( 0.0f )
    , hasDurationFraction( false )
    , durationFraction( 0.0f )
    , offset( 0.0f )
    , curve( MATH::EASING_LINEAR )
    , interruption( ANIMATIONTRANSITIONINTERRUPTION_NONE )
    , priority( 0 )
    , canTransitionToSelf( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CAnimationStateMachineDefinition::CAnimationStateMachineDefinition( void )
    : m_states()
    , m_transitions()
    , m_candidates()
    , m_candidateStarts()
    , m_reachable()
    , m_entry( 0 )
    , m_stackCapacity( DefaultStackCapacity )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CAnimationStateMachineDefinition::Clear( void )
{GUCEF_TRACE;

    m_states.clear();
    m_transitions.clear();
    m_candidates.clear();
    m_candidateStarts.clear();
    m_reachable.clear();
    m_entry = 0;
    m_stackCapacity = DefaultStackCapacity;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationStateMachineDefinition::Read( const CAnimationGraphNodeDefinition& node, const CAnimationParameterBlock& parameters, CORE::CString& problem )
{GUCEF_TRACE;

    Clear();
    CAnimationStateMachineDefinition parsed;

    // states
    const CORE::CDataNode* states = node.GetChild( "states" );
    if ( GUCEF_NULL != states )
    {
        UInt32 index = 0;
        CORE::CDataNode::const_iterator i = states->ConstBegin();
        while ( i != states->ConstEnd() )
        {
            const CORE::CString where = "states[" + CORE::ToString( index ) + "]: ";
            SState state;
            state.id = ReadStringMember( *(*i), "id" );
            state.node = ReadStringMember( *(*i), "node" );
            if ( state.id.IsNULLOrEmpty() || state.id.Equals( "any", false ) )
            {
                problem = where + "id: a state id other than \"any\" is required";
                return false;
            }
            if ( parsed.FindState( state.id ) >= 0 )
            {
                problem = where + "id: the state \"" + state.id + "\" is defined already";
                return false;
            }
            if ( state.node.IsNULLOrEmpty() )
            {
                problem = where + "node: the node of the state is required";
                return false;
            }
            parsed.m_states.push_back( state );
            ++index;
            ++i;
        }
    }
    if ( parsed.m_states.empty() )
    {
        problem = "states: at least one state is required";
        return false;
    }
    const CORE::CString entry = node.GetString( "entry" );
    if ( !entry.IsNULLOrEmpty() )
    {
        const Int32 found = parsed.FindState( entry );
        if ( found < 0 )
        {
            problem = "entry: \"" + entry + "\" is not a state";
            return false;
        }
        parsed.m_entry = static_cast< UInt32 >( found );
    }
    Float32 capacity = static_cast< Float32 >( DefaultStackCapacity );
    if ( !node.GetFloat( "stackCapacity", capacity, capacity ) || capacity < 1.0f || capacity > 64.0f || floorf( capacity ) != capacity )
    {
        problem = "stackCapacity: not a whole number from 1 to 64";
        return false;
    }
    parsed.m_stackCapacity = static_cast< UInt32 >( capacity );

    // transitions
    const CORE::CDataNode* transitions = node.GetChild( "transitions" );
    if ( GUCEF_NULL != transitions )
    {
        UInt32 index = 0;
        CORE::CDataNode::const_iterator i = transitions->ConstBegin();
        while ( i != transitions->ConstEnd() )
        {
            const CORE::CDataNode& entryNode = *(*i);
            const CORE::CString where = "transitions[" + CORE::ToString( index ) + "]: ";
            STransition transition;
            const CORE::CString from = ReadStringMember( entryNode, "from" );
            if ( from.Equals( "any", false ) )
                transition.from = AnyState;
            else
            {
                transition.from = parsed.FindState( from );
                if ( transition.from < 0 )
                {
                    problem = where + "from: \"" + from + "\" is not a state or \"any\"";
                    return false;
                }
            }
            const CORE::CString to = ReadStringMember( entryNode, "to" );
            const Int32 toIndex = parsed.FindState( to );
            if ( toIndex < 0 )
            {
                problem = where + "to: \"" + to + "\" is not a state";
                return false;
            }
            transition.to = static_cast< UInt32 >( toIndex );
            const CORE::CDataNode* when = entryNode.FindChild( "when" );
            if ( GUCEF_NULL != when )
            {
                CORE::CString whenProblem;
                if ( !transition.conditions.Deserialize( *when, parameters, whenProblem ) )
                {
                    problem = where + whenProblem;
                    return false;
                }
            }
            Float64 number = 0.0;
            if ( ReadNumber( entryNode, "exitTime", number ) )
            {
                if ( !( number >= 0.0 && number <= 1.0e6 ) )
                {
                    problem = where + "exitTime: not a normalised time of 0 or more";
                    return false;
                }
                transition.hasExitTime = true;
                transition.exitTime = static_cast< Float32 >( number );
            }
            if ( ReadNumber( entryNode, "exitRemaining", number ) )
            {
                if ( !( number >= 0.0 && number <= 1.0e6 ) )
                {
                    problem = where + "exitRemaining: not a number of seconds";
                    return false;
                }
                transition.hasExitRemaining = true;
                transition.exitRemaining = static_cast< Float32 >( number );
            }
            if ( !transition.hasExitTime && !transition.hasExitRemaining && transition.conditions.IsEmpty() )
            {
                problem = where + "a transition needs \"when\", \"exitTime\" or both (\"exitRemaining\" counts as an exit time)";
                return false;
            }
            if ( ReadNumber( entryNode, "durationFraction", number ) )
            {
                if ( !( number >= 0.0 && number <= 1.0e6 ) )
                {
                    problem = where + "durationFraction: not a share of the length of the source";
                    return false;
                }
                transition.hasDurationFraction = true;
                transition.durationFraction = static_cast< Float32 >( number );
            }
            if ( ReadNumber( entryNode, "offset", number ) )
            {
                if ( !( number >= 0.0 && number <= 1.0 ) )
                {
                    problem = where + "offset: not a normalised time from 0 to 1";
                    return false;
                }
                transition.offset = static_cast< Float32 >( number );
            }
            if ( ReadNumber( entryNode, "duration", number ) )
            {
                if ( !( number >= 0.0 && number <= 1.0e6 ) )
                {
                    problem = where + "duration: not a number of seconds";
                    return false;
                }
                transition.duration = static_cast< Float32 >( number );
            }
            const CORE::CString curve = ReadStringMember( entryNode, "curve" );
            if ( !curve.IsNULLOrEmpty() && !EasingFromString( curve, transition.curve ) )
            {
                problem = where + "curve: unknown easing \"" + curve + "\"";
                return false;
            }
            const CORE::CString interruption = ReadStringMember( entryNode, "interruption" );
            if ( !interruption.IsNULLOrEmpty() && !FromString( interruption, transition.interruption ) )
            {
                problem = where + "interruption: \"" + interruption + "\" is not none, source, destination or both";
                return false;
            }
            transition.priority = static_cast< Int32 >( index );
            if ( ReadNumber( entryNode, "priority", number ) )
            {
                if ( !( fabs( number ) <= 1.0e9 ) || floor( number ) != number )
                {
                    problem = where + "priority: not a whole number";
                    return false;
                }
                transition.priority = static_cast< Int32 >( number );
            }
            if ( HasMember( entryNode, "canTransitionToSelf" ) )
                transition.canTransitionToSelf = entryNode.GetAttributeValueOrChildValueByName( CORE::CString( "canTransitionToSelf" ) ).AsBool( false, true );
            parsed.m_transitions.push_back( transition );
            ++index;
            ++i;
        }
    }

    // the candidates of every state: its own and those from any, by priority, then by place (a stable insertion sort)
    const UInt32 stateCount = static_cast< UInt32 >( parsed.m_states.size() );
    const UInt32 transitionCount = static_cast< UInt32 >( parsed.m_transitions.size() );
    for ( UInt32 s=0; s<stateCount; ++s )
    {
        parsed.m_candidateStarts.push_back( static_cast< UInt32 >( parsed.m_candidates.size() ) );
        const size_t first = parsed.m_candidates.size();
        for ( UInt32 t=0; t<transitionCount; ++t )
        {
            const STransition& transition = parsed.m_transitions[ t ];
            if ( transition.from != AnyState && transition.from != static_cast< Int32 >( s ) )
                continue;
            size_t at = parsed.m_candidates.size();
            while ( at > first && parsed.m_transitions[ parsed.m_candidates[ at - 1 ] ].priority > transition.priority )
                --at;
            parsed.m_candidates.insert( parsed.m_candidates.begin() + at, t );
        }
    }
    parsed.m_candidateStarts.push_back( static_cast< UInt32 >( parsed.m_candidates.size() ) );

    // the states the entry state reaches
    parsed.m_reachable.assign( stateCount, 0 );
    TUInt32Vector open;
    open.push_back( parsed.m_entry );
    parsed.m_reachable[ parsed.m_entry ] = 1;
    while ( !open.empty() )
    {
        const UInt32 state = open.back();
        open.pop_back();
        for ( UInt32 c=parsed.m_candidateStarts[ state ]; c<parsed.m_candidateStarts[ state + 1 ]; ++c )
        {
            const UInt32 to = parsed.m_transitions[ parsed.m_candidates[ c ] ].to;
            if ( 0 == parsed.m_reachable[ to ] )
            {
                parsed.m_reachable[ to ] = 1;
                open.push_back( to );
            }
        }
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationStateMachineDefinition::GetStateCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_states.size() );
}

/*-------------------------------------------------------------------------*/

const CAnimationStateMachineDefinition::SState&
CAnimationStateMachineDefinition::GetState( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( index < m_states.size() );
    return m_states[ index ];
}

/*-------------------------------------------------------------------------*/

Int32
CAnimationStateMachineDefinition::FindState( const CORE::CString& id ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<m_states.size(); ++s )
    {
        if ( m_states[ s ].id == id )
            return static_cast< Int32 >( s );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationStateMachineDefinition::GetEntryState( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_entry;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationStateMachineDefinition::GetTransitionCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_transitions.size() );
}

/*-------------------------------------------------------------------------*/

const CAnimationStateMachineDefinition::STransition&
CAnimationStateMachineDefinition::GetTransition( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( index < m_transitions.size() );
    return m_transitions[ index ];
}

/*-------------------------------------------------------------------------*/

void
CAnimationStateMachineDefinition::GetCandidates( UInt32 state, const UInt32*& first, UInt32& count ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    first = GUCEF_NULL;
    count = 0;
    if ( state + 1 >= m_candidateStarts.size() )
        return;
    count = m_candidateStarts[ state + 1 ] - m_candidateStarts[ state ];
    if ( count > 0 )
        first = &m_candidates[ m_candidateStarts[ state ] ];
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationStateMachineDefinition::GetStackCapacity( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_stackCapacity;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationStateMachineDefinition::IsReachable( UInt32 state ) const
{GUCEF_TRACE;

    return state < m_reachable.size() && 0 != m_reachable[ state ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
