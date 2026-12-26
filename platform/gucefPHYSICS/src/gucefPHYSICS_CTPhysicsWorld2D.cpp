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

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_CORE_CBINARYWIREREADER_H
#include "gucefCORE_CBinaryWireReader.h"
#define GUCEF_CORE_CBINARYWIREREADER_H
#endif /* GUCEF_CORE_CBINARYWIREREADER_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

#include "gucefPHYSICS_CTPhysicsWorld2D.h"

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

// GUCEF_STRUCT_JUSTIFIED: static 2D math helpers safe for both float and Q32.32 fixed point
struct SWorld2DHelpers
{
    template < typename T >
    static T Clamp( const T& v, const T& lo, const T& hi )
    {
        if ( v < lo ) return lo;
        if ( v > hi ) return hi;
        return v;
    }

    template < typename T >
    static T Cross2D( const MATH::CTVector2D< T >& a, const MATH::CTVector2D< T >& b )
    {
        return a.x * b.y - a.y * b.x;
    }

    template < typename T >
    static MATH::CTVector2D< T > CrossScalarVec( const T& s, const MATH::CTVector2D< T >& v )
    {
        return MATH::CTVector2D< T >( -s * v.y, s * v.x );
    }

    template < typename T >
    static T ClosestPointOnSegmentT( const MATH::CTVector2D< T >& p,
                                     const MATH::CTVector2D< T >& a,
                                     const MATH::CTVector2D< T >& b )
    {
        const T zero = MATH::CTNumericTraits< T >::Zero();
        const T one = MATH::CTNumericTraits< T >::One();
        const MATH::CTVector2D< T > ab = b - a;
        const T lenSq = ab.GetSquaredLength();
        if ( lenSq <= CTPhysicsKindTraits< T >::FromFloat64( 1e-6 ) )
            return zero;
        return Clamp( ( p - a ).Dot( ab ) / lenSq, zero, one );
    }

