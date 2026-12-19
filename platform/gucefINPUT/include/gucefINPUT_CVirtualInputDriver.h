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

#ifndef GUCEF_INPUT_CVIRTUALINPUTDRIVER_H
#define GUCEF_INPUT_CVIRTUALINPUTDRIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

#ifndef GUCEF_INPUT_CINPUTDRIVER_H
#include "gucefINPUT_CInputDriver.h"
#define GUCEF_INPUT_CINPUTDRIVER_H
#endif /* GUCEF_INPUT_CINPUTDRIVER_H ? */

#ifndef GUCEF_INPUT_CINPUTMANUALCLOCK_H
#include "gucefINPUT_CInputManualClock.h"
#define GUCEF_INPUT_CINPUTMANUALCLOCK_H
#endif /* GUCEF_INPUT_CINPUTMANUALCLOCK_H ? */

#ifndef GUCEF_INPUT_CHAPTICEFFECT_H
#include "gucefINPUT_CHapticEffect.h"
#define GUCEF_INPUT_CHAPTICEFFECT_H
#endif /* GUCEF_INPUT_CHAPTICEFFECT_H ? */

#ifndef GUCEF_INPUT_CTOUCHFRAME_H
#include "gucefINPUT_CTouchFrame.h"
#define GUCEF_INPUT_CTOUCHFRAME_H
#endif /* GUCEF_INPUT_CTOUCHFRAME_H ? */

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
 *  An input driver for devices that exist only in software: an on screen keyboard, a script, a replay.
 *
 *  The devices it makes are the ordinary gucefINPUT devices of the input controller (CKeyboard), so the
 *  events they send are the same events a keyboard of the hardware sends: CKeyboard::KeyStateChangedEvent
 *  with the modifier state, CKeyboard::KeyModStateChangedEvent and CKeyboard::TextInputEvent. What receives
 *  them (CGUIInputAdapter, an input action map, code that subscribes to the keyboards) cannot tell the
 *  difference except by the device id and the driver of the device (CKeyboard::GetInputDriver()), which
 *  is how code that wants to know finds out.
 *
 *  Events carry an input context id, which is the window of the input driver that made them. A virtual
 *  device has no window: the sender says which input context its input is for (the id of the context
 *  of the window the GUI draws in), or -1 when it is for whoever listens.
 *
 *  The driver is not registered with the input controller and needs no input context; each instance
 *  keeps the devices it made and removes them when it goes.
 *
 *  Besides keyboards it makes gamepads, raw devices (raw joysticks) and touch surfaces with the same events as the
 *  drivers of the hardware, records the rumble asked of its gamepads, and has a manual clock that it can install as
 *  the clock of the input controller, so scripted input runs on a time the test decides.
 */
class GUCEF_INPUT_PUBLIC_CPP CVirtualInputDriver : public CInputDriver
{
    public:

    /** Virtual devices get ids from here upwards; real input drivers number their devices from 0 */
    static const Int32 FirstVirtualDeviceId;

    CVirtualInputDriver( void );

    virtual ~CVirtualInputDriver();

