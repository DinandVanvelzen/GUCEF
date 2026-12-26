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

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_INPUT_CMOUSEMOVEDEVENTDATA_H
#include "gucefINPUT_CMouseMovedEventData.h"
#define GUCEF_INPUT_CMOUSEMOVEDEVENTDATA_H
#endif /* GUCEF_INPUT_CMOUSEMOVEDEVENTDATA_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestGamepadDevices.h"
#include "TestInputSupport.h"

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

/** Counts the gamepad and touch events of the input controller and its devices */
class CGamepadEventRecorder : public CORE::CObserver
{
    public:

    UInt32 attached;
    UInt32 detached;
    Int32 lastAttachedId;
    Int32 lastDetachedId;
    UInt32 buttonEvents;
    UInt32 axisEvents;
    UInt32 touchFrames;
    UInt32 lastTouchPointCount;
    UInt32 inputFrames;

    CGamepadEventRecorder( void )
        : CORE::CObserver(), attached( 0 ), detached( 0 ), lastAttachedId( -1 ), lastDetachedId( -1 ), buttonEvents( 0 ),
          axisEvents( 0 ), touchFrames( 0 ), lastTouchPointCount( 0 ), inputFrames( 0 )
    {GUCEF_TRACE;

    }

    virtual ~CGamepadEventRecorder()
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
    }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( INPUT::CInputController::GamepadAttachedEvent == eventId )
        {
            ++attached;
            lastAttachedId = static_cast< INPUT::CGamepadConnectionEventData* >( eventData )->GetDeviceId();
        }
        else
        if ( INPUT::CInputController::GamepadDetachedEvent == eventId )
        {
            ++detached;
            lastDetachedId = static_cast< INPUT::CGamepadConnectionEventData* >( eventData )->GetDeviceId();
        }
        else
        if ( INPUT::CGamepad::GamepadButtonEvent == eventId )
            ++buttonEvents;
        else
        if ( INPUT::CGamepad::GamepadAxisEvent == eventId )
            ++axisEvents;
        else
        if ( INPUT::CTouchSurface::TouchFrameEvent == eventId )
        {
            ++touchFrames;
            lastTouchPointCount = static_cast< INPUT::CTouchFrame* >( eventData )->GetPointCount();
        }
        else
        if ( INPUT::CInputController::InputFrameEvent == eventId )
            ++inputFrames;
    }
};

/*-------------------------------------------------------------------------*/

static INPUT::CGamepadDescriptor
MakePad( const char* name, const UInt16 productId, const bool rumble )
{GUCEF_TRACE;

    INPUT::CGamepadDescriptor descriptor;
    descriptor.SetDisplayName( name );
    descriptor.SetVendorId( 0x1234 );
    descriptor.SetProductId( productId );
    descriptor.SetFamily( INPUT::GAMEPADFAMILY_XBOX_STYLE );
    descriptor.SetCapabilities( INPUT::GAMEPADCAPABILITY_ANALOG_TRIGGERS | ( rumble ? INPUT::GAMEPADCAPABILITY_RUMBLE : 0 ) );
    return descriptor;
}

/*-------------------------------------------------------------------------*/

