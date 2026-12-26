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

#include "gucefPHYSICS_CTJointSolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      SJointRecord & SPreparedJoint                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTJointSolver< T, TPosition >::SJointRecord::SJointRecord( void )
    : generation( 1U )
    , alive( false )
    , enabled( true )
    , broken( false )
    , collideConnected( false )
    , colorIndex( 0xFFU )
    , type( PHYSICSJOINT_UNKNOWN )
    , bodyIdA( SPhysicsObjectId::Invalid() )
    , bodyIdB( SPhysicsObjectId::Invalid() )
    , userId( 0ULL )
    , localAnchorA()
    , localAnchorB()
    , localBasisA( TQuat::Identity() )
    , localBasisB( TQuat::Identity() )
    , breakForce( TMathTraits::Zero() )
    , breakTorque( TMathTraits::Zero() )
    , hertz( TMathTraits::Zero() )
    , dampingRatio( TMathTraits::Zero() )
    , linearHertz( TMathTraits::Zero() )
    , linearDampingRatio( TMathTraits::Zero() )
    , angularHertz( TMathTraits::Zero() )
    , angularDampingRatio( TMathTraits::Zero() )
    , minLength( TMathTraits::Zero() )
    , maxLength( TMathTraits::Zero() )
    , swingLimitY( TMathTraits::Zero() )
    , swingLimitZ( TMathTraits::Zero() )
    , twistMin( TMathTraits::Zero() )
    , twistMax( TMathTraits::Zero() )
    , angularFriction( TMathTraits::Zero() )
    , enableSwingLimit( false )
    , enableTwistLimit( false )
    , linearOffset()
    , angularOffset( TQuat::Identity() )
    , motorMaxForce( TMathTraits::Zero() )
    , motorMaxTorque( TMathTraits::Zero() )
    , correctionFactor( TKindTraits::FromFloat64( 0.3 ) )
    , steeringAngle( TMathTraits::Zero() )
    , enableSteering( false )
    , targetPosition()
    , coupledJointIdA( SPhysicsObjectId::Invalid() )
    , coupledJointIdB( SPhysicsObjectId::Invalid() )
    , mechRatio( TMathTraits::One() )
    , mechCompliance( TMathTraits::Zero() )
    , mechAxisA( TMathTraits::One(), TMathTraits::Zero(), TMathTraits::Zero() )
    , mechAxisB( TMathTraits::One(), TMathTraits::Zero(), TMathTraits::Zero() )
    , isPrismaticA( false )
    , isPrismaticB( false )
    , pulleyGroundA()
    , pulleyGroundB()
    , pulleySlackAllowed( true )
    , splineClosedLoop( false )
    , splineFollowTangent( false )
    , splineFriction( TMathTraits::Zero() )
    , splineSampleCount( 0U )
    , linImpulse()
    , angImpulse()
    , lastLinearImpulseMag( TMathTraits::Zero() )
    , lastAngularImpulseMag( TMathTraits::Zero() )
{
    const T zero = TMathTraits::Zero();
    for ( UInt32 i = 0; i < 3U; ++i )
    {
        linearModes[ i ] = PHYSICSJOINTAXIS_LOCKED;
        angularModes[ i ] = PHYSICSJOINTAXIS_FREE;
        axisLinImp[ i ] = zero;
        axisAngImp[ i ] = zero;
        limitLinImp[ i ] = zero;
        limitAngImp[ i ] = zero;
        motorLinImp[ i ] = zero;
        motorAngImp[ i ] = zero;
    }
    for ( UInt32 s = 0; s < MaxSplineSamples; ++s )
    {
        splineSamples[ s ] = TVector3();
        splineArcLengths[ s ] = zero;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTJointSolver< T, TPosition >::SPreparedJoint::SPreparedJoint( void )
    : jointIndex( 0U )
    , bodyIndexA( 0U )
    , bodyIndexB( 0U )
    , typeA( PHYSICSBODYTYPE_STATIC )
    , typeB( PHYSICSBODYTYPE_STATIC )
    , slotA( InvalidSlot )
    , slotB( InvalidSlot )
    , hasBodyA( false )
    , dynA( false )
    , dynB( false )
    , invMassA()
    , invMassB()
    , invInertiaA( TMatrix3::Zero() )
    , invInertiaB( TMatrix3::Zero() )
    , rA()
    , rB()
    , anchorError()
    , qFrameA( TQuat::Identity() )
    , qFrameB( TQuat::Identity() )
    , anchorKInv( TMatrix3::Zero() )
    , angKInv( TMatrix3::Zero() )
    , linBias()
    , linSoftRate( TMathTraits::Zero() )
    , linMassScale( TMathTraits::One() )
    , linImpulseScale( TMathTraits::Zero() )
    , angSoftRate( TMathTraits::Zero() )
    , angMassScale( TMathTraits::One() )
    , angImpulseScale( TMathTraits::Zero() )
    , linIsSoft( false )
    , angIsSoft( false )
    , linImpulse()
    , angImpulse()
    , angError()
    , distDirLen( TMathTraits::Zero() )
    , distDir()
    , stepLinAccum()
    , stepAngAccum()
    , warmStart( true )
    , fullTimeStep( TMathTraits::Zero() )
    , subStepDt( TMathTraits::Zero() )
    , subStepCount( 1U )
{
    const T zero = TMathTraits::Zero();
    for ( UInt32 i = 0; i < 3U; ++i )
    {
        axisLinImp[ i ] = zero;
        axisAngImp[ i ] = zero;
        limitLinImp[ i ] = zero;
        limitAngImp[ i ] = zero;
        motorLinImp[ i ] = zero;
        motorAngImp[ i ] = zero;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CHUNK BODIES                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTJointSolver< T, TPosition >::CWarmStartChunkBody::CWarmStartChunkBody( CTJointSolver& solver,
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
CTJointSolver< T, TPosition >::CWarmStartChunkBody::ExecuteChunk( UInt32 chunkIndex, UInt32 )
{
    const UInt32 total = static_cast< UInt32 >( m_bucket.size() );
    const UInt32 begin = chunkIndex * m_blockSize;
    UInt32 end = begin + m_blockSize;
    if ( end > total ) end = total;
    for ( UInt32 i = begin; i < end; ++i )
        m_solver.WarmStartJoint( m_awake, m_bucket[ i ] );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTJointSolver< T, TPosition >::CSolveChunkBody::CSolveChunkBody( CTJointSolver& solver,
                                                                 TSolverSet& awake,
                                                                 const GUCEF::vector< UInt32 >& bucket,
                                                                 UInt32 blockSize,
                                                                 const T& subStepDt,
                                                                 bool useBias )
    : m_solver( solver )
    , m_awake( awake )
    , m_bucket( bucket )
    , m_blockSize( blockSize )
    , m_subStepDt( subStepDt )
    , m_useBias( useBias )
{
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::CSolveChunkBody::ExecuteChunk( UInt32 chunkIndex, UInt32 )
{
    const UInt32 total = static_cast< UInt32 >( m_bucket.size() );
    const UInt32 begin = chunkIndex * m_blockSize;
    UInt32 end = begin + m_blockSize;
    if ( end > total ) end = total;
    for ( UInt32 i = begin; i < end; ++i )
        m_solver.SolveJoint( m_awake, m_bucket[ i ], m_subStepDt, m_useBias );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      MATH HELPERS                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTJointSolver< T, TPosition >::TVector3
CTJointSolver< T, TPosition >::ComputeDofInvMass( const T& invMass, UInt32 dofMask )
{
    const T zero = TMathTraits::Zero();
    return TVector3(
        ( 0 != ( dofMask & PHYSICSDOF_TRANSLATION_X ) ) ? invMass : zero,
        ( 0 != ( dofMask & PHYSICSDOF_TRANSLATION_Y ) ) ? invMass : zero,
        ( 0 != ( dofMask & PHYSICSDOF_TRANSLATION_Z ) ) ? invMass : zero );
}

template < typename T, typename TPosition >
typename CTJointSolver< T, TPosition >::TMatrix3
CTJointSolver< T, TPosition >::ComputeDofInvInertia( const TMatrix3& worldInvI, UInt32 dofMask )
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

template < typename T, typename TPosition >
bool
CTJointSolver< T, TPosition >::Invert3x3( const TMatrix3& m, TMatrix3& outInv )
{
    const T det = m( 0, 0 ) * ( m( 1, 1 ) * m( 2, 2 ) - m( 1, 2 ) * m( 2, 1 ) )
                - m( 0, 1 ) * ( m( 1, 0 ) * m( 2, 2 ) - m( 1, 2 ) * m( 2, 0 ) )
                + m( 0, 2 ) * ( m( 1, 0 ) * m( 2, 1 ) - m( 1, 1 ) * m( 2, 0 ) );
    const T eps = TKindTraits::FromFloat64( 1e-12 );
    const T absDet = ( det < TMathTraits::Zero() ) ? -det : det;
    if ( absDet <= eps )
    {
        outInv = TMatrix3::Zero();
        return false;
    }
    const T invDet = TMathTraits::One() / det;
    outInv( 0, 0 ) = ( m( 1, 1 ) * m( 2, 2 ) - m( 1, 2 ) * m( 2, 1 ) ) * invDet;
    outInv( 0, 1 ) = ( m( 0, 2 ) * m( 2, 1 ) - m( 0, 1 ) * m( 2, 2 ) ) * invDet;
    outInv( 0, 2 ) = ( m( 0, 1 ) * m( 1, 2 ) - m( 0, 2 ) * m( 1, 1 ) ) * invDet;
    outInv( 1, 0 ) = ( m( 1, 2 ) * m( 2, 0 ) - m( 1, 0 ) * m( 2, 2 ) ) * invDet;
    outInv( 1, 1 ) = ( m( 0, 0 ) * m( 2, 2 ) - m( 0, 2 ) * m( 2, 0 ) ) * invDet;
    outInv( 1, 2 ) = ( m( 0, 2 ) * m( 1, 0 ) - m( 0, 0 ) * m( 1, 2 ) ) * invDet;
    outInv( 2, 0 ) = ( m( 1, 0 ) * m( 2, 1 ) - m( 1, 1 ) * m( 2, 0 ) ) * invDet;
    outInv( 2, 1 ) = ( m( 0, 1 ) * m( 2, 0 ) - m( 0, 0 ) * m( 2, 1 ) ) * invDet;
    outInv( 2, 2 ) = ( m( 0, 0 ) * m( 1, 1 ) - m( 0, 1 ) * m( 1, 0 ) ) * invDet;
    return true;
}

template < typename T, typename TPosition >
T
CTJointSolver< T, TPosition >::ComputeEffectiveMass1DLin( const SPreparedJoint& pj, const TVector3& axis )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T linA = axis.x * axis.x * pj.invMassA.x + axis.y * axis.y * pj.invMassA.y + axis.z * axis.z * pj.invMassA.z;
    const T linB = axis.x * axis.x * pj.invMassB.x + axis.y * axis.y * pj.invMassB.y + axis.z * axis.z * pj.invMassB.z;
    const TVector3 rAxN = pj.rA.Cross( axis );
    const TVector3 rBxN = pj.rB.Cross( axis );
    const T angA = rAxN.Dot( pj.invInertiaA * rAxN );
    const T angB = rBxN.Dot( pj.invInertiaB * rBxN );
    const T denom = linA + linB + angA + angB;
    return ( denom > TKindTraits::FromFloat64( 1e-12 ) ) ? ( one / denom ) : zero;
}

template < typename T, typename TPosition >
T
CTJointSolver< T, TPosition >::ComputeEffectiveMass1DAng( const SPreparedJoint& pj, const TVector3& axis )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T denom = axis.Dot( pj.invInertiaA * axis ) + axis.Dot( pj.invInertiaB * axis );
    return ( denom > TKindTraits::FromFloat64( 1e-12 ) ) ? ( one / denom ) : zero;
}

template < typename T, typename TPosition >
typename CTJointSolver< T, TPosition >::TVector3
CTJointSolver< T, TPosition >::QuatErrorToAxisAngle( const TQuat& qCurr, const TQuat& qRef )
{
    const T zero = TMathTraits::Zero();
    TQuat qErr = qCurr * qRef.Inverse();
    if ( qErr.w < zero )
        qErr = TQuat::FromXYZW( -qErr.x, -qErr.y, -qErr.z, -qErr.w );
    const TVector3 v( qErr.x, qErr.y, qErr.z );
    const T vLen = v.GetLength();
    if ( !( vLen > TKindTraits::FromFloat64( 1e-9 ) ) )
        return TVector3();
    const T angle = TMathTraits::FromInt32( 2 ) * TMathTraits::Atan2( vLen, qErr.w );
    return v * ( angle / vLen );
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::ComputeSoftCoeffs( const T& hertz,
                                                  const T& dampingRatio,
                                                  const T& fullTimeStep,
                                                  const T& subStepDt,
                                                  UInt32 subStepCount,
                                                  T& outBiasRate,
                                                  T& outMassScale,
                                                  T& outImpScale )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T two = TMathTraits::FromInt32( 2 );
    if ( !( hertz > zero ) || !( fullTimeStep > zero ) || !( subStepDt > zero ) )
    {
        outBiasRate = zero;
        outMassScale = one;
        outImpScale = zero;
        return;
    }
    const T effSub = TMathTraits::FromInt32( static_cast< Int32 >( subStepCount > 0U ? subStepCount : 1U ) );
    const T maxHertz = effSub / ( fullTimeStep * TMathTraits::FromInt32( 4 ) );
    const T effHertz = ( hertz < maxHertz ) ? hertz : maxHertz;
    const T omega = TKindTraits::FromFloat64( 6.28318530717958647692 ) * effHertz;
    const T a1 = two * dampingRatio + subStepDt * omega;
    const T a2 = subStepDt * omega * a1;
    const T a3 = one / ( one + a2 );
    outBiasRate = ( a1 > zero ) ? ( omega / a1 ) : zero;
    outMassScale = a2 * a3;
    outImpScale = a3;
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::ApplyLinImpulse( const SPreparedJoint& pj,
                                                TVector3& vA,
                                                TVector3& wA,
                                                TVector3& vB,
                                                TVector3& wB,
                                                const TVector3& P )
{
    if ( pj.dynA )
    {
        vA -= TVector3( P.x * pj.invMassA.x, P.y * pj.invMassA.y, P.z * pj.invMassA.z );
        wA -= pj.invInertiaA * pj.rA.Cross( P );
    }
    if ( pj.dynB )
    {
        vB += TVector3( P.x * pj.invMassB.x, P.y * pj.invMassB.y, P.z * pj.invMassB.z );
        wB += pj.invInertiaB * pj.rB.Cross( P );
    }
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::ApplyAngImpulse( const SPreparedJoint& pj,
                                                TVector3& wA,
                                                TVector3& wB,
                                                const TVector3& L )
{
    if ( pj.dynA )
        wA -= pj.invInertiaA * L;
    if ( pj.dynB )
        wB += pj.invInertiaB * L;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      LIFECYCLE & POOL MANAGEMENT                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTJointSolver< T, TPosition >::CTJointSolver( void )
    : m_joints()
    , m_freeJointIndices()
    , m_liveJointCount( 0U )
    , m_prepared()
    , m_defaultJointHertz( TKindTraits::DefaultJointHertz() )
    , m_defaultJointDamping( TKindTraits::DefaultJointDampingRatio() )
    , m_isFirstSubStep( true )
{
}

template < typename T, typename TPosition >
CTJointSolver< T, TPosition >::~CTJointSolver()
{
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::Clear( void )
{
    m_joints.clear();
    m_freeJointIndices.clear();
    m_prepared.clear();
    m_liveJointCount = 0U;
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::Reserve( UInt32 capacity )
{
    m_joints.reserve( capacity );
    m_freeJointIndices.reserve( capacity );
    m_prepared.reserve( capacity );
}

template < typename T, typename TPosition >
SPhysicsObjectId
CTJointSolver< T, TPosition >::AddJoint( const TJointDescBase& desc )
{
    if ( !desc.m_bodyIdB.IsValid() )
        return SPhysicsObjectId::Invalid();
    if ( desc.m_jointType <= PHYSICSJOINT_UNKNOWN || desc.m_jointType >= PHYSICSJOINT_COUNT )
        return SPhysicsObjectId::Invalid();

    UInt32 idx = 0U;
    if ( !m_freeJointIndices.empty() )
    {
        idx = m_freeJointIndices.back();
        m_freeJointIndices.pop_back();
    }
    else
    {
        idx = static_cast< UInt32 >( m_joints.size() );
        m_joints.push_back( SJointRecord() );
    }

    const UInt32 gen = m_joints[ idx ].generation;
    SJointRecord rec;
    rec.generation = gen;
    rec.alive = true;
    rec.enabled = desc.m_enabled;
    rec.broken = false;
    rec.collideConnected = desc.m_collideConnected;
    rec.type = desc.m_jointType;
    rec.bodyIdA = desc.m_bodyIdA;
    rec.bodyIdB = desc.m_bodyIdB;
    rec.userId = desc.m_userId;
    rec.localAnchorA = desc.m_localAnchorA;
    rec.localAnchorB = desc.m_localAnchorB;
    rec.localBasisA = desc.m_localBasisA.Normalized();
    rec.localBasisB = desc.m_localBasisB.Normalized();
    rec.breakForce = desc.m_breakForce;
    rec.breakTorque = desc.m_breakTorque;
    rec.hertz = desc.m_hertz;
    rec.dampingRatio = desc.m_dampingRatio;

    switch ( desc.m_jointType )
    {
        case PHYSICSJOINT_FIXED:
        {
            const CTFixedJointDesc< T >& d = static_cast< const CTFixedJointDesc< T >& >( desc );
            rec.linearHertz = d.m_linearHertz;
            rec.linearDampingRatio = d.m_linearDampingRatio;
            rec.angularHertz = d.m_angularHertz;
            rec.angularDampingRatio = d.m_angularDampingRatio;
            break;
        }
        case PHYSICSJOINT_HINGE:
        {
            const CTHingeJointDesc< T >& d = static_cast< const CTHingeJointDesc< T >& >( desc );
            rec.angularModes[ 0 ] = d.m_limit.m_enabled ? PHYSICSJOINTAXIS_LIMITED : PHYSICSJOINTAXIS_FREE;
            rec.angularLimits[ 0 ] = d.m_limit;
            rec.angularMotors[ 0 ] = d.m_motor;
            rec.angularSprings[ 0 ] = d.m_spring;
            break;
        }
        case PHYSICSJOINT_SLIDER:
        {
            const CTSliderJointDesc< T >& d = static_cast< const CTSliderJointDesc< T >& >( desc );
            rec.linearModes[ 0 ] = d.m_limit.m_enabled ? PHYSICSJOINTAXIS_LIMITED : PHYSICSJOINTAXIS_FREE;
            rec.linearLimits[ 0 ] = d.m_limit;
            rec.linearMotors[ 0 ] = d.m_motor;
            rec.linearSprings[ 0 ] = d.m_spring;
            break;
        }
        case PHYSICSJOINT_BALL:
            break;
        case PHYSICSJOINT_DISTANCE:
        {
            const CTDistanceJointDesc< T >& d = static_cast< const CTDistanceJointDesc< T >& >( desc );
            rec.minLength = d.m_minLength;
            rec.maxLength = ( d.m_maxLength >= d.m_minLength ) ? d.m_maxLength : d.m_minLength;
            rec.linearSprings[ 0 ] = d.m_spring;
            rec.linearMotors[ 0 ] = d.m_motor;
            break;
        }
        case PHYSICSJOINT_CONE_TWIST:
        {
            const CTConeTwistJointDesc< T >& d = static_cast< const CTConeTwistJointDesc< T >& >( desc );
            rec.swingLimitY = d.m_swingLimitY;
            rec.swingLimitZ = d.m_swingLimitZ;
            rec.twistMin = d.m_twistMin;
            rec.twistMax = d.m_twistMax;
            rec.angularFriction = d.m_angularFriction;
            rec.enableSwingLimit = d.m_enableSwingLimit;
            rec.enableTwistLimit = d.m_enableTwistLimit;
            break;
        }
        case PHYSICSJOINT_SIX_DOF:
        {
            const CTSixDofJointDesc< T >& d = static_cast< const CTSixDofJointDesc< T >& >( desc );
            for ( UInt32 i = 0; i < 3U; ++i )
            {
                rec.linearModes[ i ] = d.m_linearModes[ i ];
                rec.angularModes[ i ] = d.m_angularModes[ i ];
                rec.linearLimits[ i ] = d.m_linearLimits[ i ];
                rec.angularLimits[ i ] = d.m_angularLimits[ i ];
                rec.linearMotors[ i ] = d.m_linearMotors[ i ];
                rec.angularMotors[ i ] = d.m_angularMotors[ i ];
                rec.linearSprings[ i ] = d.m_linearSprings[ i ];
                rec.angularSprings[ i ] = d.m_angularSprings[ i ];
            }
            break;
        }
        case PHYSICSJOINT_MOTOR:
        {
            const CTMotorJointDesc< T >& d = static_cast< const CTMotorJointDesc< T >& >( desc );
            rec.linearOffset = d.m_linearOffset;
            rec.angularOffset = d.m_angularOffset.Normalized();
            rec.motorMaxForce = d.m_maxForce;
            rec.motorMaxTorque = d.m_maxTorque;
            rec.correctionFactor = d.m_correctionFactor;
            break;
        }
        case PHYSICSJOINT_WHEEL:
        {
            const CTWheelJointDesc< T >& d = static_cast< const CTWheelJointDesc< T >& >( desc );
            rec.linearLimits[ 1 ] = d.m_suspensionLimit;
            rec.linearSprings[ 1 ] = d.m_suspensionSpring;
            rec.angularMotors[ 2 ] = d.m_spinMotor;
            rec.steeringAngle = d.m_steeringAngle;
            rec.enableSteering = d.m_enableSteering;
            break;
        }
        case PHYSICSJOINT_TARGET:
        {
            const CTTargetJointDesc< T >& d = static_cast< const CTTargetJointDesc< T >& >( desc );
            rec.targetPosition = d.m_targetPosition;
            rec.motorMaxForce = d.m_maxForce;
            rec.linearSprings[ 0 ] = d.m_spring;
            break;
        }
        case PHYSICSJOINT_GEAR:
        {
            const CTGearJointDesc< T >& d = static_cast< const CTGearJointDesc< T >& >( desc );
            rec.coupledJointIdA = d.m_jointIdA;
            rec.coupledJointIdB = d.m_jointIdB;
            rec.mechRatio = d.m_ratio;
            rec.mechCompliance = d.m_compliance;
            rec.isPrismaticA = d.m_isPrismaticA;
            rec.isPrismaticB = d.m_isPrismaticB;
            rec.mechAxisA = d.m_axisA;
            rec.mechAxisB = d.m_axisB;
            break;
        }
        case PHYSICSJOINT_PULLEY:
        {
            const CTPulleyJointDesc< T >& d = static_cast< const CTPulleyJointDesc< T >& >( desc );
            rec.pulleyGroundA = d.m_groundAnchorA;
            rec.pulleyGroundB = d.m_groundAnchorB;
            rec.mechRatio = d.m_ratio;
            rec.maxLength = d.m_maxLength;
            rec.minLength = d.m_minLength;
            rec.pulleySlackAllowed = d.m_isSlackAllowed;
            break;
        }
        case PHYSICSJOINT_RACK_AND_PINION:
        {
            const CTRackAndPinionJointDesc< T >& d = static_cast< const CTRackAndPinionJointDesc< T >& >( desc );
            rec.coupledJointIdA = d.m_pinionJointId;
            rec.coupledJointIdB = d.m_rackJointId;
            rec.mechRatio = d.m_ratio;
            rec.mechCompliance = d.m_compliance;
            rec.mechAxisA = d.m_pinionAxis;
            rec.mechAxisB = d.m_rackAxis;
            break;
        }
        case PHYSICSJOINT_SPLINE_PATH:
        {
            const CTSplinePathJointDesc< T >& d = static_cast< const CTSplinePathJointDesc< T >& >( desc );
            rec.splineClosedLoop = d.m_closedLoop;
            rec.splineFollowTangent = d.m_followTangent;
            rec.minLength = d.m_minArcLength;
            rec.maxLength = d.m_maxArcLength;
            rec.linearMotors[ 0 ] = d.m_motor;
            rec.splineFriction = d.m_friction;

            const UInt32 ctrlCount = static_cast< UInt32 >( d.m_controlPoints.size() );
            rec.splineSampleCount = 0U;
            if ( ctrlCount >= 2U )
            {
                const UInt32 segCount = d.m_closedLoop ? ctrlCount : ( ctrlCount - 1U );
                const UInt32 samplesPerSeg = ( d.m_samplesPerSegment > 0U ) ? d.m_samplesPerSegment : 1U;
                UInt32 totalSamples = segCount * samplesPerSeg + 1U;
                if ( totalSamples > MaxSplineSamples )
                    totalSamples = MaxSplineSamples;
                const T zero = TMathTraits::Zero();
                const T one = TMathTraits::One();
                const T half = one / TMathTraits::FromInt32( 2 );
                T arc = zero;
                for ( UInt32 s = 0U; s < totalSamples; ++s )
                {
                    const UInt32 denomSamples = ( totalSamples > 1U ) ? ( totalSamples - 1U ) : 1U;
                    const UInt32 scaledNum = s * segCount;
                    UInt32 seg = scaledNum / denomSamples;
                    if ( seg >= segCount ) seg = segCount - 1U;
                    const UInt32 remNum = scaledNum - seg * denomSamples;
                    const T t = ( totalSamples > 1U )
                        ? ( TMathTraits::FromInt32( static_cast< Int32 >( remNum ) ) / TMathTraits::FromInt32( static_cast< Int32 >( denomSamples ) ) )
                        : zero;
                    const T t2 = t * t;
                    const T t3 = t2 * t;

                    const UInt32 i1 = seg % ctrlCount;
                    const UInt32 i2 = ( seg + 1U ) % ctrlCount;
                    const UInt32 i0 = d.m_closedLoop ? ( ( seg + ctrlCount - 1U ) % ctrlCount ) : ( seg > 0U ? seg - 1U : 0U );
                    const UInt32 i3 = d.m_closedLoop ? ( ( seg + 2U ) % ctrlCount ) : ( ( seg + 2U < ctrlCount ) ? seg + 2U : ctrlCount - 1U );

                    const TVector3& p0 = d.m_controlPoints[ i0 ];
                    const TVector3& p1 = d.m_controlPoints[ i1 ];
                    const TVector3& p2 = d.m_controlPoints[ i2 ];
                    const TVector3& p3 = d.m_controlPoints[ i3 ];

                    /* Catmull-Rom interpolation */
                    const TVector3 sample = (
                        p1 * TMathTraits::FromInt32( 2 ) +
                        ( p2 - p0 ) * t +
                        ( p0 * TMathTraits::FromInt32( 2 ) - p1 * TMathTraits::FromInt32( 5 ) + p2 * TMathTraits::FromInt32( 4 ) - p3 ) * t2 +
                        ( -p0 + p1 * TMathTraits::FromInt32( 3 ) - p2 * TMathTraits::FromInt32( 3 ) + p3 ) * t3 ) * half;

                    rec.splineSamples[ s ] = sample;
                    if ( s > 0U )
                        arc += ( sample - rec.splineSamples[ s - 1U ] ).GetLength();
                    rec.splineArcLengths[ s ] = arc;
                }
                rec.splineSampleCount = totalSamples;
            }
            break;
        }
        default:
            break;
    }

    m_joints[ idx ] = rec;
    ++m_liveJointCount;
    return SPhysicsObjectId::Make( idx, gen );
}

template < typename T, typename TPosition >
bool
CTJointSolver< T, TPosition >::RemoveJoint( const SPhysicsObjectId& jointId, SJointBodyPair* outPair )
{
    if ( !jointId.IsValid() || jointId.index >= static_cast< UInt32 >( m_joints.size() ) )
        return false;
    SJointRecord& rec = m_joints[ jointId.index ];
    if ( !rec.alive || rec.generation != jointId.generation )
        return false;
    if ( GUCEF_NULL != outPair )
    {
        outPair->bodyIdA = rec.bodyIdA;
        outPair->bodyIdB = rec.bodyIdB;
        outPair->collideConnected = rec.collideConnected;
    }
    rec.alive = false;
    rec.enabled = false;
    ++rec.generation;
    if ( 0U == rec.generation )
        rec.generation = 1U;
    m_freeJointIndices.push_back( jointId.index );
    if ( m_liveJointCount > 0U )
        --m_liveJointCount;
    return true;
}

template < typename T, typename TPosition >
UInt32
CTJointSolver< T, TPosition >::RemoveJointsForBody( const SPhysicsObjectId& bodyId,
                                                    GUCEF::vector< SPhysicsJointBreakRecord< T > >& outBreakRecords,
                                                    GUCEF::vector< SJointBodyPair >& outRemovedPairs )
{
    UInt32 removed = 0U;
    for ( size_t i = 0; i < m_joints.size(); ++i )
    {
        SJointRecord& rec = m_joints[ i ];
        if ( !rec.alive )
            continue;
        if ( rec.bodyIdA == bodyId || rec.bodyIdB == bodyId )
        {
            SPhysicsJointBreakRecord< T > br;
            br.jointId = SPhysicsObjectId::Make( static_cast< UInt32 >( i ), rec.generation );
            br.userId = rec.userId;
            br.reason = PHYSICSJOINTBREAK_BODY_REMOVED;
            br.impulse = TMathTraits::Zero();
            outBreakRecords.push_back( br );

            SJointBodyPair pair;
            pair.bodyIdA = rec.bodyIdA;
            pair.bodyIdB = rec.bodyIdB;
            pair.collideConnected = rec.collideConnected;
            outRemovedPairs.push_back( pair );

            rec.alive = false;
            rec.enabled = false;
            rec.broken = true;
            ++rec.generation;
            if ( 0U == rec.generation )
                rec.generation = 1U;
            m_freeJointIndices.push_back( static_cast< UInt32 >( i ) );
            if ( m_liveJointCount > 0U )
                --m_liveJointCount;
            ++removed;
        }
    }
    return removed;
}

template < typename T, typename TPosition >
const typename CTJointSolver< T, TPosition >::SJointRecord*
CTJointSolver< T, TPosition >::FindJoint( const SPhysicsObjectId& jointId ) const
{
    if ( !jointId.IsValid() || jointId.index >= static_cast< UInt32 >( m_joints.size() ) )
        return GUCEF_NULL;
    const SJointRecord& rec = m_joints[ jointId.index ];
    return ( rec.alive && rec.generation == jointId.generation ) ? &rec : GUCEF_NULL;
}

template < typename T, typename TPosition >
typename CTJointSolver< T, TPosition >::SJointRecord*
CTJointSolver< T, TPosition >::FindJointMutable( const SPhysicsObjectId& jointId )
{
    if ( !jointId.IsValid() || jointId.index >= static_cast< UInt32 >( m_joints.size() ) )
        return GUCEF_NULL;
    SJointRecord& rec = m_joints[ jointId.index ];
    return ( rec.alive && rec.generation == jointId.generation ) ? &rec : GUCEF_NULL;
}

template < typename T, typename TPosition >
bool
CTJointSolver< T, TPosition >::HasNonCollidingJointBetween( UInt32 bodyIndexA, UInt32 bodyIndexB ) const
{
    for ( size_t i = 0; i < m_joints.size(); ++i )
    {
        const SJointRecord& rec = m_joints[ i ];
        if ( !rec.alive || rec.broken || rec.collideConnected || !rec.bodyIdA.IsValid() )
            continue;
        if ( ( rec.bodyIdA.index == bodyIndexA && rec.bodyIdB.index == bodyIndexB )
          || ( rec.bodyIdA.index == bodyIndexB && rec.bodyIdB.index == bodyIndexA ) )
            return true;
    }
    return false;
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::CollectLiveDynamicEdges( const GUCEF::vector< bool >& isDynamicByBodyIndex,
                                                        GUCEF::vector< UInt64 >& outEdges ) const
{
    for ( size_t i = 0; i < m_joints.size(); ++i )
    {
        const SJointRecord& rec = m_joints[ i ];
        if ( !rec.alive || rec.broken || !rec.enabled || !rec.bodyIdA.IsValid() || !rec.bodyIdB.IsValid() )
            continue;
        const UInt32 idxA = rec.bodyIdA.index;
        const UInt32 idxB = rec.bodyIdB.index;
        if ( idxA >= static_cast< UInt32 >( isDynamicByBodyIndex.size() )
          || idxB >= static_cast< UInt32 >( isDynamicByBodyIndex.size() ) )
            continue;
        if ( !isDynamicByBodyIndex[ idxA ] || !isDynamicByBodyIndex[ idxB ] )
            continue;
        const UInt32 lo = ( idxA < idxB ) ? idxA : idxB;
        const UInt32 hi = ( idxA < idxB ) ? idxB : idxA;
        outEdges.push_back( ( static_cast< UInt64 >( lo ) << 32 ) | static_cast< UInt64 >( hi ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      PREPARE / WARM START / SOLVE / FINALIZE                            //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::Prepare( const TSolverSet&,
                                        const TBodyAccessor& bodyAccessor,
                                        const TSettings& settings,
                                        UInt32 bodyCapacity,
                                        const T& fullTimeStep,
                                        const T& subStepDt,
                                        CConstraintGraph& jointGraph )
{GUCEF_TRACE;

    m_prepared.clear();
    jointGraph.ResetBuckets( bodyCapacity );
    m_defaultJointHertz = settings.GetJointHertz();
    m_defaultJointDamping = settings.GetJointDampingRatio();
    m_isFirstSubStep = true;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const bool warmStart = settings.GetEnableWarmStarting();
    const UInt32 subSteps = ( settings.GetSubStepCount() > 0U ) ? settings.GetSubStepCount() : 1U;

    for ( size_t ji = 0; ji < m_joints.size(); ++ji )
    {
        SJointRecord& rec = m_joints[ ji ];
        if ( !rec.alive || !rec.enabled || rec.broken )
            continue;

        TPhysicsBodyType typeB = PHYSICSBODYTYPE_STATIC;
        UInt32 slotB = InvalidSlot;
        TPosVector3 comB, origB;
        TQuat rotB;
        T invMB = zero;
        TMatrix3 invIB = TMatrix3::Zero();
        UInt32 dofB = PHYSICSDOF_ALL;
        if ( !bodyAccessor.GetJointBodyData( rec.bodyIdB, typeB, slotB, comB, origB, rotB, invMB, invIB, dofB ) )
            continue;

        SPreparedJoint pj;
        pj.jointIndex = static_cast< UInt32 >( ji );
        pj.bodyIndexB = rec.bodyIdB.index;
        pj.typeB = typeB;
        pj.slotB = slotB;
        pj.dynB = ( PHYSICSBODYTYPE_DYNAMIC == typeB && slotB != InvalidSlot );
        pj.warmStart = warmStart;
        pj.fullTimeStep = fullTimeStep;
        pj.subStepDt = subStepDt;
        pj.subStepCount = subSteps;

        TPosVector3 comA, origA;
        TQuat rotA = TQuat::Identity();
        T invMA = zero;
        TMatrix3 invIA = TMatrix3::Zero();
        UInt32 dofA = 0U;

        if ( rec.bodyIdA.IsValid() )
        {
            TPhysicsBodyType typeA = PHYSICSBODYTYPE_STATIC;
            UInt32 slotA = InvalidSlot;
            if ( !bodyAccessor.GetJointBodyData( rec.bodyIdA, typeA, slotA, comA, origA, rotA, invMA, invIA, dofA ) )
                continue;
            pj.hasBodyA = true;
            pj.bodyIndexA = rec.bodyIdA.index;
            pj.typeA = typeA;
            pj.slotA = slotA;
            pj.dynA = ( PHYSICSBODYTYPE_DYNAMIC == typeA && slotA != InvalidSlot );
        }
        else
        {
            pj.hasBodyA = false;
            pj.bodyIndexA = 0U;
            pj.typeA = PHYSICSBODYTYPE_STATIC;
            pj.slotA = InvalidSlot;
            pj.dynA = false;
        }

        if ( !pj.dynA && !pj.dynB )
            continue;

        if ( pj.dynA )
        {
            pj.invMassA = ComputeDofInvMass( invMA, dofA );
            pj.invInertiaA = ComputeDofInvInertia( invIA, dofA );
        }
        if ( pj.dynB )
        {
            pj.invMassB = ComputeDofInvMass( invMB, dofB );
            pj.invInertiaB = ComputeDofInvInertia( invIB, dofB );
        }

        const TVector3 worldAnchorOffsetB = rotB.Rotate( rec.localAnchorB );
        const TPosVector3 worldB = origB + TPosVector3(
            static_cast< TPosition >( worldAnchorOffsetB.x ),
            static_cast< TPosition >( worldAnchorOffsetB.y ),
            static_cast< TPosition >( worldAnchorOffsetB.z ) );

        TPosVector3 worldA;
        if ( rec.type == PHYSICSJOINT_TARGET )
        {
            worldA = TPosVector3(
                static_cast< TPosition >( rec.targetPosition.x ),
                static_cast< TPosition >( rec.targetPosition.y ),
                static_cast< TPosition >( rec.targetPosition.z ) );
        }
        else if ( pj.hasBodyA )
        {
            const TVector3 worldAnchorOffsetA = rotA.Rotate( rec.localAnchorA );
            worldA = origA + TPosVector3(
                static_cast< TPosition >( worldAnchorOffsetA.x ),
                static_cast< TPosition >( worldAnchorOffsetA.y ),
                static_cast< TPosition >( worldAnchorOffsetA.z ) );
        }
        else
        {
            worldA = TPosVector3(
                static_cast< TPosition >( rec.localAnchorA.x ),
                static_cast< TPosition >( rec.localAnchorA.y ),
                static_cast< TPosition >( rec.localAnchorA.z ) );
        }

        if ( pj.hasBodyA )
        {
            const TPosVector3 dA = worldA - comA;
            pj.rA = TVector3( static_cast< T >( dA.x ), static_cast< T >( dA.y ), static_cast< T >( dA.z ) );
        }
        const TPosVector3 dB = worldB - comB;
        pj.rB = TVector3( static_cast< T >( dB.x ), static_cast< T >( dB.y ), static_cast< T >( dB.z ) );
        pj.worldAnchorA = TVector3( static_cast< T >( worldA.x ), static_cast< T >( worldA.y ), static_cast< T >( worldA.z ) );
        pj.worldAnchorB = TVector3( static_cast< T >( worldB.x ), static_cast< T >( worldB.y ), static_cast< T >( worldB.z ) );
        pj.worldComA = TVector3( static_cast< T >( comA.x ), static_cast< T >( comA.y ), static_cast< T >( comA.z ) );
        pj.worldComB = TVector3( static_cast< T >( comB.x ), static_cast< T >( comB.y ), static_cast< T >( comB.z ) );
        pj.rotA = rotA;
        pj.rotB = rotB;

        const TPosVector3 errPos = worldB - worldA;
        pj.anchorError = TVector3( static_cast< T >( errPos.x ), static_cast< T >( errPos.y ), static_cast< T >( errPos.z ) );

        pj.qFrameA = ( rotA * rec.localBasisA ).Normalized();
        pj.qFrameB = ( rotB * rec.localBasisB ).Normalized();
        pj.axes[ 0 ] = pj.qFrameA.Rotate( TVector3( one, zero, zero ) );
        pj.axes[ 1 ] = pj.qFrameA.Rotate( TVector3( zero, one, zero ) );
        pj.axes[ 2 ] = pj.qFrameA.Rotate( TVector3( zero, zero, one ) );

        /* 3x3 effective mass matrix for point-to-point anchor constraint */
        TMatrix3 kLin = TMatrix3::Zero();
        for ( UInt32 c = 0; c < 3U; ++c )
        {
            const TVector3 e( ( c == 0U ) ? one : zero, ( c == 1U ) ? one : zero, ( c == 2U ) ? one : zero );
            TVector3 col(
                e.x * ( pj.invMassA.x + pj.invMassB.x ),
                e.y * ( pj.invMassA.y + pj.invMassB.y ),
                e.z * ( pj.invMassA.z + pj.invMassB.z ) );
            if ( pj.dynA )
                col += ( pj.invInertiaA * pj.rA.Cross( e ) ).Cross( pj.rA );
            if ( pj.dynB )
                col += ( pj.invInertiaB * pj.rB.Cross( e ) ).Cross( pj.rB );
            kLin( 0, c ) = col.x;
            kLin( 1, c ) = col.y;
            kLin( 2, c ) = col.z;
        }
        Invert3x3( kLin, pj.anchorKInv );

        /* 3x3 effective mass matrix for angular orientation lock */
        TMatrix3 kAng = pj.invInertiaA + pj.invInertiaB;
        Invert3x3( kAng, pj.angKInv );

        /* Soft-step parameters: default rigid joints to sub-step stability ceiling for unconditional warm-start stability */
        const T effSub = TMathTraits::FromInt32( static_cast< Int32 >( subSteps > 0U ? subSteps : 1U ) );
        const T maxSubStepHz = ( fullTimeStep > zero ) ? ( effSub / ( fullTimeStep * TMathTraits::FromInt32( 4 ) ) ) : m_defaultJointHertz;
        const T rawLinHz = ( rec.type == PHYSICSJOINT_FIXED ) ? rec.linearHertz : rec.hertz;
        const T rawLinZeta = ( rec.type == PHYSICSJOINT_FIXED ) ? rec.linearDampingRatio : rec.dampingRatio;
        const T linHz = ( rawLinHz > zero ) ? rawLinHz : ( ( maxSubStepHz > m_defaultJointHertz ) ? maxSubStepHz : m_defaultJointHertz );
        const T linZeta = ( rawLinHz > zero ) ? rawLinZeta : m_defaultJointDamping;
        if ( linHz > zero && fullTimeStep > zero && subStepDt > zero )
        {
            pj.linIsSoft = true;
            ComputeSoftCoeffs( linHz, linZeta, fullTimeStep, subStepDt, subSteps, pj.linSoftRate, pj.linMassScale, pj.linImpulseScale );
        }
        const T rawAngHz = ( rec.type == PHYSICSJOINT_FIXED ) ? rec.angularHertz : rec.hertz;
        const T rawAngZeta = ( rec.type == PHYSICSJOINT_FIXED ) ? rec.angularDampingRatio : rec.dampingRatio;
        const T angHz = ( rawAngHz > zero ) ? rawAngHz : ( ( maxSubStepHz > m_defaultJointHertz ) ? maxSubStepHz : m_defaultJointHertz );
        const T angZeta = ( rawAngHz > zero ) ? rawAngZeta : m_defaultJointDamping;
        if ( angHz > zero && fullTimeStep > zero && subStepDt > zero )
        {
            pj.angIsSoft = true;
            ComputeSoftCoeffs( angHz, angZeta, fullTimeStep, subStepDt, subSteps, pj.angSoftRate, pj.angMassScale, pj.angImpulseScale );
        }

        pj.angError = QuatErrorToAxisAngle( pj.qFrameB, pj.qFrameA );

        const T dLen = pj.anchorError.GetLength();
        pj.distDirLen = dLen;
        pj.distDir = ( dLen > TKindTraits::FromFloat64( 1e-6 ) ) ? ( pj.anchorError * ( one / dLen ) ) : TVector3( zero, one, zero );

        pj.linImpulse = warmStart ? rec.linImpulse : TVector3();
        pj.angImpulse = warmStart ? rec.angImpulse : TVector3();
        for ( UInt32 a = 0; a < 3U; ++a )
        {
            pj.axisLinImp[ a ] = warmStart ? rec.axisLinImp[ a ] : zero;
            pj.axisAngImp[ a ] = warmStart ? rec.axisAngImp[ a ] : zero;
            pj.limitLinImp[ a ] = warmStart ? rec.limitLinImp[ a ] : zero;
            pj.limitAngImp[ a ] = warmStart ? rec.limitAngImp[ a ] : zero;
            pj.motorLinImp[ a ] = warmStart ? rec.motorLinImp[ a ] : zero;
            pj.motorAngImp[ a ] = warmStart ? rec.motorAngImp[ a ] : zero;
        }

        const UInt32 pIdx = static_cast< UInt32 >( m_prepared.size() );
        rec.colorIndex = jointGraph.AssignConstraint(
            pIdx, pj.bodyIndexA, pj.typeA, pj.bodyIndexB, pj.typeB, rec.colorIndex );
        m_prepared.push_back( pj );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::WarmStartJoint( TSolverSet& awake, UInt32 idx )
{
    SPreparedJoint& pj = m_prepared[ idx ];
    const SJointRecord& rec = m_joints[ pj.jointIndex ];
    if ( !pj.warmStart )
        return;

    TVector3 vA = ( pj.hasBodyA && pj.slotA != InvalidSlot ) ? awake.m_linearVelocities[ pj.slotA ] : TVector3();
    TVector3 wA = ( pj.hasBodyA && pj.slotA != InvalidSlot ) ? awake.m_angularVelocities[ pj.slotA ] : TVector3();
    TVector3 vB = ( pj.slotB != InvalidSlot ) ? awake.m_linearVelocities[ pj.slotB ] : TVector3();
    TVector3 wB = ( pj.slotB != InvalidSlot ) ? awake.m_angularVelocities[ pj.slotB ] : TVector3();

    switch ( rec.type )
    {
        case PHYSICSJOINT_FIXED:
            ApplyLinImpulse( pj, vA, wA, vB, wB, pj.linImpulse );
            ApplyAngImpulse( pj, wA, wB, pj.angImpulse );
            break;
        case PHYSICSJOINT_BALL:
        case PHYSICSJOINT_TARGET:
            ApplyLinImpulse( pj, vA, wA, vB, wB, pj.linImpulse );
            break;
        case PHYSICSJOINT_HINGE:
            ApplyLinImpulse( pj, vA, wA, vB, wB, pj.linImpulse );
            ApplyAngImpulse( pj, wA, wB, pj.axes[ 1 ] * pj.axisAngImp[ 1 ] + pj.axes[ 2 ] * pj.axisAngImp[ 2 ] + pj.axes[ 0 ] * ( pj.limitAngImp[ 0 ] + pj.motorAngImp[ 0 ] ) );
            break;
        case PHYSICSJOINT_SLIDER:
            ApplyAngImpulse( pj, wA, wB, pj.angImpulse );
            ApplyLinImpulse( pj, vA, wA, vB, wB, pj.axes[ 1 ] * pj.axisLinImp[ 1 ] + pj.axes[ 2 ] * pj.axisLinImp[ 2 ] + pj.axes[ 0 ] * ( pj.limitLinImp[ 0 ] + pj.motorLinImp[ 0 ] ) );
            break;
        case PHYSICSJOINT_DISTANCE:
            ApplyLinImpulse( pj, vA, wA, vB, wB, pj.distDir * pj.axisLinImp[ 0 ] );
            break;
        case PHYSICSJOINT_CONE_TWIST:
            ApplyLinImpulse( pj, vA, wA, vB, wB, pj.linImpulse );
            ApplyAngImpulse( pj, wA, wB, pj.axes[ 0 ] * pj.limitAngImp[ 0 ] + pj.axes[ 1 ] * pj.limitAngImp[ 1 ] + pj.axes[ 2 ] * pj.limitAngImp[ 2 ] );
            break;
        case PHYSICSJOINT_SIX_DOF:
        case PHYSICSJOINT_WHEEL:
            for ( UInt32 a = 0; a < 3U; ++a )
            {
                ApplyLinImpulse( pj, vA, wA, vB, wB, pj.axes[ a ] * ( pj.axisLinImp[ a ] + pj.limitLinImp[ a ] + pj.motorLinImp[ a ] ) );
                ApplyAngImpulse( pj, wA, wB, pj.axes[ a ] * ( pj.axisAngImp[ a ] + pj.limitAngImp[ a ] + pj.motorAngImp[ a ] ) );
            }
            break;
        case PHYSICSJOINT_MOTOR:
            ApplyLinImpulse( pj, vA, wA, vB, wB, pj.linImpulse );
            ApplyAngImpulse( pj, wA, wB, pj.angImpulse );
            break;
        default:
            break;
    }

    if ( pj.dynA )
    {
        awake.m_linearVelocities[ pj.slotA ] = vA;
        awake.m_angularVelocities[ pj.slotA ] = wA;
    }
    if ( pj.dynB )
    {
        awake.m_linearVelocities[ pj.slotB ] = vB;
        awake.m_angularVelocities[ pj.slotB ] = wB;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::SolveAnchor3D( SPreparedJoint& pj,
                                              TVector3& vA,
                                              TVector3& wA,
                                              TVector3& vB,
                                              TVector3& wB,
                                              const T& subStepDt,
                                              bool useBias )
{
    const TVector3 vRel = ( vB + wB.Cross( pj.rB ) ) - ( vA + wA.Cross( pj.rA ) );
    TVector3 dP;
    if ( pj.linIsSoft && useBias )
    {
        const TVector3 bias = pj.anchorError * pj.linSoftRate;
        dP = -( pj.anchorKInv * ( ( vRel + bias ) * pj.linMassScale ) ) - pj.linImpulse * pj.linImpulseScale;
    }
    else if ( useBias && subStepDt > TMathTraits::Zero() )
    {
        const T beta = TKindTraits::FromFloat64( 0.08 );
        const TVector3 bias = pj.anchorError * ( beta / subStepDt );
        dP = -( pj.anchorKInv * ( vRel + bias ) );
    }
    else
    {
        dP = -( pj.anchorKInv * vRel );
    }
    pj.linImpulse += dP;
    ApplyLinImpulse( pj, vA, wA, vB, wB, dP );
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::SolveAngLock3D( SPreparedJoint& pj,
                                               TVector3& wA,
                                               TVector3& wB,
                                               const T& subStepDt,
                                               bool useBias )
{
    const TVector3 wRel = wB - wA;
    TVector3 dL;
    if ( pj.angIsSoft && useBias )
    {
        const TVector3 bias = pj.angError * pj.angSoftRate;
        dL = -( pj.angKInv * ( ( wRel + bias ) * pj.angMassScale ) ) - pj.angImpulse * pj.angImpulseScale;
    }
    else if ( useBias && subStepDt > TMathTraits::Zero() )
    {
        const T beta = TKindTraits::FromFloat64( 0.2 );
        const TVector3 bias = pj.angError * ( beta / subStepDt );
        dL = -( pj.angKInv * ( wRel + bias ) );
    }
    else
    {
        dL = -( pj.angKInv * wRel );
    }
    pj.angImpulse += dL;
    ApplyAngImpulse( pj, wA, wB, dL );
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::SolveLinearAxis1D( SPreparedJoint& pj,
                                                  const SJointRecord&,
                                                  UInt32 axisIdx,
                                                  const TPhysicsJointAxisMode mode,
                                                  const CTJointLimit< T >& limit,
                                                  const CTJointMotor< T >& motor,
                                                  const CTJointSpring< T >& spring,
                                                  TVector3& vA,
                                                  TVector3& wA,
                                                  TVector3& vB,
                                                  TVector3& wB,
                                                  const T& subStepDt,
                                                  bool useBias )
{
    const T zero = TMathTraits::Zero();
    const TVector3& axis = pj.axes[ axisIdx ];
    const T mEff = ComputeEffectiveMass1DLin( pj, axis );
    if ( mEff <= zero )
        return;

    const T coord = pj.anchorError.Dot( axis );

    if ( PHYSICSJOINTAXIS_LOCKED == mode )
    {
        const TVector3 vRel = ( vB + wB.Cross( pj.rB ) ) - ( vA + wA.Cross( pj.rA ) );
        const T vn = vRel.Dot( axis );
        T dImp;
        if ( pj.linIsSoft && useBias )
        {
            dImp = -mEff * pj.linMassScale * ( vn + pj.linSoftRate * coord ) - pj.linImpulseScale * pj.axisLinImp[ axisIdx ];
        }
        else
        {
            const T bias = ( useBias && subStepDt > zero ) ? ( coord * ( TKindTraits::FromFloat64( 0.2 ) / subStepDt ) ) : zero;
            dImp = -mEff * ( vn + bias );
        }
        pj.axisLinImp[ axisIdx ] += dImp;
        ApplyLinImpulse( pj, vA, wA, vB, wB, axis * dImp );
        return;
    }

    if ( spring.m_enabled && spring.m_hertz > zero && useBias )
    {
        T bRate = zero, mScale = TMathTraits::One(), iScale = zero;
        ComputeSoftCoeffs( spring.m_hertz, spring.m_dampingRatio, pj.fullTimeStep, subStepDt, pj.subStepCount, bRate, mScale, iScale );
        const TVector3 vRel = ( vB + wB.Cross( pj.rB ) ) - ( vA + wA.Cross( pj.rA ) );
        const T vn = vRel.Dot( axis );
        const T dImp = -mEff * mScale * ( vn + bRate * coord ) - iScale * pj.axisLinImp[ axisIdx ];
        pj.axisLinImp[ axisIdx ] += dImp;
        ApplyLinImpulse( pj, vA, wA, vB, wB, axis * dImp );
    }

    if ( PHYSICSJOINTMOTOR_NONE != motor.m_mode && motor.m_maxForce > zero )
    {
        const TVector3 vRel = ( vB + wB.Cross( pj.rB ) ) - ( vA + wA.Cross( pj.rA ) );
        const T vn = vRel.Dot( axis );
        T targetVel = motor.m_targetVelocity;
        if ( PHYSICSJOINTMOTOR_POSITION == motor.m_mode && subStepDt > zero )
            targetVel = ( motor.m_targetPosition - coord ) * ( TKindTraits::FromFloat64( 0.3 ) / subStepDt );
        const T maxImp = motor.m_maxForce * subStepDt;
        const T oldImp = pj.motorLinImp[ axisIdx ];
        T newImp = oldImp - mEff * ( vn - targetVel );
        if ( newImp > maxImp ) newImp = maxImp;
        if ( newImp < -maxImp ) newImp = -maxImp;
        const T dImp = newImp - oldImp;
        pj.motorLinImp[ axisIdx ] = newImp;
        ApplyLinImpulse( pj, vA, wA, vB, wB, axis * dImp );
    }

    if ( ( PHYSICSJOINTAXIS_LIMITED == mode || limit.m_enabled ) && limit.m_upper >= limit.m_lower )
    {
        const TVector3 vRel = ( vB + wB.Cross( pj.rB ) ) - ( vA + wA.Cross( pj.rA ) );
        const T vn = vRel.Dot( axis );
        const T beta = TKindTraits::FromFloat64( 0.2 );
        if ( coord < limit.m_lower )
        {
            const T bias = ( useBias && subStepDt > zero ) ? ( ( coord - limit.m_lower ) * ( beta / subStepDt ) ) : zero;
            const T oldImp = pj.limitLinImp[ axisIdx ];
            T newImp = oldImp - mEff * ( vn + bias );
            if ( newImp < zero ) newImp = zero;
            const T dImp = newImp - oldImp;
            pj.limitLinImp[ axisIdx ] = newImp;
            ApplyLinImpulse( pj, vA, wA, vB, wB, axis * dImp );
        }
        else if ( coord > limit.m_upper )
        {
            const T bias = ( useBias && subStepDt > zero ) ? ( ( coord - limit.m_upper ) * ( beta / subStepDt ) ) : zero;
            const T oldImp = pj.limitLinImp[ axisIdx ];
            T newImp = oldImp - mEff * ( vn + bias );
            if ( newImp > zero ) newImp = zero;
            const T dImp = newImp - oldImp;
            pj.limitLinImp[ axisIdx ] = newImp;
            ApplyLinImpulse( pj, vA, wA, vB, wB, axis * dImp );
        }
    }
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::SolveAngularAxis1D( SPreparedJoint& pj,
                                                   const SJointRecord&,
                                                   UInt32 axisIdx,
                                                   const TPhysicsJointAxisMode mode,
                                                   const CTJointLimit< T >& limit,
                                                   const CTJointMotor< T >& motor,
                                                   const CTJointSpring< T >& spring,
                                                   TVector3& wA,
                                                   TVector3& wB,
                                                   const T& subStepDt,
                                                   bool useBias )
{
    const T zero = TMathTraits::Zero();
    const TVector3& axis = pj.axes[ axisIdx ];
    const T mEff = ComputeEffectiveMass1DAng( pj, axis );
    if ( mEff <= zero )
        return;

    const T angle = pj.angError.Dot( axis );

    if ( PHYSICSJOINTAXIS_LOCKED == mode )
    {
        const T wRel = ( wB - wA ).Dot( axis );
        T dImp;
        if ( pj.angIsSoft && useBias )
        {
            dImp = -mEff * pj.angMassScale * ( wRel + pj.angSoftRate * angle ) - pj.angImpulseScale * pj.axisAngImp[ axisIdx ];
        }
        else
        {
            const T bias = ( useBias && subStepDt > zero ) ? ( angle * ( TKindTraits::FromFloat64( 0.2 ) / subStepDt ) ) : zero;
            dImp = -mEff * ( wRel + bias );
        }
        pj.axisAngImp[ axisIdx ] += dImp;
        ApplyAngImpulse( pj, wA, wB, axis * dImp );
        return;
    }

    if ( spring.m_enabled && spring.m_hertz > zero && useBias )
    {
        T bRate = zero, mScale = TMathTraits::One(), iScale = zero;
        ComputeSoftCoeffs( spring.m_hertz, spring.m_dampingRatio, pj.fullTimeStep, subStepDt, pj.subStepCount, bRate, mScale, iScale );
        const T wRel = ( wB - wA ).Dot( axis );
        const T dImp = -mEff * mScale * ( wRel + bRate * angle ) - iScale * pj.axisAngImp[ axisIdx ];
        pj.axisAngImp[ axisIdx ] += dImp;
        ApplyAngImpulse( pj, wA, wB, axis * dImp );
    }

    if ( PHYSICSJOINTMOTOR_NONE != motor.m_mode && motor.m_maxTorque > zero )
    {
        const T wRel = ( wB - wA ).Dot( axis );
        T targetVel = motor.m_targetVelocity;
        if ( PHYSICSJOINTMOTOR_POSITION == motor.m_mode && subStepDt > zero )
            targetVel = ( motor.m_targetPosition - angle ) * ( TKindTraits::FromFloat64( 0.3 ) / subStepDt );
        const T maxImp = motor.m_maxTorque * subStepDt;
        const T oldImp = pj.motorAngImp[ axisIdx ];
        T newImp = oldImp - mEff * ( wRel - targetVel );
        if ( newImp > maxImp ) newImp = maxImp;
        if ( newImp < -maxImp ) newImp = -maxImp;
        const T dImp = newImp - oldImp;
        pj.motorAngImp[ axisIdx ] = newImp;
        ApplyAngImpulse( pj, wA, wB, axis * dImp );
    }

    if ( ( PHYSICSJOINTAXIS_LIMITED == mode || limit.m_enabled ) && limit.m_upper >= limit.m_lower )
    {
        const T wRel = ( wB - wA ).Dot( axis );
        const T beta = TKindTraits::FromFloat64( 0.2 );
        if ( angle < limit.m_lower )
        {
            const T bias = ( useBias && subStepDt > zero ) ? ( ( angle - limit.m_lower ) * ( beta / subStepDt ) ) : zero;
            const T oldImp = pj.limitAngImp[ axisIdx ];
            T newImp = oldImp - mEff * ( wRel + bias );
            if ( newImp < zero ) newImp = zero;
            const T dImp = newImp - oldImp;
            pj.limitAngImp[ axisIdx ] = newImp;
            ApplyAngImpulse( pj, wA, wB, axis * dImp );
        }
        else if ( angle > limit.m_upper )
        {
            const T bias = ( useBias && subStepDt > zero ) ? ( ( angle - limit.m_upper ) * ( beta / subStepDt ) ) : zero;
            const T oldImp = pj.limitAngImp[ axisIdx ];
            T newImp = oldImp - mEff * ( wRel + bias );
            if ( newImp > zero ) newImp = zero;
            const T dImp = newImp - oldImp;
            pj.limitAngImp[ axisIdx ] = newImp;
            ApplyAngImpulse( pj, wA, wB, axis * dImp );
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::SolveJoint( TSolverSet& awake, UInt32 idx, const T& subStepDt, bool useBias )
{
    SPreparedJoint& pj = m_prepared[ idx ];
    const SJointRecord& rec = m_joints[ pj.jointIndex ];
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();

    TVector3 vA = ( pj.hasBodyA && pj.slotA != InvalidSlot ) ? awake.m_linearVelocities[ pj.slotA ] : TVector3();
    TVector3 wA = ( pj.hasBodyA && pj.slotA != InvalidSlot ) ? awake.m_angularVelocities[ pj.slotA ] : TVector3();
    TVector3 vB = ( pj.slotB != InvalidSlot ) ? awake.m_linearVelocities[ pj.slotB ] : TVector3();
    TVector3 wB = ( pj.slotB != InvalidSlot ) ? awake.m_angularVelocities[ pj.slotB ] : TVector3();

    switch ( rec.type )
    {
        case PHYSICSJOINT_FIXED:
        {
            SolveAnchor3D( pj, vA, wA, vB, wB, subStepDt, useBias );
            SolveAngLock3D( pj, wA, wB, subStepDt, useBias );
            break;
        }
        case PHYSICSJOINT_BALL:
        {
            SolveAnchor3D( pj, vA, wA, vB, wB, subStepDt, useBias );
            break;
        }
        case PHYSICSJOINT_HINGE:
        {
            SolveAnchor3D( pj, vA, wA, vB, wB, subStepDt, useBias );
            SolveAngularAxis1D( pj, rec, 1U, PHYSICSJOINTAXIS_LOCKED, CTJointLimit< T >(), CTJointMotor< T >(), CTJointSpring< T >(), wA, wB, subStepDt, useBias );
            SolveAngularAxis1D( pj, rec, 2U, PHYSICSJOINTAXIS_LOCKED, CTJointLimit< T >(), CTJointMotor< T >(), CTJointSpring< T >(), wA, wB, subStepDt, useBias );
            SolveAngularAxis1D( pj, rec, 0U, rec.angularModes[ 0 ], rec.angularLimits[ 0 ], rec.angularMotors[ 0 ], rec.angularSprings[ 0 ], wA, wB, subStepDt, useBias );
            break;
        }
        case PHYSICSJOINT_SLIDER:
        {
            SolveAngLock3D( pj, wA, wB, subStepDt, useBias );
            SolveLinearAxis1D( pj, rec, 1U, PHYSICSJOINTAXIS_LOCKED, CTJointLimit< T >(), CTJointMotor< T >(), CTJointSpring< T >(), vA, wA, vB, wB, subStepDt, useBias );
            SolveLinearAxis1D( pj, rec, 2U, PHYSICSJOINTAXIS_LOCKED, CTJointLimit< T >(), CTJointMotor< T >(), CTJointSpring< T >(), vA, wA, vB, wB, subStepDt, useBias );
            SolveLinearAxis1D( pj, rec, 0U, rec.linearModes[ 0 ], rec.linearLimits[ 0 ], rec.linearMotors[ 0 ], rec.linearSprings[ 0 ], vA, wA, vB, wB, subStepDt, useBias );
            break;
        }
        case PHYSICSJOINT_DISTANCE:
        {
            const T mEff = ComputeEffectiveMass1DLin( pj, pj.distDir );
            if ( mEff > zero )
            {
                const TVector3 vRel = ( vB + wB.Cross( pj.rB ) ) - ( vA + wA.Cross( pj.rA ) );
                const T vn = vRel.Dot( pj.distDir );
                const CTJointSpring< T >& sp = rec.linearSprings[ 0 ];
                if ( sp.m_enabled && sp.m_hertz > zero )
                {
                    if ( useBias )
                    {
                        T bRate = zero, mScale = one, iScale = zero;
                        ComputeSoftCoeffs( sp.m_hertz, sp.m_dampingRatio, pj.fullTimeStep, subStepDt, pj.subStepCount, bRate, mScale, iScale );
                        const T rest = rec.minLength;
                        const T dImp = -mEff * mScale * ( vn + bRate * ( pj.distDirLen - rest ) ) - iScale * pj.axisLinImp[ 0 ];
                        pj.axisLinImp[ 0 ] += dImp;
                        ApplyLinImpulse( pj, vA, wA, vB, wB, pj.distDir * dImp );
                    }
                }
                else
                {
                    const bool rigidRod = ( rec.minLength == rec.maxLength );
                    const T beta = TKindTraits::FromFloat64( 0.2 );
                    if ( rigidRod )
                    {
                        T dImp;
                        if ( pj.linIsSoft && useBias )
                        {
                            dImp = -mEff * pj.linMassScale * ( vn + pj.linSoftRate * ( pj.distDirLen - rec.minLength ) ) - pj.linImpulseScale * pj.axisLinImp[ 0 ];
                        }
                        else
                        {
                            const T bias = ( useBias && subStepDt > zero ) ? ( ( pj.distDirLen - rec.minLength ) * ( beta / subStepDt ) ) : zero;
                            dImp = -mEff * ( vn + bias );
                        }
                        pj.axisLinImp[ 0 ] += dImp;
                        ApplyLinImpulse( pj, vA, wA, vB, wB, pj.distDir * dImp );
                    }
                    else if ( pj.distDirLen > rec.maxLength )
                    {
                        const T bias = ( useBias && subStepDt > zero ) ? ( ( pj.distDirLen - rec.maxLength ) * ( beta / subStepDt ) ) : zero;
                        const T oldImp = pj.axisLinImp[ 0 ];
                        T newImp = oldImp - mEff * ( vn + bias );
                        if ( newImp > zero ) newImp = zero;
                        const T dImp = newImp - oldImp;
                        pj.axisLinImp[ 0 ] = newImp;
                        ApplyLinImpulse( pj, vA, wA, vB, wB, pj.distDir * dImp );
                    }
                    else if ( pj.distDirLen < rec.minLength )
                    {
                        const T bias = ( useBias && subStepDt > zero ) ? ( ( pj.distDirLen - rec.minLength ) * ( beta / subStepDt ) ) : zero;
                        const T oldImp = pj.axisLinImp[ 0 ];
                        T newImp = oldImp - mEff * ( vn + bias );
                        if ( newImp < zero ) newImp = zero;
                        const T dImp = newImp - oldImp;
                        pj.axisLinImp[ 0 ] = newImp;
                        ApplyLinImpulse( pj, vA, wA, vB, wB, pj.distDir * dImp );
                    }
                }
            }
            break;
        }
        case PHYSICSJOINT_CONE_TWIST:
        {
            SolveAnchor3D( pj, vA, wA, vB, wB, subStepDt, useBias );
            if ( rec.enableTwistLimit )
            {
                CTJointLimit< T > tLim( rec.twistMin, rec.twistMax, true );
                SolveAngularAxis1D( pj, rec, 0U, PHYSICSJOINTAXIS_LIMITED, tLim, CTJointMotor< T >(), CTJointSpring< T >(), wA, wB, subStepDt, useBias );
            }
            if ( rec.enableSwingLimit )
            {
                CTJointLimit< T > yLim( -rec.swingLimitY, rec.swingLimitY, true );
                CTJointLimit< T > zLim( -rec.swingLimitZ, rec.swingLimitZ, true );
                SolveAngularAxis1D( pj, rec, 1U, PHYSICSJOINTAXIS_LIMITED, yLim, CTJointMotor< T >(), CTJointSpring< T >(), wA, wB, subStepDt, useBias );
                SolveAngularAxis1D( pj, rec, 2U, PHYSICSJOINTAXIS_LIMITED, zLim, CTJointMotor< T >(), CTJointSpring< T >(), wA, wB, subStepDt, useBias );
            }
            if ( rec.angularFriction > zero )
            {
                const T maxFric = rec.angularFriction * subStepDt;
                const TVector3 wRel = wB - wA;
                for ( UInt32 a = 0; a < 3U; ++a )
                {
                    const T mEff = ComputeEffectiveMass1DAng( pj, pj.axes[ a ] );
                    T fImp = -mEff * wRel.Dot( pj.axes[ a ] );
                    if ( fImp > maxFric ) fImp = maxFric;
                    if ( fImp < -maxFric ) fImp = -maxFric;
                    ApplyAngImpulse( pj, wA, wB, pj.axes[ a ] * fImp );
                }
            }
            break;
        }
        case PHYSICSJOINT_SIX_DOF:
        {
            for ( UInt32 a = 0; a < 3U; ++a )
                SolveLinearAxis1D( pj, rec, a, rec.linearModes[ a ], rec.linearLimits[ a ], rec.linearMotors[ a ], rec.linearSprings[ a ], vA, wA, vB, wB, subStepDt, useBias );
            for ( UInt32 a = 0; a < 3U; ++a )
                SolveAngularAxis1D( pj, rec, a, rec.angularModes[ a ], rec.angularLimits[ a ], rec.angularMotors[ a ], rec.angularSprings[ a ], wA, wB, subStepDt, useBias );
            break;
        }
        case PHYSICSJOINT_MOTOR:
        {
            if ( subStepDt > zero )
            {
                const TVector3 targetLinVel = ( rec.linearOffset - pj.anchorError ) * ( rec.correctionFactor / subStepDt );
                const TVector3 vRel = ( vB + wB.Cross( pj.rB ) ) - ( vA + wA.Cross( pj.rA ) );
                TVector3 dP = -( pj.anchorKInv * ( vRel - targetLinVel ) );
                const T maxF = rec.motorMaxForce * subStepDt;
                const TVector3 newLin = ( pj.linImpulse + dP ).ClampLength( maxF );
                dP = newLin - pj.linImpulse;
                pj.linImpulse = newLin;
                ApplyLinImpulse( pj, vA, wA, vB, wB, dP );

                const TQuat qTarget = ( pj.qFrameA * rec.angularOffset ).Normalized();
                const TVector3 aErr = QuatErrorToAxisAngle( pj.qFrameB, qTarget );
                const TVector3 targetAngVel = aErr * ( -rec.correctionFactor / subStepDt );
                TVector3 dL = -( pj.angKInv * ( ( wB - wA ) - targetAngVel ) );
                const T maxT = rec.motorMaxTorque * subStepDt;
                const TVector3 newAng = ( pj.angImpulse + dL ).ClampLength( maxT );
                dL = newAng - pj.angImpulse;
                pj.angImpulse = newAng;
                ApplyAngImpulse( pj, wA, wB, dL );
            }
            break;
        }
        case PHYSICSJOINT_WHEEL:
        {
            /* Local X and Z linear locked; local Y suspension spring + limit; Z spin motor */
            SolveLinearAxis1D( pj, rec, 0U, PHYSICSJOINTAXIS_LOCKED, CTJointLimit< T >(), CTJointMotor< T >(), CTJointSpring< T >(), vA, wA, vB, wB, subStepDt, useBias );
            SolveLinearAxis1D( pj, rec, 2U, PHYSICSJOINTAXIS_LOCKED, CTJointLimit< T >(), CTJointMotor< T >(), CTJointSpring< T >(), vA, wA, vB, wB, subStepDt, useBias );
            SolveLinearAxis1D( pj, rec, 1U, rec.linearLimits[ 1 ].m_enabled ? PHYSICSJOINTAXIS_LIMITED : PHYSICSJOINTAXIS_FREE, rec.linearLimits[ 1 ], CTJointMotor< T >(), rec.linearSprings[ 1 ], vA, wA, vB, wB, subStepDt, useBias );
            SolveAngularAxis1D( pj, rec, 0U, PHYSICSJOINTAXIS_LOCKED, CTJointLimit< T >(), CTJointMotor< T >(), CTJointSpring< T >(), wA, wB, subStepDt, useBias );
            if ( rec.enableSteering )
            {
                CTJointLimit< T > sLim( rec.steeringAngle, rec.steeringAngle, true );
                SolveAngularAxis1D( pj, rec, 1U, PHYSICSJOINTAXIS_LIMITED, sLim, CTJointMotor< T >(), CTJointSpring< T >(), wA, wB, subStepDt, useBias );
            }
            else
            {
                SolveAngularAxis1D( pj, rec, 1U, PHYSICSJOINTAXIS_LOCKED, CTJointLimit< T >(), CTJointMotor< T >(), CTJointSpring< T >(), wA, wB, subStepDt, useBias );
            }
            SolveAngularAxis1D( pj, rec, 2U, PHYSICSJOINTAXIS_FREE, CTJointLimit< T >(), rec.angularMotors[ 2 ], CTJointSpring< T >(), wA, wB, subStepDt, useBias );
            break;
        }
        case PHYSICSJOINT_TARGET:
        {
            const CTJointSpring< T >& sp = rec.linearSprings[ 0 ];
            if ( useBias && sp.m_enabled && sp.m_hertz > zero && subStepDt > zero )
            {
                T bRate = zero, mScale = one, iScale = zero;
                ComputeSoftCoeffs( sp.m_hertz, sp.m_dampingRatio, pj.fullTimeStep, subStepDt, pj.subStepCount, bRate, mScale, iScale );
                const TVector3 vRel = vB + wB.Cross( pj.rB );
                TVector3 dP = -( pj.anchorKInv * ( ( vRel + pj.anchorError * bRate ) * mScale ) ) - pj.linImpulse * iScale;
                const T maxImp = rec.motorMaxForce * subStepDt;
                const TVector3 newLin = ( maxImp > zero ) ? ( pj.linImpulse + dP ).ClampLength( maxImp ) : ( pj.linImpulse + dP );
                dP = newLin - pj.linImpulse;
                pj.linImpulse = newLin;
                ApplyLinImpulse( pj, vA, wA, vB, wB, dP );
            }
            else if ( !sp.m_enabled )
            {
                SolveAnchor3D( pj, vA, wA, vB, wB, subStepDt, useBias );
            }
            break;
        }
        case PHYSICSJOINT_GEAR:
        {
            const TVector3 axisA = pj.rotA.Rotate( rec.mechAxisA ).Normalized();
            const TVector3 axisB = pj.rotB.Rotate( rec.mechAxisB ).Normalized();
            const T ratio = rec.mechRatio;
            const T valA = rec.isPrismaticA ? vA.Dot( axisA ) : wA.Dot( axisA );
            const T valB = rec.isPrismaticB ? vB.Dot( axisB ) : wB.Dot( axisB );
            const T Cdot = valA + ratio * valB;
            const T kA = rec.isPrismaticA
                ? ( pj.invMassA.x * axisA.x * axisA.x + pj.invMassA.y * axisA.y * axisA.y + pj.invMassA.z * axisA.z * axisA.z )
                : axisA.Dot( pj.invInertiaA * axisA );
            const T kB = rec.isPrismaticB
                ? ( pj.invMassB.x * axisB.x * axisB.x + pj.invMassB.y * axisB.y * axisB.y + pj.invMassB.z * axisB.z * axisB.z )
                : axisB.Dot( pj.invInertiaB * axisB );
            const T denom = kA + ratio * ratio * kB + rec.mechCompliance;
            if ( denom > TKindTraits::FromFloat64( 1e-12 ) )
            {
                const T lambda = -Cdot / denom;
                if ( pj.dynA )
                {
                    if ( rec.isPrismaticA )
                    {
                        const TVector3 dP = axisA * lambda;
                        vA += TVector3( dP.x * pj.invMassA.x, dP.y * pj.invMassA.y, dP.z * pj.invMassA.z );
                    }
                    else
                    {
                        wA += pj.invInertiaA * ( axisA * lambda );
                    }
                }
                if ( pj.dynB )
                {
                    const T lamB = ratio * lambda;
                    if ( rec.isPrismaticB )
                    {
                        const TVector3 dP = axisB * lamB;
                        vB += TVector3( dP.x * pj.invMassB.x, dP.y * pj.invMassB.y, dP.z * pj.invMassB.z );
                    }
                    else
                    {
                        wB += pj.invInertiaB * ( axisB * lamB );
                    }
                }
            }
            break;
        }
        case PHYSICSJOINT_PULLEY:
        {
            const TVector3 pA = pj.worldComA + pj.rA;
            const TVector3 pB = pj.worldComB + pj.rB;
            const TVector3 dA = pA - rec.pulleyGroundA;
            const TVector3 dB = pB - rec.pulleyGroundB;
            const T lenA = dA.GetLength();
            const T lenB = dB.GetLength();
            const T eps = TKindTraits::FromFloat64( 1e-6 );
            const TVector3 uA = ( lenA > eps ) ? ( dA * ( one / lenA ) ) : TVector3( zero, one, zero );
            const TVector3 uB = ( lenB > eps ) ? ( dB * ( one / lenB ) ) : TVector3( zero, one, zero );
            const T ratio = rec.mechRatio;
            const T curLen = lenA + ratio * lenB;
            const T C = curLen - rec.maxLength;
            if ( rec.pulleySlackAllowed && C < zero )
                break;

            const T velA = uA.Dot( vA + wA.Cross( pj.rA ) );
            const T velB = uB.Dot( vB + wB.Cross( pj.rB ) );
            const T Cdot = velA + ratio * velB;
            const T bias = ( useBias && subStepDt > zero && C > zero ) ? ( C * TKindTraits::FromFloat64( 0.25 ) / subStepDt ) : zero;

            const TVector3 rAxU = pj.rA.Cross( uA );
            const TVector3 rBxU = pj.rB.Cross( uB );
            const T kA = pj.dynA ? ( uA.x * uA.x * pj.invMassA.x + uA.y * uA.y * pj.invMassA.y + uA.z * uA.z * pj.invMassA.z + rAxU.Dot( pj.invInertiaA * rAxU ) ) : zero;
            const T kB = pj.dynB ? ( uB.x * uB.x * pj.invMassB.x + uB.y * uB.y * pj.invMassB.y + uB.z * uB.z * pj.invMassB.z + rBxU.Dot( pj.invInertiaB * rBxU ) ) : zero;
            const T denom = kA + ratio * ratio * kB;
            if ( denom > TKindTraits::FromFloat64( 1e-12 ) )
            {
                T lambda = -( Cdot + bias ) / denom;
                if ( rec.pulleySlackAllowed && lambda > zero )
                    lambda = zero;
                if ( pj.dynA )
                {
                    const TVector3 pImpulseA = uA * lambda;
                    vA += TVector3( pImpulseA.x * pj.invMassA.x, pImpulseA.y * pj.invMassA.y, pImpulseA.z * pj.invMassA.z );
                    wA += pj.invInertiaA * pj.rA.Cross( pImpulseA );
                }
                if ( pj.dynB )
                {
                    const TVector3 pImpulseB = uB * ( ratio * lambda );
                    vB += TVector3( pImpulseB.x * pj.invMassB.x, pImpulseB.y * pj.invMassB.y, pImpulseB.z * pj.invMassB.z );
                    wB += pj.invInertiaB * pj.rB.Cross( pImpulseB );
                }
            }
            break;
        }
        case PHYSICSJOINT_RACK_AND_PINION:
        {
            const TVector3 axisA = pj.rotA.Rotate( rec.mechAxisA ).Normalized();
            const TVector3 axisB = pj.rotB.Rotate( rec.mechAxisB ).Normalized();
            const T ratio = rec.mechRatio;
            const T Cdot = wA.Dot( axisA ) - ratio * vB.Dot( axisB );
            const T kA = pj.dynA ? axisA.Dot( pj.invInertiaA * axisA ) : zero;
            const T kB = pj.dynB ? ( axisB.x * axisB.x * pj.invMassB.x + axisB.y * axisB.y * pj.invMassB.y + axisB.z * axisB.z * pj.invMassB.z ) : zero;
            const T denom = kA + ratio * ratio * kB + rec.mechCompliance;
            if ( denom > TKindTraits::FromFloat64( 1e-12 ) )
            {
                const T lambda = -Cdot / denom;
                if ( pj.dynA )
                    wA += pj.invInertiaA * ( axisA * lambda );
                if ( pj.dynB )
                {
                    const TVector3 dP = axisB * ( -ratio * lambda );
                    vB += TVector3( dP.x * pj.invMassB.x, dP.y * pj.invMassB.y, dP.z * pj.invMassB.z );
                }
            }
            break;
        }
        case PHYSICSJOINT_SPLINE_PATH:
        {
            if ( rec.splineSampleCount < 2U )
                break;

            /* Express body B anchor in body A local frame (or world space when !hasBodyA) */
            const TVector3 pBLocal = pj.hasBodyA
                ? pj.rotA.Conjugate().Rotate( pj.worldAnchorB - pj.worldComA )
                : pj.worldAnchorB;

            T bestDistSq = TKindTraits::FromFloat64( 1e30 );
            TVector3 bestPtLocal = rec.splineSamples[ 0 ];
            TVector3 bestTanLocal( one, zero, zero );
            T bestArc = zero;

            for ( UInt32 s = 0U; s + 1U < rec.splineSampleCount; ++s )
            {
                const TVector3& a = rec.splineSamples[ s ];
                const TVector3& b = rec.splineSamples[ s + 1U ];
                const TVector3 ab = b - a;
                const T abLenSq = ab.GetSquaredLength();
                T t = zero;
                if ( abLenSq > TKindTraits::FromFloat64( 1e-12 ) )
                {
                    t = ( pBLocal - a ).Dot( ab ) / abLenSq;
                    if ( t < zero ) t = zero;
                    if ( t > one ) t = one;
                }
                const TVector3 proj = a + ab * t;
                const T dSq = ( pBLocal - proj ).GetSquaredLength();
                if ( dSq < bestDistSq )
                {
                    bestDistSq = dSq;
                    bestPtLocal = proj;
                    const T segLen = ( abLenSq > zero ) ? TMathTraits::Sqrt( abLenSq ) : one;
                    bestTanLocal = ( abLenSq > TKindTraits::FromFloat64( 1e-12 ) ) ? ( ab * ( one / segLen ) ) : TVector3( one, zero, zero );
                    bestArc = rec.splineArcLengths[ s ] + t * ( rec.splineArcLengths[ s + 1U ] - rec.splineArcLengths[ s ] );
                }
            }

            const TVector3 bestPtWorld = pj.hasBodyA ? ( pj.worldComA + pj.rotA.Rotate( bestPtLocal ) ) : bestPtLocal;
            const TVector3 tangWorld = ( pj.hasBodyA ? pj.rotA.Rotate( bestTanLocal ) : bestTanLocal ).Normalized();
            const TVector3 refUp = ( ( tangWorld.y < zero ? -tangWorld.y : tangWorld.y ) < TKindTraits::FromFloat64( 0.9 ) )
                ? TVector3( zero, one, zero )
                : TVector3( one, zero, zero );
            const TVector3 n1 = tangWorld.Cross( refUp ).Normalized();
            const TVector3 n2 = tangWorld.Cross( n1 ).Normalized();

            const TVector3 errWorld = pj.worldAnchorB - bestPtWorld;
            const TVector3 vRel = ( vB + wB.Cross( pj.rB ) ) - ( vA + wA.Cross( pj.rA ) );
            const TVector3 perpAxes[ 2 ] = { n1, n2 };
            for ( UInt32 k = 0; k < 2U; ++k )
            {
                const TVector3& ax = perpAxes[ k ];
                const T effM = ComputeEffectiveMass1DLin( pj, ax );
                const T bias = ( useBias && subStepDt > zero ) ? ( errWorld.Dot( ax ) * TKindTraits::FromFloat64( 0.35 ) / subStepDt ) : zero;
                const T dLam = -effM * ( vRel.Dot( ax ) + bias );
                ApplyLinImpulse( pj, vA, wA, vB, wB, ax * dLam );
            }

            /* Optional arc-length limit clamp */
            const T effTan = ComputeEffectiveMass1DLin( pj, tangWorld );
            const T totalArc = rec.splineArcLengths[ rec.splineSampleCount - 1U ];
            const T loArc = rec.minLength;
            const T hiArc = ( rec.maxLength < totalArc ) ? rec.maxLength : totalArc;
            if ( !rec.splineClosedLoop )
            {
                if ( bestArc <= loArc && vRel.Dot( tangWorld ) < zero )
                    ApplyLinImpulse( pj, vA, wA, vB, wB, tangWorld * ( -effTan * vRel.Dot( tangWorld ) ) );
                if ( bestArc >= hiArc && vRel.Dot( tangWorld ) > zero )
                    ApplyLinImpulse( pj, vA, wA, vB, wB, tangWorld * ( -effTan * vRel.Dot( tangWorld ) ) );
            }

            /* Optional motor or friction along tangent */
            const CTJointMotor< T >& motor = rec.linearMotors[ 0 ];
            if ( motor.m_mode == PHYSICSJOINTMOTOR_VELOCITY && subStepDt > zero )
            {
                T dLam = effTan * ( motor.m_targetVelocity - vRel.Dot( tangWorld ) );
                const T maxImp = motor.m_maxForce * subStepDt;
                if ( maxImp > zero )
                {
                    if ( dLam > maxImp ) dLam = maxImp;
                    if ( dLam < -maxImp ) dLam = -maxImp;
                }
                ApplyLinImpulse( pj, vA, wA, vB, wB, tangWorld * dLam );
            }
            else if ( rec.splineFriction > zero && subStepDt > zero )
            {
                T dLam = -effTan * vRel.Dot( tangWorld );
                const T maxF = rec.splineFriction * subStepDt;
                if ( dLam > maxF ) dLam = maxF;
                if ( dLam < -maxF ) dLam = -maxF;
                ApplyLinImpulse( pj, vA, wA, vB, wB, tangWorld * dLam );
            }

            /* Optional tangent orientation alignment (local X of body B tracks curve tangent) */
            if ( rec.splineFollowTangent )
            {
                const TVector3 bodyX = pj.qFrameB.Rotate( TVector3( one, zero, zero ) );
                const TVector3 alignErr = bodyX.Cross( tangWorld );
                const TVector3 wRel = wB - wA;
                const T angBias = ( useBias && subStepDt > zero ) ? ( TKindTraits::FromFloat64( 0.4 ) / subStepDt ) : zero;
                const TVector3 targetAngVel = alignErr * angBias - wRel;
                const TVector3 angAxes[ 2 ] = { n1, n2 };
                for ( UInt32 k = 0; k < 2U; ++k )
                {
                    const T effA = ComputeEffectiveMass1DAng( pj, angAxes[ k ] );
                    const T dAng = effA * targetAngVel.Dot( angAxes[ k ] );
                    ApplyAngImpulse( pj, wA, wB, angAxes[ k ] * dAng );
                }
            }
            break;
        }
        default:
            break;
    }

    if ( pj.dynA )
    {
        awake.m_linearVelocities[ pj.slotA ] = vA;
        awake.m_angularVelocities[ pj.slotA ] = wA;
    }
    if ( pj.dynB )
    {
        awake.m_linearVelocities[ pj.slotB ] = vB;
        awake.m_angularVelocities[ pj.slotB ] = wB;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::WarmStart( TSolverSet& awake,
                                          const CConstraintGraph& jointGraph,
                                          CIPhysicsParallelExecutor* executor,
                                          UInt32 minParallelBatch )
{
    for ( UInt32 color = 0U; color < CConstraintGraph::ColorBucketCount; ++color )
    {
        const GUCEF::vector< UInt32 >& bucket = jointGraph.GetColorConstraints( color );
        const UInt32 count = static_cast< UInt32 >( bucket.size() );
        if ( 0U == count )
            continue;
        const bool runParallel = ( color < CConstraintGraph::MaxColors )
                              && ( GUCEF_NULL != executor )
                              && ( executor->GetMaxParticipantCount() > 1U )
                              && ( count >= minParallelBatch );
        if ( runParallel )
        {
            const UInt32 blockSize = 16U;
            CWarmStartChunkBody body( *this, awake, bucket, blockSize );
            executor->Run( body, ( count + blockSize - 1U ) / blockSize );
        }
        else
        {
            for ( UInt32 i = 0U; i < count; ++i )
                WarmStartJoint( awake, bucket[ i ] );
        }
    }
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::SolveVelocities( TSolverSet& awake,
                                                const CConstraintGraph& jointGraph,
                                                const T& subStepDt,
                                                bool useBias,
                                                CIPhysicsParallelExecutor* executor,
                                                UInt32 minParallelBatch )
{
    for ( UInt32 color = 0U; color < CConstraintGraph::ColorBucketCount; ++color )
    {
        const GUCEF::vector< UInt32 >& bucket = jointGraph.GetColorConstraints( color );
        const UInt32 count = static_cast< UInt32 >( bucket.size() );
        if ( 0U == count )
            continue;
        const bool runParallel = ( color < CConstraintGraph::MaxColors )
                              && ( GUCEF_NULL != executor )
                              && ( executor->GetMaxParticipantCount() > 1U )
                              && ( count >= minParallelBatch );
        if ( runParallel )
        {
            const UInt32 blockSize = 16U;
            CSolveChunkBody body( *this, awake, bucket, blockSize, subStepDt, useBias );
            executor->Run( body, ( count + blockSize - 1U ) / blockSize );
        }
        else
        {
            for ( UInt32 i = 0U; i < count; ++i )
                SolveJoint( awake, bucket[ i ], subStepDt, useBias );
        }
    }
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::FinalizeAndCheckBreaks( const T& subStepDt,
                                                       TStepEvents& stepEvents,
                                                       GUCEF::vector< SJointBodyPair >& outBrokenPairs )
{
    const T zero = TMathTraits::Zero();
    for ( size_t i = 0; i < m_prepared.size(); ++i )
    {
        const SPreparedJoint& pj = m_prepared[ i ];
        SJointRecord& rec = m_joints[ pj.jointIndex ];

        rec.linImpulse = pj.linImpulse;
        rec.angImpulse = pj.angImpulse;
        TVector3 totalLin = pj.linImpulse;
        TVector3 totalAng = pj.angImpulse;
        for ( UInt32 a = 0; a < 3U; ++a )
        {
            rec.axisLinImp[ a ] = pj.axisLinImp[ a ];
            rec.axisAngImp[ a ] = pj.axisAngImp[ a ];
            rec.limitLinImp[ a ] = pj.limitLinImp[ a ];
            rec.limitAngImp[ a ] = pj.limitAngImp[ a ];
            rec.motorLinImp[ a ] = pj.motorLinImp[ a ];
            rec.motorAngImp[ a ] = pj.motorAngImp[ a ];
            if ( rec.type == PHYSICSJOINT_DISTANCE && a == 0U )
                totalLin += pj.distDir * pj.axisLinImp[ 0 ];
            else
                totalLin += pj.axes[ a ] * ( pj.axisLinImp[ a ] + pj.limitLinImp[ a ] + pj.motorLinImp[ a ] );
            totalAng += pj.axes[ a ] * ( pj.axisAngImp[ a ] + pj.limitAngImp[ a ] + pj.motorAngImp[ a ] );
        }

        rec.lastLinearImpulseMag = totalLin.GetLength();
        rec.lastAngularImpulseMag = totalAng.GetLength();

        if ( subStepDt > zero && !rec.broken )
        {
            const T force = rec.lastLinearImpulseMag / subStepDt;
            const T torque = rec.lastAngularImpulseMag / subStepDt;
            if ( rec.breakForce > zero && force > rec.breakForce )
            {
                rec.broken = true;
                rec.enabled = false;
                SPhysicsJointBreakRecord< T > br;
                br.jointId = SPhysicsObjectId::Make( pj.jointIndex, rec.generation );
                br.userId = rec.userId;
                br.reason = PHYSICSJOINTBREAK_FORCE;
                br.impulse = rec.lastLinearImpulseMag;
                stepEvents.m_jointBreakEvents.push_back( br );

                SJointBodyPair pair;
                pair.bodyIdA = rec.bodyIdA;
                pair.bodyIdB = rec.bodyIdB;
                pair.collideConnected = rec.collideConnected;
                outBrokenPairs.push_back( pair );
            }
            else if ( rec.breakTorque > zero && torque > rec.breakTorque )
            {
                rec.broken = true;
                rec.enabled = false;
                SPhysicsJointBreakRecord< T > br;
                br.jointId = SPhysicsObjectId::Make( pj.jointIndex, rec.generation );
                br.userId = rec.userId;
                br.reason = PHYSICSJOINTBREAK_TORQUE;
                br.impulse = rec.lastAngularImpulseMag;
                stepEvents.m_jointBreakEvents.push_back( br );

                SJointBodyPair pair;
                pair.bodyIdA = rec.bodyIdA;
                pair.bodyIdB = rec.bodyIdB;
                pair.collideConnected = rec.collideConnected;
                outBrokenPairs.push_back( pair );
            }
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      HASH & BINARY SERIALIZATION                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::HashState( CPhysicsStateHasher& hasher ) const
{
    hasher.UpdateUInt32( static_cast< UInt32 >( m_joints.size() ) );
    hasher.UpdateUInt32( m_liveJointCount );
    for ( size_t i = 0; i < m_joints.size(); ++i )
    {
        const SJointRecord& r = m_joints[ i ];
        hasher.UpdateUInt32( r.generation );
        hasher.UpdateBool( r.alive );
        if ( !r.alive )
            continue;
        hasher.UpdateBool( r.enabled );
        hasher.UpdateBool( r.broken );
        hasher.UpdateBool( r.collideConnected );
        hasher.UpdateUInt32( static_cast< UInt32 >( r.type ) );
        hasher.UpdateUInt32( r.bodyIdA.index );
        hasher.UpdateUInt32( r.bodyIdA.generation );
        hasher.UpdateUInt32( r.bodyIdB.index );
        hasher.UpdateUInt32( r.bodyIdB.generation );
        hasher.UpdateScalar( r.linImpulse.x );
        hasher.UpdateScalar( r.linImpulse.y );
        hasher.UpdateScalar( r.linImpulse.z );
        hasher.UpdateScalar( r.angImpulse.x );
        hasher.UpdateScalar( r.angImpulse.y );
        hasher.UpdateScalar( r.angImpulse.z );
        for ( UInt32 a = 0; a < 3U; ++a )
        {
            hasher.UpdateScalar( r.axisLinImp[ a ] );
            hasher.UpdateScalar( r.axisAngImp[ a ] );
            hasher.UpdateScalar( r.limitLinImp[ a ] );
            hasher.UpdateScalar( r.limitAngImp[ a ] );
            hasher.UpdateScalar( r.motorLinImp[ a ] );
            hasher.UpdateScalar( r.motorAngImp[ a ] );
        }
    }
}

template < typename T, typename TPosition >
UInt32
CTJointSolver< T, TPosition >::ComputeSerializedByteSize( void ) const
{
    const UInt32 count = static_cast< UInt32 >( m_joints.size() );
    return static_cast< UInt32 >( sizeof( UInt32 ) * 2U ) + count * static_cast< UInt32 >( sizeof( SJointRecord ) );
}

template < typename T, typename TPosition >
void
CTJointSolver< T, TPosition >::WriteState( CORE::CDynamicBuffer& out, UInt32& offset ) const
{
    const UInt32 count = static_cast< UInt32 >( m_joints.size() );
    out.CopyFrom( offset, sizeof( UInt32 ), &count ); offset += sizeof( UInt32 );
    out.CopyFrom( offset, sizeof( UInt32 ), &m_liveJointCount ); offset += sizeof( UInt32 );
    for ( UInt32 i = 0U; i < count; ++i )
    {
        out.CopyFrom( offset, sizeof( SJointRecord ), &m_joints[ i ] );
        offset += sizeof( SJointRecord );
    }
}

template < typename T, typename TPosition >
bool
CTJointSolver< T, TPosition >::ReadState( const CORE::CDynamicBuffer& in, UInt32& offset, UInt32 endOffset )
{
    if ( static_cast< UInt64 >( offset ) + sizeof( UInt32 ) * 2U > static_cast< UInt64 >( endOffset ) )
        return false;
    UInt32 count = 0U, live = 0U;
    in.CopyTo( offset, sizeof( UInt32 ), &count ); offset += sizeof( UInt32 );
    in.CopyTo( offset, sizeof( UInt32 ), &live ); offset += sizeof( UInt32 );
    if ( static_cast< UInt64 >( offset ) + static_cast< UInt64 >( count ) * sizeof( SJointRecord ) > static_cast< UInt64 >( endOffset ) )
        return false;

    Clear();
    m_joints.resize( static_cast< size_t >( count ) );
    for ( UInt32 i = 0U; i < count; ++i )
    {
        in.CopyTo( offset, sizeof( SJointRecord ), &m_joints[ i ] );
        offset += sizeof( SJointRecord );
        if ( !m_joints[ i ].alive )
            m_freeJointIndices.push_back( i );
    }
    m_liveJointCount = live;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTJointSolver< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTJointSolver< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTJointSolver< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTJointSolver< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
