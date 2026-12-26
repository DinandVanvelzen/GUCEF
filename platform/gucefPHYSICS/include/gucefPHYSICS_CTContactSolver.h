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

#ifndef GUCEF_PHYSICS_CTCONTACTSOLVER_H
#define GUCEF_PHYSICS_CTCONTACTSOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#include "gucefPHYSICS_CIPhysicsParallelExecutor.h"
#define GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#endif /* GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H
#include "gucefPHYSICS_CTPhysicsWorldSettings.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H ? */

#ifndef GUCEF_PHYSICS_CTSOLVERSET_H
#include "gucefPHYSICS_CTSolverSet.h"
#define GUCEF_PHYSICS_CTSOLVERSET_H
#endif /* GUCEF_PHYSICS_CTSOLVERSET_H ? */

#ifndef GUCEF_PHYSICS_CTCONTACTCACHE_H
#include "gucefPHYSICS_CTContactCache.h"
#define GUCEF_PHYSICS_CTCONTACTCACHE_H
#endif /* GUCEF_PHYSICS_CTCONTACTCACHE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSMATERIAL_H
#include "gucefPHYSICS_CTPhysicsMaterial.h"
#define GUCEF_PHYSICS_CTPHYSICSMATERIAL_H
#endif /* GUCEF_PHYSICS_CTPHYSICSMATERIAL_H ? */

#ifndef GUCEF_PHYSICS_CTCONSTRAINTGRAPH_H
#include "gucefPHYSICS_CTConstraintGraph.h"
#define GUCEF_PHYSICS_CTCONSTRAINTGRAPH_H
#endif /* GUCEF_PHYSICS_CTCONSTRAINTGRAPH_H ? */

#ifndef GUCEF_PHYSICS_CTCONTACTMODIFIER_H
#include "gucefPHYSICS_CTContactModifier.h"
#define GUCEF_PHYSICS_CTCONTACTMODIFIER_H
#endif /* GUCEF_PHYSICS_CTCONTACTMODIFIER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H
#include "gucefPHYSICS_CTPhysicsStepEvents.h"
#define GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Metadata accessor supplied by CTPhysicsWorld during contact solver preparation */
template < typename T, typename TPosition = T >
class IContactSolverBodyAccessor
{
    public:

    typedef MATH::CTTransform3D< T, TPosition > TWorldTransform;

    virtual ~IContactSolverBodyAccessor() {}

    virtual bool GetContactMetadata( const SPhysicsObjectId& bodyId,
                                     const SPhysicsObjectId& colliderId,
                                     TPhysicsBodyType& outBodyType,
                                     UInt32& outAwakeSlot,
                                     UInt64& outUserId,
                                     UInt32& outColliderFlags,
                                     CTPhysicsMaterial< T >& outMaterial,
                                     TWorldTransform& outColliderWorldTransform ) const = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  Soft-step sequential impulse contact solver (Catto soft step; design §6.9).
 *  Supports sub-stepping, bias relaxation passes, isotropic Coulomb friction,
 *  rolling resistance, post-substep restitution, DOF locks, contact modification,
 *  hit events, and per-manifold contact force reports.
 *  Constraints within each colour bucket [0..23] share no dynamic bodies and are
 *  solved in parallel deterministically; overflow bucket 24 is solved serially.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTContactSolver
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef CTPhysicsKindTraits< T > TKindTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTPoint3D< TPosition > TPosPoint3;
    typedef MATH::CTMatrix3D< T > TMatrix3;
    typedef CTSolverSet< T, TPosition > TSolverSet;
    typedef CTContactCache< T > TContactCache;
    typedef CTPhysicsWorldSettings< T > TSettings;
    typedef CTContactModifier< T, TPosition > TContactModifier;
    typedef CTPhysicsStepEvents< T, TPosition > TStepEvents;
    typedef IContactSolverBodyAccessor< T, TPosition > TBodyAccessor;

    enum { InvalidSlot = 0xFFFFFFFFU };

    CTContactSolver( void );
    ~CTContactSolver();

    void Clear( void );
    void Reserve( UInt32 contactCapacity, UInt32 bodyCapacity );

    void Prepare( TContactCache& contactCache,
                  const TSolverSet& awake,
                  const TBodyAccessor& bodyAccessor,
                  TContactModifier* modifier,
                  const TSettings& settings,
                  UInt32 bodyCapacity,
                  const T& fullTimeStep,
                  const T& subStepDt,
                  CConstraintGraph& constraintGraph );

    void ResetSubStepDeltas( UInt32 awakeCount );
    void AccumulateBodyDelta( UInt32 awakeSlot, const TVector3& deltaPos, const TVector3& deltaAngle );

