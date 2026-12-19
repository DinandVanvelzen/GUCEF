/*
 *  inputdriverDIRECTINPUT8: GUCEF input driver for DirectInput 8 and XInput devices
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

#ifndef GUCEF_INPUT_DI8_CDI8GAMEPADMANAGER_H
#define GUCEF_INPUT_DI8_CDI8GAMEPADMANAGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_DI8_DIRECTINPUTHEADERS_H
#include "inputdriverDIRECTINPUT8_DirectInputHeaders.h"
#define GUCEF_INPUT_DI8_DIRECTINPUTHEADERS_H
#endif /* GUCEF_INPUT_DI8_DIRECTINPUTHEADERS_H ? */

#ifndef GUCEF_INPUT_DI8_CXINPUTLIBRARY_H
#include "inputdriverDIRECTINPUT8_CXInputLibrary.h"
#define GUCEF_INPUT_DI8_CXINPUTLIBRARY_H
#endif /* GUCEF_INPUT_DI8_CXINPUTLIBRARY_H ? */

#ifndef GUCEF_INPUT_DI8_CXINPUTGAMEPADS_H
#include "inputdriverDIRECTINPUT8_CXInputGamepads.h"
#define GUCEF_INPUT_DI8_CXINPUTGAMEPADS_H
#endif /* GUCEF_INPUT_DI8_CXINPUTGAMEPADS_H ? */

#ifndef GUCEF_INPUT_DI8_CDI8JOYSTICK_H
#include "inputdriverDIRECTINPUT8_CDI8Joystick.h"
#define GUCEF_INPUT_DI8_CDI8JOYSTICK_H
#endif /* GUCEF_INPUT_DI8_CDI8JOYSTICK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace DI8 {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The gamepads and joysticks of the driver: the XInput pads in their four slots and every other DirectInput game
 *  controller. Pads that XInput reads are left out of DirectInput. The devices report to the first input context;
 *  when it goes they move to the next.
 *
 *  New and removed DirectInput devices are found when the application passes a change of the devices of the system
 *  (WM_DEVICECHANGE) and when the number of raw input devices of the system changes, checked every rescan interval.
 *  The check of the count is cheap; the enumeration of DirectInput, which can take long, runs only after a change.
 */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CDI8GamepadManager
{
    public:

    static const Int32 FirstJoystickDeviceId = 0x04000000;
    static const UInt32 DefaultRescanIntervalInMilliseconds = 2000;

    CDI8GamepadManager( void );

    ~CDI8GamepadManager();

    /** Whether XInput pads are read through XInput; default true */
    void SetXInputEnabled( bool xinputEnabled );

    /** Whether DirectInput game controllers are read; default true */
    void SetJoysticksEnabled( bool joysticksEnabled );

    void SetRescanInterval( UInt32 milliseconds );

    void SetMappingDatabase( const CGamepadMappingDatabase* database );

    /** Starts with the DirectInput object of the driver; NULL runs XInput only */
    void Start( IDirectInput8A* directInput );

    void Stop( void );

    /** Looks for new and removed devices at the next update */
    void NotifyDeviceChange( void );

    void AddContext( const TInputCallbacks* callbacks );

    void RemoveContext( const TInputCallbacks* callbacks );

    /** Reads the devices; only the update of the context the devices report to does work */
    void Update( const TInputCallbacks* callbacks );

    bool SetRumble( Int32 deviceId, Float32 lowFrequency, Float32 highFrequency, UInt32 durationInMilliseconds );

    UInt32 GetJoystickCount( void ) const;

    bool IsXInputLoaded( void ) const;

    private:

    CDI8GamepadManager( const CDI8GamepadManager& src );                /**< not implemented */
    CDI8GamepadManager& operator=( const CDI8GamepadManager& src );     /**< not implemented */

    typedef GUCEF::vector< CDI8Joystick* > TJoystickVector;
    typedef GUCEF::vector< DIDEVICEINSTANCEA > TDeviceInstanceVector;
    typedef GUCEF::vector< const TInputCallbacks* > TContextVector;

    static BOOL CALLBACK OnEnumDevice( LPCDIDEVICEINSTANCEA instance, LPVOID userData );

    const TInputCallbacks* GetReportingContext( void ) const;
    bool IsRescanDue( UInt64 nowInMilliseconds );
    void Rescan( void );
    bool IsReadByXInput( const DIDEVICEINSTANCEA& instance ) const;
    bool WasEnumerated( const GUID& instanceGuid ) const;
    bool IsOpen( const GUID& instanceGuid ) const;
    void RemoveJoystick( UInt32 index );
    UInt64 GetNowInMilliseconds( void ) const;
    UInt64 GetNowInMicroseconds( void ) const;

    IDirectInput8A* m_directInput;
    CXInputLibrary m_xinputLibrary;
    CXInputGamepads m_xinputGamepads;
    bool m_xinputEnabled;
    bool m_joysticksEnabled;
    UInt32 m_rescanInterval;
    UInt64 m_nextRescanCheck;
    bool m_isRescanRequested;
    UInt32 m_rawDeviceCount;
    Int32 m_nextJoystickId;
    const CGamepadMappingDatabase* m_database;
    TJoystickVector m_joysticks;
    TDeviceInstanceVector m_enumerated;
    TContextVector m_contexts;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DI8 */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_DI8_CDI8GAMEPADMANAGER_H ? */
