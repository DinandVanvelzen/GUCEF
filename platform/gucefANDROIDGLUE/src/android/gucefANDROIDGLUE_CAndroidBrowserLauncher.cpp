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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CANDROIDPLATFORM_H
#include "android/gucefCORE_CAndroidPlatform.h"
#define GUCEF_CORE_CANDROIDPLATFORM_H
#endif /* GUCEF_CORE_CANDROIDPLATFORM_H ? */

#ifndef GUCEF_CORE_CJNIENVSCOPE_H
#include "android/gucefCORE_CJniEnvScope.h"
#define GUCEF_CORE_CJNIENVSCOPE_H
#endif /* GUCEF_CORE_CJNIENVSCOPE_H ? */

#include "gucefANDROIDGLUE_CAndroidBrowserLauncher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANDROIDGLUE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAndroidBrowserLauncher::CAndroidBrowserLauncher( void )
    : CORE::CIBrowserLauncherHandler()
    , m_previous( GUCEF_NULL )
    , m_installed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAndroidBrowserLauncher::~CAndroidBrowserLauncher()
{GUCEF_TRACE;

    Uninstall();
}

/*-------------------------------------------------------------------------*/

bool
CAndroidBrowserLauncher::OpenUrl( const CORE::CString& url )
{GUCEF_TRACE;

    if ( !CORE::CAndroidPlatform::IsAttached() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AndroidBrowserLauncher: No activity is attached, there is no way to start a browser" );
        return false;
    }

    CORE::CJniEnvScope jni( CORE::CAndroidPlatform::GetJavaVM() );
    jstring javaUrl = jni.NewJavaString( url );
    if ( GUCEF_NULL == javaUrl )
        return false;
    const bool result = jni.CallBooleanMethod( CORE::CAndroidPlatform::GetActivity(), "openUrl", "(Ljava/lang/String;)Z", javaUrl );
    jni.GetEnv()->DeleteLocalRef( javaUrl );
    return result;
}

/*-------------------------------------------------------------------------*/

void
CAndroidBrowserLauncher::Install( void )
{GUCEF_TRACE;

    if ( m_installed )
        return;
    m_previous = CORE::SetBrowserLauncherHandler( this );
    m_installed = true;
}

/*-------------------------------------------------------------------------*/

void
CAndroidBrowserLauncher::Uninstall( void )
{GUCEF_TRACE;

    if ( !m_installed )
        return;

    // Someone may have replaced us since: theirs stays
    if ( CORE::GetBrowserLauncherHandler() == this )
        CORE::SetBrowserLauncherHandler( m_previous );
    m_previous = GUCEF_NULL;
    m_installed = false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ANDROIDGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