    void WarmStart( TSolverSet& awake,
                    const CConstraintGraph& constraintGraph,
                    CIPhysicsParallelExecutor* executor,
                    UInt32 minParallelBatch );

    void SolveVelocities( TSolverSet& awake,
                          const CConstraintGraph& constraintGraph,
                          const T& subStepDt,
                          const T& linearSlop,
                          const T& maxPushVelocity,
                          bool useBias,
                          CIPhysicsParallelExecutor* executor,
                          UInt32 minParallelBatch );

    void ApplyRestitution( TSolverSet& awake,
                           const CConstraintGraph& constraintGraph,
                           const T& restitutionThreshold,
                           CIPhysicsParallelExecutor* executor,
                           UInt32 minParallelBatch );

    void StoreImpulsesAndReports( TContactCache& contactCache,
                                  const T& subStepDt,
                                  const T& hitEventThreshold,
                                  TStepEvents& stepEvents );

    UInt32 GetConstraintCount( void ) const { return static_cast< UInt32 >( m_constraints.size() ); }
    bool ValidateGraph( const CConstraintGraph& constraintGraph ) const;

    void SetUseWideSolver( bool enabled ) { m_useWideSolver = enabled; }
    bool GetUseWideSolver( void ) const { return m_useWideSolver; }

    private:

    // GUCEF_STRUCT_JUSTIFIED: solver-internal contact point working record POD
    struct SPreparedPoint
    {
        TVector3 rA;
        TVector3 rB;
        T baseSeparation;
        T normalMass;
        T tangentMass1;
        T tangentMass2;
        T normalImpulse;
        T tangentImpulse1;
        T tangentImpulse2;
        T rollingImpulse;
        T preSolveNormalSpeed;
        T totalNormalImpulse;
        T maxNormalImpulse;
        T totalTangentImpulse1;
        T totalTangentImpulse2;
        T initialNormalImpulse;
        T initialTangentImpulse1;
        T initialTangentImpulse2;
        T initialRollingImpulse;
        TPosPoint3 worldPoint;

        SPreparedPoint( void )
            : rA()
            , rB()
            , baseSeparation( TMathTraits::Zero() )
            , normalMass( TMathTraits::Zero() )
            , tangentMass1( TMathTraits::Zero() )
            , tangentMass2( TMathTraits::Zero() )
            , normalImpulse( TMathTraits::Zero() )
            , tangentImpulse1( TMathTraits::Zero() )
            , tangentImpulse2( TMathTraits::Zero() )
            , rollingImpulse( TMathTraits::Zero() )
            , preSolveNormalSpeed( TMathTraits::Zero() )
            , totalNormalImpulse( TMathTraits::Zero() )
            , maxNormalImpulse( TMathTraits::Zero() )
            , totalTangentImpulse1( TMathTraits::Zero() )
            , totalTangentImpulse2( TMathTraits::Zero() )
            , initialNormalImpulse( TMathTraits::Zero() )
            , initialTangentImpulse1( TMathTraits::Zero() )
            , initialTangentImpulse2( TMathTraits::Zero() )
            , initialRollingImpulse( TMathTraits::Zero() )
            , worldPoint()
        {
        }
    };

    // GUCEF_STRUCT_JUSTIFIED: solver-internal contact constraint working record
    struct SPreparedContact
    {
        UInt32 contactIndex;
        UInt64 pairKey;
        UInt32 bodyIndexA;
        UInt32 bodyIndexB;
        SPhysicsObjectId bodyIdA;
        SPhysicsObjectId bodyIdB;
        SPhysicsObjectId colliderIdA;
        SPhysicsObjectId colliderIdB;
        UInt64 userIdA;
        UInt64 userIdB;
        UInt32 materialIdA;
        UInt32 materialIdB;
        UInt32 slotA;
        UInt32 slotB;
        TPhysicsBodyType bodyTypeA;
        TPhysicsBodyType bodyTypeB;
        TVector3 invMassA;
        TVector3 invMassB;
        TMatrix3 invInertiaA;
        TMatrix3 invInertiaB;
        TVector3 normal;
        TVector3 tangent1;
        TVector3 tangent2;
        T friction;
        T restitution;
        T rollingResistance;
        TVector3 surfaceVelocity;
        UInt8 colorIndex;
        bool enabled;
        bool wantsHitEvent;
        bool wantsForceReport;
        UInt32 pointCount;
        SPreparedPoint points[ 4 ];

