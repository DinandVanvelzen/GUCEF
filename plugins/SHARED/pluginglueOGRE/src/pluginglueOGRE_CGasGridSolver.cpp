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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CGasGridSolver.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

UInt32
HashLattice( Int32 x, Int32 y, Int32 z )
{
    UInt32 h = (UInt32) x * 374761393u + (UInt32) y * 668265263u + (UInt32) z * 2147483647u;
    h = ( h ^ ( h >> 13 ) ) * 1274126177u;
    return h ^ ( h >> 16 );
}

/** Smooth value noise in 0..1 on an integer lattice */
Float32
ValueNoise( Float32 x, Float32 y, Float32 z )
{
    const Float32 fx = floorf( x ), fy = floorf( y ), fz = floorf( z );
    const Int32 ix = (Int32) fx, iy = (Int32) fy, iz = (Int32) fz;
    const Float32 tx = x - fx, ty = y - fy, tz = z - fz;
    const Float32 sx = tx * tx * ( 3.0f - 2.0f * tx ), sy = ty * ty * ( 3.0f - 2.0f * ty ), sz = tz * tz * ( 3.0f - 2.0f * tz );
    Float32 c[ 2 ][ 2 ][ 2 ];
    for ( Int32 a=0; a<2; ++a )
        for ( Int32 b=0; b<2; ++b )
            for ( Int32 d=0; d<2; ++d )
                c[ a ][ b ][ d ] = (Float32) ( HashLattice( ix + a, iy + b, iz + d ) & 0xFFFFFFu ) / 16777215.0f;
    const Float32 x00 = c[ 0 ][ 0 ][ 0 ] + sx * ( c[ 1 ][ 0 ][ 0 ] - c[ 0 ][ 0 ][ 0 ] );
    const Float32 x10 = c[ 0 ][ 1 ][ 0 ] + sx * ( c[ 1 ][ 1 ][ 0 ] - c[ 0 ][ 1 ][ 0 ] );
    const Float32 x01 = c[ 0 ][ 0 ][ 1 ] + sx * ( c[ 1 ][ 0 ][ 1 ] - c[ 0 ][ 0 ][ 1 ] );
    const Float32 x11 = c[ 0 ][ 1 ][ 1 ] + sx * ( c[ 1 ][ 1 ][ 1 ] - c[ 0 ][ 1 ][ 1 ] );
    const Float32 y0 = x00 + sy * ( x10 - x00 );
    const Float32 y1 = x01 + sy * ( x11 - x01 );
    return y0 + sz * ( y1 - y0 );
}

/** The curl of a vector potential made of three offset value noises: divergence free noise velocity */
void
CurlNoise( Float32 x, Float32 y, Float32 z, Float32 out[ 3 ] )
{
    const Float32 e = 0.05f;
    // potential components: n( p + o_c )
    #define GASPSI( c, px, py, pz ) ValueNoise( (px) + 31.416f * (Float32) (c), (py) + 17.17f * (Float32) (c), (pz) + 5.5f * (Float32) (c) )
    const Float32 dz_dy = ( GASPSI( 2, x, y + e, z ) - GASPSI( 2, x, y - e, z ) ) / ( 2.0f * e );
    const Float32 dy_dz = ( GASPSI( 1, x, y, z + e ) - GASPSI( 1, x, y, z - e ) ) / ( 2.0f * e );
    const Float32 dx_dz = ( GASPSI( 0, x, y, z + e ) - GASPSI( 0, x, y, z - e ) ) / ( 2.0f * e );
    const Float32 dz_dx = ( GASPSI( 2, x + e, y, z ) - GASPSI( 2, x - e, y, z ) ) / ( 2.0f * e );
    const Float32 dy_dx = ( GASPSI( 1, x + e, y, z ) - GASPSI( 1, x - e, y, z ) ) / ( 2.0f * e );
    const Float32 dx_dy = ( GASPSI( 0, x, y + e, z ) - GASPSI( 0, x, y - e, z ) ) / ( 2.0f * e );
    #undef GASPSI
    out[ 0 ] = dz_dy - dy_dz;
    out[ 1 ] = dx_dz - dz_dx;
    out[ 2 ] = dy_dx - dx_dy;
}

Float32
Band( Float32 value, const Float32 band[ 2 ] )
{
    const Float32 range = band[ 1 ] - band[ 0 ];
    if ( !( range > 0.0f ) )
        return value >= band[ 1 ] ? 1.0f : 0.0f;
    const Float32 t = ( value - band[ 0 ] ) / range;
    return t < 0.0f ? 0.0f : ( t > 1.0f ? 1.0f : t );
}

Float32
Dissipated( SFX::TGasDissipationModel model, Float32 value, Float32 rate, Float32 dt )
{
    switch ( model )
    {
        case SFX::GASDISSIPATION_RECIPROCAL: return value / ( 1.0f + rate * dt );
        case SFX::GASDISSIPATION_LINEAR:
        {
            const Float32 magnitude = value < 0.0f ? -value : value;
            const Float32 left = magnitude - rate * dt;
            const Float32 clipped = left > 0.0f ? left : 0.0f;
            return value < 0.0f ? -clipped : clipped;
        }
        default: return value * expf( -rate * dt );
    }
}

