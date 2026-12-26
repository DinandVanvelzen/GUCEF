/*
 *  AssetConverterLib: the summary of an asset for the sidecar and the fidelity tests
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

#ifndef ASSETCONVERTERLIB_CASSETSCENESUMMARY_H
#define ASSETCONVERTERLIB_CASSETSCENESUMMARY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */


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
 *  The summary of an asset that the sidecar holds and the fidelity tests compare: the counts of everything, the bounds
 *  of the geometry as the nodes place it (bind pose), the bones and the length of every clip.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetSceneSummary
{
    public:

    class SClip
    {
        public:

        CORE::CString name;
        Float32 duration;
        bool loop;
        UInt32 eventCount;
        UInt32 syncMarkerCount;
    
        SClip( void ) : name(), duration( 0.0f ), loop( false ), eventCount( 0 ), syncMarkerCount( 0 ) {}
    };
    typedef GUCEF::vector< SClip > TClipVector;
    typedef GUCEF::map< CORE::CString, UInt32 > TKindCountMap;

    UInt32 nodeCount;
    UInt32 meshCount;
    UInt32 subMeshCount;
    UInt32 vertexCount;
    UInt32 triangleCount;
    UInt32 materialCount;
    UInt32 textureCount;
    UInt32 skinCount;
    UInt32 boneCount;               /**< the joints of all skins, each node counted once */
    UInt32 morphTargetCount;
    UInt32 colliderCount;
    UInt32 lodGroupCount;
    UInt32 lodLevelCount;
    UInt32 lightCount;
    UInt32 prefabCount;
    UInt32 particleSystemCount;     /**< written only when there are particle systems */
    UInt32 audioEffectCount;        /**< written only when there are audio effects */
    UInt32 terrainCount;            /**< written only when there are terrains */
    UInt32 terrainLayerCount;       /**< the layers of all terrains; written only when there are terrains */
    UInt32 terrainDetailLayerCount; /**< the detail layers of all terrains; written only when there are any */
    UInt32 terrainGrassMapCount;    /**< the grass maps of all terrains; written only when there are any */
    UInt32 foliageTypeCount;        /**< written only when there are foliage types */
    UInt32 grassTypeCount;          /**< written only when there are grass types */
    UInt32 instanceBatchCount;      /**< written only when there are instance batches */
    UInt32 instanceCount;           /**< the instances of all batches; written only when there are instance batches */
    UInt32 cameraCount;             /**< written only when there are cameras */
    UInt32 sequenceCount;           /**< written only when there are sequences */
    UInt32 decalCount;              /**< written only when there are decals */
    UInt32 physicalMaterialCount;   /**< written only when there are physical materials ("physicalMaterials") */
    UInt32 subsurfaceProfileCount;  /**< written only when there are subsurface profiles ("subsurfaceProfiles") */
    UInt32 lightProfileCount;       /**< written only when there are light profiles ("lightProfiles") */
    UInt32 parameterCollectionCount;    /**< written only when there are parameter collections ("parameterCollections") */
    UInt32 curveCount;              /**< written only when there are curves ("curves") */
    UInt32 materialGraphCount;      /**< written only when there are material graphs ("materialGraphs") */
    UInt32 lookVolumeCount;         /**< written only when there are look volumes */
    UInt32 runtimeVirtualTextureVolumeCount;    /**< written only when there are runtime virtual texture volumes */
    UInt32 clothCount;              /**< written only when there are cloth simulations */
    UInt32 groomCount;              /**< written only when there are grooms */
    UInt32 groomStrandCount;        /**< the strands of all grooms ("groomStrands"); written only when there are grooms */
    UInt32 rigLogicCount;           /**< written only when there are facial rig logics */
    UInt32 lightmapPageCount;       /**< the lightmap pages of the baked lighting ("lightmapPages"); written only when there are any */
    UInt32 lightmapBindingCount;    /**< the bindings of nodes and instance batches to pages ("lightmapBindings"); written only when there are any */
    UInt32 lightProbeFieldCount;    /**< the light probe fields ("lightProbeFields"); written only when there are any */
    UInt32 lightProbeCount;         /**< the probes of all fields ("lightProbes"); written only when there are fields */
    UInt32 reflectionProbeCount;    /**< the baked reflection probes ("reflectionProbes"); written only when there are any */
    UInt32 dataObjectCount;         /**< written only when there are data objects */
    TKindCountMap dataObjectKinds;  /**< the data objects per kind ("dataObjectKinds"); written only when there are data objects */
    bool hasBounds;
    Float32 boundsMin[ 3 ];
    Float32 boundsMax[ 3 ];
    TClipVector clips;

    CAssetSceneSummary( void );

    void Compute( const CAssetScene& scene );

    bool Serialize( CORE::CDataNode& node ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETSCENESUMMARY_H ? */
