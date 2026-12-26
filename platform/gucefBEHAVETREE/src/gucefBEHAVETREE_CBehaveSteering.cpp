/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#include <math.h>

#ifndef GUCEF_BEHAVETREE_CBEHAVESTEERING_H
#include "gucefBEHAVETREE_CBehaveSteering.h"
#define GUCEF_BEHAVETREE_CBEHAVESTEERING_H
#endif /* GUCEF_BEHAVETREE_CBEHAVESTEERING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CBehaveSteering::ClampMagnitude( const MATH::TFloat32Vector3D& vec, Float32 maxMagnitude )
{
    if ( maxMagnitude <= 0.0f )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    const Float32 lenSq = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
    if ( lenSq <= maxMagnitude * maxMagnitude )
        return vec;
    const Float32 scale = maxMagnitude / static_cast< Float32 >( sqrt( lenSq ) );
    return MATH::TFloat32Vector3D( vec.x * scale, vec.y * scale, vec.z * scale );
}

MATH::TFloat32Vector3D
CBehaveSteering::Seek( const MATH::TFloat32Vector3D& currentPos,
                       const MATH::TFloat32Vector3D& targetPos,
                       Float32 maxSpeed )
{
    const Float32 dx = targetPos.x - currentPos.x;
    const Float32 dy = targetPos.y - currentPos.y;
    const Float32 dz = targetPos.z - currentPos.z;
    const Float32 len = static_cast< Float32 >( sqrt( dx * dx + dy * dy + dz * dz ) );
    if ( len <= 1e-6f || maxSpeed <= 0.0f )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    const Float32 inv = maxSpeed / len;
    return MATH::TFloat32Vector3D( dx * inv, dy * inv, dz * inv );
}

MATH::TFloat32Vector3D
CBehaveSteering::Flee( const MATH::TFloat32Vector3D& currentPos,
                       const MATH::TFloat32Vector3D& threatPos,
                       Float32 maxSpeed,
                       Float32 panicDistance )
{
    const Float32 dx = currentPos.x - threatPos.x;
    const Float32 dy = currentPos.y - threatPos.y;
    const Float32 dz = currentPos.z - threatPos.z;
    const Float32 lenSq = dx * dx + dy * dy + dz * dz;
    if ( panicDistance > 0.0f && lenSq > panicDistance * panicDistance )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    const Float32 len = static_cast< Float32 >( sqrt( lenSq ) );
    if ( len <= 1e-6f || maxSpeed <= 0.0f )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    const Float32 inv = maxSpeed / len;
    return MATH::TFloat32Vector3D( dx * inv, dy * inv, dz * inv );
}

MATH::TFloat32Vector3D
CBehaveSteering::Arrive( const MATH::TFloat32Vector3D& currentPos,
                         const MATH::TFloat32Vector3D& targetPos,
                         Float32 maxSpeed,
                         Float32 slowingRadius,
                         Float32 stopRadius )
{
    const Float32 dx = targetPos.x - currentPos.x;
    const Float32 dy = targetPos.y - currentPos.y;
    const Float32 dz = targetPos.z - currentPos.z;
    const Float32 len = static_cast< Float32 >( sqrt( dx * dx + dy * dy + dz * dz ) );
    if ( len <= stopRadius || len <= 1e-6f || maxSpeed <= 0.0f )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );

    Float32 speed = maxSpeed;
    if ( slowingRadius > 0.0f && len < slowingRadius )
        speed = maxSpeed * ( len / slowingRadius );
    const Float32 inv = speed / len;
    return MATH::TFloat32Vector3D( dx * inv, dy * inv, dz * inv );
}

MATH::TFloat32Vector3D
CBehaveSteering::Pursue( const MATH::TFloat32Vector3D& currentPos,
                         const MATH::TFloat32Vector3D& targetPos,
                         const MATH::TFloat32Vector3D& targetVel,
                         Float32 maxSpeed,
                         Float32 maxPredictionSeconds )
{
    const Float32 dx = targetPos.x - currentPos.x;
    const Float32 dy = targetPos.y - currentPos.y;
    const Float32 dz = targetPos.z - currentPos.z;
    const Float32 dist = static_cast< Float32 >( sqrt( dx * dx + dy * dy + dz * dz ) );
    Float32 t = maxSpeed > 1e-4f ? ( dist / maxSpeed ) : maxPredictionSeconds;
    if ( t > maxPredictionSeconds )
        t = maxPredictionSeconds;
    const MATH::TFloat32Vector3D predicted( targetPos.x + targetVel.x * t,
                                            targetPos.y + targetVel.y * t,
                                            targetPos.z + targetVel.z * t );
    return Seek( currentPos, predicted, maxSpeed );
}

