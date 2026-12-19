/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_INPUT_CSTICKRESPONSE_H
#define GUCEF_INPUT_CSTICKRESPONSE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CINPUTAXISSAMPLE_H
#include "gucefINPUT_CInputAxisSample.h"
#define GUCEF_INPUT_CINPUTAXISSAMPLE_H
#endif /* GUCEF_INPUT_CINPUTAXISSAMPLE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The response of one analog stick: a scaled radial inner dead zone, an outer dead zone where the magnitude
 *  saturates, a response curve and anti-snapback.
 *
 *  Below the inner dead zone the vector is zero; above it the magnitude is rescaled from (inner .. outer) to (0 .. 1),
 *  which keeps the direction. A stick that is let go springs through the centre: when the magnitude in the direction
 *  of the last sample falls faster than the release speed, the samples are marked releasing and the output is held at
 *  zero for the freeze time, and a deflection to the opposite side stays suppressed while its magnitude falls.
 *  Values passed in are calibrated (the rest offset of the device subtracted).
 */
class GUCEF_INPUT_PUBLIC_CPP CStickResponse
{
    public:

    static const Float32 DefaultInnerDeadZone;
    static const Float32 DefaultOuterDeadZone;
    static const Float32 DefaultReleaseSpeedInThrowsPerSecond;
    static const UInt32 DefaultReleaseFreezeInMicroseconds;

    CStickResponse( void );

    void SetInnerDeadZone( Float32 innerDeadZone );
    Float32 GetInnerDeadZone( void ) const;

    void SetOuterDeadZone( Float32 outerDeadZone );
    Float32 GetOuterDeadZone( void ) const;

    /** Magnitude drop per second, in full throws, from which a sample counts as a release */
    void SetReleaseSpeed( Float32 throwsPerSecond );
    Float32 GetReleaseSpeed( void ) const;

    void SetReleaseFreezeInMicroseconds( UInt32 freeze );
    UInt32 GetReleaseFreezeInMicroseconds( void ) const;

    /** Dead zones and curve without state: the processed vector of a raw vector */
    void Shape( Float32 rawX, Float32 rawY, Float32 curveExponent, Float32& processedX, Float32& processedY ) const;

    /**
     *  Processes one sample with anti-snapback and fills the axis sample (raw and processed vectors, dead zones,
     *  releasing, time stamp). The frame serial of the sample is left to the caller.
     */
    void Process( Float32 rawX, Float32 rawY, UInt64 timeInMicroseconds, Float32 curveExponent, CInputAxisSample& sample );

    /** Forgets the history of the stick */
    void Reset( void );

    bool IsReleasing( void ) const;

    private:

    Float32 m_innerDeadZone;
    Float32 m_outerDeadZone;
    Float32 m_releaseSpeed;
    UInt32 m_releaseFreeze;
    Float32 m_lastX;
    Float32 m_lastY;
    UInt64 m_lastTime;
    bool m_hasLast;
    bool m_releasing;
    UInt64 m_releaseStart;
    Float32 m_releaseDirX;
    Float32 m_releaseDirY;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CSTICKRESPONSE_H ? */