        SPreparedContact( void )
            : contactIndex( 0 )
            , pairKey( 0 )
            , bodyIndexA( 0 )
            , bodyIndexB( 0 )
            , bodyIdA( SPhysicsObjectId::Invalid() )
            , bodyIdB( SPhysicsObjectId::Invalid() )
            , colliderIdA( SPhysicsObjectId::Invalid() )
            , colliderIdB( SPhysicsObjectId::Invalid() )
            , userIdA( 0 )
            , userIdB( 0 )
            , materialIdA( 0 )
            , materialIdB( 0 )
            , slotA( InvalidSlot )
            , slotB( InvalidSlot )
            , bodyTypeA( PHYSICSBODYTYPE_STATIC )
            , bodyTypeB( PHYSICSBODYTYPE_STATIC )
            , invMassA()
            , invMassB()
            , invInertiaA( TMatrix3::Zero() )
            , invInertiaB( TMatrix3::Zero() )
            , normal()
            , tangent1()
            , tangent2()
            , friction( TMathTraits::Zero() )
            , restitution( TMathTraits::Zero() )
            , rollingResistance( TMathTraits::Zero() )
            , surfaceVelocity()
            , colorIndex( 0xFFU )
            , enabled( true )
            , wantsHitEvent( false )
            , wantsForceReport( false )
            , pointCount( 0 )
        {
        }
    };

    class CWarmStartChunkBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CWarmStartChunkBody( CTContactSolver& solver, TSolverSet& awake, const GUCEF::vector< UInt32 >& bucket, UInt32 blockSize );
        virtual ~CWarmStartChunkBody() GUCEF_VIRTUAL_OVERRIDE {}
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        CTContactSolver& m_solver;
        TSolverSet& m_awake;
        const GUCEF::vector< UInt32 >& m_bucket;
        UInt32 m_blockSize;
    };

    class CSolveChunkBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CSolveChunkBody( CTContactSolver& solver, TSolverSet& awake, const GUCEF::vector< UInt32 >& bucket, UInt32 blockSize, const T& subStepDt, const T& linearSlop, const T& maxPushVel, bool useBias );
        virtual ~CSolveChunkBody() GUCEF_VIRTUAL_OVERRIDE {}
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        CTContactSolver& m_solver;
        TSolverSet& m_awake;
        const GUCEF::vector< UInt32 >& m_bucket;
        UInt32 m_blockSize;
        T m_subStepDt;
        T m_linearSlop;
        T m_maxPushVel;
        bool m_useBias;
    };

    class CRestitutionChunkBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CRestitutionChunkBody( CTContactSolver& solver, TSolverSet& awake, const GUCEF::vector< UInt32 >& bucket, UInt32 blockSize, const T& restitutionThreshold );
        virtual ~CRestitutionChunkBody() GUCEF_VIRTUAL_OVERRIDE {}
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        CTContactSolver& m_solver;
        TSolverSet& m_awake;
        const GUCEF::vector< UInt32 >& m_bucket;
        UInt32 m_blockSize;
        T m_restitutionThreshold;
    };

    static void BuildTangentBasis( const TVector3& normal, TVector3& outT1, TVector3& outT2 );
    static TVector3 ComputeDofInvMass( const T& invMass, UInt32 dofMask );
    static TMatrix3 ComputeDofInvInertia( const TMatrix3& worldInvI, UInt32 dofMask );
    static T ComputeEffectiveMass( const SPreparedContact& c, const TVector3& rA, const TVector3& rB, const TVector3& axis );

    void WarmStartConstraint( TSolverSet& awake, UInt32 idx );
    void SolveConstraint( TSolverSet& awake, UInt32 idx, const T& subStepDt, const T& linearSlop, const T& maxPushVel, bool useBias );
    void SolveRange( TSolverSet& awake, const GUCEF::vector< UInt32 >& bucket, UInt32 begin, UInt32 end, const T& subStepDt, const T& linearSlop, const T& maxPushVel, bool useBias, bool allowWide );
    void ApplyRestitutionConstraint( TSolverSet& awake, UInt32 idx, const T& restitutionThreshold );

    CTContactSolver( const CTContactSolver& src );
    CTContactSolver& operator=( const CTContactSolver& src );

    GUCEF::vector< SPreparedContact > m_constraints;
    GUCEF::vector< UInt32 > m_sortedConstraintIndices;
    GUCEF::vector< TVector3 > m_deltaPositions;
    GUCEF::vector< TVector3 > m_deltaAngles;
    GUCEF::vector< UInt32 > m_valBodyA;
    GUCEF::vector< UInt32 > m_valBodyB;
    GUCEF::vector< TPhysicsBodyType > m_valTypeA;
    GUCEF::vector< TPhysicsBodyType > m_valTypeB;

    T m_biasRate;
    T m_massScale;
    T m_impulseScale;
    bool m_isFirstSubStep;
    bool m_useWideSolver;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTContactSolver< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTContactSolver< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTContactSolver< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTContactSolver< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTCONTACTSOLVER_H ? */
