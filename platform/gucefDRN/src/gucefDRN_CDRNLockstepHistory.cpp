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

#ifndef GUCEF_DRN_CDRNLOCKSTEPROSTERCHANGE_H
#include "gucefDRN_CDRNLockstepRosterChange.h"
#define GUCEF_DRN_CDRNLOCKSTEPROSTERCHANGE_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPROSTERCHANGE_H ? */

#include "gucefDRN_CDRNLockstepHistory.h"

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

CDRNLockstepHistory::CDRNLockstepHistory( void )
    : m_inRun( false )
    , m_diverged( false )
    , m_ownMemberId( 0 )
    , m_hostMemberId( 0 )
    , m_term( 0 )
    , m_firstTurn( 0 )
    , m_nextTurn( 0 )
    , m_inputDelay( 1 )
    , m_maxMembers( 0 )
    , m_members()
    , m_turns()
    , m_digestCount( 1 )
    , m_digests( CORE::CSha256::DigestSize, 0 )
    , m_follows( false )
    , m_followedTerm( 0 )
    , m_followedTurn( 0 )
{GUCEF_TRACE;

    memset( m_followedDigest, 0, sizeof( m_followedDigest ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepHistory::Clear( void )
{GUCEF_TRACE;

    *this = CDRNLockstepHistory();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepHistory::Begin( const CDRNLockstepRunInfo& runInfo, UInt32 ownMemberId, UInt32 hostMemberId, UInt32 term, UInt32 nextTurn, const UInt8* digest, UInt32 inputDelay )
{GUCEF_TRACE;

    Clear();
    m_inRun = true;
    m_ownMemberId = ownMemberId;
    m_hostMemberId = hostMemberId;
    m_term = term;
    m_firstTurn = nextTurn;
    m_nextTurn = nextTurn;
    m_inputDelay = inputDelay;
    m_maxMembers = runInfo.GetSettings().GetMaxMembers();
    m_members = runInfo.GetMembers();
    // two members are at most the largest input delay apart, and one turn more is on its way
    m_turns.resize( runInfo.GetSettings().GetMaxInputDelayTurns() + 2 );
    m_digestCount = (UInt32) m_turns.size() + 1;
    m_digests.resize( (size_t) m_digestCount * CORE::CSha256::DigestSize, 0 );
    memcpy( &m_digests[ (size_t) ( nextTurn % m_digestCount ) * CORE::CSha256::DigestSize ], digest, CORE::CSha256::DigestSize );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepHistory::Add( const UInt8* turn, UInt32 size )
{GUCEF_TRACE;

    CDRNWireReader reader( turn, size );
    UInt32 number = 0;
    UInt32 newInputDelay = 0;
    UInt32 changeCount = 0;
    if ( !m_inRun || m_diverged || !reader.ReadVarUInt32( number ) || number != m_nextTurn || GUCEF_UINT32MAX == number ||
         !reader.ReadVarUInt32( newInputDelay ) || !reader.ReadVarUInt32( changeCount ) || changeCount > 4 * m_maxMembers )
        return false;
    TMemberInfoVector members;
    if ( changeCount > 0 )
        members = m_members;
    for ( UInt32 i=0; i<changeCount; ++i )
    {
        CDRNLockstepRosterChange change;
        if ( !change.Read( reader ) )
            return false;
        for ( size_t m=0; m<members.size(); ++m )
            if ( members[ m ].GetMemberId() == change.GetMemberId() )
                change.ApplyTo( members[ m ] );
    }
    if ( changeCount > 0 )
        m_members.swap( members );
    if ( 0 != newInputDelay )
        m_inputDelay = newInputDelay;

    CORE::CDynamicBuffer& slot = m_turns[ number % m_turns.size() ];
    slot.SetDataSize( 0 );
    if ( slot.CopyFrom( 0, size, turn ) != size )
    {
        m_diverged = true;
        return false;
    }
    CORE::CSha256 hash;
    hash.Update( GetDigest(), CORE::CSha256::DigestSize );
    hash.Update( turn, size );
    ++m_nextTurn;
    hash.Final( &m_digests[ (size_t) ( m_nextTurn % m_digestCount ) * CORE::CSha256::DigestSize ] );
    if ( m_nextTurn - m_firstTurn > m_turns.size() )
        ++m_firstTurn;
    CheckFollowed();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepHistory::Follow( UInt32 term, UInt32 hostMemberId, UInt32 nextTurn, const UInt8* digest )
{GUCEF_TRACE;

    if ( !m_inRun )
        return;
    m_hostMemberId = hostMemberId;
    m_follows = true;
    m_followedTerm = term;
    m_followedTurn = nextTurn;
    memcpy( m_followedDigest, digest, sizeof( m_followedDigest ) );
    if ( m_nextTurn > nextTurn )
        m_diverged = true;
    CheckFollowed();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepHistory::CheckFollowed( void )
{GUCEF_TRACE;

    if ( !m_follows || m_nextTurn != m_followedTurn )
        return;
    m_follows = false;
    if ( 0 == memcmp( GetDigest(), m_followedDigest, sizeof( m_followedDigest ) ) )
        m_term = m_followedTerm;
    else
        m_diverged = true;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CDRNLockstepHistory::GetDigestBefore( UInt32 turn ) const
{GUCEF_TRACE;

    if ( !m_inRun || turn < m_firstTurn || turn > m_nextTurn )
        return GUCEF_NULL;
    return &m_digests[ (size_t) ( turn % m_digestCount ) * CORE::CSha256::DigestSize ];
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer*
CDRNLockstepHistory::GetTurn( UInt32 turn ) const
{GUCEF_TRACE;

    return m_inRun && turn >= m_firstTurn && turn < m_nextTurn ? &m_turns[ turn % m_turns.size() ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
