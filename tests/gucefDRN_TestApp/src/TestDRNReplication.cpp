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

#include <algorithm>

#include <string.h>

#include <exception>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDRNTestUtils.h"
#include "TestDRNGroup.h"
#include "TestDRNLossyChannel.h"
#include "TestDRNAllocationCounter.h"
#include "TestDRNReplication.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace DRNTEST;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

typedef GUCEF::vector< CORE::CString > TStringVector;

/*-------------------------------------------------------------------------*/

static UInt64
NowMs( void )
{
    return DRN::CDRNClock::NowInMicroseconds() / 1000;
}

/*-------------------------------------------------------------------------*/

/** A grid as the application of a member sees it: "key=value,..." sorted */
static CORE::CString
DescribeGrid( DRN::CDRNSession& session, const CORE::CString& gridName )
{
    DRN::CDRNDataGrid* grid = session.FindGrid( gridName );
    if ( GUCEF_NULL == grid )
        return gridName + " none";
    GUCEF::vector< CORE::CVariant > keys;
    grid->GetKeys( keys );
    TStringVector entries;
    for ( UInt32 i=0; i<keys.size(); ++i )
    {
        CORE::CVariant value;
        grid->GetValue( keys[ i ], value );
        entries.push_back( keys[ i ].AsString() + "=" + value.AsString() );
    }
    std::sort( entries.begin(), entries.end() );
    CORE::CString result = gridName + " [";
    for ( UInt32 i=0; i<entries.size(); ++i )
        result += ( i > 0 ? "," : "" ) + entries[ i ];
    return result + "]";
}

/*-------------------------------------------------------------------------*/

/**
 *  The grid scenario for a topology: a member publishes an OWNER grid, the host a HOST grid, the others subscribe,
 *  values change and a key goes, a late member joins and catches up, the publisher leaves.
 */
static CORE::CString
RunGridScenario( DRN::TDRNTopology topology, CORE::CString& failedStep, bool ownThread = false )
{
    CGroup group( topology, "grids-" + CORE::UInt32ToString( (UInt32) topology ) );
    group.nodeSettings.m_ownThread = ownThread;
    CORE::CString result;
    do
    {
        if ( !group.Start( 3 ) )
        {
            failedStep = "start";
            break;
        }

        DRN::CDRNDataGridSettings ownerSettings;
        ownerSettings.m_name = "players";
        ownerSettings.m_authority = DRN::DRN_AUTHORITY_OWNER;
        ownerSettings.m_sendRateHz = 0;
        DRN::CDRNDataGrid* players = group[ 1 ].CreateGrid( ownerSettings );
        if ( GUCEF_NULL == players )
        {
            failedStep = "create players";
            break;
        }
        players->SetValue( "hp", CORE::CVariant( (Int32) 100 ) );
        players->SetValue( "name", CORE::CVariant( "two" ) );
        group[ 0 ].Subscribe( "players" );
        group[ 2 ].Subscribe( "players" );

        CGridCondition first;
        first.Expect( group[ 0 ], "players", 2, "hp", CORE::CVariant( (Int32) 100 ) );
        first.Expect( group[ 0 ], "players", 2, "name", CORE::CVariant( "two" ) );
        first.Expect( group[ 2 ], "players", 2, "hp", CORE::CVariant( (Int32) 100 ) );
        first.Expect( group[ 2 ], "players", 2, "name", CORE::CVariant( "two" ) );
        if ( !PumpUntil( first, 10000 ) )
        {
            failedStep = "first values";
            break;
        }

        players->SetValue( "hp", CORE::CVariant( (Int32) 90 ) );
        players->SetValue( "mana", CORE::CVariant( (Int32) 5 ) );
        players->RemoveKey( "name" );
        CGridCondition second;
        for ( UInt32 i=0; i<3; i+=2 )
        {
            second.Expect( group[ i ], "players", 2, "hp", CORE::CVariant( (Int32) 90 ) );
            second.Expect( group[ i ], "players", 2, "mana", CORE::CVariant( (Int32) 5 ) );
            second.ExpectMissing( group[ i ], "players", 2, "name" );
        }
        if ( !PumpUntil( second, 10000 ) )
        {
            failedStep = "changed values";
            break;
        }

        DRN::CDRNDataGridSettings hostSettings;
        hostSettings.m_name = "world";
        hostSettings.m_authority = DRN::DRN_AUTHORITY_HOST;
        DRN::CDRNDataGrid* world = group[ 0 ].CreateGrid( hostSettings );
        if ( GUCEF_NULL == world || GUCEF_NULL != group[ 1 ].CreateGrid( hostSettings ) )
        {
            failedStep = "create world";
            break;
        }
        world->SetValue( "round", CORE::CVariant( (Int32) 1 ) );
        group[ 1 ].Subscribe( "world" );
        group[ 2 ].Subscribe( "world" );

        // a member that joins late catches up
        if ( !group.AddMember() )
        {
            failedStep = "late join";
            break;
        }
        group[ 3 ].Subscribe( "players" );
        group[ 3 ].Subscribe( "world" );
        CGridCondition third;
        for ( UInt32 i=1; i<4; ++i )
            third.Expect( group[ i ], "world", 1, "round", CORE::CVariant( (Int32) 1 ) );
        third.Expect( group[ 3 ], "players", 2, "hp", CORE::CVariant( (Int32) 90 ) );
        third.Expect( group[ 3 ], "players", 2, "mana", CORE::CVariant( (Int32) 5 ) );
        third.ExpectMissing( group[ 3 ], "players", 2, "name" );
        if ( !PumpUntil( third, 10000 ) )
        {
            failedStep = "late member";
            break;
        }

        for ( UInt32 i=0; i<4; ++i )
            result += "member " + CORE::UInt32ToString( group[ i ].GetLocalPeerId() ) + " " + DescribeGrid( group[ i ], "players" ) + " " + DescribeGrid( group[ i ], "world" ) + "\n";

        // the publisher leaves: its grid goes away everywhere
        group[ 1 ].Leave();
        bool gone = false;
        UInt64 start = NowMs();
        while ( !gone && NowMs() - start < 10000 )
        {
            PumpFor( 5 );
            gone = GUCEF_NULL == group[ 0 ].FindGrid( "players" ) && GUCEF_NULL == group[ 2 ].FindGrid( "players" ) && GUCEF_NULL == group[ 3 ].FindGrid( "players" );
        }
        if ( !gone )
        {
            failedStep = "publisher left";
            break;
        }
        result += "after leaving: " + DescribeGrid( group[ 3 ], "players" ) + " " + DescribeGrid( group[ 3 ], "world" ) + "\n";
    }
    while ( false );
    return result;
}

/*-------------------------------------------------------------------------*/

/** Writes a stream entry: its number, a text and a float */
static bool
AppendNumberedEntry( DRN::CDRNDataStream& stream, UInt32 number, const CORE::CString& text )
{
    CORE::CVariantStream& entry = stream.GetWriteStream();
    entry << number << text << (Float32) ( number * 0.5f );
    entry.WriteSegmentEnd();
    if ( stream.CommitEntry() )
        return true;
    entry.Clear();
    return false;
}

/*-------------------------------------------------------------------------*/

/** Reads a stream entry written by AppendNumberedEntry */
static bool
ReadNumberedEntry( DRN::CDRNDataStream& stream, UInt32& number, CORE::CString& text )
{
    CORE::CVariantStream entry;
    if ( !stream.ReadNextEntry( entry ) )
        return false;
    Float32 half = 0;
    entry >> number >> text >> half;
    return entry.IsValid() && half == number * 0.5f;
}

/*-------------------------------------------------------------------------*/

class CEntryCountCondition : public CTestCondition
{
    public:
    DRN::CDRNSession& m_session;
    CORE::CString m_name;
    UInt32 m_count;
    CEntryCountCondition( DRN::CDRNSession& session, const CORE::CString& name, UInt32 count ) : m_session( session ), m_name( name ), m_count( count ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        DRN::CDRNDataStream* stream = m_session.FindStream( m_name );
        return GUCEF_NULL != stream && stream->GetEntryCount() >= m_count;
    }
};

/*-------------------------------------------------------------------------*/

