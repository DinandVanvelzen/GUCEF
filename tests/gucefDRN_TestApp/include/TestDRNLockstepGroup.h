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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEPGROUP_H
#define GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEPGROUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "TestDRNLeadershipDriver.h"
#include "TestDRNLockstepPeer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Members of one run in this process, the host first. Everything runs on the test thread. */
class CTestDRNLockstepGroup : public CTestDRNLeadershipDriver::CPump
{
    public:

    CTestDRNLockstepGroup( void );
    virtual ~CTestDRNLockstepGroup();

    /** Hosts the run and waits until count members are ready */
    bool Open( GUCEF::UInt32 count );

    /** Open(), then starts the run and waits until it runs everywhere */
    bool Start( GUCEF::UInt32 count );

    /** Starts the run of an open group and waits until it runs everywhere */
    bool StartOpen( void );

    /** Another peer that joins, with the token of a member when it comes back */
    CTestDRNLockstepPeer* AddPeer( const GUCEF::CORE::CDynamicBuffer* rejoinToken = GUCEF_NULL );

    /** A new peer for the test to connect itself, owned by the group and pumped with it */
    CTestDRNLockstepPeer* AddIdlePeer( void );

    void PumpOnce( void );
    void PumpFor( GUCEF::UInt32 milliseconds );

    /** Until every running member that is not frozen is at the turn or beyond it */
    bool PumpUntilTurn( GUCEF::UInt32 turn, GUCEF::UInt32 timeoutInMs );

    bool PumpUntilState( CTestDRNLockstepPeer& peer, GUCEF::DRN::CDRNLockstep::TLockstepState state, GUCEF::UInt32 timeoutInMs );

    /** Until the counter of a peer is at least the value */
    bool PumpUntilCount( const GUCEF::UInt32& counter, GUCEF::UInt32 value, GUCEF::UInt32 timeoutInMs );

    bool PumpUntilSize( const CTestDRNLockstepPeer::TUInt32Vector& items, GUCEF::UInt32 count, GUCEF::UInt32 timeoutInMs );

    /** With elects: a member is gone like a process that ended. Its place in peers stays */
    bool TakeAway( GUCEF::UInt32 index );

    /**
     *  With elects: another member leads the session, its lockstep goes on as the host with the next Update()
     *  @param withoutIndex     a member that does not get to say how far it is, GUCEF_UINT32MAX for none
     */
    bool ChangeHost( GUCEF::UInt32 index, GUCEF::UInt32 withoutIndex = GUCEF_UINT32MAX );

    /** Until all that run are at one turn, with every command given so far in it: nobody gives commands after this */
    bool PumpUntilQuiet( GUCEF::UInt32 timeoutInMs );

    /** Whether all that run have the same hashes, and their logs replay to them */
    bool AreInStep( GUCEF::UInt32 minHashes ) const;

    virtual void PumpNodes( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the logs of two members have the same hashes at every turn both have, at least minHashes of them */
    static bool HaveSameHashes( const GUCEF::DRN::CDRNLockstepLog& a, const GUCEF::DRN::CDRNLockstepLog& b, GUCEF::UInt32 minHashes );

    /** Whether a new simulation gets to all hashes of the log, and the hash asked for when the log has that turn */
    static bool ReplaysToSameHashes( const GUCEF::DRN::CDRNLockstepLog& log, GUCEF::UInt32 captureAtTurn = GUCEF_UINT32MAX, GUCEF::UInt64 hash = 0, GUCEF::UInt32 teams = 0 );

    /** Whether the simulations of all peers were given every tick in order, and (withOrder) the commands of every member in order */
    bool AreModelsClean( bool withOrder = true ) const;

    /**
     *  A port of 17000 to 19699 that is free now, another one with every call, starting elsewhere in every process.
     *  The range is below the one of TESTFW::FindFree*Port (20000 to 29999), the Kubernetes NodePorts (30000 to 32767),
     *  where a port can be bound and still receive nothing, and the ports the system gives to connections by itself
     */
    static GUCEF::UInt16 NextPort( void );

    static GUCEF::DRN::CDRNEndpoint MakeEndpoint( const GUCEF::CORE::CString& channelType, GUCEF::UInt16 port, const GUCEF::CORE::CString& params );

    GUCEF::DRN::CDRNLockstepSettings settings;
    GUCEF::DRN::CDRNNodeSettings nodeSettings;
    GUCEF::DRN::TDRNTopology topology;
    GUCEF::CORE::CString channelType;
    GUCEF::CORE::CString channelParams;
    GUCEF::CORE::CDynamicBuffer runData;
    GUCEF::DRN::CDRNEndpoint endpoint;
    TTestDRNLockstepPeerVector peers;
    bool elects;                            /**< the sessions elect their leader: the driver changes it */
    bool electsItself;                      /**< ... with elects: the sessions change it by themselves, without the driver */
    GUCEF::UInt32 notEligible;              /**< the members that cannot be elected, a bit each */
    GUCEF::UInt32 teams;                    /**< of the game the members play, see CTestDRNLockstepModel */
    GUCEF::UInt32 maxContributionBytes;     /**< of the election, 0 for the default */
    CTestDRNLeadershipDriver driver;
    CTestDRNLockstepGroup* pumpedAlong;    /**< another group that PumpOnce() pumps too, so that its links live while this one waits; NULL for none */

    private:

    CTestDRNLockstepGroup( const CTestDRNLockstepGroup& src );
    CTestDRNLockstepGroup& operator=( const CTestDRNLockstepGroup& src );
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEPGROUP_H ? */
