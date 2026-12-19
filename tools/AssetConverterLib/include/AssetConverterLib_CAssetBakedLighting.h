/*
 *  the baked lighting of a scene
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

#ifndef ASSETCONVERTERLIB_CASSETBAKEDLIGHTING_H
#define ASSETCONVERTERLIB_CASSETBAKEDLIGHTING_H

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

#ifndef ASSETCONVERTERLIB_CASSETLIGHTMAPPAGE_H
#include "AssetConverterLib_CAssetLightmapPage.h"
#define ASSETCONVERTERLIB_CASSETLIGHTMAPPAGE_H
#endif /* ASSETCONVERTERLIB_CASSETLIGHTMAPPAGE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLIGHTMAPBINDING_H
#include "AssetConverterLib_CAssetLightmapBinding.h"
#define ASSETCONVERTERLIB_CASSETLIGHTMAPBINDING_H
#endif /* ASSETCONVERTERLIB_CASSETLIGHTMAPBINDING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFLECTIONPROBE_H
#include "AssetConverterLib_CAssetReflectionProbe.h"
#define ASSETCONVERTERLIB_CASSETREFLECTIONPROBE_H
#endif /* ASSETCONVERTERLIB_CASSETREFLECTIONPROBE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLIGHTPROBEFIELD_H
#include "AssetConverterLib_CAssetLightProbeField.h"
#define ASSETCONVERTERLIB_CASSETLIGHTPROBEFIELD_H
#endif /* ASSETCONVERTERLIB_CASSETLIGHTPROBEFIELD_H ? */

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
 *  The baked lighting of a scene: lightmap pages and the placed meshes and instance batches that sample them, light
 *  probe fields and reflection probes. 'source' says where it comes from ("unreal", "unity" or "gucef" for a rebake);
 *  empty means the scene has none. Serialize() writes the facts, the arrays of bindings and probe fields are kept as
 *  buffers by the carriage (see CAssetLightmapBinding and CAssetLightProbeField); Deserialize() makes one entry per
 *  entry that was written, without the arrays. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetBakedLighting
{
    public:

    CORE::CString source;                                       /**< "unreal", "unity" or "gucef"; empty: none */
    CAssetLightmapPage::TLightmapPageVector pages;
    CAssetLightmapBinding::TLightmapBindingVector bindings;
    CAssetReflectionProbe::TReflectionProbeVector reflectionProbes;
    CAssetLightProbeField::TLightProbeFieldVector probeFields;
    Float32 reflectionIntensity;                                /**< Unity RenderSettings reflection intensity; 1 */
    CORE::CDataNode notConverted;                               /**< what the source has and this model has no place for (static shadow depth maps, realtime GI data, low quality data), for the report */

    CAssetBakedLighting( void );

    /** Whether the scene has no baked lighting at all */
    bool IsEmpty( void ) const;

    /**
     *  Whether the indices are consistent: the pages of the bindings, the arrays of every binding and probe field;
     *  'problem' says what is not. 'nodeCount' is the number of nodes of the scene (0: the node indices are not checked)
     */
    bool IsValid( CORE::CString& problem, UInt32 nodeCount = 0 ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; false when an entry cannot be read (the entries that can be are kept) */
    bool Deserialize( const CORE::CDataNode& node );

    /** Scales the distances of the reflection probes and the probe fields */
    void ScaleDistances( Float32 scale );

    /** Converts the reflection probes and the probe fields to another coordinate system, see CAssetLightProbeField::ConvertSpace */
    void ConvertSpace( const Float32 p[ 9 ], Float32 scale );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETBAKEDLIGHTING_H ? */
