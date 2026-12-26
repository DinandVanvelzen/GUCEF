/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNRECORDTARGET_H
#include "FuzzDRNRecordTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNRECORDTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNRECORDTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#include "FuzzDRNGuard.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#include "FuzzDRNReport.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

namespace {

/** A reader that takes bytes stays within them, and what it takes can be written and taken again */
template < class TRecord >
void
ReadRecord( const UInt8* data, UInt32 size )
{
    DRN::CDRNWireReader reader( data, size );
    TRecord record;
    if ( !record.Read( reader ) )
        return;
    if ( reader.GetPosition() > size )
        CFuzzDRNReport::Fail( "records: a reader went past its data" );
    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    record.Write( writer );
    DRN::CDRNWireReader again( buffer.GetConstBufferPtr(), writer.GetOffset() );
    TRecord copy;
    if ( !copy.Read( again ) )
        CFuzzDRNReport::Fail( "records: what was taken is refused once written again" );
}

/*-------------------------------------------------------------------------*/

template < class TRecord >
UInt32
WriteSample( CORE::CDynamicBuffer& buffer )
{
    TRecord record;
    DRN::CDRNWireWriter writer( buffer );
    record.Write( writer );
    return writer.GetOffset();
}

/*-------------------------------------------------------------------------*/

void
ReadTurn( const UInt8* data, UInt32 size )
{
    DRN::CDRNWireReader reader( data, size );
    DRN::CDRNLockstepSettings settings;
    DRN::CDRNLockstepTurn turn;
    if ( turn.Read( reader, settings ) && ( reader.GetPosition() > size || turn.GetCommandBytes() > size ) )
        CFuzzDRNReport::Fail( "records: a turn holds more than its data" );
}

/*-------------------------------------------------------------------------*/

UInt32
WriteTurnSample( CORE::CDynamicBuffer& buffer )
{
    DRN::CDRNLockstepTurn turn;
    turn.Clear( 5 );
    turn.AddCommand( 2, "move", 4 );
    turn.AddRosterChange( DRN::CDRNLockstepRosterChange() );
    DRN::CDRNWireWriter writer( buffer );
    turn.Write( writer );
    return writer.GetOffset();
}

/*-------------------------------------------------------------------------*/

void
ReadGridRuns( const UInt8* data, UInt32 size )
{
    static const CORE::TDataTableLogicalType types[] =
    {
        CORE::DATATABLE_TYPE_UNSUPPORTED, CORE::DATATABLE_TYPE_BOOL, CORE::DATATABLE_TYPE_INT32, CORE::DATATABLE_TYPE_UINT32,
        CORE::DATATABLE_TYPE_INT64, CORE::DATATABLE_TYPE_FLOAT32, CORE::DATATABLE_TYPE_FLOAT64, CORE::DATATABLE_TYPE_UTF8,
        CORE::DATATABLE_TYPE_BINARY, CORE::DATATABLE_TYPE_DATE
    };
    CFuzzDRNInput input( data, size );
    CORE::TDataTableLogicalType type = types[ input.ReadByte() % ( sizeof( types )/sizeof( types[ 0 ] ) ) ];
    UInt8 precision = input.ReadByte();
    DRN::CDRNQuantisation quantisation( 0 == ( precision & 1 ) ? -1 : ( precision >> 1 ) % 12, 0 );
    UInt32 bodySize = 0;
    const UInt8* body = input.ReadRest( bodySize );

    DRN::CDRNWireReader reader( body, bodySize );
    UInt32 position = 0;
    UInt32 firstIndex = 0;
    UInt32 length = 0;
    DRN::TDRNGridRunKind kind;
    for ( UInt32 n=0; n<1024 && reader.GetRemaining() > 0; ++n )
    {
        UInt32 before = position;
        if ( !DRN::CDRNGridRunCodec::ReadRun( reader, position, firstIndex, length, kind ) )
            return;
        if ( position < before || firstIndex < before || position != firstIndex + length )
            CFuzzDRNReport::Fail( "records: a run of keys goes back" );
        CORE::CVariant value;
        if ( !DRN::CDRNGridRunCodec::ReadValue( reader, type, value, quantisation ) )
            return;
        if ( value.ByteSize() > bodySize + 64 )
            CFuzzDRNReport::Fail( "records: a value is larger than its data" );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
WriteGridRunSample( CORE::CDynamicBuffer& buffer )
{
    buffer.SetDataSize( 0 );
    DRN::CDRNWireWriter writer( buffer, 0 );
    writer.WriteUInt8( 2 );
    writer.WriteUInt8( 0 );
    UInt32 position = 0;
    DRN::CDRNGridRunCodec::WriteRun( writer, position, 3, 4, (DRN::TDRNGridRunKind) 0 );
    DRN::CDRNGridRunCodec::WriteValue( writer, CORE::DATATABLE_TYPE_INT32, CORE::CVariant( (Int32) -7 ), DRN::CDRNQuantisation() );
    DRN::CDRNGridRunCodec::WriteRun( writer, position, 100, 1, (DRN::TDRNGridRunKind) 0 );
    DRN::CDRNGridRunCodec::WriteValue( writer, CORE::DATATABLE_TYPE_INT32, CORE::CVariant( (Int32) 9 ), DRN::CDRNQuantisation() );
    return writer.GetOffset();
}

/*-------------------------------------------------------------------------*/

void
ReadNamespace( const UInt8* data, UInt32 size )
{
    CFuzzDRNInput input( data, size );
    UInt8 which = input.ReadByte() % 10;
    UInt32 bodySize = 0;
    const UInt8* body = input.ReadRest( bodySize );
    DRN::CDRNWireReader reader( body, bodySize );
    UInt32 requestId = 0;
    UInt32 number = 0;
    UInt32 other = 0;
    CORE::CString a, b, c, d;
    DRN::CDRNNamespaceEntry entry;
    DRN::TDRNResourceStatus status;
    switch ( which )
    {
        case 0: DRN::CDRNNamespaceCodec::ReadHelloRequest( reader, requestId, number, other ); break;
        case 1: DRN::CDRNNamespaceCodec::ReadSharesRequest( reader, requestId ); break;
        case 2:
        {
            if ( DRN::CDRNNamespaceCodec::ReadStatRequestHeader( reader, requestId, a, number ) )
                for ( UInt32 i=0; i<number && DRN::CDRNNamespaceCodec::ReadStatRequestItem( reader, b, c ); ++i ) {}
            break;
        }
        case 3: DRN::CDRNNamespaceCodec::ReadOpenArchiveRequest( reader, requestId, a, b, c ); break;
        case 4: DRN::CDRNNamespaceCodec::ReadCloseArchiveRequest( reader, requestId, a, b ); break;
        case 5: DRN::CDRNNamespaceCodec::ReadAnswerHeader( reader, requestId, number, status, a ); break;
        case 6:
        {
            DRN::CDRNNamespaceInfo info;
            DRN::CDRNNamespaceCodec::ReadHelloBody( reader, info );
            break;
        }
        case 7: DRN::CDRNNamespaceCodec::ReadStatItem( reader, entry ); break;
        case 8:
        {
            if ( DRN::CDRNNamespaceCodec::ReadListHeader( reader, a, b, number ) )
                for ( UInt32 i=0; i<number && DRN::CDRNNamespaceCodec::ReadListEntry( reader, entry ); ++i ) {}
            break;
        }
        default: DRN::CDRNNamespaceCodec::ReadArchiveBody( reader, entry ); break;
    }
    if ( reader.GetPosition() > bodySize )
        CFuzzDRNReport::Fail( "records: a namespace reader went past its data" );
}

/*-------------------------------------------------------------------------*/

UInt32
WriteNamespaceSample( CORE::CDynamicBuffer& buffer )
{
    DRN::CDRNWireWriter writer( buffer );
    writer.WriteUInt8( 2 );
    DRN::CDRNNamespaceCodec::WriteStatRequestHeader( writer, 5, "files", 2 );
    DRN::CDRNNamespaceCodec::WriteStatRequestItem( writer, "a/b.bin", CORE::CString::Empty );
    DRN::CDRNNamespaceCodec::WriteStatRequestItem( writer, "c", "r1" );
    return writer.GetOffset();
}

/*-------------------------------------------------------------------------*/

const SFuzzDRNRecordLine RecordLines[] =
{
    { "Contribution", &ReadRecord< DRN::CDRNContribution >, &WriteSample< DRN::CDRNContribution > },
    { "DroppedMemberInfo", &ReadRecord< DRN::CDRNDroppedMemberInfo >, &WriteSample< DRN::CDRNDroppedMemberInfo > },
    { "ElectionOutput", &ReadRecord< DRN::CDRNElectionOutput >, &WriteSample< DRN::CDRNElectionOutput > },
    { "LeaderAggregate", &ReadRecord< DRN::CDRNLeaderAggregate >, &WriteSample< DRN::CDRNLeaderAggregate > },
    { "LeaderBallot", &ReadRecord< DRN::CDRNLeaderBallot >, &WriteSample< DRN::CDRNLeaderBallot > },
    { "LeaderChangeInfo", &ReadRecord< DRN::CDRNLeaderChangeInfo >, &WriteSample< DRN::CDRNLeaderChangeInfo > },
    { "LeaderCheck", &ReadRecord< DRN::CDRNLeaderCheck >, &WriteSample< DRN::CDRNLeaderCheck > },
    { "LeaderFetch", &ReadRecord< DRN::CDRNLeaderFetch >, &WriteSample< DRN::CDRNLeaderFetch > },
    { "LeaderFigures", &ReadRecord< DRN::CDRNLeaderFigures >, &WriteSample< DRN::CDRNLeaderFigures > },
    { "LeaderLinkFigures", &ReadRecord< DRN::CDRNLeaderLinkFigures >, &WriteSample< DRN::CDRNLeaderLinkFigures > },
    { "LeaderNumber", &ReadRecord< DRN::CDRNLeaderNumber >, &WriteSample< DRN::CDRNLeaderNumber > },
    { "LeaderParticipant", &ReadRecord< DRN::CDRNLeaderParticipant >, &WriteSample< DRN::CDRNLeaderParticipant > },
    { "LeaderRankingSettings", &ReadRecord< DRN::CDRNLeaderRankingSettings >, &WriteSample< DRN::CDRNLeaderRankingSettings > },
    { "LeaderRoster", &ReadRecord< DRN::CDRNLeaderRoster >, &WriteSample< DRN::CDRNLeaderRoster > },
    { "LeaderRosterMember", &ReadRecord< DRN::CDRNLeaderRosterMember >, &WriteSample< DRN::CDRNLeaderRosterMember > },
    { "LeaderScore", &ReadRecord< DRN::CDRNLeaderScore >, &WriteSample< DRN::CDRNLeaderScore > },
    { "LeadershipBlock", &ReadRecord< DRN::CDRNLeadershipBlock >, &WriteSample< DRN::CDRNLeadershipBlock > },
    { "LeaderSuspicion", &ReadRecord< DRN::CDRNLeaderSuspicion >, &WriteSample< DRN::CDRNLeaderSuspicion > },
    { "LeaderTakeOverAck", &ReadRecord< DRN::CDRNLeaderTakeOverAck >, &WriteSample< DRN::CDRNLeaderTakeOverAck > },
    { "LeaderTakeOver", &ReadRecord< DRN::CDRNLeaderTakeOver >, &WriteSample< DRN::CDRNLeaderTakeOver > },
    { "LeaderView", &ReadRecord< DRN::CDRNLeaderView >, &WriteSample< DRN::CDRNLeaderView > },
    { "LeaderViewReference", &ReadRecord< DRN::CDRNLeaderViewReference >, &WriteSample< DRN::CDRNLeaderViewReference > },
    { "LockstepDesyncInfo", &ReadRecord< DRN::CDRNLockstepDesyncInfo >, &WriteSample< DRN::CDRNLockstepDesyncInfo > },
    { "LockstepMemberInfo", &ReadRecord< DRN::CDRNLockstepMemberInfo >, &WriteSample< DRN::CDRNLockstepMemberInfo > },
    { "LockstepPosition", &ReadRecord< DRN::CDRNLockstepPosition >, &WriteSample< DRN::CDRNLockstepPosition > },
    { "LockstepResume", &ReadRecord< DRN::CDRNLockstepResume >, &WriteSample< DRN::CDRNLockstepResume > },
    { "LockstepRosterChange", &ReadRecord< DRN::CDRNLockstepRosterChange >, &WriteSample< DRN::CDRNLockstepRosterChange > },
    { "LockstepRunInfo", &ReadRecord< DRN::CDRNLockstepRunInfo >, &WriteSample< DRN::CDRNLockstepRunInfo > },
    { "LockstepSettings", &ReadRecord< DRN::CDRNLockstepSettings >, &WriteSample< DRN::CDRNLockstepSettings > },
    { "MemberContact", &ReadRecord< DRN::CDRNMemberContact >, &WriteSample< DRN::CDRNMemberContact > },
    { "MemberReturnInfo", &ReadRecord< DRN::CDRNMemberReturnInfo >, &WriteSample< DRN::CDRNMemberReturnInfo > },
    { "MemberVoteCast", &ReadRecord< DRN::CDRNMemberVoteCast >, &WriteSample< DRN::CDRNMemberVoteCast > },
    { "MemberVoteChoice", &ReadRecord< DRN::CDRNMemberVoteChoice >, &WriteSample< DRN::CDRNMemberVoteChoice > },
    { "MemberVoteInfo", &ReadRecord< DRN::CDRNMemberVoteInfo >, &WriteSample< DRN::CDRNMemberVoteInfo > },
    { "MemberVoteResult", &ReadRecord< DRN::CDRNMemberVoteResult >, &WriteSample< DRN::CDRNMemberVoteResult > },
    { "MissingMemberInfo", &ReadRecord< DRN::CDRNMissingMemberInfo >, &WriteSample< DRN::CDRNMissingMemberInfo > },
    { "RelayPathInfo", &ReadRecord< DRN::CDRNRelayPathInfo >, &WriteSample< DRN::CDRNRelayPathInfo > },
    { "RunoffCount", &ReadRecord< DRN::CDRNRunoffCount >, &WriteSample< DRN::CDRNRunoffCount > },
    { "RunoffResult", &ReadRecord< DRN::CDRNRunoffResult >, &WriteSample< DRN::CDRNRunoffResult > },
    { "LockstepTurn", &ReadTurn, &WriteTurnSample },
    { "GridRuns", &ReadGridRuns, &WriteGridRunSample },
    { "Namespace", &ReadNamespace, &WriteNamespaceSample }
};

const UInt32 RecordLineCount = sizeof( RecordLines ) / sizeof( RecordLines[ 0 ] );

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CFuzzDRNRecordTarget::CFuzzDRNRecordTarget( void )
    : CFuzzDRNTarget( "records", "the readers of the records of membership, election, votes, lockstep, grid runs and namespaces" )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNRecordTarget::Run( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    if ( 0 == size )
        return;
    CFuzzDRNGuard::Begin();
    RecordLines[ data[ 0 ] % RecordLineCount ].read( data + 1, size - 1 );
    CFuzzDRNGuard::End( GetName() );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNRecordTarget::MakeSeeds( CFuzzDRNSeedWriter& seeds )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    for ( UInt32 i=0; i<RecordLineCount; ++i )
    {
        UInt32 size = RecordLines[ i ].writeSample( buffer );
        CFuzzDRNOutput output;
        output.WriteByte( (UInt8) i );
        output.WriteRest( buffer.GetConstBufferPtr(), size );
        seeds.Add( RecordLines[ i ].name, output );
    }
}

}; /* namespace DRNFUZZ */
