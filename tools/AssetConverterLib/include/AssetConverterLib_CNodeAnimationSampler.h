/*
 *  AssetConverterLib: the local transform of a node in a clip of the intermediate, sampled at any time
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

#ifndef ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#define ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The local transform of one node in one clip of the intermediate: the translation, rotation and scale channels
 *  that target the node, sampled at any time. A path without a channel keeps the rest value of the node. Linear keys
 *  interpolate (rotations along the shortest arc), step keys hold, and cubic spline keys follow the glTF curve with
 *  their tangents (the keyed sampler of gucefANIMATION). An engine that plays keys linearly needs the times of
 *  GetKeyTimes() and those AddCurveTimes() puts between them.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CNodeAnimationSampler
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;

    CNodeAnimationSampler( const CAssetScene& scene, const CAssetAnimation& animation, UInt32 node );

    /** Whether a translation, rotation or scale channel of the clip targets the node */
    bool IsAnimated( void ) const;

    /** Whether a channel of the node has step keys */
    bool HasStepKeys( void ) const;

    /** The key times of the channels of the node together, sorted, each once */
    void GetKeyTimes( TFloatVector& times ) const;

    /**
     *  Puts times between those of GetKeyTimes() where a cubic spline channel leaves the straight line between two
     *  of them, so that linear playback of keys at all the times stays within 0.05 degrees, 0.0001 units of
     *  translation and 0.001 of scale of the curve. Channels without cubic spline keys add nothing.
     *  Returns the number of times added
     */
    UInt32 AddCurveTimes( TFloatVector& times ) const;

    MATH::TFloat32Transform3D Sample( Float32 time ) const;

    const MATH::TFloat32Transform3D& GetRest( void ) const;

    /**
     *  The values of a key of a channel: the value itself for linear and step keys, the middle of the three values
     *  of a cubic spline key. 'components' values are read into 'out'
     */
    static void ReadKey( const CAssetAnimationChannel& channel, UInt32 key, UInt32 components, Float32* out );

    private:

    void SamplePath( UInt32 path, Float32 time, Float32* out ) const;

    bool FollowsCurve( Float32 from, Float32 to ) const;

    void SubdivideCurve( Float32 from, Float32 to, UInt32 depth, TFloatVector& times ) const;

    private:

    const CAssetAnimationChannel* m_channels[ 3 ];
    MATH::TFloat32Transform3D m_rest;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H ? */
