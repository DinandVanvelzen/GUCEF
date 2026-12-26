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

#include <algorithm>

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#include "gucefPHYSICS_CTDeformableSolver.h"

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

// GUCEF_STRUCT_JUSTIFIED: deterministic comparator for flushing two-way impulses in canonical body-id order
struct SDeformableImpulseSort
{
    template < typename TImpulse >
    static bool Less( const TImpulse& a, const TImpulse& b )
    {
        if ( a.m_bodyId.index != b.m_bodyId.index )
            return a.m_bodyId.index < b.m_bodyId.index;
        return a.m_bodyId.generation < b.m_bodyId.generation;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTDeformableSolver< T, TPosition >::CTDeformableSolver( void )
    : m_rigidImpulses()
{
}

template < typename T, typename TPosition >
CTDeformableSolver< T, TPosition >::~CTDeformableSolver()
{
}

template < typename T, typename TPosition >
T
CTDeformableSolver< T, TPosition >::ClampScalar( const T& v, const T& lo, const T& hi )
{
    if ( v < lo ) return lo;
    if ( v > hi ) return hi;
    return v;
}

template < typename T, typename TPosition >
T
CTDeformableSolver< T, TPosition >::ComputeAlphaTilde( const T& compliance, const T& dt )
{
    const T zero = TMathTraits::Zero();
    const T eps = TKind::FromFloat64( 1e-6 );
    if ( compliance <= zero || dt <= eps )
        return zero;
    const T dtSq = dt * dt;
    if ( dtSq <= eps * eps )
        return TKind::FromFloat64( 1e6 );
    const T raw = compliance / dtSq;
    return ClampScalar( raw, zero, TKind::FromFloat64( 1e6 ) );
}

template < typename T, typename TPosition >
MATH::CTQuaternion< T >
CTDeformableSolver< T, TPosition >::ScaleAndAddQuat( const TQuaternion& base, const TQuaternion& delta, const T& scale )
{
    return TQuaternion::FromXYZW(
        base.x + delta.x * scale,
        base.y + delta.y * scale,
        base.z + delta.z * scale,
        base.w + delta.w * scale );
}

template < typename T, typename TPosition >
bool
CTDeformableSolver< T, TPosition >::SolveDistanceConstraint( TVector3& pA,
                                                             const T& invMassA,
                                                             TVector3& pB,
                                                             const T& invMassB,
                                                             const T& restLen,
                                                             const T& compliance,
                                                             const T& dt,
                                                             T& lambdaInOut )
{
    const T zero = TMathTraits::Zero();
    const T eps = TKind::FromFloat64( 1e-6 );
    const T wSum = invMassA + invMassB;
    if ( wSum <= zero )
        return false;

    const TVector3 diff = pB - pA;
    const T distSq = diff.GetSquaredLength();
    if ( distSq <= eps * eps )
        return false;
    const T dist = TMathTraits::Sqrt( distSq );
    if ( dist <= eps )
        return false;

    const T c = dist - restLen;
    const T alphaTilde = ComputeAlphaTilde( compliance, dt );
    const T denom = wSum + alphaTilde;
    if ( denom <= eps )
        return false;

    const T dLambda = ( -c - alphaTilde * lambdaInOut ) / denom;
    lambdaInOut += dLambda;
    const TVector3 corr = ( diff / dist ) * dLambda;

    if ( invMassA > zero )
        pA -= corr * invMassA;
    if ( invMassB > zero )
        pB += corr * invMassB;
    return true;
}

template < typename T, typename TPosition >
bool
CTDeformableSolver< T, TPosition >::SolveDihedralBendConstraint( TVector3& p0,
                                                                 const T& invM0,
                                                                 TVector3& p1,
                                                                 const T& invM1,
                                                                 TVector3& p2,
                                                                 const T& invM2,
                                                                 TVector3& p3,
                                                                 const T& invM3,
                                                                 const T& restAngle,
                                                                 const T& compliance,
                                                                 const T& dt,
                                                                 T& lambdaInOut )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T eps = TKind::FromFloat64( 1e-5 );
    if ( invM0 + invM1 + invM2 + invM3 <= zero )
        return false;

    const TVector3 e = p1 - p0;
    const T eLen = e.GetLength();
    if ( eLen <= eps )
        return false;
    const TVector3 eHat = e / eLen;

    const TVector3 d20 = p2 - p0;
    const TVector3 d30 = p3 - p0;
    const TVector3 c1 = d20.Cross( e );
    const TVector3 c2 = e.Cross( d30 );
    const T c1Len = c1.GetLength();
    const T c2Len = c2.GetLength();
    if ( c1Len <= eps || c2Len <= eps )
        return false;

    const TVector3 n1 = c1 / c1Len;
    const TVector3 n2 = c2 / c2Len;
    const T cosTheta = ClampScalar( n1.Dot( n2 ), -one, one );
    const T sinTheta = ( n1.Cross( n2 ) ).Dot( eHat );
    const T angle = TMathTraits::Atan2( sinTheta, cosTheta );
    const T c = angle - restAngle;
    if ( ( c < zero ? -c : c ) <= TKind::FromFloat64( 1e-6 ) )
        return false;

    /* Bridson/Mueller dihedral bending gradients scaled by |e| / |c_i| */
    const TVector3 q2 = n1 * ( eLen / c1Len );
    const TVector3 q3 = n2 * ( eLen / c2Len );
    const T s2 = d20.Dot( eHat ) / eLen;
    const T s3 = d30.Dot( eHat ) / eLen;
    const TVector3 q1 = q2 * ( -s2 ) + q3 * ( -s3 );
    const TVector3 q0 = -( q1 + q2 + q3 );

    const T alphaTilde = ComputeAlphaTilde( compliance, dt );
    const T denom = invM0 * q0.GetSquaredLength()
                  + invM1 * q1.GetSquaredLength()
                  + invM2 * q2.GetSquaredLength()
                  + invM3 * q3.GetSquaredLength()
                  + alphaTilde;
    if ( denom <= eps )
        return false;

    const T dLambda = ClampScalar( ( -c - alphaTilde * lambdaInOut ) / denom, TKind::FromFloat64( -5.0 ), TKind::FromFloat64( 5.0 ) );
    lambdaInOut += dLambda;

    if ( invM0 > zero ) p0 += q0 * ( invM0 * dLambda );
    if ( invM1 > zero ) p1 += q1 * ( invM1 * dLambda );
    if ( invM2 > zero ) p2 += q2 * ( invM2 * dLambda );
    if ( invM3 > zero ) p3 += q3 * ( invM3 * dLambda );
    return true;
}

template < typename T, typename TPosition >
bool
CTDeformableSolver< T, TPosition >::SolvePointColliderContact( TVector3& posInOut,
                                                               const TVector3& prevPos,
                                                               const T& invMass,
                                                               const T& thickness,
                                                               const TColliderProxy& proxy,
                                                               const T& dt,
                                                               TVector3& outImpulseOnBody,
                                                               TVector3& outContactPoint )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T eps = TKind::FromFloat64( 1e-5 );
    outImpulseOnBody = TVector3();
    outContactPoint = posInOut;

