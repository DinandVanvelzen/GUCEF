/*
 *  pluginglueOGRE: clips the triangles of a receiver to the box of a decal and makes the decal texture coordinates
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALCLIPPER_H
#include "pluginglueOGRE_CDecalClipper.h"
#define GUCEF_PLUGINGLUE_OGRE_CDECALCLIPPER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALCLIPPER_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDecalClipper::SVertex::SVertex( void )
    : alpha( 1.0f )
{GUCEF_TRACE;

    position[ 0 ] = position[ 1 ] = position[ 2 ] = 0.0f;
    normal[ 0 ] = normal[ 1 ] = 0.0f;
    normal[ 2 ] = 1.0f;
    tangent[ 0 ] = 1.0f;
    tangent[ 1 ] = tangent[ 2 ] = 0.0f;
    tangent[ 3 ] = 1.0f;
    uv0[ 0 ] = uv0[ 1 ] = 0.0f;
    decalUv[ 0 ] = decalUv[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CDecalClipper::SDecalBox::SDecalBox( void )
    : opacity( 1.0f )
    , startAngleFade( 180.0f )
    , endAngleFade( 180.0f )
{GUCEF_TRACE;

    centre[ 0 ] = centre[ 1 ] = centre[ 2 ] = 0.0f;
    right[ 0 ] = 1.0f; right[ 1 ] = right[ 2 ] = 0.0f;
    up[ 0 ] = 0.0f; up[ 1 ] = 1.0f; up[ 2 ] = 0.0f;
    forward[ 0 ] = forward[ 1 ] = 0.0f; forward[ 2 ] = 1.0f;
    size[ 0 ] = size[ 1 ] = size[ 2 ] = 1.0f;
    uvScale[ 0 ] = uvScale[ 1 ] = 1.0f;
    uvOffset[ 0 ] = uvOffset[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

namespace {

const Float64 Pi = MATH::CTMathConstants< Float64 >::Pi();
const Float64 PointEpsilon = 1.0e-7;            // relative to the size of the box

inline bool
IsFiniteValue( Float64 v )
{
    return v == v && v - v == 0.0;
}

/** A vertex of the clipping polygon: the position in the space of the box and the vertex data */
struct SPolygonVertex
{
    Float64 local[ 3 ];
    CDecalClipper::SVertex vertex;
};

typedef GUCEF::vector< SPolygonVertex > TPolygon;

inline Float64
Dot( const Float32 a[ 3 ], const Float32 b[ 3 ] )
{
    return (Float64) a[ 0 ] * b[ 0 ] + (Float64) a[ 1 ] * b[ 1 ] + (Float64) a[ 2 ] * b[ 2 ];
}

void
Lerp3( const Float32 a[ 3 ], const Float32 b[ 3 ], Float64 t, Float32 out[ 3 ] )
{
    for ( UInt32 i=0; i<3; ++i )
        out[ i ] = (Float32) MATH::Lerp< Float64 >( (Float64) a[ i ], (Float64) b[ i ], t );
}

void
Normalise( Float32 v[ 3 ] )
{
    const Float64 length = ::sqrt( (Float64) v[ 0 ] * v[ 0 ] + (Float64) v[ 1 ] * v[ 1 ] + (Float64) v[ 2 ] * v[ 2 ] );
    if ( length > 0.0 )
        for ( UInt32 i=0; i<3; ++i )
            v[ i ] = (Float32) ( v[ i ] / length );
}

/** The vertex between two vertices at the fraction t of the way, local coordinates included */
SPolygonVertex
Interpolate( const SPolygonVertex& a, const SPolygonVertex& b, Float64 t )
{
    SPolygonVertex r;
    for ( UInt32 i=0; i<3; ++i )
        r.local[ i ] = a.local[ i ] + ( b.local[ i ] - a.local[ i ] ) * t;
    Lerp3( a.vertex.position, b.vertex.position, t, r.vertex.position );
    Lerp3( a.vertex.normal, b.vertex.normal, t, r.vertex.normal );
    Normalise( r.vertex.normal );
    Lerp3( a.vertex.tangent, b.vertex.tangent, t, r.vertex.tangent );
    Normalise( r.vertex.tangent );
    r.vertex.tangent[ 3 ] = a.vertex.tangent[ 3 ];
    for ( UInt32 i=0; i<2; ++i )
    {
        r.vertex.uv0[ i ] = (Float32) ( (Float64) a.vertex.uv0[ i ] + ( (Float64) b.vertex.uv0[ i ] - a.vertex.uv0[ i ] ) * t );
        r.vertex.decalUv[ i ] = 0.0f;
    }
    r.vertex.alpha = 1.0f;
    return r;
}

