/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefINPUT_CInputControlPath.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct SKeyName
{
    KeyCode keyCode;
    const char* name;
};

/** The first entry of a name is the one that name converts back to */
const SKeyName g_keyNames[] =
{
    { KEYCODE_ESCAPE, "escape" }, { KEYCODE_1, "1" }, { KEYCODE_2, "2" }, { KEYCODE_3, "3" }, { KEYCODE_4, "4" },
    { KEYCODE_5, "5" }, { KEYCODE_6, "6" }, { KEYCODE_7, "7" }, { KEYCODE_8, "8" }, { KEYCODE_9, "9" }, { KEYCODE_0, "0" },
    { KEYCODE_MINUS, "minus" }, { KEYCODE_EQUALS, "equals" }, { KEYCODE_BACK, "backspace" }, { KEYCODE_TAB, "tab" },
    { KEYCODE_Q, "q" }, { KEYCODE_W, "w" }, { KEYCODE_E, "e" }, { KEYCODE_R, "r" }, { KEYCODE_T, "t" }, { KEYCODE_Y, "y" },
    { KEYCODE_U, "u" }, { KEYCODE_I, "i" }, { KEYCODE_O, "o" }, { KEYCODE_P, "p" },
    { KEYCODE_LBRACKET, "leftBracket" }, { KEYCODE_RBRACKET, "rightBracket" }, { KEYCODE_RETURN, "enter" },
    { KEYCODE_LCONTROL, "leftCtrl" }, { KEYCODE_A, "a" }, { KEYCODE_S, "s" }, { KEYCODE_D, "d" }, { KEYCODE_F, "f" },
    { KEYCODE_G, "g" }, { KEYCODE_H, "h" }, { KEYCODE_J, "j" }, { KEYCODE_K, "k" }, { KEYCODE_L, "l" },
    { KEYCODE_SEMICOLON, "semicolon" }, { KEYCODE_APOSTROPHE, "quote" }, { KEYCODE_GRAVE, "backquote" },
    { KEYCODE_LSHIFT, "leftShift" }, { KEYCODE_BACKSLASH, "backslash" },
    { KEYCODE_Z, "z" }, { KEYCODE_X, "x" }, { KEYCODE_C, "c" }, { KEYCODE_V, "v" }, { KEYCODE_B, "b" }, { KEYCODE_N, "n" }, { KEYCODE_M, "m" },
    { KEYCODE_COMMA, "comma" }, { KEYCODE_PERIOD, "period" }, { KEYCODE_SLASH, "slash" }, { KEYCODE_RSHIFT, "rightShift" },
    { KEYCODE_MULTIPLY, "numpadMultiply" }, { KEYCODE_LMENU, "leftAlt" }, { KEYCODE_SPACE, "space" }, { KEYCODE_CAPITAL, "capsLock" },
    { KEYCODE_F1, "f1" }, { KEYCODE_F2, "f2" }, { KEYCODE_F3, "f3" }, { KEYCODE_F4, "f4" }, { KEYCODE_F5, "f5" },
    { KEYCODE_F6, "f6" }, { KEYCODE_F7, "f7" }, { KEYCODE_F8, "f8" }, { KEYCODE_F9, "f9" }, { KEYCODE_F10, "f10" },
    { KEYCODE_F11, "f11" }, { KEYCODE_F12, "f12" }, { KEYCODE_F13, "f13" }, { KEYCODE_F14, "f14" }, { KEYCODE_F15, "f15" },
    { KEYCODE_NUMLOCK, "numLock" }, { KEYCODE_SCROLL, "scrollLock" },
    { KEYCODE_NUMPAD0, "numpad0" }, { KEYCODE_NUMPAD1, "numpad1" }, { KEYCODE_NUMPAD2, "numpad2" }, { KEYCODE_NUMPAD3, "numpad3" },
    { KEYCODE_NUMPAD4, "numpad4" }, { KEYCODE_NUMPAD5, "numpad5" }, { KEYCODE_NUMPAD6, "numpad6" }, { KEYCODE_NUMPAD7, "numpad7" },
    { KEYCODE_NUMPAD8, "numpad8" }, { KEYCODE_NUMPAD9, "numpad9" },
    { KEYCODE_SUBTRACT, "numpadMinus" }, { KEYCODE_ADD, "numpadPlus" }, { KEYCODE_DECIMAL, "numpadPeriod" },
    { KEYCODE_NUMPADEQUALS, "numpadEquals" }, { KEYCODE_NUMPADENTER, "numpadEnter" }, { KEYCODE_DIVIDE, "numpadDivide" },
    { KEYCODE_RCONTROL, "rightCtrl" }, { KEYCODE_SYSRQ, "printScreen" }, { KEYCODE_RMENU, "rightAlt" }, { KEYCODE_PAUSE, "pause" },
    { KEYCODE_HOME, "home" }, { KEYCODE_UP, "upArrow" }, { KEYCODE_PGUP, "pageUp" }, { KEYCODE_LEFT, "leftArrow" },
    { KEYCODE_RIGHT, "rightArrow" }, { KEYCODE_END, "end" }, { KEYCODE_DOWN, "downArrow" }, { KEYCODE_PGDOWN, "pageDown" },
    { KEYCODE_INSERT, "insert" }, { KEYCODE_DELETE, "delete" },
    { KEYCODE_LWIN, "leftMeta" }, { KEYCODE_LEFTWINKEY, "leftMeta" }, { KEYCODE_RWIN, "rightMeta" }, { KEYCODE_RIGHTWINKEY, "rightMeta" },
    { KEYCODE_APPS, "contextMenu" }
};

