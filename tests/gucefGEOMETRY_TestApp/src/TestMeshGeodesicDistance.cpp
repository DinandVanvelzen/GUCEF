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

#ifndef GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H
#include "gucefGEOMETRY_CTMeshGeodesicDistance.h"
#define GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H
#endif /* GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H ? */

#include "TestGeometryAllocationCounter.h"
#include "TestMeshReference.h"
#include "TestTubeMeshes.h"
#include "TestMeshGeodesicDistance.h"

#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float64 Pi = 3.141592653589793;

/*-------------------------------------------------------------------------*/

/**
 *  An open cylinder of radius 1 and length 6 (97 rings of 64 vertices), seeded at the vertex of the middle ring at
 *  angle 0. The surface is a prism: the geodesic is the straight line on the unrolled prism, sqrt( ( k e )^2 + dz^2 ),
 *  with k the number of sides between the vertices (at most half the ring) and e the side length. Returns the largest
 *  relative error for vertices further than three sides from the seed.
 */
template < typename T >
Float64
CylinderError( bool triangleUpdates, UInt32 segments )
{
    const UInt32 rings = 97;
    TubeMeshes::STube tube = TubeMeshes::StraightTube( 6.0, 1.0, 1.0, rings );
    CTTriangleMesh< T > mesh;
    CTPolyline3D< Float64 > line;
    TubeMeshes::MakeTube( tube, segments, 0, mesh, line );
    CTMeshGeodesicDistance< T > geodesic;
    geodesic.Build( mesh );
    geodesic.SetTriangleUpdates( triangleUpdates );
    const UInt32 seed = ( rings / 2 ) * segments;
    geodesic.Compute( &seed, 1, CTMeshGeodesicDistance< T >::GetUnreachedDistance() );

    const Float64 side = 2.0 * sin( Pi / segments );
    const Float64 ringStep = 6.0 / ( rings - 1 );
    Float64 worst = 0;
    for ( UInt32 v=0; v<mesh.GetVertexCount(); ++v )
    {
        const Int32 dr = (Int32) ( v / segments ) - (Int32) ( rings / 2 );
        Int32 k = (Int32) ( v % segments );
        if ( k > (Int32) segments / 2 )
            k = (Int32) segments - k;
        const Float64 dz = dr * ringStep;
        const Float64 exact = sqrt( k * side * k * side + dz * dz );
        if ( exact < 3.0 * side )
            continue;
        const Float64 error = fabs( (Float64) geodesic.GetDistance( v ) - exact ) / exact;
        if ( error > worst )
            worst = error;
    }
    return worst;
}

/*-------------------------------------------------------------------------*/

