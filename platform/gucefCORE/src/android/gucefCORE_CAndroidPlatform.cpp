/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "android/gucefCORE_CAndroidPlatform.h"

// The module gucefLOADER compiles this file along with the files that use it, on every platform
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The data of the attached activity. Never destroyed: it is read during the static destruction of other modules as well. */
struct SAttachedActivity
{
    MT::CMutex lock;
    JavaVM* vm;
    jobject activity;
    CString internalDataPath;
    CString cacheDirPath;

    SAttachedActivity( void ) : lock(), vm( GUCEF_NULL ), activity( GUCEF_NULL ), internalDataPath(), cacheDirPath() {}
};

SAttachedActivity&
Attached( void )
{
    static SAttachedActivity* attached = new SAttachedActivity();
    return *attached;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CAndroidPlatform::Attach( JavaVM* vm, jobject activity, const CString& internalDataPath, const CString& cacheDirPath )
{GUCEF_TRACE;

    if ( GUCEF_NULL == vm || GUCEF_NULL == activity || internalDataPath.IsNULLOrEmpty() )
        return false;

    {
        MT::CScopeMutex lock( Attached().lock );
        if ( GUCEF_NULL != Attached().activity )
            return false;

        Attached().vm = vm;
        Attached().activity = activity;
        Attached().internalDataPath = internalDataPath;
        Attached().cacheDirPath = cacheDirPath.IsNULLOrEmpty() ? CombinePath( internalDataPath, "cache" ) : cacheDirPath;
    }

    CreateDirs( GetConfigDirPath() );
    CreateDirs( GetCacheDirPath() );

    // the system gives an application neither of them
    SetEnv( "HOME", internalDataPath );
    SetEnv( "TMPDIR", GetCacheDirPath() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAndroidPlatform::Detach( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( Attached().lock );
    Attached().vm = GUCEF_NULL;
    Attached().activity = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CAndroidPlatform::IsAttached( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( Attached().lock );
    return GUCEF_NULL != Attached().activity;
}

/*-------------------------------------------------------------------------*/

JavaVM*
CAndroidPlatform::GetJavaVM( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( Attached().lock );
    return Attached().vm;
}

/*-------------------------------------------------------------------------*/

jobject
CAndroidPlatform::GetActivity( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( Attached().lock );
    return Attached().activity;
}

/*-------------------------------------------------------------------------*/

CString
CAndroidPlatform::GetInternalDataPath( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( Attached().lock );
    return Attached().internalDataPath;
}

/*-------------------------------------------------------------------------*/

CString
CAndroidPlatform::GetCacheDirPath( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( Attached().lock );
    return Attached().cacheDirPath;
}

/*-------------------------------------------------------------------------*/

CString
CAndroidPlatform::GetConfigDirPath( void )
{GUCEF_TRACE;

    return CombinePath( GetInternalDataPath(), "config" );
}

/*-------------------------------------------------------------------------*/

CString
CAndroidPlatform::GetResourceDirPath( void )
{GUCEF_TRACE;

    return CombinePath( CombinePath( GetInternalDataPath(), "gucef" ), "bin" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ? */

/*-------------------------------------------------------------------------*/
