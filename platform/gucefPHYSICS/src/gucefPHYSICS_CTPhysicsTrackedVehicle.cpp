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

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENEQUERIES_H
#include "gucefPHYSICS_CTPhysicsSceneQueries.h"
#define GUCEF_PHYSICS_CTPHYSICSSCENEQUERIES_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSCENEQUERIES_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#include "gucefPHYSICS_CTPhysicsTrackedVehicle.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsTrackedVehicle< T, TPosition >::CTPhysicsTrackedVehicle( void )
    : m_chassisBodyId( SPhysicsObjectId::Invalid() )
    , m_maxTrackForce( TKind::FromFloat64( 15000.0 ) )
    , m_maxBrakeForce( TKind::FromFloat64( 20000.0 ) )
    , m_lateralFriction( TKind::FromFloat64( 1.2 ) )
    , m_leftThrottle( TMathTraits::Zero() )
    , m_rightThrottle( TMathTraits::Zero() )
    , m_leftBrake( TMathTraits::Zero() )
    , m_rightBrake( TMathTraits::Zero() )
    , m_leftWheels()
    , m_leftStates()
    , m_rightWheels()
    , m_rightStates()
{
}

template < typename T, typename TPosition >
CTPhysicsTrackedVehicle< T, TPosition >::~CTPhysicsTrackedVehicle()
{
}

template < typename T, typename TPosition >
void
CTPhysicsTrackedVehicle< T, TPosition >::Clear( void )
{
    m_leftWheels.clear();
    m_leftStates.clear();
    m_rightWheels.clear();
    m_rightStates.clear();
}

template < typename T, typename TPosition >
T
CTPhysicsTrackedVehicle< T, TPosition >::ClampScalar( const T& v, const T& lo, const T& hi )
{
    if ( v < lo ) return lo;
    if ( v > hi ) return hi;
    return v;
}

template < typename T, typename TPosition >
void
CTPhysicsTrackedVehicle< T, TPosition >::AddLeftRoadWheel( const TWheelDesc& desc )
{
    m_leftWheels.push_back( desc );
    m_leftStates.push_back( TWheelState() );
}

template < typename T, typename TPosition >
void
CTPhysicsTrackedVehicle< T, TPosition >::AddRightRoadWheel( const TWheelDesc& desc )
{
    m_rightWheels.push_back( desc );
    m_rightStates.push_back( TWheelState() );
}

template < typename T, typename TPosition >
void
CTPhysicsTrackedVehicle< T, TPosition >::SetTrackControls( const T& leftThrottle, const T& rightThrottle, const T& leftBrake, const T& rightBrake )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    m_leftThrottle = ClampScalar( leftThrottle, -one, one );
    m_rightThrottle = ClampScalar( rightThrottle, -one, one );
    m_leftBrake = ClampScalar( leftBrake, zero, one );
    m_rightBrake = ClampScalar( rightBrake, zero, one );
}