/** Clips the polygon to the half space of one side of the box: axis 0..2, sign +1 keeps local <= half, -1 keeps local >= -half */
void
ClipAgainstPlane( const TPolygon& in, UInt32 axis, Float64 sign, Float64 half, TPolygon& out )
{GUCEF_TRACE;

    out.clear();
    const size_t count = in.size();
    for ( size_t i=0; i<count; ++i )
    {
        const SPolygonVertex& current = in[ i ];
        const SPolygonVertex& next = in[ ( i + 1 ) % count ];
        const Float64 dc = half - sign * current.local[ axis ];     // >= 0: inside
        const Float64 dn = half - sign * next.local[ axis ];
        const bool currentInside = dc >= 0.0;
        const bool nextInside = dn >= 0.0;
        if ( currentInside )
            out.push_back( current );
        if ( currentInside != nextInside )
        {
            const Float64 t = dc / ( dc - dn );
            out.push_back( Interpolate( current, next, t ) );
        }
    }
}

/** Removes vertices that coincide with the previous one or that lie on the line between their neighbours */
void
Simplify( TPolygon& polygon, Float64 epsilon )
{GUCEF_TRACE;

    bool changed = true;
    while ( changed && polygon.size() >= 3 )
    {
        changed = false;
        const size_t count = polygon.size();
        for ( size_t i=0; i<count; ++i )
        {
            const SPolygonVertex& prev = polygon[ ( i + count - 1 ) % count ];
            const SPolygonVertex& cur = polygon[ i ];
            const SPolygonVertex& next = polygon[ ( i + 1 ) % count ];
            Float64 e1[ 3 ], e3[ 3 ];
            Float64 d1 = 0.0, d3 = 0.0;
            for ( UInt32 k=0; k<3; ++k )
            {
                e1[ k ] = cur.local[ k ] - prev.local[ k ];
                e3[ k ] = next.local[ k ] - prev.local[ k ];
                d1 += e1[ k ] * e1[ k ];
                d3 += e3[ k ] * e3[ k ];
            }
            const Float64 cx = e1[ 1 ] * e3[ 2 ] - e1[ 2 ] * e3[ 1 ];
            const Float64 cy = e1[ 2 ] * e3[ 0 ] - e1[ 0 ] * e3[ 2 ];
            const Float64 cz = e1[ 0 ] * e3[ 1 ] - e1[ 1 ] * e3[ 0 ];
            const Float64 crossLength = ::sqrt( cx * cx + cy * cy + cz * cz );
            // the vertex coincides with the previous one, or lies within the tolerance of the line through its neighbours
            if ( d1 <= epsilon * epsilon || d3 <= epsilon * epsilon || crossLength <= epsilon * ::sqrt( d3 ) )
            {
                polygon.erase( polygon.begin() + i );
                changed = true;
                break;
            }
        }
    }
}

}

/*-------------------------------------------------------------------------*/

