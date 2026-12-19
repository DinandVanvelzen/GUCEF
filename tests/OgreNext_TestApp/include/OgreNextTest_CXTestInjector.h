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


#ifndef GUCEF_OGRENEXT_TESTAPP_CXTESTINJECTOR_H
#define GUCEF_OGRENEXT_TESTAPP_CXTESTINJECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

#include <X11/Xlib.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  Makes pointer and key events on an X server the way a user does, through the XTEST extension: the X server sends them
 *  to the window under the pointer like events of real devices. The XTEST client library is loaded when the class opens,
 *  so a machine without it only fails Open().
 */
class CXTestInjector
{
    public:

    CXTestInjector( void );

    ~CXTestInjector();

    /** Connects to the X server and loads the XTEST library. False when either is not there or the server has no XTEST extension */
    bool Open( void );

    void Close( void );

    /** Moves the pointer to a place of the root window of the screen */
    bool MovePointer( GUCEF::Int32 x, GUCEF::Int32 y );

    /** Presses or releases a pointer button, 1 is the first */
    bool Button( GUCEF::UInt32 button, bool pressed );

    /** Presses or releases the key that makes the key symbol (XK_a and so on) */
    bool Key( unsigned long keySym, bool pressed );

    /** Sends the events to the server and waits until it handled them */
    void Flush( void );

    private:

    CXTestInjector( const CXTestInjector& src );
    CXTestInjector& operator=( const CXTestInjector& src );

    typedef int ( *TXTestFakeMotionEvent )( ::Display*, int, int, int, unsigned long );
    typedef int ( *TXTestFakeButtonEvent )( ::Display*, unsigned int, int, unsigned long );
    typedef int ( *TXTestFakeKeyEvent )( ::Display*, unsigned int, int, unsigned long );
    typedef int ( *TXTestQueryExtension )( ::Display*, int*, int*, int*, int* );

    private:

    ::Display* m_display;
    void* m_module;
    TXTestFakeMotionEvent m_fakeMotion;
    TXTestFakeButtonEvent m_fakeButton;
    TXTestFakeKeyEvent m_fakeKey;
};

}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CXTESTINJECTOR_H ? */
