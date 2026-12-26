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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEPMODEL_H
#define GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEPMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H
#include "gucefDRN_CIDRNLockstepClient.h"
#define GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H
#endif /* GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A simulation in which everything depends on everything before it: cells mixed by a generator that is part of the
 *  state. One command more, less, changed or in another order gives another state for good.
 */
class CTestDRNLockstepModel : public GUCEF::DRN::CIDRNLockstepClient
{
    public:

    enum { CellCount = 256, MaxMembers = 32, ThingsPerMember = 3 };

    CTestDRNLockstepModel( void );
    virtual ~CTestDRNLockstepModel();

    virtual bool BeginLockstepRun( const GUCEF::DRN::CDRNLockstepRunInfo& runInfo ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SimulateLockstepTick( const GUCEF::DRN::CDRNLockstepTurn& turn, GUCEF::UInt32 tickInTurn ) GUCEF_VIRTUAL_OVERRIDE;
    virtual GUCEF::UInt64 GetLockstepStateHash( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SaveLockstepState( GUCEF::CORE::CDynamicBuffer& state ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool LoadLockstepState( const GUCEF::CORE::CDynamicBuffer& state ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteLockstepDiagnostics( GUCEF::CORE::CDynamicBuffer& diagnostics ) GUCEF_VIRTUAL_OVERRIDE;

    /** What a command of a test holds: a number that counts up per member, then size bytes of noise */
    static void MakeCommand( GUCEF::UInt32 number, GUCEF::UInt32 noiseSize, GUCEF::UInt32& noise, GUCEF::CORE::CDynamicBuffer& command );

    // what the test sets
    GUCEF::UInt32 captureAtTurn;        /**< keep the hash of the state before this turn */
    GUCEF::UInt32 corruptAtTurn;        /**< change one bit of the state in this turn, GUCEF_UINT32MAX for never */
    bool refuseBegin;
    bool refuseSave;
    bool refuseLoad;
    GUCEF::UInt32 paddingBytes;         /**< makes the saved state this much larger */
    GUCEF::UInt32 teams;                /**< members play in this many teams that look after the things of one who is dropped, 0 for no such game */

    // what the test reads
    bool captured;
    GUCEF::UInt64 capturedHash;
    GUCEF::UInt32 beginCount;
    GUCEF::UInt32 loadCount;
    GUCEF::UInt32 tickCount;            /**< simulated by this object, a loaded state does not count */
    GUCEF::UInt32 turnErrors;           /**< turns or ticks that were not the next */
    GUCEF::UInt32 orderErrors;          /**< commands whose number was not the next of the member */
    GUCEF::UInt32 rosterChanges;
    GUCEF::CORE::CDynamicBuffer runData;

    /** The commands of a member so far, part of the state */
    GUCEF::UInt32 GetCommandCount( GUCEF::UInt32 memberId ) const;

    /** Who looks after a thing of a dropped member, 0 for nobody. Member m owns the things (m-1) * ThingsPerMember and up */
    GUCEF::UInt32 GetCustodian( GUCEF::UInt32 thing ) const;

    /** How many commands a thing took from who may give it any */
    GUCEF::UInt32 GetOrderCount( GUCEF::UInt32 thing ) const;

    private:

    GUCEF::UInt32 Next( void );

    /** The game: those who come back get their things back, then what the dropped ones had or held is shared out */
    void ChangeCustody( const GUCEF::DRN::CDRNLockstepTurn& turn );
    void ShareOut( GUCEF::UInt32 thing );
    void GiveOrder( GUCEF::UInt32 memberId, const GUCEF::UInt8* command, GUCEF::UInt32 size );

    GUCEF::UInt32 m_nextTurn;
    GUCEF::UInt32 m_nextTick;
    GUCEF::UInt32 m_ticksPerTurn;
    GUCEF::UInt32 m_generator;
    GUCEF::UInt32 m_cells[ CellCount ];
    GUCEF::UInt32 m_commandCounts[ MaxMembers + 1 ];
    GUCEF::UInt32 m_lastNumbers[ MaxMembers + 1 ];
    bool m_active[ MaxMembers + 1 ];
    GUCEF::UInt32 m_custodians[ MaxMembers * ThingsPerMember ];
    GUCEF::UInt32 m_orders[ MaxMembers * ThingsPerMember ];
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEPMODEL_H ? */