const UInt32 g_keyNameCount = sizeof( g_keyNames ) / sizeof( SKeyName );

/** Control names with one spelling, matched without regard to case; unknown segments keep their spelling */
const char* const g_knownNames[] =
{
    /* mouse and touch */
    "leftButton", "rightButton", "middleButton", "forwardButton", "backButton", "scroll", "delta", "position", "press",
    /* gamepad */
    "buttonSouth", "buttonEast", "buttonWest", "buttonNorth", "leftShoulder", "rightShoulder", "leftStickPress", "rightStickPress",
    "select", "start", "leftTrigger", "rightTrigger", "leftStick", "rightStick", "dpad",
    /* components */
    "x", "y", "z", "up", "down", "left", "right",
    /* xr */
    "trigger", "grip", "thumbstick", "trackpad", "joystick", "primaryButton", "secondaryButton", "menu", "devicePosition",
    /* sensors */
    "accelerometer", "gravity", "gyroscope", "acceleration", "angularVelocity"
};

const UInt32 g_knownNameCount = sizeof( g_knownNames ) / sizeof( const char* );

const char* const g_devices[] = { "keyboard", "mouse", "gamepad", "touch", "xr", "sensor" };

const UInt32 g_deviceCount = sizeof( g_devices ) / sizeof( const char* );

struct SAlias
{
    const char* alias;      /**< lower case */
    const char* canonical;
};

const SAlias g_aliases[] =
{
    { "mouse/left", "mouse/leftButton" }, { "mouse/right", "mouse/rightButton" }, { "mouse/middle", "mouse/middleButton" },
    { "mouse/forward", "mouse/forwardButton" }, { "mouse/back", "mouse/backButton" },
    { "mouse/x", "mouse/delta/x" }, { "mouse/y", "mouse/delta/y" }, { "mouse/wheel", "mouse/scroll/y" },
    { "gamepad/a", "gamepad/buttonSouth" }, { "gamepad/b", "gamepad/buttonEast" },
    { "gamepad/x", "gamepad/buttonWest" }, { "gamepad/y", "gamepad/buttonNorth" },
    { "gamepad/back", "gamepad/select" }, { "keyboard/return", "keyboard/enter" }
};

const UInt32 g_aliasCount = sizeof( g_aliases ) / sizeof( SAlias );

