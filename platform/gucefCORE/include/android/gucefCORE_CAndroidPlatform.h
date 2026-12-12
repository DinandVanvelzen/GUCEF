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

#ifndef GUCEF_CORE_CANDROIDPLATFORM_H
#define GUCEF_CORE_CANDROIDPLATFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <jni.h>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What gucefCORE knows of the Android application it runs in: the Java VM, the activity, and the directories of the
 *  application. The platform code of gucefCORE (special directories, clipboard, ...) resolves these itself;
 *  nothing outside of gucefCORE has to be told about them per feature.
 *
 *  The entry point of the application (gucefANDROIDGLUE) attaches the activity once, before anything else of GUCEF
 *  is used. Applications and modules never call Attach().
 */
class GUCEF_CORE_PUBLIC_CPP CAndroidPlatform
{
    public:

    /**
     *  @param vm the Java VM of the process
     *  @param activity the activity object, which has to stay valid until Detach()
     *  @param internalDataPath the internal data directory of the application (Context.getFilesDir())
     *  @param cacheDirPath the cache directory of the application, empty for a 'cache' directory in the data directory
     *  Also sets HOME and TMPDIR to match, as the system gives an application neither.
     *  @return false when an activity is attached already or the arguments are not usable
     */
    static bool Attach( JavaVM* vm, jobject activity, const CString& internalDataPath, const CString& cacheDirPath );

    static void Detach( void );

    static bool IsAttached( void );

    static JavaVM* GetJavaVM( void );

    static jobject GetActivity( void );

    /** The directory of the application for its data (home, app data and local app data directories) */
    static CString GetInternalDataPath( void );

    static CString GetCacheDirPath( void );

    /** The directory for the configuration of the application */
    static CString GetConfigDirPath( void );

    /** The directory the assets of the apk are extracted to: what $APPRESOURCEDIR$ is */
    static CString GetResourceDirPath( void );

    private:

    CAndroidPlatform( void );
    ~CAndroidPlatform();
    CAndroidPlatform( const CAndroidPlatform& src );
    CAndroidPlatform& operator=( const CAndroidPlatform& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CANDROIDPLATFORM_H ? */
