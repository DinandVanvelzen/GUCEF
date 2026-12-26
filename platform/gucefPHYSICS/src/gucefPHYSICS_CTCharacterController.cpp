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

#include "gucefPHYSICS_CTCharacterController.h"
#include "gucefPHYSICS_CTPhysicsWorld.h"
#include "gucefPHYSICS_CTPhysicsCapsuleShape.h"
#include "gucefPHYSICS_CTPhysicsSceneQueries.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      SETTINGS                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T >
CTCharacterControllerSettings< T >::CTCharacterControllerSettings( void )
    : m_shape()
    , m_up( TMathTraits::Zero(), TMathTraits::One(), TMathTraits::Zero() )
    , m_maxSlopeAngle( TKindTraits::FromFloat64( 0.87266462599716478846 ) ) /* 50 deg */
    , m_stepHeight( TKindTraits::FromFloat64( 0.35 ) )
    , m_stepDownHeight( TKindTraits::FromFloat64( 0.50 ) )
    , m_skinWidth( TKindTraits::FromFloat64( 0.02 ) )
    , m_maxIterations( 4U )
    , m_mass( TKindTraits::FromFloat64( 80.0 ) )
    , m_pushStrength( TMathTraits::One() )
    , m_filter( SPhysicsQueryFilter::Default() )
    , m_inheritPlatformVelocity( true )
    , m_slideOnSteepSlopes( true )
{
}

template < typename T >
CTCharacterControllerSettings< T >::CTCharacterControllerSettings( const CTCharacterControllerSettings& src )
    : m_shape( src.m_shape )
    , m_up( src.m_up )
    , m_maxSlopeAngle( src.m_maxSlopeAngle )
    , m_stepHeight( src.m_stepHeight )
    , m_stepDownHeight( src.m_stepDownHeight )
    , m_skinWidth( src.m_skinWidth )
    , m_maxIterations( src.m_maxIterations )
    , m_mass( src.m_mass )
    , m_pushStrength( src.m_pushStrength )
    , m_filter( src.m_filter )
    , m_inheritPlatformVelocity( src.m_inheritPlatformVelocity )
    , m_slideOnSteepSlopes( src.m_slideOnSteepSlopes )
{
}

template < typename T >
CTCharacterControllerSettings< T >::~CTCharacterControllerSettings()
{
}

template < typename T >
CTCharacterControllerSettings< T >&
CTCharacterControllerSettings< T >::operator=( const CTCharacterControllerSettings& src )
{
    if ( this != &src )
    {
        m_shape = src.m_shape;
        m_up = src.m_up;
        m_maxSlopeAngle = src.m_maxSlopeAngle;
        m_stepHeight = src.m_stepHeight;
        m_stepDownHeight = src.m_stepDownHeight;
        m_skinWidth = src.m_skinWidth;
        m_maxIterations = src.m_maxIterations;
        m_mass = src.m_mass;
        m_pushStrength = src.m_pushStrength;
        m_filter = src.m_filter;
        m_inheritPlatformVelocity = src.m_inheritPlatformVelocity;
        m_slideOnSteepSlopes = src.m_slideOnSteepSlopes;
    }
    return *this;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONTROLLER                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTCharacterController< T, TPosition >::CTCharacterController( void )
    : m_world( GUCEF_NULL )
    , m_settings()
    , m_activeShape()
    , m_activeFilter()
    , m_body()
    , m_position()
    , m_groundState( CHARACTERGROUND_AIRBORNE )
    , m_groundNormal( MATH::CTNumericTraits< T >::Zero(), MATH::CTNumericTraits< T >::One(), MATH::CTNumericTraits< T >::Zero() )
    , m_groundBodyId( SPhysicsObjectId::Invalid() )
    , m_groundVelocity()
    , m_cosMaxSlope( CTPhysicsKindTraits< T >::FromFloat64( 0.64278760968653932632 ) )
{
}

template < typename T, typename TPosition >
CTCharacterController< T, TPosition >::~CTCharacterController()
{
    Shutdown();
}

template < typename T, typename TPosition >
TPhysicsResult
CTCharacterController< T, TPosition >::Init( TWorld& world,
                                             const TSettings& settings,
                                             const TPosVector3& initialPosition,
                                             UInt64 userId )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef CTPhysicsKindTraits< T > TKind;

    Shutdown();
    m_settings = settings;
    if ( m_settings.m_up.GetSquaredLength() > TTraits::Zero() )
        m_settings.m_up = m_settings.m_up.Normalized();
    else
        m_settings.m_up = TVector3( TTraits::Zero(), TTraits::One(), TTraits::Zero() );

    m_cosMaxSlope = TTraits::Cos( m_settings.m_maxSlopeAngle );
    m_activeShape = m_settings.m_shape;
    if ( m_activeShape.IsNULL() )
    {
        // GUCEF_ALLOC_JUSTIFIED: default capsule shape owned by CTSharedPtr
        m_activeShape = TShapePtr( GUCEF_NEW CTPhysicsCapsuleShape< T >( TKind::FromFloat64( 0.3 ), TKind::FromFloat64( 0.6 ) ) );
    }

    CTPhysicsBodyDesc< T, TPosition > bd( PHYSICSBODYTYPE_KINEMATIC );
    bd.m_initialTransform = TTransform( initialPosition, TQuat::Identity(), TVector3( TTraits::One(), TTraits::One(), TTraits::One() ) );
    bd.m_userId = userId;
    CTPhysicsColliderDesc< T > col( m_activeShape );
    col.m_filter.layer = 0U;
    bd.AddCollider( col );

    const TPhysicsResult res = world.AddBody( m_body, bd );
    if ( PHYSICSRESULT_SUCCESS != res )
        return res;

    m_world = &world;
    m_position = initialPosition;
    m_activeFilter = m_settings.m_filter;
    m_activeFilter.excludeBody = m_body.GetId();
    m_groundState = CHARACTERGROUND_AIRBORNE;
    m_groundNormal = m_settings.m_up;
    m_groundBodyId = SPhysicsObjectId::Invalid();
    m_groundVelocity = TVector3();
    return PHYSICSRESULT_SUCCESS;
}

