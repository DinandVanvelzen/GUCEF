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

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )

#include <string.h>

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

#include "android/gucefCORE_AndroidClipboard.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
AndroidClipboardSetUtf8( const char* utf8Text, UInt32 byteCount )
{GUCEF_TRACE;

    if ( GUCEF_NULL == utf8Text || !CAndroidPlatform::IsAttached() )
        return false;

    // ClipboardManager needs the thread of the user interface, which the activity takes care of
    CJniEnvScope jni( CAndroidPlatform::GetJavaVM() );
    jstring text = jni.NewJavaString( CString( utf8Text, byteCount ) );
    if ( GUCEF_NULL == text )
        return false;
    const bool result = jni.CallBooleanMethod( CAndroidPlatform::GetActivity(), "setClipboardText", "(Ljava/lang/String;)Z", text );
    jni.GetEnv()->DeleteLocalRef( text );
    return result;
}

/*-------------------------------------------------------------------------*/

bool
AndroidClipboardGetUtf8( char* dest, UInt32 size, UInt32 offset, UInt32& bytesWritten )
{GUCEF_TRACE;

    bytesWritten = 0;
    if ( GUCEF_NULL == dest || size < 2 || !CAndroidPlatform::IsAttached() )
        return false;

    CJniEnvScope jni( CAndroidPlatform::GetJavaVM() );
    const CString text = jni.CallStringMethod( CAndroidPlatform::GetActivity(), "getClipboardText", "()Ljava/lang/String;" );
    if ( text.IsNULLOrEmpty() )
        return false;

    const UInt32 textSize = text.ByteSize() - 1;
    if ( textSize <= offset )
        return false;

    UInt32 copySize = textSize - offset;
    if ( copySize > size-1 )
        copySize = size-1;
    memcpy( dest, text.C_String() + offset, copySize );
    dest[ copySize ] = '\0';
    bytesWritten = copySize;
    return true;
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
