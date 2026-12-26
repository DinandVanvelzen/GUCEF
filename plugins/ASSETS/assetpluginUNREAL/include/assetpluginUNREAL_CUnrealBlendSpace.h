/*
 *  assetpluginUNREAL: A blend space asset of Unreal as the reader gives it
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACE_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  What a BlendSpace, BlendSpace1D, AimOffsetBlendSpace or AimOffsetBlendSpace1D export holds that the conversion
 *  needs: the axes (range, grid, wrap and the smoothing of the input), the samples (animation, position, rate), the
 *  weights of the grid points (UE4 and 'bInterpolateUsingGrid'), the triangles (UE5 2D) or segments (UE5 1D) and the
 *  interpolation of the sample weights. Units are those of the source (cm/s, degrees).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealBlendSpace
{
    public:

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SAxis
    {
        public:

        CORE::CString name;                 /**< DisplayName of the axis, empty when it is "None" */
        Float64 minimum;
        Float64 maximum;
        Int32 gridDivisions;                /**< GridNum */
        bool snapToGrid;
        bool wrap;                          /**< bWrapInput */
        CORE::CString smoothingType;        /**< "average", "linear", "cubic", "easeInOut", "exponential", "springDamper"; empty: none */
        Float64 smoothingTime;              /**< InterpolationTime, 0: no smoothing */
        Float64 dampingRatio;
        Float64 maxSpeed;                   /**< 0: unlimited */

        SAxis( void );
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SSample
    {
        public:

        CORE::CString animationPath;        /**< the object path of the AnimSequence of the sample, empty for none */
        Float64 position[ 3 ];
        Float64 rateScale;

        SSample( void );
    };

    /** One grid point: up to three samples with a weight, sample -1 is unused */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SGridElement
    {
        public:

        Int32 samples[ 3 ];
        Float32 weights[ 3 ];

        SGridElement( void );
    };

    typedef GUCEF::vector< SSample > TSampleVector;
    typedef GUCEF::vector< SGridElement > TGridElementVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    CORE::CString name;
    CORE::CString skeletonPath;
    bool twoDimensions;
    bool additive;                          /**< an AimOffset blend space: its samples are additive */
    bool loop;
    SAxis axes[ 2 ];
    TSampleVector samples;
    TGridElementVector grid;                /**< x-major: the point ( x, y ) is element x + y * ( divisions of x + 1 ) */
    bool useGrid;                           /**< the weights come from the grid (UE4, or bInterpolateUsingGrid) */
    TUInt32Vector triangles;                /**< sample index triples (2D) */
    TUInt32Vector segments;                 /**< sample index pairs (1D) */
    Float64 weightSpeed;                    /**< TargetWeightInterpolationSpeedPerSec, 0: off */
    bool weightEaseInOut;
    CORE::CString::StringVector notes;

    CUnrealBlendSpace( void );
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACE_H ? */
