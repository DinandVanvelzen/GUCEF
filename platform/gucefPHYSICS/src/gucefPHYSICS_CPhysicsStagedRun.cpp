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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "gucefPHYSICS_CPhysicsStagedRun.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CPhysicsStagedRun::CBody::OnStageCompleted( UInt32 stageIndex, UInt32 participantIndex )
{
    (void) stageIndex;
    (void) participantIndex;
}

/*-------------------------------------------------------------------------*/

CPhysicsStagedRun::CRunnerBody::CRunnerBody( CPhysicsStagedRun& run, CPhysicsStagedRun::CBody& stageBody )
    : m_run( run )
    , m_stageBody( stageBody )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsStagedRun::CRunnerBody::~CRunnerBody()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPhysicsStagedRun::CRunnerBody::ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex )
{
    (void) chunkIndex;
    m_run.ExecuteParticipantLoop( m_stageBody, participantIndex );
}

/*-------------------------------------------------------------------------*/

CPhysicsStagedRun::CPhysicsStagedRun( void )
    : m_stageBlockCounts()
    , m_stageCount( 0 )
    , m_stageAndNextBlock( 0 )
    , m_stageRemaining( 0 )
    , m_failed( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsStagedRun::~CPhysicsStagedRun()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPhysicsStagedRun::ReserveStages( UInt32 stageCount )
{GUCEF_TRACE;

    m_stageBlockCounts.reserve( stageCount );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStagedRun::AdvanceStage( CBody& stageBody, UInt32 completedStage, UInt32 participantIndex )
{
    try
    {
        stageBody.OnStageCompleted( completedStage, participantIndex );
    }
    catch ( ... )
    {
        m_failed.Store( 1, MT::MEMORDER_RELEASE );
    }

    UInt32 nextStage = completedStage + 1;
    while ( nextStage < m_stageCount && 0 == m_stageBlockCounts[ nextStage ] )
    {
        try
        {
            stageBody.OnStageCompleted( nextStage, participantIndex );
        }
        catch ( ... )
        {
            m_failed.Store( 1, MT::MEMORDER_RELEASE );
        }
        ++nextStage;
    }

    if ( nextStage < m_stageCount )
        m_stageRemaining.Store( m_stageBlockCounts[ nextStage ], MT::MEMORDER_RELEASE );

    m_stageAndNextBlock.Store( PackState( nextStage, 0 ), MT::MEMORDER_RELEASE );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStagedRun::ExecuteParticipantLoop( CBody& stageBody, UInt32 participantIndex )
{
    static const UInt32 MaxSpinIterations = 64;
    UInt32 spinCount = 0;

    for ( ;; )
    {
        UInt64 packed = m_stageAndNextBlock.Load( MT::MEMORDER_ACQUIRE );
        const UInt32 stage = static_cast< UInt32 >( packed >> 32 );
        if ( stage >= m_stageCount )
            return;

        const UInt32 block = static_cast< UInt32 >( packed & 0xFFFFFFFFULL );
        const UInt32 blockCount = m_stageBlockCounts[ stage ];

        if ( block < blockCount )
        {
            const UInt64 desired = PackState( stage, block + 1 );
            if ( m_stageAndNextBlock.CompareExchangeWeak( packed, desired, MT::MEMORDER_ACQ_REL, MT::MEMORDER_ACQUIRE ) )
            {
                spinCount = 0;
                try
                {
                    stageBody.ExecuteStageBlock( stage, block, participantIndex );
                }
                catch ( ... )
                {
                    m_failed.Store( 1, MT::MEMORDER_RELEASE );
                }

                const UInt32 prevRemaining = m_stageRemaining.FetchSub( 1, MT::MEMORDER_ACQ_REL );
                if ( 1 == prevRemaining )
                    AdvanceStage( stageBody, stage, participantIndex );
            }
            continue;
        }

        /* All blocks of the current stage are already claimed by active participants; wait for advance */
        if ( spinCount < MaxSpinIterations )
        {
            ++spinCount;
            MT::AtomicCpuRelax();
        }
        else
        {
            MT::ThreadDelay( 0 );
        }
    }
}

/*-------------------------------------------------------------------------*/

TPhysicsResult
CPhysicsStagedRun::Run( CIPhysicsParallelExecutor& executor, CBody& body )
{GUCEF_TRACE;

    const UInt32 stageCount = body.GetStageCount();
    if ( 0 == stageCount )
        return PHYSICSRESULT_SUCCESS;

    m_stageCount = stageCount;
    m_stageBlockCounts.resize( stageCount );
    m_failed.Store( 0, MT::MEMORDER_RELEASE );

    UInt32 firstNonEmptyStage = stageCount;
    for ( UInt32 s = 0; s < stageCount; ++s )
    {
        const UInt32 blocks = body.GetStageBlockCount( s );
        m_stageBlockCounts[ s ] = blocks;
        if ( firstNonEmptyStage == stageCount && blocks > 0 )
            firstNonEmptyStage = s;
    }

    const UInt32 maxParticipants = executor.GetMaxParticipantCount();

    /* Fast path: serial executor (or no non-empty stages) runs strictly in order on calling thread */
    if ( maxParticipants <= 1 || firstNonEmptyStage == stageCount )
    {
        bool hadError = false;
        for ( UInt32 s = 0; s < stageCount; ++s )
        {
            const UInt32 blocks = m_stageBlockCounts[ s ];
            for ( UInt32 b = 0; b < blocks; ++b )
            {
                try
                {
                    body.ExecuteStageBlock( s, b, 0 );
                }
                catch ( ... )
                {
                    hadError = true;
                }
            }
            try
            {
                body.OnStageCompleted( s, 0 );
            }
            catch ( ... )
            {
                hadError = true;
            }
        }
        return hadError ? PHYSICSRESULT_BACKEND_ERROR : PHYSICSRESULT_SUCCESS;
    }

    /* Notify any leading empty stages before publishing the first non-empty stage */
    for ( UInt32 s = 0; s < firstNonEmptyStage; ++s )
    {
        try
        {
            body.OnStageCompleted( s, 0 );
        }
        catch ( ... )
        {
            m_failed.Store( 1, MT::MEMORDER_RELEASE );
        }
    }

    m_stageRemaining.Store( m_stageBlockCounts[ firstNonEmptyStage ], MT::MEMORDER_RELEASE );
    m_stageAndNextBlock.Store( PackState( firstNonEmptyStage, 0 ), MT::MEMORDER_RELEASE );

    CRunnerBody runner( *this, body );
    const TPhysicsResult execResult = executor.Run( runner, maxParticipants );

    if ( PHYSICSRESULT_SUCCESS != execResult )
        return execResult;
    return 0 != m_failed.Load( MT::MEMORDER_ACQUIRE ) ? PHYSICSRESULT_BACKEND_ERROR : PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
