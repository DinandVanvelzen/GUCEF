/*
 *  pluginglueOGRE: Samples a light probe field of the baked lighting at a position on the CPU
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

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTMATRIX3D_H
#include "gucefMATH_CTMatrix3D.h"
#define GUCEF_MATH_CTMATRIX3D_H
#endif /* GUCEF_MATH_CTMATRIX3D_H ? */

#ifndef GUCEF_MATH_PACKINGFUNCTIONS_H
#include "gucefMATH_PackingFunctions.h"
#define GUCEF_MATH_PACKINGFUNCTIONS_H
#endif /* GUCEF_MATH_PACKINGFUNCTIONS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#include "pluginglueOGRE_CLightProbeSampler.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::CTVector3D< Float64 > TVector;
typedef MATH::CTMatrix3D< Float64 > TMatrix;
typedef CBakedLightingData TData;

/** The weight below 0 that still counts as inside a cell */
const Float64 InsideTolerance = 1e-6;

/** The normalisation of the orthonormal basis functions in the order of CSphericalHarmonicsL2 */
const Float64 BasisNormalisation[ 9 ] = { 0.282095, 0.488603, 0.488603, 0.488603, 1.092548, 1.092548, 0.315392, 1.092548, 0.546274 };

/** The cosine lobe factors A_l / pi per coefficient */
const Float64 CosineLobe[ 9 ] = { 1.0, 2.0 / 3.0, 2.0 / 3.0, 2.0 / 3.0, 0.25, 0.25, 0.25, 0.25, 0.25 };

/** The signs of the basis functions of SHBasisFunction3 of Unreal against the orthonormal basis */
const Float64 UnrealSigns[ 9 ] = { 1.0, -1.0, 1.0, -1.0, 1.0, -1.0, 1.0, -1.0, 1.0 };

/** The denormalisation of the coefficients 1 ... 8 of a volumetric lightmap texel (VolumetricLightmapShared.ush) */
const Float64 BrickDenormalisation[ 8 ] = { 0.488603 / 0.282095, 0.488603 / 0.282095, 0.488603 / 0.282095, 1.092548 / 0.282095,
                                            1.092548 / 0.282095, 4.0 * 0.315392 / 0.282095, 1.092548 / 0.282095, 2.0 * 0.546274 / 0.282095 };

TVector
ToVector( const Float32* v )
{
    return TVector( v[ 0 ], v[ 1 ], v[ 2 ] );
}

/*-------------------------------------------------------------------------*/

TVector
ToVector( const Float64* v )
{
    return TVector( v[ 0 ], v[ 1 ], v[ 2 ] );
}

/*-------------------------------------------------------------------------*/

/** Adds 'weight' times 'source' to 'sum' */
void
AddWeighted( MATH::CSphericalHarmonicsL2& sum, const MATH::CSphericalHarmonicsL2& source, Float64 weight )
{
    for ( UInt32 i=0; i<MATH::CSphericalHarmonicsL2::CoefficientCount; ++i )
        sum.coefficients[ i ] += (Float32) ( source.coefficients[ i ] * weight );
}

/*-------------------------------------------------------------------------*/

/** The barycentric weights of 'p' in the triangle a, b, c (in its plane); false for a triangle without area */
bool
TriangleWeights( const TVector& a, const TVector& b, const TVector& c, const TVector& p, Float64 weights[ 3 ] )
{
    const TVector n = ( b - a ).Cross( c - a );
    const Float64 area = n.Dot( n );
    if ( area <= 1e-24 )
        return false;
    weights[ 0 ] = ( b - p ).Cross( c - p ).Dot( n ) / area;
    weights[ 1 ] = ( c - p ).Cross( a - p ).Dot( n ) / area;
    weights[ 2 ] = 1.0 - weights[ 0 ] - weights[ 1 ];
    return true;
}

/*-------------------------------------------------------------------------*/

