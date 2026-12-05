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

#ifndef GUCEF_ANIMATION_CSCALARTRACK_H
#define GUCEF_ANIMATION_CSCALARTRACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTCURVE_H
#include "gucefMATH_CTCurve.h"
#define GUCEF_MATH_CTCURVE_H
#endif /* GUCEF_MATH_CTCURVE_H ? */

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
 *  A scalar curve of a clip: a morph weight, an IK weight or any game value. Constant, uniform, linear and step keys
 *  are stored as in the other tracks. Cubic keys are a gucefMATH CTCurve, so authored curves have the tangent modes
 *  (free, linear, constant, auto, clamped auto) and wrap modes of every other curve; free tangents give exactly the
 *  glTF cubic spline.
 *
 *  Setters return false, leaving the track unchanged, for invalid input. Sampling is done by CTrackSampler.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CScalarTrack : public CTAnimationValueTrack< Float32 >
{
    public:

    typedef MATH::CTCurve< Float32 > TCurve;

    CScalarTrack( void );

    bool SetConstant( Float32 value );

    /** Value i is at the time i / frameRate */
    bool SetUniform( Float32 frameRate, const Float32* values, UInt32 count );

    /** Times must be finite, not negative and strictly increasing */
    bool SetKeyedLinear( const Float32* times, const Float32* values, UInt32 count );

    bool SetKeyedStep( const Float32* times, const Float32* values, UInt32 count );

    /** Cubic keys with free tangents (slopes per second) */
    bool SetKeyedCubic( const Float32* times, const Float32* inTangents, const Float32* values, const Float32* outTangents, UInt32 count );

    /** Cubic keys taken from a curve with at least one key, none at a negative time */
    bool SetCurve( const TCurve& curve );

    /** The keys of a cubic track; empty for the other encodings */
    const TCurve& GetCurve( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetKeyCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    Float32 GetStartTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    Float32 GetEndTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    static bool AreFiniteScalars( const Float32* values, UInt32 count );

    private:

    TCurve m_curve;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSCALARTRACK_H ? */
