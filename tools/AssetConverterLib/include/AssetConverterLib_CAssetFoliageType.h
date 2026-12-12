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

#ifndef ASSETCONVERTERLIB_CASSETFOLIAGETYPE_H
#define ASSETCONVERTERLIB_CASSETFOLIAGETYPE_H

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
 *  A placement rule for one mesh: a foliage type, or one variety of a grass type (CAssetGrassType). The lengths and the
 *  density are in the units of the scene: they keep the units of the source until the normalisation converts them
 *  (ConvertSpace). Angles are in degrees. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetFoliageType
{
    public:

    typedef GUCEF::vector< CAssetFoliageType > TFoliageTypeVector;

    enum TScaling
    {
        SCALING_UNIFORM = 0 ,   /**< one factor between scaleMin[ 0 ] and scaleMax[ 0 ] */
        SCALING_FREE        ,   /**< every axis on its own */
        SCALING_LOCKXY      ,
        SCALING_LOCKXZ      ,
        SCALING_LOCKYZ
    };

    CORE::CString name;
    CORE::CString mesh;                             /**< VFS path of the mesh asset (relation usesMesh); empty: none */
    CORE::CString::StringVector overrideMaterials;  /**< per slot, VFS path or object path; an empty entry is the own material of the slot */
    Float32 density;                                /**< instances per square unit of the scene */
    Float32 radius;                                 /**< the minimum distance between instances */
    TScaling scaling;
    Float32 scaleMin[ 3 ];                          /**< x y z of the source; uniform scaling uses [ 0 ] */
    Float32 scaleMax[ 3 ];
    bool alignToNormal;
    Float32 alignMaxAngle;                          /**< degrees */
    bool randomYaw;
    Float32 randomPitchAngle;                       /**< degrees */
    Float32 groundSlopeMin;                         /**< degrees */
    Float32 groundSlopeMax;                         /**< degrees */
    Float32 heightMin;                              /**< along the up axis of the scene */
    Float32 heightMax;
    Float32 zOffsetMin;
    Float32 zOffsetMax;
    Float32 cullStart;                              /**< 0: no limit */
    Float32 cullEnd;                                /**< 0: no limit */
    Float32 windDisableDistance;                    /**< 0: never */
    bool castShadows;
    CORE::CString collisionProfile;                 /**< the name of the source: "NoCollision", "BlockAll", ... */
    CORE::CString::StringVector includeLayers;
    CORE::CString::StringVector excludeLayers;
    Float32 minimumLayerWeight;
    Float32 minimumExclusionLayerWeight;
    bool useGrid;                                   /**< grass varieties: placement on a grid with jitter */
    Float32 placementJitter;                        /**< 0..1 */
    CORE::CDataNode extras;                         /**< every other setting with data (procedural ecosystem, lighting flags), by the name of the source */

    /** Density 0, scales 1, no cull limit, castShadows, no grid; the defaults of the source engine are the business of the importer */
    CAssetFoliageType( void );

    /** The lengths and the offsets times the scale, the density divided by scale squared */
    void ConvertSpace( Float32 scale );

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; false for an unknown scaling name, the object is left alone then */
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

#endif /* ASSETCONVERTERLIB_CASSETFOLIAGETYPE_H ? */