/** The value of a + b t + c t^2 + d t^3 */
Float64
Cubic( const Float64 k[ 4 ], Float64 t )
{
    return ( ( k[ 3 ] * t + k[ 2 ] ) * t + k[ 1 ] ) * t + k[ 0 ];
}

/*-------------------------------------------------------------------------*/

/** The root of the cubic in [ lo, hi ] where it changes sign, by bisection */
Float64
CubicRoot( const Float64 k[ 4 ], Float64 lo, Float64 hi )
{
    Float64 fLo = Cubic( k, lo );
    for ( UInt32 i=0; i<80; ++i )
    {
        const Float64 mid = 0.5 * ( lo + hi );
        const Float64 fMid = Cubic( k, mid );
        if ( ( fLo <= 0.0 ) == ( fMid <= 0.0 ) )
        {
            lo = mid;
            fLo = fMid;
        }
        else
            hi = mid;
    }
    return 0.5 * ( lo + hi );
}

/*-------------------------------------------------------------------------*/

/** The real roots t >= 0 of the cubic in ascending order; at most 3 */
UInt32
NonNegativeCubicRoots( const Float64 k[ 4 ], Float64 roots[ 3 ] )
{
    // the largest coefficient bounds the roots (Cauchy); the turning points split the range in monotone parts
    UInt32 degree = 3;
    while ( degree > 0 && fabs( k[ degree ] ) <= 1e-14 * ( fabs( k[ 0 ] ) + fabs( k[ 1 ] ) + fabs( k[ 2 ] ) + fabs( k[ 3 ] ) ) )
        --degree;
    if ( 0 == degree )
        return 0;
    Float64 bound = 0.0;
    for ( UInt32 i=0; i<degree; ++i )
        bound = fabs( k[ i ] / k[ degree ] ) > bound ? fabs( k[ i ] / k[ degree ] ) : bound;
    bound += 1.0;

    Float64 points[ 4 ];
    UInt32 pointCount = 0;
    points[ pointCount++ ] = 0.0;
    if ( 3 == degree )
    {
        // 3 d t^2 + 2 c t + b = 0
        const Float64 a2 = 3.0 * k[ 3 ];
        const Float64 a1 = 2.0 * k[ 2 ];
        const Float64 a0 = k[ 1 ];
        const Float64 discriminant = a1 * a1 - 4.0 * a2 * a0;
        if ( discriminant > 0.0 )
        {
            const Float64 s = sqrt( discriminant );
            Float64 t0 = ( -a1 - s ) / ( 2.0 * a2 );
            Float64 t1 = ( -a1 + s ) / ( 2.0 * a2 );
            if ( t0 > t1 )
            {
                const Float64 swap = t0;
                t0 = t1;
                t1 = swap;
            }
            if ( t0 > 0.0 && t0 < bound )
                points[ pointCount++ ] = t0;
            if ( t1 > 0.0 && t1 < bound )
                points[ pointCount++ ] = t1;
        }
    }
    else
    if ( 2 == degree )
    {
        const Float64 t = -k[ 1 ] / ( 2.0 * k[ 2 ] );
        if ( t > 0.0 && t < bound )
            points[ pointCount++ ] = t;
    }
    points[ pointCount++ ] = bound;

    UInt32 rootCount = 0;
    if ( 0.0 == Cubic( k, 0.0 ) )
        roots[ rootCount++ ] = 0.0;
    for ( UInt32 i=0; i+1<pointCount && rootCount<3; ++i )
    {
        const Float64 fLo = Cubic( k, points[ i ] );
        const Float64 fHi = Cubic( k, points[ i + 1 ] );
        if ( 0.0 == fHi )
            roots[ rootCount++ ] = points[ i + 1 ];
        else
        if ( 0.0 != fLo && ( fLo < 0.0 ) != ( fHi < 0.0 ) )
            roots[ rootCount++ ] = CubicRoot( k, points[ i ], points[ i + 1 ] );
    }
    return rootCount;
}

