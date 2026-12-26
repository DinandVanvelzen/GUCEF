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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNSAMPLES_H
#include "FuzzDRNSamples.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNSAMPLES_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNSAMPLES_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNWORLD_H
#include "FuzzDRNWorld.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNWORLD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNWORLD_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

namespace {

void
Add( TFuzzDRNMessageRecordVector& records, bool toHost, UInt8 msgClass, UInt32 opcode, const CORE::CDynamicBuffer& buffer, UInt32 size )
{
    CFuzzDRNMessageRecord record;
    record.toHost = toHost;
    record.lane = DRN::DRN_LANE_RELIABLE_ORDERED;
    record.msgClass = msgClass;
    record.opcode = opcode;
    record.payload.CopyFrom( size, buffer.GetConstBufferPtr() );
    records.push_back( record );
}

/*-------------------------------------------------------------------------*/

template < class TRecord >
void
AddRecord( TFuzzDRNMessageRecordVector& records, UInt32 opcode )
{
    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    TRecord record;
    record.Write( writer );
    Add( records, true, DRN::DRN_MSGCLASS_SESSION, opcode, buffer, writer.GetOffset() );
    Add( records, false, DRN::DRN_MSGCLASS_SESSION, opcode, buffer, writer.GetOffset() );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
CFuzzDRNSamples::AddSession( TFuzzDRNMessageRecordVector& records )
{GUCEF_TRACE;

    const CORE::CString endpoint = "fuzz://127.0.0.1:9";
    CORE::CDynamicBuffer b;
    {
        DRN::CDRNWireWriter w( b );
        w.WriteString( "fuzz" ); w.WriteVarUInt32( 0 ); w.WriteVarUInt32( 0 ); w.WriteString( "a node" ); w.WriteString( endpoint );
        Add( records, true, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_JOIN, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 0 ); w.WriteString( "fine" ); w.WriteVarUInt32( CFuzzDRNWorld::MemberPeer ); w.WriteVarUInt32( 0 ); w.WriteUInt8( 0 ); w.WriteVarUInt32( CFuzzDRNWorld::HostPeer ); w.WriteVarUInt64( 5 );
        Add( records, false, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_JOINED, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 3 );
        for ( UInt32 i=1; i<4; ++i ) { w.WriteVarUInt32( i ); w.WriteString( "a node" ); w.WriteString( endpoint ); }
        Add( records, false, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_LIST, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 9 ); w.WriteString( "a node" ); w.WriteString( endpoint ); w.WriteSizedBytes( "0123456789012345", 16 );
        Add( records, false, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_ADDED, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 9 ); w.WriteString( endpoint ); w.WriteSizedBytes( "0123456789012345", 16 );
        Add( records, false, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_CONNECT_TO, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 9 ); w.WriteVarUInt32( DRN::DRN_LEAVE_LEFT );
        Add( records, false, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_REMOVED, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( CFuzzDRNWorld::MemberPeer ); w.WriteVarUInt32( DRN::DRN_LEAVE_LEFT );
        Add( records, true, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_LEAVE, b, w.GetOffset() );
    }
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNSamples::AddLeader( TFuzzDRNMessageRecordVector& records )
{GUCEF_TRACE;

    AddRecord< DRN::CDRNLeaderRoster >( records, DRN::DRN_SESSION_ROSTER );
    AddRecord< DRN::CDRNLeaderSuspicion >( records, DRN::DRN_SESSION_SUSPECT );
    AddRecord< DRN::CDRNLeaderView >( records, DRN::DRN_SESSION_VIEW );
    AddRecord< DRN::CDRNLeaderBallot >( records, DRN::DRN_SESSION_BALLOT );
    AddRecord< DRN::CDRNLeaderNumber >( records, DRN::DRN_SESSION_NUMBER );
    AddRecord< DRN::CDRNLeaderFetch >( records, DRN::DRN_SESSION_FETCH );
    AddRecord< DRN::CDRNLeaderAggregate >( records, DRN::DRN_SESSION_AGGREGATE );
    AddRecord< DRN::CDRNLeaderCheck >( records, DRN::DRN_SESSION_CHECK );
    AddRecord< DRN::CDRNLeaderTakeOver >( records, DRN::DRN_SESSION_TAKEOVER );
    AddRecord< DRN::CDRNLeaderTakeOverAck >( records, DRN::DRN_SESSION_TAKEOVER_ACK );
    AddRecord< DRN::CDRNMemberContact >( records, DRN::DRN_SESSION_CONTACT );
    AddRecord< DRN::CDRNMemberVoteInfo >( records, DRN::DRN_SESSION_MEMBER_VOTE );
    AddRecord< DRN::CDRNMemberVoteCast >( records, DRN::DRN_SESSION_MEMBER_VOTE_CAST );
    AddRecord< DRN::CDRNLeaderFigures >( records, DRN::DRN_SESSION_FIGURES );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNSamples::AddBulk( TFuzzDRNMessageRecordVector& records )
{GUCEF_TRACE;

    CORE::CDynamicBuffer b;
    DRN::CDRNWireWriter w( b );
    w.WriteVarUInt32( CFuzzDRNWorld::HostPeer ); w.WriteVarUInt32( CFuzzDRNWorld::MemberPeer ); w.WriteVarUInt32( CFuzzDRNWorld::HostPeer ); w.WriteVarUInt32( 1 ); w.WriteString( "no" );
    Add( records, false, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_CANCEL, b, w.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNSamples::AddResource( TFuzzDRNMessageRecordVector& records )
{GUCEF_TRACE;

    CORE::CDynamicBuffer b;
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 1 ); w.WriteVarUInt32( 1 );
        Add( records, true, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_CANCEL, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 1 ); w.WriteVarUInt32( 1 ); w.WriteVarUInt32( DRN::DRN_RESSTATUS_IO_ERROR ); w.WriteString( "no" );
        Add( records, false, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_READ_END, b, w.GetOffset() );
    }
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNSamples::AddLockstep( TFuzzDRNMessageRecordVector& records )
{GUCEF_TRACE;

    CORE::CDynamicBuffer b;
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( DRN::CDRNLockstepProtocol::Version ); w.WriteVarUInt32( 1 ); w.WriteString( "content" ); w.WriteString( "name" ); w.WriteSizedBytes( "0123456789012345", 16 );
        Add( records, true, DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_HELLO, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 1 ); w.WriteVarUInt32( 2 ); w.WriteSizedBytes( "0123456789012345", 16 ); DRN::CDRNLockstepSettings().Write( w );
        Add( records, false, DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_WELCOME, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 1 ); w.WriteUInt8( 1 ); w.WriteString( "no" );
        Add( records, false, DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_REFUSED, b, w.GetOffset() );
    }
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNSamples::AddLinkControl( TFuzzDRNMessageRecordVector& records )
{GUCEF_TRACE;

    // a link handles these itself: none of them reaches the observers of a link
    CORE::CDynamicBuffer b;
    for ( UInt32 opcode=DRN::DRN_LINK_HELLO; opcode<=DRN::DRN_LINK_ACK_WAIT; ++opcode )
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 1 ); w.WriteVarUInt32( 2 ); w.WriteSizedBytes( "0123456789012345", 16 );
        Add( records, true, DRN::DRN_MSGCLASS_LINK, opcode, b, w.GetOffset() );
    }
}

}; /* namespace DRNFUZZ */
