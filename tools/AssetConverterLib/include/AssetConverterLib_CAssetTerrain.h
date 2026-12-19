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

#ifndef ASSETCONVERTERLIB_CASSETTERRAIN_H
#define ASSETCONVERTERLIB_CASSETTERRAIN_H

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

#ifndef ASSETCONVERTERLIB_CASSETTEXTURE_H
#include "AssetConverterLib_CAssetTexture.h"
#define ASSETCONVERTERLIB_CASSETTEXTURE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTURE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTERRAINLAYER_H
#include "AssetConverterLib_CAssetTerrainLayer.h"
#define ASSETCONVERTERLIB_CASSETTERRAINLAYER_H
#endif /* ASSETCONVERTERLIB_CASSETTERRAINLAYER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTERRAINDETAILLAYER_H
#include "AssetConverterLib_CAssetTerrainDetailLayer.h"
#define ASSETCONVERTERLIB_CASSETTERRAINDETAILLAYER_H
#endif /* ASSETCONVERTERLIB_CASSETTERRAINDETAILLAYER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTERRAINGRASSMAP_H
#include "AssetConverterLib_CAssetTerrainGrassMap.h"
#define ASSETCONVERTERLIB_CASSETTERRAINGRASSMAP_H
#endif /* ASSETCONVERTERLIB_CASSETTERRAINGRASSMAP_H ? */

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
 *  A terrain of the scene: a regular grid of heights with painted layers, attached to a node (CAssetNode::terrain). The
 *  heights are a raw file of 16 bit samples; the vertex at column 0 and row 0 is at the origin of the node. A value type.
 *
 *  The axes are unit vectors in the local space of the node. After the Unreal import they are (1,0,0), (0,1,0) and
 *  (0,0,1) of the Unreal space; the normalisation to the static mesh coordinate system gives (1,0,0), (0,0,1), (0,1,0):
 *  the columns run along +X, the rows along +Z and the heights along +Y, in metres.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetTerrain
{
    public:

    typedef GUCEF::vector< CAssetTerrain > TTerrainVector;

    CORE::CString name;
    UInt32 columns;                     /**< vertices along the column axis */
    UInt32 rows;                        /**< vertices along the row axis */
    CORE::CString heightFile;           /**< VFS path of the raw heights: uint16 little endian, row major, row 0 first, 'columns' samples per row */
    Float32 heightScale;                /**< the height of a sample is heightBias + heightScale * sample */
    Float32 heightBias;
    Float32 spacing[ 2 ];               /**< the distance between neighbouring columns and between neighbouring rows */
    Float32 columnAxis[ 3 ];
    Float32 rowAxis[ 3 ];
    Float32 upAxis[ 3 ];
    CAssetTexture holes;                /**< optional 8 bit single channel picture, 255: hole; no sources: no holes */
    bool holesPerQuad;                  /**< true: the holes picture is (columns-1) x (rows-1), one texel per quad, nearest sampling; false: columns x rows, interpolated */
    Float32 holeThreshold;              /**< 0..1 (above 0): a point is a hole where the (interpolated) value of the holes picture is at least holeThreshold; 0.5 */
    CAssetTerrainLayer::TLayerVector layers;    /**< in blend order */
    CAssetTerrainDetailLayer::TDetailLayerVector details;   /**< painted density maps of grass types */
    CAssetTerrainGrassMap::TGrassMapVector grassMaps;      /**< the weights of grass types per vertex, from the grass outputs of the terrain material */
    bool castShadows;                   /**< whether the terrain casts shadows */
    Float32 maxPixelError;              /**< the largest error in pixels that the level of detail of the heights may have; 0: the engine default */
    Float32 baseMapDistance;            /**< distance beyond which the layers are drawn as one pre-blended texture; 0: the engine default */
    Float32 lod0ScreenSize;             /**< the screen size (share of the viewport height) of a tile at which the first step down of its level of detail starts; 0: the runtime default */
    Float32 lod0Distribution;           /**< the distribution of the first step of the levels of detail (SelectTileLod of the mesh terrain); 0: the runtime default */
    Float32 lodDistribution;            /**< the factor between the steps of the levels of detail; 0: the runtime default */
    CORE::CDataNode extras;             /**< facts of the source: component sizes, missing components, guid, material, edit layers */

    CAssetTerrain( void );

    /**
     *  Moves the terrain to another coordinate system. 'p' is the column-major 3x3 matrix that maps the axes of the source
     *  to those of the target (the matrix of the normaliser), 'scale' the factor of the lengths: spacing, the height
     *  scale, the height bias, the base map distance, and the repeat lengths and offsets of the layers are multiplied by it.
     *  The cull distances of the detail layers are multiplied too.
     */
    void ConvertSpace( const Float32 p[ 9 ], Float32 scale );

    /** The height of the vertex at 'column' and 'row' from the samples of ReadHeights(); false when it is out of the grid or the samples */
    bool GetHeight( UInt32 column, UInt32 row, const GUCEF::vector< UInt16 >& samples, Float32& height ) const;

    /** Whether the terrain has a grid and a height file */
    bool IsValid( void ) const;

    /** Reads a height file of columns x rows samples; false when it cannot be read or its size is not columns * rows * 2 */
    static bool ReadHeights( const CORE::CString& vfsPath, UInt32 columns, UInt32 rows, GUCEF::vector< UInt16 >& out );

    /** Writes the samples as a height file (little endian), creating its folder */
    static bool WriteHeights( const CORE::CString& vfsPath, const GUCEF::vector< UInt16 >& samples );

    /** Writes the attributes, the axes, the "holes" texture (only with sources), the "layers", the "details" (only with details), the "grassMaps" (only with grass maps) and the "extras" */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; false when a layer or the holes cannot be read */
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

#endif /* ASSETCONVERTERLIB_CASSETTERRAIN_H ? */
