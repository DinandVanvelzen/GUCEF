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

#ifndef GUCEF_INPUT_CTRIGGERRESPONSE_H
#define GUCEF_INPUT_CTRIGGERRESPONSE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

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
 *  The response of an analog trigger (0..1) or of a half axis used the same way: inner and outer dead zone, a curve,
 *  and the threshold with hysteresis that turns it into a button.
 */
class GUCEF_INPUT_PUBLIC_CPP CTriggerResponse
{
    public:

    static const Float32 DefaultInnerDeadZone;
    static const Float32 DefaultOuterDeadZone;
    static const Float32 DefaultPressThreshold;
    static const Float32 DefaultReleaseThreshold;

    CTriggerResponse( void );

    void SetDeadZones( Float32 inner, Float32 outer );
    Float32 GetInnerDeadZone( void ) const;
    Float32 GetOuterDeadZone( void ) const;

    void SetCurveExponent( Float32 exponent );
    Float32 GetCurveExponent( void ) const;

    /** Press at 'press' and above, release below 'release' (release <= press) */
    void SetButtonThresholds( Float32 press, Float32 release );
    Float32 GetPressThreshold( void ) const;
    Float32 GetReleaseThreshold( void ) const;

    /** The processed value 0..1 of a raw value 0..1 */
    Float32 Process( Float32 raw ) const;

    /** The button state for a raw value given the previous button state */
    bool IsPressed( Float32 raw, bool wasPressed ) const;

    private:

    Float32 m_innerDeadZone;
    Float32 m_outerDeadZone;
    Float32 m_curveExponent;
    Float32 m_pressThreshold;
    Float32 m_releaseThreshold;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CTRIGGERRESPONSE_H ? */
