/*
 * Copyright (C) Dinand Vanvelzen. 2002 - 2005.  All rights reserved.
 *
 * All source code herein is the property of Dinand Vanvelzen. You may not sell
 * or otherwise commercially exploit the source or things you created based on
 * the source.
 *
 * THE SOFTWARE IS PROVIDED "AS-IS" AND WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS, IMPLIED OR OTHERWISE, INCLUDING WITHOUT LIMITATION, ANY 
 * WARRANTY OF MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE.
 * IN NO EVENT SHALL DINAND VANVELZEN BE LIABLE FOR ANY SPECIAL, INCIDENTAL, 
 * INDIRECT OR CONSEQUENTIAL DAMAGES OF ANY KIND, OR ANY DAMAGES WHATSOEVER 
 * RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER OR NOT ADVISED OF 
 * THE POSSIBILITY OF DAMAGE, AND ON ANY THEORY OF LIABILITY, ARISING OUT 
 * OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE. 
 */

/*
 *      Input driver plugin module for DirectInput 8 and XInput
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

#ifndef GUCEF_INPUT_DI8_CDI8DRIVER_H
#include "inputdriverDIRECTINPUT8_CDI8Driver.h"
#define GUCEF_INPUT_DI8_CDI8DRIVER_H
#endif /* GUCEF_INPUT_DI8_CDI8DRIVER_H ? */

#ifndef GUCEF_INPUT_DI8_CDI8INPUTCONTEXT_H
#include "inputdriverDIRECTINPUT8_CDI8InputContext.h"
#define GUCEF_INPUT_DI8_CDI8INPUTCONTEXT_H
#endif /* GUCEF_INPUT_DI8_CDI8INPUTCONTEXT_H ? */

#include "DLLMainInputDriverDI8.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
namespace GUCEF {
namespace INPUT {
#endif /* __cplusplus */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const TVersion version = { 2, 0, 0, 0 };

#define DRIVER_NAME       "DirectInput8\0"
#define DRIVER_COPYRIGHT  "Copyright (C) 1998 - 2026.  Dinand Vanvelzen\0"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The value after a key in the arguments the input controller makes from the parameters ("-WINDOW", "0x1234") */
const char*
GetArgListItem( const int argc    ,
                const char** argv ,
                const char* key   )
{GUCEF_TRACE;

    for ( int i=0; i+1<argc; i+=2 )
    {
        if ( 0 == strcmp( argv[ i ], key ) )
            return argv[ i+1 ];
    }
    return GUCEF_NULL;
}

/*--------------------------------------------------------------------------*/

bool
GetArgListBool( const int argc, const char** argv, const char* key, bool defaultValue )
{GUCEF_TRACE;

    const char* value = GetArgListItem( argc, argv, key );
    return GUCEF_NULL != value ? CORE::StringToBool( value, defaultValue ) : defaultValue;
}

/*--------------------------------------------------------------------------*/

UInt32
GetArgListUInt32( const int argc, const char** argv, const char* key, UInt32 defaultValue )
{GUCEF_TRACE;

    const char* value = GetArgListItem( argc, argv, key );
    return GUCEF_NULL != value ? CORE::StringToUInt32( value, defaultValue ) : defaultValue;
}

/*--------------------------------------------------------------------------*/

/** A handle as the parameters give it: a decimal number or a pointer in hexadecimal */
void*
GetArgListHandle( const int argc, const char** argv, const char* key )
{GUCEF_TRACE;

    const char* value = GetArgListItem( argc, argv, key );
    if ( GUCEF_NULL == value || '\0' == value[ 0 ] )
        return GUCEF_NULL;

    const CORE::CString text( value );
    bool isDecimal = true;
    for ( UInt32 i=0; '\0' != value[ i ]; ++i )
    {
        if ( value[ i ] < '0' || value[ i ] > '9' )
        {
            isDecimal = false;
            break;
        }
    }
    if ( isDecimal )
        return (void*) (size_t) CORE::StringToUInt64( text, 0 );
    return CORE::StringToPointer( text );
}

/*--------------------------------------------------------------------------*/

/** Whether a "Devices" parameter asks for keyboard and mouse; the default when it is absent or unknown */
bool
GetArgListKeyboardAndMouse( const int argc, const char** argv, bool defaultValue )
{GUCEF_TRACE;

    const char* value = GetArgListItem( argc, argv, "-Devices" );
    if ( GUCEF_NULL == value )
        return defaultValue;
    const CORE::CString devices = CORE::CString( value ).Lowercase();
    if ( "all" == devices )
        return true;
    if ( "gamepads" == devices )
        return false;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: Unknown Devices value \"" << devices << "\": \"all\" or \"gamepads\"" );
    return defaultValue;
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

    DI8::CDI8Driver* driver = new DI8::CDI8Driver();
    driver->SetKeyboardAndMouseEnabled( GetArgListKeyboardAndMouse( argc, argv, true ) );

    DI8::CDI8GamepadManager& gamepads = driver->GetGamepadManager();
    gamepads.SetXInputEnabled( GetArgListBool( argc, argv, "-XInput", true ) );
    gamepads.SetJoysticksEnabled( GetArgListBool( argc, argv, "-Joysticks", true ) );
    gamepads.SetRescanInterval( GetArgListUInt32( argc, argv, "-RescanIntervalMs", DI8::CDI8GamepadManager::DefaultRescanIntervalInMilliseconds ) );

