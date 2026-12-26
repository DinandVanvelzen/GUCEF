/*
 *  gucefSCENE: GUCEF unified entity, component, hierarchy, and prefab scene model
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

#ifndef GUCEF_SCENE_CSCENESTATEHASHER_H
#define GUCEF_SCENE_CSCENESTATEHASHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_FIXEDPOINT_H
#include "gucefMATH_fixedpoint.h"
#define GUCEF_MATH_FIXEDPOINT_H
#endif /* GUCEF_MATH_FIXEDPOINT_H ? */

#ifndef GUCEF_SCENE_MACROS_H
#include "gucefSCENE_macros.h"
#define GUCEF_SCENE_MACROS_H
#endif /* GUCEF_SCENE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Deterministic 64-bit FNV-1a state hasher for lockstep desync detection and snapshots.
 *  Mirrors GUCEF::PHYSICS::CPhysicsStateHasher.
 */
class GUCEF_SCENE_PUBLIC_CPP CSceneStateHasher
{
    public:

    CSceneStateHasher( void );

    void   Reset( void );
    void   UpdateBytes( const void* data, UInt32 byteCount );
    void   UpdateUInt8( UInt8 v );
    void   UpdateUInt32( UInt32 v );
    void   UpdateUInt64( UInt64 v );
    void   UpdateInt32( Int32 v );
    void   UpdateInt64( Int64 v );
    void   UpdateBool( bool v );
    void   UpdateFloat32( Float32 v );
    void   UpdateFloat64( Float64 v );
    void   UpdateFixed32_32( const MATH::TFixed32_32& v );

    UInt64 GetHash( void ) const { return m_hash; }

    private:

    UInt64 m_hash;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_CSCENESTATEHASHER_H ? */
