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

#ifndef ASSETCONVERTERLIB_CASSETTERRAINDETAILLAYER_H
#define ASSETCONVERTERLIB_CASSETTERRAINDETAILLAYER_H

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
 *  A painted density map of a terrain (CAssetTerrain::details): one grass type of the scene and the picture that says
 *  how much of it grows in every cell of the terrain. The grass is placed from the picture at run time. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetTerrainDetailLayer
{
    public:

    typedef GUCEF::vector< CAssetTerrainDetailLayer > TDetailLayerVector;

    enum TDensityMode
    {
        DENSITYMODE_INSTANCECOUNT = 0,  /**< a texel is the number of instances in its cell */
        DENSITYMODE_COVERAGE            /**< a texel / 255 is the share of the density of the grass type's varieties */
    };

    CORE::CString name;
    Int32 grassType;                    /**< index into CAssetScene::grassTypes; -1: none */
    CORE::CString grassTypeName;        /**< written by the sidecar: finds the grass type again after the glTF round trip */
    CAssetTexture density;              /**< 8 bit single channel picture of resolution x resolution cells covering the whole grid
                                             ((columns-1) * spacing[0] by (rows-1) * spacing[1]), row 0 at row 0 of the grid */
    UInt32 resolution;                  /**< cells along each side of the density picture */
    TDensityMode mode;
    Float32 densityScale;               /**< multiplies the instances, 0..1 */
    Float32 cullEnd;                    /**< distance from the camera beyond which the grass is not drawn; 0: no limit */
    CORE::CDataNode extras;             /**< facts of the source */

    CAssetTerrainDetailLayer( void );

    /** Moves the layer to another unit of length: the cull distance is multiplied by 'scale' */
    void ConvertSpace( Float32 scale );

    /** The name of a density mode as written to the file: "instanceCount" or "coverage" */
    static CORE::CString ToString( TDensityMode mode );

    /** The mode of a name written by ToString(); false for an unknown name */
    static bool FromString( const CORE::CString& name, TDensityMode& mode );

    /** Writes the attributes, the "density" texture and the "extras" */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; false for an unknown mode or an unreadable density texture */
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

#endif /* ASSETCONVERTERLIB_CASSETTERRAINDETAILLAYER_H ? */
