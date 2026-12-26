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

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H
#include "gucefPHYSICS_CTPhysicsForceFieldManager.h"
#define GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H
#endif /* GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#include "gucefPHYSICS_CTPhysicsRope.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: static helper routines for Cosserat rod orientation updates
struct SRopeHelpers
{
    template < typename T >
    static MATH::CTQuaternion< T > FromToZ( const MATH::CTVector3D< T >& dir )
    {
        const T zero = MATH::CTNumericTraits< T >::Zero();
        const T one = MATH::CTNumericTraits< T >::One();
        const T eps = CTPhysicsKindTraits< T >::FromFloat64( 1e-6 );
        const MATH::CTVector3D< T > zAxis( zero, zero, one );
        const T d = zAxis.Dot( dir );
        if ( d > one - eps )
            return MATH::CTQuaternion< T >::Identity();
        if ( d < -one + eps )
            return MATH::CTQuaternion< T >::FromXYZW( one, zero, zero, zero );
        const MATH::CTVector3D< T > c = zAxis.Cross( dir );
        const MATH::CTQuaternion< T > q = MATH::CTQuaternion< T >::FromXYZW( c.x, c.y, c.z, one + d );
        return q.Normalized();
    }

    template < typename T >
    static MATH::CTQuaternion< T > ApplyWorldDeltaOmega( const MATH::CTQuaternion< T >& q,
                                                         const MATH::CTVector3D< T >& dOmegaWorld )
    {
        const T half = CTPhysicsKindTraits< T >::FromFloat64( 0.5 );
        const MATH::CTQuaternion< T > wq = MATH::CTQuaternion< T >::FromXYZW( dOmegaWorld.x, dOmegaWorld.y, dOmegaWorld.z, MATH::CTNumericTraits< T >::Zero() );
        const MATH::CTQuaternion< T > dq = wq * q;
        return CTDeformableSolver< T, T >::ScaleAndAddQuat( q, dq, half ).Normalized();
    }