    if ( invMass <= zero )
        return false;

    bool hit = false;
    TVector3 normal( zero, one, zero );
    T penetration = zero;
    TVector3 contactPt = posInOut;

    if ( PHYSICSDEFORMABLEPROXY_SPHERE == proxy.m_type )
    {
        const TVector3 diff = posInOut - proxy.m_center;
        const T minDist = proxy.m_radius + thickness;
        const T dSq = diff.GetSquaredLength();
        if ( dSq < minDist * minDist )
        {
            hit = true;
            const T d = TMathTraits::Sqrt( dSq );
            if ( d > eps )
                normal = diff / d;
            penetration = minDist - d;
            contactPt = proxy.m_center + normal * proxy.m_radius;
        }
    }
    else if ( PHYSICSDEFORMABLEPROXY_CAPSULE == proxy.m_type )
    {
        const TVector3 ab = proxy.m_segmentB - proxy.m_segmentA;
        const T abLenSq = ab.GetSquaredLength();
        T t = zero;
        if ( abLenSq > eps )
            t = ClampScalar( ( posInOut - proxy.m_segmentA ).Dot( ab ) / abLenSq, zero, one );
        const TVector3 closest = proxy.m_segmentA + ab * t;
        const TVector3 diff = posInOut - closest;
        const T minDist = proxy.m_radius + thickness;
        const T dSq = diff.GetSquaredLength();
        if ( dSq < minDist * minDist )
        {
            hit = true;
            const T d = TMathTraits::Sqrt( dSq );
            if ( d > eps )
                normal = diff / d;
            penetration = minDist - d;
            contactPt = closest + normal * proxy.m_radius;
        }
    }
    else if ( PHYSICSDEFORMABLEPROXY_BOX == proxy.m_type )
    {
        const TQuaternion invRot = proxy.m_rotation.Conjugate();
        const TVector3 local = invRot.Rotate( posInOut - proxy.m_center );
        const TVector3 he = proxy.m_halfExtents;
        const TVector3 clamped(
            ClampScalar( local.x, -he.x, he.x ),
            ClampScalar( local.y, -he.y, he.y ),
            ClampScalar( local.z, -he.z, he.z ) );
        const TVector3 diffLocal = local - clamped;
        const T dSq = diffLocal.GetSquaredLength();
        if ( dSq > eps * eps )
        {
            if ( dSq < thickness * thickness )
            {
                hit = true;
                const T d = TMathTraits::Sqrt( dSq );
                normal = proxy.m_rotation.Rotate( diffLocal / d );
                penetration = thickness - d;
                contactPt = proxy.m_center + proxy.m_rotation.Rotate( clamped );
            }
        }
        else
        {
            /* Inside box: push out through nearest face */
            hit = true;
            const T dx = he.x - ( local.x < zero ? -local.x : local.x );
            const T dy = he.y - ( local.y < zero ? -local.y : local.y );
            const T dz = he.z - ( local.z < zero ? -local.z : local.z );
            TVector3 localN;
            TVector3 facePt = local;
            if ( dx <= dy && dx <= dz )
            {
                const T s = ( local.x >= zero ) ? one : -one;
                localN = TVector3( s, zero, zero );
                facePt.x = s * he.x;
                penetration = dx + thickness;
            }
            else if ( dy <= dz )
            {
                const T s = ( local.y >= zero ) ? one : -one;
                localN = TVector3( zero, s, zero );
                facePt.y = s * he.y;
                penetration = dy + thickness;
            }
            else
            {
                const T s = ( local.z >= zero ) ? one : -one;
                localN = TVector3( zero, zero, s );
                facePt.z = s * he.z;
                penetration = dz + thickness;
            }
            normal = proxy.m_rotation.Rotate( localN );
            contactPt = proxy.m_center + proxy.m_rotation.Rotate( facePt );
        }
    }
    else if ( PHYSICSDEFORMABLEPROXY_PLANE == proxy.m_type )
    {
        const T nLen = proxy.m_normal.GetLength();
        if ( nLen > eps )
            normal = proxy.m_normal / nLen;
        const T signedDist = ( posInOut - proxy.m_center ).Dot( normal );
        if ( signedDist < thickness )
        {
            hit = true;
            penetration = thickness - signedDist;
            contactPt = posInOut - normal * signedDist;
        }
    }

