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

#include "gucefPHYSICS_CTPhysicsVehicle.h"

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
CTPhysicsVehicle< T, TPosition >::CTPhysicsVehicle( void )
    : m_chassisBodyId( SPhysicsObjectId::Invalid() )
    , m_drivetrain()
    , m_wheels()
    , m_wheelStates()
    , m_throttle( TMathTraits::Zero() )
    , m_brake( TMathTraits::Zero() )
    , m_handbrake( TMathTraits::Zero() )
    , m_steerInput( TMathTraits::Zero() )
    , m_engineRpm( TKind::FromFloat64( 900.0 ) )
    , m_currentGear( 1 )
    , m_autoTransmission( true )
{
}

template < typename T, typename TPosition >
CTPhysicsVehicle< T, TPosition >::~CTPhysicsVehicle()
{
}

template < typename T, typename TPosition >
void
CTPhysicsVehicle< T, TPosition >::Clear( void )
{
    m_wheels.clear();
    m_wheelStates.clear();
    m_throttle = TMathTraits::Zero();
    m_brake = TMathTraits::Zero();
    m_handbrake = TMathTraits::Zero();
    m_steerInput = TMathTraits::Zero();
    m_engineRpm = m_drivetrain.m_idleRpm;
    m_currentGear = 1;
}

template < typename T, typename TPosition >
UInt32
CTPhysicsVehicle< T, TPosition >::AddWheel( const TWheelDesc& desc )
{
    const UInt32 idx = static_cast< UInt32 >( m_wheels.size() );
    m_wheels.push_back( desc );
    m_wheelStates.push_back( TWheelState() );
    return idx;
}

template < typename T, typename TPosition >
T
CTPhysicsVehicle< T, TPosition >::ClampScalar( const T& v, const T& lo, const T& hi )
{
    if ( v < lo ) return lo;
    if ( v > hi ) return hi;
    return v;
}

template < typename T, typename TPosition >
void
CTPhysicsVehicle< T, TPosition >::SetControls( const T& throttle, const T& brake, const T& handbrake, const T& steerInput )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    m_throttle = ClampScalar( throttle, zero, one );
    m_brake = ClampScalar( brake, zero, one );
    m_handbrake = ClampScalar( handbrake, zero, one );
    m_steerInput = ClampScalar( steerInput, -one, one );
}

template < typename T, typename TPosition >
void
CTPhysicsVehicle< T, TPosition >::ComputeAckermannAngles( const T& steerAngleRad,
                                                          const T& wheelbase,
                                                          const T& trackWidth,
                                                          T& outInnerRad,
                                                          T& outOuterRad )
{
    const T zero = TMathTraits::Zero();
    const T absSteer = ( steerAngleRad < zero ) ? -steerAngleRad : steerAngleRad;
    if ( absSteer < TKind::FromFloat64( 1e-6 ) || wheelbase <= zero )
    {
        outInnerRad = zero;
        outOuterRad = zero;
        return;
    }

    const T eps = TKind::FromFloat64( 1e-5 );
    const T cosA = TMathTraits::Cos( absSteer );
    if ( cosA <= eps )
    {
        outInnerRad = steerAngleRad;
        outOuterRad = steerAngleRad;
        return;
    }
    const T tanA = TMathTraits::Sin( absSteer ) / cosA;
    if ( tanA <= eps )
    {
        outInnerRad = zero;
        outOuterRad = zero;
        return;
    }
    const T turnRadius = wheelbase / tanA;
    const T halfTrack = trackWidth / TMathTraits::FromInt32( 2 );
    const T innerR = ( turnRadius > halfTrack + TKind::FromFloat64( 0.05 ) ) ? ( turnRadius - halfTrack ) : TKind::FromFloat64( 0.05 );
    const T outerR = turnRadius + halfTrack;

    const T inner = TMathTraits::Atan2( wheelbase, innerR );
    const T outer = TMathTraits::Atan2( wheelbase, outerR );
    if ( steerAngleRad >= zero )
    {
        outInnerRad = inner;
        outOuterRad = outer;
    }
    else
    {
        outInnerRad = -inner;
        outOuterRad = -outer;
    }
}

template < typename T, typename TPosition >
T
CTPhysicsVehicle< T, TPosition >::PacejkaFormula( const T& B, const T& C, const T& D, const T& E, const T& x )
{
    const T bx = B * x;
    const T atanBx = TMathTraits::Atan2( bx, TMathTraits::One() );
    const T inner = bx - E * ( bx - atanBx );
    return D * TMathTraits::Sin( C * TMathTraits::Atan2( inner, TMathTraits::One() ) );
}

