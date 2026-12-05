/*
 *  gucefCOM: GUCEF module providing communication implementations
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

#ifndef GUCEF_COM_CMCPCLIENTSETTINGS_H
#define GUCEF_COM_CMCPCLIENTSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_COM_MACROS_H
#include "gucefCOM_macros.h"
#define GUCEF_COM_MACROS_H
#endif /* GUCEF_COM_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The settings of a CMcpClient: which MCP server it talks to and how.
 *
 *  The bearer token is never part of the settings: tokenFile names the file that holds it. The client reads the file
 *  when it changed since the last request and keeps the token in memory only.
 *  The TLS peer is always verified. With caBundlePath set only the authorities in that file are trusted (pinning to
 *  a private CA); without it the trust store of the system is used.
 */
class GUCEF_COM_PUBLIC_CPP CMcpClientSettings : public CORE::CIConfigurable
{
    public:

    static const CORE::CString TokenFileModeOwnerOnly;      /**< "owner-only": the file is checked as CORE::ReadOwnerOnlyFile() does */
    static const CORE::CString TokenFileModeMountedSecret;  /**< "mounted-secret": a secret volume, checked as CORE::ReadMountedSecretFile() does */

    CORE::CString transportType;        /**< the name of the transport in the client transport factory of CComGlobal, default "streamable-http" */
    CORE::CString url;                  /**< the MCP endpoint, "https://host:port/mcp", or "tcp://host:port" and "tls://host:port" for "tcp" */
    CORE::CString command;              /**< "stdio": the program of the server */
    CORE::CString::StringVector commandArguments;  /**< "stdio": its arguments */
    CORE::CString::StringVector protocolVersions;  /**< the revisions the client may speak, of those registered; empty: all that are on by default */
    CORE::CString caBundlePath;         /**< PEM file of the only authorities that are trusted for https; empty: the trust store of the system */
    CORE::CString tokenFile;            /**< the file with the bearer token; empty: requests carry no Authorization */
    CORE::CString tokenFileMode;        /**< TokenFileModeOwnerOnly (default) or TokenFileModeMountedSecret */
    UInt32 connectTimeoutMs;            /**< default 10000 */
    UInt32 requestTimeoutMs;            /**< default 30000: the deadline of one request, its answer included */
    UInt32 maxResponseBytes;            /**< default 1048576: a larger response body is refused */
    UInt32 maxListPages;                /**< default 100: the most pages of tools/list that are followed */
    bool allowPlainHttp;                /**< default false: http:// only to a loopback host; true allows plain HTTP to any host */
    bool requestProgress;               /**< default false: tools/call asks for progress notifications, which keep the response stream of a long call active; the client reads past them to the response */
    CORE::CString threadPoolName;       /**< the pool of the task manager the asynchronous calls run on, default "mcp-client" */
    CORE::CString clientName;           /**< the client identity in _meta, default "gucef-mcp-client" */
    CORE::CString clientVersion;        /**< default "1.0" */

    CMcpClientSettings( void );

    CMcpClientSettings( const CMcpClientSettings& src );

    virtual ~CMcpClientSettings() GUCEF_VIRTUAL_OVERRIDE;

    CMcpClientSettings& operator=( const CMcpClientSettings& src );

    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Reads the keys that are there; settings that are not usable are refused and change nothing */
    virtual bool LoadConfig( const CORE::CDataNode& cfg ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the settings can be used, with the reason when not */
    bool IsUsable( CORE::CString& problem ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPCLIENTSETTINGS_H ? */