    template < typename T >
    static MATH::CTQuaternion< T > ApplyLocalDeltaOmega( const MATH::CTQuaternion< T >& q,
                                                         const MATH::CTVector3D< T >& dOmegaLocal )
    {
        const T half = CTPhysicsKindTraits< T >::FromFloat64( 0.5 );
        const MATH::CTQuaternion< T > wq = MATH::CTQuaternion< T >::FromXYZW( dOmegaLocal.x, dOmegaLocal.y, dOmegaLocal.z, MATH::CTNumericTraits< T >::Zero() );
        const MATH::CTQuaternion< T > dq = q * wq;
        return CTDeformableSolver< T, T >::ScaleAndAddQuat( q, dq, half ).Normalized();
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsRope< T, TPosition >::CTPhysicsRope( void )
    : m_desc()
    , m_solver()
    , m_positions()
    , m_prevPositions()
    , m_velocities()
    , m_invMasses()
    , m_restInvMasses()
    , m_orientations()
    , m_prevOrientations()
    , m_angularVelocities()
    , m_invInertias()
    , m_restInvInertias()
    , m_restLengths()
    , m_broken()
    , m_lastTensions()
    , m_restDarboux()
    , m_attachments()
    , m_colliders()
    , m_brokenSegmentCount( 0U )
{
}

template < typename T, typename TPosition >
CTPhysicsRope< T, TPosition >::~CTPhysicsRope()
{
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::Clear( void )
{
    m_positions.clear();
    m_prevPositions.clear();
    m_velocities.clear();
    m_invMasses.clear();
    m_restInvMasses.clear();
    m_orientations.clear();
    m_prevOrientations.clear();
    m_angularVelocities.clear();
    m_invInertias.clear();
    m_restInvInertias.clear();
    m_restLengths.clear();
    m_broken.clear();
    m_lastTensions.clear();
    m_restDarboux.clear();
    m_attachments.clear();
    m_colliders.clear();
    m_brokenSegmentCount = 0U;
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::InitializeChain( const TVector3& startPos,
                                                const TVector3& endPos,
                                                UInt32 segmentCount,
                                                const T& totalMass )
{
    Clear();
    if ( segmentCount == 0U )
        return;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T eps = TKind::FromFloat64( 1e-6 );
    const UInt32 particleCount = segmentCount + 1U;
    const T segCountT = TMathTraits::FromInt32( static_cast< Int32 >( segmentCount ) );
    const TVector3 span = endPos - startPos;
    const T totalLen = span.GetLength();
    if ( totalLen <= eps )
        return;

    const T segLen = totalLen / segCountT;
    const TVector3 dir = span / totalLen;
    const TQuaternion q0 = SRopeHelpers::FromToZ( dir );
    const T segMass = ( totalMass > eps ) ? ( totalMass / segCountT ) : one;
    const T invM = ( totalMass > eps ) ? ( one / segMass ) : zero;
    const T segInertia = segMass * ( segLen * segLen / TMathTraits::FromInt32( 12 ) + m_desc.m_radius * m_desc.m_radius * TKind::FromFloat64( 0.5 ) );
    const T invI = ( segInertia > TKind::FromFloat64( 1e-5 ) ) ? ( one / segInertia ) : TKind::FromFloat64( 100.0 );

    m_positions.resize( particleCount );
    m_prevPositions.resize( particleCount );
    m_velocities.resize( particleCount, TVector3() );
    m_invMasses.resize( particleCount, invM );
    m_restInvMasses.resize( particleCount, invM );

    for ( UInt32 i = 0U; i < particleCount; ++i )
    {
        const T frac = TMathTraits::FromInt32( static_cast< Int32 >( i ) ) / segCountT;
        const TVector3 p = startPos + span * frac;
        m_positions[ i ] = p;
        m_prevPositions[ i ] = p;
    }

    m_orientations.resize( segmentCount, q0 );
    m_prevOrientations.resize( segmentCount, q0 );
    m_angularVelocities.resize( segmentCount, TVector3() );
    m_invInertias.resize( segmentCount, invI );
    m_restInvInertias.resize( segmentCount, invI );
    m_restLengths.resize( segmentCount, segLen );
    m_broken.resize( segmentCount, 0U );
    m_lastTensions.resize( segmentCount, zero );

    if ( segmentCount > 1U )
        m_restDarboux.resize( segmentCount - 1U, TVector3() );
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::PinParticle( UInt32 particleIdx, bool pinned )
{
    if ( particleIdx >= m_invMasses.size() )
        return;
    m_invMasses[ particleIdx ] = pinned ? TMathTraits::Zero() : m_restInvMasses[ particleIdx ];
    if ( pinned )
        m_velocities[ particleIdx ] = TVector3();
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::PinSegmentOrientation( UInt32 segmentIdx, bool pinned )
{
    if ( segmentIdx >= m_invInertias.size() )
        return;
    m_invInertias[ segmentIdx ] = pinned ? TMathTraits::Zero() : m_restInvInertias[ segmentIdx ];
    if ( pinned )
        m_angularVelocities[ segmentIdx ] = TVector3();
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::AttachParticleToBody( UInt32 particleIdx, const SPhysicsObjectId& bodyId, const TVector3& localAnchor )
{
    if ( particleIdx >= m_positions.size() || !bodyId.IsValid() )
        return;
    SAttachment att;
    att.particleIdx = particleIdx;
    att.bodyId = bodyId;
    att.localAnchor = localAnchor;
    att.active = true;
    m_attachments.push_back( att );
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::ClearAttachments( void )
{
    m_attachments.clear();
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::AddColliderProxy( const TColliderProxy& proxy )
{
    m_colliders.push_back( proxy );
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::ClearColliderProxies( void )
{
    m_colliders.clear();
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::Step( const T& dt,
                                     TWorld* world,
                                     const TForceFieldManager* forceFields )
{
    const size_t particleCount = m_positions.size();
    const size_t segCount = m_orientations.size();
    if ( particleCount < 2U || segCount == 0U || dt <= TMathTraits::Zero() )
        return;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T two = TMathTraits::FromInt32( 2 );
    const T four = TMathTraits::FromInt32( 4 );
    const T half = TKind::FromFloat64( 0.5 );
    const T eps = TKind::FromFloat64( 1e-5 );

    const UInt32 subSteps = ( m_desc.m_subSteps > 0U ) ? m_desc.m_subSteps : 1U;
    const UInt32 iters = ( m_desc.m_solverIterations > 0U ) ? m_desc.m_solverIterations : 1U;
    const T h = dt / TMathTraits::FromInt32( static_cast< Int32 >( subSteps ) );
    const T linDamp = TSolver::ClampScalar( one - m_desc.m_damping, zero, one );
    const T angDamp = TSolver::ClampScalar( one - m_desc.m_angularDamping, zero, one );
    const T alphaStretch = TSolver::ComputeAlphaTilde( m_desc.m_stretchCompliance, h );
    const T alphaShear = TSolver::ComputeAlphaTilde( m_desc.m_shearCompliance, h );
    const T alphaBend = TSolver::ComputeAlphaTilde( m_desc.m_bendCompliance, h );
    const T alphaTwist = TSolver::ComputeAlphaTilde( m_desc.m_twistCompliance, h );
    const T hSq = ( h * h > eps * eps ) ? ( h * h ) : ( eps * eps );
    const TVector3 localZ( zero, zero, one );

    m_solver.ClearRigidImpulses();
    if ( world != GUCEF_NULL )
    {
        for ( size_t c = 0; c < m_colliders.size(); ++c )
            TSolver::SyncProxyFromWorld( *world, m_colliders[ c ] );
    }

    for ( UInt32 s = 0U; s < subSteps; ++s )
    {
        /* Step 1: Predict particle positions */
        for ( size_t i = 0; i < particleCount; ++i )
        {
            m_prevPositions[ i ] = m_positions[ i ];
            if ( m_invMasses[ i ] <= zero )
                continue;
            TVector3 accel = m_desc.m_gravity;
            if ( forceFields != GUCEF_NULL )
            {
                SPhysicsForceFieldSample< T > sample;
                forceFields->EvaluateAtPoint( TPosVector3( static_cast< TPosition >( m_positions[ i ].x ),
                                                           static_cast< TPosition >( m_positions[ i ].y ),
                                                           static_cast< TPosition >( m_positions[ i ].z ) ),
                                              m_velocities[ i ],
                                              m_desc.m_layerMask,
                                              sample );
                if ( sample.hasGravityOverride )
                    accel = sample.gravityOverride;
                accel += sample.force * m_invMasses[ i ];
            }
            m_velocities[ i ] += accel * h;
            m_positions[ i ] += m_velocities[ i ] * h;
        }

        /* Step 2: Predict segment orientations */
        for ( size_t i = 0; i < segCount; ++i )
        {
            m_prevOrientations[ i ] = m_orientations[ i ];
            if ( m_invInertias[ i ] <= zero )
                continue;
            m_orientations[ i ] = SRopeHelpers::ApplyWorldDeltaOmega( m_orientations[ i ], m_angularVelocities[ i ] * h );
            m_lastTensions[ i ] = zero;
        }

        /* Step 3: Gauss-Seidel parity sweep for stretch-shear and bend-twist */
        for ( UInt32 iter = 0U; iter < iters; ++iter )
        {
            for ( UInt32 parity = 0U; parity < 2U; ++parity )
            {
                for ( size_t i = parity; i < segCount; i += 2U )
                {
                    if ( m_broken[ i ] != 0U )
                        continue;
                    const T L = m_restLengths[ i ];
                    if ( L <= eps )
                        continue;
                    const T w0 = m_invMasses[ i ];
                    const T w1 = m_invMasses[ i + 1U ];
                    const T wI = m_invInertias[ i ];
                    const T wBase = ( w0 + w1 ) / ( L * L ) + four * wI;
                    if ( wBase <= eps )
                        continue;

                    const TVector3 d3 = m_orientations[ i ].Rotate( localZ ).Normalized();
                    const TVector3 cVec = ( m_positions[ i + 1U ] - m_positions[ i ] ) / L - d3;
                    const T cStretch = cVec.Dot( d3 );
                    const TVector3 cShear = cVec - d3 * cStretch;

                    const T denomStretch = wBase + alphaStretch;
                    const T denomShear = wBase + alphaShear;
                    const TVector3 dLambda = ( d3 * ( -cStretch / denomStretch ) ) + ( cShear * ( -one / denomShear ) );

                    const T tension = dLambda.GetLength() / hSq;
                    if ( tension > m_lastTensions[ i ] )
                        m_lastTensions[ i ] = tension;

                    if ( w0 > zero )
                        m_positions[ i ] -= dLambda * ( w0 / L );
                    if ( w1 > zero )
                        m_positions[ i + 1U ] += dLambda * ( w1 / L );
                    if ( wI > zero )
                    {
                        /* Rotate director d3 toward segment chord using exact negative cross-product sign */
                        const TVector3 dOmega = dLambda.Cross( d3 ) * ( four * wI );
                        m_orientations[ i ] = SRopeHelpers::ApplyWorldDeltaOmega( m_orientations[ i ], dOmega );
                    }
                }
            }

            if ( segCount > 1U )
            {
                for ( UInt32 parity = 0U; parity < 2U; ++parity )
                {
                    for ( size_t i = parity; i < segCount - 1U; i += 2U )
                    {
                        if ( m_broken[ i ] != 0U || m_broken[ i + 1U ] != 0U )
                            continue;
                        const T wIa = m_invInertias[ i ];
                        const T wIb = m_invInertias[ i + 1U ];
                        if ( wIa + wIb <= zero )
                            continue;
                        const T lAvg = ( m_restLengths[ i ] + m_restLengths[ i + 1U ] ) * half;
                        if ( lAvg <= eps )
                            continue;

                        const TQuaternion qRel = m_orientations[ i ].Conjugate() * m_orientations[ i + 1U ];
                        const T sign = ( qRel.w >= zero ) ? one : -one;
                        const TVector3 omega = TVector3( qRel.x, qRel.y, qRel.z ) * ( sign * two / lAvg );
                        const TVector3 err = omega - m_restDarboux[ i ];
                        const T wSum = ( four / ( lAvg * lAvg ) ) * ( wIa + wIb );
                        const TVector3 corrLocal(
                            -err.x / ( wSum + alphaBend ),
                            -err.y / ( wSum + alphaBend ),
                            -err.z / ( wSum + alphaTwist ) );
                        const T torqueScale = two / lAvg;
                        if ( wIa > zero )
                            m_orientations[ i ] = SRopeHelpers::ApplyLocalDeltaOmega( m_orientations[ i ], corrLocal * ( -wIa * torqueScale ) );
                        if ( wIb > zero )
                            m_orientations[ i + 1U ] = SRopeHelpers::ApplyLocalDeltaOmega( m_orientations[ i + 1U ], corrLocal * ( wIb * torqueScale ) );
                    }
                }
            }

            /* Rigid-body attachments inside solver loop for tight coupling */
            if ( world != GUCEF_NULL )
            {
                for ( size_t a = 0; a < m_attachments.size(); ++a )
                {
                    const SAttachment& att = m_attachments[ a ];
                    if ( !att.active || !att.bodyId.IsValid() || att.particleIdx >= particleCount )
                        continue;
                    const MATH::CTTransform3D< T, TPosition > xf = world->GetBodyTransform( att.bodyId );
                    const TVector3 bodyPos( static_cast< T >( xf.position.x ), static_cast< T >( xf.position.y ), static_cast< T >( xf.position.z ) );
                    const TVector3 anchorWorld = bodyPos + xf.rotation.Rotate( att.localAnchor );
                    const TVector3 delta = anchorWorld - m_positions[ att.particleIdx ];
                    const T wP = m_invMasses[ att.particleIdx ];
                    const T bodyMass = world->GetBodyMassProperties( att.bodyId ).m_mass;
                    const T wB = ( bodyMass > eps ) ? ( one / bodyMass ) : zero;
                    const T wSum = wP + wB;
                    if ( wSum <= zero )
                        continue;
                    if ( wP > zero )
                        m_positions[ att.particleIdx ] += delta * ( wP / wSum );
                    if ( wB > zero && iter == 0U )
                    {
                        const TVector3 impOnBody = delta * ( -one / ( wSum * h ) );
                        m_solver.AccumulateRigidImpulse( att.bodyId, impOnBody, anchorWorld );
                    }
                }
            }
        }

        /* Step 4: Check segment breaking thresholds */
        if ( m_desc.m_breakForce > zero )
        {
            for ( size_t i = 0; i < segCount; ++i )
            {
                if ( m_broken[ i ] == 0U && m_lastTensions[ i ] > m_desc.m_breakForce )
                {
                    m_broken[ i ] = 1U;
                    ++m_brokenSegmentCount;
                }
            }
        }

        /* Step 5: Wrap collisions against rigid proxies */
        for ( size_t c = 0; c < m_colliders.size(); ++c )
        {
            const TColliderProxy& proxy = m_colliders[ c ];
            for ( size_t i = 0; i < particleCount; ++i )
            {
                if ( m_invMasses[ i ] <= zero )
                    continue;
                TVector3 impOnBody;
                TVector3 contactPt;
                if ( TSolver::SolvePointColliderContact( m_positions[ i ], m_prevPositions[ i ],
                                                         m_invMasses[ i ], m_desc.m_radius,
                                                         proxy, h, impOnBody, contactPt ) )
                {
                    if ( proxy.m_bodyId.IsValid() && proxy.m_invMass > zero )
                        m_solver.AccumulateRigidImpulse( proxy.m_bodyId, impOnBody, contactPt );
                }
            }
        }

        /* Step 6: Derive linear & angular velocities */
        for ( size_t i = 0; i < particleCount; ++i )
        {
            if ( m_invMasses[ i ] <= zero )
                m_velocities[ i ] = TVector3();
            else
                m_velocities[ i ] = ( ( m_positions[ i ] - m_prevPositions[ i ] ) / h ) * linDamp;
        }
        for ( size_t i = 0; i < segCount; ++i )
        {
            if ( m_invInertias[ i ] <= zero )
            {
                m_angularVelocities[ i ] = TVector3();
                continue;
            }
            const TQuaternion dq = m_orientations[ i ] * m_prevOrientations[ i ].Conjugate();
            const T sign = ( dq.w >= zero ) ? one : -one;
            m_angularVelocities[ i ] = TVector3( dq.x, dq.y, dq.z ) * ( sign * two / h ) * angDamp;
        }
    }

    if ( world != GUCEF_NULL )
        m_solver.FlushRigidImpulsesToWorld( *world );
}

template < typename T, typename TPosition >
bool
CTPhysicsRope< T, TPosition >::IsSegmentBroken( UInt32 segmentIdx ) const
{
    if ( segmentIdx >= m_broken.size() )
        return false;
    return m_broken[ segmentIdx ] != 0U;
}

template < typename T, typename TPosition >
MATH::CTVector3D< T >
CTPhysicsRope< T, TPosition >::GetParticlePosition( UInt32 particleIdx ) const
{
    if ( particleIdx >= m_positions.size() )
        return TVector3();
    return m_positions[ particleIdx ];
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::SetParticlePosition( UInt32 particleIdx, const TVector3& pos )
{
    if ( particleIdx >= m_positions.size() )
        return;
    m_positions[ particleIdx ] = pos;
    m_prevPositions[ particleIdx ] = pos;
}

template < typename T, typename TPosition >
MATH::CTVector3D< T >
CTPhysicsRope< T, TPosition >::GetParticleVelocity( UInt32 particleIdx ) const
{
    if ( particleIdx >= m_velocities.size() )
        return TVector3();
    return m_velocities[ particleIdx ];
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::SetParticleVelocity( UInt32 particleIdx, const TVector3& vel )
{
    if ( particleIdx >= m_velocities.size() )
        return;
    m_velocities[ particleIdx ] = vel;
}

template < typename T, typename TPosition >
MATH::CTQuaternion< T >
CTPhysicsRope< T, TPosition >::GetSegmentOrientation( UInt32 segmentIdx ) const
{
    if ( segmentIdx >= m_orientations.size() )
        return TQuaternion::Identity();
    return m_orientations[ segmentIdx ];
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::SetSegmentOrientation( UInt32 segmentIdx, const TQuaternion& q )
{
    if ( segmentIdx >= m_orientations.size() )
        return;
    const TQuaternion qn = q.Normalized();
    m_orientations[ segmentIdx ] = qn;
    m_prevOrientations[ segmentIdx ] = qn;
}

template < typename T, typename TPosition >
MATH::CTVector3D< T >
CTPhysicsRope< T, TPosition >::GetSegmentAngularVelocity( UInt32 segmentIdx ) const
{
    if ( segmentIdx >= m_angularVelocities.size() )
        return TVector3();
    return m_angularVelocities[ segmentIdx ];
}

template < typename T, typename TPosition >
void
CTPhysicsRope< T, TPosition >::SetSegmentAngularVelocity( UInt32 segmentIdx, const TVector3& w )
{
    if ( segmentIdx >= m_angularVelocities.size() )
        return;
    m_angularVelocities[ segmentIdx ] = w;
}

template < typename T, typename TPosition >
T
CTPhysicsRope< T, TPosition >::ComputeTwistEnergy( void ) const
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T two = TMathTraits::FromInt32( 2 );
    const T half = TKind::FromFloat64( 0.5 );
    const T eps = TKind::FromFloat64( 1e-6 );
    const T kTwist = one / ( ( m_desc.m_twistCompliance > eps ) ? m_desc.m_twistCompliance : eps );
    const TVector3 localZ( zero, zero, one );

    T energy = zero;
    const size_t segCount = m_orientations.size();
    for ( size_t i = 0; i + 1U < segCount; ++i )
    {
        if ( m_broken[ i ] != 0U || m_broken[ i + 1U ] != 0U )
            continue;
        const T lAvg = ( m_restLengths[ i ] + m_restLengths[ i + 1U ] ) * half;
        if ( lAvg <= eps )
            continue;
        const TQuaternion qRel = m_orientations[ i ].Conjugate() * m_orientations[ i + 1U ];
        const T sign = ( qRel.w >= zero ) ? one : -one;
        const T omegaZ = ( sign * two / lAvg ) * qRel.z - m_restDarboux[ i ].z;
        energy += half * kTwist * omegaZ * omegaZ * lAvg;
    }
    for ( size_t i = 0; i < segCount; ++i )
    {
        if ( m_invInertias[ i ] <= eps )
            continue;
        const TVector3 d3 = m_orientations[ i ].Rotate( localZ );
        const T wSpin = m_angularVelocities[ i ].Dot( d3 );
        energy += half * ( one / m_invInertias[ i ] ) * wSpin * wSpin;
    }
    return energy;
}

template < typename T, typename TPosition >
UInt64
CTPhysicsRope< T, TPosition >::ComputeStateHash( void ) const
{
    CPhysicsStateHasher hasher;
    hasher.UpdateUInt32( GetParticleCount() );
    hasher.UpdateUInt32( m_brokenSegmentCount );
    for ( size_t i = 0; i < m_positions.size(); ++i )
    {
        hasher.UpdateScalar( m_positions[ i ].x );
        hasher.UpdateScalar( m_positions[ i ].y );
        hasher.UpdateScalar( m_positions[ i ].z );
    }
    for ( size_t i = 0; i < m_orientations.size(); ++i )
    {
        hasher.UpdateScalar( m_orientations[ i ].x );
        hasher.UpdateScalar( m_orientations[ i ].y );
        hasher.UpdateScalar( m_orientations[ i ].z );
        hasher.UpdateScalar( m_orientations[ i ].w );
    }
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsRope< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsRope< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsRope< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsRope< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
