/*
 *  AssetConverterLib: library with the asset conversion pipeline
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

#ifndef ASSETCONVERTERLIB_CASSETTERRAINLAYER_H
#define ASSETCONVERTERLIB_CASSETTERRAINLAYER_H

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

#ifndef ASSETCONVERTERLIB_CASSETTEXTURE_H
#include "AssetConverterLib_CAssetTexture.h"
#define ASSETCONVERTERLIB_CASSETTEXTURE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTURE_H ? */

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
 *  A painted layer of a terrain (CAssetTerrain): the surface of the layer as a material of the scene and the weight of
 *  the layer at every vertex of the grid of the terrain. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetTerrainLayer
{
    public:

    typedef GUCEF::vector< CAssetTerrainLayer > TLayerVector;

    CORE::CString name;                 /**< the name of the layer in the source */
    Int32 material;                     /**< index into CAssetScene::materials: the surface of the layer; -1: none */
    CORE::CString materialName;         /**< written by the sidecar: finds the material again after the glTF round trip */
    Float32 repeatLength[ 2 ];          /**< world length of one repeat of the layer textures along the columns and the rows */
    Float32 offset[ 2 ];                /**< world offset of the layer textures along the columns and the rows */
    Float32 rotation;                   /**< radians, the rotation of the layer textures */
    CAssetTexture weights;              /**< 8 bit single channel picture, one texel per vertex (columns x rows), 255: full weight */
    CAssetTexture height;               /**< optional 8 bit single channel picture, R = height 0..1, sampled at the repeat of the layer; no sources: none */
    Float32 heightTransition;           /**< TERRAINBLEND_HEIGHTTRANSITION: the width of the transition band, unitless in the 0..1 height space */
    TTerrainBlendMode blendMode;
    bool noWeightBlend;                 /**< the weight of the layer does not take part in the normalisation of the weights */
    Int32 physicalMaterial;             /**< index into CAssetScene::physicalMaterials: the contact properties of the ground of the layer; -1: none (written only when set) */
    CORE::CDataNode extras;             /**< facts of the source: the layer info, the physical material, the grass types */

    CAssetTerrainLayer( void );

    /** Writes the attributes, the "weights" texture, the "height" texture (only with sources) and the "extras" */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; false for an unknown blend mode or an unreadable weights texture */
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETTERRAINLAYER_H ? */
