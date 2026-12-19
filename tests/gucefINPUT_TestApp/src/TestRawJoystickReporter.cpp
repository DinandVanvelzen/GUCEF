/*
 *  gucefINPUT_TestApp: GUCEF test application for the INPUT module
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

#include "TestRawJoystickReporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF
{

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

/** The input context side of the reporter: the last value of each control and the number of calls */
class CReporterCallbackLog
{
    public:

    INPUT::TInputCallbacks callbacks;
    UInt32 gamepadAttached;
    UInt32 gamepadDetached;
    UInt32 rawAttached;
    UInt32 rawDetached;
    UInt32 calls;
    INPUT::TGamepadDescriptorC descriptor;
    bool gamepadButtons[ INPUT::GAMEPADBUTTON_COUNT ];
    Float32 gamepadAxes[ INPUT::GAMEPADAXIS_COUNT ];
    bool rawButtons[ 16 ];
    Float32 rawVariables[ 16 ];
    UInt64 lastTime;

    CReporterCallbackLog( void )
    {GUCEF_TRACE;

        memset( &callbacks, 0, sizeof( callbacks ) );
        callbacks.userData = this;
        callbacks.onGamepadAttached = OnGamepadAttached;
        callbacks.onGamepadDetached = OnGamepadDetached;
        callbacks.onGamepadButton = OnGamepadButton;
        callbacks.onGamepadAxis = OnGamepadAxis;
        callbacks.onDeviceAttached = OnDeviceAttached;
        callbacks.onDeviceDetached = OnDeviceDetached;
        callbacks.onDeviceBooleanOn = OnDeviceBooleanOn;
        callbacks.onDeviceBooleanOff = OnDeviceBooleanOff;
        callbacks.onDeviceVarChanged = OnDeviceVarChanged;
        Clear();
    }

    void Clear( void )
    {GUCEF_TRACE;

        gamepadAttached = gamepadDetached = rawAttached = rawDetached = calls = 0;
        memset( &descriptor, 0, sizeof( descriptor ) );
        memset( gamepadButtons, 0, sizeof( gamepadButtons ) );
        memset( gamepadAxes, 0, sizeof( gamepadAxes ) );
        memset( rawButtons, 0, sizeof( rawButtons ) );
        memset( rawVariables, 0, sizeof( rawVariables ) );
        lastTime = 0;
    }

