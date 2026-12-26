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

#ifndef GUCEF_PHYSICS_ETYPES_H
#define GUCEF_PHYSICS_ETYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_ETYPES_H
#include "gucefGEOMETRY_ETypes.h"
#define GUCEF_GEOMETRY_ETYPES_H
#endif /* GUCEF_GEOMETRY_ETYPES_H ? */

#ifdef __cplusplus

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::UInt8 UInt8;
typedef MATH::Int8 Int8;
typedef MATH::UInt16 UInt16;
typedef MATH::Int16 Int16;
typedef MATH::UInt32 UInt32;
typedef MATH::Int32 Int32;
typedef MATH::UInt64 UInt64;
typedef MATH::Int64 Int64;
typedef MATH::Float32 Float32;
typedef MATH::Float64 Float64;

/*-------------------------------------------------------------------------*/

/** Status codes returned by fallible gucefPHYSICS operations */
enum EPhysicsResult
{
    PHYSICSRESULT_SUCCESS = 0                     ,
    PHYSICSRESULT_INVALID_ARGUMENT                ,
    PHYSICSRESULT_NOT_FOUND                       ,
    PHYSICSRESULT_ALREADY_EXISTS                  ,
    PHYSICSRESULT_CAPACITY_REACHED                ,
    PHYSICSRESULT_OUT_OF_MEMORY                   ,
    PHYSICSRESULT_UNSUPPORTED                     ,
    PHYSICSRESULT_UNSUPPORTED_SHAPE_FOR_BODY_TYPE ,
    PHYSICSRESULT_STEP_IN_PROGRESS                ,
    PHYSICSRESULT_INVALID_STATE                   ,
    PHYSICSRESULT_SERIALIZATION_ERROR             ,
    PHYSICSRESULT_BACKEND_ERROR
};
typedef enum EPhysicsResult TPhysicsResult;

/*-------------------------------------------------------------------------*/

/** Motion class of a rigid body */
enum EPhysicsBodyType
{
    PHYSICSBODYTYPE_STATIC = 0 ,
    PHYSICSBODYTYPE_KINEMATIC  ,
    PHYSICSBODYTYPE_DYNAMIC
};
typedef enum EPhysicsBodyType TPhysicsBodyType;

/*-------------------------------------------------------------------------*/

/** Shape types; values index the narrowphase dispatch table */
enum EPhysicsShapeType
{
    PHYSICSSHAPE_UNKNOWN = 0  ,
    PHYSICSSHAPE_SPHERE       ,
    PHYSICSSHAPE_CAPSULE      ,
    PHYSICSSHAPE_BOX          ,
    PHYSICSSHAPE_CYLINDER     ,
    PHYSICSSHAPE_CONE         ,
    PHYSICSSHAPE_CONVEX_HULL  ,
    PHYSICSSHAPE_MESH         ,
    PHYSICSSHAPE_HEIGHTFIELD  ,
    PHYSICSSHAPE_PLANE        ,
    PHYSICSSHAPE_COMPOUND     ,
    PHYSICSSHAPE_MUTABLE_COMPOUND ,
    PHYSICSSHAPE_DECORATED    ,

    PHYSICSSHAPE_COUNT          /**< number of shape types, not a shape */
};
typedef enum EPhysicsShapeType TPhysicsShapeType;

/*-------------------------------------------------------------------------*/

/** Joint constraint types */
enum EPhysicsJointType
{
    PHYSICSJOINT_UNKNOWN = 0  ,
    PHYSICSJOINT_FIXED        ,
    PHYSICSJOINT_HINGE        ,
    PHYSICSJOINT_SLIDER       ,
    PHYSICSJOINT_BALL         ,
    PHYSICSJOINT_DISTANCE     ,
    PHYSICSJOINT_CONE_TWIST   ,
    PHYSICSJOINT_SIX_DOF      ,
    PHYSICSJOINT_MOTOR        ,
    PHYSICSJOINT_WHEEL        ,
    PHYSICSJOINT_TARGET       ,
    PHYSICSJOINT_GEAR         ,
    PHYSICSJOINT_PULLEY       ,
    PHYSICSJOINT_RACK_AND_PINION ,
    PHYSICSJOINT_SPLINE_PATH  ,

    PHYSICSJOINT_COUNT          /**< number of joint types, not a joint */
};
typedef enum EPhysicsJointType TPhysicsJointType;

/*-------------------------------------------------------------------------*/

/** Continuous collision detection mode for a body */
enum EPhysicsMotionQuality
{
    PHYSICSMOTION_DISCRETE = 0 ,
    PHYSICSMOTION_LINEAR_CAST
};
typedef enum EPhysicsMotionQuality TPhysicsMotionQuality;

/*-------------------------------------------------------------------------*/

