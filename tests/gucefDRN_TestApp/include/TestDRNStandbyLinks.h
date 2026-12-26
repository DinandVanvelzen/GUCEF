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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSTANDBYLINKS_H
#define GUCEF_DRN_TESTAPP_TESTDRNSTANDBYLINKS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "TestDRNTestUtils.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A member of a session played by the test: a node without a session, whose links bring the messages of the host and of
 *  other members to the recorder as they are. It joins by hand and gets the tickets a member gets.
 */
class CTestDRNRawMember
{
    public:

    CTestDRNRawMember( void );
    ~CTestDRNRawMember();

    /** Listens at an endpoint of its own, which its JOIN names unless other endpoints are given */
    bool Listen( const GUCEF::CORE::CString& channelType = "mem" );

    /** Connects to the host and joins as a new member that can take part in elections */
    bool JoinSession( const GUCEF::DRN::CDRNEndpointList& host, const GUCEF::CORE::CString& sessionName, const GUCEF::CORE::CString& nodeId = "raw" );

    GUCEF::DRN::CDRNPeerLinkPtr Connect( const GUCEF::DRN::CDRNEndpointList& endpoints );

    void SendJoin( GUCEF::DRN::CDRNPeerLink& link, const GUCEF::CORE::CString& sessionName, GUCEF::UInt32 claimedPeerId, GUCEF::UInt32 flags,
                   const GUCEF::CORE::CString& nodeId, const GUCEF::CORE::CDynamicBuffer& proof );

    /** SendJoin() as a member, and the answer. False when none comes */
    bool JoinMember( GUCEF::DRN::CDRNPeerLink& link, const GUCEF::CORE::CString& sessionName, const GUCEF::CORE::CDynamicBuffer& proof );

    /** Answers the JOIN of a member that connected to this one */
    void SendMeshJoined( GUCEF::DRN::CDRNPeerLink& link, const GUCEF::CORE::CDynamicBuffer& proof );

    /** The newest message with the opcode of the class SESSION from the given place on, NULL without */
    const DRNTEST::CRecordedMessage* FindMessage( GUCEF::UInt32 opcode, size_t from = 0 ) const;

    /** Waits for one that comes after the first 'from' messages */
    const DRNTEST::CRecordedMessage* WaitForMessage( GUCEF::UInt32 opcode, size_t from = 0, GUCEF::UInt32 timeoutInMs = 5000 );

    /** What CONNECT_TO said of a member */
    bool GetConnectTo( GUCEF::UInt32 aboutPeerId, GUCEF::CORE::CString& endpoints, GUCEF::CORE::CDynamicBuffer& ticket ) const;

    /** What MEMBER_ADDED said of a member */
    bool GetMemberAdded( GUCEF::UInt32 aboutPeerId, GUCEF::CORE::CString& endpoints, GUCEF::CORE::CDynamicBuffer& ticket ) const;

    /** Whether the text is anywhere in the messages that came */
    bool HasHeard( const GUCEF::CORE::CString& text ) const;

    static GUCEF::CORE::CDynamicBuffer MakeProof( const GUCEF::DRN::CDRNPeerLink& link, const GUCEF::CORE::CDynamicBuffer& ticket, const char* label );

    GUCEF::DRN::CDRNNode node;
    DRNTEST::CLinkRecorder recorder;
    GUCEF::DRN::CDRNEndpointList endpoints;     /**< the JOIN names these */
    GUCEF::DRN::CDRNPeerLinkPtr hostLink;
    GUCEF::UInt32 peerId;
    GUCEF::UInt32 result;                       /**< of the last answer to a JOIN */
    GUCEF::CORE::CDynamicBuffer answerProof;    /**< what the last answer ended with: the ticket of the host, or a proof */

    private:

    CTestDRNRawMember( const CTestDRNRawMember& src );
    CTestDRNRawMember& operator=( const CTestDRNRawMember& src );

    bool WaitForAnswer( size_t from );
};

/*-------------------------------------------------------------------------*/

/** Suite "standbylinks": links between the members of a CLIENT_SERVER session and the proof of both sides */
void PerformDRNStandbyLinksTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNSTANDBYLINKS_H ? */
