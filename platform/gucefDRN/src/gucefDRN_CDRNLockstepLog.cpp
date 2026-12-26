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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNLockstepLog.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char LogMagic[ 9 ] = "GLSLOG01";
static const UInt32 LogMagicSize = 8;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNLockstepLog::CDRNLockstepLog( void )
    : m_runInfo()
    , m_hasStartState( false )
    , m_firstTurn( 0 )
    , m_startState()
    , m_records()
    , m_marks()
    , m_diagnostics()
    , m_scratch()
    , m_maxBytes( GUCEF_UINT32MAX )
    , m_turnCount( 0 )
    , m_hashCount( 0 )
    , m_complete( true )
{GUCEF_TRACE;

    m_records.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
    m_scratch.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
}

/*-------------------------------------------------------------------------*/

CDRNLockstepLog::CDRNLockstepLog( const CDRNLockstepLog& src )
    : m_runInfo( src.m_runInfo )
    , m_hasStartState( src.m_hasStartState )
    , m_firstTurn( src.m_firstTurn )
    , m_startState( src.m_startState )
    , m_records( src.m_records )
    , m_marks( src.m_marks )
    , m_diagnostics( src.m_diagnostics )
    , m_scratch()
    , m_maxBytes( src.m_maxBytes )
    , m_turnCount( src.m_turnCount )
    , m_hashCount( src.m_hashCount )
    , m_complete( src.m_complete )
{GUCEF_TRACE;

    m_records.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
    m_scratch.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
}

/*-------------------------------------------------------------------------*/

