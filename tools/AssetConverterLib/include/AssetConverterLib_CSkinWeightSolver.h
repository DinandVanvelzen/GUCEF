/*
 *  AssetConverterLib: automatic skin weights for target bones inside a region of a submesh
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

#ifndef ASSETCONVERTERLIB_CSKINWEIGHTSOLVER_H
#define ASSETCONVERTERLIB_CSKINWEIGHTSOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H
#include "gucefGEOMETRY_CTMeshGeodesicDistance.h"
#define GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H
#endif /* GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H ? */

#ifndef ASSETCONVERTERLIB_CISKINWEIGHTMETHOD_H
#include "AssetConverterLib_CISkinWeightMethod.h"
#define ASSETCONVERTERLIB_CISKINWEIGHTMETHOD_H
#endif /* ASSETCONVERTERLIB_CISKINWEIGHTMETHOD_H ? */

#ifndef ASSETCONVERTERLIB_SSKINWEIGHTRESULT_H
#include "AssetConverterLib_SSkinWeightResult.h"
#define ASSETCONVERTERLIB_SSKINWEIGHTRESULT_H
#endif /* ASSETCONVERTERLIB_SSKINWEIGHTRESULT_H ? */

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

class CAssetScene;

/**
 *  Automatic skin weights: new weights for the target bones of a problem inside a
 *  region of one submesh, as a weight set of a rig edit document that CRigEditApplier applies.
 *
 *  Steps of Solve, on the calling thread (run it as a task of the task manager for large meshes):
 *  1. Weld the submesh by position (parameters.weldTolerance): split vertices of UV seams become one vertex of the
 *     edge graph and get the same weights. Build a CTMeshBvh and the vertex normals of the welded mesh
 *     (turned outward when the signed volume says the triangles face inward).
 *  2. The method (parameters.method, made by the factory of CAssetConverterGlobal unless SetMethod gave one) gives
 *     every welded vertex its bone (ComputeBone) when the default region needs it: a skinned submesh without 'region'.
 *  3. Region and blend:
 *     - with 'region' set in the problem: those vertices, blend 1;
 *     - a submesh without influences: every vertex, blend 1;
 *     - otherwise the core is the vertices whose bone is a target bone (blend 1), and the blend band is the other
 *       vertices within W = blendBand x the mean target bone length of the attach joint, measured from the joint
 *       straight to a surface vertex it sees and on along the surface (geodesic). With g_c the surface distance to the
 *       core and g_a that distance to the attach joint, a band vertex blends t = g_c / ( g_c + W - g_a ) into
 *       blend = 1 - smoothstep( t ): 1 at the core, 0 at the edge of the band.
 *     Then the method gives the vertices of the region and band, and only those, their raw target weights
 *     (PrepareRegion, then ComputeVertex per vertex): the cost follows the region, not the size of the mesh.
 *  4. Smoothing: parameters.smoothPasses Jacobi passes of the raw target weights (normalised) over the welded edge
 *     graph inside the region: w = ( w + mean of the neighbours in the region ) / 2. Region vertices with a neighbour
 *     outside the region keep their weights.
 *  5. Per vertex of the region: the existing influences on bones that are not targets, times ( 1 - blend ), plus the
 *     target weights times blend; normalised, the strongest parameters.maxInfluences kept, weights below
 *     parameters.minWeight dropped, normalised again. A vertex left without weight goes to its bone at 1.
 *  Vertices outside the region are not listed in the weight set, so their weights do not change. The set carries the
 *  positions of its vertices ("positionsOf"), for the closest-point transfer of a changed source.
 *
 *  Determinism: fixed iteration orders and Float64 sums: the same problem gives the same bytes. Work arrays are kept
 *  between solves (they are resized, not freed). One solve at a time per object.
 *
 *  Cancellation and progress: an optional check, polled between steps and every few thousand vertices, and an optional
 *  progress report (0 to 1); a cancelled solve returns false with "cancelled" in the problem of the result.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSkinWeightSolver
{
    public:

    typedef bool (*TCancellationCheck)( void* context );
    typedef void (*TProgressReport)( void* context, Float32 fraction );

    CSkinWeightSolver( void );

    ~CSkinWeightSolver();

    /** Cancellation check and progress report, both optional; 'context' goes to both */
    void SetControl( TCancellationCheck check, TProgressReport progress, void* context );

    /** A method to use instead of the one the factory makes for parameters.method; a null pointer goes back to the factory */
    void SetMethod( TSkinWeightMethodPtr method );

    /** Solves the problem (see the class comment); false with the reason in result.problem */
    bool Solve( const SSkinWeightProblem& problem, SSkinWeightResult& result );

    /**
     *  Fills a problem from a scene: the submesh, every joint of the skin as a bone (head: the bind of the joint, the
     *  inverse of its inverse bind matrix; tail: the bind of its child joint that is a target, else of its only child
     *  joint, else the mean of its child joints; a leaf is extended along its parent bone by the length of that bone),
     *  'targetBones' marked as targets and the bind of 'attachBone' as the attach joint (no attach when it is empty).
     *  The parameters of 'problem' are kept. False with the reason in 'problemText' for a missing skin, submesh or bone.
     */
    static bool BuildProblem( const CAssetScene& scene, Int32 skinIndex, UInt32 mesh, UInt32 subMesh,
                              const CORE::CString::StringVector& targetBones, const CORE::CString& attachBone,
                              SSkinWeightProblem& problem, CORE::CString& problemText );

    private:

    typedef GEOMETRY::CTTriangleMesh< Float64 > TMesh;
    typedef GEOMETRY::CTMeshBvh< Float64 > TBvh;
    typedef GEOMETRY::CTMeshGeodesicDistance< Float64 > TGeodesic;
    typedef MATH::CTPoint3D< Float64 > TPoint;
    typedef MATH::CTVector3D< Float64 > TVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float64 > TFloat64Vector;

    CSkinWeightSolver( const CSkinWeightSolver& src );            /**< not implemented */
    CSkinWeightSolver& operator=( const CSkinWeightSolver& src ); /**< not implemented */

    bool Weld( const SSkinWeightProblem& problem );
    void ComputeBlend( const SSkinWeightProblem& problem, bool skinned );
    void Smooth( const SSkinWeightProblem& problem );
    void WriteWeights( const SSkinWeightProblem& problem, SSkinWeightResult& result );
    bool IsCancelled( void ) const;
    void ReportProgress( Float32 fraction ) const;
    void NormaliseTargets( UInt32 weldedVertex );

    TCancellationCheck m_cancellationCheck;
    TProgressReport m_progressReport;
    void* m_controlContext;
    TSkinWeightMethodPtr m_method;

    TMesh m_mesh;
    TBvh m_bvh;
    TGeodesic m_geodesic;
    GUCEF::vector< TVector > m_normals;
    TUInt32Vector m_weldOf;             /**< submesh vertex to welded vertex */
    TUInt32Vector m_order;
    TUInt32Vector m_targets;            /**< bone indices of the targets */
    TFloat64Vector m_raw;               /**< welded vertex x target: target weights */
    TFloat64Vector m_scratch;
    TFloat64Vector m_boneWeights;       /**< all bones of one vertex */
    GUCEF::vector< Int32 > m_bone;      /**< welded vertex: its bone */
    TFloat64Vector m_blend;             /**< welded vertex: blend, 0 outside the region */
    TFloat64Vector m_coreDistance;
    GUCEF::vector< UInt8 > m_inRegion;
    GUCEF::vector< UInt8 > m_fixed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSKINWEIGHTSOLVER_H ? */
