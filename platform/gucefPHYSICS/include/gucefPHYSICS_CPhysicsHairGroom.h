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

#ifndef GUCEF_PHYSICS_CPHYSICSHAIRGROOM_H
#define GUCEF_PHYSICS_CPHYSICSHAIRGROOM_H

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

// GUCEF_STRUCT_JUSTIFIED: lightweight 3D double-precision vector POD for hair groom particles
struct SHairVec3
{
    Float64 x;
    Float64 y;
    Float64 z;

    SHairVec3( void )
        : x( 0.0 )
        , y( 0.0 )
        , z( 0.0 )
    {
    }

    SHairVec3( Float64 px, Float64 py, Float64 pz )
        : x( px )
        , y( py )
        , z( pz )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD capsule collider descriptor for head and body collision pushout
struct SHairCapsuleCollider
{
    SHairVec3 a;
    SHairVec3 b;
    Float64 radius;

    SHairCapsuleCollider( void )
        : a()
        , b()
        , radius( 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD descriptor defining a simulated hair guide strand and material curves
struct SHairStrandDesc
{
    GUCEF::vector< SHairVec3 > restPositions;
    Float64 rootToTipStiffnessRoot;
    Float64 rootToTipStiffnessTip;
    Float64 dampingRoot;
    Float64 dampingTip;
    Float64 clumpWeight;
    UInt32 clumpGuideIndex;

    SHairStrandDesc( void )
        : restPositions()
        , rootToTipStiffnessRoot( 1.0 )
        , rootToTipStiffnessTip( 0.25 )
        , dampingRoot( 0.08 )
        , dampingTip( 0.02 )
        , clumpWeight( 0.0 )
        , clumpGuideIndex( 0xFFFFFFFFU )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD binding record mapping a rendered child strand to two guide strands
struct SHairChildStrandBind
{
    UInt32 guideA;
    UInt32 guideB;
    Float64 weightA;
    Float64 offsetX;
    Float64 offsetY;
    Float64 offsetZ;

    SHairChildStrandBind( void )
        : guideA( 0U )
        , guideB( 0U )
        , weightA( 1.0 )
        , offsetX( 0.0 )
        , offsetY( 0.0 )
        , offsetZ( 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD global solver configuration for CPhysicsHairGroom
struct SHairGroomConfig
{
    SHairVec3 gravity;
    SHairVec3 wind;
    Float64 windTurbulence;
    UInt32 solverIterations;
    Float64 maxStretchRatio;
    Float64 rootPinStiffness;

    SHairGroomConfig( void )
        : gravity( 0.0, -9.81, 0.0 )
        , wind( 0.0, 0.0, 0.0 )
        , windTurbulence( 0.0 )
        , solverIterations( 8U )
        , maxStretchRatio( 1.05 )
        , rootPinStiffness( 1.0 )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  XPBD guide-strand hair groom simulator with root-to-tip stiffness and
 *  damping curves, strand clumping, deterministic wind turbulence,
 *  capsule-chain collision pushout, and interpolated child strands.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsHairGroom
{
    public:

    CPhysicsHairGroom( void );
    ~CPhysicsHairGroom();

    void Reset( void );

    void SetConfig( const SHairGroomConfig& config );
    const SHairGroomConfig& GetConfig( void ) const;

    UInt32 AddGuideStrand( const SHairStrandDesc& desc );

    void AddCapsuleCollider( const SHairCapsuleCollider& collider );
    void ClearCapsuleColliders( void );
    void UpdateCapsuleCollider( UInt32 index, const SHairCapsuleCollider& collider );

    UInt32 AddChildStrand( const SHairChildStrandBind& bind );

    void Step( Float64 dt );

    void SetRootPosition( UInt32 guideIndex, const SHairVec3& rootPos );

    UInt32 GetGuideStrandCount( void ) const;
    UInt32 GetGuideParticleCount( UInt32 guideIndex ) const;
    SHairVec3 GetGuideParticlePosition( UInt32 guideIndex, UInt32 particleIndex ) const;
    void GetGuideStrandPositions( UInt32 guideIndex, GUCEF::vector< SHairVec3 >& outPositions ) const;

    UInt32 GetChildStrandCount( void ) const;
    void EvaluateChildStrand( UInt32 childIndex, GUCEF::vector< SHairVec3 >& outPositions ) const;

    Float64 GetMaxStretchError( void ) const;
    Float64 GetSimTime( void ) const;

    private:

    // GUCEF_STRUCT_JUSTIFIED: internal per-guide-strand XPBD simulation state
    struct SGuideStrandState
    {
        GUCEF::vector< SHairVec3 > positions;
        GUCEF::vector< SHairVec3 > prevPositions;
        GUCEF::vector< SHairVec3 > velocities;
        GUCEF::vector< Float64 > restLengths;
        GUCEF::vector< Float64 > invMass;
        GUCEF::vector< Float64 > lambdas;
        SHairVec3 rootTarget;
        Float64 rootToTipStiffnessRoot;
        Float64 rootToTipStiffnessTip;
        Float64 dampingRoot;
        Float64 dampingTip;
        Float64 clumpWeight;
        UInt32 clumpGuideIndex;

        SGuideStrandState( void )
            : positions()
            , prevPositions()
            , velocities()
            , restLengths()
            , invMass()
            , lambdas()
            , rootTarget()
            , rootToTipStiffnessRoot( 1.0 )
            , rootToTipStiffnessTip( 0.25 )
            , dampingRoot( 0.08 )
            , dampingTip( 0.02 )
            , clumpWeight( 0.0 )
            , clumpGuideIndex( 0xFFFFFFFFU )
        {
        }
    };

    SHairGroomConfig m_config;
    GUCEF::vector< SGuideStrandState > m_guideStrands;
    GUCEF::vector< SHairCapsuleCollider > m_colliders;
    GUCEF::vector< SHairChildStrandBind > m_childStrands;
    GUCEF::vector< SHairVec3 > m_meanScratch;
    GUCEF::vector< UInt32 > m_meanCountScratch;
    Float64 m_simTime;
    Float64 m_maxStretchError;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace PHYSICS */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSHAIRGROOM_H ? */