template < typename T, typename TPosition >
void
CTPhysicsVehicle< T, TPosition >::EvaluateTireForce( const SPhysicsTireModelParams< T >& tire,
                                                     const T& slipRatio,
                                                     const T& slipAngleRad,
                                                     const T& normalLoad,
                                                     const T& surfaceFriction,
                                                     T& outLongForce,
                                                     T& outLatForce,
                                                     T& outAligningTorque )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T eps = TKind::FromFloat64( 1e-5 );
    outLongForce = zero;
    outLatForce = zero;
    outAligningTorque = zero;

    if ( normalLoad <= zero || surfaceFriction <= zero )
        return;

    T muLong = zero;
    T muLat = zero;

    if ( PHYSICSTIRE_PACEJKA == tire.m_model )
    {
        muLong = surfaceFriction * PacejkaFormula( tire.m_longB, tire.m_longC, tire.m_longD, tire.m_longE, slipRatio );
        muLat = -surfaceFriction * PacejkaFormula( tire.m_latB, tire.m_latC, tire.m_latD, tire.m_latE, slipAngleRad );
    }
    else
    {
        /* Brush tire model with static/kinetic friction transition in dimensionless space */
        const T clampedSlipRatio = ClampScalar( slipRatio, TKind::FromFloat64( -2.0 ), TKind::FromFloat64( 2.0 ) );
        const T cosAlpha = TMathTraits::Cos( slipAngleRad );
        const T tanAlpha = ClampScalar( TMathTraits::Sin( slipAngleRad ) / ( ( cosAlpha > TKind::FromFloat64( 0.05 ) ) ? cosAlpha : TKind::FromFloat64( 0.05 ) ),
                                        TKind::FromFloat64( -4.0 ),
                                        TKind::FromFloat64( 4.0 ) );
        const T rawMuLong = ClampScalar( tire.m_longStiffness * clampedSlipRatio, TKind::FromFloat64( -10.0 ), TKind::FromFloat64( 10.0 ) );
        const T rawMuLat = ClampScalar( -tire.m_latStiffness * tanAlpha, TKind::FromFloat64( -10.0 ), TKind::FromFloat64( 10.0 ) );
        const T rawMuMag = TMathTraits::Sqrt( rawMuLong * rawMuLong + rawMuLat * rawMuLat );
        const T peakStaticMu = tire.m_staticFriction * surfaceFriction;
        if ( rawMuMag > peakStaticMu && rawMuMag > eps )
        {
            const T kinCapMu = tire.m_kineticFriction * surfaceFriction;
            const T scale = kinCapMu / rawMuMag;
            muLong = rawMuLong * scale;
            muLat = rawMuLat * scale;
        }
        else
        {
            muLong = rawMuLong;
            muLat = rawMuLat;
        }
    }

    /* Combined-slip friction ellipse clamp in dimensionless space (avoids Q32.32 overflow) */
    const T maxMu = surfaceFriction * ( PHYSICSTIRE_PACEJKA == tire.m_model ? tire.m_longD : tire.m_staticFriction );
    const T muSq = muLong * muLong + muLat * muLat;
    if ( maxMu > zero && muSq > maxMu * maxMu )
    {
        const T muMag = TMathTraits::Sqrt( muSq );
        if ( muMag > eps )
        {
            const T s = maxMu / muMag;
            muLong *= s;
            muLat *= s;
        }
    }

    outLongForce = normalLoad * muLong;
    outLatForce = normalLoad * muLat;
    outAligningTorque = -outLatForce * tire.m_pneumaticTrail;
    (void) one;
}

template < typename T, typename TPosition >
T
CTPhysicsVehicle< T, TPosition >::SampleEngineTorque( const T& rpm ) const
{
    const T span = m_drivetrain.m_redlineRpm - m_drivetrain.m_idleRpm;
    if ( span <= TMathTraits::Zero() )
        return m_drivetrain.m_torqueCurve[ 0 ];
    T u = ( rpm - m_drivetrain.m_idleRpm ) / span;
    u = ClampScalar( u, TMathTraits::Zero(), TMathTraits::One() );
    const T scaled = u * TMathTraits::FromInt32( 7 );
    UInt32 idx = static_cast< UInt32 >( static_cast< Int32 >( TKind::ToFloat64( scaled ) ) );
    if ( idx >= 7U )
        return m_drivetrain.m_torqueCurve[ 7 ];
    const T frac = scaled - TMathTraits::FromInt32( static_cast< Int32 >( idx ) );
    return m_drivetrain.m_torqueCurve[ idx ] + ( m_drivetrain.m_torqueCurve[ idx + 1U ] - m_drivetrain.m_torqueCurve[ idx ] ) * frac;
}