/*-------------------------------------------------------------------------*/

bool
EqualsNoCase( const CString& text, const char* other )
{GUCEF_TRACE;

    #ifdef GUCEF_MSWIN_BUILD
    return 0 == _stricmp( text.C_String(), other );
    #else
    return 0 == strcasecmp( text.C_String(), other );
    #endif
}

/*-------------------------------------------------------------------------*/

/** The spelling of a name of the vocabulary, the input itself when it is not one */
CString
CanonicalSegment( const CString& segment )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<g_knownNameCount; ++i )
        if ( EqualsNoCase( segment, g_knownNames[ i ] ) )
            return g_knownNames[ i ];
    return segment;
}

/*-------------------------------------------------------------------------*/

bool
IsKeyboardName( const CString& name )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<g_keyNameCount; ++i )
        if ( EqualsNoCase( name, g_keyNames[ i ].name ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The dimensions of the control a path ends in, from the name of its last segment */
UInt32
DimensionsOfControlName( const CString& name )
{GUCEF_TRACE;

    static const char* const twoDimensional[] = { "delta", "position", "scroll", "leftStick", "rightStick", "dpad", "thumbstick", "trackpad", "joystick", "stick" };
    static const char* const threeDimensional[] = { "accelerometer", "gravity", "gyroscope", "acceleration", "angularVelocity", "devicePosition" };

    for ( UInt32 i=0; i<sizeof( twoDimensional ) / sizeof( const char* ); ++i )
        if ( EqualsNoCase( name, twoDimensional[ i ] ) )
            return 2;
    for ( UInt32 i=0; i<sizeof( threeDimensional ) / sizeof( const char* ); ++i )
        if ( EqualsNoCase( name, threeDimensional[ i ] ) )
            return 3;
    return 1;
}

/*-------------------------------------------------------------------------*/

TInputControlComponent
ComponentOfName( const CString& name )
{GUCEF_TRACE;

    if ( name == "x" ) return INPUTCONTROLCOMPONENT_X;
    if ( name == "y" ) return INPUTCONTROLCOMPONENT_Y;
    if ( name == "z" ) return INPUTCONTROLCOMPONENT_Z;
    if ( name == "up" ) return INPUTCONTROLCOMPONENT_UP;
    if ( name == "down" ) return INPUTCONTROLCOMPONENT_DOWN;
    if ( name == "left" ) return INPUTCONTROLCOMPONENT_LEFT;
    if ( name == "right" ) return INPUTCONTROLCOMPONENT_RIGHT;
    return INPUTCONTROLCOMPONENT_NONE;
}

/*-------------------------------------------------------------------------*/

CString
JoinSegments( const CString::StringVector& segments, const UInt32 count )
{GUCEF_TRACE;

    CString joined;
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( i > 0 )
            joined += '/';
        joined += segments[ i ];
    }
    return joined;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputControlPath::CInputControlPath( void )
    : m_path()
    , m_device()
    , m_control()
    , m_basePath()
    , m_dimension( 1 )
    , m_baseDimension( 1 )
    , m_isDelta( false )
    , m_isKnown( false )
    , m_isValid( false )
    , m_component( INPUTCONTROLCOMPONENT_NONE )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputControlPath::CInputControlPath( const CString& path )
    : m_path()
    , m_device()
    , m_control()
    , m_basePath()
    , m_dimension( 1 )
    , m_baseDimension( 1 )
    , m_isDelta( false )
    , m_isKnown( false )
    , m_isValid( false )
    , m_component( INPUTCONTROLCOMPONENT_NONE )
{GUCEF_TRACE;

    Parse( path );
}

/*-------------------------------------------------------------------------*/

void
CInputControlPath::Reset( void )
{GUCEF_TRACE;

    m_path.Clear();
    m_device.Clear();
    m_control.Clear();
    m_basePath.Clear();
    m_dimension = 1;
    m_baseDimension = 1;
    m_isDelta = false;
    m_isKnown = false;
    m_isValid = false;
    m_component = INPUTCONTROLCOMPONENT_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CInputControlPath::Parse( const CString& path )
{GUCEF_TRACE;

    Reset();

    CString::StringVector segments = path.ParseElements( '/', false );
    if ( segments.size() < 2 )
        return false;

    // known names have one spelling, the device name is always lower case
    segments[ 0 ] = segments[ 0 ].Lowercase();
    for ( size_t i=1; i<segments.size(); ++i )
        segments[ i ] = CanonicalSegment( segments[ i ] );
    if ( "keyboard" == segments[ 0 ] && 2 == segments.size() )
    {
        // key names of the vocabulary are matched without regard to case as well
        for ( UInt32 k=0; k<g_keyNameCount; ++k )
            if ( EqualsNoCase( segments[ 1 ], g_keyNames[ k ].name ) )
            {
                segments[ 1 ] = g_keyNames[ k ].name;
                break;
            }
    }

    CString full = JoinSegments( segments, (UInt32) segments.size() );
    const CString lowered = full.Lowercase();
    for ( UInt32 i=0; i<g_aliasCount; ++i )
        if ( lowered == g_aliases[ i ].alias )
        {
            full = g_aliases[ i ].canonical;
            segments = full.ParseElements( '/', false );
            break;
        }

    m_path = full;
    m_device = segments[ 0 ];
    m_control = JoinSegments( CString::StringVector( segments.begin() + 1, segments.end() ), (UInt32) segments.size() - 1 );

    // a trailing component name addresses a part of a multi dimensional control
    const CString& last = segments[ segments.size() - 1 ];
    const TInputControlComponent component = ComponentOfName( last );
    const UInt32 baseDimensionsOfParent = segments.size() > 2 ? DimensionsOfControlName( segments[ segments.size() - 2 ] ) : 1;
    UInt32 requiredDimensions = 2;
    if ( INPUTCONTROLCOMPONENT_Z == component )
        requiredDimensions = 3;
    if ( INPUTCONTROLCOMPONENT_NONE != component && segments.size() > 2 && baseDimensionsOfParent >= requiredDimensions )
    {
        m_component = component;
        m_baseDimension = baseDimensionsOfParent;
        m_dimension = 1;
        m_basePath = JoinSegments( segments, (UInt32) segments.size() - 1 );
        m_isDelta = EqualsNoCase( segments[ segments.size() - 2 ], "delta" ) || EqualsNoCase( segments[ segments.size() - 2 ], "scroll" );
    }
    else
    {
        m_baseDimension = DimensionsOfControlName( last );
        m_dimension = m_baseDimension;
        m_basePath = m_path;
        m_isDelta = EqualsNoCase( last, "delta" ) || EqualsNoCase( last, "scroll" );
    }

    bool known = false;
    for ( UInt32 i=0; i<g_deviceCount && !known; ++i )
        known = ( segments[ 0 ] == g_devices[ i ] );
    if ( known )
    {
        if ( "keyboard" == segments[ 0 ] )
            known = IsKeyboardName( last );
        else
        {
            known = false;
            for ( size_t i=1; i<segments.size() && !known; ++i )
                for ( UInt32 n=0; n<g_knownNameCount && !known; ++n )
                    known = ( segments[ i ] == g_knownNames[ n ] );
        }
    }
    m_isKnown = known;
    m_isValid = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputControlPath::IsValid( void ) const
{GUCEF_TRACE;

    return m_isValid;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputControlPath::GetPath( void ) const
{GUCEF_TRACE;

    return m_path;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputControlPath::GetDevice( void ) const
{GUCEF_TRACE;

    return m_device;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputControlPath::GetControl( void ) const
{GUCEF_TRACE;

    return m_control;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputControlPath::GetValueDimension( void ) const
{GUCEF_TRACE;

    return m_dimension;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputControlPath::GetBaseValueDimension( void ) const
{GUCEF_TRACE;

    return m_baseDimension;
}

/*-------------------------------------------------------------------------*/

bool
CInputControlPath::IsDeltaControl( void ) const
{GUCEF_TRACE;

    return m_isDelta;
}

/*-------------------------------------------------------------------------*/

TInputControlComponent
CInputControlPath::GetComponent( void ) const
{GUCEF_TRACE;

    return m_component;
}

/*-------------------------------------------------------------------------*/

bool
CInputControlPath::IsComponent( void ) const
{GUCEF_TRACE;

    return INPUTCONTROLCOMPONENT_NONE != m_component;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputControlPath::GetBasePathText( void ) const
{GUCEF_TRACE;

    return m_basePath;
}

/*-------------------------------------------------------------------------*/

CInputControlPath
CInputControlPath::GetBasePath( void ) const
{GUCEF_TRACE;

    if ( !IsComponent() )
        return *this;
    return CInputControlPath( m_basePath );
}

/*-------------------------------------------------------------------------*/

bool
CInputControlPath::IsKnownControl( void ) const
{GUCEF_TRACE;

    return m_isKnown;
}

/*-------------------------------------------------------------------------*/

bool
CInputControlPath::operator==( const CInputControlPath& other ) const
{GUCEF_TRACE;

    return m_path == other.m_path;
}

/*-------------------------------------------------------------------------*/

bool
CInputControlPath::operator!=( const CInputControlPath& other ) const
{GUCEF_TRACE;

    return m_path != other.m_path;
}

/*-------------------------------------------------------------------------*/

bool
CInputControlPath::operator<( const CInputControlPath& other ) const
{GUCEF_TRACE;

    return m_path < other.m_path;
}

/*-------------------------------------------------------------------------*/

bool
CInputControlPath::FromKeyCode( const KeyCode keyCode, CInputControlPath& path )
{GUCEF_TRACE;

    if ( KEYCODE_UNASSIGNED == keyCode || keyCode >= KEYCODE_MAX )
        return false;

    for ( UInt32 i=0; i<g_keyNameCount; ++i )
        if ( g_keyNames[ i ].keyCode == keyCode )
            return path.Parse( CString( "keyboard/" ) + g_keyNames[ i ].name );

    // keys without a name in the vocabulary keep the name of the key code
    const CString name = KeyCodeToString( keyCode ).Lowercase();
    if ( name.IsNULLOrEmpty() || name == "unassigned" )
        return false;
    return path.Parse( CString( "keyboard/" ) + name );
}

/*-------------------------------------------------------------------------*/

bool
CInputControlPath::ToKeyCode( KeyCode& keyCode ) const
{GUCEF_TRACE;

    if ( !m_isValid || m_device != "keyboard" || m_control.IsNULLOrEmpty() )
        return false;

    for ( UInt32 i=0; i<g_keyNameCount; ++i )
        if ( m_control == g_keyNames[ i ].name )
        {
            keyCode = g_keyNames[ i ].keyCode;
            return true;
        }

    for ( UInt32 code=KEYCODE_UNASSIGNED+1; code<KEYCODE_MAX; ++code )
    {
        const CString name = KeyCodeToString( (KeyCode) code );
        if ( !name.IsNULLOrEmpty() && name != "UNASSIGNED" && EqualsNoCase( m_control, name.C_String() ) )
        {
            keyCode = (KeyCode) code;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CInputControlPath
CInputControlPath::FromMouseButton( const UInt32 buttonIndex )
{GUCEF_TRACE;

    switch ( buttonIndex )
    {
        case 0: return CInputControlPath( "mouse/leftButton" );
        case 1: return CInputControlPath( "mouse/rightButton" );
        case 2: return CInputControlPath( "mouse/middleButton" );
        case 3: return CInputControlPath( "mouse/backButton" );
        case 4: return CInputControlPath( "mouse/forwardButton" );
        default: return CInputControlPath( CString( "mouse/button" ) + CORE::UInt32ToString( buttonIndex ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
