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

#include <string.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_COM_CIMCPTRANSPORT_H
#include "gucefCOM_CIMcpTransport.h"
#define GUCEF_COM_CIMCPTRANSPORT_H
#endif /* GUCEF_COM_CIMCPTRANSPORT_H ? */

#include "gucefWEB_CMcpStaticBearerAuthenticator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMcpStaticBearerAuthenticator::CMcpStaticBearerAuthenticator( void )
    : CIMcpHttpAuthenticator()
    , m_lock()
    , m_token()
    , m_tokenFile()
    , m_tokenLabel( "default" )
    , m_scopes()
    , m_prepared( false )
{GUCEF_TRACE;

    ::memset( m_tokenDigest, 0, sizeof( m_tokenDigest ) );
}

/*-------------------------------------------------------------------------*/

CMcpStaticBearerAuthenticator::~CMcpStaticBearerAuthenticator()
{GUCEF_TRACE;

    ::memset( m_tokenDigest, 0, sizeof( m_tokenDigest ) );
}

/*-------------------------------------------------------------------------*/

void CMcpStaticBearerAuthenticator::SetToken( const CORE::CString& token ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_token = token; }
CORE::CString CMcpStaticBearerAuthenticator::GetToken( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_token; }
void CMcpStaticBearerAuthenticator::SetTokenFile( const CORE::CString& tokenFile ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_tokenFile = tokenFile; }
const CORE::CString& CMcpStaticBearerAuthenticator::GetTokenFile( void ) const {GUCEF_TRACE; return m_tokenFile; }
void CMcpStaticBearerAuthenticator::SetTokenLabel( const CORE::CString& label ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_tokenLabel = label; }
void CMcpStaticBearerAuthenticator::SetScopes( const CORE::CString::StringVector& scopes ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_scopes = scopes; }

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpStaticBearerAuthenticator::GetAuthenticatorName( void ) const
{GUCEF_TRACE;

    return StaticBearerAuthenticatorName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpStaticBearerAuthenticator::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::WEB::CMcpStaticBearerAuthenticator";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStaticBearerAuthenticator::Prepare( CORE::CString& problem )
{GUCEF_TRACE;

    // the new state is built aside and swapped in at the end: a request meanwhile is checked against the old one
    CORE::CString token;
    CORE::CString tokenFile;
    {
        MT::CScopeMutex lock( m_lock );
        token = m_token;
        tokenFile = m_tokenFile;
    }
    const CORE::CString given = token;
    if ( token.IsNULLOrEmpty() && !tokenFile.IsNULLOrEmpty() )
    {
        // read only when nobody else can have put it there or read it; never through a symbolic link
        CORE::CDynamicBuffer content;
        CORE::CString fileProblem;
        bool missing = false;
        if ( CORE::ReadOwnerOnlyFile( tokenFile, content, fileProblem, &missing ) )
        {
            // the token without the white space around it, line endings included: files often end with one
            token = GetTokenOfFileContent( content );
        }
        else
        if ( !missing )
        {
            problem = "the bearer token file is refused: " + fileProblem;
            return PrepareFailed();
        }
        else
        {
            // a first start: a random token, in a new file that is the owner's only from its creation on
            UInt8 random[ 32 ];
            if ( !CORE::CRandom::GetRandomBytes( random, sizeof( random ) ) )
            {
                problem = "no random bytes are available for a token";
                return PrepareFailed();
            }
            CORE::CString generated;
            CORE::Base64UrlEncode( random, sizeof( random ), generated, false );
            ::memset( random, 0, sizeof( random ) );
            if ( !CORE::CreateOwnerOnlyFile( tokenFile, generated.C_String(), ( generated.ByteSize() > 0 ? generated.ByteSize() - 1 : 0 ), fileProblem ) )
            {
                problem = "the bearer token file cannot be made: " + fileProblem;
                return PrepareFailed();
            }
            token = generated;
        }
    }
    if ( token.IsNULLOrEmpty() )
    {
        problem = "a bearer token is required and there is neither a token nor a token file";
        return PrepareFailed();
    }
    if ( !IsBearerToken68( token.C_String(), ( token.ByteSize() > 0 ? token.ByteSize() - 1 : 0 ) ) )
    {
        problem = "the bearer token holds characters a bearer token cannot have";
        return PrepareFailed();
    }
    UInt8 digest[ 32 ];
    CORE::CSha256::Hash( token.C_String(), ( token.ByteSize() > 0 ? token.ByteSize() - 1 : 0 ), digest );
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_token == given )         // a SetToken() meanwhile stays for the next Prepare()
            m_token = token;
        ::memcpy( m_tokenDigest, digest, sizeof( m_tokenDigest ) );
        m_prepared = true;
    }
    ::memset( digest, 0, sizeof( digest ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStaticBearerAuthenticator::PrepareFailed( void )
{GUCEF_TRACE;

    // no token in use: every request is refused until a Prepare() succeeds
    MT::CScopeMutex lock( m_lock );
    m_prepared = false;
    ::memset( m_tokenDigest, 0, sizeof( m_tokenDigest ) );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStaticBearerAuthenticator::IsTokenValid( const CORE::CString& given ) const
{GUCEF_TRACE;

    // both sides are hashed first, so that the comparison takes the same time whatever the length of the given token
    UInt8 givenDigest[ 32 ];
    CORE::CSha256::Hash( given.C_String(), ( given.ByteSize() > 0 ? given.ByteSize() - 1 : 0 ), givenDigest );
    bool equal = false;
    bool prepared = false;
    {
        MT::CScopeMutex lock( m_lock );
        equal = CORE::CSha256::ConstantTimeEquals( givenDigest, m_tokenDigest, sizeof( givenDigest ) );
        prepared = m_prepared;
    }
    ::memset( givenDigest, 0, sizeof( givenDigest ) );
    return equal && prepared && !given.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CMcpStaticBearerAuthenticator::Authenticate( const CHttpRequestData& request ,
                                             COM::CMcpPrincipal& principal   ,
                                             CHttpResponseData& challenge    )
{GUCEF_TRACE;

    CORE::CString given;
    if ( !GetBearerToken( request, given, challenge ) )
        return false;
    if ( !IsTokenValid( given ) )
    {
        challenge.statusCode = 401;
        challenge.otherHeaders[ "WWW-Authenticate" ] = "Bearer error=\"invalid_token\"";
        return false;
    }

    MT::CScopeMutex lock( m_lock );
    principal.subject = "bearer:" + m_tokenLabel;
    principal.isAuthenticated = true;
    principal.scopes = m_scopes;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStaticBearerAuthenticator::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    cfg.SetAttribute( "authenticator", CORE::CVariant( StaticBearerAuthenticatorName ) );
    cfg.SetAttribute( "bearerTokenFile", CORE::CVariant( m_tokenFile ) );
    cfg.SetAttribute( "tokenLabel", CORE::CVariant( m_tokenLabel ) );
    CORE::CString scopes;
    for ( size_t i=0; i<m_scopes.size(); ++i )
    {
        if ( i > 0 )
            scopes += ',';
        scopes += m_scopes[ i ];
    }
    cfg.SetAttribute( "scopes", CORE::CVariant( scopes ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStaticBearerAuthenticator::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_tokenFile = cfg.GetAttributeValueOrChildValueByName( "bearerTokenFile" ).AsString( m_tokenFile, true );
    m_tokenLabel = cfg.GetAttributeValueOrChildValueByName( "tokenLabel" ).AsString( m_tokenLabel, true );
    CORE::CString::StringVector scopes;
    if ( cfg.GetStringListByName( "scopes", scopes ) )
        m_scopes = scopes;
    return true;
}

/*-------------------------------------------------------------------------*/

CMcpNoHttpAuthenticator::CMcpNoHttpAuthenticator( void )
    : CIMcpHttpAuthenticator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMcpNoHttpAuthenticator::~CMcpNoHttpAuthenticator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpNoHttpAuthenticator::GetAuthenticatorName( void ) const
{GUCEF_TRACE;

    return NoAuthenticatorName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpNoHttpAuthenticator::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::WEB::CMcpNoHttpAuthenticator";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CMcpNoHttpAuthenticator::Prepare( CORE::CString& problem )
{GUCEF_TRACE;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "McpStreamableHttpTransport: No authentication is required. Every process of this machine, and every web page whose origin is allowed, can use the server" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpNoHttpAuthenticator::Authenticate( const CHttpRequestData& request ,
                                       COM::CMcpPrincipal& principal   ,
                                       CHttpResponseData& challenge    )
{GUCEF_TRACE;

    principal.subject = "anonymous";
    principal.isAuthenticated = false;
    principal.scopes.clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpNoHttpAuthenticator::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    cfg.SetAttribute( "authenticator", CORE::CVariant( NoAuthenticatorName ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpNoHttpAuthenticator::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
