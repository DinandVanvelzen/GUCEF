/*
 *  AssetConverterLib: a submesh of the intermediate model: vertex streams, indices and morph targets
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

#ifndef ASSETCONVERTERLIB_CASSETSUBMESH_H
#define ASSETCONVERTERLIB_CASSETSUBMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMORPHTARGET_H
#include "AssetConverterLib_CAssetMorphTarget.h"
#define ASSETCONVERTERLIB_CASSETMORPHTARGET_H
#endif /* ASSETCONVERTERLIB_CASSETMORPHTARGET_H ? */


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
 *  A submesh: one material, triangles, and the vertex streams of glTF. Streams are flat arrays of Float32 per vertex:
 *  positions, normals (3), tangents (4, w the handedness of the bitangent), up to four UV sets (2) and colours (4,
 *  linear RGBA). Skinning keeps every influence of the source: 'influencesPerVertex' joint indices (into the joints
 *  of the skin) and weights per vertex, also more than four. Indices are triangles, counter-clockwise front faces.
 *  An empty stream is not there.
 *
 *  'masks' (4 per vertex, RGBA in 0 to 1) are vertex colours of the source that are data for its materials, not colours to
 *  show: the masks of the regions of a character, for one. They are kept apart from 'colours' because a consumer of glTF
 *  multiplies the base colour with COLOR_0; the glTF file carries them as the attribute _MASK_0.
 *
 *  'coloursAreBaseColour' says what 'colours' are for. When set they belong to the surface: a consumer multiplies the base
 *  colour of the material with them (and its opacity with their alpha), as glTF does with COLOR_0. An importer sets it when
 *  its source says so. Otherwise the colours are what the source keeps in them (wind weights, blend masks, ...): they are carried,
 *  a material graph can read them, and nothing else shows them. The glTF file carries such colours as the attribute _COLOR_0.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetSubMesh
{
    public:

    static const UInt32 MaxUvSets = 4;

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< CAssetMorphTarget > TMorphTargetVector;

    TFloatVector m_positions;
    TFloatVector m_normals;
    TFloatVector m_tangents;
    TFloatVector m_uvSets[ MaxUvSets ];
    TFloatVector m_colours;
    TFloatVector m_masks;
    TUInt32Vector m_joints;
    TFloatVector m_weights;
    UInt32 m_influencesPerVertex;
    TUInt32Vector m_indices;
    Int32 m_materialIndex;            /**< into the materials of the scene, -1 for none */
    TMorphTargetVector m_morphTargets;
    bool m_coloursAreBaseColour;      /**< the base colour of the material is multiplied with 'colours' */
    UInt32 m_hiddenBy;                /**< the bits of the hidden face sets of the scene (CAssetHiddenFaceSet) that hide these triangles; 0: always shown */

    CAssetSubMesh( void );

    UInt32 GetVertexCount( void ) const;
    UInt32 GetTriangleCount( void ) const;
    UInt32 GetUvSetCount( void ) const;
    bool HasNormals( void ) const;
    bool HasTangents( void ) const;
    bool IsSkinned( void ) const;

    /** Whether the colours change what is drawn: they belong to the base colour and one of them is not white */
    bool HasBaseColourTint( void ) const;

    /** The number of different joints with a weight above 0 */
    UInt32 GetUsedJointCount( void ) const;

    /** Turns every triangle over (front faces become back faces): needed when a conversion mirrors */
    void ReverseWinding( void );

    /**
     *  Moves the vertices by the matrix (its upper three rows; it applies to column vectors): positions, normals, tangents and the
     *  deltas of the morph targets. A matrix that mirrors turns the triangles over, so that front faces stay front faces.
     */
    void Transform( const MATH::TFloat32Matrix4D& matrix );

    /**
     *  Adds the vertices and the triangles of another submesh behind those of this one. False, with nothing changed, when the two do not have
     *  the same vertex streams, material, use of the colours and hidden face sets, or when one of them has morph targets.
     */
    bool Append( const CAssetSubMesh& other );

    /**
     *  Cuts away what is not between the corners 'low' and 'high': a triangle over the border is cut, with new vertices on the border that
     *  have the blend of all streams. The cut stays open. The influences and the morph targets of the submesh go.
     */
    void Clip( const Float32 low[ 3 ], const Float32 high[ 3 ] );

    /**
     *  Copies the given triangles (indices of triangles of this submesh) into 'out' with only the vertices they use, in the
     *  order of first use: every vertex stream, the influences and the morph targets. 'out' gets the material, the use of the
     *  colours and the hidden face sets of this submesh.
     */
    void ExtractTriangles( const TUInt32Vector& triangles, CAssetSubMesh& out ) const;

    /**
     *  Gives every triangle the normal of its face, in the order of the triangles. A vertex that triangles of different
     *  normals use becomes one vertex per normal, with its other streams, influences and position deltas; tangents and
     *  the normal and tangent deltas of the morph targets are dropped as they belong to other normals. Vertices no
     *  triangle uses go. Nothing changes when an index is outside the vertices.
     */
    void GenerateFlatNormals( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETSUBMESH_H ? */
