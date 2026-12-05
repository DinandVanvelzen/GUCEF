/*
 *  gucefGEOMETRY_TestApp: GUCEF test application for the Geometry module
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_GEOMETRY_CTTUBECENTRELINEFITTER_H
#include "gucefGEOMETRY_CTTubeCentreLineFitter.h"
#define GUCEF_GEOMETRY_CTTUBECENTRELINEFITTER_H
#endif /* GUCEF_GEOMETRY_CTTUBECENTRELINEFITTER_H ? */

#include "TestTubeMeshes.h"
#include "TestTubeCentreLineFitter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::MATH;
using namespace GUCEF::GEOMETRY;
using namespace TubeMeshes;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float64 Pi = 3.141592653589793;

/*-------------------------------------------------------------------------*/

/** A cosine clamped to [ -1, 1 ] for acos */
template < typename T >
Float64
TTraitsClamp( T value )
{
    const Float64 v = (Float64) value;
    return v > 1.0 ? 1.0 : ( v < -1.0 ? -1.0 : v );
}

/*-------------------------------------------------------------------------*/

/** The distance of a point to the true centre line and the true radius there (the nearest centre sample's radius; the cap apexes count as the end radius) */
void
MeasureAgainstLine( const STube& tube, const CTPolyline3D< Float64 >& line, const P64& point, Float64& distance, Float64& radius )
{
    distance = line.GetDistance( point );
    Float64 best = 1e300;
    radius = tube.radii[ 0 ];
    for ( UInt32 i=0; i<tube.centres.size(); ++i )
    {
        const Float64 d = ( tube.centres[ i ] - point ).GetLength();
        if ( d < best )
        {
            best = d;
            radius = tube.radii[ i ];
        }
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  Fits a chain from 'attach' to the end apex of the tube and checks: status, N + 1 joints from the attach joint to
 *  the tip, every joint within 'relative' of the local radius of the true centre line (joints selected by 'check'
 *  from 'firstChecked'), bone lengths summing to the centre-line length, unit and perpendicular frames.
 */
template < typename T >
bool
FitTube( const char* name, const STube& tube, UInt32 segments, const P64& attach, UInt32 boneCount, typename CTTubeCentreLineFitter< T >::ESpacing spacing,
         UInt32 refinementPasses, Float64 relative, Float64& worst, typename CTTubeCentreLineFitter< T >::SResult& result )
{
    typedef CTTubeCentreLineFitter< T > TFitter;
    CTTriangleMesh< T > mesh;
    CTPolyline3D< Float64 > line;
    MakeTube( tube, segments, 8, mesh, line );
    TFitter fitter;
    if ( !fitter.Prepare( mesh, (T) 1e-6 ) || !fitter.IsWeldedMeshClosed() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": prepare failed or the tube is not closed" );
        return false;
    }
    typename TFitter::SParameters params;
    params.attachJoint = CTPoint3D< T >( (T) attach.x, (T) attach.y, (T) attach.z );
    params.attachUp = CTVector3D< T >( 0, 0, 1 );
    const P64 tip = line.points[ line.points.size() - 1 ];
    params.tip = CTPoint3D< T >( (T) tip.x, (T) tip.y, (T) tip.z );
    params.boneCount = boneCount;
    params.spacing = spacing;
    params.refinementPasses = refinementPasses;
    if ( TFitter::FITSTATUS_OK != fitter.Fit( params, result ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": fit status " << (Int32) result.status );
        return false;
    }
    bool ok = result.joints.size() == boneCount + 1 && result.boneLengths.size() == boneCount;
    ok = ok && result.joints[ 0 ] == params.attachJoint;
    ok = ok && ( result.joints[ boneCount ] - params.tip ).GetLength() < (T) 1e-4;

    worst = 0;
    for ( UInt32 j=0; j<result.joints.size(); ++j )
    {
        const P64 p( (Float64) result.joints[ j ].x, (Float64) result.joints[ j ].y, (Float64) result.joints[ j ].z );
        Float64 distance = 0;
        Float64 radius = 1;
        MeasureAgainstLine( tube, line, p, distance, radius );
        if ( distance / radius > worst )
            worst = distance / radius;
    }
    if ( worst > relative )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": worst joint distance " << worst << " of the local radius (limit " << relative << ")" );
        ok = false;
    }

    Float64 sum = 0;
    for ( UInt32 i=0; i<boneCount; ++i )
        sum += (Float64) result.boneLengths[ i ];
    ok = ok && fabs( sum - (Float64) result.length ) < 1e-4 * (Float64) result.length;
    for ( UInt32 j=0; j<result.joints.size(); ++j )
    {
        ok = ok && fabs( (Float64) result.primaryAxes[ j ].GetLength() - 1.0 ) < 1e-4 && fabs( (Float64) result.upAxes[ j ].GetLength() - 1.0 ) < 1e-4;
        ok = ok && fabs( (Float64) result.primaryAxes[ j ].Dot( result.upAxes[ j ] ) ) < 1e-4;
    }
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": chain bookkeeping" );
    return ok;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
