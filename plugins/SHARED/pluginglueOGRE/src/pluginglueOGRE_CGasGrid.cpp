/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#include "pluginglueOGRE_CGasGrid.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGasGrid::CGasGrid( void )
    : nx( 0 )
    , ny( 0 )
    , nz( 0 )
    , dx( 1.0f )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<6; ++i )
        openBoundary[ i ] = false;
}

/*-------------------------------------------------------------------------*/

void
CGasGrid::Reset( UInt32 cellsX, UInt32 cellsY, UInt32 cellsZ, Float32 cellSize )
{GUCEF_TRACE;

    nx = cellsX; ny = cellsY; nz = cellsZ;
    dx = cellSize;
    const size_t cells = (size_t) nx * ny * nz;
    u.assign( (size_t) ( nx + 1 ) * ny * nz, 0.0f );
    v.assign( (size_t) nx * ( ny + 1 ) * nz, 0.0f );
    w.assign( (size_t) nx * ny * ( nz + 1 ), 0.0f );
    density.assign( cells, 0.0f );
    temperature.assign( cells, 0.0f );
    pressure.assign( cells, 0.0f );
    divergence.assign( cells, 0.0f );
}

/*-------------------------------------------------------------------------*/

UInt32
CGasGrid::GetCellCount( void ) const
{GUCEF_TRACE;

    return nx * ny * nz;
}

/*-------------------------------------------------------------------------*/

Float32
CGasGrid::FetchCell( const TFieldVector& field, Int32 i, Int32 j, Int32 k ) const
{
    const Int32 n[ 3 ] = { (Int32) nx, (Int32) ny, (Int32) nz };
    Int32 c[ 3 ] = { i, j, k };
    for ( UInt32 a=0; a<3; ++a )
    {
        if ( c[ a ] < 0 )
        {
            if ( openBoundary[ 2 * a ] )
                return 0.0f;
            c[ a ] = 0;
        }
        else if ( c[ a ] >= n[ a ] )
        {
            if ( openBoundary[ 2 * a + 1 ] )
                return 0.0f;
            c[ a ] = n[ a ] - 1;
        }
    }
    return field[ CellIndex( (UInt32) c[ 0 ], (UInt32) c[ 1 ], (UInt32) c[ 2 ] ) ];
}

/*-------------------------------------------------------------------------*/

Float32
CGasGrid::SampleCell( const TFieldVector& field, Float32 x, Float32 y, Float32 z ) const
{GUCEF_TRACE;

    const Float32 qx = x - 0.5f, qy = y - 0.5f, qz = z - 0.5f;
    const Float32 fx = floorf( qx ), fy = floorf( qy ), fz = floorf( qz );
    const Int32 i = (Int32) fx, j = (Int32) fy, k = (Int32) fz;
    const Float32 tx = qx - fx, ty = qy - fy, tz = qz - fz;
    const Float32 c00 = FetchCell( field, i, j, k ) * ( 1.0f - tx ) + FetchCell( field, i + 1, j, k ) * tx;
    const Float32 c10 = FetchCell( field, i, j + 1, k ) * ( 1.0f - tx ) + FetchCell( field, i + 1, j + 1, k ) * tx;
    const Float32 c01 = FetchCell( field, i, j, k + 1 ) * ( 1.0f - tx ) + FetchCell( field, i + 1, j, k + 1 ) * tx;
    const Float32 c11 = FetchCell( field, i, j + 1, k + 1 ) * ( 1.0f - tx ) + FetchCell( field, i + 1, j + 1, k + 1 ) * tx;
    const Float32 c0 = c00 * ( 1.0f - ty ) + c10 * ty;
    const Float32 c1 = c01 * ( 1.0f - ty ) + c11 * ty;
    return c0 * ( 1.0f - tz ) + c1 * tz;
}

/*-------------------------------------------------------------------------*/