CDRNLockstepLog::~CDRNLockstepLog()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLockstepLog&
CDRNLockstepLog::operator=( const CDRNLockstepLog& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_runInfo = src.m_runInfo;
        m_hasStartState = src.m_hasStartState;
        m_firstTurn = src.m_firstTurn;
        m_startState = src.m_startState;
        m_records = src.m_records;
        m_marks = src.m_marks;
        m_records.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
        m_diagnostics = src.m_diagnostics;
        m_maxBytes = src.m_maxBytes;
        m_turnCount = src.m_turnCount;
        m_hashCount = src.m_hashCount;
        m_complete = src.m_complete;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepLog::Clear( void )
{GUCEF_TRACE;

    Begin( CDRNLockstepRunInfo(), 0 );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepLog::Begin( const CDRNLockstepRunInfo& runInfo, UInt32 maxBytes )
{GUCEF_TRACE;

    m_runInfo = runInfo;
    m_hasStartState = false;
    m_firstTurn = 0;
    m_startState.Clear();
    m_records.SetDataSize( 0 );
    m_marks.clear();
    m_diagnostics.Clear();
    m_maxBytes = 0 == maxBytes ? GUCEF_UINT32MAX : maxBytes;
    m_turnCount = 0;
    m_hashCount = 0;
    m_complete = true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepLog::SetStartState( UInt32 turn, const CORE::CDynamicBuffer& state )
{GUCEF_TRACE;

    m_hasStartState = true;
    m_firstTurn = turn;
    m_records.SetDataSize( 0 );
    m_marks.clear();
    m_turnCount = 0;
    m_hashCount = 0;
    m_complete = true;
    m_startState = state;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepLog::AddRecord( UInt8 record, const CORE::CDynamicBuffer& body, UInt32 size )
{GUCEF_TRACE;

    if ( !m_complete )
        return false;
    UInt32 offset = m_records.GetDataSize();
    if ( (UInt64) offset + size + 6 > m_maxBytes )
    {
        m_complete = false;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "LockstepLog: The log is full after " << m_turnCount << " turns, the rest of the run is not in it" );
        return false;
    }
    CDRNWireWriter writer( m_records, offset );
    writer.WriteUInt8( record );
    writer.WriteSizedBytes( body.GetConstBufferPtr(), size );
    m_records.SetDataSize( writer.GetOffset() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepLog::AddTurn( const CDRNLockstepTurn& turn )
{GUCEF_TRACE;

    if ( turn.GetTurn() != m_firstTurn + m_turnCount )
        return false;
    CDRNWireWriter writer( m_scratch );
    turn.Write( writer );
    UInt32 offset = m_records.GetDataSize();
    if ( !AddRecord( RECORD_TURN, m_scratch, writer.GetOffset() ) )
        return false;
    if ( 0 == m_turnCount % MarkInterval )
        m_marks.push_back( offset );
    ++m_turnCount;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepLog::AddHash( UInt64 hash )
{GUCEF_TRACE;

    if ( 0 == m_turnCount )
        return false;
    CDRNWireWriter writer( m_scratch );
    writer.WriteUInt64( hash );
    if ( !AddRecord( RECORD_HASH, m_scratch, writer.GetOffset() ) )
        return false;
    ++m_hashCount;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepLog::SetDiagnostics( const CORE::CDynamicBuffer& diagnostics )
{GUCEF_TRACE;

    m_diagnostics.Clear();
    UInt32 size = diagnostics.GetDataSize();
    if ( size > CDRNLockstepProtocol::MaxDiagnosticsBytes )
        size = CDRNLockstepProtocol::MaxDiagnosticsBytes;
    if ( size > 0 )
        m_diagnostics.CopyFrom( 0, size, diagnostics.GetConstBufferPtr() );
}

/*-------------------------------------------------------------------------*/

const CDRNLockstepRunInfo&
CDRNLockstepLog::GetRunInfo( void ) const
{GUCEF_TRACE;

    return m_runInfo;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepLog::HasStartState( void ) const
{GUCEF_TRACE;

    return m_hasStartState;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepLog::GetFirstTurn( void ) const
{GUCEF_TRACE;

    return m_firstTurn;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepLog::GetTurnCount( void ) const
{GUCEF_TRACE;

    return m_turnCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepLog::GetHashCount( void ) const
{GUCEF_TRACE;

    return m_hashCount;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepLog::IsComplete( void ) const
{GUCEF_TRACE;

    return m_complete;
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CDRNLockstepLog::GetDiagnostics( void ) const
{GUCEF_TRACE;

    return m_diagnostics;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepLog::ReadRecord( CDRNWireReader& reader, CDRNLockstepTurn& turn, bool& hasHash, UInt64& hash ) const
{GUCEF_TRACE;

    UInt8 record = 0;
    const UInt8* body = GUCEF_NULL;
    UInt32 size = 0;
    hasHash = false;
    if ( !reader.ReadUInt8( record ) || RECORD_TURN != record || !reader.ReadSizedBytes( body, size ) )
        return false;
    CDRNWireReader turnReader( body, size );
    if ( !turn.Read( turnReader, m_runInfo.GetSettings() ) )
        return false;
    if ( reader.GetRemaining() > 0 && RECORD_HASH == *reader.GetCurrentPtr() )
    {
        if ( !reader.ReadUInt8( record ) || !reader.ReadSizedBytes( body, size ) || 8 != size )
            return false;
        CDRNWireReader hashReader( body, size );
        hasHash = hashReader.ReadUInt64( hash );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepLog::GetTurn( UInt32 index, CDRNLockstepTurn& turn, bool& hasHash, UInt64& hash ) const
{GUCEF_TRACE;

    if ( index >= m_turnCount )
        return false;
    UInt32 offset = m_marks[ index / MarkInterval ];
    CDRNWireReader reader( static_cast< const UInt8* >( m_records.GetConstBufferPtr() ) + offset, m_records.GetDataSize() - offset );
    for ( UInt32 i=index-index%MarkInterval; i<=index; ++i )
        if ( !ReadRecord( reader, turn, hasHash, hash ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepLog::SaveToBuffer( CORE::CDynamicBuffer& buffer ) const
{GUCEF_TRACE;

    buffer.SetDataSize( 0 );
    buffer.SetBufferSize( m_records.GetDataSize() + m_startState.GetDataSize() + m_diagnostics.GetDataSize() + m_runInfo.GetRunData().GetDataSize() + 4096, false, true );
    CDRNWireWriter writer( buffer );
    writer.WriteBytes( LogMagic, LogMagicSize );
    m_runInfo.Write( writer );
    writer.WriteUInt8( (UInt8) ( ( m_complete ? 1 : 0 ) | ( m_hasStartState ? 2 : 0 ) ) );
    writer.WriteVarUInt32( m_firstTurn );
    writer.WriteSizedBytes( m_startState.GetConstBufferPtr(), m_startState.GetDataSize() );
    writer.WriteSizedBytes( m_records.GetConstBufferPtr(), m_records.GetDataSize() );
    writer.WriteSizedBytes( m_diagnostics.GetConstBufferPtr(), m_diagnostics.GetDataSize() );

    UInt8 digest[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( buffer.GetConstBufferPtr(), writer.GetOffset(), digest );
    writer.WriteBytes( digest, sizeof( digest ) );
    buffer.SetDataSize( writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepLog::LoadFromBuffer( const void* data, UInt32 size )
{GUCEF_TRACE;

    Clear();
    if ( GUCEF_NULL == data || size < LogMagicSize + CORE::CSha256::DigestSize || 0 != memcmp( data, LogMagic, LogMagicSize ) )
        return false;
    UInt32 bodySize = size - CORE::CSha256::DigestSize;
    UInt8 digest[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( data, bodySize, digest );
    if ( 0 != memcmp( digest, static_cast< const UInt8* >( data ) + bodySize, sizeof( digest ) ) )
        return false;

    CDRNWireReader reader( data, bodySize );
    UInt8 flags = 0;
    bool ok = reader.SkipBytes( LogMagicSize ) && m_runInfo.Read( reader ) && reader.ReadUInt8( flags ) && reader.ReadVarUInt32( m_firstTurn ) &&
              reader.ReadSizedBytes( m_startState ) && reader.ReadSizedBytes( m_records ) && reader.ReadSizedBytes( m_diagnostics ) && 0 == reader.GetRemaining();
    m_complete = 0 != ( flags & 1 );
    m_hasStartState = 0 != ( flags & 2 );
    ok = ok && ( m_hasStartState || 0 == m_firstTurn );

    // every record is read once here, a replay meets nothing it cannot read
    CDRNLockstepTurn turn;
    CDRNWireReader records( m_records.GetConstBufferPtr(), m_records.GetDataSize() );
    while ( ok && records.GetRemaining() > 0 )
    {
        bool hasHash = false;
        UInt64 hash = 0;
        if ( 0 == m_turnCount % MarkInterval )
            m_marks.push_back( m_records.GetDataSize() - records.GetRemaining() );
        ok = ReadRecord( records, turn, hasHash, hash ) && turn.GetTurn() == m_firstTurn + m_turnCount;
        ++m_turnCount;
        if ( hasHash )
            ++m_hashCount;
    }
    if ( !ok )
        Clear();
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepLog::SaveToFile( const CORE::CString& filePath ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    SaveToBuffer( buffer );
    if ( buffer.WriteContentToFile( filePath, 0, true ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LockstepLog: Cannot write \"" << filePath << "\"" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepLog::LoadFromFile( const CORE::CString& filePath )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    if ( buffer.LoadContentFromFile( filePath ) && LoadFromBuffer( buffer.GetConstBufferPtr(), buffer.GetDataSize() ) )
        return true;
    Clear();
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LockstepLog: \"" << filePath << "\" is missing, damaged or no lockstep log" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepLog::Replay( CIDRNLockstepClient& client, bool& differs, UInt32& differentTurn ) const
{GUCEF_TRACE;

    differs = false;
    differentTurn = 0;
    if ( !client.BeginLockstepRun( m_runInfo ) )
        return false;
    if ( m_hasStartState && !client.LoadLockstepState( m_startState ) )
        return false;

    CDRNLockstepTurn turn;
    CDRNWireReader reader( m_records.GetConstBufferPtr(), m_records.GetDataSize() );
    while ( reader.GetRemaining() > 0 )
    {
        bool hasHash = false;
        UInt64 hash = 0;
        if ( !ReadRecord( reader, turn, hasHash, hash ) )
            return false;
        for ( UInt32 tick=0; tick<m_runInfo.GetSettings().GetTicksPerTurn(); ++tick )
            client.SimulateLockstepTick( turn, tick );
        if ( hasHash && client.GetLockstepStateHash() != hash )
        {
            differs = true;
            differentTurn = turn.GetTurn();
            return true;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
