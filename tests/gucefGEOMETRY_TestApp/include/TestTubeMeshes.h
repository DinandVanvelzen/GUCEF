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

#ifndef GUCEF_GEOMETRY_TESTAPP_TESTTUBEMESHES_H
#define GUCEF_GEOMETRY_TESTAPP_TESTTUBEMESHES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#include "gucefGEOMETRY_CTTriangleMesh.h"
#define GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLEMESH_H ? */

#ifndef GUCEF_GEOMETRY_CTPOLYLINE3D_H
#include "gucefGEOMETRY_CTPolyline3D.h"
#define GUCEF_GEOMETRY_CTPOLYLINE3D_H
#endif /* GUCEF_GEOMETRY_CTPOLYLINE3D_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tube meshes for the rigging tests (geodesic distance, centre-line fit): a ring of vertices around every sample of a
 *  centre line, optional hemispherical caps, outward (counter-clockwise) triangles, and the true centre line including
 *  the cap apexes for the error measurements. Built in Float64 and converted to the kind of the test.
 */
namespace TubeMeshes {

typedef GUCEF::MATH::CTPoint3D< GUCEF::Float64 > P64;
typedef GUCEF::MATH::CTVector3D< GUCEF::Float64 > V64;

/** A tube description: centre samples and their radii */
struct STube
{
    GUCEF::vector< P64 > centres;
    GUCEF::vector< GUCEF::Float64 > radii;
};

/*-------------------------------------------------------------------------*/

inline V64
Perpendicular( const V64& t )
{
    const V64 helper = fabs( t.x ) < 0.9 ? V64( 1, 0, 0 ) : V64( 0, 1, 0 );
    return t.Cross( helper ).Normalized();
}

/*-------------------------------------------------------------------------*/

/**
 *  The mesh of a tube: 'segments' vertices per ring, 'capRings' rings per hemispherical cap (0: open ends). 'line'
 *  receives the true centre line (start apex, the centres, end apex; without caps the centres only).
 */
template < typename T >
void
MakeTube( const STube& tube, GUCEF::UInt32 segments, GUCEF::UInt32 capRings, GUCEF::GEOMETRY::CTTriangleMesh< T >& mesh, GUCEF::GEOMETRY::CTPolyline3D< GUCEF::Float64 >& line )
{
    typedef GUCEF::MATH::CTPoint3D< T > TPoint;
    const GUCEF::UInt32 count = (GUCEF::UInt32) tube.centres.size();
    const GUCEF::Float64 pi = 3.141592653589793;

    /* parallel transported frames */
    GUCEF::vector< V64 > tangents( count );
    GUCEF::vector< V64 > normals( count );
    for ( GUCEF::UInt32 i=0; i<count; ++i )
    {
        const P64& a = tube.centres[ 0 == i ? 0 : i - 1 ];
        const P64& b = tube.centres[ i + 1 < count ? i + 1 : count - 1 ];
        tangents[ i ] = ( b - a ).Normalized();
        if ( 0 == i )
            normals[ i ] = Perpendicular( tangents[ i ] );
        else
        {
            const V64 n = normals[ i - 1 ] - tangents[ i ] * tangents[ i ].Dot( normals[ i - 1 ] );
            normals[ i ] = n.Normalized();
        }
    }

    /* rings: ( centre, radius, frame index ) from the start cap through the body to the end cap */
    GUCEF::vector< P64 > ringCentre;
    GUCEF::vector< GUCEF::Float64 > ringRadius;
    GUCEF::vector< GUCEF::UInt32 > ringFrame;
    for ( GUCEF::UInt32 j=1; j<capRings; ++j )
    {
        const GUCEF::Float64 phi = 0.5 * pi * (GUCEF::Float64) j / (GUCEF::Float64) capRings;
        ringCentre.push_back( tube.centres[ 0 ] - tangents[ 0 ] * ( tube.radii[ 0 ] * cos( phi ) ) );
        ringRadius.push_back( tube.radii[ 0 ] * sin( phi ) );
        ringFrame.push_back( 0 );
    }
    for ( GUCEF::UInt32 i=0; i<count; ++i )
    {
        ringCentre.push_back( tube.centres[ i ] );
        ringRadius.push_back( tube.radii[ i ] );
        ringFrame.push_back( i );
    }
    for ( GUCEF::UInt32 j=capRings-1; j>=1 && 0<capRings; --j )
    {
        const GUCEF::Float64 phi = 0.5 * pi * (GUCEF::Float64) j / (GUCEF::Float64) capRings;
        ringCentre.push_back( tube.centres[ count - 1 ] + tangents[ count - 1 ] * ( tube.radii[ count - 1 ] * cos( phi ) ) );
        ringRadius.push_back( tube.radii[ count - 1 ] * sin( phi ) );
        ringFrame.push_back( count - 1 );
    }

    mesh.Clear();
    const GUCEF::UInt32 ringCount = (GUCEF::UInt32) ringCentre.size();
    for ( GUCEF::UInt32 r=0; r<ringCount; ++r )
    {
        const V64& t = tangents[ ringFrame[ r ] ];
        const V64& n = normals[ ringFrame[ r ] ];
        const V64 b = t.Cross( n );
        for ( GUCEF::UInt32 s=0; s<segments; ++s )
        {
            const GUCEF::Float64 theta = 2.0 * pi * (GUCEF::Float64) s / (GUCEF::Float64) segments;
            const P64 p = ringCentre[ r ] + ( n * cos( theta ) + b * sin( theta ) ) * ringRadius[ r ];
            mesh.AddVertex( TPoint( (T) p.x, (T) p.y, (T) p.z ) );
        }
    }
    for ( GUCEF::UInt32 r=0; r+1<ringCount; ++r )
    {
        for ( GUCEF::UInt32 s=0; s<segments; ++s )
        {
            const GUCEF::UInt32 next = ( s + 1 ) % segments;
            const GUCEF::UInt32 a = r * segments + s;
            const GUCEF::UInt32 b = r * segments + next;
            const GUCEF::UInt32 c = ( r + 1 ) * segments + next;
            const GUCEF::UInt32 d = ( r + 1 ) * segments + s;
            mesh.AddTriangle( a, b, c );
            mesh.AddTriangle( a, c, d );
        }
    }
    line.Clear();
    if ( 0 < capRings )
    {
        const P64 startApex = tube.centres[ 0 ] - tangents[ 0 ] * tube.radii[ 0 ];
        const P64 endApex = tube.centres[ count - 1 ] + tangents[ count - 1 ] * tube.radii[ count - 1 ];
        const GUCEF::UInt32 start = mesh.AddVertex( TPoint( (T) startApex.x, (T) startApex.y, (T) startApex.z ) );
        const GUCEF::UInt32 end = mesh.AddVertex( TPoint( (T) endApex.x, (T) endApex.y, (T) endApex.z ) );
        const GUCEF::UInt32 last = ( ringCount - 1 ) * segments;
        for ( GUCEF::UInt32 s=0; s<segments; ++s )
        {
            const GUCEF::UInt32 next = ( s + 1 ) % segments;
            mesh.AddTriangle( start, next, s );
            mesh.AddTriangle( end, last + s, last + next );
        }
        line.AddPoint( startApex );
    }
    for ( GUCEF::UInt32 i=0; i<count; ++i )
        line.AddPoint( tube.centres[ i ] );
    if ( 0 < capRings )
        line.AddPoint( tube.centres[ count - 1 ] + tangents[ count - 1 ] * tube.radii[ count - 1 ] );
}

/*-------------------------------------------------------------------------*/

/** A straight tube along +Z from the origin, 'samples' centres over 'length', radius from r0 to r1 */
inline STube
StraightTube( GUCEF::Float64 length, GUCEF::Float64 r0, GUCEF::Float64 r1, GUCEF::UInt32 samples )
{
    STube tube;
    for ( GUCEF::UInt32 i=0; i<samples; ++i )
    {
        const GUCEF::Float64 f = (GUCEF::Float64) i / (GUCEF::Float64) ( samples - 1 );
        tube.centres.push_back( P64( 0, 0, f * length ) );
        tube.radii.push_back( r0 + ( r1 - r0 ) * f );
    }
    return tube;
}

/*-------------------------------------------------------------------------*/

/** A tube along an arc of 'angle' radians of a circle of radius 'bend' in the XY plane around the origin, from ( bend, 0, 0 ) */
inline STube
ArcTube( GUCEF::Float64 bend, GUCEF::Float64 angle, GUCEF::Float64 radius, GUCEF::UInt32 samples )
{
    STube tube;
    for ( GUCEF::UInt32 i=0; i<samples; ++i )
    {
        const GUCEF::Float64 a = angle * (GUCEF::Float64) i / (GUCEF::Float64) ( samples - 1 );
        tube.centres.push_back( P64( bend * cos( a ), bend * sin( a ), 0 ) );
        tube.radii.push_back( radius );
    }
    return tube;
}

/*-------------------------------------------------------------------------*/

/**
 *  A U: arm A up along +Y at x = -h, a half circle of radius h over the top, arm B down at x = +h, with
 *  h = ( radius + gap / 2 ): the arms run side by side 'gap' apart.
 */
inline STube
UTube( GUCEF::Float64 armLength, GUCEF::Float64 radius, GUCEF::Float64 gap, GUCEF::UInt32 armSamples, GUCEF::UInt32 bendSamples )
{
    STube tube;
    const GUCEF::Float64 pi = 3.141592653589793;
    const GUCEF::Float64 h = radius + 0.5 * gap;
    for ( GUCEF::UInt32 i=0; i<armSamples; ++i )
    {
        tube.centres.push_back( P64( -h, armLength * (GUCEF::Float64) i / (GUCEF::Float64) armSamples, 0 ) );
        tube.radii.push_back( radius );
    }
    for ( GUCEF::UInt32 i=0; i<=bendSamples; ++i )
    {
        const GUCEF::Float64 a = pi - pi * (GUCEF::Float64) i / (GUCEF::Float64) bendSamples;
        tube.centres.push_back( P64( h * cos( a ), armLength + h * sin( a ), 0 ) );
        tube.radii.push_back( radius );
    }
    for ( GUCEF::UInt32 i=1; i<=armSamples; ++i )
    {
        tube.centres.push_back( P64( h, armLength - armLength * (GUCEF::Float64) i / (GUCEF::Float64) armSamples, 0 ) );
        tube.radii.push_back( radius );
    }
    return tube;
}

/*-------------------------------------------------------------------------*/

}; /* namespace TubeMeshes */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_TESTAPP_TESTTUBEMESHES_H ? */
