/*
 *  AssetConverterLib: keys of a node transform over time as animation channels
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

#ifndef ASSETCONVERTERLIB_CTRANSFORMCHANNELBUILDER_H
#define ASSETCONVERTERLIB_CTRANSFORMCHANNELBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATION_H
#include "AssetConverterLib_CAssetAnimation.h"
#define ASSETCONVERTERLIB_CASSETANIMATION_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATION_H ? */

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
 *  Collects the keys of the local transform of one node over time and writes them as the translation, rotation and scale
 *  channels of an animation. The keys are linear. The rotations of consecutive keys are put in the same hemisphere so that
 *  the interpolation takes the short way. The times are in seconds.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CTransformChannelBuilder
{
    public:

    CTransformChannelBuilder( void );

    ~CTransformChannelBuilder();

    /** Adds a key; the times must not decrease from key to key */
    void AddKey( Float32 seconds, const MATH::TFloat32Transform3D& transform );

    UInt32 GetKeyCount( void ) const;

    Float32 GetFirstTime( void ) const;

    Float32 GetLastTime( void ) const;

    /** Appends the three channels of the keys, for 'node', to the animation; nothing for a builder without keys */
    void AppendChannels( UInt32 node, CAssetAnimation& animation ) const;

    /**
     *  Splits a matrix in translation, rotation and scale. False for a matrix with shear, a perspective part or a zero
     *  scale: the transform then has the translation, no rotation and the lengths of the axes as scale.
     */
    static bool FromMatrix( const MATH::TFloat64Matrix4D& matrix, MATH::TFloat32Transform3D& transform );

    private:

    CTransformChannelBuilder( const CTransformChannelBuilder& src );
    CTransformChannelBuilder& operator=( const CTransformChannelBuilder& src );

    GUCEF::vector< Float32 > m_times;
    GUCEF::vector< Float32 > m_translations;
    GUCEF::vector< Float32 > m_rotations;
    GUCEF::vector< Float32 > m_scales;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CTRANSFORMCHANNELBUILDER_H ? */
