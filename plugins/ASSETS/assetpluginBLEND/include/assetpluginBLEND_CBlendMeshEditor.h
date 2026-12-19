/*
 *  assetpluginBLEND: Shared editing operations of the modifier evaluators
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Operations on the triangulated submeshes that the modifier evaluators share. The face maps hold, per submesh, the number of
 *  the Blender face of every triangle (the triangles of one face have one number): the subdivision needs them to see the
 *  quads again.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendMeshEditor
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< TUInt32Vector > TFaceMaps;
    typedef GUCEF::vector< Float32 > TFloatVector;

    /** Makes every face map the size of the triangles of its submesh: a map that does not fit gives every triangle a face of its own */
    static void FitFaceMaps( const ASSETCONVERTER::CAssetMesh& mesh, TFaceMaps& faces );

    /**
     *  Appends a copy of 'original' to 'target' (the submesh that 'original' was copied from): every position goes through the
     *  affine 'matrix', normals and tangents through its linear part (normals as the inverse transpose), and the winding is
     *  flipped when the matrix mirrors. The joints and weights of the vertices are copied ('jointMap', when given, renames the
     *  joints of the copy) and so are the morph targets, whose deltas go through the linear part. 'originalFaces' are the faces of
     *  'original'; the copy gets face numbers of its own in 'faces'. A UV direction can be flipped (u or v becomes 1 - u or 1 - v).
     */
    static void AppendTransformedCopy( ASSETCONVERTER::CAssetSubMesh& target, TUInt32Vector& faces, const ASSETCONVERTER::CAssetSubMesh& original, const TUInt32Vector& originalFaces,
                                       const MATH::TFloat32Matrix4D& matrix, bool flipU, bool flipV, const TUInt32Vector* jointMap = GUCEF_NULL );

    /**
     *  Appends the joints, weights and morph target deltas of vertex 'source' of 'original' as the data of vertex
     *  'targetVertex' of 'target', the vertices before it having their data already ('negateNormals': the vertex belongs to the back of a shell).
     */
    static void AppendBoundData( ASSETCONVERTER::CAssetSubMesh& target, const ASSETCONVERTER::CAssetSubMesh& original, UInt32 source, UInt32 targetVertex, bool negateNormals );

    /** The number of the highest joint that a submesh uses plus one */
    static UInt32 GetJointRange( const ASSETCONVERTER::CAssetSubMesh& sub );

    /** Removes the vertices that no triangle uses, from every stream; 'origins' (when given) is reduced with them */
    static void RemoveUnusedVertices( ASSETCONVERTER::CAssetSubMesh& sub, TUInt32Vector* origins = GUCEF_NULL );

    /** The determinant of the linear part of an affine matrix */
    static Float32 GetLinearDeterminant( const MATH::TFloat32Matrix4D& matrix );

    /**
     *  The normal of every vertex of the submesh as a surface normal: the vertices at one position share it, and the normals of the
     *  triangles around the vertex are weighted by the angle of each triangle at the vertex. 'welded' (when given) gets the number of the position of every vertex.
     */
    static void ComputeSurfaceNormals( const ASSETCONVERTER::CAssetSubMesh& sub, TFloatVector& normals, TUInt32Vector* welded = GUCEF_NULL );

    /** The bounding box of all positions of the mesh; false for a mesh without positions */
    static bool GetBounds( const ASSETCONVERTER::CAssetMesh& mesh, Float32* minimum, Float32* maximum );

    /** True when a submesh has joint weights or morph targets: per vertex data that the editing operations must carry over */
    static bool HasVertexBoundData( const ASSETCONVERTER::CAssetMesh& mesh );

    private:

    CBlendMeshEditor( void );                                       /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H ? */
