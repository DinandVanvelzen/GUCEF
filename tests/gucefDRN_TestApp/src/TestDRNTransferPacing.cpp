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

#include <string.h>

#include <exception>

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
#include <signal.h>
#include <sys/resource.h>
#include <sys/stat.h>
#endif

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
#include "TestDRNTransferPacing.h"

#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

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

static const UInt32 Chunk = DRN::CDRNBulkTransfer::ChunkSize;

/*-------------------------------------------------------------------------*/

/** A folder of a test of its own, removed with what is in it */
class CTransferFolder
{
    public:

    CORE::CString path;

    explicit CTransferFolder( const CORE::CString& name )
        : path( CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), "drn_transfer_" + name ) )
    {
        CORE::DeleteDir( path, true );
        CORE::CreateDirs( path );
    }

    ~CTransferFolder() { CORE::DeleteDir( path, true ); }

    CORE::CString File( const CORE::CString& name ) const { return CORE::CombinePath( path, name ); }
};

/*-------------------------------------------------------------------------*/

static void
Pattern( CORE::CDynamicBuffer& buffer, UInt32 size, UInt32 seed )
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

static bool
Put( const CORE::CString& path, const CORE::CDynamicBuffer& data, UInt32 size )
{
    CORE::CFileAccess file( path, "wb" );
    return file.Opened() && ( 0 == size || size == file.Write( data.GetConstBufferPtr(), 1, size ) );
}

/** Whether the file holds exactly the first 'size' bytes of the data */
static bool
Holds( const CORE::CString& path, const CORE::CDynamicBuffer& data, UInt32 size )
{
    CORE::CFileAccess file( path, "rb" );
    if ( !file.Opened() || file.GetSize() != size )
        return false;
    if ( 0 == size )
        return true;
    CORE::CDynamicBuffer read( size, false );
    return size == file.Read( read.GetBufferPtr(), 1, size ) && 0 == memcmp( read.GetConstBufferPtr(), data.GetConstBufferPtr(), size );
}

static void
Sha( const CORE::CDynamicBuffer& data, UInt32 size, UInt8* digest )
{
    CORE::CSha256 sha;
    sha.Update( data.GetConstBufferPtr(), size );
    sha.Final( digest );
}

/** Whether nothing is left beside the target */
static bool
NoLeftovers( const CORE::CString& target )
{
    return !CORE::FileExists( DRN::CDRNBulkPartialFile::GetPartPath( target ) ) &&
           !CORE::FileExists( DRN::CDRNBulkPartialFile::GetRecordPath( target ) );
}

/*-------------------------------------------------------------------------*/

/** The bytes the record beside a target counts, read while the transfer goes on */
static UInt64
Recorded( const CORE::CString& target )
{
    CORE::CFileAccess file( DRN::CDRNBulkPartialFile::GetRecordPath( target ), "rb" );
    UInt8 record[ DRN::CDRNBulkPartialFile::RecordSize ];
    if ( !file.Opened() || sizeof( record ) != file.Read( record, 1, sizeof( record ) ) )
        return 0;
    UInt64 bytes = 0;
    for ( UInt32 i=0; i<8; ++i )
        bytes |= (UInt64) record[ sizeof( record ) - CORE::CSha256::DigestSize - 8 + i ] << ( 8*i );
    return bytes;
}

/*-------------------------------------------------------------------------*/

/** Answers the offers to a member: into the file it names, or into memory when it names none */
class CTaker : public CORE::CObserver
{
    public:

    CORE::CString targetPath;
    DRN::CDRNBulkTransfer* incoming;
    bool accepted;
    bool isAsked;               /**< it answers no offer by itself */
    UInt32 completed;
    UInt32 failed;
    UInt32 progress;
    CORE::CString lastFailure;

    explicit CTaker( const CORE::CString& target = CORE::CString::Empty )
        : targetPath( target ), incoming( GUCEF_NULL ), accepted( false ), isAsked( false ), completed( 0 ), failed( 0 ), progress( 0 ), lastFailure()
    {}

    virtual ~CTaker() { SignalUpcomingObserverDestruction(); }

    void Listen( DRN::CDRNSession& session )
    {
        SubscribeTo( &session.GetBulkTransfers(), DRN::CDRNBulkTransferManager::IncomingTransferEvent );
    }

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
            const DRN::CDRNBulkTransferInfo& info = static_cast< DRN::CDRNBulkTransferEventData* >( eventdata )->GetData();
            incoming = static_cast< DRN::CDRNBulkTransferManager* >( notifier )->GetIncoming( info.m_peerId, info.m_transferId );
            Watch( incoming );
            if ( GUCEF_NULL != incoming && !isAsked )
                accepted = targetPath.IsNULLOrEmpty() ? incoming->Accept() : incoming->Accept( targetPath );
        }
        else
        if ( DRN::CDRNBulkTransfer::CompletedEvent == eventid )
            ++completed;
        else
        if ( DRN::CDRNBulkTransfer::ProgressEvent == eventid )
            ++progress;
        else
        if ( DRN::CDRNBulkTransfer::FailedEvent == eventid )
        {
            ++failed;
            lastFailure = static_cast< CORE::TCloneableString* >( eventdata )->GetData();
        }
    }
};

/*-------------------------------------------------------------------------*/

/** Releases a transfer in the event which tells that it failed, or cancels and releases it when it tells how far it is */
class CReleaser : public CORE::CObserver
{
    public:

    DRN::CDRNBulkTransferManager& manager;
    bool endsOnProgress;
    UInt32 failed;
    UInt32 completed;
    UInt32 released;

    explicit CReleaser( DRN::CDRNBulkTransferManager& m, bool onProgress = false )
        : manager( m ), endsOnProgress( onProgress ), failed( 0 ), completed( 0 ), released( 0 )
    {}

    virtual ~CReleaser() { SignalUpcomingObserverDestruction(); }

    void Watch( DRN::CDRNBulkTransfer& transfer ) { SubscribeTo( &transfer ); }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* /* eventdata */ = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        DRN::CDRNBulkTransfer* transfer = static_cast< DRN::CDRNBulkTransfer* >( notifier );
        if ( DRN::CDRNBulkTransfer::CompletedEvent == eventid )
            ++completed;
        else
        if ( DRN::CDRNBulkTransfer::ProgressEvent == eventid && endsOnProgress )
            transfer->Cancel();
        else
        if ( DRN::CDRNBulkTransfer::FailedEvent == eventid )
        {
            ++failed;
            if ( manager.Release( transfer ) )
                ++released;
        }
    }
};

/*-------------------------------------------------------------------------*/

/** Waits until a transfer has so many bytes done */
class CBytesDone : public CTestCondition
{
    public:
    DRN::CDRNBulkTransfer*& transfer;
    UInt64 bytes;
    CBytesDone( DRN::CDRNBulkTransfer*& t, UInt64 b ) : transfer( t ), bytes( b ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL != transfer && transfer->GetBytesDone() >= bytes; }
};

/*-------------------------------------------------------------------------*/

/** Reports the same allowance for every link */
class CFixedAllowance : public DRN::CDRNTransferWindow
{
    public:
    UInt64 allowance;
    explicit CFixedAllowance( UInt64 a ) : DRN::CDRNTransferWindow(), allowance( a ) {}
    virtual UInt64 GetFileAllowance( const DRN::CDRNPeerLink& /* link */ ) const GUCEF_VIRTUAL_OVERRIDE { return allowance; }
};

/*-------------------------------------------------------------------------*/

/** Blocked ways are free again at the end of the scope */
class CUnblock
{
    public:
    ~CUnblock() { CDRNLossyChannel::ClearBlocked(); }
};

/*-------------------------------------------------------------------------*/

