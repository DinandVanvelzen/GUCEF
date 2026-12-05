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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_WEB_CMCPHTTPTRANSPORTSETTINGS_H
#include "gucefWEB_CMcpHttpTransportSettings.h"
#define GUCEF_WEB_CMCPHTTPTRANSPORTSETTINGS_H
#endif /* GUCEF_WEB_CMCPHTTPTRANSPORTSETTINGS_H ? */

#ifndef GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H
#include "gucefWEB_CMcpStreamableHttpTransport.h"
#define GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H
#endif /* GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H ? */

#ifndef GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H
#include "gucefWEB_CIMcpHttpAuthenticator.h"
#define GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H
#endif /* GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H ? */

#ifndef GUCEF_WEB_CMCPBEARERSETAUTHENTICATOR_H
#include "gucefWEB_CMcpBearerSetAuthenticator.h"
#define GUCEF_WEB_CMCPBEARERSETAUTHENTICATOR_H
#endif /* GUCEF_WEB_CMCPBEARERSETAUTHENTICATOR_H ? */

#ifndef GUCEF_WEB_CMCPHTTPSERVING_H
#include "gucefWEB_CMcpHttpServing.h"
#define GUCEF_WEB_CMCPHTTPSERVING_H
#endif /* GUCEF_WEB_CMCPHTTPSERVING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CMcpHttpListener::CMcpHttpListener( void )
    : listen()
    , tokenFile()
    , tls( false )
    , tlsCertificateChainFile()
    , tlsPrivateKeyFile()
    , allowedHosts()
    , tokenSetDir()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMcpHttpServing::SplitListen( const CORE::CString& listen, CORE::CString& address, UInt16& port )
{GUCEF_TRACE;

    const Int32 colon = listen.HasChar( ':', false );
    address = colon > 0 ? listen.SubstrToIndex( (UInt32) colon, true ) : CORE::CString::Empty;
    const UInt32 value = colon > 0 ? CORE::StringToUInt32( listen.CutChars( (UInt32) colon + 1, true ) ) : 0;
    port = value <= 65535 ? (UInt16) value : 0;
    return !address.IsNULLOrEmpty() && 0 != port;
}

/*-------------------------------------------------------------------------*/

COM::CIMcpTransportPtr
CMcpHttpServing::CreateTransport( const CMcpHttpListener& listener, CORE::CString& problem )
{GUCEF_TRACE;

    CMcpHttpTransportSettings settings;
    if ( !SplitListen( listener.listen, settings.bindAddress, settings.port ) )
    {
        problem = "\"" + listener.listen + "\" is not ADDRESS:PORT";
        return COM::CIMcpTransportPtr();
    }
    if ( listener.tls )
    {
        settings.tls.SetCertificateChainPath( listener.tlsCertificateChainFile );
        settings.tls.SetPrivateKeyPath( listener.tlsPrivateKeyFile );
        settings.tls.AddAlpnProtocol( "http/1.1" );
        settings.allowedHosts.push_back( "localhost" );
        settings.allowedHosts.push_back( "127.0.0.1" );
        for ( size_t i=0; i<listener.allowedHosts.size(); ++i )
            settings.allowedHosts.push_back( listener.allowedHosts[ i ] );
    }

    COM::CIMcpTransportPtr transport = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( COM::CIMcpTransport::StreamableHttpTransportName );
    CIMcpHttpAuthenticatorPtr authenticator = CWebGlobal::Instance()->GetMcpHttpAuthenticatorFactory().Create( CIMcpHttpAuthenticator::StaticBearerAuthenticatorName );
    if ( transport.IsNULL() || authenticator.IsNULL() )
    {
        problem = "the streamable HTTP transport or its bearer authenticator is not available";
        return COM::CIMcpTransportPtr();
    }
    const char* tokenLabel = listener.tls ? "remote" : "local";
    CORE::CDataNode authenticatorConfig( GUCEF_DATATYPE_OBJECT );
    authenticatorConfig.SetAttribute( "bearerTokenFile", CORE::CVariant( listener.tokenFile ) );
    authenticatorConfig.SetAttribute( "tokenLabel", CORE::CVariant( tokenLabel ) );
    authenticator->LoadConfig( authenticatorConfig );

    if ( !listener.tokenSetDir.IsNULLOrEmpty() )
    {
        // the static authenticator makes the token file on a first start and refuses one that others can read
        if ( !authenticator->Prepare( problem ) )
            return COM::CIMcpTransportPtr();
        authenticator = CWebGlobal::Instance()->GetMcpHttpAuthenticatorFactory().Create( CIMcpHttpAuthenticator::BearerSetAuthenticatorName );
        if ( authenticator.IsNULL() )
        {
            problem = "the bearer token set authenticator is not available";
            return COM::CIMcpTransportPtr();
        }
        CMcpBearerSetAuthenticator* tokenSet = static_cast< CMcpBearerSetAuthenticator* >( authenticator.GetPointerAlways() );
        tokenSet->AddEntry( tokenLabel, listener.tokenFile, CORE::CString::StringVector() );
        tokenSet->SetTokenSetDir( listener.tokenSetDir );
    }

    CMcpStreamableHttpTransport* http = static_cast< CMcpStreamableHttpTransport* >( transport.GetPointerAlways() );
    http->SetSettings( settings );
    http->SetAuthenticator( authenticator );
    return transport;
}

/*-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