/** Refuses writes of one key */
class CRefusingValidator : public DRN::CIDRNWriteValidator
{
    public:
    virtual bool ValidateWrite( UInt32 /* proposerPeerId */, const DRN::CDRNDataGrid& /* grid */, const CORE::CVariant& key, const CORE::CVariant& /* value */, CORE::CString& refusalReason ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( key.AsString() == "forbidden" )
        {
            refusalReason = "not today";
            return false;
        }
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** Answers incoming bulk transfers the way the test wants and counts how transfers end */
class CBulkRecorder : public CORE::CObserver
{
    public:

    enum TAnswer { ANSWER_MEMORY, ANSWER_FILE, ANSWER_REJECT, ANSWER_NONE };

    TAnswer answer;
    CORE::CString targetPath;
    DRN::CDRNBulkTransfer* incoming;
    UInt32 offers;
    UInt32 completed;
    UInt32 failed;
    UInt32 progress;
    CORE::CString lastFailure;

    CBulkRecorder( void )
        : answer( ANSWER_MEMORY ), targetPath(), incoming( GUCEF_NULL ), offers( 0 ), completed( 0 ), failed( 0 ), progress( 0 ), lastFailure()
    {}

    virtual ~CBulkRecorder() { SignalUpcomingObserverDestruction(); }

    void Watch( DRN::CDRNBulkTransfer* transfer )
    {
        if ( GUCEF_NULL != transfer )
            SubscribeTo( transfer );
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNBulkTransferManager::IncomingTransferEvent == eventid )
        {
            ++offers;
            const DRN::CDRNBulkTransferInfo& info = static_cast< DRN::CDRNBulkTransferEventData* >( eventdata )->GetData();
            incoming = static_cast< DRN::CDRNBulkTransferManager* >( notifier )->GetIncoming( info.m_peerId, info.m_transferId );
            Watch( incoming );
            if ( GUCEF_NULL == incoming )
                return;
            if ( ANSWER_MEMORY == answer )
                incoming->Accept();
            else
            if ( ANSWER_FILE == answer )
                incoming->Accept( targetPath );
            else
            if ( ANSWER_REJECT == answer )
                incoming->Reject( "not wanted" );
        }
        else
        if ( DRN::CDRNBulkTransfer::CompletedEvent == eventid )
            ++completed;
        else
        if ( DRN::CDRNBulkTransfer::FailedEvent == eventid )
        {
            ++failed;
            lastFailure = static_cast< CORE::TCloneableString* >( eventdata )->GetData();
        }
        else
        if ( DRN::CDRNBulkTransfer::ProgressEvent == eventid )
            ++progress;
    }
};

/*-------------------------------------------------------------------------*/

static void
FillPattern( CORE::CDynamicBuffer& buffer, UInt32 size, UInt32 seed )
{
    buffer.SetDataSize( 0 );
    buffer.SetBufferSize( size, false );
    UInt8* bytes = static_cast< UInt8* >( buffer.GetBufferPtr() );
    UInt32 state = seed * 2654435761u + 1;
    for ( UInt32 i=0; i<size; ++i )
    {
        state = state * 1103515245u + 12345u;
        bytes[ i ] = (UInt8) ( state >> 16 );
    }
    buffer.SetDataSize( size );
}

/*-------------------------------------------------------------------------*/

static bool
WriteTestFile( const CORE::CString& path, const CORE::CDynamicBuffer& data, UInt32 size )
{
    CORE::CFileAccess file( path, "wb" );
    if ( !file.Opened() )
        return false;
    bool ok = size == file.Write( data.GetConstBufferPtr(), 1, size );
    file.Close();
    return ok;
}

/*-------------------------------------------------------------------------*/

static bool
ReadTestFile( const CORE::CString& path, CORE::CDynamicBuffer& data )
{
    CORE::CFileAccess file( path, "rb" );
    if ( !file.Opened() )
        return false;
    UInt32 size = (UInt32) file.GetSize();
    data.SetDataSize( 0 );
    data.SetBufferSize( size, false );
    bool ok = size == file.Read( data.GetBufferPtr(), 1, size );
    data.SetDataSize( size );
    file.Close();
    return ok;
}

/*-------------------------------------------------------------------------*/

/** Leaves beside the target what a transfer of 'source' leaves that stopped after the first 'size' bytes of 'arrived' */
static bool
LeavePartial( const CORE::CString& targetPath, const CORE::CDynamicBuffer& source, const CORE::CDynamicBuffer& arrived, UInt32 size )
{
    UInt8 digest[ CORE::CSha256::DigestSize ];
    CORE::CSha256 sha;
    sha.Update( source.GetConstBufferPtr(), source.GetDataSize() );
    sha.Final( digest );
    DRN::CDRNBulkPartialFile partial;
    UInt64 resumeOffset = 0;
    return partial.Open( targetPath, source.GetDataSize(), digest, resumeOffset ) &&
           partial.Write( 0, arrived.GetConstBufferPtr(), size ) && partial.Keep( size );
}

/*-------------------------------------------------------------------------*/

static bool
SameBytes( const CORE::CDynamicBuffer& a, const CORE::CDynamicBuffer& b )
{
    return a.GetDataSize() == b.GetDataSize() && 0 == memcmp( a.GetConstBufferPtr(), b.GetConstBufferPtr(), a.GetDataSize() );
}

static CORE::CString
RepeatText( const CORE::CString& text, UInt32 count )
{
    CORE::CString result;
    for ( UInt32 i=0; i<count; ++i )
        result += text;
    return result;
}

/*-------------------------------------------------------------------------*/

/** Sends a message over the link between two members, as a member that keeps to no rules would */
static bool
SendRaw( DRN::CDRNSession& from, UInt32 toPeerId, UInt8 lane, UInt8 msgClass, UInt32 opcode, const DRN::CDRNWireWriter& writer, const CORE::CDynamicBuffer& payload )
{
    DRN::CDRNPeerLinkPtr link = from.GetLinkToMember( toPeerId );
    return !link.IsNULL() && link->Send( lane, msgClass, opcode, payload.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

static bool
SendRepl( DRN::CDRNSession& from, UInt32 toPeerId, UInt32 opcode, const DRN::CDRNWireWriter& writer, const CORE::CDynamicBuffer& payload )
{
    return SendRaw( from, toPeerId, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_REPL, opcode, writer, payload );
}

/*-------------------------------------------------------------------------*/

/** ITEM_ANNOUNCE of a reliable grid of OWNER authority */
static bool
AnnounceRawGrid( DRN::CDRNSession& from, UInt32 toPeerId, UInt32 ownerPeerId, UInt32 itemId, const CORE::CString& name, Float32 priority = 1.0f, UInt32 capacity = 16 )
{
    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( ownerPeerId );
    writer.WriteVarUInt32( itemId );
    writer.WriteString( name );
    writer.WriteUInt8( DRN::CDRNDataItem::ITEMKIND_GRID );
    writer.WriteUInt8( DRN::DRN_AUTHORITY_OWNER );
    writer.WriteUInt8( 0x01 );
    writer.WriteVarUInt32( 0 );
    writer.WriteVarUInt32( 0 );
    writer.WriteVarUInt32( capacity );
    writer.WriteFloat32( priority );
    return SendRepl( from, toPeerId, DRN::DRN_REPL_ITEM_ANNOUNCE, writer, payload );
}

/*-------------------------------------------------------------------------*/

/** The messages of a publisher that the test plays, for a grid of another member that the host passes on */
class CRawGridPublisher
{
    public:

    CRawGridPublisher( DRN::CDRNSession& host, UInt32 toPeerId, UInt32 ownerPeerId, UInt32 itemId )
        : payload(), writer( payload ), m_host( &host ), m_toPeerId( toPeerId ), m_ownerPeerId( ownerPeerId ), m_itemId( itemId )
    {}

    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer;

    void Begin( void )
    {
        payload.SetDataSize( 0 );
        writer.SetOffset( 0 );
        writer.WriteVarUInt32( m_ownerPeerId );
        writer.WriteVarUInt32( m_itemId );
    }

    bool Send( UInt32 opcode )
    {
        return SendRepl( *m_host, m_toPeerId, opcode, writer, payload );
    }

    bool SendSeq( UInt32 opcode, UInt32 seq )
    {
        Begin();
        writer.WriteVarUInt32( seq );
        return Send( opcode );
    }

    bool DefineKey( UInt32 index, const CORE::CVariant& key )
    {
        Begin();
        writer.WriteUInt16( 1 );
        writer.WriteVarUInt32( index );
        writer.WriteUInt8( 0x01 );
        writer.WriteVarInt32( -1 );
        writer.WriteVarUInt32( 0 );
        DRN::CDRNVariantCodec::Write( writer, key );
        return Send( DRN::DRN_REPL_KEY_DEFINE );
    }

    /** A delta that says it has count values and has valueCount, of the keys from firstIndex on */
    bool SendDelta( UInt32 seq, bool isSnapshot, UInt32 baseSeq, UInt32 firstIndex, UInt16 count, UInt32 valueCount, UInt32 value )
    {
        Begin();
        writer.WriteVarUInt32( seq );
        writer.WriteUInt8( isSnapshot ? 0x03 : 0x01 );
        if ( !isSnapshot )
            writer.WriteVarUInt32( baseSeq );
        writer.WriteVarUInt64( 1000 );
        writer.WriteUInt16( count );
        for ( UInt32 i=0; i<valueCount; ++i )
        {
            writer.WriteVarUInt32( firstIndex + i );
            DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( value ) );
        }
        return Send( DRN::DRN_REPL_GRID_DELTA );
    }

    private:

    DRN::CDRNSession* m_host;
    UInt32 m_toPeerId;
    UInt32 m_ownerPeerId;
    UInt32 m_itemId;
};

/*-------------------------------------------------------------------------*/

/** A resource with the largest size there is, a byte is the lowest one of its offset */
class CEndlessProvider : public DRN::CIDRNResourceProvider
{
    public:

    virtual DRN::TDRNResourceStatus Resolve( const CORE::CString& name, DRN::CDRNResourceInfo& info ) GUCEF_VIRTUAL_OVERRIDE
    {
        info.name = name;
        info.size = GUCEF_UINT64MAX;
        info.modifiedUtcMs = 1;
        info.revision = DRN::CDRNResourceInfo::MakeRevision( info.size, 1 );
        return DRN::DRN_RESSTATUS_OK;
    }

    virtual DRN::TDRNResourceStatus Read( const CORE::CString& /* name */, const DRN::CDRNResourceInfo& resolved, UInt64 offset, UInt32 size, void* destination, UInt32& bytesRead ) GUCEF_VIRTUAL_OVERRIDE
    {
        bytesRead = resolved.size - offset < size ? (UInt32) ( resolved.size - offset ) : size;
        for ( UInt32 i=0; i<bytesRead; ++i )
            static_cast< UInt8* >( destination )[ i ] = (UInt8) ( offset + i );
        return DRN::DRN_RESSTATUS_OK;
    }

    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE { return "endless"; }
};

/*-------------------------------------------------------------------------*/

/** Pairs of nodes on test channels that are cut off from each other, for as long as it lives */
class CBlockedPairs
{
    public:

    ~CBlockedPairs() { CDRNLossyChannel::ClearBlocked(); }

    void Set( UInt16 fromPort, UInt16 toPort, bool isBlocked ) { CDRNLossyChannel::SetBlocked( fromPort, toPort, isBlocked ); }
};

/*-------------------------------------------------------------------------*/

/** BULK OFFER of a member with a name of its own choice */
static bool
OfferRaw( DRN::CDRNSession& from, UInt32 toPeerId, UInt32 transferId, const CORE::CString& name, UInt64 size = 1000 )
{
    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer( payload );
    UInt8 digest[ CORE::CSha256::DigestSize ];
    memset( digest, 7, sizeof( digest ) );
    writer.WriteVarUInt32( from.GetLocalPeerId() );
    writer.WriteVarUInt32( toPeerId );
    writer.WriteVarUInt32( from.GetLocalPeerId() );
    writer.WriteVarUInt32( transferId );
    writer.WriteString( name );
    writer.WriteVarUInt64( size );
    writer.WriteBytes( digest, sizeof( digest ) );
    const UInt32 linkedPeerId = from.GetLinkToMember( toPeerId ).IsNULL() ? from.GetSequencerPeerId() : toPeerId;
    return SendRaw( from, linkedPeerId, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_OFFER, writer, payload );
}

/*-------------------------------------------------------------------------*/

/** Hears the SUBSCRIBE messages for an item that arrive at a node, each names the sequence its snapshot has to start at */
class CSubscribeWatch : public CORE::CObserver
{
    public:

    UInt32 count;
    UInt32 startSeq;

    CSubscribeWatch( DRN::CDRNNode& node, UInt32 itemId ) : CORE::CObserver(), count( 0 ), startSeq( 0 ), m_itemId( itemId )
    {
        DRN::TDRNPeerLinkVector links;
        node.GetLinks( links );
        for ( UInt32 i=0; i<links.size(); ++i )
            SubscribeTo( links[ i ].GetPointerAlways(), DRN::CDRNPeerLink::MessageReceivedEvent );
    }

    virtual ~CSubscribeWatch() { SignalUpcomingObserverDestruction(); }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNPeerLink::MessageReceivedEvent != eventid )
            return;
        const DRN::CDRNLinkMessage& message = static_cast< DRN::CDRNLinkMessageEventData* >( eventdata )->GetData();
        if ( DRN::DRN_MSGCLASS_REPL != message.m_msgClass || DRN::DRN_REPL_SUBSCRIBE != message.m_opcode )
            return;
        DRN::CDRNWireReader reader( message.m_payload );
        UInt32 ownerPeerId = 0;
        UInt32 itemId = 0;
        UInt32 flags = 0;
        UInt32 seq = 0;
        if ( reader.ReadVarUInt32( ownerPeerId ) && reader.ReadVarUInt32( itemId ) && itemId == m_itemId && reader.ReadVarUInt32( flags ) && reader.ReadUInt32( seq ) )
        {
            startSeq = seq;
            ++count;
        }
    }

    private:

    UInt32 m_itemId;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNReplicationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.Replication" );

    GUCEF_TESTFW_TESTCASE( "Grids: CLIENT_SERVER and PEER_TO_PEER give the same values, a late member catches up, a leaving publisher's grid goes" )
    try
    {
        CORE::CString failedCs;
        CORE::CString clientServer = RunGridScenario( DRN::DRN_TOPOLOGY_CLIENT_SERVER, failedCs );
        CORE::CString failedP2p;
        CORE::CString peerToPeer = RunGridScenario( DRN::DRN_TOPOLOGY_PEER_TO_PEER, failedP2p );
        ASSERT_TRUE( failedCs.IsNULLOrEmpty() );
        ASSERT_TRUE( failedP2p.IsNULLOrEmpty() );
        ASSERT_FALSE( clientServer.IsNULLOrEmpty() );
        ASSERT_TRUE( clientServer == peerToPeer );
        ASSERT_TRUE( clientServer.HasSubstr( "member 4 players [hp=90,mana=5] world [round=1]", true ) >= 0 );
        ASSERT_TRUE( clientServer.HasSubstr( "after leaving: players none world [round=1]", true ) >= 0 );
        if ( !failedCs.IsNULLOrEmpty() || !failedP2p.IsNULLOrEmpty() || clientServer != peerToPeer )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Grid scenario, failed step \"" << failedCs << "\" / \"" << failedP2p << "\"\nCLIENT_SERVER:\n" << clientServer << "PEER_TO_PEER:\n" << peerToPeer );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grids: nodes on threads of their own give the application the same values" )
    try
    {
        CORE::CString failedOwn;
        CORE::CString ownThread = RunGridScenario( DRN::DRN_TOPOLOGY_CLIENT_SERVER, failedOwn, true );
        CORE::CString failedPulsed;
        CORE::CString pulsed = RunGridScenario( DRN::DRN_TOPOLOGY_CLIENT_SERVER, failedPulsed, false );
        ASSERT_TRUE( failedOwn.IsNULLOrEmpty() && failedPulsed.IsNULLOrEmpty() );
        ASSERT_FALSE( ownThread.IsNULLOrEmpty() );
        ASSERT_TRUE( ownThread == pulsed );
        if ( !failedOwn.IsNULLOrEmpty() || ownThread != pulsed )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Grid scenario on own threads, failed step \"" << failedOwn << "\"\nOWN THREAD:\n" << ownThread << "PULSED:\n" << pulsed );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grids: 1000 updates of one key over a lossy channel arrive as the newest value, with fewer sends than updates" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "lossy-grid", "lossy-udp", "?loss=0.2&reorder=0.1&dup=0.05" );
        REQUIRE_TRUE( group.Start( 2 ) );

        DRN::CDRNDataGridSettings settings;
        settings.m_name = "counter";
        settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
        settings.m_sendRateHz = 30;
        DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        grid->SetValue( "v", CORE::CVariant( (UInt32) 0 ) );
        group[ 1 ].Subscribe( "counter" );
        CGridCondition subscribed;
        subscribed.Expect( group[ 1 ], "counter", 1, "v", CORE::CVariant( (UInt32) 0 ) );
        REQUIRE_TRUE( PumpUntil( subscribed, 15000 ) );

