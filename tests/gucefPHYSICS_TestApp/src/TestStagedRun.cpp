/*
 *  gucefPHYSICS_TestApp: GUCEF test application for the Physics module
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

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestStagedRun.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CBarrierVerifyStagedBody : public PHYSICS::CPhysicsStagedRun::CBody
{
    public:

    explicit CBarrierVerifyStagedBody( UInt32 stageCount )
        : m_stageCount( stageCount )
        , m_stageBlocks( stageCount, 0 )
        , m_stageOffsets( stageCount, 0 )
        , m_blockHits()
        , m_stageCompletedCount( stageCount, 0 )
        , m_currentExpectedStage( 0 )
        , m_orderViolation( 0 )
        , m_completedBlocksInStage( 0 )
        , m_totalBlocks( 0 )
    {GUCEF_TRACE;

        UInt32 offset = 0;
        for ( UInt32 s = 0; s < stageCount; ++s )
        {
            UInt32 blocks = 0;
            if ( 0 == ( s % 17 ) )
                blocks = 0;                 /* empty stage */
            else if ( 0 == ( s % 5 ) )
                blocks = 1;                 /* single-block stage */
            else
                blocks = 1 + ( s % 7 );     /* multi-block stage */

            m_stageBlocks[ s ] = blocks;
            m_stageOffsets[ s ] = offset;
            offset += blocks;
        }
        m_totalBlocks = offset;
        m_blockHits.resize( m_totalBlocks, 0 );
    }

    virtual UInt32 GetStageCount( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return m_stageCount;
    }

    virtual UInt32 GetStageBlockCount( UInt32 stageIndex ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return m_stageBlocks[ stageIndex ];
    }

    virtual void ExecuteStageBlock( UInt32 stageIndex, UInt32 blockIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) participantIndex;
        const UInt32 expected = m_currentExpectedStage.Load( MT::MEMORDER_ACQUIRE );
        if ( stageIndex != expected )
            m_orderViolation.Store( 1, MT::MEMORDER_RELEASE );

        const UInt32 flatIndex = m_stageOffsets[ stageIndex ] + blockIndex;
        m_blockHits[ flatIndex ] += 1;
        m_completedBlocksInStage.FetchAdd( 1, MT::MEMORDER_ACQ_REL );
    }

    virtual void OnStageCompleted( UInt32 stageIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) participantIndex;
        const UInt32 expected = m_currentExpectedStage.Load( MT::MEMORDER_ACQUIRE );
        if ( stageIndex != expected )
            m_orderViolation.Store( 1, MT::MEMORDER_RELEASE );

        const UInt32 doneInStage = m_completedBlocksInStage.Exchange( 0, MT::MEMORDER_ACQ_REL );
        if ( doneInStage != m_stageBlocks[ stageIndex ] )
            m_orderViolation.Store( 1, MT::MEMORDER_RELEASE );

        m_stageCompletedCount[ stageIndex ] += 1;
        m_currentExpectedStage.Store( stageIndex + 1, MT::MEMORDER_RELEASE );
    }

    bool Verify( void ) const
    {
        if ( 0 != m_orderViolation.Load( MT::MEMORDER_ACQUIRE ) )
            return false;
        if ( m_currentExpectedStage.Load( MT::MEMORDER_ACQUIRE ) != m_stageCount )
            return false;
        for ( UInt32 s = 0; s < m_stageCount; ++s )
        {
            if ( 1 != m_stageCompletedCount[ s ] )
                return false;
        }
        for ( UInt32 i = 0; i < m_totalBlocks; ++i )
        {
            if ( 1 != m_blockHits[ i ] )
                return false;
        }
        return true;
    }

    private:

    UInt32 m_stageCount;
    GUCEF::vector< UInt32 > m_stageBlocks;
    GUCEF::vector< UInt32 > m_stageOffsets;
    GUCEF::vector< UInt32 > m_blockHits;
    GUCEF::vector< UInt32 > m_stageCompletedCount;
    MT::CTAtomic< UInt32 > m_currentExpectedStage;
    MT::CTAtomic< UInt32 > m_orderViolation;
    MT::CTAtomic< UInt32 > m_completedBlocksInStage;
    UInt32 m_totalBlocks;
};

/*-------------------------------------------------------------------------*/

