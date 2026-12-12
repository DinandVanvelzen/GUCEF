/*
 *  assetpluginUNREAL_TestApp: Tests of the spline mesh parameters and deformer (placeholders of the sub work packages WS22c and WS22d)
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealSplineMeshParams.h"
#include "assetpluginUNREAL_CUnrealSplineMeshDeformer.h"

#include "TestUnrealSplineMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealSplineMeshTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.SplineMesh" );

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): the spline mesh parameters hold the defaults of the engine" )
    try
    {
        CUnrealSplineMeshParams params;
        ASSERT_TRUE( 0.0 == params.startPos[ 0 ] && 100.0 == params.startTangent[ 0 ] && 100.0 == params.endPos[ 0 ] && 100.0 == params.endTangent[ 0 ] );
        ASSERT_TRUE( 1.0 == params.startScale[ 0 ] && 1.0 == params.startScale[ 1 ] && 1.0 == params.endScale[ 0 ] && 1.0 == params.endScale[ 1 ] );
        ASSERT_TRUE( 0.0 == params.startRoll && 0.0 == params.endRoll );
        ASSERT_TRUE( CUnrealSplineMeshParams::AXIS_X == params.forwardAxis );
        ASSERT_TRUE( 0.0 == params.splineUpDir[ 0 ] && 0.0 == params.splineUpDir[ 1 ] && 1.0 == params.splineUpDir[ 2 ] );
        ASSERT_FALSE( params.smoothInterpRollScale );
        ASSERT_TRUE( params.splineBoundaryMin == params.splineBoundaryMax );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): the spline mesh deformer of the scaffolding fails and leaves its output alone" )
    try
    {
        CUnrealSplineMeshParams params;
        const Float64 origin[ 3 ] = { 50.0, 0.0, 0.0 };
        const Float64 extent[ 3 ] = { 50.0, 10.0, 10.0 };
        Float64 minZ = -7.0;
        Float64 scaleZ = -7.0;
        ASSERT_FALSE( CUnrealSplineMeshDeformer::ComputeMinAndScale( params, origin, extent, minZ, scaleZ ) );
        ASSERT_TRUE( -7.0 == minZ && -7.0 == scaleZ );
        const Float64 point[ 3 ] = { 100.0, 0.0, 0.0 };
        Float64 result[ 3 ] = { -7.0, -7.0, -7.0 };
        ASSERT_FALSE( CUnrealSplineMeshDeformer::DeformPoint( params, 0.0, 0.01, point, result ) );
        ASSERT_TRUE( -7.0 == result[ 0 ] && -7.0 == result[ 1 ] && -7.0 == result[ 2 ] );
        ASSERT_TRUE( params.GetKey().IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
