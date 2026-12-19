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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

#include "inputdriverDIRECTINPUT8_CDI8InputContext.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsDown( DWORD data )
{GUCEF_TRACE;

    return 0 != ( data & 0x80 );
}

/*-------------------------------------------------------------------------*/

void
SetBufferSize( IDirectInputDevice8A* device, DWORD size )
{GUCEF_TRACE;

    DIPROPDWORD property;
    property.diph.dwSize = sizeof( DIPROPDWORD );
    property.diph.dwHeaderSize = sizeof( DIPROPHEADER );
    property.diph.dwObj = 0;
    property.diph.dwHow = DIPH_DEVICE;
    property.dwData = size;
    device->SetProperty( DIPROP_BUFFERSIZE, &property.diph );
}

/*-------------------------------------------------------------------------*/

void
ReleaseDevice( IDirectInputDevice8A*& device )
{GUCEF_TRACE;

    if ( GUCEF_NULL != device )
    {
        device->Unacquire();
        device->Release();
        device = GUCEF_NULL;
    }
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDI8InputContext::CDI8InputContext( const TInputCallbacks& callbacks )
    : m_callbacks( callbacks )
    , m_directInput( GUCEF_NULL )
    , m_window( GUCEF_NULL )
    , m_keyboard( GUCEF_NULL )
    , m_mouse( GUCEF_NULL )
    , m_keyModifiers( 0 )
    , m_mouseX( 0 )
    , m_mouseY( 0 )
    , m_wheelPosition( 0 )
    , m_wheelRemainder( 0 )
{GUCEF_TRACE;

    memset( m_keyboardBuffer, 0, sizeof( m_keyboardBuffer ) );
    memset( m_mouseBuffer, 0, sizeof( m_mouseBuffer ) );
    memset( m_keyStates, 0, sizeof( m_keyStates ) );
    for ( UInt32 b=0; b<MouseButtonCount; ++b )
        m_mouseButtons[ b ] = false;
}

/*-------------------------------------------------------------------------*/

CDI8InputContext::~CDI8InputContext()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

bool
CDI8InputContext::OpenKeyboardAndMouse( IDirectInput8A* directInput, HWND window )
{GUCEF_TRACE;

    Close();
    if ( GUCEF_NULL == directInput || GUCEF_NULL == window )
        return false;
    m_directInput = directInput;
    m_window = window;

    if ( !OpenKeyboard() || !OpenMouse() )
    {
        Close();
        return false;
    }

    if ( GUCEF_NULL != m_callbacks.onKeyboardAttached )
        m_callbacks.onKeyboardAttached( m_callbacks.userData, KeyboardDeviceId );
    if ( GUCEF_NULL != m_callbacks.onMouseAttached )
        m_callbacks.onMouseAttached( m_callbacks.userData, MouseDeviceId );
    ResyncKeyboard();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDI8InputContext::OpenKeyboard( void )
{GUCEF_TRACE;

    HRESULT result = m_directInput->CreateDevice( GUID_SysKeyboard, &m_keyboard, GUCEF_NULL );
    if ( FAILED( result ) )
    {
        m_keyboard = GUCEF_NULL;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: The keyboard cannot be opened: error " << (UInt32) result );
        return false;
    }
    result = m_keyboard->SetDataFormat( &c_dfDIKeyboard );
    if ( SUCCEEDED( result ) )
        result = m_keyboard->SetCooperativeLevel( m_window, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE );
    if ( FAILED( result ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: The keyboard cannot be set up: error " << (UInt32) result );
        return false;
    }
    SetBufferSize( m_keyboard, KeyboardBufferSize );
    m_keyboard->Acquire();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDI8InputContext::OpenMouse( void )
{GUCEF_TRACE;

    HRESULT result = m_directInput->CreateDevice( GUID_SysMouse, &m_mouse, GUCEF_NULL );
    if ( FAILED( result ) )
    {
        m_mouse = GUCEF_NULL;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: The mouse cannot be opened: error " << (UInt32) result );
        return false;
    }
    result = m_mouse->SetDataFormat( &c_dfDIMouse2 );
    if ( SUCCEEDED( result ) )
        result = m_mouse->SetCooperativeLevel( m_window, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE );
    if ( FAILED( result ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: The mouse cannot be set up: error " << (UInt32) result );
        return false;
    }
    SetBufferSize( m_mouse, MouseBufferSize );
    m_mouse->Acquire();

    POINT position;
    if ( ::GetCursorPos( &position ) && ::ScreenToClient( m_window, &position ) )
    {
        m_mouseX = (Int32) position.x;
        m_mouseY = (Int32) position.y;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDI8InputContext::Close( void )
{GUCEF_TRACE;

    const bool hadDevices = HasKeyboardAndMouse();

    // keys and buttons that are down are released before the devices go
    for ( UInt32 k=0; k<KeyCount; ++k )
        if ( 0 != m_keyStates[ k ] )
            SetKey( k, false );
    for ( UInt32 b=0; b<MouseButtonCount; ++b )
    {
        if ( m_mouseButtons[ b ] )
        {
            m_mouseButtons[ b ] = false;
            m_callbacks.onMouseButtonUp( m_callbacks.userData, MouseDeviceId, b );
        }
    }

    ReleaseDevice( m_keyboard );
    ReleaseDevice( m_mouse );
    m_directInput = GUCEF_NULL;
    m_window = GUCEF_NULL;

    if ( hadDevices )
    {
        if ( GUCEF_NULL != m_callbacks.onKeyboardDetached )
            m_callbacks.onKeyboardDetached( m_callbacks.userData, KeyboardDeviceId );
        if ( GUCEF_NULL != m_callbacks.onMouseDetached )
            m_callbacks.onMouseDetached( m_callbacks.userData, MouseDeviceId );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDI8InputContext::HasKeyboardAndMouse( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_keyboard && GUCEF_NULL != m_mouse;
}

/*-------------------------------------------------------------------------*/

const TInputCallbacks*
CDI8InputContext::GetCallbacks( void ) const
{GUCEF_TRACE;

    return &m_callbacks;
}

/*-------------------------------------------------------------------------*/

void
CDI8InputContext::Update( void )
{GUCEF_TRACE;

    if ( !HasKeyboardAndMouse() )
        return;
    ReadKeyboard();
    ReadMouse();
}

/*-------------------------------------------------------------------------*/

void
CDI8InputContext::SetKey( UInt32 keyIndex, bool isDown )
{GUCEF_TRACE;

    if ( keyIndex >= KeyCount || ( 0 != m_keyStates[ keyIndex ] ) == isDown )
        return;
    m_keyStates[ keyIndex ] = isDown ? 1 : 0;
    UpdateModifiers();
    if ( isDown )
        m_callbacks.onKeyboardKeyDown( m_callbacks.userData, KeyboardDeviceId, (KeyCode) keyIndex, m_keyModifiers );
    else
        m_callbacks.onKeyboardKeyUp( m_callbacks.userData, KeyboardDeviceId, (KeyCode) keyIndex, m_keyModifiers );
}

/*-------------------------------------------------------------------------*/

void
CDI8InputContext::UpdateModifiers( void )
{GUCEF_TRACE;

    UInt32 modifiers = 0;
    if ( 0 != m_keyStates[ DIK_LSHIFT ] || 0 != m_keyStates[ DIK_RSHIFT ] )
        modifiers |= KEYMOD_SHIFT;
    if ( 0 != m_keyStates[ DIK_LCONTROL ] || 0 != m_keyStates[ DIK_RCONTROL ] )
        modifiers |= KEYMOD_CTRL;
    if ( 0 != m_keyStates[ DIK_LMENU ] || 0 != m_keyStates[ DIK_RMENU ] )
        modifiers |= KEYMOD_ALT;
    if ( 0 != m_keyStates[ DIK_LWIN ] || 0 != m_keyStates[ DIK_RWIN ] )
        modifiers |= KEYMOD_META;
    if ( 0 != ( ::GetKeyState( VK_CAPITAL ) & 0x0001 ) )
        modifiers |= KEYMOD_CAPSLOCK;
    if ( 0 != ( ::GetKeyState( VK_NUMLOCK ) & 0x0001 ) )
        modifiers |= KEYMOD_NUMLOCK;
    if ( 0 != ( ::GetKeyState( VK_SCROLL ) & 0x0001 ) )
        modifiers |= KEYMOD_SCROLLLOCK;
    m_keyModifiers = modifiers;
}

/*-------------------------------------------------------------------------*/

void
CDI8InputContext::ResyncKeyboard( void )
{GUCEF_TRACE;

    UInt8 states[ KeyCount ];
    if ( FAILED( m_keyboard->GetDeviceState( sizeof( states ), states ) ) )
        return;
    for ( UInt32 k=0; k<KeyCount; ++k )
        SetKey( k, IsDown( states[ k ] ) );
}

/*-------------------------------------------------------------------------*/

void
CDI8InputContext::ReadKeyboard( void )
{GUCEF_TRACE;

    DWORD count = KeyboardBufferSize;
    HRESULT result = m_keyboard->GetDeviceData( sizeof( DIDEVICEOBJECTDATA ), m_keyboardBuffer, &count, 0 );
    if ( DIERR_INPUTLOST == result || DIERR_NOTACQUIRED == result )
    {
        // the window lost and got back the focus: keys may have changed meanwhile
        if ( FAILED( m_keyboard->Acquire() ) )
            return;
        ResyncKeyboard();
        count = KeyboardBufferSize;
        result = m_keyboard->GetDeviceData( sizeof( DIDEVICEOBJECTDATA ), m_keyboardBuffer, &count, 0 );
    }
    if ( FAILED( result ) )
        return;

    for ( DWORD i=0; i<count; ++i )
        SetKey( (UInt32) m_keyboardBuffer[ i ].dwOfs, IsDown( m_keyboardBuffer[ i ].dwData ) );

    // events were lost: the state of the keys tells what they missed
    if ( DI_BUFFEROVERFLOW == result )
        ResyncKeyboard();
}

/*-------------------------------------------------------------------------*/

void
CDI8InputContext::ReportMouseMove( Int32 deltaX, Int32 deltaY )
{GUCEF_TRACE;

    POINT position;
    if ( ::GetCursorPos( &position ) && ::ScreenToClient( m_window, &position ) )
    {
        m_mouseX = (Int32) position.x;
        m_mouseY = (Int32) position.y;
    }
    else
    {
        m_mouseX += deltaX;
        m_mouseY += deltaY;
    }
    m_callbacks.onMouseMove( m_callbacks.userData, MouseDeviceId, m_mouseX, m_mouseY, deltaX, deltaY );
}

/*-------------------------------------------------------------------------*/

void
CDI8InputContext::ReadMouse( void )
{GUCEF_TRACE;

    DWORD count = MouseBufferSize;
    HRESULT result = m_mouse->GetDeviceData( sizeof( DIDEVICEOBJECTDATA ), m_mouseBuffer, &count, 0 );
    if ( DIERR_INPUTLOST == result || DIERR_NOTACQUIRED == result )
    {
        if ( FAILED( m_mouse->Acquire() ) )
            return;
        count = MouseBufferSize;
        result = m_mouse->GetDeviceData( sizeof( DIDEVICEOBJECTDATA ), m_mouseBuffer, &count, 0 );
    }
    if ( FAILED( result ) )
        return;

    // the moves of one sequence of events are reported as one move
    Int32 deltaX = 0;
    Int32 deltaY = 0;
    for ( DWORD i=0; i<count; ++i )
    {
        const DIDEVICEOBJECTDATA& event = m_mouseBuffer[ i ];
        if ( DIMOFS_X == event.dwOfs )
        {
            deltaX += (Int32) event.dwData;
        }
        else
        if ( DIMOFS_Y == event.dwOfs )
        {
            deltaY += (Int32) event.dwData;
        }
        else
        if ( DIMOFS_Z == event.dwOfs )
        {
            // the wheel moves in steps of WHEEL_DELTA (120); fine wheels send parts of a step
            m_wheelRemainder += (Int32) event.dwData;
            const Int32 notches = m_wheelRemainder / WHEEL_DELTA;
            if ( 0 != notches )
            {
                m_wheelRemainder -= notches * WHEEL_DELTA;
                m_wheelPosition += notches;
                m_callbacks.onMouseVarChanged( m_callbacks.userData, MouseDeviceId, 0, m_wheelPosition, notches );
            }
        }
        else
        if ( event.dwOfs >= DIMOFS_BUTTON0 && event.dwOfs <= DIMOFS_BUTTON7 )
        {
            if ( 0 != deltaX || 0 != deltaY )
            {
                ReportMouseMove( deltaX, deltaY );
                deltaX = 0;
                deltaY = 0;
            }
            const UInt32 button = (UInt32) ( event.dwOfs - DIMOFS_BUTTON0 );
            const bool isDown = IsDown( event.dwData );
            if ( m_mouseButtons[ button ] == isDown )
                continue;
            m_mouseButtons[ button ] = isDown;
            if ( isDown )
                m_callbacks.onMouseButtonDown( m_callbacks.userData, MouseDeviceId, button );
            else
                m_callbacks.onMouseButtonUp( m_callbacks.userData, MouseDeviceId, button );
        }
    }
    if ( 0 != deltaX || 0 != deltaY )
        ReportMouseMove( deltaX, deltaY );
}

/*-------------------------------------------------------------------------*/

const UInt8*
CDI8InputContext::GetKeyStates( void ) const
{GUCEF_TRACE;

    return m_keyStates;
}

/*-------------------------------------------------------------------------*/

bool
CDI8InputContext::IsKeyDown( UInt32 keyIndex ) const
{GUCEF_TRACE;

    return keyIndex < KeyCount && 0 != m_keyStates[ keyIndex ];
}

/*-------------------------------------------------------------------------*/

bool
CDI8InputContext::IsMouseButtonDown( UInt32 buttonIndex ) const
{GUCEF_TRACE;

    return buttonIndex < MouseButtonCount && m_mouseButtons[ buttonIndex ];
}

/*-------------------------------------------------------------------------*/

Int32
CDI8InputContext::GetMouseX( void ) const
{GUCEF_TRACE;

    return m_mouseX;
}

/*-------------------------------------------------------------------------*/

Int32
CDI8InputContext::GetMouseY( void ) const
{GUCEF_TRACE;

    return m_mouseY;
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
