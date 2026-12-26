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

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H
#include "gucefPHYSICS_CTPhysicsWorldSettings.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H ? */

#ifndef GUCEF_PHYSICS_CTSOLVERSET_H
#include "gucefPHYSICS_CTSolverSet.h"
#define GUCEF_PHYSICS_CTSOLVERSET_H
#endif /* GUCEF_PHYSICS_CTSOLVERSET_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSTEPCONTEXT_H
#include "gucefPHYSICS_CTPhysicsStepContext.h"
#define GUCEF_PHYSICS_CTPHYSICSSTEPCONTEXT_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSTEPCONTEXT_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSSTEPSTATISTICS_H
#include "gucefPHYSICS_CPhysicsStepStatistics.h"
#define GUCEF_PHYSICS_CPHYSICSSTEPSTATISTICS_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTEPSTATISTICS_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSSTATEHEADER_H
#include "gucefPHYSICS_SPhysicsStateHeader.h"
#define GUCEF_PHYSICS_SPHYSICSSTATEHEADER_H
#endif /* GUCEF_PHYSICS_SPHYSICSSTATEHEADER_H ? */

#ifndef GUCEF_PHYSICS_CTBROADPHASE_H
#include "gucefPHYSICS_CTBroadphase.h"
#define GUCEF_PHYSICS_CTBROADPHASE_H
#endif /* GUCEF_PHYSICS_CTBROADPHASE_H ? */

#ifndef GUCEF_PHYSICS_CTNARROWPHASE_H
#include "gucefPHYSICS_CTNarrowphase.h"
#define GUCEF_PHYSICS_CTNARROWPHASE_H
#endif /* GUCEF_PHYSICS_CTNARROWPHASE_H ? */

#ifndef GUCEF_PHYSICS_CTISLANDMANAGER_H
#include "gucefPHYSICS_CTIslandManager.h"
#define GUCEF_PHYSICS_CTISLANDMANAGER_H
#endif /* GUCEF_PHYSICS_CTISLANDMANAGER_H ? */

#ifndef GUCEF_PHYSICS_CTCONSTRAINTGRAPH_H
#include "gucefPHYSICS_CTConstraintGraph.h"
#define GUCEF_PHYSICS_CTCONSTRAINTGRAPH_H
#endif /* GUCEF_PHYSICS_CTCONSTRAINTGRAPH_H ? */

#ifndef GUCEF_PHYSICS_CTCONTACTSOLVER_H
#include "gucefPHYSICS_CTContactSolver.h"
#define GUCEF_PHYSICS_CTCONTACTSOLVER_H
#endif /* GUCEF_PHYSICS_CTCONTACTSOLVER_H ? */

#ifndef GUCEF_PHYSICS_CTJOINTSOLVER_H
#include "gucefPHYSICS_CTJointSolver.h"
#define GUCEF_PHYSICS_CTJOINTSOLVER_H
#endif /* GUCEF_PHYSICS_CTJOINTSOLVER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSJOINT_H
#include "gucefPHYSICS_CTPhysicsJoint.h"
#define GUCEF_PHYSICS_CTPHYSICSJOINT_H
#endif /* GUCEF_PHYSICS_CTPHYSICSJOINT_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSBODY_H
#include "gucefPHYSICS_CTPhysicsBody.h"
#define GUCEF_PHYSICS_CTPHYSICSBODY_H
#endif /* GUCEF_PHYSICS_CTPHYSICSBODY_H ? */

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

class CPhysicsStateHasher;
template < typename T, typename TPosition > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsSceneQueries;
template < typename T, typename TPosition > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsDebugDraw;
template < typename T, typename TPosition > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsWorldDescription;

