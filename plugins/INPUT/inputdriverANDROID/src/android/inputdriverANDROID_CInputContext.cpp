/*
 *  inputdriverANDROID: GUCEF input driver module for Android
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#include <math.h>
#include <string.h>
#include <android/input.h>
#include <android/keycodes.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#include "inputdriverANDROID_CInputContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace ANDROIDINPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A touch that moves less than this (dp) is still a tap or a press */
static const float TouchSlopDp = 8.0f;

/** Dragging this far (dp) is a step of the scroll wheel */
static const float ScrollStepDp = 48.0f;

/** Holding still this long (ms) is a right click */
static const UInt32 LongPressMs = 500;

/** A touch that ends within this time (ms) without leaving the slop is a click */
static const UInt32 TapMaxMs = 500;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The keys of Android by the key codes of the input module */
KeyCode
MapKeyCode( int keyCode )
{
    switch ( keyCode )
    {
        case AKEYCODE_BACK: return KEYCODE_WEBBACK;
        case AKEYCODE_ESCAPE: return KEYCODE_ESCAPE;
        case AKEYCODE_HOME: return KEYCODE_HOME;
        case AKEYCODE_MOVE_HOME: return KEYCODE_HOME;
        case AKEYCODE_MOVE_END: return KEYCODE_END;
        case AKEYCODE_INSERT: return KEYCODE_INSERT;
        case AKEYCODE_0: return KEYCODE_0;
        case AKEYCODE_1: return KEYCODE_1;
        case AKEYCODE_2: return KEYCODE_2;
        case AKEYCODE_3: return KEYCODE_3;
        case AKEYCODE_4: return KEYCODE_4;
        case AKEYCODE_5: return KEYCODE_5;
        case AKEYCODE_6: return KEYCODE_6;
        case AKEYCODE_7: return KEYCODE_7;
        case AKEYCODE_8: return KEYCODE_8;
        case AKEYCODE_9: return KEYCODE_9;
        case AKEYCODE_STAR: return KEYCODE_MULTIPLY;
        case AKEYCODE_DPAD_UP: return KEYCODE_UP;
        case AKEYCODE_DPAD_DOWN: return KEYCODE_DOWN;
        case AKEYCODE_DPAD_LEFT: return KEYCODE_LEFT;
        case AKEYCODE_DPAD_RIGHT: return KEYCODE_RIGHT;
        case AKEYCODE_DPAD_CENTER: return KEYCODE_RETURN;
        case AKEYCODE_VOLUME_UP: return KEYCODE_VOLUMEUP;
        case AKEYCODE_VOLUME_DOWN: return KEYCODE_VOLUMEDOWN;
        case AKEYCODE_POWER: return KEYCODE_POWER;
        case AKEYCODE_A: return KEYCODE_A;
        case AKEYCODE_B: return KEYCODE_B;
        case AKEYCODE_C: return KEYCODE_C;
        case AKEYCODE_D: return KEYCODE_D;
        case AKEYCODE_E: return KEYCODE_E;
        case AKEYCODE_F: return KEYCODE_F;
        case AKEYCODE_G: return KEYCODE_G;
        case AKEYCODE_H: return KEYCODE_H;
        case AKEYCODE_I: return KEYCODE_I;
        case AKEYCODE_J: return KEYCODE_J;
        case AKEYCODE_K: return KEYCODE_K;
        case AKEYCODE_L: return KEYCODE_L;
        case AKEYCODE_M: return KEYCODE_M;
        case AKEYCODE_N: return KEYCODE_N;
        case AKEYCODE_O: return KEYCODE_O;
        case AKEYCODE_P: return KEYCODE_P;
        case AKEYCODE_Q: return KEYCODE_Q;
        case AKEYCODE_R: return KEYCODE_R;
        case AKEYCODE_S: return KEYCODE_S;
        case AKEYCODE_T: return KEYCODE_T;
        case AKEYCODE_U: return KEYCODE_U;
        case AKEYCODE_V: return KEYCODE_V;
        case AKEYCODE_W: return KEYCODE_W;
        case AKEYCODE_X: return KEYCODE_X;
        case AKEYCODE_Y: return KEYCODE_Y;
        case AKEYCODE_Z: return KEYCODE_Z;
        case AKEYCODE_COMMA: return KEYCODE_COMMA;
        case AKEYCODE_PERIOD: return KEYCODE_PERIOD;
        case AKEYCODE_ALT_LEFT: return KEYCODE_LMENU;
        case AKEYCODE_ALT_RIGHT: return KEYCODE_RMENU;
        case AKEYCODE_SHIFT_LEFT: return KEYCODE_LSHIFT;
        case AKEYCODE_SHIFT_RIGHT: return KEYCODE_RSHIFT;
        case AKEYCODE_CTRL_LEFT: return KEYCODE_LCONTROL;
        case AKEYCODE_CTRL_RIGHT: return KEYCODE_RCONTROL;
        case AKEYCODE_META_LEFT: return KEYCODE_LWIN;
        case AKEYCODE_META_RIGHT: return KEYCODE_RWIN;
        case AKEYCODE_CAPS_LOCK: return KEYCODE_CAPITAL;
        case AKEYCODE_SCROLL_LOCK: return KEYCODE_SCROLL;
        case AKEYCODE_TAB: return KEYCODE_TAB;
        case AKEYCODE_SPACE: return KEYCODE_SPACE;
        case AKEYCODE_ENTER: return KEYCODE_RETURN;
        case AKEYCODE_NUMPAD_ENTER: return KEYCODE_NUMPADENTER;
        case AKEYCODE_DEL: return KEYCODE_BACK;                 // Android names the backspace key DEL
        case AKEYCODE_FORWARD_DEL: return KEYCODE_DELETE;
        case AKEYCODE_GRAVE: return KEYCODE_GRAVE;
        case AKEYCODE_MINUS: return KEYCODE_MINUS;
        case AKEYCODE_EQUALS: return KEYCODE_EQUALS;
        case AKEYCODE_LEFT_BRACKET: return KEYCODE_LBRACKET;
        case AKEYCODE_RIGHT_BRACKET: return KEYCODE_RBRACKET;
        case AKEYCODE_BACKSLASH: return KEYCODE_BACKSLASH;
        case AKEYCODE_SEMICOLON: return KEYCODE_SEMICOLON;
        case AKEYCODE_APOSTROPHE: return KEYCODE_APOSTROPHE;
        case AKEYCODE_SLASH: return KEYCODE_SLASH;
        case AKEYCODE_AT: return KEYCODE_AT;
        case AKEYCODE_NUM_LOCK: return KEYCODE_NUMLOCK;
        case AKEYCODE_PLUS: return KEYCODE_ADD;
        case AKEYCODE_MENU: return KEYCODE_APPS;
        case AKEYCODE_SEARCH: return KEYCODE_WEBSEARCH;
        case AKEYCODE_MEDIA_PLAY_PAUSE: return KEYCODE_PLAYPAUSE;
        case AKEYCODE_MEDIA_STOP: return KEYCODE_MEDIASTOP;
        case AKEYCODE_MEDIA_NEXT: return KEYCODE_NEXTTRACK;
        case AKEYCODE_MEDIA_PREVIOUS: return KEYCODE_PREVTRACK;
        case AKEYCODE_MUTE: return KEYCODE_MUTE;
        case AKEYCODE_VOLUME_MUTE: return KEYCODE_MUTE;
        case AKEYCODE_PAGE_UP: return KEYCODE_PGUP;
        case AKEYCODE_PAGE_DOWN: return KEYCODE_PGDOWN;
        case AKEYCODE_BREAK: return KEYCODE_PAUSE;
        case AKEYCODE_SYSRQ: return KEYCODE_SYSRQ;
        case AKEYCODE_NUMPAD_0: return KEYCODE_NUMPAD0;
        case AKEYCODE_NUMPAD_1: return KEYCODE_NUMPAD1;
        case AKEYCODE_NUMPAD_2: return KEYCODE_NUMPAD2;
        case AKEYCODE_NUMPAD_3: return KEYCODE_NUMPAD3;
        case AKEYCODE_NUMPAD_4: return KEYCODE_NUMPAD4;
        case AKEYCODE_NUMPAD_5: return KEYCODE_NUMPAD5;
        case AKEYCODE_NUMPAD_6: return KEYCODE_NUMPAD6;
        case AKEYCODE_NUMPAD_7: return KEYCODE_NUMPAD7;
        case AKEYCODE_NUMPAD_8: return KEYCODE_NUMPAD8;
        case AKEYCODE_NUMPAD_9: return KEYCODE_NUMPAD9;
        case AKEYCODE_NUMPAD_DIVIDE: return KEYCODE_DIVIDE;
        case AKEYCODE_NUMPAD_MULTIPLY: return KEYCODE_MULTIPLY;
        case AKEYCODE_NUMPAD_SUBTRACT: return KEYCODE_SUBTRACT;
        case AKEYCODE_NUMPAD_ADD: return KEYCODE_ADD;
        case AKEYCODE_NUMPAD_DOT: return KEYCODE_DECIMAL;
        case AKEYCODE_F1: return KEYCODE_F1;
        case AKEYCODE_F2: return KEYCODE_F2;
        case AKEYCODE_F3: return KEYCODE_F3;
        case AKEYCODE_F4: return KEYCODE_F4;
        case AKEYCODE_F5: return KEYCODE_F5;
        case AKEYCODE_F6: return KEYCODE_F6;
        case AKEYCODE_F7: return KEYCODE_F7;
        case AKEYCODE_F8: return KEYCODE_F8;
        case AKEYCODE_F9: return KEYCODE_F9;
        case AKEYCODE_F10: return KEYCODE_F10;
        case AKEYCODE_F11: return KEYCODE_F11;
        case AKEYCODE_F12: return KEYCODE_F12;
        default: return KEYCODE_UNASSIGNED;
    }
}

