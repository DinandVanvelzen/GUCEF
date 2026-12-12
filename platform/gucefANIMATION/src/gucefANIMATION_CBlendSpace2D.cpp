/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_GEOMETRY_CTCONSTRAINEDDELAUNAY2D_H
#include "gucefGEOMETRY_CTConstrainedDelaunay2D.h"
#define GUCEF_GEOMETRY_CTCONSTRAINEDDELAUNAY2D_H
#endif /* GUCEF_GEOMETRY_CTCONSTRAINEDDELAUNAY2D_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#include "gucefANIMATION_CBlendSpace2D.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Barycentric coordinates slightly below 0 still count as inside, so points on a shared edge find a triangle */
static const Float64 InsideTolerance = 1.0e-7;

/** The angle factor of the polar gradient bands (Johansen) between samples off the origin */
static const Float64 DirectionalAngleFactor = 2.0;

/** The angle factor for a pair with a sample at the origin */
static const Float64 DirectionalOriginAngleFactor = 0.5;

/*-------------------------------------------------------------------------*/

static GUCEF_ANIMATION_REALTIME_CONTEXT Float64
SignedAngle( Float64 ax, Float64 ay, Float64 bx, Float64 by )
{
    return MATH::TFloat64Vector2D::SignedAngle( MATH::TFloat64Vector2D( ax, ay ), MATH::TFloat64Vector2D( bx, by ) ).GetValue();
}

/*-------------------------------------------------------------------------*/

