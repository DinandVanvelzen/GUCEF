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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLEADERCHANGE_H
#define GUCEF_DRN_TESTAPP_TESTDRNLEADERCHANGE_H

#include "TestDRNLeadershipGroup.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a session tells the application of its leader */
class CTestDRNLeaderRecorder : public GUCEF::CORE::CObserver
{
    public:

    CTestDRNLeaderRecorder( void );
    virtual ~CTestDRNLeaderRecorder();

    GUCEF::UInt32 suspected;
    GUCEF::UInt32 started;
    GUCEF::UInt32 changed;
    GUCEF::UInt32 failed;
    GUCEF::UInt32 closed;
    GUCEF::UInt32 joined;
    GUCEF::UInt32 joinFailed;
    GUCEF::UInt32 messages;
    GUCEF::UInt32 questions;
    GUCEF::UInt32 dropped;
    GUCEF::DRN::CDRNLeaderChangeInfo lastChange;
    GUCEF::DRN::CDRNMemberVoteInfo lastQuestion;

    protected:

    virtual void OnNotify( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventid, GUCEF::CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

/** A leadership group whose sessions elect their leader by themselves, watched all the time */
class CTestDRNElectingGroup
{
    public:

    CTestDRNElectingGroup( GUCEF::DRN::TDRNTopology topology, const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& channelType = "mem" );
    ~CTestDRNElectingGroup();

    bool Prepare( void );
    bool Host( void );
    bool Join( GUCEF::UInt32 index, GUCEF::UInt32 atIndex = 0 );

    /** Until every one is linked and has the same roster */
    bool Start( GUCEF::UInt32 count );
    bool WaitUntilSettled( GUCEF::UInt32 memberCount, GUCEF::UInt32 timeoutInMs = 20000 );

    /** The process of a member ends: its links close without a word, and nobody links with it again */
    bool TakeAway( GUCEF::UInt32 index );

    /** One pulse. Notes when two members lead at the same time, and a session time that goes back */
    void PumpOnce( void );
    void PumpFor( GUCEF::UInt32 durationInMs );

    /** Until the members at these places (a bit each) all follow the same leader, in a later term than the given one, and it leads */
    bool WaitForLeader( GUCEF::UInt32 indices, GUCEF::UInt32 afterTerm, GUCEF::UInt32 timeoutInMs = 30000 );

    /** The place of the leader that these members follow, -1 when they do not agree */
    GUCEF::Int32 GetLeader( GUCEF::UInt32 indices );

    /** It is the leader and its users go on */
    bool IsLeading( GUCEF::UInt32 index );
    bool IsSuspended( GUCEF::UInt32 index );
    GUCEF::DRN::CDRNLeaderRoster GetRoster( GUCEF::UInt32 index );

    /** Sends a message of the leadership from one member to another one */
    bool Send( GUCEF::UInt32 fromIndex, GUCEF::UInt32 toIndex, GUCEF::UInt32 opcode, const GUCEF::CORE::CDynamicBuffer& payload );

    /** Cuts, or heals, every way between the members of both groups (a bit each) */
    void Split( GUCEF::UInt32 indicesA, GUCEF::UInt32 indicesB, bool isBlocked );

    CTestDRNLeadershipGroup group;
    GUCEF::vector< CTestDRNLeaderRecorder* > recorders;
    bool hadTwoLeaders;
    bool hadTimeBack;

    private:

    CTestDRNElectingGroup( const CTestDRNElectingGroup& src );
    CTestDRNElectingGroup& operator=( const CTestDRNElectingGroup& src );

    GUCEF::vector< GUCEF::UInt64 > m_lastTimes;
};

/*-------------------------------------------------------------------------*/

/** Suite "leaderchange": a session that loses its leader and goes on */
void PerformDRNLeaderChangeTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNLEADERCHANGE_H ? */
