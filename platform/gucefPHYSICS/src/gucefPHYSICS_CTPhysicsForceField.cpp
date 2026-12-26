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

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#include "gucefPHYSICS_CTPhysicsKindTraits.h"
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */

#include "gucefPHYSICS_CTPhysicsForceField.h"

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
CTPhysicsForceField< T, TPosition >::CTPhysicsForceField( void )
    : m_fieldId( 0U )
    , m_desc()
{
}

template < typename T, typename TPosition >
CTPhysicsForceField< T, TPosition >::CTPhysicsForceField( UInt32 fieldId, const TDesc& desc )
    : m_fieldId( fieldId )
    , m_desc( desc )
{
}

template < typename T, typename TPosition >
T
CTPhysicsForceField< T, TPosition >::DeterministicNoiseComponent( Int32 ix, Int32 iy, Int32 iz, UInt32 salt )
{
    UInt32 h = static_cast< UInt32 >( ix ) * 73856093U
             ^ static_cast< UInt32 >( iy ) * 19349663U
             ^ static_cast< UInt32 >( iz ) * 83492791U
             ^ salt * 2654435761U;
    h ^= h >> 13;
    h *= 1274126177U;
    h ^= h >> 16;
    const Int32 signedVal = static_cast< Int32 >( h & 0xFFFFU ) - 32768;
    return CTPhysicsKindTraits< T >::FromFloat64( static_cast< Float64 >( signedVal ) / 32768.0 );
}

template < typename T, typename TPosition >
bool
CTPhysicsForceField< T, TPosition >::ContainsPoint( const TPosVector3& worldPos, T& outNormalizedDist ) const
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    outNormalizedDist = zero;

    if ( !m_desc.m_enabled )
        return false;

    if ( PHYSICSFIELD_GLOBAL == m_desc.m_shape )
        return true;

    const TPosVector3 diffPos = worldPos - m_desc.m_transform.position;
    const TVector3 diff( static_cast< T >( diffPos.x ), static_cast< T >( diffPos.y ), static_cast< T >( diffPos.z ) );
    const TVector3 local = m_desc.m_transform.rotation.Conjugate().Rotate( diff );

    switch ( m_desc.m_shape )
    {
        case PHYSICSFIELD_BOX:
        {
            const T hx = m_desc.m_halfExtents.x;
            const T hy = m_desc.m_halfExtents.y;
            const T hz = m_desc.m_halfExtents.z;
            if ( hx <= zero || hy <= zero || hz <= zero )
                return false;
            const T ax = ( local.x < zero ) ? -local.x : local.x;
            const T ay = ( local.y < zero ) ? -local.y : local.y;
            const T az = ( local.z < zero ) ? -local.z : local.z;
            if ( ax > hx || ay > hy || az > hz )
                return false;
            const T ux = ax / hx;
            const T uy = ay / hy;
            const T uz = az / hz;
            T maxU = ux;
            if ( uy > maxU ) maxU = uy;
            if ( uz > maxU ) maxU = uz;
            outNormalizedDist = maxU;
            return true;
        }
        case PHYSICSFIELD_SPHERE:
        {
            const T r = m_desc.m_radius;
            if ( r <= zero )
                return false;
            const T d = local.GetLength();
            if ( d > r )
                return false;
            if ( d <= m_desc.m_innerRadius )
                outNormalizedDist = zero;
            else
                outNormalizedDist = ( d - m_desc.m_innerRadius ) / ( ( r > m_desc.m_innerRadius ) ? ( r - m_desc.m_innerRadius ) : one );
            return true;
        }
        case PHYSICSFIELD_CYLINDER:
        {
            const T r = m_desc.m_radius;
            const T halfH = m_desc.m_height / TMathTraits::FromInt32( 2 );
            if ( r <= zero || halfH <= zero )
                return false;
            const T ay = ( local.y < zero ) ? -local.y : local.y;
            if ( ay > halfH )
                return false;
            const T radial = TMathTraits::Sqrt( local.x * local.x + local.z * local.z );
            if ( radial > r )
                return false;
            outNormalizedDist = radial / r;
            return true;
        }
        case PHYSICSFIELD_CONE:
        {
            const T r = m_desc.m_radius;
            const T h = m_desc.m_height;
            if ( r <= zero || h <= zero )
                return false;
            if ( local.y < zero || local.y > h )
                return false;
            const T sliceRadius = r * ( local.y / h );
            const T radial = TMathTraits::Sqrt( local.x * local.x + local.z * local.z );
            if ( radial > sliceRadius )
                return false;
            outNormalizedDist = ( sliceRadius > zero ) ? ( radial / sliceRadius ) : zero;
            return true;
        }
        default:
            return false;
    }
}