/*-------------------------------------------------------------------------*/

/** The modifier keys held, as the key modifier states of the input module */
UInt32
MapKeyMods( Int32 metaState )
{
    UInt32 mods = KEYMOD_NONE;
    if ( 0 != ( metaState & AMETA_SHIFT_ON ) )      mods |= KEYMOD_SHIFT;
    if ( 0 != ( metaState & AMETA_CTRL_ON ) )       mods |= KEYMOD_CTRL;
    if ( 0 != ( metaState & AMETA_ALT_ON ) )        mods |= KEYMOD_ALT;
    if ( 0 != ( metaState & AMETA_META_ON ) )       mods |= KEYMOD_META;
    if ( 0 != ( metaState & AMETA_CAPS_LOCK_ON ) )  mods |= KEYMOD_CAPSLOCK;
    if ( 0 != ( metaState & AMETA_NUM_LOCK_ON ) )   mods |= KEYMOD_NUMLOCK;
    if ( 0 != ( metaState & AMETA_SCROLL_LOCK_ON ) ) mods |= KEYMOD_SCROLLLOCK;
    return mods;
}

/*-------------------------------------------------------------------------*/

/** A character as UTF-8, null terminated; bytes is room for 5 */
void
CodePointToUtf8( UInt32 codePoint, char* bytes )
{
    if ( codePoint < 0x80 )
    {
        bytes[ 0 ] = (char) codePoint;
        bytes[ 1 ] = '\0';
    }
    else if ( codePoint < 0x800 )
    {
        bytes[ 0 ] = (char) ( 0xC0 | ( codePoint >> 6 ) );
        bytes[ 1 ] = (char) ( 0x80 | ( codePoint & 0x3F ) );
        bytes[ 2 ] = '\0';
    }
    else if ( codePoint < 0x10000 )
    {
        bytes[ 0 ] = (char) ( 0xE0 | ( codePoint >> 12 ) );
        bytes[ 1 ] = (char) ( 0x80 | ( ( codePoint >> 6 ) & 0x3F ) );
        bytes[ 2 ] = (char) ( 0x80 | ( codePoint & 0x3F ) );
        bytes[ 3 ] = '\0';
    }
    else
    {
        bytes[ 0 ] = (char) ( 0xF0 | ( codePoint >> 18 ) );
        bytes[ 1 ] = (char) ( 0x80 | ( ( codePoint >> 12 ) & 0x3F ) );
        bytes[ 2 ] = (char) ( 0x80 | ( ( codePoint >> 6 ) & 0x3F ) );
        bytes[ 3 ] = (char) ( 0x80 | ( codePoint & 0x3F ) );
        bytes[ 4 ] = '\0';
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputContext::CInputContext( const TInputCallbacks* callbacks )
    : CORE::CObserver()
    , m_callbacks()
    , m_mouseX( 0 )
    , m_mouseY( 0 )
    , m_wheel( 0 )
    , m_horizontalWheel( 0 )
    , m_scrollRemainder( 0.0f )
    , m_horizontalScrollRemainder( 0.0f )
    , m_buttonState( 0 )
    , m_touchActive( false )
    , m_touchPointerId( -1 )
    , m_touchStartX( 0.0f )
    , m_touchStartY( 0.0f )
    , m_scrollAnchorY( 0.0f )
    , m_touchDownTick( 0 )
    , m_touchScrolling( false )
    , m_touchLongPressed( false )
{GUCEF_TRACE;

    memset( &m_callbacks, 0, sizeof( m_callbacks ) );
    if ( GUCEF_NULL != callbacks )
        m_callbacks = *callbacks;

    ANDROIDGLUE::CAndroidAppContext* appContext = ANDROIDGLUE::CAndroidAppContext::Instance();
    SubscribeTo( appContext, ANDROIDGLUE::CAndroidAppContext::MotionEvent );
    SubscribeTo( appContext, ANDROIDGLUE::CAndroidAppContext::KeyEvent );
    SubscribeTo( appContext, ANDROIDGLUE::CAndroidAppContext::TextInputEvent );

    // a press that lasts is noticed on the pulses: nothing arrives from a finger that holds still
    CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    SubscribeTo( pulseGenerator.GetPointerAlways(), CORE::CPulseGenerator::PulseEvent );

    // the touch screen is a mouse and the keyboard is there, hardware or soft
    if ( GUCEF_NULL != m_callbacks.onMouseAttached )
        m_callbacks.onMouseAttached( m_callbacks.userData, 0 );
    if ( GUCEF_NULL != m_callbacks.onKeyboardAttached )
        m_callbacks.onKeyboardAttached( m_callbacks.userData, 0 );
}

/*-------------------------------------------------------------------------*/

CInputContext::~CInputContext()
{GUCEF_TRACE;

    UnsubscribeFrom( *ANDROIDGLUE::CAndroidAppContext::Instance() );
    CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    if ( !pulseGenerator.IsNULL() )
        UnsubscribeFrom( *pulseGenerator.GetPointerAlways() );

    if ( GUCEF_NULL != m_callbacks.onKeyboardDetached )
        m_callbacks.onKeyboardDetached( m_callbacks.userData, 0 );
    if ( GUCEF_NULL != m_callbacks.onMouseDetached )
        m_callbacks.onMouseDetached( m_callbacks.userData, 0 );
}

/*-------------------------------------------------------------------------*/

void
CInputContext::GetMousePos( UInt32& x, UInt32& y ) const
{GUCEF_TRACE;

    x = m_mouseX > 0 ? (UInt32) m_mouseX : 0;
    y = m_mouseY > 0 ? (UInt32) m_mouseY : 0;
}

/*-------------------------------------------------------------------------*/

float
CInputContext::GetScale( void ) const
{GUCEF_TRACE;

    // dp to pixels
    return (float) ANDROIDGLUE::CAndroidAppContext::Instance()->GetDensityDpi() / 160.0f;
}

/*-------------------------------------------------------------------------*/

void
CInputContext::OnNotify( CORE::CNotifier* notifier   ,
                         const CORE::CEvent& eventId ,
                         CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( ANDROIDGLUE::CAndroidAppContext::MotionEvent == eventId )
    {
        ANDROIDGLUE::TMotionEventData* motion = static_cast< ANDROIDGLUE::TMotionEventData* >( eventData );
        if ( GUCEF_NULL != motion )
            OnMotion( motion->GetData() );
    }
    else
    if ( ANDROIDGLUE::CAndroidAppContext::KeyEvent == eventId )
    {
        ANDROIDGLUE::TKeyEventData* key = static_cast< ANDROIDGLUE::TKeyEventData* >( eventData );
        if ( GUCEF_NULL != key )
            OnKey( key->GetData() );
    }
    else
    if ( ANDROIDGLUE::CAndroidAppContext::TextInputEvent == eventId )
    {
        ANDROIDGLUE::TTextInputEventData* text = static_cast< ANDROIDGLUE::TTextInputEventData* >( eventData );
        if ( GUCEF_NULL != text && GUCEF_NULL != m_callbacks.onKeyboardText )
            m_callbacks.onKeyboardText( m_callbacks.userData, 0, text->GetData().C_String() );
    }
    else
    if ( CORE::CPulseGenerator::PulseEvent == eventId )
    {
        CheckLongPress();
    }
}

/*-------------------------------------------------------------------------*/

void
CInputContext::MoveMouseTo( Int32 x, Int32 y )
{GUCEF_TRACE;

    if ( x == m_mouseX && y == m_mouseY )
        return;

    const Int32 deltaX = x - m_mouseX;
    const Int32 deltaY = y - m_mouseY;
    m_mouseX = x;
    m_mouseY = y;
    if ( GUCEF_NULL != m_callbacks.onMouseMove )
        m_callbacks.onMouseMove( m_callbacks.userData, 0, m_mouseX, m_mouseY, deltaX, deltaY );
}

/*-------------------------------------------------------------------------*/

void
CInputContext::Click( UInt32 buttonIndex )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_callbacks.onMouseButtonDown )
        m_callbacks.onMouseButtonDown( m_callbacks.userData, 0, buttonIndex );
    if ( GUCEF_NULL != m_callbacks.onMouseButtonUp )
        m_callbacks.onMouseButtonUp( m_callbacks.userData, 0, buttonIndex );
}

/*-------------------------------------------------------------------------*/

void
CInputContext::SendWheel( UInt32 varIndex, Int32 delta )
{GUCEF_TRACE;

    if ( 0 == delta || GUCEF_NULL == m_callbacks.onMouseVarChanged )
        return;

    Int32& wheel = 0 == varIndex ? m_wheel : m_horizontalWheel;
    wheel += delta;
    m_callbacks.onMouseVarChanged( m_callbacks.userData, 0, varIndex, wheel, delta );
}

/*-------------------------------------------------------------------------*/

void
CInputContext::OnMotion( const ANDROIDGLUE::SAndroidMotionEvent& event )
{GUCEF_TRACE;

    if ( 0 == event.pointerCount )
        return;

    // the tool of the first pointer says what moved: a finger or pen is a touch, a mouse or trackpad is a mouse
    if ( AMOTION_EVENT_TOOL_TYPE_MOUSE == event.pointers[ 0 ].toolType )
        OnMouseMotion( event );
    else
        OnTouchMotion( event );
}

/*-------------------------------------------------------------------------*/

void
CInputContext::OnMouseMotion( const ANDROIDGLUE::SAndroidMotionEvent& event )
{GUCEF_TRACE;

    const ANDROIDGLUE::SAndroidPointer& pointer = event.pointers[ 0 ];
    MoveMouseTo( (Int32) pointer.x, (Int32) pointer.y );

    // buttons: a change of the state is a press or release. Android: primary, secondary, tertiary, back, forward;
    // gucefINPUT: 0 left, 1 right, 2 middle, 3 and 4 the side buttons
    static const struct { Int32 androidButton; UInt32 index; } buttons[] =
    {
        { AMOTION_EVENT_BUTTON_PRIMARY, 0 }, { AMOTION_EVENT_BUTTON_SECONDARY, 1 }, { AMOTION_EVENT_BUTTON_TERTIARY, 2 },
        { AMOTION_EVENT_BUTTON_BACK, 3 }, { AMOTION_EVENT_BUTTON_FORWARD, 4 }
    };
    const Int32 changed = event.buttonState ^ m_buttonState;
    for ( size_t i=0; i<sizeof( buttons ) / sizeof( buttons[ 0 ] ); ++i )
    {
        if ( 0 == ( changed & buttons[ i ].androidButton ) )
            continue;
        if ( 0 != ( event.buttonState & buttons[ i ].androidButton ) )
        {
            if ( GUCEF_NULL != m_callbacks.onMouseButtonDown )
                m_callbacks.onMouseButtonDown( m_callbacks.userData, 0, buttons[ i ].index );
        }
        else
        {
            if ( GUCEF_NULL != m_callbacks.onMouseButtonUp )
                m_callbacks.onMouseButtonUp( m_callbacks.userData, 0, buttons[ i ].index );
        }
    }
    m_buttonState = event.buttonState;

    if ( AMOTION_EVENT_ACTION_SCROLL == event.action )
    {
        // wheels give whole steps, trackpads fractions that are collected until they make a step
        m_scrollRemainder += pointer.verticalScroll;
        m_horizontalScrollRemainder += pointer.horizontalScroll;
        const Int32 steps = (Int32) m_scrollRemainder;
        const Int32 horizontalSteps = (Int32) m_horizontalScrollRemainder;
        m_scrollRemainder -= (float) steps;
        m_horizontalScrollRemainder -= (float) horizontalSteps;
        SendWheel( 0, steps );
        SendWheel( 1, horizontalSteps );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputContext::OnTouchMotion( const ANDROIDGLUE::SAndroidMotionEvent& event )
{GUCEF_TRACE;

    const float scale = GetScale();

    // the first finger that goes down is the one that counts, until it goes up
    if ( !m_touchActive )
    {
        if ( AMOTION_EVENT_ACTION_DOWN == event.action || AMOTION_EVENT_ACTION_POINTER_DOWN == event.action )
        {
            const ANDROIDGLUE::SAndroidPointer& pointer = event.pointers[ AMOTION_EVENT_ACTION_POINTER_DOWN == event.action && event.actionIndex < event.pointerCount ? event.actionIndex : 0 ];
            m_touchActive = true;
            m_touchPointerId = pointer.id;
            m_touchStartX = pointer.x;
            m_touchStartY = pointer.y;
            m_scrollAnchorY = pointer.y;
            m_touchDownTick = CORE::GUCEFGetTickCount();
            m_touchScrolling = false;
            m_touchLongPressed = false;
            MoveMouseTo( (Int32) pointer.x, (Int32) pointer.y );
        }
        return;
    }

    // the finger that counts, if it is in this event
    const ANDROIDGLUE::SAndroidPointer* pointer = GUCEF_NULL;
    for ( UInt32 i=0; i<event.pointerCount; ++i )
    {
        if ( event.pointers[ i ].id == m_touchPointerId )
        {
            pointer = &event.pointers[ i ];
            break;
        }
    }
    if ( GUCEF_NULL == pointer )
    {
        m_touchActive = false;
        return;
    }

    switch ( event.action )
    {
        case AMOTION_EVENT_ACTION_MOVE:
        {
            if ( m_touchLongPressed )
                break;

            if ( !m_touchScrolling )
            {
                const float dx = pointer->x - m_touchStartX;
                const float dy = pointer->y - m_touchStartY;
                if ( sqrtf( dx * dx + dy * dy ) > TouchSlopDp * scale )
                {
                    m_touchScrolling = true;
                    m_scrollAnchorY = pointer->y;
                }
            }
            if ( m_touchScrolling )
            {
                // a step of the wheel for each scroll step the finger went down, up for each step it went up
                const float stepInPixels = ScrollStepDp * scale;
                const Int32 steps = (Int32) ( ( pointer->y - m_scrollAnchorY ) / stepInPixels );
                if ( 0 != steps )
                {
                    m_scrollAnchorY += (float) steps * stepInPixels;
                    SendWheel( 0, steps );
                }
            }
            break;
        }
        case AMOTION_EVENT_ACTION_UP:
        case AMOTION_EVENT_ACTION_POINTER_UP:
        case AMOTION_EVENT_ACTION_CANCEL:
        {
            // a pointer up of another finger does not end the touch
            if ( AMOTION_EVENT_ACTION_POINTER_UP == event.action &&
                 ( event.actionIndex >= event.pointerCount || event.pointers[ event.actionIndex ].id != m_touchPointerId ) )
                break;

            const UInt32 heldMs = CORE::GUCEFGetTickCount() - m_touchDownTick;
            if ( AMOTION_EVENT_ACTION_CANCEL != event.action && !m_touchScrolling && !m_touchLongPressed && heldMs <= TapMaxMs )
            {
                MoveMouseTo( (Int32) m_touchStartX, (Int32) m_touchStartY );
                Click( 0 );
            }
            m_touchActive = false;
            m_touchPointerId = -1;
            break;
        }
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CInputContext::CheckLongPress( void )
{GUCEF_TRACE;

    if ( !m_touchActive || m_touchScrolling || m_touchLongPressed )
        return;

    if ( CORE::GUCEFGetTickCount() - m_touchDownTick >= LongPressMs )
    {
        m_touchLongPressed = true;
        MoveMouseTo( (Int32) m_touchStartX, (Int32) m_touchStartY );
        Click( 1 );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputContext::OnKey( const ANDROIDGLUE::SAndroidKeyEvent& event )
{GUCEF_TRACE;
    const bool down = AKEY_EVENT_ACTION_DOWN == event.action;
    const KeyCode keyCode = MapKeyCode( event.keyCode );
    const UInt32 mods = MapKeyMods( event.metaState );

    if ( down )
    {
        if ( GUCEF_NULL != m_callbacks.onKeyboardKeyDown )
            m_callbacks.onKeyboardKeyDown( m_callbacks.userData, 0, keyCode, mods );

        // The text this key makes, unless a modifier makes it a command (ctrl-c is not the text "c")
        if ( event.unicodeChar >= 0x20 && 0x7F != event.unicodeChar && 0 == ( mods & ( KEYMOD_CTRL | KEYMOD_ALT | KEYMOD_META ) ) &&
             GUCEF_NULL != m_callbacks.onKeyboardText )
        {
            char bytes[ 5 ];
            CodePointToUtf8( (UInt32) event.unicodeChar, bytes );
            m_callbacks.onKeyboardText( m_callbacks.userData, 0, bytes );
        }
    }
    else
    {
        if ( GUCEF_NULL != m_callbacks.onKeyboardKeyUp )
            m_callbacks.onKeyboardKeyUp( m_callbacks.userData, 0, keyCode, mods );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ANDROIDINPUT */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
