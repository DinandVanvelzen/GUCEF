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

#ifndef GUCEF_PHYSICS_PHYSICSEVENTRECORDS_H
#define GUCEF_PHYSICS_PHYSICSEVENTRECORDS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_POINTS_H
#include "gucefMATH_points.h"
#define GUCEF_MATH_POINTS_H
#endif /* GUCEF_MATH_POINTS_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      ENUMERATIONS                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EPhysicsContactEndReason
{
    PHYSICSCONTACTEND_SEPARATED = 0      ,
    PHYSICSCONTACTEND_COLLIDER_REMOVED   ,
    PHYSICSCONTACTEND_BODY_REMOVED       ,
    PHYSICSCONTACTEND_FILTERED
};
typedef enum EPhysicsContactEndReason TPhysicsContactEndReason;

enum EPhysicsJointBreakReason
{
    PHYSICSJOINTBREAK_FORCE = 0          ,
    PHYSICSJOINTBREAK_TORQUE             ,
    PHYSICSJOINTBREAK_BODY_REMOVED
};
typedef enum EPhysicsJointBreakReason TPhysicsJointBreakReason;

/*-------------------------------------------------------------------------//
//                                                                         //
//      EVENT RECORD TYPES                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Recorded when a contact manifold gains its first touching point (design §11.1) */
template < typename T, typename TPosition = T >
// GUCEF_STRUCT_JUSTIFIED: plain batched contact begin event record POD
struct SPhysicsContactBeginRecord
{
    UInt64 pairKey;
    SPhysicsObjectId bodyIdA;
    SPhysicsObjectId bodyIdB;
    SPhysicsObjectId colliderIdA;
    SPhysicsObjectId colliderIdB;
    UInt64 userIdA;
    UInt64 userIdB;
    MATH::CTVector3D< T > normal;
    UInt32 pointCount;
    MATH::CTPoint3D< TPosition > points[ 4 ];
    T separations[ 4 ];

    SPhysicsContactBeginRecord( void )
        : pairKey( 0 )
        , bodyIdA( SPhysicsObjectId::Invalid() )
        , bodyIdB( SPhysicsObjectId::Invalid() )
        , colliderIdA( SPhysicsObjectId::Invalid() )
        , colliderIdB( SPhysicsObjectId::Invalid() )
        , userIdA( 0 )
        , userIdB( 0 )
        , normal()
        , pointCount( 0 )
    {
        for ( UInt32 i = 0; i < 4U; ++i )
            separations[ i ] = MATH::CTNumericTraits< T >::Zero();
    }
};

/*-------------------------------------------------------------------------*/

/** Recorded when a touching contact ends (design §11.1) */
// GUCEF_STRUCT_JUSTIFIED: plain batched contact end event record POD
struct SPhysicsContactEndRecord
{
    UInt64 pairKey;
    SPhysicsObjectId bodyIdA;
    SPhysicsObjectId bodyIdB;
    SPhysicsObjectId colliderIdA;
    SPhysicsObjectId colliderIdB;
    UInt64 userIdA;
    UInt64 userIdB;
    TPhysicsContactEndReason reason;

    SPhysicsContactEndRecord( void )
        : pairKey( 0 )
        , bodyIdA( SPhysicsObjectId::Invalid() )
        , bodyIdB( SPhysicsObjectId::Invalid() )
        , colliderIdA( SPhysicsObjectId::Invalid() )
        , colliderIdB( SPhysicsObjectId::Invalid() )
        , userIdA( 0 )
        , userIdB( 0 )
        , reason( PHYSICSCONTACTEND_SEPARATED )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Recorded once per contact per step when approach speed exceeds hitEventThreshold */
template < typename T, typename TPosition = T >
// GUCEF_STRUCT_JUSTIFIED: plain batched hit event record POD
struct SPhysicsHitRecord
{
    UInt64 pairKey;
    SPhysicsObjectId bodyIdA;
    SPhysicsObjectId bodyIdB;
    SPhysicsObjectId colliderIdA;
    SPhysicsObjectId colliderIdB;
    UInt64 userIdA;
    UInt64 userIdB;
    MATH::CTPoint3D< TPosition > point;
    MATH::CTVector3D< T > normal;
    T approachSpeed;
    UInt32 materialIdA;
    UInt32 materialIdB;

    SPhysicsHitRecord( void )
        : pairKey( 0 )
        , bodyIdA( SPhysicsObjectId::Invalid() )
        , bodyIdB( SPhysicsObjectId::Invalid() )
        , colliderIdA( SPhysicsObjectId::Invalid() )
        , colliderIdB( SPhysicsObjectId::Invalid() )
        , userIdA( 0 )
        , userIdB( 0 )
        , point()
        , normal()
        , approachSpeed( MATH::CTNumericTraits< T >::Zero() )
        , materialIdA( 0 )
        , materialIdB( 0 )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Per-manifold contact force report emitted when PHYSICSCOLLIDER_FORCE_REPORTS is set */
template < typename T, typename TPosition = T >
// GUCEF_STRUCT_JUSTIFIED: plain batched contact force report POD
struct SPhysicsContactForceReport
{
    UInt64 pairKey;
    SPhysicsObjectId bodyIdA;
    SPhysicsObjectId bodyIdB;
    SPhysicsObjectId colliderIdA;
    SPhysicsObjectId colliderIdB;
    UInt64 userIdA;
    UInt64 userIdB;
    MATH::CTVector3D< T > normal;
    T normalImpulse;
    T tangentImpulse;
    MATH::CTVector3D< T > force;
    T totalForceMagnitude;
    MATH::CTPoint3D< TPosition > weightedPoint;
    UInt32 pointCount;
    T pointNormalImpulses[ 4 ];

