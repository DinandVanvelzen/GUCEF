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

#ifndef GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H
#define GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <jni.h>
#include <android/native_window.h>

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_CORE_CANDROIDLOOPERPULSEGENERATORDRIVER_H
#include "android/gucefCORE_CAndroidLooperPulseGeneratorDriver.h"
#define GUCEF_CORE_CANDROIDLOOPERPULSEGENERATORDRIVER_H
#endif /* GUCEF_CORE_CANDROIDLOOPERPULSEGENERATORDRIVER_H ? */

#ifndef GUCEF_ANDROIDGLUE_MACROS_H
#include "gucefANDROIDGLUE_macros.h"
#define GUCEF_ANDROIDGLUE_MACROS_H
#endif /* GUCEF_ANDROIDGLUE_MACROS_H ? */

#ifndef GUCEF_ANDROIDGLUE_SANDROIDMOTIONEVENT_H
#include "gucefANDROIDGLUE_SAndroidMotionEvent.h"
#define GUCEF_ANDROIDGLUE_SANDROIDMOTIONEVENT_H
#endif /* GUCEF_ANDROIDGLUE_SANDROIDMOTIONEVENT_H ? */

#ifndef GUCEF_ANDROIDGLUE_SANDROIDKEYEVENT_H
#include "gucefANDROIDGLUE_SAndroidKeyEvent.h"
#define GUCEF_ANDROIDGLUE_SANDROIDKEYEVENT_H
#endif /* GUCEF_ANDROIDGLUE_SANDROIDKEYEVENT_H ? */

#ifndef GUCEF_ANDROIDGLUE_CANDROIDPULSEOBSERVER_H
#include "gucefANDROIDGLUE_CAndroidPulseObserver.h"
#define GUCEF_ANDROIDGLUE_CANDROIDPULSEOBSERVER_H
#endif /* GUCEF_ANDROIDGLUE_CANDROIDPULSEOBSERVER_H ? */

#ifndef GUCEF_ANDROIDGLUE_CANDROIDBROWSERLAUNCHER_H
#include "gucefANDROIDGLUE_CAndroidBrowserLauncher.h"
#define GUCEF_ANDROIDGLUE_CANDROIDBROWSERLAUNCHER_H
#endif /* GUCEF_ANDROIDGLUE_CANDROIDBROWSERLAUNCHER_H ? */

struct android_app;
struct GameActivity;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANDROIDGLUE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CORE::CTCloneableObj< CORE::CString >        TTextInputEventData;     /**< UTF-8, text that was typed */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The activity of the application as GUCEF sees it. gucefANDROIDGLUE_main.cpp attaches the android_app to it; the
 *  window and input plugins subscribe to its events. Everything fires on the thread of android_main, which is the
 *  main thread of the GUCEF application: there is nothing to lock.
 */
class GUCEF_ANDROIDGLUE_PUBLIC_CPP CAndroidAppContext : public CORE::CNotifier       ,
                                                        public CORE::CILooperSourceHandler
{
    public:

    static const CORE::CEvent WindowCreatedEvent;           /**< the native window exists (again): GetNativeWindow() */
    static const CORE::CEvent WindowDestroyedEvent;         /**< the native window goes away now: let go of surfaces made on it before returning */
    static const CORE::CEvent WindowResizedEvent;
    static const CORE::CEvent ContentRectChangedEvent;
    static const CORE::CEvent ConfigChangedEvent;           /**< orientation, density, locale */
    static const CORE::CEvent PauseEvent;
    static const CORE::CEvent ResumeEvent;
    static const CORE::CEvent FocusGainedEvent;
    static const CORE::CEvent FocusLostEvent;
    static const CORE::CEvent LowMemoryEvent;
    static const CORE::CEvent DestroyEvent;
    static const CORE::CEvent MotionEvent;                  /**< TMotionEventData */
    static const CORE::CEvent KeyEvent;                     /**< TKeyEventData */
    static const CORE::CEvent TextInputEvent;               /**< TTextInputEventData */

    static void RegisterEvents( void );

    static CAndroidAppContext* Instance( void );

    /** Takes over the commands and the input of the app. Only the first app is taken, there is one per process. */
    bool Attach( android_app* app );

    bool IsAttached( void ) const;

    android_app* GetApp( void ) const;

    GameActivity* GetActivity( void ) const;

    /** NULL while there is no window: the application is in the background or has not got it yet */
    ANativeWindow* GetNativeWindow( void ) const;

    /** Pixels per inch class of the screen (160 is the baseline density of dp) */
    CORE::Int32 GetDensityDpi( void ) const;

    JavaVM* GetJavaVM( void ) const;

    /** The Java object of the activity, valid for the life of the activity */
    jobject GetJavaActivity( void ) const;

    /**
     *  Whether a physical text keyboard (USB, Bluetooth) is attached, as the configuration of the activity says.
     *  Changes with ConfigChangedEvent.
     */
    bool HasHardwareKeyboard( void ) const;

    /** Shows the input method (the on-screen keyboard) of the system for the activity */
    void ShowSoftInput( void );

    void HideSoftInput( void );

    bool IsResumed( void ) const;

    bool HasFocus( void ) const;

    bool IsDestroyRequested( void ) const;

    /**
     *  Waits for the sources of the looper (at most timeoutInMs) and handles them: the commands of the activity and the
     *  input. For the time before the GUCEF main loop runs, which does this itself from then on.
     */
    void PumpOnce( int timeoutInMs );

    /** Hands the input and the text typed on the soft keyboard that arrived to the subscribers */
    void ProcessInput( void );

    virtual void OnLooperSource( int ident, int fd, int events, void* data ) GUCEF_VIRTUAL_OVERRIDE;

    /** Called by the glue for every command of the activity */
    void HandleCommand( CORE::Int32 cmd );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAndroidAppContext( void );

    virtual ~CAndroidAppContext();

    CAndroidAppContext( const CAndroidAppContext& src );
    CAndroidAppContext& operator=( const CAndroidAppContext& src );

    void ProcessTextInput( void );

    static void TextInputCallback( void* context, const struct GameTextInputState* state );

    android_app* m_app;
    bool m_resumed;
    bool m_hasFocus;
    CAndroidPulseObserver m_pulseObserver;
    CAndroidBrowserLauncher m_browserLauncher;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ANDROIDGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H ? */
