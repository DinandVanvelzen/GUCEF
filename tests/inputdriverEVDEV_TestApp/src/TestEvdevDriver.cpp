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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <errno.h>
#include <string.h>
#include <time.h>

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_INPUT_EVDEV_CEVDEVGAMEPADMANAGER_H
#include "inputdriverEVDEV_CEvdevGamepadManager.h"
#define GUCEF_INPUT_EVDEV_CEVDEVGAMEPADMANAGER_H
#endif /* GUCEF_INPUT_EVDEV_CEVDEVGAMEPADMANAGER_H ? */

#ifndef GUCEF_INPUT_EVDEV_TESTAPP_FAKEEVDEVSYSTEM_H
#include "FakeEvdevSystem.h"
#define GUCEF_INPUT_EVDEV_TESTAPP_FAKEEVDEVSYSTEM_H
#endif /* GUCEF_INPUT_EVDEV_TESTAPP_FAKEEVDEVSYSTEM_H ? */

#ifndef GUCEF_INPUT_EVDEV_TESTAPP_EVDEVCALLBACKRECORDER_H
#include "EvdevCallbackRecorder.h"
#define GUCEF_INPUT_EVDEV_TESTAPP_EVDEVCALLBACKRECORDER_H
#endif /* GUCEF_INPUT_EVDEV_TESTAPP_EVDEVCALLBACKRECORDER_H ? */

#include "TestEvdevDriver.h"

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

typedef INPUT::EVDEV::CEvdevGamepadManager TManager;
typedef INPUT::EVDEV::CEvdevInputContext TContext;

static const UInt16 TestVendorId = 0x1234;

/*-------------------------------------------------------------------------*/

static bool
IsNear( const Float32 value, const Float32 expected )
{GUCEF_TRACE;

    return value > expected - 0.01f && value < expected + 0.01f;
}

/*-------------------------------------------------------------------------*/

/** A gamepad with the kernel gamepad layout: face, shoulder and menu buttons, two sticks, analog triggers, a hat, rumble */
static CFakeEvdevNode*
MakeKernelPad( const char* nodeName, const UInt16 productId )
{GUCEF_TRACE;

    CFakeEvdevNode* node = new CFakeEvdevNode( nodeName, "Test Pad", BUS_USB, TestVendorId, productId, 0x0110 );
    const UInt32 keys[] = { BTN_SOUTH, BTN_EAST, BTN_NORTH, BTN_WEST, BTN_TL, BTN_TR, BTN_SELECT, BTN_START, BTN_MODE, BTN_THUMBL, BTN_THUMBR };
    for ( UInt32 i=0; i<sizeof( keys ) / sizeof( keys[ 0 ] ); ++i )
        node->AddKey( keys[ i ] );
    node->AddAbs( ABS_X, -32768, 32767, 0 );
    node->AddAbs( ABS_Y, -32768, 32767, 0 );
    node->AddAbs( ABS_RX, -32768, 32767, 0 );
    node->AddAbs( ABS_RY, -32768, 32767, 0 );
    node->AddAbs( ABS_Z, 0, 255, 0 );
    node->AddAbs( ABS_RZ, 0, 255, 0 );
    node->AddAbs( ABS_HAT0X, -1, 1, 0 );
    node->AddAbs( ABS_HAT0Y, -1, 1, 0 );
    node->SetRumble( true );
    return node;
}

/*-------------------------------------------------------------------------*/

/** A joystick without the gamepad layout: trigger and thumb buttons, a stick, a throttle and a hat */
static CFakeEvdevNode*
MakeRawJoystick( const char* nodeName )
{GUCEF_TRACE;

    CFakeEvdevNode* node = new CFakeEvdevNode( nodeName, "Test Stick", BUS_USB, TestVendorId, 0x0100, 0x0001 );
    node->AddKey( BTN_TRIGGER );
    node->AddKey( BTN_THUMB );
    node->AddKey( BTN_THUMB2 );
    node->AddAbs( ABS_X, 0, 1024, 512 );
    node->AddAbs( ABS_Y, 0, 1024, 512 );
    node->AddAbs( ABS_THROTTLE, 0, 255, 0 );
    node->AddAbs( ABS_HAT0X, -1, 1, 0 );
    node->AddAbs( ABS_HAT0Y, -1, 1, 0 );
    return node;
}

