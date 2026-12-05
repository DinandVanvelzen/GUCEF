/*
 *  pluginglueEPIC: Library that detects the Epic Games launcher, the games installed through it and how it started a game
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

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

#include "pluginglueEPIC_CEpicLaunchArguments.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CEpicLaunchArguments::MaxCommandLineBytes;
const UInt32 CEpicLaunchArguments::MaxTokenBytes;
const UInt32 CEpicLaunchArguments::MaxValueBytes;
const UInt32 CEpicLaunchArguments::MaxSecretBytes;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

enum EArgumentKind
{
    ARGUMENT_OTHER = 0      ,
    ARGUMENT_EPICAPP        ,
    ARGUMENT_EPICENV        ,
    ARGUMENT_EPICUSERNAME   ,
    ARGUMENT_EPICUSERID     ,
    ARGUMENT_EPICLOCALE     ,
    ARGUMENT_AUTH_TYPE      ,
    ARGUMENT_AUTH_LOGIN     ,
    ARGUMENT_AUTH_PASSWORD  ,
    ARGUMENT_EPICPORTAL
};

/** Splits a command line into arguments the way CommandLineToArgvW() does, into a buffer that is wiped when it is cleared */
class CCommandLineTokenizer
{
    public:

    CCommandLineTokenizer( const char* text, size_t size )
        : m_text( text ), m_size( size ), m_pos( 0 ), m_token( CEpicLaunchArguments::MaxTokenBytes ), m_overflow( false ), m_rawBegin( 0 ), m_rawEnd( 0 )
    {}

    /** The next argument is in GetToken(); false at the end of the text */
    bool Next( void )
    {
        m_token.Clear();
        m_overflow = false;
        while ( m_pos < m_size && IsBlank( m_text[ m_pos ] ) )
            ++m_pos;
        if ( m_pos >= m_size )
            return false;

        m_rawBegin = m_pos;
        bool inQuotes = false;
        while ( m_pos < m_size )
        {
            const char c = m_text[ m_pos ];
            if ( !inQuotes && IsBlank( c ) )
                break;
            if ( '\\' == c )
            {
                size_t backslashes = 0;
                while ( m_pos < m_size && '\\' == m_text[ m_pos ] )
                {
                    ++backslashes;
                    ++m_pos;
                }
                if ( m_pos < m_size && '"' == m_text[ m_pos ] )
                {
                    Append( '\\', backslashes / 2 );
                    if ( 1 == backslashes % 2 )
                    {
                        Append( '"', 1 );
                        ++m_pos;
                    }
                }
                else
                    Append( '\\', backslashes );
                continue;
            }
            if ( '"' == c )
            {
                if ( inQuotes && m_pos + 1 < m_size && '"' == m_text[ m_pos + 1 ] )
                {
                    Append( '"', 1 );
                    m_pos += 2;
                    continue;
                }
                inQuotes = !inQuotes;
                ++m_pos;
                continue;
            }
            Append( c, 1 );
            ++m_pos;
        }
        m_rawEnd = m_pos;
        return true;
    }

    const CORE::CSecureBuffer& GetToken( void ) const { return m_token; }

    /** The argument did not fit in the buffer: what is in it is the start of it */
    bool IsTruncated( void ) const { return m_overflow; }

    size_t GetRawBegin( void ) const { return m_rawBegin; }

    size_t GetRawEnd( void ) const { return m_rawEnd; }

    private:

    CCommandLineTokenizer( const CCommandLineTokenizer& src );
    CCommandLineTokenizer& operator=( const CCommandLineTokenizer& src );

    static bool IsBlank( char c ) { return ' ' == c || '\t' == c || '\r' == c || '\n' == c; }

    void Append( char c, size_t count )
    {
        for ( size_t i=0; i<count; ++i )
        {
            if ( !m_token.Append( &c, 1 ) )
                m_overflow = true;
        }
    }

    const char* m_text;
    size_t m_size;
    size_t m_pos;
    CORE::CSecureBuffer m_token;
    bool m_overflow;
    size_t m_rawBegin;
    size_t m_rawEnd;
};

/** Whether the name of the argument (the bytes after the dash up to the end or the equals sign) is the name, without regard to case */
static bool
NameIs( const UInt8* name, size_t nameBytes, const char* wanted )
{
    if ( strlen( wanted ) != nameBytes )
        return false;
    for ( size_t i=0; i<nameBytes; ++i )
    {
        char c = (char) name[ i ];
        if ( c >= 'A' && c <= 'Z' )
            c = (char)( c - 'A' + 'a' );
        if ( c != wanted[ i ] )
            return false;
    }
    return true;
}

