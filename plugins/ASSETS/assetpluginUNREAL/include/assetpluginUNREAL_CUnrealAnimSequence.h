/*
 *  assetpluginUNREAL: An animation sequence as the source states it: raw tracks per bone, curves and facts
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCE_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONEVENT_H
#include "AssetConverterLib_CAssetAnimationEvent.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONEVENT_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONEVENT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSYNCMARKER_H
#include "AssetConverterLib_CAssetSyncMarker.h"
#define ASSETCONVERTERLIB_CASSETSYNCMARKER_H
#endif /* ASSETCONVERTERLIB_CASSETSYNCMARKER_H ? */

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
 *  An AnimSequence read from an editor package, in the form every storage layout of the engine is brought to: per animated bone one
 *  track with the keys of position, rotation and scale in the local space of the bone (the axes of Unreal, rotations as x, y, z, w),
 *  and the float curves. The keys of a track are 1 (constant) or keyCount; key k lies at k * duration / ( keyCount - 1 ) seconds, or
 *  at k * frameRateDenominator / frameRateNumerator seconds for the layouts that state a frame rate.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealAnimSequence
{
    public:

    class STrack
    {
        public:

        CORE::CString boneName;
        Int32 boneTreeIndex;                    /**< the bone in the reference skeleton of the skeleton asset, -1 when the layout does not state it */
        GUCEF::vector< Float32 > positions;     /**< 3 per key (x, y, z) */
        GUCEF::vector< Float32 > rotations;     /**< 4 per key (x, y, z, w) */
        GUCEF::vector< Float32 > scales;        /**< 3 per key (x, y, z) */

        STrack( void );
    };

    class SCurve
    {
        public:

        CORE::CString name;                     /**< a morph target or material parameter name */
        GUCEF::vector< Float32 > times;         /**< seconds */
        GUCEF::vector< Float32 > values;

        SCurve( void );
    };

    typedef GUCEF::vector< STrack > TTrackVector;
    typedef GUCEF::vector< SCurve > TCurveVector;

    CORE::CString name;
    CORE::CString skeletonPath;                 /**< the object path of the skeleton asset */
    Int32 frameRateNumerator;                   /**< frames per second: numerator / denominator, 0 when the layout does not state it */
    Int32 frameRateDenominator;
    UInt32 keyCount;                            /**< the number of keys of a full track */
    Float64 duration;                           /**< seconds */
    bool stepInterpolation;                     /**< EAnimInterpolationType::Step, else linear */
    bool loop;
    Int32 additiveType;                         /**< EAdditiveAnimationType: 0 none, 1 local space, 2 mesh space (rotation offset) */
    CORE::CString refPoseType;                  /**< EAdditiveBasePoseType of an additive animation */
    CORE::CString additiveBasePath;             /**< the object path of the base pose animation, empty when none */
    UInt32 notifyCount;                         /**< the number of notifies of the sequence, as stored */
    GUCEF::vector< ASSETCONVERTER::CAssetAnimationEvent > notifies;     /**< the notifies in seconds: the trigger time, the duration of a notify state */
    GUCEF::vector< ASSETCONVERTER::CAssetSyncMarker > syncMarkers;      /**< AuthoredSyncMarkers */
    Float64 rateScale;                          /**< RateScale: the play rate the sequence is authored with */
    bool forceRootLock;                         /**< bForceRootLock: the root motion of the sequence is not used */
    CORE::CString retargetSource;               /**< the name of the retarget source of the skeleton whose pose the animation was made on (RetargetSource), empty for none */
    CORE::CString retargetSourceAsset;          /**< the object path of the mesh the animation was made on (RetargetSourceAsset), empty for none */
    GUCEF::vector< Float64 > retargetSourcePose;    /**< RetargetSourceAssetReferencePose: ten numbers per bone of the skeleton (rotation x y z w, translation x y z, scale x y z), empty when the sequence holds none */
    TTrackVector tracks;
    TCurveVector curves;
    CORE::CString::StringVector notes;          /**< what the reader noticed on the way */

    CUnrealAnimSequence( void );

    void Clear( void );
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCE_H ? */