    static CReporterCallbackLog* Of( void* userData )
    {GUCEF_TRACE;

        return static_cast< CReporterCallbackLog* >( userData );
    }

    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnGamepadAttached( void* userData, const Int32 deviceID, const INPUT::TGamepadDescriptorC* descriptor ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
    {GUCEF_TRACE;

        ++Of( userData )->gamepadAttached;
        ++Of( userData )->calls;
        Of( userData )->descriptor = *descriptor;
    }

    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnGamepadDetached( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
    {GUCEF_TRACE;

        ++Of( userData )->gamepadDetached;
        ++Of( userData )->calls;
    }

    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnGamepadButton( void* userData, const Int32 deviceID, const UInt32 button, const UInt32 pressed, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
    {GUCEF_TRACE;

        Of( userData )->gamepadButtons[ button ] = 0 != pressed;
        Of( userData )->lastTime = timeUs;
        ++Of( userData )->calls;
    }

    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnGamepadAxis( void* userData, const Int32 deviceID, const UInt32 axis, const Float32 value, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
    {GUCEF_TRACE;

        Of( userData )->gamepadAxes[ axis ] = value;
        Of( userData )->lastTime = timeUs;
        ++Of( userData )->calls;
    }

    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnDeviceAttached( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
    {GUCEF_TRACE;

        ++Of( userData )->rawAttached;
        ++Of( userData )->calls;
    }

    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnDeviceDetached( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
    {GUCEF_TRACE;

        ++Of( userData )->rawDetached;
        ++Of( userData )->calls;
    }

    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnDeviceBooleanOn( void* userData, const Int32 deviceID, const UInt32 index ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
    {GUCEF_TRACE;

        Of( userData )->rawButtons[ index ] = true;
        ++Of( userData )->calls;
    }

    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnDeviceBooleanOff( void* userData, const Int32 deviceID, const UInt32 index ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
    {GUCEF_TRACE;

        Of( userData )->rawButtons[ index ] = false;
        ++Of( userData )->calls;
    }

    static void GUCEF_PLUGIN_CALLSPEC_PREFIX OnDeviceVarChanged( void* userData, const Int32 deviceID, const UInt32 index, const Float32 value ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
    {GUCEF_TRACE;

        Of( userData )->rawVariables[ index ] = value;
        ++Of( userData )->calls;
    }
};

/*-------------------------------------------------------------------------*/

static bool
IsNear( const Float32 value, const Float32 expected )
{GUCEF_TRACE;

    return value > expected - 0.001f && value < expected + 0.001f;
}

/*-------------------------------------------------------------------------*/

void
PerformRawJoystickReporterTestsImp( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefINPUT.RawJoystickReporter" );

    GUCEF_TESTFW_TESTCASE( "Conversions of axes and hats" )
        try
        {
            typedef INPUT::CRawJoystickReporter R;
            ASSERT_TRUE( IsNear( R::NormaliseAxis( -32768, -32768, 32767 ), -1.0f ) );
            ASSERT_TRUE( IsNear( R::NormaliseAxis( 32767, -32768, 32767 ), 1.0f ) );
            ASSERT_TRUE( IsNear( R::NormaliseAxis( 0, 0, 1000 ), -1.0f ) );
            ASSERT_TRUE( IsNear( R::NormaliseAxis( 500, 0, 1000 ), 0.0f ) );
            ASSERT_TRUE( IsNear( R::NormaliseAxis( 2000, 0, 1000 ), 1.0f ) );
            ASSERT_TRUE( IsNear( R::NormaliseAxis( 5, 7, 7 ), 0.0f ) );

            ASSERT_TRUE( 0 == R::HatMaskFromXY( 0, 0 ) );
            ASSERT_TRUE( 1 == R::HatMaskFromXY( 0, -1 ) );
            ASSERT_TRUE( ( 2 | 4 ) == R::HatMaskFromXY( 1, 1 ) );
            ASSERT_TRUE( ( 8 | 1 ) == R::HatMaskFromXY( -1, -1 ) );

            ASSERT_TRUE( 1 == R::HatMaskFromAngle( 0 ) );
            ASSERT_TRUE( ( 1 | 2 ) == R::HatMaskFromAngle( 4500 ) );
            ASSERT_TRUE( 2 == R::HatMaskFromAngle( 9000 ) );
            ASSERT_TRUE( 4 == R::HatMaskFromAngle( 18000 ) );
            ASSERT_TRUE( 8 == R::HatMaskFromAngle( 27000 ) );
            ASSERT_TRUE( ( 8 | 1 ) == R::HatMaskFromAngle( 31500 ) );
            ASSERT_TRUE( 1 == R::HatMaskFromAngle( 35999 ) );
            ASSERT_TRUE( 0 == R::HatMaskFromAngle( -1 ) );
            ASSERT_TRUE( 0 == R::HatMaskFromAngle( 65535 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A raw joystick reports buttons, axes and hats as numbered controls" )
        try
        {
            CReporterCallbackLog log;
            INPUT::CRawJoystickReporter reporter;
            reporter.SetDevice( 77, 4, 2, 1 );
            reporter.SetButton( 2, true );
            reporter.SetAxis( 1, 0.5f );
            reporter.Attach( log.callbacks );
            ASSERT_TRUE( 1 == log.rawAttached );
            ASSERT_TRUE( 0 == log.gamepadAttached );
            ASSERT_TRUE( log.rawButtons[ 2 ] );
            ASSERT_TRUE( IsNear( log.rawVariables[ 1 ], 0.5f ) );

            reporter.SetButton( 9, true );
            reporter.SetAxis( 0, -3.0f );
            reporter.SetHat( 0, 2 | 4 );
            reporter.Report( log.callbacks, 0 );
            ASSERT_TRUE( IsNear( log.rawVariables[ 0 ], -1.0f ) );
            ASSERT_TRUE( IsNear( log.rawVariables[ 2 ], 1.0f ) );
            ASSERT_TRUE( IsNear( log.rawVariables[ 3 ], 1.0f ) );
            ASSERT_FALSE( reporter.IsButtonPressed( 9 ) );

            const UInt32 calls = log.calls;
            reporter.Report( log.callbacks, 0 );
            ASSERT_TRUE( calls == log.calls );

            reporter.Detach( log.callbacks );
            ASSERT_FALSE( log.rawButtons[ 2 ] );
            ASSERT_TRUE( 1 == log.rawDetached );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A joystick with a mapping reports as a gamepad" )
        try
        {
            INPUT::CGamepadMappingDatabase database;
            ASSERT_TRUE( database.AddMappingLine( "03000000341200000100000000000000,Test Stick By Name,a:b0,b:b1,leftx:a0,lefty:a1,lefttrigger:a2,dpup:h0.1,dpright:h0.2,platform:Linux," ) );
            ASSERT_TRUE( GUCEF_NULL == database.FindMappingByName( "Another Stick" ) );
            ASSERT_TRUE( GUCEF_NULL == database.FindMappingByName( "" ) );
            const INPUT::CGamepadMapping* mapping = database.FindMappingByName( "Test Stick By Name" );
            ASSERT_TRUE( GUCEF_NULL != mapping );
            if ( GUCEF_NULL != mapping )
            {
                CReporterCallbackLog log;
                INPUT::TGamepadDescriptorC descriptor;
                memset( &descriptor, 0, sizeof( descriptor ) );
                descriptor.structSize = sizeof( descriptor );
                descriptor.layoutSource = INPUT::GAMEPADLAYOUTSOURCE_DATABASE;

                INPUT::CRawJoystickReporter reporter;
                reporter.SetDevice( 78, 2, 3, 1 );
                reporter.SetAxis( 2, -1.0f );
                reporter.SetMapping( *mapping, descriptor );
                ASSERT_TRUE( reporter.IsGamepad() );
                reporter.Attach( log.callbacks );
                ASSERT_TRUE( 1 == log.gamepadAttached );
                ASSERT_TRUE( INPUT::GAMEPADLAYOUTSOURCE_DATABASE == log.descriptor.layoutSource );

                reporter.SetButton( 1, true );
                reporter.SetAxis( 0, 1.0f );
                reporter.SetAxis( 2, 1.0f );
                reporter.SetHat( 0, 1 );
                reporter.Report( log.callbacks, 1234 );
                ASSERT_TRUE( log.gamepadButtons[ INPUT::GAMEPADBUTTON_FACE_EAST ] );
                ASSERT_FALSE( log.gamepadButtons[ INPUT::GAMEPADBUTTON_FACE_SOUTH ] );
                ASSERT_TRUE( log.gamepadButtons[ INPUT::GAMEPADBUTTON_DPAD_UP ] );
                ASSERT_FALSE( log.gamepadButtons[ INPUT::GAMEPADBUTTON_DPAD_RIGHT ] );
                ASSERT_TRUE( IsNear( log.gamepadAxes[ INPUT::GAMEPADAXIS_LEFT_X ], 1.0f ) );
                ASSERT_TRUE( IsNear( log.gamepadAxes[ INPUT::GAMEPADAXIS_TRIGGER_LEFT ], 1.0f ) );
                ASSERT_TRUE( 1234 == log.lastTime );

                reporter.Detach( log.callbacks );
                ASSERT_TRUE( 1 == log.gamepadDetached );

                // attached again: what is held is reported again
                log.Clear();
                reporter.Attach( log.callbacks );
                ASSERT_TRUE( log.gamepadButtons[ INPUT::GAMEPADBUTTON_FACE_EAST ] );

                reporter.ClearMapping();
                ASSERT_FALSE( reporter.IsGamepad() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

void
PerformRawJoystickReporterTests( void )
{GUCEF_TRACE;

    GUCEF::PerformRawJoystickReporterTestsImp();
}

/*-------------------------------------------------------------------------*/
