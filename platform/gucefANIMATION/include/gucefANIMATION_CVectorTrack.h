/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CVECTORTRACK_H
#define GUCEF_ANIMATION_CVECTORTRACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

#ifndef GUCEF_ANIMATION_CTANIMATIONVALUETRACK_H
#include "gucefANIMATION_CTAnimationValueTrack.h"
#define GUCEF_ANIMATION_CTANIMATIONVALUETRACK_H
#endif /* GUCEF_ANIMATION_CTANIMATIONVALUETRACK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The translation or scale keys of one bone or role. Non-finite values and tangents are refused.
 *
 *  Setters return false, leaving the track unchanged, for invalid input. Sampling is done by CTrackSampler.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CVectorTrack : public CTAnimationValueTrack< MATH::TFloat32Vector3D >
{
    public:

    bool SetConstant( const MATH::TFloat32Vector3D& value );

    /** Value i is at the time i / frameRate */
    bool SetUniform( Float32 frameRate, const MATH::TFloat32Vector3D* values, UInt32 count );

    /** Times must be finite, not negative and strictly increasing */
    bool SetKeyedLinear( const Float32* times, const MATH::TFloat32Vector3D* values, UInt32 count );

    bool SetKeyedStep( const Float32* times, const MATH::TFloat32Vector3D* values, UInt32 count );

    /** The tangents are slopes per second */
    bool SetKeyedCubic( const Float32* times                      ,
                        const MATH::TFloat32Vector3D* inTangents  ,
                        const MATH::TFloat32Vector3D* values      ,
                        const MATH::TFloat32Vector3D* outTangents ,
                        UInt32 count                              );

    private:

    static bool AreFiniteVectors( const MATH::TFloat32Vector3D* values, UInt32 count );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CVECTORTRACK_H ? */
