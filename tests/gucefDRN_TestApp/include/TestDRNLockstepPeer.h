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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEPPEER_H
#define GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEPPEER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#ifndef GUCEF_DRN_CIDRNSESSIONPART_H
#include "gucefDRN_CIDRNSessionPart.h"
#define GUCEF_DRN_CIDRNSESSIONPART_H
#endif /* GUCEF_DRN_CIDRNSESSIONPART_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEP_H
#include "gucefDRN_CDRNLockstep.h"
#define GUCEF_DRN_CDRNLOCKSTEP_H
#endif /* GUCEF_DRN_CDRNLOCKSTEP_H ? */

#include "TestDRNLockstepModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One member of a run: a DRN node with a pulse generator of its own, a session, the simulation and the lockstep
 *  session, and what that told. A peer that is not pumped is a process that hangs.
 */
class CTestDRNLockstepPeer : public GUCEF::CORE::CObserver
{
    public:

    typedef GUCEF::vector< GUCEF::UInt32 > TUInt32Vector;

    CTestDRNLockstepPeer( void );
    virtual ~CTestDRNLockstepPeer();

    /** Hosts a session on the endpoint and opens the run */
    bool Host( const GUCEF::DRN::CDRNEndpoint& endpoint, const GUCEF::DRN::CDRNLockstepSettings& settings, GUCEF::DRN::TDRNTopology topology = GUCEF::DRN::DRN_TOPOLOGY_CLIENT_SERVER );

    /** Hosts the session only, for a test that speaks the protocol itself */
    bool HostSessionOnly( const GUCEF::DRN::CDRNEndpoint& endpoint, const GUCEF::DRN::CDRNLockstepSettings& settings, GUCEF::DRN::TDRNTopology topology = GUCEF::DRN::DRN_TOPOLOGY_CLIENT_SERVER, bool enabled = true );

    /** Joins the session at the endpoint and asks to be part of the run. ownEndpoint is listened on when it is valid (peer to peer). */
    bool Join( const GUCEF::DRN::CDRNEndpoint& endpoint, const GUCEF::DRN::CDRNLockstepSettings& settings,
               const GUCEF::CORE::CDynamicBuffer* rejoinToken = GUCEF_NULL, const GUCEF::DRN::CDRNEndpoint* ownEndpoint = GUCEF_NULL );

    /** Joins the session only, for a test that speaks the protocol itself */
    bool JoinSessionOnly( const GUCEF::DRN::CDRNEndpoint& endpoint, const GUCEF::DRN::CDRNEndpoint* ownEndpoint = GUCEF_NULL );

    /** Asks to be part of the run (again), on the session as it is */
    bool OpenLockstep( const GUCEF::DRN::CDRNLockstepSettings& settings, const GUCEF::CORE::CDynamicBuffer* rejoinToken = GUCEF_NULL );

    /** Leaves the session and joins it again with the same session object */
    bool JoinSessionAgain( const GUCEF::DRN::CDRNEndpoint& endpoint );

    /** The node works once, commands are issued and the run works once */
    void Pump( void );

    /** Takes everything down without a word to the others when silent, else as an application does that ends */
    void Stop( bool silent = false );

    /** What JoinSessionOnly() listens on, where others can join when this one leads the session */
    const GUCEF::DRN::CDRNEndpoint& GetOwnEndpoint( void ) const { return m_ownEndpoint; }

    bool IsRunning( void ) const;
    bool HasEnded( void ) const;

    /** The packets this side threw away on its links, with a channel that loses them */
    GUCEF::UInt32 GetDroppedPacketCount( void ) const;

    /** The round trip time of the slowest link of this side */
    GUCEF::UInt32 GetRttUs( void ) const;

    GUCEF::DRN::CDRNNodeSettings nodeSettings;
    GUCEF::DRN::CDRNSession* session;
    GUCEF::DRN::CDRNLockstep* lockstep;
    CTestDRNLockstepModel model;

    bool elects;                        /**< the session elects its leader */
    bool electsItself;                  /**< ... by itself, there is no driver */
    bool isEligible;                    /**< this member can be elected */
    GUCEF::UInt32 maxContributionBytes; /**< of the leader election, 0 for the default */
    bool closeInEvent;                  /**< tries to close the run from within StartedEvent */
    bool closedInEvent;                 /**< and what came of it */
    bool frozen;                        /**< Pump() does nothing */
    GUCEF::UInt32 updateEveryMs;        /**< a slow member: works this often only, 0 for always */
    GUCEF::UInt32 commandsPerMille;     /**< the chance that a turn gets commands */
    GUCEF::UInt32 maxNoiseSize;         /**< most bytes of noise in a command */
    GUCEF::UInt32 noise;                /**< seed of the commands */
    GUCEF::UInt32 issuedCommands;

    GUCEF::UInt32 acceptedCount;
    GUCEF::UInt32 removedCount;
    GUCEF::UInt32 startedCount;
    GUCEF::UInt32 stalledCount;
    GUCEF::UInt32 resumedCount;
    TUInt32Vector droppedMembers;
    TUInt32Vector droppedAtTurn;
    TUInt32Vector addedMembers;
    TUInt32Vector addedAtTurn;
    TUInt32Vector delays;               /**< every new input delay */
    TUInt32Vector delayTurns;           /**< the turn each of them came with */
    TUInt32Vector logMembers;           /**< whose log came */
    GUCEF::UInt32 desyncCount;
    GUCEF::UInt32 endedCount;
    GUCEF::DRN::CDRNLockstepStallInfo lastStall;
    GUCEF::DRN::CDRNLockstepDesyncInfo desync;

    virtual const GUCEF::CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnNotify( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** Takes the messages of a part of the session and does nothing: who is missing or dropped is for the driver to say */
    class CIdlePart : public GUCEF::DRN::CIDRNSessionPart
    {
        public:

        CIdlePart( void );
        virtual ~CIdlePart();
        virtual bool OnPartMessage( GUCEF::UInt32 fromPeerId, GUCEF::UInt32 opcode, GUCEF::DRN::CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
        virtual void OnPartTick( GUCEF::UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
        virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE;
    };

    void CreateSession( void );

    CTestDRNLockstepPeer( const CTestDRNLockstepPeer& src );
    CTestDRNLockstepPeer& operator=( const CTestDRNLockstepPeer& src );

    void SetElection( GUCEF::DRN::CDRNSessionSettings& settings ) const;

    GUCEF::CORE::PulseGeneratorPtr m_pulseGenerator;
    GUCEF::DRN::CDRNNode* m_node;
    GUCEF::DRN::CDRNEndpoint m_ownEndpoint;
    CIdlePart m_idleRoster;
    GUCEF::UInt32 m_lastCommandTurn;
    GUCEF::UInt64 m_nextWork;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CTestDRNLockstepPeer* > TTestDRNLockstepPeerVector;

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEPPEER_H ? */
