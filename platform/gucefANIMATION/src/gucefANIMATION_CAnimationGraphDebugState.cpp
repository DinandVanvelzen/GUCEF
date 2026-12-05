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

#include "gucefANIMATION_CAnimationGraphDebugState.h"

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

CAnimationGraphDebugState::SNodeRecord::SNodeRecord( void )
    : node( 0 )
    , id( GUCEF_NULL )
    , weight( 0.0f )
    , normalizedTime( 0.0f )
{
}

/*-------------------------------------------------------------------------*/

CAnimationGraphDebugState::SStateRecord::SStateRecord( void )
    : stateMachineNode( 0 )
    , state( 0 )
    , stateId( GUCEF_NULL )
    , weight( 0.0f )
    , normalizedTime( 0.0f )
    , transitionFrom( -1 )
    , transitionProgress( 1.0f )
    , transitionElapsed( 0.0f )
    , transitionDuration( 0.0f )
    , interrupted( false )
{
}

/*-------------------------------------------------------------------------*/

CAnimationGraphDebugState::SStateMachineRecord::SStateMachineRecord( void )
    : node( 0 )
    , currentState( 0 )
    , currentStateId( GUCEF_NULL )
    , firstState( 0 )
    , stateCount( 0 )
    , runningTransitions( 0 )
    , frozenWeight( 0.0f )
{
}

/*-------------------------------------------------------------------------*/

CAnimationGraphDebugState::CAnimationGraphDebugState( void )
    : m_nodes()
    , m_stateMachines()
    , m_states()
    , m_updateSerial( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDebugState::Clear( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_nodes.clear();
    m_stateMachines.clear();
    m_states.clear();
    m_updateSerial = 0;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDebugState::Reserve( UInt32 nodes, UInt32 stateMachines, UInt32 states )
{GUCEF_TRACE;

    m_nodes.reserve( nodes );
    m_stateMachines.reserve( stateMachines );
    m_states.reserve( states );
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphDebugState::GetUpdateSerial( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_updateSerial;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphDebugState::GetNodeCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_nodes.size() );
}

/*-------------------------------------------------------------------------*/

const CAnimationGraphDebugState::SNodeRecord&
CAnimationGraphDebugState::GetNode( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( index < m_nodes.size() );
    return m_nodes[ index ];
}

/*-------------------------------------------------------------------------*/

const CAnimationGraphDebugState::SNodeRecord*
CAnimationGraphDebugState::FindNode( UInt32 node ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        if ( m_nodes[ n ].node == node )
            return &m_nodes[ n ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphDebugState::GetStateMachineCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_stateMachines.size() );
}

/*-------------------------------------------------------------------------*/

const CAnimationGraphDebugState::SStateMachineRecord&
CAnimationGraphDebugState::GetStateMachine( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( index < m_stateMachines.size() );
    return m_stateMachines[ index ];
}

/*-------------------------------------------------------------------------*/

const CAnimationGraphDebugState::SStateMachineRecord*
CAnimationGraphDebugState::FindStateMachine( UInt32 node ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t s=0; s<m_stateMachines.size(); ++s )
    {
        if ( m_stateMachines[ s ].node == node )
            return &m_stateMachines[ s ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphDebugState::GetStateCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_states.size() );
}

/*-------------------------------------------------------------------------*/

const CAnimationGraphDebugState::SStateRecord&
CAnimationGraphDebugState::GetState( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( index < m_states.size() );
    return m_states[ index ];
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDebugState::SetUpdateSerial( UInt32 updateSerial ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_updateSerial = updateSerial;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDebugState::AddNode( const SNodeRecord& record ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_nodes.push_back( record );
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDebugState::AddStateMachine( const SStateMachineRecord& record ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_stateMachines.push_back( record );
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphDebugState::AddState( const SStateRecord& record ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_states.push_back( record );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