static GUCEF_ANIMATION_REALTIME_CONTEXT Float64
UnsignedAngle( Float64 ax, Float64 ay, Float64 bx, Float64 by )
{
    return fabs( SignedAngle( ax, ay, bx, by ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlendSpace2D::CBlendSpace2D( void )
    : m_coordinates()
    , m_triangles()
    , m_hullEdges()
    , m_line()
    , m_mode( BLENDSPACE2DMODE_TRIANGULATED )
    , m_degenerate( false )
    , m_grid( false )
    , m_gridSampleCount( 0 )
    , m_gridSamples()
    , m_gridWeights()
{GUCEF_TRACE;

    m_lineOrigin[ 0 ] = m_lineOrigin[ 1 ] = 0.0;
    m_lineAxis[ 0 ] = m_lineAxis[ 1 ] = 0.0;
    m_gridDivisions[ 0 ] = m_gridDivisions[ 1 ] = 0;
    m_gridMinimum[ 0 ] = m_gridMinimum[ 1 ] = 0.0f;
    m_gridMaximum[ 0 ] = m_gridMaximum[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CBlendSpace2D::Clear( void )
{GUCEF_TRACE;

    m_coordinates.clear();
    m_triangles.clear();
    m_hullEdges.clear();
    m_line.Clear();
    m_lineOrigin[ 0 ] = m_lineOrigin[ 1 ] = 0.0;
    m_lineAxis[ 0 ] = m_lineAxis[ 1 ] = 0.0;
    m_degenerate = false;
    m_grid = false;
    m_gridSampleCount = 0;
    m_gridDivisions[ 0 ] = m_gridDivisions[ 1 ] = 0;
    m_gridMinimum[ 0 ] = m_gridMinimum[ 1 ] = 0.0f;
    m_gridMaximum[ 0 ] = m_gridMaximum[ 1 ] = 0.0f;
    m_gridSamples.clear();
    m_gridWeights.clear();
}

/*-------------------------------------------------------------------------*/

void
CBlendSpace2D::BuildHullEdges( void )
{GUCEF_TRACE;

    // the directed edges of the counter-clockwise triangles without their reverse
    m_hullEdges.clear();
    GUCEF::set< UInt64 > edges;
    for ( size_t t=0; t<m_triangles.size(); t+=3 )
    {
        for ( UInt32 k=0; k<3; ++k )
            edges.insert( ( static_cast< UInt64 >( m_triangles[ t + k ] ) << 32 ) | m_triangles[ t + ( k + 1 ) % 3 ] );
    }
    for ( size_t t=0; t<m_triangles.size(); t+=3 )
    {
        for ( UInt32 k=0; k<3; ++k )
        {
            const UInt32 a = m_triangles[ t + k ];
            const UInt32 b = m_triangles[ t + ( k + 1 ) % 3 ];
            if ( edges.end() == edges.find( ( static_cast< UInt64 >( b ) << 32 ) | a ) )
            {
                m_hullEdges.push_back( a );
                m_hullEdges.push_back( b );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpace2D::BuildWithTriangles( const Float32* coordinates, UInt32 count, const UInt32* triangles, UInt32 triangleCount )
{GUCEF_TRACE;

    Clear();
    m_mode = BLENDSPACE2DMODE_TRIANGULATED;
    if ( GUCEF_NULL == coordinates || 0 == count || GUCEF_NULL == triangles || 0 == triangleCount )
        return false;
    for ( UInt32 i=0; i<2*count; ++i )
    {
        if ( !( fabsf( coordinates[ i ] ) <= 3.0e38f ) )
            return false;
    }
    m_coordinates.assign( coordinates, coordinates + 2 * count );

    m_triangles.assign( triangles, triangles + 3 * triangleCount );
    for ( UInt32 t=0; t<triangleCount; ++t )
    {
        UInt32* corners = &m_triangles[ 3 * t ];
        if ( corners[ 0 ] >= count || corners[ 1 ] >= count || corners[ 2 ] >= count )
        {
            Clear();
            return false;
        }
        const Float64 ax = coordinates[ 2 * corners[ 0 ] ], ay = coordinates[ 2 * corners[ 0 ] + 1 ];
        const Float64 area2 = ( coordinates[ 2 * corners[ 1 ] ] - ax ) * ( coordinates[ 2 * corners[ 2 ] + 1 ] - ay ) -
                              ( coordinates[ 2 * corners[ 2 ] ] - ax ) * ( coordinates[ 2 * corners[ 1 ] + 1 ] - ay );
        if ( !( fabs( area2 ) * 0.5 > 1.0e-9 ) )
        {
            Clear();
            return false;
        }
        if ( area2 < 0.0 )
        {
            const UInt32 swap = corners[ 1 ];
            corners[ 1 ] = corners[ 2 ];
            corners[ 2 ] = swap;
        }
    }
    BuildHullEdges();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpace2D::BuildGrid( UInt32 sampleCount, const Float32 minimum[ 2 ], const Float32 maximum[ 2 ], const UInt32 divisions[ 2 ], const Int32* elementSamples, const Float32* elementWeights )
{GUCEF_TRACE;

    Clear();
    m_mode = BLENDSPACE2DMODE_TRIANGULATED;
    if ( 0 == sampleCount || GUCEF_NULL == minimum || GUCEF_NULL == maximum || GUCEF_NULL == divisions || GUCEF_NULL == elementSamples || GUCEF_NULL == elementWeights )
        return false;
    for ( UInt32 a=0; a<2; ++a )
    {
        if ( 0 == divisions[ a ] || !( fabsf( minimum[ a ] ) <= 3.0e38f ) || !( fabsf( maximum[ a ] ) <= 3.0e38f ) || !( maximum[ a ] > minimum[ a ] ) )
            return false;
    }
    const UInt64 pointCount = static_cast< UInt64 >( divisions[ 0 ] + 1 ) * ( divisions[ 1 ] + 1 );
    if ( pointCount > 0x1FFFFFFFULL )
        return false;
    for ( UInt64 i=0; i<3*pointCount; ++i )
    {
        if ( elementSamples[ i ] >= 0 && ( (UInt32) elementSamples[ i ] >= sampleCount || !( elementWeights[ i ] >= 0.0f && elementWeights[ i ] <= 3.0e38f ) ) )
            return false;
    }

    m_grid = true;
    m_gridSampleCount = sampleCount;
    for ( UInt32 a=0; a<2; ++a )
    {
        m_gridDivisions[ a ] = divisions[ a ];
        m_gridMinimum[ a ] = minimum[ a ];
        m_gridMaximum[ a ] = maximum[ a ];
    }
    m_gridSamples.assign( elementSamples, elementSamples + 3 * pointCount );
    m_gridWeights.assign( elementWeights, elementWeights + 3 * pointCount );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpace2D::IsGrid( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_grid;
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpace2D::Build( const Float32* coordinates, UInt32 count, TBlendSpace2DMode mode )
{GUCEF_TRACE;

    Clear();
    m_mode = mode;
    if ( GUCEF_NULL == coordinates || 0 == count || mode < 0 || mode >= BLENDSPACE2DMODE_COUNT )
        return false;
    for ( UInt32 i=0; i<2*count; ++i )
    {
        if ( !( fabsf( coordinates[ i ] ) <= 3.0e38f ) )
            return false;
    }
    m_coordinates.assign( coordinates, coordinates + 2 * count );
    if ( BLENDSPACE2DMODE_DIRECTIONAL == mode )
        return true;

    typedef GEOMETRY::CTConstrainedDelaunay2D< Float32 > TDelaunay;
    GUCEF::vector< TDelaunay::TPoint > points;
    points.reserve( count );
    for ( UInt32 i=0; i<count; ++i )
        points.push_back( TDelaunay::TPoint( coordinates[ 2 * i ], coordinates[ 2 * i + 1 ] ) );

    TDelaunay delaunay;
    const GEOMETRY::TDelaunayStatus status = count >= 3 ? delaunay.Build( &points[ 0 ], count ) : GEOMETRY::DELAUNAY_DEGENERATE;
    if ( GEOMETRY::DELAUNAY_OK == status && delaunay.GetTriangleCount() > 0 )
    {
        const TDelaunay::TIndexVector& triangles = delaunay.GetTriangles();
        m_triangles.assign( triangles.begin(), triangles.end() );
        BuildHullEdges();
        return true;
    }
    if ( GEOMETRY::DELAUNAY_OK != status && GEOMETRY::DELAUNAY_DEGENERATE != status )
    {
        Clear();
        return false;
    }

    // fewer than three distinct points or all on one line: a 1D blend space along the line through the two samples
    // farthest apart
    m_degenerate = true;
    UInt32 a = 0;
    Float64 farthest = -1.0;
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float64 dx = static_cast< Float64 >( coordinates[ 2 * i ] ) - coordinates[ 0 ];
        const Float64 dy = static_cast< Float64 >( coordinates[ 2 * i + 1 ] ) - coordinates[ 1 ];
        if ( dx * dx + dy * dy > farthest )
        {
            farthest = dx * dx + dy * dy;
            a = i;
        }
    }
    UInt32 b = a;
    farthest = -1.0;
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float64 dx = static_cast< Float64 >( coordinates[ 2 * i ] ) - coordinates[ 2 * a ];
        const Float64 dy = static_cast< Float64 >( coordinates[ 2 * i + 1 ] ) - coordinates[ 2 * a + 1 ];
        if ( dx * dx + dy * dy > farthest )
        {
            farthest = dx * dx + dy * dy;
            b = i;
        }
    }
    m_lineOrigin[ 0 ] = coordinates[ 2 * a ];
    m_lineOrigin[ 1 ] = coordinates[ 2 * a + 1 ];
    if ( farthest > 0.0 )
    {
        m_lineAxis[ 0 ] = ( static_cast< Float64 >( coordinates[ 2 * b ] ) - m_lineOrigin[ 0 ] ) / farthest;
        m_lineAxis[ 1 ] = ( static_cast< Float64 >( coordinates[ 2 * b + 1 ] ) - m_lineOrigin[ 1 ] ) / farthest;
    }
    TFloat32Vector positions( count, 0.0f );
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float64 dx = static_cast< Float64 >( coordinates[ 2 * i ] ) - m_lineOrigin[ 0 ];
        const Float64 dy = static_cast< Float64 >( coordinates[ 2 * i + 1 ] ) - m_lineOrigin[ 1 ];
        positions[ i ] = static_cast< Float32 >( dx * m_lineAxis[ 0 ] + dy * m_lineAxis[ 1 ] );
    }
    if ( !m_line.Build( &positions[ 0 ], count ) )
    {
        Clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpace2D::GetSampleCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_grid ? m_gridSampleCount : static_cast< UInt32 >( m_coordinates.size() / 2 );
}

/*-------------------------------------------------------------------------*/

TBlendSpace2DMode
CBlendSpace2D::GetMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_mode;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendSpace2D::GetX( UInt32 sample ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_grid )
        return m_gridMinimum[ 0 ];
    GUCEF_ANIMATION_ASSERT( 2 * sample < m_coordinates.size() );
    return m_coordinates[ 2 * sample ];
}

/*-------------------------------------------------------------------------*/

Float32
CBlendSpace2D::GetY( UInt32 sample ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_grid )
        return m_gridMinimum[ 1 ];
    GUCEF_ANIMATION_ASSERT( 2 * sample + 1 < m_coordinates.size() );
    return m_coordinates[ 2 * sample + 1 ];
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpace2D::IsDegenerate( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_degenerate;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpace2D::GetTriangleCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_triangles.size() / 3 );
}

/*-------------------------------------------------------------------------*/

const UInt32*
CBlendSpace2D::GetTriangles( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_triangles.empty() ? GUCEF_NULL : &m_triangles[ 0 ];
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpace2D::GetMaximumActiveSamples( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = GetSampleCount();
    UInt32 most = count;
    if ( m_grid )
        most = count;
    else if ( BLENDSPACE2DMODE_TRIANGULATED == m_mode )
        most = m_degenerate ? 2 : 3;
    return most < count ? most : count;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpace2D::ComputeWeights( Float32 x, Float32 y, Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = GetSampleCount();
    if ( 0 == count || GUCEF_NULL == weights )
        return 0;
    for ( UInt32 i=0; i<count; ++i )
        weights[ i ] = 0.0f;
    const Float64 px = x == x ? static_cast< Float64 >( x ) : 0.0;
    const Float64 py = y == y ? static_cast< Float64 >( y ) : 0.0;

    if ( m_grid )
        return ComputeGridWeights( px, py, weights );
    if ( BLENDSPACE2DMODE_DIRECTIONAL == m_mode )
        return ComputeDirectionalWeights( px, py, weights );
    if ( m_degenerate )
    {
        const Float64 along = ( px - m_lineOrigin[ 0 ] ) * m_lineAxis[ 0 ] + ( py - m_lineOrigin[ 1 ] ) * m_lineAxis[ 1 ];
        return m_line.ComputeWeights( static_cast< Float32 >( along ), weights );
    }
    return ComputeTriangulatedWeights( px, py, weights );
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpace2D::ComputeGridWeights( Float64 px, Float64 py, Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // the cell that holds the position, and the place inside it; outside the range the nearest cell edge
    UInt32 cell[ 2 ];
    Float64 t[ 2 ];
    const Float64 position[ 2 ] = { px, py };
    for ( UInt32 a=0; a<2; ++a )
    {
        const Float64 low = m_gridMinimum[ a ];
        const Float64 high = m_gridMaximum[ a ];
        Float64 u = ( position[ a ] - low ) / ( high - low ) * static_cast< Float64 >( m_gridDivisions[ a ] );
        u = u < 0.0 ? 0.0 : ( u > static_cast< Float64 >( m_gridDivisions[ a ] ) ? static_cast< Float64 >( m_gridDivisions[ a ] ) : u );
        cell[ a ] = static_cast< UInt32 >( u );
        if ( cell[ a ] > m_gridDivisions[ a ] - 1 )
            cell[ a ] = m_gridDivisions[ a ] - 1;
        t[ a ] = u - static_cast< Float64 >( cell[ a ] );
    }

    const UInt32 stride = m_gridDivisions[ 0 ] + 1;
    for ( UInt32 corner=0; corner<4; ++corner )
    {
        const UInt32 dx = corner & 1;
        const UInt32 dy = corner >> 1;
        const Float64 cornerWeight = ( dx ? t[ 0 ] : 1.0 - t[ 0 ] ) * ( dy ? t[ 1 ] : 1.0 - t[ 1 ] );
        if ( !( cornerWeight > 0.0 ) )
            continue;
        const UInt32 base = 3 * ( ( cell[ 0 ] + dx ) + ( cell[ 1 ] + dy ) * stride );
        for ( UInt32 e=0; e<3; ++e )
        {
            if ( m_gridSamples[ base + e ] >= 0 )
                weights[ m_gridSamples[ base + e ] ] += static_cast< Float32 >( cornerWeight * m_gridWeights[ base + e ] );
        }
    }

    Float32 sum = 0.0f;
    for ( UInt32 i=0; i<m_gridSampleCount; ++i )
        sum += weights[ i ];
    if ( !( sum > 0.0f ) )
        return 0;
    UInt32 active = 0;
    for ( UInt32 i=0; i<m_gridSampleCount; ++i )
    {
        weights[ i ] /= sum;
        if ( weights[ i ] > 0.0f )
            ++active;
    }
    return active;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpace2D::ComputeTriangulatedWeights( Float64 px, Float64 py, Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32* c = &m_coordinates[ 0 ];
    const size_t triangleValues = m_triangles.size();
    for ( size_t t=0; t<triangleValues; t+=3 )
    {
        const UInt32 ia = m_triangles[ t ];
        const UInt32 ib = m_triangles[ t + 1 ];
        const UInt32 ic = m_triangles[ t + 2 ];
        const Float64 ax = c[ 2 * ia ], ay = c[ 2 * ia + 1 ];
        const Float64 v0x = c[ 2 * ib ] - ax, v0y = c[ 2 * ib + 1 ] - ay;
        const Float64 v1x = c[ 2 * ic ] - ax, v1y = c[ 2 * ic + 1 ] - ay;
        const Float64 v2x = px - ax, v2y = py - ay;
        const Float64 denominator = v0x * v1y - v1x * v0y;
        if ( !( denominator > 0.0 ) )
            continue;
        Float64 wb = ( v2x * v1y - v1x * v2y ) / denominator;
        Float64 wc = ( v0x * v2y - v2x * v0y ) / denominator;
        Float64 wa = 1.0 - wb - wc;
        if ( wa < -InsideTolerance || wb < -InsideTolerance || wc < -InsideTolerance )
            continue;

        // on an edge within the tolerance: the slightly negative weight becomes 0
        wa = wa > 0.0 ? wa : 0.0;
        wb = wb > 0.0 ? wb : 0.0;
        wc = wc > 0.0 ? wc : 0.0;
        const Float64 sum = wa + wb + wc;
        weights[ ia ] = static_cast< Float32 >( wa / sum );
        weights[ ib ] = static_cast< Float32 >( wb / sum );
        weights[ ic ] = static_cast< Float32 >( wc / sum );
        return ( wa > 0.0 ? 1 : 0 ) + ( wb > 0.0 ? 1 : 0 ) + ( wc > 0.0 ? 1 : 0 );
    }

    // outside the hull: the closest point on a hull edge
    Float64 best = -1.0;
    UInt32 bestA = 0;
    UInt32 bestB = 0;
    Float64 bestT = 0.0;
    const size_t edgeValues = m_hullEdges.size();
    for ( size_t e=0; e<edgeValues; e+=2 )
    {
        const UInt32 ia = m_hullEdges[ e ];
        const UInt32 ib = m_hullEdges[ e + 1 ];
        const Float64 ax = c[ 2 * ia ], ay = c[ 2 * ia + 1 ];
        const Float64 dx = c[ 2 * ib ] - ax, dy = c[ 2 * ib + 1 ] - ay;
        const Float64 length2 = dx * dx + dy * dy;
        Float64 t = length2 > 0.0 ? ( ( px - ax ) * dx + ( py - ay ) * dy ) / length2 : 0.0;
        t = t < 0.0 ? 0.0 : ( t > 1.0 ? 1.0 : t );
        const Float64 ex = ax + t * dx - px;
        const Float64 ey = ay + t * dy - py;
        const Float64 distance2 = ex * ex + ey * ey;
        if ( best < 0.0 || distance2 < best )
        {
            best = distance2;
            bestA = ia;
            bestB = ib;
            bestT = t;
        }
    }
    if ( best < 0.0 )
    {
        weights[ 0 ] = 1.0f;
        return 1;
    }
    if ( bestT <= 0.0 )
    {
        weights[ bestA ] = 1.0f;
        return 1;
    }
    if ( bestT >= 1.0 )
    {
        weights[ bestB ] = 1.0f;
        return 1;
    }
    weights[ bestA ] = static_cast< Float32 >( 1.0 - bestT );
    weights[ bestB ] = static_cast< Float32 >( bestT );
    return 2;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpace2D::ComputeDirectionalWeights( Float64 px, Float64 py, Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32* c = &m_coordinates[ 0 ];
    const UInt32 count = GetSampleCount();
    const Float64 pMagnitude = MATH::TFloat64Vector2D( px, py ).GetLength();
    Float64 total = 0.0;
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float64 ix = c[ 2 * i ], iy = c[ 2 * i + 1 ];
        const Float64 iMagnitude = MATH::TFloat64Vector2D( ix, iy ).GetLength();
        Float64 influence = 1.0;
        for ( UInt32 j=0; j<count && influence > 0.0; ++j )
        {
            if ( j == i )
                continue;
            const Float64 jx = c[ 2 * j ], jy = c[ 2 * j + 1 ];
            const Float64 jMagnitude = MATH::TFloat64Vector2D( jx, jy ).GetLength();
            const Float64 meanMagnitude = 0.5 * ( iMagnitude + jMagnitude );
            if ( !( meanMagnitude > 0.0 ) )
                continue;

            // the polar coordinates of j and of the position relative to i: magnitude difference, angle
            Float64 ijAngle = 0.0;
            Float64 ipAngle = 0.0;
            Float64 factor = DirectionalAngleFactor;
            if ( 0.0 == iMagnitude )
            {
                // i at the origin: taken to lie in the direction of the position
                ijAngle = pMagnitude > 0.0 ? UnsignedAngle( px, py, jx, jy ) : 0.0;
                ipAngle = 0.0;
                factor = DirectionalOriginAngleFactor;
            }
            else
            if ( 0.0 == jMagnitude )
            {
                // j at the origin: taken to lie in the direction of the position
                ijAngle = pMagnitude > 0.0 ? UnsignedAngle( ix, iy, px, py ) : 0.0;
                ipAngle = ijAngle;
                factor = DirectionalOriginAngleFactor;
            }
            else
            {
                ijAngle = SignedAngle( ix, iy, jx, jy );
                ipAngle = pMagnitude > 0.0 ? SignedAngle( ix, iy, px, py ) : ijAngle;
            }
            const Float64 ijRadial = ( jMagnitude - iMagnitude ) / meanMagnitude;
            const Float64 ijAngular = ijAngle * factor;
            const Float64 ipRadial = ( pMagnitude - iMagnitude ) / meanMagnitude;
            const Float64 ipAngular = ipAngle * factor;
            const Float64 length2 = ijRadial * ijRadial + ijAngular * ijAngular;
            if ( !( length2 > 0.0 ) )
                continue;
            const Float64 h = 1.0 - ( ipRadial * ijRadial + ipAngular * ijAngular ) / length2;
            if ( h < influence )
                influence = h;
        }
        influence = influence > 0.0 ? influence : 0.0;
        weights[ i ] = static_cast< Float32 >( influence );
        total += influence;
    }

    if ( !( total > 0.0 ) )
    {
        // cannot happen for distinct samples; the nearest sample then takes the weight
        Float64 best = -1.0;
        UInt32 nearest = 0;
        for ( UInt32 i=0; i<count; ++i )
        {
            const Float64 dx = c[ 2 * i ] - px, dy = c[ 2 * i + 1 ] - py;
            if ( best < 0.0 || dx * dx + dy * dy < best )
            {
                best = dx * dx + dy * dy;
                nearest = i;
            }
        }
        weights[ nearest ] = 1.0f;
        return 1;
    }

    UInt32 active = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        weights[ i ] = static_cast< Float32 >( weights[ i ] / total );
        if ( weights[ i ] > 0.0f )
            ++active;
    }
    return active;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
