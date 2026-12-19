/*
 *  assetpluginUNREAL: Deforms mesh data along the spline of a SplineMeshComponent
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHDEFORMER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHDEFORMER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#include "assetpluginUNREAL_CUnrealSplineMeshParams.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSUBMESH_H
#include "AssetConverterLib_CAssetSubMesh.h"
#define ASSETCONVERTERLIB_CASSETSUBMESH_H
#endif /* ASSETCONVERTERLIB_CASSETSUBMESH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The deformation of a SplineMeshComponent as the engine computes it in its vertex shader, as pure functions in double
 *  precision: the range of the mesh along the forward axis, the slice frame at a position along the spline (Hermite position and
 *  tangent, extrapolated linearly beyond the ends of the range, roll, scale and offset) and the deformation of points, normals and
 *  tangents of a sub mesh. The math is written so that it ports one to one to a shader.
 *
 *  A vertex P (component space) maps to alpha = ( P[A] - minZ ) * scaleZ along the forward axis A and to
 *  P' = position + xVec * ( scale.x * P[X] ) + yVec * ( scale.y * P[Y] ) where X and Y are the two other axes in cyclic order
 *  (A = X: Y, Z; A = Y: Z, X; A = Z: X, Y). Normals are carried by the inverse transpose of the linear part of the slice (the
 *  frame of the spline direction, xVec and yVec with the scale), tangents by the linear part; both are normalised afterwards.
 *
 *  The parameter range [minT, maxT] is the alpha range over which the Hermite curve is evaluated; outside it the curve continues
 *  along its end tangent. The functions without a range take [0, 1] when the parameters have no boundary and [-4, 4] when they
 *  have one (the largest extent the engine allows); ComputeSplineRange gives the range for the bounds of a mesh.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSplineMeshDeformer
{
    public:

    /**
     *  The start and the inverse length of the mesh range along the forward axis: from the SplineBoundary of the parameters, or
     *  from the bounds (origin and extent) of the mesh when the boundary is empty. False, with the outputs unchanged, when the
     *  range has no length.
     */
    static bool ComputeMinAndScale( const CUnrealSplineMeshParams& params, const Float64 boundsOrigin[ 3 ], const Float64 boundsExtent[ 3 ], Float64& minZ, Float64& scaleZ );

    /**
     *  The range of alpha over which the curve itself is evaluated: [0, 1] without a boundary; with one the extent of the mesh
     *  bounds along the forward axis in boundary units, limited to [-4, 4].
     */
    static bool ComputeSplineRange( const CUnrealSplineMeshParams& params, const Float64 boundsOrigin[ 3 ], const Float64 boundsExtent[ 3 ], Float64& minT, Float64& maxT );

    /** The frame of the slice at 'alpha' along the spline: the centre, the two cross section axes, the direction of the spline and the scale; the default range */
    static bool EvaluateSlice( const CUnrealSplineMeshParams& params, Float64 alpha, Float64 position[ 3 ], Float64 xVec[ 3 ], Float64 yVec[ 3 ], Float64 direction[ 3 ], Float64 scale[ 2 ] );

    /** The same for the range [minT, maxT] */
    static bool EvaluateSlice( const CUnrealSplineMeshParams& params, Float64 alpha, Float64 minT, Float64 maxT, Float64 position[ 3 ], Float64 xVec[ 3 ], Float64 yVec[ 3 ], Float64 direction[ 3 ], Float64 scale[ 2 ] );

    /** The deformed position of a point of the mesh (component space); the default range */
    static bool DeformPoint( const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ, const Float64 point[ 3 ], Float64 result[ 3 ] );

    /** The same for the range [minT, maxT] */
    static bool DeformPoint( const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ, Float64 minT, Float64 maxT, const Float64 point[ 3 ], Float64 result[ 3 ] );

    /**
     *  Deforms the positions, normals and tangents of a sub mesh in place, and the position, normal and tangent deltas of its
     *  morph targets by the linear part of the slice at the vertex; the sub mesh keeps its triangles and its tangent signs. False,
     *  with the sub mesh unchanged, when a stream does not match the vertex count or minZ and scaleZ are not finite. The default range.
     */
    static bool DeformSubMesh( ASSETCONVERTER::CAssetSubMesh& subMesh, const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ );

    /** The same for the range [minT, maxT] */
    static bool DeformSubMesh( ASSETCONVERTER::CAssetSubMesh& subMesh, const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ, Float64 minT, Float64 maxT );

    /** True when the parameters carry a boundary of their own (SplineBoundaryMin and SplineBoundaryMax differ) */
    static bool HasBoundary( const CUnrealSplineMeshParams& params );

    private:
    CUnrealSplineMeshDeformer( void );      /**< only static members */
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHDEFORMER_H ? */