template < typename T, typename TPosition >
void
CTPhysicsTrackedVehicle< T, TPosition >::StepTrack( TWorld& world,
                                                    const MATH::CTTransform3D< T, TPosition >& xf,
                                                    const TVector3& linVel,
                                                    const TVector3& angVel,
                                                    const T& throttle,
                                                    const T& brake,
                                                    const T& dt,
                                                    GUCEF::vector< TWheelDesc >& wheels,
                                                    GUCEF::vector< TWheelState >& states,
                                                    TVector3& outForce,
                                                    TVector3& outTorque )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    outForce = TVector3();
    outTorque = TVector3();
    if ( wheels.empty() )
        return;

    const CTPhysicsSceneQueries< T, TPosition > queries = world.GetQueries();
    SPhysicsQueryFilter filter;
    filter.excludeBody = m_chassisBodyId;

    const TVector3 comWorld( static_cast< T >( xf.position.x ), static_cast< T >( xf.position.y ), static_cast< T >( xf.position.z ) );
    const TVector3 fwd = xf.rotation.Rotate( TVector3( zero, zero, one ) ).Normalized();
    const TVector3 right = xf.rotation.Rotate( TVector3( one, zero, zero ) ).Normalized();

    UInt32 contactCount = 0U;
    T totalNormalLoad = zero;
    TVector3 avgContactPt;

    for ( size_t i = 0; i < wheels.size(); ++i )
    {
        const TWheelDesc& wd = wheels[ i ];
        TWheelState& ws = states[ i ];
        const bool wasInContact = ws.inContact;
        ws.prevCompression = ws.compression;
        ws.inContact = false;
        ws.suspensionForce = zero;

        const TVector3 attachOff = xf.rotation.Rotate( wd.m_localAttachment );
        const MATH::CTVector3D< TPosition > rayOriginPos = xf.position + MATH::CTVector3D< TPosition >(
            static_cast< TPosition >( attachOff.x ),
            static_cast< TPosition >( attachOff.y ),
            static_cast< TPosition >( attachOff.z ) );
        const TVector3 rayDirWorld = xf.rotation.Rotate( wd.m_suspensionDir ).Normalized();
        const MATH::CTVector3D< TPosition > rayDirPos(
            static_cast< TPosition >( rayDirWorld.x ),
            static_cast< TPosition >( rayDirWorld.y ),
            static_cast< TPosition >( rayDirWorld.z ) );

        GEOMETRY::CTRay3D< TPosition > ray(
            MATH::CTPoint3D< TPosition >( rayOriginPos.x, rayOriginPos.y, rayOriginPos.z ),
            MATH::CTDirectionVector3D< TPosition >::FromNormalized( rayDirPos ) );

        SPhysicsRayHit< T, TPosition > hit;
        if ( queries.RayCast( ray, wd.m_restLength + wd.m_radius, filter, hit ) )
        {
            ws.inContact = true;
            T comp = wd.m_restLength - ( hit.distance - wd.m_radius );
            comp = ClampScalar( comp, zero, wd.m_maxTravel );
            ws.compression = comp;
            if ( !wasInContact )
                ws.prevCompression = ws.compression;
            const T compVel = ( ws.compression - ws.prevCompression ) / dt;
            const T damp = ( compVel >= zero ) ? wd.m_bumpDamping : wd.m_reboundDamping;
            T fSusp = comp * wd.m_springStiffness + compVel * damp;
            if ( fSusp < zero ) fSusp = zero;
            ws.suspensionForce = fSusp;
            ws.contactPoint = TVector3( static_cast< T >( hit.point.x ), static_cast< T >( hit.point.y ), static_cast< T >( hit.point.z ) );
            ws.contactNormal = hit.normal;

            const TVector3 r = ws.contactPoint - comWorld;
            const TVector3 fVec = ws.contactNormal * fSusp;
            outForce += fVec;
            outTorque += r.Cross( fVec );

            totalNormalLoad += fSusp;
            avgContactPt += ws.contactPoint;
            ++contactCount;
        }
        else
        {
            ws.compression = zero;
        }
    }

    if ( contactCount == 0U )
        return;

    avgContactPt = avgContactPt / TMathTraits::FromInt32( static_cast< Int32 >( contactCount ) );
    const TVector3 rAvg = avgContactPt - comWorld;
    const TVector3 vPt = linVel + angVel.Cross( rAvg );
    const T vLong = vPt.Dot( fwd );
    const T vLat = vPt.Dot( right );

    const T maxFrictionForce = totalNormalLoad * m_lateralFriction;
    T fDrive = throttle * m_maxTrackForce;
    if ( brake > zero )
    {
        const T brakeDir = ( vLong >= zero ) ? -one : one;
        fDrive += brakeDir * brake * m_maxBrakeForce;
    }
    fDrive = ClampScalar( fDrive, -maxFrictionForce, maxFrictionForce );

    T fLat = -vLat * totalNormalLoad * TKind::FromFloat64( 2.0 );
    fLat = ClampScalar( fLat, -maxFrictionForce, maxFrictionForce );

    const TVector3 trackForce = fwd * fDrive + right * fLat;
    outForce += trackForce;
    outTorque += rAvg.Cross( trackForce );
}

template < typename T, typename TPosition >
void
CTPhysicsTrackedVehicle< T, TPosition >::Step( TWorld& world, const T& dt )
{
    if ( !m_chassisBodyId.IsValid() || dt <= TMathTraits::Zero() )
        return;
    const MATH::CTTransform3D< T, TPosition > xf = world.GetBodyTransform( m_chassisBodyId );
    const TVector3 linVel = world.GetBodyLinearVelocity( m_chassisBodyId );
    const TVector3 angVel = world.GetBodyAngularVelocity( m_chassisBodyId );

    TVector3 lF, lT, rF, rT;
    StepTrack( world, xf, linVel, angVel, m_leftThrottle, m_leftBrake, dt, m_leftWheels, m_leftStates, lF, lT );
    StepTrack( world, xf, linVel, angVel, m_rightThrottle, m_rightBrake, dt, m_rightWheels, m_rightStates, rF, rT );

    world.AddBodyForce( m_chassisBodyId, lF + rF );
    world.AddBodyTorque( m_chassisBodyId, lT + rT );
}

template < typename T, typename TPosition >
UInt64
CTPhysicsTrackedVehicle< T, TPosition >::ComputeStateHash( void ) const
{
    CPhysicsStateHasher hasher;
    hasher.UpdateScalar( m_leftThrottle );
    hasher.UpdateScalar( m_rightThrottle );
    for ( size_t i = 0; i < m_leftStates.size(); ++i )
        hasher.UpdateScalar( m_leftStates[ i ].suspensionForce );
    for ( size_t i = 0; i < m_rightStates.size(); ++i )
        hasher.UpdateScalar( m_rightStates[ i ].suspensionForce );
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsTrackedVehicle< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsTrackedVehicle< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsTrackedVehicle< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsTrackedVehicle< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
