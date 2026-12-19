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

#ifndef GUCEF_INPUT_CHAPTICEFFECT_H
#define GUCEF_INPUT_CHAPTICEFFECT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_GAMEPADTYPES_H
#include "gucefINPUT_GamepadTypes.h"
#define GUCEF_INPUT_GAMEPADTYPES_H
#endif /* GUCEF_INPUT_GAMEPADTYPES_H ? */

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
 *  A rumble effect of a gamepad: the low and high frequency motors and the trigger motors (0..1 each), the duration and
 *  an envelope (attack: the time to rise to full strength, decay: the time to fall to nothing at the end). The pattern
 *  of a device without motors (a phone) that plays the effect instead.
 */
class GUCEF_INPUT_PUBLIC_CPP CHapticEffect
{
    public:

    CHapticEffect( void );

    CHapticEffect( Float32 lowFrequency, Float32 highFrequency, UInt32 durationInMilliseconds, EDeviceHapticPattern devicePattern );

    void SetLowFrequency( Float32 strength );
    Float32 GetLowFrequency( void ) const;

    void SetHighFrequency( Float32 strength );
    Float32 GetHighFrequency( void ) const;

    void SetLeftTrigger( Float32 strength );
    Float32 GetLeftTrigger( void ) const;

    void SetRightTrigger( Float32 strength );
    Float32 GetRightTrigger( void ) const;

    void SetDurationInMilliseconds( UInt32 duration );
    UInt32 GetDurationInMilliseconds( void ) const;

    void SetEnvelope( UInt32 attackInMilliseconds, UInt32 decayInMilliseconds );
    UInt32 GetAttackInMilliseconds( void ) const;
    UInt32 GetDecayInMilliseconds( void ) const;

    /** Whether the strength changes over the duration */
    bool HasEnvelope( void ) const;

    /** The factor of the envelope (0..1) at a time since the start; 0 past the duration */
    Float32 GetEnvelopeFactor( UInt32 elapsedInMilliseconds ) const;

    void SetDevicePattern( EDeviceHapticPattern pattern );
    EDeviceHapticPattern GetDevicePattern( void ) const;

    private:

    Float32 m_lowFrequency;
    Float32 m_highFrequency;
    Float32 m_leftTrigger;
    Float32 m_rightTrigger;
    UInt32 m_duration;
    UInt32 m_attack;
    UInt32 m_decay;
    EDeviceHapticPattern m_devicePattern;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CHAPTICEFFECT_H ? */
