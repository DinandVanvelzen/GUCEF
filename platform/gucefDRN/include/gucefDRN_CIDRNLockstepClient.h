/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H
#define GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLOCKSTEPRUNINFO_H
#include "gucefDRN_CDRNLockstepRunInfo.h"
#define GUCEF_DRN_CDRNLOCKSTEPRUNINFO_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPRUNINFO_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPTURN_H
#include "gucefDRN_CDRNLockstepTurn.h"
#define GUCEF_DRN_CDRNLOCKSTEPTURN_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPTURN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The simulation of the application, as a CDRNLockstep or the replay of a CDRNLockstepLog drives it.
 *
 *  The simulation has to be deterministic: the same run info, turns and ticks give the same state on every member.
 *  It must not look at anything else, such as the time, which member is the local one, or addresses.
 *  All methods are called from within CDRNLockstep::Update() (or CDRNLockstepLog::Replay()). They must not close the run or destroy the session.
 */
class GUCEF_DRN_EXPORT_CPP CIDRNLockstepClient
{
    public:

    CIDRNLockstepClient( void );

    virtual ~CIDRNLockstepClient();

    /** Makes the state a run begins with. A member that joins again gets this call, then LoadLockstepState(). False ends the run for this member. */
    virtual bool BeginLockstepRun( const CDRNLockstepRunInfo& runInfo ) = 0;

    /**
     *  Simulates one tick. The commands and roster changes of the turn belong to its first tick (tickInTurn 0).
     *  A command can be anything a member sent within the size limits: the simulation checks it, the same way on every member.
     */
    virtual void SimulateLockstepTick( const CDRNLockstepTurn& turn, UInt32 tickInTurn ) = 0;

    /** A hash over the whole state, asked for between two turns */
    virtual UInt64 GetLockstepStateHash( void ) = 0;

    /** Writes the whole state, between two turns, for a member that joins again; false when it cannot */
    virtual bool SaveLockstepState( CORE::CDynamicBuffer& state ) = 0;

    /** Takes a state SaveLockstepState() of the host wrote. The host is another machine: the data has to be checked. */
    virtual bool LoadLockstepState( const CORE::CDynamicBuffer& state ) = 0;

    /** After the states differed: writes what helps to find out why, it goes with the log. At most 1 MB is taken. */
    virtual void WriteLockstepDiagnostics( CORE::CDynamicBuffer& diagnostics );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H ? */