Int32
ClampIndex( Int32 i, Int32 n )
{
    return i < 0 ? 0 : ( i >= n ? n - 1 : i );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SGasSplat::SGasSplat( void )
    : density( 0.0f )
    , temperature( 0.0f )
    , cellsDensity( 1 )
    , cellsTemperature( 1 )
    , cellsVelocity( 1 )
    , falloff( true )
{GUCEF_TRACE;

    position[ 0 ] = position[ 1 ] = position[ 2 ] = 0.0f;
    velocity[ 0 ] = velocity[ 1 ] = velocity[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CGasGridSolver::CGasGridSolver( void )
    : m_time( 0.0f )
{GUCEF_TRACE;

    for ( UInt32 s=0; s<GASSTAGE_COUNT; ++s )
        m_stage[ s ] = true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGasGridSolver::Reset( const SFX::CGasDefinition& definition, UInt32 maxCellsPerAxis )
{GUCEF_TRACE;

    m_definition = definition;
    m_time = 0.0f;
    for ( UInt32 s=0; s<GASSTAGE_COUNT; ++s )
        m_stage[ s ] = true;

    Float32 longest = definition.m_extents[ 0 ];
    for ( UInt32 a=1; a<3; ++a )
        longest = definition.m_extents[ a ] > longest ? definition.m_extents[ a ] : longest;
    UInt32 cells = definition.m_resolutionMaxAxis;
    if ( maxCellsPerAxis >= 4 && cells > maxCellsPerAxis )
    {
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "GasGridSolver: The gas resolution of " << cells << " cells per axis is capped at " << maxCellsPerAxis );
        cells = maxCellsPerAxis;
    }
    const Float32 cellSize = longest / (Float32) cells;
    UInt32 n[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
    {
        const Float32 count = floorf( definition.m_extents[ a ] / cellSize + 0.5f );
        n[ a ] = count < 2.0f ? 2 : (UInt32) count;
    }
    m_grid.Reset( n[ 0 ], n[ 1 ], n[ 2 ], cellSize );
    for ( UInt32 b=0; b<6; ++b )
        m_grid.openBoundary[ b ] = definition.m_openBoundary[ b ];
    return cells;
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::SetStageEnabled( TGasStage stage, bool enabled )
{GUCEF_TRACE;

    if ( (UInt32) stage < (UInt32) GASSTAGE_COUNT )
        m_stage[ stage ] = enabled;
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::Step( Float32 dt, const TSplatVector& splats )
{GUCEF_TRACE;

    if ( !( dt > 0.0f ) || 0 == m_grid.GetCellCount() )
        return;

    if ( m_stage[ GASSTAGE_SOURCES ] )
    {
        ApplySpheres( dt );
        for ( size_t s=0; s<splats.size(); ++s )
            ApplySplat( splats[ s ] );
    }
    EnforceClosedBoundaries();
    if ( m_stage[ GASSTAGE_FORCES ] )
        ApplyForces( dt );
    EnforceClosedBoundaries();
    if ( m_stage[ GASSTAGE_ADVECTVELOCITY ] )
        AdvectVelocity( dt );
    EnforceClosedBoundaries();
    if ( m_stage[ GASSTAGE_PROJECT ] )
        Project();
    if ( m_stage[ GASSTAGE_ADVECTSCALARS ] )
        AdvectScalars( dt );
    if ( m_stage[ GASSTAGE_DISSIPATE ] )
        Dissipate( dt );
    m_time += dt;
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::EnforceClosedBoundaries( void )
{GUCEF_TRACE;

    CGasGrid& g = m_grid;
    for ( UInt32 k=0; k<g.nz; ++k )
        for ( UInt32 j=0; j<g.ny; ++j )
        {
            if ( !g.openBoundary[ 0 ] ) g.u[ g.UIndex( 0, j, k ) ] = 0.0f;
            if ( !g.openBoundary[ 1 ] ) g.u[ g.UIndex( g.nx, j, k ) ] = 0.0f;
        }
    for ( UInt32 k=0; k<g.nz; ++k )
        for ( UInt32 i=0; i<g.nx; ++i )
        {
            if ( !g.openBoundary[ 2 ] ) g.v[ g.VIndex( i, 0, k ) ] = 0.0f;
            if ( !g.openBoundary[ 3 ] ) g.v[ g.VIndex( i, g.ny, k ) ] = 0.0f;
        }
    for ( UInt32 j=0; j<g.ny; ++j )
        for ( UInt32 i=0; i<g.nx; ++i )
        {
            if ( !g.openBoundary[ 4 ] ) g.w[ g.WIndex( i, j, 0 ) ] = 0.0f;
            if ( !g.openBoundary[ 5 ] ) g.w[ g.WIndex( i, j, g.nz ) ] = 0.0f;
        }
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::ApplySpheres( Float32 dt )
{GUCEF_TRACE;

    CGasGrid& g = m_grid;
    const Float32 half[ 3 ] = { 0.5f * g.nx * g.dx, 0.5f * g.ny * g.dx, 0.5f * g.nz * g.dx };
    for ( size_t s=0; s<m_definition.m_sources.size(); ++s )
    {
        const SFX::CGasDefinition::SSource& source = m_definition.m_sources[ s ];
        if ( !source.particleLayer.IsNULLOrEmpty() )
            continue;
        if ( m_time < source.startTime || ( source.duration > 0.0f && m_time >= source.startTime + source.duration ) )
            continue;
        const Float32 k = source.scaleByDt ? dt : 1.0f;
        const Float32 radius = source.radius;
        Float32 centre[ 3 ];
        for ( UInt32 a=0; a<3; ++a )
            centre[ a ] = source.position[ a ] + half[ a ];

        for ( UInt32 kk=0; kk<g.nz; ++kk )
            for ( UInt32 j=0; j<g.ny; ++j )
                for ( UInt32 i=0; i<g.nx; ++i )
                {
                    const Float32 px = ( i + 0.5f ) * g.dx, py = ( j + 0.5f ) * g.dx, pz = ( kk + 0.5f ) * g.dx;
                    const Float32 rx = px - centre[ 0 ], ry = py - centre[ 1 ], rz = pz - centre[ 2 ];
                    const Float32 r = sqrtf( rx * rx + ry * ry + rz * rz );
                    if ( r >= radius )
                        continue;
                    Float32 weight = 1.0f;
                    if ( source.falloff )
                    {
                        const Float32 f = 1.0f - r / radius;
                        weight = f * f;
                    }
                    for ( UInt32 n=0; n<2; ++n )
                    {
                        if ( source.noiseExponent[ n ] != 0.0f )
                        {
                            const Float32 t = m_time * source.noiseSpeed[ n ];
                            const Float32 f = source.noiseFrequency[ n ];
                            weight *= powf( ValueNoise( px * f + t, py * f + t * 0.7f, pz * f - t * 0.3f ), source.noiseExponent[ n ] );
                        }
                    }
                    const UInt32 c = g.CellIndex( i, j, kk );
                    g.density[ c ] += source.density * weight * k;
                    g.temperature[ c ] += source.temperature * weight * k;
                    // the velocity goes to the faces of the cell, half each
                    const Float32 wv = 0.5f * weight * k;
                    g.u[ g.UIndex( i, j, kk ) ] += source.velocity[ 0 ] * wv;
                    g.u[ g.UIndex( i + 1, j, kk ) ] += source.velocity[ 0 ] * wv;
                    g.v[ g.VIndex( i, j, kk ) ] += source.velocity[ 1 ] * wv;
                    g.v[ g.VIndex( i, j + 1, kk ) ] += source.velocity[ 1 ] * wv;
                    g.w[ g.WIndex( i, j, kk ) ] += source.velocity[ 2 ] * wv;
                    g.w[ g.WIndex( i, j, kk + 1 ) ] += source.velocity[ 2 ] * wv;
                }
    }
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::ApplySplat( const SGasSplat& splat )
{GUCEF_TRACE;

    CGasGrid& g = m_grid;
    // position in cells
    const Float32 cx = splat.position[ 0 ] / g.dx, cy = splat.position[ 1 ] / g.dx, cz = splat.position[ 2 ] / g.dx;
    const UInt32 maxCells = splat.cellsDensity > splat.cellsTemperature ? splat.cellsDensity : splat.cellsTemperature;
    const UInt32 reach = ( maxCells > splat.cellsVelocity ? maxCells : splat.cellsVelocity ) + 1;
    const Int32 i0 = ClampIndex( (Int32) floorf( cx ) - (Int32) reach, (Int32) g.nx ), i1 = ClampIndex( (Int32) floorf( cx ) + (Int32) reach, (Int32) g.nx );
    const Int32 j0 = ClampIndex( (Int32) floorf( cy ) - (Int32) reach, (Int32) g.ny ), j1 = ClampIndex( (Int32) floorf( cy ) + (Int32) reach, (Int32) g.ny );
    const Int32 k0 = ClampIndex( (Int32) floorf( cz ) - (Int32) reach, (Int32) g.nz ), k1 = ClampIndex( (Int32) floorf( cz ) + (Int32) reach, (Int32) g.nz );
    // a splat that lies wholly outside the grid adds nothing
    if ( cx < -(Float32) reach || cy < -(Float32) reach || cz < -(Float32) reach ||
         cx > (Float32) ( g.nx + reach ) || cy > (Float32) ( g.ny + reach ) || cz > (Float32) ( g.nz + reach ) )
        return;

    #define GASWEIGHT( r, radius ) ( ( r ) >= (Float32) ( radius ) ? 0.0f : ( splat.falloff ? ( 1.0f - ( r ) / (Float32) ( radius ) ) * ( 1.0f - ( r ) / (Float32) ( radius ) ) : 1.0f ) )
    for ( Int32 k=k0; k<=k1; ++k )
        for ( Int32 j=j0; j<=j1; ++j )
            for ( Int32 i=i0; i<=i1; ++i )
            {
                const Float32 rx = i + 0.5f - cx, ry = j + 0.5f - cy, rz = k + 0.5f - cz;
                const Float32 r = sqrtf( rx * rx + ry * ry + rz * rz );
                const UInt32 c = g.CellIndex( (UInt32) i, (UInt32) j, (UInt32) k );
                if ( splat.cellsDensity > 0 )
                    g.density[ c ] += splat.density * GASWEIGHT( r, splat.cellsDensity );
                if ( splat.cellsTemperature > 0 )
                    g.temperature[ c ] += splat.temperature * GASWEIGHT( r, splat.cellsTemperature );
            }
    if ( splat.cellsVelocity > 0 )
    {
        // each face component gets the weight of the distance from its own position
        for ( Int32 k=k0; k<=k1; ++k )
            for ( Int32 j=j0; j<=j1; ++j )
                for ( Int32 i=i0; i<=i1 + 1; ++i )
                {
                    if ( i > (Int32) g.nx )
                        continue;
                    const Float32 rx = i - cx, ry = j + 0.5f - cy, rz = k + 0.5f - cz;
                    g.u[ g.UIndex( (UInt32) i, (UInt32) j, (UInt32) k ) ] += splat.velocity[ 0 ] * GASWEIGHT( sqrtf( rx * rx + ry * ry + rz * rz ), splat.cellsVelocity );
                }
        for ( Int32 k=k0; k<=k1; ++k )
            for ( Int32 j=j0; j<=j1 + 1; ++j )
                for ( Int32 i=i0; i<=i1; ++i )
                {
                    if ( j > (Int32) g.ny )
                        continue;
                    const Float32 rx = i + 0.5f - cx, ry = j - cy, rz = k + 0.5f - cz;
                    g.v[ g.VIndex( (UInt32) i, (UInt32) j, (UInt32) k ) ] += splat.velocity[ 1 ] * GASWEIGHT( sqrtf( rx * rx + ry * ry + rz * rz ), splat.cellsVelocity );
                }
        for ( Int32 k=k0; k<=k1 + 1; ++k )
            for ( Int32 j=j0; j<=j1; ++j )
                for ( Int32 i=i0; i<=i1; ++i )
                {
                    if ( k > (Int32) g.nz )
                        continue;
                    const Float32 rx = i + 0.5f - cx, ry = j + 0.5f - cy, rz = k - cz;
                    g.w[ g.WIndex( (UInt32) i, (UInt32) j, (UInt32) k ) ] += splat.velocity[ 2 ] * GASWEIGHT( sqrtf( rx * rx + ry * ry + rz * rz ), splat.cellsVelocity );
                }
    }
    #undef GASWEIGHT
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::ApplyForces( Float32 dt )
{GUCEF_TRACE;

    CGasGrid& g = m_grid;
    const UInt32 cells = g.GetCellCount();
    CGasGrid::TFieldVector fx( cells, 0.0f ), fy( cells, 0.0f ), fz( cells, 0.0f );

    // buoyancy: a force along +Y
    for ( UInt32 c=0; c<cells; ++c )
        fy[ c ] += m_definition.m_temperatureBuoyancy * g.temperature[ c ] - m_definition.m_densityBuoyancy * g.density[ c ];

    // vorticity confinement
    if ( m_definition.m_vorticityConfinement != 0.0f )
    {
        CGasGrid::TFieldVector cu( cells ), cv( cells ), cw( cells );
        for ( UInt32 k=0; k<g.nz; ++k )
            for ( UInt32 j=0; j<g.ny; ++j )
                for ( UInt32 i=0; i<g.nx; ++i )
                {
                    Float32 vel[ 3 ];
                    g.GetCellVelocity( i, j, k, vel );
                    const UInt32 c = g.CellIndex( i, j, k );
                    cu[ c ] = vel[ 0 ]; cv[ c ] = vel[ 1 ]; cw[ c ] = vel[ 2 ];
                }
        #define GASAT( f, i, j, k ) f[ g.CellIndex( (UInt32) ClampIndex( i, (Int32) g.nx ), (UInt32) ClampIndex( j, (Int32) g.ny ), (UInt32) ClampIndex( k, (Int32) g.nz ) ) ]
        CGasGrid::TFieldVector ox( cells ), oy( cells ), oz( cells ), om( cells );
        const Float32 inv2dx = 0.5f / g.dx;
        for ( Int32 k=0; k<(Int32) g.nz; ++k )
            for ( Int32 j=0; j<(Int32) g.ny; ++j )
                for ( Int32 i=0; i<(Int32) g.nx; ++i )
                {
                    const UInt32 c = g.CellIndex( (UInt32) i, (UInt32) j, (UInt32) k );
                    ox[ c ] = ( GASAT( cw, i, j + 1, k ) - GASAT( cw, i, j - 1, k ) - GASAT( cv, i, j, k + 1 ) + GASAT( cv, i, j, k - 1 ) ) * inv2dx;
                    oy[ c ] = ( GASAT( cu, i, j, k + 1 ) - GASAT( cu, i, j, k - 1 ) - GASAT( cw, i + 1, j, k ) + GASAT( cw, i - 1, j, k ) ) * inv2dx;
                    oz[ c ] = ( GASAT( cv, i + 1, j, k ) - GASAT( cv, i - 1, j, k ) - GASAT( cu, i, j + 1, k ) + GASAT( cu, i, j - 1, k ) ) * inv2dx;
                    om[ c ] = sqrtf( ox[ c ] * ox[ c ] + oy[ c ] * oy[ c ] + oz[ c ] * oz[ c ] );
                }
        for ( Int32 k=0; k<(Int32) g.nz; ++k )
            for ( Int32 j=0; j<(Int32) g.ny; ++j )
                for ( Int32 i=0; i<(Int32) g.nx; ++i )
                {
                    const UInt32 c = g.CellIndex( (UInt32) i, (UInt32) j, (UInt32) k );
                    const Float32 gx = ( GASAT( om, i + 1, j, k ) - GASAT( om, i - 1, j, k ) ) * inv2dx;
                    const Float32 gy = ( GASAT( om, i, j + 1, k ) - GASAT( om, i, j - 1, k ) ) * inv2dx;
                    const Float32 gz = ( GASAT( om, i, j, k + 1 ) - GASAT( om, i, j, k - 1 ) ) * inv2dx;
                    const Float32 len = sqrtf( gx * gx + gy * gy + gz * gz ) + 1.0e-6f;
                    const Float32 nx = gx / len, ny = gy / len, nz = gz / len;
                    const Float32 s = m_definition.m_vorticityConfinement * g.dx;
                    fx[ c ] += s * ( ny * oz[ c ] - nz * oy[ c ] );
                    fy[ c ] += s * ( nz * ox[ c ] - nx * oz[ c ] );
                    fz[ c ] += s * ( nx * oy[ c ] - ny * ox[ c ] );
                }
        #undef GASAT
    }

    // turbulence
    for ( UInt32 t=0; t<SFX::CGasDefinition::TurbulenceCount; ++t )
    {
        const SFX::CGasDefinition::STurbulence& turb = m_definition.m_turbulence[ t ];
        if ( !turb.enabled )
            continue;
        for ( UInt32 k=0; k<g.nz; ++k )
            for ( UInt32 j=0; j<g.ny; ++j )
                for ( UInt32 i=0; i<g.nx; ++i )
                {
                    const UInt32 c = g.CellIndex( i, j, k );
                    const Float32 amount = turb.densityGain * Band( g.density[ c ], turb.densityBand ) + turb.temperatureGain * Band( g.temperature[ c ], turb.temperatureBand );
                    if ( amount == 0.0f )
                        continue;
                    const Float32 f = turb.frequency, ts = m_time * turb.speed;
                    Float32 n[ 3 ];
                    CurlNoise( ( i + 0.5f ) * g.dx * f + ts + turb.bias[ 0 ], ( j + 0.5f ) * g.dx * f + ts * 0.7f + turb.bias[ 1 ], ( k + 0.5f ) * g.dx * f - ts * 0.3f + turb.bias[ 2 ], n );
                    fx[ c ] += amount * n[ 0 ]; fy[ c ] += amount * n[ 1 ]; fz[ c ] += amount * n[ 2 ];
                }
    }

    // the cell forces to the faces: the mean of the two cells of a face, the one cell at the boundary; gravity on every face
    for ( UInt32 k=0; k<g.nz; ++k )
        for ( UInt32 j=0; j<g.ny; ++j )
            for ( UInt32 i=0; i<=g.nx; ++i )
            {
                const Float32 a = i > 0 ? fx[ g.CellIndex( i - 1, j, k ) ] : fx[ g.CellIndex( 0, j, k ) ];
                const Float32 b = i < g.nx ? fx[ g.CellIndex( i, j, k ) ] : a;
                g.u[ g.UIndex( i, j, k ) ] += dt * ( 0.5f * ( a + b ) + m_definition.m_gravity[ 0 ] );
            }
    for ( UInt32 k=0; k<g.nz; ++k )
        for ( UInt32 j=0; j<=g.ny; ++j )
            for ( UInt32 i=0; i<g.nx; ++i )
            {
                const Float32 a = j > 0 ? fy[ g.CellIndex( i, j - 1, k ) ] : fy[ g.CellIndex( i, 0, k ) ];
                const Float32 b = j < g.ny ? fy[ g.CellIndex( i, j, k ) ] : a;
                g.v[ g.VIndex( i, j, k ) ] += dt * ( 0.5f * ( a + b ) + m_definition.m_gravity[ 1 ] );
            }
    for ( UInt32 k=0; k<=g.nz; ++k )
        for ( UInt32 j=0; j<g.ny; ++j )
            for ( UInt32 i=0; i<g.nx; ++i )
            {
                const Float32 a = k > 0 ? fz[ g.CellIndex( i, j, k - 1 ) ] : fz[ g.CellIndex( i, j, 0 ) ];
                const Float32 b = k < g.nz ? fz[ g.CellIndex( i, j, k ) ] : a;
                g.w[ g.WIndex( i, j, k ) ] += dt * ( 0.5f * ( a + b ) + m_definition.m_gravity[ 2 ] );
            }
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::AdvectVelocity( Float32 dt )
{GUCEF_TRACE;

    CGasGrid& g = m_grid;
    m_scratchU = g.u; m_scratchV = g.v; m_scratchW = g.w;
    const Float32 k = dt / g.dx;

    #define GASADVECT( AXIS, FIELD, SCRATCH, NX, NY, NZ, OX, OY, OZ, IDX )                                            \
    for ( UInt32 kk=0; kk<(NZ); ++kk )                                                                                 \
        for ( UInt32 jj=0; jj<(NY); ++jj )                                                                             \
            for ( UInt32 ii=0; ii<(NX); ++ii )                                                                         \
            {                                                                                                          \
                const Float32 px = ii + (OX), py = jj + (OY), pz = kk + (OZ);                                          \
                Float32 vel[ 3 ];                                                                                      \
                g.SampleVelocity( px, py, pz, vel );                                                                   \
                Float32 mx = px - 0.5f * k * vel[ 0 ], my = py - 0.5f * k * vel[ 1 ], mz = pz - 0.5f * k * vel[ 2 ];   \
                g.SampleVelocity( mx, my, mz, vel );                                                                   \
                SCRATCH[ IDX ] = g.SampleVelocityComponent( AXIS, px - k * vel[ 0 ], py - k * vel[ 1 ], pz - k * vel[ 2 ] ); \
            }
    GASADVECT( 0, u, m_scratchU, g.nx + 1, g.ny, g.nz, 0.0f, 0.5f, 0.5f, g.UIndex( ii, jj, kk ) )
    GASADVECT( 1, v, m_scratchV, g.nx, g.ny + 1, g.nz, 0.5f, 0.0f, 0.5f, g.VIndex( ii, jj, kk ) )
    GASADVECT( 2, w, m_scratchW, g.nx, g.ny, g.nz + 1, 0.5f, 0.5f, 0.0f, g.WIndex( ii, jj, kk ) )
    #undef GASADVECT
    g.u.swap( m_scratchU ); g.v.swap( m_scratchV ); g.w.swap( m_scratchW );
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::ComputeDivergence( void )
{GUCEF_TRACE;

    CGasGrid& g = m_grid;
    for ( UInt32 k=0; k<g.nz; ++k )
        for ( UInt32 j=0; j<g.ny; ++j )
            for ( UInt32 i=0; i<g.nx; ++i )
                g.divergence[ g.CellIndex( i, j, k ) ] = ( g.u[ g.UIndex( i + 1, j, k ) ] - g.u[ g.UIndex( i, j, k ) ] +
                                                           g.v[ g.VIndex( i, j + 1, k ) ] - g.v[ g.VIndex( i, j, k ) ] +
                                                           g.w[ g.WIndex( i, j, k + 1 ) ] - g.w[ g.WIndex( i, j, k ) ] ) / g.dx;
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::RelaxPressure( UInt32 sweeps, Float32 relaxation )
{GUCEF_TRACE;

    CGasGrid& g = m_grid;
    const Float32 dx2 = g.dx * g.dx;
    m_scratch.resize( g.pressure.size() );
    for ( UInt32 sweep=0; sweep<sweeps; ++sweep )
    {
        for ( Int32 k=0; k<(Int32) g.nz; ++k )
            for ( Int32 j=0; j<(Int32) g.ny; ++j )
                for ( Int32 i=0; i<(Int32) g.nx; ++i )
                {
                    const UInt32 c = g.CellIndex( (UInt32) i, (UInt32) j, (UInt32) k );
                    Float32 sum = 0.0f;
                    UInt32 count = 0;
                    const Int32 nb[ 6 ][ 3 ] = { { i - 1, j, k }, { i + 1, j, k }, { i, j - 1, k }, { i, j + 1, k }, { i, j, k - 1 }, { i, j, k + 1 } };
                    for ( UInt32 n=0; n<6; ++n )
                    {
                        const Int32 x = nb[ n ][ 0 ], y = nb[ n ][ 1 ], z = nb[ n ][ 2 ];
                        if ( x < 0 || y < 0 || z < 0 || x >= (Int32) g.nx || y >= (Int32) g.ny || z >= (Int32) g.nz )
                        {
                            // outside: an open face has pressure 0, a closed one is no neighbour
                            if ( g.openBoundary[ n ] )
                                ++count;
                            continue;
                        }
                        sum += g.pressure[ g.CellIndex( (UInt32) x, (UInt32) y, (UInt32) z ) ];
                        ++count;
                    }
                    const Float32 target = count > 0 ? ( sum - g.divergence[ c ] * dx2 ) / (Float32) count : 0.0f;
                    m_scratch[ c ] = ( 1.0f - relaxation ) * g.pressure[ c ] + relaxation * target;
                }
        g.pressure.swap( m_scratch );
    }
}

/*-------------------------------------------------------------------------*/

Float32
CGasGridSolver::ComputePressureResidual( void ) const
{GUCEF_TRACE;

    const CGasGrid& g = m_grid;
    const Float32 invDx2 = 1.0f / ( g.dx * g.dx );
    Float64 sum = 0.0;
    for ( Int32 k=0; k<(Int32) g.nz; ++k )
        for ( Int32 j=0; j<(Int32) g.ny; ++j )
            for ( Int32 i=0; i<(Int32) g.nx; ++i )
            {
                const UInt32 c = g.CellIndex( (UInt32) i, (UInt32) j, (UInt32) k );
                Float32 lap = 0.0f;
                const Int32 nb[ 6 ][ 3 ] = { { i - 1, j, k }, { i + 1, j, k }, { i, j - 1, k }, { i, j + 1, k }, { i, j, k - 1 }, { i, j, k + 1 } };
                for ( UInt32 n=0; n<6; ++n )
                {
                    const Int32 x = nb[ n ][ 0 ], y = nb[ n ][ 1 ], z = nb[ n ][ 2 ];
                    if ( x < 0 || y < 0 || z < 0 || x >= (Int32) g.nx || y >= (Int32) g.ny || z >= (Int32) g.nz )
                    {
                        if ( g.openBoundary[ n ] )
                            lap += ( 0.0f - g.pressure[ c ] ) * invDx2;
                        continue;
                    }
                    lap += ( g.pressure[ g.CellIndex( (UInt32) x, (UInt32) y, (UInt32) z ) ] - g.pressure[ c ] ) * invDx2;
                }
                const Float64 r = lap - g.divergence[ c ];
                sum += r * r;
            }
    return (Float32) sqrt( sum / (Float64) g.GetCellCount() );
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::ApplyPressureGradient( void )
{GUCEF_TRACE;

    CGasGrid& g = m_grid;
    const Float32 invDx = 1.0f / g.dx;
    for ( UInt32 k=0; k<g.nz; ++k )
        for ( UInt32 j=0; j<g.ny; ++j )
            for ( UInt32 i=0; i<=g.nx; ++i )
            {
                if ( ( 0 == i && !g.openBoundary[ 0 ] ) || ( g.nx == i && !g.openBoundary[ 1 ] ) )
                    continue;
                const Float32 pHigh = i < g.nx ? g.pressure[ g.CellIndex( i, j, k ) ] : 0.0f;
                const Float32 pLow = i > 0 ? g.pressure[ g.CellIndex( i - 1, j, k ) ] : 0.0f;
                g.u[ g.UIndex( i, j, k ) ] -= ( pHigh - pLow ) * invDx;
            }
    for ( UInt32 k=0; k<g.nz; ++k )
        for ( UInt32 j=0; j<=g.ny; ++j )
            for ( UInt32 i=0; i<g.nx; ++i )
            {
                if ( ( 0 == j && !g.openBoundary[ 2 ] ) || ( g.ny == j && !g.openBoundary[ 3 ] ) )
                    continue;
                const Float32 pHigh = j < g.ny ? g.pressure[ g.CellIndex( i, j, k ) ] : 0.0f;
                const Float32 pLow = j > 0 ? g.pressure[ g.CellIndex( i, j - 1, k ) ] : 0.0f;
                g.v[ g.VIndex( i, j, k ) ] -= ( pHigh - pLow ) * invDx;
            }
    for ( UInt32 k=0; k<=g.nz; ++k )
        for ( UInt32 j=0; j<g.ny; ++j )
            for ( UInt32 i=0; i<g.nx; ++i )
            {
                if ( ( 0 == k && !g.openBoundary[ 4 ] ) || ( g.nz == k && !g.openBoundary[ 5 ] ) )
                    continue;
                const Float32 pHigh = k < g.nz ? g.pressure[ g.CellIndex( i, j, k ) ] : 0.0f;
                const Float32 pLow = k > 0 ? g.pressure[ g.CellIndex( i, j, k - 1 ) ] : 0.0f;
                g.w[ g.WIndex( i, j, k ) ] -= ( pHigh - pLow ) * invDx;
            }
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::Project( void )
{GUCEF_TRACE;

    ComputeDivergence();
    RelaxPressure( m_definition.m_pressureIterations, m_definition.m_pressureRelaxation );
    ApplyPressureGradient();
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::AdvectScalars( Float32 dt )
{GUCEF_TRACE;

    CGasGrid& g = m_grid;
    const Float32 k = dt / g.dx;
    m_scratch.resize( g.density.size() );
    CGasGrid::TFieldVector* fields[ 2 ] = { &g.density, &g.temperature };
    for ( UInt32 f=0; f<2; ++f )
    {
        for ( UInt32 kk=0; kk<g.nz; ++kk )
            for ( UInt32 jj=0; jj<g.ny; ++jj )
                for ( UInt32 ii=0; ii<g.nx; ++ii )
                {
                    const Float32 px = ii + 0.5f, py = jj + 0.5f, pz = kk + 0.5f;
                    Float32 vel[ 3 ];
                    g.SampleVelocity( px, py, pz, vel );
                    const Float32 mx = px - 0.5f * k * vel[ 0 ], my = py - 0.5f * k * vel[ 1 ], mz = pz - 0.5f * k * vel[ 2 ];
                    g.SampleVelocity( mx, my, mz, vel );
                    m_scratch[ g.CellIndex( ii, jj, kk ) ] = g.SampleCell( *fields[ f ], px - k * vel[ 0 ], py - k * vel[ 1 ], pz - k * vel[ 2 ] );
                }
        fields[ f ]->swap( m_scratch );
    }
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::Dissipate( Float32 dt )
{GUCEF_TRACE;

    CGasGrid& g = m_grid;
    const SFX::TGasDissipationModel model = m_definition.m_dissipationModel;
    for ( size_t c=0; c<g.density.size(); ++c )
    {
        g.density[ c ] = Dissipated( model, g.density[ c ], m_definition.m_densityDissipation, dt );
        g.temperature[ c ] = Dissipated( model, g.temperature[ c ], m_definition.m_temperatureDissipation, dt );
    }
    for ( size_t c=0; c<g.u.size(); ++c ) g.u[ c ] = Dissipated( model, g.u[ c ], m_definition.m_velocityDissipation, dt );
    for ( size_t c=0; c<g.v.size(); ++c ) g.v[ c ] = Dissipated( model, g.v[ c ], m_definition.m_velocityDissipation, dt );
    for ( size_t c=0; c<g.w.size(); ++c ) g.w[ c ] = Dissipated( model, g.w[ c ], m_definition.m_velocityDissipation, dt );
}

/*-------------------------------------------------------------------------*/

void
CGasGridSolver::BakeLighting( const Float32 direction[ 3 ], Float32 shadowDensity, UInt32 maxSteps, GUCEF::vector< UInt8 >& transmittance,
                              UInt32& w, UInt32& h, UInt32& d ) const
{GUCEF_TRACE;

    const CGasGrid& g = m_grid;
    const Float32 mult = m_definition.m_lightingResMult;
    const UInt32 sizes[ 3 ] = { g.nx, g.ny, g.nz };
    UInt32 dims[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
    {
        const Float32 count = floorf( sizes[ a ] * mult + 0.5f );
        dims[ a ] = count < 2.0f ? 2 : (UInt32) count;
    }
    w = dims[ 0 ]; h = dims[ 1 ]; d = dims[ 2 ];
    transmittance.assign( (size_t) w * h * d, 255 );
    if ( 0 == g.GetCellCount() )
        return;

    Float32 dir[ 3 ] = { direction[ 0 ], direction[ 1 ], direction[ 2 ] };
    const Float32 len = sqrtf( dir[ 0 ] * dir[ 0 ] + dir[ 1 ] * dir[ 1 ] + dir[ 2 ] * dir[ 2 ] );
    if ( !( len > 1.0e-6f ) )
        return;
    for ( UInt32 a=0; a<3; ++a )
        dir[ a ] /= len;

    for ( UInt32 k=0; k<d; ++k )
        for ( UInt32 j=0; j<h; ++j )
            for ( UInt32 i=0; i<w; ++i )
            {
                Float32 p[ 3 ] = { ( i + 0.5f ) * g.nx / (Float32) w, ( j + 0.5f ) * g.ny / (Float32) h, ( k + 0.5f ) * g.nz / (Float32) d };
                Float32 sum = 0.0f;
                for ( UInt32 s=0; s<maxSteps; ++s )
                {
                    p[ 0 ] += dir[ 0 ]; p[ 1 ] += dir[ 1 ]; p[ 2 ] += dir[ 2 ];
                    if ( p[ 0 ] < 0.0f || p[ 1 ] < 0.0f || p[ 2 ] < 0.0f || p[ 0 ] > (Float32) g.nx || p[ 1 ] > (Float32) g.ny || p[ 2 ] > (Float32) g.nz )
                        break;
                    sum += g.SampleCell( g.density, p[ 0 ], p[ 1 ], p[ 2 ] );
                }
                const Float32 tau = expf( -shadowDensity * sum * g.dx );
                const Float32 scaled = tau * 255.0f + 0.5f;
                transmittance[ (size_t) i + (size_t) w * ( j + (size_t) h * k ) ] = (UInt8) ( scaled > 255.0f ? 255.0f : ( scaled < 0.0f ? 0.0f : scaled ) );
            }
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