/** Which of the arguments the token is, and where its value starts (valueBytes is 0 and value is the end when there is no value) */
static EArgumentKind
Classify( const CORE::CSecureBuffer& token, const UInt8*& value, size_t& valueBytes, bool& hasValue )
{
    value = GUCEF_NULL;
    valueBytes = 0;
    hasValue = false;
    const UInt8* data = token.GetData();
    const size_t size = token.GetSize();
    if ( size < 2 || '-' != data[ 0 ] )
        return ARGUMENT_OTHER;

    size_t nameEnd = 1;
    while ( nameEnd < size && '=' != data[ nameEnd ] )
        ++nameEnd;
    const UInt8* name = data + 1;
    const size_t nameBytes = nameEnd - 1;
    if ( nameEnd < size )
    {
        hasValue = true;
        value = data + nameEnd + 1;
        valueBytes = size - nameEnd - 1;
    }

    if ( NameIs( name, nameBytes, "epicapp" ) )        return ARGUMENT_EPICAPP;
    if ( NameIs( name, nameBytes, "epicenv" ) )        return ARGUMENT_EPICENV;
    if ( NameIs( name, nameBytes, "epicusername" ) )   return ARGUMENT_EPICUSERNAME;
    if ( NameIs( name, nameBytes, "epicuserid" ) )     return ARGUMENT_EPICUSERID;
    if ( NameIs( name, nameBytes, "epiclocale" ) )     return ARGUMENT_EPICLOCALE;
    if ( NameIs( name, nameBytes, "auth_type" ) )      return ARGUMENT_AUTH_TYPE;
    if ( NameIs( name, nameBytes, "auth_login" ) )     return ARGUMENT_AUTH_LOGIN;
    if ( NameIs( name, nameBytes, "auth_password" ) )  return ARGUMENT_AUTH_PASSWORD;
    if ( NameIs( name, nameBytes, "epicportal" ) )     return ARGUMENT_EPICPORTAL;
    return ARGUMENT_OTHER;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEpicLaunchArguments::CEpicLaunchArguments( void )
    : appName()
    , environment()
    , userName()
    , userId()
    , locale()
    , authType()
    , authLogin()
    , epicPortal( false )
    , m_authPasswordRejected( false )
    , m_authPassword( MaxSecretBytes )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEpicLaunchArguments::CEpicLaunchArguments( const CEpicLaunchArguments& src )
    : appName( src.appName )
    , environment( src.environment )
    , userName( src.userName )
    , userId( src.userId )
    , locale( src.locale )
    , authType( src.authType )
    , authLogin( src.authLogin )
    , epicPortal( src.epicPortal )
    , m_authPasswordRejected( src.m_authPasswordRejected )
    , m_authPassword( src.m_authPassword )
{GUCEF_TRACE;

    // the copy of a secret buffer is as large as its content: give it the room of the original again
    m_authPassword.SetCapacity( MaxSecretBytes );
}

/*-------------------------------------------------------------------------*/

CEpicLaunchArguments::~CEpicLaunchArguments()
{GUCEF_TRACE;

    // the secret buffer wipes itself; the texts of the other arguments are not secret
}

/*-------------------------------------------------------------------------*/

CEpicLaunchArguments&
CEpicLaunchArguments::operator=( const CEpicLaunchArguments& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        appName = src.appName;
        environment = src.environment;
        userName = src.userName;
        userId = src.userId;
        locale = src.locale;
        authType = src.authType;
        authLogin = src.authLogin;
        epicPortal = src.epicPortal;
        m_authPasswordRejected = src.m_authPasswordRejected;
        m_authPassword.CopyFrom( src.m_authPassword );
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CEpicLaunchArguments::Clear( void )
{GUCEF_TRACE;

    appName.Clear();
    environment.Clear();
    userName.Clear();
    userId.Clear();
    locale.Clear();
    authType.Clear();
    authLogin.Clear();
    epicPortal = false;
    m_authPasswordRejected = false;
    m_authPassword.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CEpicLaunchArguments::Parse( const CORE::CString& commandLine )
{GUCEF_TRACE;

    Clear();
    const UInt32 bytes = commandLine.ByteSize() > 0 ? commandLine.ByteSize() - 1 : 0;
    if ( 0 == bytes || bytes > MaxCommandLineBytes )
        return false;

    bool seen[ ARGUMENT_EPICPORTAL + 1 ];
    for ( size_t i=0; i<sizeof( seen ) / sizeof( seen[ 0 ] ); ++i )
        seen[ i ] = false;

    bool found = false;
    CCommandLineTokenizer tokenizer( commandLine.C_String(), bytes );
    while ( tokenizer.Next() )
    {
        const UInt8* value = GUCEF_NULL;
        size_t valueBytes = 0;
        bool hasValue = false;
        const EArgumentKind kind = Classify( tokenizer.GetToken(), value, valueBytes, hasValue );
        if ( ARGUMENT_OTHER == kind || seen[ kind ] )
            continue;
        seen[ kind ] = true;
        found = true;

        if ( ARGUMENT_AUTH_PASSWORD == kind )
        {
            // straight from the argument into the buffer that wipes itself: no string of this value is made
            if ( !hasValue || 0 == valueBytes )
                continue;
            if ( tokenizer.IsTruncated() || valueBytes > MaxSecretBytes || !m_authPassword.Assign( value, (UInt32) valueBytes ) )
            {
                m_authPassword.Clear();
                m_authPasswordRejected = true;
            }
            continue;
        }
        if ( ARGUMENT_EPICPORTAL == kind )
        {
            epicPortal = true;
            continue;
        }
        if ( tokenizer.IsTruncated() )
            continue;

        const CORE::CString text = hasValue ? MakeSafeText( CORE::CString( (const char*) value, (UInt32) valueBytes ), MaxValueBytes ) : CORE::CString::Empty;
        switch ( kind )
        {
            case ARGUMENT_EPICAPP:          appName = text; break;
            case ARGUMENT_EPICENV:          environment = text; break;
            case ARGUMENT_EPICUSERNAME:     userName = text; break;
            case ARGUMENT_EPICUSERID:       userId = text; break;
            case ARGUMENT_EPICLOCALE:       locale = text; break;
            case ARGUMENT_AUTH_TYPE:        authType = text; break;
            case ARGUMENT_AUTH_LOGIN:       authLogin = text; break;
            default:                        break;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CEpicLaunchArguments::IsLaunchedByEpic( void ) const
{GUCEF_TRACE;

    return !appName.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CEpicLaunchArguments::HasAuthPassword( void ) const
{GUCEF_TRACE;

    return !m_authPassword.IsEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CEpicLaunchArguments::IsAuthPasswordRejected( void ) const
{GUCEF_TRACE;

    return m_authPasswordRejected;
}

/*-------------------------------------------------------------------------*/

bool
CEpicLaunchArguments::HasExchangeCode( void ) const
{GUCEF_TRACE;

    return EqualsNoCase( authType, "exchangecode" ) && HasAuthPassword();
}

/*-------------------------------------------------------------------------*/

const CORE::CSecureBuffer&
CEpicLaunchArguments::GetAuthPassword( void ) const
{GUCEF_TRACE;

    return m_authPassword;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEpicLaunchArguments::RedactSecrets( const CORE::CString& commandLine )
{GUCEF_TRACE;

    const UInt32 bytes = commandLine.ByteSize() > 0 ? commandLine.ByteSize() - 1 : 0;
    if ( 0 == bytes )
        return CORE::CString::Empty;

    static const char replacement[] = "-AUTH_PASSWORD=***";
    const char* text = commandLine.C_String();

    // every argument is replaced by at most 18 bytes, so the result is at most 18 bytes per byte of the text
    char* result = GUCEF_NEW char[ (size_t) bytes * sizeof( replacement ) + 1 ];
    size_t out = 0;
    size_t copied = 0;

    CCommandLineTokenizer tokenizer( text, bytes );
    while ( tokenizer.Next() )
    {
        const UInt8* value = GUCEF_NULL;
        size_t valueBytes = 0;
        bool hasValue = false;
        if ( ARGUMENT_AUTH_PASSWORD != Classify( tokenizer.GetToken(), value, valueBytes, hasValue ) )
            continue;
        const size_t begin = tokenizer.GetRawBegin();
        memcpy( result + out, text + copied, begin - copied );
        out += begin - copied;
        memcpy( result + out, replacement, sizeof( replacement ) - 1 );
        out += sizeof( replacement ) - 1;
        copied = tokenizer.GetRawEnd();
    }
    memcpy( result + out, text + copied, bytes - copied );
    out += bytes - copied;
    result[ out ] = '\0';

    CORE::CString redacted( result, (UInt32) out );
    delete [] result;
    return redacted;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
