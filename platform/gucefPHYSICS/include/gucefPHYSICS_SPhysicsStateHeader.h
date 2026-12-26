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

#ifndef GUCEF_PHYSICS_SPHYSICSSTATEHEADER_H
#define GUCEF_PHYSICS_SPHYSICSSTATEHEADER_H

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
 *  Fixed-layout binary snapshot header for CTPhysicsWorld::WriteState / ReadState (design §14.2).
 *  Serialized explicitly field-by-field in little-endian order.
 */
// GUCEF_STRUCT_JUSTIFIED: plain fixed-field binary header aggregate
struct SPhysicsStateHeader
{
    enum
    {
        MagicNumber          = 0x59485047U,  /**< "GPHY" little-endian */
        CurrentFormatVersion = 1U,
        SerializedByteSize   = 56U
    };

    enum EKindId
    {
        KINDID_UNKNOWN         = 0U,
        KINDID_FLOAT32_FLOAT32 = 1U,
        KINDID_FLOAT32_FLOAT64 = 2U,
        KINDID_FLOAT64_FLOAT64 = 3U,
        KINDID_FIXED32_32      = 4U
    };

    UInt32 magic;
    UInt32 formatVersion;
    UInt32 kindId;
    UInt32 reserved;
    UInt64 stepCount;
    UInt32 bodyCount;
    UInt32 solverSetCount;
    UInt32 contactCount;
    UInt32 jointCount;
    UInt64 payloadBytes;
    UInt64 stateHash;

    SPhysicsStateHeader( void )
        : magic( MagicNumber )
        , formatVersion( CurrentFormatVersion )
        , kindId( KINDID_UNKNOWN )
        , reserved( 0 )
        , stepCount( 0 )
        , bodyCount( 0 )
        , solverSetCount( 0 )
        , contactCount( 0 )
        , jointCount( 0 )
        , payloadBytes( 0 )
        , stateHash( 0 )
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

#endif /* GUCEF_PHYSICS_SPHYSICSSTATEHEADER_H ? */
