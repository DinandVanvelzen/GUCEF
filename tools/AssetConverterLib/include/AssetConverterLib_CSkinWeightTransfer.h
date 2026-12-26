/*
 *  AssetConverterLib: closest-point transfer of skin weights from one surface or point set onto a submesh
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

#ifndef ASSETCONVERTERLIB_CSKINWEIGHTTRANSFER_H
#define ASSETCONVERTERLIB_CSKINWEIGHTTRANSFER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef GUCEF_GEOMETRY_CTKDTREE_H
#include "gucefGEOMETRY_CTKdTree.h"
#define GUCEF_GEOMETRY_CTKDTREE_H
#endif /* GUCEF_GEOMETRY_CTKDTREE_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#include "AssetConverterLib_CRigEditWeightSet.h"
#define ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H
#endif /* ASSETCONVERTERLIB_CRIGEDITWEIGHTSET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

class CAssetSubMesh;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Closest-point transfer of skin weights: every
 *  vertex of a target submesh takes the weights of the closest point of a source.
 *
 *  Sources (one kind per transfer):
 *  - Surfaces: skinned submeshes (AddSourceSubMesh), each with the names of the joints its joint indices refer to and
 *    a transform into the common source space. A target vertex takes the closest point of all their triangles (a
 *    CTMeshBvh query) and blends the influences of the three corners by the barycentric coordinates of that point.
 *    This is "copy weights from another asset" and "edit on proxy".
 *  - Points: weight sets that carry the positions of their vertices (AddSourceWeightSet), the source drift case of
 *    CRigEditApplier. A target vertex takes the influences of the nearest stored point (a CTKdTree query), but only
 *    within the point radius: a weight set usually covers a region, and a vertex outside it must keep its own
 *    weights. The default radius is 0.6 x the mean spacing of the points: a re-meshed region still matches (the
 *    centre of a triangle lies about 0.58 spacings from its corners), the ring of vertices around it does not.
 *
 *  The result is a weight set of the target in the bone names of the sources: per vertex the strongest
 *  'maxInfluences' influences, normalised, those below 'minWeight' dropped, normalised again (as CSkinWeightSolver).
 *  Target vertices without a match (beyond maxDistance or the point radius, or a source without weights there) are
 *  not listed and keep their weights when CRigEditApplier applies the set. With 'capturePositions' the set carries the
 *  positions of its vertices, so it can be transferred again later.
 *
 *  Alignment: 'targetToSource' maps target positions into the source space. FitBounds gives the uniform scale and
 *  offset that put one box onto another, enough for variants of one model (a rigged variant
 *  that is the remeshed one scaled and stood on the ground).
 *
 *  Threads, memory, determinism: everything runs on the calling thread (run it as a task of the task manager for large
 *  meshes). Build allocates; Transfer allocates only the result and work arrays that are kept between calls. Fixed
 *  orders and Float64 sums: the same input gives the same bytes. Optional cancellation and progress as CSkinWeightSolver.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSkinWeightTransfer
{
    public:

    typedef bool (*TCancellationCheck)( void* context );
    typedef void (*TProgressReport)( void* context, Float32 fraction );
    typedef MATH::TFloat32Matrix4D TMatrix;

    class ASSETCONVERTERLIB_PUBLIC_CPP SSettings
    {
        public:

        Float64 maxDistance;        /**< surfaces: target vertices further from the source (in source space) are not listed; 0: no limit */
        Float64 pointRadius;        /**< points: the match radius in source space; 0: pointRadiusFactor x the mean spacing */
        Float64 pointRadiusFactor;  /**< 0.6 by default */
        UInt32 maxInfluences;       /**< 4 by default */
        Float64 minWeight;          /**< 0.01 by default */
        bool capturePositions;      /**< the result carries the positions of its vertices (target space); true by default */

        SSettings( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SStatistics
    {
        public:

        UInt32 targetVertexCount;
        UInt32 listedCount;         /**< target vertices that got weights */
        UInt32 unmatchedCount;      /**< target vertices left as they were */
        Float64 meanDistance;       /**< from the listed target vertices to their source point, in source space */
        Float64 maxDistance;
        Float64 radius;             /**< the point radius used (points only) */

        SStatistics( void );
    };

    CSkinWeightTransfer( void );
    ~CSkinWeightTransfer();

    /** Removes every source */
    void Clear( void );

    /** Cancellation check and progress report, both optional; 'context' goes to both */
    void SetControl( TCancellationCheck check, TProgressReport progress, void* context );

    /**
     *  Adds a skinned submesh as source surface; 'jointNames' names the joint indices of its influences (the joints of
     *  its skin), 'toSource' maps its positions into the source space. False with the reason for a submesh without
     *  influences or triangles, or a joint index without a name.
     */
    bool AddSourceSubMesh( const CAssetSubMesh& subMesh, const CORE::CString::StringVector& jointNames, const TMatrix& toSource, CORE::CString& problem );

    /** Adds the vertices of a weight set with positions as source points; false with the reason for a set without positions */
    bool AddSourceWeightSet( const CRigEditWeightSet& set, CORE::CString& problem );

    /** Builds the search structure over the sources; false with the reason when there is nothing to search */
    bool Build( CORE::CString& problem );

    bool IsBuilt( void ) const;

    /** Whether the sources are surfaces (else points) */
    bool HasSurfaces( void ) const;

    UInt32 GetSourceVertexCount( void ) const;

    /** The mean distance of the source points to their nearest other point (points only, after Build) */
    Float64 GetMeanPointSpacing( void ) const;

    /**
     *  Transfers onto the target submesh: the weight set 'result' (mesh and submesh indices as given) lists the target
     *  vertices that matched. False with the reason when nothing was built, the target has no positions, or the
     *  transfer was cancelled ("cancelled").
     */
    bool Transfer( const CAssetSubMesh& target, UInt32 mesh, UInt32 subMesh, const TMatrix& targetToSource,
                   const SSettings& settings, CRigEditWeightSet& result, SStatistics& statistics, CORE::CString& problem );

    /** The bounds of the positions of a submesh after the transform; false for a submesh without positions */
    static bool GetBounds( const CAssetSubMesh& subMesh, const TMatrix& transform, Float64* lo, Float64* hi );

    /**
     *  The uniform scale and offset that put box 'from' onto box 'to': the scale is the ratio of the diagonals, the
     *  centres meet. The identity for an empty box.
     */
    static TMatrix FitBounds( const Float64* fromLo, const Float64* fromHi, const Float64* toLo, const Float64* toHi );

    private:

    typedef GEOMETRY::CTTriangleMesh< Float64 > TMesh;
    typedef GEOMETRY::CTMeshBvh< Float64 > TBvh;
    typedef GEOMETRY::CTKdTree< Float64, 3 > TKdTree;
    typedef MATH::CTPoint3D< Float64 > TPoint;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< Float64 > TFloat64Vector;
    typedef GUCEF::map< CORE::CString, UInt32 > TBoneIndexMap;

    CSkinWeightTransfer( const CSkinWeightTransfer& src );            /**< not implemented */
    CSkinWeightTransfer& operator=( const CSkinWeightTransfer& src ); /**< not implemented */

    UInt32 BoneIndex( const CORE::CString& name );
    void Widen( UInt32 width );
    void Accumulate( UInt32 sourceVertex, Float64 share );
    bool IsCancelled( void ) const;
    void ReportProgress( Float32 fraction ) const;

    TCancellationCheck m_cancellationCheck;
    TProgressReport m_progressReport;
    void* m_controlContext;
    TMesh m_mesh;                       /**< the source vertices (and triangles for surfaces) in source space */
    TBvh m_bvh;
    TKdTree m_kdTree;
    bool m_surfaces;
    bool m_points;
    bool m_built;
    Float64 m_spacing;
    UInt32 m_width;                     /**< influences per source vertex */
    TUInt32Vector m_bones;              /**< source vertex x width: index in m_boneTable */
    TFloatVector m_weights;             /**< source vertex x width */
    CORE::CString::StringVector m_boneTable;
    TBoneIndexMap m_boneIndex;
    TFloat64Vector m_accumulated;       /**< per bone of the table, for one target vertex */
    TUInt32Vector m_touched;            /**< the bones of m_accumulated that are not 0 */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSKINWEIGHTTRANSFER_H ? */
