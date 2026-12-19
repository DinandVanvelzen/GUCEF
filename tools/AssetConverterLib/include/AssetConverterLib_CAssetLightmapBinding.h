/*
 *  the baked lighting of one placed mesh or instance batch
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

#ifndef ASSETCONVERTERLIB_CASSETLIGHTMAPBINDING_H
#define ASSETCONVERTERLIB_CASSETLIGHTMAPBINDING_H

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
 *  The baked lighting of one placed mesh (a node with a mesh) or of one instance batch: which lightmap page it samples with
 *  which scale and bias, the shadow map and the lights behind its channels, and the data that decodes the page. A value
 *  type. Serialize() writes the facts and the number of instance biases, the biases themselves are an array that the
 *  carriage keeps as a buffer; Deserialize() leaves them empty.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetLightmapBinding
{
    public:

    typedef GUCEF::vector< CAssetLightmapBinding > TLightmapBindingVector;
    typedef GUCEF::vector< Float32 > TFloatVector;

    Int32 node;                             /**< CAssetScene::nodes; -1: the binding is of an instance batch */
    Int32 instanceBatch;                    /**< CAssetScene::instanceBatches; -1: the binding is of a node */
    Int32 lod;                              /**< the mesh level of detail that the data belongs to (Unreal LOD index); 0 */
    Int32 page;                             /**< CAssetBakedLighting::pages; -1: no lightmap */
    Float32 scaleBias[ 4 ];                 /**< uv' = uv * xy + zw in the uv space of the intermediate */
    UInt32 uvSet;                           /**< the mesh uv set that holds the lightmap coordinate */
    Float32 coefficientScale[ 4 ][ 4 ];     /**< Unreal: decodes the coefficient texels; Unity: identity (1) */
    Float32 coefficientAdd[ 4 ][ 4 ];       /**< Unreal: decodes the coefficient texels; Unity: 0 */
    Int32 shadowPage;                       /**< CAssetBakedLighting::pages; -1: no shadow map */
    Float32 shadowScaleBias[ 4 ];
    Int32 shadowChannelLight[ 4 ];          /**< CAssetScene::lights per shadow map channel; -1: the channel is not used */
    Float32 invPenumbraSize[ 4 ];           /**< per shadow map channel */
    TFloatVector instanceBiases;            /**< 4 per instance: the lightmap uv bias xy and the shadow uv bias xy */
    bool usesProbes;                        /**< there is no valid lightmap: the probe field lights the mesh */

    CAssetLightmapBinding( void );

    /** The number of instances that the biases are for */
    UInt32 GetInstanceBiasCount( void ) const;

    /** Whether the arrays are consistent (a multiple of 4 biases); 'problem' says what is not */
    bool IsValid( CORE::CString& problem ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; the biases are left empty */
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

#endif /* ASSETCONVERTERLIB_CASSETLIGHTMAPBINDING_H ? */