/*-------------------------------------------------------------------------*/

Int32
ClampIndex( Int32 value, Int32 count )
{
    return value < 0 ? 0 : ( value >= count ? count - 1 : value );
}

}  /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLightProbeSampler::CLightProbeSampler( void )
    : m_field()
    , m_probes()
    , m_cellInverses()
    , m_isReady( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLightProbeSampler::ToSceneRadiance( CBakedLightingData::EShEncoding encoding, const Float32 coefficients[ 27 ], const Float32 basis[ 9 ],
                                     MATH::CSphericalHarmonicsL2& radiance )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        for ( UInt32 i=0; i<9; ++i )
        {
            Float64 value = coefficients[ c * 9 + i ];
            switch ( encoding )
            {
                case TData::SHENCODING_IRRADIANCE_POLYNOMIAL: value /= CosineLobe[ i ] * BasisNormalisation[ i ]; break;
                case TData::SHENCODING_UNREAL: value *= UnrealSigns[ i ]; break;
                default: break;
            }
            radiance.coefficients[ c * 9 + i ] = (Float32) value;
        }
    const Float32 ( &rowMajor )[ 9 ] = *reinterpret_cast< const Float32 ( * )[ 9 ] >( basis );
    radiance.ChangeBasis( rowMajor );
}

/*-------------------------------------------------------------------------*/

