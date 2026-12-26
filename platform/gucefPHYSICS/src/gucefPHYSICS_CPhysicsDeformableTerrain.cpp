/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#include "gucefPHYSICS_CPhysicsDeformableTerrain.h"

#include <cmath>

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float64
TerrainAbsF64( Float64 v )
{
    return ( v < 0.0 ) ? -v : v;
}

static Float64
TerrainMinF64( Float64 a, Float64 b )
{
    return ( a < b ) ? a : b;
}

static Float64
TerrainMaxF64( Float64 a, Float64 b )
{
    return ( a > b ) ? a : b;
}

static Float64
TerrainClampF64( Float64 v, Float64 lo, Float64 hi )
{
    if ( v < lo )
        return lo;
    if ( v > hi )
        return hi;
    return v;
}

static UInt32
TerrainClampU32( Int32 v, UInt32 maxInclusive )
{
    if ( v <= 0 )
        return 0U;
    UInt32 uv = static_cast< UInt32 >( v );
    if ( uv > maxInclusive )
        return maxInclusive;
    return uv;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsDeformableTerrain::CPhysicsDeformableTerrain( void )
    : m_nx( 0U )
    , m_nz( 0U )
    , m_cellSize( 0.0 )
    , m_tileSizeCells( 1U )
    , m_tilesX( 0U )
    , m_tilesZ( 0U )
    , m_initialHeight( 0.0 )
    , m_soil()
    , m_heights()
    , m_normalsX()
    , m_normalsY()
    , m_normalsZ()
    , m_dirtyTiles()
{
}

CPhysicsDeformableTerrain::~CPhysicsDeformableTerrain()
{
}

bool
CPhysicsDeformableTerrain::Initialize( const SDeformableTerrainConfig& config )
{
    if ( config.nx < 2U || config.nz < 2U || config.cellSize <= 0.0 || config.tileSizeCells < 1U )
    {
        m_nx = 0U;
        m_nz = 0U;
        m_cellSize = 0.0;
        m_tileSizeCells = 1U;
        m_tilesX = 0U;
        m_tilesZ = 0U;
        m_initialHeight = 0.0;
        m_heights.clear();
        m_normalsX.clear();
        m_normalsY.clear();
        m_normalsZ.clear();
        m_dirtyTiles.clear();
        return false;
    }

    m_nx = config.nx;
    m_nz = config.nz;
    m_cellSize = config.cellSize;
    m_tileSizeCells = config.tileSizeCells;
    m_tilesX = ( m_nx + m_tileSizeCells - 1U ) / m_tileSizeCells;
    m_tilesZ = ( m_nz + m_tileSizeCells - 1U ) / m_tileSizeCells;
    m_initialHeight = config.initialHeight;
    m_soil = config.soil;

    const size_t cellCount = static_cast< size_t >( m_nx ) * static_cast< size_t >( m_nz );
    const size_t tileCount = static_cast< size_t >( m_tilesX ) * static_cast< size_t >( m_tilesZ );

    m_heights.assign( cellCount, m_initialHeight );
    m_normalsX.assign( cellCount, 0.0 );
    m_normalsY.assign( cellCount, 1.0 );
    m_normalsZ.assign( cellCount, 0.0 );
    m_dirtyTiles.assign( tileCount, static_cast< UInt8 >( 0U ) );

    return true;
}

void
CPhysicsDeformableTerrain::Reset( Float64 height )
{
    m_initialHeight = height;

    const size_t cellCount = m_heights.size();
    for ( size_t i = 0; i < cellCount; ++i )
    {
        m_heights[ i ] = height;
        m_normalsX[ i ] = 0.0;
        m_normalsY[ i ] = 1.0;
        m_normalsZ[ i ] = 0.0;
    }

    ClearDirtyTiles();
}

UInt32
CPhysicsDeformableTerrain::GetNx( void ) const
{
    return m_nx;
}

UInt32
CPhysicsDeformableTerrain::GetNz( void ) const
{
    return m_nz;
}

Float64
CPhysicsDeformableTerrain::GetCellSize( void ) const
{
    return m_cellSize;
}

const STerrainBekkerWongParams&
CPhysicsDeformableTerrain::GetSoilParams( void ) const
{
    return m_soil;
}

Float64
CPhysicsDeformableTerrain::ComputeBekkerWongSinkage( Float64 contactPressure,
                                                     Float64 tireWidthB,
                                                     const STerrainBekkerWongParams& params )
{
    if ( contactPressure <= 0.0 ||
         tireWidthB <= 1e-12 ||
         params.n <= 1e-12 ||
         params.maxSinkage <= 0.0 )
    {
        return 0.0;
    }

    const Float64 stiffness = ( params.kc / tireWidthB ) + params.kphi;
    if ( stiffness <= 1e-12 )
    {
        return params.maxSinkage;
    }

    const Float64 ratio = contactPressure / stiffness;
    const Float64 z = std::pow( ratio, 1.0 / params.n );
    return TerrainClampF64( z, 0.0, params.maxSinkage );
}

SWheelImprintResult
CPhysicsDeformableTerrain::ImprintWheelRut( Float64 worldX,
                                            Float64 worldZ,
                                            Float64 wheelRadius,
                                            Float64 tireWidthB,
                                            Float64 normalLoadN,
                                            Float64 headingRad )
{
    SWheelImprintResult result;

    if ( m_nx < 2U || m_nz < 2U || m_cellSize <= 0.0 ||
         wheelRadius <= 0.0 || tireWidthB <= 0.0 || normalLoadN <= 0.0 )
    {
        return result;
    }

    const Float64 contactLength = TerrainMaxF64( m_cellSize, 0.5 * wheelRadius );
    const Float64 contactArea = tireWidthB * contactLength;
    const Float64 contactPressure = normalLoadN / contactArea;
    const Float64 sinkage = ComputeBekkerWongSinkage( contactPressure, tireWidthB, m_soil );
    const Float64 recovery = TerrainClampF64( m_soil.elastoplasticRecovery, 0.0, 1.0 );
    const Float64 rutDepth = TerrainClampF64( sinkage * ( 1.0 - recovery ), 0.0, m_soil.maxSinkage );

    result.sinkage = sinkage;
    result.rutDepth = rutDepth;

    if ( rutDepth <= 0.0 )
    {
        return result;
    }

    const Float64 fwdX = std::cos( headingRad );
    const Float64 fwdZ = std::sin( headingRad );
    const Float64 rightX = -fwdZ;
    const Float64 rightZ = fwdX;

    const Float64 halfLen = TerrainMaxF64( 0.5 * m_cellSize, 0.5 * contactLength );
    const Float64 halfWid = TerrainMaxF64( 0.5 * m_cellSize, 0.5 * tireWidthB );
    const Float64 bermWidth = TerrainMaxF64( m_cellSize, 0.5 * tireWidthB );
    const Float64 outerHalfWid = halfWid + bermWidth;

    const Float64 extent = std::sqrt( halfLen * halfLen + outerHalfWid * outerHalfWid );
    const Int32 minX = static_cast< Int32 >( TerrainClampU32( static_cast< Int32 >( std::floor( ( worldX - extent ) / m_cellSize ) ), m_nx - 1U ) );
    const Int32 maxX = static_cast< Int32 >( TerrainClampU32( static_cast< Int32 >( std::ceil( ( worldX + extent ) / m_cellSize ) ), m_nx - 1U ) );
    const Int32 minZ = static_cast< Int32 >( TerrainClampU32( static_cast< Int32 >( std::floor( ( worldZ - extent ) / m_cellSize ) ), m_nz - 1U ) );
    const Int32 maxZ = static_cast< Int32 >( TerrainClampU32( static_cast< Int32 >( std::ceil( ( worldZ + extent ) / m_cellSize ) ), m_nz - 1U ) );

    const Float64 cellArea = m_cellSize * m_cellSize;
    const Float64 minAllowedHeight = m_initialHeight - m_soil.maxSinkage;

    Float64 displacedVolume = 0.0;
    Float64 bermWeightSum = 0.0;

    for ( Int32 cz = minZ; cz <= maxZ; ++cz )
    {
        const Float64 pz = static_cast< Float64 >( cz ) * m_cellSize;
        const Float64 dz = pz - worldZ;
        for ( Int32 cx = minX; cx <= maxX; ++cx )
        {
            const Float64 px = static_cast< Float64 >( cx ) * m_cellSize;
            const Float64 dx = px - worldX;

            const Float64 localFwd = TerrainAbsF64( dx * fwdX + dz * fwdZ );
            const Float64 localLat = TerrainAbsF64( dx * rightX + dz * rightZ );

            if ( localFwd > halfLen )
            {
                continue;
            }

            if ( localLat <= halfWid )
            {
                const Float64 uFwd = localFwd / halfLen;
                const Float64 uLat = localLat / halfWid;
                const Float64 profile = ( 1.0 - 0.5 * uFwd * uFwd ) * ( 1.0 - 0.25 * uLat * uLat );
                const Float64 desiredLower = rutDepth * profile;

                const size_t idx = static_cast< size_t >( cz ) * static_cast< size_t >( m_nx ) + static_cast< size_t >( cx );
                const Float64 maxAllowedLower = TerrainMaxF64( 0.0, m_heights[ idx ] - minAllowedHeight );
                const Float64 actualLower = TerrainMinF64( desiredLower, maxAllowedLower );

                if ( actualLower > 0.0 )
                {
                    m_heights[ idx ] -= actualLower;
                    displacedVolume += actualLower * cellArea;
                    MarkCellTileDirty( static_cast< UInt32 >( cx ), static_cast< UInt32 >( cz ) );
                }
            }
            else if ( localLat <= outerHalfWid )
            {
                const Float64 uBerm = ( localLat - halfWid ) / bermWidth;
                const Float64 uFwd = localFwd / halfLen;
                const Float64 bermWeight = ( 1.0 - 0.5 * uFwd * uFwd ) * ( 1.0 - 0.85 * uBerm * uBerm );
                if ( bermWeight > 0.0 )
                {
                    bermWeightSum += bermWeight;
                }
            }
        }
    }

    result.displacedVolume = displacedVolume;

    const Float64 targetBermVolume = displacedVolume * TerrainMaxF64( 0.0, m_soil.bermRatio );
    Float64 bermVolumeAdded = 0.0;

    if ( targetBermVolume > 0.0 && bermWeightSum > 1e-12 )
    {
        for ( Int32 cz = minZ; cz <= maxZ; ++cz )
        {
            const Float64 pz = static_cast< Float64 >( cz ) * m_cellSize;
            const Float64 dz = pz - worldZ;
            for ( Int32 cx = minX; cx <= maxX; ++cx )
            {
                const Float64 px = static_cast< Float64 >( cx ) * m_cellSize;
                const Float64 dx = px - worldX;

                const Float64 localFwd = TerrainAbsF64( dx * fwdX + dz * fwdZ );
                const Float64 localLat = TerrainAbsF64( dx * rightX + dz * rightZ );

                if ( localFwd > halfLen || localLat <= halfWid || localLat > outerHalfWid )
                {
                    continue;
                }

                const Float64 uBerm = ( localLat - halfWid ) / bermWidth;
                const Float64 uFwd = localFwd / halfLen;
                const Float64 bermWeight = ( 1.0 - 0.5 * uFwd * uFwd ) * ( 1.0 - 0.85 * uBerm * uBerm );
                if ( bermWeight > 0.0 )
                {
                    const Float64 cellVolume = targetBermVolume * ( bermWeight / bermWeightSum );
                    const Float64 dh = cellVolume / cellArea;
                    const size_t idx = static_cast< size_t >( cz ) * static_cast< size_t >( m_nx ) + static_cast< size_t >( cx );
                    m_heights[ idx ] += dh;
                    bermVolumeAdded += cellVolume;
                    MarkCellTileDirty( static_cast< UInt32 >( cx ), static_cast< UInt32 >( cz ) );
                }
            }
        }
    }

    result.bermVolumeAdded = bermVolumeAdded;
    return result;
}

Float64
CPhysicsDeformableTerrain::StampCrater( Float64 worldX,
                                        Float64 worldZ,
                                        Float64 radius,
                                        Float64 depth,
                                        Float64 rimRatio )
{
    if ( m_nx < 2U || m_nz < 2U || m_cellSize <= 0.0 || radius <= 0.0 || depth <= 0.0 )
    {
        return 0.0;
    }

    const Float64 rimOuterRadius = TerrainMaxF64( radius * 1.75, radius + 1.5 * m_cellSize );
    const Float64 rimWidth = rimOuterRadius - radius;

    const Int32 minX = static_cast< Int32 >( TerrainClampU32( static_cast< Int32 >( std::floor( ( worldX - rimOuterRadius ) / m_cellSize ) ), m_nx - 1U ) );
    const Int32 maxX = static_cast< Int32 >( TerrainClampU32( static_cast< Int32 >( std::ceil( ( worldX + rimOuterRadius ) / m_cellSize ) ), m_nx - 1U ) );
    const Int32 minZ = static_cast< Int32 >( TerrainClampU32( static_cast< Int32 >( std::floor( ( worldZ - rimOuterRadius ) / m_cellSize ) ), m_nz - 1U ) );
    const Int32 maxZ = static_cast< Int32 >( TerrainClampU32( static_cast< Int32 >( std::ceil( ( worldZ + rimOuterRadius ) / m_cellSize ) ), m_nz - 1U ) );

    const Float64 cellArea = m_cellSize * m_cellSize;
    Float64 displacedVolume = 0.0;
    Float64 rimWeightSum = 0.0;

    for ( Int32 cz = minZ; cz <= maxZ; ++cz )
    {
        const Float64 pz = static_cast< Float64 >( cz ) * m_cellSize;
        const Float64 dz = pz - worldZ;
        for ( Int32 cx = minX; cx <= maxX; ++cx )
        {
            const Float64 px = static_cast< Float64 >( cx ) * m_cellSize;
            const Float64 dx = px - worldX;
            const Float64 dist = std::sqrt( dx * dx + dz * dz );

            if ( dist <= radius )
            {
                const Float64 t = dist / radius;
                const Float64 excavate = depth * ( 1.0 - t * t );
                if ( excavate > 0.0 )
                {
                    const size_t idx = static_cast< size_t >( cz ) * static_cast< size_t >( m_nx ) + static_cast< size_t >( cx );
                    m_heights[ idx ] -= excavate;
                    displacedVolume += excavate * cellArea;
                    MarkCellTileDirty( static_cast< UInt32 >( cx ), static_cast< UInt32 >( cz ) );
                }
            }
            else if ( dist <= rimOuterRadius && rimWidth > 1e-12 )
            {
                const Float64 u = ( dist - radius ) / rimWidth;
                const Float64 w = 1.0 - u * u;
                if ( w > 0.0 )
                {
                    rimWeightSum += w;
                }
            }
        }
    }

    const Float64 targetRimVolume = displacedVolume * TerrainMaxF64( 0.0, rimRatio );
    if ( targetRimVolume > 0.0 && rimWeightSum > 1e-12 )
    {
        for ( Int32 cz = minZ; cz <= maxZ; ++cz )
        {
            const Float64 pz = static_cast< Float64 >( cz ) * m_cellSize;
            const Float64 dz = pz - worldZ;
            for ( Int32 cx = minX; cx <= maxX; ++cx )
            {
                const Float64 px = static_cast< Float64 >( cx ) * m_cellSize;
                const Float64 dx = px - worldX;
                const Float64 dist = std::sqrt( dx * dx + dz * dz );

                if ( dist <= radius || dist > rimOuterRadius )
                {
                    continue;
                }

                const Float64 u = ( dist - radius ) / rimWidth;
                const Float64 w = 1.0 - u * u;
                if ( w > 0.0 )
                {
                    const Float64 dh = ( targetRimVolume * ( w / rimWeightSum ) ) / cellArea;
                    const size_t idx = static_cast< size_t >( cz ) * static_cast< size_t >( m_nx ) + static_cast< size_t >( cx );
                    m_heights[ idx ] += dh;
                    MarkCellTileDirty( static_cast< UInt32 >( cx ), static_cast< UInt32 >( cz ) );
                }
            }
        }
    }

    return displacedVolume;
}

void
CPhysicsDeformableTerrain::RecomputeDirtyNormals( void )
{
    if ( m_nx < 2U || m_nz < 2U )
    {
        return;
    }

    for ( UInt32 tz = 0U; tz < m_tilesZ; ++tz )
    {
        for ( UInt32 tx = 0U; tx < m_tilesX; ++tx )
        {
            if ( !IsTileDirty( tx, tz ) )
            {
                continue;
            }

            const UInt32 startX = tx * m_tileSizeCells;
            const UInt32 startZ = tz * m_tileSizeCells;
            const UInt32 endX = ( startX + m_tileSizeCells < m_nx ) ? ( startX + m_tileSizeCells ) : m_nx;
            const UInt32 endZ = ( startZ + m_tileSizeCells < m_nz ) ? ( startZ + m_tileSizeCells ) : m_nz;

            for ( UInt32 z = startZ; z < endZ; ++z )
            {
                for ( UInt32 x = startX; x < endX; ++x )
                {
                    ComputeNormalForCell( x, z );
                }
            }
        }
    }
}

void
CPhysicsDeformableTerrain::GetDirtyTiles( GUCEF::vector< STerrainDirtyTile >& outTiles ) const
{
    outTiles.clear();

    for ( UInt32 tz = 0U; tz < m_tilesZ; ++tz )
    {
        for ( UInt32 tx = 0U; tx < m_tilesX; ++tx )
        {
            const size_t tileIdx = static_cast< size_t >( tz ) * static_cast< size_t >( m_tilesX ) + static_cast< size_t >( tx );
            if ( m_dirtyTiles[ tileIdx ] != 0U )
            {
                STerrainDirtyTile tile;
                tile.tileX = tx;
                tile.tileZ = tz;
                outTiles.push_back( tile );
            }
        }
    }
}

UInt32
CPhysicsDeformableTerrain::GetDirtyTileCount( void ) const
{
    UInt32 count = 0U;
    for ( size_t i = 0; i < m_dirtyTiles.size(); ++i )
    {
        if ( m_dirtyTiles[ i ] != 0U )
        {
            ++count;
        }
    }
    return count;
}

bool
CPhysicsDeformableTerrain::IsTileDirty( UInt32 tileX, UInt32 tileZ ) const
{
    if ( tileX >= m_tilesX || tileZ >= m_tilesZ )
    {
        return false;
    }

    const size_t tileIdx = static_cast< size_t >( tileZ ) * static_cast< size_t >( m_tilesX ) + static_cast< size_t >( tileX );
    return m_dirtyTiles[ tileIdx ] != 0U;
}

void
CPhysicsDeformableTerrain::ClearDirtyTiles( void )
{
    for ( size_t i = 0; i < m_dirtyTiles.size(); ++i )
    {
        m_dirtyTiles[ i ] = 0U;
    }
}

Float64
CPhysicsDeformableTerrain::GetHeightAtCell( UInt32 x, UInt32 z ) const
{
    if ( m_nx == 0U || m_nz == 0U )
    {
        return 0.0;
    }

    const UInt32 cx = ( x < m_nx ) ? x : ( m_nx - 1U );
    const UInt32 cz = ( z < m_nz ) ? z : ( m_nz - 1U );
    return m_heights[ static_cast< size_t >( cz ) * static_cast< size_t >( m_nx ) + static_cast< size_t >( cx ) ];
}

Float64
CPhysicsDeformableTerrain::SampleHeight( Float64 worldX, Float64 worldZ ) const
{
    if ( m_nx < 2U || m_nz < 2U || m_cellSize <= 0.0 )
    {
        return ( m_heights.empty() ? 0.0 : m_heights[ 0 ] );
    }

    const Float64 maxWorldX = static_cast< Float64 >( m_nx - 1U ) * m_cellSize;
    const Float64 maxWorldZ = static_cast< Float64 >( m_nz - 1U ) * m_cellSize;
    const Float64 fx = TerrainClampF64( worldX, 0.0, maxWorldX ) / m_cellSize;
    const Float64 fz = TerrainClampF64( worldZ, 0.0, maxWorldZ ) / m_cellSize;

    const UInt32 x0 = static_cast< UInt32 >( std::floor( fx ) );
    const UInt32 z0 = static_cast< UInt32 >( std::floor( fz ) );
    const UInt32 x1 = ( x0 + 1U < m_nx ) ? ( x0 + 1U ) : ( m_nx - 1U );
    const UInt32 z1 = ( z0 + 1U < m_nz ) ? ( z0 + 1U ) : ( m_nz - 1U );

    const Float64 tx = fx - static_cast< Float64 >( x0 );
    const Float64 tz = fz - static_cast< Float64 >( z0 );

    const Float64 h00 = GetHeightAtCell( x0, z0 );
    const Float64 h10 = GetHeightAtCell( x1, z0 );
    const Float64 h01 = GetHeightAtCell( x0, z1 );
    const Float64 h11 = GetHeightAtCell( x1, z1 );

    const Float64 h0 = h00 + ( h10 - h00 ) * tx;
    const Float64 h1 = h01 + ( h11 - h01 ) * tx;
    return h0 + ( h1 - h0 ) * tz;
}

void
CPhysicsDeformableTerrain::SampleNormal( Float64 worldX,
                                         Float64 worldZ,
                                         Float64& outNx,
                                         Float64& outNy,
                                         Float64& outNz ) const
{
    if ( m_nx < 2U || m_nz < 2U || m_cellSize <= 0.0 )
    {
        outNx = 0.0;
        outNy = 1.0;
        outNz = 0.0;
        return;
    }

    const Float64 maxWorldX = static_cast< Float64 >( m_nx - 1U ) * m_cellSize;
    const Float64 maxWorldZ = static_cast< Float64 >( m_nz - 1U ) * m_cellSize;
    const Float64 fx = TerrainClampF64( worldX, 0.0, maxWorldX ) / m_cellSize;
    const Float64 fz = TerrainClampF64( worldZ, 0.0, maxWorldZ ) / m_cellSize;

    const UInt32 x0 = static_cast< UInt32 >( std::floor( fx ) );
    const UInt32 z0 = static_cast< UInt32 >( std::floor( fz ) );
    const UInt32 x1 = ( x0 + 1U < m_nx ) ? ( x0 + 1U ) : ( m_nx - 1U );
    const UInt32 z1 = ( z0 + 1U < m_nz ) ? ( z0 + 1U ) : ( m_nz - 1U );

    const Float64 tx = fx - static_cast< Float64 >( x0 );
    const Float64 tz = fz - static_cast< Float64 >( z0 );

    const size_t i00 = static_cast< size_t >( z0 ) * static_cast< size_t >( m_nx ) + static_cast< size_t >( x0 );
    const size_t i10 = static_cast< size_t >( z0 ) * static_cast< size_t >( m_nx ) + static_cast< size_t >( x1 );
    const size_t i01 = static_cast< size_t >( z1 ) * static_cast< size_t >( m_nx ) + static_cast< size_t >( x0 );
    const size_t i11 = static_cast< size_t >( z1 ) * static_cast< size_t >( m_nx ) + static_cast< size_t >( x1 );

    const Float64 nx0 = m_normalsX[ i00 ] + ( m_normalsX[ i10 ] - m_normalsX[ i00 ] ) * tx;
    const Float64 nx1 = m_normalsX[ i01 ] + ( m_normalsX[ i11 ] - m_normalsX[ i01 ] ) * tx;
    const Float64 ny0 = m_normalsY[ i00 ] + ( m_normalsY[ i10 ] - m_normalsY[ i00 ] ) * tx;
    const Float64 ny1 = m_normalsY[ i01 ] + ( m_normalsY[ i11 ] - m_normalsY[ i01 ] ) * tx;
    const Float64 nz0 = m_normalsZ[ i00 ] + ( m_normalsZ[ i10 ] - m_normalsZ[ i00 ] ) * tx;
    const Float64 nz1 = m_normalsZ[ i01 ] + ( m_normalsZ[ i11 ] - m_normalsZ[ i01 ] ) * tx;

    Float64 nx = nx0 + ( nx1 - nx0 ) * tz;
    Float64 ny = ny0 + ( ny1 - ny0 ) * tz;
    Float64 nz = nz0 + ( nz1 - nz0 ) * tz;

    const Float64 len = std::sqrt( nx * nx + ny * ny + nz * nz );
    if ( len > 1e-12 )
    {
        const Float64 invLen = 1.0 / len;
        outNx = nx * invLen;
        outNy = ny * invLen;
        outNz = nz * invLen;
    }
    else
    {
        outNx = 0.0;
        outNy = 1.0;
        outNz = 0.0;
    }
}

Float64
CPhysicsDeformableTerrain::ComputeNetVolumeDelta( void ) const
{
    const Float64 cellArea = m_cellSize * m_cellSize;
    Float64 sumDelta = 0.0;

    for ( size_t i = 0; i < m_heights.size(); ++i )
    {
        sumDelta += ( m_heights[ i ] - m_initialHeight );
    }

    return sumDelta * cellArea;
}

void
CPhysicsDeformableTerrain::MarkCellTileDirty( UInt32 cellX, UInt32 cellZ )
{
    const UInt32 tileX = cellX / m_tileSizeCells;
    const UInt32 tileZ = cellZ / m_tileSizeCells;
    if ( tileX < m_tilesX && tileZ < m_tilesZ )
    {
        const size_t tileIdx = static_cast< size_t >( tileZ ) * static_cast< size_t >( m_tilesX ) + static_cast< size_t >( tileX );
        m_dirtyTiles[ tileIdx ] = 1U;
    }
}

void
CPhysicsDeformableTerrain::ComputeNormalForCell( UInt32 cellX, UInt32 cellZ )
{
    const UInt32 xL = ( cellX > 0U ) ? ( cellX - 1U ) : 0U;
    const UInt32 xR = ( cellX + 1U < m_nx ) ? ( cellX + 1U ) : ( m_nx - 1U );
    const UInt32 zD = ( cellZ > 0U ) ? ( cellZ - 1U ) : 0U;
    const UInt32 zU = ( cellZ + 1U < m_nz ) ? ( cellZ + 1U ) : ( m_nz - 1U );

    const Float64 hL = GetHeightAtCell( xL, cellZ );
    const Float64 hR = GetHeightAtCell( xR, cellZ );
    const Float64 hD = GetHeightAtCell( cellX, zD );
    const Float64 hU = GetHeightAtCell( cellX, zU );

    const Float64 dxSpan = static_cast< Float64 >( xR - xL ) * m_cellSize;
    const Float64 dzSpan = static_cast< Float64 >( zU - zD ) * m_cellSize;

    const Float64 dhdx = ( dxSpan > 1e-12 ) ? ( ( hR - hL ) / dxSpan ) : 0.0;
    const Float64 dhdz = ( dzSpan > 1e-12 ) ? ( ( hU - hD ) / dzSpan ) : 0.0;

    const Float64 nx = -dhdx;
    const Float64 ny = 1.0;
    const Float64 nz = -dhdz;
    const Float64 invLen = 1.0 / std::sqrt( nx * nx + ny * ny + nz * nz );

    const size_t idx = static_cast< size_t >( cellZ ) * static_cast< size_t >( m_nx ) + static_cast< size_t >( cellX );
    m_normalsX[ idx ] = nx * invLen;
    m_normalsY[ idx ] = ny * invLen;
    m_normalsZ[ idx ] = nz * invLen;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
