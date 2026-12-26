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

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_FIXEDPOINT_H
#include "gucefMATH_fixedpoint.h"
#define GUCEF_MATH_FIXEDPOINT_H
#endif /* GUCEF_MATH_FIXEDPOINT_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Streaming FNV-1a 64-bit hasher over canonical little-endian physics state bytes (design §14.3).
 *  Normalizes negative zero (-0.0) to positive zero (+0.0) for IEEE floats and hashes raw Q32.32
 *  integers directly for fixed-point determinism verification.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsStateHasher
{
    public:

    static const UInt64 OffsetBasis = 14695981039346656037ULL;
    static const UInt64 FnvPrime    = 1099511628211ULL;

    CPhysicsStateHasher( void );
    ~CPhysicsStateHasher();

    void Reset( void );

    void UpdateBytes( const void* data, UInt32 byteCount );
    void UpdateBool( bool value );
    void UpdateUInt8( UInt8 value );
    void UpdateUInt32( UInt32 value );
    void UpdateInt32( Int32 value );
    void UpdateUInt64( UInt64 value );
    void UpdateInt64( Int64 value );

    void UpdateScalar( Float32 value );
    void UpdateScalar( Float64 value );
    void UpdateScalar( const MATH::TFixed32_32& value );

    UInt64 GetHash( void ) const { return m_hash; }

    private:

    UInt64 m_hash;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */
