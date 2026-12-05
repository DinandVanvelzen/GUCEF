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

#ifndef GUCEF_COM_CMCPTRANSPORTSETUP_H
#define GUCEF_COM_CMCPTRANSPORTSETUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_COM_MACROS_H
#include "gucefCOM_macros.h"
#define GUCEF_COM_MACROS_H
#endif /* GUCEF_COM_MACROS_H ? */

#ifndef GUCEF_COM_CMCPSERVERSETTINGS_H
#include "gucefCOM_CMcpServerSettings.h"
#define GUCEF_COM_CMCPSERVERSETTINGS_H
#endif /* GUCEF_COM_CMCPSERVERSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      PREDEFINITIONS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

class CMcpServer;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The transports of an MCP server as its user asks for them, the same for every server application:
 *
 *      --mcp-config <file>                      a JSON file with the McpServer section: { "McpServer": { ... } }
 *      --mcp-transport <type>[,key=value,...]   one transport; may be repeated
 *
 *  The keys are those of the transport, so a transport that is registered later is usable without a change to this class
 *  or to an application. A value with ';' is a list. An application hands the two options to ConsumeArgument() while it
 *  reads its command line and then lets Apply() give what they ask for to its server, which makes the transports. Examples:
 *
 *      --mcp-transport stdio
 *      --mcp-transport streamable-http,port=8790,bearerTokenFile=/path/token
 *      --mcp-transport tcp,bindAddress=0.0.0.0,port=8791,tokenFile=/path/token,certificateChainPath=/c.pem,privateKeyPath=/k.pem
 */
class GUCEF_COM_PUBLIC_CPP CMcpTransportSetup
{
    public:

    static const CORE::CString ConfigOption;        /**< "--mcp-config" */
    static const CORE::CString TransportOption;     /**< "--mcp-transport" */

    CMcpTransportSetup( void );

    /** Whether 'argument' is one of the two options, which take a value */
    static bool IsOption( const CORE::CString& argument );

    /** Takes one of the two options with its value. False with the reason */
    bool ConsumeArgument( const CORE::CString& argument, const CORE::CString& value, CORE::CString& problem );

    /** Whether the options asked for anything */
    bool HasAny( void ) const;

    /**
     *  Loads the configuration file into 'settings' and adds the transports of the command line to those it has.
     *  False with the reason, also for a transport type that is not registered, naming those that are.
     */
    bool ApplyToSettings( CMcpServerSettings& settings, CORE::CString& problem ) const;

    /** ApplyToSettings() on the settings of a server, which then makes the transports. Nothing happens without options */
    bool Apply( CMcpServer& server, CORE::CString& problem ) const;

    /** "type[,key=value...]" as the configuration entry of a transport */
    static bool ParseTransport( const CORE::CString& text, CORE::CDataNode& entry, CORE::CString& problem );

    /** The lines an application adds to the help of its command line */
    static CORE::CString GetUsage( void );

    private:

    CORE::CString m_configFile;
    CORE::CString::StringVector m_transports;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPTRANSPORTSETUP_H ? */