    template < typename T >
    static T GetEffectiveRadius( const CTPhysicsCollider2D< T >& col )
    {
        if ( PHYSICSSHAPE2D_CIRCLE == col.m_type )
            return col.m_radius;
        if ( PHYSICSSHAPE2D_BOX == col.m_type )
            return col.m_halfExtents.y;
        if ( PHYSICSSHAPE2D_CAPSULE == col.m_type )
            return col.m_radius + col.m_capsuleHalfHeight;
        return col.GetBoundingRadius();
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsWorld2D< T, TPosition >::CTPhysicsWorld2D( void )
    : m_gravity( TMathTraits::Zero(), TKind::FromFloat64( -9.81 ) )
    , m_subSteps( 2U )
    , m_velIters( 6U )
    , m_nextEffectorId( 1U )
{
}

template < typename T, typename TPosition >
CTPhysicsWorld2D< T, TPosition >::~CTPhysicsWorld2D()
{
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::Clear( void )
{
    m_posX.clear();
    m_posY.clear();
    m_angle.clear();
    m_vx.clear();
    m_vy.clear();
    m_omega.clear();
    m_invMass.clear();
    m_invInertia.clear();
    m_forceX.clear();
    m_forceY.clear();
    m_torque.clear();
    m_linDamp.clear();
    m_angDamp.clear();
    m_gravScale.clear();
    m_bodyType.clear();
    m_fixedRot.clear();
    m_alive.clear();
    m_generation.clear();
    m_userIds.clear();
    m_colliders.clear();
    m_joints.clear();
    m_areaEffectors.clear();
    m_prevEffectorOverlaps.clear();
    m_currEffectorOverlaps.clear();
    m_stepContacts.clear();
    m_areaEvents.clear();
    m_nextEffectorId = 1U;
}

template < typename T, typename TPosition >
MATH::CTVector2D< T >
CTPhysicsWorld2D< T, TPosition >::Rotate2D( const TVector2& v, const T& angle )
{
    const T c = TMathTraits::Cos( angle );
    const T s = TMathTraits::Sin( angle );
    return TVector2( v.x * c - v.y * s, v.x * s + v.y * c );
}

template < typename T, typename TPosition >
SPhysicsObjectId
CTPhysicsWorld2D< T, TPosition >::AddBody( const TBodyDesc& desc )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T eps = TKind::FromFloat64( 1e-6 );

    T mass = zero;
    T inertia = zero;
    desc.m_collider.ComputeMassAndInertia( desc.m_collider.m_density, mass, inertia );
    const bool isDynamic = ( PHYSICSBODYTYPE_DYNAMIC == desc.m_bodyType );
    const T invM = ( isDynamic && mass > eps ) ? ( one / mass ) : zero;
    const T invI = ( isDynamic && !desc.m_fixedRotation && inertia > eps ) ? ( one / inertia ) : zero;

    UInt32 idx = static_cast< UInt32 >( m_alive.size() );
    for ( size_t i = 0; i < m_alive.size(); ++i )
    {
        if ( m_alive[ i ] == 0U )
        {
            idx = static_cast< UInt32 >( i );
            break;
        }
    }

    if ( idx == m_alive.size() )
    {
        m_posX.push_back( desc.m_position.x );
        m_posY.push_back( desc.m_position.y );
        m_angle.push_back( desc.m_angle );
        m_vx.push_back( desc.m_linearVelocity.x );
        m_vy.push_back( desc.m_linearVelocity.y );
        m_omega.push_back( desc.m_angularVelocity );
        m_invMass.push_back( invM );
        m_invInertia.push_back( invI );
        m_forceX.push_back( zero );
        m_forceY.push_back( zero );
        m_torque.push_back( zero );
        m_linDamp.push_back( desc.m_linearDamping );
        m_angDamp.push_back( desc.m_angularDamping );
        m_gravScale.push_back( desc.m_gravityScale );
        m_bodyType.push_back( desc.m_bodyType );
        m_fixedRot.push_back( desc.m_fixedRotation ? 1U : 0U );
        m_alive.push_back( 1U );
        m_generation.push_back( 1U );
        m_userIds.push_back( desc.m_userId );
        m_colliders.push_back( desc.m_collider );
    }
    else
    {
        m_posX[ idx ] = desc.m_position.x;
        m_posY[ idx ] = desc.m_position.y;
        m_angle[ idx ] = desc.m_angle;
        m_vx[ idx ] = desc.m_linearVelocity.x;
        m_vy[ idx ] = desc.m_linearVelocity.y;
        m_omega[ idx ] = desc.m_angularVelocity;
        m_invMass[ idx ] = invM;
        m_invInertia[ idx ] = invI;
        m_forceX[ idx ] = zero;
        m_forceY[ idx ] = zero;
        m_torque[ idx ] = zero;
        m_linDamp[ idx ] = desc.m_linearDamping;
        m_angDamp[ idx ] = desc.m_angularDamping;
        m_gravScale[ idx ] = desc.m_gravityScale;
        m_bodyType[ idx ] = desc.m_bodyType;
        m_fixedRot[ idx ] = desc.m_fixedRotation ? 1U : 0U;
        m_alive[ idx ] = 1U;
        ++m_generation[ idx ];
        m_userIds[ idx ] = desc.m_userId;
        m_colliders[ idx ] = desc.m_collider;
    }

    SPhysicsObjectId id;
    id.index = idx;
    id.generation = m_generation[ idx ];
    return id;
}

template < typename T, typename TPosition >
bool
CTPhysicsWorld2D< T, TPosition >::RemoveBody( const SPhysicsObjectId& id )
{
    if ( !IsBodyValid( id ) )
        return false;
    m_alive[ id.index ] = 0U;
    return true;
}

template < typename T, typename TPosition >
bool
CTPhysicsWorld2D< T, TPosition >::IsBodyValid( const SPhysicsObjectId& id ) const
{
    if ( !id.IsValid() || id.index >= m_alive.size() )
        return false;
    return m_alive[ id.index ] != 0U && m_generation[ id.index ] == id.generation;
}

template < typename T, typename TPosition >
SPhysicsObjectId
CTPhysicsWorld2D< T, TPosition >::GetBodyIdAtSlot( UInt32 slotIdx ) const
{
    if ( slotIdx >= m_alive.size() || m_alive[ slotIdx ] == 0U )
        return SPhysicsObjectId::Invalid();
    SPhysicsObjectId id;
    id.index = slotIdx;
    id.generation = m_generation[ slotIdx ];
    return id;
}

template < typename T, typename TPosition >
UInt32
CTPhysicsWorld2D< T, TPosition >::GetBodyCount( void ) const
{
    UInt32 count = 0U;
    for ( size_t i = 0; i < m_alive.size(); ++i )
    {
        if ( m_alive[ i ] != 0U )
            ++count;
    }
    return count;
}

template < typename T, typename TPosition >
MATH::CTVector2D< TPosition >
CTPhysicsWorld2D< T, TPosition >::GetBodyPosition( const SPhysicsObjectId& id ) const
{
    if ( !IsBodyValid( id ) )
        return TPosVector2();
    return TPosVector2( m_posX[ id.index ], m_posY[ id.index ] );
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::SetBodyPosition( const SPhysicsObjectId& id, const TPosVector2& pos )
{
    if ( !IsBodyValid( id ) )
        return;
    m_posX[ id.index ] = pos.x;
    m_posY[ id.index ] = pos.y;
}

template < typename T, typename TPosition >
T
CTPhysicsWorld2D< T, TPosition >::GetBodyAngle( const SPhysicsObjectId& id ) const
{
    if ( !IsBodyValid( id ) )
        return TMathTraits::Zero();
    return m_angle[ id.index ];
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::SetBodyAngle( const SPhysicsObjectId& id, const T& angle )
{
    if ( !IsBodyValid( id ) )
        return;
    m_angle[ id.index ] = angle;
}

template < typename T, typename TPosition >
MATH::CTVector2D< T >
CTPhysicsWorld2D< T, TPosition >::GetBodyLinearVelocity( const SPhysicsObjectId& id ) const
{
    if ( !IsBodyValid( id ) )
        return TVector2();
    return TVector2( m_vx[ id.index ], m_vy[ id.index ] );
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::SetBodyLinearVelocity( const SPhysicsObjectId& id, const TVector2& v )
{
    if ( !IsBodyValid( id ) )
        return;
    m_vx[ id.index ] = v.x;
    m_vy[ id.index ] = v.y;
}

template < typename T, typename TPosition >
T
CTPhysicsWorld2D< T, TPosition >::GetBodyAngularVelocity( const SPhysicsObjectId& id ) const
{
    if ( !IsBodyValid( id ) )
        return TMathTraits::Zero();
    return m_omega[ id.index ];
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::SetBodyAngularVelocity( const SPhysicsObjectId& id, const T& w )
{
    if ( !IsBodyValid( id ) )
        return;
    m_omega[ id.index ] = w;
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::AddBodyForce( const SPhysicsObjectId& id, const TVector2& f )
{
    if ( !IsBodyValid( id ) )
        return;
    m_forceX[ id.index ] += f.x;
    m_forceY[ id.index ] += f.y;
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::AddBodyTorque( const SPhysicsObjectId& id, const T& tau )
{
    if ( !IsBodyValid( id ) )
        return;
    m_torque[ id.index ] += tau;
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::AddBodyImpulse( const SPhysicsObjectId& id, const TVector2& imp )
{
    if ( !IsBodyValid( id ) )
        return;
    m_vx[ id.index ] += imp.x * m_invMass[ id.index ];
    m_vy[ id.index ] += imp.y * m_invMass[ id.index ];
}

template < typename T, typename TPosition >
SPhysicsObjectId
CTPhysicsWorld2D< T, TPosition >::AddJoint( const TJointDesc& desc )
{
    SJointRecord2D rec;
    rec.desc = desc;
    rec.generation = 1U;
    rec.alive = true;
    rec.refAngle = ( IsBodyValid( desc.m_bodyB ) ? m_angle[ desc.m_bodyB.index ] : TMathTraits::Zero() )
                 - ( IsBodyValid( desc.m_bodyA ) ? m_angle[ desc.m_bodyA.index ] : TMathTraits::Zero() );
    const UInt32 idx = static_cast< UInt32 >( m_joints.size() );
    m_joints.push_back( rec );
    SPhysicsObjectId id;
    id.index = idx;
    id.generation = 1U;
    return id;
}

template < typename T, typename TPosition >
bool
CTPhysicsWorld2D< T, TPosition >::RemoveJoint( const SPhysicsObjectId& id )
{
    if ( !id.IsValid() || id.index >= m_joints.size() || !m_joints[ id.index ].alive )
        return false;
    m_joints[ id.index ].alive = false;
    return true;
}

template < typename T, typename TPosition >
UInt32
CTPhysicsWorld2D< T, TPosition >::GetJointCount( void ) const
{
    UInt32 count = 0U;
    for ( size_t i = 0; i < m_joints.size(); ++i )
    {
        if ( m_joints[ i ].alive )
            ++count;
    }
    return count;
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::SetJointTarget( const SPhysicsObjectId& id, const TVector2& targetPos )
{
    if ( id.IsValid() && id.index < m_joints.size() && m_joints[ id.index ].alive )
        m_joints[ id.index ].desc.m_targetPos = targetPos;
}

template < typename T, typename TPosition >
UInt32
CTPhysicsWorld2D< T, TPosition >::AddAreaEffector( const TAreaEffector& eff )
{
    TAreaEffector copy = eff;
    copy.m_effectorId = m_nextEffectorId++;
    m_areaEffectors.push_back( copy );
    return copy.m_effectorId;
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::ClearAreaEffectors( void )
{
    m_areaEffectors.clear();
    m_prevEffectorOverlaps.clear();
    m_currEffectorOverlaps.clear();
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::SolveShapeVsSegment( UInt32 idxDyn,
                                                       UInt32 idxStat,
                                                       const TVector2& p0,
                                                       const TVector2& p1,
                                                       bool useGhosts,
                                                       const TVector2& ghostPrev,
                                                       const TVector2& ghostNext,
                                                       bool isOneWay,
                                                       const TVector2& oneWayNormal,
                                                       bool isSensor,
                                                       const T& fric,
                                                       const T& rest,
                                                       GUCEF::vector< SManifold2D >& outManifolds )
{
    if ( isSensor )
        return;
    const T zero = TMathTraits::Zero();
    const T eps = TKind::FromFloat64( 1e-5 );
    const TVector2 pos( static_cast< T >( m_posX[ idxDyn ] ), static_cast< T >( m_posY[ idxDyn ] ) );
    const T rad = SWorld2DHelpers::GetEffectiveRadius( m_colliders[ idxDyn ] );

    const T t = SWorld2DHelpers::ClosestPointOnSegmentT( pos, p0, p1 );
    const TVector2 closest = p0 + ( p1 - p0 ) * t;
    const TVector2 diff = pos - closest;
    const T dSq = diff.GetSquaredLength();
    if ( dSq >= rad * rad )
        return;

    const TVector2 edge = p1 - p0;
    const T edgeLen = edge.GetLength();
    TVector2 edgeNormal( zero, TMathTraits::One() );
    if ( edgeLen > eps )
        edgeNormal = TVector2( -edge.y / edgeLen, edge.x / edgeLen );

    TVector2 normal = edgeNormal;
    const T dist = TMathTraits::Sqrt( dSq );
    if ( dist > eps )
    {
        normal = diff / dist;
        /* Ghost vertex active-edge clamping eliminates bumps when sliding across chain seams */
        if ( useGhosts )
        {
            const T sideDot = normal.Dot( edgeNormal );
            if ( sideDot > zero )
                normal = edgeNormal;
            (void) ghostPrev;
            (void) ghostNext;
        }
    }

    if ( isOneWay )
    {
        const T relVn = ( TVector2( m_vx[ idxDyn ], m_vy[ idxDyn ] ) ).Dot( oneWayNormal );
        const T sideDist = ( pos - p0 ).Dot( oneWayNormal );
        /* Allow upward pass-through; keep contact only when approaching from front side */
        if ( relVn > TKind::FromFloat64( 0.05 ) || sideDist < zero )
            return;
        if ( normal.Dot( oneWayNormal ) < zero )
            normal = oneWayNormal;
    }

    SManifold2D m;
    m.idxA = idxStat;
    m.idxB = idxDyn;
    m.normal = normal;
    m.point = closest;
    m.penetration = rad - dist;
    m.friction = fric;
    m.restitution = rest;
    outManifolds.push_back( m );
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::SolvePairContacts( UInt32 idxA, UInt32 idxB, const T&, GUCEF::vector< SManifold2D >& outManifolds )
{
    const TCollider2D& cA = m_colliders[ idxA ];
    const TCollider2D& cB = m_colliders[ idxB ];
    if ( ( cA.m_layerMask & cB.m_layerMask ) == 0ULL )
        return;
    if ( ( cA.m_flags & PHYSICSCOLLIDER2D_SENSOR ) != 0U || ( cB.m_flags & PHYSICSCOLLIDER2D_SENSOR ) != 0U )
        return;

    const T zero = TMathTraits::Zero();
    const T eps = TKind::FromFloat64( 1e-5 );
    const T fric = TMathTraits::Sqrt( cA.m_friction * cB.m_friction );
    const T rest = ( cA.m_restitution > cB.m_restitution ) ? cA.m_restitution : cB.m_restitution;

    /* Handle chain/segment colliders symmetrically */
    if ( PHYSICSSHAPE2D_SEGMENT == cA.m_type || PHYSICSSHAPE2D_CHAIN == cA.m_type ||
         PHYSICSSHAPE2D_SEGMENT == cB.m_type || PHYSICSSHAPE2D_CHAIN == cB.m_type )
    {
        UInt32 idxSeg = idxA;
        UInt32 idxDyn = idxB;
        if ( PHYSICSSHAPE2D_SEGMENT != cA.m_type && PHYSICSSHAPE2D_CHAIN != cA.m_type )
        {
            idxSeg = idxB;
            idxDyn = idxA;
        }
        const TCollider2D& segCol = m_colliders[ idxSeg ];
        const TVector2 segPos( static_cast< T >( m_posX[ idxSeg ] ), static_cast< T >( m_posY[ idxSeg ] ) );
        const bool isOneWay = ( ( segCol.m_flags & PHYSICSCOLLIDER2D_ONE_WAY ) != 0U );
        const TVector2 oneWayN = Rotate2D( segCol.m_oneWayNormal, m_angle[ idxSeg ] ).Normalized();

        if ( PHYSICSSHAPE2D_SEGMENT == segCol.m_type )
        {
            const TVector2 p0 = segPos + Rotate2D( segCol.m_p0, m_angle[ idxSeg ] );
            const TVector2 p1 = segPos + Rotate2D( segCol.m_p1, m_angle[ idxSeg ] );
            const TVector2 gp = segPos + Rotate2D( segCol.m_ghostPrev, m_angle[ idxSeg ] );
            const TVector2 gn = segPos + Rotate2D( segCol.m_ghostNext, m_angle[ idxSeg ] );
            SolveShapeVsSegment( idxDyn, idxSeg, p0, p1,
                                 ( segCol.m_flags & PHYSICSCOLLIDER2D_USE_GHOST_VERTICES ) != 0U,
                                 gp, gn, isOneWay, oneWayN, false, fric, rest, outManifolds );
        }
        else if ( segCol.m_chainVertices.size() >= 2U )
        {
            const size_t nv = segCol.m_chainVertices.size();
            const size_t edgeCount = segCol.m_chainClosed ? nv : ( nv - 1U );
            for ( size_t e = 0; e < edgeCount; ++e )
            {
                const TVector2 p0 = segPos + Rotate2D( segCol.m_chainVertices[ e ], m_angle[ idxSeg ] );
                const TVector2 p1 = segPos + Rotate2D( segCol.m_chainVertices[ ( e + 1U ) % nv ], m_angle[ idxSeg ] );
                const TVector2 gp = segPos + Rotate2D( segCol.m_chainVertices[ ( e + nv - 1U ) % nv ], m_angle[ idxSeg ] );
                const TVector2 gn = segPos + Rotate2D( segCol.m_chainVertices[ ( e + 2U ) % nv ], m_angle[ idxSeg ] );
                SolveShapeVsSegment( idxDyn, idxSeg, p0, p1, true, gp, gn, isOneWay, oneWayN, false, fric, rest, outManifolds );
            }
        }
        return;
    }

    const TVector2 pA( static_cast< T >( m_posX[ idxA ] ), static_cast< T >( m_posY[ idxA ] ) );
    const TVector2 pB( static_cast< T >( m_posX[ idxB ] ), static_cast< T >( m_posY[ idxB ] ) );

    /* Circle vs Box/OBB exact closest point */
    if ( ( PHYSICSSHAPE2D_CIRCLE == cA.m_type && PHYSICSSHAPE2D_BOX == cB.m_type ) ||
         ( PHYSICSSHAPE2D_BOX == cA.m_type && PHYSICSSHAPE2D_CIRCLE == cB.m_type ) )
    {
        const bool aIsCircle = ( PHYSICSSHAPE2D_CIRCLE == cA.m_type );
        const UInt32 ci = aIsCircle ? idxA : idxB;
        const UInt32 bi = aIsCircle ? idxB : idxA;
        const TVector2 pc( static_cast< T >( m_posX[ ci ] ), static_cast< T >( m_posY[ ci ] ) );
        const TVector2 pb( static_cast< T >( m_posX[ bi ] ), static_cast< T >( m_posY[ bi ] ) );
        const TVector2 local = Rotate2D( pc - pb, -m_angle[ bi ] );
        const TVector2 he = m_colliders[ bi ].m_halfExtents;
        const TVector2 clamped( SWorld2DHelpers::Clamp( local.x, -he.x, he.x ),
                                SWorld2DHelpers::Clamp( local.y, -he.y, he.y ) );
        const TVector2 diffLocal = local - clamped;
        const T rad = m_colliders[ ci ].m_radius;
        const T dSq = diffLocal.GetSquaredLength();
        if ( dSq < rad * rad )
        {
            const T d = TMathTraits::Sqrt( dSq );
            TVector2 nLocal( zero, TMathTraits::One() );
            if ( d > eps )
                nLocal = diffLocal / d;
            SManifold2D m;
            m.idxA = bi;
            m.idxB = ci;
            m.normal = Rotate2D( nLocal, m_angle[ bi ] );
            m.point = pb + Rotate2D( clamped, m_angle[ bi ] );
            m.penetration = rad - d;
            m.friction = fric;
            m.restitution = rest;
            if ( ( ( m_colliders[ bi ].m_flags & PHYSICSCOLLIDER2D_ONE_WAY ) != 0U ) )
            {
                const TVector2 owN = Rotate2D( m_colliders[ bi ].m_oneWayNormal, m_angle[ bi ] ).Normalized();
                const T relVn = ( TVector2( m_vx[ ci ], m_vy[ ci ] ) - TVector2( m_vx[ bi ], m_vy[ bi ] ) ).Dot( owN );
                if ( relVn > TKind::FromFloat64( 0.05 ) || ( pc - pb ).Dot( owN ) < zero )
                    return;
            }
            outManifolds.push_back( m );
        }
        return;
    }

    /* Bounding-circle / general shape overlap (handles circle-circle, capsule, polygon, box-box) */
    const T rA = SWorld2DHelpers::GetEffectiveRadius( cA );
    const T rB = SWorld2DHelpers::GetEffectiveRadius( cB );
    const TVector2 diff = pB - pA;
    const T rSum = rA + rB;
    const T dSq = diff.GetSquaredLength();
    if ( dSq < rSum * rSum )
    {
        const T d = TMathTraits::Sqrt( dSq );
        TVector2 n( zero, TMathTraits::One() );
        if ( d > eps )
            n = diff / d;
        SManifold2D m;
        m.idxA = idxA;
        m.idxB = idxB;
        m.normal = n;
        m.point = pA + n * rA;
        m.penetration = rSum - d;
        m.friction = fric;
        m.restitution = rest;
        outManifolds.push_back( m );
    }
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::ApplyManifoldImpulse( const SManifold2D& m, const T& h )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T eps = TKind::FromFloat64( 1e-6 );
    const T wA = m_invMass[ m.idxA ];
    const T wB = m_invMass[ m.idxB ];
    const T wSum = wA + wB;
    if ( wSum <= zero )
        return;

    const TVector2 rA = m.point - TVector2( static_cast< T >( m_posX[ m.idxA ] ), static_cast< T >( m_posY[ m.idxA ] ) );
    const TVector2 rB = m.point - TVector2( static_cast< T >( m_posX[ m.idxB ] ), static_cast< T >( m_posY[ m.idxB ] ) );

    const TVector2 vA = TVector2( m_vx[ m.idxA ], m_vy[ m.idxA ] ) + SWorld2DHelpers::CrossScalarVec( m_omega[ m.idxA ], rA );
    const TVector2 vB = TVector2( m_vx[ m.idxB ], m_vy[ m.idxB ] ) + SWorld2DHelpers::CrossScalarVec( m_omega[ m.idxB ], rB );
    const TVector2 rv = vB - vA;

    const T vn = rv.Dot( m.normal );
    const T bias = ( m.penetration > TKind::FromFloat64( 0.005 ) )
                 ? ( ( m.penetration - TKind::FromFloat64( 0.005 ) ) * TKind::FromFloat64( 0.25 ) / h )
                 : zero;
    const T rACrossN = SWorld2DHelpers::Cross2D( rA, m.normal );
    const T rBCrossN = SWorld2DHelpers::Cross2D( rB, m.normal );
    const T kNormal = wSum + m_invInertia[ m.idxA ] * rACrossN * rACrossN + m_invInertia[ m.idxB ] * rBCrossN * rBCrossN;
    if ( kNormal <= eps )
        return;

    T jN = ( -( one + m.restitution ) * vn + bias ) / kNormal;
    if ( jN < zero )
        jN = zero;
    const TVector2 impN = m.normal * jN;
    m_vx[ m.idxA ] -= impN.x * wA;
    m_vy[ m.idxA ] -= impN.y * wA;
    m_omega[ m.idxA ] -= m_invInertia[ m.idxA ] * SWorld2DHelpers::Cross2D( rA, impN );
    m_vx[ m.idxB ] += impN.x * wB;
    m_vy[ m.idxB ] += impN.y * wB;
    m_omega[ m.idxB ] += m_invInertia[ m.idxB ] * SWorld2DHelpers::Cross2D( rB, impN );

    /* Coulomb friction impulse */
    const TVector2 tangent( -m.normal.y, m.normal.x );
    const T vt = rv.Dot( tangent );
    const T rACrossT = SWorld2DHelpers::Cross2D( rA, tangent );
    const T rBCrossT = SWorld2DHelpers::Cross2D( rB, tangent );
    const T kTan = wSum + m_invInertia[ m.idxA ] * rACrossT * rACrossT + m_invInertia[ m.idxB ] * rBCrossT * rBCrossT;
    T jT = zero;
    if ( kTan > eps )
    {
        jT = -vt / kTan;
        const T maxF = m.friction * jN;
        jT = SWorld2DHelpers::Clamp( jT, -maxF, maxF );
        const TVector2 impT = tangent * jT;
        m_vx[ m.idxA ] -= impT.x * wA;
        m_vy[ m.idxA ] -= impT.y * wA;
        m_omega[ m.idxA ] -= m_invInertia[ m.idxA ] * SWorld2DHelpers::Cross2D( rA, impT );
        m_vx[ m.idxB ] += impT.x * wB;
        m_vy[ m.idxB ] += impT.y * wB;
        m_omega[ m.idxB ] += m_invInertia[ m.idxB ] * SWorld2DHelpers::Cross2D( rB, impT );
    }

    TContactRecord rec;
    rec.m_bodyA = GetBodyIdAtSlot( m.idxA );
    rec.m_bodyB = GetBodyIdAtSlot( m.idxB );
    rec.m_point = m.point;
    rec.m_normal = m.normal;
    rec.m_normalImpulse = jN;
    rec.m_tangentImpulse = jT;
    m_stepContacts.push_back( rec );
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::SolveJoint( const SJointRecord2D& j, const T& h )
{
    if ( !j.alive )
        return;
    const T zero = TMathTraits::Zero();
    const T eps = TKind::FromFloat64( 1e-5 );
    const TJointDesc& d = j.desc;
    if ( !IsBodyValid( d.m_bodyA ) )
        return;
    const UInt32 iA = d.m_bodyA.index;

    if ( PHYSICSJOINT2D_TARGET == d.m_type )
    {
        const T wA = m_invMass[ iA ];
        if ( wA <= zero ) return;
        const TVector2 pA( static_cast< T >( m_posX[ iA ] ), static_cast< T >( m_posY[ iA ] ) );
        const TVector2 err = d.m_targetPos - pA;
        const TVector2 targetV = err * TKind::FromFloat64( 0.35 ) / h;
        TVector2 dv = targetV - TVector2( m_vx[ iA ], m_vy[ iA ] );
        const T maxDv = d.m_maxMotorForce * wA * h;
        const T dvLen = dv.GetLength();
        if ( maxDv > zero && dvLen > maxDv && dvLen > eps )
            dv = dv * ( maxDv / dvLen );
        m_vx[ iA ] += dv.x;
        m_vy[ iA ] += dv.y;
        return;
    }

    if ( !IsBodyValid( d.m_bodyB ) )
        return;
    const UInt32 iB = d.m_bodyB.index;
    const T wA = m_invMass[ iA ];
    const T wB = m_invMass[ iB ];
    const T wSum = wA + wB;
    if ( wSum <= zero && m_invInertia[ iA ] + m_invInertia[ iB ] <= zero )
        return;

    const TVector2 rA = Rotate2D( d.m_localAnchorA, m_angle[ iA ] );
    const TVector2 rB = Rotate2D( d.m_localAnchorB, m_angle[ iB ] );
    const TVector2 wPosA = TVector2( static_cast< T >( m_posX[ iA ] ), static_cast< T >( m_posY[ iA ] ) ) + rA;
    const TVector2 wPosB = TVector2( static_cast< T >( m_posX[ iB ] ), static_cast< T >( m_posY[ iB ] ) ) + rB;

    if ( PHYSICSJOINT2D_DISTANCE == d.m_type || PHYSICSJOINT2D_WHEEL == d.m_type )
    {
        const TVector2 delta = wPosB - wPosA;
        const T dist = delta.GetLength();
        if ( dist <= eps ) return;
        const TVector2 n = delta / dist;
        const T err = dist - d.m_restLength;
        const T relVn = ( TVector2( m_vx[ iB ], m_vy[ iB ] ) - TVector2( m_vx[ iA ], m_vy[ iA ] ) ).Dot( n );
        const T bias = err * TKind::FromFloat64( 0.25 ) / h;
        const T imp = -( relVn + bias ) / wSum;
        m_vx[ iA ] -= n.x * ( imp * wA ); m_vy[ iA ] -= n.y * ( imp * wA );
        m_vx[ iB ] += n.x * ( imp * wB ); m_vy[ iB ] += n.y * ( imp * wB );
    }
    else if ( PHYSICSJOINT2D_REVOLUTE == d.m_type || PHYSICSJOINT2D_FIXED == d.m_type || PHYSICSJOINT2D_MOTOR == d.m_type )
    {
        const TVector2 err = wPosB - wPosA;
        const TVector2 rv = TVector2( m_vx[ iB ], m_vy[ iB ] ) - TVector2( m_vx[ iA ], m_vy[ iA ] );
        if ( wSum > eps )
        {
            const TVector2 imp = ( -( rv + err * TKind::FromFloat64( 0.3 ) / h ) ) / wSum;
            m_vx[ iA ] -= imp.x * wA; m_vy[ iA ] -= imp.y * wA;
            m_vx[ iB ] += imp.x * wB; m_vy[ iB ] += imp.y * wB;
        }
        const T wiSum = m_invInertia[ iA ] + m_invInertia[ iB ];
        if ( PHYSICSJOINT2D_FIXED == d.m_type && wiSum > eps )
        {
            const T angErr = ( m_angle[ iB ] - m_angle[ iA ] ) - j.refAngle;
            const T angImp = -( ( m_omega[ iB ] - m_omega[ iA ] ) + angErr * TKind::FromFloat64( 0.3 ) / h ) / wiSum;
            m_omega[ iA ] -= angImp * m_invInertia[ iA ];
            m_omega[ iB ] += angImp * m_invInertia[ iB ];
        }
        else if ( ( PHYSICSJOINT2D_REVOLUTE == d.m_type || PHYSICSJOINT2D_MOTOR == d.m_type ) && d.m_enableMotor && wiSum > eps )
        {
            const T relW = m_omega[ iB ] - m_omega[ iA ];
            T angImp = ( d.m_motorSpeed - relW ) / wiSum;
            const T maxImp = d.m_maxMotorForce * h;
            angImp = SWorld2DHelpers::Clamp( angImp, -maxImp, maxImp );
            m_omega[ iA ] -= angImp * m_invInertia[ iA ];
            m_omega[ iB ] += angImp * m_invInertia[ iB ];
        }
    }
    else if ( PHYSICSJOINT2D_PRISMATIC == d.m_type )
    {
        const TVector2 axis = Rotate2D( d.m_localAxisA, m_angle[ iA ] ).Normalized();
        const TVector2 perp( -axis.y, axis.x );
        const TVector2 err = wPosB - wPosA;
        const TVector2 rv = TVector2( m_vx[ iB ], m_vy[ iB ] ) - TVector2( m_vx[ iA ], m_vy[ iA ] );
        if ( wSum > eps )
        {
            const T pErr = err.Dot( perp );
            const T pImp = -( rv.Dot( perp ) + pErr * TKind::FromFloat64( 0.3 ) / h ) / wSum;
            m_vx[ iA ] -= perp.x * ( pImp * wA ); m_vy[ iA ] -= perp.y * ( pImp * wA );
            m_vx[ iB ] += perp.x * ( pImp * wB ); m_vy[ iB ] += perp.y * ( pImp * wB );
            if ( d.m_enableMotor )
            {
                T mImp = ( d.m_motorSpeed - rv.Dot( axis ) ) / wSum;
                const T maxImp = d.m_maxMotorForce * h;
                mImp = SWorld2DHelpers::Clamp( mImp, -maxImp, maxImp );
                m_vx[ iA ] -= axis.x * ( mImp * wA ); m_vy[ iA ] -= axis.y * ( mImp * wA );
                m_vx[ iB ] += axis.x * ( mImp * wB ); m_vy[ iB ] += axis.y * ( mImp * wB );
            }
        }
    }
    else if ( PHYSICSJOINT2D_GEAR == d.m_type )
    {
        const T wiSum = m_invInertia[ iA ] + m_invInertia[ iB ] * d.m_ratio * d.m_ratio;
        if ( wiSum > eps )
        {
            const T cDot = m_omega[ iA ] + d.m_ratio * m_omega[ iB ];
            const T lam = -cDot / wiSum;
            m_omega[ iA ] += m_invInertia[ iA ] * lam;
            m_omega[ iB ] += m_invInertia[ iB ] * d.m_ratio * lam;
        }
    }
    else if ( PHYSICSJOINT2D_PULLEY == d.m_type )
    {
        const TVector2 uA = wPosA - d.m_groundAnchorA;
        const TVector2 uB = wPosB - d.m_groundAnchorB;
        const T lenA = uA.GetLength();
        const T lenB = uB.GetLength();
        const T totalLen = lenA + d.m_ratio * lenB;
        if ( totalLen > d.m_maxLength && lenA > eps && lenB > eps )
        {
            const TVector2 nA = uA / lenA;
            const TVector2 nB = uB / lenB;
            const T kEff = wA + d.m_ratio * d.m_ratio * wB;
            if ( kEff > eps )
            {
                const T cDot = nA.Dot( TVector2( m_vx[ iA ], m_vy[ iA ] ) ) + d.m_ratio * nB.Dot( TVector2( m_vx[ iB ], m_vy[ iB ] ) );
                const T bias = ( totalLen - d.m_maxLength ) * TKind::FromFloat64( 0.25 ) / h;
                const T lam = -( cDot + bias ) / kEff;
                m_vx[ iA ] += nA.x * ( wA * lam ); m_vy[ iA ] += nA.y * ( wA * lam );
                m_vx[ iB ] += nB.x * ( wB * d.m_ratio * lam ); m_vy[ iB ] += nB.y * ( wB * d.m_ratio * lam );
            }
        }
    }
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::Step( const T& dt )
{
    if ( dt <= TMathTraits::Zero() )
        return;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T eps = TKind::FromFloat64( 1e-5 );
    const T h = dt / TMathTraits::FromInt32( static_cast< Int32 >( m_subSteps ) );
    const size_t nBodies = m_alive.size();

    m_stepContacts.clear();
    m_areaEvents.clear();
    m_currEffectorOverlaps.clear();

    /* Track area effector overlaps & enter/exit events once per step */
    for ( size_t e = 0; e < m_areaEffectors.size(); ++e )
    {
        const TAreaEffector& eff = m_areaEffectors[ e ];
        if ( !eff.m_enabled )
            continue;
        for ( size_t i = 0; i < nBodies; ++i )
        {
            if ( m_alive[ i ] == 0U || m_invMass[ i ] <= zero )
                continue;
            if ( ( eff.m_layerMask & m_colliders[ i ].m_layerMask ) == 0ULL )
                continue;
            if ( eff.ContainsPoint( TPosVector2( m_posX[ i ], m_posY[ i ] ) ) )
            {
                const UInt64 key = ( static_cast< UInt64 >( eff.m_effectorId ) << 32 ) | static_cast< UInt64 >( i );
                m_currEffectorOverlaps.push_back( key );
            }
        }
    }
    std::sort( m_currEffectorOverlaps.begin(), m_currEffectorOverlaps.end() );

    for ( size_t i = 0; i < m_currEffectorOverlaps.size(); ++i )
    {
        if ( !std::binary_search( m_prevEffectorOverlaps.begin(), m_prevEffectorOverlaps.end(), m_currEffectorOverlaps[ i ] ) )
        {
            SPhysicsAreaEvent2DRecord ev;
            ev.m_effectorId = static_cast< UInt32 >( m_currEffectorOverlaps[ i ] >> 32 );
            ev.m_bodyId = GetBodyIdAtSlot( static_cast< UInt32 >( m_currEffectorOverlaps[ i ] & 0xFFFFFFFFULL ) );
            ev.m_eventType = PHYSICSAREA_ENTER;
            m_areaEvents.push_back( ev );
        }
    }
    for ( size_t i = 0; i < m_prevEffectorOverlaps.size(); ++i )
    {
        if ( !std::binary_search( m_currEffectorOverlaps.begin(), m_currEffectorOverlaps.end(), m_prevEffectorOverlaps[ i ] ) )
        {
            SPhysicsAreaEvent2DRecord ev;
            ev.m_effectorId = static_cast< UInt32 >( m_prevEffectorOverlaps[ i ] >> 32 );
            ev.m_bodyId = GetBodyIdAtSlot( static_cast< UInt32 >( m_prevEffectorOverlaps[ i ] & 0xFFFFFFFFULL ) );
            ev.m_eventType = PHYSICSAREA_EXIT;
            m_areaEvents.push_back( ev );
        }
    }
    m_prevEffectorOverlaps = m_currEffectorOverlaps;

    for ( UInt32 s = 0U; s < m_subSteps; ++s )
    {
        /* 1. Area effectors + velocity integration */
        for ( size_t i = 0; i < nBodies; ++i )
        {
            if ( m_alive[ i ] == 0U || m_invMass[ i ] <= zero )
                continue;
            TVector2 grav = m_gravity * m_gravScale[ i ];
            T linDamp = m_linDamp[ i ];
            T angDamp = m_angDamp[ i ];
            TVector2 extraForce( m_forceX[ i ], m_forceY[ i ] );

            for ( size_t e = 0; e < m_areaEffectors.size(); ++e )
            {
                const TAreaEffector& eff = m_areaEffectors[ e ];
                if ( !eff.m_enabled || ( eff.m_layerMask & m_colliders[ i ].m_layerMask ) == 0ULL )
                    continue;
                if ( !eff.ContainsPoint( TPosVector2( m_posX[ i ], m_posY[ i ] ) ) )
                    continue;
                if ( ( eff.m_channels & PHYSICSEFFECTOR2D_GRAVITY_OVERRIDE ) != 0U )
                    grav = eff.m_gravityOverride;
                if ( ( eff.m_channels & PHYSICSEFFECTOR2D_DAMPING_OVERRIDE ) != 0U )
                {
                    linDamp = eff.m_linearDampingOverride;
                    angDamp = eff.m_angularDampingOverride;
                }
                if ( ( eff.m_channels & PHYSICSEFFECTOR2D_WIND_CONVEYOR ) != 0U )
                    extraForce += ( eff.m_windVelocity - TVector2( m_vx[ i ], m_vy[ i ] ) ) * TMathTraits::FromInt32( 2 );
                if ( ( eff.m_channels & PHYSICSEFFECTOR2D_POINT_ATTRACTOR ) != 0U )
                {
                    const TVector2 toC( static_cast< T >( eff.m_center.x - m_posX[ i ] ),
                                        static_cast< T >( eff.m_center.y - m_posY[ i ] ) );
                    const T d = toC.GetLength();
                    if ( d > eps )
                        extraForce += ( toC / d ) * eff.m_attractorStrength;
                }
                if ( ( eff.m_channels & PHYSICSEFFECTOR2D_BUOYANCY ) != 0U )
                {
                    const T bodyY = static_cast< T >( m_posY[ i ] );
                    const T rad = SWorld2DHelpers::GetEffectiveRadius( m_colliders[ i ] );
                    const T depth = eff.m_surfaceY - ( bodyY - rad );
                    if ( depth > zero )
                    {
                        const T subFrac = SWorld2DHelpers::Clamp( depth / ( rad * TMathTraits::FromInt32( 2 ) > eps ? rad * TMathTraits::FromInt32( 2 ) : one ), zero, one );
                        const T mass = one / m_invMass[ i ];
                        const T buoyUp = eff.m_fluidDensity * subFrac * mass * ( -m_gravity.y > zero ? -m_gravity.y : TKind::FromFloat64( 9.81 ) );
                        extraForce.y += buoyUp;
                        extraForce += ( eff.m_flowVelocity - TVector2( m_vx[ i ], m_vy[ i ] ) ) * ( eff.m_linearDrag * subFrac );
                        m_omega[ i ] *= SWorld2DHelpers::Clamp( one - eff.m_angularDrag * subFrac * h, zero, one );
                    }
                }
            }

            m_vx[ i ] += ( grav.x + extraForce.x * m_invMass[ i ] ) * h;
            m_vy[ i ] += ( grav.y + extraForce.y * m_invMass[ i ] ) * h;
            m_omega[ i ] += m_torque[ i ] * m_invInertia[ i ] * h;

            const T ld = SWorld2DHelpers::Clamp( one - linDamp * h, zero, one );
            const T ad = SWorld2DHelpers::Clamp( one - angDamp * h, zero, one );
            m_vx[ i ] *= ld;
            m_vy[ i ] *= ld;
            m_omega[ i ] *= ad;
        }

        /* 2. Narrowphase */
        GUCEF::vector< SManifold2D > manifolds;
        for ( size_t i = 0; i < nBodies; ++i )
        {
            if ( m_alive[ i ] == 0U )
                continue;
            for ( size_t j = i + 1; j < nBodies; ++j )
            {
                if ( m_alive[ j ] == 0U )
                    continue;
                if ( m_invMass[ i ] <= zero && m_invMass[ j ] <= zero )
                    continue;
                SolvePairContacts( static_cast< UInt32 >( i ), static_cast< UInt32 >( j ), h, manifolds );
            }
        }

        /* 3. Velocity solver (contacts + joints) */
        for ( UInt32 iter = 0U; iter < m_velIters; ++iter )
        {
            for ( size_t m = 0; m < manifolds.size(); ++m )
                ApplyManifoldImpulse( manifolds[ m ], h );
            for ( size_t j = 0; j < m_joints.size(); ++j )
                SolveJoint( m_joints[ j ], h );
        }

        /* 4. Position integration */
        for ( size_t i = 0; i < nBodies; ++i )
        {
            if ( m_alive[ i ] == 0U || m_invMass[ i ] <= zero )
                continue;
            m_posX[ i ] += static_cast< TPosition >( m_vx[ i ] * h );
            m_posY[ i ] += static_cast< TPosition >( m_vy[ i ] * h );
            m_angle[ i ] += m_omega[ i ] * h;
        }
    }

    for ( size_t i = 0; i < nBodies; ++i )
    {
        m_forceX[ i ] = zero;
        m_forceY[ i ] = zero;
        m_torque[ i ] = zero;
    }
}

template < typename T, typename TPosition >
bool
CTPhysicsWorld2D< T, TPosition >::RayCast( const TPosVector2& origin,
                                           const TVector2& dir,
                                           const T& maxDist,
                                           TRayHit& outHit,
                                           UInt64 layerMask ) const
{
    outHit = TRayHit();
    const T zero = TMathTraits::Zero();
    const T eps = TKind::FromFloat64( 1e-6 );
    const T dLen = dir.GetLength();
    if ( dLen <= eps )
        return false;
    const TVector2 dNorm = dir / dLen;

    T bestDist = maxDist;
    bool found = false;
    for ( size_t i = 0; i < m_alive.size(); ++i )
    {
        if ( m_alive[ i ] == 0U || ( m_colliders[ i ].m_layerMask & layerMask ) == 0ULL )
            continue;
        const TVector2 c( static_cast< T >( m_posX[ i ] - origin.x ),
                          static_cast< T >( m_posY[ i ] - origin.y ) );
        const T rad = SWorld2DHelpers::GetEffectiveRadius( m_colliders[ i ] );
        const T proj = c.Dot( dNorm );
        if ( proj < zero )
            continue;
        const T perpSq = c.GetSquaredLength() - proj * proj;
        const T rSq = rad * rad;
        if ( perpSq > rSq )
            continue;
        T hitT = proj - TMathTraits::Sqrt( rSq - perpSq );
        if ( hitT < zero )
            hitT = zero;
        if ( hitT < bestDist )
        {
            bestDist = hitT;
            found = true;
            outHit.m_hit = true;
            outHit.m_bodyId = GetBodyIdAtSlot( static_cast< UInt32 >( i ) );
            outHit.m_distance = hitT;
            outHit.m_point = TPosVector2( origin.x + static_cast< TPosition >( dNorm.x * hitT ),
                                          origin.y + static_cast< TPosition >( dNorm.y * hitT ) );
            const TVector2 n = TVector2( dNorm.x * hitT - c.x, dNorm.y * hitT - c.y );
            const T nl = n.GetLength();
            outHit.m_normal = ( nl > eps ) ? ( n / nl ) : -dNorm;
        }
    }
    return found;
}

template < typename T, typename TPosition >
void
CTPhysicsWorld2D< T, TPosition >::OverlapCircle( const TPosVector2& center,
                                                 const T& radius,
                                                 GUCEF::vector< SPhysicsObjectId >& outBodies,
                                                 UInt64 layerMask ) const
{
    outBodies.clear();
    for ( size_t i = 0; i < m_alive.size(); ++i )
    {
        if ( m_alive[ i ] == 0U || ( m_colliders[ i ].m_layerMask & layerMask ) == 0ULL )
            continue;
        const T dx = static_cast< T >( m_posX[ i ] - center.x );
        const T dy = static_cast< T >( m_posY[ i ] - center.y );
        const T rSum = radius + SWorld2DHelpers::GetEffectiveRadius( m_colliders[ i ] );
        if ( dx * dx + dy * dy <= rSum * rSum )
            outBodies.push_back( GetBodyIdAtSlot( static_cast< UInt32 >( i ) ) );
    }
}

template < typename T, typename TPosition >
bool
CTPhysicsWorld2D< T, TPosition >::WriteState( CORE::CDynamicBuffer& out ) const
{
    out.Clear( true );
    CORE::CBinaryWireWriter writer( out );
    const UInt32 n = static_cast< UInt32 >( m_alive.size() );
    writer.WriteFixed32( 0x32445750U ); /* "PW2D" */
    writer.WriteFixed32( 1U );
    writer.WriteFixed32( n );
    for ( UInt32 i = 0U; i < n; ++i )
    {
        writer.WriteUInt8( m_alive[ i ] );
        writer.WriteFixed32( m_generation[ i ] );
        writer.WriteBytes( &m_posX[ i ], sizeof( TPosition ) );
        writer.WriteBytes( &m_posY[ i ], sizeof( TPosition ) );
        writer.WriteBytes( &m_angle[ i ], sizeof( T ) );
        writer.WriteBytes( &m_vx[ i ], sizeof( T ) );
        writer.WriteBytes( &m_vy[ i ], sizeof( T ) );
        writer.WriteBytes( &m_omega[ i ], sizeof( T ) );
        writer.WriteBytes( &m_forceX[ i ], sizeof( T ) );
        writer.WriteBytes( &m_forceY[ i ], sizeof( T ) );
        writer.WriteBytes( &m_torque[ i ], sizeof( T ) );
    }
    return !writer.HasFailed();
}

template < typename T, typename TPosition >
bool
CTPhysicsWorld2D< T, TPosition >::ReadState( const CORE::CDynamicBuffer& in )
{
    CORE::CBinaryWireReader reader( in );
    UInt32 magic = 0U, version = 0U, n = 0U;
    if ( !reader.ReadFixed32( magic ) || magic != 0x32445750U )
        return false;
    if ( !reader.ReadFixed32( version ) || version != 1U )
        return false;
    if ( !reader.ReadFixed32( n ) || n != static_cast< UInt32 >( m_alive.size() ) )
        return false;

    for ( UInt32 i = 0U; i < n; ++i )
    {
        UInt8 alive = 0U;
        UInt32 gen = 0U;
        if ( !reader.ReadUInt8( alive ) || !reader.ReadFixed32( gen ) )
            return false;
        m_alive[ i ] = alive;
        m_generation[ i ] = gen;
        if ( !reader.ReadBytes( &m_posX[ i ], sizeof( TPosition ) ) ||
             !reader.ReadBytes( &m_posY[ i ], sizeof( TPosition ) ) ||
             !reader.ReadBytes( &m_angle[ i ], sizeof( T ) ) ||
             !reader.ReadBytes( &m_vx[ i ], sizeof( T ) ) ||
             !reader.ReadBytes( &m_vy[ i ], sizeof( T ) ) ||
             !reader.ReadBytes( &m_omega[ i ], sizeof( T ) ) ||
             !reader.ReadBytes( &m_forceX[ i ], sizeof( T ) ) ||
             !reader.ReadBytes( &m_forceY[ i ], sizeof( T ) ) ||
             !reader.ReadBytes( &m_torque[ i ], sizeof( T ) ) )
            return false;
    }
    return true;
}

template < typename T, typename TPosition >
UInt64
CTPhysicsWorld2D< T, TPosition >::ComputeStateHash( void ) const
{
    CPhysicsStateHasher hasher;
    hasher.UpdateUInt32( static_cast< UInt32 >( m_alive.size() ) );
    for ( size_t i = 0; i < m_alive.size(); ++i )
    {
        hasher.UpdateUInt8( m_alive[ i ] );
        if ( m_alive[ i ] == 0U )
            continue;
        hasher.UpdateScalar( static_cast< T >( m_posX[ i ] ) );
        hasher.UpdateScalar( static_cast< T >( m_posY[ i ] ) );
        hasher.UpdateScalar( m_angle[ i ] );
        hasher.UpdateScalar( m_vx[ i ] );
        hasher.UpdateScalar( m_vy[ i ] );
        hasher.UpdateScalar( m_omega[ i ] );
    }
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsWorld2D< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsWorld2D< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsWorld2D< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsWorld2D< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
