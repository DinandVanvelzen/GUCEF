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
#include "TestAllocationFree.h"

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

static const UInt32 CharacterCount = 100;

/** Runs 'updates' updates of the batch from 'firstFrame' with the parameters driven per character; counts allocations when asked */
UInt32
RunUpdates( CAnimationUpdateBatch& batch, CAnimationGraphInstance* const* instances, UInt32 firstFrame, UInt32 updates, bool count, bool& ok )
{
    if ( count )
        StartCountingAllocations();
    for ( UInt32 f=0; f<updates; ++f )
    {
        for ( UInt32 n=0; n<CharacterCount; ++n )
            DriveTestBatchParameters( *instances[ n ], n, firstFrame + f );
        ok = batch.Update( 0.0333f ) && ok;
    }
    return count ? StopCountingAllocations() : 0;
}

}  /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAllocationFreeTests( void )
{
    GUCEF_TESTFW_LONG_TESTCASE( "AllocationFree: 1000 warm updates of 100 instances with events, layers, blend space, retargeting and modifiers allocate nothing, serial and on the task pool" )
    try
    {
        STestBatchScene scene;
        CORE::CString problem;
        const bool ready = MakeTestBatchScene( scene, problem );
        if ( !ready )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestAllocationFree: the scene: " << problem );
        ASSERT_TRUE( ready );
        if ( !ready )
            throw std::exception();

        CAnimationBindingCache bindings( CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        CAnimationGraphInstance* instances[ CharacterCount ];
        for ( UInt32 n=0; n<CharacterCount; ++n )
            instances[ n ] = GUCEF_NULL;
        CTestBatchEventRecorder recorder;
        recorder.record = false;
        CAnimationUpdateBatch batch;
        bool built = true;
        for ( UInt32 n=0; n<CharacterCount; ++n )
        {
            instances[ n ] = GUCEF_NEW CAnimationGraphInstance();
            built = built && instances[ n ]->Instantiate( scene.graph, scene.skeleton, scene.mapping, &bindings, &problem ) && batch.Add( *instances[ n ] );
            recorder.Attach( *instances[ n ], n );
        }
        ASSERT_TRUE( built );
        if ( built )
        {
            // the locomotion clips are role space clips: they play through retarget bindings
            ASSERT_TRUE( bindings.GetClipBindingCount() > 0 );

            bool ok = true;
            RunUpdates( batch, instances, 0, 100, false, ok );
            const UInt32 eventsBefore = recorder.events;
            const UInt32 serialAllocations = RunUpdates( batch, instances, 100, 1000, true, ok );
            const UInt32 serialEvents = recorder.events - eventsBefore;

            // the same batch on the task pool: the calling thread is counted, the workers are not
            CAnimationTaskPoolExecutor& pool = CAnimationGlobal::Instance()->GetTaskPoolExecutor();
            ASSERT_TRUE( batch.SetExecutor( &pool ) );
            RunUpdates( batch, instances, 1100, 50, false, ok );
            const UInt32 poolAllocations = RunUpdates( batch, instances, 1150, 1000, true, ok );

            UInt32 overflows = 0;
            for ( UInt32 n=0; n<CharacterCount; ++n )
            {
                overflows += instances[ n ]->GetPoseStack().GetOverflowCount() + instances[ n ]->GetEventBuffer().GetTotalOverflowCount() +
                             instances[ n ]->GetPendingOverflowCount();
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestAllocationFree: allocations of 1000 warm updates of " << CharacterCount << " instances: " <<
                       serialAllocations << " serial (" << serialEvents << " events dispatched), " << poolAllocations << " on the task pool executor" );
            ASSERT_TRUE( ok );
            ASSERT_TRUE( serialEvents > 0 );
            ASSERT_TRUE( 0 == overflows );
            ASSERT_TRUE( 0 == serialAllocations );
            ASSERT_TRUE( 0 == poolAllocations );
        }
        recorder.UnsubscribeAllFromObserver();
        batch.Clear();
        for ( UInt32 n=0; n<CharacterCount; ++n )
            GUCEF_DELETE instances[ n ];
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
