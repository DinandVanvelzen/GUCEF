/*
 *  gucefWEB: GUCEF module providing Web application functionality
 *  for standardized protocols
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

#include "gucefWEB_CIMcpHttpAuthenticator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CIMcpHttpAuthenticator::StaticBearerAuthenticatorName = "static-bearer";
const CORE::CString CIMcpHttpAuthenticator::BearerSetAuthenticatorName = "bearer-set";
const CORE::CString CIMcpHttpAuthenticator::NoAuthenticatorName = "none";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIMcpHttpAuthenticator::CIMcpHttpAuthenticator( void )
    : CORE::CIConfigurable()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIMcpHttpAuthenticator::~CIMcpHttpAuthenticator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIMcpHttpAuthenticator::HasTokenInQuery( const CORE::CString& queryText )
{GUCEF_TRACE;

    if ( queryText.IsNULLOrEmpty() )
        return false;
    CORE::CString::StringVector parameters = queryText.ParseElements( '&', false );
    for ( size_t i=0; i<parameters.size(); ++i )
    {
        CORE::CString name = parameters[ i ].SubstrToChar( '=', true );
        if ( name.Equals( "access_token", false ) || name.Equals( "token", false ) || name.Equals( "bearer", false ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIMcpHttpAuthenticator::IsBearerToken68( const char* text, UInt32 sizeInBytes )
{GUCEF_TRACE;

    if ( 0 == sizeInBytes )
        return false;
    UInt32 i = 0;
    for ( ; i<sizeInBytes; ++i )
    {
        const char c = text[ i ];
        if ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) ||
             '-' == c || '.' == c || '_' == c || '~' == c || '+' == c || '/' == c )
            continue;
        break;
    }
    if ( 0 == i )
        return false;
    for ( ; i<sizeInBytes; ++i )
        if ( '=' != text[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIMcpHttpAuthenticator::GetBearerToken( const CHttpRequestData& request ,
                                        CORE::CString& token            ,
                                        CHttpResponseData& challenge    )
{GUCEF_TRACE;

    if ( HasTokenInQuery( request.requestUriParams ) )
    {
        challenge.statusCode = 400;
        challenge.otherHeaders[ "WWW-Authenticate" ] = "Bearer error=\"invalid_request\", error_description=\"the token must not be in the query\"";
        return false;
    }

    CHttpRequestData::TStringMap::const_iterator header = request.otherHeaders.find( "authorization" );
    if ( header == request.otherHeaders.end() )
    {
        // no credentials at all: the challenge has no error code (RFC 6750 3.1)
        challenge.statusCode = 401;
        challenge.otherHeaders[ "WWW-Authenticate" ] = "Bearer";
        return false;
    }

    const CORE::CString& value = (*header).second;
    const char* text = value.C_String();
    const UInt32 size = ( value.ByteSize() > 0 ? value.ByteSize() - 1 : 0 );
    if ( size > 7 && ' ' == text[ 6 ] && value.SubstrToIndex( 6, true ).Equals( "bearer", false ) )
    {
        UInt32 start = 7;
        while ( start < size && ' ' == text[ start ] )
            ++start;
        if ( IsBearerToken68( text + start, size - start ) )
        {
            token = CORE::CString( text + start, size - start );
            return true;
        }
    }
    challenge.statusCode = 401;
    challenge.otherHeaders[ "WWW-Authenticate" ] = "Bearer error=\"invalid_token\"";
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CIMcpHttpAuthenticator::GetTokenOfFileContent( const CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    const char* text = static_cast< const char* >( content.GetConstBufferPtr() );
    UInt32 begin = 0;
    UInt32 end = content.GetDataSize();
    while ( begin < end && ( ' ' == text[ begin ] || '\t' == text[ begin ] || '\r' == text[ begin ] || '\n' == text[ begin ] ) )
        ++begin;
    while ( end > begin && ( ' ' == text[ end-1 ] || '\t' == text[ end-1 ] || '\r' == text[ end-1 ] || '\n' == text[ end-1 ] ) )
        --end;
    if ( end > begin )
        return CORE::CString( text + begin, end - begin );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
