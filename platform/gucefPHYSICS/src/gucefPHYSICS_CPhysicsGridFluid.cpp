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

#include "gucefPHYSICS_CPhysicsGridFluid.h"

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
//      LOCAL HELPERS                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float64
FluidClampF64( Float64 v, Float64 lo, Float64 hi )
{
    if ( v < lo )
        return lo;
    if ( v > hi )
        return hi;
    return v;
}

static Float64
FluidAbsF64( Float64 v )
{
    return ( v < 0.0 ) ? -v : v;
}

static Float64
FluidMaxF64( Float64 a, Float64 b )
{
    return ( a > b ) ? a : b;
}

static void
FluidZeroVector( GUCEF::vector< Float64 >& vec )
{
    const UInt32 n = static_cast< UInt32 >( vec.size() );
    for ( UInt32 i = 0U; i < n; ++i )
    {
        vec[ i ] = 0.0;
    }
}

static void
FluidFillVector( GUCEF::vector< Float64 >& vec, Float64 value )
{
    const UInt32 n = static_cast< UInt32 >( vec.size() );
    for ( UInt32 i = 0U; i < n; ++i )
    {
        vec[ i ] = value;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CPhysicsGridFluid IMPLEMENTATION                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsGridFluid::CPhysicsGridFluid( void )
    : m_config()
    , m_initialized( false )
    , m_cellCount( 0U )
    , m_vx()
    , m_vy()
    , m_vz()
    , m_vxTmp()
    , m_vyTmp()
    , m_vzTmp()
    , m_density()
    , m_densityTmp()
    , m_temperature()
    , m_temperatureTmp()
    , m_pressure()
    , m_pressureTmp()
    , m_divergence()
    , m_curlX()
    , m_curlY()
    , m_curlZ()
    , m_curlMag()
{
}

/*-------------------------------------------------------------------------*/

CPhysicsGridFluid::~CPhysicsGridFluid()
{
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsGridFluid::Initialize( const SGridFluidConfig& config )
{
    if ( config.nx == 0U || config.ny == 0U || config.nz == 0U || config.cellSize <= 0.0 )
        return false;

    const UInt64 countXY = static_cast< UInt64 >( config.nx ) * static_cast< UInt64 >( config.ny );
    if ( countXY > static_cast< UInt64 >( 0x0FFFFFFFU ) )
        return false;
    const UInt64 totalCount = countXY * static_cast< UInt64 >( config.nz );
    if ( totalCount == 0U || totalCount > static_cast< UInt64 >( 0x0FFFFFFFU ) )
        return false;

    m_config = config;
    m_cellCount = static_cast< UInt32 >( totalCount );
    m_initialized = true;

    m_vx.assign( m_cellCount, 0.0 );
    m_vy.assign( m_cellCount, 0.0 );
    m_vz.assign( m_cellCount, 0.0 );
    m_vxTmp.assign( m_cellCount, 0.0 );
    m_vyTmp.assign( m_cellCount, 0.0 );
    m_vzTmp.assign( m_cellCount, 0.0 );
    m_density.assign( m_cellCount, 0.0 );
    m_densityTmp.assign( m_cellCount, 0.0 );
    m_temperature.assign( m_cellCount, m_config.ambientTemperature );
    m_temperatureTmp.assign( m_cellCount, m_config.ambientTemperature );
    m_pressure.assign( m_cellCount, 0.0 );
    m_pressureTmp.assign( m_cellCount, 0.0 );
    m_divergence.assign( m_cellCount, 0.0 );
    m_curlX.assign( m_cellCount, 0.0 );
    m_curlY.assign( m_cellCount, 0.0 );
    m_curlZ.assign( m_cellCount, 0.0 );
    m_curlMag.assign( m_cellCount, 0.0 );

    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGridFluid::Reset( void )
{
    if ( !m_initialized )
        return;

    FluidZeroVector( m_vx );
    FluidZeroVector( m_vy );
    FluidZeroVector( m_vz );
    FluidZeroVector( m_vxTmp );
    FluidZeroVector( m_vyTmp );
    FluidZeroVector( m_vzTmp );
    FluidZeroVector( m_density );
    FluidZeroVector( m_densityTmp );
    FluidFillVector( m_temperature, m_config.ambientTemperature );
    FluidFillVector( m_temperatureTmp, m_config.ambientTemperature );
    FluidZeroVector( m_pressure );
    FluidZeroVector( m_pressureTmp );
    FluidZeroVector( m_divergence );
    FluidZeroVector( m_curlX );
    FluidZeroVector( m_curlY );
    FluidZeroVector( m_curlZ );
    FluidZeroVector( m_curlMag );
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsGridFluid::GetNx( void ) const
{
    return m_initialized ? m_config.nx : 0U;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsGridFluid::GetNy( void ) const
{
    return m_initialized ? m_config.ny : 0U;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsGridFluid::GetNz( void ) const
{
    return m_initialized ? m_config.nz : 0U;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsGridFluid::GetCellCount( void ) const
{
    return m_initialized ? m_cellCount : 0U;
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsGridFluid::GetCellSize( void ) const
{
    return m_initialized ? m_config.cellSize : 0.0;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsGridFluid::CellIndex( UInt32 x, UInt32 y, UInt32 z ) const
{
    return ( z * m_config.ny + y ) * m_config.nx + x;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsGridFluid::IsInBounds( UInt32 x, UInt32 y, UInt32 z ) const
{
    return m_initialized && x < m_config.nx && y < m_config.ny && z < m_config.nz;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGridFluid::AddDensity( UInt32 x, UInt32 y, UInt32 z, Float64 amount )
{
    if ( !IsInBounds( x, y, z ) )
        return;
    m_density[ CellIndex( x, y, z ) ] += amount;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGridFluid::AddTemperature( UInt32 x, UInt32 y, UInt32 z, Float64 amount )
{
    if ( !IsInBounds( x, y, z ) )
        return;
    m_temperature[ CellIndex( x, y, z ) ] += amount;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGridFluid::AddVelocity( UInt32 x, UInt32 y, UInt32 z, Float64 vx, Float64 vy, Float64 vz )
{
    if ( !IsInBounds( x, y, z ) )
        return;
    const UInt32 idx = CellIndex( x, y, z );
    m_vx[ idx ] += vx;
    if ( m_config.ny > 1U )
    {
        m_vy[ idx ] += vy;
    }
    m_vz[ idx ] += vz;
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsGridFluid::SampleField( const GUCEF::vector< Float64 >& field, Float64 x, Float64 y, Float64 z ) const
{
    const Float64 maxX = static_cast< Float64 >( m_config.nx - 1U );
    const Float64 maxY = static_cast< Float64 >( m_config.ny - 1U );
    const Float64 maxZ = static_cast< Float64 >( m_config.nz - 1U );

    const Float64 cx = FluidClampF64( x, 0.0, maxX );
    const Float64 cy = FluidClampF64( y, 0.0, maxY );
    const Float64 cz = FluidClampF64( z, 0.0, maxZ );

    const UInt32 x0 = static_cast< UInt32 >( ::floor( cx ) );
    const UInt32 y0 = static_cast< UInt32 >( ::floor( cy ) );
    const UInt32 z0 = static_cast< UInt32 >( ::floor( cz ) );

    const UInt32 x1 = ( x0 + 1U < m_config.nx ) ? ( x0 + 1U ) : x0;
    const UInt32 y1 = ( y0 + 1U < m_config.ny ) ? ( y0 + 1U ) : y0;
    const UInt32 z1 = ( z0 + 1U < m_config.nz ) ? ( z0 + 1U ) : z0;

    const Float64 sx = cx - static_cast< Float64 >( x0 );
    const Float64 sy = cy - static_cast< Float64 >( y0 );
    const Float64 sz = cz - static_cast< Float64 >( z0 );
    const Float64 tx = 1.0 - sx;
    const Float64 tz = 1.0 - sz;

    if ( m_config.ny == 1U )
    {
        const Float64 c00 = field[ CellIndex( x0, 0U, z0 ) ];
        const Float64 c10 = field[ CellIndex( x1, 0U, z0 ) ];
        const Float64 c01 = field[ CellIndex( x0, 0U, z1 ) ];
        const Float64 c11 = field[ CellIndex( x1, 0U, z1 ) ];

        const Float64 r0 = c00 * tx + c10 * sx;
        const Float64 r1 = c01 * tx + c11 * sx;
        return r0 * tz + r1 * sz;
    }

    const Float64 ty = 1.0 - sy;

    const Float64 c000 = field[ CellIndex( x0, y0, z0 ) ];
    const Float64 c100 = field[ CellIndex( x1, y0, z0 ) ];
    const Float64 c010 = field[ CellIndex( x0, y1, z0 ) ];
    const Float64 c110 = field[ CellIndex( x1, y1, z0 ) ];
    const Float64 c001 = field[ CellIndex( x0, y0, z1 ) ];
    const Float64 c101 = field[ CellIndex( x1, y0, z1 ) ];
    const Float64 c011 = field[ CellIndex( x0, y1, z1 ) ];
    const Float64 c111 = field[ CellIndex( x1, y1, z1 ) ];

    const Float64 c00 = c000 * tx + c100 * sx;
    const Float64 c10 = c010 * tx + c110 * sx;
    const Float64 c01 = c001 * tx + c101 * sx;
    const Float64 c11 = c011 * tx + c111 * sx;

    const Float64 c0 = c00 * ty + c10 * sy;
    const Float64 c1 = c01 * ty + c11 * sy;
    return c0 * tz + c1 * sz;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGridFluid::ApplyVelocityBounds( void )
{
    const UInt32 nx = m_config.nx;
    const UInt32 ny = m_config.ny;
    const UInt32 nz = m_config.nz;
    const Float64 normalSign = m_config.closedBounds ? -1.0 : 1.0;

    if ( nx >= 2U )
    {
        for ( UInt32 z = 0U; z < nz; ++z )
        {
            for ( UInt32 y = 0U; y < ny; ++y )
            {
                const UInt32 iL = CellIndex( 0U, y, z );
                const UInt32 iLIn = CellIndex( 1U, y, z );
                m_vx[ iL ] = normalSign * m_vx[ iLIn ];
                m_vy[ iL ] = m_vy[ iLIn ];
                m_vz[ iL ] = m_vz[ iLIn ];

                const UInt32 iR = CellIndex( nx - 1U, y, z );
                const UInt32 iRIn = CellIndex( nx - 2U, y, z );
                m_vx[ iR ] = normalSign * m_vx[ iRIn ];
                m_vy[ iR ] = m_vy[ iRIn ];
                m_vz[ iR ] = m_vz[ iRIn ];
            }
        }
    }

    if ( ny >= 2U )
    {
        for ( UInt32 z = 0U; z < nz; ++z )
        {
            for ( UInt32 x = 0U; x < nx; ++x )
            {
                const UInt32 iB = CellIndex( x, 0U, z );
                const UInt32 iBIn = CellIndex( x, 1U, z );
                m_vx[ iB ] = m_vx[ iBIn ];
                m_vy[ iB ] = normalSign * m_vy[ iBIn ];
                m_vz[ iB ] = m_vz[ iBIn ];

                const UInt32 iT = CellIndex( x, ny - 1U, z );
                const UInt32 iTIn = CellIndex( x, ny - 2U, z );
                m_vx[ iT ] = m_vx[ iTIn ];
                m_vy[ iT ] = normalSign * m_vy[ iTIn ];
                m_vz[ iT ] = m_vz[ iTIn ];
            }
        }
    }

    if ( nz >= 2U )
    {
        for ( UInt32 y = 0U; y < ny; ++y )
        {
            for ( UInt32 x = 0U; x < nx; ++x )
            {
                const UInt32 iBk = CellIndex( x, y, 0U );
                const UInt32 iBkIn = CellIndex( x, y, 1U );
                m_vx[ iBk ] = m_vx[ iBkIn ];
                m_vy[ iBk ] = m_vy[ iBkIn ];
                m_vz[ iBk ] = normalSign * m_vz[ iBkIn ];

                const UInt32 iFr = CellIndex( x, y, nz - 1U );
                const UInt32 iFrIn = CellIndex( x, y, nz - 2U );
                m_vx[ iFr ] = m_vx[ iFrIn ];
                m_vy[ iFr ] = m_vy[ iFrIn ];
                m_vz[ iFr ] = normalSign * m_vz[ iFrIn ];
            }
        }
    }

    if ( ny == 1U )
    {
        FluidZeroVector( m_vy );
    }
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGridFluid::ApplyScalarBounds( GUCEF::vector< Float64 >& field, Float64 openFillValue )
{
    const UInt32 nx = m_config.nx;
    const UInt32 ny = m_config.ny;
    const UInt32 nz = m_config.nz;
    const bool closed = m_config.closedBounds;

    if ( nx >= 2U )
    {
        for ( UInt32 z = 0U; z < nz; ++z )
        {
            for ( UInt32 y = 0U; y < ny; ++y )
            {
                field[ CellIndex( 0U, y, z ) ] = closed ? field[ CellIndex( 1U, y, z ) ] : openFillValue;
                field[ CellIndex( nx - 1U, y, z ) ] = closed ? field[ CellIndex( nx - 2U, y, z ) ] : openFillValue;
            }
        }
    }

    if ( ny >= 2U )
    {
        for ( UInt32 z = 0U; z < nz; ++z )
        {
            for ( UInt32 x = 0U; x < nx; ++x )
            {
                field[ CellIndex( x, 0U, z ) ] = closed ? field[ CellIndex( x, 1U, z ) ] : openFillValue;
                field[ CellIndex( x, ny - 1U, z ) ] = closed ? field[ CellIndex( x, ny - 2U, z ) ] : openFillValue;
            }
        }
    }

    if ( nz >= 2U )
    {
        for ( UInt32 y = 0U; y < ny; ++y )
        {
            for ( UInt32 x = 0U; x < nx; ++x )
            {
                field[ CellIndex( x, y, 0U ) ] = closed ? field[ CellIndex( x, y, 1U ) ] : openFillValue;
                field[ CellIndex( x, y, nz - 1U ) ] = closed ? field[ CellIndex( x, y, nz - 2U ) ] : openFillValue;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGridFluid::ApplyVorticityConfinement( Float64 dt )
{
    const Float64 eps = m_config.vorticityStrength;
    if ( eps == 0.0 )
        return;

    const UInt32 nx = m_config.nx;
    const UInt32 ny = m_config.ny;
    const UInt32 nz = m_config.nz;
    const bool is2D = ( ny == 1U );

    if ( nx < 3U || nz < 3U || ( !is2D && ny < 3U ) )
        return;

    const Float64 h = m_config.cellSize;
    const Float64 inv2h = 0.5 / h;
    const UInt32 yBegin = is2D ? 0U : 1U;
    const UInt32 yEnd = is2D ? 1U : ( ny - 1U );

    FluidZeroVector( m_curlX );
    FluidZeroVector( m_curlY );
    FluidZeroVector( m_curlZ );
    FluidZeroVector( m_curlMag );

    for ( UInt32 z = 1U; z < nz - 1U; ++z )
    {
        for ( UInt32 y = yBegin; y < yEnd; ++y )
        {
            for ( UInt32 x = 1U; x < nx - 1U; ++x )
            {
                const UInt32 idx = CellIndex( x, y, z );
                const Float64 dvxDz = ( m_vx[ CellIndex( x, y, z + 1U ) ] - m_vx[ CellIndex( x, y, z - 1U ) ] ) * inv2h;
                const Float64 dvzDx = ( m_vz[ CellIndex( x + 1U, y, z ) ] - m_vz[ CellIndex( x - 1U, y, z ) ] ) * inv2h;
                const Float64 wy = dvxDz - dvzDx;

                if ( is2D )
                {
                    m_curlY[ idx ] = wy;
                    m_curlMag[ idx ] = FluidAbsF64( wy );
                }
                else
                {
                    const Float64 dvzDy = ( m_vz[ CellIndex( x, y + 1U, z ) ] - m_vz[ CellIndex( x, y - 1U, z ) ] ) * inv2h;
                    const Float64 dvyDz = ( m_vy[ CellIndex( x, y, z + 1U ) ] - m_vy[ CellIndex( x, y, z - 1U ) ] ) * inv2h;
                    const Float64 dvyDx = ( m_vy[ CellIndex( x + 1U, y, z ) ] - m_vy[ CellIndex( x - 1U, y, z ) ] ) * inv2h;
                    const Float64 dvxDy = ( m_vx[ CellIndex( x, y + 1U, z ) ] - m_vx[ CellIndex( x, y - 1U, z ) ] ) * inv2h;

                    const Float64 wx = dvzDy - dvyDz;
                    const Float64 wz = dvyDx - dvxDy;
                    m_curlX[ idx ] = wx;
                    m_curlY[ idx ] = wy;
                    m_curlZ[ idx ] = wz;
                    m_curlMag[ idx ] = ::sqrt( wx * wx + wy * wy + wz * wz );
                }
            }
        }
    }

    for ( UInt32 z = 1U; z < nz - 1U; ++z )
    {
        for ( UInt32 y = yBegin; y < yEnd; ++y )
        {
            for ( UInt32 x = 1U; x < nx - 1U; ++x )
            {
                const UInt32 idx = CellIndex( x, y, z );
                const Float64 etaX = ( m_curlMag[ CellIndex( x + 1U, y, z ) ] - m_curlMag[ CellIndex( x - 1U, y, z ) ] ) * inv2h;
                const Float64 etaY = is2D ? 0.0 : ( ( m_curlMag[ CellIndex( x, y + 1U, z ) ] - m_curlMag[ CellIndex( x, y - 1U, z ) ] ) * inv2h );
                const Float64 etaZ = ( m_curlMag[ CellIndex( x, y, z + 1U ) ] - m_curlMag[ CellIndex( x, y, z - 1U ) ] ) * inv2h;

                const Float64 len = ::sqrt( etaX * etaX + etaY * etaY + etaZ * etaZ );
                if ( len <= 1.0e-12 )
                    continue;

                const Float64 invLen = 1.0 / len;
                const Float64 nX = etaX * invLen;
                const Float64 nY = etaY * invLen;
                const Float64 nZ = etaZ * invLen;

                const Float64 wx = m_curlX[ idx ];
                const Float64 wy = m_curlY[ idx ];
                const Float64 wz = m_curlZ[ idx ];

                const Float64 scale = eps * h * dt;
                m_vx[ idx ] += scale * ( nY * wz - nZ * wy );
                if ( !is2D )
                {
                    m_vy[ idx ] += scale * ( nZ * wx - nX * wz );
                }
                m_vz[ idx ] += scale * ( nX * wy - nY * wx );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGridFluid::AdvectVectorField( Float64 dt )
{
    const UInt32 nx = m_config.nx;
    const UInt32 ny = m_config.ny;
    const UInt32 nz = m_config.nz;
    const bool is2D = ( ny == 1U );
    const Float64 dtOverH = dt / m_config.cellSize;

    m_vxTmp = m_vx;
    m_vyTmp = m_vy;
    m_vzTmp = m_vz;

    const UInt32 xEnd = ( nx >= 2U ) ? ( nx - 1U ) : nx;
    const UInt32 zEnd = ( nz >= 2U ) ? ( nz - 1U ) : nz;
    const UInt32 xBegin = ( nx >= 3U ) ? 1U : 0U;
    const UInt32 zBegin = ( nz >= 3U ) ? 1U : 0U;
    const UInt32 yBegin = ( !is2D && ny >= 3U ) ? 1U : 0U;
    const UInt32 yEnd = is2D ? 1U : ( ( ny >= 2U ) ? ( ny - 1U ) : ny );

    for ( UInt32 z = zBegin; z < zEnd; ++z )
    {
        for ( UInt32 y = yBegin; y < yEnd; ++y )
        {
            for ( UInt32 x = xBegin; x < xEnd; ++x )
            {
                const UInt32 idx = CellIndex( x, y, z );
                const Float64 px = static_cast< Float64 >( x ) - dtOverH * m_vx[ idx ];
                const Float64 py = is2D ? 0.0 : ( static_cast< Float64 >( y ) - dtOverH * m_vy[ idx ] );
                const Float64 pz = static_cast< Float64 >( z ) - dtOverH * m_vz[ idx ];

                m_vxTmp[ idx ] = SampleField( m_vx, px, py, pz );
                m_vyTmp[ idx ] = is2D ? 0.0 : SampleField( m_vy, px, py, pz );
                m_vzTmp[ idx ] = SampleField( m_vz, px, py, pz );
            }
        }
    }

    m_vx.swap( m_vxTmp );
    m_vy.swap( m_vyTmp );
    m_vz.swap( m_vzTmp );
    ApplyVelocityBounds();
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGridFluid::AdvectScalarField( const GUCEF::vector< Float64 >& src,
                                      GUCEF::vector< Float64 >& dst,
                                      Float64 dt,
                                      Float64 openFillValue )
{
    const UInt32 nx = m_config.nx;
    const UInt32 ny = m_config.ny;
    const UInt32 nz = m_config.nz;
    const bool is2D = ( ny == 1U );
    const Float64 dtOverH = dt / m_config.cellSize;

    dst = src;

    const UInt32 xEnd = ( nx >= 2U ) ? ( nx - 1U ) : nx;
    const UInt32 zEnd = ( nz >= 2U ) ? ( nz - 1U ) : nz;
    const UInt32 xBegin = ( nx >= 3U ) ? 1U : 0U;
    const UInt32 zBegin = ( nz >= 3U ) ? 1U : 0U;
    const UInt32 yBegin = ( !is2D && ny >= 3U ) ? 1U : 0U;
    const UInt32 yEnd = is2D ? 1U : ( ( ny >= 2U ) ? ( ny - 1U ) : ny );

    for ( UInt32 z = zBegin; z < zEnd; ++z )
    {
        for ( UInt32 y = yBegin; y < yEnd; ++y )
        {
            for ( UInt32 x = xBegin; x < xEnd; ++x )
            {
                const UInt32 idx = CellIndex( x, y, z );
                const Float64 px = static_cast< Float64 >( x ) - dtOverH * m_vx[ idx ];
                const Float64 py = is2D ? 0.0 : ( static_cast< Float64 >( y ) - dtOverH * m_vy[ idx ] );
                const Float64 pz = static_cast< Float64 >( z ) - dtOverH * m_vz[ idx ];

                dst[ idx ] = SampleField( src, px, py, pz );
            }
        }
    }

    ApplyScalarBounds( dst, openFillValue );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGridFluid::Project( void )
{
    const UInt32 nx = m_config.nx;
    const UInt32 ny = m_config.ny;
    const UInt32 nz = m_config.nz;
    const bool is2D = ( ny == 1U );

    if ( nx < 3U || nz < 3U || ( !is2D && ny < 3U ) )
    {
        ApplyVelocityBounds();
        return;
    }

    const Float64 h = m_config.cellSize;
    const Float64 invDivFactor = is2D ? ( 1.0 / 4.0 ) : ( 1.0 / 6.0 );
    const Float64 halfH = 0.5 * h;
    const Float64 inv2h = 0.5 / h;
    const UInt32 yBegin = is2D ? 0U : 1U;
    const UInt32 yEnd = is2D ? 1U : ( ny - 1U );

    FluidZeroVector( m_divergence );
    FluidZeroVector( m_pressure );

    for ( UInt32 z = 1U; z < nz - 1U; ++z )
    {
        for ( UInt32 y = yBegin; y < yEnd; ++y )
        {
            for ( UInt32 x = 1U; x < nx - 1U; ++x )
            {
                const Float64 dVx = m_vx[ CellIndex( x + 1U, y, z ) ] - m_vx[ CellIndex( x - 1U, y, z ) ];
                const Float64 dVy = is2D ? 0.0 : ( m_vy[ CellIndex( x, y + 1U, z ) ] - m_vy[ CellIndex( x, y - 1U, z ) ] );
                const Float64 dVz = m_vz[ CellIndex( x, y, z + 1U ) ] - m_vz[ CellIndex( x, y, z - 1U ) ];
                m_divergence[ CellIndex( x, y, z ) ] = -halfH * ( dVx + dVy + dVz );
            }
        }
    }

    ApplyScalarBounds( m_pressure, 0.0 );

    const UInt32 iters = m_config.pressureIterations;
    for ( UInt32 it = 0U; it < iters; ++it )
    {
        if ( m_config.useGaussSeidel )
        {
            for ( UInt32 z = 1U; z < nz - 1U; ++z )
            {
                for ( UInt32 y = yBegin; y < yEnd; ++y )
                {
                    for ( UInt32 x = 1U; x < nx - 1U; ++x )
                    {
                        const UInt32 idx = CellIndex( x, y, z );
                        Float64 sum = m_pressure[ CellIndex( x - 1U, y, z ) ]
                                    + m_pressure[ CellIndex( x + 1U, y, z ) ]
                                    + m_pressure[ CellIndex( x, y, z - 1U ) ]
                                    + m_pressure[ CellIndex( x, y, z + 1U ) ];
                        if ( !is2D )
                        {
                            sum += m_pressure[ CellIndex( x, y - 1U, z ) ]
                                 + m_pressure[ CellIndex( x, y + 1U, z ) ];
                        }
                        m_pressure[ idx ] = ( m_divergence[ idx ] + sum ) * invDivFactor;
                    }
                }
            }
            ApplyScalarBounds( m_pressure, 0.0 );
        }
        else
        {
            for ( UInt32 z = 1U; z < nz - 1U; ++z )
            {
                for ( UInt32 y = yBegin; y < yEnd; ++y )
                {
                    for ( UInt32 x = 1U; x < nx - 1U; ++x )
                    {
                        const UInt32 idx = CellIndex( x, y, z );
                        Float64 sum = m_pressure[ CellIndex( x - 1U, y, z ) ]
                                    + m_pressure[ CellIndex( x + 1U, y, z ) ]
                                    + m_pressure[ CellIndex( x, y, z - 1U ) ]
                                    + m_pressure[ CellIndex( x, y, z + 1U ) ];
                        if ( !is2D )
                        {
                            sum += m_pressure[ CellIndex( x, y - 1U, z ) ]
                                 + m_pressure[ CellIndex( x, y + 1U, z ) ];
                        }
                        m_pressureTmp[ idx ] = ( m_divergence[ idx ] + sum ) * invDivFactor;
                    }
                }
            }
            m_pressure.swap( m_pressureTmp );
            ApplyScalarBounds( m_pressure, 0.0 );
        }
    }

    for ( UInt32 z = 1U; z < nz - 1U; ++z )
    {
        for ( UInt32 y = yBegin; y < yEnd; ++y )
        {
            for ( UInt32 x = 1U; x < nx - 1U; ++x )
            {
                const UInt32 idx = CellIndex( x, y, z );
                m_vx[ idx ] -= ( m_pressure[ CellIndex( x + 1U, y, z ) ] - m_pressure[ CellIndex( x - 1U, y, z ) ] ) * inv2h;
                if ( !is2D )
                {
                    m_vy[ idx ] -= ( m_pressure[ CellIndex( x, y + 1U, z ) ] - m_pressure[ CellIndex( x, y - 1U, z ) ] ) * inv2h;
                }
                m_vz[ idx ] -= ( m_pressure[ CellIndex( x, y, z + 1U ) ] - m_pressure[ CellIndex( x, y, z - 1U ) ] ) * inv2h;
            }
        }
    }

    ApplyVelocityBounds();
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGridFluid::Step( Float64 dt )
{
    if ( !m_initialized || dt <= 0.0 )
        return;

    const bool is2D = ( m_config.ny == 1U );

    /* 1. Buoyancy force */
    for ( UInt32 i = 0U; i < m_cellCount; ++i )
    {
        const Float64 fb = -m_config.buoyancyAlpha * m_density[ i ]
                         + m_config.buoyancyBeta * ( m_temperature[ i ] - m_config.ambientTemperature );
        if ( is2D )
        {
            m_vz[ i ] += fb * dt;
        }
        else
        {
            m_vy[ i ] += fb * dt;
        }
    }

    /* 2. Vorticity confinement */
    ApplyVorticityConfinement( dt );
    ApplyVelocityBounds();

    /* 3. Pre-advection projection */
    Project();

    /* 4. Semi-Lagrangian advection for velocity, density, and temperature */
    AdvectVectorField( dt );
    AdvectScalarField( m_density, m_densityTmp, dt, 0.0 );
    m_density.swap( m_densityTmp );
    AdvectScalarField( m_temperature, m_temperatureTmp, dt, m_config.ambientTemperature );
    m_temperature.swap( m_temperatureTmp );

    /* 5. Exponential damping */
    const Float64 vDamp = ::exp( -FluidMaxF64( 0.0, m_config.velocityDamping ) * dt );
    const Float64 dDamp = ::exp( -FluidMaxF64( 0.0, m_config.densityDamping ) * dt );
    const Float64 tDamp = ::exp( -FluidMaxF64( 0.0, m_config.temperatureDamping ) * dt );
    const Float64 tAmb = m_config.ambientTemperature;

    for ( UInt32 i = 0U; i < m_cellCount; ++i )
    {
        m_vx[ i ] *= vDamp;
        m_vy[ i ] *= vDamp;
        m_vz[ i ] *= vDamp;
        m_density[ i ] *= dDamp;
        if ( m_density[ i ] < 0.0 )
            m_density[ i ] = 0.0;
        m_temperature[ i ] = tAmb + ( m_temperature[ i ] - tAmb ) * tDamp;
    }

    /* 6. Post-advection projection for divergence-free velocity */
    Project();
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsGridFluid::GetDensity( UInt32 x, UInt32 y, UInt32 z ) const
{
    if ( !IsInBounds( x, y, z ) )
        return 0.0;
    return m_density[ CellIndex( x, y, z ) ];
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsGridFluid::GetTemperature( UInt32 x, UInt32 y, UInt32 z ) const
{
    if ( !IsInBounds( x, y, z ) )
        return 0.0;
    return m_temperature[ CellIndex( x, y, z ) ];
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsGridFluid::GetPressure( UInt32 x, UInt32 y, UInt32 z ) const
{
    if ( !IsInBounds( x, y, z ) )
        return 0.0;
    return m_pressure[ CellIndex( x, y, z ) ];
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGridFluid::GetVelocity( UInt32 x, UInt32 y, UInt32 z, Float64& outVx, Float64& outVy, Float64& outVz ) const
{
    if ( !IsInBounds( x, y, z ) )
    {
        outVx = 0.0;
        outVy = 0.0;
        outVz = 0.0;
        return;
    }
    const UInt32 idx = CellIndex( x, y, z );
    outVx = m_vx[ idx ];
    outVy = m_vy[ idx ];
    outVz = m_vz[ idx ];
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsGridFluid::ComputeTotalDensity( void ) const
{
    if ( !m_initialized )
        return 0.0;

    Float64 total = 0.0;
    for ( UInt32 i = 0U; i < m_cellCount; ++i )
    {
        total += m_density[ i ];
    }
    return total;
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsGridFluid::ComputeMaxDivergence( void ) const
{
    if ( !m_initialized )
        return 0.0;

    const UInt32 nx = m_config.nx;
    const UInt32 ny = m_config.ny;
    const UInt32 nz = m_config.nz;
    const bool is2D = ( ny == 1U );

    if ( nx < 3U || nz < 3U || ( !is2D && ny < 3U ) )
        return 0.0;

    const Float64 inv2h = 0.5 / m_config.cellSize;
    const UInt32 yBegin = is2D ? 0U : 1U;
    const UInt32 yEnd = is2D ? 1U : ( ny - 1U );

    Float64 maxDiv = 0.0;
    for ( UInt32 z = 1U; z < nz - 1U; ++z )
    {
        for ( UInt32 y = yBegin; y < yEnd; ++y )
        {
            for ( UInt32 x = 1U; x < nx - 1U; ++x )
            {
                const Float64 dVx = m_vx[ CellIndex( x + 1U, y, z ) ] - m_vx[ CellIndex( x - 1U, y, z ) ];
                const Float64 dVy = is2D ? 0.0 : ( m_vy[ CellIndex( x, y + 1U, z ) ] - m_vy[ CellIndex( x, y - 1U, z ) ] );
                const Float64 dVz = m_vz[ CellIndex( x, y, z + 1U ) ] - m_vz[ CellIndex( x, y, z - 1U ) ];
                const Float64 div = FluidAbsF64( ( dVx + dVy + dVz ) * inv2h );
                if ( div > maxDiv )
                {
                    maxDiv = div;
                }
            }
        }
    }
    return maxDiv;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CPhysicsShallowWater IMPLEMENTATION                                //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsShallowWater::CPhysicsShallowWater( void )
    : m_config()
    , m_initialized( false )
    , m_hasLastDt( false )
    , m_lastSubDt( 0.0 )
    , m_cellCount( 0U )
    , m_prev()
    , m_curr()
    , m_next()
{
}

/*-------------------------------------------------------------------------*/

CPhysicsShallowWater::~CPhysicsShallowWater()
{
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsShallowWater::Initialize( const SShallowWaterConfig& config )
{
    if ( config.nx == 0U || config.nz == 0U || config.cellSize <= 0.0 || config.waveSpeed < 0.0 || config.maxCfl <= 0.0 )
        return false;

    const UInt64 totalCount = static_cast< UInt64 >( config.nx ) * static_cast< UInt64 >( config.nz );
    if ( totalCount == 0U || totalCount > static_cast< UInt64 >( 0x0FFFFFFFU ) )
        return false;

    m_config = config;
    m_cellCount = static_cast< UInt32 >( totalCount );
    m_initialized = true;
    m_hasLastDt = false;
    m_lastSubDt = 0.0;

    m_prev.assign( m_cellCount, 0.0 );
    m_curr.assign( m_cellCount, 0.0 );
    m_next.assign( m_cellCount, 0.0 );

    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsShallowWater::Reset( void )
{
    if ( !m_initialized )
        return;

    FluidZeroVector( m_prev );
    FluidZeroVector( m_curr );
    FluidZeroVector( m_next );
    m_hasLastDt = false;
    m_lastSubDt = 0.0;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsShallowWater::GetNx( void ) const
{
    return m_initialized ? m_config.nx : 0U;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsShallowWater::GetNz( void ) const
{
    return m_initialized ? m_config.nz : 0U;
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsShallowWater::GetCellSize( void ) const
{
    return m_initialized ? m_config.cellSize : 0.0;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsShallowWater::AddImpulse( UInt32 x, UInt32 z, Float64 heightDelta )
{
    if ( !m_initialized || x >= m_config.nx || z >= m_config.nz )
        return;

    const UInt32 idx = z * m_config.nx + x;
    m_curr[ idx ] += heightDelta;
    m_prev[ idx ] += heightDelta;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsShallowWater::StampWake( Float64 worldX, Float64 worldZ, Float64 radius, Float64 strength )
{
    if ( !m_initialized || radius <= 0.0 )
        return;

    const Float64 invCell = 1.0 / m_config.cellSize;
    const Float64 cx = worldX * invCell;
    const Float64 cz = worldZ * invCell;
    const Float64 rCells = radius * invCell;
    const Float64 pi = 3.14159265358979323846;

    const Int32 minXRaw = static_cast< Int32 >( ::floor( cx - rCells ) );
    const Int32 maxXRaw = static_cast< Int32 >( ::ceil( cx + rCells ) );
    const Int32 minZRaw = static_cast< Int32 >( ::floor( cz - rCells ) );
    const Int32 maxZRaw = static_cast< Int32 >( ::ceil( cz + rCells ) );

    const UInt32 xStart = ( minXRaw > 0 ) ? static_cast< UInt32 >( minXRaw ) : 0U;
    const UInt32 zStart = ( minZRaw > 0 ) ? static_cast< UInt32 >( minZRaw ) : 0U;
    const UInt32 xEnd = ( maxXRaw >= 0 && static_cast< UInt32 >( maxXRaw ) < m_config.nx )
                        ? static_cast< UInt32 >( maxXRaw )
                        : ( m_config.nx - 1U );
    const UInt32 zEnd = ( maxZRaw >= 0 && static_cast< UInt32 >( maxZRaw ) < m_config.nz )
                        ? static_cast< UInt32 >( maxZRaw )
                        : ( m_config.nz - 1U );

    if ( maxXRaw < 0 || maxZRaw < 0 || xStart > xEnd || zStart > zEnd )
        return;

    for ( UInt32 z = zStart; z <= zEnd; ++z )
    {
        const Float64 dz = static_cast< Float64 >( z ) * m_config.cellSize - worldZ;
        for ( UInt32 x = xStart; x <= xEnd; ++x )
        {
            const Float64 dx = static_cast< Float64 >( x ) * m_config.cellSize - worldX;
            const Float64 dist = ::sqrt( dx * dx + dz * dz );
            if ( dist < radius )
            {
                const Float64 u = dist / radius;
                const Float64 falloff = 0.5 * ( 1.0 + ::cos( u * pi ) );
                const Float64 delta = strength * falloff;
                const UInt32 idx = z * m_config.nx + x;
                m_curr[ idx ] += delta;
                m_prev[ idx ] += delta;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPhysicsShallowWater::Step( Float64 dt )
{
    if ( !m_initialized || dt <= 0.0 )
        return;

    const UInt32 nx = m_config.nx;
    const UInt32 nz = m_config.nz;
    if ( nx < 3U || nz < 3U )
        return;

    const Float64 safeMaxCfl = FluidClampF64( m_config.maxCfl, 0.01, 0.707 );
    const Float64 fullCfl = ( m_config.waveSpeed * dt ) / m_config.cellSize;
    UInt32 substeps = 1U;
    if ( fullCfl > safeMaxCfl )
    {
        substeps = static_cast< UInt32 >( ::ceil( fullCfl / safeMaxCfl ) );
        if ( substeps < 1U )
            substeps = 1U;
    }

    const Float64 subDt = dt / static_cast< Float64 >( substeps );
    const Float64 c = ( m_config.waveSpeed * subDt ) / m_config.cellSize;
    const Float64 c2 = c * c;
    const Float64 dampFactor = ::exp( -FluidMaxF64( 0.0, m_config.damping ) * subDt );

    if ( m_hasLastDt && m_lastSubDt > 0.0 && FluidAbsF64( m_lastSubDt - subDt ) > 1.0e-12 )
    {
        const Float64 ratio = subDt / m_lastSubDt;
        for ( UInt32 i = 0U; i < m_cellCount; ++i )
        {
            const Float64 dh = m_curr[ i ] - m_prev[ i ];
            m_prev[ i ] = m_curr[ i ] - dh * ratio;
        }
    }

    for ( UInt32 s = 0U; s < substeps; ++s )
    {
        for ( UInt32 z = 1U; z + 1U < nz; ++z )
        {
            const UInt32 row = z * nx;
            for ( UInt32 x = 1U; x + 1U < nx; ++x )
            {
                const UInt32 idx = row + x;
                const Float64 hC = m_curr[ idx ];
                const Float64 lap = m_curr[ idx - 1U ]
                                  + m_curr[ idx + 1U ]
                                  + m_curr[ idx - nx ]
                                  + m_curr[ idx + nx ]
                                  - 4.0 * hC;
                const Float64 velTerm = ( hC - m_prev[ idx ] ) * dampFactor;
                m_next[ idx ] = hC + velTerm + c2 * lap;
            }
        }

        if ( m_config.boundaryMode == SHALLOWWATER_BOUNDARY_REFLECT )
        {
            for ( UInt32 z = 1U; z + 1U < nz; ++z )
            {
                const UInt32 row = z * nx;
                m_next[ row ] = m_next[ row + 1U ];
                m_next[ row + ( nx - 1U ) ] = m_next[ row + ( nx - 2U ) ];
            }
            const UInt32 lastRow = ( nz - 1U ) * nx;
            const UInt32 prevRow = ( nz - 2U ) * nx;
            for ( UInt32 x = 1U; x + 1U < nx; ++x )
            {
                m_next[ x ] = m_next[ nx + x ];
                m_next[ lastRow + x ] = m_next[ prevRow + x ];
            }
            m_next[ 0U ] = m_next[ nx + 1U ];
            m_next[ nx - 1U ] = m_next[ nx + ( nx - 2U ) ];
            m_next[ lastRow ] = m_next[ prevRow + 1U ];
            m_next[ lastRow + ( nx - 1U ) ] = m_next[ prevRow + ( nx - 2U ) ];
        }
        else
        {
            const Float64 alpha = ( c - 1.0 ) / ( c + 1.0 );
            for ( UInt32 z = 1U; z + 1U < nz; ++z )
            {
                const UInt32 row = z * nx;
                m_next[ row ] = m_curr[ row + 1U ] + alpha * ( m_next[ row + 1U ] - m_curr[ row ] );
                m_next[ row + ( nx - 1U ) ] = m_curr[ row + ( nx - 2U ) ] + alpha * ( m_next[ row + ( nx - 2U ) ] - m_curr[ row + ( nx - 1U ) ] );
            }
            const UInt32 lastRow = ( nz - 1U ) * nx;
            const UInt32 prevRow = ( nz - 2U ) * nx;
            for ( UInt32 x = 1U; x + 1U < nx; ++x )
            {
                m_next[ x ] = m_curr[ nx + x ] + alpha * ( m_next[ nx + x ] - m_curr[ x ] );
                m_next[ lastRow + x ] = m_curr[ prevRow + x ] + alpha * ( m_next[ prevRow + x ] - m_curr[ lastRow + x ] );
            }
            m_next[ 0U ] = 0.5 * ( m_next[ 1U ] + m_next[ nx ] );
            m_next[ nx - 1U ] = 0.5 * ( m_next[ nx - 2U ] + m_next[ nx + ( nx - 1U ) ] );
            m_next[ lastRow ] = 0.5 * ( m_next[ prevRow ] + m_next[ lastRow + 1U ] );
            m_next[ lastRow + ( nx - 1U ) ] = 0.5 * ( m_next[ prevRow + ( nx - 1U ) ] + m_next[ lastRow + ( nx - 2U ) ] );
        }

        m_prev.swap( m_curr );
        m_curr.swap( m_next );
        m_lastSubDt = subDt;
        m_hasLastDt = true;
    }
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsShallowWater::GetHeightAtCell( UInt32 x, UInt32 z ) const
{
    if ( !m_initialized || x >= m_config.nx || z >= m_config.nz )
        return 0.0;
    return m_curr[ z * m_config.nx + x ];
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsShallowWater::SampleHeight( Float64 worldX, Float64 worldZ ) const
{
    if ( !m_initialized )
        return 0.0;

    const Float64 invCell = 1.0 / m_config.cellSize;
    const Float64 fx = FluidClampF64( worldX * invCell, 0.0, static_cast< Float64 >( m_config.nx - 1U ) );
    const Float64 fz = FluidClampF64( worldZ * invCell, 0.0, static_cast< Float64 >( m_config.nz - 1U ) );

    const UInt32 x0 = static_cast< UInt32 >( ::floor( fx ) );
    const UInt32 z0 = static_cast< UInt32 >( ::floor( fz ) );
    const UInt32 x1 = ( x0 + 1U < m_config.nx ) ? ( x0 + 1U ) : x0;
    const UInt32 z1 = ( z0 + 1U < m_config.nz ) ? ( z0 + 1U ) : z0;

    const Float64 sx = fx - static_cast< Float64 >( x0 );
    const Float64 sz = fz - static_cast< Float64 >( z0 );
    const Float64 tx = 1.0 - sx;
    const Float64 tz = 1.0 - sz;

    const Float64 h00 = m_curr[ z0 * m_config.nx + x0 ];
    const Float64 h10 = m_curr[ z0 * m_config.nx + x1 ];
    const Float64 h01 = m_curr[ z1 * m_config.nx + x0 ];
    const Float64 h11 = m_curr[ z1 * m_config.nx + x1 ];

    const Float64 r0 = h00 * tx + h10 * sx;
    const Float64 r1 = h01 * tx + h11 * sx;
    return r0 * tz + r1 * sz;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsShallowWater::SampleNormal( Float64 worldX, Float64 worldZ, Float64& outNx, Float64& outNy, Float64& outNz ) const
{
    if ( !m_initialized )
    {
        outNx = 0.0;
        outNy = 1.0;
        outNz = 0.0;
        return;
    }

    const Float64 h = m_config.cellSize;
    const Float64 hL = SampleHeight( worldX - h, worldZ );
    const Float64 hR = SampleHeight( worldX + h, worldZ );
    const Float64 hD = SampleHeight( worldX, worldZ - h );
    const Float64 hU = SampleHeight( worldX, worldZ + h );

    const Float64 inv2h = 0.5 / h;
    const Float64 dhdx = ( hR - hL ) * inv2h;
    const Float64 dhdz = ( hU - hD ) * inv2h;

    const Float64 nx = -dhdx;
    const Float64 ny = 1.0;
    const Float64 nz = -dhdz;
    const Float64 invLen = 1.0 / ::sqrt( nx * nx + ny * ny + nz * nz );

    outNx = nx * invLen;
    outNy = ny * invLen;
    outNz = nz * invLen;
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsShallowWater::ComputeTotalEnergy( void ) const
{
    if ( !m_initialized )
        return 0.0;

    const UInt32 nx = m_config.nx;
    const UInt32 nz = m_config.nz;
    const Float64 h = m_config.cellSize;
    const Float64 invH = 1.0 / h;
    const Float64 cellArea = h * h;
    const Float64 c2 = m_config.waveSpeed * m_config.waveSpeed;

    Float64 kinetic = 0.0;
    if ( m_hasLastDt && m_lastSubDt > 0.0 )
    {
        const Float64 invDt = 1.0 / m_lastSubDt;
        for ( UInt32 i = 0U; i < m_cellCount; ++i )
        {
            const Float64 vel = ( m_curr[ i ] - m_prev[ i ] ) * invDt;
            kinetic += 0.5 * vel * vel * cellArea;
        }
    }

    Float64 potential = 0.0;
    for ( UInt32 z = 0U; z < nz; ++z )
    {
        const UInt32 row = z * nx;
        for ( UInt32 x = 0U; x < nx; ++x )
        {
            const Float64 hC = m_curr[ row + x ];
            if ( x + 1U < nx )
            {
                const Float64 dhdx = ( m_curr[ row + x + 1U ] - hC ) * invH;
                potential += 0.5 * c2 * dhdx * dhdx * cellArea;
            }
            if ( z + 1U < nz )
            {
                const Float64 dhdz = ( m_curr[ row + nx + x ] - hC ) * invH;
                potential += 0.5 * c2 * dhdz * dhdz * cellArea;
            }
        }
    }

    return kinetic + potential;
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsShallowWater::GetMaxAbsHeight( void ) const
{
    if ( !m_initialized )
        return 0.0;

    Float64 maxH = 0.0;
    for ( UInt32 i = 0U; i < m_cellCount; ++i )
    {
        const Float64 ah = FluidAbsF64( m_curr[ i ] );
        if ( ah > maxH )
        {
            maxH = ah;
        }
    }
    return maxH;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace PHYSICS */
} /* namespace GUCEF */
