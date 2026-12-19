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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "inputdriverDIRECTINPUT8_CDI8Driver.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDI8Driver::CDI8Driver( void )
    : m_directInput( GUCEF_NULL )
    , m_gamepads()
    , m_keyboardAndMouseEnabled( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDI8Driver::~CDI8Driver()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CDI8Driver::Init( HINSTANCE instance )
{GUCEF_TRACE;

    Shutdown();
    if ( GUCEF_NULL == instance )
        instance = ::GetModuleHandleA( GUCEF_NULL );

    void* directInput = GUCEF_NULL;
    const HRESULT result = ::DirectInput8Create( instance, DIRECTINPUT_VERSION, IID_IDirectInput8A, &directInput, GUCEF_NULL );
    if ( FAILED( result ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: DirectInput 8 is not available: error " << (UInt32) result );
        return false;
    }
    m_directInput = static_cast< IDirectInput8A* >( directInput );
    m_gamepads.Start( m_directInput );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDI8Driver::Shutdown( void )
{GUCEF_TRACE;

    m_gamepads.Stop();
    if ( GUCEF_NULL != m_directInput )
    {
        m_directInput->Release();
        m_directInput = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

IDirectInput8A*
CDI8Driver::GetDirectInput( void ) const
{GUCEF_TRACE;

    return m_directInput;
}

/*-------------------------------------------------------------------------*/

CDI8GamepadManager&
CDI8Driver::GetGamepadManager( void )
{GUCEF_TRACE;

    return m_gamepads;
}

/*-------------------------------------------------------------------------*/

void
CDI8Driver::SetKeyboardAndMouseEnabled( bool keyboardAndMouseEnabled )
{GUCEF_TRACE;

    m_keyboardAndMouseEnabled = keyboardAndMouseEnabled;
}

/*-------------------------------------------------------------------------*/

bool
CDI8Driver::IsKeyboardAndMouseEnabled( void ) const
{GUCEF_TRACE;

    return m_keyboardAndMouseEnabled;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DI8 */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
