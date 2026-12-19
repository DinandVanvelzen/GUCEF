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

#include <string.h>
#include <algorithm>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_INPUT_EVDEV_CEVDEVSYSTEM_H
#include "inputdriverEVDEV_CEvdevSystem.h"
#define GUCEF_INPUT_EVDEV_CEVDEVSYSTEM_H
#endif /* GUCEF_INPUT_EVDEV_CEVDEVSYSTEM_H ? */

#ifndef GUCEF_INPUT_EVDEV_CEVDEVGAMEPADMANAGER_H
#include "inputdriverEVDEV_CEvdevGamepadManager.h"
#define GUCEF_INPUT_EVDEV_CEVDEVGAMEPADMANAGER_H
#endif /* GUCEF_INPUT_EVDEV_CEVDEVGAMEPADMANAGER_H ? */

#ifndef GUCEF_INPUT_EVDEV_TESTAPP_EVDEVCALLBACKRECORDER_H
#include "EvdevCallbackRecorder.h"
#define GUCEF_INPUT_EVDEV_TESTAPP_EVDEVCALLBACKRECORDER_H
#endif /* GUCEF_INPUT_EVDEV_TESTAPP_EVDEVCALLBACKRECORDER_H ? */

#include "TestEvdevRealSystem.h"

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

static bool
Contains( const CORE::CString::StringVector& names, const CORE::CString& name )
{GUCEF_TRACE;

    return std::find( names.begin(), names.end(), name ) != names.end();
}

/*-------------------------------------------------------------------------*/

void
PerformEvdevRealSystemTestsImp( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "inputdriverEVDEV.RealSystem" );

    GUCEF_TESTFW_TESTCASE( "The watch of a directory reports entries that are made and removed" )
        try
        {
            CORE::CString directory = CORE::RelativePath( "$CURWORKDIR$" );
            CORE::AppendToPath( directory, "inputdriverEVDEV_watch_test" );
            CORE::DeleteDir( directory, true );
            ASSERT_TRUE( CORE::CreateDirs( directory ) );

            INPUT::EVDEV::CEvdevSystem system;
            const Int32 watch = system.WatchDirectory( directory );
            ASSERT_TRUE( watch >= 0 );

            // a plain file named as an event node: it opens, but it is no input device
            CORE::CString nodePath = directory;
            CORE::AppendToPath( nodePath, "event90" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( nodePath, "no input device" ) );

            CORE::CString::StringVector madeOrChanged;
            CORE::CString::StringVector removed;
            ASSERT_TRUE( system.ReadDirectoryChanges( watch, madeOrChanged, removed ) );
            ASSERT_TRUE( Contains( madeOrChanged, "event90" ) );
            ASSERT_TRUE( removed.empty() );

            CORE::CString::StringVector names;
            ASSERT_TRUE( system.ListDirectory( directory, names ) );
            ASSERT_TRUE( Contains( names, "event90" ) );
            ASSERT_FALSE( Contains( names, "." ) );

            {
                INPUT::EVDEV::CEvdevGamepadManager manager( new INPUT::EVDEV::CEvdevSystem(), true );
                manager.SetDevicePath( directory );
                manager.Start();
                ASSERT_TRUE( 0 == manager.GetDeviceCount() );
            }

            ASSERT_TRUE( CORE::DeleteFile( nodePath ) );
            ASSERT_TRUE( system.ReadDirectoryChanges( watch, madeOrChanged, removed ) );
            ASSERT_TRUE( Contains( removed, "event90" ) );
            ASSERT_FALSE( Contains( madeOrChanged, "event90" ) );

            // nothing changed: an empty answer without waiting
            ASSERT_TRUE( system.ReadDirectoryChanges( watch, madeOrChanged, removed ) );
            ASSERT_TRUE( madeOrChanged.empty() && removed.empty() );

            system.StopWatching( watch );
            ASSERT_TRUE( CORE::DeleteDir( directory, true ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The event nodes of this system" )
        try
        {
            // the joysticks of the machine the test runs on; machines without one, or without access, find none
            CEvdevCallbackRecorder recorder;
            INPUT::EVDEV::CEvdevInputContext context( recorder.GetCallbacks() );
            INPUT::EVDEV::CEvdevGamepadManager manager( new INPUT::EVDEV::CEvdevSystem(), true );
            manager.AddContext( &context );
            manager.Start();
            manager.Update( &context );

            const UInt32 count = manager.GetDeviceCount();
            ASSERT_TRUE( count == recorder.GetGamepadAttachCount() + recorder.GetRawAttachCount() );
            for ( UInt32 i=0; i<count; ++i )
            {
                const INPUT::EVDEV::CEvdevDevice* device = manager.GetDeviceByIndex( i );
                INPUT::TGamepadDescriptorC descriptor;
                device->FillDescriptor( descriptor );
                ASSERT_TRUE( 32 == strlen( descriptor.mappingGuid ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV_TestApp: " << device->GetPath() << ": " << device->GetCapabilities().GetName() <<
                           ( device->IsGamepad() ? " (gamepad)" : " (raw joystick)" ) << " GUID " << device->GetGuid() );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV_TestApp: " << count << " gamepads and joysticks on this system" );
            manager.RemoveContext( &context );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The plugin as an input driver of the input controller" )
        try
        {
            INPUT::CInputController& controller = INPUT::CInputGlobal::Instance()->GetInputController();

            CORE::CString directory = CORE::RelativePath( "$CURWORKDIR$" );
            CORE::AppendToPath( directory, "inputdriverEVDEV_plugin_test" );
            CORE::DeleteDir( directory, true );
            ASSERT_TRUE( CORE::CreateDirs( directory ) );

            CORE::CValueList params;
            params.Set( "DevicePath", directory );
            params.Set( "HotPlug", "true" );

            CORE::CPluginMetaData pluginMetaData;
            pluginMetaData.SetPluginType( "GucefInputDriverPlugin" );
            pluginMetaData.SetFullModulePath( "$MODULEDIR$" );
            pluginMetaData.SetModuleFilename( "inputdriverEVDEV" );
            pluginMetaData.SetAltModuleFilename( "inputdriverEVDEV_d" );
            pluginMetaData.SetParams( params );
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginMetaData( pluginMetaData, "inputdriverEVDEV_testapp", true, true ) );

            INPUT::TInputDriverPtr driver = controller.GetDriverByName( "EVDEV" );
            ASSERT_TRUE( !driver.IsNULL() );
            if ( !driver.IsNULL() )
            {
                const UInt32 gamepadsBefore = controller.GetGamepadCount();
                CORE::CValueList contextParams;
                INPUT::CInputContext* context = controller.CreateContext( "EVDEV", contextParams );
                ASSERT_TRUE( GUCEF_NULL != context );
                CORE::CCoreGlobal::Instance()->GetPulseGenerator()->RequestImmediatePulse();
                ASSERT_TRUE( gamepadsBefore == controller.GetGamepadCount() );
                ASSERT_FALSE( driver->SetGamepadRumble( 0x7FFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f, 100 ) );
                if ( GUCEF_NULL != context )
                    controller.DestroyContext( context );
            }
            CORE::DeleteDir( directory, true );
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
PerformEvdevRealSystemTests( void )
{GUCEF_TRACE;

    GUCEF::PerformEvdevRealSystemTestsImp();
}

/*-------------------------------------------------------------------------*/
