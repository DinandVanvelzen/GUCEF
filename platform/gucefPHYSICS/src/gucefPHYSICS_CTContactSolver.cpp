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

#ifndef GUCEF_PHYSICS_CTCONTACTSOLVERWIDE_H
#include "gucefPHYSICS_CTContactSolverWide.h"
#define GUCEF_PHYSICS_CTCONTACTSOLVERWIDE_H
#endif /* GUCEF_PHYSICS_CTCONTACTSOLVERWIDE_H ? */

#include "gucefPHYSICS_CTContactSolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CHUNK BODIES                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTContactSolver< T, TPosition >::CWarmStartChunkBody::CWarmStartChunkBody( CTContactSolver& solver,
                                                                           TSolverSet& awake,
                                                                           const GUCEF::vector< UInt32 >& bucket,
                                                                           UInt32 blockSize )
    : m_solver( solver )
    , m_awake( awake )
    , m_bucket( bucket )
    , m_blockSize( blockSize )
{
}

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::CWarmStartChunkBody::ExecuteChunk( UInt32 chunkIndex, UInt32 )
{
    const UInt32 total = static_cast< UInt32 >( m_bucket.size() );
    const UInt32 begin = chunkIndex * m_blockSize;
    UInt32 end = begin + m_blockSize;
    if ( end > total ) end = total;
    for ( UInt32 i = begin; i < end; ++i )
        m_solver.WarmStartConstraint( m_awake, m_bucket[ i ] );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTContactSolver< T, TPosition >::CSolveChunkBody::CSolveChunkBody( CTContactSolver& solver,
                                                                   TSolverSet& awake,
                                                                   const GUCEF::vector< UInt32 >& bucket,
                                                                   UInt32 blockSize,
                                                                   const T& subStepDt,
                                                                   const T& linearSlop,
                                                                   const T& maxPushVel,
                                                                   bool useBias )
    : m_solver( solver )
    , m_awake( awake )
    , m_bucket( bucket )
    , m_blockSize( blockSize )
    , m_subStepDt( subStepDt )
    , m_linearSlop( linearSlop )
    , m_maxPushVel( maxPushVel )
    , m_useBias( useBias )
{
}

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::CSolveChunkBody::ExecuteChunk( UInt32 chunkIndex, UInt32 )
{
    const UInt32 total = static_cast< UInt32 >( m_bucket.size() );
    const UInt32 begin = chunkIndex * m_blockSize;
    UInt32 end = begin + m_blockSize;
    if ( end > total ) end = total;
    m_solver.SolveRange( m_awake, m_bucket, begin, end, m_subStepDt, m_linearSlop, m_maxPushVel, m_useBias, true );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTContactSolver< T, TPosition >::CRestitutionChunkBody::CRestitutionChunkBody( CTContactSolver& solver,
                                                                               TSolverSet& awake,
                                                                               const GUCEF::vector< UInt32 >& bucket,
                                                                               UInt32 blockSize,
                                                                               const T& restitutionThreshold )
    : m_solver( solver )
    , m_awake( awake )
    , m_bucket( bucket )
    , m_blockSize( blockSize )
    , m_restitutionThreshold( restitutionThreshold )
{
}

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::CRestitutionChunkBody::ExecuteChunk( UInt32 chunkIndex, UInt32 )
{
    const UInt32 total = static_cast< UInt32 >( m_bucket.size() );
    const UInt32 begin = chunkIndex * m_blockSize;
    UInt32 end = begin + m_blockSize;
    if ( end > total ) end = total;
    for ( UInt32 i = begin; i < end; ++i )
        m_solver.ApplyRestitutionConstraint( m_awake, m_bucket[ i ], m_restitutionThreshold );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTContactSolver< T, TPosition >::CTContactSolver( void )
    : m_constraints()
    , m_sortedConstraintIndices()
    , m_deltaPositions()
    , m_deltaAngles()
    , m_valBodyA()
    , m_valBodyB()
    , m_valTypeA()
    , m_valTypeB()
    , m_biasRate( TMathTraits::Zero() )
    , m_massScale( TMathTraits::One() )
    , m_impulseScale( TMathTraits::Zero() )
    , m_isFirstSubStep( true )
    , m_useWideSolver( CTContactSolverWide< T, TPosition >::GetSimdWidth() > 1U )
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTContactSolver< T, TPosition >::~CTContactSolver()
{
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::Clear( void )
{
    m_constraints.clear();
    m_sortedConstraintIndices.clear();
    m_deltaPositions.clear();
    m_deltaAngles.clear();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::Reserve( UInt32 contactCapacity, UInt32 bodyCapacity )
{
    m_constraints.reserve( contactCapacity );
    m_sortedConstraintIndices.reserve( contactCapacity );
    m_deltaPositions.reserve( bodyCapacity );
    m_deltaAngles.reserve( bodyCapacity );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::BuildTangentBasis( const TVector3& normal, TVector3& outT1, TVector3& outT2 )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T threshold = TKindTraits::FromFloat64( 0.57735 ); /* 1 / sqrt(3) */
    const T absNx = ( normal.x < zero ) ? -normal.x : normal.x;
    const TVector3 ref = ( absNx >= threshold )
        ? TVector3( zero, one, zero )
        : TVector3( one, zero, zero );
    TVector3 rawT1 = normal.Cross( ref );
    const T lenSq = rawT1.GetSquaredLength();
    if ( lenSq > zero )
        outT1 = rawT1 * ( one / TMathTraits::Sqrt( lenSq ) );
    else
        outT1 = TVector3( one, zero, zero );
    outT2 = normal.Cross( outT1 );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTContactSolver< T, TPosition >::TVector3
CTContactSolver< T, TPosition >::ComputeDofInvMass( const T& invMass, UInt32 dofMask )
{
    const T zero = TMathTraits::Zero();
    return TVector3(
        ( 0 != ( dofMask & PHYSICSDOF_TRANSLATION_X ) ) ? invMass : zero,
        ( 0 != ( dofMask & PHYSICSDOF_TRANSLATION_Y ) ) ? invMass : zero,
        ( 0 != ( dofMask & PHYSICSDOF_TRANSLATION_Z ) ) ? invMass : zero );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTContactSolver< T, TPosition >::TMatrix3
CTContactSolver< T, TPosition >::ComputeDofInvInertia( const TMatrix3& worldInvI, UInt32 dofMask )
{
    const T zero = TMathTraits::Zero();
    TMatrix3 out = worldInvI;
    const bool lockX = ( 0 == ( dofMask & PHYSICSDOF_ROTATION_X ) );
    const bool lockY = ( 0 == ( dofMask & PHYSICSDOF_ROTATION_Y ) );
    const bool lockZ = ( 0 == ( dofMask & PHYSICSDOF_ROTATION_Z ) );
    if ( lockX ) { out( 0, 0 ) = zero; out( 0, 1 ) = zero; out( 0, 2 ) = zero; out( 1, 0 ) = zero; out( 2, 0 ) = zero; }
    if ( lockY ) { out( 1, 0 ) = zero; out( 1, 1 ) = zero; out( 1, 2 ) = zero; out( 0, 1 ) = zero; out( 2, 1 ) = zero; }
    if ( lockZ ) { out( 2, 0 ) = zero; out( 2, 1 ) = zero; out( 2, 2 ) = zero; out( 0, 2 ) = zero; out( 1, 2 ) = zero; }
    return out;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
T
CTContactSolver< T, TPosition >::ComputeEffectiveMass( const SPreparedContact& c,
                                                       const TVector3& rA,
                                                       const TVector3& rB,
                                                       const TVector3& axis )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();

    const T linA = axis.x * axis.x * c.invMassA.x + axis.y * axis.y * c.invMassA.y + axis.z * axis.z * c.invMassA.z;
    const T linB = axis.x * axis.x * c.invMassB.x + axis.y * axis.y * c.invMassB.y + axis.z * axis.z * c.invMassB.z;

    const TVector3 rAxN = rA.Cross( axis );
    const TVector3 rBxN = rB.Cross( axis );
    const T angA = rAxN.Dot( c.invInertiaA * rAxN );
    const T angB = rBxN.Dot( c.invInertiaB * rBxN );

    const T denom = linA + linB + angA + angB;
    return ( denom > TKindTraits::FromFloat64( 1e-12 ) ) ? ( one / denom ) : zero;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::Prepare( TContactCache& contactCache,
                                          const TSolverSet& awake,
                                          const TBodyAccessor& bodyAccessor,
                                          TContactModifier* modifier,
                                          const TSettings& settings,
                                          UInt32 bodyCapacity,
                                          const T& fullTimeStep,
                                          const T& subStepDt,
                                          CConstraintGraph& constraintGraph )
{GUCEF_TRACE;

    m_constraints.clear();
    m_sortedConstraintIndices.clear();
    m_valBodyA.clear();
    m_valBodyB.clear();
    m_valTypeA.clear();
    m_valTypeB.clear();
    constraintGraph.ResetBuckets( bodyCapacity );
    m_isFirstSubStep = true;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T two = TMathTraits::FromInt32( 2 );
    const T twoPi = TKindTraits::FromFloat64( 6.28318530717958647692 );

    /* Soft-step coefficients (design §6.9; pure + - * / for fixed-point exactness).
       GetEffectiveContactHertz expects fullTimeStep and internally multiplies by subStepCount. */
    const T effHertz = settings.GetEffectiveContactHertz( fullTimeStep );
    const T omega = twoPi * effHertz;
    const T a1 = two * settings.GetContactDampingRatio() + subStepDt * omega;
    const T a2 = subStepDt * omega * a1;
    const T a3 = one / ( one + a2 );
    m_biasRate = ( a1 > zero ) ? ( omega / a1 ) : zero;
    m_massScale = a2 * a3;
    m_impulseScale = a3;
    const bool warmStart = settings.GetEnableWarmStarting();

    /* Canonical pairKey order ensures deterministic colouring across runs & thread counts */
    contactCache.BuildSortedIndices( m_sortedConstraintIndices );
    GUCEF::vector< typename TContactCache::SContactRecord >& contacts = contactCache.GetContacts();

    for ( size_t s = 0; s < m_sortedConstraintIndices.size(); ++s )
    {
        const UInt32 contactIdx = m_sortedConstraintIndices[ s ];
        typename TContactCache::SContactRecord& cRec = contacts[ contactIdx ];
        if ( cRec.isSensorPair || 0 == cRec.manifold.GetPointCount() )
        {
            cRec.colorIndex = 0xFFU;
            continue;
        }

        TPhysicsBodyType typeA = PHYSICSBODYTYPE_STATIC;
        TPhysicsBodyType typeB = PHYSICSBODYTYPE_STATIC;
        UInt32 slotA = InvalidSlot;
        UInt32 slotB = InvalidSlot;
        UInt64 userIdA = 0;
        UInt64 userIdB = 0;
        UInt32 colFlagsA = 0;
        UInt32 colFlagsB = 0;
        CTPhysicsMaterial< T > matA;
        CTPhysicsMaterial< T > matB;
        MATH::CTTransform3D< T, TPosition > colWorldA;
        MATH::CTTransform3D< T, TPosition > colWorldB;

        if ( !bodyAccessor.GetContactMetadata( cRec.bodyIdA, cRec.colliderIdA, typeA, slotA, userIdA, colFlagsA, matA, colWorldA )
          || !bodyAccessor.GetContactMetadata( cRec.bodyIdB, cRec.colliderIdB, typeB, slotB, userIdB, colFlagsB, matB, colWorldB ) )
        {
            cRec.colorIndex = 0xFFU;
            continue;
        }

        /* Skip pairs with no awake dynamic body */
        const bool dynA = ( PHYSICSBODYTYPE_DYNAMIC == typeA && slotA != InvalidSlot );
        const bool dynB = ( PHYSICSBODYTYPE_DYNAMIC == typeB && slotB != InvalidSlot );
        if ( !dynA && !dynB )
        {
            cRec.colorIndex = 0xFFU;
            continue;
        }

        SPreparedContact sc;
        sc.contactIndex = contactIdx;
        sc.pairKey = cRec.pairKey;
        sc.bodyIndexA = cRec.bodyIdA.index;
        sc.bodyIndexB = cRec.bodyIdB.index;
        sc.bodyIdA = cRec.bodyIdA;
        sc.bodyIdB = cRec.bodyIdB;
        sc.colliderIdA = cRec.colliderIdA;
        sc.colliderIdB = cRec.colliderIdB;
        sc.userIdA = userIdA;
        sc.userIdB = userIdB;
        sc.materialIdA = matA.m_userMaterialId;
        sc.materialIdB = matB.m_userMaterialId;
        sc.slotA = slotA;
        sc.slotB = slotB;
        sc.bodyTypeA = typeA;
        sc.bodyTypeB = typeB;
        sc.normal = cRec.manifold.m_normal;
        sc.friction = CTPhysicsMaterial< T >::CombineFriction( matA, matB );
        sc.restitution = CTPhysicsMaterial< T >::CombineRestitution( matA, matB );
        sc.rollingResistance = ( matA.m_rollingResistance > matB.m_rollingResistance ) ? matA.m_rollingResistance : matB.m_rollingResistance;
        sc.wantsHitEvent = ( 0 != ( ( colFlagsA | colFlagsB ) & PHYSICSCOLLIDER_HIT_EVENTS ) );
        sc.wantsForceReport = ( 0 != ( ( colFlagsA | colFlagsB ) & PHYSICSCOLLIDER_FORCE_REPORTS ) );
        sc.enabled = true;

        /* Optional deterministic contact modifier (owner thread, flag-gated) */
        if ( GUCEF_NULL != modifier && ( 0 != ( ( colFlagsA | colFlagsB ) & PHYSICSCOLLIDER_MODIFY_CONTACTS ) ) )
        {
            SPhysicsContactModification< T, TPosition > mod;
            mod.bodyIdA = sc.bodyIdA;
            mod.bodyIdB = sc.bodyIdB;
            mod.colliderIdA = sc.colliderIdA;
            mod.colliderIdB = sc.colliderIdB;
            mod.userIdA = sc.userIdA;
            mod.userIdB = sc.userIdB;
            mod.normal = sc.normal;
            mod.friction = sc.friction;
            mod.restitution = sc.restitution;
            mod.rollingResistance = sc.rollingResistance;
            mod.surfaceVelocity = sc.surfaceVelocity;
            mod.enabled = true;
            modifier->OnContactBegin( mod );
            sc.friction = mod.friction;
            sc.restitution = mod.restitution;
            sc.rollingResistance = mod.rollingResistance;
            sc.surfaceVelocity = mod.surfaceVelocity;
            sc.enabled = mod.enabled;
        }
        if ( !sc.enabled )
        {
            cRec.colorIndex = 0xFFU;
            continue;
        }

        /* Build orthonormal tangent basis (t1, t2) */
        const T nLenSq = sc.normal.GetSquaredLength();
        if ( nLenSq <= zero )
            sc.normal = TVector3( zero, one, zero );
        else
            sc.normal = sc.normal * ( one / TMathTraits::Sqrt( nLenSq ) );

        /* Tangent 1 & 2 (inline to avoid MSVC template helper ambiguity) */
        const T absNx = ( sc.normal.x < zero ) ? -sc.normal.x : sc.normal.x;
        const TVector3 refAxis = ( absNx >= TKindTraits::FromFloat64( 0.57735 ) )
            ? TVector3( zero, one, zero )
            : TVector3( one, zero, zero );
        TVector3 rawT1 = sc.normal.Cross( refAxis );
        const T t1LenSq = rawT1.GetSquaredLength();
        sc.tangent1 = ( t1LenSq > zero ) ? ( rawT1 * ( one / TMathTraits::Sqrt( t1LenSq ) ) ) : TVector3( one, zero, zero );
        sc.tangent2 = sc.normal.Cross( sc.tangent1 );

        if ( dynA )
        {
            sc.invMassA = ComputeDofInvMass( awake.m_invMass[ slotA ], awake.m_dofMasks[ slotA ] );
            sc.invInertiaA = ComputeDofInvInertia( awake.m_worldInvInertia[ slotA ], awake.m_dofMasks[ slotA ] );
        }
        if ( dynB )
        {
            sc.invMassB = ComputeDofInvMass( awake.m_invMass[ slotB ], awake.m_dofMasks[ slotB ] );
            sc.invInertiaB = ComputeDofInvInertia( awake.m_worldInvInertia[ slotB ], awake.m_dofMasks[ slotB ] );
        }

        const TVector3 vA = ( slotA != InvalidSlot ) ? awake.m_linearVelocities[ slotA ] : TVector3();
        const TVector3 wA = ( slotA != InvalidSlot ) ? awake.m_angularVelocities[ slotA ] : TVector3();
        const TVector3 vB = ( slotB != InvalidSlot ) ? awake.m_linearVelocities[ slotB ] : TVector3();
        const TVector3 wB = ( slotB != InvalidSlot ) ? awake.m_angularVelocities[ slotB ] : TVector3();

        const UInt32 pCount = cRec.manifold.GetPointCount();
        sc.pointCount = ( pCount <= 4U ) ? pCount : 4U;

        const MATH::CTQuaternion< TPosition > qAPos = MATH::CTQuaternion< TPosition >::FromXYZW(
            static_cast< TPosition >( colWorldA.rotation.x ),
            static_cast< TPosition >( colWorldA.rotation.y ),
            static_cast< TPosition >( colWorldA.rotation.z ),
            static_cast< TPosition >( colWorldA.rotation.w ) );
        const MATH::CTQuaternion< TPosition > qBPos = MATH::CTQuaternion< TPosition >::FromXYZW(
            static_cast< TPosition >( colWorldB.rotation.x ),
            static_cast< TPosition >( colWorldB.rotation.y ),
            static_cast< TPosition >( colWorldB.rotation.z ),
            static_cast< TPosition >( colWorldB.rotation.w ) );

        for ( UInt32 p = 0; p < sc.pointCount; ++p )
        {
            const typename CTPersistentManifold< T >::SManifoldPoint& mp = cRec.manifold.m_points[ p ];
            SPreparedPoint& pp = sc.points[ p ];

            const MATH::CTVector3D< TPosition > localAPos(
                static_cast< TPosition >( mp.localAnchorA.x ),
                static_cast< TPosition >( mp.localAnchorA.y ),
                static_cast< TPosition >( mp.localAnchorA.z ) );
            const MATH::CTVector3D< TPosition > localBPos(
                static_cast< TPosition >( mp.localAnchorB.x ),
                static_cast< TPosition >( mp.localAnchorB.y ),
                static_cast< TPosition >( mp.localAnchorB.z ) );

            const MATH::CTVector3D< TPosition > worldA = colWorldA.position + qAPos.Rotate( localAPos );
            const MATH::CTVector3D< TPosition > worldB = colWorldB.position + qBPos.Rotate( localBPos );

            const TPosition halfPos = MATH::CTNumericTraits< TPosition >::One() / MATH::CTNumericTraits< TPosition >::FromInt32( 2 );
            pp.worldPoint = TPosPoint3(
                ( worldA.x + worldB.x ) * halfPos,
                ( worldA.y + worldB.y ) * halfPos,
                ( worldA.z + worldB.z ) * halfPos );

            if ( slotA != InvalidSlot )
            {
                const MATH::CTVector3D< TPosition > d = worldA - awake.m_positions[ slotA ];
                pp.rA = TVector3( static_cast< T >( d.x ), static_cast< T >( d.y ), static_cast< T >( d.z ) );
            }
            if ( slotB != InvalidSlot )
            {
                const MATH::CTVector3D< TPosition > d = worldB - awake.m_positions[ slotB ];
                pp.rB = TVector3( static_cast< T >( d.x ), static_cast< T >( d.y ), static_cast< T >( d.z ) );
            }

            pp.baseSeparation = mp.separation;
            pp.normalMass = ComputeEffectiveMass( sc, pp.rA, pp.rB, sc.normal );
            pp.tangentMass1 = ComputeEffectiveMass( sc, pp.rA, pp.rB, sc.tangent1 );
            pp.tangentMass2 = ComputeEffectiveMass( sc, pp.rA, pp.rB, sc.tangent2 );

            pp.normalImpulse = warmStart ? mp.normalImpulse : zero;
            pp.tangentImpulse1 = warmStart ? mp.tangentImpulse1 : zero;
            pp.tangentImpulse2 = warmStart ? mp.tangentImpulse2 : zero;
            pp.rollingImpulse = warmStart ? mp.rollingImpulse : zero;
            pp.initialNormalImpulse = pp.normalImpulse;
            pp.initialTangentImpulse1 = pp.tangentImpulse1;
            pp.initialTangentImpulse2 = pp.tangentImpulse2;
            pp.initialRollingImpulse = pp.rollingImpulse;

            const TVector3 dv = ( vB + wB.Cross( pp.rB ) ) - ( vA + wA.Cross( pp.rA ) );
            pp.preSolveNormalSpeed = dv.Dot( sc.normal );
        }

        const UInt32 constraintIdx = static_cast< UInt32 >( m_constraints.size() );
        const UInt8 assignedColor = constraintGraph.AssignConstraint(
            constraintIdx, sc.bodyIndexA, sc.bodyTypeA, sc.bodyIndexB, sc.bodyTypeB, cRec.colorIndex );
        sc.colorIndex = assignedColor;
        cRec.colorIndex = assignedColor;

        m_constraints.push_back( sc );
        m_valBodyA.push_back( sc.bodyIndexA );
        m_valBodyB.push_back( sc.bodyIndexB );
        m_valTypeA.push_back( sc.bodyTypeA );
        m_valTypeB.push_back( sc.bodyTypeB );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::ResetSubStepDeltas( UInt32 awakeCount )
{
    if ( m_deltaPositions.size() < static_cast< size_t >( awakeCount ) )
    {
        m_deltaPositions.resize( static_cast< size_t >( awakeCount ), TVector3() );
        m_deltaAngles.resize( static_cast< size_t >( awakeCount ), TVector3() );
    }
    const TVector3 zeroVec;
    for ( UInt32 i = 0; i < awakeCount; ++i )
    {
        m_deltaPositions[ i ] = zeroVec;
        m_deltaAngles[ i ] = zeroVec;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::AccumulateBodyDelta( UInt32 awakeSlot, const TVector3& deltaPos, const TVector3& deltaAngle )
{
    if ( awakeSlot < static_cast< UInt32 >( m_deltaPositions.size() ) )
    {
        m_deltaPositions[ awakeSlot ] += deltaPos;
        m_deltaAngles[ awakeSlot ] += deltaAngle;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::WarmStartConstraint( TSolverSet& awake, UInt32 idx )
{
    SPreparedContact& c = m_constraints[ idx ];
    const bool dynA = ( PHYSICSBODYTYPE_DYNAMIC == c.bodyTypeA && c.slotA != InvalidSlot );
    const bool dynB = ( PHYSICSBODYTYPE_DYNAMIC == c.bodyTypeB && c.slotB != InvalidSlot );

    TVector3 vA = dynA ? awake.m_linearVelocities[ c.slotA ] : TVector3();
    TVector3 wA = dynA ? awake.m_angularVelocities[ c.slotA ] : TVector3();
    TVector3 vB = dynB ? awake.m_linearVelocities[ c.slotB ] : TVector3();
    TVector3 wB = dynB ? awake.m_angularVelocities[ c.slotB ] : TVector3();

    for ( UInt32 p = 0; p < c.pointCount; ++p )
    {
        SPreparedPoint& pp = c.points[ p ];
        const TVector3 impulse = c.normal * pp.normalImpulse
                               + c.tangent1 * pp.tangentImpulse1
                               + c.tangent2 * pp.tangentImpulse2;
        if ( dynA )
        {
            vA -= TVector3( impulse.x * c.invMassA.x, impulse.y * c.invMassA.y, impulse.z * c.invMassA.z );
            wA -= c.invInertiaA * pp.rA.Cross( impulse );
        }
        if ( dynB )
        {
            vB += TVector3( impulse.x * c.invMassB.x, impulse.y * c.invMassB.y, impulse.z * c.invMassB.z );
            wB += c.invInertiaB * pp.rB.Cross( impulse );
        }
    }

    if ( dynA )
    {
        awake.m_linearVelocities[ c.slotA ] = vA;
        awake.m_angularVelocities[ c.slotA ] = wA;
    }
    if ( dynB )
    {
        awake.m_linearVelocities[ c.slotB ] = vB;
        awake.m_angularVelocities[ c.slotB ] = wB;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::SolveConstraint( TSolverSet& awake,
                                                  UInt32 idx,
                                                  const T& subStepDt,
                                                  const T& linearSlop,
                                                  const T& maxPushVel,
                                                  bool useBias )
{
    SPreparedContact& c = m_constraints[ idx ];
    const bool dynA = ( PHYSICSBODYTYPE_DYNAMIC == c.bodyTypeA && c.slotA != InvalidSlot );
    const bool dynB = ( PHYSICSBODYTYPE_DYNAMIC == c.bodyTypeB && c.slotB != InvalidSlot );
    const T zero = TMathTraits::Zero();

    TVector3 vA = ( c.slotA != InvalidSlot ) ? awake.m_linearVelocities[ c.slotA ] : TVector3();
    TVector3 wA = ( c.slotA != InvalidSlot ) ? awake.m_angularVelocities[ c.slotA ] : TVector3();
    TVector3 vB = ( c.slotB != InvalidSlot ) ? awake.m_linearVelocities[ c.slotB ] : TVector3();
    TVector3 wB = ( c.slotB != InvalidSlot ) ? awake.m_angularVelocities[ c.slotB ] : TVector3();

    const TVector3 dPosA = ( c.slotA != InvalidSlot && c.slotA < static_cast< UInt32 >( m_deltaPositions.size() ) ) ? m_deltaPositions[ c.slotA ] : TVector3();
    const TVector3 dAngA = ( c.slotA != InvalidSlot && c.slotA < static_cast< UInt32 >( m_deltaAngles.size() ) ) ? m_deltaAngles[ c.slotA ] : TVector3();
    const TVector3 dPosB = ( c.slotB != InvalidSlot && c.slotB < static_cast< UInt32 >( m_deltaPositions.size() ) ) ? m_deltaPositions[ c.slotB ] : TVector3();
    const TVector3 dAngB = ( c.slotB != InvalidSlot && c.slotB < static_cast< UInt32 >( m_deltaAngles.size() ) ) ? m_deltaAngles[ c.slotB ] : TVector3();

    /* Normal impulses */
    for ( UInt32 p = 0; p < c.pointCount; ++p )
    {
        SPreparedPoint& pp = c.points[ p ];
        const TVector3 dpRel = ( dPosB + dAngB.Cross( pp.rB ) ) - ( dPosA + dAngA.Cross( pp.rA ) );
        const T sep = pp.baseSeparation + dpRel.Dot( c.normal );

        const TVector3 dv = ( vB + wB.Cross( pp.rB ) ) - ( vA + wA.Cross( pp.rA ) );
        const T vn = dv.Dot( c.normal );

        T deltaImp = zero;
        if ( sep > zero )
        {
            /* Speculative contact: allow gap to close but prevent passing through */
            const T specBias = ( subStepDt > zero ) ? ( sep / subStepDt ) : zero;
            deltaImp = -pp.normalMass * ( vn + specBias );
        }
        else if ( useBias )
        {
            /* Catto soft step with push velocity cap */
            const T sepEff = sep + linearSlop;
            T bias = zero;
            if ( sepEff < zero )
            {
                bias = m_biasRate * sepEff;
                if ( bias < -maxPushVel )
                    bias = -maxPushVel;
            }
            deltaImp = -pp.normalMass * m_massScale * ( vn + bias ) - m_impulseScale * pp.normalImpulse;
        }
        else
        {
            /* Bias-free relaxation pass */
            deltaImp = -pp.normalMass * vn;
        }

        const T oldImp = pp.normalImpulse;
        T newImp = oldImp + deltaImp;
        if ( newImp < zero )
            newImp = zero;
        deltaImp = newImp - oldImp;
        pp.normalImpulse = newImp;
        if ( newImp > pp.maxNormalImpulse )
            pp.maxNormalImpulse = newImp;
        if ( !useBias )
        {
            /* Relax pass removes soft-bias overshoot without double-counting support impulse */
        }
        else
        {
            pp.totalNormalImpulse += deltaImp;
        }

        const TVector3 P = c.normal * deltaImp;
        if ( dynA )
        {
            vA -= TVector3( P.x * c.invMassA.x, P.y * c.invMassA.y, P.z * c.invMassA.z );
            wA -= c.invInertiaA * pp.rA.Cross( P );
        }
        if ( dynB )
        {
            vB += TVector3( P.x * c.invMassB.x, P.y * c.invMassB.y, P.z * c.invMassB.z );
            wB += c.invInertiaB * pp.rB.Cross( P );
        }
    }

    /* Friction impulses (isotropic Coulomb cone clamped to mu * normalImpulse) */
    if ( c.friction > zero )
    {
        for ( UInt32 p = 0; p < c.pointCount; ++p )
        {
            SPreparedPoint& pp = c.points[ p ];
            const T maxFric = c.friction * pp.normalImpulse;
            const TVector3 dv = ( vB + wB.Cross( pp.rB ) ) - ( vA + wA.Cross( pp.rA ) ) - c.surfaceVelocity;
            const T vt1 = dv.Dot( c.tangent1 );
            const T vt2 = dv.Dot( c.tangent2 );

            const T old1 = pp.tangentImpulse1;
            const T old2 = pp.tangentImpulse2;
            T new1 = old1 - pp.tangentMass1 * vt1;
            T new2 = old2 - pp.tangentMass2 * vt2;

            const T magSq = new1 * new1 + new2 * new2;
            const T maxSq = maxFric * maxFric;
            if ( magSq > maxSq && magSq > zero )
            {
                const T scale = maxFric / TMathTraits::Sqrt( magSq );
                new1 *= scale;
                new2 *= scale;
            }

            const T d1 = new1 - old1;
            const T d2 = new2 - old2;
            pp.tangentImpulse1 = new1;
            pp.tangentImpulse2 = new2;
            if ( useBias )
            {
                pp.totalTangentImpulse1 += d1;
                pp.totalTangentImpulse2 += d2;
            }

            const TVector3 P = c.tangent1 * d1 + c.tangent2 * d2;
            if ( dynA )
            {
                vA -= TVector3( P.x * c.invMassA.x, P.y * c.invMassA.y, P.z * c.invMassA.z );
                wA -= c.invInertiaA * pp.rA.Cross( P );
            }
            if ( dynB )
            {
                vB += TVector3( P.x * c.invMassB.x, P.y * c.invMassB.y, P.z * c.invMassB.z );
                wB += c.invInertiaB * pp.rB.Cross( P );
            }
        }
    }

    /* Optional rolling resistance around normal axis */
    if ( c.rollingResistance > zero && c.pointCount > 0U )
    {
        SPreparedPoint& pp = c.points[ 0 ];
        const T maxRoll = c.rollingResistance * pp.normalImpulse;
        const T relSpin = ( wB - wA ).Dot( c.normal );
        const T angDenom = c.normal.Dot( c.invInertiaA * c.normal ) + c.normal.Dot( c.invInertiaB * c.normal );
        if ( angDenom > TKindTraits::FromFloat64( 1e-12 ) )
        {
            const T oldR = pp.rollingImpulse;
            T newR = oldR - relSpin / angDenom;
            if ( newR > maxRoll ) newR = maxRoll;
            if ( newR < -maxRoll ) newR = -maxRoll;
            const T dR = newR - oldR;
            pp.rollingImpulse = newR;
            const TVector3 L = c.normal * dR;
            if ( dynA ) wA -= c.invInertiaA * L;
            if ( dynB ) wB += c.invInertiaB * L;
        }
    }

    if ( dynA )
    {
        awake.m_linearVelocities[ c.slotA ] = vA;
        awake.m_angularVelocities[ c.slotA ] = wA;
    }
    if ( dynB )
    {
        awake.m_linearVelocities[ c.slotB ] = vB;
        awake.m_angularVelocities[ c.slotB ] = wB;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::ApplyRestitutionConstraint( TSolverSet& awake, UInt32 idx, const T& restitutionThreshold )
{
    SPreparedContact& c = m_constraints[ idx ];
    const T zero = TMathTraits::Zero();
    if ( c.restitution <= zero )
        return;

    const bool dynA = ( PHYSICSBODYTYPE_DYNAMIC == c.bodyTypeA && c.slotA != InvalidSlot );
    const bool dynB = ( PHYSICSBODYTYPE_DYNAMIC == c.bodyTypeB && c.slotB != InvalidSlot );

    TVector3 vA = ( c.slotA != InvalidSlot ) ? awake.m_linearVelocities[ c.slotA ] : TVector3();
    TVector3 wA = ( c.slotA != InvalidSlot ) ? awake.m_angularVelocities[ c.slotA ] : TVector3();
    TVector3 vB = ( c.slotB != InvalidSlot ) ? awake.m_linearVelocities[ c.slotB ] : TVector3();
    TVector3 wB = ( c.slotB != InvalidSlot ) ? awake.m_angularVelocities[ c.slotB ] : TVector3();

    bool modified = false;
    for ( UInt32 p = 0; p < c.pointCount; ++p )
    {
        SPreparedPoint& pp = c.points[ p ];
        if ( pp.preSolveNormalSpeed > -restitutionThreshold )
            continue;
        const TVector3 dv = ( vB + wB.Cross( pp.rB ) ) - ( vA + wA.Cross( pp.rA ) );
        const T vn = dv.Dot( c.normal );
        const T targetVn = -c.restitution * pp.preSolveNormalSpeed;
        const T deltaVn = targetVn - vn;
        if ( deltaVn <= zero )
            continue;

        const T deltaImp = pp.normalMass * deltaVn;
        if ( deltaImp <= zero )
            continue;

        /* Do not fold bounce impulse into warm-start normalImpulse */
        const TVector3 P = c.normal * deltaImp;
        if ( dynA )
        {
            vA -= TVector3( P.x * c.invMassA.x, P.y * c.invMassA.y, P.z * c.invMassA.z );
            wA -= c.invInertiaA * pp.rA.Cross( P );
        }
        if ( dynB )
        {
            vB += TVector3( P.x * c.invMassB.x, P.y * c.invMassB.y, P.z * c.invMassB.z );
            wB += c.invInertiaB * pp.rB.Cross( P );
        }
        modified = true;
    }

    if ( modified )
    {
        if ( dynA )
        {
            awake.m_linearVelocities[ c.slotA ] = vA;
            awake.m_angularVelocities[ c.slotA ] = wA;
        }
        if ( dynB )
        {
            awake.m_linearVelocities[ c.slotB ] = vB;
            awake.m_angularVelocities[ c.slotB ] = wB;
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::WarmStart( TSolverSet& awake,
                                            const CConstraintGraph& constraintGraph,
                                            CIPhysicsParallelExecutor* executor,
                                            UInt32 minParallelBatch )
{
    for ( UInt32 color = 0; color < CConstraintGraph::ColorBucketCount; ++color )
    {
        const GUCEF::vector< UInt32 >& bucket = constraintGraph.GetColorConstraints( color );
        const UInt32 count = static_cast< UInt32 >( bucket.size() );
        if ( 0 == count )
            continue;

        const bool runParallel = ( color < CConstraintGraph::MaxColors )
                              && ( GUCEF_NULL != executor )
                              && ( executor->GetMaxParticipantCount() > 1U )
                              && ( count >= minParallelBatch );
        if ( runParallel )
        {
            const UInt32 blockSize = 32U;
            const UInt32 chunks = ( count + blockSize - 1U ) / blockSize;
            CWarmStartChunkBody body( *this, awake, bucket, blockSize );
            executor->Run( body, chunks );
        }
        else
        {
            for ( UInt32 i = 0; i < count; ++i )
                WarmStartConstraint( awake, bucket[ i ] );
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::SolveRange( TSolverSet& awake,
                                             const GUCEF::vector< UInt32 >& bucket,
                                             UInt32 begin,
                                             UInt32 end,
                                             const T& subStepDt,
                                             const T& linearSlop,
                                             const T& maxPushVel,
                                             bool useBias,
                                             bool allowWide )
{
    typedef CTContactSolverWide< T, TPosition > TWide;
    UInt32 i = begin;

    if ( allowWide && m_useWideSolver && ( TWide::GetSimdWidth() > 1U ) )
    {
        const UInt32 deltaCount = static_cast< UInt32 >( m_deltaPositions.size() );
        for ( ; i + 4U <= end; i += 4U )
        {
            typename TWide::SConstraintRef lanes[ 4 ];
            UInt32 indices[ 4 ];
            for ( UInt32 l = 0; l < 4U; ++l )
            {
                indices[ l ] = bucket[ i + l ];
                SPreparedContact& c = m_constraints[ indices[ l ] ];
                typename TWide::SConstraintRef& ref = lanes[ l ];

                ref.dynA = ( PHYSICSBODYTYPE_DYNAMIC == c.bodyTypeA && c.slotA != InvalidSlot );
                ref.dynB = ( PHYSICSBODYTYPE_DYNAMIC == c.bodyTypeB && c.slotB != InvalidSlot );
                ref.vA = ( c.slotA != InvalidSlot ) ? awake.m_linearVelocities[ c.slotA ] : TVector3();
                ref.wA = ( c.slotA != InvalidSlot ) ? awake.m_angularVelocities[ c.slotA ] : TVector3();
                ref.vB = ( c.slotB != InvalidSlot ) ? awake.m_linearVelocities[ c.slotB ] : TVector3();
                ref.wB = ( c.slotB != InvalidSlot ) ? awake.m_angularVelocities[ c.slotB ] : TVector3();
                ref.dPosA = ( c.slotA != InvalidSlot && c.slotA < deltaCount ) ? m_deltaPositions[ c.slotA ] : TVector3();
                ref.dAngA = ( c.slotA != InvalidSlot && c.slotA < deltaCount ) ? m_deltaAngles[ c.slotA ] : TVector3();
                ref.dPosB = ( c.slotB != InvalidSlot && c.slotB < deltaCount ) ? m_deltaPositions[ c.slotB ] : TVector3();
                ref.dAngB = ( c.slotB != InvalidSlot && c.slotB < deltaCount ) ? m_deltaAngles[ c.slotB ] : TVector3();
                ref.invMassA = c.invMassA;
                ref.invMassB = c.invMassB;
                ref.invInertiaA = c.invInertiaA;
                ref.invInertiaB = c.invInertiaB;
                ref.normal = c.normal;
                ref.tangent1 = c.tangent1;
                ref.tangent2 = c.tangent2;
                ref.surfaceVelocity = c.surfaceVelocity;
                ref.friction = c.friction;
                ref.rollingResistance = c.rollingResistance;
                ref.pointCount = c.pointCount;

                for ( UInt32 p = 0; p < c.pointCount && p < 4U; ++p )
                {
                    SPreparedPoint& pp = c.points[ p ];
                    typename TWide::SPointRef& pref = ref.points[ p ];
                    pref.rA = &pp.rA;
                    pref.rB = &pp.rB;
                    pref.baseSeparation = pp.baseSeparation;
                    pref.normalMass = pp.normalMass;
                    pref.tangentMass1 = pp.tangentMass1;
                    pref.tangentMass2 = pp.tangentMass2;
                    pref.normalImpulse = &pp.normalImpulse;
                    pref.tangentImpulse1 = &pp.tangentImpulse1;
                    pref.tangentImpulse2 = &pp.tangentImpulse2;
                    pref.rollingImpulse = &pp.rollingImpulse;
                    pref.maxNormalImpulse = &pp.maxNormalImpulse;
                    pref.totalNormalImpulse = &pp.totalNormalImpulse;
                    pref.totalTangentImpulse1 = &pp.totalTangentImpulse1;
                    pref.totalTangentImpulse2 = &pp.totalTangentImpulse2;
                }
            }

            TWide::SolveBlock4( lanes, subStepDt, linearSlop, maxPushVel, m_biasRate, m_massScale, m_impulseScale, useBias );

            for ( UInt32 l = 0; l < 4U; ++l )
            {
                SPreparedContact& c = m_constraints[ indices[ l ] ];
                if ( lanes[ l ].dynA )
                {
                    awake.m_linearVelocities[ c.slotA ] = lanes[ l ].vA;
                    awake.m_angularVelocities[ c.slotA ] = lanes[ l ].wA;
                }
                if ( lanes[ l ].dynB )
                {
                    awake.m_linearVelocities[ c.slotB ] = lanes[ l ].vB;
                    awake.m_angularVelocities[ c.slotB ] = lanes[ l ].wB;
                }
            }
        }
    }

    for ( ; i < end; ++i )
        SolveConstraint( awake, bucket[ i ], subStepDt, linearSlop, maxPushVel, useBias );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::SolveVelocities( TSolverSet& awake,
                                                  const CConstraintGraph& constraintGraph,
                                                  const T& subStepDt,
                                                  const T& linearSlop,
                                                  const T& maxPushVelocity,
                                                  bool useBias,
                                                  CIPhysicsParallelExecutor* executor,
                                                  UInt32 minParallelBatch )
{
    if ( useBias )
    {
        if ( m_isFirstSubStep )
        {
            /* Reset step-accumulated force totals on first sub-step while keeping warm-start impulses */
            const T zero = TMathTraits::Zero();
            for ( size_t i = 0; i < m_constraints.size(); ++i )
            {
                for ( UInt32 p = 0; p < m_constraints[ i ].pointCount; ++p )
                {
                    m_constraints[ i ].points[ p ].totalNormalImpulse = zero;
                    m_constraints[ i ].points[ p ].totalTangentImpulse1 = zero;
                    m_constraints[ i ].points[ p ].totalTangentImpulse2 = zero;
                }
            }
            m_isFirstSubStep = false;
        }
    }

    for ( UInt32 color = 0; color < CConstraintGraph::ColorBucketCount; ++color )
    {
        const GUCEF::vector< UInt32 >& bucket = constraintGraph.GetColorConstraints( color );
        const UInt32 count = static_cast< UInt32 >( bucket.size() );
        if ( 0 == count )
            continue;

        const bool runParallel = ( color < CConstraintGraph::MaxColors )
                              && ( GUCEF_NULL != executor )
                              && ( executor->GetMaxParticipantCount() > 1U )
                              && ( count >= minParallelBatch );
        if ( runParallel )
        {
            const UInt32 blockSize = 32U;
            const UInt32 chunks = ( count + blockSize - 1U ) / blockSize;
            CSolveChunkBody body( *this, awake, bucket, blockSize, subStepDt, linearSlop, maxPushVelocity, useBias );
            executor->Run( body, chunks );
        }
        else
        {
            SolveRange( awake, bucket, 0U, count, subStepDt, linearSlop, maxPushVelocity, useBias, color < CConstraintGraph::MaxColors );
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::ApplyRestitution( TSolverSet& awake,
                                                   const CConstraintGraph& constraintGraph,
                                                   const T& restitutionThreshold,
                                                   CIPhysicsParallelExecutor* executor,
                                                   UInt32 minParallelBatch )
{
    for ( UInt32 color = 0; color < CConstraintGraph::ColorBucketCount; ++color )
    {
        const GUCEF::vector< UInt32 >& bucket = constraintGraph.GetColorConstraints( color );
        const UInt32 count = static_cast< UInt32 >( bucket.size() );
        if ( 0 == count )
            continue;

        const bool runParallel = ( color < CConstraintGraph::MaxColors )
                              && ( GUCEF_NULL != executor )
                              && ( executor->GetMaxParticipantCount() > 1U )
                              && ( count >= minParallelBatch );
        if ( runParallel )
        {
            const UInt32 blockSize = 32U;
            const UInt32 chunks = ( count + blockSize - 1U ) / blockSize;
            CRestitutionChunkBody body( *this, awake, bucket, blockSize, restitutionThreshold );
            executor->Run( body, chunks );
        }
        else
        {
            for ( UInt32 i = 0; i < count; ++i )
                ApplyRestitutionConstraint( awake, bucket[ i ], restitutionThreshold );
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTContactSolver< T, TPosition >::StoreImpulsesAndReports( TContactCache& contactCache,
                                                         const T& subStepDt,
                                                         const T& hitEventThreshold,
                                                         TStepEvents& stepEvents )
{GUCEF_TRACE;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T invSubStepDt = ( subStepDt > zero ) ? ( one / subStepDt ) : zero;
    GUCEF::vector< typename TContactCache::SContactRecord >& contacts = contactCache.GetContacts();

    /* m_constraints is already in canonical pairKey order */
    for ( size_t i = 0; i < m_constraints.size(); ++i )
    {
        const SPreparedContact& sc = m_constraints[ i ];
        typename TContactCache::SContactRecord& cRec = contacts[ sc.contactIndex ];

        T sumNormalImp = zero;
        T sumMaxImp = zero;
        T sumT1 = zero;
        T sumT2 = zero;
        T maxApproach = zero;
        UInt32 fastestPoint = 0;
        MATH::CTVector3D< TPosition > weightedSum;
        T weightTotal = zero;

        for ( UInt32 p = 0; p < sc.pointCount; ++p )
        {
            const SPreparedPoint& pp = sc.points[ p ];
            if ( p < cRec.manifold.GetPointCount() )
            {
                cRec.manifold.m_points[ p ].normalImpulse = pp.normalImpulse;
                cRec.manifold.m_points[ p ].tangentImpulse1 = pp.tangentImpulse1;
                cRec.manifold.m_points[ p ].tangentImpulse2 = pp.tangentImpulse2;
                cRec.manifold.m_points[ p ].rollingImpulse = pp.rollingImpulse;
            }

            /* Total impulse actually applied this step (sub-stepped equilibrium = normalImpulse per sub-step) */
            const T ptNorm = ( pp.normalImpulse > zero ) ? pp.normalImpulse : zero;
            sumNormalImp += ptNorm;
            sumMaxImp += pp.maxNormalImpulse;
            sumT1 += pp.tangentImpulse1;
            sumT2 += pp.tangentImpulse2;

            const T approach = -pp.preSolveNormalSpeed;
            if ( approach > maxApproach )
            {
                maxApproach = approach;
                fastestPoint = p;
            }

            if ( ptNorm > zero )
            {
                const TPosition wPos = static_cast< TPosition >( ptNorm );
                weightedSum.x += pp.worldPoint.x * wPos;
                weightedSum.y += pp.worldPoint.y * wPos;
                weightedSum.z += pp.worldPoint.z * wPos;
                weightTotal += ptNorm;
            }
        }

        if ( sc.wantsHitEvent && ( cRec.isTouching || sumNormalImp > zero || sumMaxImp > zero ) && maxApproach >= hitEventThreshold && sc.pointCount > 0U )
        {
            typename TStepEvents::THit hit;
            hit.pairKey = sc.pairKey;
            hit.bodyIdA = sc.bodyIdA;
            hit.bodyIdB = sc.bodyIdB;
            hit.colliderIdA = sc.colliderIdA;
            hit.colliderIdB = sc.colliderIdB;
            hit.userIdA = sc.userIdA;
            hit.userIdB = sc.userIdB;
            hit.point = sc.points[ fastestPoint ].worldPoint;
            hit.normal = sc.normal;
            hit.approachSpeed = maxApproach;
            hit.materialIdA = sc.materialIdA;
            hit.materialIdB = sc.materialIdB;
            stepEvents.m_hits.push_back( hit );
        }

        if ( sc.wantsForceReport && cRec.isTouching && sc.pointCount > 0U && subStepDt > zero )
        {
            /* Warm-started normalImpulse is in sub-step impulse units (m*g*subStepDt),
               so dividing by subStepDt recovers equilibrium force m*g for any subStepCount. */
            typename TStepEvents::TForceReport rep;
            rep.pairKey = sc.pairKey;
            rep.bodyIdA = sc.bodyIdA;
            rep.bodyIdB = sc.bodyIdB;
            rep.colliderIdA = sc.colliderIdA;
            rep.colliderIdB = sc.colliderIdB;
            rep.userIdA = sc.userIdA;
            rep.userIdB = sc.userIdB;
            rep.normal = sc.normal;
            rep.normalImpulse = sumNormalImp;
            rep.tangentImpulse = TMathTraits::Sqrt( sumT1 * sumT1 + sumT2 * sumT2 );
            const TVector3 totalImpVec = sc.normal * sumNormalImp + sc.tangent1 * sumT1 + sc.tangent2 * sumT2;
            rep.force = totalImpVec * invSubStepDt;
            rep.totalForceMagnitude = rep.force.GetLength();
            rep.pointCount = sc.pointCount;
            for ( UInt32 p = 0; p < sc.pointCount; ++p )
                rep.pointNormalImpulses[ p ] = sc.points[ p ].normalImpulse;

            if ( weightTotal > zero )
            {
                const TPosition invW = MATH::CTNumericTraits< TPosition >::One() / static_cast< TPosition >( weightTotal );
                rep.weightedPoint = TPosPoint3( weightedSum.x * invW, weightedSum.y * invW, weightedSum.z * invW );
            }
            else
            {
                rep.weightedPoint = sc.points[ 0 ].worldPoint;
            }
            stepEvents.m_forceReports.push_back( rep );
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTContactSolver< T, TPosition >::ValidateGraph( const CConstraintGraph& constraintGraph ) const
{
    return constraintGraph.Validate( m_valBodyA, m_valTypeA, m_valBodyB, m_valTypeB );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTContactSolver< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTContactSolver< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTContactSolver< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTContactSolver< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
