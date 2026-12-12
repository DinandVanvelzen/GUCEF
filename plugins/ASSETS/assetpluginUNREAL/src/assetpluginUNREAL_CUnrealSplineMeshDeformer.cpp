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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHDEFORMER_H
#include "assetpluginUNREAL_CUnrealSplineMeshDeformer.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHDEFORMER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHDEFORMER_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::ComputeMinAndScale( const CUnrealSplineMeshParams& params, const Float64 boundsOrigin[ 3 ], const Float64 boundsExtent[ 3 ], Float64& minZ, Float64& scaleZ )
{GUCEF_TRACE;

    (void) params;
    (void) boundsOrigin;
    (void) boundsExtent;
    (void) minZ;
    (void) scaleZ;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::EvaluateSlice( const CUnrealSplineMeshParams& params, Float64 alpha, Float64 position[ 3 ], Float64 xVec[ 3 ], Float64 yVec[ 3 ], Float64 direction[ 3 ], Float64 scale[ 2 ] )
{GUCEF_TRACE;

    (void) params;
    (void) alpha;
    (void) position;
    (void) xVec;
    (void) yVec;
    (void) direction;
    (void) scale;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::DeformPoint( const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ, const Float64 point[ 3 ], Float64 result[ 3 ] )
{GUCEF_TRACE;

    (void) params;
    (void) minZ;
    (void) scaleZ;
    (void) point;
    (void) result;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::DeformSubMesh( ASSETCONVERTER::CAssetSubMesh& subMesh, const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ )
{GUCEF_TRACE;

    (void) subMesh;
    (void) params;
    (void) minZ;
    (void) scaleZ;
    return false;
}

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
