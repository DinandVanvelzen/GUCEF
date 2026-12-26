/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#include <exception>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDRNAllocationCounter.h"
#include "TestDRNGridLoad.h"
#include "TestDRNGridParts.h"
#include "TestDRNGridTestAccess.h"
#include "TestDRNLeadershipGroup.h"
#include "TestDRNPeerLinkTestAccess.h"
#include "TestDRNSimulatedRandom.h"
#include "TestDRNTestUtils.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace DRNTEST;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

namespace {

/*-------------------------------------------------------------------------*/

const UInt32 AllFeatures = DRN::DRN_FEATURE_GRID_RUNS | DRN::DRN_FEATURE_COMMIT_NUMBERS;
const CORE::CString GridName = "values";

typedef GUCEF::vector< UInt32 > TNumberVector;
typedef GUCEF::vector< UInt8 > TByteVector;

/*-------------------------------------------------------------------------*/

/** A server with a grid and members that have it, each node with a pulse generator of its own */
class CGridNodes
{
    public:

    CGridNodes( void ) : maxGridKeys( 65536 ), maxMessageSize( 0 ), allowPublicItems( false ), features( DRN::DRN_FEATURE_NONE ), minors(), m_pulses(), m_nodes(), m_sessions(), m_endpoint() {}

    ~CGridNodes()
    {
        for ( size_t i=0; i<m_nodes.size(); ++i )
        {
            m_nodes[ i ]->Stop();
            GUCEF_DELETE m_nodes[ i ];
        }
    }

    DRN::CDRNDataGrid* Start( const DRN::CDRNDataGridSettings& settings, UInt32 memberCount, const CORE::CString& channel = "udp", const CORE::CString& params = CORE::CString::Empty )
    {
        m_endpoint = LoopbackEndpoint( channel, NextTestPort(), params );
        DRN::CDRNSessionSettings sessionSettings;
        sessionSettings.m_sessionName = GridName;
        AddNode();
        if ( !m_nodes[ 0 ]->Listen( m_endpoint ) || !m_sessions[ 0 ]->Host( sessionSettings ) )
            return GUCEF_NULL;
        DRN::CDRNDataGrid* grid = m_sessions[ 0 ]->CreateGrid( settings );
        for ( UInt32 i=1; i<=memberCount && GUCEF_NULL != grid; ++i )
        {
            AddNode();
            if ( !m_sessions[ i ]->Join( DRN::CDRNEndpointList( m_endpoint ), sessionSettings ) )
                return GUCEF_NULL;
            if ( DRN::DRN_FEATURE_NONE != features && AllFeatures != features && !SetFeatures( i ) )
                return GUCEF_NULL;
            m_sessions[ i ]->Subscribe( GridName );
        }
        const UInt64 end = DRN::CDRNClock::NowInMicroseconds() + 15000000;
        for ( UInt32 i=1; i<=memberCount; )
        {
            Pulse();
            if ( DRN::CDRNClock::NowInMicroseconds() > end )
                return GUCEF_NULL;
            if ( GUCEF_NULL != GetReplica( i ) && GetReplica( i )->IsSnapshotComplete() )
                ++i;
        }
        return grid;
    }

    /** As if both ends of the link had agreed on the features that were asked for */
    bool SetFeatures( UInt32 member )
    {
        const UInt64 end = DRN::CDRNClock::NowInMicroseconds() + 15000000;
        while ( !m_sessions[ member ]->IsActive() )
        {
            Pulse();
            if ( DRN::CDRNClock::NowInMicroseconds() > end )
                return false;
        }
        DRN::CDRNPeerLinkPtr memberSide = m_sessions[ member ]->GetLinkToMember( m_sessions[ 0 ]->GetLocalPeerId() );
        DRN::CDRNPeerLinkPtr hostSide = m_sessions[ 0 ]->GetLinkToMember( m_sessions[ member ]->GetLocalPeerId() );
        if ( memberSide.IsNULL() || hostSide.IsNULL() )
            return false;
        DRN::CDRNPeerLinkTestAccess::SetFeatures( *memberSide, features );
        DRN::CDRNPeerLinkTestAccess::SetFeatures( *hostSide, features );
        return true;
    }

    void Pulse( void )
    {
        for ( size_t i=0; i<m_pulses.size(); ++i )
            m_pulses[ i ]->ForceDirectPulse();
    }

    void PulseNode( UInt32 node ) { m_pulses[ node ]->ForceDirectPulse(); }

    void PulseFor( UInt32 microseconds )
    {
        const UInt64 end = DRN::CDRNClock::NowInMicroseconds() + microseconds;
        do Pulse(); while ( DRN::CDRNClock::NowInMicroseconds() < end );
    }

    /** Until the replicas have the values of the grid. Which key differs is logged when they do not in time */
    bool Settle( DRN::CDRNDataGrid& grid, UInt32 timeoutInMs = 15000 )
    {
        const UInt64 end = DRN::CDRNClock::NowInMicroseconds() + (UInt64) timeoutInMs * 1000;
        CORE::CVariant expected;
        CORE::CVariant value;
        for ( ;; )
        {
            Pulse();
            CORE::CString difference;
            for ( UInt32 m=1; m<m_sessions.size() && difference.IsNULLOrEmpty(); ++m )
            {
                DRN::CDRNDataGrid* replica = GetReplica( m );
                if ( GUCEF_NULL == replica || !replica->IsSnapshotComplete() || replica->GetKeyCount() != grid.GetKeyCount() )
                    difference = "member " + CORE::ToString( m ) + " has other keys";
                for ( UInt32 i=0; i<grid.GetKeyIndexCount() && difference.IsNULLOrEmpty(); ++i )
                {
                    const CORE::CVariant key = grid.GetKeyByIndex( i );
                    const bool hasValue = grid.GetValueByIndex( i, expected );
                    if ( hasValue != replica->GetValue( key, value ) || ( hasValue && !DRN::CDRNVariantCodec::IsSame( expected, value ) ) )
                        difference = "member " + CORE::ToString( m ) + " differs in key " + key.AsString();
                }
            }
            if ( difference.IsNULLOrEmpty() )
                return true;
            if ( DRN::CDRNClock::NowInMicroseconds() > end )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Grid nodes: " << difference );
                return false;
            }
        }
    }

    DRN::CDRNDataGrid* GetReplica( UInt32 member ) { return m_sessions[ member ]->FindGrid( GridName ); }
    DRN::CDRNSession& GetSession( UInt32 member ) { return *m_sessions[ member ]; }

    UInt32 maxGridKeys;
    UInt32 maxMessageSize;      /**< 0 = the default */
    bool allowPublicItems;
    UInt32 features;            /**< of the links, before Start(). None, or all that the node has; anything else is put into the first link */
    TByteVector minors;         /**< the protocol of the nodes, the host first. Empty = by the features */

    private:

    void AddNode( void )
    {
        m_pulses.push_back( CORE::CPulseGenerator::CreateSharedObj() );
        m_nodes.push_back( GUCEF_NEW DRN::CDRNNode( m_pulses.back() ) );
        DRN::CDRNNodeSettings settings;
        settings.m_pulseIntervalMs = 1;
        settings.m_securityPolicy.m_limits.m_maxGridKeys = maxGridKeys;
        settings.m_securityPolicy.m_allowPublicItems = allowPublicItems;
        if ( 0 != maxMessageSize )
            settings.m_securityPolicy.m_limits.m_maxMessageSize = maxMessageSize;
        if ( m_nodes.size() <= minors.size() )
            settings.m_protocolMinor = minors[ m_nodes.size() - 1 ];
        else
            settings.m_protocolMinor = DRN::DRN_FEATURE_NONE != features ? DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES : DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;
        m_nodes.back()->SetSettings( settings );
        m_sessions.push_back( m_nodes.back()->CreateSession() );
    }

    CGridNodes( const CGridNodes& src );
    CGridNodes& operator=( const CGridNodes& src );

    GUCEF::vector< CORE::PulseGeneratorPtr > m_pulses;
    GUCEF::vector< DRN::CDRNNode* > m_nodes;
    GUCEF::vector< DRN::CDRNSession* > m_sessions;
    DRN::CDRNEndpoint m_endpoint;
};

/*-------------------------------------------------------------------------*/

DRN::CDRNDataGridSettings
MakeSettings( CORE::TDataTableLogicalType valueType )
{
    DRN::CDRNDataGridSettings settings;
    settings.m_name = GridName;
    settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
    settings.m_sendRateHz = 0;
    settings.m_notify = DRN::DRN_NOTIFY_POLL;
    settings.m_valueType = valueType;
    return settings;
}

/*-------------------------------------------------------------------------*/

/** What was written to the keys of a grid, one number per write in the order of time, and what a member saw of it */
class CWriteModel
{
    public:

    explicit CWriteModel( UInt32 memberCount ) : m_writes(), m_seen( memberCount + 1 ) {}

    void OnWrite( UInt32 key, UInt32 number, bool isRemoval )
    {
        if ( key >= m_writes.size() )
            m_writes.resize( key + 1 );
        m_writes[ key ].push_back( number * 2 + ( isRemoval ? 1 : 0 ) );
    }

    /** False when the member has something that was never written, or something from before what it had */
    bool Check( UInt32 member, DRN::CDRNDataGrid& replica, bool isText )
    {
        TNumberVector& seen = m_seen[ member ];
        seen.resize( m_writes.size(), 0 );
        CORE::CVariant value;
        for ( UInt32 key=0; key<m_writes.size(); ++key )
        {
            const TNumberVector& writes = m_writes[ key ];
            const bool hasValue = replica.GetValue( CORE::CVariant( key ), value );
            const UInt32 wanted = hasValue ? 2 * ( isText && value.IsString() ? CORE::StringToUInt32( value.AsString() ) : value.AsUInt32() ) : 1;
            if ( !hasValue && ( 0 == seen[ key ] || 0 != seen[ key ] % 2 ) )
                continue;
            size_t i = 0;
            while ( i < writes.size() && ( writes[ i ] < seen[ key ] || ( hasValue ? writes[ i ] != wanted : 0 == writes[ i ] % 2 ) ) )
                ++i;
            if ( i == writes.size() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Write model: member " << member << " key " << key << " has " << ( hasValue ? wanted / 2 : 0 ) << " after " << seen[ key ] / 2 );
                return false;
            }
            seen[ key ] = writes[ i ];
        }
        return true;
    }

    private:

    GUCEF::vector< TNumberVector > m_writes;
    GUCEF::vector< TNumberVector > m_seen;
};

/*-------------------------------------------------------------------------*/

/** Nobody writes */
class CNoWritePolicy : public DRN::CDRNDefaultAccessPolicy
{
    public:

    virtual bool MayWriteAs( UInt32 /* peerId */, const DRN::CDRNAuthResult& /* auth */, const CORE::CString& /* itemName */, UInt32 /* keyIndex */ ) GUCEF_VIRTUAL_OVERRIDE { return false; }
};

/*-------------------------------------------------------------------------*/

CORE::CString
MakeText( UInt32 size )
{
    GUCEF::vector< char > text( size );
    for ( UInt32 i=0; i<size; ++i )
        text[ i ] = (char) ( 'a' + i % 26 );
    return CORE::CString( &text[ 0 ], size );
}

/*-------------------------------------------------------------------------*/

