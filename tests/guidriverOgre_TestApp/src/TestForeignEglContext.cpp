/*
 *  guidriverOgre_TestApp: Test application for the window backend Ogre (guidriverOgre)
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

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
#include <EGL/egl.h>
#endif

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "TestForeignEglContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

CTestForeignEglContext::CTestForeignEglContext( void )
    : CORE::CIThreadCurrentContextOwner()
    , m_display( GUCEF_NULL )
    , m_surface( GUCEF_NULL )
    , m_context( GUCEF_NULL )
    , m_releaseCount( 0 )
    , m_restoreCount( 0 )
    , m_name( "ForeignEgl" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestForeignEglContext::~CTestForeignEglContext()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CTestForeignEglContext::Create( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    Destroy();
    EGLDisplay display = eglGetDisplay( EGL_DEFAULT_DISPLAY );
    EGLint major = 0, minor = 0;
    if ( EGL_NO_DISPLAY == display || EGL_TRUE != eglInitialize( display, &major, &minor ) )
        return false;
    m_display = display;
    if ( EGL_TRUE != eglBindAPI( EGL_OPENGL_API ) )
    {
        Destroy();
        return false;
    }

    const EGLint configAttributes[] = { EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT, EGL_NONE };
    EGLConfig config = GUCEF_NULL;
    EGLint configCount = 0;
    if ( EGL_TRUE != eglChooseConfig( display, configAttributes, &config, 1, &configCount ) || 1 != configCount )
    {
        Destroy();
        return false;
    }
    const EGLint surfaceAttributes[] = { EGL_WIDTH, 16, EGL_HEIGHT, 16, EGL_NONE };
    EGLSurface surface = eglCreatePbufferSurface( display, config, surfaceAttributes );
    if ( EGL_NO_SURFACE == surface )
    {
        Destroy();
        return false;
    }
    m_surface = surface;
    EGLContext context = eglCreateContext( display, config, EGL_NO_CONTEXT, GUCEF_NULL );
    if ( EGL_NO_CONTEXT == context )
    {
        Destroy();
        return false;
    }
    m_context = context;
    return true;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CTestForeignEglContext::MakeCurrent( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    if ( GUCEF_NULL == m_context )
        return false;
    eglBindAPI( EGL_OPENGL_API );
    return EGL_TRUE == eglMakeCurrent( (EGLDisplay) m_display, (EGLSurface) m_surface, (EGLSurface) m_surface, (EGLContext) m_context );

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CTestForeignEglContext::IsCurrent( void ) const
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    return GUCEF_NULL != m_context && (EGLContext) m_context == eglGetCurrentContext();

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

UInt32
CTestForeignEglContext::GetReleaseCount( void ) const
{GUCEF_TRACE;

    return m_releaseCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestForeignEglContext::GetRestoreCount( void ) const
{GUCEF_TRACE;

    return m_restoreCount;
}

/*-------------------------------------------------------------------------*/

void
CTestForeignEglContext::ReleaseThreadCurrentContext( void )
{GUCEF_TRACE;

    ++m_releaseCount;
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( GUCEF_NULL != m_display && IsCurrent() )
        eglMakeCurrent( (EGLDisplay) m_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT );
    #endif
}

/*-------------------------------------------------------------------------*/

void
CTestForeignEglContext::RestoreThreadCurrentContext( void )
{GUCEF_TRACE;

    ++m_restoreCount;
    MakeCurrent();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTestForeignEglContext::GetThreadCurrentContextOwnerName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CTestForeignEglContext::Destroy( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    if ( GUCEF_NULL != m_display )
    {
        // only a context of this object is let go: the current context of the thread may be the one of another line
        if ( IsCurrent() )
            eglMakeCurrent( (EGLDisplay) m_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT );
        if ( GUCEF_NULL != m_context )
            eglDestroyContext( (EGLDisplay) m_display, (EGLContext) m_context );
        if ( GUCEF_NULL != m_surface )
            eglDestroySurface( (EGLDisplay) m_display, (EGLSurface) m_surface );
        eglTerminate( (EGLDisplay) m_display );
    }

    #endif

    m_context = GUCEF_NULL;
    m_surface = GUCEF_NULL;
    m_display = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/