template < typename T, typename TPosition >
T
CTPhysicsVehicle< T, TPosition >::GetCurrentGearRatio( void ) const
{
    if ( m_currentGear < 0 )
        return m_drivetrain.m_reverseGearRatio;
    if ( m_currentGear == 0 )
        return TMathTraits::Zero();
    const UInt32 idx = static_cast< UInt32 >( m_currentGear - 1 );
    if ( idx >= m_drivetrain.m_forwardGearCount || idx >= 8U )
        return m_drivetrain.m_forwardGearRatios[ m_drivetrain.m_forwardGearCount > 0U ? ( m_drivetrain.m_forwardGearCount - 1U ) : 0U ];
    return m_drivetrain.m_forwardGearRatios[ idx ];
}

template < typename T, typename TPosition >
void
CTPhysicsVehicle< T, TPosition >::Step( TWorld& world, const T& dt )
{
    if ( !m_chassisBodyId.IsValid() || m_wheels.empty() || dt <= TMathTraits::Zero() )
        return;

    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T eps = TKind::FromFloat64( 1e-4 );
    const MATH::CTTransform3D< T, TPosition > xf = world.GetBodyTransform( m_chassisBodyId );
    const TVector3 linVel = world.GetBodyLinearVelocity( m_chassisBodyId );
    const TVector3 angVel = world.GetBodyAngularVelocity( m_chassisBodyId );
    const CTPhysicsSceneQueries< T, TPosition > queries = world.GetQueries();

    SPhysicsQueryFilter filter;
    filter.excludeBody = m_chassisBodyId;

    /* Steering angles via Ackermann geometry */
    const T centerSteer = m_steerInput * m_drivetrain.m_maxSteerAngleRad;
    T innerAngle = zero;
    T outerAngle = zero;
    ComputeAckermannAngles( centerSteer, m_drivetrain.m_wheelbase, m_drivetrain.m_trackWidth, innerAngle, outerAngle );

    /* Count driven wheels & update engine RPM */
    UInt32 drivenCount = 0U;
    T avgDrivenOmega = zero;
    for ( size_t i = 0; i < m_wheels.size(); ++i )
    {
        if ( m_wheels[ i ].m_isDriven )
        {
            ++drivenCount;
            avgDrivenOmega += m_wheelStates[ i ].angularVelocity;
        }
    }
    if ( drivenCount > 0U )
        avgDrivenOmega = avgDrivenOmega / TMathTraits::FromInt32( static_cast< Int32 >( drivenCount ) );

    const T gearRatio = GetCurrentGearRatio();
    const T totalRatio = gearRatio * m_drivetrain.m_finalDriveRatio;
    const T radPerSecToRpm = TKind::FromFloat64( 60.0 / ( 2.0 * 3.14159265358979323846 ) );
    T targetRpm = avgDrivenOmega * totalRatio * radPerSecToRpm;
    if ( targetRpm < zero ) targetRpm = -targetRpm;
    if ( targetRpm < m_drivetrain.m_idleRpm )
        targetRpm = m_drivetrain.m_idleRpm + m_throttle * TKind::FromFloat64( 1500.0 );
    m_engineRpm = ClampScalar( targetRpm, m_drivetrain.m_idleRpm, m_drivetrain.m_redlineRpm );

    if ( m_autoTransmission && m_currentGear > 0 )
    {
        if ( m_engineRpm >= m_drivetrain.m_shiftUpRpm && static_cast< UInt32 >( m_currentGear ) < m_drivetrain.m_forwardGearCount )
            ++m_currentGear;
        else if ( m_engineRpm <= m_drivetrain.m_shiftDownRpm && m_currentGear > 1 )
            --m_currentGear;
    }

    const T engineTorque = SampleEngineTorque( m_engineRpm ) * m_throttle;
    const T driveTorqueTotal = engineTorque * totalRatio;
    const T perWheelDrive = ( drivenCount > 0U ) ? ( driveTorqueTotal / TMathTraits::FromInt32( static_cast< Int32 >( drivenCount ) ) ) : zero;

    /* Pass 1: Suspension queries & spring-damper compression */
    const UInt32 wCount = static_cast< UInt32 >( m_wheels.size() );
    for ( UInt32 i = 0; i < wCount; ++i )
    {
        const TWheelDesc& wd = m_wheels[ i ];
        TWheelState& ws = m_wheelStates[ i ];
        const bool wasInContact = ws.inContact;
        ws.prevCompression = ws.compression;
        ws.inContact = false;
        ws.suspensionForce = zero;

        const bool isLeft = ( wd.m_localAttachment.x < zero );
        if ( wd.m_steerFactor > zero )
        {
            if ( centerSteer >= zero )
                ws.steerAngleRad = ( isLeft ? outerAngle : innerAngle ) * wd.m_steerFactor;
            else
                ws.steerAngleRad = ( isLeft ? innerAngle : outerAngle ) * wd.m_steerFactor;
        }
        else
        {
            ws.steerAngleRad = zero;
        }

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
        const T maxDist = wd.m_restLength + wd.m_radius;

        GEOMETRY::CTRay3D< TPosition > ray(
            MATH::CTPoint3D< TPosition >( rayOriginPos.x, rayOriginPos.y, rayOriginPos.z ),
            MATH::CTDirectionVector3D< TPosition >::FromNormalized( rayDirPos ) );

        SPhysicsRayHit< T, TPosition > hit;
        if ( queries.RayCast( ray, maxDist, filter, hit ) )
        {
            ws.inContact = true;
            const T springLen = hit.distance - wd.m_radius;
            T comp = wd.m_restLength - springLen;
            if ( comp < zero ) comp = zero;
            T bumpStop = zero;
            if ( comp > wd.m_maxTravel )
            {
                bumpStop = ( comp - wd.m_maxTravel ) * wd.m_bumpStopStiffness;
                comp = wd.m_maxTravel;
            }
            ws.compression = comp;
            if ( !wasInContact )
                ws.prevCompression = ws.compression;
            const T compVel = ( ws.compression - ws.prevCompression ) / dt;
            const T damp = ( compVel >= zero ) ? wd.m_bumpDamping : wd.m_reboundDamping;
            T fSusp = comp * wd.m_springStiffness + compVel * damp + bumpStop;
            if ( fSusp < zero ) fSusp = zero;
            ws.suspensionForce = fSusp;
            ws.contactPoint = TVector3( static_cast< T >( hit.point.x ), static_cast< T >( hit.point.y ), static_cast< T >( hit.point.z ) );
            ws.contactNormal = hit.normal;
        }
        else
        {
            ws.compression = zero;
        }
    }

    /* Pass 2: Anti-roll bars */
    for ( UInt32 i = 0; i < wCount; ++i )
    {
        const Int32 partner = m_wheels[ i ].m_antiRollPartnerIndex;
        if ( partner >= 0 && static_cast< UInt32 >( partner ) < wCount && static_cast< UInt32 >( partner ) > i )
        {
            const T arb = ( m_wheelStates[ i ].compression - m_wheelStates[ static_cast< size_t >( partner ) ].compression ) * m_wheels[ i ].m_antiRollStiffness;
            m_wheelStates[ i ].suspensionForce += arb;
            m_wheelStates[ static_cast< size_t >( partner ) ].suspensionForce -= arb;
            if ( m_wheelStates[ i ].suspensionForce < zero ) m_wheelStates[ i ].suspensionForce = zero;
            if ( m_wheelStates[ static_cast< size_t >( partner ) ].suspensionForce < zero ) m_wheelStates[ static_cast< size_t >( partner ) ].suspensionForce = zero;
        }
    }

    /* Pass 3: Tire forces & chassis application */
    TVector3 netForce;
    TVector3 netTorque;
    const TVector3 comWorld( static_cast< T >( xf.position.x ), static_cast< T >( xf.position.y ), static_cast< T >( xf.position.z ) );

    for ( UInt32 i = 0; i < wCount; ++i )
    {
        const TWheelDesc& wd = m_wheels[ i ];
        TWheelState& ws = m_wheelStates[ i ];
        if ( !ws.inContact )
        {
            ws.longitudinalForce = zero;
            ws.lateralForce = zero;
            continue;
        }

        const MATH::CTQuaternion< T > qSteer = MATH::CTQuaternion< T >::FromAxisAngle(
            MATH::CTDirectionVector3D< T >::FromNormalized( TVector3( zero, one, zero ) ),
            MATH::CTRadian< T >( ws.steerAngleRad ) );
        const TVector3 fwd = xf.rotation.Rotate( qSteer.Rotate( TVector3( zero, zero, one ) ) ).Normalized();
        const TVector3 right = xf.rotation.Rotate( qSteer.Rotate( TVector3( one, zero, zero ) ) ).Normalized();

        const TVector3 r = ws.contactPoint - comWorld;
        const TVector3 vPt = linVel + angVel.Cross( r );
        const T vLong = vPt.Dot( fwd );
        const T vLat = vPt.Dot( right );
        const T vDenom = ( ( vLong < zero ? -vLong : vLong ) > TKind::FromFloat64( 0.5 ) ) ? ( vLong < zero ? -vLong : vLong ) : TKind::FromFloat64( 0.5 );

        const T wheelTorque = ( wd.m_isDriven ? perWheelDrive : zero );
        const T brakeMag = m_brake * wd.m_maxBrakeTorque + ( wd.m_isHandbrake ? ( m_handbrake * wd.m_maxBrakeTorque * TMathTraits::FromInt32( 2 ) ) : zero );
        ws.angularVelocity = vLong / ( ( wd.m_radius > eps ) ? wd.m_radius : one );

        T slipRatio = zero;
        if ( wd.m_isDriven && m_throttle > zero )
            slipRatio = ClampScalar( wheelTorque / ( ( ws.suspensionForce * wd.m_radius > TKind::FromFloat64( 10.0 ) ) ? ( ws.suspensionForce * wd.m_radius ) : TKind::FromFloat64( 10.0 ) ), -one, one );
        if ( brakeMag > zero )
        {
            const T brakeSign = ( vLong >= zero ) ? -one : one;
            slipRatio += brakeSign * ClampScalar( brakeMag / ( ( ws.suspensionForce * wd.m_radius > TKind::FromFloat64( 10.0 ) ) ? ( ws.suspensionForce * wd.m_radius ) : TKind::FromFloat64( 10.0 ) ), zero, one );
        }
        const T slipAngle = TMathTraits::Atan2( vLat, vDenom );

        T fLong = zero;
        T fLat = zero;
        T alignT = zero;
        EvaluateTireForce( wd.m_tire, slipRatio, slipAngle, ws.suspensionForce, one, fLong, fLat, alignT );
        fLong -= vLong * wd.m_tire.m_rollingResistance * ws.suspensionForce * TKind::FromFloat64( 0.1 );

        ws.longitudinalForce = fLong;
        ws.lateralForce = fLat;
        ws.slipRatio = slipRatio;
        ws.slipAngleRad = slipAngle;
        ws.spinAngleRad += ws.angularVelocity * dt;

        const TVector3 wheelForce = ws.contactNormal * ws.suspensionForce + fwd * fLong + right * fLat;
        netForce += wheelForce;
        netTorque += r.Cross( wheelForce ) + ws.contactNormal * alignT;
    }

    /* Chassis aerodynamic drag & downforce */
    const T speedSq = linVel.GetSquaredLength();
    if ( speedSq > eps )
    {
        const T speed = TMathTraits::Sqrt( speedSq );
        if ( speed > eps )
        {
            const T qDyn = TKind::FromFloat64( 0.5 * 1.225 ) * speedSq * m_drivetrain.m_frontalArea;
            const TVector3 up = xf.rotation.Rotate( TVector3( zero, one, zero ) );
            netForce += linVel * ( -qDyn * m_drivetrain.m_aeroDragCoeff / speed ) - up * ( qDyn * m_drivetrain.m_aeroDownforceCoeff );
        }
    }

    world.AddBodyForce( m_chassisBodyId, netForce );
    world.AddBodyTorque( m_chassisBodyId, netTorque );
}

template < typename T, typename TPosition >
UInt64
CTPhysicsVehicle< T, TPosition >::ComputeStateHash( void ) const
{
    CPhysicsStateHasher hasher;
    hasher.UpdateScalar( m_engineRpm );
    hasher.UpdateInt32( m_currentGear );
    hasher.UpdateUInt32( GetWheelCount() );
    for ( size_t i = 0; i < m_wheelStates.size(); ++i )
    {
        const TWheelState& ws = m_wheelStates[ i ];
        hasher.UpdateBool( ws.inContact );
        hasher.UpdateScalar( ws.compression );
        hasher.UpdateScalar( ws.suspensionForce );
        hasher.UpdateScalar( ws.longitudinalForce );
        hasher.UpdateScalar( ws.lateralForce );
    }
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsVehicle< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsVehicle< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsVehicle< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsVehicle< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
