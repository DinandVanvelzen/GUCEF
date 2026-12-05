/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#include <math.h>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestAllocationCounter.h"
#include "TestBatchSupport.h"
#include "TestParallelBatch.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Characters: instances of the scene graph, owned */
class CTestCharacters
{
    public:

    CTestCharacters( void ) : m_instances() {}

    ~CTestCharacters()
    {
        for ( size_t i=0; i<m_instances.size(); ++i )
            GUCEF_DELETE m_instances[ i ];
    }

    bool Make( const STestBatchScene& scene, UInt32 count, CAnimationBindingCache& bindings, const TAnimationGraphDefinitionPtr* graph = GUCEF_NULL )
    {
        CORE::CString problem;
        for ( UInt32 n=0; n<count; ++n )
        {
            CAnimationGraphInstance* instance = GUCEF_NEW CAnimationGraphInstance();
            m_instances.push_back( instance );
            if ( !instance->Instantiate( GUCEF_NULL != graph ? *graph : scene.graph, scene.skeleton, scene.mapping, &bindings, &problem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestParallelBatch: instantiation failed: " << problem );
                return false;
            }
        }
        return true;
    }

    bool AddTo( CAnimationUpdateBatch& batch )
    {
        for ( size_t i=0; i<m_instances.size(); ++i )
        {
            if ( !batch.Add( *m_instances[ i ] ) )
                return false;
        }
        return true;
    }

    void Attach( CTestBatchEventRecorder& recorder )
    {
        for ( size_t i=0; i<m_instances.size(); ++i )
            recorder.Attach( *m_instances[ i ], static_cast< UInt32 >( i ) );
    }

    void Drive( UInt32 frame )
    {
        for ( size_t i=0; i<m_instances.size(); ++i )
            DriveTestBatchParameters( *m_instances[ i ], static_cast< UInt32 >( i ), frame );
    }

    CAnimationGraphInstance& Get( UInt32 index ) { return *m_instances[ index ]; }

    private:

    GUCEF::vector< CAnimationGraphInstance* > m_instances;
};

/*-------------------------------------------------------------------------*/

/** Whether the poses of two batches are the same bit for bit, every one evaluated */
bool
BatchesBitEqual( const CAnimationUpdateBatch& a, const CAnimationUpdateBatch& b )
{
    if ( a.GetInstanceCount() != b.GetInstanceCount() )
        return false;
    for ( UInt32 i=0; i<a.GetInstanceCount(); ++i )
    {
        if ( !a.IsPoseValid( i ) || !b.IsPoseValid( i ) || !TestPosesBitEqual( *a.GetPose( i ), *b.GetPose( i ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Records which threads ran the chunks of a run */
class CThreadRecordingBody : public CIAnimationParallelExecutor::CBody
{
    public:

    static const UInt32 ChunkCount = 64;

    UInt32 throwAt;
    MT::CTAtomic< UInt32 > executed;
    GUCEF::TSystemThreadId threads[ ChunkCount ];
    UInt32 participants[ ChunkCount ];

    CThreadRecordingBody( void ) : throwAt( ChunkCount ), executed( 0 )
    {
        for ( UInt32 i=0; i<ChunkCount; ++i )
        {
            threads[ i ] = 0;
            participants[ i ] = 0;
        }
    }

    virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE
    {
        threads[ chunkIndex ] = MT::GetCurrentThreadSystemID();
        participants[ chunkIndex ] = participantIndex;
        // some work, so that the workers wake up in time to take part
        volatile Float32 sink = 0.0f;
        for ( UInt32 i=0; i<20000; ++i )
            sink = sink + sinf( static_cast< Float32 >( i ) );
        executed.FetchAdd( 1, MT::MEMORDER_ACQ_REL );
        if ( chunkIndex == throwAt )
            throw std::exception();
    }
};

/*-------------------------------------------------------------------------*/

/** Milliseconds per update of the batch over 'updates' updates */
Float64
TimeBatch( CAnimationUpdateBatch& batch, CTestCharacters& characters, UInt32 firstFrame, UInt32 updates )
{
    const UInt64 start = MT::PrecisionTickCount();
    for ( UInt32 f=0; f<updates; ++f )
    {
        characters.Drive( firstFrame + f );
        batch.Update( 0.0333f );
    }
    const UInt64 ticks = MT::PrecisionTickCount() - start;
    return 1000.0 * static_cast< Float64 >( ticks ) / static_cast< Float64 >( MT::PrecisionTimerResolution() ) / static_cast< Float64 >( updates );
}

}  /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformParallelBatchTests( void )
{
    STestBatchScene scene;
    CORE::CString problem;
    const bool ready = MakeTestBatchScene( scene, problem );
    if ( !ready )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestParallelBatch: the scene: " << problem );

    static const UInt32 CharacterCount = 100;
    // an executor of its own with a fixed number of workers, so the test does not depend on the machine
    CAnimationTaskPoolExecutor poolExecutor( 3, "AnimationWorkersTest" );

    GUCEF_TESTFW_TESTCASE( "ParallelBatch: Worker tasks of the task manager take part in runs; a chunk that throws fails the run" )
    try
    {
        ASSERT_TRUE( 4 == poolExecutor.GetMaxParticipantCount() );
        ASSERT_TRUE( 1 == CAnimationGlobal::Instance()->GetSerialExecutor().GetMaxParticipantCount() );

        // the serial executor: every chunk on this thread, in order
        CThreadRecordingBody serial;
        ASSERT_TRUE( CAnimationGlobal::Instance()->GetSerialExecutor().Run( serial, CThreadRecordingBody::ChunkCount ) );
        ASSERT_TRUE( CThreadRecordingBody::ChunkCount == serial.executed.Load( MT::MEMORDER_ACQUIRE ) );
        bool allHere = true;
        for ( UInt32 c=0; c<CThreadRecordingBody::ChunkCount; ++c )
            allHere = allHere && serial.threads[ c ] == MT::GetCurrentThreadSystemID() && 0 == serial.participants[ c ];
        ASSERT_TRUE( allHere );

        // the pool: other threads take part, each one a task of the task manager
        const GUCEF::TSystemThreadId self = MT::GetCurrentThreadSystemID();
        bool sawWorker = false;
        bool allTasks = true;
        bool participantsValid = true;
        for ( UInt32 attempt=0; attempt<50 && !sawWorker; ++attempt )
        {
            CThreadRecordingBody body;
            ASSERT_TRUE( poolExecutor.Run( body, CThreadRecordingBody::ChunkCount ) );
            ASSERT_TRUE( CThreadRecordingBody::ChunkCount == body.executed.Load( MT::MEMORDER_ACQUIRE ) );
            for ( UInt32 c=0; c<CThreadRecordingBody::ChunkCount; ++c )
            {
                participantsValid = participantsValid && body.participants[ c ] < poolExecutor.GetMaxParticipantCount();
                if ( body.threads[ c ] == self )
                {
                    participantsValid = participantsValid && 0 == body.participants[ c ];
                    continue;
                }
                sawWorker = true;
                participantsValid = participantsValid && body.participants[ c ] > 0;
                UInt32 taskId = 0;
                allTasks = allTasks && CORE::CCoreGlobal::Instance()->GetTaskManager().GetTaskIdForThreadId( body.threads[ c ], taskId ) && 0 != taskId;
            }
        }
        ASSERT_TRUE( sawWorker );
        ASSERT_TRUE( allTasks );
        ASSERT_TRUE( participantsValid );
        // the worker tasks start on their own threads: give the last ones time to enter their loops
        for ( UInt32 waited=0; waited<5000 && 3 != poolExecutor.GetRunningWorkerCount(); ++waited )
            MT::PrecisionDelay( 1 );
        ASSERT_TRUE( 3 == poolExecutor.GetRunningWorkerCount() );

        // a chunk that throws: the run fails, the other chunks still ran
        CThreadRecordingBody throwing;
        throwing.throwAt = 5;
        ASSERT_FALSE( poolExecutor.Run( throwing, CThreadRecordingBody::ChunkCount ) );
        ASSERT_TRUE( CThreadRecordingBody::ChunkCount == throwing.executed.Load( MT::MEMORDER_ACQUIRE ) );
        CThreadRecordingBody throwingSerial;
        throwingSerial.throwAt = 5;
        ASSERT_FALSE( CAnimationGlobal::Instance()->GetSerialExecutor().Run( throwingSerial, CThreadRecordingBody::ChunkCount ) );
        ASSERT_TRUE( CThreadRecordingBody::ChunkCount == throwingSerial.executed.Load( MT::MEMORDER_ACQUIRE ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ParallelBatch: Serial and task pool executors give identical poses and identical event sequences" )
    try
    {
        ASSERT_TRUE( ready );
        if ( !ready )
            throw std::exception();
        CAnimationBindingCache bindings( CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        CTestCharacters serialCharacters;
        CTestCharacters poolCharacters;
        ASSERT_TRUE( serialCharacters.Make( scene, CharacterCount, bindings ) && poolCharacters.Make( scene, CharacterCount, bindings ) );
        CAnimationUpdateBatch serialBatch;
        CAnimationUpdateBatch poolBatch( &poolExecutor );
        ASSERT_TRUE( &serialBatch.GetExecutor() == &CAnimationGlobal::Instance()->GetSerialExecutor() );
        ASSERT_TRUE( poolBatch.SetChunkSize( 1 ) );
        ASSERT_TRUE( serialCharacters.AddTo( serialBatch ) && poolCharacters.AddTo( poolBatch ) );
        ASSERT_TRUE( CharacterCount == serialBatch.GetInstanceCount() && CharacterCount == poolBatch.GetInstanceCount() );
        // an instance is in a batch once; one that is not instantiated is refused
        ASSERT_FALSE( serialBatch.Add( serialCharacters.Get( 0 ) ) );
        CAnimationGraphInstance empty;
        ASSERT_FALSE( serialBatch.Add( empty ) );

        CTestBatchEventRecorder serialEvents;
        CTestBatchEventRecorder poolEvents;
        serialCharacters.Attach( serialEvents );
        poolCharacters.Attach( poolEvents );

        bool updated = true;
        bool equal = true;
        for ( UInt32 frame=0; frame<300; ++frame )
        {
            serialCharacters.Drive( frame );
            poolCharacters.Drive( frame );
            updated = serialBatch.Update( 0.0333f ) && updated;
            updated = poolBatch.Update( 0.0333f ) && updated;
            equal = equal && BatchesBitEqual( serialBatch, poolBatch );
        }
        ASSERT_TRUE( updated );
        ASSERT_TRUE( equal );
        ASSERT_TRUE( 0 == serialBatch.GetFailedEvaluationCount() && 0 == poolBatch.GetFailedEvaluationCount() );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestParallelBatch: " << serialEvents.sequence.size() << " events of " << CharacterCount << " characters over 300 frames" );
        ASSERT_TRUE( serialEvents.sequence.size() > 100 );
        ASSERT_TRUE( serialEvents.sequence == poolEvents.sequence );

        // removing an instance keeps the others in order
        ASSERT_TRUE( serialBatch.Remove( serialCharacters.Get( 10 ) ) );
        ASSERT_FALSE( serialBatch.Remove( serialCharacters.Get( 10 ) ) );
        ASSERT_TRUE( CharacterCount - 1 == serialBatch.GetInstanceCount() && 10 == serialBatch.FindInstance( serialCharacters.Get( 11 ) ) );
        ASSERT_TRUE( serialBatch.Clear() && 0 == serialBatch.GetInstanceCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ParallelBatch: Asynchronous updates finish with FinishUpdate(); the batch refuses mutation in between" )
    try
    {
        ASSERT_TRUE( ready );
        if ( !ready )
            throw std::exception();
        CAnimationBindingCache bindings( CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        CTestCharacters reference;
        CTestCharacters asynchronous;
        ASSERT_TRUE( reference.Make( scene, CharacterCount, bindings ) && asynchronous.Make( scene, CharacterCount, bindings ) );
        CAnimationUpdateBatch referenceBatch;
        CAnimationUpdateBatch asyncBatch( &poolExecutor );
        ASSERT_TRUE( reference.AddTo( referenceBatch ) && asynchronous.AddTo( asyncBatch ) );
        CTestBatchEventRecorder referenceEvents;
        CTestBatchEventRecorder asyncEvents;
        reference.Attach( referenceEvents );
        asynchronous.Attach( asyncEvents );

        ASSERT_FALSE( asyncBatch.FinishUpdate() );
        bool queued = true;
        bool refused = true;
        bool finished = true;
        bool equal = true;
        bool noEventsEarly = true;
        CAnimationGraphInstance extra;
        ASSERT_TRUE( extra.Instantiate( scene.graph, scene.skeleton, scene.mapping, &bindings, &problem ) );
        for ( UInt32 frame=0; frame<60; ++frame )
        {
            reference.Drive( frame );
            asynchronous.Drive( frame );
            ASSERT_TRUE( referenceBatch.Update( 0.0333f ) );

            const size_t eventsBefore = asyncEvents.sequence.size();
            CORE::CFutureResult future = asyncBatch.BeginUpdateAsync( 0.0333f, "AnimationUpdateTest" );
            queued = queued && future.HasAFuture() && asyncBatch.IsUpdateInProgress();
            if ( 0 == frame % 10 )
            {
                // every mutation is refused while the task may run
                refused = refused && !asyncBatch.Add( extra ) && !asyncBatch.Remove( asynchronous.Get( 0 ) ) && !asyncBatch.Clear();
                refused = refused && !asyncBatch.Update( 0.0333f ) && !asyncBatch.SetExecutor( GUCEF_NULL ) && !asyncBatch.SetChunkSize( 2 );
                refused = refused && asyncBatch.BeginUpdateAsync( 0.0333f, "AnimationUpdateTest" ).HasNoFuture();
                refused = refused && CharacterCount == asyncBatch.GetInstanceCount();
            }
            future.Await();
            // the events wait for FinishUpdate() on this thread
            noEventsEarly = noEventsEarly && asyncEvents.sequence.size() == eventsBefore;
            finished = asyncBatch.FinishUpdate() && finished;
            finished = finished && !asyncBatch.IsUpdateInProgress();
            equal = equal && BatchesBitEqual( referenceBatch, asyncBatch );
        }
        ASSERT_TRUE( queued );
        ASSERT_TRUE( refused );
        ASSERT_TRUE( noEventsEarly );
        ASSERT_TRUE( finished );
        ASSERT_TRUE( equal );
        ASSERT_TRUE( referenceEvents.sequence.size() > 0 && referenceEvents.sequence == asyncEvents.sequence );
        ASSERT_FALSE( asyncBatch.FinishUpdate() );

        // the instances are back with this thread: they take parameters and update here again
        asynchronous.Drive( 60 );
        ASSERT_TRUE( asyncBatch.Update( 0.0333f ) );

        // a batch that goes while its update runs waits for the task
        {
            CAnimationUpdateBatch leaving( &poolExecutor );
            ASSERT_TRUE( leaving.Add( extra ) );
            ASSERT_TRUE( leaving.BeginUpdateAsync( 0.0333f, "AnimationUpdateTest" ).HasAFuture() );
        }
        extra.ReleaseOwnerThread();
        ASSERT_TRUE( extra.DispatchEvents() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ParallelBatch: The timing of a batch of 100 characters, serial and on the task pool (reported)" )
    try
    {
        ASSERT_TRUE( ready );
        if ( !ready )
            throw std::exception();
        CAnimationBindingCache bindings( CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        CTestCharacters serialCharacters;
        CTestCharacters poolCharacters;
        ASSERT_TRUE( serialCharacters.Make( scene, CharacterCount, bindings ) && poolCharacters.Make( scene, CharacterCount, bindings ) );
        CAnimationTaskPoolExecutor& shared = CAnimationGlobal::Instance()->GetTaskPoolExecutor();
        CAnimationUpdateBatch serialBatch;
        CAnimationUpdateBatch poolBatch( &shared );
        ASSERT_TRUE( serialCharacters.AddTo( serialBatch ) && poolCharacters.AddTo( poolBatch ) );
        // warm up, then measure
        TimeBatch( serialBatch, serialCharacters, 0, 20 );
        TimeBatch( poolBatch, poolCharacters, 0, 20 );
        const Float64 serialMs = TimeBatch( serialBatch, serialCharacters, 20, 200 );
        const Float64 poolMs = TimeBatch( poolBatch, poolCharacters, 20, 200 );
        ASSERT_TRUE( BatchesBitEqual( serialBatch, poolBatch ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestParallelBatch: a batch of " << CharacterCount << " characters takes " << serialMs <<
                   " ms per update serial and " << poolMs << " ms on the task pool executor with " << shared.GetWorkerCount() <<
                   " workers plus the calling thread (" << ( poolMs > 0.0 ? serialMs / poolMs : 0.0 ) << " times as fast)" );
        ASSERT_TRUE( serialMs > 0.0 && poolMs > 0.0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
