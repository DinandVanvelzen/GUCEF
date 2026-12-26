/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#include <string.h>

#ifndef GUCEF_DRN_CDRNWIREREADER_H
#include "gucefDRN_CDRNWireReader.h"
#define GUCEF_DRN_CDRNWIREREADER_H
#endif /* GUCEF_DRN_CDRNWIREREADER_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#include "TestDRNLockstepModel.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestDRNLockstepModel::CTestDRNLockstepModel( void )
    : DRN::CIDRNLockstepClient()
    , captureAtTurn( GUCEF_UINT32MAX )
    , corruptAtTurn( GUCEF_UINT32MAX )
    , refuseBegin( false )
    , refuseSave( false )
    , refuseLoad( false )
    , paddingBytes( 0 )
    , teams( 0 )
    , captured( false )
    , capturedHash( 0 )
    , beginCount( 0 )
    , loadCount( 0 )
    , tickCount( 0 )
    , turnErrors( 0 )
    , orderErrors( 0 )
    , rosterChanges( 0 )
    , runData()
    , m_nextTurn( 0 )
    , m_nextTick( 0 )
    , m_ticksPerTurn( 1 )
    , m_generator( 1 )
{GUCEF_TRACE;

    memset( m_cells, 0, sizeof( m_cells ) );
    memset( m_active, 0, sizeof( m_active ) );
    memset( m_custodians, 0, sizeof( m_custodians ) );
    memset( m_orders, 0, sizeof( m_orders ) );
    memset( m_commandCounts, 0, sizeof( m_commandCounts ) );
    memset( m_lastNumbers, 0, sizeof( m_lastNumbers ) );
}

/*-------------------------------------------------------------------------*/

