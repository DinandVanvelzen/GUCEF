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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCE_H
#include "assetpluginUNREAL_CUnrealAnimSequence.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCE_H ? */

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

CUnrealAnimSequence::STrack::STrack( void )
    : boneName()
    , boneTreeIndex( -1 )
    , positions()
    , rotations()
    , scales()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealAnimSequence::SCurve::SCurve( void )
    : name()
    , times()
    , values()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealAnimSequence::CUnrealAnimSequence( void )
    : name()
    , skeletonPath()
    , frameRateNumerator( 0 )
    , frameRateDenominator( 1 )
    , keyCount( 0 )
    , duration( 0.0 )
    , stepInterpolation( false )
    , loop( false )
    , additiveType( 0 )
    , refPoseType()
    , additiveBasePath()
    , notifyCount( 0 )
    , notifies()
    , syncMarkers()
    , rateScale( 1.0 )
    , forceRootLock( false )
    , retargetSource()
    , retargetSourceAsset()
    , retargetSourcePose()
    , tracks()
    , curves()
    , notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealAnimSequence::Clear( void )
{GUCEF_TRACE;

    *this = CUnrealAnimSequence();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