    CGamepadMappingDatabase& database = CInputGlobal::Instance()->GetInputController().GetGamepadMappingDatabase();
    const char* mappingFile = GetArgListItem( argc, argv, "-MappingFile" );
    if ( GUCEF_NULL != mappingFile && '\0' != mappingFile[ 0 ] )
    {
        UInt32 addedCount = 0;
        if ( database.LoadFromFile( mappingFile, &addedCount ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: " << addedCount << " gamepad mappings added from " << mappingFile );
        }
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: Cannot read the gamepad mappings of " << mappingFile );
        }
    }
    gamepads.SetMappingDatabase( &database );

    if ( !driver->Init( (HINSTANCE) GetArgListHandle( argc, argv, "-HINSTANCE" ) ) )
    {
        delete driver;
        return 0;
    }
    *plugdata = driver;
    return 1;
}

/*--------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_Shutdown( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    delete static_cast< DI8::CDI8Driver* >( plugdata );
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

    DI8::CDI8Driver* driver = static_cast< DI8::CDI8Driver* >( plugdata );
    DI8::CDI8InputContext* context = static_cast< DI8::CDI8InputContext* >( contextdata );
    if ( GUCEF_NULL == driver || GUCEF_NULL == context )
        return 0;

    context->Update();
    driver->GetGamepadManager().Update( context->GetCallbacks() );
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

    DI8::CDI8Driver* driver = static_cast< DI8::CDI8Driver* >( plugdata );
    if ( GUCEF_NULL == driver || GUCEF_NULL == contextdata || GUCEF_NULL == callbacks )
        return 0;

    DI8::CDI8InputContext* context = new DI8::CDI8InputContext( *callbacks );
    if ( GetArgListKeyboardAndMouse( argc, argv, driver->IsKeyboardAndMouseEnabled() ) )
    {
        HWND window = (HWND) GetArgListHandle( argc, argv, "-WINDOW" );
        if ( GUCEF_NULL == window )
            window = (HWND) GetArgListHandle( argc, argv, "-HWND" );
        if ( GUCEF_NULL == window )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: A context without a window reads gamepads only" );
        }
        else
        if ( !context->OpenKeyboardAndMouse( driver->GetDirectInput(), window ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: The context reads gamepads only: keyboard and mouse cannot be opened" );
        }
    }

    driver->GetGamepadManager().AddContext( context->GetCallbacks() );
    *contextdata = context;
    return 1;
}

/*--------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_DestroyContext( void* plugdata    ,
                                void* contextdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    DI8::CDI8Driver* driver = static_cast< DI8::CDI8Driver* >( plugdata );
    DI8::CDI8InputContext* context = static_cast< DI8::CDI8InputContext* >( contextdata );
    if ( GUCEF_NULL == context )
        return 0;
    if ( GUCEF_NULL != driver )
        driver->GetGamepadManager().RemoveContext( context->GetCallbacks() );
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

    DI8::CDI8Driver* driver = static_cast< DI8::CDI8Driver* >( plugdata );
    if ( GUCEF_NULL == driver )
        return 0;
    return driver->GetGamepadManager().SetRumble( deviceID, lowFrequency, highFrequency, durationInMs ) ? 1 : 0;
}

/*--------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_NotifyDeviceChange( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    DI8::CDI8Driver* driver = static_cast< DI8::CDI8Driver* >( plugdata );
    if ( GUCEF_NULL != driver )
        driver->GetGamepadManager().NotifyDeviceChange();
}

/*--------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_GetMousePos( void* plugdata    ,
                             void* contextdata ,
                             UInt32* xpos      ,
                             UInt32* ypos      ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    DI8::CDI8InputContext* context = static_cast< DI8::CDI8InputContext* >( contextdata );
    if ( GUCEF_NULL == context || GUCEF_NULL == xpos || GUCEF_NULL == ypos )
        return 0;
    *xpos = (UInt32) context->GetMouseX();
    *ypos = (UInt32) context->GetMouseY();
    return 1;
}

/*--------------------------------------------------------------------------*/

UInt8* GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_GetKeyBoardKeyStates( void* plugdata    ,
                                      void* contextdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    DI8::CDI8InputContext* context = static_cast< DI8::CDI8InputContext* >( contextdata );
    if ( GUCEF_NULL == context )
        return GUCEF_NULL;
    return const_cast< UInt8* >( context->GetKeyStates() );
}

/*--------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_GetMouseButtonPressedState( void* plugdata           ,
                                            void* contextdata        ,
                                            const UInt32 buttonindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    DI8::CDI8InputContext* context = static_cast< DI8::CDI8InputContext* >( contextdata );
    return GUCEF_NULL != context && context->IsMouseButtonDown( buttonindex ) ? 1 : 0;
}

/*--------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
INPUTDRIVERPLUG_GetKeyboardKeyPressedState( void* plugdata        ,
                                            void* contextdata     ,
                                            const UInt32 keyindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    DI8::CDI8InputContext* context = static_cast< DI8::CDI8InputContext* >( contextdata );
    return GUCEF_NULL != context && context->IsKeyDown( keyindex ) ? 1 : 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
}; /* namespace INPUT */
}; /* namespace GUCEF */
#endif /* __cplusplus */

/*-------------------------------------------------------------------------*/