    if ( !hit || penetration <= zero )
        return false;

    const T wSum = invMass + proxy.m_invMass;
    const T particleShare = ( wSum > eps ) ? ( invMass / wSum ) : one;
    const TVector3 dp = normal * ( penetration * particleShare );
    posInOut += dp;
    outContactPoint = contactPt;

    /* Coulomb friction on tangential displacement relative to proxy velocity */
    if ( proxy.m_friction > zero )
    {
        const TVector3 proxyDisp = proxy.m_linearVelocity * dt;
        const TVector3 relDisp = ( posInOut - prevPos ) - proxyDisp;
        const TVector3 tanDisp = relDisp - normal * relDisp.Dot( normal );
        const T tanLen = tanDisp.GetLength();
        const T maxFric = proxy.m_friction * penetration * particleShare;
        if ( tanLen > eps )
        {
            const T removeLen = ( tanLen < maxFric ) ? tanLen : maxFric;
            posInOut -= tanDisp * ( removeLen / tanLen );
        }
    }

    if ( proxy.m_bodyId.IsValid() && proxy.m_invMass > zero && dt > eps )
        outImpulseOnBody = dp * ( -one / ( invMass * dt ) );
    return true;
}

template < typename T, typename TPosition >
void
CTDeformableSolver< T, TPosition >::SyncProxyFromWorld( const TWorld& world, TColliderProxy& proxy )
{
    if ( !proxy.m_bodyId.IsValid() )
        return;

    const MATH::CTTransform3D< T, TPosition > xf = world.GetBodyTransform( proxy.m_bodyId );
    proxy.m_center = TVector3( static_cast< T >( xf.position.x ),
                               static_cast< T >( xf.position.y ),
                               static_cast< T >( xf.position.z ) );
    proxy.m_rotation = xf.rotation;
    proxy.m_linearVelocity = world.GetBodyLinearVelocity( proxy.m_bodyId );
    proxy.m_angularVelocity = world.GetBodyAngularVelocity( proxy.m_bodyId );

    if ( world.GetBodySolverSetIndex( proxy.m_bodyId ) == TWorld::SolverSetStatic )
    {
        proxy.m_invMass = TMathTraits::Zero();
    }
    else
    {
        const T mass = world.GetBodyMassProperties( proxy.m_bodyId ).m_mass;
        proxy.m_invMass = ( mass > TKind::FromFloat64( 1e-6 ) ) ? ( TMathTraits::One() / mass ) : TMathTraits::Zero();
    }
}