/** Per-axis degree-of-freedom mask (translation and rotation in simulation-space axes) */
enum EPhysicsDofMask
{
    PHYSICSDOF_NONE          = 0      ,
    PHYSICSDOF_TRANSLATION_X = 1 << 0 ,
    PHYSICSDOF_TRANSLATION_Y = 1 << 1 ,
    PHYSICSDOF_TRANSLATION_Z = 1 << 2 ,
    PHYSICSDOF_ROTATION_X    = 1 << 3 ,
    PHYSICSDOF_ROTATION_Y    = 1 << 4 ,
    PHYSICSDOF_ROTATION_Z    = 1 << 5 ,
    PHYSICSDOF_TRANSLATION   = PHYSICSDOF_TRANSLATION_X | PHYSICSDOF_TRANSLATION_Y | PHYSICSDOF_TRANSLATION_Z ,
    PHYSICSDOF_ROTATION      = PHYSICSDOF_ROTATION_X | PHYSICSDOF_ROTATION_Y | PHYSICSDOF_ROTATION_Z ,
    PHYSICSDOF_PLANAR_2D     = PHYSICSDOF_TRANSLATION_X | PHYSICSDOF_TRANSLATION_Y | PHYSICSDOF_ROTATION_Z ,
    PHYSICSDOF_ALL           = PHYSICSDOF_TRANSLATION | PHYSICSDOF_ROTATION
};
typedef enum EPhysicsDofMask TPhysicsDofMask;

/*-------------------------------------------------------------------------*/

/** Material property combine rule; higher enumerator value takes precedence in a pair */
enum EPhysicsCombineRule
{
    PHYSICSCOMBINE_GEOMETRIC_MEAN = 0 ,
    PHYSICSCOMBINE_AVERAGE            ,
    PHYSICSCOMBINE_MINIMUM            ,
    PHYSICSCOMBINE_MULTIPLY           ,
    PHYSICSCOMBINE_MAXIMUM
};
typedef enum EPhysicsCombineRule TPhysicsCombineRule;

/*-------------------------------------------------------------------------*/

/** Per-collider behavior and event flags */
enum EPhysicsColliderFlags
{
    PHYSICSCOLLIDER_NONE                  = 0      ,
    PHYSICSCOLLIDER_DISABLED              = 1 << 0 ,
    PHYSICSCOLLIDER_SENSOR                = 1 << 1 ,
    PHYSICSCOLLIDER_SENSOR_DETECTS_STATIC = 1 << 2 ,
    PHYSICSCOLLIDER_CONTACT_EVENTS        = 1 << 3 ,
    PHYSICSCOLLIDER_HIT_EVENTS            = 1 << 4 ,
    PHYSICSCOLLIDER_SENSOR_EVENTS         = 1 << 5 ,
    PHYSICSCOLLIDER_MODIFY_CONTACTS       = 1 << 6 ,
    PHYSICSCOLLIDER_FORCE_REPORTS         = 1 << 7
};
typedef enum EPhysicsColliderFlags TPhysicsColliderFlags;

/*-------------------------------------------------------------------------*/

/** Per-body simulation and event flags */
enum EPhysicsBodyFlags
{
    PHYSICSBODY_NONE         = 0      ,
    PHYSICSBODY_ENABLE_SLEEP = 1 << 0 ,
    PHYSICSBODY_GYROSCOPIC   = 1 << 1 ,
    PHYSICSBODY_SLEEP_EVENTS = 1 << 2 ,
    PHYSICSBODY_MOVE_EVENTS  = 1 << 3 ,
    PHYSICSBODY_BULLET       = 1 << 4 ,
    PHYSICSBODY_START_ASLEEP = 1 << 5 ,
    PHYSICSBODY_DISABLED     = 1 << 6
};
typedef enum EPhysicsBodyFlags TPhysicsBodyFlags;

/*-------------------------------------------------------------------------*/

/** Determinism guarantee class of a world kind or backend */
enum EPhysicsDeterminismClass
{
    PHYSICSDETERMINISM_NONE = 0              ,
    PHYSICSDETERMINISM_SAME_BINARY           ,
    PHYSICSDETERMINISM_CROSS_PLATFORM_FLOAT  ,
    PHYSICSDETERMINISM_BITEXACT
};
typedef enum EPhysicsDeterminismClass TPhysicsDeterminismClass;

/*-------------------------------------------------------------------------*/

/** Simulation dimensionality */
enum EPhysicsDimension
{
    PHYSICSDIMENSION_3D = 0 ,
    PHYSICSDIMENSION_2D
};
typedef enum EPhysicsDimension TPhysicsDimension;

/*-------------------------------------------------------------------------*/

/** Authority mode for body replication hooks */
enum EPhysicsAuthority
{
    PHYSICSAUTHORITY_LOCAL_SIMULATED = 0 ,
    PHYSICSAUTHORITY_REMOTE_PROXY
};
typedef enum EPhysicsAuthority TPhysicsAuthority;

/*-------------------------------------------------------------------------*/

/** Flags describing cooked state and metadata of a physics shape */
enum EPhysicsShapeFlags
{
    PHYSICSSHAPEFLAG_NONE                  = 0      ,
    PHYSICSSHAPEFLAG_HAS_COOKED_DATA       = 1 << 0 ,
    PHYSICSSHAPEFLAG_ACTIVE_EDGES_COMPUTED = 1 << 1 ,
    PHYSICSSHAPEFLAG_DEGENERATE_FALLBACK   = 1 << 2
};
typedef enum EPhysicsShapeFlags TPhysicsShapeFlags;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* __cplusplus ? */

#endif /* GUCEF_PHYSICS_ETYPES_H ? */
