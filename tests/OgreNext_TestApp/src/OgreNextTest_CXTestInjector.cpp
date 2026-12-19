/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "OgreNextTest_CXTestInjector.h"

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CXTestInjector::CXTestInjector( void )
    : m_display( GUCEF_NULL )
    , m_module( GUCEF_NULL )
    , m_fakeMotion( GUCEF_NULL )
    , m_fakeButton( GUCEF_NULL )
    , m_fakeKey( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CXTestInjector::~CXTestInjector()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

bool
CXTestInjector::Open( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_display )
        return true;

    m_module = GUCEF::CORE::LoadModuleDynamicly( GUCEF::CORE::CString( "libXtst.so.6" ) );
    if ( GUCEF_NULL == m_module )
    {
        GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "CXTestInjector: libXtst.so.6 is not installed" );
        return false;
    }

    GUCEF::CORE::TAnyPointer query = GUCEF::CORE::GetFunctionAddress( m_module, "XTestQueryExtension", 0 );
    GUCEF::CORE::TAnyPointer motion = GUCEF::CORE::GetFunctionAddress( m_module, "XTestFakeMotionEvent", 0 );
    GUCEF::CORE::TAnyPointer button = GUCEF::CORE::GetFunctionAddress( m_module, "XTestFakeButtonEvent", 0 );
    GUCEF::CORE::TAnyPointer key = GUCEF::CORE::GetFunctionAddress( m_module, "XTestFakeKeyEvent", 0 );
    if ( GUCEF_NULL == query.funcPtr || GUCEF_NULL == motion.funcPtr || GUCEF_NULL == button.funcPtr || GUCEF_NULL == key.funcPtr )
    {
        Close();
        return false;
    }
    m_fakeMotion = reinterpret_cast< TXTestFakeMotionEvent >( motion.funcPtr );
    m_fakeButton = reinterpret_cast< TXTestFakeButtonEvent >( button.funcPtr );
    m_fakeKey = reinterpret_cast< TXTestFakeKeyEvent >( key.funcPtr );

    m_display = ::XOpenDisplay( GUCEF_NULL );
    if ( GUCEF_NULL == m_display )
    {
        Close();
        return false;
    }
    int eventBase = 0, errorBase = 0, major = 0, minor = 0;
    if ( 0 == reinterpret_cast< TXTestQueryExtension >( query.funcPtr )( m_display, &eventBase, &errorBase, &major, &minor ) )
    {
        GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "CXTestInjector: the X server has no XTEST extension" );
        Close();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CXTestInjector::Close( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_display )
    {
        ::XCloseDisplay( m_display );
        m_display = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_module )
    {
        GUCEF::CORE::UnloadModuleDynamicly( m_module );
        m_module = GUCEF_NULL;
    }
    m_fakeMotion = GUCEF_NULL;
    m_fakeButton = GUCEF_NULL;
    m_fakeKey = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CXTestInjector::MovePointer( GUCEF::Int32 x, GUCEF::Int32 y )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_display )
        return false;
    return 0 != m_fakeMotion( m_display, -1, (int) x, (int) y, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CXTestInjector::Button( GUCEF::UInt32 button, bool pressed )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_display )
        return false;
    return 0 != m_fakeButton( m_display, (unsigned int) button, pressed ? 1 : 0, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CXTestInjector::Key( unsigned long keySym, bool pressed )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_display )
        return false;
    const KeyCode keyCode = ::XKeysymToKeycode( m_display, (KeySym) keySym );
    if ( 0 == keyCode )
        return false;
    return 0 != m_fakeKey( m_display, (unsigned int) keyCode, pressed ? 1 : 0, 0 );
}

/*-------------------------------------------------------------------------*/

void
CXTestInjector::Flush( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_display )
        ::XSync( m_display, False );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/
