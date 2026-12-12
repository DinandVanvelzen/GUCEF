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
 *  tangent, extrapolated linearly beyond the ends, roll, scale and offset) and the deformation of points, normals and tangents of
 *  a sub mesh. The math is written so that it ports one to one to a shader.
 *
 *  STUB: filled in by the sub work package WS22c. Until then every function returns false and leaves its output alone.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSplineMeshDeformer
{
    public:

    /** The start and the inverse length of the mesh range along the forward axis: from the SplineBoundary of the parameters, or from the bounds (origin and extent) of the mesh when the boundary is empty */
    static bool ComputeMinAndScale( const CUnrealSplineMeshParams& params, const Float64 boundsOrigin[ 3 ], const Float64 boundsExtent[ 3 ], Float64& minZ, Float64& scaleZ );

    /** The frame of the slice at 'alpha' along the spline: the centre, the two cross section axes, the direction of the spline and the scale */
    static bool EvaluateSlice( const CUnrealSplineMeshParams& params, Float64 alpha, Float64 position[ 3 ], Float64 xVec[ 3 ], Float64 yVec[ 3 ], Float64 direction[ 3 ], Float64 scale[ 2 ] );

    /** The deformed position of a point of the mesh (component space) */
    static bool DeformPoint( const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ, const Float64 point[ 3 ], Float64 result[ 3 ] );

    /** Deforms the positions, normals and tangents of a sub mesh in place; the sub mesh keeps its triangles and its tangent signs */
    static bool DeformSubMesh( ASSETCONVERTER::CAssetSubMesh& subMesh, const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ );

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