/**
 *  Rigid-body simulation world (design §6, §7, §8, §9, §14).
 *  Wave P2a implements:
 *   - dense body records with LIFO generation-checked id reuse
 *   - solver sets (0 = static, 1 = awake dynamic/kinematic, 2 = sleeping)
 *   - inline + pooled overflow colliders
 *   - CGeoSpace placement sync (sync-in teleports, kinematic derivation, sync-out guard)
 *   - parallel sub-stepped velocity/position integration with DOF locks & optional gyroscopic term
 *   - deterministic FNV-1a 64 state hashing and exact binary snapshot WriteState / ReadState
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsWorld : public CORE::CNotifier
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef CTPhysicsKindTraits< T > TKindTraits;
    typedef CTPhysicsBody< T, TPosition > TBody;
    typedef CTPhysicsBodyDesc< T, TPosition > TBodyDesc;
    typedef CTPhysicsCollider< T > TCollider;
    typedef CTPhysicsColliderDesc< T > TColliderDesc;
    typedef CTPhysicsWorldSettings< T > TSettings;
    typedef CTSolverSet< T, TPosition > TSolverSet;
    typedef CTPhysicsStepContext< T, TPosition > TStepContext;
    typedef CTBroadphase< T, TPosition > TBroadphase;
    typedef CTContactCache< T > TContactCache;
    typedef CTNarrowphase< T, TPosition > TNarrowphase;
    typedef CTContactModifier< T, TPosition > TContactModifier;
    typedef CTPhysicsStepEvents< T, TPosition > TStepEvents;
    typedef CTContactSolver< T, TPosition > TContactSolver;
    typedef CTJointSolver< T, TPosition > TJointSolver;
    typedef CTPhysicsJoint< T, TPosition > TJoint;
    typedef CTJointDescBase< T > TJointDescBase;
    typedef GEOMETRY::CTGeoSpace< TPosition > TSpace;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTPoint3D< TPosition > TPosPoint3;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTMatrix3D< T > TMatrix3;
    typedef MATH::CTTransform3D< T, TPosition > TTransform;
    typedef CTMassProperties< T > TMassProps;

    enum
    {
        SolverSetStatic   = 0U,
        SolverSetAwake    = 1U,
        SolverSetSleeping = 2U
    };

    explicit CTPhysicsWorld( const TSettings& settings = TSettings(), TSpace* simulationSpace = GUCEF_NULL );
    virtual ~CTPhysicsWorld() GUCEF_VIRTUAL_OVERRIDE;

    TSpace& GetSimulationSpace( void ) { return *m_simulationSpace; }
    const TSpace& GetSimulationSpace( void ) const { return *m_simulationSpace; }

    const TSettings& GetSettings( void ) const { return m_settings; }
    bool ApplySettings( const TSettings& settings );

    /*---- Body management ----*/

    TPhysicsResult AddBody( TBody& body, const TBodyDesc& desc );
    TPhysicsResult RemoveBody( TBody& body );
    TBody* FindBody( const SPhysicsObjectId& id ) const;

    UInt32 GetBodyCount( void ) const { return m_liveBodyCount; }
    UInt32 GetBodyRecordCapacity( void ) const { return static_cast< UInt32 >( m_bodyRecords.capacity() ); }
    UInt32 GetAwakeBodyCount( void ) const { return m_solverSets[ SolverSetAwake ].GetCount(); }
    UInt32 GetSleepingBodyCount( void ) const { return m_solverSets[ SolverSetSleeping ].GetCount(); }
    UInt32 GetStaticBodyCount( void ) const { return m_solverSets[ SolverSetStatic ].GetCount(); }
    UInt32 GetColliderCount( void ) const { return m_liveColliderCount; }

    const GUCEF::vector< SPhysicsObjectId >& GetMovedBodies( void ) const { return m_movedBodies; }

    /*---- Simulation step ----*/

    TPhysicsResult Step( const T& timeStep );
    bool IsStepInProgress( void ) const { return m_stepInProgress; }
    bool IsSyncingOut( void ) const { return m_syncingOut; }

    const CPhysicsStepStatistics& GetStepStatistics( void ) const { return m_statistics; }
    UInt64 GetStepCount( void ) const { return m_stepCount; }
    const TStepContext& GetStepContext( void ) const { return m_stepContext; }

    /*---- Collision pipeline accessors (Wave P2b) ----*/

    const TBroadphase& GetBroadphase( void ) const { return m_broadphase; }
    const TContactCache& GetContactCache( void ) const { return m_contactCache; }
    TContactCache& GetContactCacheMutable( void ) { return m_contactCache; }
    const GUCEF::vector< SContactTransition >& GetContactTransitions( void ) const { return m_contactTransitions; }
    const GUCEF::vector< SSensorOverlapTransition >& GetSensorOverlapTransitions( void ) const { return m_sensorTransitions; }

    TPhysicsResult SetBodyPairCollisionExcluded( const SPhysicsObjectId& idA, const SPhysicsObjectId& idB, bool excluded );
    bool IsBodyPairCollisionExcluded( const SPhysicsObjectId& idA, const SPhysicsObjectId& idB ) const;

    /*---- Solver, islands, colouring & events accessors (Wave P3a) ----*/

    void SetContactModifier( TContactModifier* modifier ) { m_contactModifier = modifier; }
    TContactModifier* GetContactModifier( void ) const { return m_contactModifier; }

    const TStepEvents& GetStepEvents( void ) const { return m_stepEvents; }
    const CIslandManager& GetIslandManager( void ) const { return m_islandManager; }
    const CConstraintGraph& GetConstraintGraph( void ) const { return m_constraintGraph; }
    bool ValidateConstraintGraph( void ) const { return m_contactSolver.ValidateGraph( m_constraintGraph ); }

    void SetUseWideContactSolver( bool enabled ) { m_contactSolver.SetUseWideSolver( enabled ); }
    bool GetUseWideContactSolver( void ) const { return m_contactSolver.GetUseWideSolver(); }

    /*---- Joint management (Wave P3b) ----*/

    TPhysicsResult AddJoint( const TJointDescBase& desc, SPhysicsObjectId* outJointId = GUCEF_NULL );
    TJoint CreateJoint( const TJointDescBase& desc );
    TPhysicsResult RemoveJoint( const SPhysicsObjectId& jointId );
    UInt32 GetJointCount( void ) const { return m_jointSolver.GetLiveJointCount(); }
    const TJointSolver& GetJointSolver( void ) const { return m_jointSolver; }
    TJointSolver& GetJointSolverMutable( void ) { return m_jointSolver; }

    /*---- State hash & binary snapshot ----*/

    UInt64 ComputeStateHash( void ) const;
    TPhysicsResult WriteState( CORE::CDynamicBuffer& out ) const;
    TPhysicsResult ReadState( const CORE::CDynamicBuffer& in );

    /*---- Body/world internal services (used by CTPhysicsBody) ----*/

    void NotifyBodyNodeInvalidated( const SPhysicsObjectId& id );
    UInt32 GetBodySolverSetIndex( const SPhysicsObjectId& id ) const;

    TPhysicsResult AddColliderToBody( TBody& body, const TColliderDesc& desc, SPhysicsObjectId* outColliderId );
    TPhysicsResult RemoveColliderFromBody( TBody& body, const SPhysicsObjectId& colliderId );
    const TCollider* GetOverflowCollider( UInt32 poolIndex ) const;

    TPhysicsResult SetBodyTransform( const SPhysicsObjectId& id, const TTransform& simSpaceTransform );
    TTransform GetBodyTransform( const SPhysicsObjectId& id ) const;

    TPhysicsResult SetBodyLinearVelocity( const SPhysicsObjectId& id, const TVector3& velocity );
    TVector3 GetBodyLinearVelocity( const SPhysicsObjectId& id ) const;

    TPhysicsResult SetBodyAngularVelocity( const SPhysicsObjectId& id, const TVector3& angularVelocity );
    TVector3 GetBodyAngularVelocity( const SPhysicsObjectId& id ) const;

    TPhysicsResult AddBodyForce( const SPhysicsObjectId& id, const TVector3& force );
    TPhysicsResult AddBodyTorque( const SPhysicsObjectId& id, const TVector3& torque );
    TPhysicsResult AddBodyImpulse( const SPhysicsObjectId& id, const TVector3& impulse );
    TPhysicsResult AddBodyImpulseAtPoint( const SPhysicsObjectId& id, const TVector3& impulse, const TPosPoint3& simSpacePoint );

    TPhysicsResult SetBodyKinematicTarget( const SPhysicsObjectId& id, const TTransform& targetTransform, const T& timeStep );

    TPhysicsResult SetBodyMassProperties( const SPhysicsObjectId& id, const TMassProps& massProperties );
    TMassProps GetBodyMassProperties( const SPhysicsObjectId& id ) const;

    TPhysicsResult SetBodyDofMask( const SPhysicsObjectId& id, UInt32 dofMask );
    UInt32 GetBodyDofMask( const SPhysicsObjectId& id ) const;

    TPhysicsResult SetBodyGravityScale( const SPhysicsObjectId& id, const T& gravityScale );
    T GetBodyGravityScale( const SPhysicsObjectId& id ) const;

    TPhysicsResult SetBodyLinearDamping( const SPhysicsObjectId& id, const T& damping );
    T GetBodyLinearDamping( const SPhysicsObjectId& id ) const;

    TPhysicsResult SetBodyAngularDamping( const SPhysicsObjectId& id, const T& damping );
    T GetBodyAngularDamping( const SPhysicsObjectId& id ) const;

    TPhysicsResult SetBodyFlags( const SPhysicsObjectId& id, UInt32 flags );
    UInt32 GetBodyFlags( const SPhysicsObjectId& id ) const;

    TPhysicsResult SetBodyMotionQuality( const SPhysicsObjectId& id, TPhysicsMotionQuality motionQuality );
    TPhysicsMotionQuality GetBodyMotionQuality( const SPhysicsObjectId& id ) const;

    TPhysicsResult SetBodyEnabled( const SPhysicsObjectId& id, bool enabled );
    bool IsBodyEnabled( const SPhysicsObjectId& id ) const;

    TPhysicsResult WakeBody( const SPhysicsObjectId& id );
    TPhysicsResult PutBodyToSleep( const SPhysicsObjectId& id );
    bool IsBodySleeping( const SPhysicsObjectId& id ) const;

    /*---- Replication hooks & debug draw (Wave P4c; design §4.10, §14.5) ----*/

    TPhysicsResult SetBodyAuthority( const SPhysicsObjectId& id, TPhysicsAuthority authority );
    TPhysicsAuthority GetBodyAuthority( const SPhysicsObjectId& id ) const;

    TPhysicsResult GetBodyReplicationState( const SPhysicsObjectId& id, CTPhysicsBodyReplicationState< T, TPosition >& outState ) const;
    TPhysicsResult ApplyBodyReplicationState( const SPhysicsObjectId& id,
                                              const CTPhysicsBodyReplicationState< T, TPosition >& state,
                                              TPhysicsReplicationApplyMode mode,
                                              const T& correctionAlpha );

    void GetDebugDraw( CTPhysicsDebugDraw< T, TPosition >& out, UInt32 flags = 0x3FU ) const;

    /*---- Solver-set access for tests & diagnostics ----*/

    const TSolverSet& GetSolverSet( UInt32 setIndex ) const { return m_solverSets[ setIndex ]; }

    /*---- Scene queries & executor (Wave P4a) ----*/

    CTPhysicsSceneQueries< T, TPosition > GetQueries( void ) const;
    CIPhysicsParallelExecutor* GetExecutor( void ) const { return m_executor; }

    private:

    friend class CTPhysicsSceneQueries< T, TPosition >;
    friend class CTPhysicsWorldDescription< T, TPosition >;

    // GUCEF_STRUCT_JUSTIFIED: compact internal record mapping SPhysicsObjectId.index to solver set location
    struct SBodyRecord
    {
        TBody* body;
        UInt32 generation;
        UInt32 solverSetIndex;
        UInt32 solverSlotIndex;
        bool alive;
        bool queuedInvalidation;
        bool explicitMassOverride;
        TPhysicsMotionQuality motionQuality;
        TPhysicsAuthority authority;
        TMassProps massProperties;
        GUCEF::vector< UInt32 > excludedBodyIndices;

        SBodyRecord( void )
            : body( GUCEF_NULL )
            , generation( 1 )
            , solverSetIndex( 0 )
            , solverSlotIndex( 0 )
            , alive( false )
            , queuedInvalidation( false )
            , explicitMassOverride( false )
            , motionQuality( PHYSICSMOTION_DISCRETE )
            , authority( PHYSICSAUTHORITY_LOCAL_SIMULATED )
            , massProperties()
            , excludedBodyIndices()
        {
        }
    };

    // GUCEF_STRUCT_JUSTIFIED: internal collider pool slot metadata
    struct SOverflowColliderSlot
    {
        TCollider collider;
        UInt32 generation;
        bool alive;

        SOverflowColliderSlot( void )
            : collider()
            , generation( 1 )
            , alive( false )
        {
        }
    };

    class CIntegrateVelChunkBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CIntegrateVelChunkBody( CTPhysicsWorld& world, const T& subStepDt, UInt32 blockSize );
        virtual ~CIntegrateVelChunkBody() GUCEF_VIRTUAL_OVERRIDE;
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        CTPhysicsWorld& m_world;
        T m_subStepDt;
        UInt32 m_blockSize;
    };

    class CIntegratePosChunkBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CIntegratePosChunkBody( CTPhysicsWorld& world, const T& subStepDt, UInt32 blockSize );
        virtual ~CIntegratePosChunkBody() GUCEF_VIRTUAL_OVERRIDE;
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        CTPhysicsWorld& m_world;
        T m_subStepDt;
        UInt32 m_blockSize;
    };

    class CFinaliseChunkBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CFinaliseChunkBody( CTPhysicsWorld& world, UInt32 blockSize );
        virtual ~CFinaliseChunkBody() GUCEF_VIRTUAL_OVERRIDE;
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        CTPhysicsWorld& m_world;
        UInt32 m_blockSize;
    };

    // GUCEF_STRUCT_JUSTIFIED: per-candidate continuous collision TOI outcome POD (zero shared writes in parallel pass)
    struct SToiCandidateOutcome
    {
        bool hit;
        T toi;
        TVector3 hitNormal;
        TPosPoint3 hitPoint;
        SPhysicsObjectId selfColliderId;
        SPhysicsObjectId hitBodyId;
        SPhysicsObjectId hitColliderId;
        UInt32 hitBodyIndex;
        UInt64 hitUserId;
        UInt32 selfColliderFlags;
        UInt32 hitColliderFlags;
        T combinedRestitution;

        SToiCandidateOutcome( void )
            : hit( false )
            , toi( TMathTraits::One() )
            , hitNormal()
            , hitPoint()
            , selfColliderId( SPhysicsObjectId::Invalid() )
            , hitBodyId( SPhysicsObjectId::Invalid() )
            , hitColliderId( SPhysicsObjectId::Invalid() )
            , hitBodyIndex( GUCEF_UINT32MAX )
            , hitUserId( 0ULL )
            , selfColliderFlags( 0U )
            , hitColliderFlags( 0U )
            , combinedRestitution( TMathTraits::Zero() )
        {
        }
    };

    class CCcdChunkBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CCcdChunkBody( const CTPhysicsWorld& world, const T& timeStep, UInt32 blockSize );
        virtual ~CCcdChunkBody() GUCEF_VIRTUAL_OVERRIDE;
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        const CTPhysicsWorld& m_world;
        T m_timeStep;
        UInt32 m_blockSize;
    };

    class CExclusionFilter : public IBroadphaseExclusionFilter
    {
        public:

        explicit CExclusionFilter( const CTPhysicsWorld& world ) : m_world( world ) {}
        virtual ~CExclusionFilter() GUCEF_VIRTUAL_OVERRIDE {}
        virtual bool IsBodyPairExcluded( UInt32 bodyIndexA, UInt32 bodyIndexB ) const GUCEF_VIRTUAL_OVERRIDE;

        const CTPhysicsWorld& m_world;
    };

    class CColliderAccessor : public INarrowphaseColliderAccessor< T, TPosition >
    {
        public:

        typedef typename INarrowphaseColliderAccessor< T, TPosition >::TWorldTransform TWorldTransform;

        explicit CColliderAccessor( const CTPhysicsWorld& world ) : m_world( world ) {}
        virtual ~CColliderAccessor() GUCEF_VIRTUAL_OVERRIDE {}
        virtual bool GetColliderShapeAndTransform( const SPhysicsObjectId& bodyId,
                                                   const SPhysicsObjectId& colliderId,
                                                   const CTPhysicsShape< T >*& outShape,
                                                   TWorldTransform& outWorldTransform ) const GUCEF_VIRTUAL_OVERRIDE;
        virtual T GetColliderApproachBound( const SPhysicsObjectId& bodyId, const T& timeStep ) const GUCEF_VIRTUAL_OVERRIDE;

        const CTPhysicsWorld& m_world;
    };

    class CContactSolverBodyAccessor : public IContactSolverBodyAccessor< T, TPosition >
    {
        public:

        typedef typename IContactSolverBodyAccessor< T, TPosition >::TWorldTransform TWorldTransform;

        explicit CContactSolverBodyAccessor( const CTPhysicsWorld& world ) : m_world( world ) {}
        virtual ~CContactSolverBodyAccessor() GUCEF_VIRTUAL_OVERRIDE {}
        virtual bool GetContactMetadata( const SPhysicsObjectId& bodyId,
                                         const SPhysicsObjectId& colliderId,
                                         TPhysicsBodyType& outBodyType,
                                         UInt32& outAwakeSlot,
                                         UInt64& outUserId,
                                         UInt32& outColliderFlags,
                                         CTPhysicsMaterial< T >& outMaterial,
                                         TWorldTransform& outColliderWorldTransform ) const GUCEF_VIRTUAL_OVERRIDE;

        const CTPhysicsWorld& m_world;
    };

    class CJointSolverBodyAccessor : public IJointSolverBodyAccessor< T, TPosition >
    {
        public:

        typedef typename IJointSolverBodyAccessor< T, TPosition >::TPosVector3 TPosVector3;
        typedef typename IJointSolverBodyAccessor< T, TPosition >::TQuat TQuat;
        typedef typename IJointSolverBodyAccessor< T, TPosition >::TMatrix3 TMatrix3;

        explicit CJointSolverBodyAccessor( const CTPhysicsWorld& world ) : m_world( world ) {}
        virtual ~CJointSolverBodyAccessor() GUCEF_VIRTUAL_OVERRIDE {}
        virtual bool GetJointBodyData( const SPhysicsObjectId& bodyId,
                                       TPhysicsBodyType& outBodyType,
                                       UInt32& outAwakeSlot,
                                       TPosVector3& outComPos,
                                       TPosVector3& outOriginPos,
                                       TQuat& outRotation,
                                       T& outInvMass,
                                       TMatrix3& outWorldInvInertia,
                                       UInt32& outDofMask ) const GUCEF_VIRTUAL_OVERRIDE;

        const CTPhysicsWorld& m_world;
    };

    GEOMETRY::CTAxisAlignedBox3D< TPosition > ComputeColliderWorldBounds( const SBodyRecord& rec, const TCollider& col ) const;
    void RegisterColliderBroadphaseProxy( SBodyRecord& rec, TCollider& col );
    void DestroyColliderBroadphaseProxy( TCollider& col );
    void SyncBodyBroadphaseProxies( SBodyRecord& rec, const TPosVector3& displacement );
    void UpdateBodyBroadphaseFilters( SBodyRecord& rec );
    void StageCollisionDetection( bool useParallel, const T& timeStep );
    void StageContinuousCollision( const T& timeStep, bool useParallel );
    void EvaluateCcdCandidate( UInt32 candidateIndex, const T& timeStep ) const;
    void RebuildBroadphaseFromBodies( void );

    const SBodyRecord* ResolveBodyRecord( const SPhysicsObjectId& id ) const;
    SBodyRecord* ResolveBodyRecordMutable( const SPhysicsObjectId& id );

    TPhysicsResult ValidateColliderForBody( const TColliderDesc& desc, TPhysicsBodyType bodyType ) const;
    void RecomputeBodyMassFromColliders( SBodyRecord& rec );
    void ApplyMassPropertiesToSlot( SBodyRecord& rec );
    void UpdateBodyWorldBounds( UInt32 setIndex, UInt32 slotIndex );
    void MoveBodyToSolverSet( SBodyRecord& rec, UInt32 targetSetIndex );
    void WakeBodyInternal( SBodyRecord& rec );
    void WakeIslandAndBodies( UInt32 bodyIndex );
    void EmitBodySleepEvent( const SPhysicsObjectId& bodyId, UInt32 bodyFlags, UInt64 userId, bool asleep );
    void ResolveColliderEventMetadata( const SPhysicsObjectId& bodyId, const SPhysicsObjectId& colliderId, UInt64& outUserId, UInt32& outFlags ) const;
    void UpdateSleepingAndIslands( const T& timeStep );

    void StageSyncIn( const T& timeStep );
    void IntegrateVelocitiesRange( UInt32 beginSlot, UInt32 endSlot, const T& subStepDt );
    void IntegratePositionsRange( UInt32 beginSlot, UInt32 endSlot, const T& subStepDt );
    void FinaliseAwakeRange( UInt32 beginSlot, UInt32 endSlot );
    void StageSyncOut( void );

    void QueueInvalidationInternal( UInt32 bodyIndex );
    static SPhysicsStateHeader::EKindId GetKindId( void );
    static TTransform NodeTransformToSimTransform( const typename TSpace::TTransform& nodeXf );
    static typename TSpace::TTransform SimTransformToNodeTransform( const TTransform& simXf );
    static TQuat ExtractRotationFromMatrix( const MATH::CTMatrix4D< TPosition >& mat );
    static TPosVector3 ExtractTranslationFromMatrix( const MATH::CTMatrix4D< TPosition >& mat );
    static TVector3 ComputeAngularVelocityFromDelta( const TQuat& qPrev, const TQuat& qCurr, const T& dt );
    static T Solve3x3Det( const TMatrix3& m );
    static bool Invert3x3( const TMatrix3& m, TMatrix3& outInv );

    void HashSolverSet( CPhysicsStateHasher& hasher, const TSolverSet& set ) const;
    void AppendShapeDebugDraw( CTPhysicsDebugDraw< T, TPosition >& out,
                               const CTPhysicsShape< T >& shape,
                               const TTransform& worldXf,
                               UInt32 colorRgba ) const;
    void HashMotionQualities( CPhysicsStateHasher& hasher ) const;
    void WriteSolverSet( CORE::CDynamicBuffer& out, UInt32& offset, const TSolverSet& set ) const;
    void WriteMotionQualities( CORE::CDynamicBuffer& out, UInt32& offset ) const;
    bool ReadSolverSet( const CORE::CDynamicBuffer& in, UInt32& offset, UInt32 endOffset, TSolverSet& set );
    bool ReadMotionQualities( const CORE::CDynamicBuffer& in, UInt32& offset, UInt32 endOffset, GUCEF::vector< UInt32 >& outPairs ) const;

    CTPhysicsWorld( const CTPhysicsWorld& src );
    CTPhysicsWorld& operator=( const CTPhysicsWorld& src );

    TSettings m_settings;
    TSpace* m_ownedSimulationSpace;
    TSpace* m_simulationSpace;
    CIPhysicsParallelExecutor* m_executor;

    GUCEF::vector< SBodyRecord > m_bodyRecords;
    GUCEF::vector< UInt32 > m_freeBodyIndices;
    UInt32 m_liveBodyCount;

    GUCEF::vector< SOverflowColliderSlot > m_overflowColliders;
    GUCEF::vector< UInt32 > m_freeColliderIndices;
    UInt32 m_liveColliderCount;

    TSolverSet m_solverSets[ 3 ];

    GUCEF::vector< UInt32 > m_invalidatedBodyIndices;
    GUCEF::vector< SPhysicsObjectId > m_movedBodies;

    TStepContext m_stepContext;
    TBroadphase m_broadphase;
    TContactCache m_contactCache;
    TNarrowphase m_narrowphase;
    GUCEF::vector< SBroadphasePair > m_newBroadphasePairs;
    GUCEF::vector< SContactTransition > m_contactTransitions;
    GUCEF::vector< SSensorOverlapTransition > m_sensorTransitions;
    CIslandManager m_islandManager;
    CConstraintGraph m_constraintGraph;
    CConstraintGraph m_jointGraph;
    TContactSolver m_contactSolver;
    TJointSolver m_jointSolver;
    TStepEvents m_stepEvents;
    GUCEF::vector< SPhysicsBodySleepRecord > m_pendingBodySleepEvents;
    GUCEF::vector< SPhysicsJointBreakRecord< T > > m_pendingJointBreakEvents;
    GUCEF::vector< typename TJointSolver::SJointBodyPair > m_brokenJointPairsScratch;
    GUCEF::vector< bool > m_isDynamicByBodyIndexScratch;
    TContactModifier* m_contactModifier;
    GUCEF::vector< UInt32 > m_wokenBodyScratch;
    GUCEF::vector< UInt64 > m_liveDynamicEdgesScratch;
    GUCEF::vector< TPosVector3 > m_preStepPositionsScratch;
    GUCEF::vector< TQuat > m_preStepRotationsScratch;
    GUCEF::vector< UInt32 > m_ccdCandidateSlotsScratch;
    mutable GUCEF::vector< SToiCandidateOutcome > m_ccdOutcomesScratch;
    CPhysicsStepStatistics m_statistics;
    UInt64 m_stepCount;
    bool m_stepInProgress;
    bool m_syncingOut;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsWorld< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsWorld< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsWorld< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsWorld< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */
