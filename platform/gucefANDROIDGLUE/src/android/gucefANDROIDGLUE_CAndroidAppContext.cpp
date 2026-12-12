/*
 *  gucefANDROIDGLUE: GUCEF module that runs GUCEF applications in an Android activity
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
#include <android/configuration.h>
#include <android/keycodes.h>
#include <android/input.h>

#include "game-activity/native_app_glue/android_native_app_glue.h"
#include "game-text-input/gametextinput.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CANDROIDPLATFORM_H
#include "android/gucefCORE_CAndroidPlatform.h"
#define GUCEF_CORE_CANDROIDPLATFORM_H
#endif /* GUCEF_CORE_CANDROIDPLATFORM_H ? */

#ifndef GUCEF_CORE_CJNIENVSCOPE_H
#include "android/gucefCORE_CJniEnvScope.h"
#define GUCEF_CORE_CJNIENVSCOPE_H
#endif /* GUCEF_CORE_CJNIENVSCOPE_H ? */

#include "gucefANDROIDGLUE_CAndroidAppContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANDROIDGLUE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CAndroidAppContext::WindowCreatedEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::WindowCreatedEvent";
const CORE::CEvent CAndroidAppContext::WindowDestroyedEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::WindowDestroyedEvent";
const CORE::CEvent CAndroidAppContext::WindowResizedEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::WindowResizedEvent";
const CORE::CEvent CAndroidAppContext::ContentRectChangedEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::ContentRectChangedEvent";
const CORE::CEvent CAndroidAppContext::ConfigChangedEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::ConfigChangedEvent";
const CORE::CEvent CAndroidAppContext::PauseEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::PauseEvent";
const CORE::CEvent CAndroidAppContext::ResumeEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::ResumeEvent";
const CORE::CEvent CAndroidAppContext::FocusGainedEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::FocusGainedEvent";
const CORE::CEvent CAndroidAppContext::FocusLostEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::FocusLostEvent";
const CORE::CEvent CAndroidAppContext::LowMemoryEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::LowMemoryEvent";
const CORE::CEvent CAndroidAppContext::DestroyEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::DestroyEvent";
const CORE::CEvent CAndroidAppContext::MotionEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::MotionEvent";
const CORE::CEvent CAndroidAppContext::KeyEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::KeyEvent";
const CORE::CEvent CAndroidAppContext::TextInputEvent = "GUCEF::ANDROIDGLUE::CAndroidAppContext::TextInputEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The commands of the activity come to the context, which fires events for them */
void
OnAppCommand( android_app* app, int32_t cmd )
{
    CAndroidAppContext::Instance()->HandleCommand( cmd );
}

/** All sources: mouse, trackpad, pen, touch screen. The default filter only lets the touch screen and the game controllers through. */
bool
AcceptAllMotionEvents( const GameActivityMotionEvent* event )
{
    return true;
}

/** All keys except the volume keys, which stay with the system */
bool
AcceptKeyEvents( const GameActivityKeyEvent* event )
{
    return AKEYCODE_VOLUME_UP != event->keyCode && AKEYCODE_VOLUME_DOWN != event->keyCode && AKEYCODE_VOLUME_MUTE != event->keyCode;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CAndroidAppContext::RegisterEvents( void )
{GUCEF_TRACE;

    WindowCreatedEvent.Initialize();
    WindowDestroyedEvent.Initialize();
    WindowResizedEvent.Initialize();
    ContentRectChangedEvent.Initialize();
    ConfigChangedEvent.Initialize();
    PauseEvent.Initialize();
    ResumeEvent.Initialize();
    FocusGainedEvent.Initialize();
    FocusLostEvent.Initialize();
    LowMemoryEvent.Initialize();
    DestroyEvent.Initialize();
    MotionEvent.Initialize();
    KeyEvent.Initialize();
    TextInputEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CAndroidAppContext::CAndroidAppContext( void )
    : CORE::CNotifier()
    , CORE::CILooperSourceHandler()
    , m_app( GUCEF_NULL )
    , m_resumed( false )
    , m_hasFocus( false )
    , m_pulseObserver( this )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CAndroidAppContext::~CAndroidAppContext()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAndroidAppContext*
CAndroidAppContext::Instance( void )
{GUCEF_TRACE;

    // never destroyed: the commands of the activity can come until the process ends
    static CAndroidAppContext* instance = new CAndroidAppContext();
    return instance;
}

/*-------------------------------------------------------------------------*/

bool
CAndroidAppContext::Attach( android_app* app )
{GUCEF_TRACE;

    if ( GUCEF_NULL == app )
        return false;
    if ( GUCEF_NULL != m_app )
        return m_app == app;

    m_app = app;
    app->userData = this;
    app->onAppCmd = &OnAppCommand;
    android_app_set_motion_event_filter( app, &AcceptAllMotionEvents );
    android_app_set_key_event_filter( app, &AcceptKeyEvents );

    // scroll wheels and trackpads deliver their movement as axes that are not read by default
    GameActivityPointerAxes_enableAxis( AMOTION_EVENT_AXIS_VSCROLL );
    GameActivityPointerAxes_enableAxis( AMOTION_EVENT_AXIS_HSCROLL );

    // gucefCORE resolves its special directories, the clipboard and the like from what it is told here
    GameActivity* activity = app->activity;
    CORE::CString internalPath = GUCEF_NULL != activity->internalDataPath ? CORE::CString( activity->internalDataPath ) : CORE::CString();
    CORE::CString cachePath;
    {
        CORE::CJniEnvScope jni( activity->vm );
        cachePath = jni.CallStringMethod( activity->javaGameActivity, "getCacheDirPath", "()Ljava/lang/String;" );
    }
    if ( !CORE::CAndroidPlatform::Attach( activity->vm, activity->javaGameActivity, internalPath, cachePath ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AndroidGlue: The platform layer of gucefCORE did not take the activity" );
    m_browserLauncher.Install();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAndroidAppContext::IsAttached( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_app;
}

/*-------------------------------------------------------------------------*/

android_app*
CAndroidAppContext::GetApp( void ) const
{GUCEF_TRACE;

    return m_app;
}

/*-------------------------------------------------------------------------*/

GameActivity*
CAndroidAppContext::GetActivity( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_app ? m_app->activity : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

ANativeWindow*
CAndroidAppContext::GetNativeWindow( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_app ? m_app->window : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::Int32
CAndroidAppContext::GetDensityDpi( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_app && GUCEF_NULL != m_app->config )
    {
        const int32_t density = AConfiguration_getDensity( m_app->config );
        // the special values (none, any) are not a density
        if ( density > 0 && density < ACONFIGURATION_DENSITY_ANY )
            return density;
    }
    return 160;
}

/*-------------------------------------------------------------------------*/

JavaVM*
CAndroidAppContext::GetJavaVM( void ) const
{GUCEF_TRACE;

    GameActivity* activity = GetActivity();
    return GUCEF_NULL != activity ? activity->vm : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

jobject
CAndroidAppContext::GetJavaActivity( void ) const
{GUCEF_TRACE;

    GameActivity* activity = GetActivity();
    return GUCEF_NULL != activity ? activity->javaGameActivity : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CAndroidAppContext::HasHardwareKeyboard( void ) const
{GUCEF_TRACE;

    // NOKEYS: the system has no hardware keyboard attached, the 12 key keypad of a phone is no text keyboard
    return GUCEF_NULL != m_app && GUCEF_NULL != m_app->config && ACONFIGURATION_KEYBOARD_QWERTY == AConfiguration_getKeyboard( m_app->config );
}

/*-------------------------------------------------------------------------*/

void
CAndroidAppContext::ShowSoftInput( void )
{GUCEF_TRACE;

    GameActivity* activity = GetActivity();
    if ( GUCEF_NULL != activity )
        GameActivity_showSoftInput( activity, 0 );
}

/*-------------------------------------------------------------------------*/

void
CAndroidAppContext::HideSoftInput( void )
{GUCEF_TRACE;

    GameActivity* activity = GetActivity();
    if ( GUCEF_NULL != activity )
        GameActivity_hideSoftInput( activity, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CAndroidAppContext::IsResumed( void ) const
{GUCEF_TRACE;

    return m_resumed;
}

/*-------------------------------------------------------------------------*/

bool
CAndroidAppContext::HasFocus( void ) const
{GUCEF_TRACE;

    return m_hasFocus;
}

/*-------------------------------------------------------------------------*/

bool
CAndroidAppContext::IsDestroyRequested( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL == m_app || 0 != m_app->destroyRequested;
}

/*-------------------------------------------------------------------------*/

void
CAndroidAppContext::PumpOnce( int timeoutInMs )
{GUCEF_TRACE;

    int fd = -1;
    int events = 0;
    void* data = GUCEF_NULL;
    int ident = ALooper_pollOnce( timeoutInMs, &fd, &events, &data );
    if ( ident >= 0 )
        OnLooperSource( ident, fd, events, data );
}

/*-------------------------------------------------------------------------*/

void
CAndroidAppContext::OnLooperSource( int ident, int fd, int events, void* data )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_app )
        return;

    if ( LOOPER_ID_MAIN == ident )
    {
        // a command of the activity, which the glue wants read, bracketed by its own bookkeeping and ours in between
        const int8_t cmd = android_app_read_cmd( m_app );
        android_app_pre_exec_cmd( m_app, cmd );
        if ( GUCEF_NULL != m_app->onAppCmd )
            m_app->onAppCmd( m_app, cmd );
        android_app_post_exec_cmd( m_app, cmd );
    }
    ProcessInput();
}

/*-------------------------------------------------------------------------*/

void
CAndroidAppContext::HandleCommand( CORE::Int32 cmd )
{GUCEF_TRACE;

    switch ( cmd )
    {
        case APP_CMD_INIT_WINDOW:
        {
            // the glue sets the window of the app before this command runs
            NotifyObservers( WindowCreatedEvent );
            break;
        }
        case APP_CMD_TERM_WINDOW:
        {
            // the window of the app is taken away after this command returns
            NotifyObservers( WindowDestroyedEvent );
            break;
        }
        case APP_CMD_WINDOW_RESIZED:        NotifyObservers( WindowResizedEvent ); break;
        case APP_CMD_CONTENT_RECT_CHANGED:  NotifyObservers( ContentRectChangedEvent ); break;
        case APP_CMD_CONFIG_CHANGED:        NotifyObservers( ConfigChangedEvent ); break;
        case APP_CMD_GAINED_FOCUS:          m_hasFocus = true; NotifyObservers( FocusGainedEvent ); break;
        case APP_CMD_LOST_FOCUS:            m_hasFocus = false; NotifyObservers( FocusLostEvent ); break;
        case APP_CMD_LOW_MEMORY:            NotifyObservers( LowMemoryEvent ); break;
        case APP_CMD_RESUME:
        {
            m_resumed = true;
            CORE::CAndroidLooperPulseGeneratorDriver::SetIdle( false );
            NotifyObservers( ResumeEvent );
            break;
        }
        case APP_CMD_PAUSE:
        {
            m_resumed = false;
            NotifyObservers( PauseEvent );
            CORE::CAndroidLooperPulseGeneratorDriver::SetIdle( true );
            break;
        }
        case APP_CMD_DESTROY:
        {
            NotifyObservers( DestroyEvent );
            CORE::CCoreGlobal::Instance()->GetApplication().Stop();
            break;
        }
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CAndroidAppContext::ProcessInput( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_app )
        return;

    m_pulseObserver.Start();

    android_input_buffer* inputBuffer = android_app_swap_input_buffers( m_app );
    if ( GUCEF_NULL != inputBuffer )
    {
        for ( uint64_t i=0; i<inputBuffer->motionEventsCount; ++i )
        {
            const GameActivityMotionEvent& source = inputBuffer->motionEvents[ i ];

            SAndroidMotionEvent motion;
            memset( &motion, 0, sizeof( motion ) );
            motion.action = source.action & AMOTION_EVENT_ACTION_MASK;
            motion.actionIndex = (CORE::UInt32) ( ( source.action & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK ) >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT );
            motion.source = source.source;
            motion.buttonState = source.buttonState;
            motion.metaState = source.metaState;
            motion.eventTimeNs = source.eventTime;
            motion.pointerCount = source.pointerCount < GUCEF_ANDROIDGLUE_MAX_POINTERS ? source.pointerCount : GUCEF_ANDROIDGLUE_MAX_POINTERS;
            for ( CORE::UInt32 p=0; p<motion.pointerCount; ++p )
            {
                const GameActivityPointerAxes& axes = source.pointers[ p ];
                motion.pointers[ p ].id = axes.id;
                motion.pointers[ p ].toolType = axes.toolType;
                motion.pointers[ p ].x = GameActivityPointerAxes_getX( &axes );
                motion.pointers[ p ].y = GameActivityPointerAxes_getY( &axes );
                motion.pointers[ p ].verticalScroll = GameActivityPointerAxes_getAxisValue( &axes, AMOTION_EVENT_AXIS_VSCROLL );
                motion.pointers[ p ].horizontalScroll = GameActivityPointerAxes_getAxisValue( &axes, AMOTION_EVENT_AXIS_HSCROLL );
            }
            TMotionEventData eventData( motion );
            NotifyObservers( MotionEvent, &eventData );
        }
        android_app_clear_motion_events( inputBuffer );

        for ( uint64_t i=0; i<inputBuffer->keyEventsCount; ++i )
        {
            const GameActivityKeyEvent& source = inputBuffer->keyEvents[ i ];

            SAndroidKeyEvent key;
            key.action = source.action;
            key.keyCode = source.keyCode;
            key.metaState = source.metaState;
            key.unicodeChar = source.unicodeChar;
            key.repeatCount = source.repeatCount;
            key.eventTimeNs = source.eventTime;
            TKeyEventData eventData( key );
            NotifyObservers( KeyEvent, &eventData );
        }
        android_app_clear_key_events( inputBuffer );
    }

    ProcessTextInput();
}

/*-------------------------------------------------------------------------*/

void
CAndroidAppContext::TextInputCallback( void* context, const GameTextInputState* state )
{GUCEF_TRACE;

    CAndroidAppContext* self = static_cast< CAndroidAppContext* >( context );
    if ( GUCEF_NULL == self || GUCEF_NULL == state || GUCEF_NULL == state->text_UTF8 || state->text_length <= 0 )
        return;

    // Text the keyboard is still composing (the suggestion of the word typed so far) is not text that was typed yet
    if ( state->composingRegion.start >= 0 && state->composingRegion.end > state->composingRegion.start )
        return;

    TTextInputEventData eventData( CORE::CString( state->text_UTF8 ) );
    self->NotifyObservers( TextInputEvent, &eventData );

    // typed text is a stream: what was taken is not kept, the next state holds only what comes after it
    GameTextInputState empty;
    memset( &empty, 0, sizeof( empty ) );
    empty.text_UTF8 = "";
    empty.text_length = 0;
    empty.selection.start = 0;
    empty.selection.end = 0;
    empty.composingRegion.start = -1;
    empty.composingRegion.end = -1;
    GameActivity_setTextInputState( self->m_app->activity, &empty );
}

/*-------------------------------------------------------------------------*/

void
CAndroidAppContext::ProcessTextInput( void )
{GUCEF_TRACE;

    if ( 0 == m_app->textInputState )
        return;

    m_app->textInputState = 0;
    GameActivity_getTextInputState( m_app->activity, &TextInputCallback, this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAndroidAppContext::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANDROIDGLUE::CAndroidAppContext";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ANDROIDGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
