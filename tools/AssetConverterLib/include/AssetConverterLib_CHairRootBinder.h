/*
 *  binding of hair roots (and other points) to the surface of a skinned submesh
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

#ifndef ASSETCONVERTERLIB_CHAIRROOTBINDER_H
#define ASSETCONVERTERLIB_CHAIRROOTBINDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSUBMESH_H
#include "AssetConverterLib_CAssetSubMesh.h"
#define ASSETCONVERTERLIB_CASSETSUBMESH_H
#endif /* ASSETCONVERTERLIB_CASSETSUBMESH_H ? */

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
 *  Binds points (the roots of hair strands, the vertices of hair cards) to the surface of a skinned submesh: per point
 *  the triangle of the target that holds the closest point, the barycentric coordinates of that closest point and the
 *  skin influences there, the barycentric blend of the influences of the three corners (summed per joint, the strongest
 *  'maxInfluences' kept, ties by the lower joint index, normalised to 1).
 *
 *  Template transfer: with a source submesh of the same topology as the target (the same vertex count and the same
 *  triangle list, a template head and the head of one character) the points are bound on the source and then carried
 *  to the target by the frame of their triangle: the point is expressed in the frame of the source triangle at the
 *  bound barycentric point (first edge, normal, their cross product) and rebuilt in the frame of the same triangle of
 *  the target. The triangle and barycentrics stay those of the source binding; the influences are those of the target.
 *
 *  The search is a bounding volume hierarchy (gucefGEOMETRY CTMeshBvh) over the triangles in Float64; ties between
 *  triangles at the same distance go to the lower triangle index, so the same input gives the same output.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CHairRootBinder
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    CHairRootBinder( void );

    /**
     *  Prepares the search over the triangles of 'target' (and of 'source' for a template transfer, NULL: none). The
     *  submeshes are referenced, not copied: they must outlive the binder. False with the reason for a target without
     *  triangles or influences, or a source of another topology.
     */
    bool SetTarget( const CAssetSubMesh& target, const CAssetSubMesh* source, CORE::CString& problem );

    /**
     *  Binds the points (3 floats each). Per point: 'triangles' 1, 'barycentrics' 3, 'joints' and 'weights'
     *  'maxInfluences' (unused slots joint 0 weight 0), 'movedPoints' 3 (the point after the template transfer, the
     *  point itself without a source) and 'distances' 1 (from the point to the surface it was bound on). The outputs
     *  are replaced. False with the reason when no target is set or maxInfluences is 0.
     */
    bool Bind( const TFloatVector& points             ,
               UInt32 maxInfluences                   ,
               TUInt32Vector& triangles               ,
               TFloatVector& barycentrics             ,
               TUInt32Vector& joints                  ,
               TFloatVector& weights                  ,
               TFloatVector& movedPoints              ,
               TFloatVector& distances                ,
               CORE::CString& problem                 ) const;

    /**
     *  Carries a point from the frame of triangle 'triangle' of 'source' at the barycentric point 'barycentric' to the
     *  frame of the same triangle of 'target' (see the class comment). False, and 'out' the point moved by the
     *  displacement of the barycentric point only, when a triangle is degenerate (no frame).
     */
    static bool TransferPoint( const CAssetSubMesh& source, const CAssetSubMesh& target, UInt32 triangle, const Float32* barycentric, const Float32* in, Float32* out );

    /**
     *  Carries the shading directions of a surface point from triangle 'triangle' of 'source' to the same triangle of
     *  'target', in place, normal and tangent (3 floats each, either may be NULL). The directions follow the surface as
     *  the deformation gradient of the triangle (first edge to first edge, second edge to second edge, unit normal to
     *  unit normal): a tangent by that matrix, a normal by its inverse transpose, so non-uniform scale and shear are
     *  carried exactly (rotation and uniform scale are the special cases). The result is what the runtime skinning of
     *  normals and tangents expects of the bind pose: a unit normal and a unit tangent orthogonal to it (Gram-Schmidt;
     *  the exact map keeps them orthogonal and the positive determinant keeps the handedness of the tangent, so the
     *  fourth tangent component stays as it is). Positions go by TransferPoint: they keep their offset to the surface
     *  rigid (the frame there is orthonormal), as hair keeps its length. False, directions unchanged, when a triangle is
     *  degenerate.
     */
    static bool TransferDirections( const CAssetSubMesh& source, const CAssetSubMesh& target, UInt32 triangle, Float32* normal, Float32* tangent );

    /** Whether two submeshes have the same vertex count and the same triangle list */
    static bool IsSameTopology( const CAssetSubMesh& a, const CAssetSubMesh& b );

    /** The number of triangles of the target whose corners all lie on one line (they cannot hold a binding frame) */
    UInt32 GetDegenerateTriangleCount( void ) const;

    private:

    typedef GEOMETRY::CTTriangleMesh< Float64 > TMesh;
    typedef GEOMETRY::CTMeshBvh< Float64 > TBvh;

    CHairRootBinder( const CHairRootBinder& src );              /**< not implemented: the hierarchy refers to the mesh */
    CHairRootBinder& operator=( const CHairRootBinder& src );   /**< not implemented */

    void BlendInfluences( UInt32 triangle, const Float64* barycentric, UInt32 maxInfluences, UInt32* joints, Float32* weights ) const;

    const CAssetSubMesh* m_target;
    const CAssetSubMesh* m_source;
    TMesh m_mesh;                   /**< the triangles that are searched: those of the source when there is one, else of the target */
    TBvh m_bvh;
    UInt32 m_degenerateTriangles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CHAIRROOTBINDER_H ? */
