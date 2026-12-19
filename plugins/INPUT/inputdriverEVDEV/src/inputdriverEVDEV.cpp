/*
 *  inputdriverEVDEV: GUCEF input driver for gamepads and joysticks through the event devices of Linux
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#include "CInputController.h"
#define GUCEF_INPUT_CINPUTCONTROLLER_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */

#ifndef GUCEF_INPUT_EVDEV_CEVDEVSYSTEM_H
#include "inputdriverEVDEV_CEvdevSystem.h"
#define GUCEF_INPUT_EVDEV_CEVDEVSYSTEM_H
#endif /* GUCEF_INPUT_EVDEV_CEVDEVSYSTEM_H ? */

#ifndef GUCEF_INPUT_EVDEV_CEVDEVGAMEPADMANAGER_H
#include "inputdriverEVDEV_CEvdevGamepadManager.h"
#define GUCEF_INPUT_EVDEV_CEVDEVGAMEPADMANAGER_H
#endif /* GUCEF_INPUT_EVDEV_CEVDEVGAMEPADMANAGER_H ? */

#include "inputdriverEVDEV.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
namespace GUCEF {
namespace INPUT {
namespace EVDEV {
#endif /* __cplusplus */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const TVersion version = { 1, 0, 0, 0 };

#define DRIVER_NAME       "EVDEV\0"
#define DRIVER_COPYRIGHT  "Copyright (C) 1998 - 2026.  Dinand Vanvelzen. License: Apache 2.0.\0"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The value after a key in the arguments the input controller makes from the parameters ("-DevicePath", "/dev/input") */
const char*
GetArgListItem( const int argc    ,
                const char** argv ,
                const char* key   )
{GUCEF_TRACE;

    for ( int i=0; i<argc-1; ++i )
        if ( 0 == strcmp( argv[ i ], key ) )
            return argv[ i+1 ];
    return GUCEF_NULL;
}

/*--------------------------------------------------------------------------*/

bool
GetArgListBool( const int argc, const char** argv, const char* key, const bool defaultValue )
{GUCEF_TRACE;

    const char* value = GetArgListItem( argc, argv, key );
    return GUCEF_NULL != value ? CORE::StringToBool( value, defaultValue ) : defaultValue;
}

} /* anonymous namespace */

/*--------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_Init( void** plugdata   ,
                      const int argc    ,
                      const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    if ( GUCEF_NULL == plugdata )
        return 0;

    CEvdevSystem* system = new CEvdevSystem();
    CEvdevGamepadManager* manager = new CEvdevGamepadManager( system, true );

    const char* devicePath = GetArgListItem( argc, argv, "-DevicePath" );
    if ( GUCEF_NULL != devicePath && '\0' != devicePath[ 0 ] )
        manager->SetDevicePath( devicePath );
    manager->SetHotPlugEnabled( GetArgListBool( argc, argv, "-HotPlug", true ) );

    manager->GetFilter().LoadFromEnvironment( *system );
    manager->GetFilter().SetEnabled( GetArgListBool( argc, argv, "-UseDeviceIgnoreLists", true ) );

    CGamepadMappingDatabase& database = CInputGlobal::Instance()->GetInputController().GetGamepadMappingDatabase();
    const char* mappingFile = GetArgListItem( argc, argv, "-MappingFile" );
    if ( GUCEF_NULL != mappingFile && '\0' != mappingFile[ 0 ] )
    {
        UInt32 addedCount = 0;
        if ( database.LoadFromFile( mappingFile, &addedCount ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: " << addedCount << " gamepad mappings added from " << mappingFile );
        }
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: Cannot read the gamepad mappings of " << mappingFile );
        }
    }
    manager->SetMappingDatabase( &database );

    manager->Start();
    *plugdata = manager;
    return 1;
}

/*--------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_Shutdown( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    delete static_cast< CEvdevGamepadManager* >( plugdata );
    return 1;
}

/*--------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_Name( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return DRIVER_NAME;
}

/*--------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_Copyright( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return DRIVER_COPYRIGHT;
}

/*--------------------------------------------------------------------------*/

const TVersion* GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_Version( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return &version;
}

/*--------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_Update( void* plugdata    ,
                        void* contextdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CEvdevGamepadManager* manager = static_cast< CEvdevGamepadManager* >( plugdata );
    if ( GUCEF_NULL == manager )
        return 0;
    manager->Update( static_cast< CEvdevInputContext* >( contextdata ) );
    return 1;
}

/*--------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_CreateContext( void* plugdata                   ,
                               void** contextdata               ,
                               int argc                         ,
                               const char** argv                ,
                               const TInputCallbacks* callbacks ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CEvdevGamepadManager* manager = static_cast< CEvdevGamepadManager* >( plugdata );
    if ( GUCEF_NULL == manager || GUCEF_NULL == contextdata || GUCEF_NULL == callbacks )
        return 0;

    CEvdevInputContext* context = new CEvdevInputContext( *callbacks );
    manager->AddContext( context );
    *contextdata = context;
    return 1;
}

/*--------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_DestroyContext( void* plugdata    ,
                                void* contextdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CEvdevGamepadManager* manager = static_cast< CEvdevGamepadManager* >( plugdata );
    CEvdevInputContext* context = static_cast< CEvdevInputContext* >( contextdata );
    if ( GUCEF_NULL != manager )
        manager->RemoveContext( context );
    delete context;
    return 1;
}

/*--------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_SetGamepadRumble( void* plugdata                ,
                                  Int32 deviceID                ,
                                  Float32 lowFrequency          ,
                                  Float32 highFrequency         ,
                                  Float32 leftTrigger           ,
                                  Float32 rightTrigger          ,
                                  UInt32 durationInMs           ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CEvdevGamepadManager* manager = static_cast< CEvdevGamepadManager* >( plugdata );
    if ( GUCEF_NULL == manager )
        return 0;
    return manager->SetRumble( deviceID, lowFrequency, highFrequency, durationInMs ) ? 1 : 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
}; /* namespace EVDEV */
}; /* namespace INPUT */
}; /* namespace GUCEF */
#endif /* __cplusplus */

/*-------------------------------------------------------------------------*/