        UInt32 index = grid->GetKeyIndex( "v" );
        UInt64 deltasBefore = grid->GetDeltasSent();
        for ( UInt32 i=1; i<=1000; ++i )
        {
            grid->SetValueByIndex( index, CORE::CVariant( i ) );
            PumpFor( 1 );
        }
        CGridCondition newest;
        newest.Expect( group[ 1 ], "counter", 1, "v", CORE::CVariant( (UInt32) 1000 ) );
        ASSERT_TRUE( PumpUntil( newest, 15000 ) );
        UInt64 deltas = grid->GetDeltasSent() - deltasBefore;
        ASSERT_TRUE( deltas > 0 && deltas < 1000 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Lossy grid: 1000 updates went out in " << deltas << " deltas" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Grids: 64 players at 60 Hz stay within the byte budget and the subscriber gets the final positions" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "arena", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );

        const UInt32 playerCount = 64;
        const UInt32 budget = 1200;
        DRN::CDRNDataGridSettings settings;
        settings.m_name = "positions";
        settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
        settings.m_sendRateHz = 60;
        settings.m_capacity = playerCount * 3;
        settings.m_maxBytesPerTick = budget;
        settings.m_maxBytesPerSecond = 60 * budget;
        settings.m_defaultQuantisation = DRN::CDRNQuantisation( 2, 0 );
        DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        GUCEF::vector< UInt32 > indices;
        for ( UInt32 i=0; i<playerCount*3; ++i )
            indices.push_back( grid->GetOrAddKeyIndex( CORE::CVariant( i ) ) );
        group[ 1 ].Subscribe( "positions" );
        CGridCondition subscribed;
        subscribed.ExpectMissing( group[ 1 ], "positions", 1, CORE::CVariant( (UInt32) 0 ) );
        REQUIRE_TRUE( PumpUntil( subscribed, 10000 ) );

