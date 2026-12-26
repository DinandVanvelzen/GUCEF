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

#ifndef GUCEF_PHYSICS_CTJOINTSOLVER_H
#define GUCEF_PHYSICS_CTJOINTSOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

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

#ifndef GUCEF_PHYSICS_CTCONSTRAINTGRAPH_H
#include "gucefPHYSICS_CTConstraintGraph.h"
#define GUCEF_PHYSICS_CTCONSTRAINTGRAPH_H
#endif /* GUCEF_PHYSICS_CTCONSTRAINTGRAPH_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H
#include "gucefPHYSICS_CTPhysicsStepEvents.h"
#define GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSTEPEVENTS_H ? */

#ifndef GUCEF_PHYSICS_CTJOINTDESCS_H
#include "gucefPHYSICS_CTJointDescs.h"
#define GUCEF_PHYSICS_CTJOINTDESCS_H
#endif /* GUCEF_PHYSICS_CTJOINTDESCS_H ? */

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

/** Metadata accessor supplied by CTPhysicsWorld during joint solver preparation */
template < typename T, typename TPosition = T >
class IJointSolverBodyAccessor
{
    public:

    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTMatrix3D< T > TMatrix3;

    virtual ~IJointSolverBodyAccessor() {}

    virtual bool GetJointBodyData( const SPhysicsObjectId& bodyId,
                                   TPhysicsBodyType& outBodyType,
                                   UInt32& outAwakeSlot,
                                   TPosVector3& outComPos,
                                   TPosVector3& outOriginPos,
                                   TQuat& outRotation,
                                   T& outInvMass,
                                   TMatrix3& outWorldInvInertia,
                                   UInt32& outDofMask ) const = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  Pooled multi-type rigid-body joint solver (design §4.5, §10).
 *  Supports all 10 joint types with zero virtual calls in the hot loop,
 *  24-colour deterministic solving via CConstraintGraph, warm starting,
 *  soft springs, limits, motors, break thresholds, hashing, and exact snapshots.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTJointSolver
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef CTPhysicsKindTraits< T > TKindTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTMatrix3D< T > TMatrix3;
    typedef CTSolverSet< T, TPosition > TSolverSet;
    typedef CTPhysicsWorldSettings< T > TSettings;
    typedef CTPhysicsStepEvents< T, TPosition > TStepEvents;
    typedef CTJointDescBase< T > TJointDescBase;
    typedef IJointSolverBodyAccessor< T, TPosition > TBodyAccessor;

    enum { InvalidSlot = 0xFFFFFFFFU };
    enum { MaxSplineSamples = 64U };

    // GUCEF_STRUCT_JUSTIFIED: dense pooled joint record storing configuration and cached solver impulses
    struct SJointRecord
    {
        UInt32 generation;
        bool alive;
        bool enabled;
        bool broken;
        bool collideConnected;
        UInt8 colorIndex;
        TPhysicsJointType type;
        SPhysicsObjectId bodyIdA;
        SPhysicsObjectId bodyIdB;
        UInt64 userId;
        TVector3 localAnchorA;
        TVector3 localAnchorB;
        TQuat localBasisA;
        TQuat localBasisB;
        T breakForce;
        T breakTorque;
        T hertz;
        T dampingRatio;

        /* Type-specific parameters (compact flat layout for zero-allocation POD storage) */
        T linearHertz;
        T linearDampingRatio;
        T angularHertz;
        T angularDampingRatio;
        T minLength;
        T maxLength;
        T swingLimitY;
        T swingLimitZ;
        T twistMin;
        T twistMax;
        T angularFriction;
        bool enableSwingLimit;
        bool enableTwistLimit;
        TVector3 linearOffset;
        TQuat angularOffset;
        T motorMaxForce;
        T motorMaxTorque;
        T correctionFactor;
        T steeringAngle;
        bool enableSteering;
        TVector3 targetPosition;

        /* Extended mechanical joint parameters (Wave P7a; design §21.2) */
        SPhysicsObjectId coupledJointIdA;
        SPhysicsObjectId coupledJointIdB;
        T mechRatio;
        T mechCompliance;
        TVector3 mechAxisA;
        TVector3 mechAxisB;
        bool isPrismaticA;
        bool isPrismaticB;
        TVector3 pulleyGroundA;
        TVector3 pulleyGroundB;
        bool pulleySlackAllowed;
        bool splineClosedLoop;
        bool splineFollowTangent;
        T splineFriction;
        UInt32 splineSampleCount;
        TVector3 splineSamples[ MaxSplineSamples ];
        T splineArcLengths[ MaxSplineSamples ];

        TPhysicsJointAxisMode linearModes[ 3 ];
        TPhysicsJointAxisMode angularModes[ 3 ];
        CTJointLimit< T > linearLimits[ 3 ];
        CTJointLimit< T > angularLimits[ 3 ];
        CTJointMotor< T > linearMotors[ 3 ];
        CTJointMotor< T > angularMotors[ 3 ];
        CTJointSpring< T > linearSprings[ 3 ];
        CTJointSpring< T > angularSprings[ 3 ];

