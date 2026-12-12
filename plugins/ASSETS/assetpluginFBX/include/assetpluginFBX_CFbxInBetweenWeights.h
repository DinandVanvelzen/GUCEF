/*
 *  assetpluginFBX: the weights of the shapes of a blend channel with in-between shapes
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

#ifndef GUCEF_ASSETPLUGIN_FBX_CFBXINBETWEENWEIGHTS_H
#define GUCEF_ASSETPLUGIN_FBX_CFBXINBETWEENWEIGHTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_FBX_MACROS_H
#include "assetpluginFBX_macros.h"
#define GUCEF_ASSETPLUGIN_FBX_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_FBX_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace FBX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The weights of the shapes of one blend channel (its in-between keyframes) for a weight of the channel
 *  (0..1 = 0..100 percent).
 *
 *  The channel weight w blends linearly between neighbouring shapes: below the first target weight the first shape
 *  gets w / first; between two target weights the lower shape gets the part towards the upper one and the upper
 *  shape the part from the lower one; above the last target weight the last shape continues the slope of the last
 *  segment and the other shapes get zero.
 */
class GUCEF_ASSETPLUGIN_FBX_EXPORT_CPP CFbxInBetweenWeights
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;

    /** 'targetWeights' sorted ascending (ufbx_blend_keyframe::target_weight); 'out' gets one weight per shape */
    static void Map( const TFloatVector& targetWeights, Float32 channelWeight, TFloatVector& out );

    /** Adds to 'times' (sorted, unique) the times between neighbouring samples (t0,w0),(t1,w1) where the linearly interpolated
        channel weight crosses a target weight, so linear playback of the mapped weights is exact between samples */
    static void AddCrossings( const TFloatVector& targetWeights, const TFloatVector& sampleTimes, const TFloatVector& sampleWeights, TFloatVector& times );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace FBX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_FBX_CFBXINBETWEENWEIGHTS_H ? */