        UInt64 bytesBefore = grid->GetBytesSent();
        UInt64 start = NowMs();
        UInt32 frame = 0;
        while ( NowMs() - start < 2000 )
        {
            ++frame;
            for ( UInt32 i=0; i<playerCount*3; ++i )
                grid->SetValueByIndex( indices[ i ], CORE::CVariant( (Float32) ( i + frame * 0.01f ) ) );
            UInt64 frameStart = NowMs();
            while ( NowMs() - frameStart < 16 )
                PumpFor( 1 );
        }
        UInt64 elapsed = NowMs() - start;
        UInt64 bytes = grid->GetBytesSent() - bytesBefore;
        // a tenth of a second may be saved up, and the last message may go over
        UInt64 allowed = elapsed * 60 * budget / 1000 + 6 * budget + budget;
        ASSERT_TRUE( bytes > 0 && bytes <= allowed );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "64 players at 60 Hz: " << frame << " frames in " << elapsed << " ms, " << bytes << " bytes (" << ( bytes * 1000 / ( elapsed > 0 ? elapsed : 1 ) ) << " bytes/s), allowed " << allowed );

        // the newest positions arrive once the writes stop
        DRN::CDRNDataGrid* replica = group[ 1 ].FindGrid( "positions" );
        REQUIRE_TRUE( GUCEF_NULL != replica );
        bool converged = false;
        UInt64 waitStart = NowMs();
        while ( !converged && NowMs() - waitStart < 5000 )
        {
            PumpFor( 10 );
            converged = true;
            for ( UInt32 i=0; i<playerCount*3 && converged; ++i )
            {
                CORE::CVariant value;
                Float32 expected = (Float32) ( i + frame * 0.01f );
                converged = replica->GetValue( CORE::CVariant( i ), value ) && value.AsFloat32() > expected - 0.006f && value.AsFloat32() < expected + 0.006f;
            }
        }
        ASSERT_TRUE( converged );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Grids: A budget that takes several passes costs no updates, and every key gets its turn when it is too small" )
    try
    {
        // 192 keys need three passes, which fit between two updates; 2000 keys need far more than there is time for
        const UInt32 keyCounts[] = { 192, 2000 };
        for ( UInt32 part=0; part<2; ++part )
        {
            CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "passes", "udp" );
            REQUIRE_TRUE( group.Start( 2 ) );
            const UInt32 keyCount = keyCounts[ part ];
            DRN::CDRNDataGridSettings settings;
            settings.m_name = "passes";
            settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
            settings.m_sendRateHz = 60;
            settings.m_capacity = keyCount;
            settings.m_maxBytesPerTick = 400;
            DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            GUCEF::vector< UInt32 > indices;
            for ( UInt32 i=0; i<keyCount; ++i )
            {
                indices.push_back( grid->GetOrAddKeyIndex( CORE::CVariant( i ) ) );
                grid->SetValueByIndex( indices[ i ], CORE::CVariant( (UInt32) 1 ) );
            }
            group[ 1 ].Subscribe( "passes" );
            CGridCondition subscribed;
            subscribed.Expect( group[ 1 ], "passes", 1, CORE::CVariant( keyCount - 1 ), CORE::CVariant( (UInt32) 1 ) );
            REQUIRE_TRUE( PumpUntil( subscribed, 10000 ) );
            DRN::CDRNDataGrid* replica = group[ 1 ].FindGrid( "passes" );
            REQUIRE_TRUE( GUCEF_NULL != replica );

            // What is counted does not depend on how much time the machine gives the test: in how many turns the keys
            // came, and of the time only the best case, which a machine that is busy for a while does not change
            GUCEF::vector< UInt32 > last( keyCount, 1 );
            UInt32 frame = 100000;
            if ( 0 == part )
            {
                // every change arrives whole before the next one is made. The passes follow each other: when each of them
                // waited for the next update (60 per second), the last keys would always be two of those behind
                const UInt64 updateInterval = 1000000 / 60;
                UInt64 shortest = 0;
                UInt64 shortestPeriod = 0;  // from one change that arrived whole to the next one
                UInt64 lastWhole = 0;
                for ( UInt32 n=0; n<100; ++n )
                {
                    ++frame;
                    for ( UInt32 i=0; i<keyCount; ++i )
                        grid->SetValueByIndex( indices[ i ], CORE::CVariant( frame ) );
                    UInt32 arrived = 0;
                    UInt64 first = 0;
                    const UInt64 start = NowMs();
                    while ( arrived < keyCount && NowMs() - start < 20000 )
                    {
                        PumpFor( 1 );
                        for ( UInt32 i=0; i<keyCount; ++i )
                        {
                            CORE::CVariant value;
                            if ( last[ i ] == frame || !replica->GetValueByIndex( indices[ i ], value ) || value.AsUInt32() != frame )
                                continue;
                            last[ i ] = frame;
                            if ( 1 == ++arrived )
                                first = DRN::CDRNClock::NowInMicroseconds();
                        }
                    }
                    REQUIRE_TRUE( arrived == keyCount );
                    const UInt64 whole = DRN::CDRNClock::NowInMicroseconds();
                    const UInt64 spread = whole - first;
                    if ( 0 == n || spread < shortest )
                        shortest = spread;
                    if ( 1 == n || ( n > 1 && whole - lastWhole < shortestPeriod ) )
                        shortestPeriod = whole - lastWhole;
                    lastWhole = whole;
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, keyCount << " keys, 400 bytes per tick: at best the last key arrives " << shortest << " us after the first one, and a change " << shortestPeriod << " us after the one before" );
                ASSERT_TRUE( shortest < updateInterval );
                ASSERT_TRUE( shortestPeriod <= 1000000 / 50 );  // the changes go out at the rate of the grid, not slower
                continue;
            }

            GUCEF::vector< UInt32 > updates( keyCount, 0 );
            GUCEF::vector< UInt64 > lastTurn( keyCount, 0 );
            UInt64 turn = 0;            // updates of all keys so far
            UInt64 longestWait = 0;     // of a key between two of its updates, in updates of all keys
            UInt32 fewest = 0;
            const UInt64 start = NowMs();
            while ( fewest < 4 && NowMs() - start < 60000 )
            {
                ++frame;
                for ( UInt32 i=0; i<keyCount; ++i )
                    grid->SetValueByIndex( indices[ i ], CORE::CVariant( frame ) );
                for ( UInt32 p=0; p<16; ++p )
                {
                    PumpFor( 1 );
                    for ( UInt32 i=0; i<keyCount; ++i )
                    {
                        CORE::CVariant value;
                        if ( !replica->GetValueByIndex( indices[ i ], value ) || value.AsUInt32() == last[ i ] )
                            continue;
                        last[ i ] = value.AsUInt32();
                        ++updates[ i ];
                        ++turn;
                        if ( 0 != lastTurn[ i ] && turn - lastTurn[ i ] > longestWait )
                            longestWait = turn - lastTurn[ i ];
                        lastTurn[ i ] = turn;
                    }
                }
                fewest = GUCEF_UINT32MAX;
                for ( UInt32 i=0; i<keyCount; ++i )
                    fewest = updates[ i ] < fewest ? updates[ i ] : fewest;
            }
            UInt32 most = 0;
            for ( UInt32 i=0; i<keyCount; ++i )
                most = updates[ i ] > most ? updates[ i ] : most;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, keyCount << " keys, 400 bytes per tick: updates per key " << fewest << " to " << most << ", longest wait " << longestWait << " updates of any key" );
            ASSERT_TRUE( fewest >= 4 && most <= fewest + 2 );
            ASSERT_TRUE( longestWait * 2 <= (UInt64) keyCount * 3 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grids: One change of 30000 keys over a path that loses nothing is sent once" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "wide", "lossy-tcp", "?reorder=0.000000001&delay=20" );
        REQUIRE_TRUE( group.Start( 2 ) );
        const UInt32 keyCount = 30000;
        DRN::CDRNDataGridSettings settings;
        settings.m_name = "wide";
        settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
        settings.m_capacity = keyCount;
        DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        for ( UInt32 i=0; i<keyCount; ++i )
            grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (UInt32) 1 ) );
        group[ 1 ].Subscribe( "wide" );
        CGridCondition subscribed;
        subscribed.Expect( group[ 1 ], "wide", 1, CORE::CVariant( keyCount - 1 ), CORE::CVariant( (UInt32) 1 ) );
        REQUIRE_TRUE( PumpUntil( subscribed, 20000 ) );
        PumpFor( 200 );

        // without a budget the first pass carries every key
        UInt64 before = grid->GetBytesSent();
        for ( UInt32 i=0; i<keyCount; ++i )
            grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (UInt32) 777777 ) );
        UInt64 start = NowMs();
        while ( grid->GetBytesSent() == before && NowMs() - start < 5000 )
            PumpFor( 1 );
        UInt64 onePass = grid->GetBytesSent() - before;
        PumpFor( 1500 );
        UInt64 all = grid->GetBytesSent() - before;
        DRN::CDRNDataGrid* replica = group[ 1 ].FindGrid( "wide" );
        REQUIRE_TRUE( GUCEF_NULL != replica );
        UInt32 arrived = 0;
        for ( UInt32 i=0; i<keyCount; ++i )
        {
            CORE::CVariant value;
            if ( replica->GetValue( CORE::CVariant( i ), value ) && 777777 == value.AsUInt32() )
                ++arrived;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "One change of " << keyCount << " keys: " << onePass << " bytes in the first pass, " << all << " in all, " << arrived << " arrived" );
        ASSERT_TRUE( keyCount == arrived );
        ASSERT_TRUE( onePass > keyCount * 4 && all * 10 <= onePass * 11 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Grids: A limit of bytes per second, of a grid or of a link, is used and kept, and the newest values arrive" )
    try
    {
        for ( UInt32 part=0; part<2; ++part )
        {
            CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "bandwidth", "udp" );
            const UInt32 limit = 40000;
            const UInt32 keyCount = 1000;
            DRN::CDRNDataGridSettings settings;
            settings.m_name = "bandwidth";
            settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
            settings.m_sendRateHz = 60;
            settings.m_capacity = keyCount;
            if ( 0 == part )
                settings.m_maxBytesPerSecond = limit;
            else
                group.sessionSettings.m_maxBytesPerSecondPerLink = limit;
            REQUIRE_TRUE( group.Start( 2 ) );
            DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=0; i<keyCount; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (UInt32) 1 ) );
            group[ 1 ].Subscribe( "bandwidth" );
            CGridCondition subscribed;
            subscribed.Expect( group[ 1 ], "bandwidth", 1, CORE::CVariant( keyCount - 1 ), CORE::CVariant( (UInt32) 1 ) );
            REQUIRE_TRUE( PumpUntil( subscribed, 10000 ) );
            PumpFor( 300 );

            UInt64 bytesBefore = grid->GetBytesSent();
            UInt64 deltasBefore = grid->GetDeltasSent();
            UInt64 start = NowMs();
            UInt32 frame = 100000;
            while ( NowMs() - start < 2000 )
            {
                ++frame;
                for ( UInt32 i=0; i<keyCount; ++i )
                    grid->SetValue( CORE::CVariant( i ), CORE::CVariant( frame ) );
                PumpFor( 16 );
            }
            UInt64 elapsed = NowMs() - start;
            UInt64 bytes = grid->GetBytesSent() - bytesBefore;
            UInt64 deltas = grid->GetDeltasSent() - deltasBefore;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Limit of " << limit << " bytes per second of a " << ( 0 == part ? "grid" : "link" ) << ": " << bytes << " bytes in " << elapsed << " ms, " << deltas << " deltas" );
            ASSERT_TRUE( bytes <= limit * elapsed / 1000 + limit / 10 + 1500 );
            ASSERT_TRUE( bytes * 10 >= limit * elapsed / 1000 * 9 );
            ASSERT_TRUE( deltas > 0 && bytes / deltas > 800 );      // whole messages, not tiny ones
            CGridCondition newest;
            for ( UInt32 i=0; i<keyCount; i+=37 )
                newest.Expect( group[ 1 ], "bandwidth", 1, CORE::CVariant( i ), CORE::CVariant( frame ) );
            ASSERT_TRUE( PumpUntil( newest, 5000 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grids: Reliable keys that use up the whole budget do not keep the others from being sent" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "turns", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        const UInt32 keyCount = 1000;     // far more than fits between two frames
        DRN::CDRNDataGridSettings settings;
        settings.m_name = "turns";
        settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
        settings.m_sendRateHz = 0;
        settings.m_capacity = keyCount + 1;
        settings.m_maxBytesPerTick = 300;
        for ( UInt32 i=0; i<keyCount; ++i )
            settings.m_reliableKeys.push_back( CORE::CVariant( i ) );
        DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        for ( UInt32 i=0; i<=keyCount; ++i )
            grid->SetValue( CORE::CVariant( i ), CORE::CVariant( (UInt32) 1 ) );
        group[ 1 ].Subscribe( "turns" );
        CGridCondition subscribed;
        subscribed.Expect( group[ 1 ], "turns", 1, CORE::CVariant( keyCount ), CORE::CVariant( (UInt32) 1 ) );
        REQUIRE_TRUE( PumpUntil( subscribed, 10000 ) );
        DRN::CDRNDataGrid* replica = group[ 1 ].FindGrid( "turns" );
        REQUIRE_TRUE( GUCEF_NULL != replica );

        UInt32 frame = 1;
        UInt32 updates = 0;
        UInt32 last = 1;
        while ( frame <= 40 )       // frames, not time: a slow machine makes few of them per second
        {
            ++frame;
            for ( UInt32 i=0; i<=keyCount; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( frame ) );
            PumpFor( 5 );
            CORE::CVariant value;
            if ( replica->GetValue( CORE::CVariant( keyCount ), value ) && value.AsUInt32() != last )
            {
                last = value.AsUInt32();
                ++updates;
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "The one key that is not reliable got " << updates << " updates in " << ( frame - 1 ) << " frames" );
        ASSERT_TRUE( updates * 4 >= frame - 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grids: On loopback a change reaches the subscriber within a tick plus transport" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "latency", "udp" );
        group.nodeSettings.m_pulseIntervalMs = 5;
        REQUIRE_TRUE( group.Start( 2 ) );

        DRN::CDRNDataGridSettings settings;
        settings.m_name = "ping";
        settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
        settings.m_sendRateHz = 0;
        DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        grid->SetValue( "t", CORE::CVariant( (UInt32) 0 ) );
        group[ 1 ].Subscribe( "ping" );
        CGridCondition subscribed;
        subscribed.Expect( group[ 1 ], "ping", 1, "t", CORE::CVariant( (UInt32) 0 ) );
        REQUIRE_TRUE( PumpUntil( subscribed, 10000 ) );
        DRN::CDRNDataGrid* replica = group[ 1 ].FindGrid( "ping" );

        CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        GUCEF::vector< UInt64 > samples;
        for ( UInt32 i=1; i<=21; ++i )
        {
            UInt64 sent = DRN::CDRNClock::NowInMicroseconds();
            grid->SetValue( "t", CORE::CVariant( i ) );
            CORE::CVariant value;
            while ( DRN::CDRNClock::NowInMicroseconds() - sent < 1000000 )
            {
                pulseGenerator->ForceDirectPulse();
                if ( replica->GetValue( "t", value ) && value.AsUInt32() == i )
                    break;
                MT::ThreadDelay( 0 );
            }
            samples.push_back( DRN::CDRNClock::NowInMicroseconds() - sent );
            PumpFor( 3 );
        }
        std::sort( samples.begin(), samples.end() );
        UInt64 median = samples[ samples.size() / 2 ];
        // a tick to send, transport, at most a tick to the end of the receiving tick
        ASSERT_TRUE( median <= 2 * 5000 + 5000 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Grid change to subscriber on loopback: median " << median << " us, best " << samples.front() << " us, worst " << samples.back() << " us" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grids: Writing, sending, receiving and handing over numeric values does not allocate" )
    try
    {
        // in-process channels: the measurement covers DRN and the GUCEF event system, not a socket layer
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "no-alloc", "mem" );
        REQUIRE_TRUE( group.Start( 2 ) );

        DRN::CDRNDataGridSettings settings;
        settings.m_name = "hot";
        settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
        settings.m_sendRateHz = 0;
        settings.m_defaultQuantisation = DRN::CDRNQuantisation( 3, 0 );
        DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        GUCEF::vector< UInt32 > indices;
        for ( UInt32 i=0; i<16; ++i )
        {
            indices.push_back( grid->GetOrAddKeyIndex( CORE::CVariant( i ) ) );
            grid->SetValueByIndex( indices.back(), CORE::CVariant( (Float32) 0 ) );
        }
        group[ 1 ].Subscribe( "hot" );
        CGridCondition subscribed;
        subscribed.Expect( group[ 1 ], "hot", 1, CORE::CVariant( (UInt32) 15 ), CORE::CVariant( (Float32) 0 ) );
        REQUIRE_TRUE( PumpUntil( subscribed, 10000 ) );
        DRN::CDRNDataGrid* replica = group[ 1 ].FindGrid( "hot" );
        replica->SetNotifyMode( DRN::DRN_NOTIFY_PER_PACKET );
        CItemRecorder recorder;
        recorder.SubscribeTo( replica );

        CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        UInt32 allocations = 0;
        for ( UInt32 round=0; round<2; ++round )
        {
            // the first round warms up: buffers, queues and vectors grow to their size
            if ( 1 == round )
                StartAllocationCounting();
            for ( UInt32 frame=1; frame<=200; ++frame )
            {
                for ( UInt32 i=0; i<16; ++i )
                    grid->SetValueByIndex( indices[ i ], CORE::CVariant( (Float32) ( frame + i * 0.5f ) ) );
                for ( UInt32 p=0; p<3; ++p )
                {
                    pulseGenerator->ForceDirectPulse();
                    MT::ThreadDelay( 1 );
                }
            }
            if ( 1 == round )
                allocations = StopAllocationCounting();
        }
        ASSERT_TRUE( recorder.updates > 100 );
        if ( IsAllocationCountingAvailable() )
        {
            ASSERT_TRUE( 0 == allocations );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Grid hot path: " << allocations << " allocations in 200 frames, " << recorder.updates << " updates handed over" );
            if ( 0 != allocations )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Grid hot path allocations:\n" << GetCountedAllocationStacks() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    // the values were still handed over, only the allocation count could not be checked
    GUCEF_TESTFW_SKIP_IF( !IsAllocationCountingAvailable(), GetAllocationCountingUnavailableReason() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grids: The data node dump restores the values, settings round trip through a data node" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "dump", "tcp" );
        REQUIRE_TRUE( group.Start( 1 ) );

        DRN::CDRNDataGridSettings settings;
        settings.m_name = "source";
        settings.m_authority = DRN::DRN_AUTHORITY_PROPOSAL_VOTE;
        settings.m_reliable = true;
        settings.m_reliableKeys.push_back( CORE::CVariant( "score" ) );
        settings.m_sendRateHz = 33;
        settings.m_maxBytesPerTick = 777;
        settings.m_maxBytesPerSecond = 55555;
        settings.m_deltaAgainstAck = false;
        settings.m_capacity = 12;
        settings.m_notify = DRN::DRN_NOTIFY_POLL;
        settings.m_priority = 2.5f;
        settings.m_snapshotOnSubscribe = false;
        settings.SetQuantisation( CORE::CVariant( "x" ), DRN::CDRNQuantisation( 2, 0 ) );
        settings.m_votePolicy.rule = DRN::CDRNVotePolicy::VOTERULE_QUORUM;
        settings.m_votePolicy.quorumFraction = 0.75f;
        settings.m_votePolicy.timeoutMs = 1234;
        settings.m_votePolicy.proposerVoteCounts = true;

        CORE::CDataNode settingsNode;
        ASSERT_TRUE( settings.SaveConfig( settingsNode ) );
        DRN::CDRNDataGridSettings loaded;
        ASSERT_TRUE( loaded.LoadConfig( settingsNode ) );
        ASSERT_TRUE( loaded.m_name == "source" && loaded.m_authority == DRN::DRN_AUTHORITY_PROPOSAL_VOTE && loaded.m_reliable );
        ASSERT_TRUE( loaded.IsReliableKey( CORE::CVariant( "score" ) ) && !loaded.IsReliableKey( CORE::CVariant( "x" ) ) );
        ASSERT_TRUE( loaded.m_sendRateHz == 33 && loaded.m_maxBytesPerTick == 777 && loaded.m_maxBytesPerSecond == 55555 && !loaded.m_deltaAgainstAck && loaded.m_capacity == 12 );
        ASSERT_TRUE( loaded.m_notify == DRN::DRN_NOTIFY_POLL && loaded.m_priority == 2.5f && !loaded.m_snapshotOnSubscribe );
        ASSERT_TRUE( 2 == loaded.GetQuantisation( CORE::CVariant( "x" ) ).floatPrecision && -1 == loaded.GetQuantisation( CORE::CVariant( "y" ) ).floatPrecision );
        ASSERT_TRUE( loaded.m_votePolicy.rule == DRN::CDRNVotePolicy::VOTERULE_QUORUM && loaded.m_votePolicy.quorumFraction == 0.75f );
        ASSERT_TRUE( loaded.m_votePolicy.timeoutMs == 1234 && loaded.m_votePolicy.proposerVoteCounts );

        DRN::CDRNDataStreamSettings streamSettings;
        streamSettings.name = "log";
        streamSettings.backlogLimit = 17;
        streamSettings.retainedHistory = 9;
        streamSettings.priority = 0.5f;
        streamSettings.notify = DRN::DRN_NOTIFY_PER_CHANGE;
        CORE::CDataNode streamNode;
        ASSERT_TRUE( streamSettings.SaveConfig( streamNode ) );
        DRN::CDRNDataStreamSettings streamLoaded;
        ASSERT_TRUE( streamLoaded.LoadConfig( streamNode ) );
        ASSERT_TRUE( streamLoaded.name == "log" && streamLoaded.backlogLimit == 17 && streamLoaded.retainedHistory == 9 );
        ASSERT_TRUE( streamLoaded.priority == 0.5f && streamLoaded.notify == DRN::DRN_NOTIFY_PER_CHANGE );

        // the grid's dump
        DRN::CDRNDataGridSettings sourceSettings;
        sourceSettings.m_name = "source";
        DRN::CDRNDataGrid* source = group[ 0 ].CreateGrid( sourceSettings );
        REQUIRE_TRUE( GUCEF_NULL != source );
        source->SetValue( "name", CORE::CVariant( "arena" ) );
        source->SetValue( CORE::CVariant( (Int32) 7 ), CORE::CVariant( (Float64) 2.25 ) );
        source->SetValue( "gone", CORE::CVariant( (Int32) 1 ) );
        source->RemoveKey( "gone" );
        source->SetValue( "name", CORE::CVariant( "arena 2" ) );
        CORE::CDataNode dump;
        CORE::CDataNodeSerializableSettings serializeSettings;
        ASSERT_TRUE( source->Serialize( dump, serializeSettings ) );
        ASSERT_TRUE( GUCEF_NULL != dump.FindChild( "keys" ) && 3 == dump.FindChild( "keys" )->FindChildrenOfType( "entry" ).size() );
        ASSERT_TRUE( 2 == source->GetRevision( source->GetKeyIndex( "name" ) ) );

        DRN::CDRNDataGridSettings copySettings;
        copySettings.m_name = "copy";
        DRN::CDRNDataGrid* copy = group[ 0 ].CreateGrid( copySettings );
        REQUIRE_TRUE( GUCEF_NULL != copy );
        ASSERT_TRUE( copy->Deserialize( dump, serializeSettings ) );
        CORE::CVariant value;
        ASSERT_TRUE( copy->GetValue( "name", value ) && value.AsString() == "arena 2" );
        ASSERT_TRUE( copy->GetValue( CORE::CVariant( (Int32) 7 ), value ) && value.AsFloat64() == 2.25 );
        ASSERT_FALSE( copy->HasKey( "gone" ) );
        ASSERT_TRUE( 2 == copy->GetKeyCount() );

        // the stream's dump
        DRN::CDRNDataStreamSettings logSettings;
        logSettings.name = "log";
        logSettings.retainedHistory = 4;
        DRN::CDRNDataStream* log = group[ 0 ].CreateStream( logSettings );
        REQUIRE_TRUE( GUCEF_NULL != log );
        for ( UInt32 i=0; i<6; ++i )
            ASSERT_TRUE( AppendNumberedEntry( *log, i, "line" ) );
        PumpFor( 20 );
        CORE::CDataNode logDump;
        ASSERT_TRUE( log->Serialize( logDump, serializeSettings ) );
        ASSERT_TRUE( GUCEF_NULL != logDump.FindChild( "entries" ) && 4 == logDump.FindChild( "entries" )->FindChildrenOfType( "entry" ).size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Streams: Multi-variant entries arrive in order and counted, retained history reaches a late subscriber, the backlog limit holds the sender back" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "streams", "udp" );
        REQUIRE_TRUE( group.Start( 3 ) );

        DRN::CDRNDataStreamSettings settings;
        settings.name = "chat";
        settings.retainedHistory = 5;
        settings.backlogLimit = 8;
        DRN::CDRNDataStream* chat = group[ 1 ].CreateStream( settings );
        REQUIRE_TRUE( GUCEF_NULL != chat );
        for ( UInt32 i=0; i<10; ++i )
            ASSERT_TRUE( AppendNumberedEntry( *chat, i, "old" ) );

        // a late subscriber, through the server: the last 5
        group[ 2 ].Subscribe( "chat" );
        CEntryCountCondition history( group[ 2 ], "chat", 5 );
        REQUIRE_TRUE( PumpUntil( history, 10000 ) );
        DRN::CDRNDataStream* received = group[ 2 ].FindStream( "chat" );
        REQUIRE_TRUE( GUCEF_NULL != received );
        CItemRecorder recorder;
        recorder.SubscribeTo( received );
        PumpFor( 50 );
        ASSERT_TRUE( 5 == received->GetEntryCount() && received->IsSnapshotComplete() );
        for ( UInt32 i=5; i<10; ++i )
        {
            UInt32 number = 0;
            CORE::CString text;
            ASSERT_TRUE( ReadNumberedEntry( *received, number, text ) && number == i && text == "old" );
        }

        // 200 entries, read as they come: every one, in order
        UInt32 appended = 0;
        UInt32 read = 0;
        bool inOrder = true;
        UInt64 start = NowMs();
        while ( read < 200 && NowMs() - start < 20000 )
        {
            while ( appended < 200 && chat->CanAppend() )
            {
                if ( !AppendNumberedEntry( *chat, 100 + appended, "new" ) )
                    break;
                ++appended;
            }
            PumpFor( 2 );
            UInt32 number = 0;
            CORE::CString text;
            while ( ReadNumberedEntry( *received, number, text ) )
            {
                if ( number != 100 + read || text != "new" )
                    inOrder = false;
                ++read;
            }
        }
        ASSERT_TRUE( 200 == read && inOrder );
        ASSERT_TRUE( recorder.entriesEvents > 0 );

        // the subscriber stops reading: the publisher is held back
        UInt32 heldBackAfter = 0;
        for ( UInt32 i=0; i<100 && 0 == heldBackAfter; ++i )
        {
            if ( !chat->CanAppend() )
                heldBackAfter = i;
            else
                AppendNumberedEntry( *chat, 1000 + i, "unread" );
            PumpFor( 5 );
        }
        ASSERT_TRUE( heldBackAfter > 0 && heldBackAfter <= 3 * settings.backlogLimit + 1 );
        ASSERT_TRUE( received->GetEntryCount() <= settings.backlogLimit );

        // reading lets everything through, in order
        UInt32 number = 0;
        CORE::CString text;
        UInt32 unread = 0;
        bool unreadInOrder = true;
        start = NowMs();
        while ( unread < heldBackAfter && NowMs() - start < 10000 )
        {
            PumpFor( 2 );
            while ( ReadNumberedEntry( *received, number, text ) )
            {
                if ( number != 1000 + unread )
                    unreadInOrder = false;
                ++unread;
            }
        }
        ASSERT_TRUE( unread == heldBackAfter && unreadInOrder );
        ASSERT_TRUE( chat->CanAppend() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Authority: proposals accepted and refused, an owner's grid refuses the writes of others" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "authority", "tcp" );
        REQUIRE_TRUE( group.Start( 3 ) );

        DRN::CDRNDataGridSettings rulesSettings;
        rulesSettings.m_name = "rules";
        rulesSettings.m_authority = DRN::DRN_AUTHORITY_HOST;
        DRN::CDRNDataGrid* rules = group[ 0 ].CreateGrid( rulesSettings );
        REQUIRE_TRUE( GUCEF_NULL != rules );
        CRefusingValidator validator;
        rules->SetWriteValidator( &validator );
        rules->SetValue( "gravity", CORE::CVariant( (Int32) 10 ) );

        group[ 1 ].Subscribe( "rules" );
        CGridCondition subscribed;
        subscribed.Expect( group[ 1 ], "rules", 1, "gravity", CORE::CVariant( (Int32) 10 ) );
        REQUIRE_TRUE( PumpUntil( subscribed, 10000 ) );
        DRN::CDRNDataGrid* replica = group[ 1 ].FindGrid( "rules" );
        CItemRecorder recorder;
        recorder.SubscribeTo( replica );

        ASSERT_TRUE( replica->SetValue( "speed", CORE::CVariant( (Int32) 5 ) ) );
        ASSERT_TRUE( PumpUntil( recorder.proposeAccepted, 1 ) );
        CGridCondition applied;
        applied.Expect( group[ 0 ], "rules", 1, "speed", CORE::CVariant( (Int32) 5 ) );
        applied.Expect( group[ 1 ], "rules", 1, "speed", CORE::CVariant( (Int32) 5 ) );
        ASSERT_TRUE( PumpUntil( applied, 10000 ) );
        ASSERT_TRUE( 2 == rules->GetLastWriter( rules->GetKeyIndex( "speed" ) ) );

        ASSERT_TRUE( replica->SetValue( "forbidden", CORE::CVariant( (Int32) 1 ) ) );
        ASSERT_TRUE( PumpUntil( recorder.proposeRefused, 1 ) );
        ASSERT_TRUE( recorder.lastRefusal == "not today" );
        ASSERT_FALSE( rules->HasKey( "forbidden" ) );

        // an owner's grid
        DRN::CDRNDataGridSettings mineSettings;
        mineSettings.m_name = "mine";
        mineSettings.m_authority = DRN::DRN_AUTHORITY_OWNER;
        DRN::CDRNDataGrid* mine = group[ 1 ].CreateGrid( mineSettings );
        REQUIRE_TRUE( GUCEF_NULL != mine );
        mine->SetValue( "gold", CORE::CVariant( (Int32) 3 ) );
        group[ 2 ].Subscribe( "mine" );
        CGridCondition mineSubscribed;
        mineSubscribed.Expect( group[ 2 ], "mine", 2, "gold", CORE::CVariant( (Int32) 3 ) );
        REQUIRE_TRUE( PumpUntil( mineSubscribed, 10000 ) );
        DRN::CDRNDataGrid* theirs = group[ 2 ].FindGrid( "mine" );
        ASSERT_FALSE( theirs->SetValue( "gold", CORE::CVariant( (Int32) 1000 ) ) );
        DRN::CDRNDataGrid* atServer = group[ 0 ].FindGrid( "mine" );
        ASSERT_TRUE( GUCEF_NULL != atServer && !atServer->SetValue( "gold", CORE::CVariant( (Int32) 1000 ) ) );
        PumpFor( 100 );
        CORE::CVariant gold;
        ASSERT_TRUE( mine->GetValue( "gold", gold ) && 3 == gold.AsInt32() );
        ASSERT_TRUE( theirs->GetValue( "gold", gold ) && 3 == gold.AsInt32() );

        // the owner of a grid with OWNER authority is the only one, a non-sequencer cannot create HOST grids
        DRN::CDRNDataGridSettings notAllowed;
        notAllowed.m_name = "takeover";
        notAllowed.m_authority = DRN::DRN_AUTHORITY_HOST;
        ASSERT_TRUE( GUCEF_NULL == group[ 1 ].CreateGrid( notAllowed ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Authority: votes pass, fail and time out, the sequencer's own writes apply directly" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "votes", "tcp" );
        REQUIRE_TRUE( group.Start( 4 ) );

        DRN::CDRNDataGridSettings settings;
        settings.m_name = "ballot";
        settings.m_authority = DRN::DRN_AUTHORITY_PROPOSAL_VOTE;
        settings.m_votePolicy.rule = DRN::CDRNVotePolicy::VOTERULE_MAJORITY;
        settings.m_votePolicy.timeoutMs = 400;
        DRN::CDRNDataGrid* ballot = group[ 0 ].CreateGrid( settings );
        REQUIRE_TRUE( GUCEF_NULL != ballot );
        ballot->SetValue( "map", CORE::CVariant( "office" ) );

        CItemRecorder recorders[ 4 ];
        CGridCondition subscribed;
        for ( UInt32 i=1; i<4; ++i )
        {
            group[ i ].Subscribe( "ballot" );
            subscribed.Expect( group[ i ], "ballot", 1, "map", CORE::CVariant( "office" ) );
        }
        REQUIRE_TRUE( PumpUntil( subscribed, 10000 ) );
        for ( UInt32 i=1; i<4; ++i )
            recorders[ i ].SubscribeTo( group[ i ].FindGrid( "ballot" ) );
        DRN::CDRNDataGrid* proposer = group[ 1 ].FindGrid( "ballot" );

        // both voters say yes
        recorders[ 2 ].autoVote = CItemRecorder::VOTE_YES;
        recorders[ 3 ].autoVote = CItemRecorder::VOTE_YES;
        ASSERT_TRUE( proposer->SetValue( "map", CORE::CVariant( "dust" ) ) );
        ASSERT_TRUE( PumpUntil( recorders[ 1 ].proposeAccepted, 1 ) );
        ASSERT_TRUE( DRN::CDRNVotePolicy::VOTEOUTCOME_PASSED == recorders[ 1 ].lastProposeOutcome );
        CGridCondition passed;
        for ( UInt32 i=0; i<4; ++i )
            passed.Expect( group[ i ], "ballot", 1, "map", CORE::CVariant( "dust" ) );
        ASSERT_TRUE( PumpUntil( passed, 10000 ) );
        ASSERT_TRUE( 1 == recorders[ 2 ].votesStarted && 1 == recorders[ 3 ].votesStarted && 0 == recorders[ 1 ].votesStarted );
        ASSERT_TRUE( PumpUntil( recorders[ 2 ].votesEnded, 1 ) && DRN::CDRNVotePolicy::VOTEOUTCOME_PASSED == recorders[ 2 ].lastVoteOutcome );

        // both say no
        recorders[ 2 ].autoVote = CItemRecorder::VOTE_NO;
        recorders[ 3 ].autoVote = CItemRecorder::VOTE_NO;
        ASSERT_TRUE( proposer->SetValue( "map", CORE::CVariant( "nuke" ) ) );
        ASSERT_TRUE( PumpUntil( recorders[ 1 ].proposeRefused, 1 ) );
        ASSERT_TRUE( DRN::CDRNVotePolicy::VOTEOUTCOME_FAILED == recorders[ 1 ].lastProposeOutcome );

        // nobody votes
        recorders[ 2 ].autoVote = CItemRecorder::VOTE_NOT;
        recorders[ 3 ].autoVote = CItemRecorder::VOTE_NOT;
        UInt64 proposed = NowMs();
        ASSERT_TRUE( proposer->SetValue( "map", CORE::CVariant( "inferno" ) ) );
        ASSERT_TRUE( PumpUntil( recorders[ 1 ].proposeRefused, 2, 5000 ) );
        ASSERT_TRUE( DRN::CDRNVotePolicy::VOTEOUTCOME_TIMEOUT == recorders[ 1 ].lastProposeOutcome );
        ASSERT_TRUE( NowMs() - proposed >= 350 );
        PumpFor( 50 );
        CORE::CVariant map;
        ASSERT_TRUE( ballot->GetValue( "map", map ) && map.AsString() == "dust" );

        // the boss case
        ASSERT_TRUE( ballot->SetValue( "map", CORE::CVariant( "train" ) ) );
        CGridCondition boss;
        for ( UInt32 i=1; i<4; ++i )
            boss.Expect( group[ i ], "ballot", 1, "map", CORE::CVariant( "train" ) );
        ASSERT_TRUE( PumpUntil( boss, 10000 ) );
        ASSERT_TRUE( 3 == recorders[ 2 ].votesStarted && 3 == recorders[ 3 ].votesStarted );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grids: A gap in the reliable deltas makes the replica ask for the whole state again, unsubscribing stops the updates" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "resync", "tcp" );
        REQUIRE_TRUE( group.Start( 2 ) );

        DRN::CDRNDataGridSettings settings;
        settings.m_name = "gappy";
        settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
        settings.m_reliable = true;
        DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        grid->SetValue( "a", CORE::CVariant( (Int32) 1 ) );
        group[ 1 ].Subscribe( "gappy" );
        CGridCondition subscribed;
        subscribed.Expect( group[ 1 ], "gappy", 1, "a", CORE::CVariant( (Int32) 1 ) );
        REQUIRE_TRUE( PumpUntil( subscribed, 10000 ) );
        DRN::CDRNDataGrid* replica = group[ 1 ].FindGrid( "gappy" );
        CItemRecorder recorder;
        recorder.SubscribeTo( replica );
        ASSERT_TRUE( 0 == replica->GetResyncCount() );

        // a reliable delta whose predecessor is not the last one the replica got
        CORE::CDynamicBuffer crafted;
        DRN::CDRNWireWriter writer( crafted );
        writer.WriteVarUInt32( 1 );                         // owner
        writer.WriteVarUInt32( grid->GetItemId() );
        writer.WriteVarUInt32( 0x70000000 );                // sequence: newer than any the subscription started with
        writer.WriteUInt8( 0x05 );                          // reliable, with revisions
        writer.WriteVarUInt32( 12345 );                     // not the previous reliable delta
        writer.WriteVarUInt64( 0 );
        writer.WriteUInt16( 0 );
        DRN::CDRNPeerLinkPtr link = group[ 0 ].GetLinkToMember( 2 );
        REQUIRE_TRUE( !link.IsNULL() );
        ASSERT_TRUE( link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_DELTA, crafted.GetConstBufferPtr(), writer.GetOffset() ) );
        grid->SetValue( "a", CORE::CVariant( (Int32) 2 ) );
        ASSERT_TRUE( PumpUntil( recorder.snapshots, 1, 10000 ) );
        ASSERT_TRUE( 1 == replica->GetResyncCount() );
        CGridCondition resynced;
        resynced.Expect( group[ 1 ], "gappy", 1, "a", CORE::CVariant( (Int32) 2 ) );
        ASSERT_TRUE( PumpUntil( resynced, 10000 ) );
        grid->SetValue( "a", CORE::CVariant( (Int32) 3 ) );
        CGridCondition after;
        after.Expect( group[ 1 ], "gappy", 1, "a", CORE::CVariant( (Int32) 3 ) );
        ASSERT_TRUE( PumpUntil( after, 10000 ) );

        // unsubscribing
        ASSERT_TRUE( 1 == grid->GetSubscriberCount() );
        ASSERT_TRUE( group[ 1 ].Unsubscribe( "gappy" ) );
        bool unsubscribed = false;
        for ( UInt32 i=0; i<1000 && !unsubscribed; ++i )
        {
            PumpFor( 5 );
            unsubscribed = 0 == grid->GetSubscriberCount();
        }
        ASSERT_TRUE( unsubscribed );
        grid->SetValue( "a", CORE::CVariant( (Int32) 4 ) );
        PumpFor( 200 );
        CORE::CVariant value;
        ASSERT_TRUE( replica->GetValue( "a", value ) && 3 == value.AsInt32() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sessions: The sequencer publishes the latency of every member in a grid" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "measured", "udp" );
        group.sessionSettings.m_publishLatency = true;
        group.sessionSettings.m_latencyPublishIntervalMs = 100;
        REQUIRE_TRUE( group.Start( 3 ) );
        group[ 1 ].Subscribe( DRN::CDRNSession::LatencyGridName );
        bool published = false;
        UInt64 start = NowMs();
        while ( !published && NowMs() - start < 10000 )
        {
            PumpFor( 10 );
            DRN::CDRNDataGrid* latency = group[ 1 ].FindGrid( DRN::CDRNSession::LatencyGridName );
            CORE::CVariant rtt2;
            CORE::CVariant rtt3;
            published = GUCEF_NULL != latency && latency->GetValue( CORE::CVariant( (UInt32) 2 ), rtt2 ) && latency->GetValue( CORE::CVariant( (UInt32) 3 ), rtt3 ) &&
                        rtt2.AsUInt32() > 0 && rtt2.AsUInt32() < 100000 && rtt3.AsUInt32() > 0;
        }
        ASSERT_TRUE( published );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Bulk transfers: a blob through the server and a file arrive with their hash checked, a partial file resumes, a wrong part fails" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "bulk", "udp" );
        REQUIRE_TRUE( group.Start( 3 ) );
        CBulkRecorder receiver2;
        CBulkRecorder receiver3;
        receiver2.SubscribeTo( &group[ 1 ].GetBulkTransfers() );
        receiver3.SubscribeTo( &group[ 2 ].GetBulkTransfers() );

        // a blob from one client to the other, through the server, into memory
        CORE::CDynamicBuffer blob;
        FillPattern( blob, 200000, 7 );
        CBulkRecorder sender2;
        DRN::CDRNBulkTransfer* blobOut = group[ 1 ].GetBulkTransfers().OfferData( 3, "blob", blob );
        REQUIRE_TRUE( GUCEF_NULL != blobOut );
        sender2.Watch( blobOut );
        ASSERT_TRUE( PumpUntil( receiver3.completed, 1, 20000 ) );
        ASSERT_TRUE( PumpUntil( sender2.completed, 1, 10000 ) );
        REQUIRE_TRUE( GUCEF_NULL != receiver3.incoming );
        ASSERT_TRUE( SameBytes( receiver3.incoming->GetReceivedData(), blob ) );
        ASSERT_TRUE( receiver3.incoming->GetInfo().m_name == "blob" && 200000 == receiver3.incoming->GetInfo().m_size );
        ASSERT_TRUE( 0 == memcmp( receiver3.incoming->GetSha256(), blobOut->GetSha256(), CORE::CSha256::DigestSize ) );
        ASSERT_TRUE( receiver3.progress > 0 && sender2.progress > 0 );

        // a file of which an earlier transfer left the first part: the rest is sent
        CORE::CString workDir = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::CString sourcePath = CORE::CombinePath( workDir, "drn_bulk_source.bin" );
        CORE::CString targetPath = CORE::CombinePath( workDir, "drn_bulk_target.bin" );
        CORE::CDynamicBuffer source;
        FillPattern( source, 100000, 11 );
        REQUIRE_TRUE( WriteTestFile( sourcePath, source, 100000 ) );
        CORE::DeleteFile( targetPath );
        REQUIRE_TRUE( LeavePartial( targetPath, source, source, 40000 ) );
        receiver2.answer = CBulkRecorder::ANSWER_FILE;
        receiver2.targetPath = targetPath;
        CBulkRecorder sender1;
        DRN::CDRNBulkTransfer* fileOut = group[ 0 ].GetBulkTransfers().OfferFile( 2, "level.pak", sourcePath );
        REQUIRE_TRUE( GUCEF_NULL != fileOut );
        sender1.Watch( fileOut );
        ASSERT_TRUE( PumpUntil( receiver2.completed, 1, 20000 ) );
        ASSERT_TRUE( PumpUntil( sender1.completed, 1, 10000 ) );
        ASSERT_TRUE( 40000 == fileOut->GetResumeOffset() );
        CORE::CDynamicBuffer arrived;
        ASSERT_TRUE( ReadTestFile( targetPath, arrived ) && SameBytes( arrived, source ) );

        // the whole file is there already: nothing is sent
        CBulkRecorder sender1a;
        DRN::CDRNBulkTransfer* againOut = group[ 0 ].GetBulkTransfers().OfferFile( 2, "level.pak", sourcePath );
        REQUIRE_TRUE( GUCEF_NULL != againOut );
        sender1a.Watch( againOut );
        ASSERT_TRUE( PumpUntil( receiver2.completed, 2, 20000 ) );
        ASSERT_TRUE( PumpUntil( sender1a.completed, 1, 10000 ) );
        ASSERT_TRUE( 100000 == againOut->GetResumeOffset() );
        ASSERT_TRUE( ReadTestFile( targetPath, arrived ) && SameBytes( arrived, source ) );

        // a first part that is not the start of the file: the hash tells
        CORE::CDynamicBuffer other;
        FillPattern( other, 40000, 99 );
        REQUIRE_TRUE( LeavePartial( targetPath, source, other, 40000 ) );
        DRN::CDRNBulkTransfer* wrongOut = group[ 0 ].GetBulkTransfers().OfferFile( 2, "level.pak", sourcePath );
        REQUIRE_TRUE( GUCEF_NULL != wrongOut );
        sender1.Watch( wrongOut );
        ASSERT_TRUE( PumpUntil( receiver2.failed, 1, 20000 ) );
        ASSERT_TRUE( PumpUntil( sender1.failed, 1, 10000 ) );
        ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_FAILED == wrongOut->GetState() );
        // the file of the application is as it was, and nothing of the wrong part stays
        ASSERT_TRUE( ReadTestFile( targetPath, arrived ) && SameBytes( arrived, source ) );
        ASSERT_TRUE( !CORE::FileExists( DRN::CDRNBulkPartialFile::GetPartPath( targetPath ) ) );

        // a refusal
        receiver3.answer = CBulkRecorder::ANSWER_REJECT;
        CBulkRecorder sender1b;
        DRN::CDRNBulkTransfer* refusedOut = group[ 0 ].GetBulkTransfers().OfferData( 3, "unwanted", blob );
        REQUIRE_TRUE( GUCEF_NULL != refusedOut );
        sender1b.Watch( refusedOut );
        ASSERT_TRUE( PumpUntil( sender1b.failed, 1, 10000 ) );
        ASSERT_TRUE( sender1b.lastFailure.HasSubstr( "not wanted", true ) >= 0 );
        ASSERT_TRUE( group[ 0 ].GetBulkTransfers().Release( refusedOut ) );

        CORE::DeleteFile( sourcePath );
        CORE::DeleteFile( targetPath );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Limits: A replica takes as many keys of a grid as the security policy allows, and goes on with those" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "keylimit", "mem" );
        group.nodeSettings.m_securityPolicy.m_limits.m_maxGridKeys = 100;
        REQUIRE_TRUE( group.Start( 2 ) );
        for ( UInt32 reliable=0; reliable<2; ++reliable )
        {
            DRN::CDRNDataGridSettings settings;
            settings.m_name = 0 == reliable ? "loose" : "strict";
            settings.m_reliable = 0 != reliable;
            settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
            settings.m_sendRateHz = 0;
            DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            for ( UInt32 i=0; i<150; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( i ) );
            REQUIRE_TRUE( group[ 1 ].Subscribe( settings.m_name ) );
            CGridCondition first;
            for ( UInt32 i=0; i<100; ++i )
                first.Expect( group[ 1 ], settings.m_name, 1, CORE::CVariant( i ), CORE::CVariant( i ) );
            ASSERT_TRUE( PumpUntil( first, 10000 ) );
            for ( UInt32 i=0; i<150; ++i )
                grid->SetValue( CORE::CVariant( i ), CORE::CVariant( i + 1000 ) );
            CGridCondition second;
            for ( UInt32 i=0; i<100; ++i )
                second.Expect( group[ 1 ], settings.m_name, 1, CORE::CVariant( i ), CORE::CVariant( i + 1000 ) );
            ASSERT_TRUE( PumpUntil( second, 10000 ) );
            DRN::CDRNDataGrid* replica = group[ 1 ].FindGrid( settings.m_name );
            REQUIRE_TRUE( GUCEF_NULL != replica );
            ASSERT_TRUE( 100 == replica->GetKeyCount() );
            ASSERT_TRUE( replica->GetKeyIndexCount() <= 100 );
            ASSERT_TRUE( 0 == replica->GetResyncCount() );
        }

        // the host takes as many through proposals
        DRN::CDRNDataGridSettings settings;
        settings.m_name = "shared";
        settings.m_authority = DRN::DRN_AUTHORITY_HOST;
        DRN::CDRNDataGrid* shared = group[ 0 ].CreateGrid( settings );
        REQUIRE_TRUE( GUCEF_NULL != shared );
        group[ 1 ].Subscribe( "shared" );
        CGridCondition there;
        PumpFor( 50 );
        DRN::CDRNDataGrid* replica = group[ 1 ].FindGrid( "shared" );
        REQUIRE_TRUE( GUCEF_NULL != replica );
        CItemRecorder recorder;
        recorder.SubscribeTo( replica );
        for ( UInt32 i=0; i<110; ++i )
            replica->SetValue( CORE::CVariant( i ), CORE::CVariant( i ) );
        ASSERT_TRUE( PumpUntil( recorder.proposeRefused, 10 ) );
        ASSERT_TRUE( 100 == recorder.proposeAccepted && 10 == recorder.proposeRefused );
        ASSERT_TRUE( 100 == shared->GetKeyCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Limits: A member can announce so many items, what it removes makes room, and nothing is left of it" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "itemlimit", "mem" );
        REQUIRE_TRUE( group.Start( 2 ) );
        DRN::CDRNReplicator& replicator = group[ 0 ].GetReplicator();
        const UInt32 before = replicator.GetItemObjectCount();
        const UInt32 limit = DRN::CDRNReplicator::MaxItemsPerMember;
        for ( UInt32 round=0; round<3; ++round )
        {
            for ( UInt32 i=0; i<limit+500; ++i )
            {
                REQUIRE_TRUE( AnnounceRawGrid( group[ 1 ], 1, 2, 1 + round * 10000 + i, "many" ) );
                if ( 0 == i % 500 )
                    PumpFor( 2 );
            }
            PumpFor( 300 );
            DRN::TDRNItemInfoVector items;
            replicator.GetItems( items );
            ASSERT_TRUE( limit == items.size() );
            for ( UInt32 i=0; i<limit+500; ++i )
            {
                CORE::CDynamicBuffer payload;
                DRN::CDRNWireWriter writer( payload );
                writer.WriteVarUInt32( 2 );
                writer.WriteVarUInt32( 1 + round * 10000 + i );
                REQUIRE_TRUE( SendRepl( group[ 1 ], 1, DRN::DRN_REPL_ITEM_REMOVED, writer, payload ) );
                if ( 0 == i % 500 )
                    PumpFor( 2 );
            }
            PumpFor( 300 );
            replicator.GetItems( items );
            ASSERT_TRUE( items.empty() );
            ASSERT_TRUE( replicator.GetItemObjectCount() <= before + 1 );
        }

        // one that the application has stays until it lets go of it
        REQUIRE_TRUE( AnnounceRawGrid( group[ 1 ], 1, 2, 90000, "kept" ) );
        PumpFor( 50 );
        DRN::CDRNDataGrid* kept = group[ 0 ].FindGrid( "kept" );
        REQUIRE_TRUE( GUCEF_NULL != kept );
        ASSERT_FALSE( replicator.DestroyItem( kept ) );
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter writer( payload );
        writer.WriteVarUInt32( 2 );
        writer.WriteVarUInt32( 90000 );
        REQUIRE_TRUE( SendRepl( group[ 1 ], 1, DRN::DRN_REPL_ITEM_REMOVED, writer, payload ) );
        PumpFor( 50 );
        ASSERT_TRUE( kept->IsRemoved() );
        ASSERT_TRUE( before + 1 == replicator.GetItemObjectCount() );
        ASSERT_TRUE( replicator.DestroyItem( kept ) );
        ASSERT_TRUE( before == replicator.GetItemObjectCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Announcements: One for a member that is none, with a name that is too long, cut off or with a priority that is no number is refused" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "announce", "mem" );
        REQUIRE_TRUE( group.Start( 2 ) );
        const CORE::CString longName = RepeatText( "n", DRN::CDRNReplicator::MaxItemNameLength + 1 );
        volatile Float32 zero = 0.0f;
        REQUIRE_TRUE( AnnounceRawGrid( group[ 0 ], 2, 77, 1, "stranger" ) );
        REQUIRE_TRUE( AnnounceRawGrid( group[ 0 ], 2, 9000000, 1, "far" ) );
        REQUIRE_TRUE( AnnounceRawGrid( group[ 0 ], 2, 1, 500, longName ) );
        REQUIRE_TRUE( AnnounceRawGrid( group[ 0 ], 2, 1, 501, "" ) );
        REQUIRE_TRUE( AnnounceRawGrid( group[ 0 ], 2, 1, 502, "nan", zero / zero ) );
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter writer( payload );
        writer.WriteVarUInt32( 1 );
        writer.WriteVarUInt32( 503 );
        writer.WriteString( "cut" );
        writer.WriteUInt8( DRN::CDRNDataItem::ITEMKIND_STREAM );
        writer.WriteVarUInt32( 8 );
        REQUIRE_TRUE( SendRepl( group[ 0 ], 2, DRN::DRN_REPL_ITEM_ANNOUNCE, writer, payload ) );
        writer.SetOffset( 0 );
        writer.WriteVarUInt32( 1 );
        writer.WriteVarUInt32( 504 );
        writer.WriteString( "cut grid" );
        writer.WriteUInt8( DRN::CDRNDataItem::ITEMKIND_GRID );
        writer.WriteUInt8( DRN::DRN_AUTHORITY_OWNER );
        REQUIRE_TRUE( SendRepl( group[ 0 ], 2, DRN::DRN_REPL_ITEM_ANNOUNCE, writer, payload ) );
        REQUIRE_TRUE( AnnounceRawGrid( group[ 0 ], 2, 1, 505, "good" ) );
        PumpFor( 100 );
        DRN::TDRNItemInfoVector items;
        group[ 1 ].GetReplicator().GetItems( items );
        ASSERT_TRUE( 1 == items.size() && items[ 0 ].m_name == "good" );

        // the same limit here
        DRN::CDRNDataGridSettings settings;
        settings.m_name = longName;
        ASSERT_TRUE( GUCEF_NULL == group[ 0 ].CreateGrid( settings ) );
        DRN::CDRNDataStreamSettings streamSettings;
        streamSettings.name = longName;
        ASSERT_TRUE( GUCEF_NULL == group[ 0 ].CreateStream( streamSettings ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grids: A reliable delta that breaks off or names an unknown key makes the replica ask for the whole state, less and less often" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "broken", "mem" );
        REQUIRE_TRUE( group.Start( 3 ) );
        for ( UInt32 way=0; way<2; ++way )
        {
            const CORE::CString name = 0 == way ? "short" : "unknown";
            CSubscribeWatch watch( *group.nodes[ 0 ], 700 + way );
            REQUIRE_TRUE( AnnounceRawGrid( group[ 0 ], 2, 3, 700 + way, name ) );
            group[ 1 ].Subscribe( name );
            PumpFor( 50 );
            DRN::CDRNDataGrid* replica = group[ 1 ].FindGrid( name );
            REQUIRE_TRUE( GUCEF_NULL != replica );
            CRawGridPublisher publisher( group[ 0 ], 2, 3, 700 + way );
            REQUIRE_TRUE( 1 == watch.count );
            UInt32 seq = watch.startSeq;
            REQUIRE_TRUE( publisher.SendSeq( DRN::DRN_REPL_SNAPSHOT_BEGIN, seq ) );
            REQUIRE_TRUE( publisher.DefineKey( 0, CORE::CVariant( (UInt32) 0 ) ) );
            REQUIRE_TRUE( publisher.DefineKey( 1, CORE::CVariant( (UInt32) 1 ) ) );
            REQUIRE_TRUE( publisher.SendDelta( seq, true, 0, 0, 2, 2, 5 ) );
            REQUIRE_TRUE( publisher.SendSeq( DRN::DRN_REPL_SNAPSHOT_END, seq ) );
            PumpFor( 50 );
            ASSERT_TRUE( replica->IsSnapshotComplete() );
            ASSERT_TRUE( 0 == replica->GetResyncCount() );
            // says two values and has one, or has a value of a key that was not defined
            REQUIRE_TRUE( 0 == way ? publisher.SendDelta( seq + 1, false, seq, 0, 2, 1, 6 ) : publisher.SendDelta( seq + 1, false, seq, 1, 2, 2, 6 ) );
            PumpFor( 50 );
            ASSERT_TRUE( 1 == replica->GetResyncCount() );
            ASSERT_TRUE( 2 == watch.count );
            // a publisher that answers with the same again and again is asked a few times per second at most
            UInt32 answered = 1;
            for ( UInt32 i=0; i<500; ++i )
            {
                if ( watch.count != answered )
                {
                    answered = watch.count;
                    seq = watch.startSeq;
                    publisher.SendSeq( DRN::DRN_REPL_SNAPSHOT_BEGIN, seq );
                    publisher.SendDelta( seq, true, 0, 0, 2, 2, 5 );
                    publisher.SendSeq( DRN::DRN_REPL_SNAPSHOT_END, seq );
                    publisher.SendDelta( seq + 1, false, seq, 0, 2, 1, 6 );
                }
                PumpFor( 1 );
            }
            ASSERT_TRUE( replica->GetResyncCount() >= 2 && replica->GetResyncCount() <= 20 );
            CORE::CVariant value;
            ASSERT_TRUE( replica->GetValue( CORE::CVariant( (UInt32) 0 ), value ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grids: A member has so many of its proposals voted on at the same time and no more" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "openvotes", "mem" );
        REQUIRE_TRUE( group.Start( 3 ) );
        DRN::CDRNDataGridSettings settings;
        settings.m_name = "motions";
        settings.m_authority = DRN::DRN_AUTHORITY_PROPOSAL_VOTE;
        settings.m_votePolicy.timeoutMs = 60000;
        REQUIRE_TRUE( GUCEF_NULL != group[ 0 ].CreateGrid( settings ) );
        CItemRecorder recorders[ 2 ];
        const UInt32 limit = DRN::CDRNDataGrid::MaxOpenVotesPerMember;
        for ( UInt32 m=0; m<2; ++m )
            group[ 1 + m ].Subscribe( "motions" );
        PumpFor( 100 );
        for ( UInt32 m=0; m<2; ++m )
        {
            DRN::CDRNDataGrid* replica = group[ 1 + m ].FindGrid( "motions" );
            REQUIRE_TRUE( GUCEF_NULL != replica );
            recorders[ m ].SubscribeTo( replica );
            for ( UInt32 i=0; i<limit + 6 * ( 1 - m ); ++i )
                replica->SetValue( CORE::CVariant( i + m * 1000 ), CORE::CVariant( i ) );
        }
        ASSERT_TRUE( PumpUntil( recorders[ 0 ].proposeRefused, 6 ) );
        ASSERT_TRUE( PumpUntil( recorders[ 0 ].votesStarted, limit ) && PumpUntil( recorders[ 1 ].votesStarted, limit ) );
        PumpFor( 100 );
        ASSERT_TRUE( 6 == recorders[ 0 ].proposeRefused && 0 == recorders[ 1 ].proposeRefused );
        // each hears of the votes on what the other proposes
        ASSERT_TRUE( limit == recorders[ 0 ].votesStarted && limit == recorders[ 1 ].votesStarted );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Subscriptions: One that is cut off is refused, and repeated ones cost one start per tick" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "subscribe", "mem" );
        REQUIRE_TRUE( group.Start( 2 ) );
        DRN::CDRNDataGridSettings settings;
        settings.m_name = "big";
        settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
        settings.m_reliable = true;
        DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
        DRN::CDRNDataStreamSettings streamSettings;
        streamSettings.name = "feed";
        DRN::CDRNDataStream* feed = group[ 0 ].CreateStream( streamSettings );
        REQUIRE_TRUE( GUCEF_NULL != grid && GUCEF_NULL != feed );
        for ( UInt32 i=0; i<200; ++i )
            grid->SetValue( CORE::CVariant( i ), CORE::CVariant( i ) );
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter writer( payload );
        DRN::CDRNDataItem* items[] = { grid, feed };
        for ( UInt32 i=0; i<2; ++i )
        {
            writer.SetOffset( 0 );
            writer.WriteVarUInt32( 1 );
            writer.WriteVarUInt32( items[ i ]->GetItemId() );
            writer.WriteVarUInt32( 0 );
            REQUIRE_TRUE( SendRepl( group[ 1 ], 1, DRN::DRN_REPL_SUBSCRIBE, writer, payload ) );
        }
        PumpFor( 50 );
        ASSERT_TRUE( 0 == grid->GetSubscriberCount() && 0 == feed->GetSubscriberCount() );

        for ( UInt32 i=0; i<1000; ++i )
        {
            writer.SetOffset( 0 );
            writer.WriteVarUInt32( 1 );
            writer.WriteVarUInt32( grid->GetItemId() );
            writer.WriteVarUInt32( 0 );
            writer.WriteUInt32( 1 );
            REQUIRE_TRUE( SendRepl( group[ 1 ], 1, DRN::DRN_REPL_SUBSCRIBE, writer, payload ) );
        }
        const UInt64 sentBefore = grid->GetDeltasSent();
        PumpFor( 200 );
        ASSERT_TRUE( 1 == grid->GetSubscriberCount() );
        ASSERT_TRUE( grid->GetDeltasSent() - sentBefore < 200 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grids: A key that is no number is refused, here and from another member" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "nankey", "mem" );
        REQUIRE_TRUE( group.Start( 3 ) );
        volatile Float64 zero = 0.0;
        const CORE::CVariant nanKey( zero / zero );
        const CORE::CVariant nanKey32( (Float32) ( zero / zero ) );
        DRN::CDRNDataGridSettings settings;
        settings.m_name = "numbers";
        settings.m_authority = DRN::DRN_AUTHORITY_HOST;
        DRN::CDRNDataGrid* grid = group[ 0 ].CreateGrid( settings );
        REQUIRE_TRUE( GUCEF_NULL != grid );
        for ( UInt32 i=0; i<50; ++i )
            grid->SetValue( CORE::CVariant( i * 0.5 ), CORE::CVariant( i ) );
        CORE::CVariant value;
        ASSERT_FALSE( grid->SetValue( nanKey, CORE::CVariant( (UInt32) 1 ) ) );
        ASSERT_FALSE( grid->SetValue( nanKey32, CORE::CVariant( (UInt32) 1 ) ) );
        ASSERT_FALSE( grid->GetValue( nanKey, value ) );
        ASSERT_FALSE( grid->HasKey( nanKey ) );
        ASSERT_FALSE( grid->RemoveKey( nanKey ) );
        ASSERT_TRUE( DRN::CDRNDataGrid::InvalidKeyIndex == grid->GetOrAddKeyIndex( nanKey ) );
        ASSERT_TRUE( 50 == grid->GetKeyCount() );

        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter writer( payload );
        writer.WriteVarUInt32( 1 );
        writer.WriteVarUInt32( grid->GetItemId() );
        writer.WriteVarUInt32( 1 );
        DRN::CDRNVariantCodec::Write( writer, nanKey );
        DRN::CDRNVariantCodec::Write( writer, CORE::CVariant( (UInt32) 9 ) );
        REQUIRE_TRUE( SendRepl( group[ 1 ], 1, DRN::DRN_REPL_GRID_PROPOSE, writer, payload ) );
        PumpFor( 50 );
        ASSERT_TRUE( 50 == grid->GetKeyCount() );

        CSubscribeWatch watch( *group.nodes[ 0 ], 700 );
        REQUIRE_TRUE( AnnounceRawGrid( group[ 0 ], 2, 3, 700, "raw" ) );
        group[ 1 ].Subscribe( "raw" );
        PumpFor( 50 );
        CRawGridPublisher publisher( group[ 0 ], 2, 3, 700 );
        REQUIRE_TRUE( 1 == watch.count );
        REQUIRE_TRUE( publisher.SendSeq( DRN::DRN_REPL_SNAPSHOT_BEGIN, watch.startSeq ) );
        REQUIRE_TRUE( publisher.DefineKey( 0, nanKey ) );
        REQUIRE_TRUE( publisher.DefineKey( 1, CORE::CVariant( (UInt32) 1 ) ) );
        REQUIRE_TRUE( publisher.SendDelta( watch.startSeq, true, 0, 0, 2, 2, 5 ) );
        REQUIRE_TRUE( publisher.SendSeq( DRN::DRN_REPL_SNAPSHOT_END, watch.startSeq ) );
        PumpFor( 50 );
        DRN::CDRNDataGrid* replica = group[ 1 ].FindGrid( "raw" );
        REQUIRE_TRUE( GUCEF_NULL != replica );
        ASSERT_TRUE( 1 == replica->GetKeyCount() );
        ASSERT_TRUE( replica->GetValue( CORE::CVariant( (UInt32) 1 ), value ) && 5 == value.AsUInt32() );
        ASSERT_TRUE( 0 == replica->GetResyncCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Bulk transfers: A member can have so many offers open, a name that is too long is turned down" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "offers", "mem" );
        REQUIRE_TRUE( group.Start( 2 ) );
        const UInt32 limit = DRN::CDRNBulkTransferManager::MaxIncomingPerMember;
        const CORE::CString longName = RepeatText( "n", DRN::CDRNBulkTransfer::MaxTextLength + 1 );
        REQUIRE_TRUE( OfferRaw( group[ 1 ], 1, 5000, longName ) );
        CBulkRecorder recorder;
        recorder.answer = CBulkRecorder::ANSWER_NONE;
        recorder.SubscribeTo( &group[ 0 ].GetBulkTransfers() );
        for ( UInt32 i=0; i<limit+50; ++i )
            REQUIRE_TRUE( OfferRaw( group[ 1 ], 1, 100 + i, "many" ) );
        ASSERT_TRUE( PumpUntil( recorder.offers, limit ) );
        PumpFor( 100 );
        ASSERT_TRUE( limit == recorder.offers );
        ASSERT_TRUE( GUCEF_NULL == group[ 0 ].GetBulkTransfers().GetIncoming( 2, 5000 ) );
        ASSERT_TRUE( GUCEF_NULL != group[ 0 ].GetBulkTransfers().GetIncoming( 2, 100 + limit - 1 ) );
        ASSERT_TRUE( GUCEF_NULL == group[ 0 ].GetBulkTransfers().GetIncoming( 2, 100 + limit ) );
        ASSERT_TRUE( GUCEF_NULL == group[ 1 ].GetBulkTransfers().OfferData( 1, longName, CORE::CDynamicBuffer() ) );

        // one that is turned down makes room for another
        group[ 0 ].GetBulkTransfers().GetIncoming( 2, 100 )->Reject();
        REQUIRE_TRUE( OfferRaw( group[ 1 ], 1, 6000, "one more" ) );
        ASSERT_TRUE( PumpUntil( recorder.offers, limit + 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Bulk transfers: A sender does not run ahead of a receiver that is reached through the host" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "window", "lossy-udp" );
        CBlockedPairs blocked;
        REQUIRE_TRUE( group.Start( 3 ) );
        CORE::CDynamicBuffer blob;
        FillPattern( blob, 6 * 1024 * 1024, 5 );
        CBulkRecorder receiver;
        receiver.SubscribeTo( &group[ 2 ].GetBulkTransfers() );
        DRN::CDRNBulkTransfer* out = group[ 1 ].GetBulkTransfers().OfferData( 3, "blob", blob );
        REQUIRE_TRUE( GUCEF_NULL != out );
        UInt64 end = NowMs() + 60000;
        while ( ( GUCEF_NULL == receiver.incoming || receiver.incoming->GetBytesDone() < 256 * 1024 ) && NowMs() < end )
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        REQUIRE_TRUE( GUCEF_NULL != receiver.incoming && 0 == receiver.completed );

        // the receiver gets nothing for a while, the way from the sender to the host stays open
        blocked.Set( group.endpoints[ 0 ].GetPort(), group.endpoints[ 2 ].GetPort(), true );
        PumpFor( 2000 );
        const UInt64 ahead = out->GetBytesDone() - receiver.incoming->GetBytesDone();
        ASSERT_TRUE( ahead > DRN::CDRNBulkTransfer::WindowThroughHost / 2 );
        ASSERT_TRUE( ahead <= DRN::CDRNBulkTransfer::WindowThroughHost + DRN::CDRNBulkTransfer::ChunkSize );
        blocked.Set( group.endpoints[ 0 ].GetPort(), group.endpoints[ 2 ].GetPort(), false );
        ASSERT_TRUE( PumpUntil( receiver.completed, 1, 60000 ) );
        ASSERT_TRUE( SameBytes( blob, receiver.incoming->GetReceivedData() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Bulk transfers: The host stops a transfer of a sender that does not wait for its receiver" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "flood", "lossy-udp" );
        CBlockedPairs blocked;
        REQUIRE_TRUE( group.Start( 3 ) );
        CBulkRecorder receiver;
        receiver.SubscribeTo( &group[ 2 ].GetBulkTransfers() );
        REQUIRE_TRUE( OfferRaw( group[ 1 ], 3, 900, "flood", 40000000 ) );
        REQUIRE_TRUE( PumpUntil( receiver.offers, 1 ) );
        blocked.Set( group.endpoints[ 0 ].GetPort(), group.endpoints[ 2 ].GetPort(), true );

        DRN::TDRNPeerLinkVector links;
        group.nodes[ 0 ]->GetLinks( links );
        const UInt32 limit = DRN::CDRNBulkTransferManager::MaxForwardBacklog;
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter writer( payload );
        CORE::CDynamicBuffer data;
        FillPattern( data, DRN::CDRNBulkTransfer::ChunkSize, 9 );
        UInt64 mostWaiting = 0;
        for ( UInt32 i=0; i<limit / data.GetDataSize() + 300; ++i )
        {
            writer.SetOffset( 0 );
            writer.WriteVarUInt32( 2 );
            writer.WriteVarUInt32( 3 );
            writer.WriteVarUInt32( 2 );
            writer.WriteVarUInt32( 900 );
            writer.WriteVarUInt64( (UInt64) i * data.GetDataSize() );
            writer.WriteBytes( data.GetConstBufferPtr(), data.GetDataSize() );
            REQUIRE_TRUE( SendRaw( group[ 1 ], 1, DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_CHUNK, writer, payload ) );
            if ( 0 != i % 64 )
                continue;
            PumpFor( 1 );
            for ( UInt32 n=0; n<links.size(); ++n )
                if ( links[ n ]->GetKeptSendBytes() > mostWaiting )
                    mostWaiting = links[ n ]->GetKeptSendBytes();
        }
        const UInt64 end = NowMs() + 20000;
        while ( mostWaiting < limit && NowMs() < end )
        {
            PumpFor( 10 );
            for ( UInt32 n=0; n<links.size(); ++n )
                if ( links[ n ]->GetKeptSendBytes() > mostWaiting )
                    mostWaiting = links[ n ]->GetKeptSendBytes();
        }
        // some messages of the session wait there as well
        ASSERT_TRUE( mostWaiting >= limit && mostWaiting < limit + 1024 * 1024 );
        blocked.Set( group.endpoints[ 0 ].GetPort(), group.endpoints[ 2 ].GetPort(), false );
        ASSERT_TRUE( PumpUntil( receiver.failed, 1, 30000 ) );
        ASSERT_TRUE( 0 <= receiver.lastFailure.HasSubstr( "too slow" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Resources: The chunks of a size near the end of the numbers are counted" )
    try
    {
        const UInt64 largest = GUCEF_UINT64MAX;
        ASSERT_TRUE( 0 == DRN::CDRNResourceInfo::ChunkCountFor( 0 ) );
        ASSERT_TRUE( 1 == DRN::CDRNResourceInfo::ChunkCountFor( 1 ) );
        ASSERT_TRUE( 1 == DRN::CDRNResourceInfo::ChunkCountFor( DRN::DRN_RESOURCE_CHUNK_SIZE ) );
        ASSERT_TRUE( 2 == DRN::CDRNResourceInfo::ChunkCountFor( (UInt64) DRN::DRN_RESOURCE_CHUNK_SIZE + 1 ) );
        ASSERT_TRUE( largest / DRN::DRN_RESOURCE_CHUNK_SIZE + 1 == DRN::CDRNResourceInfo::ChunkCountFor( largest ) );

        // more chunks than a member keeps account of: it says so, and does not take it for a resource without chunks
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "lastbytes", "mem" );
        REQUIRE_TRUE( group.Start( 2 ) );
        const DRN::CDRNResourceShareRules rules( DRN::CDRNResourceShareRules::WholeProvider, DRN::CDRNResourceShareRules::AnyRole );
        REQUIRE_TRUE( group[ 0 ].GetResources().RegisterProvider( "endless", DRN::CIDRNResourceProviderPtr( GUCEF_NEW CEndlessProvider() ), rules ) );
        CORE::CDynamicBuffer data;
        CORE::CDynamicBufferAccess access( data );
        DRN::CIDRNResourceSinkPtr sink( GUCEF_NEW DRN::CDRNIOAccessResourceSink( access ) );
        DRN::CDRNResourceTransfer* transfer = group[ 1 ].GetResources().Read( group[ 0 ].GetLocalPeerId(), "endless", "last", largest - 100, 100, sink, DRN::CDRNResourceTransferOptions() );
        REQUIRE_TRUE( GUCEF_NULL != transfer );
        const UInt64 end = NowMs() + 10000;
        while ( !transfer->IsFinished() && NowMs() < end )
            PumpFor( 1 );
        ASSERT_TRUE( transfer->IsFinished() && DRN::DRN_RESSTATUS_TOO_LARGE == transfer->GetResult().status );
        ASSERT_TRUE( 0 == data.GetDataSize() );
        ASSERT_TRUE( group[ 1 ].GetResources().Release( transfer ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
