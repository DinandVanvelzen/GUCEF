/*
 *  AssetConverterLib: what the cookers do with a mesh before they write it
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

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#define ASSETCONVERTERLIB_CMESHPREPARATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CSKININFLUENCE_H
#include "AssetConverterLib_CSkinInfluence.h"
#define ASSETCONVERTERLIB_CSKININFLUENCE_H
#endif /* ASSETCONVERTERLIB_CSKININFLUENCE_H ? */

#ifndef ASSETCONVERTERLIB_CINFLUENCEREDUCTION_H
#include "AssetConverterLib_CInfluenceReduction.h"
#define ASSETCONVERTERLIB_CINFLUENCEREDUCTION_H
#endif /* ASSETCONVERTERLIB_CINFLUENCEREDUCTION_H ? */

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
 *  What a cooker does to a mesh of the intermediate before it writes the mesh in the format of its target: submeshes merged by
 *  material, the influences of the vertices reduced to what the target keeps, tangents made for normal maps, and the weights of
 *  the morph targets found in the clips or added to the rest shape. The limits of the target are arguments; nothing is
 *  reported here, the caller knows what the results mean for its target.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CMeshPreparation
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< CSkinInfluence > TSkinInfluenceVector;
    typedef GUCEF::vector< bool > TBoolVector;

    /** What became of the rest weights of the morph targets of a mesh */
    enum ERestWeights
    {
        RESTWEIGHTS_NONE = 0,       /**< they are all 0, or the mesh has no morph targets */
        RESTWEIGHTS_BAKED,          /**< they are added to the positions and normals */
        RESTWEIGHTS_NOT_BAKED       /**< a clip animates them, or the nodes that use the mesh differ: the mesh is unchanged */
    };
    typedef enum ERestWeights TRestWeights;

    /**
     *  Adds the vertices and triangles of a submesh behind those of another that has the same streams, influences per vertex and
     *  morph targets; the index that its first vertex has there
     */
    static UInt32 AppendSubMesh( CAssetSubMesh& target, const CAssetSubMesh& source );

    /** Adds a copy of each of the vertices 'sources' behind those of a submesh, with every stream, the influences and the morph targets */
    static void AppendVertexCopies( CAssetSubMesh& subMesh, const TUInt32Vector& sources );

    /** Merges the submeshes of the mesh that have the same material, the same hidden face sets and the same streams; the number merged away */
    static UInt32 MergeSubMeshesByMaterial( const CAssetMesh& mesh, CAssetMesh& merged );

    /** The influences of a vertex that have a weight above 0, strongest first; the sum of their weights */
    static Float32 GatherInfluences( const CAssetSubMesh& subMesh, UInt32 vertex, TSkinInfluenceVector& influences );

    /**
     *  Keeps the 'maxInfluences' strongest influences of every vertex of the submesh and renormalises them to a sum of one; a
     *  submesh with no more influences per vertex than that is unchanged. The weight that the dropped influences had is added
     *  to 'reduction' (the approximation: a vertex with more influences moves a little differently than in the source).
     */
    static void ReduceInfluences( CAssetSubMesh& subMesh, UInt32 maxInfluences, CInfluenceReduction& reduction );

    /** Whether the submesh has no tangents and its material a normal map that is lit; 'uvSet' is that of the normal map then */
    static bool NeedsTangents( const CAssetScene& scene, const CAssetSubMesh& subMesh, UInt32& uvSet );

    /** Whether GenerateTangents() makes tangents: the submesh has normals and the UV set */
    static bool CanGenerateTangents( const CAssetSubMesh& subMesh, UInt32 uvSet );

    /**
     *  Tangents (x, y, z, handedness) per vertex from positions, normals and a UV set, by the rules of MikkTSpace, which normal
     *  maps are baked with: the direction of increasing U of the triangles around a vertex, each projected on the plane of its
     *  normal and weighted by the angle of its corner. Triangles share a tangent when they are next to each other around
     *  the vertex and have their UVs the same way around. A vertex with more than one tangent is split: the added vertices
     *  come after the others, 'addedVertices' is their number. Without 'canSplit' such a vertex gets the sum of them.
     *  A vertex without a UV direction gets a vector perpendicular to its normal. False without normals or UVs. The arithmetic
     *  is that of 32 bit floats in a fixed order, so the same mesh gives the same bytes.
     */
    static bool GenerateTangents( CAssetSubMesh& subMesh, UInt32 uvSet, bool canSplit = true, UInt32* addedVertices = GUCEF_NULL );

    /**
     *  Gives the vertices the normals of the shape of their triangles: at every corner the mean of the triangles around it, weighted by the angle
     *  that each has there, up to the edges whose sides are more than 'creaseAngle' degrees apart. The shape is that of all submeshes together,
     *  so a border between two materials is no edge. Two triangles on the same edge that have it the other way around, the two sides of a
     *  sheet, are never one surface. A vertex with several normals is split: the added vertices come after the others. A vertex of triangles
     *  without an area keeps what it has. Tangents are dropped, as they belong to other normals.
     *  @param keepsNormals per submesh whether its normals and tangents stay; empty for none
     */
    static void GenerateNormals( CAssetMesh& mesh, Float32 creaseAngle, const TBoolVector& keepsNormals );

    /** The first weights channel with keys of a clip that targets one of the nodes; null when none */
    static const CAssetAnimationChannel* FindWeightsChannel( const CAssetAnimation& clip, const TUInt32Vector& nodes );

    /** Whether the clip has another weights channel with keys on one of the nodes that plays differently from 'channel' */
    static bool HasDifferentWeightsChannel( const CAssetAnimation& clip, const TUInt32Vector& nodes, const CAssetAnimationChannel& channel );

    /**
     *  Adds the shape of the rest weights (those of the nodes that use the mesh, else the default weights of the targets) to the
     *  positions and normals, when no clip animates the weights and the nodes agree
     */
    static TRestWeights BakeRestWeights( const CAssetScene& scene, const TUInt32Vector& nodes, CAssetMesh& mesh );

    /** The weight of a morph target at rest for a node: the weight of the node when it has one for the target, else the default weight of the target */
    static Float32 GetRestWeight( const CAssetNode* node, const CAssetMorphTarget& target, size_t targetIndex );

    /**
     *  A name per morph target of the mesh, by the index of the target: the first name that a submesh has for it, "target<index>"
     *  without one, and "_<number>" behind a name that an earlier target has
     */
    static void GetMorphTargetNames( const CAssetMesh& mesh, CORE::CString::StringVector& names );

    private:

    CMeshPreparation( void );
    ~CMeshPreparation();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */
