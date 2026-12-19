/*
 *  AssetConverterLib: a punctual light of the intermediate model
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

#ifndef ASSETCONVERTERLIB_CASSETLIGHT_H
#define ASSETCONVERTERLIB_CASSETLIGHT_H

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

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */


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
 *  A light of KHR_lights_punctual. It points along the forward axis of the coordinate system of the scene from the
 *  node that holds it; after the normalisation that is -Z, the glTF convention. Cone angles in radians, the range 0
 *  for no range. A rect light has a source width and height. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetLight
{
    public:

    /** How the light takes part in baked lighting */
    enum EBakeMode
    {
        BAKEMODE_REALTIME = 0,              /**< lights dynamically only (Unreal Movable, Unity Realtime) */
        BAKEMODE_MIXED,                     /**< direct light dynamic, indirect light and shadows baked (Unreal Stationary, Unity Mixed) */
        BAKEMODE_BAKED                      /**< baked only (Unreal Static, Unity Baked) */
    };

    CORE::CString name;
    TLightType type;
    Float32 colour[ 3 ];
    Float32 intensity;
    Float32 range;
    Float32 innerConeAngle;
    Float32 outerConeAngle;
    Float32 sourceWidth;                        /**< the size of a rect light, scene units; 0 for the other types */
    Float32 sourceHeight;
    Float32 sourceRadius;                       /**< the radius of the emitting surface of a point or spot light, scene units; 0: a point */
    Int32 lightProfile;                         /**< CAssetScene::lightProfiles (an IES profile: the candela distribution of the light), -1: none */
    Float32 profileBrightness;                  /**< multiplier on the profile, 1 by default; only used with a light profile */
    Int32 lightFunctionMaterial;                /**< CAssetScene::materials: a material with the domain lightFunction that modulates the light, -1: none */
    EBakeMode bakeMode;                         /**< how the light takes part in baked lighting; realtime by default */
    Int32 shadowChannel;                        /**< the channel of the shadow mask that holds the shadow of a mixed light; -1: none */

    CAssetLight( void );

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; the entries that are absent keep their value */
    bool Deserialize( const CORE::CDataNode& node );

    /** Scales the distances: the range and the source sizes */
    void ScaleDistances( Float32 scale );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETLIGHT_H ? */
