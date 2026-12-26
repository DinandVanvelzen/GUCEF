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

#ifndef GUCEF_PHYSICS_SPHYSICSCOLLISIONFILTER_H
#define GUCEF_PHYSICS_SPHYSICSCOLLISIONFILTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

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

/**
 *  Per-collider collision filtering tuple:
 *  - 'layer': collision layer index in [0, 63] tested against CPhysicsLayerMatrix.
 *  - 'group': non-zero equal group IDs never collide with one another.
 *  - 'flags': bitmask of TPhysicsColliderFlags.
 */
// GUCEF_STRUCT_JUSTIFIED: trivial POD filter tuple stored inline per collider record
struct SPhysicsCollisionFilter
{
    UInt32 layer;
    UInt32 group;
    UInt32 flags;

    static GUCEF_PHYSICS_FORCE_INLINE SPhysicsCollisionFilter Default( void )
    {
        SPhysicsCollisionFilter filter;
        filter.layer = 0;
        filter.group = 0;
        filter.flags = PHYSICSCOLLIDER_NONE;
        return filter;
    }

    GUCEF_PHYSICS_FORCE_INLINE bool operator==( const SPhysicsCollisionFilter& other ) const
    {
        return layer == other.layer && group == other.group && flags == other.flags;
    }

    GUCEF_PHYSICS_FORCE_INLINE bool operator!=( const SPhysicsCollisionFilter& other ) const
    {
        return !( *this == other );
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

#endif /* GUCEF_PHYSICS_SPHYSICSCOLLISIONFILTER_H ? */
