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

#ifndef GUCEF_PHYSICS_CTPHYSICSFLUIDSYSTEM_H
#define GUCEF_PHYSICS_CTPHYSICSFLUIDSYSTEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTDEFORMABLESOLVER_H
#include "gucefPHYSICS_CTDeformableSolver.h"
#define GUCEF_PHYSICS_CTDEFORMABLESOLVER_H
#endif /* GUCEF_PHYSICS_CTDEFORMABLESOLVER_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSPARTICLEPHASEPARAMS_H
#include "gucefPHYSICS_SPhysicsParticlePhaseParams.h"
#define GUCEF_PHYSICS_SPHYSICSPARTICLEPHASEPARAMS_H
#endif /* GUCEF_PHYSICS_SPHYSICSPARTICLEPHASEPARAMS_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSFLUIDDESC_H
#include "gucefPHYSICS_SPhysicsFluidDesc.h"
#define GUCEF_PHYSICS_SPHYSICSFLUIDDESC_H
#endif /* GUCEF_PHYSICS_SPHYSICSFLUIDDESC_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSFOAMSPRAYPARTICLE_H
#include "gucefPHYSICS_SPhysicsFoamSprayParticle.h"
#define GUCEF_PHYSICS_SPHYSICSFOAMSPRAYPARTICLE_H
#endif /* GUCEF_PHYSICS_SPHYSICSFOAMSPRAYPARTICLE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition > class CTPhysicsWorld;
template < typename T, typename TPosition > class CTPhysicsForceFieldManager;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Multi-phase Position-Based Fluids (PBF/SPH) and granular particle solver
 *  with normalized dimensionless Poly6/Spiky kernels (Q32.32-safe), tensile
 *  repulsion, XSPH viscosity, vorticity confinement, granular Coulomb static
 *  friction & cohesion, two-way rigid coupling, and bounded foam/spray
 *  emission ring buffer (design §25).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsFluidSystem
{
    public:

    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef SPhysicsParticlePhaseParams< T > TPhaseParams;
    typedef SPhysicsFluidDesc< T > TDesc;
    typedef SPhysicsFoamSprayParticle< T > TFoamParticle;
    typedef SPhysicsDeformableColliderProxy< T > TColliderProxy;
    typedef CTDeformableSolver< T, TPosition > TSolver;
    typedef CTPhysicsWorld< T, TPosition > TWorld;
    typedef CTPhysicsForceFieldManager< T, TPosition > TForceFieldManager;

    CTPhysicsFluidSystem( void );
    ~CTPhysicsFluidSystem();

    void Clear( void );

    void SetDesc( const TDesc& desc );
    const TDesc& GetDesc( void ) const { return m_desc; }

    UInt32 AddPhase( const TPhaseParams& params );
    void SetPhase( UInt32 phaseId, const TPhaseParams& params );
    const TPhaseParams& GetPhase( UInt32 phaseId ) const;

    UInt32 AddParticle( const TVector3& pos, const TVector3& vel = TVector3(), UInt32 phaseId = 0U );
    void EmitBlock( const TVector3& minCorner,
                    UInt32 countX,
                    UInt32 countY,
                    UInt32 countZ,
                    const T& spacing,
                    UInt32 phaseId = 0U );

    void AddColliderProxy( const TColliderProxy& proxy );
    void ClearColliderProxies( void );

    void Step( const T& dt,
               TWorld* world = GUCEF_NULL,
               const TForceFieldManager* forceFields = GUCEF_NULL );

    UInt32 GetParticleCount( void ) const { return static_cast< UInt32 >( m_positions.size() ); }
    TVector3 GetParticlePosition( UInt32 idx ) const;
    TVector3 GetParticleVelocity( UInt32 idx ) const;
    T GetParticleDensityRatio( UInt32 idx ) const;
    T ComputeMaxDensityError( void ) const;

    UInt32 GetFoamCapacity( void ) const { return static_cast< UInt32 >( m_foamBuffer.size() ); }
    UInt32 GetActiveFoamCount( void ) const;
    const TFoamParticle& GetFoamParticle( UInt32 idx ) const;

    UInt64 ComputeStateHash( void ) const;

    private:

    static const UInt32 HashTableSize = 4096U;

    void RebuildSpatialHash( const T& cellSize );
    void SolveGranularPair( UInt32 i, UInt32 j, const TPhaseParams& pI, const TPhaseParams& pJ );
    void EnforceContainerBounds( UInt32 i, const TPhaseParams& phase );
    void EmitFoam( const TVector3& pos, const TVector3& vel, TPhysicsFoamParticleKind kind );
    void TryBatchPredict( const T& h );

    TDesc m_desc;
    TSolver m_solver;
    GUCEF::vector< TPhaseParams > m_phases;
    GUCEF::vector< TColliderProxy > m_colliders;

    GUCEF::vector< TVector3 > m_positions;
    GUCEF::vector< TVector3 > m_predPositions;
    GUCEF::vector< TVector3 > m_velocities;
    GUCEF::vector< T > m_densityRatios;
    GUCEF::vector< T > m_lambdas;
    GUCEF::vector< TVector3 > m_deltaPos;
    GUCEF::vector< TVector3 > m_vorticity;
    GUCEF::vector< UInt32 > m_phaseIds;
    GUCEF::vector< UInt32 > m_flags;

    GUCEF::vector< Int32 > m_hashCellHead;
    GUCEF::vector< Int32 > m_hashNext;

    GUCEF::vector< TFoamParticle > m_foamBuffer;
    UInt32 m_foamCursor;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsFluidSystem< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsFluidSystem< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsFluidSystem< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsFluidSystem< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSFLUIDSYSTEM_H ? */
