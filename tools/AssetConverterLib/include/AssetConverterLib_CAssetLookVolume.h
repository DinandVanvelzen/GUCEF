/*
 *  AssetConverterLib: a volume that overrides the look of a scene inside its bounds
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

#ifndef ASSETCONVERTERLIB_CASSETLOOKVOLUME_H
#define ASSETCONVERTERLIB_CASSETLOOKVOLUME_H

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

#ifndef ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H
#include "AssetConverterLib_CAssetLookSettings.h"
#define ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H ? */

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
 *  A volume that overrides the look of the scene while the camera is inside it or near it (an Unreal PostProcessVolume
 *  with bounds, a Unity Volume with a collider). The volume sits on a node: the box or sphere is centred on the node and
 *  follows its orientation. The extents are the lengths along the right, up and forward axis of the node, so the
 *  normalisation only scales them. The settings blend in over 'blendDistance' outside the volume; of two volumes the one
 *  with the higher priority is applied later. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetLookVolume
{
    public:

    typedef GUCEF::vector< CAssetLookVolume > TLookVolumeVector;

    enum EShape
    {
        SHAPE_BOX = 0,
        SHAPE_SPHERE
    };

    /**
     *  How the weight of the volume falls off between its bounds and 'blendDistance' away from them: Unreal 1 - d / blend;
     *  Unity Volume of the render pipelines (URP, HDRP) 1 - d^2 / blend^2; Unity Post Processing v2 1 - (d / 2)^2 / blend^2
     */
    enum EFalloff
    {
        FALLOFF_LINEAR = 0,
        FALLOFF_QUADRATIC,
        FALLOFF_QUADRATIC_HALVED_DISTANCE
    };

    Int32 node;                     /**< the node the volume sits on */
    EShape shape;
    Float32 extents[ 3 ];           /**< full size, scene units; a sphere uses the first value as its diameter */
    Float32 blendDistance;          /**< scene units; 0: no blend */
    EFalloff falloff;
    Float32 priority;
    Float32 weight;                 /**< 0..1 */
    CAssetLookSettings settings;

    CAssetLookVolume( void );

    bool Serialize( CORE::CDataNode& data ) const;

    /** Reads what Serialize() writes; a value that is not there is the default */
    bool Deserialize( const CORE::CDataNode& data );

    /** Multiplies the extents and the blend distance */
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

#endif /* ASSETCONVERTERLIB_CASSETLOOKVOLUME_H ? */
