/*
 *  AssetConverterLib: the weight of a grass type at every vertex of a terrain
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

#ifndef ASSETCONVERTERLIB_CASSETTERRAINGRASSMAP_H
#define ASSETCONVERTERLIB_CASSETTERRAINGRASSMAP_H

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
 *  The weight of a grass type at every vertex of a terrain (CAssetTerrain::grassMaps), as the grass output of an Unreal
 *  landscape material gives it: the grass is scattered at run time where the weight is above a random value. Either a
 *  layer of the terrain whose weights are the grass weights ('layer' >= 0, no density picture), or an 8 bit single channel
 *  picture of columns x rows texels, one per vertex, row 0 at row 0 of the grid, 255: weight 1. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetTerrainGrassMap
{
    public:

    typedef GUCEF::vector< CAssetTerrainGrassMap > TGrassMapVector;

    CORE::CString grassType;            /**< the grass type asset in the source (an Unreal object path) */
    CORE::CString grassTypeVfsPath;     /**< VFS path of the grass type asset in the pack; empty when it is not in the pack */
    CORE::CString input;                /**< the name of the input of the grass output */
    Int32 layer;                        /**< index into CAssetTerrain::layers whose weights are the grass weights; -1: the density picture */
    CAssetTexture density;              /**< 8 bit single channel picture, one texel per vertex (columns x rows); no sources when 'layer' is set */
    CORE::CDataNode extras;             /**< facts of the source */

    CAssetTerrainGrassMap( void );

    /** Whether the map names a layer or has a density picture */
    bool IsValid( void ) const;

    /** Writes the attributes, the "density" texture (only with sources) and the "extras" */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; false for an unreadable density texture */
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

#endif /* ASSETCONVERTERLIB_CASSETTERRAINGRASSMAP_H ? */
