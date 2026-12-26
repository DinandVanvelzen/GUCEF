/*
 *  assetpluginUNREAL_TestApp: Tests of the spline mesh parameters and deformer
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

#include <math.h>

#include "AssetConverterLib.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealSplineMeshParams.h"
#include "assetpluginUNREAL_CUnrealSplineMeshDeformer.h"
#include "assetpluginUNREAL_UnrealVersions.h"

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

static const Float64 Tolerance = 1e-9;

/*-------------------------------------------------------------------------*/

static bool
Near( Float64 a, Float64 b, Float64 tolerance = Tolerance )
{
    return fabs( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

static bool
NearVector( const Float64 a[ 3 ], Float64 x, Float64 y, Float64 z, Float64 tolerance = Tolerance )
{
    return Near( a[ 0 ], x, tolerance ) && Near( a[ 1 ], y, tolerance ) && Near( a[ 2 ], z, tolerance );
}

/*-------------------------------------------------------------------------*/

static bool
DeformAt( const CUnrealSplineMeshParams& params, const Float64 origin[ 3 ], const Float64 extent[ 3 ], Float64 px, Float64 py, Float64 pz, Float64 result[ 3 ] )
{
    Float64 minZ = 0.0;
    Float64 scaleZ = 0.0;
    if ( !CUnrealSplineMeshDeformer::ComputeMinAndScale( params, origin, extent, minZ, scaleZ ) )
        return false;
    const Float64 point[ 3 ] = { px, py, pz };
    return CUnrealSplineMeshDeformer::DeformPoint( params, minZ, scaleZ, point, result );
}

/*-------------------------------------------------------------------------*/

static void
SetVector( CORE::CDataNode& parent, const char* name, Float64 x, Float64 y, Float64 z, bool threeComponents )
{
    CORE::CDataNode* node = parent.AddChild( name );
    node->SetAttribute( CORE::CString( "x" ), CORE::CVariant( x ) );
    node->SetAttribute( CORE::CString( "y" ), CORE::CVariant( y ) );
    if ( threeComponents )
        node->SetAttribute( CORE::CString( "z" ), CORE::CVariant( z ) );
}

/*-------------------------------------------------------------------------*/

static const Float64 HalfPi = 1.57079632679489661923;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealSplineMeshTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.SplineMesh" );

    // a mesh with the bounds origin (50,0,0) and extent (50,10,10): the range along X is 0 to 100
    const Float64 origin[ 3 ] = { 50.0, 0.0, 0.0 };
    const Float64 extent[ 3 ] = { 50.0, 10.0, 10.0 };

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

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): the default parameters leave the vertices of the mesh where they are" )
    try
    {
        CUnrealSplineMeshParams params;
        Float64 minZ = 0.0;
        Float64 scaleZ = 0.0;
        ASSERT_TRUE( CUnrealSplineMeshDeformer::ComputeMinAndScale( params, origin, extent, minZ, scaleZ ) );
        ASSERT_TRUE( Near( 0.0, minZ ) && Near( 0.01, scaleZ ) );

        Float64 result[ 3 ];
        ASSERT_TRUE( DeformAt( params, origin, extent, 0.0, 5.0, 5.0, result ) );
        ASSERT_TRUE( NearVector( result, 0.0, 5.0, 5.0 ) );
        ASSERT_TRUE( DeformAt( params, origin, extent, 100.0, 0.0, 0.0, result ) );
        ASSERT_TRUE( NearVector( result, 100.0, 0.0, 0.0 ) );
        ASSERT_TRUE( DeformAt( params, origin, extent, 37.0, -3.0, 2.0, result ) );
        ASSERT_TRUE( NearVector( result, 37.0, -3.0, 2.0 ) );

        // a mesh without length along the axis has no range
        const Float64 flat[ 3 ] = { 0.0, 10.0, 10.0 };
        minZ = -7.0;
        ASSERT_FALSE( CUnrealSplineMeshDeformer::ComputeMinAndScale( params, origin, flat, minZ, scaleZ ) );
        ASSERT_TRUE( -7.0 == minZ );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): a longer straight spline stretches the mesh along the axis only" )
    try
    {
        CUnrealSplineMeshParams params;
        params.endPos[ 0 ] = 200.0;
        params.endTangent[ 0 ] = 200.0;
        params.startTangent[ 0 ] = 200.0;
        Float64 result[ 3 ];
        ASSERT_TRUE( DeformAt( params, origin, extent, 100.0, 5.0, 5.0, result ) );
        ASSERT_TRUE( NearVector( result, 200.0, 5.0, 5.0 ) );
        ASSERT_TRUE( DeformAt( params, origin, extent, 50.0, -4.0, 3.0, result ) );
        ASSERT_TRUE( NearVector( result, 100.0, -4.0, 3.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): a 90 degree bend puts the end slice on the end position along the end tangent" )
    try
    {
        CUnrealSplineMeshParams params;
        params.endPos[ 0 ] = 100.0; params.endPos[ 1 ] = 100.0; params.endPos[ 2 ] = 0.0;
        params.endTangent[ 0 ] = 0.0; params.endTangent[ 1 ] = 100.0; params.endTangent[ 2 ] = 0.0;

        Float64 position[ 3 ], xVec[ 3 ], yVec[ 3 ], direction[ 3 ], scale[ 2 ];
        ASSERT_TRUE( CUnrealSplineMeshDeformer::EvaluateSlice( params, 1.0, position, xVec, yVec, direction, scale ) );
        ASSERT_TRUE( NearVector( position, 100.0, 100.0, 0.0 ) );
        ASSERT_TRUE( NearVector( direction, 0.0, 1.0, 0.0 ) );
        // base axes: baseX = up x direction, baseY = direction x baseX
        ASSERT_TRUE( NearVector( xVec, -1.0, 0.0, 0.0 ) );
        ASSERT_TRUE( NearVector( yVec, 0.0, 0.0, 1.0 ) );
        ASSERT_TRUE( Near( 1.0, scale[ 0 ] ) && Near( 1.0, scale[ 1 ] ) );

        // the Hermite value at 0.5
        ASSERT_TRUE( CUnrealSplineMeshDeformer::EvaluateSlice( params, 0.5, position, xVec, yVec, direction, scale ) );
        ASSERT_TRUE( NearVector( position, 62.5, 37.5, 0.0 ) );

        // the middle vertex of the mesh and a vertex of the end slice
        Float64 result[ 3 ];
        ASSERT_TRUE( DeformAt( params, origin, extent, 50.0, 0.0, 0.0, result ) );
        ASSERT_TRUE( NearVector( result, 62.5, 37.5, 0.0 ) );
        ASSERT_TRUE( DeformAt( params, origin, extent, 100.0, 5.0, 5.0, result ) );
        ASSERT_TRUE( NearVector( result, 95.0, 100.0, 5.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): the roll turns the cross section of the slice" )
    try
    {
        CUnrealSplineMeshParams params;
        params.endRoll = HalfPi;
        Float64 position[ 3 ], xVec[ 3 ], yVec[ 3 ], direction[ 3 ], scale[ 2 ];
        ASSERT_TRUE( CUnrealSplineMeshDeformer::EvaluateSlice( params, 0.0, position, xVec, yVec, direction, scale ) );
        ASSERT_TRUE( NearVector( xVec, 0.0, 1.0, 0.0 ) && NearVector( yVec, 0.0, 0.0, 1.0 ) );
        // quarter turn: xVec = cos * baseX - sin * baseY = -baseY, yVec = cos * baseY + sin * baseX = baseX
        ASSERT_TRUE( CUnrealSplineMeshDeformer::EvaluateSlice( params, 1.0, position, xVec, yVec, direction, scale ) );
        ASSERT_TRUE( NearVector( xVec, 0.0, 0.0, -1.0 ) && NearVector( yVec, 0.0, 1.0, 0.0 ) );
        // the start and the end of the roll at half way: 45 degrees
        ASSERT_TRUE( CUnrealSplineMeshDeformer::EvaluateSlice( params, 0.5, position, xVec, yVec, direction, scale ) );
        const Float64 h = sqrt( 0.5 );
        ASSERT_TRUE( NearVector( xVec, 0.0, h, -h ) && NearVector( yVec, 0.0, h, h ) );

        Float64 result[ 3 ];
        ASSERT_TRUE( DeformAt( params, origin, extent, 100.0, 5.0, 5.0, result ) );
        ASSERT_TRUE( NearVector( result, 100.0, 5.0, -5.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): the scale of the slice follows start to end, smooth interpolation follows smoothstep" )
    try
    {
        CUnrealSplineMeshParams params;
        params.startScale[ 0 ] = 2.0; params.startScale[ 1 ] = 2.0;
        Float64 result[ 3 ];
        ASSERT_TRUE( DeformAt( params, origin, extent, 0.0, 5.0, 5.0, result ) );
        ASSERT_TRUE( NearVector( result, 0.0, 10.0, 10.0 ) );
        ASSERT_TRUE( DeformAt( params, origin, extent, 100.0, 5.0, 5.0, result ) );
        ASSERT_TRUE( NearVector( result, 100.0, 5.0, 5.0 ) );
        ASSERT_TRUE( DeformAt( params, origin, extent, 50.0, 4.0, 4.0, result ) );
        ASSERT_TRUE( NearVector( result, 50.0, 6.0, 6.0 ) );

        // at 0.25 smoothstep gives 0.0625 * ( 3 - 0.5 ) = 0.15625: scale 2 - 0.15625
        params.smoothInterpRollScale = true;
        Float64 position[ 3 ], xVec[ 3 ], yVec[ 3 ], direction[ 3 ], scale[ 2 ];
        ASSERT_TRUE( CUnrealSplineMeshDeformer::EvaluateSlice( params, 0.25, position, xVec, yVec, direction, scale ) );
        ASSERT_TRUE( Near( 1.84375, scale[ 0 ] ) && Near( 1.84375, scale[ 1 ] ) );
        ASSERT_TRUE( Near( 25.0, position[ 0 ] ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): the forward axis Y and Z permute the cross section axes" )
    try
    {
        // forward axis Y: mesh X onto the second cross section axis (yVec), mesh Z onto the first (xVec)
        CUnrealSplineMeshParams params;
        params.forwardAxis = CUnrealSplineMeshParams::AXIS_Y;
        const Float64 originY[ 3 ] = { 0.0, 50.0, 0.0 };
        const Float64 extentY[ 3 ] = { 10.0, 50.0, 10.0 };
        Float64 result[ 3 ];
        ASSERT_TRUE( DeformAt( params, originY, extentY, 5.0, 100.0, 7.0, result ) );
        ASSERT_TRUE( NearVector( result, 100.0, 7.0, 5.0 ) );

        params.forwardAxis = CUnrealSplineMeshParams::AXIS_Z;
        const Float64 originZ[ 3 ] = { 0.0, 0.0, 50.0 };
        const Float64 extentZ[ 3 ] = { 10.0, 10.0, 50.0 };
        ASSERT_TRUE( DeformAt( params, originZ, extentZ, 5.0, 3.0, 100.0, result ) );
        ASSERT_TRUE( NearVector( result, 100.0, 5.0, 3.0 ) );

        // the start of the mesh stays at the start of the spline
        ASSERT_TRUE( DeformAt( params, originZ, extentZ, 5.0, 3.0, 0.0, result ) );
        ASSERT_TRUE( NearVector( result, 0.0, 5.0, 3.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): the offset of the slice moves it along its own axes" )
    try
    {
        CUnrealSplineMeshParams params;
        params.startOffset[ 0 ] = 0.0; params.startOffset[ 1 ] = 10.0;
        Float64 result[ 3 ];
        ASSERT_TRUE( DeformAt( params, origin, extent, 0.0, 0.0, 0.0, result ) );
        ASSERT_TRUE( NearVector( result, 0.0, 0.0, 10.0 ) );
        // half way the offset is half
        ASSERT_TRUE( DeformAt( params, origin, extent, 50.0, 0.0, 0.0, result ) );
        ASSERT_TRUE( NearVector( result, 50.0, 0.0, 5.0 ) );

        params.startOffset[ 0 ] = 10.0; params.startOffset[ 1 ] = 0.0;
        ASSERT_TRUE( DeformAt( params, origin, extent, 0.0, 0.0, 0.0, result ) );
        ASSERT_TRUE( NearVector( result, 0.0, 10.0, 0.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): beyond the range the curve continues along its end tangent" )
    try
    {
        CUnrealSplineMeshParams params;
        params.endPos[ 0 ] = 100.0; params.endPos[ 1 ] = 100.0;
        params.endTangent[ 0 ] = 0.0; params.endTangent[ 1 ] = 100.0;
        Float64 position[ 3 ], xVec[ 3 ], yVec[ 3 ], direction[ 3 ], scale[ 2 ];
        ASSERT_TRUE( CUnrealSplineMeshDeformer::EvaluateSlice( params, 1.1, position, xVec, yVec, direction, scale ) );
        ASSERT_TRUE( NearVector( position, 100.0, 110.0, 0.0 ) && NearVector( direction, 0.0, 1.0, 0.0 ) );
        ASSERT_TRUE( CUnrealSplineMeshDeformer::EvaluateSlice( params, -0.1, position, xVec, yVec, direction, scale ) );
        ASSERT_TRUE( NearVector( position, -10.0, 0.0, 0.0 ) && NearVector( direction, 1.0, 0.0, 0.0 ) );

        // a range that holds the alpha evaluates the cubic itself: Hermite at 1.1 for the same parameters
        ASSERT_TRUE( CUnrealSplineMeshDeformer::EvaluateSlice( params, 1.1, 0.0, 2.0, position, xVec, yVec, direction, scale ) );
        // pos(a) = ( 2a^3 - 3a^2 + 1 ) 0 + ( a^3 - 2a^2 + a ) ( 100, 0, 0 ) + ( a^3 - a^2 ) ( 0, 100, 0 ) + ( -2a^3 + 3a^2 ) ( 100, 100, 0 )
        const Float64 a = 1.1;
        const Float64 h10 = a * a * a - 2.0 * a * a + a;
        const Float64 h11 = a * a * a - a * a;
        const Float64 h01 = -2.0 * a * a * a + 3.0 * a * a;
        ASSERT_TRUE( NearVector( position, 100.0 * h10 + 100.0 * h01, 100.0 * h11 + 100.0 * h01, 0.0, 1e-9 ) );

        ASSERT_FALSE( CUnrealSplineMeshDeformer::EvaluateSlice( params, 1.1, 2.0, 0.0, position, xVec, yVec, direction, scale ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): a boundary replaces the bounds of the mesh as the range along the axis" )
    try
    {
        CUnrealSplineMeshParams params;
        params.splineBoundaryMin = 0.0;
        params.splineBoundaryMax = 200.0;
        Float64 minZ = 0.0;
        Float64 scaleZ = 0.0;
        ASSERT_TRUE( CUnrealSplineMeshDeformer::ComputeMinAndScale( params, origin, extent, minZ, scaleZ ) );
        ASSERT_TRUE( Near( 0.0, minZ ) && Near( 0.005, scaleZ ) );

        // alpha 0.5 at 100: the default spline holds 50 there
        Float64 result[ 3 ];
        ASSERT_TRUE( DeformAt( params, origin, extent, 100.0, 0.0, 0.0, result ) );
        ASSERT_TRUE( NearVector( result, 50.0, 0.0, 0.0 ) );

        Float64 minT = 0.0;
        Float64 maxT = 0.0;
        ASSERT_TRUE( CUnrealSplineMeshDeformer::ComputeSplineRange( params, origin, extent, minT, maxT ) );
        ASSERT_TRUE( Near( 0.0, minT ) && Near( 0.5, maxT ) );
        const Float64 farOrigin[ 3 ] = { 5000.0, 0.0, 0.0 };
        const Float64 farExtent[ 3 ] = { 1000.0, 10.0, 10.0 };
        ASSERT_TRUE( CUnrealSplineMeshDeformer::ComputeSplineRange( params, farOrigin, farExtent, minT, maxT ) );
        ASSERT_TRUE( Near( 4.0, minT ) && Near( 4.0, maxT ) );

        // no boundary: the curve itself, 0 to 1
        CUnrealSplineMeshParams plain;
        ASSERT_TRUE( CUnrealSplineMeshDeformer::ComputeSplineRange( plain, origin, extent, minT, maxT ) );
        ASSERT_TRUE( Near( 0.0, minT ) && Near( 1.0, maxT ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): the parameters are read from the properties of the component" )
    try
    {
        CORE::CDataNode root;
        CORE::CDataNode* splineParams = root.AddChild( "SplineParams" );
        SetVector( *splineParams, "StartPos", 1.0, 2.0, 3.0, true );
        SetVector( *splineParams, "StartTangent", 10.0, 20.0, 30.0, true );
        SetVector( *splineParams, "StartScale", 2.0, 3.0, 0.0, false );
        SetVector( *splineParams, "StartOffset", 4.0, 5.0, 0.0, false );
        SetVector( *splineParams, "EndPos", 6.0, 7.0, 8.0, true );
        SetVector( *splineParams, "EndTangent", 60.0, 70.0, 80.0, true );
        SetVector( *splineParams, "EndOffset", 0.5, 0.25, 0.0, false );
        splineParams->AddChild( "StartRoll" )->SetValue( 0.5f );
        splineParams->AddChild( "EndRoll" )->SetValue( 1.5f );
        root.AddChild( "ForwardAxis" )->SetValue( "ESplineMeshAxis::Y" );
        SetVector( root, "SplineUpDir", 0.0, 1.0, 0.0, true );
        root.AddChild( "bSmoothInterpRollScale" )->SetValue( true );
        root.AddChild( "SplineBoundaryMin" )->SetValue( 10.0f );
        root.AddChild( "SplineBoundaryMax" )->SetValue( 30.0f );

        CUnrealSplineMeshParams params;
        ASSERT_TRUE( params.Read( CUnrealObjectProperties( root ), (UInt32) UE4_NEWEST_KNOWN ) );
        ASSERT_TRUE( NearVector( params.startPos, 1.0, 2.0, 3.0 ) && NearVector( params.startTangent, 10.0, 20.0, 30.0 ) );
        ASSERT_TRUE( NearVector( params.endPos, 6.0, 7.0, 8.0 ) && NearVector( params.endTangent, 60.0, 70.0, 80.0 ) );
        ASSERT_TRUE( Near( 2.0, params.startScale[ 0 ] ) && Near( 3.0, params.startScale[ 1 ] ) && Near( 1.0, params.endScale[ 0 ] ) && Near( 1.0, params.endScale[ 1 ] ) );
        ASSERT_TRUE( Near( 4.0, params.startOffset[ 0 ] ) && Near( 5.0, params.startOffset[ 1 ] ) && Near( 0.5, params.endOffset[ 0 ] ) && Near( 0.25, params.endOffset[ 1 ] ) );
        ASSERT_TRUE( Near( 0.5, params.startRoll ) && Near( 1.5, params.endRoll ) );
        ASSERT_TRUE( CUnrealSplineMeshParams::AXIS_Y == params.forwardAxis );
        ASSERT_TRUE( NearVector( params.splineUpDir, 0.0, 1.0, 0.0 ) );
        ASSERT_TRUE( params.smoothInterpRollScale );
        ASSERT_TRUE( Near( 10.0, params.splineBoundaryMin ) && Near( 30.0, params.splineBoundaryMax ) );

        // a plain enumerator name and an empty set of properties
        CORE::CDataNode plain;
        plain.AddChild( "ForwardAxis" )->SetValue( "Z" );
        CUnrealSplineMeshParams plainParams;
        ASSERT_TRUE( plainParams.Read( CUnrealObjectProperties( plain ), (UInt32) UE4_NEWEST_KNOWN ) );
        ASSERT_TRUE( CUnrealSplineMeshParams::AXIS_Z == plainParams.forwardAxis );
        CORE::CDataNode empty;
        CUnrealSplineMeshParams defaults;
        ASSERT_TRUE( defaults.Read( CUnrealObjectProperties( empty ), (UInt32) UE4_NEWEST_KNOWN ) );
        ASSERT_TRUE( defaults.GetKey() == CUnrealSplineMeshParams().GetKey() );

        // an axis that is none of the three
        CORE::CDataNode bad;
        bad.AddChild( "ForwardAxis" )->SetValue( "Diagonal" );
        CUnrealSplineMeshParams badParams;
        ASSERT_FALSE( badParams.Read( CUnrealObjectProperties( bad ), (UInt32) UE4_NEWEST_KNOWN ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): packages from before the orientation change get axis Z, turned rolls and rotated offsets" )
    try
    {
        CORE::CDataNode root;
        CORE::CDataNode* splineParams = root.AddChild( "SplineParams" );
        SetVector( *splineParams, "StartOffset", 1.0, 2.0, 0.0, false );
        SetVector( *splineParams, "EndOffset", 3.0, 4.0, 0.0, false );
        splineParams->AddChild( "StartRoll" )->SetValue( 1.0f );
        splineParams->AddChild( "EndRoll" )->SetValue( 2.0f );

        CUnrealSplineMeshParams legacy;
        ASSERT_TRUE( legacy.Read( CUnrealObjectProperties( root ), (UInt32) UE4_SPLINE_MESH_ORIENTATION - 1 ) );
        ASSERT_TRUE( CUnrealSplineMeshParams::AXIS_Z == legacy.forwardAxis );
        ASSERT_TRUE( Near( 1.0 - HalfPi, legacy.startRoll, 1e-6 ) && Near( 2.0 - HalfPi, legacy.endRoll, 1e-6 ) );
        ASSERT_TRUE( Near( -2.0, legacy.startOffset[ 0 ] ) && Near( 1.0, legacy.startOffset[ 1 ] ) );
        ASSERT_TRUE( Near( -4.0, legacy.endOffset[ 0 ] ) && Near( 3.0, legacy.endOffset[ 1 ] ) );

        CUnrealSplineMeshParams current;
        ASSERT_TRUE( current.Read( CUnrealObjectProperties( root ), (UInt32) UE4_SPLINE_MESH_ORIENTATION ) );
        ASSERT_TRUE( CUnrealSplineMeshParams::AXIS_X == current.forwardAxis );
        ASSERT_TRUE( Near( 1.0, current.startRoll, 1e-6 ) && Near( 1.0, current.startOffset[ 0 ] ) && Near( 2.0, current.startOffset[ 1 ] ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): the key is equal for values within 1e-5 and differs beyond 1e-3" )
    try
    {
        CUnrealSplineMeshParams a;
        a.startPos[ 0 ] = 100.0;
        a.endRoll = 0.5;
        CUnrealSplineMeshParams nearParams = a;
        nearParams.startPos[ 0 ] += 0.000004;
        nearParams.endRoll -= 0.000003;
        CUnrealSplineMeshParams farParams = a;
        farParams.startPos[ 0 ] += 0.002;
        ASSERT_FALSE( a.GetKey().IsNULLOrEmpty() );
        ASSERT_TRUE( a.GetKey() == nearParams.GetKey() );
        ASSERT_TRUE( a.GetKey() != farParams.GetKey() );

        CUnrealSplineMeshParams axisY = a;
        axisY.forwardAxis = CUnrealSplineMeshParams::AXIS_Y;
        CUnrealSplineMeshParams smooth = a;
        smooth.smoothInterpRollScale = true;
        CUnrealSplineMeshParams bounded = a;
        bounded.splineBoundaryMax = 5.0;
        ASSERT_TRUE( a.GetKey() != axisY.GetKey() && a.GetKey() != smooth.GetKey() && a.GetKey() != bounded.GetKey() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): a sub mesh is deformed with unit normals, tangent signs and morph deltas carried along" )
    try
    {
        CUnrealSplineMeshParams params;
        params.endPos[ 0 ] = 100.0; params.endPos[ 1 ] = 100.0;
        params.endTangent[ 0 ] = 0.0; params.endTangent[ 1 ] = 100.0;
        params.startScale[ 0 ] = 2.0;

        CAssetSubMesh subMesh;
        // vertex 0 on the start slice, vertex 1 on the end slice
        const Float32 positions[] = { 0.0f, 3.0f, 4.0f,   100.0f, 5.0f, 5.0f };
        subMesh.positions.assign( positions, positions + 6 );
        const Float32 h = (Float32) sqrt( 0.5 );
        const Float32 normals[] = { 0.0f, h, h,   0.0f, 0.0f, 1.0f };
        subMesh.normals.assign( normals, normals + 6 );
        const Float32 tangents[] = { 1.0f, 0.0f, 0.0f, -1.0f,   1.0f, 0.0f, 0.0f, 1.0f };
        subMesh.tangents.assign( tangents, tangents + 8 );
        subMesh.indices.push_back( 0 ); subMesh.indices.push_back( 1 ); subMesh.indices.push_back( 1 );
        CAssetMorphTarget target;
        const Float32 deltas[] = { 0.0f, 3.0f, 0.0f,   0.0f, 0.0f, 2.0f };
        target.positionDeltas.assign( deltas, deltas + 6 );
        subMesh.morphTargets.push_back( target );

        Float64 minZ = 0.0;
        Float64 scaleZ = 0.0;
        ASSERT_TRUE( CUnrealSplineMeshDeformer::ComputeMinAndScale( params, origin, extent, minZ, scaleZ ) );
        ASSERT_TRUE( CUnrealSplineMeshDeformer::DeformSubMesh( subMesh, params, minZ, scaleZ ) );

        // start slice: scale (2,1), frame (1,0,0), (0,1,0), (0,0,1): y doubles
        ASSERT_TRUE( Near( 0.0, subMesh.positions[ 0 ], 1e-5 ) && Near( 6.0, subMesh.positions[ 1 ], 1e-5 ) && Near( 4.0, subMesh.positions[ 2 ], 1e-5 ) );
        // end slice: centre (100,100,0), xVec (-1,0,0), yVec (0,0,1), scale 1
        ASSERT_TRUE( Near( 95.0, subMesh.positions[ 3 ], 1e-5 ) && Near( 100.0, subMesh.positions[ 4 ], 1e-5 ) && Near( 5.0, subMesh.positions[ 5 ], 1e-5 ) );

        // the normal across a scale of 2 along y tilts towards z: ( 0, 0.5 h, h ) normalised = ( 0, 0.447214, 0.894427 )
        ASSERT_TRUE( Near( 0.0, subMesh.normals[ 0 ], 1e-5 ) && Near( 0.447214, subMesh.normals[ 1 ], 1e-5 ) && Near( 0.894427, subMesh.normals[ 2 ], 1e-5 ) );
        ASSERT_TRUE( Near( 0.0, subMesh.normals[ 3 ], 1e-5 ) && Near( 0.0, subMesh.normals[ 4 ], 1e-5 ) && Near( 1.0, subMesh.normals[ 5 ], 1e-5 ) );
        for ( UInt32 v=0; v<2; ++v )
        {
            const Float64 length = sqrt( (Float64) subMesh.normals[ v * 3 ] * subMesh.normals[ v * 3 ] + (Float64) subMesh.normals[ v * 3 + 1 ] * subMesh.normals[ v * 3 + 1 ] + (Float64) subMesh.normals[ v * 3 + 2 ] * subMesh.normals[ v * 3 + 2 ] );
            ASSERT_TRUE( Near( 1.0, length, 1e-5 ) );
        }

        // the tangent follows the spline direction, w stays
        ASSERT_TRUE( Near( 1.0, subMesh.tangents[ 0 ], 1e-5 ) && Near( 0.0, subMesh.tangents[ 1 ], 1e-5 ) && Near( -1.0, subMesh.tangents[ 3 ], 1e-5 ) );
        ASSERT_TRUE( Near( 0.0, subMesh.tangents[ 4 ], 1e-5 ) && Near( 1.0, subMesh.tangents[ 5 ], 1e-5 ) && Near( 1.0, subMesh.tangents[ 7 ], 1e-5 ) );

        // morph deltas by the linear part of the slice at the vertex: ( 0, 3, 0 ) on the scale 2 along y; ( 0, 0, 2 ) on the end slice along yVec
        ASSERT_TRUE( Near( 6.0, subMesh.morphTargets[ 0 ].positionDeltas[ 1 ], 1e-5 ) );
        ASSERT_TRUE( Near( 2.0, subMesh.morphTargets[ 0 ].positionDeltas[ 5 ], 1e-5 ) );
        ASSERT_TRUE( 3 == subMesh.indices.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SplineMesh (WS22c): a sub mesh with a stream that does not match the vertices is refused unchanged" )
    try
    {
        CUnrealSplineMeshParams params;
        CAssetSubMesh subMesh;
        const Float32 positions[] = { 0.0f, 3.0f, 4.0f,   100.0f, 5.0f, 5.0f };
        subMesh.positions.assign( positions, positions + 6 );
        subMesh.normals.assign( 5, 1.0f );
        ASSERT_FALSE( CUnrealSplineMeshDeformer::DeformSubMesh( subMesh, params, 0.0, 0.01 ) );
        ASSERT_TRUE( 3.0f == subMesh.positions[ 1 ] && 1.0f == subMesh.normals[ 0 ] );

        subMesh.normals.clear();
        ASSERT_FALSE( CUnrealSplineMeshDeformer::DeformSubMesh( subMesh, params, 0.0, HUGE_VAL ) );
        ASSERT_TRUE( 3.0f == subMesh.positions[ 1 ] );
        ASSERT_TRUE( CUnrealSplineMeshDeformer::DeformSubMesh( subMesh, params, 0.0, 0.01 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