static INPUT::CTouchPoint
MakeTouch( const Int32 touchId, const INPUT::ETouchPhase phase, const Float32 x, const Float32 y )
{GUCEF_TRACE;

    INPUT::CTouchPoint point;
    point.SetTouchId( touchId );
    point.SetPhase( phase );
    point.SetPosition( x, y );
    return point;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGamepadDeviceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefINPUT.Gamepads" );

    INPUT::CInputController& controller = INPUT::CInputGlobal::Instance()->GetInputController();

    GUCEF_TESTFW_TESTCASE( "Hot plug: pads get the lowest free player index and a returning pad gets its old one" )
    try
    {
        INPUT::CVirtualInputDriver driver;
        driver.UseManualClock( true );
        driver.GetManualClock().SetTimeInMicroseconds( (UInt64) 1000 * 1000000 );

        CGamepadEventRecorder recorder;
        recorder.SubscribeTo( &controller );

        const Int32 first = driver.CreateGamepad( MakePad( "Test pad A", 1, false ) );
        const Int32 second = driver.CreateGamepad( MakePad( "Test pad B", 2, false ) );
        ASSERT_TRUE( first >= INPUT::CVirtualInputDriver::FirstVirtualDeviceId );
        ASSERT_TRUE( second >= INPUT::CVirtualInputDriver::FirstVirtualDeviceId && second != first );
        ASSERT_TRUE( 2 == recorder.attached );
        ASSERT_TRUE( 0 == controller.GetGamepad( first )->GetPlayerIndex() );
        ASSERT_TRUE( 1 == controller.GetGamepad( second )->GetPlayerIndex() );
        ASSERT_TRUE( controller.GetGamepadOfPlayer( 1 ) == controller.GetGamepad( second ) );

        // the first pad goes: its index is held for it during the grace period
        ASSERT_TRUE( driver.DestroyGamepad( first ) );
        ASSERT_TRUE( 1 == recorder.detached && first == recorder.lastDetachedId );
        ASSERT_TRUE( GUCEF_NULL == controller.GetGamepad( first ) );

        const Int32 other = driver.CreateGamepad( MakePad( "Test pad C", 3, false ) );
        ASSERT_TRUE( 2 == controller.GetGamepad( other )->GetPlayerIndex() );

        const Int32 returned = driver.CreateGamepad( MakePad( "Test pad A", 1, false ) );
        ASSERT_TRUE( 0 == controller.GetGamepad( returned )->GetPlayerIndex() );

        // after the grace period the index is free for any pad
        driver.DestroyGamepad( returned );
        driver.GetManualClock().AdvanceMicroseconds( (UInt64) ( controller.GetGamepadReconnectGraceSeconds() + 1 ) * 1000000 );
        controller.UpdateDevices();
        const Int32 newcomer = driver.CreateGamepad( MakePad( "Test pad D", 4, false ) );
        ASSERT_TRUE( 0 == controller.GetGamepad( newcomer )->GetPlayerIndex() );

        // the player index can be set
        ASSERT_TRUE( controller.SetGamepadPlayerIndex( newcomer, 5 ) );
        ASSERT_TRUE( 5 == controller.GetGamepad( newcomer )->GetPlayerIndex() );

        recorder.UnsubscribeAllFromObserver();
        driver.DestroyGamepad( second );
        driver.DestroyGamepad( other );
        driver.DestroyGamepad( newcomer );
        driver.GetManualClock().AdvanceMicroseconds( (UInt64) ( controller.GetGamepadReconnectGraceSeconds() + 1 ) * 1000000 );
        controller.UpdateDevices();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Buttons and axes: events, state, and a pad that goes releases what it holds" )
    try
    {
        INPUT::CVirtualInputDriver driver;
        driver.UseManualClock( true );
        driver.GetManualClock().SetTimeInMicroseconds( (UInt64) 2000 * 1000000 );

        const Int32 pad = driver.CreateGamepad( MakePad( "Test pad E", 5, false ) );
        INPUT::CGamepad* gamepad = controller.GetGamepad( pad );
        ASSERT_TRUE( GUCEF_NULL != gamepad );

        CGamepadEventRecorder recorder;
        recorder.SubscribeTo( gamepad );

        ASSERT_TRUE( driver.SendGamepadButton( pad, INPUT::GAMEPADBUTTON_FACE_SOUTH, true ) );
        ASSERT_TRUE( gamepad->IsButtonPressed( INPUT::GAMEPADBUTTON_FACE_SOUTH ) );
        ASSERT_FALSE( gamepad->IsButtonPressed( INPUT::GAMEPADBUTTON_FACE_EAST ) );
        ASSERT_TRUE( driver.SendGamepadAxis( pad, INPUT::GAMEPADAXIS_LEFT_X, 0.75f ) );
        ASSERT_TRUE( Near( 0.75f, gamepad->GetAxis( INPUT::GAMEPADAXIS_LEFT_X ) ) );
        ASSERT_TRUE( driver.SendGamepadAxis( pad, INPUT::GAMEPADAXIS_TRIGGER_LEFT, 0.6f ) );
        ASSERT_TRUE( Near( 0.6f, gamepad->GetAxis( INPUT::GAMEPADAXIS_TRIGGER_LEFT ) ) );
        // an analog trigger past its threshold is also a button
        ASSERT_TRUE( gamepad->IsButtonPressed( INPUT::GAMEPADBUTTON_TRIGGER_LEFT ) );
        ASSERT_TRUE( 2 == recorder.buttonEvents );
        ASSERT_TRUE( recorder.axisEvents >= 2 );

        // a button of another driver's pad cannot be sent by this one
        ASSERT_FALSE( driver.SendGamepadButton( pad + 1000, INPUT::GAMEPADBUTTON_FACE_SOUTH, true ) );

        recorder.UnsubscribeAllFromObserver();
        ASSERT_TRUE( driver.DestroyGamepad( pad ) );
        ASSERT_TRUE( 0 == driver.GetGamepadCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Haptics: effects play on pads with rumble, scaled, rate limited and switchable" )
    try
    {
        INPUT::CVirtualInputDriver driver;
        driver.UseManualClock( true );
        driver.GetManualClock().SetTimeInMicroseconds( (UInt64) 3000 * 1000000 );

        const Int32 pad = driver.CreateGamepad( MakePad( "Test pad F", 6, true ) );
        const Int32 player = controller.GetGamepad( pad )->GetPlayerIndex();

        const Float32 oldStrength = controller.GetHapticsStrength();
        controller.SetHapticsStrength( 0.5f );
        controller.RegisterHapticEffect( "test.bump", INPUT::CHapticEffect( 0.8f, 0.4f, 120, INPUT::DEVICEHAPTICPATTERN_PULSE ) );
        controller.SetHapticRateLimit( "test.bump", 100 );

        ASSERT_TRUE( controller.PlayHaptic( player, "test.bump" ) );
        INPUT::CHapticEffect rumble;
        ASSERT_TRUE( driver.GetLastRumble( pad, rumble ) );
        ASSERT_TRUE( Near( 0.4f, rumble.GetLowFrequency() ) );
        ASSERT_TRUE( Near( 0.2f, rumble.GetHighFrequency() ) );
        ASSERT_TRUE( 120 == rumble.GetDurationInMilliseconds() );

        // within the rate limit the effect is not played again
        ASSERT_FALSE( controller.PlayHaptic( player, "test.bump" ) );
        driver.GetManualClock().AdvanceMilliseconds( 150 );
        ASSERT_TRUE( controller.PlayHaptic( player, "test.bump" ) );

        // unknown effects, players without a pad and switched off haptics play nothing
        ASSERT_FALSE( controller.PlayHaptic( player, "test.unknown" ) );
        ASSERT_FALSE( controller.PlayHaptic( 7, "test.bump" ) );
        controller.SetHapticsEnabled( false );
        driver.GetManualClock().AdvanceMilliseconds( 150 );
        ASSERT_FALSE( controller.PlayHaptic( player, "test.bump" ) );
        controller.SetHapticsEnabled( true );
        controller.SetHapticsStrength( oldStrength );

        // the device patterns of a phone: the driver records what it plays
        driver.SetHasDeviceHaptics( true );
        ASSERT_TRUE( driver.PlayDeviceHaptic( INPUT::DEVICEHAPTICPATTERN_REFUSE ) );
        ASSERT_TRUE( 1 == driver.GetPlayedDeviceHaptics().size() );
        ASSERT_TRUE( INPUT::DEVICEHAPTICPATTERN_REFUSE == driver.GetPlayedDeviceHaptics()[ 0 ] );

        driver.DestroyGamepad( pad );
        driver.GetManualClock().AdvanceMicroseconds( (UInt64) ( controller.GetGamepadReconnectGraceSeconds() + 1 ) * 1000000 );
        controller.UpdateDevices();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Device changes of the system reach every driver" )
    try
    {
        INPUT::CVirtualInputDriver* driver = GUCEF_NEW INPUT::CVirtualInputDriver();
        INPUT::TInputDriverPtr driverPtr( driver );
        controller.RegisterDriver( driverPtr );
        ASSERT_TRUE( 0 == driver->GetDeviceChangeNotificationCount() );
        ASSERT_TRUE( controller.NotifyDeviceChange() );
        ASSERT_TRUE( 1 == driver->GetDeviceChangeNotificationCount() );
        ASSERT_TRUE( controller.NotifyDeviceChange() );
        ASSERT_TRUE( 2 == driver->GetDeviceChangeNotificationCount() );
        controller.UnregisterDriver( driver->GetName() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mouse: a copy of the data of a move has the positions of its source" )
    try
    {
        const INPUT::CMouseMovedEventData moved( 3, 4, 100, 200, 90, 180 );
        const INPUT::CMouseMovedEventData copy( moved );
        ASSERT_TRUE( 3 == copy.GetContextId() && 4 == copy.GetDeviceID() );
        ASSERT_TRUE( 100 == copy.GetXPos() && 200 == copy.GetYPos() );
        ASSERT_TRUE( 90 == copy.GetPrevXPos() && 180 == copy.GetPrevYPos() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Touch: points of a frame arrive together at the end of the frame" )
    try
    {
        INPUT::CVirtualInputDriver driver;
        const Int32 surfaceId = driver.CreateTouchSurface( 0 );
        ASSERT_TRUE( surfaceId >= 0 );
        INPUT::CTouchSurface* surface = controller.GetTouchSurface( surfaceId );
        ASSERT_TRUE( GUCEF_NULL != surface );

        CGamepadEventRecorder recorder;
        recorder.SubscribeTo( surface );

        ASSERT_TRUE( driver.SendTouchPoint( surfaceId, MakeTouch( 1, INPUT::TOUCHPHASE_BEGAN, 10.0f, 20.0f ) ) );
        ASSERT_TRUE( driver.SendTouchPoint( surfaceId, MakeTouch( 2, INPUT::TOUCHPHASE_BEGAN, 30.0f, 40.0f ) ) );
        ASSERT_TRUE( 0 == recorder.touchFrames );
        ASSERT_TRUE( driver.SendTouchFrameEnd( surfaceId ) );
        ASSERT_TRUE( 1 == recorder.touchFrames );
        ASSERT_TRUE( 2 == recorder.lastTouchPointCount );
        ASSERT_TRUE( 2 == surface->GetActiveContactCount() );

        INPUT::CTouchFrame frame;
        frame.AddPoint( MakeTouch( 1, INPUT::TOUCHPHASE_ENDED, 10.0f, 20.0f ) );
        ASSERT_TRUE( driver.SendTouchFrame( surfaceId, frame ) );
        ASSERT_TRUE( 2 == recorder.touchFrames );
        ASSERT_TRUE( 1 == surface->GetActiveContactCount() );

        recorder.UnsubscribeAllFromObserver();
        ASSERT_TRUE( driver.DestroyTouchSurface( surfaceId ) );
        ASSERT_TRUE( GUCEF_NULL == controller.GetTouchSurface( surfaceId ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Input frame: an update of the devices raises one input frame event with a new serial" )
    try
    {
        CGamepadEventRecorder recorder;
        recorder.SubscribeTo( &controller );
        const UInt64 serial = controller.GetInputFrameSerial();
        controller.UpdateDevices();
        ASSERT_TRUE( 1 == recorder.inputFrames );
        ASSERT_TRUE( serial + 1 == controller.GetInputFrameSerial() );
        recorder.UnsubscribeAllFromObserver();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Clocks: the manual clock moves only when told and becomes the controller's clock" )
    try
    {
        INPUT::CVirtualInputDriver driver;
        driver.GetManualClock().SetTimeInMicroseconds( 5000 );
        driver.UseManualClock( true );
        ASSERT_TRUE( 5000 == controller.GetInputTimeInMicroseconds() );
        driver.GetManualClock().AdvanceMilliseconds( 3 );
        ASSERT_TRUE( 8000 == controller.GetInputTimeInMicroseconds() );
        driver.UseManualClock( false );
        ASSERT_TRUE( controller.GetInputTimeInMicroseconds() != 8000 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mapping text: a line is parsed, GUIDs are built and matched without CRC, other platforms are left out" )
    try
    {
        const CORE::CString guid = INPUT::CGamepadMappingDatabase::BuildGuid( 3, 0x045e, 0x028e, 0x0114 );
        ASSERT_TRUE( guid == "030000005e0400008e02000014010000" );

        INPUT::CGamepadMapping mapping;
        ASSERT_TRUE( mapping.Parse( guid + ",Test pad,a:b0,b:b1,x:b2,y:b3,leftx:a0,lefty:a1,lefttrigger:a2,dpup:h0.1,platform:Linux," ) );
        ASSERT_TRUE( mapping.GetGuid() == guid );
        ASSERT_TRUE( mapping.GetName() == "Test pad" );
        ASSERT_TRUE( mapping.GetPlatform() == "Linux" );
        ASSERT_TRUE( mapping.MapsButton( INPUT::GAMEPADBUTTON_FACE_SOUTH ) );
        ASSERT_TRUE( mapping.MapsButton( INPUT::GAMEPADBUTTON_DPAD_UP ) );
        ASSERT_FALSE( mapping.MapsButton( INPUT::GAMEPADBUTTON_START ) );
        ASSERT_TRUE( mapping.MapsAxis( INPUT::GAMEPADAXIS_LEFT_Y ) );
        ASSERT_TRUE( mapping.MapsAxis( INPUT::GAMEPADAXIS_TRIGGER_LEFT ) );

        CORE::CString problem;
        ASSERT_FALSE( mapping.Parse( "nothex,Test pad,a:b0,", &problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        ASSERT_FALSE( mapping.Parse( guid + ",Test pad,a:b0,leftx", &problem ) );

        INPUT::CGamepadMappingDatabase database;
        database.SetPlatformFilter( "Linux" );
        ASSERT_TRUE( database.AddMappingLine( guid + ",Test pad,a:b0,b:b1,platform:Linux," ) );
        ASSERT_FALSE( database.AddMappingLine( "03000000341200000200000000000000,Other pad,a:b0,platform:Windows,", true ) );
        UInt32 rejected = 0;
        ASSERT_TRUE( 1 == database.AddMappingsFromText( "# a comment\n03000000341200000300000000000000,Third pad,a:b1,platform:Linux,\nbroken line\n", &rejected ) );
        ASSERT_TRUE( 1 == rejected );
        ASSERT_TRUE( 2 == database.GetMappingCount() );

        // a GUID with the CRC of the name in bytes 2 and 3 finds the mapping without it
        ASSERT_TRUE( GUCEF_NULL != database.FindMapping( "0300abcd5e0400008e02000014010000" ) );
        ASSERT_TRUE( GUCEF_NULL == database.FindMapping( "03000000ffff00008e02000014010000" ) );
        ASSERT_TRUE( database.RemoveMapping( guid ) );
        ASSERT_TRUE( 1 == database.GetMappingCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stick response: radial dead zones and the suppression of the snap back through the centre" )
    try
    {
        INPUT::CStickResponse response;
        Float32 x = 0.0f;
        Float32 y = 0.0f;
        response.Shape( 0.1f, 0.0f, 1.0f, x, y );
        ASSERT_TRUE( Near( 0.0f, x ) && Near( 0.0f, y ) );
        response.Shape( 0.535f, 0.0f, 1.0f, x, y );
        ASSERT_TRUE( Near( 0.5f, x, 0.001f ) );
        response.Shape( 0.0f, -0.99f, 1.0f, x, y );
        ASSERT_TRUE( Near( -1.0f, y ) );
        // the dead zone is radial: a diagonal keeps its direction
        response.Shape( 0.4f, 0.4f, 1.0f, x, y );
        ASSERT_TRUE( Near( x, y ) && x > 0.0f );

        INPUT::CInputAxisSample sample;
        response.Process( 0.9f, 0.0f, 0, 1.0f, sample );
        ASSERT_TRUE( sample.GetProcessedX() > 0.9f && !sample.IsReleasing() );
        // let go: the spring throws the stick through the centre to the other side within one sample
        response.Process( -0.3f, 0.0f, 8000, 1.0f, sample );
        ASSERT_TRUE( sample.IsReleasing() );
        ASSERT_TRUE( Near( 0.0f, sample.GetProcessedX() ) );
        response.Process( -0.1f, 0.0f, 16000, 1.0f, sample );
        ASSERT_TRUE( sample.IsReleasing() && Near( 0.0f, sample.GetProcessedX() ) );
        response.Process( 0.0f, 0.0f, 100000, 1.0f, sample );
        ASSERT_FALSE( sample.IsReleasing() );

        // a slow return is followed
        response.Reset();
        response.Process( 0.9f, 0.0f, 0, 1.0f, sample );
        response.Process( 0.5f, 0.0f, 500000, 1.0f, sample );
        ASSERT_FALSE( sample.IsReleasing() );
        ASSERT_TRUE( Near( ( 0.5f - 0.12f ) / ( 0.95f - 0.12f ), sample.GetProcessedX(), 0.001f ) );
        ASSERT_TRUE( Near( 0.12f, sample.GetInnerDeadZone() ) && Near( 0.95f, sample.GetOuterDeadZone() ) );

        // an immediate steady hold in the opposite direction is accepted after the release window
        response.Reset();
        response.Process( 0.0f, 1.0f, 0, 1.0f, sample );
        ASSERT_FALSE( sample.IsReleasing() );
        response.Process( 0.0f, 0.0f, 16000, 1.0f, sample );
        ASSERT_TRUE( sample.IsReleasing() );
        response.Process( 0.0f, -1.0f, 32000, 1.0f, sample );
        ASSERT_TRUE( sample.IsReleasing() );
        response.Process( 0.0f, -1.0f, 64000, 1.0f, sample );
        response.Process( 0.0f, -1.0f, 120000, 1.0f, sample );
        ASSERT_FALSE( sample.IsReleasing() );
        ASSERT_TRUE( Near( -1.0f, sample.GetProcessedY() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Trigger response: dead zones and press and release thresholds" )
    try
    {
        INPUT::CTriggerResponse response;
        ASSERT_TRUE( Near( 0.0f, response.Process( 0.05f ) ) );
        ASSERT_TRUE( Near( 1.0f, response.Process( 0.99f ) ) );
        ASSERT_FALSE( response.IsPressed( 0.45f, false ) );
        ASSERT_TRUE( response.IsPressed( 0.5f, false ) );
        ASSERT_TRUE( response.IsPressed( 0.4f, true ) );
        ASSERT_FALSE( response.IsPressed( 0.3f, true ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stick directions: take and keep thresholds, hysteresis and repeat" )
    try
    {
        INPUT::CStickDirectionFilter filter;
        filter.Update( 0.0f, -0.4f, 0 );
        ASSERT_TRUE( INPUT::INPUTSTICKDIRECTION_NONE == filter.GetDirection() );
        filter.Update( 0.0f, -0.6f, 10000 );
        ASSERT_TRUE( INPUT::INPUTSTICKDIRECTION_UP == filter.GetDirection() && filter.HasPressed() );
        filter.Update( 0.0f, -0.4f, 20000 );
        ASSERT_TRUE( INPUT::INPUTSTICKDIRECTION_UP == filter.GetDirection() && !filter.HasPressed() && !filter.HasReleased() );
        // a little off the axis stays the held direction
        filter.Update( 0.4f, -0.55f, 30000 );
        ASSERT_TRUE( INPUT::INPUTSTICKDIRECTION_UP == filter.GetDirection() );
        filter.Update( 0.0f, -0.3f, 40000 );
        ASSERT_TRUE( INPUT::INPUTSTICKDIRECTION_NONE == filter.GetDirection() && filter.HasReleased() );
        ASSERT_TRUE( INPUT::INPUTSTICKDIRECTION_UP == filter.GetReleasedDirection() );

        // held to the right: the first repeat after the delay, then one per interval
        filter.Update( 0.8f, 0.0f, 1000000 );
        ASSERT_TRUE( INPUT::INPUTSTICKDIRECTION_RIGHT == filter.GetDirection() && filter.HasPressed() );
        filter.Update( 0.8f, 0.0f, 1399000 );
        ASSERT_FALSE( filter.HasRepeated() );
        filter.Update( 0.8f, 0.0f, 1400000 );
        ASSERT_TRUE( filter.HasRepeated() );
        filter.Update( 0.8f, 0.0f, 1450000 );
        ASSERT_FALSE( filter.HasRepeated() );
        filter.Update( 0.8f, 0.0f, 1490000 );
        ASSERT_TRUE( filter.HasRepeated() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

void
PerformGamepadDeviceTests( void )
{GUCEF_TRACE;

    GUCEF::PerformGamepadDeviceTests();
}