MATH::TFloat32Vector3D
CBehaveSteering::Evade( const MATH::TFloat32Vector3D& currentPos,
                        const MATH::TFloat32Vector3D& threatPos,
                        const MATH::TFloat32Vector3D& threatVel,
                        Float32 maxSpeed,
                        Float32 maxPredictionSeconds )
{
    const Float32 dx = threatPos.x - currentPos.x;
    const Float32 dy = threatPos.y - currentPos.y;
    const Float32 dz = threatPos.z - currentPos.z;
    const Float32 dist = static_cast< Float32 >( sqrt( dx * dx + dy * dy + dz * dz ) );
    Float32 t = maxSpeed > 1e-4f ? ( dist / maxSpeed ) : maxPredictionSeconds;
    if ( t > maxPredictionSeconds )
        t = maxPredictionSeconds;
    const MATH::TFloat32Vector3D predicted( threatPos.x + threatVel.x * t,
                                            threatPos.y + threatVel.y * t,
                                            threatPos.z + threatVel.z * t );
    return Flee( currentPos, predicted, maxSpeed, 0.0f );
}

MATH::TFloat32Vector3D
CBehaveSteering::Wander( const MATH::TFloat32Vector3D& currentPos,
                         const MATH::TFloat32Vector3D& currentVel,
                         Float32 wanderRadius,
                         Float32 wanderDistance,
                         Float32 wanderJitter,
                         Float32& wanderAngleInOut,
                         MATH::CRandomStream& randomStream,
                         Float32 maxSpeed )
{
    wanderAngleInOut += randomStream.Range< Float32 >( -wanderJitter, wanderJitter );

    Float32 fx = currentVel.x;
    Float32 fz = currentVel.z;
    const Float32 fLen = static_cast< Float32 >( sqrt( fx * fx + fz * fz ) );
    if ( fLen > 1e-5f )
    {
        fx /= fLen;
        fz /= fLen;
    }
    else
    {
        fx = 1.0f;
        fz = 0.0f;
    }

    const Float32 cx = currentPos.x + fx * wanderDistance;
    const Float32 cz = currentPos.z + fz * wanderDistance;
    const MATH::TFloat32Vector3D target(
        cx + static_cast< Float32 >( cos( wanderAngleInOut ) ) * wanderRadius,
        currentPos.y,
        cz + static_cast< Float32 >( sin( wanderAngleInOut ) ) * wanderRadius );
    return Seek( currentPos, target, maxSpeed );
}

MATH::TFloat32Vector3D
CBehaveSteering::Separation( const MATH::TFloat32Vector3D& currentPos,
                             const GUCEF::vector< MATH::TFloat32Vector3D >& neighborPositions,
                             Float32 desiredSeparation,
                             Float32 maxSpeed )
{
    if ( desiredSeparation <= 0.0f )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    const Float32 sepSq = desiredSeparation * desiredSeparation;
    Float32 sx = 0.0f, sy = 0.0f, sz = 0.0f;
    UInt32 count = 0U;

    for ( size_t i = 0U; i < neighborPositions.size(); ++i )
    {
        const Float32 dx = currentPos.x - neighborPositions[ i ].x;
        const Float32 dy = currentPos.y - neighborPositions[ i ].y;
        const Float32 dz = currentPos.z - neighborPositions[ i ].z;
        const Float32 dSq = dx * dx + dy * dy + dz * dz;
        if ( dSq > 1e-8f && dSq < sepSq )
        {
            const Float32 d = static_cast< Float32 >( sqrt( dSq ) );
            const Float32 weight = 1.0f / d;
            sx += ( dx / d ) * weight;
            sy += ( dy / d ) * weight;
            sz += ( dz / d ) * weight;
            ++count;
        }
    }
    if ( 0U == count )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    const Float32 len = static_cast< Float32 >( sqrt( sx * sx + sy * sy + sz * sz ) );
    if ( len <= 1e-6f )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    const Float32 scale = maxSpeed / len;
    return MATH::TFloat32Vector3D( sx * scale, sy * scale, sz * scale );
}

