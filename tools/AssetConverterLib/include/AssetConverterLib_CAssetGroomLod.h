/*
 *  a level of detail of a groom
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

#ifndef ASSETCONVERTERLIB_CASSETGROOMLOD_H
#define ASSETCONVERTERLIB_CASSETGROOMLOD_H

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
 *  One level of detail of a groom: from which screen size on it applies, how much of the strands it keeps, and what it
 *  draws: the strands, cards (textured polygon strips) or meshes (helmet shapes). The cards and meshes are meshes of the
 *  scene, one per group of the groom. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetGroomLod
{
    public:

    typedef GUCEF::vector< CAssetGroomLod > TLodVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    static const char* const GeometryStrands;               /**< "strands" */
    static const char* const GeometryCards;                 /**< "cards" */
    static const char* const GeometryMeshes;                /**< "meshes" */

    Float32 screenSize;                     /**< the level applies from this projected size (fraction of the screen height) down to the next level */
    Float32 curveDecimation;                /**< the fraction of the strands that stays */
    Float32 vertexDecimation;               /**< the fraction of the points of a strand that stays */
    Float32 angularThreshold;               /**< degrees */
    Float32 thicknessScale;                 /**< the strand width multiplier of the level */
    bool visible;
    CORE::CString geometryType;             /**< "strands", "cards" or "meshes" */
    TInt32Vector groupMeshes;               /**< per group of the groom: index into CAssetScene::meshes of the cards or meshes mesh; -1: none */

    CAssetGroomLod( void );

    /** Whether the geometry type is one of the three known names */
    bool IsKnownGeometryType( void ) const;

    /** Writes the values that differ from the defaults, and the group meshes */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; a value that is not there is the default */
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

#endif /* ASSETCONVERTERLIB_CASSETGROOMLOD_H ? */
