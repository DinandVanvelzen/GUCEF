/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_CPHYSICSSTAGEDRUN_H
#define GUCEF_PHYSICS_CPHYSICSSTAGEDRUN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#include "gucefPHYSICS_CIPhysicsParallelExecutor.h"
#define GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#endif /* GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Executes a sequence of stages in a single CIPhysicsParallelExecutor::Run() call (design §8.2).
 *  Within each stage, participants claim blocks dynamically with an atomic counter.
 *  When a stage has no unclaimed blocks left, waiting participants spin briefly and yield
 *  until the thread finishing the last claimed block invokes OnStageCompleted() and publishes
 *  the next stage.
 *
 *  Progress never depends on idle workers joining: calling-thread-only execution (0 workers)
 *  completes every stage cleanly without blocking.
 *
 *  Reuse one CPhysicsStagedRun instance across steps to avoid reallocating the stage table.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsStagedRun
{
    public:

    /** Callback interface supplying stages, per-stage block counts and block execution */
    class GUCEF_PHYSICS_PUBLIC_CPP CBody
    {
        public:

        CBody( void ) {}
        virtual ~CBody() {}

        virtual UInt32 GetStageCount( void ) const = 0;
        virtual UInt32 GetStageBlockCount( UInt32 stageIndex ) const = 0;
        virtual void ExecuteStageBlock( UInt32 stageIndex, UInt32 blockIndex, UInt32 participantIndex ) = 0;

        /** Optional hook executed once by the participant that completes the final block of a stage, before the next stage starts */
        virtual void OnStageCompleted( UInt32 stageIndex, UInt32 participantIndex );

        private:

        CBody( const CBody& src );
        CBody& operator=( const CBody& src );
    };

    CPhysicsStagedRun( void );
    ~CPhysicsStagedRun();

    /**
     *  Runs all stages of 'body' through 'executor' and returns when every stage completes.
     *  Returns PHYSICSRESULT_SUCCESS, or PHYSICSRESULT_BACKEND_ERROR if any block or stage hook threw.
     */
    TPhysicsResult Run( CIPhysicsParallelExecutor& executor, CBody& body );

    /** Pre-reserves storage for stage block counts to keep Run() allocation-free in steady state */
    void ReserveStages( UInt32 stageCount );

    private:

    class CRunnerBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CRunnerBody( CPhysicsStagedRun& run, CPhysicsStagedRun::CBody& stageBody );
        virtual ~CRunnerBody() GUCEF_VIRTUAL_OVERRIDE;

        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        private:

        CPhysicsStagedRun& m_run;
        CPhysicsStagedRun::CBody& m_stageBody;

        CRunnerBody( const CRunnerBody& src );
        CRunnerBody& operator=( const CRunnerBody& src );
    };

    static GUCEF_PHYSICS_FORCE_INLINE UInt64 PackState( UInt32 stageIndex, UInt32 nextBlock )
    {
        return ( static_cast< UInt64 >( stageIndex ) << 32 ) | static_cast< UInt64 >( nextBlock );
    }

    void ExecuteParticipantLoop( CBody& stageBody, UInt32 participantIndex );
    void AdvanceStage( CBody& stageBody, UInt32 completedStage, UInt32 participantIndex );

    CPhysicsStagedRun( const CPhysicsStagedRun& src );
    CPhysicsStagedRun& operator=( const CPhysicsStagedRun& src );

    private:

    GUCEF::vector< UInt32 > m_stageBlockCounts;
    UInt32 m_stageCount;
    MT::CTAtomic< UInt64 > m_stageAndNextBlock;
    MT::CTAtomic< UInt32 > m_stageRemaining;
    MT::CTAtomic< UInt32 > m_failed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSSTAGEDRUN_H ? */