template < typename T, typename TPosition >
void
CTCharacterController< T, TPosition >::Shutdown( void )
{
    if ( GUCEF_NULL != m_world && m_body.IsInWorld() )
        m_world->RemoveBody( m_body );
    m_world = GUCEF_NULL;
    m_activeShape.Unlink();
    m_groundState = CHARACTERGROUND_AIRBORNE;
    m_groundBodyId = SPhysicsObjectId::Invalid();
    m_groundVelocity = TVector3();
}

template < typename T, typename TPosition >
void
CTCharacterController< T, TPosition >::SetPosition( const TPosVector3& position )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    m_position = position;
    if ( IsInitialized() )
    {
        m_body.SetTransform( TTransform( m_position, TQuat::Identity(), TVector3( TTraits::One(), TTraits::One(), TTraits::One() ) ) );
    }
}

template < typename T, typename TPosition >
typename CTCharacterController< T, TPosition >::TVector3
CTCharacterController< T, TPosition >::ClipVelocityAgainstPlanes( const TVector3& vel,
                                                                  const TVector3* planes,
                                                                  UInt32 planeCount )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    const T zero = TTraits::Zero();
    const T eps = CTPhysicsKindTraits< T >::FromFloat64( 1e-6 );
    if ( 0U == planeCount )
        return vel;

    const TVector3& lastN = planes[ planeCount - 1U ];
    const T dLast = vel.Dot( lastN );
    TVector3 clipped = ( dLast < zero ) ? ( vel - lastN * dLast ) : vel;
    if ( 1U == planeCount )
        return clipped;

    /* If clipping against the newest plane satisfies all earlier planes, keep it (concave floor -> ramp) */
    bool satisfiesAll = true;
    for ( UInt32 j = 0U; j < planeCount - 1U; ++j )
    {
        if ( clipped.Dot( planes[ j ] ) < -eps )
        {
            satisfiesAll = false;
            break;
        }
    }
    if ( satisfiesAll )
        return clipped;

    /* Otherwise slide along a crease between the newest plane and a violated earlier plane */
    for ( UInt32 j = 0U; j < planeCount - 1U; ++j )
    {
        if ( clipped.Dot( planes[ j ] ) >= -eps )
            continue;
        TVector3 crease = planes[ j ].Cross( lastN );
        const T cLen = crease.GetLength();
        if ( !( cLen > eps ) )
            continue;
        crease = crease * ( TTraits::One() / cLen );
        const TVector3 cand = crease * vel.Dot( crease );
        bool candOk = true;
        for ( UInt32 k = 0U; k < planeCount; ++k )
        {
            if ( cand.Dot( planes[ k ] ) < -eps )
            {
                candOk = false;
                break;
            }
        }
        if ( candOk )
            return cand;
    }

    return TVector3();
}