/** A UV sphere of radius 1 seeded at an equator vertex: the largest relative error against R acos( a . b ) beyond 0.1 */
template < typename T >
Float64
SphereError( void )
{
    CTTriangleMesh< T > mesh;
    MeshReference::MakeSphere( mesh, CTPoint3D< T >( 0, 0, 0 ), 1.0, 64, 128 );
    CTMeshGeodesicDistance< T > geodesic;
    geodesic.Build( mesh );
    const UInt32 seed = 1 + 31 * 128;    /* ring 32 of 64: the equator, azimuth 0 */
    geodesic.Compute( &seed, 1, CTMeshGeodesicDistance< T >::GetUnreachedDistance() );
    const CTVector3D< Float64 > s = TubeMeshes::P64( mesh.vertices[ seed ].x, mesh.vertices[ seed ].y, mesh.vertices[ seed ].z ) - TubeMeshes::P64();
    Float64 worst = 0;
    for ( UInt32 v=0; v<mesh.GetVertexCount(); ++v )
    {
        const CTVector3D< Float64 > p = TubeMeshes::P64( mesh.vertices[ v ].x, mesh.vertices[ v ].y, mesh.vertices[ v ].z ) - TubeMeshes::P64();
        Float64 c = s.Dot( p ) / ( s.GetLength() * p.GetLength() );
        c = c > 1 ? 1 : ( c < -1 ? -1 : c );
        const Float64 exact = acos( c );
        if ( exact < 0.1 )
            continue;
        const Float64 error = fabs( (Float64) geodesic.GetDistance( v ) - exact ) / exact;
        if ( error > worst )
            worst = error;
    }
    return worst;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
ComponentsAndStopRules( const char* name )
{
    bool ok = true;
    typedef CTMeshGeodesicDistance< T > TGeodesic;

    /* two separate spheres in one mesh */
    CTTriangleMesh< T > a;
    CTTriangleMesh< T > b;
    MeshReference::MakeSphere( a, CTPoint3D< T >( 0, 0, 0 ), 1.0, 16, 32 );
    MeshReference::MakeSphere( b, CTPoint3D< T >( 3, 0, 0 ), 1.0, 16, 32 );
    CTTriangleMesh< T > both( a );
    const UInt32 offset = both.GetVertexCount();
    for ( UInt32 v=0; v<b.GetVertexCount(); ++v )
        both.AddVertex( b.vertices[ v ] );
    for ( UInt32 i=0; i<b.indices.size(); i+=3 )
        both.AddTriangle( b.indices[ i ] + offset, b.indices[ i + 1 ] + offset, b.indices[ i + 2 ] + offset );

    TGeodesic geodesic;
    ok = ok && geodesic.Build( both ) && geodesic.GetVertexCount() == both.GetVertexCount();
    const UInt32 seed = 0;
    const UInt32 reached = geodesic.Compute( &seed, 1, TGeodesic::GetUnreachedDistance() );
    ok = ok && reached == offset;
    for ( UInt32 v=0; v<both.GetVertexCount(); ++v )
    {
        if ( ( v < offset ) != geodesic.IsReached( v ) )
            ok = false;
    }
    ok = ok && TGeodesic::GetUnreachedDistance() == geodesic.GetDistance( offset + 3 );
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": disconnected parts, reached " << reached << " of " << offset );

    /* maxDistance: what lies further is unreached, the rest is reached */
    geodesic.Compute( &seed, 1, (T) 1.5 );
    UInt32 near = 0;
    for ( UInt32 v=0; v<offset; ++v )
    {
        if ( geodesic.IsReached( v ) )
        {
            ++near;
            ok = ok && geodesic.GetDistance( v ) <= (T) 1.5;
        }
    }
    ok = ok && 0 < near && near < offset;

    /* targets: the query stops once the target is final (plus the extra distance) */
    const UInt32 target = offset - 1;  /* the south pole, opposite the seed at the north pole */
    geodesic.ComputeUntilReached( &seed, 1, &target, 1, (T) 0 );
    const T poleDistance = geodesic.GetDistance( target );
    ok = ok && geodesic.IsReached( target ) && fabs( (Float64) poleDistance - Pi ) < 0.05 * Pi;
    geodesic.ComputeUntilReached( &seed, 1, &seed, 1, (T) 0.5 );
    UInt32 within = 0;
    for ( UInt32 v=0; v<offset; ++v )
    {
        if ( geodesic.IsReached( v ) )
        {
            ++within;
            ok = ok && geodesic.GetDistance( v ) <= (T) 0.5;
        }
    }
    ok = ok && 1 < within && within < offset / 2;

    /* a surface point seeds the corners of its triangle with their distances */
    const CTPoint3D< T > point = CTPoint3D< T >::Lerp( both.vertices[ both.indices[ 30 ] ], both.vertices[ both.indices[ 31 ] ], (T) 0.5 );
    geodesic.ComputeFromSurfacePoint( 10, point, TGeodesic::GetUnreachedDistance() );
    for ( UInt32 e=0; e<3; ++e )
    {
        const UInt32 v = both.indices[ 30 + e ];
        ok = ok && fabs( (Float64) geodesic.GetDistance( v ) - (Float64) ( both.vertices[ v ] - point ).GetLength() ) < 1e-5;
    }

    /* the neighbours of a pole are its ring; the triangles around it are the fan */
    ok = ok && 32 == geodesic.GetNeighbourCount( 0 ) && 32 == geodesic.GetVertexTriangleCount( 0 );
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": stop rules; pole distance " << poleDistance );
    return ok;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMeshGeodesicDistanceTests( void )
{
    GUCEF_TESTFW_TESTCASE( "MeshGeodesicDistance: UnfoldTriangle places the virtual source in the plane; outside the opposite edge it is not used" )
    try
    {
        typedef CTMeshGeodesicDistance< Float64 > TGeodesic;
        /* a source at ( 0.5, -1 ): A ( 0, 0 ) and B ( 1, 0 ) at sqrt( 1.25 ), C ( 0.5, 1 ) at 2 */
        const Float64 d = sqrt( 1.25 );
        const Float64 c = TGeodesic::UnfoldTriangle( CTPoint3D< Float64 >( 0, 0, 0 ), CTPoint3D< Float64 >( 1, 0, 0 ), CTPoint3D< Float64 >( 0.5, 1, 0 ), d, d );
        ASSERT_TRUE( fabs( c - 2.0 ) < 1e-12 );
        /* the same in another plane orientation */
        const Float64 c2 = TGeodesic::UnfoldTriangle( CTPoint3D< Float64 >( 0, 0, 0 ), CTPoint3D< Float64 >( 0, 0, 1 ), CTPoint3D< Float64 >( 0, 1, 0.5 ), d, d );
        ASSERT_TRUE( fabs( c2 - 2.0 ) < 1e-12 );
        /* a source far to the side: the line to C misses AB */
        const Float64 c3 = TGeodesic::UnfoldTriangle( CTPoint3D< Float64 >( 0, 0, 0 ), CTPoint3D< Float64 >( 1, 0, 0 ), CTPoint3D< Float64 >( 0.5, 1, 0 ), 5.0, 5.9 );
        ASSERT_TRUE( TGeodesic::GetUnreachedDistance() == c3 );
        /* impossible distances (|dA - dB| > |AB|) */
        ASSERT_TRUE( TGeodesic::GetUnreachedDistance() == TGeodesic::UnfoldTriangle( CTPoint3D< Float64 >( 0, 0, 0 ), CTPoint3D< Float64 >( 1, 0, 0 ), CTPoint3D< Float64 >( 0.5, 1, 0 ), 1.0, 3.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MeshGeodesicDistance: open cylinder within 3% of the unrolled geodesic (edge-only Dijkstra is not)" )
    try
    {
        const Float64 error64 = CylinderError< Float64 >( true, 64 );
        const Float64 error32 = CylinderError< Float32 >( true, 64 );
        const Float64 edgeOnly = CylinderError< Float64 >( false, 64 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MeshGeodesicDistance: cylinder worst relative error " << error64 << " (Float32 " << error32 << "), edge-only Dijkstra " << edgeOnly );
        ASSERT_TRUE( error64 < 0.03 );
        ASSERT_TRUE( error32 < 0.03 );
        ASSERT_TRUE( edgeOnly > error64 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MeshGeodesicDistance: UV sphere within 3% of the great circle distance" )
    try
    {
        const Float64 error64 = SphereError< Float64 >();
        const Float64 error32 = SphereError< Float32 >();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MeshGeodesicDistance: sphere worst relative error " << error64 << " (Float32 " << error32 << ")" );
        ASSERT_TRUE( error64 < 0.03 );
        ASSERT_TRUE( error32 < 0.03 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MeshGeodesicDistance: disconnected parts report unreached; maxDistance, target and surface point queries" )
    try
    {
        ASSERT_TRUE( ComponentsAndStopRules< Float64 >( "geodesic Float64" ) );
        ASSERT_TRUE( ComponentsAndStopRules< Float32 >( "geodesic Float32" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MeshGeodesicDistance: queries do not allocate once built" )
    GUCEF_TESTFW_SKIP_IF( !GeometryAllocationCounter::IsAvailable(), "no allocation counter with a sanitizer that replaces the allocator" );
    try
    {
        CTTriangleMesh< Float32 > mesh;
        MeshReference::MakeSphere( mesh, CTPoint3D< Float32 >( 0, 0, 0 ), 1.0, 24, 48 );
        CTMeshGeodesicDistance< Float32 > geodesic;
        geodesic.Build( mesh );
        const UInt32 seeds[ 2 ] = { 0, 100 };
        const UInt32 targets[ 2 ] = { 300, 500 };
        GeometryAllocationCounter::StartCounting();
        UInt32 reached = 0;
        for ( UInt32 i=0; i<5; ++i )
        {
            reached += geodesic.Compute( seeds, 2, 1.0f );
            reached += geodesic.ComputeUntilReached( seeds, 1, targets, 2, 0.1f );
            reached += geodesic.ComputeFromSurfacePoint( 7, mesh.vertices[ mesh.indices[ 21 ] ], 2.0f );
        }
        const UInt32 allocations = GeometryAllocationCounter::StopCounting();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MeshGeodesicDistance: " << allocations << " allocations in the queries (" << reached << " reached)" );
        ASSERT_TRUE( 0 == allocations );
        ASSERT_TRUE( 0 < reached );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
