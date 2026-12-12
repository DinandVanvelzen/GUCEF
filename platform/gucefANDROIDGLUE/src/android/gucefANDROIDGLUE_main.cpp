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

/*
 *  The entry of GUCEF applications on Android. GameActivity (Java) loads this library, its native part calls
 *  GameActivity_onCreate of android_native_app_glue, which starts a thread that calls android_main() below. That
 *  thread becomes the main thread of the GUCEF application: it prepares the platform services, waits for the window of
 *  the activity and then calls GUCEF_OSMain() of the application library the manifest names (gucef.app_lib).
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <dlfcn.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <jni.h>

#include "game-activity/native_app_glue/android_native_app_glue.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CLOGSTREAMSCOPE_H
#include "gucefCORE_CLogStreamScope.h"
#define GUCEF_CORE_CLOGSTREAMSCOPE_H
#endif /* GUCEF_CORE_CLOGSTREAMSCOPE_H ? */

#ifndef GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H
#include "gucefANDROIDGLUE_CAndroidAppContext.h"
#define GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H
#endif /* GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H ? */

#ifndef GUCEF_CORE_CJNIENVSCOPE_H
#include "android/gucefCORE_CJniEnvScope.h"
#define GUCEF_CORE_CJNIENVSCOPE_H
#endif /* GUCEF_CORE_CJNIENVSCOPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/** The part of GameActivity that this library must carry: the linker only takes the objects of a static library that something refers to */
extern "C" void Java_com_google_androidgamesdk_GameActivity_initializeNativeCode( void );

typedef int ( *TGucefOsMain )( int argc, char* argv[] );

/*-------------------------------------------------------------------------*/

extern "C" __attribute__((visibility("default"))) void*
GucefAndroidGlueKeepGameActivity( void )
{
    return reinterpret_cast< void* >( &Java_com_google_androidgamesdk_GameActivity_initializeNativeCode );
}

/*-------------------------------------------------------------------------*/

namespace {

/** The arguments the activity was started with (the gucef.args extra of the intent), for running with options from the command line */
void
GetActivityArguments( ANDROIDGLUE::CAndroidAppContext* context, GUCEF::vector< CORE::CString >& arguments )
{
    CORE::CJniEnvScope jni( context->GetJavaVM() );
    JNIEnv* env = jni.GetEnv();
    jobject activity = context->GetJavaActivity();
    if ( GUCEF_NULL == env || GUCEF_NULL == activity )
        return;

    jclass activityClass = env->GetObjectClass( activity );
    jmethodID method = env->GetMethodID( activityClass, "getGucefArguments", "()[Ljava/lang/String;" );
    if ( GUCEF_NULL != method )
    {
        jobjectArray array = static_cast< jobjectArray >( env->CallObjectMethod( activity, method ) );
        if ( !jni.CheckAndClearException( "getGucefArguments" ) && GUCEF_NULL != array )
        {
            const jsize count = env->GetArrayLength( array );
            for ( jsize i=0; i<count; ++i )
            {
                jstring argument = static_cast< jstring >( env->GetObjectArrayElement( array, i ) );
                arguments.push_back( jni.ToUtf8String( argument ) );
                env->DeleteLocalRef( argument );
            }
            env->DeleteLocalRef( array );
        }
    }
    else
    {
        jni.CheckAndClearException( "getGucefArguments" );
    }
    env->DeleteLocalRef( activityClass );
}

/*-------------------------------------------------------------------------*/

/** Asks the activity to end and waits until it did, so the process does not end under a window that is still there */
void
FinishActivity( ANDROIDGLUE::CAndroidAppContext* context )
{
    if ( !context->IsDestroyRequested() )
    {
        GameActivity_finish( context->GetActivity() );
        for ( int i=0; i<100 && !context->IsDestroyRequested(); ++i )
            context->PumpOnce( 50 );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

extern "C" __attribute__((visibility("default"))) void
android_main( android_app* app )
{
    ANDROIDGLUE::CAndroidAppContext* context = ANDROIDGLUE::CAndroidAppContext::Instance();
    if ( !context->Attach( app ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "AndroidGlue: An activity is already attached, a process has one" );
        return;
    }

    CORE::CAndroidLooperPulseGeneratorDriver::SetLooperSourceHandler( context );

    // The commands of the activity are handled here until the GUCEF main loop runs. The window is the first one that matters.
    while ( GUCEF_NULL == context->GetNativeWindow() && !context->IsDestroyRequested() )
        context->PumpOnce( 250 );
    if ( context->IsDestroyRequested() )
    {
        CORE::CAndroidLooperPulseGeneratorDriver::SetLooperSourceHandler( GUCEF_NULL );
        return;
    }

    int exitCode = EXIT_FAILURE;
    {
        CORE::CJniEnvScope jni( context->GetJavaVM() );
        const CORE::CString libraryName = jni.CallStringMethod( context->GetJavaActivity(), "getGucefAppLibrary", "()Ljava/lang/String;" );
        if ( libraryName.IsNULLOrEmpty() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "AndroidGlue: The manifest of the application has no gucef.app_lib meta-data" );
        }
        else
        {
            const CORE::CString libraryFile = "lib" + libraryName + ".so";
            void* handle = dlopen( libraryFile.C_String(), RTLD_NOW );
            if ( GUCEF_NULL == handle )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "AndroidGlue: Cannot load " << libraryFile << ": " << dlerror() );
            }
            else
            {
                TGucefOsMain osMain = reinterpret_cast< TGucefOsMain >( dlsym( handle, "GUCEF_OSMain" ) );
                if ( GUCEF_NULL == osMain )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "AndroidGlue: " << libraryFile << " has no GUCEF_OSMain" );
                }
                else
                {
                    GUCEF::vector< CORE::CString > arguments;
                    arguments.push_back( libraryName );
                    GetActivityArguments( context, arguments );

                    GUCEF::vector< char* > argv;
                    for ( size_t i=0; i<arguments.size(); ++i )
                        argv.push_back( const_cast< char* >( arguments[ i ].C_String() ) );
                    argv.push_back( GUCEF_NULL );

                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AndroidGlue: Starting " << libraryFile );
                    exitCode = osMain( (int) arguments.size(), &argv[ 0 ] );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AndroidGlue: " << libraryFile << " ended with " << exitCode );
                }
            }
        }
    }

    CORE::CAndroidLooperPulseGeneratorDriver::SetLooperSourceHandler( GUCEF_NULL );
    CORE::CLogStreamScope::FlushLogs();
    FinishActivity( context );

    // A process that stays would keep the state of this run (globals of GUCEF) for the next start of the app
    _exit( exitCode );
}

/*-------------------------------------------------------------------------*/