/** Until the numbers from 0 on are the same keys with the same values at both members */
bool
IsGridEqual( CTestDRNLeadershipGroup& group, UInt32 first, UInt32 second, UInt32 keyCount )
{
    const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
    CORE::CVariant expected;
    CORE::CVariant value;
    for ( UInt32 same=0; same<keyCount; )
    {
        if ( DRN::CDRNClock::NowInMilliseconds() > end )
            return false;
        PumpFor( 1 );
        const DRN::CDRNDataGrid* left = group[ first ].FindGrid( GridName );
        const DRN::CDRNDataGrid* right = group[ second ].FindGrid( GridName );
        if ( GUCEF_NULL == left || GUCEF_NULL == right || !right->IsSnapshotComplete() )
            continue;
        for ( same=0; same<keyCount; ++same )
        {
            const bool hasValue = left->GetValue( CORE::CVariant( same ), expected );
            if ( hasValue != right->GetValue( CORE::CVariant( same ), value ) || ( hasValue && !DRN::CDRNVariantCodec::IsSame( expected, value ) ) )
                break;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
PutText( TByteVector& bytes, const char* hex )
{
    for ( ; 0 != hex[ 0 ]; hex += ' ' == hex[ 0 ] ? 1 : 2 )
        if ( ' ' != hex[ 0 ] )
            bytes.push_back( (UInt8) ( ( hex[ 0 ] <= '9' ? hex[ 0 ] - '0' : hex[ 0 ] - 'a' + 10 ) * 16 + ( hex[ 1 ] <= '9' ? hex[ 1 ] - '0' : hex[ 1 ] - 'a' + 10 ) ) );
}

/*-------------------------------------------------------------------------*/

/** As a varint */
void
PutNumber( TByteVector& bytes, UInt32 number )
{
    for ( ; number >= 0x80; number >>= 7 )
        bytes.push_back( (UInt8) ( number | 0x80 ) );
    bytes.push_back( (UInt8) number );
}

/*-------------------------------------------------------------------------*/

/** A message of a grid that is well-formed more often than not */
UInt32
MakeMessage( CSimulatedRandom& random, DRN::CDRNDataGrid& grid, CORE::CDynamicBuffer& buffer, UInt32& opcode )
{
    DRN::CDRNWireWriter writer( buffer );
    opcode = DRN::DRN_REPL_SNAPSHOT_BEGIN + random.GetNext() % ( DRN::DRN_REPL_VOTE_END - DRN::DRN_REPL_SNAPSHOT_BEGIN + 1 );
    if ( 0 == random.GetNext() % 2 )
        opcode = DRN::DRN_REPL_GRID_DELTA;
    const UInt32 sequence = DRN::CDRNDataGridTestAccess::GetHighestSequence( grid ) + random.GetNext() % 3;
    const UInt32 key = 0 == random.GetNext() % 8 ? random.GetNext() : random.GetNext() % 70;
    switch ( opcode )
    {
        case DRN::DRN_REPL_SNAPSHOT_BEGIN:
        case DRN::DRN_REPL_SNAPSHOT_END:
        {
            writer.WriteVarUInt32( sequence );
            writer.WriteUInt8( (UInt8) random.GetNext() );
            break;
        }
        case DRN::DRN_REPL_KEY_DEFINE:
        {
            writer.WriteUInt16( 2 );
            for ( UInt32 i=0; i<2; ++i )
            {
                writer.WriteVarUInt32( key + i );
                writer.WriteUInt8( (UInt8) ( random.GetNext() % 2 ) );
                writer.WriteVarInt32( (Int32) ( random.GetNext() % 12 ) - 1 );
                writer.WriteVarUInt32( random.GetNext() % 40 );
                DRN::CDRNVariantCodec::Write( writer, 0 == random.GetNext() % 9 ? CORE::CVariant( GUCEF_FLOAT64MAX * 10.0 - GUCEF_FLOAT64MAX * 10.0 ) : CORE::CVariant( key % 50 ) );
            }
            break;
        }
        case DRN::DRN_REPL_GRID_DELTA:
        {
            const UInt8 flags = (UInt8) ( random.GetNext() % 64 );
            writer.WriteVarUInt32( sequence );
            writer.WriteUInt8( flags );
            if ( 1 == ( flags & 3 ) )
                writer.WriteVarUInt32( DRN::CDRNDataGridTestAccess::GetLastReliableSequence( grid ) + random.GetNext() % 2 );
            writer.WriteVarUInt64( random.GetNext() );
            if ( 0 != ( flags & 16 ) )
            {
                writer.WriteVarUInt32( random.GetNext() );
                writer.WriteVarUInt64( random.GetNext() % 100 );
            }
            const UInt32 count = 1 + random.GetNext() % 5;
            if ( 0 != ( flags & 32 ) )
            {
                UInt32 position = 0;
                DRN::CDRNGridRunCodec::WriteRun( writer, position, key, 0 == random.GetNext() % 9 ? random.GetNext() >> 3 : count, (DRN::TDRNGridRunKind) ( random.GetNext() % 3 ) );
            }
            else
            {
                writer.WriteUInt16( (UInt16) count );
            }
            for ( UInt32 i=0; i<count; ++i )
            {
                if ( 0 == ( flags & 32 ) )
                    writer.WriteVarUInt32( key + i );
                if ( 0 != ( flags & 4 ) )
                {
                    writer.WriteVarUInt32( random.GetNext() );
                    writer.WriteVarUInt32( random.GetNext() );
                }
                if ( 0 != ( flags & 32 ) )
                    writer.WriteUInt32( random.GetNext() );
                else
                    DRN::CDRNVariantCodec::Write( writer, 0 == random.GetNext() % 20 ? CORE::CVariant( CORE::CString( "text" ) ) : CORE::CVariant( (Float32) i ) );
            }
            break;
        }
        case DRN::DRN_REPL_GRID_ACK:
        {
            writer.WriteVarUInt32( 0 == random.GetNext() % 2 ? random.GetNext() : random.GetNext() % 100 );
            writer.WriteUInt32( random.GetNext() );
            break;
        }
        default:
        {
            writer.WriteVarUInt32( random.GetNext() % 5 );
            DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( key ) );
            DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( (Float32) key ) );
            writer.WriteVarUInt32( random.GetNext() );
            break;
        }
    }
    UInt32 size = writer.GetOffset();
    UInt8* bytes = static_cast< UInt8* >( buffer.GetBufferPtr() );
    if ( 0 == random.GetNext() % 3 )
        size = random.GetNext() % ( size + 1 );
    for ( UInt32 i=random.GetNext()%4; i>2 && size>0; --i )
        bytes[ random.GetNext() % size ] = (UInt8) random.GetNext();
    return size;
}

/*-------------------------------------------------------------------------*/

}; /* namespace */

/*-------------------------------------------------------------------------*/

