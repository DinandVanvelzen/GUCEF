/*
 *  assetpluginUNREAL: A pose asset of Unreal as the reader gives it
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSET_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSET_H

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
 *  What a PoseAsset export holds that the conversion needs: the poses with their names, the bones (tracks) they move,
 *  the transform of every track in every pose and the values of the curves. A transform is the full local transform of
 *  the bone, or for an additive pose asset the delta over the base pose ('poseTracksAreDelta').
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealPoseAsset
{
    public:

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SBoneTransform
    {
        public:

        Float64 rotation[ 4 ];              /**< x, y, z, w */
        Float64 translation[ 3 ];
        Float64 scale[ 3 ];
        bool present;                       /**< false: the pose has no value for the track (the reference pose, or no delta) */

        SBoneTransform( void );
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SPose
    {
        public:

        GUCEF::vector< SBoneTransform > tracks;     /**< one per track of the asset */
        GUCEF::vector< Float32 > curves;            /**< one per curve of the asset */

        SPose( void );
    };

    typedef GUCEF::vector< SPose > TPoseVector;

    CORE::CString name;
    CORE::CString skeletonPath;
    CORE::CString sourceAnimationPath;
    bool additive;                          /**< bAdditivePose */
    Int32 basePose;                         /**< BasePoseIndex, -1 for none */
    bool poseTracksAreDelta;                /**< the transforms of the poses are deltas over the base pose (additive, no full source poses) */
    CORE::CString::StringVector poseNames;
    CORE::CString::StringVector trackNames;
    CORE::CString::StringVector curveNames;
    TPoseVector poses;
    CORE::CString::StringVector notes;

    CUnrealPoseAsset( void );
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSET_H ? */
