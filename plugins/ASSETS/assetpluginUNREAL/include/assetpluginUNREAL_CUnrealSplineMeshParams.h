/*
 *  assetpluginUNREAL: The parameters of a SplineMeshComponent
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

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
 *  The parameters of a SplineMeshComponent: the Hermite spline between the two ends (position, tangent, roll in radians, scale,
 *  offset), the mesh axis that runs along the spline, the up direction, the interpolation of roll and scale and the optional
 *  boundary of the mesh range. The defaults are those of the engine. Values are Float64: the deformation is computed in double
 *  precision.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSplineMeshParams
{
    public:

    enum EAxis
    {
        AXIS_X = 0,
        AXIS_Y     ,
        AXIS_Z
    };

    Float64 startPos[ 3 ];
    Float64 startTangent[ 3 ];
    Float64 startScale[ 2 ];
    Float64 startRoll;                      /**< radians */
    Float64 startOffset[ 2 ];
    Float64 endPos[ 3 ];
    Float64 endTangent[ 3 ];
    Float64 endScale[ 2 ];
    Float64 endRoll;                        /**< radians */
    Float64 endOffset[ 2 ];
    EAxis forwardAxis;                      /**< the axis of the mesh that follows the spline */
    Float64 splineUpDir[ 3 ];
    bool smoothInterpRollScale;             /**< roll and scale follow smoothstep( alpha ) instead of alpha */
    Float64 splineBoundaryMin;              /**< the range of the mesh along the axis that maps onto the spline; Min == Max: the bounds of the mesh */
    Float64 splineBoundaryMax;

    CUnrealSplineMeshParams( void );

    /**
     *  Reads the parameters from the properties of the component: the SplineParams struct, ForwardAxis, SplineUpDir,
     *  bSmoothInterpRollScale, SplineBoundaryMin and SplineBoundaryMax; what is absent keeps the value the member holds (the
     *  default of a new object). 'ue4Version' is the file version of the package: before UE4_SPLINE_MESH_ORIENTATION the forward
     *  axis is Z, the rolls are turned by minus a quarter circle and the offsets are rotated (a second Read of the same object
     *  applies that again). False when a value is not a finite number or the axis is not X, Y or Z; the values read so far stay.
     */
    bool Read( const CUnrealObjectProperties& properties, UInt32 ue4Version );

    /** A canonical text of all values, each rounded to 1e-4, that is equal for parameter sets that bake to the same mesh */
    CORE::CString GetKey( void ) const;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H ? */