    SPhysicsContactForceReport( void )
        : pairKey( 0 )
        , bodyIdA( SPhysicsObjectId::Invalid() )
        , bodyIdB( SPhysicsObjectId::Invalid() )
        , colliderIdA( SPhysicsObjectId::Invalid() )
        , colliderIdB( SPhysicsObjectId::Invalid() )
        , userIdA( 0 )
        , userIdB( 0 )
        , normal()
        , normalImpulse( MATH::CTNumericTraits< T >::Zero() )
        , tangentImpulse( MATH::CTNumericTraits< T >::Zero() )
        , force()
        , totalForceMagnitude( MATH::CTNumericTraits< T >::Zero() )
        , weightedPoint()
        , pointCount( 0 )
    {
        for ( UInt32 i = 0; i < 4U; ++i )
            pointNormalImpulses[ i ] = MATH::CTNumericTraits< T >::Zero();
    }
};

/*-------------------------------------------------------------------------*/

/** Recorded when a sensor overlap starts or ends */
// GUCEF_STRUCT_JUSTIFIED: plain batched sensor event record POD
struct SPhysicsSensorEventRecord
{
    UInt64 pairKey;
    SPhysicsObjectId sensorBodyId;
    SPhysicsObjectId sensorColliderId;
    UInt64 sensorUserId;
    SPhysicsObjectId otherBodyId;
    SPhysicsObjectId otherColliderId;
    UInt64 otherUserId;
    bool beginOverlap;

    SPhysicsSensorEventRecord( void )
        : pairKey( 0 )
        , sensorBodyId( SPhysicsObjectId::Invalid() )
        , sensorColliderId( SPhysicsObjectId::Invalid() )
        , sensorUserId( 0 )
        , otherBodyId( SPhysicsObjectId::Invalid() )
        , otherColliderId( SPhysicsObjectId::Invalid() )
        , otherUserId( 0 )
        , beginOverlap( false )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Recorded when a body changes sleep state (requires PHYSICSBODY_SLEEP_EVENTS) */
// GUCEF_STRUCT_JUSTIFIED: plain batched body sleep event record POD
struct SPhysicsBodySleepRecord
{
    SPhysicsObjectId bodyId;
    UInt64 userId;
    bool asleep;

    SPhysicsBodySleepRecord( void )
        : bodyId( SPhysicsObjectId::Invalid() )
        , userId( 0 )
        , asleep( false )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Recorded when a body moves during a step (requires PHYSICSBODY_MOVE_EVENTS) */
template < typename T, typename TPosition = T >
// GUCEF_STRUCT_JUSTIFIED: plain batched body move event record POD
struct SPhysicsBodyMoveRecord
{
    SPhysicsObjectId bodyId;
    UInt64 userId;
    MATH::CTTransform3D< T, TPosition > transform;

    SPhysicsBodyMoveRecord( void )
        : bodyId( SPhysicsObjectId::Invalid() )
        , userId( 0 )
        , transform()
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Recorded when a joint breaks or its attached body is removed */
template < typename T >
// GUCEF_STRUCT_JUSTIFIED: plain batched joint break event record POD
struct SPhysicsJointBreakRecord
{
    SPhysicsObjectId jointId;
    UInt64 userId;
    TPhysicsJointBreakReason reason;
    T impulse;

    SPhysicsJointBreakRecord( void )
        : jointId( SPhysicsObjectId::Invalid() )
        , userId( 0 )
        , reason( PHYSICSJOINTBREAK_FORCE )
        , impulse( MATH::CTNumericTraits< T >::Zero() )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Mutable contact parameters passed to CTContactModifier::OnContactBegin */
template < typename T, typename TPosition = T >
// GUCEF_STRUCT_JUSTIFIED: plain contact modification parameter struct POD
struct SPhysicsContactModification
{
    SPhysicsObjectId bodyIdA;
    SPhysicsObjectId bodyIdB;
    SPhysicsObjectId colliderIdA;
    SPhysicsObjectId colliderIdB;
    UInt64 userIdA;
    UInt64 userIdB;
    MATH::CTVector3D< T > normal;
    T friction;
    T restitution;
    T rollingResistance;
    MATH::CTVector3D< T > surfaceVelocity;
    bool enabled;

    SPhysicsContactModification( void )
        : bodyIdA( SPhysicsObjectId::Invalid() )
        , bodyIdB( SPhysicsObjectId::Invalid() )
        , colliderIdA( SPhysicsObjectId::Invalid() )
        , colliderIdB( SPhysicsObjectId::Invalid() )
        , userIdA( 0 )
        , userIdB( 0 )
        , normal()
        , friction( MATH::CTNumericTraits< T >::Zero() )
        , restitution( MATH::CTNumericTraits< T >::Zero() )
        , rollingResistance( MATH::CTNumericTraits< T >::Zero() )
        , surfaceVelocity()
        , enabled( true )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_PHYSICSEVENTRECORDS_H ? */
