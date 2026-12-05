/*
 *  AssetWorkbenchLib: the authenticator of the agent access over HTTP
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

#include "AssetWorkbenchLib_CWorkbenchAgentAuthenticator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const CORE::CString CWorkbenchAgentAuthenticator::AuthenticatorName = "workbench-agent";
const CORE::CString CWorkbenchAgentAuthenticator::UserAgentScopePrefix = "user-agent:";

/*-------------------------------------------------------------------------*/

CWorkbenchAgentAuthenticator::CWorkbenchAgentAuthenticator( void )
    : WEB::CIMcpHttpAuthenticator()
    , m_bearer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentAuthenticator::~CWorkbenchAgentAuthenticator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAuthenticator::SetTokenFile( const CORE::CString& tokenFile )
{GUCEF_TRACE;

    m_bearer.SetTokenFile( tokenFile );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAuthenticator::SetTokenLabel( const CORE::CString& label )
{GUCEF_TRACE;

    m_bearer.SetTokenLabel( label );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentAuthenticator::GetProductName( const CORE::CString& userAgent )
{GUCEF_TRACE;

    const char* text = userAgent.C_String();
    const UInt32 bytes = userAgent.ByteSize() > 0 ? userAgent.ByteSize() - 1 : 0;
    CORE::CString name;
    for ( UInt32 i=0; i<bytes && name.ByteSize() <= 64; ++i )
    {
        const char c = text[ i ];
        if ( '/' == c || ' ' == c )
            break;
        if ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '.' == c || '_' == c || '-' == c )
            name += c;
    }
    return name;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAgentAuthenticator::GetAuthenticatorName( void ) const
{GUCEF_TRACE;

    return AuthenticatorName;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAuthenticator::Prepare( CORE::CString& problem )
{GUCEF_TRACE;

    return m_bearer.Prepare( problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAuthenticator::Authenticate( const WEB::CHttpRequestData& request ,
                                            COM::CMcpPrincipal& principal        ,
                                            WEB::CHttpResponseData& challenge    )
{GUCEF_TRACE;

    if ( !m_bearer.Authenticate( request, principal, challenge ) )
        return false;
    WEB::CHttpRequestData::TStringMap::const_iterator agent = request.otherHeaders.find( "user-agent" );
    if ( agent != request.otherHeaders.end() )
    {
        const CORE::CString name = GetProductName( (*agent).second );
        if ( !name.IsNULLOrEmpty() )
            principal.scopes.push_back( UserAgentScopePrefix + name );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAuthenticator::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    return m_bearer.SaveConfig( cfg );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAuthenticator::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    return m_bearer.LoadConfig( cfg );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAgentAuthenticator::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchAgentAuthenticator";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