class CEdgeStagedBody : public PHYSICS::CPhysicsStagedRun::CBody
{
    public:

    explicit CEdgeStagedBody( UInt32 stageCount )
        : m_stageCount( stageCount )
        , m_completed( 0 )
    {GUCEF_TRACE;
    }

    virtual UInt32 GetStageCount( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_stageCount; }
    virtual UInt32 GetStageBlockCount( UInt32 stageIndex ) const GUCEF_VIRTUAL_OVERRIDE { (void) stageIndex; return 0; }
    virtual void ExecuteStageBlock( UInt32 stageIndex, UInt32 blockIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) stageIndex;
        (void) blockIndex;
        (void) participantIndex;
    }

    virtual void OnStageCompleted( UInt32 stageIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) stageIndex;
        (void) participantIndex;
        m_completed.FetchAdd( 1, MT::MEMORDER_ACQ_REL );
    }

    UInt32 GetCompletedCount( void ) const { return m_completed.Load( MT::MEMORDER_ACQUIRE ); }

    private:

    UInt32 m_stageCount;
    MT::CTAtomic< UInt32 > m_completed;
};

/*-------------------------------------------------------------------------*/

class CThrowingStagedBody : public PHYSICS::CPhysicsStagedRun::CBody
{
    public:

    CThrowingStagedBody( void )
        : m_completed( 0 )
    {GUCEF_TRACE;
    }

    virtual UInt32 GetStageCount( void ) const GUCEF_VIRTUAL_OVERRIDE { return 10; }
    virtual UInt32 GetStageBlockCount( UInt32 stageIndex ) const GUCEF_VIRTUAL_OVERRIDE { (void) stageIndex; return 4; }
    virtual void ExecuteStageBlock( UInt32 stageIndex, UInt32 blockIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) participantIndex;
        if ( 4 == stageIndex && 2 == blockIndex )
            throw 1;
    }

    virtual void OnStageCompleted( UInt32 stageIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) stageIndex;
        (void) participantIndex;
        m_completed.FetchAdd( 1, MT::MEMORDER_ACQ_REL );
    }

    UInt32 GetCompletedCount( void ) const { return m_completed.Load( MT::MEMORDER_ACQUIRE ); }

    private:

    MT::CTAtomic< UInt32 > m_completed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformStagedRunTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "StagedRun: 500 stages complete cleanly with serial executor (0 workers)" )
    try
    {
        PHYSICS::CPhysicsSerialExecutor serial;
        PHYSICS::CPhysicsStagedRun stagedRun;
        stagedRun.ReserveStages( 500 );
        CBarrierVerifyStagedBody body( 500 );

        ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == stagedRun.Run( serial, body ) );
        ASSERT_TRUE( body.Verify() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StagedRun: 500 stages complete cleanly across 0, 1, 2 and 4 task-pool workers" )
    try
    {
        const UInt32 workerCounts[ 4 ] = { 0, 1, 2, 4 };
        PHYSICS::CPhysicsStagedRun stagedRun;
        stagedRun.ReserveStages( 500 );

        for ( UInt32 w = 0; w < 4; ++w )
        {
            PHYSICS::CPhysicsTaskPoolExecutor pool( workerCounts[ w ] );
            CBarrierVerifyStagedBody body( 500 );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == stagedRun.Run( pool, body ) );
            ASSERT_TRUE( body.Verify() );
            pool.Shutdown();
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StagedRun: Zero-stage, all-empty-stage and throwing-block cases" )
    try
    {
        PHYSICS::CPhysicsStagedRun stagedRun;
        PHYSICS::CPhysicsTaskPoolExecutor pool( 2 );

        CEdgeStagedBody zeroBody( 0 );
        ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == stagedRun.Run( pool, zeroBody ) );
        ASSERT_TRUE( 0 == zeroBody.GetCompletedCount() );

        CEdgeStagedBody emptyBody( 12 );
        ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == stagedRun.Run( pool, emptyBody ) );
        ASSERT_TRUE( 12 == emptyBody.GetCompletedCount() );

        CThrowingStagedBody throwBody;
        ASSERT_TRUE( PHYSICS::PHYSICSRESULT_BACKEND_ERROR == stagedRun.Run( pool, throwBody ) );
        ASSERT_TRUE( 10 == throwBody.GetCompletedCount() );

        pool.Shutdown();
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
