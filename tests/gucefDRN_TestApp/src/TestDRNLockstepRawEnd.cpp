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

#ifndef GUCEF_DRN_CDRNDATASTREAM_H
#include "gucefDRN_CDRNDataStream.h"
#define GUCEF_DRN_CDRNDATASTREAM_H
#endif /* GUCEF_DRN_CDRNDATASTREAM_H ? */

#ifndef GUCEF_DRN_CDRNWIREREADER_H
#include "gucefDRN_CDRNWireReader.h"
#define GUCEF_DRN_CDRNWIREREADER_H
#endif /* GUCEF_DRN_CDRNWIREREADER_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#include "TestDRNLockstepRawEnd.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestDRNLockstepRawEnd::CTestDRNLockstepRawEnd( DRN::CDRNSession& session )
    : DRN::CIDRNSessionComponent()
    , helloFrom( 0 )
    , memberId( 0 )
    , token()
    , refusal( 0 )
    , m_session( &session )
    , m_stream( GUCEF_NULL )
{GUCEF_TRACE;

    m_session->UnregisterComponent( &m_session->GetLockstep() );
    m_session->RegisterComponent( this );
}

/*-------------------------------------------------------------------------*/

CTestDRNLockstepRawEnd::~CTestDRNLockstepRawEnd()
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_session )
        m_session->UnregisterComponent( this );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepRawEnd::Publish( bool asHost )
{GUCEF_TRACE;

    DRN::CDRNDataStreamSettings settings;
    settings.name = asHost ? DRN::CDRNLockstepProtocol::TurnStreamName : DRN::CDRNLockstepProtocol::InputStreamName;
    settings.notify = DRN::DRN_NOTIFY_POLL;
    settings.backlogLimit = 4096;
    settings.retainedHistory = 256;
    m_stream = m_session->CreateStream( settings );
    return GUCEF_NULL != m_stream;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepRawEnd::SendHello( const CORE::CString& contentId, const CORE::CDynamicBuffer& ownToken, UInt32 version, bool staleRun )
{GUCEF_TRACE;

    const DRN::CDRNDataStream* turns = m_session->FindStream( DRN::CDRNLockstepProtocol::TurnStreamName, m_session->GetSequencerPeerId() );
    if ( GUCEF_NULL == turns )
        return false;
    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    writer.WriteVarUInt32( version );
    writer.WriteVarUInt32( turns->GetItemId() + ( staleRun ? 1 : 0 ) );
    writer.WriteString( contentId );
    writer.WriteString( "raw" );
    writer.WriteSizedBytes( ownToken.GetConstBufferPtr(), ownToken.GetDataSize() );
    return m_session->SendToMember( m_session->GetSequencerPeerId(), DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_HELLO, buffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepRawEnd::SendWelcome( UInt32 peerId, UInt32 givenMemberId, const DRN::CDRNLockstepSettings& settings )
{GUCEF_TRACE;

    UInt8 givenToken[ DRN::CDRNLockstepProtocol::TokenSize ] = { 1, 2, 3 };
    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    writer.WriteVarUInt32( m_stream->GetItemId() );
    writer.WriteVarUInt32( givenMemberId );
    writer.WriteSizedBytes( givenToken, sizeof( givenToken ) );
    settings.Write( writer );
    return m_session->SendToMember( peerId, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_WELCOME, buffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepRawEnd::SendNoise( UInt32 peerId, UInt32 opcode, UInt32 size )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    for ( UInt32 i=0; i<size; ++i )
        writer.WriteUInt8( 0xFF );
    return m_session->SendToMember( peerId, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_LOCKSTEP, opcode, buffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepRawEnd::Append( const CORE::CDynamicBuffer& entry, UInt32 size )
{GUCEF_TRACE;

    return GUCEF_NULL != m_stream && m_stream->AppendEntry( entry.GetConstBufferPtr(), size );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepRawEnd::AppendInput( UInt32 epoch, UInt32 turn )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    writer.WriteUInt8( DRN::CDRNLockstepProtocol::INPUT_COMMANDS );
    writer.WriteVarUInt32( epoch );
    writer.WriteVarUInt32( turn );
    writer.WriteVarUInt32( 0 );
    return Append( buffer, writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

UInt8
CTestDRNLockstepRawEnd::GetMessageClass( void ) const
{GUCEF_TRACE;

    return DRN::DRN_MSGCLASS_LOCKSTEP;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepRawEnd::OnSessionTick( DRN::CDRNSession& /* session */, UInt64 /* nodeNow */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepRawEnd::OnSessionDestroyed( DRN::CDRNSession& /* session */ )
{GUCEF_TRACE;

    m_session = GUCEF_NULL;
    m_stream = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepRawEnd::OnSessionMessage( DRN::CDRNSession& /* session */, DRN::CDRNPeerLink& /* link */, UInt32 fromPeerId, const DRN::CDRNLinkMessage& message )
{GUCEF_TRACE;

    DRN::CDRNWireReader reader( message.m_payload );
    UInt32 turnItemId = 0;
    if ( DRN::DRN_LOCKSTEP_HELLO == message.m_opcode )
        helloFrom = fromPeerId;
    else
    if ( DRN::DRN_LOCKSTEP_WELCOME == message.m_opcode )
    {
        reader.ReadVarUInt32( turnItemId );
        reader.ReadVarUInt32( memberId );
        reader.ReadSizedBytes( token );
    }
    else
    if ( DRN::DRN_LOCKSTEP_REFUSED == message.m_opcode )
    {
        UInt8 code = 0;
        reader.ReadVarUInt32( turnItemId );
        reader.ReadUInt8( code );
        refusal = code;
    }
}

/*-------------------------------------------------------------------------*/