template < typename T, typename TPosition >
T
CTPhysicsForceField< T, TPosition >::ComputeFalloff( const T& normalizedDist ) const
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    T u = normalizedDist;
    if ( u < zero ) u = zero;
    if ( u > one ) u = one;

    switch ( m_desc.m_falloff )
    {
        case PHYSICSFALLOFF_CONSTANT:
            return one;
        case PHYSICSFALLOFF_LINEAR:
            return one - u;
        case PHYSICSFALLOFF_QUADRATIC:
        {
            const T inv = one - u;
            return inv * inv;
        }
        case PHYSICSFALLOFF_INVERSE_SQUARE:
        {
            const T denom = ( one + u * TMathTraits::FromInt32( 3 ) );
            return one / ( denom * denom );
        }
        case PHYSICSFALLOFF_CURVE8:
        {
            const T scaled = u * TMathTraits::FromInt32( 7 );
            UInt32 idx = static_cast< UInt32 >( static_cast< Int32 >( CTPhysicsKindTraits< T >::ToFloat64( scaled ) ) );
            if ( idx >= 7U )
                return m_desc.m_falloffCurve[ 7 ];
            const T frac = scaled - TMathTraits::FromInt32( static_cast< Int32 >( idx ) );
            return m_desc.m_falloffCurve[ idx ] + ( m_desc.m_falloffCurve[ idx + 1U ] - m_desc.m_falloffCurve[ idx ] ) * frac;
        }
        default:
            return one;
    }
}

template < typename T, typename TPosition >
bool
CTPhysicsForceField< T, TPosition >::EvaluatePoint( const TPosVector3& worldPos,
                                                    const TVector3&,
                                                    TSample& inOutSample ) const
{
    T u = TMathTraits::Zero();
    if ( !ContainsPoint( worldPos, u ) )
        return false;

    const T w = ComputeFalloff( u );
    const TPhysicsForceFieldChannels ch = m_desc.m_channels;
    const T zero = TMathTraits::Zero();
    const T eps = CTPhysicsKindTraits< T >::FromFloat64( 1e-6 );

    const TPosVector3 diffPos = worldPos - m_desc.m_transform.position;
    const TVector3 diff( static_cast< T >( diffPos.x ), static_cast< T >( diffPos.y ), static_cast< T >( diffPos.z ) );

    if ( 0U != ( ch & PHYSICSFIELDCHANNEL_LINEAR_FORCE ) )
        inOutSample.force += m_desc.m_linearForce * w;

    if ( 0U != ( ch & PHYSICSFIELDCHANNEL_RADIAL_FORCE ) )
    {
        const T len = diff.GetLength();
        if ( len > eps )
            inOutSample.force += diff * ( ( m_desc.m_radialMagnitude * w ) / len );
    }

    if ( 0U != ( ch & PHYSICSFIELDCHANNEL_VORTEX ) )
    {
        const TVector3 axisWorld = m_desc.m_transform.rotation.Rotate( m_desc.m_vortexAxis ).Normalized();
        const TVector3 tang = axisWorld.Cross( diff );
        const T len = tang.GetLength();
        if ( len > eps )
            inOutSample.force += tang * ( ( m_desc.m_vortexMagnitude * w ) / len );
    }

    if ( 0U != ( ch & PHYSICSFIELDCHANNEL_WIND ) )
    {
        TVector3 wind = m_desc.m_windVelocity * w;
        if ( m_desc.m_turbulenceStrength > zero )
        {
            const Int32 ix = static_cast< Int32 >( CTPhysicsKindTraits< TPosition >::ToFloat64( worldPos.x ) );
            const Int32 iy = static_cast< Int32 >( CTPhysicsKindTraits< TPosition >::ToFloat64( worldPos.y ) );
            const Int32 iz = static_cast< Int32 >( CTPhysicsKindTraits< TPosition >::ToFloat64( worldPos.z ) );
            const T amp = m_desc.m_turbulenceStrength * w;
            wind.x += DeterministicNoiseComponent( ix, iy, iz, m_fieldId + 1U ) * amp;
            wind.y += DeterministicNoiseComponent( ix, iy, iz, m_fieldId + 2U ) * amp;
            wind.z += DeterministicNoiseComponent( ix, iy, iz, m_fieldId + 3U ) * amp;
        }
        inOutSample.windVelocity += wind;
    }

    if ( 0U != ( ch & PHYSICSFIELDCHANNEL_ANGULAR_TORQUE ) )
        inOutSample.torque += m_desc.m_angularTorque * w;

    if ( 0U != ( ch & PHYSICSFIELDCHANNEL_GRAVITY_OVERRIDE ) )
    {
        if ( m_desc.m_isOverride || !inOutSample.hasGravityOverride )
        {
            inOutSample.gravityOverride = m_desc.m_gravityOverride;
            inOutSample.hasGravityOverride = true;
        }
    }

    if ( 0U != ( ch & PHYSICSFIELDCHANNEL_DAMPING_OVERRIDE ) )
    {
        if ( m_desc.m_isOverride || !inOutSample.hasDampingOverride )
        {
            inOutSample.linearDampingOverride = m_desc.m_linearDampingOverride;
            inOutSample.angularDampingOverride = m_desc.m_angularDampingOverride;
            inOutSample.hasDampingOverride = true;
        }
    }

    if ( 0U != ( ch & PHYSICSFIELDCHANNEL_FORCE_WAKE ) )
        inOutSample.forceWake = true;

    if ( 0U != ( ch & PHYSICSFIELDCHANNEL_FORCE_SLEEP ) )
        inOutSample.forceSleep = true;

    if ( 0U != ( ch & PHYSICSFIELDCHANNEL_STRAIN_DAMAGE ) )
        inOutSample.strain += m_desc.m_strainMagnitude * w;

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsForceField< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsForceField< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsForceField< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsForceField< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