ShapeCases( const char* name )
{
    typedef CTTubeCentreLineFitter< T > TFitter;
    bool ok = true;
    Float64 worst = 0;
    typename TFitter::SResult result;

    /* straight cylinder: the exact axis; even spacing gives equal bones */
    const STube straight = StraightTube( 1.2, 0.1, 0.1, 49 );
    if ( !FitTube< T >( name, straight, 24, P64( 0, 0, 0.2 ), 10, TFitter::SPACING_EVEN, 2, 0.05, worst, result ) )
        ok = false;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, name << ": straight cylinder worst " << worst << " of the radius, length " << result.length << " (expected 1.1)" );
    ok = ok && fabs( (Float64) result.length - 1.1 ) < 0.01;
    for ( UInt32 i=0; i<10 && ok; ++i )
        ok = fabs( (Float64) result.boneLengths[ i ] - 0.11 ) < 0.002;

    /* a quarter torus with a tight bend (bend radius 4 tube radii) */
    const STube arc = ArcTube( 0.4, 0.5 * Pi, 0.1, 61 );
    const P64 arcAttach( 0.4 * cos( 0.5 ), 0.4 * sin( 0.5 ), 0 );
    if ( !FitTube< T >( name, arc, 24, arcAttach, 8, TFitter::SPACING_EVEN, 2, 0.05, worst, result ) )
        ok = false;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, name << ": quarter torus worst " << worst << " of the radius, " << result.refinedPoints << " refined of " << result.bandPoints );
    Float64 bandsOnly = 0;
    typename TFitter::SResult unrefined;
    FitTube< T >( name, arc, 24, arcAttach, 8, TFitter::SPACING_EVEN, 0, 10.0, bandsOnly, unrefined );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, name << ": quarter torus without the cross-section refinement worst " << bandsOnly << " of the radius" );

    /*
     *  a U whose arms run 0.005 apart: the chain must follow the bend and stay on each arm. The bend is pinched (its
     *  inner wall has a radius of 0.0025), where the volume has no clear centre: there the joints only have to stay
     *  inside the tube (within 0.6 radii of the centre line, the other arm is a radius further); on the arms the 5%
     *  limit holds.
     */
    const STube u = UTube( 1.0, 0.1, 0.005, 40, 24 );
    const P64 uAttach( -0.1025, 0.2, 0 );
    if ( !FitTube< T >( name, u, 24, uAttach, 16, TFitter::SPACING_EVEN, 2, 0.6, worst, result ) )
        ok = false;
    Float64 worstArm = 0;
    for ( UInt32 j=0; j<result.joints.size(); ++j )
    {
        if ( result.joints[ j ].y > (T) 0.95 )
            continue;
        const Float64 dx = fabs( (Float64) result.joints[ j ].x ) - 0.1025;
        const Float64 dz = (Float64) result.joints[ j ].z;
        const Float64 d = sqrt( dx * dx + dz * dz ) / 0.1;
        if ( d > worstArm )
            worstArm = d;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, name << ": U tube arms worst " << worstArm << " of the radius" );
    ok = ok && worstArm <= 0.05;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, name << ": U tube worst " << worst << " of the radius, length " << result.length );
    /* the path runs up arm A, over the bend and down arm B: far longer than the straight distance */
    ok = ok && (Float64) result.length > 1.9;
    UInt32 onA = 0;
    UInt32 onB = 0;
    for ( UInt32 j=0; j<result.joints.size(); ++j )
    {
        if ( result.joints[ j ].y < (T) 0.9 )
        {
            if ( result.joints[ j ].x < 0 )
                ++onA;
            else
                ++onB;
        }
    }
    ok = ok && 0 < onA && 0 < onB;

    /* a tapered cone: tapered spacing gives shorter bones towards the thin tip */
    const STube cone = StraightTube( 1.2, 0.15, 0.05, 49 );
    if ( !FitTube< T >( name, cone, 24, P64( 0, 0, 0.25 ), 8, TFitter::SPACING_TAPERED, 2, 0.05, worst, result ) )
        ok = false;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, name << ": cone worst " << worst << " of the radius, first bone " << result.boneLengths[ 0 ] << " last bone " << result.boneLengths[ 7 ] );
    for ( UInt32 i=1; i<8 && ok; ++i )
        ok = result.boneLengths[ i ] <= result.boneLengths[ i - 1 ] + (T) 1e-4;
    const Float64 even = (Float64) result.length / 8.0;
    ok = ok && (Float64) result.boneLengths[ 0 ] > even && (Float64) result.boneLengths[ 7 ] < even;
    for ( UInt32 i=0; i<8 && ok; ++i )
        ok = (Float64) result.boneLengths[ i ] >= 0.5 * even - 1e-6 && (Float64) result.boneLengths[ i ] <= 1.5 * even + 1e-6;
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": shape cases" );
    return ok;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
