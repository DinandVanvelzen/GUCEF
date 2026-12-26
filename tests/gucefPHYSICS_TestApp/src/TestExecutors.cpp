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

#include "TestExecutors.h"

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

class CChunkCoverageBody : public PHYSICS::CIPhysicsParallelExecutor::CBody
{
    public:

    explicit CChunkCoverageBody( UInt32 chunkCount, UInt32 maxParticipants )
        : m_chunkCounts( chunkCount, 0 )
        , m_chunkValues( chunkCount, 0 )
        , m_maxParticipants( maxParticipants )
        , m_invalidParticipant( 0 )
    {GUCEF_TRACE;
    }

    virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( participantIndex >= m_maxParticipants )
            m_invalidParticipant.Store( 1, MT::MEMORDER_RELEASE );
        m_chunkCounts[ chunkIndex ] += 1;
        m_chunkValues[ chunkIndex ] = ( chunkIndex * 2654435761U ) ^ 0xA5A5A5A5U;
    }

    bool VerifyExactCoverage( void ) const
    {
        if ( 0 != m_invalidParticipant.Load( MT::MEMORDER_ACQUIRE ) )
            return false;
        for ( size_t i = 0; i < m_chunkCounts.size(); ++i )
        {
            const UInt32 expected = ( static_cast< UInt32 >( i ) * 2654435761U ) ^ 0xA5A5A5A5U;
            if ( 1 != m_chunkCounts[ i ] || m_chunkValues[ i ] != expected )
                return false;
        }
        return true;
    }

    private:

    GUCEF::vector< UInt32 > m_chunkCounts;
    GUCEF::vector< UInt32 > m_chunkValues;
    UInt32 m_maxParticipants;
    MT::CTAtomic< UInt32 > m_invalidParticipant;
};

/*-------------------------------------------------------------------------*/

class CThrowingChunkBody : public PHYSICS::CIPhysicsParallelExecutor::CBody
{
    public:

    explicit CThrowingChunkBody( UInt32 failIndex )
        : m_failIndex( failIndex )
        , m_executed( 0 )
    {GUCEF_TRACE;
    }

    virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) participantIndex;
        m_executed.FetchAdd( 1, MT::MEMORDER_ACQ_REL );
        if ( chunkIndex == m_failIndex )
            throw 1;
    }

    UInt32 GetExecutedCount( void ) const
    {
        return m_executed.Load( MT::MEMORDER_ACQUIRE );
    }

    private:

    UInt32 m_failIndex;
    MT::CTAtomic< UInt32 > m_executed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformExecutorsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Executors: Serial executor covers zero, single and multi-chunk ranges" )
    try
    {
        PHYSICS::CPhysicsSerialExecutor executor;
        ASSERT_TRUE( 1 == executor.GetMaxParticipantCount() );

        const UInt32 counts[ 4 ] = { 0, 1, 17, 257 };
        for ( UInt32 c = 0; c < 4; ++c )
        {
            CChunkCoverageBody body( counts[ c ], executor.GetMaxParticipantCount() );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == executor.Run( body, counts[ c ] ) );
            ASSERT_TRUE( body.VerifyExactCoverage() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Executors: TaskPool executor matches serial coverage across 0, 1, 2 and 4 workers" )
    try
    {
        const UInt32 workerCounts[ 4 ] = { 0, 1, 2, 4 };
        const UInt32 chunkCounts[ 4 ] = { 0, 1, 17, 257 };

        for ( UInt32 w = 0; w < 4; ++w )
        {
            PHYSICS::CPhysicsTaskPoolExecutor executor( workerCounts[ w ] );
            ASSERT_TRUE( executor.GetWorkerCount() == workerCounts[ w ] );
            ASSERT_TRUE( executor.GetMaxParticipantCount() == 1 + workerCounts[ w ] );

            for ( UInt32 c = 0; c < 4; ++c )
            {
                CChunkCoverageBody body( chunkCounts[ c ], executor.GetMaxParticipantCount() );
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == executor.Run( body, chunkCounts[ c ] ) );
                ASSERT_TRUE( body.VerifyExactCoverage() );
            }

            /* Verify workers can be stopped and restarted cleanly */
            executor.StopWorkers();
            CChunkCoverageBody afterRestart( 64, executor.GetMaxParticipantCount() );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == executor.Run( afterRestart, 64 ) );
            ASSERT_TRUE( afterRestart.VerifyExactCoverage() );
            executor.Shutdown();
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Executors: Chunk exceptions report backend error without hanging" )
    try
    {
        PHYSICS::CPhysicsSerialExecutor serial;
        CThrowingChunkBody serialBody( 3 );
        ASSERT_TRUE( PHYSICS::PHYSICSRESULT_BACKEND_ERROR == serial.Run( serialBody, 10 ) );
        ASSERT_TRUE( serialBody.GetExecutedCount() >= 4 );

        PHYSICS::CPhysicsTaskPoolExecutor pool( 2 );
        CThrowingChunkBody poolBody( 5 );
        ASSERT_TRUE( PHYSICS::PHYSICSRESULT_BACKEND_ERROR == pool.Run( poolBody, 32 ) );
        ASSERT_TRUE( 32 == poolBody.GetExecutedCount() );
        pool.Shutdown();
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
