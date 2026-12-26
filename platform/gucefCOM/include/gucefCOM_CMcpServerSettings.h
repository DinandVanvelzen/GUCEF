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

#ifndef GUCEF_COM_CMCPSERVERSETTINGS_H
#define GUCEF_COM_CMCPSERVERSETTINGS_H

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

#ifndef GUCEF_COM_MCPTYPES_H
#include "gucefCOM_McpTypes.h"
#define GUCEF_COM_MCPTYPES_H
#endif /* GUCEF_COM_MCPTYPES_H ? */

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
 *  The configuration of a CMcpServer, section "McpServer". In config: the members by the same name as attributes or
 *  child values, the AEAD codec types comma separated, the transports as the child "Transports".
 */
class GUCEF_COM_PUBLIC_CPP CMcpServerSettings : public CORE::CIConfigurable
{
    public:

    typedef GUCEF::map< CORE::CString, bool > TRevisionSwitchMap;

    static const CORE::CString ConfigSectionName;       /**< "McpServer" */

    CORE::CString m_serverName;                   /**< _meta serverInfo name, "gucef-mcp-server" by default */
    CORE::CString m_serverTitle;
    CORE::CString m_serverVersion;                /**< "1.0.0" by default */
    CORE::CString m_instructions;                 /**< for the model, in server/discover and initialize; empty: none */
    bool m_includeServerInfo;                     /**< write _meta serverInfo on every modern result, default true */

    bool m_enableTools;                           /**< default true; a disabled registry answers -32601 */
    bool m_enableResources;
    bool m_enablePrompts;
    bool m_supportLegacy;                         /**< false: no revision with a handshake is served, whatever protocolRevisions says; default true */
    TRevisionSwitchMap m_protocolRevisions;       /**< the "ProtocolRevisions" child: version = on or off; a revision not named is as it is by default */

    UInt32 m_discoverTtlMs;                       /**< default 3600000 */
    UInt32 m_listTtlMs;                           /**< default 60000 */
    UInt32 m_pageSize;                            /**< default 200 */

    UInt32 m_maxMessageBytes;                     /**< default 4194304 */
    UInt32 m_maxJsonDepth;                        /**< default 64 */
    UInt32 m_maxInFlightPerChannel;               /**< default 16 */
    UInt32 m_maxInFlightTotal;                    /**< default 64 */
    UInt32 m_toolCallsPerSecond;                  /**< per principal, default 10; 0: no limit */
    UInt32 m_toolCallBurst;                       /**< default 20 */

    UInt32 m_progressMinIntervalMs;               /**< default 100 */
    UInt32 m_maxRequestDurationMs;                /**< default 300000, a tool can set its own */
    UInt32 m_cancelGraceMs;                       /**< default 2000 */

    UInt32 m_requestStateTtlMs;                   /**< default 600000 */
    CORE::CString m_requestStateKeyFile;          /**< empty: a random key per process */
    CORE::CString m_requestStateProtection;       /**< "auto" (default): AEAD when an AEAD codec is registered, else "hmac-sha256"; or "aead" */
    CORE::CString::StringVector m_requestStateAeadCodecs;   /**< the AEAD codec types tried in order */

    UInt32 m_maxSubscriptionsPerChannel;          /**< default 8 */
    UInt32 m_maxSubscriptionsTotal;               /**< default 64 */
    UInt32 m_maxResourceSubscriptionsPerListen;   /**< default 256 */
    UInt32 m_sseKeepAliveMs;                      /**< default 15000, for the Streamable HTTP transport */

    bool m_validateStructuredOutput;              /**< default true */
    CORE::CString m_threadPoolName;               /**< default "gucef.mcp" */
    bool m_stopOnStdinClosed;                     /**< default true, for the stdio transport */

    CORE::CDataNode m_transports;                 /**< the "Transports" child: one { type, ... } entry per transport */

    CMcpServerSettings( void );

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPSERVERSETTINGS_H ? */
