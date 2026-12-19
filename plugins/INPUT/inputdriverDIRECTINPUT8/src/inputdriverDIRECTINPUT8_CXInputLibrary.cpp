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

#include <string.h>

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "inputdriverDIRECTINPUT8_CXInputLibrary.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/* the XInput libraries in the order they are tried: Windows 8 and later, the DirectX runtime, Windows Vista and 7 */
const char* const XInputModuleNames[] = { "xinput1_4.dll", "xinput1_3.dll", "xinput9_1_0.dll" };
const UInt32 XInputModuleNameCount = 3;

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CXInputLibrary::CXInputLibrary( void )
    : m_module( GUCEF_NULL )
    , m_moduleName()
    , m_getState( GUCEF_NULL )
    , m_setState( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CXInputLibrary::~CXInputLibrary()
{GUCEF_TRACE;

    Unload();
}

/*-------------------------------------------------------------------------*/

bool
CXInputLibrary::Load( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_module )
        return true;

    for ( UInt32 n=0; n<XInputModuleNameCount; ++n )
    {
        void* module = CORE::LoadModuleDynamicly( XInputModuleNames[ n ] );
        if ( GUCEF_NULL == module )
            continue;

        TXInputGetStateCall getState = (TXInputGetStateCall) CORE::GetFunctionAddress( module, "XInputGetState", 2*sizeof(UInt32) ).funcPtr;
        TXInputSetStateCall setState = (TXInputSetStateCall) CORE::GetFunctionAddress( module, "XInputSetState", 2*sizeof(UInt32) ).funcPtr;
        if ( GUCEF_NULL == getState )
        {
            CORE::UnloadModuleDynamicly( module );
            continue;
        }

        m_module = module;
        m_moduleName = XInputModuleNames[ n ];
        m_getState = getState;
        m_setState = setState;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: XInput through " << m_moduleName );
        return true;
    }

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: No XInput library found: XInput pads are read as DirectInput joysticks" );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CXInputLibrary::Unload( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_module )
        CORE::UnloadModuleDynamicly( m_module );
    m_module = GUCEF_NULL;
    m_moduleName.Clear();
    m_getState = GUCEF_NULL;
    m_setState = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CXInputLibrary::IsLoaded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_module;
}

/*-------------------------------------------------------------------------*/

const CString&
CXInputLibrary::GetModuleName( void ) const
{GUCEF_TRACE;

    return m_moduleName;
}

/*-------------------------------------------------------------------------*/

TXInputFunctions
CXInputLibrary::GetFunctions( void )
{GUCEF_TRACE;

    TXInputFunctions functions;
    memset( &functions, 0, sizeof( functions ) );
    if ( GUCEF_NULL != m_getState )
    {
        functions.userData = this;
        functions.getState = GetState;
        if ( GUCEF_NULL != m_setState )
            functions.setState = SetState;
    }
    return functions;
}

/*-------------------------------------------------------------------------*/

UInt32
CXInputLibrary::GetState( void* userData, UInt32 slot, TXInputStateLayout* state )
{GUCEF_TRACE;

    CXInputLibrary* library = static_cast< CXInputLibrary* >( userData );
    return library->m_getState( slot, state );
}

/*-------------------------------------------------------------------------*/

UInt32
CXInputLibrary::SetState( void* userData, UInt32 slot, UInt16 leftMotorSpeed, UInt16 rightMotorSpeed )
{GUCEF_TRACE;

    CXInputLibrary* library = static_cast< CXInputLibrary* >( userData );
    TXInputVibrationLayout vibration;
    vibration.leftMotorSpeed = leftMotorSpeed;
    vibration.rightMotorSpeed = rightMotorSpeed;
    return library->m_setState( slot, &vibration );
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
