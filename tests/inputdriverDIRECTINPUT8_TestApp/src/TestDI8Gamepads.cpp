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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_INPUT_DI8_CXINPUTGAMEPADS_H
#include "inputdriverDIRECTINPUT8_CXInputGamepads.h"
#define GUCEF_INPUT_DI8_CXINPUTGAMEPADS_H
#endif /* GUCEF_INPUT_DI8_CXINPUTGAMEPADS_H ? */

#ifndef GUCEF_INPUT_DI8_CDI8JOYSTICKCONVERTER_H
#include "inputdriverDIRECTINPUT8_CDI8JoystickConverter.h"
#define GUCEF_INPUT_DI8_CDI8JOYSTICKCONVERTER_H
#endif /* GUCEF_INPUT_DI8_CDI8JOYSTICKCONVERTER_H ? */

#ifndef GUCEF_INPUT_DI8_CXINPUTLIBRARY_H
#include "inputdriverDIRECTINPUT8_CXInputLibrary.h"
#define GUCEF_INPUT_DI8_CXINPUTLIBRARY_H
#endif /* GUCEF_INPUT_DI8_CXINPUTLIBRARY_H ? */

#ifndef GUCEF_INPUT_DI8_TESTAPP_FAKEXINPUTPADS_H
#include "FakeXInputPads.h"
#define GUCEF_INPUT_DI8_TESTAPP_FAKEXINPUTPADS_H
#endif /* GUCEF_INPUT_DI8_TESTAPP_FAKEXINPUTPADS_H ? */

#ifndef GUCEF_INPUT_DI8_TESTAPP_DI8CALLBACKLOG_H
#include "DI8CallbackLog.h"
#define GUCEF_INPUT_DI8_TESTAPP_DI8CALLBACKLOG_H
#endif /* GUCEF_INPUT_DI8_TESTAPP_DI8CALLBACKLOG_H ? */

#include "TestDI8Gamepads.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef INPUT::DI8::CXInputGamepads TXInputGamepads;
typedef INPUT::DI8::CDI8JoystickConverter TConverter;

bool
IsNear( Float32 a, Float32 b )
{GUCEF_TRACE;

    const Float32 difference = a - b;
    return difference < 0.001f && difference > -0.001f;
}

/*-------------------------------------------------------------------------*/