        /* Cached impulses (warm-start & reaction force/torque readout) */
        TVector3 linImpulse;
        TVector3 angImpulse;
        T axisLinImp[ 3 ];
        T axisAngImp[ 3 ];
        T limitLinImp[ 3 ];
        T limitAngImp[ 3 ];
        T motorLinImp[ 3 ];
        T motorAngImp[ 3 ];
        T lastLinearImpulseMag;
        T lastAngularImpulseMag;

        SJointRecord( void );
    };

    // GUCEF_STRUCT_JUSTIFIED: minor pair return POD for broken/removed joint notifications
    struct SJointBodyPair
    {
        SPhysicsObjectId bodyIdA;
        SPhysicsObjectId bodyIdB;
        bool collideConnected;
    };

    CTJointSolver( void );
    ~CTJointSolver();

    void Clear( void );
    void Reserve( UInt32 capacity );

    SPhysicsObjectId AddJoint( const TJointDescBase& desc );
    bool RemoveJoint( const SPhysicsObjectId& jointId, SJointBodyPair* outPair = GUCEF_NULL );
    UInt32 RemoveJointsForBody( const SPhysicsObjectId& bodyId,
                                GUCEF::vector< SPhysicsJointBreakRecord< T > >& outBreakRecords,
                                GUCEF::vector< SJointBodyPair >& outRemovedPairs );

    const SJointRecord* FindJoint( const SPhysicsObjectId& jointId ) const;
    SJointRecord* FindJointMutable( const SPhysicsObjectId& jointId );

    UInt32 GetLiveJointCount( void ) const { return m_liveJointCount; }
    UInt32 GetRecordCapacity( void ) const { return static_cast< UInt32 >( m_joints.size() ); }
    const GUCEF::vector< SJointRecord >& GetRecords( void ) const { return m_joints; }

    bool HasNonCollidingJointBetween( UInt32 bodyIndexA, UInt32 bodyIndexB ) const;
    void CollectLiveDynamicEdges( const GUCEF::vector< bool >& isDynamicByBodyIndex,
                                  GUCEF::vector< UInt64 >& outEdges ) const;

    void Prepare( const TSolverSet& awake,
                  const TBodyAccessor& bodyAccessor,
                  const TSettings& settings,
                  UInt32 bodyCapacity,
                  const T& fullTimeStep,
                  const T& subStepDt,
                  CConstraintGraph& jointGraph );

    void WarmStart( TSolverSet& awake,
                    const CConstraintGraph& jointGraph,
                    CIPhysicsParallelExecutor* executor,
                    UInt32 minParallelBatch );

    void SolveVelocities( TSolverSet& awake,
                          const CConstraintGraph& jointGraph,
                          const T& subStepDt,
                          bool useBias,
                          CIPhysicsParallelExecutor* executor,
                          UInt32 minParallelBatch );

    void FinalizeAndCheckBreaks( const T& subStepDt,
                                 TStepEvents& stepEvents,
                                 GUCEF::vector< SJointBodyPair >& outBrokenPairs );

    void HashState( CPhysicsStateHasher& hasher ) const;
    UInt32 ComputeSerializedByteSize( void ) const;
    void WriteState( CORE::CDynamicBuffer& out, UInt32& offset ) const;
    bool ReadState( const CORE::CDynamicBuffer& in, UInt32& offset, UInt32 endOffset );

    private:

    // GUCEF_STRUCT_JUSTIFIED: solver-internal prepared joint working data
    struct SPreparedJoint
    {
        UInt32 jointIndex;
        UInt32 bodyIndexA;
        UInt32 bodyIndexB;
        TPhysicsBodyType typeA;
        TPhysicsBodyType typeB;
        UInt32 slotA;
        UInt32 slotB;
        bool hasBodyA;
        bool dynA;
        bool dynB;
        TVector3 invMassA;
        TVector3 invMassB;
        TMatrix3 invInertiaA;
        TMatrix3 invInertiaB;
        TVector3 rA;
        TVector3 rB;
        TVector3 anchorError;     /* worldB - worldA */
        TQuat qFrameA;
        TQuat qFrameB;
        TVector3 axes[ 3 ];       /* world-space basis axes of frame A */
        TMatrix3 anchorKInv;      /* inverse 3x3 effective mass for point anchor */
        TMatrix3 angKInv;         /* inverse 3x3 effective mass for angular lock */
        TVector3 linBias;         /* accumulated linear impulse soft-step coeffs */
        T linSoftRate;
        T linMassScale;
        T linImpulseScale;
        T angSoftRate;
        T angMassScale;
        T angImpulseScale;
        bool linIsSoft;
        bool angIsSoft;
        TVector3 linImpulse;
        TVector3 angImpulse;
        T axisLinImp[ 3 ];
        T axisAngImp[ 3 ];
        T limitLinImp[ 3 ];
        T limitAngImp[ 3 ];
        T motorLinImp[ 3 ];
        T motorAngImp[ 3 ];
        TVector3 angError;        /* relative angle error vector (frame B vs frame A) */
        T distDirLen;
        TVector3 distDir;
        TVector3 stepLinAccum;
        TVector3 stepAngAccum;
        TVector3 worldAnchorA;
        TVector3 worldAnchorB;
        TVector3 worldComA;
        TVector3 worldComB;
        TQuat rotA;
        TQuat rotB;
        bool warmStart;
        T fullTimeStep;
        T subStepDt;
        UInt32 subStepCount;

