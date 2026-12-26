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

#include "gucefDRN_CDRNLockstepPosition.h"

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

CDRNLockstepPosition::CDRNLockstepPosition( void )
    : m_peerId( 0 )
    , m_inRun( false )
    , m_term( 0 )
    , m_nextTurn( 0 )
    , m_turns()
{GUCEF_TRACE;

    memset( m_digest, 0, sizeof( m_digest ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepPosition::Set( const CDRNLockstepHistory& history, UInt32 maxTurnBytes )
{GUCEF_TRACE;

    m_turns.clear();
    m_inRun = history.IsInRun();
    if ( !m_inRun )
        return;
    m_term = history.GetTerm();
    m_nextTurn = history.GetNextTurn();
    memcpy( m_digest, history.GetDigest(), sizeof( m_digest ) );
    UInt32 first = m_nextTurn;
    UInt32 bytes = 0;
    while ( first > history.GetFirstTurn() )
    {
        UInt32 size = history.GetTurn( first-1 )->GetDataSize() + 5;
        if ( size > maxTurnBytes || bytes > maxTurnBytes - size )
            break;
        bytes += size;
        --first;
    }
    for ( UInt32 turn=first; turn<m_nextTurn; ++turn )
        m_turns.push_back( *history.GetTurn( turn ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepPosition::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteUInt8( PositionVersion );
    writer.WriteBool( m_inRun );
    if ( !m_inRun )
        return;
    writer.WriteVarUInt32( m_term );
    writer.WriteVarUInt32( m_nextTurn );
    writer.WriteBytes( m_digest, sizeof( m_digest ) );
    writer.WriteVarUInt32( GetTurnCount() );
    for ( size_t i=0; i<m_turns.size(); ++i )
        writer.WriteSizedBytes( m_turns[ i ].GetConstBufferPtr(), m_turns[ i ].GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepPosition::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt8 version = 0;
    m_turns.clear();
    if ( !reader.ReadUInt8( version ) || PositionVersion != version || !reader.ReadBool( m_inRun ) )
        return false;
    if ( !m_inRun )
        return 0 == reader.GetRemaining();
    UInt32 count = 0;
    if ( !reader.ReadVarUInt32( m_term ) || !reader.ReadVarUInt32( m_nextTurn ) || !reader.ReadBytes( m_digest, sizeof( m_digest ) ) ||
         !reader.ReadVarUInt32( count ) || count > m_nextTurn || count > CDRNLockstepProtocol::MaxInputDelayTurns + 2 || count > reader.GetRemaining() )
        return false;
    m_turns.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        if ( !reader.ReadSizedBytes( m_turns[ i ] ) )
            return false;
    return 0 == reader.GetRemaining();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepPosition::IsBeyond( UInt32 term, UInt32 nextTurn ) const
{GUCEF_TRACE;

    return m_term > term || ( m_term == term && m_nextTurn > nextTurn );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
