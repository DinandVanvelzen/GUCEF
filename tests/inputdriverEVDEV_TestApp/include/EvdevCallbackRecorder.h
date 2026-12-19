/*
 *  inputdriverEVDEV_TestApp: GUCEF test application for the evdev input driver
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

#ifndef GUCEF_INPUT_EVDEV_TESTAPP_EVDEVCALLBACKRECORDER_H
#define GUCEF_INPUT_EVDEV_TESTAPP_EVDEVCALLBACKRECORDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#include "inputdriverpluginstructs.h"
#define GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#endif /* GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H ? */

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The input controller side of a test: the callbacks of an input context that keep what the driver reported (the
 *  devices that are attached, the last state of each control, the number of reports and the last time stamp).
 */
class CEvdevCallbackRecorder
{
    public:

    CEvdevCallbackRecorder( void );

    /** Callbacks with this recorder as the user data */
    const INPUT::TInputCallbacks& GetCallbacks( void ) const;

    void Clear( void );

    UInt32 GetGamepadAttachCount( void ) const;
    UInt32 GetGamepadDetachCount( void ) const;
    bool IsGamepadAttached( Int32 deviceId ) const;
    Int32 GetLastAttachedGamepad( void ) const;
    const INPUT::TGamepadDescriptorC& GetLastDescriptor( void ) const;

    bool IsButtonPressed( Int32 deviceId, INPUT::EGamepadButton button ) const;
    Float32 GetAxis( Int32 deviceId, INPUT::EGamepadAxis axis ) const;
    UInt32 GetButtonReportCount( void ) const;
    UInt32 GetAxisReportCount( void ) const;
    UInt64 GetLastTime( void ) const;

    UInt32 GetRawAttachCount( void ) const;
    UInt32 GetRawDetachCount( void ) const;
    bool IsRawDeviceAttached( Int32 deviceId ) const;
    bool IsRawButtonOn( Int32 deviceId, UInt32 index ) const;
    Float32 GetRawVariable( Int32 deviceId, UInt32 index ) const;

    private:

    typedef GUCEF::map< UInt64, bool > TBoolMap;
    typedef GUCEF::map< UInt64, Float32 > TFloatMap;
    typedef GUCEF::set< Int32 > TDeviceSet;

    static UInt64 MakeKey( Int32 deviceId, UInt32 index );
    static CEvdevCallbackRecorder* Of( void* userData );

    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnGamepadAttached( void* userData, const Int32 deviceID, const INPUT::TGamepadDescriptorC* descriptor ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnGamepadDetached( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnGamepadButton( void* userData, const Int32 deviceID, const UInt32 button, const UInt32 pressed, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnGamepadAxis( void* userData, const Int32 deviceID, const UInt32 axis, const Float32 value, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnDeviceAttached( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnDeviceDetached( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnDeviceBooleanOn( void* userData, const Int32 deviceID, const UInt32 stateindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnDeviceBooleanOff( void* userData, const Int32 deviceID, const UInt32 stateindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnDeviceVarChanged( void* userData, const Int32 deviceID, const UInt32 stateindex, const Float32 value ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

    INPUT::TInputCallbacks m_callbacks;
    UInt32 m_gamepadAttachCount;
    UInt32 m_gamepadDetachCount;
    Int32 m_lastAttachedGamepad;
    INPUT::TGamepadDescriptorC m_lastDescriptor;
    TDeviceSet m_gamepads;
    TBoolMap m_buttons;
    TFloatMap m_axes;
    UInt32 m_buttonReportCount;
    UInt32 m_axisReportCount;
    UInt64 m_lastTime;
    UInt32 m_rawAttachCount;
    UInt32 m_rawDetachCount;
    TDeviceSet m_rawDevices;
    TBoolMap m_rawButtons;
    TFloatMap m_rawVariables;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_EVDEV_TESTAPP_EVDEVCALLBACKRECORDER_H ? */