CTestDRNLockstepModel::~CTestDRNLockstepModel()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CTestDRNLockstepModel::Next( void )
{
    m_generator = m_generator * 1664525u + 1013904223u;
    return m_generator >> 8;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepModel::BeginLockstepRun( const DRN::CDRNLockstepRunInfo& runInfo )
{GUCEF_TRACE;

    ++beginCount;
    if ( refuseBegin )
        return false;
    runData = runInfo.GetRunData();
    m_nextTurn = 0;
    m_nextTick = 0;
    m_ticksPerTurn = runInfo.GetSettings().GetTicksPerTurn();
    m_generator = 77;
    for ( UInt32 i=0; i<runData.GetDataSize(); ++i )
        m_generator = m_generator * 31 + runData.AsConstType< UInt8 >( i );
    for ( UInt32 i=0; i<CellCount; ++i )
        m_cells[ i ] = Next();
    memset( m_active, 0, sizeof( m_active ) );
    memset( m_custodians, 0, sizeof( m_custodians ) );
    memset( m_orders, 0, sizeof( m_orders ) );
    for ( size_t i=0; i<runInfo.GetMembers().size(); ++i )
        if ( runInfo.GetMembers()[ i ].GetMemberId() <= MaxMembers )
            m_active[ runInfo.GetMembers()[ i ].GetMemberId() ] = runInfo.GetMembers()[ i ].IsActive();
    memset( m_commandCounts, 0, sizeof( m_commandCounts ) );
    memset( m_lastNumbers, 0, sizeof( m_lastNumbers ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepModel::SimulateLockstepTick( const DRN::CDRNLockstepTurn& turn, UInt32 tickInTurn )
{GUCEF_TRACE;

    if ( turn.GetTurn() != m_nextTurn || tickInTurn != m_nextTick )
        ++turnErrors;
    ++tickCount;
    if ( 0 == tickInTurn )
    {
        rosterChanges += turn.GetRosterChangeCount();
        for ( UInt32 i=0; i<turn.GetRosterChangeCount(); ++i )
            m_cells[ turn.GetRosterChange( i ).GetMemberId() % CellCount ] += Next() ^ (UInt32) turn.GetRosterChange( i ).GetKind();
        if ( teams > 0 )
            ChangeCustody( turn );
        for ( UInt32 i=0; i<turn.GetCommandCount(); ++i )
        {
            UInt32 memberId = turn.GetCommandMember( i );
            const UInt8* data = turn.GetCommandData( i );
            UInt32 size = turn.GetCommandSize( i );
            UInt32 mix = Next() + memberId;
            for ( UInt32 n=0; n<size; ++n )
                mix = ( mix ^ data[ n ] ) * 16777619u;
            m_cells[ mix % CellCount ] ^= mix;
            if ( memberId <= MaxMembers )
            {
                ++m_commandCounts[ memberId ];
                UInt32 number = 0;
                DRN::CDRNWireReader reader( data, size );
                if ( !reader.ReadUInt32( number ) || number != m_lastNumbers[ memberId ] + 1 )
                    ++orderErrors;
                m_lastNumbers[ memberId ] = number;
                if ( teams > 0 )
                    GiveOrder( memberId, data, size );
            }
        }
        if ( corruptAtTurn == m_nextTurn )
            m_cells[ 3 ] ^= 1;
    }
    for ( UInt32 i=0; i<16; ++i )
    {
        UInt32 a = Next() % CellCount;
        UInt32 b = Next() % CellCount;
        m_cells[ a ] = m_cells[ a ] * 5 + ( m_cells[ b ] ^ ( m_cells[ b ] >> 7 ) ) + 1;
    }
    m_generator ^= m_cells[ m_generator % CellCount ];

    ++m_nextTick;
    if ( m_nextTick < m_ticksPerTurn )
        return;
    m_nextTick = 0;
    ++m_nextTurn;
    if ( captureAtTurn == m_nextTurn )
    {
        captured = true;
        capturedHash = GetLockstepStateHash();
    }
}

/*-------------------------------------------------------------------------*/

UInt64
CTestDRNLockstepModel::GetLockstepStateHash( void )
{GUCEF_TRACE;

    const UInt64 prime = ( (UInt64) 0x100 << 32 ) | 0x1B3;
    UInt64 hash = ( (UInt64) 0xCBF29CE4u << 32 ) | 0x84222325u;
    hash = ( hash ^ m_nextTurn ) * prime;
    hash = ( hash ^ m_generator ) * prime;
    for ( UInt32 i=0; i<CellCount; ++i )
        hash = ( hash ^ m_cells[ i ] ) * prime;
    for ( UInt32 i=0; i<=MaxMembers; ++i )
        hash = ( hash ^ m_commandCounts[ i ] ) * prime;
    if ( teams > 0 )
    {
        for ( UInt32 i=0; i<=MaxMembers; ++i )
            hash = ( hash ^ ( m_active[ i ] ? 1 : 0 ) ) * prime;
        for ( UInt32 i=0; i<MaxMembers * ThingsPerMember; ++i )
            hash = ( ( ( hash ^ m_custodians[ i ] ) * prime ) ^ m_orders[ i ] ) * prime;
    }
    return hash;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepModel::SaveLockstepState( CORE::CDynamicBuffer& state )
{GUCEF_TRACE;

    if ( refuseSave )
        return false;
    DRN::CDRNWireWriter writer( state );
    writer.WriteUInt32( m_nextTurn );
    writer.WriteUInt32( m_generator );
    for ( UInt32 i=0; i<CellCount; ++i )
        writer.WriteUInt32( m_cells[ i ] );
    for ( UInt32 i=0; i<=MaxMembers; ++i )
    {
        writer.WriteUInt32( m_commandCounts[ i ] );
        writer.WriteUInt32( m_lastNumbers[ i ] );
    }
    for ( UInt32 i=0; teams>0 && i<=MaxMembers; ++i )
        writer.WriteBool( m_active[ i ] );
    for ( UInt32 i=0; teams>0 && i<MaxMembers * ThingsPerMember; ++i )
    {
        writer.WriteUInt32( m_custodians[ i ] );
        writer.WriteUInt32( m_orders[ i ] );
    }
    for ( UInt32 i=0; i<paddingBytes; ++i )
        writer.WriteUInt8( (UInt8) ( i * 7 ) );
    state.SetDataSize( writer.GetOffset() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepModel::LoadLockstepState( const CORE::CDynamicBuffer& state )
{GUCEF_TRACE;

    ++loadCount;
    if ( refuseLoad )
        return false;
    DRN::CDRNWireReader reader( state );
    bool ok = reader.ReadUInt32( m_nextTurn ) && reader.ReadUInt32( m_generator );
    for ( UInt32 i=0; ok && i<CellCount; ++i )
        ok = reader.ReadUInt32( m_cells[ i ] );
    for ( UInt32 i=0; ok && i<=MaxMembers; ++i )
        ok = reader.ReadUInt32( m_commandCounts[ i ] ) && reader.ReadUInt32( m_lastNumbers[ i ] );
    for ( UInt32 i=0; ok && teams>0 && i<=MaxMembers; ++i )
        ok = reader.ReadBool( m_active[ i ] );
    for ( UInt32 i=0; ok && teams>0 && i<MaxMembers * ThingsPerMember; ++i )
        ok = reader.ReadUInt32( m_custodians[ i ] ) && reader.ReadUInt32( m_orders[ i ] );
    m_nextTick = 0;
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepModel::WriteLockstepDiagnostics( CORE::CDynamicBuffer& diagnostics )
{GUCEF_TRACE;

    SaveLockstepState( diagnostics );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepModel::MakeCommand( UInt32 number, UInt32 noiseSize, UInt32& noise, CORE::CDynamicBuffer& command )
{GUCEF_TRACE;

    DRN::CDRNWireWriter writer( command );
    writer.WriteUInt32( number );
    for ( UInt32 i=0; i<noiseSize; ++i )
    {
        noise = noise * 1103515245u + 12345u;
        writer.WriteUInt8( (UInt8) ( noise >> 16 ) );
    }
    command.SetDataSize( writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

UInt32
CTestDRNLockstepModel::GetCommandCount( UInt32 memberId ) const
{GUCEF_TRACE;

    return memberId <= MaxMembers ? m_commandCounts[ memberId ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestDRNLockstepModel::GetCustodian( UInt32 thing ) const
{GUCEF_TRACE;

    return thing < MaxMembers * ThingsPerMember ? m_custodians[ thing ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestDRNLockstepModel::GetOrderCount( UInt32 thing ) const
{GUCEF_TRACE;

    return thing < MaxMembers * ThingsPerMember ? m_orders[ thing ] : 0;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepModel::ChangeCustody( const DRN::CDRNLockstepTurn& turn )
{GUCEF_TRACE;

    typedef DRN::CDRNLockstepRosterChange TChange;

    // the changes in the order of the turn; all who go are off before anything is shared out
    bool isGone[ MaxMembers + 1 ];
    memset( isGone, 0, sizeof( isGone ) );
    for ( UInt32 i=0; i<turn.GetRosterChangeCount(); ++i )
    {
        const TChange& change = turn.GetRosterChange( i );
        const UInt32 memberId = change.GetMemberId();
        if ( memberId < 1 || memberId > MaxMembers )
            continue;
        if ( TChange::KIND_ADDED == change.GetKind() )
        {
            m_active[ memberId ] = true;
            for ( UInt32 n=0; n<ThingsPerMember; ++n )
                m_custodians[ ( memberId - 1 ) * ThingsPerMember + n ] = 0;
        }
        else if ( TChange::KIND_DROPPED == change.GetKind() )
        {
            m_active[ memberId ] = false;
            isGone[ memberId ] = true;
        }
    }
    for ( UInt32 thing=0; thing<MaxMembers * ThingsPerMember; ++thing )
        if ( isGone[ 1 + thing / ThingsPerMember ] || isGone[ m_custodians[ thing ] ] )
            ShareOut( thing );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepModel::ShareOut( UInt32 thing )
{GUCEF_TRACE;

    const UInt32 owner = 1 + thing / ThingsPerMember;
    UInt32 teammates[ MaxMembers ];
    UInt32 count = 0;
    for ( UInt32 i=1; i<=MaxMembers; ++i )
        if ( m_active[ i ] && i != owner && ( i - 1 ) % teams == ( owner - 1 ) % teams )
            teammates[ count++ ] = i;
    m_custodians[ thing ] = count > 0 ? teammates[ thing % count ] : 0;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepModel::GiveOrder( UInt32 memberId, const UInt8* command, UInt32 size )
{GUCEF_TRACE;

    // to everything the member may give one, its own things and those it looks after
    UInt32 mix = 0;
    for ( UInt32 i=0; i<size; ++i )
        mix = mix * 31 + command[ i ];
    for ( UInt32 thing=0; thing<MaxMembers * ThingsPerMember; ++thing )
    {
        const UInt32 owner = 1 + thing / ThingsPerMember;
        if ( memberId == ( m_active[ owner ] ? owner : m_custodians[ thing ] ) )
        {
            ++m_orders[ thing ];
            m_cells[ ( mix + thing ) % CellCount ] += mix ^ thing;
        }
    }
}

/*-------------------------------------------------------------------------*/