MATH::TFloat32Vector3D
CBehaveSteering::Alignment( const GUCEF::vector< MATH::TFloat32Vector3D >& neighborVelocities,
                            Float32 maxSpeed )
{
    if ( neighborVelocities.empty() )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    Float32 vx = 0.0f, vy = 0.0f, vz = 0.0f;
    for ( size_t i = 0U; i < neighborVelocities.size(); ++i )
    {
        vx += neighborVelocities[ i ].x;
        vy += neighborVelocities[ i ].y;
        vz += neighborVelocities[ i ].z;
    }
    const Float32 inv = 1.0f / static_cast< Float32 >( neighborVelocities.size() );
    return ClampMagnitude( MATH::TFloat32Vector3D( vx * inv, vy * inv, vz * inv ), maxSpeed );
}

MATH::TFloat32Vector3D
CBehaveSteering::Cohesion( const MATH::TFloat32Vector3D& currentPos,
                           const GUCEF::vector< MATH::TFloat32Vector3D >& neighborPositions,
                           Float32 maxSpeed )
{
    if ( neighborPositions.empty() )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    Float32 cx = 0.0f, cy = 0.0f, cz = 0.0f;
    for ( size_t i = 0U; i < neighborPositions.size(); ++i )
    {
        cx += neighborPositions[ i ].x;
        cy += neighborPositions[ i ].y;
        cz += neighborPositions[ i ].z;
    }
    const Float32 inv = 1.0f / static_cast< Float32 >( neighborPositions.size() );
    return Seek( currentPos, MATH::TFloat32Vector3D( cx * inv, cy * inv, cz * inv ), maxSpeed );
}

MATH::TFloat32Vector3D
CBehaveSteering::AvoidCircleObstacles( const MATH::TFloat32Vector3D& currentPos,
                                       const MATH::TFloat32Vector3D& currentVel,
                                       Float32 agentRadius,
                                       Float32 lookAheadDistance,
                                       const GUCEF::vector< SBehaveSteeringCircleObstacle >& obstacles,
                                       Float32 maxForce )
{
    const Float32 vLen = static_cast< Float32 >( sqrt( currentVel.x * currentVel.x + currentVel.z * currentVel.z ) );
    if ( vLen <= 1e-5f || lookAheadDistance <= 0.0f || obstacles.empty() )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );

    const Float32 fx = currentVel.x / vLen;
    const Float32 fz = currentVel.z / vLen;
    Float32 bestT = lookAheadDistance + 1.0f;
    MATH::TFloat32Vector3D bestForce( 0.0f, 0.0f, 0.0f );

    for ( size_t i = 0U; i < obstacles.size(); ++i )
    {
        const Float32 combinedR = obstacles[ i ].radius + agentRadius;
        const Float32 ocx = obstacles[ i ].center.x - currentPos.x;
        const Float32 ocz = obstacles[ i ].center.z - currentPos.z;
        const Float32 proj = ocx * fx + ocz * fz;
        if ( proj < 0.0f || proj > lookAheadDistance )
            continue;
        const Float32 perpSq = ( ocx * ocx + ocz * ocz ) - proj * proj;
        if ( perpSq > combinedR * combinedR )
            continue;
        if ( proj < bestT )
        {
            bestT = proj;
            const Float32 px = currentPos.x + fx * proj - obstacles[ i ].center.x;
            const Float32 pz = currentPos.z + fz * proj - obstacles[ i ].center.z;
            Float32 pLen = static_cast< Float32 >( sqrt( px * px + pz * pz ) );
            Float32 ax = -fz;
            Float32 az = fx;
            if ( pLen > 1e-5f )
            {
                ax = px / pLen;
                az = pz / pLen;
            }
            const Float32 strength = maxForce * ( 1.0f - ( proj / lookAheadDistance ) );
            bestForce = MATH::TFloat32Vector3D( ax * strength, 0.0f, az * strength );
        }
    }
    return bestForce;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace BEHAVETREE */
} /* namespace GUCEF */
