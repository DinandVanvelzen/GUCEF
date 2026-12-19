/*
 *  assetpluginUNITY: the contents of a TerrainData asset of Unity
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATA_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a TerrainData asset of Unity holds, in plain members: the heights, the holes, the layers with their weights,
 *  the density of the painted details and the trees. CUnityTerrainDataReader fills it. The nested classes are plain
 *  records of one entry of the asset.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityTerrainData
{
    public:

    /** A layer: a TerrainLayer asset, or, before 2018.3, a SplatPrototype */
    class SLayer
    {
        public:
        CUnityReference terrainLayer;
        bool isLegacySplat;
        CORE::CDataNode legacySplat;        /**< the SplatPrototype mapping */
        SLayer( void );
    };

    /** A prototype of the painted details */
    class SDetailPrototype
    {
        public:
        CUnityReference prototype;          /**< the prefab of a mesh detail */
        CUnityReference texture;            /**< the picture of a detail made of quads */
        bool usePrototypeMesh;
        Int32 renderMode;                   /**< 0 grass billboard, 1 vertex lit mesh, 2 grass */
        Float32 minWidth, maxWidth, minHeight, maxHeight;
        Int32 noiseSeed;
        Float32 noiseSpread;
        Float32 healthyColour[ 4 ];
        Float32 dryColour[ 4 ];
        bool useInstancing;
        Float32 holeTestRadius;
        CORE::CDataNode extras;             /**< the other fields by name */
        SDetailPrototype( void );
    };

    /** A tree prototype */
    class STreePrototype
    {
        public:
        CUnityReference prefab;
        Float32 bendFactor;
        Int32 navMeshLod;
        CORE::CDataNode extras;             /**< the other fields by name */
        STreePrototype( void );
    };

    /** A tree of the terrain */
    class STreeInstance
    {
        public:
        Float32 position[ 3 ];              /**< 0..1 of the size of the terrain, from its origin */
        Float32 widthScale;
        Float32 heightScale;
        Float32 rotation;                   /**< radians about the up axis */
        UInt32 colour;                      /**< r | g << 8 | b << 16 | a << 24 */
        UInt32 lightmapColour;
        Int32 prototype;
        STreeInstance( void );
    };

    CORE::CString name;
    UInt32 resolution;                                  /**< heights per side */
    Float32 scale[ 3 ];                                 /**< m_Scale: the metres between two heights along x and z, and the height of the full range */
    GUCEF::vector< UInt16 > heights;                    /**< resolution^2, row = z */
    GUCEF::vector< UInt8 > holes;                       /**< (resolution-1)^2, 0 hole; empty: no holes */
    UInt32 alphamapResolution;
    GUCEF::vector< SLayer > layers;
    GUCEF::vector< GUCEF::vector< UInt8 > > weights;    /**< per layer alphamapResolution^2, row = z; empty for a layer without alpha texture */
    UInt32 detailResolution;                            /**< patchCount * patchSamples */
    Int32 detailScatterMode;                            /**< 0 instance count, 1 coverage */
    GUCEF::vector< SDetailPrototype > detailPrototypes;
    GUCEF::vector< GUCEF::vector< UInt8 > > detailDensity;  /**< per detail prototype detailResolution^2, row = z; empty when unpainted */
    Float32 wavingGrassTint[ 4 ];
    Float32 wavingGrassStrength;
    Float32 wavingGrassAmount;
    Float32 wavingGrassSpeed;
    GUCEF::vector< STreePrototype > treePrototypes;
    GUCEF::vector< STreeInstance > trees;

    CUnityTerrainData( void );

    /** The world size: (resolution-1) * scale[0], scale[1], (resolution-1) * scale[2] */
    void GetSize( Float32 size[ 3 ] ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATA_H ? */