    virtual const CORE::TVersion* GetVersion( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Adds a keyboard to the input controller; its device id, or -1 when none could be made */
    Int32 CreateKeyboard( void );

    /** Removes a keyboard this driver made; false when it is none of them */
    bool DestroyKeyboard( Int32 deviceId );

    /** The keyboards of this driver that exist now */
    UInt32 GetKeyboardCount( void ) const;

    bool IsKeyboardOfThisDriver( Int32 deviceId ) const;

    /** A key went down or up on a keyboard of this driver */
    bool SendKey( Int32 inputContextId, Int32 deviceId, KeyCode keyCode, bool pressed );

    /** UTF-8 text typed on a keyboard of this driver, as a keyboard sends it after the keys that made it */
    bool SendText( Int32 inputContextId, Int32 deviceId, const CString& utf8Text );

    /** Adds a gamepad to the input controller; its device id, or -1 when none could be made */
    Int32 CreateGamepad( const CGamepadDescriptor& descriptor );

    /** Removes a gamepad this driver made: its buttons are released and its axes rest first */
    bool DestroyGamepad( Int32 deviceId );

    UInt32 GetGamepadCount( void ) const;

    bool IsGamepadOfThisDriver( Int32 deviceId ) const;

    /** A button of a gamepad of this driver; timestamp 0 takes the time of the controller's clock */
    bool SendGamepadButton( Int32 deviceId, EGamepadButton button, bool pressed, UInt64 timestamp = 0 );

    /** An axis of a gamepad of this driver: sticks -1..1 with Y positive down, triggers 0..1 */
    bool SendGamepadAxis( Int32 deviceId, EGamepadAxis axis, Float32 value, UInt64 timestamp = 0 );

    /** The rumble last asked of a gamepad of this driver (motor strengths and duration); false when none was asked */
    bool GetLastRumble( Int32 deviceId, CHapticEffect& rumble ) const;

    /** How often rumble was asked of gamepads of this driver */
    UInt32 GetRumbleRequestCount( void ) const;

    /** How often the driver was told that the devices of the system changed */
    UInt32 GetDeviceChangeNotificationCount( void ) const;

    /** Adds a raw device (a raw joystick); its device id, or -1 */
    Int32 CreateRawDevice( void );

    bool DestroyRawDevice( Int32 deviceId );

    bool SendDeviceBoolean( Int32 deviceId, UInt32 index, bool state );

    bool SendDeviceVariable( Int32 deviceId, UInt32 index, Float32 value );

    /** Adds a touch surface of an input context; its device id, or -1 */
    Int32 CreateTouchSurface( Int32 inputContextId );

    bool DestroyTouchSurface( Int32 deviceId );

    /** A contact that changed in the frame in progress of a touch surface of this driver */
    bool SendTouchPoint( Int32 deviceId, const CTouchPoint& point );

    /** Ends the frame in progress */
    bool SendTouchFrameEnd( Int32 deviceId );

    /** Every contact of a frame, then its end */
    bool SendTouchFrame( Int32 deviceId, const CTouchFrame& frame );

    /** Whether this driver acts as the device's own haptic actuator: PlayDeviceHaptic() then records the pattern */
    void SetHasDeviceHaptics( bool hasDeviceHaptics );

    /** The device patterns played, in order */
    const GUCEF::vector< EDeviceHapticPattern >& GetPlayedDeviceHaptics( void ) const;

    /** The clock of this driver; it moves only when told */
    CInputManualClock& GetManualClock( void );

    /** Makes the manual clock the clock of the input controller, or restores the system clock */
    void UseManualClock( bool useManualClock );

    virtual bool SetGamepadRumble( const Int32 deviceID           ,
                                   const Float32 lowFrequency     ,
                                   const Float32 highFrequency    ,
                                   const Float32 leftTrigger      ,
                                   const Float32 rightTrigger     ,
                                   const UInt32 durationInMs      ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool PlayDeviceHaptic( const EDeviceHapticPattern pattern ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool NotifyDeviceChange( void ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual bool OnUpdate( const UInt64 tickcount               ,
                           const Float64 updateDeltaInMilliSecs ,
                           CInputContext* context               ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CInputContext* CreateContext( const CORE::CValueList& params ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DeleteContext( CInputContext* context ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CVirtualInputDriver( const CVirtualInputDriver& src );            /**< not implemented */
    CVirtualInputDriver& operator=( const CVirtualInputDriver& src ); /**< not implemented */

    typedef GUCEF::vector< Int32 > TDeviceIdVector;

    typedef GUCEF::map< Int32, CHapticEffect > TRumbleMap;

    TDeviceIdVector m_keyboards;
    TDeviceIdVector m_gamepads;
    TDeviceIdVector m_rawDevices;
    TDeviceIdVector m_touchSurfaces;
    TRumbleMap m_rumbles;
    UInt32 m_rumbleRequestCount;
    UInt32 m_deviceChangeNotificationCount;
    bool m_hasDeviceHaptics;
    GUCEF::vector< EDeviceHapticPattern > m_playedDeviceHaptics;
    CInputManualClock m_manualClock;
    bool m_usesManualClock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CVIRTUALINPUTDRIVER_H ? */
