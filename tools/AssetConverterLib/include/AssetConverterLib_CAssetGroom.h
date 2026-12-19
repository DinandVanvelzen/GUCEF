/*
 *  hair: strands, levels of detail and the binding to a skin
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

#ifndef ASSETCONVERTERLIB_CASSETGROOM_H
#define ASSETCONVERTERLIB_CASSETGROOM_H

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

#ifndef ASSETCONVERTERLIB_CASSETGROOMGROUP_H
#include "AssetConverterLib_CAssetGroomGroup.h"
#define ASSETCONVERTERLIB_CASSETGROOMGROUP_H
#endif /* ASSETCONVERTERLIB_CASSETGROOMGROUP_H ? */

#ifndef ASSETCONVERTERLIB_CASSETGROOMLOD_H
#include "AssetConverterLib_CAssetGroomLod.h"
#define ASSETCONVERTERLIB_CASSETGROOMLOD_H
#endif /* ASSETCONVERTERLIB_CASSETGROOMLOD_H ? */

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
 *  Hair: groups of strands with their levels of detail (strands, cards, helmet meshes), the binding of the strands to
 *  the skin of a character and the baked groom texture of the low levels. A value type.
 *
 *  'skin' is the skin the binding joints refer to, 'node' the node the groom sits on (a head joint or the character
 *  root), 'bindMesh' and 'bindSubMesh' the mesh and submesh whose triangle list the bound triangles index. Every
 *  one of them is -1 for a groom that is not bound. The arrays of the groups are carried as buffers (the scene
 *  extension GUCEF_groom); Serialize() writes the rest.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetGroom
{
    public:

    typedef GUCEF::vector< CAssetGroom > TGroomVector;

    CORE::CString name;
    Int32 skin;                             /**< index into CAssetScene::skins; -1: not bound */
    Int32 node;                             /**< index into CAssetScene::nodes; -1: none */
    Int32 bindMesh;                         /**< index into CAssetScene::meshes; -1: not bound */
    Int32 bindSubMesh;                      /**< submesh of bindMesh whose triangles the binding refers to; -1: none */
    CAssetGroomGroup::TGroupVector groups;
    CAssetGroomLod::TLodVector lods;
    Int32 bakedTexture;                     /**< index into CAssetScene::textures of the baked groom texture; -1: none */
    UInt32 bakedTextureMinLod;              /**< the first level that shows the baked texture on the head material */
    CORE::CString basisType;                /**< the curve basis of the source ("BezierBasis", ...); empty: linear */
    CORE::CString curveType;                /**< the curve type of the source ("VariableOrder", ...) */
    CORE::CDataNode extras;

    CAssetGroom( void );

    UInt32 GetStrandCount( void ) const;
    UInt32 GetPointCount( void ) const;

    /**
     *  Whether the groom is consistent: it has groups, every group is valid, every level has a known geometry type and
     *  one entry of 'groupMeshes' per group. 'problem' tells the first rule that fails.
     */
    bool IsValid( CORE::CString& problem ) const;

    /** Everything but the arrays of the groups */
    bool Serialize( CORE::CDataNode& data ) const;

    /** Reads what Serialize() writes; the groups are made with their scalars, the arrays are left empty */
    bool Deserialize( const CORE::CDataNode& data );

    /** Converts the strands to another coordinate system (see CAssetGroomGroup::ConvertSpace) */
    void ConvertSpace( const Float32 p[ 9 ], Float32 scale );

    /**
     *  Takes the arrays of the groups of 'source' (strands, points, widths, colours, root UVs, guide flags and the binding), which a groom read
     *  from a scene file holds, over the facts of this groom (read from a sidecar). False, with nothing taken, when the two do not hold the same
     *  number of groups.
     */
    bool TakeArrays( const CAssetGroom& source );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETGROOM_H ? */