Float32
CGasGrid::SampleStaggered( const TFieldVector& field, UInt32 sx, UInt32 sy, UInt32 sz, Float32 x, Float32 y, Float32 z )
{
    // x, y, z are in the index space of the field already
    const Float32 fx = floorf( x ), fy = floorf( y ), fz = floorf( z );
    Int32 i = (Int32) fx, j = (Int32) fy, k = (Int32) fz;
    Float32 tx = x - fx, ty = y - fy, tz = z - fz;
    const Int32 mx = (Int32) sx - 1, my = (Int32) sy - 1, mz = (Int32) sz - 1;
    Int32 i0 = i < 0 ? 0 : ( i > mx ? mx : i ), i1 = i + 1 < 0 ? 0 : ( i + 1 > mx ? mx : i + 1 );
    Int32 j0 = j < 0 ? 0 : ( j > my ? my : j ), j1 = j + 1 < 0 ? 0 : ( j + 1 > my ? my : j + 1 );
    Int32 k0 = k < 0 ? 0 : ( k > mz ? mz : k ), k1 = k + 1 < 0 ? 0 : ( k + 1 > mz ? mz : k + 1 );
    #define GASF( a, b, c ) field[ (size_t) (a) + (size_t) sx * ( (size_t) (b) + (size_t) sy * (size_t) (c) ) ]
    const Float32 c00 = GASF( i0, j0, k0 ) * ( 1.0f - tx ) + GASF( i1, j0, k0 ) * tx;
    const Float32 c10 = GASF( i0, j1, k0 ) * ( 1.0f - tx ) + GASF( i1, j1, k0 ) * tx;
    const Float32 c01 = GASF( i0, j0, k1 ) * ( 1.0f - tx ) + GASF( i1, j0, k1 ) * tx;
    const Float32 c11 = GASF( i0, j1, k1 ) * ( 1.0f - tx ) + GASF( i1, j1, k1 ) * tx;
    #undef GASF
    const Float32 c0 = c00 * ( 1.0f - ty ) + c10 * ty;
    const Float32 c1 = c01 * ( 1.0f - ty ) + c11 * ty;
    return c0 * ( 1.0f - tz ) + c1 * tz;
}

/*-------------------------------------------------------------------------*/

void
CGasGrid::SampleVelocity( Float32 x, Float32 y, Float32 z, Float32 out[ 3 ] ) const
{GUCEF_TRACE;

    out[ 0 ] = SampleVelocityComponent( 0, x, y, z );
    out[ 1 ] = SampleVelocityComponent( 1, x, y, z );
    out[ 2 ] = SampleVelocityComponent( 2, x, y, z );
}

/*-------------------------------------------------------------------------*/

Float32
CGasGrid::SampleVelocityComponent( UInt32 axis, Float32 x, Float32 y, Float32 z ) const
{GUCEF_TRACE;

    switch ( axis )
    {
        case 0:  return SampleStaggered( u, nx + 1, ny, nz, x, y - 0.5f, z - 0.5f );
        case 1:  return SampleStaggered( v, nx, ny + 1, nz, x - 0.5f, y, z - 0.5f );
        default: return SampleStaggered( w, nx, ny, nz + 1, x - 0.5f, y - 0.5f, z );
    }
}

/*-------------------------------------------------------------------------*/

void
CGasGrid::GetCellVelocity( UInt32 i, UInt32 j, UInt32 k, Float32 out[ 3 ] ) const
{GUCEF_TRACE;

    out[ 0 ] = 0.5f * ( u[ UIndex( i, j, k ) ] + u[ UIndex( i + 1, j, k ) ] );
    out[ 1 ] = 0.5f * ( v[ VIndex( i, j, k ) ] + v[ VIndex( i, j + 1, k ) ] );
    out[ 2 ] = 0.5f * ( w[ WIndex( i, j, k ) ] + w[ WIndex( i, j, k + 1 ) ] );
}

/*-------------------------------------------------------------------------*/

Float64
CGasGrid::GetTotalDensity( void ) const
{GUCEF_TRACE;

    Float64 sum = 0.0;
    for ( size_t c=0; c<density.size(); ++c )
        sum += density[ c ];
    return sum * (Float64) dx * dx * dx;
}

/*-------------------------------------------------------------------------*/

bool
CGasGrid::GetDensityCentroid( Float64 centroid[ 3 ] ) const
{GUCEF_TRACE;

    Float64 sum = 0.0, sx = 0.0, sy = 0.0, sz = 0.0;
    for ( UInt32 k=0; k<nz; ++k )
        for ( UInt32 j=0; j<ny; ++j )
            for ( UInt32 i=0; i<nx; ++i )
            {
                const Float64 d = density[ CellIndex( i, j, k ) ];
                sum += d;
                sx += d * ( i + 0.5 );
                sy += d * ( j + 0.5 );
                sz += d * ( k + 0.5 );
            }
    centroid[ 0 ] = centroid[ 1 ] = centroid[ 2 ] = 0.0;
    if ( !( sum > 0.0 ) )
        return false;
    centroid[ 0 ] = sx / sum; centroid[ 1 ] = sy / sum; centroid[ 2 ] = sz / sum;
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CGasGrid::GetMaxDivergence( void ) const
{GUCEF_TRACE;

    Float32 maxDiv = 0.0f;
    for ( UInt32 k=0; k<nz; ++k )
        for ( UInt32 j=0; j<ny; ++j )
            for ( UInt32 i=0; i<nx; ++i )
            {
                const Float32 div = ( u[ UIndex( i + 1, j, k ) ] - u[ UIndex( i, j, k ) ] +
                                      v[ VIndex( i, j + 1, k ) ] - v[ VIndex( i, j, k ) ] +
                                      w[ WIndex( i, j, k + 1 ) ] - w[ WIndex( i, j, k ) ] ) / dx;
                const Float32 a = div < 0.0f ? -div : div;
                maxDiv = a > maxDiv ? a : maxDiv;
            }
    return maxDiv;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
