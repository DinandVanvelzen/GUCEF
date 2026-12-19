/*
 *  AssetConverterLib: a physical material, the contact properties of a surface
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

#ifndef ASSETCONVERTERLIB_CASSETPHYSICALMATERIAL_H
#define ASSETCONVERTERLIB_CASSETPHYSICALMATERIAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How a surface behaves on contact: friction, bounciness and density, with how two surfaces combine their values. The
 *  physical materials of Unreal and the physics materials of Unity both become this. A value type; the cooked
 *  ".gupphysmat" file is the object that Serialize() writes with the members "format": "gupphysmat" and "version": 1.
 *
 *  - staticFriction, dynamicFriction: the friction coefficients of a body at rest and of a sliding body. A source that
 *    has no separate static value (Unreal stores 0 for "use the friction") gives the dynamic value as the static one;
 *  - restitution: the bounciness, 0 for no bounce and 1 for a perfectly elastic contact;
 *  - density: kg/m3 (Unreal stores g/cm3: 1.0 is water);
 *  - frictionCombine, restitutionCombine: how the values of the two surfaces of a contact combine: "average",
 *    "minimum", "multiply" or "maximum" (the names of KHR_physics_rigid_bodies);
 *  - surfaceType: the name of the surface class of the game (footstep and impact effects pick by it), empty for the default.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetPhysicalMaterial
{
    public:

    typedef GUCEF::vector< CAssetPhysicalMaterial > TPhysicalMaterialVector;

    CORE::CString name;
    CORE::CString source;                   /**< "unreal", "unity" or empty */
    Float32 staticFriction;
    Float32 dynamicFriction;
    Float32 restitution;
    Float32 density;                        /**< kg/m3 */
    CORE::CString frictionCombine;
    CORE::CString restitutionCombine;
    CORE::CString surfaceType;

    CAssetPhysicalMaterial( void );

    /** Whether the text is a combine mode that this class knows */
    static bool IsCombineMode( const CORE::CString& mode );

    /** Whether the values make a material: known combine modes, no negative friction, restitution or density */
    bool IsValid( CORE::CString& problem ) const;

    /** Writes every member, so a reader needs no defaults */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; a member that is not there is the default */
    bool Deserialize( const CORE::CDataNode& node );

    /** Whether the two describe the same contact behaviour: every value; the names and the sources are not compared */
    bool HasSameValues( const CAssetPhysicalMaterial& other ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETPHYSICALMATERIAL_H ? */
