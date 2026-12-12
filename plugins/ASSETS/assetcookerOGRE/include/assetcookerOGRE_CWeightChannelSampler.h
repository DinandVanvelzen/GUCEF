/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CWEIGHTCHANNELSAMPLER_H
#define GUCEF_ASSETCOOKER_OGRE_CWEIGHTCHANNELSAMPLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONCHANNEL_H
#include "AssetConverterLib_CAssetAnimationChannel.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONCHANNEL_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONCHANNEL_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One weights channel sampled like CNodeAnimationSampler samples transforms: linear keys interpolate, step keys hold
 *  and cubic spline keys follow the glTF Hermite curve with their tangents. The channel must outlive the sampler.
 *  Ogre plays pose keys linearly, so a cooked clip needs the times of GetPlaybackTimes().
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CWeightChannelSampler
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;

    CWeightChannelSampler( const ASSETCONVERTER::CAssetAnimationChannel& channel, UInt32 targetCount );

    /** The weight of every target at a time: 'targetCount' values into 'out' */
    void Sample( Float32 time, Float32* out ) const;

    /**
     *  The key times, plus for step keys a time 1e-4 s before each next key (holding the value), plus for cubic keys the
     *  times where linear playback would leave the curve by more than 0.001 (bisection, at most 8 deep); sorted, each once
     */
    void GetPlaybackTimes( TFloatVector& times ) const;

    private:

    void ReadKey( UInt32 key, Float32* out ) const;

    bool FollowsCurve( Float32 from, Float32 to ) const;

    void SubdivideCurve( Float32 from, Float32 to, UInt32 depth, TFloatVector& times ) const;

    private:

    const ASSETCONVERTER::CAssetAnimationChannel& m_channel;
    UInt32 m_targetCount;
    size_t m_stride;        /**< the values of one key */
    bool m_cubic;           /**< cubic spline keys: in tangent, value and out tangent per key */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CWEIGHTCHANNELSAMPLER_H ? */