        SPreparedJoint( void );
    };

    class CWarmStartChunkBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CWarmStartChunkBody( CTJointSolver& solver, TSolverSet& awake, const GUCEF::vector< UInt32 >& bucket, UInt32 blockSize );
        virtual ~CWarmStartChunkBody() GUCEF_VIRTUAL_OVERRIDE {}
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        CTJointSolver& m_solver;
        TSolverSet& m_awake;
        const GUCEF::vector< UInt32 >& m_bucket;
        UInt32 m_blockSize;
    };

    class CSolveChunkBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CSolveChunkBody( CTJointSolver& solver, TSolverSet& awake, const GUCEF::vector< UInt32 >& bucket, UInt32 blockSize, const T& subStepDt, bool useBias );
        virtual ~CSolveChunkBody() GUCEF_VIRTUAL_OVERRIDE {}
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        CTJointSolver& m_solver;
        TSolverSet& m_awake;
        const GUCEF::vector< UInt32 >& m_bucket;
        UInt32 m_blockSize;
        T m_subStepDt;
        bool m_useBias;
    };

    static TVector3 ComputeDofInvMass( const T& invMass, UInt32 dofMask );
    static TMatrix3 ComputeDofInvInertia( const TMatrix3& worldInvI, UInt32 dofMask );
    static bool Invert3x3( const TMatrix3& m, TMatrix3& outInv );
    static T ComputeEffectiveMass1DLin( const SPreparedJoint& pj, const TVector3& axis );
    static T ComputeEffectiveMass1DAng( const SPreparedJoint& pj, const TVector3& axis );
    static TVector3 QuatErrorToAxisAngle( const TQuat& qCurr, const TQuat& qRef );
    static void ComputeSoftCoeffs( const T& hertz, const T& dampingRatio, const T& fullTimeStep, const T& subStepDt, UInt32 subStepCount, T& outBiasRate, T& outMassScale, T& outImpScale );
    static void ApplyLinImpulse( const SPreparedJoint& pj, TVector3& vA, TVector3& wA, TVector3& vB, TVector3& wB, const TVector3& P );
    static void ApplyAngImpulse( const SPreparedJoint& pj, TVector3& wA, TVector3& wB, const TVector3& L );

    void WarmStartJoint( TSolverSet& awake, UInt32 idx );
    void SolveJoint( TSolverSet& awake, UInt32 idx, const T& subStepDt, bool useBias );
    void SolveAnchor3D( SPreparedJoint& pj, TVector3& vA, TVector3& wA, TVector3& vB, TVector3& wB, const T& subStepDt, bool useBias );
    void SolveAngLock3D( SPreparedJoint& pj, TVector3& wA, TVector3& wB, const T& subStepDt, bool useBias );
    void SolveLinearAxis1D( SPreparedJoint& pj, const SJointRecord& rec, UInt32 axisIdx, const TPhysicsJointAxisMode mode, const CTJointLimit< T >& limit, const CTJointMotor< T >& motor, const CTJointSpring< T >& spring, TVector3& vA, TVector3& wA, TVector3& vB, TVector3& wB, const T& subStepDt, bool useBias );
    void SolveAngularAxis1D( SPreparedJoint& pj, const SJointRecord& rec, UInt32 axisIdx, const TPhysicsJointAxisMode mode, const CTJointLimit< T >& limit, const CTJointMotor< T >& motor, const CTJointSpring< T >& spring, TVector3& wA, TVector3& wB, const T& subStepDt, bool useBias );

    CTJointSolver( const CTJointSolver& src );
    CTJointSolver& operator=( const CTJointSolver& src );

    GUCEF::vector< SJointRecord > m_joints;
    GUCEF::vector< UInt32 > m_freeJointIndices;
    UInt32 m_liveJointCount;
    GUCEF::vector< SPreparedJoint > m_prepared;
    T m_defaultJointHertz;
    T m_defaultJointDamping;
    bool m_isFirstSubStep;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTJointSolver< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTJointSolver< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTJointSolver< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTJointSolver< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTJOINTSOLVER_H ? */