bool
CDecalClipper::Clip( const SDecalBox& box, const TVertexVector& vertices, const TIndexVector& indices,
                     TVertexVector& outVertices, TIndexVector& outIndices, CORE::CString& problem )
{GUCEF_TRACE;

    if ( 0 != indices.size() % 3 )
    {
        problem = "the index list is not a list of triangles";
        return false;
    }
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( !( box.size[ i ] > 0.0f ) || !IsFiniteValue( box.size[ i ] ) )
        {
            problem = "the size of the decal box must be positive along every axis";
            return false;
        }
    }
    const Float32* axes[ 3 ] = { box.right, box.up, box.forward };
    for ( UInt32 a=0; a<3; ++a )
    {
        const Float64 length = Dot( axes[ a ], axes[ a ] );
        if ( !( length > 0.5 && length < 2.0 ) )
        {
            problem = "the axes of the decal box must be unit vectors";
            return false;
        }
    }
    for ( size_t i=0; i<indices.size(); ++i )
    {
        if ( indices[ i ] >= vertices.size() )
        {
            problem = "an index points past the end of the vertex list";
            return false;
        }
    }

    const Float64 half[ 3 ] = { box.size[ 0 ] * 0.5, box.size[ 1 ] * 0.5, box.size[ 2 ] * 0.5 };
    const Float64 epsilon = PointEpsilon * ( box.size[ 0 ] > box.size[ 1 ] ? ( box.size[ 0 ] > box.size[ 2 ] ? box.size[ 0 ] : box.size[ 2 ] ) : ( box.size[ 1 ] > box.size[ 2 ] ? box.size[ 1 ] : box.size[ 2 ] ) );

    TPolygon polygon, scratch;
    for ( size_t t=0; t+2<indices.size(); t+=3 )
    {
        const SVertex* corners[ 3 ] = { &vertices[ indices[ t ] ], &vertices[ indices[ t + 1 ] ], &vertices[ indices[ t + 2 ] ] };

        // the face normal, on the side of the vertex normals
        Float64 e1[ 3 ], e2[ 3 ];
        for ( UInt32 k=0; k<3; ++k )
        {
            e1[ k ] = (Float64) corners[ 1 ]->position[ k ] - corners[ 0 ]->position[ k ];
            e2[ k ] = (Float64) corners[ 2 ]->position[ k ] - corners[ 0 ]->position[ k ];
        }
        Float64 n[ 3 ] = { e1[ 1 ] * e2[ 2 ] - e1[ 2 ] * e2[ 1 ], e1[ 2 ] * e2[ 0 ] - e1[ 0 ] * e2[ 2 ], e1[ 0 ] * e2[ 1 ] - e1[ 1 ] * e2[ 0 ] };
        const Float64 nLength = ::sqrt( n[ 0 ] * n[ 0 ] + n[ 1 ] * n[ 1 ] + n[ 2 ] * n[ 2 ] );
        if ( !( nLength > 0.0 ) )
            continue;                                   // a triangle without area receives nothing
        for ( UInt32 k=0; k<3; ++k )
            n[ k ] /= nLength;
        Float64 vertexNormal[ 3 ] = { 0.0, 0.0, 0.0 };
        for ( UInt32 c=0; c<3; ++c )
            for ( UInt32 k=0; k<3; ++k )
                vertexNormal[ k ] += corners[ c ]->normal[ k ];
        if ( n[ 0 ] * vertexNormal[ 0 ] + n[ 1 ] * vertexNormal[ 1 ] + n[ 2 ] * vertexNormal[ 2 ] < 0.0 )
            for ( UInt32 k=0; k<3; ++k )
                n[ k ] = -n[ k ];

        // the angle between the surface normal and the direction back to the projector
        const Float64 cosAngle = - ( n[ 0 ] * box.forward[ 0 ] + n[ 1 ] * box.forward[ 1 ] + n[ 2 ] * box.forward[ 2 ] );
        const Float64 fade = AngleFade( (Float32) cosAngle, box.startAngleFade, box.endAngleFade );
        if ( !( fade > 0.0 ) )
            continue;

        polygon.clear();
        for ( UInt32 c=0; c<3; ++c )
        {
            SPolygonVertex pv;
            pv.vertex = *corners[ c ];
            const Float64 rel[ 3 ] = { (Float64) corners[ c ]->position[ 0 ] - box.centre[ 0 ],
                                       (Float64) corners[ c ]->position[ 1 ] - box.centre[ 1 ],
                                       (Float64) corners[ c ]->position[ 2 ] - box.centre[ 2 ] };
            for ( UInt32 a=0; a<3; ++a )
                pv.local[ a ] = rel[ 0 ] * axes[ a ][ 0 ] + rel[ 1 ] * axes[ a ][ 1 ] + rel[ 2 ] * axes[ a ][ 2 ];
            polygon.push_back( pv );
        }

        for ( UInt32 a=0; a<3 && polygon.size() >= 3; ++a )
        {
            ClipAgainstPlane( polygon, a, 1.0, half[ a ], scratch );
            polygon.swap( scratch );
            if ( polygon.size() < 3 )
                break;
            ClipAgainstPlane( polygon, a, -1.0, half[ a ], scratch );
            polygon.swap( scratch );
        }
        if ( polygon.size() < 3 )
            continue;
        Simplify( polygon, epsilon );
        if ( polygon.size() < 3 )
            continue;

        // a triangle fan per polygon
        const UInt32 baseIndex = (UInt32) outVertices.size();
        for ( size_t v=0; v<polygon.size(); ++v )
        {
            SVertex out = polygon[ v ].vertex;
            // v runs down: +up is v = 0
            const Float64 u = polygon[ v ].local[ 0 ] / box.size[ 0 ] + 0.5;
            const Float64 w = 0.5 - polygon[ v ].local[ 1 ] / box.size[ 1 ];
            out.decalUv[ 0 ] = (Float32) ( u * box.uvScale[ 0 ] + box.uvOffset[ 0 ] );
            out.decalUv[ 1 ] = (Float32) ( w * box.uvScale[ 1 ] + box.uvOffset[ 1 ] );
            out.alpha = (Float32) ( fade * box.opacity );
            outVertices.push_back( out );
        }
        for ( size_t v=1; v+1<polygon.size(); ++v )
        {
            outIndices.push_back( baseIndex );
            outIndices.push_back( baseIndex + (UInt32) v );
            outIndices.push_back( baseIndex + (UInt32) v + 1 );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CDecalClipper::AngleFade( Float32 cosAngle, Float32 startAngle, Float32 endAngle )
{GUCEF_TRACE;

    const Float64 c = MATH::Clamp< Float64 >( cosAngle, -1.0, 1.0 );
    const Float64 angle = ::acos( c ) * 180.0 / Pi;
    if ( angle <= startAngle )
        return 1.0f;
    if ( angle >= endAngle )
        return 0.0f;
    return (Float32) ( ( endAngle - angle ) / ( (Float64) endAngle - startAngle ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
