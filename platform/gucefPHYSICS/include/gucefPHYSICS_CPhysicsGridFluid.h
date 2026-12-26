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

#ifndef GUCEF_PHYSICS_CPHYSICSGRIDFLUID_H
#define GUCEF_PHYSICS_CPHYSICSGRIDFLUID_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Boundary behavior for the 2D shallow water heightfield solver.
 */
enum EShallowWaterBoundary
{
    SHALLOWWATER_BOUNDARY_REFLECT = 0,
    SHALLOWWATER_BOUNDARY_OPEN = 1
};

// GUCEF_STRUCT_JUSTIFIED: POD configuration descriptor for Eulerian grid fluid solver
struct SGridFluidConfig
{
    UInt32 nx;
    UInt32 ny;
    UInt32 nz;
    Float64 cellSize;
    Float64 buoyancyAlpha;
    Float64 buoyancyBeta;
    Float64 ambientTemperature;
    Float64 vorticityStrength;
    Float64 velocityDamping;
    Float64 densityDamping;
    Float64 temperatureDamping;
    UInt32 pressureIterations;
    bool useGaussSeidel;
    bool closedBounds;

    SGridFluidConfig( void )
        : nx( 16U )
        , ny( 16U )
        , nz( 16U )
        , cellSize( 1.0 )
        , buoyancyAlpha( 0.1 )
        , buoyancyBeta( 0.5 )
        , ambientTemperature( 0.0 )
        , vorticityStrength( 0.0 )
        , velocityDamping( 0.01 )
        , densityDamping( 0.01 )
        , temperatureDamping( 0.01 )
        , pressureIterations( 20U )
        , useGaussSeidel( true )
        , closedBounds( true )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD configuration descriptor for 2D shallow water heightfield solver
struct SShallowWaterConfig
{
    UInt32 nx;
    UInt32 nz;
    Float64 cellSize;
    Float64 waveSpeed;
    Float64 damping;
    Float64 maxCfl;
    EShallowWaterBoundary boundaryMode;

    SShallowWaterConfig( void )
        : nx( 64U )
        , nz( 64U )
        , cellSize( 1.0 )
        , waveSpeed( 2.0 )
        , damping( 0.02 )
        , maxCfl( 0.5 )
        , boundaryMode( SHALLOWWATER_BOUNDARY_REFLECT )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Eulerian Stable-Fluids grid solver supporting both 2D XZ slice mode
 *  (ny == 1) and full 3D grids (ny > 1). Implements thermal/density buoyancy,
 *  vorticity confinement, semi-Lagrangian advection, damping, and Jacobi or
 *  Gauss-Seidel pressure projection.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsGridFluid
{
    public:

    CPhysicsGridFluid( void );
    ~CPhysicsGridFluid();

    bool Initialize( const SGridFluidConfig& config );
    void Reset( void );

    UInt32 GetNx( void ) const;
    UInt32 GetNy( void ) const;
    UInt32 GetNz( void ) const;
    UInt32 GetCellCount( void ) const;
    Float64 GetCellSize( void ) const;

    void AddDensity( UInt32 x, UInt32 y, UInt32 z, Float64 amount );
    void AddTemperature( UInt32 x, UInt32 y, UInt32 z, Float64 amount );
    void AddVelocity( UInt32 x, UInt32 y, UInt32 z, Float64 vx, Float64 vy, Float64 vz );

    void Step( Float64 dt );

    Float64 GetDensity( UInt32 x, UInt32 y, UInt32 z ) const;
    Float64 GetTemperature( UInt32 x, UInt32 y, UInt32 z ) const;
    Float64 GetPressure( UInt32 x, UInt32 y, UInt32 z ) const;
    void GetVelocity( UInt32 x, UInt32 y, UInt32 z, Float64& outVx, Float64& outVy, Float64& outVz ) const;

    Float64 ComputeTotalDensity( void ) const;
    Float64 ComputeMaxDivergence( void ) const;

    private:

    UInt32 CellIndex( UInt32 x, UInt32 y, UInt32 z ) const;
    bool IsInBounds( UInt32 x, UInt32 y, UInt32 z ) const;
    Float64 SampleField( const GUCEF::vector< Float64 >& field, Float64 x, Float64 y, Float64 z ) const;
    void ApplyVelocityBounds( void );
    void ApplyScalarBounds( GUCEF::vector< Float64 >& field, Float64 openFillValue );
    void ApplyVorticityConfinement( Float64 dt );
    void AdvectVectorField( Float64 dt );
    void AdvectScalarField( const GUCEF::vector< Float64 >& src, GUCEF::vector< Float64 >& dst, Float64 dt, Float64 openFillValue );
    void Project( void );

    SGridFluidConfig m_config;
    bool m_initialized;
    UInt32 m_cellCount;

    GUCEF::vector< Float64 > m_vx;
    GUCEF::vector< Float64 > m_vy;
    GUCEF::vector< Float64 > m_vz;
    GUCEF::vector< Float64 > m_vxTmp;
    GUCEF::vector< Float64 > m_vyTmp;
    GUCEF::vector< Float64 > m_vzTmp;
    GUCEF::vector< Float64 > m_density;
    GUCEF::vector< Float64 > m_densityTmp;
    GUCEF::vector< Float64 > m_temperature;
    GUCEF::vector< Float64 > m_temperatureTmp;
    GUCEF::vector< Float64 > m_pressure;
    GUCEF::vector< Float64 > m_pressureTmp;
    GUCEF::vector< Float64 > m_divergence;
    GUCEF::vector< Float64 > m_curlX;
    GUCEF::vector< Float64 > m_curlY;
    GUCEF::vector< Float64 > m_curlZ;
    GUCEF::vector< Float64 > m_curlMag;
};

/*-------------------------------------------------------------------------*/

/**
 *  CFL-safe 2D shallow water heightfield wave solver using an explicit
 *  finite-difference wave equation with automatic substepping, damping,
 *  and reflective or Mur absorbing open boundaries.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsShallowWater
{
    public:

    CPhysicsShallowWater( void );
    ~CPhysicsShallowWater();

    bool Initialize( const SShallowWaterConfig& config );
    void Reset( void );

    UInt32 GetNx( void ) const;
    UInt32 GetNz( void ) const;
    Float64 GetCellSize( void ) const;

    void AddImpulse( UInt32 x, UInt32 z, Float64 heightDelta );
    void StampWake( Float64 worldX, Float64 worldZ, Float64 radius, Float64 strength );

    void Step( Float64 dt );

    Float64 GetHeightAtCell( UInt32 x, UInt32 z ) const;
    Float64 SampleHeight( Float64 worldX, Float64 worldZ ) const;
    void SampleNormal( Float64 worldX, Float64 worldZ, Float64& outNx, Float64& outNy, Float64& outNz ) const;

    Float64 ComputeTotalEnergy( void ) const;
    Float64 GetMaxAbsHeight( void ) const;

    private:

    SShallowWaterConfig m_config;
    bool m_initialized;
    bool m_hasLastDt;
    Float64 m_lastSubDt;
    UInt32 m_cellCount;

    GUCEF::vector< Float64 > m_prev;
    GUCEF::vector< Float64 > m_curr;
    GUCEF::vector< Float64 > m_next;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace PHYSICS */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSGRIDFLUID_H ? */