bool
CLightProbeSampler::SetField( const CBakedLightingData::CProbeField& field, CORE::CString& problem )
{GUCEF_TRACE;

    m_isReady = false;
    m_probes.clear();
    m_cellInverses.clear();
    if ( !field.Validate( problem ) )
        return false;
    m_field = field;

    if ( TData::BLOCKKIND_BRICKS != field.kind )
    {
        const UInt32 count = field.GetProbeCount();
        m_probes.resize( count );
        for ( UInt32 p=0; p<count; ++p )
            ToSceneRadiance( field.shEncoding, &field.sh[ p * 27 ], field.basis, m_probes[ p ] );
    }

    if ( TData::BLOCKKIND_TETRAHEDRA == field.kind )
    {
        const size_t cellCount = field.cells.size() / 8;
        m_cellInverses.resize( cellCount * 9, 0.0 );
        for ( size_t c=0; c<cellCount; ++c )
        {
            const Int32* cell = &field.cells[ c * 8 ];
            if ( cell[ 3 ] < 0 )
                continue;
            const TVector p3 = ToVector( &field.positions[ cell[ 3 ] * 3 ] );
            const TMatrix edges = TMatrix::FromColumns( ToVector( &field.positions[ cell[ 0 ] * 3 ] ) - p3,
                                                        ToVector( &field.positions[ cell[ 1 ] * 3 ] ) - p3,
                                                        ToVector( &field.positions[ cell[ 2 ] * 3 ] ) - p3 );
            TMatrix inverse;
            if ( !edges.TryInverse( inverse, 1e-18 ) )
            {
                problem = "cell " + CORE::ToString( (UInt32) c ) + " of the tetrahedra has no volume";
                m_probes.clear();
                m_cellInverses.clear();
                return false;
            }
            inverse.ToRowMajor( &m_cellInverses[ c * 9 ] );
        }
    }
    m_isReady = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightProbeSampler::IsReady( void ) const
{GUCEF_TRACE;

    return m_isReady;
}

/*-------------------------------------------------------------------------*/

CBakedLightingData::EBlockKind
CLightProbeSampler::GetKind( void ) const
{GUCEF_TRACE;

    return m_field.kind;
}

/*-------------------------------------------------------------------------*/

bool
CLightProbeSampler::GetProbe( UInt32 index, MATH::CSphericalHarmonicsL2& radiance ) const
{GUCEF_TRACE;

    if ( index >= m_probes.size() )
        return false;
    radiance = m_probes[ index ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightProbeSampler::GetCellWeights( Int32 cell, const Float64 p[ 3 ], Float64 weights[ 4 ], Int32& worstVertex ) const
{GUCEF_TRACE;

    const Int32* indices = &m_field.cells[ cell * 8 ];
    if ( indices[ 3 ] < 0 )
    {
        weights[ 3 ] = 0.0;
        if ( !GetOuterCellWeights( cell, p, weights ) )
        {
            // the position is on the inner side of the hull face: the neighbour across it holds it
            worstVertex = 3;
            return false;
        }
        worstVertex = 0;
        for ( UInt32 v=1; v<3; ++v )
            if ( weights[ v ] < weights[ worstVertex ] )
                worstVertex = (Int32) v;
        return weights[ worstVertex ] >= -InsideTolerance;
    }

    const Float64* m = &m_cellInverses[ cell * 9 ];
    const TVector d = ToVector( p ) - ToVector( &m_field.positions[ indices[ 3 ] * 3 ] );
    weights[ 0 ] = m[ 0 ] * d.x + m[ 1 ] * d.y + m[ 2 ] * d.z;
    weights[ 1 ] = m[ 3 ] * d.x + m[ 4 ] * d.y + m[ 5 ] * d.z;
    weights[ 2 ] = m[ 6 ] * d.x + m[ 7 ] * d.y + m[ 8 ] * d.z;
    weights[ 3 ] = 1.0 - weights[ 0 ] - weights[ 1 ] - weights[ 2 ];
    worstVertex = 0;
    for ( UInt32 v=1; v<4; ++v )
        if ( weights[ v ] < weights[ worstVertex ] )
            worstVertex = (Int32) v;
    return weights[ worstVertex ] >= -InsideTolerance;
}

/*-------------------------------------------------------------------------*/

bool
CLightProbeSampler::GetOuterCellWeights( Int32 cell, const Float64 p[ 3 ], Float64 weights[ 3 ] ) const
{GUCEF_TRACE;

    // the triangle Q_i( t ) = P_i + t R_i holds p where det( Q1 - Q0, Q2 - Q0, p - Q0 ) = 0: a cubic in t
    const Int32* indices = &m_field.cells[ cell * 8 ];
    TVector points[ 3 ];
    TVector rays[ 3 ];
    for ( UInt32 v=0; v<3; ++v )
    {
        points[ v ] = ToVector( &m_field.positions[ indices[ v ] * 3 ] );
        rays[ v ] = ToVector( &m_field.hullRays[ indices[ v ] * 3 ] );
    }
    const TVector position = ToVector( p );
    Float64 samples[ 4 ];
    for ( UInt32 s=0; s<4; ++s )
    {
        const Float64 t = (Float64) s;
        const TVector q0 = points[ 0 ] + rays[ 0 ] * t;
        const TVector q1 = points[ 1 ] + rays[ 1 ] * t;
        const TVector q2 = points[ 2 ] + rays[ 2 ] * t;
        samples[ s ] = ( q1 - q0 ).Cross( q2 - q0 ).Dot( position - q0 );
    }
    // the cubic through f( 0 ), f( 1 ), f( 2 ), f( 3 ) by its finite differences
    const Float64 d1 = samples[ 1 ] - samples[ 0 ];
    const Float64 d2 = samples[ 2 ] - 2.0 * samples[ 1 ] + samples[ 0 ];
    const Float64 d3 = samples[ 3 ] - 3.0 * samples[ 2 ] + 3.0 * samples[ 1 ] - samples[ 0 ];
    const Float64 k[ 4 ] = { samples[ 0 ], d1 - d2 / 2.0 + d3 / 3.0, d2 / 2.0 - d3 / 2.0, d3 / 6.0 };

    Float64 roots[ 3 ];
    const UInt32 rootCount = NonNegativeCubicRoots( k, roots );
    for ( UInt32 r=0; r<rootCount; ++r )
    {
        const Float64 t = roots[ r ];
        if ( TriangleWeights( points[ 0 ] + rays[ 0 ] * t, points[ 1 ] + rays[ 1 ] * t, points[ 2 ] + rays[ 2 ] * t, position, weights ) &&
             weights[ 0 ] >= -InsideTolerance && weights[ 1 ] >= -InsideTolerance && weights[ 2 ] >= -InsideTolerance )
            return true;
    }
    if ( rootCount > 0 )
        return TriangleWeights( points[ 0 ] + rays[ 0 ] * roots[ 0 ], points[ 1 ] + rays[ 1 ] * roots[ 0 ],
                                points[ 2 ] + rays[ 2 ] * roots[ 0 ], position, weights );
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CLightProbeSampler::GetNearestProbe( const Float64 p[ 3 ] ) const
{GUCEF_TRACE;

    UInt32 nearest = 0;
    Float64 nearestDistance = -1.0;
    const UInt32 count = (UInt32) ( m_field.positions.size() / 3 );
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float64 distance = ( ToVector( &m_field.positions[ i * 3 ] ) - ToVector( p ) ).GetSquaredLength();
        if ( nearestDistance < 0.0 || distance < nearestDistance )
        {
            nearest = i;
            nearestDistance = distance;
        }
    }
    return nearest;
}

/*-------------------------------------------------------------------------*/

bool
CLightProbeSampler::FindTetrahedronWeights( const Float64 p[ 3 ], Int32& cell, Int32 probes[ 4 ], Float64 weights[ 4 ] ) const
{GUCEF_TRACE;

    const Int32 cellCount = (Int32) ( m_field.cells.size() / 8 );
    Int32 current = cell >= 0 && cell < cellCount ? cell : 0;
    bool isFound = false;

    // the walk: to the neighbour opposite the vertex with the most negative weight
    for ( Int32 step=0; step<=cellCount && !isFound; ++step )
    {
        Int32 worst = 0;
        if ( GetCellWeights( current, p, weights, worst ) )
        {
            isFound = true;
            break;
        }
        const Int32 next = m_field.cells[ current * 8 + 4 + worst ];
        if ( next < 0 || next >= cellCount )
            break;
        current = next;
    }

    // the search of all cells, inner cells first
    for ( UInt32 pass=0; pass<2 && !isFound; ++pass )
        for ( Int32 c=0; c<cellCount && !isFound; ++c )
        {
            const bool isOuter = m_field.cells[ c * 8 + 3 ] < 0;
            if ( isOuter != ( 1 == pass ) )
                continue;
            Int32 worst = 0;
            if ( GetCellWeights( c, p, weights, worst ) )
            {
                current = c;
                isFound = true;
            }
        }

    if ( !isFound )
        return false;
    cell = current;
    for ( UInt32 v=0; v<4; ++v )
        probes[ v ] = m_field.cells[ current * 8 + v ];
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CLightProbeSampler::GetWeights( const Float32 position[ 3 ], Int32& cellHint, Int32 probes[ 4 ], Float32 weights[ 4 ] ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
    {
        probes[ i ] = -1;
        weights[ i ] = 0.0f;
    }
    if ( !m_isReady )
        return 0;
    const Float64 p[ 3 ] = { position[ 0 ], position[ 1 ], position[ 2 ] };

    if ( TData::BLOCKKIND_TETRAHEDRA == m_field.kind )
    {
        Float64 w[ 4 ];
        Int32 found[ 4 ];
        if ( !FindTetrahedronWeights( p, cellHint, found, w ) )
        {
            probes[ 0 ] = (Int32) GetNearestProbe( p );
            weights[ 0 ] = 1.0f;
            return 1;
        }
        UInt32 count = 0;
        for ( UInt32 v=0; v<4; ++v )
            if ( found[ v ] >= 0 )
            {
                probes[ count ] = found[ v ];
                weights[ count ] = (Float32) w[ v ];
                ++count;
            }
        return count;
    }

    if ( TData::BLOCKKIND_SAMPLES == m_field.kind )
    {
        const UInt32 count = (UInt32) m_probes.size();
        Float64 total = 0.0;
        Float64 best[ 4 ] = { 0.0, 0.0, 0.0, 0.0 };
        for ( UInt32 s=0; s<count; ++s )
        {
            const Float64 distance = ( ToVector( &m_field.positions[ s * 3 ] ) - ToVector( p ) ).GetLength();
            if ( distance >= m_field.radii[ s ] )
                continue;
            if ( distance <= 1e-9 )
            {
                for ( UInt32 i=0; i<4; ++i )
                {
                    probes[ i ] = -1;
                    weights[ i ] = 0.0f;
                }
                probes[ 0 ] = (Int32) s;
                weights[ 0 ] = 1.0f;
                return 1;
            }
            const Float64 weight = 1.0 / distance;
            total += weight;
            // keep the 4 heaviest
            for ( UInt32 i=0; i<4; ++i )
                if ( weight > best[ i ] )
                {
                    for ( UInt32 j=3; j>i; --j )
                    {
                        best[ j ] = best[ j - 1 ];
                        probes[ j ] = probes[ j - 1 ];
                    }
                    best[ i ] = weight;
                    probes[ i ] = (Int32) s;
                    break;
                }
        }
        if ( total <= 0.0 )
        {
            probes[ 0 ] = (Int32) GetNearestProbe( p );
            weights[ 0 ] = 1.0f;
            return 1;
        }
        UInt32 n = 0;
        for ( UInt32 i=0; i<4; ++i )
            if ( probes[ i ] >= 0 )
            {
                weights[ i ] = (Float32) ( best[ i ] / total );
                ++n;
            }
        return n;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

void
CLightProbeSampler::SampleSamples( const Float32 position[ 3 ], MATH::CSphericalHarmonicsL2& radiance ) const
{GUCEF_TRACE;

    const Float64 p[ 3 ] = { position[ 0 ], position[ 1 ], position[ 2 ] };
    const UInt32 count = (UInt32) m_probes.size();
    Float64 total = 0.0;
    for ( UInt32 s=0; s<count; ++s )
    {
        const Float64 distance = ( ToVector( &m_field.positions[ s * 3 ] ) - ToVector( p ) ).GetLength();
        if ( distance >= m_field.radii[ s ] )
            continue;
        if ( distance <= 1e-9 )
        {
            radiance = m_probes[ s ];
            return;
        }
        total += 1.0 / distance;
    }
    if ( total <= 0.0 )
    {
        radiance = m_probes[ GetNearestProbe( p ) ];
        return;
    }
    for ( UInt32 s=0; s<count; ++s )
    {
        const Float64 distance = ( ToVector( &m_field.positions[ s * 3 ] ) - ToVector( p ) ).GetLength();
        if ( distance < m_field.radii[ s ] )
            AddWeighted( radiance, m_probes[ s ], ( 1.0 / distance ) / total );
    }
}

/*-------------------------------------------------------------------------*/

void
CLightProbeSampler::SampleGrid( const Float32 position[ 3 ], MATH::CSphericalHarmonicsL2& radiance ) const
{GUCEF_TRACE;

    Int32 base[ 3 ];
    Float64 fraction[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
    {
        const Int32 dims = m_field.gridDims[ a ];
        const Float64 extent = (Float64) m_field.boundsMax[ a ] - (Float64) m_field.boundsMin[ a ];
        Float64 coordinate = 0.0;
        if ( dims > 1 && extent > 0.0 )
            coordinate = MATH::Clamp( ( (Float64) position[ a ] - m_field.boundsMin[ a ] ) / extent, 0.0, 1.0 ) * ( dims - 1 );
        base[ a ] = ClampIndex( (Int32) floor( coordinate ), dims > 1 ? dims - 1 : 1 );
        fraction[ a ] = dims > 1 ? coordinate - base[ a ] : 0.0;
    }
    for ( UInt32 corner=0; corner<8; ++corner )
    {
        Float64 weight = 1.0;
        Int32 index[ 3 ];
        for ( UInt32 a=0; a<3; ++a )
        {
            const bool isUpper = 0 != ( corner & ( 1u << a ) );
            weight *= isUpper ? fraction[ a ] : 1.0 - fraction[ a ];
            index[ a ] = ClampIndex( base[ a ] + ( isUpper ? 1 : 0 ), m_field.gridDims[ a ] );
        }
        if ( weight <= 0.0 )
            continue;
        const UInt32 probe = (UInt32) ( index[ 0 ] + m_field.gridDims[ 0 ] * ( index[ 1 ] + m_field.gridDims[ 1 ] * index[ 2 ] ) );
        AddWeighted( radiance, m_probes[ probe ], weight );
    }
}

/*-------------------------------------------------------------------------*/

void
CLightProbeSampler::FetchBrickTexel( Int32 x, Int32 y, Int32 z, Float32 values[ 27 ] ) const
{GUCEF_TRACE;

    const Int32* dims = m_field.brickDataDims;
    const UInt32 texel = (UInt32) ( ClampIndex( x, dims[ 0 ] ) + dims[ 0 ] * ( ClampIndex( y, dims[ 1 ] ) + dims[ 1 ] * ClampIndex( z, dims[ 2 ] ) ) );
    const UInt8* ambient = static_cast< const UInt8* >( m_field.layers[ TData::VOLUMELAYER_AMBIENT ].GetConstBufferPtr() ) + texel * 4;
    const UInt32 word = (UInt32) ambient[ 0 ] | ( (UInt32) ambient[ 1 ] << 8 ) | ( (UInt32) ambient[ 2 ] << 16 ) | ( (UInt32) ambient[ 3 ] << 24 );
    MATH::UnpackR11G11B10Float< Float32 >( word, values );
    for ( UInt32 c=0; c<3; ++c )
        for ( UInt32 half=0; half<2; ++half )
        {
            const UInt32 layer = TData::VOLUMELAYER_SH0_RED + c * 2 + half;
            const UInt8* bytes = static_cast< const UInt8* >( m_field.layers[ layer ].GetConstBufferPtr() ) + texel * 4;
            for ( UInt32 i=0; i<4; ++i )
                values[ 3 + c * 8 + half * 4 + i ] = MATH::UnpackUnorm8< Float32 >( bytes[ i ] );
        }
}

/*-------------------------------------------------------------------------*/

void
CLightProbeSampler::SampleBricks( const Float32 position[ 3 ], MATH::CSphericalHarmonicsL2& radiance ) const
{GUCEF_TRACE;

    // the position in the source frame: the transpose of the source to scene basis
    const Float32* m = m_field.basis;
    const Float64 source[ 3 ] = { m[ 0 ] * position[ 0 ] + m[ 3 ] * position[ 1 ] + m[ 6 ] * position[ 2 ],
                                  m[ 1 ] * position[ 0 ] + m[ 4 ] * position[ 1 ] + m[ 7 ] * position[ 2 ],
                                  m[ 2 ] * position[ 0 ] + m[ 5 ] * position[ 1 ] + m[ 8 ] * position[ 2 ] };
    Float64 indirectionCoordinate[ 3 ];
    Int32 cell[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
    {
        const Float64 extent = (Float64) m_field.boundsMax[ a ] - (Float64) m_field.boundsMin[ a ];
        const Float64 uvw = extent > 0.0 ? MATH::Clamp( ( source[ a ] - m_field.boundsMin[ a ] ) / extent, 0.0, 1.0 - 1e-7 ) : 0.0;
        indirectionCoordinate[ a ] = uvw * m_field.indirectionDims[ a ];
        cell[ a ] = ClampIndex( (Int32) floor( indirectionCoordinate[ a ] ), m_field.indirectionDims[ a ] );
    }
    const UInt8* indirection = static_cast< const UInt8* >( m_field.layers[ TData::VOLUMELAYER_INDIRECTION ].GetConstBufferPtr() ) +
        4 * ( cell[ 0 ] + m_field.indirectionDims[ 0 ] * ( cell[ 1 ] + m_field.indirectionDims[ 1 ] * cell[ 2 ] ) );
    const Float64 cellsPerBrick = 0 == indirection[ 3 ] ? 1.0 : (Float64) indirection[ 3 ];

    // the atlas coordinate in texels relative to the texel centres, then trilinear filtering
    Int32 base[ 3 ];
    Float64 fraction[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
    {
        const Float64 local = indirectionCoordinate[ a ] / cellsPerBrick;
        const Float64 coordinate = indirection[ a ] * ( m_field.brickSize + 1.0 ) + ( local - floor( local ) ) * m_field.brickSize;
        base[ a ] = (Int32) floor( coordinate );
        fraction[ a ] = coordinate - base[ a ];
    }
    Float64 filtered[ 27 ];
    for ( UInt32 i=0; i<27; ++i )
        filtered[ i ] = 0.0;
    for ( UInt32 corner=0; corner<8; ++corner )
    {
        Float64 weight = 1.0;
        Int32 index[ 3 ];
        for ( UInt32 a=0; a<3; ++a )
        {
            const bool isUpper = 0 != ( corner & ( 1u << a ) );
            weight *= isUpper ? fraction[ a ] : 1.0 - fraction[ a ];
            index[ a ] = base[ a ] + ( isUpper ? 1 : 0 );
        }
        if ( weight <= 0.0 )
            continue;
        Float32 values[ 27 ];
        FetchBrickTexel( index[ 0 ], index[ 1 ], index[ 2 ], values );
        for ( UInt32 i=0; i<27; ++i )
            filtered[ i ] += weight * values[ i ];
    }

    Float32 coefficients[ 27 ];
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float64 ambient = filtered[ c ];
        coefficients[ c * 9 ] = (Float32) ambient;
        for ( UInt32 i=0; i<8; ++i )
            coefficients[ c * 9 + 1 + i ] = (Float32) ( ( filtered[ 3 + c * 8 + i ] * 2.0 - 1.0 ) * ambient * BrickDenormalisation[ i ] );
    }
    ToSceneRadiance( m_field.shEncoding, coefficients, m_field.basis, radiance );
}

/*-------------------------------------------------------------------------*/

bool
CLightProbeSampler::Sample( const Float32 position[ 3 ], MATH::CSphericalHarmonicsL2& radiance, Int32& cellHint ) const
{GUCEF_TRACE;

    radiance.SetZero();
    if ( !m_isReady )
        return false;
    switch ( m_field.kind )
    {
        case TData::BLOCKKIND_TETRAHEDRA:
        {
            Int32 probes[ 4 ];
            Float32 weights[ 4 ];
            const UInt32 count = GetWeights( position, cellHint, probes, weights );
            for ( UInt32 i=0; i<count; ++i )
                AddWeighted( radiance, m_probes[ probes[ i ] ], weights[ i ] );
            return true;
        }
        case TData::BLOCKKIND_SAMPLES: SampleSamples( position, radiance ); return true;
        case TData::BLOCKKIND_GRID: SampleGrid( position, radiance ); return true;
        case TData::BLOCKKIND_BRICKS: SampleBricks( position, radiance ); return true;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CLightProbeSampler::Sample( const Float32 position[ 3 ], MATH::CSphericalHarmonicsL2& radiance ) const
{GUCEF_TRACE;

    Int32 cellHint = -1;
    return Sample( position, radiance, cellHint );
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
