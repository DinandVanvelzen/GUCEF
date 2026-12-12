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

#ifndef GUCEF_CORE_CJNIENVSCOPE_H
#define GUCEF_CORE_CJNIENVSCOPE_H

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
 *  The JNIEnv of the calling thread: the one it has already, else the thread is attached for the life of the scope.
 *  The methods of the activity are called through its object, with the class of that object (GetObjectClass):
 *  FindClass does not see the classes of the application from a thread the native code started.
 *  No C++ exception crosses JNI: every call checks for a Java exception, logs and clears it.
 */
class GUCEF_CORE_PUBLIC_CPP CJniEnvScope
{
    public:

    explicit CJniEnvScope( JavaVM* vm );

    ~CJniEnvScope();

    /** NULL when the thread could not be attached */
    JNIEnv* GetEnv( void ) const;

    /** Checks for a pending Java exception: logs it, clears it, and tells whether there was one */
    bool CheckAndClearException( const char* what );

    /** String <-> UTF-8 as the C++ side has it. Java strings are UTF-16, so supplementary characters (emoji) are surrogate pairs. */
    jstring NewJavaString( const CString& utf8 );

    CString ToUtf8String( jstring javaString );

    /** Calls a method of the activity that returns a String (empty on failure) */
    CString CallStringMethod( jobject object, const char* name, const char* signature, jstring argument = NULL );

    /** Calls a method of the activity that returns a boolean (false on failure) */
    bool CallBooleanMethod( jobject object, const char* name, const char* signature, jstring argument = NULL );

    private:

    CJniEnvScope( const CJniEnvScope& src );
    CJniEnvScope& operator=( const CJniEnvScope& src );

    JavaVM* m_vm;
    JNIEnv* m_env;
    bool m_attached;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CJNIENVSCOPE_H ? */
