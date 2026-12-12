/*
 *  a group of strands of a groom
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

#ifndef ASSETCONVERTERLIB_CASSETGROOMGROUP_H
#define ASSETCONVERTERLIB_CASSETGROOMGROUP_H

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
 *  A group of strands of a groom: the strands of one set of hair settings (a hair group of Unreal's Groom asset, a
 *  hair material slot). The points of all strands lie in one list; strand s owns the points
 *  strandFirstPoint[ s ] .. strandFirstPoint[ s ] + strandPointCount[ s ] - 1 in order from root to tip. A value type.
 *
 *  Point data: 'points' 3 floats, 'widths' 1 float (empty when 'widthOverride' says the group has one 'width') and
 *  'colours' 3 floats (empty: no per-point colour). Strand data: 'rootUVs' 2 floats (empty: none) and 'guide' flags
 *  (empty: no strand is a guide; a guide strand drives the simulation and is not drawn).
 *
 *  The binding of the strands to a skinned mesh (CAssetGroom::bindMesh) is per strand: the triangle of the root,
 *  barycentric coordinates (3 floats) of the root in it and the skin joints and weights of the root (bindInfluences per
 *  strand) as the barycentric blend of the triangle corners.
 *
 *  The arrays are carried as buffers (the scene extension GUCEF_groom); Serialize() writes the rest.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetGroomGroup
{
    public:

    typedef GUCEF::vector< CAssetGroomGroup > TGroupVector;
    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< UInt8 > TUInt8Vector;

    CORE::CString name;
    Int32 material;                         /**< index into CAssetScene::materials; -1: none */
    Float32 width;                          /**< strand width in scene units; used for every point when 'widthOverride' */
    bool widthOverride;
    Float32 rootScale;                      /**< multiplier of the width at the root */
    Float32 tipScale;                       /**< multiplier of the width at the tip */
    Float32 shadowDensity;

    TUInt32Vector strandFirstPoint;
    TUInt32Vector strandPointCount;
    TFloatVector rootUVs;                   /**< 2 per strand */
    TUInt8Vector guide;                     /**< 1 per strand: 0 render strand, 1 guide */

    TFloatVector points;                    /**< 3 per point, scene units */
    TFloatVector widths;                    /**< 1 per point, scene units */
    TFloatVector colours;                   /**< 3 per point */

    TUInt32Vector bindTriangles;            /**< 1 per strand: triangle of the target submesh */
    TFloatVector bindBarycentrics;          /**< 3 per strand */
    TUInt32Vector bindJoints;               /**< bindInfluences per strand, joint index of the skin */
    TFloatVector bindWeights;               /**< the weights that belong to bindJoints */
    UInt32 bindInfluences;

    CORE::CDataNode physics;                /**< the simulation settings of the asset, kept as data */
    CORE::CDataNode interpolation;          /**< the guide interpolation settings of the asset, kept as data */
    CORE::CDataNode extras;

    CAssetGroomGroup( void );

    UInt32 GetStrandCount( void ) const;
    UInt32 GetPointCount( void ) const;
    bool IsGuide( UInt32 strand ) const;

    /**
     *  Whether the sizes agree: the strand ranges inside the points, 3 floats per point position and colour, one width
     *  per point or none, 2 root UVs and one guide flag per strand or none, and the binding arrays of one entry per
     *  strand (or none). 'problem' tells the first rule that fails.
     */
    bool IsValid( CORE::CString& problem ) const;

    /** The scalars and the settings of the group, the counts of the arrays; no arrays */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; the arrays are left alone */
    bool Deserialize( const CORE::CDataNode& node );

    /** Converts the points and the widths: v' = scale * P v for the points, scale for the widths (P column-major); root UVs and barycentrics stay */
    void ConvertSpace( const Float32 p[ 9 ], Float32 scale );

    /** Changes the joint indices of the binding; a joint that 'jointMap' gives a negative value gets weight 0 and the strand is normalised again */
    void RemapJoints( const GUCEF::vector< Int32 >& jointMap );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETGROOMGROUP_H ? */