template < typename T, typename TPosition >
TPhysicsResult
CTCharacterController< T, TPosition >::Update( const TVector3& desiredVelocity,
                                               const T& dt,
                                               TMoveResult& outResult )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef CTPhysicsKindTraits< T > TKind;
    typedef CTPhysicsSceneQueries< T, TPosition > TQueries;
    typedef SPhysicsShapeCastHit< T, TPosition > TCastHit;
    typedef SPhysicsCollideShapeHit< T, TPosition > TCollideHit;

    outResult = TMoveResult();
    if ( !IsInitialized() )
        return PHYSICSRESULT_INVALID_STATE;
    if ( dt < TTraits::Zero() )
        return PHYSICSRESULT_INVALID_ARGUMENT;

    const T zero = TTraits::Zero();
    const T one = TTraits::One();
    const T eps = TKind::FromFloat64( 1e-6 );
    const T skin = m_settings.m_skinWidth;
    const TVector3 up = m_settings.m_up;
    const TVector3 oneScale( one, one, one );
    const TQueries queries = m_world->GetQueries();

    const TPosVector3 startPos = m_position;
    const bool wasGrounded = ( CHARACTERGROUND_GROUNDED == m_groundState );
    TVector3 platformDisp;
    TVector3 platformVel;

    /* 1. Inherit linear & angular velocity from ground platform */
    if ( m_settings.m_inheritPlatformVelocity && wasGrounded && m_groundBodyId.IsValid() )
    {
        const TBody* groundBody = m_world->FindBody( m_groundBodyId );
        if ( GUCEF_NULL != groundBody && PHYSICSBODYTYPE_STATIC != groundBody->GetBodyType() )
        {
            const TVector3 gLin = groundBody->GetLinearVelocity();
            const TVector3 gAng = groundBody->GetAngularVelocity();
            const TPosVector3 gPos = groundBody->GetTransform().position;
            const TPosVector3 rPos = m_position - gPos;
            const TVector3 r( static_cast< T >( rPos.x ), static_cast< T >( rPos.y ), static_cast< T >( rPos.z ) );
            platformVel = gLin + gAng.Cross( r );
            platformDisp = platformVel * dt;
        }
    }

    /* 2. Collide-and-slide with step-up */
    TVector3 remaining = desiredVelocity * dt + platformDisp;
    const UInt32 maxIters = ( m_settings.m_maxIterations > 0U ) ? m_settings.m_maxIterations : 4U;
    TVector3 activePlanes[ 3 ];
    UInt32 activePlaneCount = 0U;
    bool hitWalkable = false;
    TVector3 lastWalkableNormal = up;
    SPhysicsObjectId lastWalkableBodyId = SPhysicsObjectId::Invalid();
    bool hitSteep = false;
    TVector3 lastSteepNormal = up;

    for ( UInt32 iter = 0; iter < maxIters; ++iter )
    {
        const T remLen = remaining.GetLength();
        if ( !( remLen > eps ) )
            break;

        const TTransform curPose( m_position, TQuat::Identity(), oneScale );
        TCastHit hit;
        if ( !queries.ShapeCast( *m_activeShape, curPose, remaining, m_activeFilter, hit ) )
        {
            m_position = m_position + TPosVector3(
                static_cast< TPosition >( remaining.x ),
                static_cast< TPosition >( remaining.y ),
                static_cast< TPosition >( remaining.z ) );
            break;
        }

        const TVector3 moveDir = remaining * ( one / remLen );
        const T travel = ( hit.distance > skin ) ? ( hit.distance - skin ) : zero;
        if ( travel > zero )
        {
            const TVector3 step = moveDir * travel;
            m_position = m_position + TPosVector3(
                static_cast< TPosition >( step.x ),
                static_cast< TPosition >( step.y ),
                static_cast< TPosition >( step.z ) );
        }

        const T slopeDot = hit.normal.Dot( up );
        const bool walkable = ( slopeDot >= m_cosMaxSlope );

        TContact cRec;
        cRec.bodyId = hit.bodyId;
        cRec.colliderId = hit.colliderId;
        cRec.userId = hit.userId;
        cRec.point = hit.point;
        cRec.normal = hit.normal;
        cRec.isWalkable = walkable;
        outResult.contacts.push_back( cRec );

        if ( walkable )
        {
            hitWalkable = true;
            lastWalkableNormal = hit.normal;
            lastWalkableBodyId = hit.bodyId;
        }
        else if ( slopeDot > zero )
        {
            hitSteep = true;
            lastSteepNormal = hit.normal;
        }

        /* 2b. Push dynamic bodies along -contactNormal */
        const TBody* hitBody = m_world->FindBody( hit.bodyId );
        if ( GUCEF_NULL != hitBody && PHYSICSBODYTYPE_DYNAMIC == hitBody->GetBodyType() && dt > zero )
        {
            const T targetMass = hitBody->GetMassProperties().m_mass;
            if ( targetMass > zero )
            {
                const T pushSpeed = -( desiredVelocity.Dot( hit.normal ) );
                if ( pushSpeed > zero )
                {
                    const T effMass = ( m_settings.m_mass * targetMass ) / ( m_settings.m_mass + targetMass );
                    const T impulseMag = pushSpeed * effMass * m_settings.m_pushStrength;
                    m_world->AddBodyImpulseAtPoint( hit.bodyId, hit.normal * ( -impulseMag ), hit.point );
                }
            }
        }

        TVector3 remAfter = remaining - moveDir * travel;
        const TVector3 remHoriz = remAfter - up * remAfter.Dot( up );

        /* 3. Attempt step-up when hitting a wall while grounded */
        bool steppedUp = false;
        if ( !walkable && ( wasGrounded || hitWalkable ) && m_settings.m_stepHeight > zero && remHoriz.GetSquaredLength() > eps * eps )
        {
            const TVector3 upVec = up * m_settings.m_stepHeight;
            TCastHit upHit;
            TVector3 upMove = upVec;
            if ( queries.ShapeCast( *m_activeShape, TTransform( m_position, TQuat::Identity(), oneScale ), upVec, m_activeFilter, upHit ) )
            {
                const T upTravel = ( upHit.distance > skin ) ? ( upHit.distance - skin ) : zero;
                upMove = up * upTravel;
            }
            if ( upMove.GetLength() > skin )
            {
                const TPosVector3 raisedPos = m_position + TPosVector3(
                    static_cast< TPosition >( upMove.x ),
                    static_cast< TPosition >( upMove.y ),
                    static_cast< TPosition >( upMove.z ) );
                TCastHit fwdHit;
                const bool fwdBlocked = queries.ShapeCast( *m_activeShape, TTransform( raisedPos, TQuat::Identity(), oneScale ), remHoriz, m_activeFilter, fwdHit );
                const T fwdDist = fwdBlocked ? ( ( fwdHit.distance > skin ) ? ( fwdHit.distance - skin ) : zero ) : remHoriz.GetLength();
                const TVector3 fwdDir = remHoriz.Normalized();
                if ( fwdDist > eps )
                {
                    const TPosVector3 overPos = raisedPos + TPosVector3(
                        static_cast< TPosition >( fwdDir.x * fwdDist ),
                        static_cast< TPosition >( fwdDir.y * fwdDist ),
                        static_cast< TPosition >( fwdDir.z * fwdDist ) );
                    const TVector3 downVec = up * ( -( upMove.GetLength() + skin ) );
                    TCastHit downHit;
                    if ( queries.ShapeCast( *m_activeShape, TTransform( overPos, TQuat::Identity(), oneScale ), downVec, m_activeFilter, downHit )
                      && !downHit.startedInside )
                    {
                        bool landingWalkable = ( downHit.normal.Dot( up ) >= m_cosMaxSlope );
                        TVector3 landingNormal = downHit.normal;
                        MATH::CTPoint3D< TPosition > landingPt = downHit.point;
                        if ( !landingWalkable )
                        {
                            /* Accept sharp 90-deg step lips where capsule cap hits edge corner */
                            const T lipLen = m_settings.m_stepHeight + skin * TTraits::FromInt32( 2 );
                            const MATH::CTPoint3D< TPosition > lipOrigin(
                                downHit.point.x + static_cast< TPosition >( fwdDir.x * skin + up.x * ( skin * TTraits::FromInt32( 2 ) ) ),
                                downHit.point.y + static_cast< TPosition >( fwdDir.y * skin + up.y * ( skin * TTraits::FromInt32( 2 ) ) ),
                                downHit.point.z + static_cast< TPosition >( fwdDir.z * skin + up.z * ( skin * TTraits::FromInt32( 2 ) ) ) );
                            const GEOMETRY::CTRay3D< TPosition > lipRay(
                                lipOrigin,
                                MATH::CTDirectionVector3D< TPosition >::FromNormalized(
                                    TPosVector3( static_cast< TPosition >( -up.x ), static_cast< TPosition >( -up.y ), static_cast< TPosition >( -up.z ) ) ) );
                            SPhysicsRayHit< T, TPosition > lipHit;
                            if ( queries.RayCast( lipRay, lipLen, m_activeFilter, lipHit ) && lipHit.normal.Dot( up ) >= m_cosMaxSlope )
                            {
                                landingWalkable = true;
                                landingNormal = lipHit.normal;
                                landingPt = lipHit.point;
                            }
                        }
                        const T minLocalY = m_activeShape->GetLocalBounds().min.y;
                        const T startFootH = static_cast< T >( m_position.x ) * up.x
                                           + static_cast< T >( m_position.y ) * up.y
                                           + static_cast< T >( m_position.z ) * up.z
                                           + minLocalY;
                        const T landingH = static_cast< T >( landingPt.x ) * up.x
                                         + static_cast< T >( landingPt.y ) * up.y
                                         + static_cast< T >( landingPt.z ) * up.z;
                        const T surfaceRise = landingH - startFootH;
                        const T downTravel = ( downHit.distance > skin ) ? ( downHit.distance - skin ) : zero;
                        const bool strictlyBelowRaisedFoot = ( downHit.distance > eps );
                        if ( landingWalkable && strictlyBelowRaisedFoot && surfaceRise <= m_settings.m_stepHeight + eps )
                        {
                            m_position = overPos + TPosVector3(
                                static_cast< TPosition >( -up.x * downTravel ),
                                static_cast< TPosition >( -up.y * downTravel ),
                                static_cast< TPosition >( -up.z * downTravel ) );
                            hitWalkable = true;
                            lastWalkableNormal = landingNormal;
                            lastWalkableBodyId = downHit.bodyId;
                            remaining = remHoriz - fwdDir * fwdDist;
                            steppedUp = true;
                        }
                    }
                }
            }
        }
        if ( steppedUp )
            continue;

        /* Build constraint plane (prevent climbing steep slopes when grounded) */
        TVector3 planeN = hit.normal;
        if ( !walkable && slopeDot > zero && ( !m_settings.m_slideOnSteepSlopes || ( ( wasGrounded || hitWalkable ) && desiredVelocity.Dot( up ) <= zero ) ) )
        {
            const TVector3 flatN = planeN - up * slopeDot;
            if ( flatN.GetSquaredLength() > eps * eps )
                planeN = flatN.Normalized();
        }

        const T dupCos = TKind::FromFloat64( 0.999 );
        bool duplicatePlane = false;
        for ( UInt32 k = 0U; k < activePlaneCount; ++k )
        {
            if ( activePlanes[ k ].Dot( planeN ) > dupCos )
            {
                duplicatePlane = true;
                break;
            }
        }

        /* When walking on a walkable surface with downward stick velocity, project horizontal intent along the slope */
        if ( walkable && desiredVelocity.Dot( up ) <= zero && remHoriz.GetSquaredLength() > eps * eps && hit.normal.Dot( up ) > eps )
        {
            const T remHLen = remHoriz.GetLength();
            TVector3 slopeMove = remHoriz - up * ( remHoriz.Dot( hit.normal ) / hit.normal.Dot( up ) );
            const T sLen = slopeMove.GetLength();
            if ( sLen > eps )
                slopeMove = slopeMove * ( remHLen / sLen );

            if ( activePlaneCount > 0U )
                slopeMove = ClipVelocityAgainstPlanes( slopeMove, activePlanes, activePlaneCount );
            remaining = slopeMove;

            if ( !duplicatePlane )
            {
                if ( activePlaneCount < 3U )
                    activePlanes[ activePlaneCount++ ] = planeN;
                else
                    activePlanes[ 2 ] = planeN;
            }
        }
        else
        {
            if ( !duplicatePlane )
            {
                if ( activePlaneCount < 3U )
                    activePlanes[ activePlaneCount++ ] = planeN;
                else
                    activePlanes[ 2 ] = planeN;
            }
            remaining = ClipVelocityAgainstPlanes( remAfter, activePlanes, activePlaneCount );
        }
    }

    /* 4. Ground probe & ledge step-down snap */
    const bool allowSnap = ( wasGrounded || hitWalkable || CHARACTERGROUND_ON_STEEP_SLOPE == m_groundState ) && ( desiredVelocity.Dot( up ) <= zero );
    const T probeLen = allowSnap ? ( m_settings.m_stepDownHeight + skin ) : ( skin * TTraits::FromInt32( 2 ) );
    TCastHit groundHit;
    if ( queries.ShapeCast( *m_activeShape, TTransform( m_position, TQuat::Identity(), oneScale ), up * ( -probeLen ), m_activeFilter, groundHit ) )
    {
        const T gDot = groundHit.normal.Dot( up );
        if ( gDot >= m_cosMaxSlope )
        {
            if ( allowSnap && !groundHit.startedInside )
            {
                const T drop = ( groundHit.distance > skin ) ? ( groundHit.distance - skin ) : zero;
                m_position = m_position + TPosVector3(
                    static_cast< TPosition >( -up.x * drop ),
                    static_cast< TPosition >( -up.y * drop ),
                    static_cast< TPosition >( -up.z * drop ) );
            }
            m_groundState = CHARACTERGROUND_GROUNDED;
            m_groundNormal = groundHit.normal;
            m_groundBodyId = groundHit.bodyId;
            const TBody* gb = m_world->FindBody( groundHit.bodyId );
            m_groundVelocity = ( GUCEF_NULL != gb ) ? gb->GetLinearVelocity() : TVector3();
        }
        else if ( gDot > zero )
        {
            m_groundState = CHARACTERGROUND_ON_STEEP_SLOPE;
            m_groundNormal = groundHit.normal;
            m_groundBodyId = groundHit.bodyId;
            m_groundVelocity = TVector3();
        }
        else
        {
            m_groundState = CHARACTERGROUND_AIRBORNE;
            m_groundNormal = up;
            m_groundBodyId = SPhysicsObjectId::Invalid();
            m_groundVelocity = TVector3();
        }
    }
    else if ( hitWalkable )
    {
        m_groundState = CHARACTERGROUND_GROUNDED;
        m_groundNormal = lastWalkableNormal;
        m_groundBodyId = lastWalkableBodyId;
        const TBody* gb = m_world->FindBody( lastWalkableBodyId );
        m_groundVelocity = ( GUCEF_NULL != gb ) ? gb->GetLinearVelocity() : TVector3();
    }
    else if ( hitSteep )
    {
        m_groundState = CHARACTERGROUND_ON_STEEP_SLOPE;
        m_groundNormal = lastSteepNormal;
        m_groundBodyId = SPhysicsObjectId::Invalid();
        m_groundVelocity = TVector3();
    }
    else
    {
        m_groundState = CHARACTERGROUND_AIRBORNE;
        m_groundNormal = up;
        m_groundBodyId = SPhysicsObjectId::Invalid();
        m_groundVelocity = TVector3();
    }

    /* 5. Penetration recovery */
    GUCEF::vector< TCollideHit > overlaps;
    for ( UInt32 recIter = 0; recIter < 4U; ++recIter )
    {
        if ( 0U == queries.CollideShape( *m_activeShape, TTransform( m_position, TQuat::Identity(), oneScale ), zero, m_activeFilter, overlaps ) )
            break;
        TVector3 push;
        for ( size_t k = 0; k < overlaps.size(); ++k )
        {
            if ( overlaps[ k ].penetrationDepth > zero )
                push += overlaps[ k ].normal * overlaps[ k ].penetrationDepth;
        }
        if ( !( push.GetLength() > eps ) )
            break;
        m_position = m_position + TPosVector3(
            static_cast< TPosition >( push.x ),
            static_cast< TPosition >( push.y ),
            static_cast< TPosition >( push.z ) );
    }

    /* 6. Sync kinematic body node transform */
    const TTransform targetXf( m_position, TQuat::Identity(), oneScale );
    if ( dt > zero )
        m_body.SetKinematicTarget( targetXf, dt );
    else
        m_body.SetTransform( targetXf );

    outResult.groundState = m_groundState;
    outResult.groundNormal = m_groundNormal;
    outResult.groundBodyId = m_groundBodyId;
    outResult.groundVelocity = m_groundVelocity;
    outResult.position = m_position;
    const TPosVector3 disp = m_position - startPos;
    outResult.actualDisplacement = TVector3(
        static_cast< T >( disp.x ),
        static_cast< T >( disp.y ),
        static_cast< T >( disp.z ) );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTCharacterControllerSettings< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTCharacterControllerSettings< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTCharacterControllerSettings< MATH::TFixed32_32 > )

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTCharacterController< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTCharacterController< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTCharacterController< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTCharacterController< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