/** Offers the file from the host to the second member and waits for both ends to be done */
static bool
Send( CGroup& group, CTaker& taker, const CORE::CString& sourcePath, UInt64& resumeOffset, UInt32 timeoutInMs = 30000 )
{
    taker.completed = 0;
    taker.failed = 0;
    taker.incoming = GUCEF_NULL;
    CTaker sender;
    DRN::CDRNBulkTransfer* out = group[ 0 ].GetBulkTransfers().OfferFile( 2, "name", sourcePath );
    if ( GUCEF_NULL == out )
        return false;
    sender.Watch( out );
    const bool done = PumpUntil( taker.completed, 1, timeoutInMs ) && PumpUntil( sender.completed, 1, 10000 );
    resumeOffset = out->GetResumeOffset();
    if ( done )
    {
        group[ 1 ].GetBulkTransfers().Release( taker.incoming );
        taker.incoming = GUCEF_NULL;
        group[ 0 ].GetBulkTransfers().Release( out );
    }
    return done;
}

/*-------------------------------------------------------------------------*/

/** Leaves beside the target what a transfer of 'content' leaves when it stops after 'written' bytes of which 'kept' are recorded */
static bool
LeavePartial( const CORE::CString& target, const CORE::CDynamicBuffer& content, UInt32 size, UInt32 written, UInt32 kept )
{
    UInt8 digest[ CORE::CSha256::DigestSize ];
    Sha( content, size, digest );
    DRN::CDRNBulkPartialFile partial;
    UInt64 resumeOffset = 0;
    if ( !partial.Open( target, size, digest, resumeOffset ) )
        return false;
    if ( written > 0 && !partial.Write( 0, content.GetConstBufferPtr(), written ) )
        return false;
    return 0 == kept || partial.Keep( kept );
}

/*-------------------------------------------------------------------------*/

/**
 *  A sender that speaks the messages of the BULK class by hand, as one does that knows nothing of how a receiver goes
 *  about its file. Takes the place of the transfers of a session and notes what comes back.
 */
class COldSender : public DRN::CIDRNSessionComponent
{
    public:

    UInt32 accepts;
    UInt32 dones;
    UInt32 cancels;
    UInt64 acceptedOffset;
    bool hashOk;

    COldSender( void ) : DRN::CIDRNSessionComponent(), accepts( 0 ), dones( 0 ), cancels( 0 ), acceptedOffset( 0 ), hashOk( false ) {}

    virtual UInt8 GetMessageClass( void ) const GUCEF_VIRTUAL_OVERRIDE { return DRN::DRN_MSGCLASS_BULK; }

    virtual void OnSessionMessage( DRN::CDRNSession& /* session */, DRN::CDRNPeerLink& /* link */, UInt32 /* fromPeerId */, const DRN::CDRNLinkMessage& message ) GUCEF_VIRTUAL_OVERRIDE
    {
        DRN::CDRNWireReader reader( message.m_payload );
        UInt32 header = 0;
        for ( UInt32 i=0; i<4; ++i )
            reader.ReadVarUInt32( header );
        if ( DRN::DRN_BULK_ACCEPT == message.m_opcode && reader.ReadVarUInt64( acceptedOffset ) )
            ++accepts;
        else
        if ( DRN::DRN_BULK_DONE == message.m_opcode )
        {
            UInt8 ok = 0;
            hashOk = reader.ReadUInt8( ok ) && 0 != ok;
            ++dones;
        }
        else
        if ( DRN::DRN_BULK_CANCEL == message.m_opcode )
            ++cancels;
    }

    virtual void OnSessionTick( DRN::CDRNSession& /* session */, UInt64 /* nodeNow */ ) GUCEF_VIRTUAL_OVERRIDE {}

    bool TakeOver( DRN::CDRNSession& session )
    {
        session.UnregisterComponent( &session.GetBulkTransfers() );
        return session.RegisterComponent( this );
    }

    /** CHUNK of the first bytes, which was not asked for */
    static bool Chunk( DRN::CDRNSession& from, UInt32 transferId )
    {
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter writer( payload );
        writer.WriteVarUInt32( 1 );
        writer.WriteVarUInt32( 2 );
        writer.WriteVarUInt32( 1 );
        writer.WriteVarUInt32( transferId );
        writer.WriteVarUInt64( 0 );
        writer.WriteUInt8( 9 );
        DRN::CDRNPeerLinkPtr link = from.GetLinkToMember( 2 );
        return !link.IsNULL() && link->Send( DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_CHUNK, payload.GetConstBufferPtr(), writer.GetOffset() );
    }

    /** OFFER from the host to member 2, with the last byte that says what the sender knows of, or without it */
    static bool Offer( DRN::CDRNSession& from, UInt32 transferId, UInt64 size, const UInt8* digest, bool canGoOn )
    {
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter writer( payload );
        writer.WriteVarUInt32( 1 );
        writer.WriteVarUInt32( 2 );
        writer.WriteVarUInt32( 1 );
        writer.WriteVarUInt32( transferId );
        writer.WriteString( "old" );
        writer.WriteVarUInt64( size );
        writer.WriteBytes( digest, CORE::CSha256::DigestSize );
        if ( canGoOn )
            writer.WriteUInt8( 1 );
        DRN::CDRNPeerLinkPtr link = from.GetLinkToMember( 2 );
        return !link.IsNULL() && link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_OFFER, payload.GetConstBufferPtr(), writer.GetOffset() );
    }
};

/*-------------------------------------------------------------------------*/

/** A file of zeros, which takes next to no space and long enough to hash to do something meanwhile */
static bool
PutZeros( const CORE::CString& path, UInt64 size )
{
    CORE::CDynamicBuffer none;
    return Put( path, none, 0 ) && CORE::TruncateFile( path, size );
}

static const UInt32 ZerosSize = 96 * 1024 * 1024;

/*-------------------------------------------------------------------------*/

