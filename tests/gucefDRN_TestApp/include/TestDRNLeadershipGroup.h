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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLEADERSHIPGROUP_H
#define GUCEF_DRN_TESTAPP_TESTDRNLEADERSHIPGROUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#include "TestDRNLeadershipDriver.h"
#include "TestDRNTestUtils.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Sessions with a leader election, each on a node of its own in this process, worked by the global pulse generator, and
 *  the driver that changes their leader. In CLIENT_SERVER the members have standby links with each other.
 *  Every member has the settings of the group; the users a test adds come between Prepare() and Host() or Join().
 *  Who is missing, back or dropped is what the test says with the driver: Prepare() puts a part that does nothing in the
 *  place of the roster service, and one in that of the leader service. A test of a service puts it back
 *  (CDRNSessionTestAccess::SwapPart()).
 */
class CTestDRNLeadershipGroup : public CTestDRNLeadershipDriver::CPump
{
    public:

    /** channelType: "mem" (no sockets, no loss) or a lossy one, whose pairs can be blocked */
    CTestDRNLeadershipGroup( GUCEF::DRN::TDRNTopology topology, const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& channelType = "mem" );
    virtual ~CTestDRNLeadershipGroup();

    /** A node that listens, with a session that does nothing yet. The one with index 0 is to host */
    bool Prepare( void );

    bool Host( void );

    /** The member joins the session at the given one, and waits until all are linked. False at once when it is refused */
    bool Join( GUCEF::UInt32 index, GUCEF::UInt32 atIndex = 0 );

    /** Prepare(), Host() and Join() for a session with so many members */
    bool Start( GUCEF::UInt32 count );

    /** Until every active session here knows the same number of members and is linked with every one of them that is here */
    bool WaitUntilLinked( GUCEF::UInt32 memberCount, GUCEF::UInt32 timeoutInMs = 15000 );

    /** Takes a member away without a word to the others (CTestDRNLeadershipDriver::TakeAway()) */
    bool TakeAway( GUCEF::UInt32 index );

    bool IsAway( GUCEF::UInt32 index ) const;

    /** Every member that is here sends to every other one, and all of it arrives */
    bool IsDataFlowing( GUCEF::UInt32 timeoutInMs = 10000 );

    /** The lossy channels between two members let nothing through, in one or both directions; and everything again */
    void Block( GUCEF::UInt32 fromIndex, GUCEF::UInt32 toIndex, bool isBlocked );
    void BlockPair( GUCEF::UInt32 indexA, GUCEF::UInt32 indexB, bool isBlocked );

    GUCEF::DRN::CDRNSession& operator[]( GUCEF::UInt32 index );
    GUCEF::UInt32 GetSize( void ) const;

    virtual void PumpNodes( void ) GUCEF_VIRTUAL_OVERRIDE;

    GUCEF::DRN::CDRNNodeSettings nodeSettings;
    GUCEF::DRN::CDRNSessionSettings sessionSettings;
    GUCEF::CORE::CString channelParams;             /**< of the endpoints, as "?loss=0.1" of a lossy channel */
    CTestDRNLeadershipDriver driver;

    private:

    /** Takes the messages of a part of the session and does nothing */
    class CIdlePart : public GUCEF::DRN::CIDRNSessionPart
    {
        public:

        CIdlePart( void );
        virtual ~CIdlePart();
        virtual bool OnPartMessage( GUCEF::UInt32 fromPeerId, GUCEF::UInt32 opcode, GUCEF::DRN::CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
        virtual void OnPartTick( GUCEF::UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
        virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE;
    };

    CTestDRNLeadershipGroup( const CTestDRNLeadershipGroup& src );
    CTestDRNLeadershipGroup& operator=( const CTestDRNLeadershipGroup& src );

    bool AreLinked( GUCEF::UInt32 memberCount );

    CIdlePart m_idleRoster;
    CIdlePart m_idleLeader;
    GUCEF::CORE::CString m_channelType;
    GUCEF::vector< GUCEF::DRN::CDRNNode* > m_nodes;
    GUCEF::vector< GUCEF::DRN::CDRNSession* > m_sessions;
    GUCEF::vector< GUCEF::DRN::CDRNEndpoint > m_endpoints;
    GUCEF::vector< bool > m_isAway;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNLEADERSHIPGROUP_H ? */
