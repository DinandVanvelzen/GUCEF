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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLEADERSHIPDRIVER_H
#define GUCEF_DRN_TESTAPP_TESTDRNLEADERSHIPDRIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Changes the leader of a session without an election: the test names the new one. It calls the users of the leadership
 *  (CIDRNLeadershipUser) of every member in the order and with the data they get from an election, so that a user can be
 *  built and tested without one. What goes between members goes through the encoding of the protocol, not over the links.
 *
 *  It works on any sessions in this process with a leader election (CDRNSessionSettings::leaderElection.enabled), whose
 *  nodes are worked by the pump of the test. ChangeLeader() does everything; Suspend(), Take(), AreReady() and Resume()
 *  are its steps, for a test that does something in between or lets a round fail: after a failed step begin with
 *  Suspend() again.
 */
class CTestDRNLeadershipDriver
{
    public:

    typedef GUCEF::vector< GUCEF::DRN::CDRNSession* > TSessionVector;

    /** Works the nodes of the test once */
    class CPump
    {
        public:

        CPump( void );
        virtual ~CPump();
        virtual void PumpNodes( void ) = 0;
    };

    explicit CTestDRNLeadershipDriver( CPump& pump );
    ~CTestDRNLeadershipDriver();

    /** A session that takes part in the changes of leader. Not owned */
    void AddSession( GUCEF::DRN::CDRNSession& session );
    void RemoveSession( GUCEF::DRN::CDRNSession& session );

    /**
     *  A member is gone, like a process that ended: its links close, and it is no longer one of the sessions here. Waits
     *  until the others have noticed
     */
    bool TakeAway( GUCEF::DRN::CDRNSession& session, GUCEF::UInt32 timeoutInMs = 10000 );

    /** All steps. contributors: the sessions whose state the new leader gets, its own is always one of them; NULL for all */
    bool ChangeLeader( GUCEF::DRN::CDRNSession& newLeader, const TSessionVector* contributors = GUCEF_NULL, GUCEF::UInt32 timeoutInMs = 10000 );

    /** Every user is told that the leader is lost, and the contributors write what they have */
    bool Suspend( GUCEF::DRN::CDRNSession& newLeader, const TSessionVector* contributors = GUCEF_NULL );

    /** The new leader is one, and its users take the contributions */
    bool Take( void );

    bool AreReady( void ) const;

    /** The other members follow the new leader, and the users of all go on */
    bool Resume( void );

    /** The roster of the last change */
    const GUCEF::DRN::CDRNLeaderRoster& GetRoster( void ) const;

    // what is told of members, on every session here

    void SetMissing( GUCEF::UInt32 peerId, GUCEF::UInt32 missingForMs = 5000 );
    void SetBack( GUCEF::UInt32 oldPeerId, GUCEF::UInt32 peerId, bool wasDropped = false );
    void Drop( GUCEF::UInt32 peerId, GUCEF::DRN::CDRNDroppedMemberInfo::TReason reason = GUCEF::DRN::CDRNDroppedMemberInfo::REASON_VOTED );

    private:

    CTestDRNLeadershipDriver( const CTestDRNLeadershipDriver& src );
    CTestDRNLeadershipDriver& operator=( const CTestDRNLeadershipDriver& src );

    bool HasSession( const GUCEF::DRN::CDRNSession& session ) const;
    void PumpOnce( void );

    CPump* m_pump;
    TSessionVector m_sessions;
    GUCEF::DRN::CDRNSession* m_newLeader;
    GUCEF::DRN::CDRNLeaderRoster m_roster;
    GUCEF::DRN::TDRNLeaderTakeOverAckVector m_answers;
    GUCEF::UInt32 m_term;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNLEADERSHIPDRIVER_H ? */
