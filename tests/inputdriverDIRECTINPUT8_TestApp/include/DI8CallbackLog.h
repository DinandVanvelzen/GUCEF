/*
 *  inputdriverDIRECTINPUT8_TestApp: GUCEF test application for the DirectInput 8 and XInput input driver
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

#ifndef GUCEF_INPUT_DI8_TESTAPP_DI8CALLBACKLOG_H
#define GUCEF_INPUT_DI8_TESTAPP_DI8CALLBACKLOG_H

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

/** The input context side of a test: the gamepad reports of one device id at a time */
class CDI8CallbackLog
{
    public:

    CDI8CallbackLog( void );

    const INPUT::TInputCallbacks& GetCallbacks( void ) const;
    void Clear( void );

    UInt32 GetAttachCount( void ) const;
    UInt32 GetDetachCount( void ) const;
    Int32 GetLastDeviceId( void ) const;
    const INPUT::TGamepadDescriptorC& GetDescriptor( void ) const;
    bool IsPressed( INPUT::EGamepadButton button ) const;
    Float32 GetAxis( INPUT::EGamepadAxis axis ) const;
    UInt32 GetReportCount( void ) const;

    private:

    static CDI8CallbackLog* Of( void* userData );
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnGamepadAttached( void* userData, const Int32 deviceID, const INPUT::TGamepadDescriptorC* descriptor ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnGamepadDetached( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnGamepadButton( void* userData, const Int32 deviceID, const UInt32 button, const UInt32 pressed, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnGamepadAxis( void* userData, const Int32 deviceID, const UInt32 axis, const Float32 value, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

    INPUT::TInputCallbacks m_callbacks;
    UInt32 m_attachCount;
    UInt32 m_detachCount;
    Int32 m_lastDeviceId;
    INPUT::TGamepadDescriptorC m_descriptor;
    bool m_buttons[ INPUT::GAMEPADBUTTON_COUNT ];
    Float32 m_axes[ INPUT::GAMEPADAXIS_COUNT ];
    UInt32 m_reportCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_DI8_TESTAPP_DI8CALLBACKLOG_H ? */
