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

#ifndef GUCEF_INPUT_CGAMEPAD_H
#define GUCEF_INPUT_CGAMEPAD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CABSTRACTINPUTDEVICE_H
#include "gucefINPUT_CAbstractInputDevice.h"
#define GUCEF_INPUT_CABSTRACTINPUTDEVICE_H
#endif /* GUCEF_INPUT_CABSTRACTINPUTDEVICE_H ? */

#ifndef GUCEF_INPUT_CGAMEPADDESCRIPTOR_H
#include "gucefINPUT_CGamepadDescriptor.h"
#define GUCEF_INPUT_CGAMEPADDESCRIPTOR_H
#endif /* GUCEF_INPUT_CGAMEPADDESCRIPTOR_H ? */

#ifndef GUCEF_INPUT_CGAMEPADSTATE_H
#include "gucefINPUT_CGamepadState.h"
#define GUCEF_INPUT_CGAMEPADSTATE_H
#endif /* GUCEF_INPUT_CGAMEPADSTATE_H ? */

#ifndef GUCEF_INPUT_CGAMEPADBUTTONEVENTDATA_H
#include "gucefINPUT_CGamepadButtonEventData.h"
#define GUCEF_INPUT_CGAMEPADBUTTONEVENTDATA_H
#endif /* GUCEF_INPUT_CGAMEPADBUTTONEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CGAMEPADAXISEVENTDATA_H
#include "gucefINPUT_CGamepadAxisEventData.h"
#define GUCEF_INPUT_CGAMEPADAXISEVENTDATA_H
#endif /* GUCEF_INPUT_CGAMEPADAXISEVENTDATA_H ? */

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
 *  A gamepad in the standard layout (EGamepadButton, EGamepadAxis), a device of the input controller next to the mice
 *  and keyboards. Gamepads belong to no window: their events carry no input context.
 *
 *  Triggers of a pad with analog triggers also press GAMEPADBUTTON_TRIGGER_LEFT / _RIGHT past a threshold with
 *  hysteresis (press at 0.5, release at 0.35 by default), so a trigger is usable as a button.
 *
 *  Calibration: the first value a stick axis reports while it is near the centre (within 0.25) is its rest offset;
 *  GetCalibratedAxis() subtracts it. ResetCalibration() takes it again from the next values.
 */
class GUCEF_INPUT_PUBLIC_CPP CGamepad : public CAbstractInputDevice
{
    public:

    static const CORE::CEvent GamepadButtonEvent;   /**< a button went down or up, data = CGamepadButtonEventData */
    static const CORE::CEvent GamepadAxisEvent;     /**< an axis changed, data = CGamepadAxisEventData (raw value) */
    static const CORE::CEvent GamepadStateEvent;    /**< once per input pulse when anything changed, data = CGamepadState */

    static void RegisterEvents( void );

    static const char* DeviceType;

    public:

    Int32 GetDeviceId( void ) const;

    /** The descriptor with the player index the controller gave */
    const CGamepadDescriptor& GetDescriptor( void ) const;

    Int32 GetPlayerIndex( void ) const;

    const CGamepadState& GetState( void ) const;

    bool IsButtonPressed( EGamepadButton button ) const;

    /** The raw value of an axis: after mapping, before calibration and dead zones */
    Float32 GetAxis( EGamepadAxis axis ) const;

    /** The value of an axis with its rest offset subtracted */
    Float32 GetCalibratedAxis( EGamepadAxis axis ) const;

    Float32 GetRestOffset( EGamepadAxis axis ) const;

    /** The rest offsets are measured again from the next values near the centre */
    void ResetCalibration( void );

    void SetTriggerButtonThresholds( Float32 press, Float32 release );

    /** Asks the driver to run the motors (0..1 each); false when the pad or its driver has no rumble */
    bool SetRumble( Float32 lowFrequency, Float32 highFrequency, Float32 leftTrigger, Float32 rightTrigger, UInt32 durationInMilliseconds );

    virtual const char* GetDeviceType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsDeviceType( const char* deviceType ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CInputDriver* GetInputDriver( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:
    friend class CInputController;

    CGamepad( CInputDriver& inputDriver, const CGamepadDescriptor& descriptor );

    virtual ~CGamepad();

    void SetPlayerIndex( Int32 playerIndex );

    void SetButton( EGamepadButton button, bool pressed, UInt64 timestamp );

    void SetAxis( EGamepadAxis axis, Float32 value, UInt64 timestamp );

    /** Releases every button and rests every axis, with their events */
    void ReleaseAll( UInt64 timestamp );

    /** Raises GamepadStateEvent when the state changed since the last call */
    void FlushStateEvent( void );

    private:

    CGamepad( const CGamepad& src );            /**< cannot be used */
    CGamepad& operator=( const CGamepad& src ); /**< cannot be used */

    private:

    CInputDriver* m_inputDriver;
    CGamepadDescriptor m_descriptor;
    CGamepadState m_state;
    UInt64 m_lastFlushedSequence;
    Float32 m_restOffsets[ GAMEPADAXIS_COUNT ];
    bool m_restOffsetTaken[ GAMEPADAXIS_COUNT ];
    Float32 m_triggerPressThreshold;
    Float32 m_triggerReleaseThreshold;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CGAMEPAD_H ? */
