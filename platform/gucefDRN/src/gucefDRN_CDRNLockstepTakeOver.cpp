/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#include "gucefDRN_CDRNLockstepTakeOver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNLockstepTakeOver::CDRNLockstepTakeOver( void )
    : m_own()
    , m_history()
    , m_positions()
    , m_holder( NoHolder )
    , m_added()
    , m_ready( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTakeOver::Clear( void )
{GUCEF_TRACE;

    m_own.Clear();
    m_history.Clear();
    m_positions.clear();
    m_holder = NoHolder;
    m_added.clear();
    m_ready = false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepTakeOver::IsPlaced( void ) const
{GUCEF_TRACE;

    // the host has to take part in the turns
    for ( size_t i=0; i<m_history.GetMembers().size(); ++i )
        if ( m_history.GetMembers()[ i ].GetMemberId() == m_history.GetOwnMemberId() )
            return m_history.GetMembers()[ i ].IsActive();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepTakeOver::Begin( const CDRNLockstepHistory& own, const TPositionVector& positions, UInt32 sessionTerm )
{GUCEF_TRACE;

    Clear();
    m_own = own;
    m_history = own;
    bool othersRun = false;
    for ( size_t i=0; i<positions.size(); ++i )
    {
        const CDRNLockstepPosition& position = positions[ i ];
        if ( !position.IsInRun() )
            continue;
        othersRun = true;
        if ( !own.IsInRun() || ( position.GetTerm() > sessionTerm && position.GetTerm() > own.GetTerm() ) )
            continue;
        if ( position.IsBeyond( own.GetTerm(), own.GetNextTurn() ) )
            m_positions.push_back( position );
    }
    if ( !own.IsInRun() )
    {
        m_ready = !othersRun;
        return m_ready;
    }
    if ( !IsPlaced() )
        return false;
    for ( size_t i=0; i<m_positions.size(); )
    {
        // members of a run are never further apart: within a term the other one is wrong, else this one was away too long
        if ( m_positions[ i ].GetNextTurn() <= own.GetNextTurn() || m_positions[ i ].GetNextTurn() - own.GetNextTurn() <= own.GetMaxInputDelay() )
        {
            ++i;
            continue;
        }
        if ( m_positions[ i ].GetTerm() > own.GetTerm() )
            return false;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Peer " << m_positions[ i ].GetPeerId() << " says it has turns up to " << m_positions[ i ].GetNextTurn() << ", which cannot be" );
        m_positions.erase( m_positions.begin() + i );
    }
    Choose();
    return m_ready || NoHolder != m_holder;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTakeOver::Choose( void )
{GUCEF_TRACE;

    m_history = m_own;
    m_added.clear();
    m_holder = NoHolder;
    m_ready = false;
    for ( size_t i=0; i<m_positions.size(); ++i )
        if ( NoHolder == m_holder || m_positions[ i ].IsBeyond( m_positions[ m_holder ].GetTerm(), m_positions[ m_holder ].GetNextTurn() ) )
            m_holder = (UInt32) i;
    if ( NoHolder == m_holder )
        m_ready = true;
    else
        Extend();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepTakeOver::Add( const CORE::CDynamicBuffer& turn )
{GUCEF_TRACE;

    if ( !m_history.Add( static_cast< const UInt8* >( turn.GetConstBufferPtr() ), turn.GetDataSize() ) )
        return false;
    m_added.push_back( turn );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTakeOver::Extend( void )
{GUCEF_TRACE;

    const CDRNLockstepPosition holder( m_positions[ m_holder ] );
    const UInt32 firstThere = holder.GetNextTurn() - holder.GetTurnCount();
    while ( m_history.GetNextTurn() < holder.GetNextTurn() )
    {
        if ( m_history.GetNextTurn() < firstThere )
            return;     // has to be asked for
        if ( !Add( holder.GetTurn( m_history.GetNextTurn() - firstThere ) ) )
        {
            SkipHolder();
            return;
        }
    }
    if ( m_history.GetNextTurn() == holder.GetNextTurn() && 0 == memcmp( m_history.GetDigest(), holder.GetDigest(), CORE::CSha256::DigestSize ) )
    {
        m_history.Follow( holder.GetTerm(), m_history.GetHostMemberId(), holder.GetNextTurn(), holder.GetDigest() );
        m_holder = NoHolder;
        m_ready = IsPlaced();
        return;
    }
    if ( holder.GetTerm() > m_own.GetTerm() )
    {
        // this member has turns that a later host did not have
        m_holder = NoHolder;
        return;
    }
    SkipHolder();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTakeOver::SkipHolder( void )
{GUCEF_TRACE;

    if ( NoHolder == m_holder )
        return;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Going on without the turns peer " << m_positions[ m_holder ].GetPeerId() << " says it has" );
    m_positions.erase( m_positions.begin() + m_holder );
    Choose();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepTakeOver::GetHolder( void ) const
{GUCEF_TRACE;

    return NoHolder == m_holder ? 0 : m_positions[ m_holder ].GetPeerId();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTakeOver::OnTurns( UInt32 peerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( 0 == peerId || GetHolder() != peerId )
        return;
    UInt32 count = 0;
    bool ok = reader.ReadVarUInt32( count ) && count >= 1 && count <= m_own.GetMaxInputDelay() + 2;
    for ( UInt32 i=0; ok && i<count; ++i )
    {
        CORE::CDynamicBuffer turn;
        ok = reader.ReadSizedBytes( turn );
        if ( ok && m_history.GetNextTurn() < m_positions[ m_holder ].GetNextTurn() )
            ok = Add( turn );
    }
    if ( ok && 0 == reader.GetRemaining() )
        Extend();
    else
        SkipHolder();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
