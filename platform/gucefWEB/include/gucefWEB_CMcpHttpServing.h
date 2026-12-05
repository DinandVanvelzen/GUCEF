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

#ifndef GUCEF_WEB_CMCPHTTPSERVING_H
#define GUCEF_WEB_CMCPHTTPSERVING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_COM_CIMCPTRANSPORT_H
#include "gucefCOM_CIMcpTransport.h"
#define GUCEF_COM_CIMCPTRANSPORT_H
#endif /* GUCEF_COM_CIMCPTRANSPORT_H ? */

#ifndef GUCEF_WEB_MACROS_H
#include "gucefWEB_macros.h"
#define GUCEF_WEB_MACROS_H
#endif /* GUCEF_WEB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One listener of an MCP server that serves streamable HTTP to clients which present a bearer token */
class GUCEF_WEB_PUBLIC_CPP CMcpHttpListener
{
    public:

    CMcpHttpListener( void );

    CORE::CString listen;                       /**< ADDRESS:PORT */
    CORE::CString tokenFile;                    /**< holds the bearer token clients present */
    bool tls;                                   /**< for clients on other machines: HTTPS, and the host names they use are checked */
    CORE::CString tlsCertificateChainFile;      /**< with 'tls' */
    CORE::CString tlsPrivateKeyFile;            /**< with 'tls' */
    std::vector< CORE::CString > allowedHosts;  /**< with 'tls': the names clients use for this machine besides localhost */
    CORE::CString tokenSetDir;                  /**< when set: also the caller tokens of this directory, see CMcpBearerSetAuthenticator */
};

/*-------------------------------------------------------------------------*/

/** Sets up the HTTP listeners of an MCP server application */
class GUCEF_WEB_PUBLIC_CPP CMcpHttpServing
{
    public:

    /** @return false when 'listen' is not ADDRESS:PORT with a port of 1 to 65535 */
    static bool SplitListen( const CORE::CString& listen, CORE::CString& address, UInt16& port );

    /**
     *  The streamable HTTP transport of a listener with the bearer token authenticator over its token file. The
     *  principal's token is labelled "local" without TLS and "remote" with it. With a token set directory the
     *  authenticator is a bearer token set of that token and the caller tokens of the directory, each its own principal;
     *  the token file is made as the static bearer authenticator makes it when it does not exist
     *  @return a null pointer with the reason in 'problem' when it cannot be set up
     */
    static COM::CIMcpTransportPtr CreateTransport( const CMcpHttpListener& listener, CORE::CString& problem );
};

/*-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_WEB_CMCPHTTPSERVING_H ? */
