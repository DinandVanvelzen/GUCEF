/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_PRODMAN_TESTAPP_TESTFLEETHELPERS_H
#define GUCEF_PRODMAN_TESTAPP_TESTFLEETHELPERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CFLEETCOORDINATOR_H
#include "gucefPRODMAN_CFleetCoordinator.h"
#define GUCEF_PRODMAN_CFLEETCOORDINATOR_H
#endif /* GUCEF_PRODMAN_CFLEETCOORDINATOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define FLEETTEST_PRODUCT   "gucef-lablink"
#define FLEETTEST_CHANNEL   "stable"
#define FLEETTEST_DIGEST    "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How a simulated node answers the commands it gets */
enum EFleetSimOutcome
{
    FLEETSIM_OK = 0,            /**< prepares, applies, verifies, done */
    FLEETSIM_SILENT,            /**< never answers */
    FLEETSIM_REFUSE_ON_PREPARE, /**< answers a prepare with REFUSED */
    FLEETSIM_FAIL_PREPARE,      /**< PREPARING then FAILED */
    FLEETSIM_FAIL_APPLY,        /**< APPLYING then FAILED */
    FLEETSIM_ROLL_BACK,         /**< APPLYING, VERIFYING then ROLLED_BACK */
    FLEETSIM_PREPARE_ONLY       /**< prepares, but never answers an apply */
};
typedef enum EFleetSimOutcome TFleetSimOutcome;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Plays the nodes of a fleet against a coordinator: takes the commands, answers them as each node's outcome says,
 *  and moves time forward with Tick(). Records every command it saw.
 */
class CFleetSim
{
    public:

    typedef GUCEF::map< GUCEF::CORE::CString, TFleetSimOutcome > TOutcomeMap;

    GUCEF::PRODMAN::CFleetCoordinator& coordinator;
    GUCEF::UInt64 nowMs;
    TOutcomeMap outcomes;
    GUCEF::CORE::CString::StringVector log;                 /**< every command seen, as text */
    GUCEF::PRODMAN::TFleetCommandVector commands;           /**< every command seen */
    GUCEF::vector< GUCEF::UInt64 > commandTimes;            /**< when each was seen */

    explicit CFleetSim( GUCEF::PRODMAN::CFleetCoordinator& fleetCoordinator, GUCEF::UInt64 startMs = 1000 );

    TFleetSimOutcome GetOutcome( const GUCEF::CORE::CString& machineId ) const;

    /** Takes and answers commands until none are produced; returns how many were answered */
    GUCEF::UInt32 Pump( void );

    /** Pumps, then ticks in steps of stepMs, until the order is no longer open or maxSteps ran out */
    void RunUntilSettled( const GUCEF::CORE::CString& orderId, GUCEF::UInt64 stepMs = 100, GUCEF::UInt32 maxSteps = 100000 );

    /** The number of commands of the type seen, for one machine when machineId is given */
    GUCEF::UInt32 CountCommands( GUCEF::PRODMAN::TFleetCommandType type, const GUCEF::CORE::CString& machineId = GUCEF::CORE::CString::Empty ) const;

    void Answer( const GUCEF::PRODMAN::CFleetCommand& command );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** An approved, connected linux node with one accepting target for the test product at sequence 1 */
GUCEF::PRODMAN::CFleetNodeInfo
MakeFleetNode( const GUCEF::CORE::CString& machineId                                        ,
               const GUCEF::CORE::CString& name                                             ,
               GUCEF::UInt64 installedSequence = 1                                          ,
               GUCEF::PRODMAN::TFleetForcePushPolicy policy = GUCEF::PRODMAN::FLEETFORCEPUSH_ACCEPT ,
               bool connected = true                                                        );

/** A valid prepare-and-apply all at once order for the test product at the sequence, addressing every name */
GUCEF::PRODMAN::CFleetOrder
MakeFleetOrder( const GUCEF::CORE::CString& orderId, GUCEF::UInt64 sequence = 2, GUCEF::UInt64 createdMs = 1000 );

/** Machine id "m<index>" padded to 5 digits and name "node-<index>" padded to 5 digits */
GUCEF::CORE::CString FleetMachineId( GUCEF::UInt32 index );
GUCEF::CORE::CString FleetNodeName( GUCEF::UInt32 index );

/** Announces count nodes m00000.. with names node-00000.. */
void AnnounceFleetNodes( GUCEF::PRODMAN::CFleetCoordinator& coordinator, GUCEF::UInt32 count, GUCEF::UInt64 nowMs );

/** The state of the node in the order, FLEETNODESTATE_COUNT when the order or the node is not found */
GUCEF::PRODMAN::TFleetNodeState
GetFleetNodeState( const GUCEF::PRODMAN::CFleetCoordinator& coordinator ,
                   const GUCEF::CORE::CString& orderId                  ,
                   const GUCEF::CORE::CString& machineId                );

/** The display state of the node in the order, FLEETNODESTATE_COUNT when the order or the node is not found */
GUCEF::PRODMAN::TFleetNodeState
GetFleetNodeDisplayState( const GUCEF::PRODMAN::CFleetCoordinator& coordinator ,
                          const GUCEF::CORE::CString& orderId                  ,
                          const GUCEF::CORE::CString& machineId                );

/** The status of the order; FLEETORDERSTATUS_CANCELLED when it is not held */
GUCEF::PRODMAN::TFleetOrderStatus
GetFleetOrderStatus( const GUCEF::PRODMAN::CFleetCoordinator& coordinator, const GUCEF::CORE::CString& orderId );

/** Whether the command list holds a command of the type for the machine */
bool HasFleetCommand( const GUCEF::PRODMAN::TFleetCommandVector& commands ,
                      GUCEF::PRODMAN::TFleetCommandType type            ,
                      const GUCEF::CORE::CString& machineId             );

/** The commands as one text per command */
GUCEF::CORE::CString::StringVector FleetCommandsToText( const GUCEF::PRODMAN::TFleetCommandVector& commands );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_TESTAPP_TESTFLEETHELPERS_H ? */
