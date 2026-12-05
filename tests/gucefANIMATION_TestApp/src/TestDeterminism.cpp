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
#include "TestDeterminism.h"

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
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDeterminismTests( void )
{
    STestBatchScene scene;
    CORE::CString problem;
    const bool ready = MakeTestBatchScene( scene, problem );
    if ( !ready )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestDeterminism: the scene: " << problem );

    GUCEF_TESTFW_TESTCASE( "Determinism: EvaluateAt( t ) of a pure graph equals ticking to t, whatever the split of the steps" )
    try
    {
        ASSERT_TRUE( ready );
        if ( !ready )
            throw std::exception();
        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( scene.pureGraph, scene.skeleton, scene.mapping, GUCEF_NULL, &problem ) );
        ASSERT_FALSE( instance.IsHistoryDependent() );
        CAnimationParameterBlock parameters = instance.GetParameters();
        parameters.SetFloat( parameters.GetParameterIndex( "speed" ), 2.7f );
        parameters.SetFloat( parameters.GetParameterIndex( "aim" ), 0.6f );

        const UInt32 bones = scene.skeleton->GetBoneCount();
        CPose expected( bones ), pose( bones );
        ASSERT_TRUE( instance.EvaluateAt( 1.3, parameters, expected ) );

        static const Float32 evenTenths[] = { 0.1f };
        static const Float32 evenTwentieths[] = { 0.05f };
        static const Float32 uneven[] = { 0.3f, 0.25f, 0.05f, 0.4f, 0.017f, 0.283f };
        const Float32* splits[ 3 ] = { evenTenths, evenTwentieths, uneven };
        const UInt32 splitSizes[ 3 ] = { 1, 1, 6 };
        Float32 largest = 0.0f;
        for ( UInt32 s=0; s<3; ++s )
        {
            instance.Reset();
            instance.GetParameters() = parameters;
            Float64 t = 0.0;
            UInt32 step = 0;
            while ( t < 1.3 - 1.0e-6 )
            {
                Float32 dt = splits[ s ][ step % splitSizes[ s ] ];
                if ( t + dt > 1.3 )
                    dt = static_cast< Float32 >( 1.3 - t );
                instance.Update( dt );
                t += dt;
                ++step;
            }
            ASSERT_TRUE( instance.Evaluate( pose ) );
            const Float32 difference = TestLargestPoseDifference( expected, pose );
            largest = difference > largest ? difference : largest;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestDeterminism: largest difference between EvaluateAt and ticking a pure graph: " << largest );
        ASSERT_TRUE( largest < 1.0e-4f );

        // pure in t: earlier updates and earlier times do not matter, bit for bit
        instance.Update( 0.77f );
        CPose again( bones );
        ASSERT_TRUE( instance.EvaluateAt( 0.4, parameters, again ) );
        ASSERT_TRUE( instance.EvaluateAt( 1.3, parameters, again ) );
        ASSERT_TRUE( TestPosesBitEqual( expected, again ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Determinism: A stateful graph gives the same pose at t on every EvaluateAt, on any instance and any thread" )
    try
    {
        ASSERT_TRUE( ready );
        if ( !ready )
            throw std::exception();
        CAnimationGraphInstance first;
        CAnimationGraphInstance second;
        ASSERT_TRUE( first.Instantiate( scene.graph, scene.skeleton, scene.mapping, GUCEF_NULL, &problem ) );
        ASSERT_TRUE( second.Instantiate( scene.graph, scene.skeleton, scene.mapping, GUCEF_NULL, &problem ) );
        ASSERT_TRUE( first.IsHistoryDependent() );

        // constant parameters of a capture: walking, looking at a point, the foot on a target
        DriveTestBatchParameters( first, 3, 150 );
        CAnimationParameterBlock capture = first.GetParameters();
        capture.SetFloat( capture.GetParameterIndex( "speed" ), 2.0f );

        const UInt32 bones = scene.skeleton->GetBoneCount();
        CPose a( bones ), b( bones ), c( bones );
        ASSERT_TRUE( first.EvaluateAt( 1.75, capture, a ) );
        // whatever happens in between
        for ( UInt32 f=0; f<40; ++f )
        {
            DriveTestBatchParameters( first, 5, f );
            first.Update( 0.021f );
        }
        ASSERT_TRUE( first.EvaluateAt( 1.75, capture, b ) );
        ASSERT_TRUE( TestPosesBitEqual( a, b ) );
        ASSERT_TRUE( second.EvaluateAt( 1.75, capture, c ) );
        ASSERT_TRUE( TestPosesBitEqual( a, c ) );

        // it is the ticking in the capture steps
        first.Reset();
        first.GetParameters() = capture;
        for ( UInt32 i=0; i<210; ++i )
            first.Update( CAnimationGraphInstance::DefaultCaptureStep );
        ASSERT_TRUE( first.Evaluate( b ) );
        ASSERT_TRUE( TestLargestPoseDifference( a, b ) < 1.0e-4f );

        // a batch update on the task pool: the capture of the instance afterwards is the same, bit for bit
        CAnimationUpdateBatch batch( &CAnimationGlobal::Instance()->GetTaskPoolExecutor() );
        ASSERT_TRUE( batch.SetParallelMinimumInstances( 1 ) && batch.SetChunkSize( 1 ) );
        ASSERT_TRUE( batch.Add( first ) && batch.Add( second ) );
        DriveTestBatchParameters( first, 1, 1 );
        DriveTestBatchParameters( second, 2, 2 );
        ASSERT_TRUE( batch.Update( 0.05f ) );
        ASSERT_TRUE( batch.Clear() );
        ASSERT_TRUE( second.EvaluateAt( 1.75, capture, c ) );
        ASSERT_TRUE( TestPosesBitEqual( a, c ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Determinism: Batch poses do not depend on the executor, the chunk size or the parallel minimum" )
    try
    {
        ASSERT_TRUE( ready );
        if ( !ready )
            throw std::exception();
        static const UInt32 Count = 24;
        static const UInt32 Variants = 4;
        CAnimationBindingCache bindings( CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        CAnimationGraphInstance instances[ Variants ][ Count ];
        CAnimationUpdateBatch batches[ Variants ];
        CAnimationTaskPoolExecutor& pool = CAnimationGlobal::Instance()->GetTaskPoolExecutor();
        ASSERT_TRUE( batches[ 1 ].SetExecutor( &pool ) && batches[ 1 ].SetChunkSize( 1 ) );
        ASSERT_TRUE( batches[ 2 ].SetExecutor( &pool ) && batches[ 2 ].SetChunkSize( 7 ) );
        ASSERT_TRUE( batches[ 3 ].SetExecutor( &pool ) && batches[ 3 ].SetParallelMinimumInstances( 1000 ) );
        bool built = true;
        for ( UInt32 v=0; v<Variants; ++v )
        {
            for ( UInt32 n=0; n<Count; ++n )
                built = built && instances[ v ][ n ].Instantiate( scene.graph, scene.skeleton, scene.mapping, &bindings, &problem ) && batches[ v ].Add( instances[ v ][ n ] );
        }
        ASSERT_TRUE( built );
        bool equal = true;
        for ( UInt32 frame=0; frame<200 && built; ++frame )
        {
            for ( UInt32 v=0; v<Variants; ++v )
            {
                for ( UInt32 n=0; n<Count; ++n )
                    DriveTestBatchParameters( instances[ v ][ n ], n, frame );
                ASSERT_TRUE( batches[ v ].Update( 0.0333f ) );
            }
            for ( UInt32 v=1; v<Variants; ++v )
            {
                for ( UInt32 n=0; n<Count; ++n )
                    equal = equal && TestPosesBitEqual( *batches[ 0 ].GetPose( n ), *batches[ v ].GetPose( n ) );
            }
        }
        ASSERT_TRUE( equal );
        for ( UInt32 v=0; v<Variants; ++v )
            batches[ v ].Clear();
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