VolumeCentreAndHelpers( const char* name )
{
    typedef CTTubeCentreLineFitter< T > TFitter;
    bool ok = true;
    const STube straight = StraightTube( 1.2, 0.1, 0.1, 49 );
    CTTriangleMesh< T > mesh;
    CTPolyline3D< Float64 > line;
    MakeTube( straight, 32, 8, mesh, line );
    TFitter fitter;
    ok = ok && fitter.Prepare( mesh, (T) 1e-6 );

    /* the inward chord: a click on the side at z = 0.6 gives the axis point */
    const Float64 a = 2.0 * Pi * 5.0 / 32.0;
    const CTPoint3D< T > surface( (T) ( 0.1 * cos( a ) ), (T) ( 0.1 * sin( a ) ), (T) 0.6 );
    const CTVector3D< T > normal( (T) cos( a ), (T) sin( a ), 0 );
    typename TFitter::SVolumeCentre centre;
    ok = ok && fitter.FindVolumeCentre( surface, normal, CTPoint3D< T >( 0, 0, 0.2 ), (T) 0.1, centre ) && !centre.usedCrossSection;
    ok = ok && ( centre.centre - CTPoint3D< T >( 0, 0, (T) 0.6 ) ).GetLength() < (T) 0.002;
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": chord centre " << centre.centre.ToString() );

    /*
     *  a chord longer than 3 local radii falls back to the cross-section through the click: a normal tilted along the
     *  tube sends the inward ray down the tube to the far cap; the parent joint straight below the click makes the
     *  cut plane perpendicular to the axis
     */
    const CTVector3D< T > tilted = ( normal * (T) 0.15 + CTVector3D< T >( 0, 0, 1 ) ).Normalized();
    const CTPoint3D< T > below( surface.x, surface.y, (T) 0.2 );
    ok = ok && fitter.FindVolumeCentre( surface, tilted, below, (T) 0.1, centre ) && centre.usedCrossSection;
    ok = ok && ( centre.centre - CTPoint3D< T >( 0, 0, (T) 0.6 ) ).GetLength() < (T) 0.002 && fabs( (Float64) centre.localRadius - 0.1 ) < 0.003;
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": cross-section centre " << centre.centre.ToString() << " radius " << centre.localRadius );

    /* the cross-section loop of a plane perpendicular to the axis */
    CTPoint3D< T > c;
    T r = 0;
    ok = ok && fitter.GetCrossSectionCentroid( CTPoint3D< T >( 0, 0, (T) 0.73 ), CTVector3D< T >( 0, 0, 1 ), CTPoint3D< T >( 0, 0, (T) 0.73 ), (T) 0.3, false, c, r );
    ok = ok && ( c - CTPoint3D< T >( 0, 0, (T) 0.73 ) ).GetLength() < (T) 1e-4 && fabs( (Float64) r - 0.1 * sqrt( 32.0 * sin( 2.0 * Pi / 32.0 ) / ( 2.0 * Pi ) ) ) < 1e-4;
    /* a search box that cuts the loop open gives nothing */
    ok = ok && !fitter.GetCrossSectionCentroid( CTPoint3D< T >( 0, 0, (T) 0.73 ), CTVector3D< T >( 0, 0, 1 ), CTPoint3D< T >( (T) 0.1, 0, (T) 0.73 ), (T) 0.03, false, c, r );
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": cross-section " << c.ToString() << " radius " << r );

    /* bone lengths: even, and tapered by the radius with the 0.5 .. 1.5 clamp */
    const T arc[ 3 ] = { 0, 1, 2 };
    const T radii[ 3 ] = { 1, 1, 1 };
    T lengths[ 4 ];
    TFitter::ComputeBoneLengths( arc, radii, 3, 4, TFitter::SPACING_TAPERED, lengths );
    for ( UInt32 i=0; i<4; ++i )
        ok = ok && fabs( (Float64) lengths[ i ] - 0.5 ) < 1e-6;
    const T steep[ 3 ] = { 4, 1, (T) 0.01 };
    TFitter::ComputeBoneLengths( arc, steep, 3, 4, TFitter::SPACING_TAPERED, lengths );
    T total = 0;
    for ( UInt32 i=0; i<4; ++i )
    {
        total += lengths[ i ];
        ok = ok && (Float64) lengths[ i ] >= 0.25 - 1e-6 && (Float64) lengths[ i ] <= 0.75 + 1e-6;
    }
    ok = ok && fabs( (Float64) total - 2.0 ) < 1e-5 && lengths[ 0 ] > lengths[ 3 ];

    /* joints by arc length on an L-shaped polyline */
    CTPolyline3D< T > path;
    path.AddPoint( CTPoint3D< T >( 0, 0, 0 ) );
    path.AddPoint( CTPoint3D< T >( 1, 0, 0 ) );
    path.AddPoint( CTPoint3D< T >( 1, 1, 0 ) );
    const T steps[ 4 ] = { (T) 0.5, (T) 0.75, (T) 0.25, (T) 0.5 };
    CTPoint3D< T > joints[ 5 ];
    TFitter::PlaceJointsByArcLength( path, steps, 4, joints );
    ok = ok && ( joints[ 1 ] - CTPoint3D< T >( (T) 0.5, 0, 0 ) ).GetLength() < (T) 1e-6 && ( joints[ 2 ] - CTPoint3D< T >( 1, (T) 0.25, 0 ) ).GetLength() < (T) 1e-6;
    ok = ok && ( joints[ 4 ] - CTPoint3D< T >( 1, 1, 0 ) ).GetLength() < (T) 1e-6;

    /* parallel transport around the corner in the XY plane: the turns are about Z, so the Z part of up stays */
    CTVector3D< T > primary[ 5 ];
    CTVector3D< T > up[ 5 ];
    TFitter::ComputeParallelTransportFrames( joints, 5, CTVector3D< T >( 0, (T) 0.3, 1 ), primary, up );
    for ( UInt32 i=0; i<5; ++i )
        ok = ok && fabs( (Float64) up[ i ].z - 1.0 / sqrt( 1.09 ) ) < 1e-5;
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": lengths, joints or corner transport; up[ 4 ] " << up[ 4 ].ToString() );
    ok = ok && ( primary[ 0 ] - CTVector3D< T >( 1, 0, 0 ) ).GetLength() < (T) 1e-5 && ( primary[ 4 ] - CTVector3D< T >( 0, 1, 0 ) ).GetLength() < (T) 1e-5;

    /* a helix-like chain: consecutive up axes turn no more than the bone directions do */
    CTPoint3D< T > helix[ 24 ];
    for ( UInt32 i=0; i<24; ++i )
        helix[ i ] = CTPoint3D< T >( (T) cos( 0.4 * i ), (T) sin( 0.4 * i ), (T) ( 0.1 * i ) );
    CTVector3D< T > hp[ 24 ];
    CTVector3D< T > hu[ 24 ];
    TFitter::ComputeParallelTransportFrames( helix, 24, CTVector3D< T >( 0, 0, 1 ), hp, hu );
    for ( UInt32 i=1; i<24; ++i )
    {
        const Float64 upTurn = acos( (Float64) TTraitsClamp( hu[ i ].Dot( hu[ i - 1 ] ) ) );
        const Float64 dirTurn = acos( (Float64) TTraitsClamp( hp[ i ].Dot( hp[ i - 1 ] ) ) );
        ok = ok && upTurn <= dirTurn + 1e-3;
    }
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": helpers" );
    return ok;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTubeCentreLineFitterTests( void )
{
    GUCEF_TESTFW_TESTCASE( "TubeCentreLineFitter: straight cylinder, quarter torus, touching U and tapered cone within 5% of the local radius" )
    try
    {
        ASSERT_TRUE( ShapeCases< Float64 >( "fitter Float64" ) );
        ASSERT_TRUE( ShapeCases< Float32 >( "fitter Float32" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TubeCentreLineFitter: volume centre (chord and cross-section), cross-section loops, bone lengths, arc-length joints, parallel transport" )
    try
    {
        ASSERT_TRUE( VolumeCentreAndHelpers< Float64 >( "fitter helpers Float64" ) );
        ASSERT_TRUE( VolumeCentreAndHelpers< Float32 >( "fitter helpers Float32" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TubeCentreLineFitter: errors: not prepared, invalid parameters, unreachable anchor" )
    try
    {
        typedef CTTubeCentreLineFitter< Float64 > TFitter;
        TFitter fitter;
        TFitter::SParameters params;
        TFitter::SResult result;
        ASSERT_TRUE( TFitter::FITSTATUS_NOT_PREPARED == fitter.Fit( params, result ) );
        ASSERT_FALSE( fitter.Prepare( CTTriangleMesh< Float64 >(), 1e-6 ) );

        /* two separate tubes: the attach joint in one, the tip on the other */
        CTTriangleMesh< Float64 > a;
        CTTriangleMesh< Float64 > b;
        CTPolyline3D< Float64 > lineA;
        CTPolyline3D< Float64 > lineB;
        MakeTube( StraightTube( 1.0, 0.1, 0.1, 21 ), 16, 4, a, lineA );
        STube shifted = StraightTube( 1.0, 0.1, 0.1, 21 );
        for ( UInt32 i=0; i<shifted.centres.size(); ++i )
            shifted.centres[ i ].x += 1.0;
        MakeTube( shifted, 16, 4, b, lineB );
        const UInt32 offset = a.GetVertexCount();
        for ( UInt32 v=0; v<b.GetVertexCount(); ++v )
            a.AddVertex( b.vertices[ v ] );
        for ( UInt32 i=0; i<b.indices.size(); i+=3 )
            a.AddTriangle( b.indices[ i ] + offset, b.indices[ i + 1 ] + offset, b.indices[ i + 2 ] + offset );
        ASSERT_TRUE( fitter.Prepare( a, 1e-6 ) );
        params.attachJoint = CTPoint3D< Float64 >( 0, 0, 0.3 );
        params.tip = lineB.points[ lineB.points.size() - 1 ];
        ASSERT_TRUE( TFitter::FITSTATUS_NO_PATH == fitter.Fit( params, result ) );
        params.boneCount = 0;
        ASSERT_TRUE( TFitter::FITSTATUS_INVALID_PARAMETERS == fitter.Fit( params, result ) );
        params.boneCount = 4;
        params.tip = lineA.points[ lineA.points.size() - 1 ];
        ASSERT_TRUE( TFitter::FITSTATUS_OK == fitter.Fit( params, result ) && 5 == result.joints.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