static void
RunPresentTargetTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Target that is there already: the transfer completes without data, the file is only read" )
    try
    {
        CTransferFolder folder( "present" );
        const CORE::CString source = folder.File( "source" );
        const CORE::CString kept = folder.File( "kept" );
        const CORE::CString target = CORE::CombinePath( kept, "target" );
        const UInt32 size = 3 * 1024 * 1024 + 7;
        CORE::CDynamicBuffer content;
        Pattern( content, size, 111 );
        REQUIRE_TRUE( Put( source, content, size ) && CORE::CreateDirs( kept ) && Put( target, content, size ) );
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        REQUIRE_TRUE( 0 == ::chmod( CORE::RelativePath( target ).C_String(), 0400 ) );
        REQUIRE_TRUE( 0 == ::chmod( CORE::RelativePath( kept ).C_String(), 0500 ) );
        #endif
        {
            CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "present", "udp" );
            REQUIRE_TRUE( group.Start( 2 ) );
            CTaker taker( target );
            taker.Listen( group[ 1 ] );
            CTaker sender;
            DRN::CDRNBulkTransfer* out = group[ 0 ].GetBulkTransfers().OfferFile( 2, "n", source );
            REQUIRE_TRUE( GUCEF_NULL != out );
            sender.Watch( out );
            REQUIRE_TRUE( PumpUntilFlag( taker.accepted, 10000 ) );
            // as after any Accept: under way, nothing done yet
            ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_TRANSFERRING == taker.incoming->GetState() );
            ASSERT_TRUE( 0 == taker.incoming->GetBytesDone() );
            ASSERT_TRUE( PumpUntil( taker.completed, 1, 20000 ) && PumpUntil( sender.completed, 1, 10000 ) );
            ASSERT_TRUE( size == taker.incoming->GetBytesDone() && size == taker.incoming->GetResumeOffset() );
            ASSERT_TRUE( 1 == taker.progress && 0 == taker.failed );
            ASSERT_TRUE( size == out->GetResumeOffset() && size == out->GetBytesDone() );
            ASSERT_TRUE( Holds( target, content, size ) && NoLeftovers( target ) );
        }
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        ::chmod( CORE::RelativePath( kept ).C_String(), 0700 );
        #endif
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Target of the same size with other content: the transfer goes as ever" )
    try
    {
        CTransferFolder folder( "samesize" );
        const CORE::CString source = folder.File( "source" );
        const CORE::CString target = folder.File( "target" );
        const UInt32 size = 1024 * 1024 + 7;
        CORE::CDynamicBuffer content;
        Pattern( content, size, 112 );
        CORE::CDynamicBuffer other;
        Pattern( other, size, 113 );
        REQUIRE_TRUE( Put( source, content, size ) && Put( target, other, size ) );
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "samesize", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        CTaker taker( target );
        taker.Listen( group[ 1 ] );
        UInt64 resumeOffset = 0;
        ASSERT_TRUE( Send( group, taker, source, resumeOffset ) );
        ASSERT_TRUE( 0 == resumeOffset && Holds( target, content, size ) && NoLeftovers( target ) );

        // a part file that holds some of it goes before the target
        REQUIRE_TRUE( LeavePartial( target, content, size, size / 2, size / 2 ) );
        ASSERT_TRUE( Send( group, taker, source, resumeOffset ) );
        ASSERT_TRUE( size / 2 == resumeOffset && Holds( target, content, size ) && NoLeftovers( target ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Target that changes while it is hashed: it is sent" )
    try
    {
        CTransferFolder folder( "changing" );
        const CORE::CString source = folder.File( "source" );
        const CORE::CString target = folder.File( "target" );
        REQUIRE_TRUE( PutZeros( source, ZerosSize ) && PutZeros( target, ZerosSize ) );
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "changing", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        CTaker taker( target );
        taker.Listen( group[ 1 ] );
        CTaker sender;
        DRN::CDRNBulkTransfer* out = group[ 0 ].GetBulkTransfers().OfferFile( 2, "n", source );
        REQUIRE_TRUE( GUCEF_NULL != out );
        sender.Watch( out );
        REQUIRE_TRUE( PumpUntilFlag( taker.accepted, 30000 ) );
        {
            CORE::CFileAccess file( target, "r+b" );
            const UInt8 other = 1;
            REQUIRE_TRUE( file.Opened() && 1 == file.Write( &other, 1, 1 ) );
        }
        ASSERT_TRUE( PumpUntil( taker.completed, 1, 120000 ) && PumpUntil( sender.completed, 1, 10000 ) );
        ASSERT_TRUE( 0 == out->GetResumeOffset() && NoLeftovers( target ) );
        CORE::CFileAccess file( target, "rb" );
        UInt8 first = 1;
        ASSERT_TRUE( file.Opened() && ZerosSize == file.GetSize() && 1 == file.Read( &first, 1, 1 ) && 0 == first );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cancel, disconnect and the end of a node while the target is hashed" )
    try
    {
        CTransferFolder folder( "stopped" );
        const CORE::CString source = folder.File( "source" );
        const CORE::CString target = folder.File( "target" );
        REQUIRE_TRUE( PutZeros( source, ZerosSize ) && PutZeros( target, ZerosSize ) );
        for ( UInt32 how=0; how<3; ++how )
        {
            CTaker taker( target );
            CTaker sender;
            CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "stopped", "udp" );
            REQUIRE_TRUE( group.Start( 2 ) );
            taker.Listen( group[ 1 ] );
            DRN::CDRNBulkTransfer* out = group[ 0 ].GetBulkTransfers().OfferFile( 2, "n", source );
            REQUIRE_TRUE( GUCEF_NULL != out );
            sender.Watch( out );
            REQUIRE_TRUE( PumpUntilFlag( taker.accepted, 30000 ) );
            REQUIRE_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_TRANSFERRING == taker.incoming->GetState() && 0 == taker.incoming->GetBytesDone() );
            if ( 0 == how )
            {
                taker.incoming->Reject();   // too late, as after any Accept
                ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_TRANSFERRING == taker.incoming->GetState() );
                taker.incoming->Cancel();
                ASSERT_TRUE( PumpUntil( taker.failed, 1, 10000 ) && PumpUntil( sender.failed, 1, 10000 ) );
                PumpFor( 1000 );            // the hash comes in to a transfer that is over
                ASSERT_TRUE( 0 == taker.completed && 1 == taker.failed );
            }
            else
            if ( 1 == how )
            {
                out->Cancel();
                ASSERT_TRUE( PumpUntil( taker.failed, 1, 10000 ) );
                ASSERT_TRUE( group[ 1 ].GetBulkTransfers().Release( taker.incoming ) );
                PumpFor( 1000 );
            }
            group.Stop();                   // at once when how is 2
            ASSERT_TRUE( NoLeftovers( target ) && ZerosSize == CORE::FileSize( target ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Target that is there already: a sender of the messages alone is told where to end, also when it offers again" )
    try
    {
        CTransferFolder folder( "oldsender" );
        const CORE::CString target = folder.File( "target" );
        const UInt32 size = 2 * 1024 * 1024;
        CORE::CDynamicBuffer content;
        Pattern( content, size, 114 );
        UInt8 digest[ CORE::CSha256::DigestSize ];
        Sha( content, size, digest );
        REQUIRE_TRUE( Put( target, content, size ) );
        COldSender oldSender;
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "oldsender", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        CTaker taker( target );
        taker.Listen( group[ 1 ] );
        REQUIRE_TRUE( oldSender.TakeOver( group[ 0 ] ) );

        // one that does not know of going on
        REQUIRE_TRUE( COldSender::Offer( group[ 0 ], 7, size, digest, false ) );
        ASSERT_TRUE( PumpUntil( oldSender.dones, 1, 20000 ) );
        ASSERT_TRUE( 1 == oldSender.accepts && size == oldSender.acceptedOffset && oldSender.hashOk && 0 == oldSender.cancels );
        ASSERT_TRUE( PumpUntil( taker.completed, 1, 10000 ) );

        // one that does, and offers again as the way to it changed: it may not have heard any of it
        REQUIRE_TRUE( COldSender::Offer( group[ 0 ], 8, size, digest, true ) );
        ASSERT_TRUE( PumpUntil( oldSender.dones, 2, 20000 ) );
        REQUIRE_TRUE( COldSender::Offer( group[ 0 ], 8, size, digest, true ) );
        ASSERT_TRUE( PumpUntil( oldSender.dones, 3, 10000 ) );
        ASSERT_TRUE( 3 == oldSender.accepts && size == oldSender.acceptedOffset );
        // also once the application let go of the transfer
        REQUIRE_TRUE( group[ 1 ].GetBulkTransfers().Release( taker.incoming ) );
        REQUIRE_TRUE( COldSender::Offer( group[ 0 ], 8, size, digest, true ) );
        ASSERT_TRUE( PumpUntil( oldSender.dones, 4, 10000 ) );
        ASSERT_TRUE( 4 == oldSender.accepts && size == oldSender.acceptedOffset && Holds( target, content, size ) );

        // offered again while the target is hashed: it is not asked to begin, and what it sends unasked is left alone
        const CORE::CString zeros = folder.File( "zeros" );
        REQUIRE_TRUE( PutZeros( zeros, ZerosSize ) );
        CORE::CSha256 sha;
        {
            CORE::CDynamicBuffer block( 1024 * 1024, false );
            block.SetDataSize( 1024 * 1024 );
            block.SetBytes( 0 );
            for ( UInt32 done=0; done<ZerosSize; done+=1024 * 1024 )
                sha.Update( block.GetConstBufferPtr(), 1024 * 1024 );
            sha.Final( digest );
        }
        taker.targetPath = zeros;
        taker.accepted = false;
        REQUIRE_TRUE( COldSender::Offer( group[ 0 ], 9, ZerosSize, digest, true ) );
        REQUIRE_TRUE( PumpUntilFlag( taker.accepted, 30000 ) );
        REQUIRE_TRUE( COldSender::Offer( group[ 0 ], 9, ZerosSize, digest, true ) );
        REQUIRE_TRUE( COldSender::Chunk( group[ 0 ], 9 ) );
        ASSERT_TRUE( PumpUntil( oldSender.dones, 5, 60000 ) );
        ASSERT_TRUE( 5 == oldSender.accepts && ZerosSize == oldSender.acceptedOffset );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
RunReleaseTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Transfers released in the event of their failure: when the source is cut short, each of them fails and the others go on" )
    try
    {
        static const UInt32 Files = 5;
        CTransferFolder folder( "released" );
        const UInt32 size = 6 * 1024 * 1024;
        CORE::CDynamicBuffer content;
        Pattern( content, size, 61 );
        CTaker takers[ Files ];
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "released", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        CReleaser sender( group[ 0 ].GetBulkTransfers() );
        for ( UInt32 i=0; i<Files; ++i )
        {
            CTaker offers;
            offers.isAsked = true;
            offers.Listen( group[ 1 ] );
            const CORE::CString source = folder.File( "source" + CORE::ToString( i ) );
            REQUIRE_TRUE( Put( source, content, size ) );
            DRN::CDRNBulkTransfer* out = group[ 0 ].GetBulkTransfers().OfferFile( 2, "n", source );
            REQUIRE_TRUE( GUCEF_NULL != out );
            sender.Watch( *out );
            CBytesDone offered( offers.incoming, 0 );
            REQUIRE_TRUE( PumpUntil( offered, 30000 ) );
            takers[ i ].incoming = offers.incoming;
            takers[ i ].Watch( offers.incoming );
        }

        // the last one stays whole
        for ( UInt32 i=0; i+1<Files; ++i )
            REQUIRE_TRUE( CORE::TruncateFile( folder.File( "source" + CORE::ToString( i ) ), 1000 ) );
        for ( UInt32 i=0; i<Files; ++i )
            ASSERT_TRUE( takers[ i ].incoming->Accept() );
        ASSERT_TRUE( PumpUntil( sender.failed, Files - 1, 30000 ) );
        ASSERT_TRUE( PumpUntil( sender.completed, 1, 60000 ) );
        ASSERT_TRUE( Files - 1 == sender.failed && Files - 1 == sender.released );
        for ( UInt32 i=0; i<Files; ++i )
            ASSERT_TRUE( PumpUntil( i+1 < Files ? takers[ i ].failed : takers[ i ].completed, 1, 10000 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Transfers released in the event of their failure: when the member leaves or the session closes every one is told" )
    try
    {
        for ( UInt32 closes=0; closes<2; ++closes )
        {
            CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "left", "udp" );
            REQUIRE_TRUE( group.Start( 2 ) );
            CReleaser sender( group[ 0 ].GetBulkTransfers() );
            CORE::CDynamicBuffer content;
            Pattern( content, 1000, 62 );
            for ( UInt32 i=0; i<5; ++i )
            {
                DRN::CDRNBulkTransfer* out = group[ 0 ].GetBulkTransfers().OfferData( 2, "n", content );
                REQUIRE_TRUE( GUCEF_NULL != out );
                sender.Watch( *out );
            }
            group[ 0 != closes ? 0 : 1 ].Leave();
            ASSERT_TRUE( PumpUntil( sender.failed, 5, 10000 ) );
            ASSERT_TRUE( 5 == sender.failed && 5 == sender.released );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Transfer canceled and released in the event of its progress when its target was there already" )
    try
    {
        CTransferFolder folder( "progress" );
        const CORE::CString source = folder.File( "source" );
        const CORE::CString target = folder.File( "target" );
        CORE::CDynamicBuffer content;
        Pattern( content, 100000, 63 );
        REQUIRE_TRUE( Put( source, content, 100000 ) && Put( target, content, 100000 ) );
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "progress", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        CTaker taker( target );
        CReleaser releaser( group[ 1 ].GetBulkTransfers(), true );
        taker.Listen( group[ 1 ] );
        REQUIRE_TRUE( GUCEF_NULL != group[ 0 ].GetBulkTransfers().OfferFile( 2, "n", source ) );
        REQUIRE_TRUE( PumpUntilFlag( taker.accepted, 30000 ) );
        releaser.Watch( *taker.incoming );
        ASSERT_TRUE( PumpUntil( releaser.failed, 1, 30000 ) );
        PumpFor( 50 );
        ASSERT_TRUE( 1 == releaser.released && 0 == releaser.completed && 0 == taker.completed );
        ASSERT_TRUE( Holds( target, content, 100000 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
RunMinorTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Transfers both ways between nodes with and without the features of a link, over each channel and with loss" )
    try
    {
        REQUIRE_TRUE( EnsureHashCodecPluginLoaded() );
        static const char* const Channels[][ 2 ] = { { "udp", "" }, { "lossy-udp", "?loss=0.03&reorder=0.05&delay=5&seed=5" }, { "tcp", "" }, { "websocket", "" } };
        CTransferFolder folder( "minors" );
        const UInt32 size = 1200000;
        CORE::CDynamicBuffer content;
        Pattern( content, size, 71 );
        const CORE::CString source = folder.File( "source" );
        REQUIRE_TRUE( Put( source, content, size ) );
        for ( UInt32 i=0; i<12; ++i )
        {
            const UInt32 mix = 1 + i % 3;
            CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "minors", Channels[ i / 3 ][ 0 ], Channels[ i / 3 ][ 1 ] );
            group.nodeSettings.m_protocolMinor = 0 != ( mix & 1 ) ? DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES : DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;
            REQUIRE_TRUE( group.Start( 1 ) );
            group.nodeSettings.m_protocolMinor = 0 != ( mix & 2 ) ? DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES : DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;
            REQUIRE_TRUE( group.AddMember() );
            CTaker takers[ 2 ];
            CTaker senders[ 2 ];
            for ( UInt32 e=0; e<2; ++e )
            {
                takers[ e ].targetPath = folder.File( "target" + CORE::ToString( i ) + "_" + CORE::ToString( e ) );
                takers[ e ].Listen( group[ 1 - e ] );
                DRN::CDRNBulkTransfer* out = group[ e ].GetBulkTransfers().OfferFile( group[ 1 - e ].GetLocalPeerId(), "n", source );
                REQUIRE_TRUE( GUCEF_NULL != out );
                senders[ e ].Watch( out );
            }
            for ( UInt32 e=0; e<2; ++e )
            {
                ASSERT_TRUE( PumpUntil( takers[ e ].completed, 1, 30000 ) && PumpUntil( senders[ e ].completed, 1, 10000 ) );
                ASSERT_TRUE( Holds( takers[ e ].targetPath, content, size ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
RunWindowTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Transfer window: a sender keeps 64 packets under way, and the bytes a link allows when it says so" )
    try
    {
        const UInt64 allowances[ 3 ] = { 0, 256 * Chunk, 8 * Chunk };
        for ( UInt32 i=0; i<3; ++i )
        {
            CFixedAllowance window( allowances[ i ] );
            CUnblock unblock;
            CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "window", "lossy-udp" );
            REQUIRE_TRUE( group.Start( 2 ) );
            group[ 0 ].GetBulkTransfers().SetTransferWindow( &window );
            CTaker taker;
            taker.Listen( group[ 1 ] );
            CORE::CDynamicBuffer blob;
            Pattern( blob, 8 * 1024 * 1024, 3 );
            DRN::CDRNBulkTransfer* out = group[ 0 ].GetBulkTransfers().OfferData( 2, "blob", blob );
            REQUIRE_TRUE( GUCEF_NULL != out );
            CBytesDone started( taker.incoming, Chunk );
            REQUIRE_TRUE( PumpUntil( started, 20000 ) );
            // nothing arrives and nothing is acknowledged: the sender fills its window and waits
            CDRNLossyChannel::SetBlocked( group.endpoints[ 0 ].GetPort(), group.endpoints[ 1 ].GetPort(), true );
            PumpFor( 1000 );
            DRN::CDRNPeerLinkPtr link = group[ 0 ].GetLinkToMember( 2 );
            REQUIRE_TRUE( !link.IsNULL() );
            // messages of the session wait there as well, and the last chunk may go beyond
            const UInt32 packets = link->GetUnackedCount();
            const UInt64 bytes = link->GetKeptSendBytes();
            const bool fits = 0 == allowances[ i ] ? packets >= 64 && packets < 64 + 40 : bytes >= allowances[ i ] && bytes < allowances[ i ] + 2 * Chunk;
            ASSERT_TRUE( fits );
            out->Cancel();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
RunTurnTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Transfers over the same link take turns, to a member and through the host" )
    try
    {
        // rate in bytes per second: the four of them have to share the line
        for ( UInt32 throughHost=0; throughHost<2; ++throughHost )
        {
            CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "turns", "lossy-mem", "?delay=5&rate=2500000&queue=65536" );
            REQUIRE_TRUE( group.Start( 3 ) );
            const UInt32 from = throughHost;
            const UInt32 to = 0 != throughHost ? 2 : 1;
            CORE::CDynamicBuffer blob;
            Pattern( blob, 1024 * 1024, 7 );
            GUCEF::vector< DRN::CDRNBulkTransfer* > incoming;
            CTaker takers[ 4 ];
            for ( UInt32 i=0; i<4; ++i )
            {
                CTaker offered;
                offered.Listen( group[ to ] );
                REQUIRE_TRUE( GUCEF_NULL != group[ from ].GetBulkTransfers().OfferData( to + 1, "blob", blob ) );
                CBytesDone started( offered.incoming, 0 );
                REQUIRE_TRUE( PumpUntil( started, 20000 ) );
                takers[ i ].Watch( offered.incoming );
                incoming.push_back( offered.incoming );
            }
            UInt32 done = 0;
            for ( const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 30000; 0 == done && DRN::CDRNClock::NowInMilliseconds() < end; )
            {
                PumpFor( 1 );
                for ( UInt32 i=0; i<4; ++i )
                    done += takers[ i ].completed;
            }
            REQUIRE_TRUE( done > 0 );

            // the first one that is done leaves the others not far behind
            for ( UInt32 i=0; i<4; ++i )
                ASSERT_TRUE( incoming[ i ]->GetBytesDone() > 1024 * 1024 / 2 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
RunMemoryTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Transfer from memory: a shared buffer is not copied, a plain one once, and several members get it" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "shared", "udp" );
        REQUIRE_TRUE( group.Start( 3 ) );
        CTaker taker2;
        CTaker taker3;
        taker2.Listen( group[ 1 ] );
        taker3.Listen( group[ 2 ] );

        DRN::TDRNBulkDataPtr shared( GUCEF_NEW CORE::CDynamicBuffer() );
        Pattern( *shared, 300000, 17 );
        DRN::CDRNBulkTransfer* out2 = group[ 0 ].GetBulkTransfers().OfferData( 2, "a", shared );
        DRN::CDRNBulkTransfer* out3 = group[ 0 ].GetBulkTransfers().OfferData( 3, "a", shared );
        REQUIRE_TRUE( GUCEF_NULL != out2 && GUCEF_NULL != out3 );
        ASSERT_TRUE( &out2->GetReceivedData() == shared.GetPointerAlways() );
        ASSERT_TRUE( &out3->GetReceivedData() == shared.GetPointerAlways() );

        CORE::CDynamicBuffer plain;
        Pattern( plain, 100000, 18 );
        CORE::CDynamicBuffer original( plain );
        DRN::CDRNBulkTransfer* outCopy = group[ 0 ].GetBulkTransfers().OfferData( 2, "b", plain );
        REQUIRE_TRUE( GUCEF_NULL != outCopy );
        ASSERT_TRUE( outCopy->GetReceivedData().GetConstBufferPtr() != plain.GetConstBufferPtr() );
        Pattern( plain, 100000, 19 );   // the copy is the transfer's, the application goes on with its own

        ASSERT_TRUE( PumpUntil( taker2.completed, 2, 30000 ) );
        ASSERT_TRUE( PumpUntil( taker3.completed, 1, 30000 ) );
        REQUIRE_TRUE( GUCEF_NULL != taker3.incoming && GUCEF_NULL != taker2.incoming );
        ASSERT_TRUE( taker3.incoming->GetReceivedData() == *shared );
        ASSERT_TRUE( taker2.incoming->GetReceivedData() == original );     // the last offer of member 2

        ASSERT_TRUE( GUCEF_NULL == group[ 0 ].GetBulkTransfers().OfferData( 2, "none", DRN::TDRNBulkDataPtr() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_PERF_TESTCASE( "Transfer from memory: how long offering 64 MB holds up the caller" )
    try
    {
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "offertime", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        CORE::CDynamicBuffer blob;
        Pattern( blob, 64 * 1024 * 1024, 7 );
        DRN::TDRNBulkDataPtr shared( GUCEF_NEW CORE::CDynamicBuffer( blob ) );
        for ( UInt32 i=0; i<6; ++i )
        {
            const bool isShared = 0 != ( i & 1 );
            const UInt64 start = DRN::CDRNClock::NowInMicroseconds();
            DRN::CDRNBulkTransfer* out = isShared ? group[ 0 ].GetBulkTransfers().OfferData( 2, "blob", shared )
                                                  : group[ 0 ].GetBulkTransfers().OfferData( 2, "blob", blob );
            const UInt64 took = DRN::CDRNClock::NowInMicroseconds() - start;
            REQUIRE_TRUE( GUCEF_NULL != out );
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "OfferData of 64 MB " << ( isShared ? "shared" : "copied" ) << " took " << took << " us" );
            if ( isShared )
                ASSERT_TRUE( took < 10000 );
            PumpFor( 300 );
            out->Cancel();
            group[ 0 ].GetBulkTransfers().Release( out );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
RunFileTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Transfer to file: sizes around a chunk arrive at two members over a way that loses and reorders" )
    try
    {
        CTransferFolder folder( "sizes" );
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "sizes", "lossy-udp", "?loss=0.05&dup=0.05&reorder=0.2" );
        REQUIRE_TRUE( group.Start( 3 ) );
        const UInt32 sizes[ 5 ] = { 0, 1, Chunk, Chunk + 1, 37 * Chunk + 5 };
        CORE::CDynamicBuffer content;
        Pattern( content, 37 * Chunk + 5, 21 );
        CORE::CDynamicBuffer old;
        Pattern( old, 500, 22 );
        for ( UInt32 i=0; i<5; ++i )
        {
            const CORE::CString source = folder.File( "source" + CORE::UInt32ToString( i ) );
            const CORE::CString target2 = folder.File( "two" + CORE::UInt32ToString( i ) );
            const CORE::CString target3 = folder.File( "three/new" + CORE::UInt32ToString( i ) );
            REQUIRE_TRUE( Put( source, content, sizes[ i ] ) );
            REQUIRE_TRUE( Put( target2, old, 500 ) );
            CTaker taker2( target2 );
            CTaker taker3( target3 );
            taker2.Listen( group[ 1 ] );
            taker3.Listen( group[ 2 ] );
            DRN::CDRNBulkTransfer* out2 = group[ 0 ].GetBulkTransfers().OfferFile( 2, "n", source );
            DRN::CDRNBulkTransfer* out3 = group[ 0 ].GetBulkTransfers().OfferFile( 3, "n", source );
            REQUIRE_TRUE( GUCEF_NULL != out2 && GUCEF_NULL != out3 );
            ASSERT_TRUE( PumpUntil( taker2.completed, 1, 60000 ) );
            ASSERT_TRUE( PumpUntil( taker3.completed, 1, 60000 ) );
            ASSERT_TRUE( Holds( target2, content, sizes[ i ] ) && NoLeftovers( target2 ) );
            ASSERT_TRUE( Holds( target3, content, sizes[ i ] ) && NoLeftovers( target3 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Transfer to file: cancel and disconnect leave the target as it was, the next attempt goes on" )
    try
    {
        CTransferFolder folder( "resume" );
        const CORE::CString source = folder.File( "source" );
        const CORE::CString target = folder.File( "target" );
        const UInt32 size = 9 * 1024 * 1024 + 3;
        CORE::CDynamicBuffer content;
        Pattern( content, size, 31 );
        CORE::CDynamicBuffer old;
        Pattern( old, 70000, 32 );
        REQUIRE_TRUE( Put( source, content, size ) );
        REQUIRE_TRUE( Put( target, old, 70000 ) );

        UInt64 resumed = 0;
        for ( UInt32 attempt=0; attempt<3; ++attempt )
        {
            CUnblock unblock;
            CTaker taker( target );
            CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "resume", "lossy-udp", "?loss=0.02" );
            REQUIRE_TRUE( group.Start( 2 ) );
            taker.Listen( group[ 1 ] );
            DRN::CDRNBulkTransfer* out = group[ 0 ].GetBulkTransfers().OfferFile( 2, "n", source );
            REQUIRE_TRUE( GUCEF_NULL != out );
            CBytesDone far( taker.incoming, ( attempt + 1 ) * 5 * 512 * 1024 );
            REQUIRE_TRUE( PumpUntil( far, 30000 ) );
            const UInt64 offset = out->GetResumeOffset();
            ASSERT_TRUE( 0 == attempt ? 0 == offset : offset > resumed );
            resumed = offset;
            // what a process that ends here would go on from: the record follows the transfer
            const UInt64 received = taker.incoming->GetBytesDone();
            ASSERT_TRUE( received >= size || Recorded( target ) + 2 * DRN::CDRNBulkPartialFile::RecordInterval > received );
            if ( 0 == attempt )
            {
                // cancelled by the sender
                out->Cancel();
                ASSERT_TRUE( PumpUntil( taker.failed, 1, 10000 ) );
            }
            else
            if ( 1 == attempt )
            {
                // the receiver is gone without a word, as its node stops
                group.nodes[ 1 ]->Stop();
            }
            else
            {
                // and it all goes on to the end
                ASSERT_TRUE( PumpUntil( taker.completed, 1, 60000 ) );
                ASSERT_TRUE( Holds( target, content, size ) && NoLeftovers( target ) );
                continue;
            }
            group.Stop();
            ASSERT_TRUE( Holds( target, old, 70000 ) );
            ASSERT_TRUE( CORE::FileExists( DRN::CDRNBulkPartialFile::GetRecordPath( target ) ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Transfer to file: a process that ended after any step leaves the old file, and the next attempt completes it" )
    try
    {
        CTransferFolder folder( "killpoints" );
        const CORE::CString source = folder.File( "source" );
        const UInt32 size = 3 * 1024 * 1024 + 100;
        const UInt32 half = 1536 * 1024;
        CORE::CDynamicBuffer content;
        Pattern( content, size, 41 );
        CORE::CDynamicBuffer old;
        Pattern( old, 1000, 42 );
        REQUIRE_TRUE( Put( source, content, size ) );
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "kill", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );

        enum TStep
        {
            PART_WITHOUT_RECORD, RECORD_EMPTY, WRITTEN_NOT_RECORDED, RECORDED, RECORD_AHEAD_OF_PART, PART_LONGER,
            RECORD_DAMAGED, RECORD_CUT_SHORT, OTHER_CONTENT, ALL_THERE, RENAMED_RECORD_LEFT, STEP_COUNT
        };
        for ( UInt32 step=0; step<STEP_COUNT; ++step )
        {
            const CORE::CString target = folder.File( "target" + CORE::UInt32ToString( step ) );
            const CORE::CString part = DRN::CDRNBulkPartialFile::GetPartPath( target );
            const CORE::CString record = DRN::CDRNBulkPartialFile::GetRecordPath( target );
            REQUIRE_TRUE( Put( target, old, 1000 ) );
            UInt64 expected = 0;
            switch ( step )
            {
                case PART_WITHOUT_RECORD: REQUIRE_TRUE( Put( part, old, 1000 ) ); break;
                case RECORD_EMPTY: REQUIRE_TRUE( LeavePartial( target, content, size, half, 0 ) && Put( record, old, 0 ) ); break;
                case WRITTEN_NOT_RECORDED: REQUIRE_TRUE( LeavePartial( target, content, size, half, 0 ) ); break;
                case RECORDED: REQUIRE_TRUE( LeavePartial( target, content, size, half + 5000, half ) ); expected = half; break;
                case RECORD_AHEAD_OF_PART: REQUIRE_TRUE( LeavePartial( target, content, size, half, half ) && CORE::TruncateFile( part, half - 1 ) ); break;
                case PART_LONGER: REQUIRE_TRUE( LeavePartial( target, content, size, half, half ) && CORE::TruncateFile( part, size + 1 ) ); break;
                case RECORD_DAMAGED:
                {
                    REQUIRE_TRUE( LeavePartial( target, content, size, half, half ) );
                    CORE::CFileAccess file( record, "r+b" );
                    const UInt8 other = 0x55;
                    REQUIRE_TRUE( file.Opened() && 0 == file.Setpos( 46 ) && 1 == file.Write( &other, 1, 1 ) );
                    break;
                }
                case RECORD_CUT_SHORT: REQUIRE_TRUE( LeavePartial( target, content, size, half, half ) && CORE::TruncateFile( record, 20 ) ); break;
                case OTHER_CONTENT:
                {
                    CORE::CDynamicBuffer other;
                    Pattern( other, size, 43 );
                    REQUIRE_TRUE( LeavePartial( target, other, size, half, half ) );
                    break;
                }
                case ALL_THERE: REQUIRE_TRUE( LeavePartial( target, content, size, size, size ) ); expected = size; break;
                case RENAMED_RECORD_LEFT: REQUIRE_TRUE( LeavePartial( target, content, size, size, size ) && CORE::MoveFileAtomically( part, target, true ) ); expected = size; break;
                default: break;
            }
            // whatever was left beside it, the file of the application is whole
            ASSERT_TRUE( RENAMED_RECORD_LEFT == step ? Holds( target, content, size ) : Holds( target, old, 1000 ) );

            CTaker taker( target );
            taker.Listen( group[ 1 ] );
            UInt64 resumeOffset = 0;
            ASSERT_TRUE( Send( group, taker, source, resumeOffset ) );
            ASSERT_TRUE( expected == resumeOffset );
            ASSERT_TRUE( Holds( target, content, size ) && NoLeftovers( target ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Transfer to file: a source that changes while it is sent does not reach the target" )
    try
    {
        CTransferFolder folder( "changes" );
        const CORE::CString source = folder.File( "source" );
        const CORE::CString target = folder.File( "target" );
        const UInt32 size = 8 * 1024 * 1024;
        CORE::CDynamicBuffer content;
        Pattern( content, size, 51 );
        CORE::CDynamicBuffer changed;
        Pattern( changed, size, 52 );
        REQUIRE_TRUE( Put( target, changed, 900 ) );
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "changes", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        for ( UInt32 shorter=0; shorter<2; ++shorter )
        {
            REQUIRE_TRUE( Put( source, content, size ) );
            CTaker taker( target );
            CTaker sender;
            taker.Listen( group[ 1 ] );
            DRN::CDRNBulkTransfer* out = group[ 0 ].GetBulkTransfers().OfferFile( 2, "n", source );
            REQUIRE_TRUE( GUCEF_NULL != out );
            sender.Watch( out );
            CBytesDone started( taker.incoming, Chunk );
            REQUIRE_TRUE( PumpUntil( started, 30000 ) );
            REQUIRE_TRUE( 0 != shorter ? CORE::TruncateFile( source, 1000 ) : Put( source, changed, size ) );
            ASSERT_TRUE( PumpUntil( taker.failed, 1, 60000 ) );
            ASSERT_TRUE( PumpUntil( sender.failed, 1, 10000 ) );
            ASSERT_TRUE( Holds( target, changed, 900 ) );
            if ( 0 == shorter )
                ASSERT_TRUE( NoLeftovers( target ) );
        }
        // the next attempt, with the source as it is offered, starts clean and completes
        REQUIRE_TRUE( Put( source, content, size ) );
        CTaker taker( target );
        taker.Listen( group[ 1 ] );
        UInt64 resumeOffset = 0;
        ASSERT_TRUE( Send( group, taker, source, resumeOffset ) );
        ASSERT_TRUE( Holds( target, content, size ) && NoLeftovers( target ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Transfer to file: one at a time into a file, and a target that is a folder or cannot be written is refused" )
    try
    {
        CTransferFolder folder( "refused" );
        const CORE::CString source = folder.File( "source" );
        CORE::CDynamicBuffer content;
        Pattern( content, 100000, 61 );
        REQUIRE_TRUE( Put( source, content, 100000 ) );
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "refused", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        {
            CTaker taker;       // accepts below, by hand
            CTaker first( folder.File( "same" ) );
            first.Listen( group[ 1 ] );
            REQUIRE_TRUE( GUCEF_NULL != group[ 0 ].GetBulkTransfers().OfferData( 2, "n", content ) );
            REQUIRE_TRUE( PumpUntilFlag( first.accepted, 10000 ) );
            DRN::CDRNBulkTransfer* one = first.incoming;
            first.targetPath = folder.File( "other" );
            first.accepted = false;
            REQUIRE_TRUE( GUCEF_NULL != group[ 0 ].GetBulkTransfers().OfferData( 2, "m", content ) );
            ASSERT_TRUE( PumpUntilFlag( first.accepted, 10000 ) );
            ASSERT_TRUE( one != first.incoming );
            ASSERT_TRUE( PumpUntil( first.completed, 2, 30000 ) );
        }
        {
            CTaker twice( folder.File( "twice" ) );
            twice.Listen( group[ 1 ] );
            REQUIRE_TRUE( GUCEF_NULL != group[ 0 ].GetBulkTransfers().OfferData( 2, "n", content ) );
            REQUIRE_TRUE( GUCEF_NULL != group[ 0 ].GetBulkTransfers().OfferData( 2, "m", content ) );
            ASSERT_TRUE( PumpUntil( twice.completed, 1, 30000 ) );
            // the second offer was refused while the first one was received, and stays offered
            REQUIRE_TRUE( GUCEF_NULL != twice.incoming );
            ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_OFFERED == twice.incoming->GetState() );
            ASSERT_TRUE( twice.incoming->Accept( folder.File( "twice" ) ) );
            ASSERT_TRUE( PumpUntil( twice.completed, 2, 30000 ) );
        }
        {
            REQUIRE_TRUE( CORE::CreateDirs( folder.File( "isfolder" ) ) );
            CTaker taker( folder.File( "isfolder" ) );
            taker.Listen( group[ 1 ] );
            CTaker sender;
            DRN::CDRNBulkTransfer* out = group[ 0 ].GetBulkTransfers().OfferData( 2, "n", content );
            REQUIRE_TRUE( GUCEF_NULL != out );
            sender.Watch( out );
            ASSERT_TRUE( PumpUntil( sender.failed, 1, 10000 ) );
            ASSERT_TRUE( !taker.accepted && NoLeftovers( folder.File( "isfolder" ) ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    GUCEF_TESTFW_TESTCASE( "Transfer to file: a folder without write access, and one that loses it before the rename" )
    try
    {
        CTransferFolder folder( "access" );
        const CORE::CString source = folder.File( "source" );
        const CORE::CString closed = folder.File( "closed" );
        const CORE::CString target = CORE::CombinePath( closed, "target" );
        const UInt32 size = 4 * 1024 * 1024;
        CORE::CDynamicBuffer content;
        Pattern( content, size, 71 );
        CORE::CDynamicBuffer old;
        Pattern( old, 800, 72 );
        REQUIRE_TRUE( Put( source, content, size ) && CORE::CreateDirs( closed ) && Put( target, old, 800 ) );
        const CORE::CString nativeClosed = CORE::RelativePath( closed );
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "access", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        {
            REQUIRE_TRUE( 0 == ::chmod( nativeClosed.C_String(), 0500 ) );
            CTaker taker( target );
            taker.Listen( group[ 1 ] );
            REQUIRE_TRUE( GUCEF_NULL != group[ 0 ].GetBulkTransfers().OfferFile( 2, "n", source ) );
            ASSERT_TRUE( PumpUntil( taker.failed, 1, 10000 ) );
            ASSERT_TRUE( !taker.accepted && Holds( target, old, 800 ) );
            ::chmod( nativeClosed.C_String(), 0700 );
        }
        {
            CTaker taker( target );
            taker.Listen( group[ 1 ] );
            REQUIRE_TRUE( GUCEF_NULL != group[ 0 ].GetBulkTransfers().OfferFile( 2, "n", source ) );
            CBytesDone started( taker.incoming, Chunk );
            REQUIRE_TRUE( PumpUntil( started, 10000 ) );
            REQUIRE_TRUE( 0 == ::chmod( nativeClosed.C_String(), 0500 ) );
            ASSERT_TRUE( PumpUntil( taker.failed, 1, 30000 ) );
            ASSERT_TRUE( 0 <= taker.lastFailure.HasSubstr( "in place" ) );
            ::chmod( nativeClosed.C_String(), 0700 );
            ASSERT_TRUE( Holds( target, old, 800 ) );
        }
        {
            // all of it arrived before: only the rename is left to do
            CTaker taker( target );
            taker.Listen( group[ 1 ] );
            UInt64 resumeOffset = 0;
            ASSERT_TRUE( Send( group, taker, source, resumeOffset ) );
            ASSERT_TRUE( size == resumeOffset && Holds( target, content, size ) && NoLeftovers( target ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Transfer to file: a disk that takes no more leaves the target, and the transfer goes on once there is room" )
    try
    {
        CTransferFolder folder( "full" );
        const CORE::CString source = folder.File( "source" );
        const CORE::CString target = folder.File( "target" );
        const UInt32 size = 5 * 1024 * 1024;
        CORE::CDynamicBuffer content;
        Pattern( content, size, 81 );
        CORE::CDynamicBuffer old;
        Pattern( old, 800, 82 );
        REQUIRE_TRUE( Put( source, content, size ) && Put( target, old, 800 ) );
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "full", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        {
            // no file of this process grows beyond the limit: writing fails as it does when the disk is full
            struct rlimit previous;
            REQUIRE_TRUE( 0 == ::getrlimit( RLIMIT_FSIZE, &previous ) );
            void (*previousHandler)( int ) = ::signal( SIGXFSZ, SIG_IGN );
            struct rlimit limit = previous;
            limit.rlim_cur = 2 * 1024 * 1024 + 500;
            REQUIRE_TRUE( 0 == ::setrlimit( RLIMIT_FSIZE, &limit ) );
            CTaker taker( target );
            taker.Listen( group[ 1 ] );
            DRN::CDRNBulkTransfer* out = group[ 0 ].GetBulkTransfers().OfferFile( 2, "n", source );
            const bool failed = GUCEF_NULL != out && PumpUntil( taker.failed, 1, 30000 );
            ::setrlimit( RLIMIT_FSIZE, &previous );
            ::signal( SIGXFSZ, previousHandler );
            ASSERT_TRUE( failed );
            ASSERT_TRUE( 0 <= taker.lastFailure.HasSubstr( "cannot write" ) );
            ASSERT_TRUE( Holds( target, old, 800 ) );
        }
        CTaker taker( target );
        taker.Listen( group[ 1 ] );
        UInt64 resumeOffset = 0;
        ASSERT_TRUE( Send( group, taker, source, resumeOffset ) );
        ASSERT_TRUE( resumeOffset > 0 && resumeOffset <= 2 * 1024 * 1024 + 500 );
        ASSERT_TRUE( Holds( target, content, size ) && NoLeftovers( target ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Transfer to file: a reader of the target keeps the old file, a link beside the target is not written through" )
    try
    {
        CTransferFolder folder( "inuse" );
        const CORE::CString source = folder.File( "source" );
        const CORE::CString target = folder.File( "target" );
        const CORE::CString elsewhere = folder.File( "elsewhere" );
        CORE::CDynamicBuffer content;
        Pattern( content, 200000, 91 );
        CORE::CDynamicBuffer old;
        Pattern( old, 800, 92 );
        REQUIRE_TRUE( Put( source, content, 200000 ) && Put( target, old, 800 ) && Put( elsewhere, old, 800 ) );
        REQUIRE_TRUE( CORE::CreateSymbolicLink( DRN::CDRNBulkPartialFile::GetPartPath( target ), elsewhere, false ) );
        REQUIRE_TRUE( CORE::CreateSymbolicLink( DRN::CDRNBulkPartialFile::GetRecordPath( target ), elsewhere, false ) );
        CORE::CFileAccess reader( target, "rb" );
        REQUIRE_TRUE( reader.Opened() );
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "inuse", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        CTaker taker( target );
        taker.Listen( group[ 1 ] );
        UInt64 resumeOffset = 0;
        ASSERT_TRUE( Send( group, taker, source, resumeOffset ) );
        ASSERT_TRUE( Holds( target, content, 200000 ) && Holds( elsewhere, old, 800 ) && NoLeftovers( target ) );
        UInt8 read[ 800 ];
        ASSERT_TRUE( 800 == reader.Read( read, 1, 800 ) && 0 == memcmp( read, old.GetConstBufferPtr(), 800 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif

    GUCEF_TESTFW_TESTCASE( "Transfer to file: a name that looks like a path leads nowhere, only the path of the application is used" )
    try
    {
        CTransferFolder folder( "names" );
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "names", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        REQUIRE_TRUE( CORE::CreateDirs( folder.File( "in" ) ) );
        const char* names[ 4 ] = { "../escaped", "..\\escaped", "/escaped", "escaped.drnbulkpart/../../escaped" };
        CORE::CDynamicBuffer content;
        Pattern( content, 1000, 95 );
        for ( UInt32 i=0; i<4; ++i )
        {
            const CORE::CString target = CORE::CombinePath( folder.File( "in" ), "file" + CORE::UInt32ToString( i ) );
            CTaker taker( target );
            taker.Listen( group[ 1 ] );
            REQUIRE_TRUE( GUCEF_NULL != group[ 0 ].GetBulkTransfers().OfferData( 2, names[ i ], content ) );
            ASSERT_TRUE( PumpUntil( taker.completed, 1, 30000 ) );
            REQUIRE_TRUE( GUCEF_NULL != taker.incoming );
            ASSERT_TRUE( taker.incoming->GetInfo().m_name == names[ i ] );
            ASSERT_TRUE( Holds( target, content, 1000 ) );
        }
        ASSERT_TRUE( !CORE::FileExists( folder.File( "escaped" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Transfer to file: a file above 4 GB goes on where it was, past the 32 bit offsets" )
    try
    {
        // both files are sparse: nothing near 4 GB is written
        CTransferFolder folder( "large" );
        const CORE::CString source = folder.File( "source" );
        const CORE::CString target = folder.File( "target" );
        const UInt64 there = ( (UInt64) 1 << 32 ) + 70000;
        const UInt64 size = there + 200000;
        CORE::CDynamicBuffer tail;
        Pattern( tail, 200000, 97 );
        REQUIRE_TRUE( Put( source, tail, 0 ) && CORE::TruncateFile( source, there ) );
        {
            CORE::CFileAccess file( source, "r+b" );
            REQUIRE_TRUE( file.Opened() && 0 == file.Setpos( there ) && 200000 == file.Write( tail.GetConstBufferPtr(), 1, 200000 ) );
        }
        UInt8 digest[ CORE::CSha256::DigestSize ];
        CORE::CSha256 sha;
        {
            CORE::CDynamicBuffer zeros( 1024 * 1024, false );
            zeros.SetDataSize( 1024 * 1024 );
            zeros.SetBytes( 0 );
            for ( UInt64 done=0; done<there; )
            {
                const UInt32 step = there - done < zeros.GetDataSize() ? (UInt32) ( there - done ) : zeros.GetDataSize();
                sha.Update( zeros.GetConstBufferPtr(), step );
                done += step;
            }
            sha.Update( tail.GetConstBufferPtr(), 200000 );
            sha.Final( digest );
        }
        {
            DRN::CDRNBulkPartialFile partial;
            UInt64 resumeOffset = 0;
            REQUIRE_TRUE( partial.Open( target, size, digest, resumeOffset ) );
            REQUIRE_TRUE( CORE::TruncateFile( partial.GetPartPath(), there ) );
            REQUIRE_TRUE( partial.Keep( there ) );
        }
        CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "large", "udp" );
        REQUIRE_TRUE( group.Start( 2 ) );
        CTaker taker( target );
        taker.Listen( group[ 1 ] );
        UInt64 resumeOffset = 0;
        ASSERT_TRUE( Send( group, taker, source, resumeOffset, 180000 ) );
        ASSERT_TRUE( there == resumeOffset && NoLeftovers( target ) );
        CORE::CFileAccess file( target, "rb" );
        CORE::CDynamicBuffer arrived( 200000, false );
        ASSERT_TRUE( file.Opened() && size == file.GetSize() && 0 == file.Setpos( there ) && 200000 == file.Read( arrived.GetBufferPtr(), 1, 200000 ) );
        ASSERT_TRUE( 0 == memcmp( arrived.GetConstBufferPtr(), tail.GetConstBufferPtr(), 200000 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Partial file: writing and recording allocate nothing once it is open" )
    try
    {
        if ( IsAllocationCountingAvailable() )
        {
            CTransferFolder folder( "allocations" );
            CORE::CDynamicBuffer content;
            Pattern( content, 64 * Chunk, 99 );
            UInt8 digest[ CORE::CSha256::DigestSize ];
            Sha( content, 64 * Chunk, digest );
            DRN::CDRNBulkPartialFile partial;
            UInt64 resumeOffset = 0;
            REQUIRE_TRUE( partial.Open( folder.File( "target" ), 64 * Chunk, digest, resumeOffset ) );
            REQUIRE_TRUE( partial.Write( 0, content.GetConstBufferPtr(), Chunk ) && partial.Keep( Chunk ) );
            bool ok = true;
            StartAllocationCounting();
            for ( UInt32 i=1; i<64; ++i )
                ok = partial.Write( i * Chunk, content.GetConstBufferPtr( i * Chunk ), Chunk ) && partial.Keep( ( i + 1 ) * Chunk ) && ok;
            const UInt32 allocations = StopAllocationCounting();
            ASSERT_TRUE( ok );
            ASSERT_TRUE( 0 == allocations );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformDRNTransferPacingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.TransferPacing" );

    RunWindowTests();
    RunReleaseTests();
    RunMinorTests();
    RunTurnTests();
    RunMemoryTests();
    RunFileTests();
    RunPresentTargetTests();
}

/*-------------------------------------------------------------------------*/
