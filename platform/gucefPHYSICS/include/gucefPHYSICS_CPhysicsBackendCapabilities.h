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

#ifndef GUCEF_PHYSICS_CPHYSICSBACKENDCAPABILITIES_H
#define GUCEF_PHYSICS_CPHYSICSBACKENDCAPABILITIES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

#ifndef GUCEF_PHYSICS_ETYPES_H
#include "gucefPHYSICS_ETypes.h"
#define GUCEF_PHYSICS_ETYPES_H
#endif /* GUCEF_PHYSICS_ETYPES_H ? */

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

/** Bitmask of optional capabilities supported by a CPhysicsBackend (design §15.2) */
enum EPhysicsBackendFeatureFlags
{
    PHYSICSFEATURE_NONE               = 0       ,
    PHYSICSFEATURE_CONTINUOUS         = 1 << 0  ,
    PHYSICSFEATURE_CHARACTER          = 1 << 1  ,
    PHYSICSFEATURE_SENSORS            = 1 << 2  ,
    PHYSICSFEATURE_CONTACT_MODIFIER   = 1 << 3  ,
    PHYSICSFEATURE_STATE_SNAPSHOT     = 1 << 4  ,
    PHYSICSFEATURE_STATE_HASH         = 1 << 5  ,
    PHYSICSFEATURE_ASYNC_STEP         = 1 << 6  ,
    PHYSICSFEATURE_SLEEPING           = 1 << 7  ,
    PHYSICSFEATURE_DOF_LOCKS          = 1 << 8  ,
    PHYSICSFEATURE_ROLLING_RESISTANCE = 1 << 9  ,
    PHYSICSFEATURE_DEBUG_DRAW         = 1 << 10 ,
    PHYSICSFEATURE_FORCE_REPORTS      = 1 << 11 ,
    PHYSICSFEATURE_ALL                = 0x0FFF
};
typedef enum EPhysicsBackendFeatureFlags TPhysicsBackendFeatureFlags;

/*-------------------------------------------------------------------------*/

/** Bitmask of numeric kind pairs supported by a CPhysicsBackend (design §3.3, §15.2) */
enum EPhysicsKindPairFlags
{
    PHYSICSKINDPAIR_NONE        = 0      ,
    PHYSICSKINDPAIR_F32_F32     = 1 << 0 ,
    PHYSICSKINDPAIR_F32_F64     = 1 << 1 ,
    PHYSICSKINDPAIR_F64_F64     = 1 << 2 ,
    PHYSICSKINDPAIR_FIXED_FIXED = 1 << 3 ,
    PHYSICSKINDPAIR_ALL         = 0x0F
};
typedef enum EPhysicsKindPairFlags TPhysicsKindPairFlags;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Describes what kinds, shapes, joints, determinism classes and optional features
 *  a physics backend supports (design §4.11, §15.2).
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsBackendCapabilities
{
    public:

    CPhysicsBackendCapabilities( void );
    CPhysicsBackendCapabilities( const CPhysicsBackendCapabilities& src );
    ~CPhysicsBackendCapabilities();

    CPhysicsBackendCapabilities& operator=( const CPhysicsBackendCapabilities& src );

    void Clear( void );

    bool SupportsFeature( UInt32 featureFlag ) const;
    bool SupportsKindPair( UInt32 kindPairFlag ) const;
    bool SupportsShape( TPhysicsShapeType shapeType ) const;
    bool SupportsJoint( TPhysicsJointType jointType ) const;

    UInt32 m_supportedKindPairs;
    bool m_supports3D;
    bool m_supports2D;
    TPhysicsDeterminismClass m_determinismF32;
    TPhysicsDeterminismClass m_determinismF64;
    TPhysicsDeterminismClass m_determinismFixed;
    UInt32 m_supportedShapeMask;
    UInt32 m_supportedJointMask;
    UInt32 m_featureFlags;
    UInt32 m_maxLayers;
    bool m_supportsMultithreading;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSBACKENDCAPABILITIES_H ? */
