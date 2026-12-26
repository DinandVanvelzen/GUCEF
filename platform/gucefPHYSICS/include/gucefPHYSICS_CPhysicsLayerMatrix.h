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

#ifndef GUCEF_PHYSICS_CPHYSICSLAYERMATRIX_H
#define GUCEF_PHYSICS_CPHYSICSLAYERMATRIX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
namespace CORE {
class CDataNode;
}
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Symmetric 64 x 64 collision layer bit matrix with optional human-readable layer names.
 *  By default every layer collides with every other layer.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsLayerMatrix
{
    public:

    enum { MaxLayers = 64 };

    CPhysicsLayerMatrix( void );
    CPhysicsLayerMatrix( const CPhysicsLayerMatrix& src );
    ~CPhysicsLayerMatrix();

    CPhysicsLayerMatrix& operator=( const CPhysicsLayerMatrix& src );

    bool operator==( const CPhysicsLayerMatrix& other ) const;
    bool operator!=( const CPhysicsLayerMatrix& other ) const;

    /** Resets every pair to collide (true) or not collide (false); layer names are preserved */
    void SetAll( bool collides );

    /** Sets symmetric collision between layerA and layerB; returns false when either index >= MaxLayers */
    bool SetCollides( UInt32 layerA, UInt32 layerB, bool collides );

    /** Returns true when layerA and layerB are both in [0, 63] and their matrix bit is set */
    bool Collides( UInt32 layerA, UInt32 layerB ) const;

    /** Returns the 64-bit collision mask for the given layer (0 if out of range) */
    UInt64 GetLayerMask( UInt32 layer ) const;

    /** Sets the full collision mask for a layer, updating partner rows symmetrically */
    bool SetLayerMask( UInt32 layer, UInt64 mask );

    /** Sets the optional tool/display name of a layer */
    bool SetLayerName( UInt32 layer, const CORE::CString& name );

    /** Returns the name of a layer (empty string if unnamed or out of range) */
    const CORE::CString& GetLayerName( UInt32 layer ) const;

    /** Searches named layers; returns true and writes layerIndex when found */
    bool FindLayerByName( const CORE::CString& name, UInt32& layerIndex ) const;

    /** Exact DataNode serialization; masks are encoded as fixed 16-hex-digit strings */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Exact DataNode deserialization; target is unchanged on failure */
    bool Deserialize( const CORE::CDataNode& node );

    /** Formats a 64-bit mask as an exact lowercase 0x-prefixed 16-hex-digit string */
    static CORE::CString FormatMaskHex( UInt64 mask );

    /** Parses a 0x-prefixed (or plain) hex mask string into outMask */
    static bool ParseMaskHex( const CORE::CString& text, UInt64& outMask );

    private:

    UInt64 m_rows[ MaxLayers ];
    CORE::CString m_names[ MaxLayers ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSLAYERMATRIX_H ? */
