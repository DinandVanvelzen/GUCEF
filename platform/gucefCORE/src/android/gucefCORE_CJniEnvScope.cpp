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

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "android/gucefCORE_CJniEnvScope.h"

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

/** UTF-8 to UTF-16, the characters beyond the first plane as surrogate pairs. Invalid input is replaced with U+FFFD. */
void
Utf8ToUtf16( const char* utf8, GUCEF::vector< jchar >& utf16 )
{
    const unsigned char* p = reinterpret_cast< const unsigned char* >( utf8 );
    while ( *p != 0 )
    {
        unsigned int codePoint = 0xFFFD;
        int extra = 0;
        if ( *p < 0x80 )                { codePoint = *p; extra = 0; }
        else if ( ( *p & 0xE0 ) == 0xC0 ) { codePoint = *p & 0x1F; extra = 1; }
        else if ( ( *p & 0xF0 ) == 0xE0 ) { codePoint = *p & 0x0F; extra = 2; }
        else if ( ( *p & 0xF8 ) == 0xF0 ) { codePoint = *p & 0x07; extra = 3; }
        else                            { ++p; utf16.push_back( 0xFFFD ); continue; }
        ++p;
        bool valid = true;
        for ( int i=0; i<extra; ++i )
        {
            if ( ( *p & 0xC0 ) != 0x80 ) { valid = false; break; }
            codePoint = ( codePoint << 6 ) | ( *p & 0x3F );
            ++p;
        }
        if ( !valid || codePoint > 0x10FFFF || ( codePoint >= 0xD800 && codePoint <= 0xDFFF ) )
            codePoint = 0xFFFD;

        if ( codePoint >= 0x10000 )
        {
            codePoint -= 0x10000;
            utf16.push_back( (jchar) ( 0xD800 + ( codePoint >> 10 ) ) );
            utf16.push_back( (jchar) ( 0xDC00 + ( codePoint & 0x3FF ) ) );
        }
        else
        {
            utf16.push_back( (jchar) codePoint );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** UTF-16 to UTF-8, a lone surrogate becomes U+FFFD */
void
Utf16ToUtf8( const jchar* utf16, jsize length, GUCEF::vector< char >& utf8 )
{
    for ( jsize i=0; i<length; ++i )
    {
        unsigned int codePoint = utf16[ i ];
        if ( codePoint >= 0xD800 && codePoint <= 0xDBFF && i+1 < length && utf16[ i+1 ] >= 0xDC00 && utf16[ i+1 ] <= 0xDFFF )
        {
            codePoint = 0x10000 + ( ( codePoint - 0xD800 ) << 10 ) + ( utf16[ i+1 ] - 0xDC00 );
            ++i;
        }
        else if ( codePoint >= 0xD800 && codePoint <= 0xDFFF )
        {
            codePoint = 0xFFFD;
        }

        if ( codePoint < 0x80 )
        {
            utf8.push_back( (char) codePoint );
        }
        else if ( codePoint < 0x800 )
        {
            utf8.push_back( (char) ( 0xC0 | ( codePoint >> 6 ) ) );
            utf8.push_back( (char) ( 0x80 | ( codePoint & 0x3F ) ) );
        }
        else if ( codePoint < 0x10000 )
        {
            utf8.push_back( (char) ( 0xE0 | ( codePoint >> 12 ) ) );
            utf8.push_back( (char) ( 0x80 | ( ( codePoint >> 6 ) & 0x3F ) ) );
            utf8.push_back( (char) ( 0x80 | ( codePoint & 0x3F ) ) );
        }
        else
        {
            utf8.push_back( (char) ( 0xF0 | ( codePoint >> 18 ) ) );
            utf8.push_back( (char) ( 0x80 | ( ( codePoint >> 12 ) & 0x3F ) ) );
            utf8.push_back( (char) ( 0x80 | ( ( codePoint >> 6 ) & 0x3F ) ) );
            utf8.push_back( (char) ( 0x80 | ( codePoint & 0x3F ) ) );
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CJniEnvScope::CJniEnvScope( JavaVM* vm )
    : m_vm( vm )
    , m_env( NULL )
    , m_attached( false )
{GUCEF_TRACE;

    if ( NULL == m_vm )
        return;

    jint status = m_vm->GetEnv( reinterpret_cast< void** >( &m_env ), JNI_VERSION_1_6 );
    if ( JNI_EDETACHED == status )
    {
        if ( JNI_OK == m_vm->AttachCurrentThread( &m_env, NULL ) )
            m_attached = true;
        else
            m_env = NULL;
    }
    else if ( JNI_OK != status )
    {
        m_env = NULL;
    }
}

/*-------------------------------------------------------------------------*/

CJniEnvScope::~CJniEnvScope()
{GUCEF_TRACE;

    if ( m_attached && NULL != m_vm )
        m_vm->DetachCurrentThread();
}

/*-------------------------------------------------------------------------*/

JNIEnv*
CJniEnvScope::GetEnv( void ) const
{GUCEF_TRACE;

    return m_env;
}

/*-------------------------------------------------------------------------*/

bool
CJniEnvScope::CheckAndClearException( const char* what )
{GUCEF_TRACE;

    if ( NULL == m_env || JNI_FALSE == m_env->ExceptionCheck() )
        return false;

    m_env->ExceptionDescribe();     // goes to the Android log
    m_env->ExceptionClear();
    GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "JniEnvScope: Java exception in " << what );
    return true;
}

/*-------------------------------------------------------------------------*/

jstring
CJniEnvScope::NewJavaString( const CString& utf8 )
{GUCEF_TRACE;

    if ( NULL == m_env )
        return NULL;

    GUCEF::vector< jchar > utf16;
    Utf8ToUtf16( utf8.C_String(), utf16 );
    jstring result = m_env->NewString( utf16.empty() ? NULL : &utf16[ 0 ], (jsize) utf16.size() );
    CheckAndClearException( "NewString" );
    return result;
}

/*-------------------------------------------------------------------------*/

CString
CJniEnvScope::ToUtf8String( jstring javaString )
{GUCEF_TRACE;

    if ( NULL == m_env || NULL == javaString )
        return CString();

    const jsize length = m_env->GetStringLength( javaString );
    const jchar* chars = m_env->GetStringChars( javaString, NULL );
    if ( NULL == chars )
    {
        CheckAndClearException( "GetStringChars" );
        return CString();
    }

    GUCEF::vector< char > utf8;
    Utf16ToUtf8( chars, length, utf8 );
    m_env->ReleaseStringChars( javaString, chars );
    utf8.push_back( '\0' );
    return CString( &utf8[ 0 ] );
}

/*-------------------------------------------------------------------------*/

CString
CJniEnvScope::CallStringMethod( jobject object, const char* name, const char* signature, jstring argument )
{GUCEF_TRACE;

    if ( NULL == m_env || NULL == object )
        return CString();

    jclass objectClass = m_env->GetObjectClass( object );
    jmethodID method = NULL != objectClass ? m_env->GetMethodID( objectClass, name, signature ) : NULL;
    if ( NULL == method )
    {
        CheckAndClearException( name );
        if ( NULL != objectClass )
            m_env->DeleteLocalRef( objectClass );
        return CString();
    }

    jstring result = static_cast< jstring >( NULL != argument ? m_env->CallObjectMethod( object, method, argument ) : m_env->CallObjectMethod( object, method ) );
    CString text;
    if ( !CheckAndClearException( name ) && NULL != result )
        text = ToUtf8String( result );
    if ( NULL != result )
        m_env->DeleteLocalRef( result );
    m_env->DeleteLocalRef( objectClass );
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CJniEnvScope::CallBooleanMethod( jobject object, const char* name, const char* signature, jstring argument )
{GUCEF_TRACE;

    if ( NULL == m_env || NULL == object )
        return false;

    jclass objectClass = m_env->GetObjectClass( object );
    jmethodID method = NULL != objectClass ? m_env->GetMethodID( objectClass, name, signature ) : NULL;
    if ( NULL == method )
    {
        CheckAndClearException( name );
        if ( NULL != objectClass )
            m_env->DeleteLocalRef( objectClass );
        return false;
    }

    jboolean result = NULL != argument ? m_env->CallBooleanMethod( object, method, argument ) : m_env->CallBooleanMethod( object, method );
    const bool failed = CheckAndClearException( name );
    m_env->DeleteLocalRef( objectClass );
    return !failed && JNI_FALSE != result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
