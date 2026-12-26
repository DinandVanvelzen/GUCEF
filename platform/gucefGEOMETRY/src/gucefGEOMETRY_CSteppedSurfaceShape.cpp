/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACESHAPE_H
#include "gucefGEOMETRY_CSteppedSurfaceShape.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACESHAPE_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACESHAPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSteppedSurfaceShape::CSteppedSurfaceShape( void )
    : m_cells()
    , m_connectedX()
    , m_connectedZ()
    , m_groups()
    , m_reliefScale()
    , m_relief()
    , m_noise( 0 )
    , m_firstCellX( 0 )
    , m_firstCellZ( 0 )
    , m_cellCount( 0 )
    , m_width( 0 )
    , m_reliefWidth( 0 )
    , m_cellSize( 1.0f )
    , m_smoothingLimit( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceShape::Load( const CSteppedSurfaceView& view, Int32 firstCellX, Int32 firstCellZ, UInt32 cells )
{GUCEF_TRACE;

    m_firstCellX = firstCellX;
    m_firstCellZ = firstCellZ;
    m_cellCount = cells;
    m_width = cells + 2 * BorderCells;
    m_cellSize = view.GetCellSize();
    const size_t count = (size_t) m_width * m_width;
    m_cells.resize( count );
    m_connectedX.resize( count );
    m_connectedZ.resize( count );
    m_groups.resize( 4 * count );
    m_reliefScale.resize( count );

    const Int32 last = (Int32) cells + BorderCells;
    for ( Int32 j=-BorderCells; j<last; ++j )
    {
        for ( Int32 i=-BorderCells; i<last; ++i )
        {
            CSteppedSurfaceCell& cell = m_cells[ Index( i, j ) ];
            const Int32 x = firstCellX + i;
            const Int32 z = firstCellZ + j;
            const bool hasGround = view.HasGround( x, z );
            cell.SetHasGround( hasGround );
            for ( UInt32 c=0; c<4; ++c )
            {
                cell.SetHeight( c, hasGround ? view.GetCornerHeight( x, z, c ) : 0.0f );
                cell.SetSlopeX( c, 0.0f );
                cell.SetSlopeZ( c, 0.0f );
            }
            cell.SetLiquidType( hasGround ? view.GetLiquidType( x, z ) : (UInt8) 0 );
            cell.SetLiquidHeight( 0 != cell.GetLiquidType() ? view.GetLiquidHeight( x, z ) : 0.0f );
            cell.SetLiquidDirection( 0 != cell.GetLiquidType() ? view.GetLiquidDirection( x, z ) : (UInt8) 0 );
            cell.SetSurfaceType( hasGround ? view.GetSurfaceType( x, z ) : (UInt8) 0 );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceShape::FillVoids( CSteppedSurfaceShape& a, CSteppedSurfaceShape& b, Float32 depth )
{GUCEF_TRACE;

    for ( size_t n=0; n<a.m_cells.size() && n<b.m_cells.size(); ++n )
    {
        CSteppedSurfaceCell& cellA = a.m_cells[ n ];
        CSteppedSurfaceCell& cellB = b.m_cells[ n ];
        if ( cellA.HasGround() == cellB.HasGround() )
            continue;
        CSteppedSurfaceCell& empty = cellA.HasGround() ? cellB : cellA;
        const CSteppedSurfaceCell& filled = cellA.HasGround() ? cellA : cellB;
        empty.SetHasGround( true );
        empty.SetSurfaceType( filled.GetSurfaceType() );
        for ( UInt32 c=0; c<4; ++c )
            empty.SetHeight( c, filled.GetHeight( c ) - depth );
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceShape::Prepare( const CSteppedSurfaceSettings& settings )
{GUCEF_TRACE;

    m_smoothingLimit = settings.GetSmoothingLimit();
    PrepareConnections();
    PrepareSlopes();
    PrepareRelief( settings );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceShape::PrepareConnections( void )
{GUCEF_TRACE;

    const Int32 first = -BorderCells;
    const Int32 last = (Int32) m_cellCount + BorderCells;
    for ( Int32 j=first; j<last; ++j )
    {
        for ( Int32 i=first; i<last; ++i )
        {
            const size_t n = Index( i, j );
            const CSteppedSurfaceCell& cell = m_cells[ n ];
            m_connectedX[ n ] = 0;
            m_connectedZ[ n ] = 0;
            if ( !cell.HasGround() )
                continue;
            if ( i > first )
            {
                const CSteppedSurfaceCell& other = m_cells[ n - 1 ];
                m_connectedX[ n ] = other.HasGround() && other.GetHeight( 1 ) == cell.GetHeight( 0 ) && other.GetHeight( 3 ) == cell.GetHeight( 2 ) ? 1 : 0;
            }
            if ( j > first )
            {
                const CSteppedSurfaceCell& other = m_cells[ n - m_width ];
                m_connectedZ[ n ] = other.HasGround() && other.GetHeight( 2 ) == cell.GetHeight( 0 ) && other.GetHeight( 3 ) == cell.GetHeight( 1 ) ? 1 : 0;
            }
        }
    }

    // around every lattice point: at most four cells in a ring
    for ( Int32 j=first; j<last; ++j )
    {
        for ( Int32 i=first; i<last; ++i )
        {
            const size_t n = Index( i, j );
            UInt8* group = &m_groups[ 4 * n ];
            const bool hasX = i > first;
            const bool hasZ = j > first;
            group[ 0 ] = hasX && hasZ && m_cells[ n - m_width - 1 ].HasGround() ? (UInt8) 0 : (UInt8) NoGroup;
            group[ 1 ] = hasZ && m_cells[ n - m_width ].HasGround() ? (UInt8) 1 : (UInt8) NoGroup;
            group[ 2 ] = hasX && m_cells[ n - 1 ].HasGround() ? (UInt8) 2 : (UInt8) NoGroup;
            group[ 3 ] = m_cells[ n ].HasGround() ? (UInt8) 3 : (UInt8) NoGroup;
            const bool c01 = hasZ && 0 != m_connectedX[ n - m_width ];
            const bool c23 = 0 != m_connectedX[ n ];
            const bool c02 = hasX && 0 != m_connectedZ[ n - 1 ];
            const bool c13 = 0 != m_connectedZ[ n ];
            for ( UInt32 pass=0; pass<3; ++pass )
            {
                if ( c01 ) group[ 0 ] = group[ 1 ] = group[ 0 ] < group[ 1 ] ? group[ 0 ] : group[ 1 ];
                if ( c02 ) group[ 0 ] = group[ 2 ] = group[ 0 ] < group[ 2 ] ? group[ 0 ] : group[ 2 ];
                if ( c13 ) group[ 1 ] = group[ 3 ] = group[ 1 ] < group[ 3 ] ? group[ 1 ] : group[ 3 ];
                if ( c23 ) group[ 2 ] = group[ 3 ] = group[ 2 ] < group[ 3 ] ? group[ 2 ] : group[ 3 ];
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceShape::PrepareSlopes( void )
{GUCEF_TRACE;

    // for each quadrant: the corner of its cell at the point, the next one along x and the next one along z
    static const UInt8 cornerAt[ 4 ] = { 3, 2, 1, 0 };
    static const UInt8 cornerX[ 4 ] = { 2, 3, 0, 1 };
    static const UInt8 cornerZ[ 4 ] = { 1, 0, 3, 2 };

    const Int32 last = (Int32) m_cellCount + BorderCells;
    for ( Int32 j=1-BorderCells; j<last; ++j )
    {
        for ( Int32 i=1-BorderCells; i<last; ++i )
        {
            const size_t n = Index( i, j );
            const UInt8* group = &m_groups[ 4 * n ];
            CSteppedSurfaceCell* cells[ 4 ];
            cells[ 0 ] = &m_cells[ n - m_width - 1 ];
            cells[ 1 ] = &m_cells[ n - m_width ];
            cells[ 2 ] = &m_cells[ n - 1 ];
            cells[ 3 ] = &m_cells[ n ];
            for ( UInt32 g=0; g<4; ++g )
            {
                if ( group[ g ] != g )
                    continue;
                // [ 0 ] towards the negative and [ 1 ] towards the positive side
                Float32 sumX[ 2 ] = { 0.0f, 0.0f };
                Float32 sumZ[ 2 ] = { 0.0f, 0.0f };
                Float32 countX[ 2 ] = { 0.0f, 0.0f };
                Float32 countZ[ 2 ] = { 0.0f, 0.0f };
                for ( UInt32 q=g; q<4; ++q )
                {
                    if ( group[ q ] != g )
                        continue;
                    const CSteppedSurfaceCell& cell = *cells[ q ];
                    const UInt32 sideX = q & 1;
                    const UInt32 sideZ = q >> 1;
                    const Float32 dx = cell.GetHeight( cornerX[ q ] ) - cell.GetHeight( cornerAt[ q ] );
                    const Float32 dz = cell.GetHeight( cornerZ[ q ] ) - cell.GetHeight( cornerAt[ q ] );
                    sumX[ sideX ] += 0 != sideX ? dx : -dx;
                    sumZ[ sideZ ] += 0 != sideZ ? dz : -dz;
                    countX[ sideX ] += 1.0f;
                    countZ[ sideZ ] += 1.0f;
                }
                Float32 slope[ 2 ];
                for ( UInt32 axis=0; axis<2; ++axis )
                {
                    const Float32* sum = 0 == axis ? sumX : sumZ;
                    const Float32* count = 0 == axis ? countX : countZ;
                    if ( count[ 0 ] > 0.0f && count[ 1 ] > 0.0f )
                        slope[ axis ] = 0.5f * ( sum[ 0 ] / count[ 0 ] + sum[ 1 ] / count[ 1 ] );
                    else
                        slope[ axis ] = count[ 0 ] > 0.0f ? sum[ 0 ] / count[ 0 ] : sum[ 1 ] / count[ 1 ];
                }
                for ( UInt32 q=g; q<4; ++q )
                {
                    if ( group[ q ] == g )
                    {
                        cells[ q ]->SetSlopeX( cornerAt[ q ], slope[ 0 ] );
                        cells[ q ]->SetSlopeZ( cornerAt[ q ], slope[ 1 ] );
                    }
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceShape::PrepareRelief( const CSteppedSurfaceSettings& settings )
{GUCEF_TRACE;

    const Float32 height = settings.GetReliefHeight();
    const Float32 liquidHeight = height * settings.GetLiquidReliefFactor();
    const Int32 last = (Int32) m_cellCount + BorderCells;
    for ( Int32 j=1-BorderCells; j<last; ++j )
    {
        for ( Int32 i=1-BorderCells; i<last; ++i )
        {
            const size_t n = Index( i, j );
            const bool nearLiquid = 0 != m_cells[ n ].GetLiquidType() || 0 != m_cells[ n - 1 ].GetLiquidType() ||
                                    0 != m_cells[ n - m_width ].GetLiquidType() || 0 != m_cells[ n - m_width - 1 ].GetLiquidType();
            m_reliefScale[ n ] = nearLiquid ? liquidHeight : height;
        }
    }

    m_noise.Seed( settings.GetSeed() );
    const Float32 frequency = m_cellSize / ( (Float32) FineSteps * settings.GetReliefWavelength() );
    m_reliefWidth = ( m_cellCount + 2 ) * FineSteps + 1;
    m_relief.resize( (size_t) m_reliefWidth * m_reliefWidth );
    const Int32 firstX = ( m_firstCellX - 1 ) * FineSteps;
    const Int32 firstZ = ( m_firstCellZ - 1 ) * FineSteps;
    size_t n = 0;
    for ( UInt32 z=0; z<m_reliefWidth; ++z )
    {
        const Float32 noiseZ = (Float32) ( firstZ + (Int32) z ) * frequency;
        for ( UInt32 x=0; x<m_reliefWidth; ++x, ++n )
            m_relief[ n ] = m_noise.Noise2D( (Float32) ( firstX + (Int32) x ) * frequency, noiseZ );
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceShape::SampleCell( const CSteppedSurfaceCell& cell, Float32 u, Float32 v, CSteppedSurfaceSample& out ) const
{GUCEF_TRACE;

    // the cubic weights of the heights ( p ) and of the slopes ( s ) at both ends, and their derivatives
    const Float32 u2 = u * u;
    const Float32 v2 = v * v;
    const Float32 pu1 = u2 * ( 3.0f - 2.0f * u );
    const Float32 pv1 = v2 * ( 3.0f - 2.0f * v );
    const Float32 pu0 = 1.0f - pu1;
    const Float32 pv0 = 1.0f - pv1;
    const Float32 su0 = u * ( 1.0f - u ) * ( 1.0f - u );
    const Float32 sv0 = v * ( 1.0f - v ) * ( 1.0f - v );
    const Float32 su1 = u2 * ( u - 1.0f );
    const Float32 sv1 = v2 * ( v - 1.0f );
    const Float32 dpu = 6.0f * u * ( 1.0f - u );
    const Float32 dpv = 6.0f * v * ( 1.0f - v );
    const Float32 dsu0 = ( 1.0f - u ) * ( 1.0f - 3.0f * u );
    const Float32 dsv0 = ( 1.0f - v ) * ( 1.0f - 3.0f * v );
    const Float32 dsu1 = u * ( 3.0f * u - 2.0f );
    const Float32 dsv1 = v * ( 3.0f * v - 2.0f );

    const Float32* h = cell.GetHeights();
    const Float32* sx = cell.GetSlopesX();
    const Float32* sz = cell.GetSlopesZ();
    const Float32 row0 = h[ 0 ] * pu0 + h[ 1 ] * pu1 + sx[ 0 ] * su0 + sx[ 1 ] * su1;
    const Float32 row1 = h[ 2 ] * pu0 + h[ 3 ] * pu1 + sx[ 2 ] * su0 + sx[ 3 ] * su1;
    const Float32 cross0 = sz[ 0 ] * pu0 + sz[ 1 ] * pu1;
    const Float32 cross1 = sz[ 2 ] * pu0 + sz[ 3 ] * pu1;
    const Float32 smooth = row0 * pv0 + row1 * pv1 + cross0 * sv0 + cross1 * sv1;
    const Float32 smoothU = ( ( h[ 1 ] - h[ 0 ] ) * dpu + sx[ 0 ] * dsu0 + sx[ 1 ] * dsu1 ) * pv0 +
                            ( ( h[ 3 ] - h[ 2 ] ) * dpu + sx[ 2 ] * dsu0 + sx[ 3 ] * dsu1 ) * pv1 +
                            ( sz[ 1 ] - sz[ 0 ] ) * dpu * sv0 + ( sz[ 3 ] - sz[ 2 ] ) * dpu * sv1;
    const Float32 smoothV = ( row1 - row0 ) * dpv + cross0 * dsv0 + cross1 * dsv1;

    const Float32 low = h[ 0 ] * ( 1.0f - u ) + h[ 1 ] * u;
    const Float32 high = h[ 2 ] * ( 1.0f - u ) + h[ 3 ] * u;
    const Float32 base = low * ( 1.0f - v ) + high * v;
    const Float32 baseU = ( h[ 1 ] - h[ 0 ] ) * ( 1.0f - v ) + ( h[ 3 ] - h[ 2 ] ) * v;
    const Float32 baseV = high - low;

    // the difference is kept below the limit by a function with a continuous derivative
    const Float32 limit = m_smoothingLimit;
    Float32 kept = 0.0f;
    Float32 keptSlope = 0.0f;
    if ( limit > 0.0f )
    {
        const Float32 difference = ( smooth - base ) / limit;
        const Float32 root = 1.0f / sqrtf( 1.0f + difference * difference );
        kept = limit * difference * root;
        keptSlope = root * root * root;
    }
    out.Set( base + kept, base, ( baseU + keptSlope * ( smoothU - baseU ) ) / m_cellSize, ( baseV + keptSlope * ( smoothV - baseV ) ) / m_cellSize );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceShape::AddRelief( Float32 fineX, Float32 fineZ, CSteppedSurfaceSample& sample ) const
{GUCEF_TRACE;

    // one cell of relief lies before the first cell of the chunk; the derivative needs one more lattice point on each side
    const Float32 highest = (Float32) ( m_reliefWidth - 3 );
    Float32 x = fineX + (Float32) FineSteps;
    Float32 z = fineZ + (Float32) FineSteps;
    x = x < 1.0f ? 1.0f : ( x > highest ? highest : x );
    z = z < 1.0f ? 1.0f : ( z > highest ? highest : z );
    const UInt32 ix = (UInt32) x;
    const UInt32 iz = (UInt32) z;
    const Float32 fx = x - (Float32) ix;
    const Float32 fz = z - (Float32) iz;
    const Float32* row = &m_relief[ (size_t) iz * m_reliefWidth + ix ];
    const Int32 w = (Int32) m_reliefWidth;

    const Float32 w00 = ( 1.0f - fx ) * ( 1.0f - fz );
    const Float32 w10 = fx * ( 1.0f - fz );
    const Float32 w01 = ( 1.0f - fx ) * fz;
    const Float32 w11 = fx * fz;
    const Float32 value = row[ 0 ] * w00 + row[ 1 ] * w10 + row[ w ] * w01 + row[ w + 1 ] * w11;
    const Float32 stepX = ( row[ 1 ] - row[ -1 ] ) * w00 + ( row[ 2 ] - row[ 0 ] ) * w10 + ( row[ w + 1 ] - row[ w - 1 ] ) * w01 + ( row[ w + 2 ] - row[ w ] ) * w11;
    const Float32 stepZ = ( row[ w ] - row[ -w ] ) * w00 + ( row[ w + 1 ] - row[ 1 - w ] ) * w10 + ( row[ 2 * w ] - row[ 0 ] ) * w01 + ( row[ 2 * w + 1 ] - row[ 1 ] ) * w11;

    // the scale is bilinear within a cell
    const Int32 i = (Int32) ( ix / FineSteps ) - 1;
    const Int32 j = (Int32) ( iz / FineSteps ) - 1;
    const Float32 u = ( (Float32) ( ix % FineSteps ) + fx ) / (Float32) FineSteps;
    const Float32 v = ( (Float32) ( iz % FineSteps ) + fz ) / (Float32) FineSteps;
    const Float32* scales = &m_reliefScale[ Index( i, j ) ];
    const Float32 scale = ( scales[ 0 ] * ( 1.0f - u ) + scales[ 1 ] * u ) * ( 1.0f - v ) +
                          ( scales[ m_width ] * ( 1.0f - u ) + scales[ m_width + 1 ] * u ) * v;
    const Float32 perUnit = scale * (Float32) FineSteps / ( 2.0f * m_cellSize );
    sample.Add( value * scale, 0.0f, stepX * perUnit, stepZ * perUnit );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceShape::Sample( const CSteppedSurfaceCellIndex* cells, UInt32 cellCount, Int32 fineX, Int32 fineZ, Float32 moveX, Float32 moveZ, bool firstOnly, CSteppedSurfaceSample& out ) const
{GUCEF_TRACE;

    Float32 u[ 4 ];
    Float32 v[ 4 ];
    Float32 distance[ 4 ];
    Float32 nearest = 0.0f;
    for ( UInt32 n=0; n<cellCount; ++n )
    {
        u[ n ] = (Float32) ( fineX - cells[ n ].GetI() * FineSteps ) / (Float32) FineSteps + moveX;
        v[ n ] = (Float32) ( fineZ - cells[ n ].GetJ() * FineSteps ) / (Float32) FineSteps + moveZ;
        const Float32 outX = u[ n ] < 0.0f ? -u[ n ] : ( u[ n ] > 1.0f ? u[ n ] - 1.0f : 0.0f );
        const Float32 outZ = v[ n ] < 0.0f ? -v[ n ] : ( v[ n ] > 1.0f ? v[ n ] - 1.0f : 0.0f );
        distance[ n ] = outX * outX + outZ * outZ;
        if ( 0 == n || distance[ n ] < nearest )
            nearest = distance[ n ];
    }

    out.Set( 0.0f, 0.0f, 0.0f, 0.0f );
    Float32 count = 0.0f;
    for ( UInt32 n=0; n<cellCount; ++n )
    {
        if ( distance[ n ] != nearest )
            continue;
        const Float32 insideU = u[ n ] < 0.0f ? 0.0f : ( u[ n ] > 1.0f ? 1.0f : u[ n ] );
        const Float32 insideV = v[ n ] < 0.0f ? 0.0f : ( v[ n ] > 1.0f ? 1.0f : v[ n ] );
        CSteppedSurfaceSample sample;
        SampleCell( GetCell( cells[ n ].GetI(), cells[ n ].GetJ() ), insideU, insideV, sample );
        const Float32 onward = ( sample.GetSlopeX() * ( u[ n ] - insideU ) + sample.GetSlopeZ() * ( v[ n ] - insideV ) ) * m_cellSize;
        out.Add( sample.GetHeight() + onward, sample.GetBase() + onward, sample.GetSlopeX(), sample.GetSlopeZ() );
        count += 1.0f;
        if ( firstOnly )
            break;
    }
    if ( count > 1.0f )
        out.Scale( 1.0f / count );
    AddRelief( (Float32) fineX + moveX * (Float32) FineSteps, (Float32) fineZ + moveZ * (Float32) FineSteps, out );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
