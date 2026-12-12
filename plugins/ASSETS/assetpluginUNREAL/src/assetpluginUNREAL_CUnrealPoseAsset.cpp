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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSET_H
#include "assetpluginUNREAL_CUnrealPoseAsset.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSET_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSET_H ? */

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

CUnrealPoseAsset::SBoneTransform::SBoneTransform( void )
    : present( false )
{GUCEF_TRACE;

    rotation[ 0 ] = rotation[ 1 ] = rotation[ 2 ] = 0.0;
    rotation[ 3 ] = 1.0;
    translation[ 0 ] = translation[ 1 ] = translation[ 2 ] = 0.0;
    scale[ 0 ] = scale[ 1 ] = scale[ 2 ] = 1.0;
}

/*-------------------------------------------------------------------------*/

CUnrealPoseAsset::SPose::SPose( void )
    : tracks()
    , curves()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealPoseAsset::CUnrealPoseAsset( void )
    : name()
    , skeletonPath()
    , sourceAnimationPath()
    , additive( false )
    , basePose( 0 )
    , poseTracksAreDelta( false )
    , poseNames()
    , trackNames()
    , curveNames()
    , poses()
    , notes()
{GUCEF_TRACE;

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
