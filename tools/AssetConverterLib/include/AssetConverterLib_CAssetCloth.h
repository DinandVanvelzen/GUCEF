/*
 *  the simulation of a garment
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

#ifndef ASSETCONVERTERLIB_CASSETCLOTH_H
#define ASSETCONVERTERLIB_CASSETCLOTH_H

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

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCLOTHWEIGHTMAP_H
#include "AssetConverterLib_CAssetClothWeightMap.h"
#define ASSETCONVERTERLIB_CASSETCLOTHWEIGHTMAP_H
#endif /* ASSETCONVERTERLIB_CASSETCLOTHWEIGHTMAP_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCLOTHPARAMETER_H
#include "AssetConverterLib_CAssetClothParameter.h"
#define ASSETCONVERTERLIB_CASSETCLOTHPARAMETER_H
#endif /* ASSETCONVERTERLIB_CASSETCLOTHPARAMETER_H ? */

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
 *  The simulation of a garment: a simulation mesh that follows the skin kinematically and is solved by gucefANIMATION,
 *  and the mapping of the render mesh (the submeshes 'subMeshes' of the mesh 'mesh' of the scene) onto it. A value type.
 *
 *  Simulation vertices carry 3 floats (positions, normals), pattern vertices 2 (the flat 2D pattern of the source, used
 *  for warp and weft; empty when the source has none). 'simPatternToSim' gives the simulation vertex of every pattern
 *  vertex. The skinning of the simulation vertices is 'simInfluencesPerVertex' (joint, weight) pairs per vertex;
 *  the joints index the skin 'skin'. The tethers are in compressed rows: the anchors of vertex v are
 *  tetherAnchors[ tetherStarts[ v ] .. tetherStarts[ v + 1 ] ) with the rest lengths in 'tetherLengths'.
 *
 *  The mapping of the render vertices is direct (renderToSim has the simulation vertex of every render vertex of the
 *  submeshes in order, RenderKinematic for a vertex that is not simulated) or by proxy: every render vertex has
 *  'proxyInfluences' entries (triangle of the simulation mesh, barycentric weights b0 b1 b2, offset along the
 *  interpolated simulation normal and a weight of the entry): proxyTriangles holds the triangle of every entry,
 *  proxyData ProxyDataStride floats per entry (b0, b1, b2, offset, weight).
 *
 *  The arrays are carried as buffers (the scene extension GUCEF_cloth); Serialize() writes the rest: names, scalars,
 *  the parameters, the weight map names with their sizes, the collider nodes, 'extras'.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetCloth
{
    public:

    typedef GUCEF::vector< CAssetCloth > TClothVector;
    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    static const UInt32 ProxyDataStride = 5;                /**< floats per proxy entry */
    static const UInt32 RenderKinematic = 0xFFFFFFFFu;      /**< renderToSim value: the vertex follows the skin */

    CORE::CString name;
    TClothSource source;
    Int32 mesh;                                             /**< index into CAssetScene::meshes; -1: none */
    TUInt32Vector subMeshes;                                /**< the submeshes of 'mesh' that the simulation deforms */
    Int32 skin;                                             /**< index into CAssetScene::skins that simJoints refer to; -1: none */

    TFloatVector simPositions;                              /**< 3 per simulation vertex, the reference pose, scene units */
    TFloatVector simNormals;                                /**< 3 per simulation vertex, or empty */
    TFloatVector simPatternPositions;                       /**< 2 per pattern vertex, or empty */
    TUInt32Vector simTriangles;                             /**< 3 per triangle, simulation vertex indices */
    TUInt32Vector simPatternTriangles;                      /**< 3 per triangle, pattern vertex indices, or empty */
    TUInt32Vector simPatternToSim;                          /**< the simulation vertex of every pattern vertex */
    TUInt32Vector simJoints;                                /**< simInfluencesPerVertex per simulation vertex, joint index of the skin */
    TFloatVector simWeights;                                /**< the weights that belong to simJoints */
    UInt32 simInfluencesPerVertex;
    TUInt32Vector tetherStarts;                             /**< simulation vertex count + 1 entries, or empty */
    TUInt32Vector tetherAnchors;
    TFloatVector tetherLengths;                             /**< rest length of every tether, scene units */

    TClothMapping mapping;
    TUInt32Vector renderToSim;                              /**< direct mapping */
    UInt32 proxyInfluences;                                 /**< proxy mapping: entries per render vertex */
    TUInt32Vector proxyTriangles;
    TFloatVector proxyData;

    CAssetClothWeightMap::TWeightMapVector weightMaps;
    CAssetClothParameter::TParameterVector parameters;
    TUInt32Vector colliderNodes;                            /**< nodes of the scene whose colliders the cloth collides with */
    CORE::CDataNode extras;                                 /**< facts of the source: the names of the assets, the units, what the importer could not map */

    CAssetCloth( void );

    UInt32 GetSimVertexCount( void ) const;
    UInt32 GetPatternVertexCount( void ) const;

    /** The render vertices the mapping covers: the size of renderToSim (direct) or the number of proxy entries over the influences (proxy) */
    UInt32 GetRenderVertexCount( void ) const;

    /** Finds the weight map with the name; -1 when there is none */
    Int32 FindWeightMap( const CORE::CString& weightMapName ) const;

    /** Finds the parameter with the name; -1 when there is none */
    Int32 FindParameter( const CORE::CString& parameterName ) const;

    /**
     *  Whether the sizes agree: 3 floats per simulation vertex, the index lists inside the vertices, the skinning arrays
     *  of one size, the tether rows closed, the mapping arrays of the mapping in use, the weight maps of one value per
     *  simulation vertex and the parameters naming weight maps that exist. 'problem' tells the first rule that fails.
     */
    bool IsValid( CORE::CString& problem ) const;

    /** Everything but the arrays of the mesh; weight maps keep their name and size, no values */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; the arrays are left alone (a weight map is made per entry, its values empty) */
    bool Deserialize( const CORE::CDataNode& node );

    /**
     *  Converts to another coordinate system: v' = scale * P v for the positions, P v for the normals, scale for the 2D
     *  pattern, the tether lengths, the proxy offsets and the parameters that are distances. P is column-major, the
     *  determinant -1 for a mirror, which reverses the winding of the triangles (and swaps b1 and b2 of the proxy
     *  entries that refer to them).
     */
    void ConvertSpace( const Float32 p[ 9 ], Float32 scale, Float32 determinant );

    /** Changes the joint indices of the skinning of the simulation vertices; a joint that 'jointMap' gives a negative value gets weight 0 and the vertex is normalised again */
    void RemapJoints( const GUCEF::vector< Int32 >& jointMap );

    /**
     *  Takes the arrays of 'source' (the simulation mesh, pattern, skinning, tethers, mapping and weight map values), which a cloth read from
     *  a scene file holds, over the facts of this cloth (read from a sidecar). False, with nothing taken, when the two do not hold the same
     *  number of weight maps.
     */
    bool TakeArrays( const CAssetCloth& source );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETCLOTH_H ? */