template < typename T, typename TPosition >
void
CTDeformableSolver< T, TPosition >::ClearRigidImpulses( void )
{
    m_rigidImpulses.clear();
}

template < typename T, typename TPosition >
void
CTDeformableSolver< T, TPosition >::AccumulateRigidImpulse( const SPhysicsObjectId& bodyId,
                                                            const TVector3& impulse,
                                                            const TVector3& worldPoint )
{
    if ( !bodyId.IsValid() )
        return;

    for ( size_t i = 0; i < m_rigidImpulses.size(); ++i )
    {
        if ( m_rigidImpulses[ i ].m_bodyId == bodyId )
        {
            m_rigidImpulses[ i ].m_linearImpulse += impulse;
            m_rigidImpulses[ i ].m_contactPointSum += worldPoint;
            ++m_rigidImpulses[ i ].m_contactCount;
            return;
        }
    }

    TRigidImpulse entry;
    entry.m_bodyId = bodyId;
    entry.m_linearImpulse = impulse;
    entry.m_contactPointSum = worldPoint;
    entry.m_contactCount = 1U;
    m_rigidImpulses.push_back( entry );
}

template < typename T, typename TPosition >
void
CTDeformableSolver< T, TPosition >::FlushRigidImpulsesToWorld( TWorld& world )
{
    if ( m_rigidImpulses.empty() )
        return;

    std::sort( m_rigidImpulses.begin(), m_rigidImpulses.end(), SDeformableImpulseSort::Less< TRigidImpulse > );

    for ( size_t i = 0; i < m_rigidImpulses.size(); ++i )
    {
        const TRigidImpulse& entry = m_rigidImpulses[ i ];
        if ( !entry.m_bodyId.IsValid() || entry.m_contactCount == 0U )
            continue;
        const T invCount = TMathTraits::One() / TMathTraits::FromInt32( static_cast< Int32 >( entry.m_contactCount ) );
        const TVector3 avgPt = entry.m_contactPointSum * invCount;
        world.AddBodyImpulseAtPoint( entry.m_bodyId,
                                     entry.m_linearImpulse,
                                     TPosPoint3( static_cast< TPosition >( avgPt.x ),
                                                 static_cast< TPosition >( avgPt.y ),
                                                 static_cast< TPosition >( avgPt.z ) ) );
    }
    m_rigidImpulses.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTDeformableSolver< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTDeformableSolver< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTDeformableSolver< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTDeformableSolver< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