/*-------------------------------------------------------------------------*/

static CFakeEvdevNode*
MakeKeyboard( const char* nodeName )
{GUCEF_TRACE;

    CFakeEvdevNode* node = new CFakeEvdevNode( nodeName, "Test Keyboard", BUS_USB, 0x2222, 0x0001, 0x0001 );
    for ( UInt32 code=KEY_ESC; code<=KEY_SPACE; ++code )
        node->AddKey( code );
    return node;
}

/*-------------------------------------------------------------------------*/

static CFakeEvdevNode*
MakeTouchPad( const char* nodeName )
{GUCEF_TRACE;

    CFakeEvdevNode* node = new CFakeEvdevNode( nodeName, "Test Touch Pad", BUS_I8042, 0x3333, 0x0001, 0x0001 );
    node->AddKey( BTN_LEFT );
    node->AddKey( BTN_TOUCH );
    node->AddKey( BTN_TOOL_FINGER );
    node->AddAbs( ABS_X, 0, 4000, 0 );
    node->AddAbs( ABS_Y, 0, 3000, 0 );
    return node;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GuidOf( const UInt16 bus, const UInt16 productId, const UInt16 version, const CORE::CString& name )
{GUCEF_TRACE;

    return INPUT::CGamepadMappingDatabase::BuildGuid( bus, TestVendorId, productId, version, name );
}

/*-------------------------------------------------------------------------*/

static void
PrepareManager( TManager& manager )
{GUCEF_TRACE;

    manager.SetDevicePath( CFakeEvdevSystem::DirectoryPath );
}

/*-------------------------------------------------------------------------*/

void
PerformEvdevDriverTestsImp( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "inputdriverEVDEV.Driver" );

    GUCEF_TESTFW_TESTCASE( "Enumeration opens the joysticks and describes the gamepad" )
        try
        {
            CFakeEvdevSystem* system = new CFakeEvdevSystem();
            system->AddNode( MakeKeyboard( "event0" ) );
            system->AddNode( MakeTouchPad( "event1" ) );
            CFakeEvdevNode* pad = system->AddNode( MakeKernelPad( "event2", 0x0001 ) );
            system->AddOtherEntry( "js0" );
            system->AddOtherEntry( "mouse0" );
            system->AddOtherEntry( "by-id" );

            CEvdevCallbackRecorder recorder;
            TContext context( recorder.GetCallbacks() );
            {
                TManager manager( system, true );
                PrepareManager( manager );
                manager.AddContext( &context );
                manager.Start();

                ASSERT_TRUE( 1 == manager.GetDeviceCount() );
                ASSERT_TRUE( 1 == system->GetOpenFileCount() );
                ASSERT_TRUE( system->IsOpen( "event2" ) );
                ASSERT_TRUE( 1 == system->GetOpenCountOf( "event0" ) );
                ASSERT_TRUE( 1 == system->GetOpenCountOf( "event1" ) );
                ASSERT_FALSE( system->IsOpen( "event0" ) );
                ASSERT_FALSE( system->IsOpen( "event1" ) );
                ASSERT_TRUE( system->IsWatching() );
                ASSERT_TRUE( CLOCK_MONOTONIC == pad->GetClockId() );

                ASSERT_TRUE( 1 == recorder.GetGamepadAttachCount() );
                ASSERT_TRUE( TManager::FirstDeviceId == recorder.GetLastAttachedGamepad() );
                const INPUT::TGamepadDescriptorC& descriptor = recorder.GetLastDescriptor();
                ASSERT_TRUE( sizeof( INPUT::TGamepadDescriptorC ) == descriptor.structSize );
                ASSERT_TRUE( INPUT::GAMEPADBUS_USB == descriptor.bus );
                ASSERT_TRUE( TestVendorId == descriptor.vendorId );
                ASSERT_TRUE( 0x0001 == descriptor.productId );
                ASSERT_TRUE( 0x0110 == descriptor.version );
                ASSERT_TRUE( (UInt32) INPUT::GetGamepadFamilyOfVendor( TestVendorId ) == descriptor.family );
                ASSERT_TRUE( INPUT::GAMEPADLAYOUTSOURCE_DRIVER == descriptor.layoutSource );
                ASSERT_TRUE( ( INPUT::GAMEPADCAPABILITY_ANALOG_TRIGGERS | INPUT::GAMEPADCAPABILITY_RUMBLE ) == descriptor.capabilities );
                ASSERT_TRUE( 0 == descriptor.paddleCount );
                ASSERT_TRUE( 0 == strcmp( "Test Pad", descriptor.displayName ) );
                const CORE::CString guid = GuidOf( BUS_USB, 0x0001, 0x0110, "Test Pad" );
                ASSERT_TRUE( 32 == strlen( descriptor.mappingGuid ) );
                ASSERT_TRUE( guid == descriptor.mappingGuid );

                manager.RemoveContext( &context );
                ASSERT_TRUE( 1 == recorder.GetGamepadDetachCount() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A report gives the changes of the controls" )
        try
        {
            CFakeEvdevSystem* system = new CFakeEvdevSystem();
            CFakeEvdevNode* pad = system->AddNode( MakeKernelPad( "event3", 0x0001 ) );
            CEvdevCallbackRecorder recorder;
            TContext context( recorder.GetCallbacks() );
            TManager manager( system, true );
            PrepareManager( manager );
            manager.AddContext( &context );
            manager.Start();
            const Int32 id = recorder.GetLastAttachedGamepad();

            pad->QueueKey( BTN_SOUTH, true, 2000005 );
            pad->QueueAbs( ABS_X, 32767, 2000005 );
            pad->QueueAbs( ABS_Y, -32768, 2000005 );
            pad->QueueAbs( ABS_Z, 255, 2000005 );
            pad->QueueAbs( ABS_HAT0Y, -1, 2000005 );
            manager.Update( &context );
            ASSERT_FALSE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_FACE_SOUTH ) );

            pad->QueueReport( 2000005 );
            manager.Update( &context );
            ASSERT_TRUE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_FACE_SOUTH ) );
            ASSERT_TRUE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_DPAD_UP ) );
            ASSERT_FALSE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_DPAD_DOWN ) );
            ASSERT_TRUE( IsNear( recorder.GetAxis( id, INPUT::GAMEPADAXIS_LEFT_X ), 1.0f ) );
            ASSERT_TRUE( IsNear( recorder.GetAxis( id, INPUT::GAMEPADAXIS_LEFT_Y ), -1.0f ) );
            ASSERT_TRUE( IsNear( recorder.GetAxis( id, INPUT::GAMEPADAXIS_TRIGGER_LEFT ), 1.0f ) );
            ASSERT_TRUE( 2000005 == recorder.GetLastTime() );

            const UInt32 buttonReports = recorder.GetButtonReportCount();
            const UInt32 axisReports = recorder.GetAxisReportCount();
            pad->QueueReport( 2000100 );
            manager.Update( &context );
            ASSERT_TRUE( buttonReports == recorder.GetButtonReportCount() );
            ASSERT_TRUE( axisReports == recorder.GetAxisReportCount() );

            pad->QueueKey( BTN_SOUTH, false, 2000200 );
            pad->QueueAbs( ABS_Z, 0, 2000200 );
            pad->QueueAbs( ABS_HAT0Y, 0, 2000200 );
            pad->QueueAbs( ABS_HAT0X, 1, 2000200 );
            pad->QueueReport( 2000200 );
            manager.Update( &context );
            ASSERT_FALSE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_FACE_SOUTH ) );
            ASSERT_FALSE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_DPAD_UP ) );
            ASSERT_TRUE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_DPAD_RIGHT ) );
            ASSERT_TRUE( IsNear( recorder.GetAxis( id, INPUT::GAMEPADAXIS_TRIGGER_LEFT ), 0.0f ) );
            ASSERT_TRUE( 2000200 == recorder.GetLastTime() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A mapping of the database comes before the kernel layout and makes a joystick a gamepad" )
        try
        {
            CFakeEvdevSystem* system = new CFakeEvdevSystem();
            CFakeEvdevNode* pad = system->AddNode( MakeKernelPad( "event4", 0x0001 ) );
            CFakeEvdevNode* stick = system->AddNode( MakeRawJoystick( "event5" ) );

            INPUT::CGamepadMappingDatabase database;
            ASSERT_TRUE( database.AddMappingLine( GuidOf( BUS_USB, 0x0001, 0x0110, "Test Pad" ) + ",Test Pad,a:b1,b:b0,leftx:a0,lefty:a1,platform:Linux," ) );
            ASSERT_TRUE( database.AddMappingLine( GuidOf( BUS_USB, 0x0100, 0x0001, "Test Stick" ) + ",Test Stick,a:b0,b:b1,leftx:a0,lefty:a1,platform:Linux," ) );

            CEvdevCallbackRecorder recorder;
            TContext context( recorder.GetCallbacks() );
            TManager manager( system, true );
            PrepareManager( manager );
            manager.SetMappingDatabase( &database );
            manager.AddContext( &context );
            manager.Start();

            ASSERT_TRUE( 2 == recorder.GetGamepadAttachCount() );
            ASSERT_TRUE( 0 == recorder.GetRawAttachCount() );
            ASSERT_TRUE( INPUT::GAMEPADLAYOUTSOURCE_DATABASE == recorder.GetLastDescriptor().layoutSource );
            const INPUT::EVDEV::CEvdevDevice* padDevice = manager.GetDeviceByIndex( 0 );
            const INPUT::EVDEV::CEvdevDevice* stickDevice = manager.GetDeviceByIndex( 1 );
            ASSERT_TRUE( GUCEF_NULL != padDevice && GUCEF_NULL != stickDevice );
            if ( GUCEF_NULL != padDevice && GUCEF_NULL != stickDevice )
            {
                ASSERT_TRUE( padDevice->GetPath().EndsWith( "event4" ) );
                ASSERT_TRUE( padDevice->IsGamepad() && stickDevice->IsGamepad() );
                INPUT::TGamepadDescriptorC descriptor;
                padDevice->FillDescriptor( descriptor );
                ASSERT_TRUE( INPUT::GAMEPADLAYOUTSOURCE_DATABASE == descriptor.layoutSource );

                pad->QueueKey( BTN_EAST, true, 3000000 );
                pad->QueueReport( 3000000 );
                stick->QueueKey( BTN_TRIGGER, true, 3000000 );
                stick->QueueAbs( ABS_X, 1024, 3000000 );
                stick->QueueReport( 3000000 );
                manager.Update( &context );
                ASSERT_TRUE( recorder.IsButtonPressed( padDevice->GetDeviceId(), INPUT::GAMEPADBUTTON_FACE_SOUTH ) );
                ASSERT_FALSE( recorder.IsButtonPressed( padDevice->GetDeviceId(), INPUT::GAMEPADBUTTON_FACE_EAST ) );
                ASSERT_TRUE( recorder.IsButtonPressed( stickDevice->GetDeviceId(), INPUT::GAMEPADBUTTON_FACE_SOUTH ) );
                ASSERT_TRUE( IsNear( recorder.GetAxis( stickDevice->GetDeviceId(), INPUT::GAMEPADAXIS_LEFT_X ), 1.0f ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A joystick without mapping is a raw device" )
        try
        {
            CFakeEvdevSystem* system = new CFakeEvdevSystem();
            CFakeEvdevNode* stick = system->AddNode( MakeRawJoystick( "event6" ) );
            CEvdevCallbackRecorder recorder;
            TContext context( recorder.GetCallbacks() );
            TManager manager( system, true );
            PrepareManager( manager );
            manager.AddContext( &context );
            manager.Start();

            ASSERT_TRUE( 0 == recorder.GetGamepadAttachCount() );
            ASSERT_TRUE( 1 == recorder.GetRawAttachCount() );
            const Int32 id = TManager::FirstDeviceId;
            ASSERT_TRUE( recorder.IsRawDeviceAttached( id ) );
            ASSERT_TRUE( IsNear( recorder.GetRawVariable( id, 0 ), 0.0f ) );
            ASSERT_TRUE( IsNear( recorder.GetRawVariable( id, 2 ), -1.0f ) );

            stick->QueueKey( BTN_THUMB, true, 4000000 );
            stick->QueueAbs( ABS_THROTTLE, 255, 4000000 );
            stick->QueueAbs( ABS_HAT0X, 1, 4000000 );
            stick->QueueReport( 4000000 );
            manager.Update( &context );
            ASSERT_FALSE( recorder.IsRawButtonOn( id, 0 ) );
            ASSERT_TRUE( recorder.IsRawButtonOn( id, 1 ) );
            ASSERT_TRUE( IsNear( recorder.GetRawVariable( id, 2 ), 1.0f ) );
            ASSERT_TRUE( IsNear( recorder.GetRawVariable( id, 3 ), 1.0f ) );
            ASSERT_TRUE( IsNear( recorder.GetRawVariable( id, 4 ), 0.0f ) );

            manager.RemoveContext( &context );
            ASSERT_FALSE( recorder.IsRawButtonOn( id, 1 ) );
            ASSERT_TRUE( 1 == recorder.GetRawDetachCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hot plug opens new nodes and closes nodes that go" )
        try
        {
            CFakeEvdevSystem* system = new CFakeEvdevSystem();
            CEvdevCallbackRecorder recorder;
            TContext context( recorder.GetCallbacks() );
            TManager manager( system, true );
            PrepareManager( manager );
            manager.AddContext( &context );
            manager.Start();
            ASSERT_TRUE( 0 == manager.GetDeviceCount() );

            system->AddNode( MakeKernelPad( "event7", 0x0001 ) );
            system->QueueMadeOrChanged( "js1" );
            system->QueueMadeOrChanged( "event7" );
            manager.Update( &context );
            ASSERT_TRUE( 1 == manager.GetDeviceCount() );
            ASSERT_TRUE( 1 == recorder.GetGamepadAttachCount() );

            // the access rights of an open node change: it stays open once
            system->QueueMadeOrChanged( "event7" );
            manager.Update( &context );
            ASSERT_TRUE( 1 == system->GetOpenCountOf( "event7" ) );

            system->RemoveNode( "event7" );
            manager.Update( &context );
            ASSERT_TRUE( 0 == manager.GetDeviceCount() );
            ASSERT_TRUE( 1 == recorder.GetGamepadDetachCount() );
            ASSERT_TRUE( 0 == system->GetOpenFileCount() );

            // a device that is gone before the directory says so
            CFakeEvdevNode* second = system->AddNode( MakeKernelPad( "event8", 0x0002 ) );
            system->QueueMadeOrChanged( "event8" );
            manager.Update( &context );
            ASSERT_TRUE( 1 == manager.GetDeviceCount() );
            const Int32 secondId = recorder.GetLastAttachedGamepad();
            ASSERT_TRUE( TManager::FirstDeviceId + 1 == secondId );
            second->SetGone( true );
            manager.Update( &context );
            ASSERT_TRUE( 0 == manager.GetDeviceCount() );
            ASSERT_FALSE( recorder.IsGamepadAttached( secondId ) );
            ASSERT_TRUE( 0 == system->GetOpenFileCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A node without access is opened when its access rights change; read access gives no rumble" )
        try
        {
            CFakeEvdevSystem* system = new CFakeEvdevSystem();
            CFakeEvdevNode* closed = system->AddNode( MakeKernelPad( "event9", 0x0001 ) );
            closed->SetOpenError( EACCES );
            CFakeEvdevNode* readOnly = system->AddNode( MakeKernelPad( "event10", 0x0002 ) );
            readOnly->SetWriteDenied( true );

            CEvdevCallbackRecorder recorder;
            TContext context( recorder.GetCallbacks() );
            TManager manager( system, true );
            PrepareManager( manager );
            manager.AddContext( &context );
            manager.Start();
            ASSERT_TRUE( 1 == manager.GetDeviceCount() );
            ASSERT_TRUE( 0 == ( recorder.GetLastDescriptor().capabilities & INPUT::GAMEPADCAPABILITY_RUMBLE ) );
            ASSERT_FALSE( manager.SetRumble( recorder.GetLastAttachedGamepad(), 1.0f, 1.0f, 100 ) );

            closed->SetOpenError( 0 );
            system->QueueMadeOrChanged( "event9" );
            manager.Update( &context );
            ASSERT_TRUE( 2 == manager.GetDeviceCount() );
            ASSERT_TRUE( 0 != ( recorder.GetLastDescriptor().capabilities & INPUT::GAMEPADCAPABILITY_RUMBLE ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The ignore lists of the environment" )
        try
        {
            for ( UInt32 variant=0; variant<4; ++variant )
            {
                CFakeEvdevSystem* system = new CFakeEvdevSystem();
                system->AddNode( MakeKernelPad( "event11", 0x0001 ) );
                system->AddNode( MakeKernelPad( "event12", 0x0002 ) );
                if ( 0 == variant || 3 == variant )
                    system->SetEnvironmentValue( INPUT::EVDEV::CEvdevDeviceFilter::IgnoreVariableName, "0x1234/0x0001" );
                if ( 1 == variant )
                    system->SetEnvironmentValue( INPUT::EVDEV::CEvdevDeviceFilter::IgnoreExceptVariableName, "0x1234/0x0001" );

                TManager manager( system, true );
                PrepareManager( manager );
                manager.GetFilter().LoadFromEnvironment( *system );
                manager.GetFilter().SetEnabled( 3 != variant );
                manager.Start();

                if ( 0 == variant )
                {
                    ASSERT_TRUE( 1 == manager.GetDeviceCount() );
                    ASSERT_TRUE( system->IsOpen( "event12" ) );
                }
                else
                if ( 1 == variant )
                {
                    ASSERT_TRUE( 1 == manager.GetDeviceCount() );
                    ASSERT_TRUE( system->IsOpen( "event11" ) );
                }
                else
                {
                    ASSERT_TRUE( 2 == manager.GetDeviceCount() );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rumble uploads one effect, plays and stops it and removes it at the close" )
        try
        {
            CFakeEvdevSystem system;
            CFakeEvdevNode* pad = system.AddNode( MakeKernelPad( "event13", 0x0001 ) );
            {
                TManager manager( &system, false );
                PrepareManager( manager );
                manager.Start();
                const Int32 id = TManager::FirstDeviceId;
                ASSERT_FALSE( manager.SetRumble( id + 1, 1.0f, 1.0f, 100 ) );

                ASSERT_TRUE( manager.SetRumble( id, 0.5f, 1.0f, 200 ) );
                ASSERT_TRUE( 1 == pad->GetUploadCount() );
                ASSERT_TRUE( 0 == pad->GetLastEffectId() );
                ASSERT_TRUE( pad->GetLastStrongMagnitude() > 32000 && pad->GetLastStrongMagnitude() < 33000 );
                ASSERT_TRUE( 65535 == pad->GetLastWeakMagnitude() );
                ASSERT_TRUE( 200 == pad->GetLastLength() );
                ASSERT_TRUE( 1 == pad->GetPlayCount() );
                ASSERT_TRUE( 1 == pad->GetLastPlayValue() );

                ASSERT_TRUE( manager.SetRumble( id, 0.25f, 0.0f, 100 ) );
                ASSERT_TRUE( 2 == pad->GetUploadCount() );
                ASSERT_TRUE( 0 == pad->GetLastEffectId() );
                ASSERT_TRUE( 0 == pad->GetLastWeakMagnitude() );

                ASSERT_TRUE( manager.SetRumble( id, 0.0f, 0.0f, 0 ) );
                ASSERT_TRUE( 2 == pad->GetUploadCount() );
                ASSERT_TRUE( 0 == pad->GetLastPlayValue() );
                ASSERT_TRUE( 0 == pad->GetRemoveCount() );
            }
            ASSERT_TRUE( 1 == pad->GetRemoveCount() );
            ASSERT_TRUE( 0 == system.GetOpenFileCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "After dropped events the state is read again" )
        try
        {
            CFakeEvdevSystem* system = new CFakeEvdevSystem();
            CFakeEvdevNode* pad = system->AddNode( MakeKernelPad( "event14", 0x0001 ) );
            CEvdevCallbackRecorder recorder;
            TContext context( recorder.GetCallbacks() );
            TManager manager( system, true );
            PrepareManager( manager );
            manager.AddContext( &context );
            manager.Start();
            const Int32 id = recorder.GetLastAttachedGamepad();

            pad->QueueKey( BTN_SOUTH, true, 5000000 );
            pad->QueueReport( 5000000 );
            manager.Update( &context );
            ASSERT_TRUE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_FACE_SOUTH ) );

            // the release of south and the press of east are lost; the kernel state has them
            pad->QueueDropped( 5000100 );
            pad->QueueKey( BTN_NORTH, true, 5000100 );
            pad->SetKeyDown( BTN_SOUTH, false );
            pad->SetKeyDown( BTN_EAST, true );
            pad->SetAbsValue( ABS_RX, 32767 );
            pad->QueueReport( 5000200 );
            manager.Update( &context );
            ASSERT_FALSE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_FACE_SOUTH ) );
            ASSERT_TRUE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_FACE_EAST ) );
            ASSERT_FALSE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_FACE_NORTH ) );
            ASSERT_TRUE( IsNear( recorder.GetAxis( id, INPUT::GAMEPADAXIS_RIGHT_X ), 1.0f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The devices report to the first context and move to the next when it goes" )
        try
        {
            CFakeEvdevSystem* system = new CFakeEvdevSystem();
            CFakeEvdevNode* pad = system->AddNode( MakeKernelPad( "event15", 0x0001 ) );
            CEvdevCallbackRecorder first;
            CEvdevCallbackRecorder second;
            TContext firstContext( first.GetCallbacks() );
            TContext secondContext( second.GetCallbacks() );
            TManager manager( system, true );
            PrepareManager( manager );
            manager.Start();
            manager.AddContext( &firstContext );
            manager.AddContext( &secondContext );
            ASSERT_TRUE( &firstContext == manager.GetReportingContext() );
            ASSERT_TRUE( 1 == first.GetGamepadAttachCount() );
            ASSERT_TRUE( 0 == second.GetGamepadAttachCount() );
            const Int32 id = first.GetLastAttachedGamepad();

            pad->QueueKey( BTN_SOUTH, true, 6000000 );
            pad->QueueReport( 6000000 );
            manager.Update( &secondContext );
            ASSERT_FALSE( first.IsButtonPressed( id, INPUT::GAMEPADBUTTON_FACE_SOUTH ) );
            ASSERT_FALSE( second.IsButtonPressed( id, INPUT::GAMEPADBUTTON_FACE_SOUTH ) );
            manager.Update( &firstContext );
            ASSERT_TRUE( first.IsButtonPressed( id, INPUT::GAMEPADBUTTON_FACE_SOUTH ) );

            manager.RemoveContext( &firstContext );
            ASSERT_TRUE( 1 == first.GetGamepadDetachCount() );
            ASSERT_TRUE( 1 == second.GetGamepadAttachCount() );
            ASSERT_TRUE( second.IsButtonPressed( id, INPUT::GAMEPADBUTTON_FACE_SOUTH ) );

            pad->QueueKey( BTN_SOUTH, false, 6000100 );
            pad->QueueReport( 6000100 );
            manager.Update( &secondContext );
            ASSERT_FALSE( second.IsButtonPressed( id, INPUT::GAMEPADBUTTON_FACE_SOUTH ) );

            manager.RemoveContext( &secondContext );
            ASSERT_TRUE( GUCEF_NULL == manager.GetReportingContext() );
            ASSERT_TRUE( 1 == manager.GetDeviceCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What is held at the attach is reported; without the monotonic clock the time is left to the controller" )
        try
        {
            CFakeEvdevSystem* system = new CFakeEvdevSystem();
            CFakeEvdevNode* pad = system->AddNode( MakeKernelPad( "event16", 0x0001 ) );
            pad->SetKeyDown( BTN_START, true );
            pad->SetAbsValue( ABS_RZ, 255 );
            pad->SetClockIdSupported( false );
            CEvdevCallbackRecorder recorder;
            TContext context( recorder.GetCallbacks() );
            TManager manager( system, true );
            PrepareManager( manager );
            manager.Start();
            manager.AddContext( &context );
            const Int32 id = recorder.GetLastAttachedGamepad();
            ASSERT_TRUE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_START ) );
            ASSERT_TRUE( IsNear( recorder.GetAxis( id, INPUT::GAMEPADAXIS_TRIGGER_RIGHT ), 1.0f ) );

            pad->QueueKey( BTN_START, false, 7000000 );
            pad->QueueReport( 7000000 );
            manager.Update( &context );
            ASSERT_FALSE( recorder.IsButtonPressed( id, INPUT::GAMEPADBUTTON_START ) );
            ASSERT_TRUE( 0 == recorder.GetLastTime() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Without a watch of the directory the gamepads present at the start work" )
        try
        {
            CFakeEvdevSystem* system = new CFakeEvdevSystem();
            system->SetWatchFails( true );
            CFakeEvdevNode* pad = system->AddNode( MakeKernelPad( "event17", 0x0001 ) );
            CEvdevCallbackRecorder recorder;
            TContext context( recorder.GetCallbacks() );
            TManager manager( system, true );
            PrepareManager( manager );
            manager.AddContext( &context );
            manager.Start();
            ASSERT_FALSE( system->IsWatching() );
            ASSERT_TRUE( 1 == manager.GetDeviceCount() );
            pad->QueueKey( BTN_WEST, true, 8000000 );
            pad->QueueReport( 8000000 );
            manager.Update( &context );
            ASSERT_TRUE( recorder.IsButtonPressed( recorder.GetLastAttachedGamepad(), INPUT::GAMEPADBUTTON_FACE_WEST ) );

            CFakeEvdevSystem* quiet = new CFakeEvdevSystem();
            TManager withoutHotPlug( quiet, true );
            PrepareManager( withoutHotPlug );
            withoutHotPlug.SetHotPlugEnabled( false );
            withoutHotPlug.Start();
            ASSERT_FALSE( quiet->IsWatching() );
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
PerformEvdevDriverTests( void )
{GUCEF_TRACE;

    GUCEF::PerformEvdevDriverTestsImp();
}

/*-------------------------------------------------------------------------*/