void
PerformDRNGridPartsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.GridParts" );

    GUCEF_TESTFW_TESTCASE( "Random writes with loss, change of order, new snapshots and members that come and go: a member never goes back and ends with every value" )
    try
    {
        for ( UInt32 n=0; n<8; ++n )
        {
            CSimulatedRandom random;
            random.Seed( 1000 + n );
            const bool isTyped = 0 != n % 2;
            DRN::CDRNDataGridSettings settings = MakeSettings( isTyped ? CORE::DATATABLE_TYPE_FLOAT32 : CORE::DATATABLE_TYPE_UNSUPPORTED );
            settings.m_maxBytesPerTick = n >= 4 ? 300 : 0;
            for ( UInt32 i=0; i<200; i+=5 )
                settings.m_reliableKeys.push_back( CORE::CVariant( i ) );
            settings.SetQuantisation( CORE::CVariant( (UInt32) 3 ), DRN::CDRNQuantisation( 1, 0 ) );
            CGridNodes nodes;
            nodes.features = 0 != ( n / 2 ) % 2 ? AllFeatures : (UInt32) DRN::DRN_FEATURE_NONE;
            DRN::CDRNDataGrid* grid = nodes.Start( settings, 3, "lossy-udp", "?loss=0.1&reorder=0.1&dup=0.05&delay=2" );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            CWriteModel model( 3 );
            UInt32 number = 0;
            for ( UInt32 step=0; step<200; ++step )
            {
                const UInt32 writes = random.GetNext() % 30;
                for ( UInt32 i=0; i<writes; ++i )
                {
                    const UInt32 key = random.GetNext() % ( 20 + step );
                    ++number;
                    if ( 0 == random.GetNext() % 12 )
                    {
                        if ( grid->HasKey( CORE::CVariant( key ) ) )
                        {
                            grid->RemoveKey( CORE::CVariant( key ) );
                            model.OnWrite( key, number, true );
                        }
                        continue;
                    }
                    CORE::CVariant value( (Float32) number );
                    if ( !isTyped && 0 == number % 3 )
                        value = CORE::CVariant( CORE::ToString( number ) );
                    if ( !isTyped && 1 == number % 3 )
                        value = CORE::CVariant( number );
                    REQUIRE_TRUE( grid->SetValue( CORE::CVariant( key ), value ) );
                    model.OnWrite( key, number, false );
                }
                nodes.PulseFor( 1500 );
                const UInt32 member = 1 + random.GetNext() % 3;
                if ( 0 == step % 23 && GUCEF_NULL != nodes.GetReplica( member ) )
                    nodes.GetReplica( member )->RequestResync();
                if ( 40 == step % 80 )
                    nodes.GetSession( member ).Unsubscribe( GridName );
                if ( 55 == step % 80 )
                    for ( UInt32 m=1; m<4; ++m )
                        nodes.GetSession( m ).Subscribe( GridName );
                for ( UInt32 m=1; m<4; ++m )
                    if ( GUCEF_NULL != nodes.GetReplica( m ) && nodes.GetReplica( m )->IsSnapshotComplete() )
                        REQUIRE_TRUE( model.Check( m, *nodes.GetReplica( m ), !isTyped ) );
            }
            for ( UInt32 m=1; m<4; ++m )
                nodes.GetSession( m ).Subscribe( GridName );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The bytes of a delta, with and without the features of the link" )
    try
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            const bool hasRuns = 0 != ( n & 1 );
            const bool hasCommits = 0 != ( n & 2 );
            CGridNodes nodes;
            nodes.features = ( hasRuns ? (UInt32) DRN::DRN_FEATURE_GRID_RUNS : 0 ) | ( hasCommits ? (UInt32) DRN::DRN_FEATURE_COMMIT_NUMBERS : 0 );
            DRN::CDRNDataGrid* grid = nodes.Start( MakeSettings( CORE::DATATABLE_TYPE_INT32 ), 1 );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=0; i<5; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (Int32) i ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            const UInt64 sent = grid->GetDeltasSent();
            grid->SetValueByIndex( 2, CORE::CVariant( (Int32) 0x01020304 ) );
            grid->SetValueByIndex( 3, CORE::CVariant( (Int32) -2 ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            ASSERT_TRUE( sent + 1 == grid->GetDeltasSent() );
            UInt32 size = 0;
            const UInt8* message = DRN::CDRNDataGridTestAccess::GetLastMessage( *grid, size );
            DRN::CDRNWireReader reader( message, size );
            UInt32 owner = 0;
            UInt32 item = 0;
            UInt32 sequence = 0;
            UInt8 flags = 0;
            UInt64 time = 0;
            REQUIRE_TRUE( reader.ReadVarUInt32( owner ) && reader.ReadVarUInt32( item ) && reader.ReadVarUInt32( sequence ) && reader.ReadUInt8( flags ) && reader.ReadVarUInt64( time ) );
            ASSERT_TRUE( ( hasRuns ? 0x20 : 0 ) + ( hasCommits ? 0x10 : 0 ) == flags );
            TByteVector expected;
            if ( hasCommits )
            {
                expected.push_back( (UInt8) grid->GetCommitNumber() );
                expected.push_back( 0 );
            }
            PutText( expected, hasRuns ? "02 08 01020304 fffffffe" : "0002 02 09 888c9010 03 09 03" );
            ASSERT_TRUE( expected.size() == reader.GetRemaining() && 0 == memcmp( &expected[ 0 ], reader.GetCurrentPtr(), expected.size() ) );
            ASSERT_TRUE( hasCommits ? grid->GetCommitNumber() == nodes.GetReplica( 1 )->GetCommitNumber() && grid->GetCommitTime() == nodes.GetReplica( 1 )->GetCommitTime() && 0 != grid->GetCommitTime()
                                    : 0 == nodes.GetReplica( 1 )->GetCommitNumber() );
            ASSERT_TRUE( ( hasRuns ? CORE::DATATABLE_TYPE_INT32 : CORE::DATATABLE_TYPE_UNSUPPORTED ) == DRN::CDRNDataGridTestAccess::GetStoreType( *nodes.GetReplica( 1 ) ) );
            // what the link has no feature for is not read: a run with 7 for key 1, and key 1 = 8 in an update with a number
            CORE::CVariant value;
            TByteVector forged;
            PutNumber( forged, sequence + 1 );
            PutText( forged, "20 01 01 04 00000007" );
            DRN::CDRNDataGridTestAccess::Deliver( *nodes.GetReplica( 1 ), 0, DRN::DRN_REPL_GRID_DELTA, &forged[ 0 ], (UInt32) forged.size() );
            nodes.Pulse();
            ASSERT_TRUE( nodes.GetReplica( 1 )->GetValue( CORE::CVariant( (UInt32) 1 ), value ) && ( hasRuns ? 7 : 1 ) == value.AsInt32() );
            forged.clear();
            PutNumber( forged, sequence + 2 );
            PutText( forged, "10 01 01 00 0001 01 09 10" );
            DRN::CDRNDataGridTestAccess::Deliver( *nodes.GetReplica( 1 ), 0, DRN::DRN_REPL_GRID_DELTA, &forged[ 0 ], (UInt32) forged.size() );
            nodes.Pulse();
            ASSERT_TRUE( nodes.GetReplica( 1 )->GetValue( CORE::CVariant( (UInt32) 1 ), value ) && ( hasCommits ? 8 : hasRuns ? 7 : 1 ) == value.AsInt32() );
            // an update without a change has no number
            const UInt32 number = grid->GetCommitNumber();
            grid->SetValueByIndex( 3, CORE::CVariant( (Int32) -2 ) );
            nodes.PulseFor( 3000 );
            ASSERT_TRUE( number == grid->GetCommitNumber() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A value that the declared type does not hold arrives as it is, and so do all others" )
    try
    {
        static const CORE::TDataTableLogicalType types[] = { CORE::DATATABLE_TYPE_INT32, CORE::DATATABLE_TYPE_BOOL, CORE::DATATABLE_TYPE_FLOAT64, CORE::DATATABLE_TYPE_DATE };
        for ( UInt32 n=0; n<8; ++n )
        {
            CGridNodes nodes;
            nodes.features = n < 4 ? AllFeatures : (UInt32) DRN::DRN_FEATURE_NONE;
            DRN::CDRNDataGrid* grid = nodes.Start( MakeSettings( types[ n % 4 ] ), 2 );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=0; i<300; ++i )
                REQUIRE_TRUE( grid->SetValue( CORE::CVariant( i ), 1 == n % 4 ? CORE::CVariant( 0 != i % 2 ) : CORE::CVariant( (Int32) i ) ) );
            grid->RemoveKey( CORE::CVariant( (UInt32) 7 ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            ASSERT_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 5 ), CORE::CVariant( CORE::CString( "five" ) ) ) );
            ASSERT_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 6 ), CORE::CVariant( 0.5 ) ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            CORE::CVariant value;
            ASSERT_TRUE( nodes.GetReplica( 2 )->GetValue( CORE::CVariant( (UInt32) 5 ), value ) && value.IsString() && value.AsString() == "five" );
            ASSERT_TRUE( nodes.GetReplica( 2 )->GetValue( CORE::CVariant( (UInt32) 6 ), value ) && 0.5 == value.AsFloat64() );
            ASSERT_TRUE( !nodes.GetReplica( 2 )->HasKey( CORE::CVariant( (UInt32) 7 ) ) );
            // the type is told again with the next snapshot
            nodes.GetReplica( 1 )->RequestResync();
            grid->SetValue( CORE::CVariant( (UInt32) 8 ), CORE::CVariant( CORE::CString( "eight" ) ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            ASSERT_TRUE( CORE::DATATABLE_TYPE_UNSUPPORTED == DRN::CDRNDataGridTestAccess::GetStoreType( *nodes.GetReplica( 1 ) ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A new host goes on with typed values, runs and the numbers of the updates" )
    try
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            const bool hasFeatures = 0 != n % 2;
            CTestDRNLeadershipGroup group( n < 2 ? DRN::DRN_TOPOLOGY_CLIENT_SERVER : DRN::DRN_TOPOLOGY_PEER_TO_PEER, "typed" );
            group.nodeSettings.m_protocolMinor = hasFeatures ? DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES : DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;
            REQUIRE_TRUE( group.Start( 4 ) );
            DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_INT32 );
            settings.m_authority = DRN::DRN_AUTHORITY_HOST;
            settings.SetKeyRank( CORE::CVariant( (UInt32) 3 ), 4.0f, 0 );
            DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=1; i<4; ++i )
                group[ i ].Subscribe( GridName );
            UInt32 commit = 0;
            for ( UInt32 host=0; host<3; ++host )
            {
                for ( UInt32 step=0; step<20; ++step )
                {
                    for ( UInt32 i=0; i<100; i+=1+step%3 )
                        REQUIRE_TRUE( group[ host ].FindGrid( GridName )->SetValue( CORE::CVariant( i ), CORE::CVariant( (Int32) ( host * 1000 + step * 10 + i ) ) ) );
                    PumpFor( 1 );
                }
                const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
                for ( UInt32 m=host+1; m<4; )
                {
                    REQUIRE_TRUE( DRN::CDRNClock::NowInMilliseconds() < end );
                    PumpFor( 1 );
                    DRN::CDRNDataGrid* replica = group[ m ].FindGrid( GridName );
                    CORE::CVariant expected;
                    CORE::CVariant value;
                    UInt32 same = 0;
                    for ( UInt32 i=0; i<100 && GUCEF_NULL != replica; ++i )
                        if ( group[ host ].FindGrid( GridName )->GetValue( CORE::CVariant( i ), expected ) && replica->GetValue( CORE::CVariant( i ), value ) && DRN::CDRNVariantCodec::IsSame( expected, value ) )
                            ++same;
                    if ( 100 == same )
                        ++m;
                }
                const UInt32 number = group[ 3 ].FindGrid( GridName )->GetCommitNumber();
                ASSERT_TRUE( hasFeatures ? number > commit && number == group[ host ].FindGrid( GridName )->GetCommitNumber() : 0 == number );
                commit = number;
                ASSERT_TRUE( 4.0f == group[ 3 ].FindGrid( GridName )->GetSettings().GetKeyRank( CORE::CVariant( (UInt32) 3 ) ).weight );
                if ( 2 != host )
                {
                    REQUIRE_TRUE( group.TakeAway( host ) );
                    REQUIRE_TRUE( group.driver.ChangeLeader( group[ host + 1 ] ) );
                }
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Under a budget the weight counts, every key gets its turn and a group stays together" )
    try
    {
        for ( UInt32 n=0; n<2; ++n )
        {
            static const UInt32 Keys = 300;
            DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_INT32 );
            settings.m_maxBytesPerTick = 100;
            settings.m_capacity = Keys;
            settings.SetKeyRank( CORE::CVariant( (UInt32) 200 ), 100.0f );
            for ( UInt32 i=100; i<103; ++i )
                settings.SetKeyRank( CORE::CVariant( i ), 1.0f, 7 );
            CGridNodes nodes;
            nodes.features = 0 != n ? AllFeatures : (UInt32) DRN::DRN_FEATURE_NONE;
            DRN::CDRNDataGrid* grid = nodes.Start( settings, 1, "mem" );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=0; i<Keys; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (Int32) 0 ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            TNumberVector changes( Keys, 0 );
            TNumberVector last( Keys, 0 );
            TNumberVector arrival( Keys, 0 );
            UInt32 longest = 0;
            for ( UInt32 step=1; step<=400; ++step )
            {
                for ( UInt32 i=0; i<Keys; ++i )
                    grid->SetValueByIndex( i, CORE::CVariant( (Int32) ( step * 100000 ) ) );
                for ( UInt32 p=0; p<3; ++p )
                    nodes.Pulse();
                CORE::CVariant value;
                for ( UInt32 i=0; i<Keys; ++i )
                {
                    nodes.GetReplica( 1 )->GetValueByIndex( i, value );
                    if ( value.AsUInt32() != last[ i ] )
                    {
                        ++changes[ i ];
                        longest = step - arrival[ i ] > longest ? step - arrival[ i ] : longest;
                        arrival[ i ] = step;
                    }
                    last[ i ] = value.AsUInt32();
                }
                REQUIRE_TRUE( last[ 100 ] == last[ 101 ] && last[ 101 ] == last[ 102 ] );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Grid ranks: the key of weight 100 changed " << changes[ 200 ] << " times, one of weight 1 " << changes[ 50 ] << " times, longest wait " << longest << " steps" );
            ASSERT_TRUE( changes[ 200 ] > 300 && changes[ 200 ] > 2 * changes[ 50 ] );
            ASSERT_TRUE( changes[ 50 ] > 10 && longest < 60 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reliable and other keys share a budget: both kinds go on, by weight, in groups and without long waits" )
    try
    {
        static const UInt32 cases[][ 3 ] = { { 94, 25, 1000 }, { 385, 99, 4000 }, { 25, 94, 1000 }, { 300, 30, 1000 }, { 30, 1500, 1000 }, { 82, 600, 700 } };
        for ( UInt32 n=0; n<12; ++n )
        {
            const UInt32 reliableKeys = cases[ n / 2 ][ 0 ];
            const UInt32 keys = reliableKeys + cases[ n / 2 ][ 1 ];
            const UInt32 budget = cases[ n / 2 ][ 2 ];
            DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_FLOAT32 );
            settings.m_maxBytesPerTick = budget;
            settings.m_capacity = keys;
            for ( UInt32 i=0; i<reliableKeys; ++i )
                settings.m_reliableKeys.push_back( CORE::CVariant( i ) );
            // the last key of each kind weighs more, the three before it stay together
            for ( UInt32 kind=0; kind<2; ++kind )
            {
                const UInt32 last = 0 == kind ? reliableKeys - 1 : keys - 1;
                settings.SetKeyRank( CORE::CVariant( last ), 100.0f );
                for ( UInt32 i=1; i<4; ++i )
                    settings.SetKeyRank( CORE::CVariant( last - i ), 1.0f, 7 + kind );
            }
            CGridNodes nodes;
            nodes.features = 0 != n % 2 ? AllFeatures : (UInt32) DRN::DRN_FEATURE_NONE;
            DRN::CDRNDataGrid* grid = nodes.Start( settings, 1, "mem" );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=0; i<keys; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( 0.0f ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            TNumberVector changes( keys, 0 );
            TNumberVector last( keys, 0 );
            TNumberVector arrival( keys, 0 );
            UInt32 longest[ 2 ] = { 0, 0 };
            static const UInt32 Steps = 300;
            for ( UInt32 step=1; step<=Steps; ++step )
            {
                for ( UInt32 i=0; i<keys; ++i )
                    grid->SetValueByIndex( i, CORE::CVariant( (Float32) step ) );
                nodes.Pulse();
                nodes.Pulse();
                CORE::CVariant value;
                for ( UInt32 i=0; i<keys; ++i )
                {
                    nodes.GetReplica( 1 )->GetValueByIndex( i, value );
                    if ( value.AsUInt32() != last[ i ] || Steps == step )
                    {
                        UInt32& wait = longest[ i < reliableKeys ? 0 : 1 ];
                        ++changes[ i ];
                        wait = step - arrival[ i ] > wait ? step - arrival[ i ] : wait;
                        arrival[ i ] = step;
                    }
                    last[ i ] = value.AsUInt32();
                }
                for ( UInt32 kind=0; kind<2; ++kind )
                {
                    const UInt32 behind = 0 == kind ? reliableKeys : keys;
                    REQUIRE_TRUE( last[ behind - 2 ] == last[ behind - 3 ] && last[ behind - 3 ] == last[ behind - 4 ] );
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Grid kinds: " << reliableKeys << " reliable and " << keys - reliableKeys << " other keys in " << budget << " bytes: longest wait " << longest[ 0 ] << " and " << longest[ 1 ] <<
                       " steps, first and heavy key of each kind " << changes[ 0 ] << " " << changes[ reliableKeys - 1 ] << " " << changes[ reliableKeys ] << " " << changes[ keys - 1 ] << " times" );
            // a key takes 12 bytes at most, and either kind has an eighth of the budget at least
            for ( UInt32 kind=0; kind<2; ++kind )
                ASSERT_TRUE( longest[ kind ] <= 3 + 8 * 12 * ( 0 == kind ? reliableKeys : keys - reliableKeys ) / budget );
            ASSERT_TRUE( changes[ reliableKeys - 1 ] >= changes[ 0 ] && changes[ keys - 1 ] >= changes[ reliableKeys ] );
            ASSERT_TRUE( changes[ reliableKeys - 1 ] >= Steps / 3 && changes[ keys - 1 ] >= Steps / 3 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The numbers of the deltas go round: a replica goes on, and older deltas change nothing" )
    try
    {
        for ( UInt32 n=0; n<2; ++n )
        {
            CGridNodes nodes;
            nodes.features = 0 != n ? AllFeatures : (UInt32) DRN::DRN_FEATURE_NONE;
            DRN::CDRNDataGrid* grid = nodes.Start( MakeSettings( CORE::DATATABLE_TYPE_INT32 ), 1 );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=0; i<4; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (Int32) i ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            DRN::CDRNDataGrid& replica = *nodes.GetReplica( 1 );
            const UInt32 start = DRN::CDRNDataGridTestAccess::GetHighestSequence( replica );
            CORE::CDynamicBuffer buffer;
            CORE::CVariant value;
            Int32 expected[ 4 ] = { 0, 1, 2, 3 };
            for ( UInt32 step=1; step<200; ++step )
            {
                // more than four times round. Key 0 changes every time, key 1 now and then, key 2 once, and key 3 long after its last change
                const UInt32 sequence = start + step * 0x07000000;
                for ( UInt32 isLate=0; isLate<2; ++isLate )
                {
                    DRN::CDRNWireWriter writer( buffer );
                    writer.WriteVarUInt32( 0 != isLate ? sequence - 1000 : sequence );
                    writer.WriteUInt8( 0 );
                    writer.WriteVarUInt64( 1 );
                    const UInt32 key = 0 == step % 50 ? 3 : ( 1 == step ? 2 : ( 0 == step % 19 ? 1 : 0 ) );
                    const Int32 number = (Int32) ( step * 10 + isLate );
                    writer.WriteUInt16( 1 );
                    writer.WriteVarUInt32( key );
                    DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( number ) );
                    if ( 0 == isLate )
                        expected[ key ] = number;
                    DRN::CDRNDataGridTestAccess::Deliver( replica, 0, DRN::DRN_REPL_GRID_DELTA, buffer.GetConstBufferPtr(), writer.GetOffset() );
                }
                for ( UInt32 i=0; i<4; ++i )
                    REQUIRE_TRUE( DRN::CDRNDataGridTestAccess::GetStoredValue( replica, i, value ) && expected[ i ] == value.AsInt32() );
            }
            ASSERT_TRUE( 0 == replica.GetResyncCount() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A member cannot change the type of a grid: what the type does not hold is refused, the publisher's own value is taken" )
    try
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            CGridNodes nodes;
            nodes.features = 0 != n % 2 ? AllFeatures : (UInt32) DRN::DRN_FEATURE_NONE;
            DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_FLOAT32 );
            settings.m_authority = n < 2 ? DRN::DRN_AUTHORITY_HOST : DRN::DRN_AUTHORITY_PROPOSAL_VOTE;
            DRN::CDRNDataGrid* grid = nodes.Start( settings, 2 );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=0; i<100; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (Float32) i ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            const UInt64 sent = grid->GetDeltasSent();
            GUCEF::vector< CORE::CVariant > wrong;
            wrong.push_back( CORE::CVariant( CORE::CString( "text" ) ) );
            wrong.push_back( CORE::CVariant( true ) );
            wrong.push_back( CORE::CVariant( GUCEF_FLOAT64MAX ) );      // beyond the type
            CORE::CDynamicBuffer buffer;
            for ( UInt32 i=0; i<wrong.size(); ++i )
            {
                DRN::CDRNWireWriter writer( buffer );
                writer.WriteVarUInt32( 77 + i );
                DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( 0 == i % 2 ? 5U : 500U ) );
                DRN::CDRNVariantCodec::Write( writer, wrong[ i ] );
                DRN::CDRNDataGridTestAccess::Deliver( *grid, nodes.GetSession( 1 ).GetLocalPeerId(), DRN::DRN_REPL_GRID_PROPOSE, buffer.GetConstBufferPtr(), writer.GetOffset() );
                UInt32 size = 0;
                const UInt8* message = DRN::CDRNDataGridTestAccess::GetLastMessage( *grid, size );
                DRN::CDRNWireReader reader( message, size );
                UInt32 number = 0;
                UInt8 accepted = 9;
                REQUIRE_TRUE( reader.ReadVarUInt32( number ) && reader.ReadVarUInt32( number ) && reader.ReadVarUInt32( number ) && reader.ReadUInt8( accepted ) );
                ASSERT_TRUE( 77 + i == number && 0 == accepted );
            }
            nodes.PulseFor( 5000 );
            ASSERT_TRUE( CORE::DATATABLE_TYPE_FLOAT32 == DRN::CDRNDataGridTestAccess::GetStoreType( *grid ) );
            ASSERT_TRUE( sent == grid->GetDeltasSent() && 100 == grid->GetKeyCount() );
            ASSERT_TRUE( DRN::CDRNDataGridTestAccess::GetRefusalCount( *grid ) + 1 >= wrong.size() );      // of all these one was logged

            // a member tells a new host of a key: the same, unless it was the host that wrote it
            for ( UInt32 isWritten=0; isWritten<2; ++isWritten )
            {
                DRN::CDRNDataGrid& replica = *nodes.GetReplica( 2 );
                DRN::CDRNWireWriter writer( buffer );
                DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( (UInt32) 600 ) );
                writer.WriteVarUInt32( 9 );
                writer.WriteVarUInt32( 1 );
                writer.WriteVarUInt64( 1000 );
                DRN::CDRNVariantCodec::Write( writer, wrong[ 0 ] );
                const CORE::TDataTableLogicalType before = DRN::CDRNDataGridTestAccess::GetStoreType( replica );
                REQUIRE_TRUE( DRN::CDRNDataGridTestAccess::TakeHeldKey( replica, buffer, writer.GetOffset(), 0 != isWritten ) );
                const bool isTaken = CORE::DATATABLE_TYPE_UNSUPPORTED == before || 0 != isWritten;
                ASSERT_TRUE( isTaken == ( DRN::CDRNDataGrid::InvalidKeyIndex != replica.GetKeyIndex( CORE::CVariant( (UInt32) 600 ) ) ) );
                ASSERT_TRUE( ( isTaken ? CORE::DATATABLE_TYPE_UNSUPPORTED : before ) == DRN::CDRNDataGridTestAccess::GetStoreType( replica ) );
            }

            // a number is taken, also a whole one that the type holds
            REQUIRE_TRUE( nodes.GetReplica( 1 )->SetValue( CORE::CVariant( (UInt32) 5 ), CORE::CVariant( (Int32) 55 ) ) );
            if ( n < 2 )
            {
                CORE::CVariant value;
                const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
                while ( ( !grid->GetValue( CORE::CVariant( (UInt32) 5 ), value ) || 55 != value.AsInt32() ) && DRN::CDRNClock::NowInMilliseconds() < end )
                    nodes.Pulse();
                ASSERT_TRUE( 55 == value.AsInt32() && GUCEF_DATATYPE_FLOAT32 == value.GetTypeId() );
            }
            ASSERT_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 5 ), wrong[ 0 ] ) && CORE::DATATABLE_TYPE_UNSUPPORTED == DRN::CDRNDataGridTestAccess::GetStoreType( *grid ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A few bytes make a replica do a few things: keys without values, and a snapshot that begins again" )
    try
    {
        static const UInt32 Keys = 5000;
        CGridNodes nodes;
        nodes.features = AllFeatures;
        DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_INT32 );
        DRN::CDRNDataGrid* grid = nodes.Start( settings, 1, "mem" );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        for ( UInt32 i=0; i<Keys; ++i )
            grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (Int32) i ) );
        REQUIRE_TRUE( nodes.Settle( *grid ) );
        DRN::CDRNDataGrid& replica = *nodes.GetReplica( 1 );
        CORE::CDynamicBuffer buffer;
        CORE::CVariant value;
        UInt32 before = Keys;
        for ( UInt32 n=0; n<20; ++n )
        {
            DRN::CDRNWireWriter writer( buffer );
            writer.WriteVarUInt32( DRN::CDRNDataGridTestAccess::GetHighestSequence( replica ) + 1 );
            writer.WriteUInt8( 0x20 );
            writer.WriteVarUInt64( 1 );
            UInt32 position = 0;
            if ( 0 == n % 2 )
            {
                DRN::CDRNGridRunCodec::WriteRun( writer, position, 0, Keys, 0 == n % 4 ? DRN::DRN_GRIDRUN_REMOVED : DRN::DRN_GRIDRUN_NOT_VISIBLE );
            }
            else
            {
                for ( UInt32 i=0; i<Keys/100; ++i )
                    DRN::CDRNGridRunCodec::WriteRun( writer, position, i * 100, 90, DRN::DRN_GRIDRUN_REMOVED );
            }
            DRN::CDRNDataGridTestAccess::Deliver( replica, 0, DRN::DRN_REPL_GRID_DELTA, buffer.GetConstBufferPtr(), writer.GetOffset() );
            UInt32 count = 0;
            for ( UInt32 i=0; i<Keys; ++i )
                if ( DRN::CDRNDataGridTestAccess::GetStoredValue( replica, i, value ) )
                    ++count;
            ASSERT_TRUE( before - count <= DRN::CDRNGridRunCodec::MaxKeysWithoutContent );
            before = count;
        }
        // the publisher removes as many as it likes, whatever number a delta may have
        nodes.GetReplica( 1 )->RequestResync();
        REQUIRE_TRUE( nodes.Settle( *grid ) );
        for ( UInt32 i=0; i<Keys; ++i )
            if ( 0 != i % 1000 )
                grid->RemoveKey( CORE::CVariant( i ) );
        REQUIRE_TRUE( nodes.Settle( *grid ) );
        ASSERT_TRUE( 1 == replica.GetResyncCount() );

        // the first beginning counts, also when what follows does not add up
        replica.RequestResync();
        REQUIRE_TRUE( !replica.IsSnapshotComplete() );
        static const CORE::TDataTableLogicalType types[] = { CORE::DATATABLE_TYPE_FLOAT64, CORE::DATATABLE_TYPE_FLOAT32, CORE::DATATABLE_TYPE_UINT8, CORE::DATATABLE_TYPE_UNSUPPORTED };
        for ( UInt32 n=0; n<8; ++n )
        {
            DRN::CDRNWireWriter writer( buffer );
            writer.WriteVarUInt32( DRN::CDRNDataGridTestAccess::GetStartSequence( replica ) );
            writer.WriteUInt8( DRN::CDRNGridRunCodec::TypeToTag( types[ n % 4 ] ) );
            DRN::CDRNDataGridTestAccess::Deliver( replica, 0, DRN::DRN_REPL_SNAPSHOT_BEGIN, buffer.GetConstBufferPtr(), writer.GetOffset() );
            ASSERT_TRUE( types[ 0 ] == DRN::CDRNDataGridTestAccess::GetStoreType( replica ) );
        }
        const UInt32 resyncs = replica.GetResyncCount();
        for ( UInt32 n=0; n<100 && resyncs == replica.GetResyncCount(); ++n )
        {
            nodes.PulseFor( 1000 );
            if ( replica.IsSnapshotComplete() )
                replica.RequestResync();
        }
        REQUIRE_TRUE( nodes.Settle( *grid ) );
        // what was read as another type may not fit the type of the grid: it does once every value is a right one
        replica.RequestResync();
        REQUIRE_TRUE( nodes.Settle( *grid ) );
        ASSERT_TRUE( CORE::DATATABLE_TYPE_INT32 == DRN::CDRNDataGridTestAccess::GetStoreType( replica ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A value that is rounded to the type of the grid is noticed, one that fits is not" )
    try
    {
        CGridNodes nodes;
        DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_FLOAT32 );
        settings.SetQuantisation( CORE::CVariant( (UInt32) 9 ), DRN::CDRNQuantisation( 1, 0 ) );
        DRN::CDRNDataGrid* grid = nodes.Start( settings, 0 );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        ASSERT_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 1 ), CORE::CVariant( 0.5 ) ) );
        ASSERT_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 2 ), CORE::CVariant( 0.1f ) ) );
        ASSERT_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 3 ), CORE::CVariant( (Int32) 7 ) ) );
        ASSERT_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 9 ), CORE::CVariant( 0.123 ) ) );       // rounded by its own setting
        ASSERT_TRUE( !DRN::CDRNDataGridTestAccess::HasLostPrecision( *grid ) );
        CORE::CVariant value;
        ASSERT_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 1 ), CORE::CVariant( 0.1 ) ) );
        ASSERT_TRUE( DRN::CDRNDataGridTestAccess::HasLostPrecision( *grid ) );
        ASSERT_TRUE( grid->GetValue( CORE::CVariant( (UInt32) 1 ), value ) && 0.1f == value.AsFloat32() && CORE::DATATABLE_TYPE_FLOAT32 == DRN::CDRNDataGridTestAccess::GetStoreType( *grid ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The host goes away in the middle of random writes over a line that loses packets: nobody goes back, and those left end equal" )
    try
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            CSimulatedRandom random;
            random.Seed( 500 + n );
            const bool isTyped = 0 == n || 3 == n;
            CTestDRNLeadershipGroup group( n < 2 ? DRN::DRN_TOPOLOGY_CLIENT_SERVER : DRN::DRN_TOPOLOGY_PEER_TO_PEER, "lossy", "lossy-udp" );
            group.nodeSettings.m_protocolMinor = 0 != n % 2 ? DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES : DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;
            group.channelParams = "?loss=0.1&reorder=0.1&dup=0.05&delay=2";
            group.nodeSettings.m_linkTimeoutMs = 500;         // the host goes without a last word
            REQUIRE_TRUE( group.Start( 4 ) );
            DRN::CDRNDataGridSettings settings = MakeSettings( isTyped ? CORE::DATATABLE_TYPE_INT32 : CORE::DATATABLE_TYPE_UNSUPPORTED );
            settings.m_authority = DRN::DRN_AUTHORITY_HOST;
            for ( UInt32 i=0; i<60; i+=5 )
                settings.m_reliableKeys.push_back( CORE::CVariant( i ) );
            REQUIRE_TRUE( GUCEF_NULL != group[ 0 ].CreateGrid( settings ) );
            for ( UInt32 i=1; i<4; ++i )
                group[ i ].Subscribe( GridName );
            CWriteModel model( 4 );
            UInt32 number = 0;
            for ( UInt32 host=0; host<3; ++host )
            {
                DRN::CDRNDataGrid* grid = group[ host ].FindGrid( GridName );
                REQUIRE_TRUE( GUCEF_NULL != grid );
                for ( UInt32 step=0; step<60; ++step )
                {
                    const UInt32 writes = random.GetNext() % 12;
                    for ( UInt32 i=0; i<writes; ++i )
                    {
                        const UInt32 key = random.GetNext() % 60;
                        const bool isRemoval = 0 == random.GetNext() % 10;
                        if ( isRemoval && !grid->HasKey( CORE::CVariant( key ) ) )
                            continue;
                        ++number;
                        REQUIRE_TRUE( isRemoval ? grid->RemoveKey( CORE::CVariant( key ) ) : grid->SetValue( CORE::CVariant( key ), CORE::CVariant( (Int32) number ) ) );
                        model.OnWrite( key, number, isRemoval );
                    }
                    PumpFor( 1 );
                    for ( UInt32 m=host+1; m<4; ++m )
                    {
                        DRN::CDRNDataGrid* replica = group[ m ].FindGrid( GridName );
                        if ( GUCEF_NULL != replica && replica->IsSnapshotComplete() )
                            REQUIRE_TRUE( model.Check( m, *replica, false ) );
                    }
                }
                if ( 2 != host )
                {
                    const DRN::CDRNDataGrid* next = group[ host + 1 ].FindGrid( GridName );
                    const UInt64 ready = DRN::CDRNClock::NowInMilliseconds() + 10000;
                    while ( ( GUCEF_NULL == next || !next->IsSnapshotComplete() ) && DRN::CDRNClock::NowInMilliseconds() < ready )
                    {
                        PumpFor( 1 );
                        next = group[ host + 1 ].FindGrid( GridName );
                    }
                    for ( UInt32 m=host+1; m<4; ++m )
                    {
                        group.Block( host, m, true );
                        group.Block( m, host, true );
                    }
                    REQUIRE_TRUE( group.TakeAway( host ) );
                    REQUIRE_TRUE( group.driver.ChangeLeader( group[ host + 1 ] ) );
                    // with the type it was declared with, whether or not a snapshot named it
                    ASSERT_TRUE( settings.m_valueType == DRN::CDRNDataGridTestAccess::GetStoreType( *group[ host + 1 ].FindGrid( GridName ) ) );
                    continue;
                }
                DRN::CDRNDataGrid* replica = group[ 3 ].FindGrid( GridName );
                const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 15000;
                UInt32 same = 0;
                while ( same < 60 )
                {
                    REQUIRE_TRUE( DRN::CDRNClock::NowInMilliseconds() < end );
                    PumpFor( 1 );
                    CORE::CVariant expected;
                    CORE::CVariant value;
                    for ( same=0; same<60; ++same )
                    {
                        const bool hasValue = grid->GetValue( CORE::CVariant( same ), expected );
                        if ( hasValue != replica->GetValue( CORE::CVariant( same ), value ) || ( hasValue && !DRN::CDRNVariantCodec::IsSame( expected, value ) ) )
                            break;
                    }
                }
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A publisher that counts the keys in another way: the keys keep their values" )
    try
    {
        CGridNodes nodes;
        nodes.features = AllFeatures;
        nodes.maxGridKeys = 50;
        DRN::CDRNDataGrid* grid = nodes.Start( MakeSettings( CORE::DATATABLE_TYPE_INT32 ), 1 );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        for ( UInt32 i=0; i<3; ++i )
            grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (Int32) ( 10 + i ) ) );
        REQUIRE_TRUE( nodes.Settle( *grid ) );
        DRN::CDRNDataGrid& replica = *nodes.GetReplica( 1 );
        TByteVector define;
        PutText( define, "0002 00 00 01 00 0701 01 00 01 00 0700" );        // key 1 has index 0, key 0 index 1
        DRN::CDRNDataGridTestAccess::Deliver( replica, 0, DRN::DRN_REPL_KEY_DEFINE, &define[ 0 ], (UInt32) define.size() );
        nodes.Pulse();
        CORE::CVariant value;
        ASSERT_TRUE( 0 == replica.GetKeyIndex( CORE::CVariant( (UInt32) 1 ) ) && 1 == replica.GetKeyIndex( CORE::CVariant( (UInt32) 0 ) ) && 3 == replica.GetKeyCount() );
        for ( UInt32 i=0; i<2; ++i )
            ASSERT_TRUE( DRN::CDRNDataGridTestAccess::GetStoredValue( replica, i, value ) && (Int32) ( 11 - i ) == value.AsInt32() );
        ASSERT_TRUE( replica.GetValue( CORE::CVariant( (UInt32) 0 ), value ) && 10 == value.AsInt32() && replica.GetValue( CORE::CVariant( (UInt32) 1 ), value ) && 11 == value.AsInt32() );
        define.clear();
        PutText( define, "0001 00 00 01 00 0709" );                         // a new key in the place of key 1
        DRN::CDRNDataGridTestAccess::Deliver( replica, 0, DRN::DRN_REPL_KEY_DEFINE, &define[ 0 ], (UInt32) define.size() );
        nodes.Pulse();
        ASSERT_TRUE( !replica.HasKey( CORE::CVariant( (UInt32) 1 ) ) && !replica.HasKey( CORE::CVariant( (UInt32) 9 ) ) && 0 == replica.GetKeyIndex( CORE::CVariant( (UInt32) 9 ) ) && 2 == replica.GetKeyCount() );
        // the highest index that is allowed takes no more slots than are allowed, a higher one none
        define.clear();
        PutText( define, "0003 28 00 01 00 0754 31 00 01 00 0755 f0ffffff0f 00 01 00 0756" );
        DRN::CDRNDataGridTestAccess::Deliver( replica, 0, DRN::DRN_REPL_KEY_DEFINE, &define[ 0 ], (UInt32) define.size() );
        ASSERT_TRUE( 50 == DRN::CDRNDataGridTestAccess::GetSlotCount( replica ) && 49 == replica.GetKeyIndex( CORE::CVariant( (UInt32) 0x55 ) ) );
        ASSERT_TRUE( DRN::CDRNDataGrid::InvalidKeyIndex == replica.GetKeyIndex( CORE::CVariant( (UInt32) 0x56 ) ) );
        replica.RequestResync();
        nodes.PulseFor( 20000 );
        ASSERT_TRUE( replica.GetValue( CORE::CVariant( (UInt32) 1 ), value ) && 11 == value.AsInt32() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What is kept until the snapshot is there has a limit in number and in bytes" )
    try
    {
        for ( UInt32 n=0; n<2; ++n )
        {
            CGridNodes nodes;
            DRN::CDRNDataGrid* grid = nodes.Start( MakeSettings( CORE::DATATABLE_TYPE_INT32 ), 1 );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=0; i<10; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (Int32) i ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            DRN::CDRNDataGrid& replica = *nodes.GetReplica( 1 );
            replica.RequestResync();
            REQUIRE_TRUE( !replica.IsSnapshotComplete() );
            const UInt32 size = 0 == n ? 100000 : 100;
            CORE::CDynamicBuffer buffer;
            for ( UInt32 i=0; i<200; ++i )
            {
                DRN::CDRNWireWriter writer( buffer );
                writer.WriteVarUInt32( DRN::CDRNDataGridTestAccess::GetHighestSequence( replica ) + 1000 + i );
                while ( writer.GetOffset() < size )
                    writer.WriteUInt8( 0 );
                DRN::CDRNDataGridTestAccess::Deliver( replica, 0, DRN::DRN_REPL_GRID_DELTA, buffer.GetConstBufferPtr(), size );
            }
            ASSERT_TRUE( DRN::CDRNDataGridTestAccess::GetBufferedCount( replica ) == ( 0 == n ? 10U : 64U ) );
            ASSERT_TRUE( DRN::CDRNDataGridTestAccess::GetBufferedBytes( replica ) <= 0x100000 );
            grid->SetValue( CORE::CVariant( (UInt32) 4 ), CORE::CVariant( (Int32) 44 ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            ASSERT_TRUE( 0 == DRN::CDRNDataGridTestAccess::GetBufferedCount( replica ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The ranks and the plan of a grid in its configuration" )
    try
    {
        DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_FLOAT32 );
        settings.SetKeyRank( CORE::CVariant( (UInt32) 3 ), 2.5f, 7 );
        settings.SetKeyRank( CORE::CVariant( CORE::CString( "door" ) ), 0.5f );
        CORE::CDataNode node;
        REQUIRE_TRUE( settings.SaveConfig( node ) );
        DRN::CDRNDataGridSettings loaded;
        REQUIRE_TRUE( loaded.LoadConfig( node ) );
        ASSERT_TRUE( CORE::DATATABLE_TYPE_FLOAT32 == loaded.m_valueType && 2 == loaded.m_keyRanks.size() );
        ASSERT_TRUE( 2.5f == loaded.GetKeyRank( CORE::CVariant( (UInt32) 3 ) ).weight && 7 == loaded.GetKeyRank( CORE::CVariant( (UInt32) 3 ) ).group );
        ASSERT_TRUE( 0.5f == loaded.GetKeyRank( CORE::CVariant( CORE::CString( "door" ) ) ).weight && 1.0f == loaded.GetKeyRank( CORE::CVariant( (UInt32) 4 ) ).weight );
        // the types a snapshot names, and tags that name none
        for ( UInt32 tag=0; tag<256; ++tag )
        {
            const CORE::TDataTableLogicalType type = DRN::CDRNGridRunCodec::TagToType( (UInt8) tag );
            ASSERT_TRUE( CORE::DATATABLE_TYPE_UNSUPPORTED == type || tag == DRN::CDRNGridRunCodec::TypeToTag( type ) );
        }
        ASSERT_TRUE( 9 == DRN::CDRNGridRunCodec::TypeToTag( CORE::DATATABLE_TYPE_INT32 ) && 15 == DRN::CDRNGridRunCodec::TypeToTag( CORE::DATATABLE_TYPE_FLOAT32 ) && 0 == DRN::CDRNGridRunCodec::TypeToTag( CORE::DATATABLE_TYPE_UTF8 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Keys of any mix of types are found at both sides" )
    try
    {
        CGridNodes nodes;
        DRN::CDRNDataGrid* grid = nodes.Start( MakeSettings( CORE::DATATABLE_TYPE_INT32 ), 1 );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        GUCEF::vector< CORE::CVariant > keys;
        for ( Int32 i=-20; i<20; ++i )
        {
            keys.push_back( CORE::CVariant( i ) );
            keys.push_back( CORE::CVariant( i + 0.5 ) );
            keys.push_back( CORE::CVariant( CORE::ToString( i ) ) );
            keys.push_back( CORE::CVariant( GUCEF_UINT64MAX - (UInt64) ( i + 20 ) ) );
            keys.push_back( CORE::CVariant( (UInt64) 9007199254740992ULL + (UInt64) ( i + 20 ) ) );
        }
        keys.push_back( CORE::CVariant( true ) );
        keys.push_back( CORE::CVariant( false ) );
        for ( Int64 i=0; i<20; ++i )
        {
            const CORE::CString number = CORE::ToString( i );
            CORE::CVariant key;
            REQUIRE_TRUE( key.SetFromString( GUCEF_DATATYPE_INT64_UINT8_DECIMAL, number + ".01" ) );
            keys.push_back( key );
            REQUIRE_TRUE( key.SetFromString( GUCEF_DATATYPE_INT64T2_FRACTION, CORE::ToString( 3 * i + 1 ) + "/3" ) );
            keys.push_back( key );
            REQUIRE_TRUE( key.SetFromString( GUCEF_DATATYPE_TIMESTAMP_IN_MS_SINCE_UNIX_EPOCH, CORE::ToString( 1000000007 + i ) ) );
            keys.push_back( key );
        }
        for ( UInt32 i=0; i<keys.size(); ++i )
            REQUIRE_TRUE( grid->SetValue( keys[ ( i * 37 ) % keys.size() ], CORE::CVariant( (Int32) ( ( i * 37 ) % keys.size() ) ) ) );
        ASSERT_TRUE( keys.size() == grid->GetKeyCount() );
        REQUIRE_TRUE( nodes.Settle( *grid ) );
        CORE::CVariant value;
        for ( UInt32 i=0; i<keys.size(); ++i )
            ASSERT_TRUE( nodes.GetReplica( 1 )->GetValue( keys[ i ], value ) && (Int32) i == value.AsInt32() );
        // the type of a number does not make it another key
        ASSERT_TRUE( nodes.GetReplica( 1 )->GetKeyIndex( CORE::CVariant( (UInt8) 5 ) ) == grid->GetKeyIndex( CORE::CVariant( 5.0 ) ) );
        ASSERT_TRUE( grid->GetKeyIndex( CORE::CVariant( CORE::TInt64Fraction( 1, 2 ) ) ) == grid->GetKeyIndex( CORE::CVariant( 0.5 ) ) );
        ASSERT_TRUE( grid->GetKeyIndex( CORE::CVariant( true ) ) != grid->GetKeyIndex( CORE::CVariant( (Int32) 1 ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Members of an older and of this minor version in one session: each link has what both of its ends know" )
    try
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            // host, first and second member
            CGridNodes nodes;
            for ( UInt32 i=0; i<3; ++i )
                nodes.minors.push_back( ( 0 == i ? 0 != n % 2 : i == 1 + n / 2 ) ? DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES : DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION );
            DRN::CDRNDataGrid* grid = nodes.Start( MakeSettings( CORE::DATATABLE_TYPE_INT32 ), 2 );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 step=0; step<50; ++step )
            {
                for ( UInt32 i=0; i<40; ++i )
                    REQUIRE_TRUE( grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (Int32) ( step * i ) ) ) );
                nodes.Pulse();
            }
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            for ( UInt32 i=1; i<3; ++i )
            {
                const bool hasFeatures = 0 != n % 2 && i == 1 + n / 2;
                DRN::CDRNDataGrid& replica = *nodes.GetReplica( i );
                ASSERT_TRUE( ( hasFeatures ? AllFeatures : 0 ) == ( AllFeatures & DRN::CDRNDataGridTestAccess::GetLinkFeatures( *grid, nodes.GetSession( i ).GetLocalPeerId() ) ) );
                ASSERT_TRUE( ( hasFeatures ? AllFeatures : 0 ) == ( AllFeatures & DRN::CDRNDataGridTestAccess::GetLinkFeatures( replica, nodes.GetSession( 0 ).GetLocalPeerId() ) ) );
                ASSERT_TRUE( ( hasFeatures ? CORE::DATATABLE_TYPE_INT32 : CORE::DATATABLE_TYPE_UNSUPPORTED ) == DRN::CDRNDataGridTestAccess::GetStoreType( replica ) );
                ASSERT_TRUE( ( hasFeatures ? grid->GetCommitNumber() : 0 ) == replica.GetCommitNumber() );
            }
            ASSERT_TRUE( DRN::DRN_FEATURE_NONE == DRN::CDRNDataGridTestAccess::GetLinkFeatures( *grid, 999 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The host changes between members of an older and of this minor version, and the grid goes on" )
    try
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            CTestDRNLeadershipGroup group( n < 2 ? DRN::DRN_TOPOLOGY_CLIENT_SERVER : DRN::DRN_TOPOLOGY_PEER_TO_PEER, "mixed" );
            for ( UInt32 i=0; i<4; ++i )
            {
                group.nodeSettings.m_protocolMinor = i % 2 == n % 2 ? DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES : DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;
                REQUIRE_TRUE( group.Prepare() && ( 0 == i ? group.Host() : group.Join( i ) ) );
            }
            DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_INT32 );
            settings.m_authority = DRN::DRN_AUTHORITY_HOST;
            REQUIRE_TRUE( GUCEF_NULL != group[ 0 ].CreateGrid( settings ) );
            for ( UInt32 i=1; i<4; ++i )
                group[ i ].Subscribe( GridName );
            for ( UInt32 host=0; host<3; ++host )
            {
                DRN::CDRNDataGrid& grid = *group[ host ].FindGrid( GridName );
                for ( UInt32 step=0; step<10; ++step )
                {
                    for ( UInt32 i=0; i<40; ++i )
                        REQUIRE_TRUE( grid.SetValue( CORE::CVariant( i ), CORE::CVariant( (Int32) ( host * 1000 + step * 10 + i ) ) ) );
                    PumpFor( 1 );
                }
                REQUIRE_TRUE( grid.RemoveKey( CORE::CVariant( host ) ) );
                for ( UInt32 m=host+1; m<4; ++m )
                    REQUIRE_TRUE( IsGridEqual( group, host, m, 40 ) );
                if ( 2 != host )
                {
                    REQUIRE_TRUE( group.TakeAway( host ) );
                    REQUIRE_TRUE( group.driver.ChangeLeader( group[ host + 1 ] ) );
                }
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A value that only some members got before the host went: the members end equal, also when the new host refuses it" )
    try
    {
        for ( UInt32 n=0; n<6; ++n )
        {
            const bool isNewKey = 0 != n % 2;
            const bool isTyped = n < 4;
            const bool isText = n >= 2;
            CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "late", "lossy-udp" );
            group.nodeSettings.m_linkTimeoutMs = 500;
            REQUIRE_TRUE( group.Start( 3 ) );
            DRN::CDRNDataGridSettings settings = MakeSettings( isTyped ? CORE::DATATABLE_TYPE_INT32 : CORE::DATATABLE_TYPE_UNSUPPORTED );
            settings.m_authority = DRN::DRN_AUTHORITY_HOST;
            DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            group[ 1 ].Subscribe( GridName );
            group[ 2 ].Subscribe( GridName );
            grid->SetValue( CORE::CVariant( (UInt32) 0 ), CORE::CVariant( (Int32) 7 ) );
            if ( !isNewKey )
                grid->SetValue( CORE::CVariant( (UInt32) 1 ), CORE::CVariant( (Int32) 7 ) );
            REQUIRE_TRUE( IsGridEqual( group, 0, 1, 2 ) && IsGridEqual( group, 0, 2, 2 ) );
            group.Block( 0, 1, true );
            grid->SetValue( CORE::CVariant( (UInt32) 1 ), isText ? CORE::CVariant( CORE::CString( "text" ) ) : CORE::CVariant( (Int32) 8 ) );
            REQUIRE_TRUE( IsGridEqual( group, 0, 2, 2 ) );
            REQUIRE_TRUE( group.TakeAway( 0 ) );
            REQUIRE_TRUE( group.driver.ChangeLeader( group[ 1 ] ) );
            REQUIRE_TRUE( IsGridEqual( group, 1, 2, 2 ) );
            CORE::CVariant value;
            const bool hasValue = group[ 1 ].FindGrid( GridName )->GetValue( CORE::CVariant( (UInt32) 1 ), value );
            const bool isRefused = isTyped && isText;
            ASSERT_TRUE( hasValue == ( !isRefused || !isNewKey ) );
            ASSERT_TRUE( !hasValue || value.AsString() == ( isRefused ? "7" : isText ? "text" : "8" ) );
            // what was removed there can be written again
            REQUIRE_TRUE( group[ 1 ].FindGrid( GridName )->SetValue( CORE::CVariant( (UInt32) 1 ), CORE::CVariant( (Int32) 9 ) ) );
            REQUIRE_TRUE( IsGridEqual( group, 1, 2, 2 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "An index that another publisher used for a key takes no value before this publisher named its key" )
    try
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            CGridNodes nodes;
            nodes.features = 0 != n % 2 ? AllFeatures : (UInt32) DRN::DRN_FEATURE_NONE;
            nodes.maxGridKeys = 50;
            DRN::CDRNDataGrid* grid = nodes.Start( MakeSettings( CORE::DATATABLE_TYPE_INT32 ), 1 );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=0; i<3; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (Int32) ( 10 + i ) ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            DRN::CDRNDataGrid& replica = *nodes.GetReplica( 1 );
            // key 99 at index 3, or a key that nobody takes there: known from before the snapshot, and not in it
            TByteVector define;
            PutText( define, n < 2 ? "0001 03 00 01 00 0763" : "0001 03 00 01 00 117ff8000000000000" );
            DRN::CDRNDataGridTestAccess::Deliver( replica, 0, DRN::DRN_REPL_KEY_DEFINE, &define[ 0 ], (UInt32) define.size() );
            ASSERT_TRUE( ( n < 2 ? 3U : DRN::CDRNDataGrid::InvalidKeyIndex ) == replica.GetKeyIndex( CORE::CVariant( (UInt32) 99 ) ) );
            replica.RequestResync();
            const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
            while ( !replica.IsSnapshotComplete() && DRN::CDRNClock::NowInMilliseconds() < end )
                nodes.Pulse();
            REQUIRE_TRUE( replica.IsSnapshotComplete() );
            nodes.PulseFor( 2000 );
            // the delta of a new key at index 3 overtakes the definition
            TByteVector delta;
            const UInt32 sequence = DRN::CDRNDataGridTestAccess::GetHighestSequence( replica ) + 1;
            PutNumber( delta, sequence );
            PutText( delta, "00 01 0001 03 09 0e" );
            DRN::CDRNDataGridTestAccess::Deliver( replica, 0, DRN::DRN_REPL_GRID_DELTA, &delta[ 0 ], (UInt32) delta.size() );
            ASSERT_TRUE( !DRN::CDRNDataGridTestAccess::IsNewestTaken( replica, sequence ) );
            nodes.Pulse();
            ASSERT_TRUE( !replica.HasKey( CORE::CVariant( (UInt32) 99 ) ) );
            REQUIRE_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 50 ), CORE::CVariant( (Int32) 7 ) ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            CORE::CVariant value;
            ASSERT_TRUE( 3 == replica.GetKeyIndex( CORE::CVariant( (UInt32) 50 ) ) && replica.GetValue( CORE::CVariant( (UInt32) 50 ), value ) && 7 == value.AsInt32() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A member proposes fractions that have no lowest terms in their type: the host goes on" )
    try
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            CGridNodes nodes;
            DRN::CDRNDataGridSettings settings = MakeSettings( n < 2 ? CORE::DATATABLE_TYPE_UNSUPPORTED : CORE::DATATABLE_TYPE_FLOAT32 );
            settings.m_authority = DRN::DRN_AUTHORITY_HOST;
            DRN::CDRNDataGrid* grid = nodes.Start( settings, 1 );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            grid->SetValue( CORE::CVariant( (UInt32) 1 ), CORE::CVariant( 1.0f ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            UInt32 owner = 0;
            UInt32 item = 0;
            UInt32 size = 0;
            const UInt8* message = DRN::CDRNDataGridTestAccess::GetLastMessage( *grid, size );
            DRN::CDRNWireReader reader( message, size );
            REQUIRE_TRUE( reader.ReadVarUInt32( owner ) && reader.ReadVarUInt32( item ) );
            DRN::CDRNPeerLinkPtr link = nodes.GetSession( 1 ).GetLinkToMember( nodes.GetSession( 0 ).GetLocalPeerId() );
            REQUIRE_TRUE( !link.IsNULL() );

            // the bytes of the proposal, as a member with another program can send them
            CORE::CDynamicBuffer sample;
            DRN::CDRNWireWriter sampleWriter( sample );
            DRN::CDRNVariantCodec::Write( sampleWriter, CORE::CVariant( CORE::TInt64Fraction( 1, 2 ) ) );
            const UInt8 tag = static_cast< const UInt8* >( sample.GetConstBufferPtr() )[ 0 ];
            static const UInt8 types[] = { GUCEF_DATATYPE_INT64_INT32_LE_FRACTION, GUCEF_DATATYPE_INT64T2_LE_FRACTION };
            static const char* const texts[] = { "9223372036854775807/-2147483648", "1/-9223372036854775808" };
            CORE::CDynamicBuffer buffer;
            for ( UInt32 i=0; i<2; ++i )
            {
                DRN::CDRNWireWriter writer( buffer );
                writer.WriteVarUInt32( owner );
                writer.WriteVarUInt32( item );
                writer.WriteVarUInt32( 1000 + i );
                for ( UInt32 part=0; part<2; ++part )
                {
                    if ( part == n % 2 )
                    {
                        writer.WriteUInt8( tag );
                        writer.WriteUInt8( types[ i ] );
                        writer.WriteString( texts[ i ] );
                    }
                    else
                    {
                        DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( (UInt32) 1 ) );
                    }
                }
                REQUIRE_TRUE( link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_PROPOSE, buffer.GetConstBufferPtr(), writer.GetOffset() ) );
            }
            // the lane keeps the order: the host has read the fractions when it has this one
            REQUIRE_TRUE( nodes.GetReplica( 1 )->SetValue( CORE::CVariant( (UInt32) 2 ), CORE::CVariant( 2.0f ) ) );
            const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
            while ( !grid->HasKey( CORE::CVariant( (UInt32) 2 ) ) && DRN::CDRNClock::NowInMilliseconds() < end )
                nodes.Pulse();
            ASSERT_TRUE( grid->HasKey( CORE::CVariant( (UInt32) 2 ) ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What a member may do is asked before its key and its value are read" )
    try
    {
        for ( UInt32 n=0; n<3; ++n )
        {
            CGridNodes nodes;
            DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_UNSUPPORTED );
            settings.m_authority = 0 == n ? DRN::DRN_AUTHORITY_OWNER : DRN::DRN_AUTHORITY_HOST;
            DRN::CDRNDataGrid* grid = nodes.Start( settings, 1 );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            CNoWritePolicy policy;
            if ( 1 == n )
                nodes.GetSession( 0 ).GetNode().SetAccessPolicy( &policy );
            // the value has a tag that there is none of, and so has the key where the key does not matter either
            TByteVector proposal;
            PutNumber( proposal, 55 );
            PutText( proposal, 0 == n ? "ff" : "0701 ff" );
            grid->SetValue( CORE::CVariant( (UInt32) 9 ), CORE::CVariant( (Int32) 9 ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            DRN::CDRNDataGridTestAccess::Deliver( *grid, nodes.GetSession( 1 ).GetLocalPeerId(), DRN::DRN_REPL_GRID_PROPOSE, &proposal[ 0 ], (UInt32) proposal.size() );
            UInt32 size = 0;
            const UInt8* message = DRN::CDRNDataGridTestAccess::GetLastMessage( *grid, size );
            DRN::CDRNWireReader reader( message, size );
            UInt32 number = 0;
            UInt8 accepted = 9;
            CORE::CString reason;
            REQUIRE_TRUE( reader.ReadVarUInt32( number ) && reader.ReadVarUInt32( number ) && reader.ReadVarUInt32( number ) );
            const bool isAnswer = 55 == number && reader.ReadUInt8( accepted ) && reader.ReadVarUInt32( number ) && reader.ReadString( reason );
            ASSERT_TRUE( n < 2 ? isAnswer && 0 == accepted && reason == ( 0 == n ? "only the owner writes the grid" : "not allowed to write" ) : !isAnswer );
            ASSERT_TRUE( 1 == grid->GetKeyCount() );
            nodes.GetSession( 0 ).GetNode().SetAccessPolicy( GUCEF_NULL );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The settings of a key hold for every type of number that names it" )
    try
    {
        DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_UNSUPPORTED );
        settings.m_authority = DRN::DRN_AUTHORITY_HOST;
        settings.m_reliableKeys.push_back( CORE::CVariant( (UInt32) 5 ) );
        settings.SetQuantisation( CORE::CVariant( (UInt32) 5 ), DRN::CDRNQuantisation( 1, 0 ) );
        settings.SetQuantisation( CORE::CVariant( 5.0 ), DRN::CDRNQuantisation( 2, 0 ) );
        settings.SetKeyRank( CORE::CVariant( 0.5 ), 2.0f );
        settings.SetKeyRank( CORE::CVariant( CORE::TInt64Fraction( 1, 2 ) ), 3.0f );
        ASSERT_TRUE( 1 == settings.m_quantisation.size() && 1 == settings.m_keyRanks.size() && 3.0f == settings.GetKeyRank( CORE::CVariant( 0.5f ) ).weight );
        ASSERT_TRUE( settings.IsReliableKey( CORE::CVariant( (Int64) 5 ) ) && !settings.IsReliableKey( CORE::CVariant( CORE::CString( "5" ) ) ) && !settings.IsReliableKey( CORE::CVariant( 5.5 ) ) );
        ASSERT_TRUE( 2 == settings.GetQuantisation( CORE::CVariant( (UInt8) 5 ) ).floatPrecision && settings.GetQuantisation( CORE::CVariant( (UInt32) 6 ) ).IsFull() );
        ASSERT_TRUE( 1.0f == settings.GetKeyRank( CORE::CVariant( true ) ).weight );

        // the member is the first to write the key, and names it as another type of number
        CGridNodes nodes;
        DRN::CDRNDataGrid* grid = nodes.Start( settings, 1 );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        REQUIRE_TRUE( nodes.GetReplica( 1 )->SetValue( CORE::CVariant( (Int32) 5 ), CORE::CVariant( 1.23456f ) ) );
        CORE::CVariant value;
        const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
        while ( !grid->GetValue( CORE::CVariant( (UInt32) 5 ), value ) && DRN::CDRNClock::NowInMilliseconds() < end )
            nodes.Pulse();
        ASSERT_TRUE( value.AsFloat32() > 1.2299f && value.AsFloat32() < 1.2301f );
        ASSERT_TRUE( DRN::CDRNDataGridTestAccess::IsReliableKey( *grid, 0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A floating point grid rounds every number, for the publisher and for members alike" )
    try
    {
        for ( UInt32 n=0; n<2; ++n )
        {
            const bool is32 = 0 == n;
            GUCEF::vector< CORE::CVariant > numbers;
            numbers.push_back( CORE::CVariant( (Int32) 20000000 ) );
            numbers.push_back( CORE::CVariant( (Int32) 20000001 ) );
            numbers.push_back( CORE::CVariant( (Int32) -16777219 ) );
            numbers.push_back( CORE::CVariant( (Int64) 9007199254740993LL ) );
            numbers.push_back( CORE::CVariant( GUCEF_UINT64MAX ) );
            numbers.push_back( CORE::CVariant( GUCEF_INT64MIN ) );
            numbers.push_back( CORE::CVariant( CORE::TInt64Fraction( 1, 3 ) ) );
            CGridNodes nodes;
            nodes.features = AllFeatures;
            DRN::CDRNDataGridSettings settings = MakeSettings( is32 ? CORE::DATATABLE_TYPE_FLOAT32 : CORE::DATATABLE_TYPE_FLOAT64 );
            settings.m_authority = DRN::DRN_AUTHORITY_HOST;
            DRN::CDRNDataGrid* grid = nodes.Start( settings, 1 );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            ASSERT_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 1000 ), CORE::CVariant( (Int32) 16777216 ) ) );
            ASSERT_TRUE( !DRN::CDRNDataGridTestAccess::HasLostPrecision( *grid ) );
            for ( UInt32 i=0; i<numbers.size(); ++i )
            {
                REQUIRE_TRUE( grid->SetValue( CORE::CVariant( i ), numbers[ i ] ) );
                REQUIRE_TRUE( nodes.GetReplica( 1 )->SetValue( CORE::CVariant( 100 + i ), numbers[ i ] ) );
            }
            ASSERT_TRUE( DRN::CDRNDataGridTestAccess::HasLostPrecision( *grid ) );
            const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
            while ( grid->GetKeyCount() < 1 + 2 * numbers.size() && DRN::CDRNClock::NowInMilliseconds() < end )
                nodes.Pulse();
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            CORE::CVariant own;
            CORE::CVariant proposed;
            for ( UInt32 i=0; i<numbers.size(); ++i )
            {
                REQUIRE_TRUE( nodes.GetReplica( 1 )->GetValue( CORE::CVariant( i ), own ) && nodes.GetReplica( 1 )->GetValue( CORE::CVariant( 100 + i ), proposed ) );
                ASSERT_TRUE( DRN::CDRNVariantCodec::IsSame( own, proposed ) && ( is32 ? GUCEF_DATATYPE_FLOAT32 : GUCEF_DATATYPE_FLOAT64 ) == own.GetTypeId() );
                ASSERT_TRUE( is32 ? (Float32) numbers[ i ].AsFloat64() == own.AsFloat32() : numbers[ i ].AsFloat64() == own.AsFloat64() );
            }
            ASSERT_TRUE( settings.m_valueType == DRN::CDRNDataGridTestAccess::GetStoreType( *grid ) && settings.m_valueType == DRN::CDRNDataGridTestAccess::GetStoreType( *nodes.GetReplica( 1 ) ) );

            // the publisher takes any type from here on, and no member hears of the text that made it so
            REQUIRE_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 0 ), CORE::CVariant( CORE::CString( "text" ) ) ) );
            REQUIRE_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 0 ), is32 ? CORE::CVariant( 0.1 ) : CORE::CVariant( (Int64) 9007199254740993LL ) ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            REQUIRE_TRUE( nodes.GetReplica( 1 )->GetValue( CORE::CVariant( (UInt32) 0 ), own ) );
            ASSERT_TRUE( is32 ? 0.1 == own.AsFloat64() : (Int64) 9007199254740993LL == own.AsInt64() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The smallest budgets: reliable and other keys both go on" )
    try
    {
        for ( UInt32 budget=1; budget<10; budget+=2 )
        {
            DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_FLOAT32 );
            settings.m_maxBytesPerTick = budget;
            settings.m_reliableKeys.push_back( CORE::CVariant( (UInt32) 0 ) );
            settings.m_reliableKeys.push_back( CORE::CVariant( (UInt32) 1 ) );
            CGridNodes nodes;
            DRN::CDRNDataGrid* grid = nodes.Start( settings, 1, "mem" );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=0; i<4; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( 0.0f ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            CORE::CVariant value;
            for ( UInt32 step=1; step<=60; ++step )
            {
                for ( UInt32 i=0; i<4; ++i )
                    grid->SetValueByIndex( i, CORE::CVariant( (Float32) step ) );
                nodes.Pulse();
                nodes.Pulse();
            }
            for ( UInt32 i=0; i<4; ++i )
                ASSERT_TRUE( nodes.GetReplica( 1 )->GetValue( CORE::CVariant( i ), value ) && value.AsUInt32() > 40 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A value larger than a datagram arrives once, one larger than a message is refused" )
    try
    {
        for ( UInt32 n=0; n<8; ++n )
        {
            CGridNodes nodes;
            nodes.features = 0 != n % 2 ? AllFeatures : (UInt32) DRN::DRN_FEATURE_NONE;
            nodes.maxMessageSize = 20000;
            nodes.allowPublicItems = n >= 4;
            DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_UNSUPPORTED );
            settings.m_authority = DRN::DRN_AUTHORITY_HOST;
            settings.m_deltaAgainstAck = 0 == ( n / 2 ) % 2;
            settings.m_protection = n < 4 ? DRN::DRN_PROTECTION_CONFIDENTIAL : DRN::DRN_PROTECTION_PUBLIC;
            settings.m_maxBytesPerTick = 3000;
            DRN::CDRNDataGrid* grid = nodes.Start( settings, 1 );
            REQUIRE_TRUE( GUCEF_NULL != grid && settings.m_protection == grid->GetProtectionClass() );
            for ( UInt32 i=0; i<20; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (Int32) i ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            for ( UInt32 size=1000; size<20000; size=size*3/2 )
            {
                const UInt64 before = grid->GetBytesSent();
                REQUIRE_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 7 ), CORE::CVariant( MakeText( size ) ) ) );
                REQUIRE_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 8 ), CORE::CVariant( size ) ) );
                REQUIRE_TRUE( nodes.Settle( *grid ) );
                nodes.PulseFor( 3000 );
                ASSERT_TRUE( grid->GetBytesSent() - before < size + 300 || size < 1500 );
            }
            if ( n < 2 )
            {
                // the member is silent for longer than the wait for an acknowledgement
                REQUIRE_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 7 ), CORE::CVariant( MakeText( 5000 ) ) ) );
                const UInt64 before = grid->GetDeltasSent();
                const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 250;
                while ( DRN::CDRNClock::NowInMilliseconds() < end )
                    nodes.PulseNode( 0 );
                ASSERT_TRUE( before + 1 == grid->GetDeltasSent() );
                REQUIRE_TRUE( nodes.Settle( *grid ) );
            }
            ASSERT_TRUE( DRN::CDRNDataGridTestAccess::HasLargeValue( *grid ) && 0 == nodes.GetReplica( 1 )->GetResyncCount() );

            // no message holds it: the old value stays
            const UInt32 keys = grid->GetKeyCount();
            const UInt64 sent = grid->GetDeltasSent();
            ASSERT_TRUE( !grid->SetValue( CORE::CVariant( (UInt32) 8 ), CORE::CVariant( MakeText( 19990 ) ) ) );
            CORE::CVariant value;
            ASSERT_TRUE( grid->GetValue( CORE::CVariant( (UInt32) 8 ), value ) && value.IsInteger() );
            CORE::CDynamicBuffer buffer;
            DRN::CDRNWireWriter writer( buffer );
            writer.WriteVarUInt32( 77 );
            DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( (UInt32) 500 ) );
            DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( MakeText( 19990 ) ) );
            DRN::CDRNDataGridTestAccess::Deliver( *grid, nodes.GetSession( 1 ).GetLocalPeerId(), DRN::DRN_REPL_GRID_PROPOSE, buffer.GetConstBufferPtr(), writer.GetOffset() );
            nodes.PulseFor( 2000 );
            ASSERT_TRUE( keys == grid->GetKeyCount() && sent == grid->GetDeltasSent() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A grid whose plan is refused is not created, and another one can have its name" )
    try
    {
        CGridNodes nodes;
        DRN::CDRNDataGrid* first = nodes.Start( MakeSettings( CORE::DATATABLE_TYPE_INT32 ), 1 );
        REQUIRE_TRUE( GUCEF_NULL != first );
        DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_INT32 );
        settings.m_name = "other";
        settings.m_plan.m_connection = "nowhere";
        ASSERT_TRUE( GUCEF_NULL == nodes.GetSession( 0 ).CreateGrid( settings ) );
        ASSERT_TRUE( GUCEF_NULL == nodes.GetSession( 0 ).FindGrid( "other" ) );
        settings.m_plan.m_connection = MakeSettings( CORE::DATATABLE_TYPE_INT32 ).m_plan.m_connection;
        settings.m_plan.m_sendClass = DRN::DRN_SENDCLASS_CONTROL;
        ASSERT_TRUE( GUCEF_NULL == nodes.GetSession( 0 ).CreateGrid( settings ) );
        settings.m_plan = MakeSettings( CORE::DATATABLE_TYPE_INT32 ).m_plan;
        DRN::CDRNDataGrid* grid = nodes.GetSession( 0 ).CreateGrid( settings );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        REQUIRE_TRUE( grid->SetValue( CORE::CVariant( (UInt32) 1 ), CORE::CVariant( (Int32) 5 ) ) );
        nodes.GetSession( 1 ).Subscribe( "other" );
        CORE::CVariant value;
        const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
        while ( ( GUCEF_NULL == nodes.GetSession( 1 ).FindGrid( "other" ) || !nodes.GetSession( 1 ).FindGrid( "other" )->GetValue( CORE::CVariant( (UInt32) 1 ), value ) ) && DRN::CDRNClock::NowInMilliseconds() < end )
            nodes.Pulse();
        ASSERT_TRUE( 5 == value.AsInt32() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Damaged and made up messages do no harm, and the grid goes on" )
    try
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            CSimulatedRandom random;
            random.Seed( 77 + n );
            CGridNodes nodes;
            nodes.features = 0 != n % 2 ? AllFeatures : (UInt32) DRN::DRN_FEATURE_NONE;
            nodes.maxGridKeys = 64;
            DRN::CDRNDataGridSettings settings = MakeSettings( CORE::DATATABLE_TYPE_FLOAT32 );
            settings.m_authority = n < 2 ? DRN::DRN_AUTHORITY_HOST : DRN::DRN_AUTHORITY_PROPOSAL_VOTE;
            DRN::CDRNDataGrid* grid = nodes.Start( settings, 2 );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=0; i<40; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (Float32) i ) );
            REQUIRE_TRUE( nodes.Settle( *grid ) );
            CORE::CDynamicBuffer buffer;
            for ( UInt32 round=0; round<20000; ++round )
            {
                DRN::CDRNDataGrid* target = 0 == round % 4 ? grid : nodes.GetReplica( 1 );
                REQUIRE_TRUE( GUCEF_NULL != target );
                UInt32 opcode = 0;
                const UInt32 size = MakeMessage( random, *target, buffer, opcode );
                TByteVector bytes( static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), static_cast< const UInt8* >( buffer.GetConstBufferPtr() ) + size );
                bytes.reserve( 1 );     // its own memory: a sanitizer sees a read behind it
                DRN::CDRNDataGridTestAccess::Deliver( *target, target == grid ? 2 : 0, opcode, bytes.empty() ? GUCEF_NULL : &bytes[ 0 ], size );
                if ( 0 == round % 50 )
                    nodes.Pulse();
                REQUIRE_TRUE( DRN::CDRNDataGridTestAccess::GetSlotCount( *target ) <= 128 );
            }
            // what is left of it goes with the next state
            for ( UInt32 i=0; i<grid->GetKeyIndexCount(); ++i )
                grid->SetValueByIndex( i, CORE::CVariant( (Float32) ( 1000 + i ) ) );
            nodes.GetReplica( 1 )->RequestResync();
            const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
            UInt32 same = 0;
            CORE::CVariant value;
            while ( same < 40 && DRN::CDRNClock::NowInMilliseconds() < end )
            {
                nodes.Pulse();
                same = 0;
                for ( UInt32 i=0; i<40; ++i )
                    if ( nodes.GetReplica( 1 )->GetValue( CORE::CVariant( i ), value ) && 1000 + i == value.AsUInt32() )
                        ++same;
            }
            for ( UInt32 i=0; i<40 && same < 40; ++i )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Grid nodes: after bad messages, case " << n << " key " << i << " index " << grid->GetKeyIndex( CORE::CVariant( i ) ) << " is " <<
                                 ( nodes.GetReplica( 1 )->GetValue( CORE::CVariant( i ), value ) ? value.AsString() : CORE::CString( "missing" ) ) << ", at the origin " << grid->HasKey( CORE::CVariant( i ) ) << ", index at the member " << nodes.GetReplica( 1 )->GetKeyIndex( CORE::CVariant( i ) ) << ", complete " << nodes.GetReplica( 1 )->IsSnapshotComplete() );
            ASSERT_TRUE( 40 == same );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A server with members does not allocate for changed numbers once warm" )
    try
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            CGridLoad load;
            load.memberCount = 4;
            load.keyCount = 1000;
            load.changedPercent = n < 2 ? 100 : 10;
            load.features = 0 != n % 2 ? AllFeatures : (UInt32) DRN::DRN_FEATURE_NONE;
            load.channel = "mem";
            REQUIRE_TRUE( load.Setup() );
            // the frames follow each other without a pause and acknowledgements wait some ms: it takes more of them until all has its size
            REQUIRE_TRUE( load.Run( 3000, 1000, 0, false ) );
            if ( IsAllocationCountingAvailable() )
                ASSERT_TRUE( 0 == load.allocations );
            ASSERT_TRUE( load.Settle( 10000 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_SKIP_IF( !IsAllocationCountingAvailable(), GetAllocationCountingUnavailableReason() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_PERF_TESTCASE( "Performance: server time and bytes per frame of a grid with 10 and 100 subscribers" )
    try
    {
        static const UInt32 members[] = { 10, 100 };
        static const UInt32 keys[] = { 64, 1000, 10000 };
        static const UInt32 percents[] = { 1, 10, 100 };
        static const char* const formats[] = { "format values", "format runs", "plain messages" };
        for ( UInt32 n=0; n<18; ++n )
        {
            for ( UInt32 f=0; f<3; ++f )
            {
                if ( 2 == f && 2 != n % 3 )
                    continue;
                CGridLoad load;
                load.memberCount = members[ n / 9 ];
                load.keyCount = keys[ ( n / 3 ) % 3 ];
                load.changedPercent = percents[ n % 3 ];
                load.features = 1 == f ? DRN::DRN_FEATURE_GRID_RUNS | DRN::DRN_FEATURE_COMMIT_NUMBERS : DRN::DRN_FEATURE_NONE;
                load.isPlainMessage = 2 == f;
                REQUIRE_TRUE( load.Setup() );
                const UInt32 frames = load.memberCount * load.keyCount >= 1000000 ? 60 : 200;
                REQUIRE_TRUE( load.Run( frames, frames, 5000, false ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Grid load: " << load.memberCount << " members, " << load.keyCount << " keys, " << load.changedPercent << " % changed, " << formats[ f ] << ": server "
                                                  << load.serverUsPerFrame << " us per frame, " << load.bytesPerFrame << " bytes per member and frame, " << load.allocations << " allocations" );
                ASSERT_TRUE( load.Settle( 10000 ) );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_PERF_TESTCASE( "Performance: age of the values with loss, and the longest wait of a key under a budget" )
    try
    {
        static const char* const losses[] = { "?delay=30", "?delay=30&loss=0.02", "?delay=30&loss=0.05", "?delay=30&loss=0.2" };
        for ( UInt32 n=0; n<16; ++n )
        {
            CGridLoad load;
            const bool isBudget = n >= 8;
            load.features = 1 == n % 2 ? DRN::DRN_FEATURE_GRID_RUNS | DRN::DRN_FEATURE_COMMIT_NUMBERS : DRN::DRN_FEATURE_NONE;
            load.channel = isBudget ? "udp" : "lossy-udp";
            if ( !isBudget )
                load.channelParams = losses[ n / 2 ];
            else
                load.maxBytesPerTick = 400;
            load.keyCount = isBudget ? ( n < 12 ? 500 : 2000 ) : 200;
            load.changedPercent = isBudget ? ( 0 == ( n / 2 ) % 2 ? 100 : 25 ) : 10;
            load.sendRateHz = 60;
            REQUIRE_TRUE( load.Setup() );
            REQUIRE_TRUE( load.Run( 100, 500, 16667, true ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Grid ages: " << load.keyCount << " keys, " << load.changedPercent << " % changed, " << load.channelParams << ( isBudget ? "400 bytes per tick" : "" )
                                              << ( 0 != load.features ? ", runs" : ", values" ) << ": age " << load.medianAge << " frames, 99 % " << load.highAge << ", longest wait " << load.longestWait
                                              << ", " << load.bytesPerFrame << " bytes per frame" );
            ASSERT_TRUE( load.Settle( 10000 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