void
PerformDI8GamepadTestsImp( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "inputdriverDIRECTINPUT8.Gamepads" );

    GUCEF_TESTFW_TESTCASE( "A pad in an empty slot is found on its slot check and described as a gamepad" )
        try
        {
            CFakeXInputPads pads;
            CDI8CallbackLog log;
            TXInputGamepads gamepads;
            ASSERT_FALSE( gamepads.HasFunctions() );
            gamepads.Update( &log.GetCallbacks(), 0, 0 );
            ASSERT_TRUE( 0 == log.GetAttachCount() );

            gamepads.SetFunctions( pads.GetFunctions() );
            ASSERT_TRUE( gamepads.HasFunctions() );
            pads.Plug( 1 );

            // one empty slot per update: slot 0 first, then slot 1
            gamepads.Update( &log.GetCallbacks(), 0, 0 );
            ASSERT_TRUE( 0 == log.GetAttachCount() );
            ASSERT_TRUE( 1 == pads.GetStateCallCount( 0 ) );
            gamepads.Update( &log.GetCallbacks(), 0, 0 );
            ASSERT_TRUE( 1 == log.GetAttachCount() );
            ASSERT_TRUE( gamepads.IsConnected( 1 ) );
            ASSERT_TRUE( 1 == gamepads.GetConnectedCount() );
            ASSERT_TRUE( TXInputGamepads::FirstDeviceId + 1 == log.GetLastDeviceId() );
            ASSERT_TRUE( gamepads.IsDeviceOfThese( log.GetLastDeviceId() ) );
            ASSERT_FALSE( gamepads.IsDeviceOfThese( TXInputGamepads::FirstDeviceId + 4 ) );

            const INPUT::TGamepadDescriptorC& descriptor = log.GetDescriptor();
            ASSERT_TRUE( sizeof( INPUT::TGamepadDescriptorC ) == descriptor.structSize );
            ASSERT_TRUE( INPUT::GAMEPADFAMILY_XBOX_STYLE == descriptor.family );
            ASSERT_TRUE( INPUT::GAMEPADLAYOUTSOURCE_DRIVER == descriptor.layoutSource );
            ASSERT_TRUE( ( INPUT::GAMEPADCAPABILITY_ANALOG_TRIGGERS | INPUT::GAMEPADCAPABILITY_RUMBLE ) == descriptor.capabilities );
            ASSERT_TRUE( 0 == strcmp( "XInput Controller", descriptor.displayName ) );
            ASSERT_TRUE( 0 == strncmp( TXInputGamepads::XInputMappingGuid, descriptor.mappingGuid, 32 ) );

            // the other empty slots wait for their interval
            gamepads.Update( &log.GetCallbacks(), 0, 0 );
            gamepads.Update( &log.GetCallbacks(), 0, 0 );
            ASSERT_TRUE( 1 == pads.GetStateCallCount( 2 ) );
            ASSERT_TRUE( 1 == pads.GetStateCallCount( 3 ) );
            gamepads.Update( &log.GetCallbacks(), 1000, 0 );
            ASSERT_TRUE( 1 == pads.GetStateCallCount( 0 ) );
            gamepads.Update( &log.GetCallbacks(), TXInputGamepads::DefaultEmptySlotIntervalInMilliseconds, 0 );
            ASSERT_TRUE( 2 == pads.GetStateCallCount( 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pad changes report the standard buttons and axes with y pointing down" )
        try
        {
            CFakeXInputPads pads;
            CDI8CallbackLog log;
            TXInputGamepads gamepads;
            gamepads.SetFunctions( pads.GetFunctions() );
            pads.Plug( 0 );
            gamepads.Update( &log.GetCallbacks(), 0, 0 );
            ASSERT_TRUE( 1 == log.GetAttachCount() );
            ASSERT_TRUE( IsNear( 0.0f, log.GetAxis( INPUT::GAMEPADAXIS_TRIGGER_LEFT ) ) );

            // A, start, d-pad up and the right shoulder; left stick fully up and right, right trigger fully in
            pads.Pad( 0 ).buttons = 0x1000 | 0x0010 | 0x0001 | 0x0200;
            pads.Pad( 0 ).thumbLX = 32767;
            pads.Pad( 0 ).thumbLY = 32767;
            pads.Pad( 0 ).thumbRY = -32768;
            pads.Pad( 0 ).rightTrigger = 255;
            pads.Pad( 0 ).leftTrigger = 0;
            pads.Touch( 0 );
            gamepads.Update( &log.GetCallbacks(), 10, 10000 );

            ASSERT_TRUE( log.IsPressed( INPUT::GAMEPADBUTTON_FACE_SOUTH ) );
            ASSERT_TRUE( log.IsPressed( INPUT::GAMEPADBUTTON_START ) );
            ASSERT_TRUE( log.IsPressed( INPUT::GAMEPADBUTTON_DPAD_UP ) );
            ASSERT_TRUE( log.IsPressed( INPUT::GAMEPADBUTTON_SHOULDER_RIGHT ) );
            ASSERT_FALSE( log.IsPressed( INPUT::GAMEPADBUTTON_FACE_EAST ) );
            ASSERT_FALSE( log.IsPressed( INPUT::GAMEPADBUTTON_SHOULDER_LEFT ) );
            ASSERT_TRUE( IsNear( 1.0f, log.GetAxis( INPUT::GAMEPADAXIS_LEFT_X ) ) );
            ASSERT_TRUE( IsNear( -1.0f, log.GetAxis( INPUT::GAMEPADAXIS_LEFT_Y ) ) );
            ASSERT_TRUE( IsNear( 1.0f, log.GetAxis( INPUT::GAMEPADAXIS_RIGHT_Y ) ) );
            ASSERT_TRUE( IsNear( 1.0f, log.GetAxis( INPUT::GAMEPADAXIS_TRIGGER_RIGHT ) ) );
            ASSERT_TRUE( IsNear( 0.0f, log.GetAxis( INPUT::GAMEPADAXIS_TRIGGER_LEFT ) ) );

            // the same packet number is not read again
            const UInt32 reports = log.GetReportCount();
            pads.Pad( 0 ).buttons = 0;
            gamepads.Update( &log.GetCallbacks(), 20, 20000 );
            ASSERT_TRUE( reports == log.GetReportCount() );
            ASSERT_TRUE( log.IsPressed( INPUT::GAMEPADBUTTON_FACE_SOUTH ) );

            pads.Touch( 0 );
            gamepads.Update( &log.GetCallbacks(), 30, 30000 );
            ASSERT_FALSE( log.IsPressed( INPUT::GAMEPADBUTTON_FACE_SOUTH ) );
            ASSERT_FALSE( log.IsPressed( INPUT::GAMEPADBUTTON_START ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "An unplugged pad is detached, its slot waits and the pad comes back" )
        try
        {
            CFakeXInputPads pads;
            CDI8CallbackLog log;
            TXInputGamepads gamepads;
            gamepads.SetFunctions( pads.GetFunctions() );
            pads.Plug( 0 );
            gamepads.Update( &log.GetCallbacks(), 0, 0 );
            ASSERT_TRUE( gamepads.IsConnected( 0 ) );

            pads.Unplug( 0 );
            gamepads.Update( &log.GetCallbacks(), 100, 0 );
            ASSERT_FALSE( gamepads.IsConnected( 0 ) );
            ASSERT_TRUE( 1 == log.GetDetachCount() );
            ASSERT_TRUE( TXInputGamepads::FirstDeviceId == log.GetLastDeviceId() );

            pads.Plug( 0 );
            for ( UInt32 n=0; n<8; ++n )
                gamepads.Update( &log.GetCallbacks(), 200, 0 );
            ASSERT_FALSE( gamepads.IsConnected( 0 ) );
            gamepads.Update( &log.GetCallbacks(), 100 + TXInputGamepads::DefaultEmptySlotIntervalInMilliseconds, 0 );
            ASSERT_TRUE( gamepads.IsConnected( 0 ) );
            ASSERT_TRUE( 2 == log.GetAttachCount() );

            // a shorter interval finds pads sooner
            gamepads.SetEmptySlotInterval( 10 );
            pads.Plug( 3 );
            for ( UInt32 n=0; n<4; ++n )
                gamepads.Update( &log.GetCallbacks(), 3000 + n * 10, 0 );
            ASSERT_TRUE( gamepads.IsConnected( 3 ) );

            // a context that goes away gets the detach of every pad, a new one the attach
            CDI8CallbackLog other;
            gamepads.DetachAll( log.GetCallbacks() );
            ASSERT_TRUE( 3 == log.GetDetachCount() );
            gamepads.AttachAll( other.GetCallbacks() );
            ASSERT_TRUE( 2 == other.GetAttachCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rumble drives the motors and stops after its duration" )
        try
        {
            CFakeXInputPads pads;
            CDI8CallbackLog log;
            TXInputGamepads gamepads;
            gamepads.SetFunctions( pads.GetFunctions() );
            ASSERT_FALSE( gamepads.SetRumble( TXInputGamepads::FirstDeviceId, 1.0f, 1.0f, 100, 0 ) );
            pads.Plug( 0 );
            gamepads.Update( &log.GetCallbacks(), 0, 0 );

            ASSERT_FALSE( gamepads.SetRumble( TXInputGamepads::FirstDeviceId + 1, 1.0f, 1.0f, 100, 0 ) );
            ASSERT_FALSE( gamepads.SetRumble( 7, 1.0f, 1.0f, 100, 0 ) );
            ASSERT_TRUE( gamepads.SetRumble( TXInputGamepads::FirstDeviceId, 1.0f, 0.5f, 100, 0 ) );
            ASSERT_TRUE( 65535 == pads.GetLeftMotor( 0 ) );
            ASSERT_TRUE( 32767 == pads.GetRightMotor( 0 ) );

            gamepads.Update( &log.GetCallbacks(), 50, 0 );
            ASSERT_TRUE( 65535 == pads.GetLeftMotor( 0 ) );
            gamepads.Update( &log.GetCallbacks(), 100, 0 );
            ASSERT_TRUE( 0 == pads.GetLeftMotor( 0 ) );
            ASSERT_TRUE( 0 == pads.GetRightMotor( 0 ) );
            const UInt32 calls = pads.GetSetStateCallCount();
            gamepads.Update( &log.GetCallbacks(), 150, 0 );
            ASSERT_TRUE( calls == pads.GetSetStateCallCount() );

            // out of range strengths are clamped, StopAllRumble stops what runs
            ASSERT_TRUE( gamepads.SetRumble( TXInputGamepads::FirstDeviceId, 3.0f, -1.0f, 1000, 200 ) );
            ASSERT_TRUE( 65535 == pads.GetLeftMotor( 0 ) );
            ASSERT_TRUE( 0 == pads.GetRightMotor( 0 ) );
            gamepads.StopAllRumble();
            ASSERT_TRUE( 0 == pads.GetLeftMotor( 0 ) );

            // a zero strength or duration is a stop
            ASSERT_TRUE( gamepads.SetRumble( TXInputGamepads::FirstDeviceId, 0.5f, 0.5f, 1000, 300 ) );
            ASSERT_TRUE( 0 != pads.GetLeftMotor( 0 ) );
            ASSERT_TRUE( gamepads.SetRumble( TXInputGamepads::FirstDeviceId, 0.5f, 0.5f, 0, 300 ) );
            ASSERT_TRUE( 0 == pads.GetLeftMotor( 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DirectInput joystick states become normalised axes, hats and buttons" )
        try
        {
            INPUT::CRawJoystickReporter reporter;
            reporter.SetDevice( 5, 12, 8, 2 );

            Int32 axes[ TConverter::AxisCount ];
            UInt32 povs[ TConverter::PovCount ];
            UInt8 buttons[ TConverter::ButtonCount ];
            memset( buttons, 0, sizeof( buttons ) );
            for ( UInt32 a=0; a<TConverter::AxisCount; ++a )
                axes[ a ] = 0;
            axes[ 0 ] = TConverter::AxisMinimum;
            axes[ 1 ] = TConverter::AxisMaximum;
            povs[ 0 ] = 9000;
            povs[ 1 ] = 0xFFFF;
            povs[ 2 ] = 0xFFFFFFFF;
            povs[ 3 ] = 4500;
            buttons[ 0 ] = 0x80;
            buttons[ 3 ] = 0x80;
            buttons[ 4 ] = 0x01;
            buttons[ 20 ] = 0x80;

            TConverter::Apply( axes, povs, buttons, reporter );
            ASSERT_TRUE( IsNear( -1.0f, reporter.GetAxis( 0 ) ) );
            ASSERT_TRUE( IsNear( 1.0f, reporter.GetAxis( 1 ) ) );
            ASSERT_TRUE( IsNear( 0.0f, reporter.GetAxis( 2 ) ) );
            ASSERT_TRUE( INPUT::CRawJoystickReporter::HatMaskFromAngle( 9000 ) == reporter.GetHat( 0 ) );
            ASSERT_TRUE( 0 != reporter.GetHat( 0 ) );
            ASSERT_TRUE( 0 == reporter.GetHat( 1 ) );
            ASSERT_TRUE( reporter.IsButtonPressed( 0 ) );
            ASSERT_FALSE( reporter.IsButtonPressed( 1 ) );
            ASSERT_TRUE( reporter.IsButtonPressed( 3 ) );
            ASSERT_FALSE( reporter.IsButtonPressed( 4 ) );

            // a centred POV in every form
            povs[ 0 ] = 0xFFFFFFFF;
            TConverter::Apply( axes, povs, buttons, reporter );
            ASSERT_TRUE( 0 == reporter.GetHat( 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Device paths of XInput pads and mapping GUIDs of DirectInput products" )
        try
        {
            ASSERT_TRUE( TConverter::IsXInputDevicePath( "\\\\?\\hid#vid_045e&pid_028e&ig_00#7&1234&0&0000#{4d1e55b2-f16f-11cf-88cb-001111000030}" ) );
            ASSERT_TRUE( TConverter::IsXInputDevicePath( "\\\\?\\HID#VID_045E&PID_02FF&IG_00#8&5678&0&0000" ) );
            ASSERT_FALSE( TConverter::IsXInputDevicePath( "\\\\?\\hid#vid_054c&pid_09cc&mi_03#7&abcd&0&0000" ) );
            ASSERT_FALSE( TConverter::IsXInputDevicePath( "" ) );

            const UInt32 data1 = ( 0x09CCu << 16 ) | 0x054Cu;
            ASSERT_TRUE( 0x054C == TConverter::GetVendorId( data1 ) );
            ASSERT_TRUE( 0x09CC == TConverter::GetProductId( data1 ) );
            const CORE::CString guid = TConverter::BuildMappingGuid( data1, "Test Pad" );
            ASSERT_TRUE( 32 == guid.Length() );
            ASSERT_TRUE( INPUT::CGamepadMappingDatabase::BuildGuid( 0x0003, 0x054C, 0x09CC, 0, "Test Pad" ) == guid );
            ASSERT_TRUE( guid.HasSubstr( "4c05" ) >= 0 );
            ASSERT_TRUE( guid.HasSubstr( "cc09" ) >= 0 );

            // a database entry for the product applies to the device
            INPUT::CGamepadMappingDatabase database;
            CORE::CString line = guid + ",Test Pad,a:b1,b:b2,x:b0,y:b3,leftx:a0,lefty:a1,platform:Windows,";
            database.SetPlatformFilter( "Windows" );
            ASSERT_TRUE( database.AddMappingLine( line ) );
            ASSERT_TRUE( GUCEF_NULL != database.FindMapping( guid ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The XInput library of the system: its slots answer, or the driver runs without it" )
        try
        {
            INPUT::DI8::CXInputLibrary library;
            if ( library.Load() )
            {
                ASSERT_TRUE( library.IsLoaded() );
                ASSERT_FALSE( library.GetModuleName().IsNULLOrEmpty() );
                INPUT::DI8::TXInputFunctions functions = library.GetFunctions();
                ASSERT_TRUE( GUCEF_NULL != functions.getState );
                for ( UInt32 slot=0; slot<TXInputGamepads::SlotCount; ++slot )
                {
                    INPUT::DI8::TXInputStateLayout state;
                    memset( &state, 0, sizeof( state ) );
                    const UInt32 result = functions.getState( functions.userData, slot, &state );
                    ASSERT_TRUE( 0 == result || INPUT::DI8::XInputErrorDeviceNotConnected == result );
                }
            }
            else
            {
                ASSERT_FALSE( library.IsLoaded() );
                ASSERT_TRUE( GUCEF_NULL == library.GetFunctions().getState );
                TXInputGamepads gamepads;
                gamepads.SetFunctions( library.GetFunctions() );
                ASSERT_FALSE( gamepads.HasFunctions() );
            }
            library.Unload();
            ASSERT_FALSE( library.IsLoaded() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------//
//                                                                         //
//      FUNCTIONS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDI8GamepadTests( void )
{GUCEF_TRACE;

    GUCEF::PerformDI8GamepadTestsImp();
}

/*-------------------------------------------------------------------------*/
