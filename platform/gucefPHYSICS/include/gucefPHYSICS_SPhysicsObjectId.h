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

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H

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
 *  Generational handle identifying a world-owned physics object (body, joint, collider).
 *  'index' addresses the world's record arrays; 'generation' detects stale handles after reuse.
 */
// GUCEF_STRUCT_JUSTIFIED: trivial two-integer generational handle value type passed by value across physics APIs
struct SPhysicsObjectId
{
    UInt32 index;
    UInt32 generation;

    static GUCEF_PHYSICS_FORCE_INLINE SPhysicsObjectId Invalid( void )
    {
        SPhysicsObjectId id;
        id.index = GUCEF_UINT32MAX;
        id.generation = 0;
        return id;
    }

    static GUCEF_PHYSICS_FORCE_INLINE SPhysicsObjectId Make( UInt32 idx, UInt32 gen )
    {
        SPhysicsObjectId id;
        id.index = idx;
        id.generation = gen;
        return id;
    }

    GUCEF_PHYSICS_FORCE_INLINE bool IsValid( void ) const
    {
        return GUCEF_UINT32MAX != index;
    }

    GUCEF_PHYSICS_FORCE_INLINE bool operator==( const SPhysicsObjectId& other ) const
    {
        return index == other.index && generation == other.generation;
    }

    GUCEF_PHYSICS_FORCE_INLINE bool operator!=( const SPhysicsObjectId& other ) const
    {
        return !( *this == other );
    }

    GUCEF_PHYSICS_FORCE_INLINE bool operator<( const SPhysicsObjectId& other ) const
    {
        if ( index != other.index )
            return index < other.index;
        return generation < other.generation;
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

#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */
