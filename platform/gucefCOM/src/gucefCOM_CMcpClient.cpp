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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_COM_MCPTYPES_H
#include "gucefCOM_McpTypes.h"
#define GUCEF_COM_MCPTYPES_H
#endif /* GUCEF_COM_MCPTYPES_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_COM_CMCPIMPLEMENTATIONINFO_H
#include "gucefCOM_CMcpImplementationInfo.h"
#define GUCEF_COM_CMCPIMPLEMENTATIONINFO_H
#endif /* GUCEF_COM_CMCPIMPLEMENTATIONINFO_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_COM_CMCPCLIENTTASKDATA_H
#include "gucefCOM_CMcpClientTaskData.h"
#define GUCEF_COM_CMCPCLIENTTASKDATA_H
#endif /* GUCEF_COM_CMCPCLIENTTASKDATA_H ? */

#ifndef GUCEF_COM_CMCPCLIENTTASKCONSUMER_H
#include "gucefCOM_CMcpClientTaskConsumer.h"
#define GUCEF_COM_CMCPCLIENTTASKCONSUMER_H
#endif /* GUCEF_COM_CMCPCLIENTTASKCONSUMER_H ? */

#ifndef GUCEF_COM_CMCPPROTOCOLREVISIONREGISTRY_H
#include "gucefCOM_CMcpProtocolRevisionRegistry.h"
#define GUCEF_COM_CMCPPROTOCOLREVISIONREGISTRY_H
#endif /* GUCEF_COM_CMCPPROTOCOLREVISIONREGISTRY_H ? */

#include "gucefCOM_CMcpClient.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The resolution of file modification times that is relied on: a file read within it of its change is read again */
const UInt64 TokenFileTimeResolutionInMs = 2000;

/** token68 of RFC 9110 11.2, the syntax of a bearer token (RFC 6750 2.1) */
bool
IsToken68( const CORE::CString& token )
{GUCEF_TRACE;

    const char* text = token.C_String();
    const UInt32 size = token.ByteSize() > 0 ? token.ByteSize() - 1 : 0;
    if ( 0 == size )
        return false;
    UInt32 i = 0;
    for ( ; i<size; ++i )
    {
        const char c = text[ i ];
        if ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) ||
             '-' == c || '.' == c || '_' == c || '~' == c || '+' == c || '/' == c )
            continue;
        break;
    }
    if ( 0 == i )
        return false;
    for ( ; i<size; ++i )
        if ( '=' != text[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The token of the content of a token file: without the white space around it */
CORE::CString
TokenOfFileContent( const CORE::CDynamicBuffer& content )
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

/*-------------------------------------------------------------------------*/

/** The message of a JSON-RPC error object in a response body, empty when the body holds none */
CORE::CString
ErrorMessageOfBody( const CORE::CString& body, Int32& code )
{GUCEF_TRACE;

    code = 0;
    CORE::CDataNode root;
    if ( body.IsNULLOrEmpty() || !CJsonRpcEndpoint::ParseJsonText( body, root ) )
        return CORE::CString::Empty;
    const CORE::CDataNode* error = CJsonRpcEndpoint::FindJsonMemberNode( root, "error" );
    if ( GUCEF_NULL == error )
        return CORE::CString::Empty;
    const CORE::CDataNode::TKeyValuePair* codeAttribute = error->GetAttribute( "code" );
    if ( GUCEF_NULL != codeAttribute )
        code = (*codeAttribute).second.AsInt32( 0 );
    const CORE::CDataNode::TKeyValuePair* message = error->GetAttribute( "message" );
    return GUCEF_NULL != message ? (*message).second.AsString() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** The value an argument has in a header: a JSON primitive as text */
bool
GetArgumentText( const CORE::CDataNode& arguments, const CORE::CString::StringVector& path, const CORE::CString& type, CORE::CString& text )
{GUCEF_TRACE;

    if ( path.empty() )
        return false;
    const CORE::CDataNode* node = &arguments;
    for ( size_t i=0; i+1<path.size(); ++i )
    {
        node = CJsonRpcEndpoint::FindJsonMemberNode( *node, path[ i ] );
        if ( GUCEF_NULL == node || GUCEF_DATATYPE_OBJECT != node->GetNodeType() )
            return false;
    }
    const CORE::CDataNode::TKeyValuePair* attribute = node->GetAttribute( path.back() );
    if ( GUCEF_NULL == attribute || ( (*attribute).second.IsNULLOrEmpty() && !(*attribute).second.IsString() ) )
        return false;
    const CORE::CVariant& value = (*attribute).second;
    if ( value.IsBoolean() )
        text = value.AsBool() ? "true" : "false";
    else
    if ( "integer" == type && value.IsFloat() )
        text = CORE::ToString( (Int64) value.AsFloat64() );
    else
        text = value.AsString();
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The JSON-RPC endpoint of the client and what it writes and answers. A call is written into 'captured' instead of
 *  being sent: the client hands it to its transport itself. What the endpoint writes while it processes a response
 *  (an error reply to something that was no response) is dropped, as the client answers no requests.
 *  Used under the endpoint lock of the client only.
 */
class CMcpClient::CEndpointBridge : public CORE::CObserver ,
                                    public CIJsonRpcTransport
{
    public:

    typedef CORE::CTEventHandlerFunctor< CEndpointBridge > TEventCallback;

    CJsonRpcEndpoint endpoint;
    bool capturing;
    CORE::CString captured;
    bool waiting;
    bool waitDone;
    CORE::CString waitIdText;
    SJsonRpcResponse waitResponse;

    CEndpointBridge( void )
        : CORE::CObserver()
        , CIJsonRpcTransport()
        , endpoint()
        , capturing( false )
        , captured()
        , waiting( false )
        , waitDone( false )
        , waitIdText()
        , waitResponse()
    {GUCEF_TRACE;

        endpoint.SetTransport( this );
        endpoint.SetAllowBatches( false );
        TEventCallback callback( this, &CEndpointBridge::OnResponse );
        SubscribeTo( &endpoint, CJsonRpcEndpoint::ResponseEvent, callback );
    }

    virtual ~CEndpointBridge() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
        endpoint.SetTransport( GUCEF_NULL );
    }

    virtual bool SendMessageText( const CORE::CString& messageText ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( capturing )
        {
            captured = messageText;
            capturing = false;
        }
        return true;
    }

    void OnResponse( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        const TJsonRpcResponseEventData* data = static_cast< const TJsonRpcResponseEventData* >( eventData );
        if ( GUCEF_NULL == data || !waiting || waitDone )
            return;
        const SJsonRpcResponse& response = data->GetData();
        if ( response.id.AsString() != waitIdText )
            return;
        waitResponse = response;
        waitDone = true;
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        static const CORE::CString classTypeName = "GUCEF::COM::CMcpClient::CEndpointBridge";
        return classTypeName;
    }

    private:

    CEndpointBridge( const CEndpointBridge& src );
    CEndpointBridge& operator=( const CEndpointBridge& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMcpClient::CMcpClient( void )
    : CORE::CTSharedObjCreator< CMcpClient, MT::CMutex >( this )
    , m_settingsLock()
    , m_settings()
    , m_hasSettings( false )
    , m_transport()
    , m_transportGiven( false )
    , m_nextProgressToken( 1 )
    , m_meta( GUCEF_DATATYPE_OBJECT )
    , m_endpointLock()
    , m_bridge( GUCEF_NULL )
    , m_tokenLock()
    , m_tokenFile()
    , m_token()
    , m_tokenProblem()
    , m_tokenStatKnown( false )
    , m_tokenReadInsideTimeResolution( false )
    , m_tokenFileSize( 0 )
    , m_tokenModifiedInMs( 0 )
    , m_negotiationLock()
    , m_revision()
    , m_sessionId()
    , m_toolsLock()
    , m_headerParams()
    , m_toolsListed( false )
{GUCEF_TRACE;

    m_bridge = GUCEF_NEW CEndpointBridge();
    BuildMeta( m_settings );
}

/*-------------------------------------------------------------------------*/

CMcpClient::~CMcpClient()
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_endpointLock );
        GUCEF_DELETE m_bridge;
        m_bridge = GUCEF_NULL;
    }
    {
        MT::CScopeMutex lock( m_tokenLock );
        m_token.Clear();
    }
}

/*-------------------------------------------------------------------------*/

CMcpClientPtr
CMcpClient::Create( void )
{GUCEF_TRACE;

    CMcpClient* client = GUCEF_NEW CMcpClient();
    return client->CreateSharedPtr();
}

/*-------------------------------------------------------------------------*/

CMcpClientPtr
CMcpClient::GetSharedPtr( void ) const
{GUCEF_TRACE;

    return CreateSharedPtr();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpClient::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::COM::CMcpClient";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CMcpClient::BuildMeta( const CMcpClientSettings& settings )
{GUCEF_TRACE;

    // the same for every request: made once per change of the settings
    m_meta = CORE::CDataNode( GUCEF_DATATYPE_OBJECT );
    m_meta.SetName( "_meta" );
    m_meta.SetAttribute( CMcpMetaKeys::ProtocolVersion, CORE::CVariant( CMcpProtocolVersions::Version_2026_07_28 ) );

    CMcpImplementationInfo info;
    info.name = settings.clientName;
    info.version = settings.clientVersion;
    CORE::CDataNode infoNode( GUCEF_DATATYPE_OBJECT );
    info.ToDataNode( infoNode );
    CJsonRpcEndpoint::AddJsonMember( m_meta, CMcpMetaKeys::ClientInfo, infoNode );

    CORE::CDataNode capabilities( GUCEF_DATATYPE_OBJECT );
    capabilities.AddChild( "extensions", GUCEF_DATATYPE_OBJECT )->AddChild( CMcpExtensions::Tasks, GUCEF_DATATYPE_OBJECT );
    CJsonRpcEndpoint::AddJsonMember( m_meta, CMcpMetaKeys::ClientCapabilities, capabilities );
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::SetSettings( const CMcpClientSettings& settings )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !settings.IsUsable( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "McpClient: The settings are refused: " << problem );
        return false;
    }

    MT::CScopeMutex lock( m_settingsLock );
    CIMcpClientTransportPtr transport = m_transport;
    if ( !m_transportGiven && ( transport.IsNULL() || transport->GetTransportName() != settings.transportType ) )
    {
        transport = CComGlobal::Instance()->GetMcpClientTransportFactory().Create( settings.transportType );
        if ( transport.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "McpClient: There is no client transport \"" << settings.transportType <<
                "\" (\"streamable-http\" is registered by gucefWEB)" );
            return false;
        }
    }
    if ( !transport.IsNULL() && !transport->Configure( settings, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "McpClient: The transport \"" << transport->GetTransportName() << "\" refuses the settings: " << problem );
        return false;
    }
    m_transport = transport;
    m_settings = settings;
    m_hasSettings = true;
    m_revision.Unlink();
    m_sessionId.Clear();
    BuildMeta( settings );
    return true;
}

/*-------------------------------------------------------------------------*/

CMcpClientSettings
CMcpClient::GetSettings( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_settingsLock );
    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::SetTransport( const CIMcpClientTransportPtr& transport )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_settingsLock );
    CIMcpClientTransportPtr given = transport;
    if ( !given.IsNULL() && m_hasSettings )
    {
        CORE::CString problem;
        if ( !given->Configure( m_settings, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "McpClient: The transport \"" << transport->GetTransportName() << "\" refuses the settings: " << problem );
            return false;
        }
    }
    m_transport = transport;
    m_transportGiven = !transport.IsNULL();
    m_revision.Unlink();
    m_sessionId.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

CIMcpClientTransportPtr
CMcpClient::GetTransport( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_settingsLock );
    return m_transport;
}

/*-------------------------------------------------------------------------*/

UInt32
CMcpClient::GetPendingCallCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_endpointLock );
    return GUCEF_NULL != m_bridge ? m_bridge->endpoint.GetPendingCallCount() : 0;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::GetBearerToken( const CMcpClientSettings& settings, CORE::CString& token, CORE::CString& problem )
{GUCEF_TRACE;

    token.Clear();
    if ( settings.tokenFile.IsNULLOrEmpty() )
        return true;

    MT::CScopeMutex lock( m_tokenLock );
    if ( m_tokenFile != settings.tokenFile )
    {
        m_tokenFile = settings.tokenFile;
        m_token.Clear();
        m_tokenProblem.Clear();
        m_tokenStatKnown = false;
    }

    // the file is read again only when it changed: its size and modification time are cheap to ask for
    const UInt64 sizeInBytes = CORE::FileSize( m_tokenFile );
    const UInt64 modifiedInMs = sizeInBytes > 0 ? CORE::GetFileModificationTime( m_tokenFile ).ToUnixEpochBasedTicksInMillisecs() : 0;
    if ( !m_tokenStatKnown || m_tokenReadInsideTimeResolution || sizeInBytes != m_tokenFileSize || modifiedInMs != m_tokenModifiedInMs )
    {
        // the state is taken before the file is read, so a change during the reading shows at the next request
        const bool hadToken = !m_token.IsNULLOrEmpty();
        const CORE::CString previousProblem = m_tokenProblem;
        m_tokenStatKnown = true;
        m_tokenFileSize = sizeInBytes;
        m_tokenModifiedInMs = modifiedInMs;
        m_tokenReadInsideTimeResolution = sizeInBytes > 0 &&
            CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() < modifiedInMs + TokenFileTimeResolutionInMs;
        m_token.Clear();
        m_tokenProblem.Clear();

        CORE::CDynamicBuffer content;
        CORE::CString fileProblem;
        bool missing = false;
        bool read = false;
        if ( settings.tokenFileMode == CMcpClientSettings::TokenFileModeMountedSecret )
            read = CORE::ReadMountedSecretFile( m_tokenFile, content, fileProblem, &missing );
        else
            read = CORE::ReadOwnerOnlyFile( m_tokenFile, content, fileProblem, &missing );
        if ( !read )
        {
            m_tokenProblem = missing ? CORE::CString( "the token file \"" + m_tokenFile + "\" does not exist" )
                                     : CORE::CString( "the token file \"" + m_tokenFile + "\" is refused: " + fileProblem );
        }
        else
        {
            CORE::CString fileToken = TokenOfFileContent( content );
            if ( fileToken.IsNULLOrEmpty() )
                m_tokenProblem = "the token file \"" + m_tokenFile + "\" is empty";
            else
            if ( !IsToken68( fileToken ) )
                m_tokenProblem = "the token file \"" + m_tokenFile + "\" holds characters a bearer token cannot have";
            else
                m_token = fileToken;
            fileToken.Clear();
        }
        content.Clear( false );

        if ( !m_token.IsNULLOrEmpty() && !hadToken )
        {
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "McpClient: The token is read from \"" << m_tokenFile << "\"" );
        }
        else
        if ( !m_tokenProblem.IsNULLOrEmpty() && m_tokenProblem != previousProblem )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "McpClient: No token: " << m_tokenProblem );
        }
    }

    if ( m_token.IsNULLOrEmpty() )
    {
        problem = m_tokenProblem;
        return false;
    }
    token = m_token;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMcpClient::LogFailure( const CORE::CString& method, const CMcpClientToolResult& outcome ) const
{GUCEF_TRACE;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "McpClient: " << method << " failed (" << McpClientErrorClassToString( outcome.errorClass ) <<
        ( outcome.httpStatus > 0 ? CORE::CString( ", HTTP " ) + CORE::ToString( outcome.httpStatus ) : CORE::CString::Empty ) <<
        ( 0 != outcome.rpcErrorCode ? CORE::CString( ", code " ) + CORE::ToString( outcome.rpcErrorCode ) : CORE::CString::Empty ) <<
        "): " << outcome.errorMessage );
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::Exchange( const CORE::CString& method                      ,
                      const CORE::CString& name                        ,
                      bool hasName                                     ,
                      const CORE::CDataNode& params                    ,
                      const CORE::CString::StringMap* paramHeaders     ,
                      CORE::CDataNode& resultNode                      ,
                      CMcpClientToolResult& outcome                    )
{GUCEF_TRACE;

    for ( UInt32 attempt=0; attempt<2; ++attempt )
    {
        outcome.Clear();
        CIMcpProtocolRevisionPtr revision;
        CORE::CString sessionId;
        if ( !Negotiate( revision, sessionId, outcome ) )
        {
            LogFailure( method, outcome );
            return false;
        }
        if ( !revision->HasMethod( method ) )
        {
            outcome.SetError( MCPCLIENT_ERROR_PROTOCOL, "protocol version " + revision->GetVersion() + ", which the server speaks, has no " + method );
            LogFailure( method, outcome );
            return false;
        }
        CORE::CDataNode errorData;
        if ( ExchangeAs( revision, sessionId, method, name, hasName, params, paramHeaders, resultNode, &errorData, GUCEF_NULL, true, outcome ) )
            return true;

        // a server that no longer knows the version or the session did not act on the request: agree again, once
        const bool versionRefused = MCP_ERROR_UNSUPPORTED_PROTOCOL_VERSION == outcome.rpcErrorCode;
        const bool sessionGone = 404 == outcome.httpStatus && !sessionId.IsNULLOrEmpty();
        if ( !versionRefused && !sessionGone )
            return false;
        ForgetRevision();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CMcpClient::ForgetRevision( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_settingsLock );
    m_revision.Unlink();
    m_sessionId.Clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMcpClient::GetProtocolVersion( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_settingsLock );
    return m_revision.IsNULL() ? CORE::CString::Empty : m_revision->GetVersion();
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::Negotiate( CIMcpProtocolRevisionPtr& revision, CORE::CString& sessionId, CMcpClientToolResult& outcome )
{GUCEF_TRACE;

    MT::CScopeMutex negotiation( m_negotiationLock );
    CMcpClientSettings settings;
    {
        MT::CScopeMutex lock( m_settingsLock );
        if ( !m_hasSettings || m_transport.IsNULL() )
        {
            outcome.SetError( MCPCLIENT_ERROR_PROTOCOL, "the client has no settings or no transport" );
            return false;
        }
        if ( !m_revision.IsNULL() )
        {
            revision = m_revision;
            sessionId = m_sessionId;
            return true;
        }
        settings = m_settings;
    }

    // the revisions the client may speak, newest first: the newest of each kind
    CMcpProtocolRevisionRegistry::TRevisionVector all;
    CComGlobal::Instance()->GetMcpProtocolRevisionRegistry().GetAll( all );
    CMcpProtocolRevisionRegistry::TRevisionVector usable;
    for ( size_t i=0; i<all.size(); ++i )
    {
        bool wanted = settings.protocolVersions.empty() && all[ i ]->IsEnabledByDefault();
        for ( size_t v=0; v<settings.protocolVersions.size() && !wanted; ++v )
            wanted = settings.protocolVersions[ v ] == all[ i ]->GetVersion();
        if ( wanted && all[ i ]->IsClientCapable() )
            usable.push_back( all[ i ] );
    }
    CIMcpProtocolRevisionPtr modern;
    CIMcpProtocolRevisionPtr legacy;
    for ( size_t i=0; i<usable.size(); ++i )
    {
        CIMcpProtocolRevisionPtr& slot = MCP_ERA_MODERN == usable[ i ]->GetEra() ? modern : legacy;
        if ( slot.IsNULL() )
            slot = usable[ i ];
    }
    if ( modern.IsNULL() && legacy.IsNULL() )
    {
        outcome.SetError( MCPCLIENT_ERROR_PROTOCOL, "no protocol version the client may speak is registered" );
        return false;
    }

    CIMcpProtocolRevisionPtr agreed;
    CORE::CString session;
    if ( !modern.IsNULL() && legacy.IsNULL() )
    {
        agreed = modern;      // nothing to fall back to: the requests themselves show whether the server speaks it
    }
    else
    if ( !modern.IsNULL() )
    {
        // ask first: an answer shows a server of the kind without a handshake, and which versions it has
        CORE::CDataNode result;
        CORE::CDataNode errorData;
        const bool answered = ExchangeAs( modern, CORE::CString::Empty, CMcpMethods::ServerDiscover, CORE::CString::Empty, false,
                                          CORE::CDataNode( GUCEF_DATATYPE_OBJECT ), GUCEF_NULL, result, &errorData, GUCEF_NULL, false, outcome );
        if ( !answered && ( MCPCLIENT_ERROR_TRANSPORT == outcome.errorClass || MCPCLIENT_ERROR_AUTH == outcome.errorClass ) )
            return false;

        const CORE::CDataNode* versions = answered ? CJsonRpcEndpoint::FindJsonMemberNode( result, "supportedVersions" )
                                                   : CJsonRpcEndpoint::FindJsonMemberNode( errorData, "supported" );
        if ( GUCEF_NULL != versions )
        {
            for ( size_t i=0; i<usable.size() && agreed.IsNULL(); ++i )
                for ( CORE::CDataNode::const_iterator v = versions->ConstBegin(); v != versions->ConstEnd() && agreed.IsNULL(); ++v )
                    if ( (*v)->GetValue().AsString() == usable[ i ]->GetVersion() )
                        agreed = usable[ i ];
        }
        else
        if ( answered )
        {
            agreed = modern;
        }
        // a refusal without versions is the answer of a server that knows the handshake only
        if ( agreed.IsNULL() && GUCEF_NULL == versions )
            agreed = legacy;
        if ( agreed.IsNULL() )
        {
            outcome.SetError( MCPCLIENT_ERROR_PROTOCOL, "the client and the server have no protocol version in common" );
            return false;
        }
    }
    else
    {
        agreed = legacy;
    }

    if ( MCP_ERA_LEGACY == agreed->GetEra() && !Handshake( agreed, session, outcome ) )
        return false;

    outcome.Clear();
    MT::CScopeMutex lock( m_settingsLock );
    m_revision = agreed;
    m_sessionId = session;
    revision = agreed;
    sessionId = session;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::Handshake( const CIMcpProtocolRevisionPtr& revision, CORE::CString& sessionId, CMcpClientToolResult& outcome )
{GUCEF_TRACE;

    const CMcpClientSettings settings = GetSettings();
    CORE::CString method;
    CORE::CString doneNotification;
    CORE::CDataNode params( GUCEF_DATATYPE_OBJECT );
    if ( !revision->GetClientHandshake( settings.clientName, settings.clientVersion, method, params, doneNotification ) )
        return true;

    CORE::CDataNode result;
    if ( !ExchangeAs( revision, CORE::CString::Empty, method, CORE::CString::Empty, false, params, GUCEF_NULL, result, GUCEF_NULL, &sessionId, false, outcome ) )
        return false;
    const CORE::CDataNode::TKeyValuePair* version = result.GetAttribute( "protocolVersion" );
    if ( GUCEF_NULL == version || (*version).second.AsString() != revision->GetVersion() )
    {
        outcome.SetError( MCPCLIENT_ERROR_PROTOCOL, "the server answered the handshake with a protocol version the client does not speak" );
        return false;
    }
    if ( doneNotification.IsNULLOrEmpty() )
        return true;

    CIMcpClientTransport::SRequest request;
    CIMcpClientTransportPtr transport = GetTransport();
    CORE::CString problem;
    if ( !GetBearerToken( settings, request.bearerToken, problem ) )
    {
        outcome.SetError( MCPCLIENT_ERROR_AUTH, problem );
        return false;
    }
    request.protocolVersion = revision->GetVersion();
    request.method = doneNotification;
    request.routingHeaders = false;
    request.sessionId = sessionId;
    request.isNotification = true;
    request.timeoutInMs = settings.requestTimeoutMs;
    request.messageText = "{\"jsonrpc\":\"2.0\",\"method\":\"" + doneNotification + "\"}";
    CIMcpClientTransport::SResponse response;
    transport->SendRequest( request, response );
    if ( CIMcpClientTransport::SEND_RESPONSE != response.outcome )
    {
        outcome.SetError( MCPCLIENT_ERROR_TRANSPORT, CORE::CString( CIMcpClientTransport::SendOutcomeToString( response.outcome ) ) + ": " + response.problem );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::ExchangeAs( const CIMcpProtocolRevisionPtr& revision        ,
                        const CORE::CString& sessionId                  ,
                        const CORE::CString& method                     ,
                        const CORE::CString& name                       ,
                        bool hasName                                    ,
                        const CORE::CDataNode& params                   ,
                        const CORE::CString::StringMap* paramHeaders    ,
                        CORE::CDataNode& resultNode                     ,
                        CORE::CDataNode* errorData                      ,
                        CORE::CString* newSessionId                     ,
                        bool logFailure                                 ,
                        CMcpClientToolResult& outcome                   )
{GUCEF_TRACE;

    outcome.Clear();

    CIMcpClientTransport::SRequest request;
    CMcpClientSettings settings;
    CIMcpClientTransportPtr transport;
    CORE::CDataNode fullParams( params );
    {
        MT::CScopeMutex lock( m_settingsLock );
        if ( !m_hasSettings || m_transport.IsNULL() )
        {
            outcome.SetError( MCPCLIENT_ERROR_PROTOCOL, "the client has no settings or no transport" );
            LogFailure( method, outcome );
            return false;
        }
        settings = m_settings;
        transport = m_transport;
        fullParams.SetNodeType( GUCEF_DATATYPE_OBJECT );
        revision->PrepareClientRequest( m_meta, fullParams, request.routingHeaders );
        if ( settings.requestProgress && method == CMcpMethods::ToolsCall )
        {
            CORE::CDataNode* meta = fullParams.FindChild( "_meta" );
            if ( GUCEF_NULL == meta )
                meta = fullParams.AddChild( "_meta", GUCEF_DATATYPE_OBJECT );
            meta->SetAttribute( CMcpMetaKeys::ProgressToken, CORE::CVariant( "progress-" + CORE::ToString( m_nextProgressToken++ ) ) );
        }
    }

    CORE::CString problem;
    if ( !GetBearerToken( settings, request.bearerToken, problem ) )
    {
        outcome.SetError( MCPCLIENT_ERROR_AUTH, problem );
        LogFailure( method, outcome );
        return false;
    }

    // the endpoint gives the request its id and writes it
    UInt64 callId = 0;
    {
        MT::CScopeMutex lock( m_endpointLock );
        if ( GUCEF_NULL == m_bridge )
            return false;
        m_bridge->captured.Clear();
        m_bridge->capturing = true;
        const bool written = m_bridge->endpoint.Call( method, &fullParams, callId, settings.requestTimeoutMs );
        m_bridge->capturing = false;
        if ( !written || m_bridge->captured.IsNULLOrEmpty() )
        {
            m_bridge->endpoint.ForgetCall( callId );
            outcome.SetError( MCPCLIENT_ERROR_PROTOCOL, "the request could not be written as JSON (is the json codec plugin loaded?)" );
            LogFailure( method, outcome );
            return false;
        }
        request.messageText = m_bridge->captured;
        m_bridge->captured.Clear();
    }

    request.protocolVersion = revision->GetVersion();
    request.sessionId = sessionId;
    request.method = method;
    request.name = name;
    request.hasName = hasName;
    if ( GUCEF_NULL != paramHeaders )
        request.paramHeaders = *paramHeaders;
    request.requestIdText = CORE::ToString( callId );
    request.timeoutInMs = settings.requestTimeoutMs;

    CIMcpClientTransport::SResponse response;
    transport->SendRequest( request, response );
    request.bearerToken.Clear();
    outcome.httpStatus = response.httpStatus;
    if ( GUCEF_NULL != newSessionId )
        *newSessionId = response.sessionId;

    // a session that is gone is told as HTTP tells it, so it is agreed again
    if ( CIMcpClientTransport::SEND_SESSION_LOST == response.outcome )
        outcome.httpStatus = 404;

    if ( CIMcpClientTransport::SEND_RESPONSE != response.outcome )
    {
        {
            MT::CScopeMutex lock( m_endpointLock );
            if ( GUCEF_NULL != m_bridge )
                m_bridge->endpoint.ForgetCall( callId );
        }
        const EMcpClientErrorClass errorClass = ( CIMcpClientTransport::SEND_TOO_LARGE == response.outcome || CIMcpClientTransport::SEND_REFUSED == response.outcome )
                                                    ? MCPCLIENT_ERROR_PROTOCOL : MCPCLIENT_ERROR_TRANSPORT;
        outcome.SetError( errorClass, CORE::CString( CIMcpClientTransport::SendOutcomeToString( response.outcome ) ) + ": " + response.problem );
        LogFailure( method, outcome );
        return false;
    }

    // the status first: a refusal before the request was read has no JSON-RPC response with its id
    const Int32 status = response.httpStatus;
    if ( 401 == status || 403 == status || 429 == status || status >= 500 )
    {
        {
            MT::CScopeMutex lock( m_endpointLock );
            if ( GUCEF_NULL != m_bridge )
                m_bridge->endpoint.ForgetCall( callId );
        }
        Int32 code = 0;
        const CORE::CString message = ErrorMessageOfBody( response.messageText, code );
        const EMcpClientErrorClass errorClass = ( 401 == status || 403 == status ) ? MCPCLIENT_ERROR_AUTH : MCPCLIENT_ERROR_TRANSPORT;
        outcome.SetError( errorClass, "HTTP " + CORE::ToString( status ) + ( message.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( ": " ) + message ), code );
        LogFailure( method, outcome );
        return false;
    }

    SJsonRpcResponse rpcResponse;
    bool answered = false;
    {
        MT::CScopeMutex lock( m_endpointLock );
        if ( GUCEF_NULL == m_bridge )
            return false;
        m_bridge->waiting = true;
        m_bridge->waitDone = false;
        m_bridge->waitIdText = request.requestIdText;
        if ( !response.messageText.IsNULLOrEmpty() )
            m_bridge->endpoint.ProcessIncoming( response.messageText );
        answered = m_bridge->waitDone;
        if ( answered )
        {
            rpcResponse = m_bridge->waitResponse;
            m_bridge->waitResponse = SJsonRpcResponse();
        }
        m_bridge->waiting = false;
        m_bridge->waitDone = false;
        m_bridge->endpoint.ForgetCall( callId );
    }

    if ( !answered )
    {
        Int32 code = 0;
        const CORE::CString message = ErrorMessageOfBody( response.messageText, code );
        outcome.SetError( MCPCLIENT_ERROR_PROTOCOL, "no JSON-RPC response with the id of the request (HTTP " + CORE::ToString( status ) + ")" +
                          ( message.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( ": " ) + message ), code );
        LogFailure( method, outcome );
        return false;
    }
    if ( rpcResponse.isError )
    {
        const Int32 code = rpcResponse.error.code;
        const EMcpClientErrorClass errorClass = ( MCP_ERROR_GUCEF_BUSY == code || MCP_ERROR_GUCEF_RATE_LIMITED == code ) ? MCPCLIENT_ERROR_TRANSPORT : MCPCLIENT_ERROR_PROTOCOL;
        outcome.SetError( errorClass, rpcResponse.error.message, code );
        if ( GUCEF_NULL != errorData && rpcResponse.error.hasData )
            *errorData = rpcResponse.error.data;
        if ( logFailure )
            LogFailure( method, outcome );
        return false;
    }
    // a transport without a status says 0
    if ( ( 0 != status && ( status < 200 || status >= 300 ) ) || GUCEF_DATATYPE_OBJECT != rpcResponse.result.GetNodeType() )
    {
        outcome.SetError( MCPCLIENT_ERROR_PROTOCOL, "the result is not an object (HTTP " + CORE::ToString( status ) + ")" );
        LogFailure( method, outcome );
        return false;
    }
    resultNode = rpcResponse.result;
    outcome.result = resultNode;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMcpClient::CollectHeaderParams( const CORE::CDataNode& schema, CORE::CString::StringVector& path, THeaderParamVector& params )
{GUCEF_TRACE;

    const CORE::CDataNode* properties = CJsonRpcEndpoint::FindJsonMemberNode( schema, "properties" );
    if ( GUCEF_NULL == properties || GUCEF_DATATYPE_OBJECT != properties->GetNodeType() )
        return;
    for ( CORE::CDataNode::const_iterator i = properties->ConstBegin(); i != properties->ConstEnd(); ++i )
    {
        const CORE::CDataNode* property = (*i);
        if ( GUCEF_DATATYPE_OBJECT != property->GetNodeType() )
            continue;
        path.push_back( property->GetName() );
        const CORE::CDataNode::TKeyValuePair* header = property->GetAttribute( "x-mcp-header" );
        if ( GUCEF_NULL != header && (*header).second.IsString() && !(*header).second.AsString().IsNULLOrEmpty() )
        {
            SHeaderParam param;
            param.headerName = (*header).second.AsString();
            param.path = path;
            const CORE::CDataNode::TKeyValuePair* type = property->GetAttribute( "type" );
            param.type = GUCEF_NULL != type ? (*type).second.AsString() : CORE::CString::Empty;
            params.push_back( param );
        }
        CollectHeaderParams( *property, path, params );
        path.pop_back();
    }
}

/*-------------------------------------------------------------------------*/

void
CMcpClient::RememberHeaderParams( const CORE::CDataNode& tools )
{GUCEF_TRACE;

    TToolHeaderParamMap headerParams;
    for ( CORE::CDataNode::const_iterator i = tools.ConstBegin(); i != tools.ConstEnd(); ++i )
    {
        const CORE::CDataNode* tool = (*i);
        const CORE::CDataNode::TKeyValuePair* name = tool->GetAttribute( "name" );
        if ( GUCEF_NULL == name )
            continue;
        THeaderParamVector& params = headerParams[ (*name).second.AsString() ];
        const CORE::CDataNode* schema = CJsonRpcEndpoint::FindJsonMemberNode( *tool, "inputSchema" );
        if ( GUCEF_NULL != schema )
        {
            CORE::CString::StringVector path;
            CollectHeaderParams( *schema, path, params );
        }
    }
    MT::CScopeMutex lock( m_toolsLock );
    m_headerParams.swap( headerParams );
    m_toolsListed = true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::GetParamHeaders( const CORE::CString& toolName, const CORE::CDataNode& arguments, CORE::CString::StringMap& headers ) const
{GUCEF_TRACE;

    headers.clear();
    MT::CScopeMutex lock( m_toolsLock );
    TToolHeaderParamMap::const_iterator found = m_headerParams.find( toolName );
    if ( found == m_headerParams.end() )
        return false;
    const THeaderParamVector& params = (*found).second;
    for ( size_t i=0; i<params.size(); ++i )
    {
        CORE::CString value;
        if ( GetArgumentText( arguments, params[ i ].path, params[ i ].type, value ) )
            headers[ params[ i ].headerName ] = value;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::ListTools( CORE::CDataNode& tools, CMcpClientToolResult& outcome )
{GUCEF_TRACE;

    tools = CORE::CDataNode( GUCEF_DATATYPE_ARRAY );
    const UInt32 maxPages = GetSettings().maxListPages;
    CORE::CString cursor;
    for ( UInt32 page=0; page<maxPages; ++page )
    {
        CORE::CDataNode params( GUCEF_DATATYPE_OBJECT );
        if ( !cursor.IsNULLOrEmpty() )
            params.SetAttribute( "cursor", CORE::CVariant( cursor ) );
        CORE::CDataNode result;
        if ( !Exchange( CMcpMethods::ToolsList, CORE::CString::Empty, false, params, GUCEF_NULL, result, outcome ) )
            return false;
        const CORE::CDataNode* pageTools = CJsonRpcEndpoint::FindJsonMemberNode( result, "tools" );
        if ( GUCEF_NULL == pageTools || GUCEF_DATATYPE_ARRAY != pageTools->GetNodeType() )
        {
            outcome.SetError( MCPCLIENT_ERROR_PROTOCOL, "the result of tools/list has no tools array" );
            LogFailure( CMcpMethods::ToolsList, outcome );
            return false;
        }
        for ( CORE::CDataNode::const_iterator i = pageTools->ConstBegin(); i != pageTools->ConstEnd(); ++i )
            tools.AddChild( *(*i) );
        const CORE::CDataNode::TKeyValuePair* next = result.GetAttribute( "nextCursor" );
        cursor = GUCEF_NULL != next ? (*next).second.AsString() : CORE::CString::Empty;
        if ( cursor.IsNULLOrEmpty() )
        {
            RememberHeaderParams( tools );
            outcome.result = tools;
            return true;
        }
    }
    outcome.SetError( MCPCLIENT_ERROR_PROTOCOL, "tools/list has more than " + CORE::ToString( maxPages ) + " pages" );
    LogFailure( CMcpMethods::ToolsList, outcome );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::CallToolOnce( const CORE::CString& toolName, const CORE::CDataNode& arguments, bool& knownTool, CMcpClientToolResult& result )
{GUCEF_TRACE;

    CORE::CDataNode params( GUCEF_DATATYPE_OBJECT );
    params.SetAttribute( "name", CORE::CVariant( toolName ) );
    CORE::CDataNode argumentsNode( arguments );
    if ( GUCEF_DATATYPE_OBJECT != argumentsNode.GetNodeType() )
        argumentsNode.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CJsonRpcEndpoint::AddJsonMember( params, "arguments", argumentsNode );

    CORE::CString::StringMap headers;
    knownTool = GetParamHeaders( toolName, argumentsNode, headers );

    CORE::CDataNode resultNode;
    if ( !Exchange( CMcpMethods::ToolsCall, toolName, true, params, &headers, resultNode, result ) )
        return false;

    const CORE::CDataNode::TKeyValuePair* resultType = resultNode.GetAttribute( "resultType" );
    const CORE::CString type = GUCEF_NULL != resultType ? (*resultType).second.AsString() : CMcpResultType::Complete;
    if ( type == CMcpResultType::Task )
    {
        result.SetTask( resultNode );
        return true;
    }
    if ( type == CMcpResultType::InputRequired )
    {
        result.SetError( MCPCLIENT_ERROR_PROTOCOL, "the tool asks for input, which this client does not provide" );
        LogFailure( CMcpMethods::ToolsCall, result );
        return false;
    }
    result.SetToolResult( resultNode );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::CallTool( const CORE::CString& toolName, const CORE::CDataNode& arguments, CMcpClientToolResult& result )
{GUCEF_TRACE;

    bool knownTool = false;
    if ( CallToolOnce( toolName, arguments, knownTool, result ) )
        return true;

    // a tool that mirrors arguments into headers is refused without them: learn the tools once and try again
    if ( MCP_ERROR_HEADER_MISMATCH != result.rpcErrorCode || knownTool )
        return false;
    CORE::CDataNode tools;
    CMcpClientToolResult listOutcome;
    if ( !ListTools( tools, listOutcome ) )
        return false;
    return CallToolOnce( toolName, arguments, knownTool, result );
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::GetTask( const CORE::CString& taskId, CMcpClientToolResult& result )
{GUCEF_TRACE;

    CORE::CDataNode params( GUCEF_DATATYPE_OBJECT );
    params.SetAttribute( "taskId", CORE::CVariant( taskId ) );
    CORE::CDataNode resultNode;
    if ( !Exchange( CMcpMethods::TasksGet, CORE::CString::Empty, false, params, GUCEF_NULL, resultNode, result ) )
        return false;
    result.SetTask( resultNode );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::CancelTask( const CORE::CString& taskId, CMcpClientToolResult& result )
{GUCEF_TRACE;

    CORE::CDataNode params( GUCEF_DATATYPE_OBJECT );
    params.SetAttribute( "taskId", CORE::CVariant( taskId ) );
    CORE::CDataNode resultNode;
    if ( !Exchange( CMcpMethods::TasksCancel, CORE::CString::Empty, false, params, GUCEF_NULL, resultNode, result ) )
        return false;
    result.isTask = true;
    result.taskId = taskId;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CMcpClient::QueueAsync( int operation, const CORE::CString& name, const CORE::CDataNode* arguments )
{GUCEF_TRACE;

    const CORE::CString poolName = GetSettings().threadPoolName;
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( poolName, true );
    if ( pool.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "McpClient: No thread pool \"" << poolName << "\" for an asynchronous call" );
        return CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED );
    }

    CMcpClientTaskData data;
    data.operation = static_cast< CMcpClientTaskData::EOperation >( operation );
    data.client = GetSharedPtr();
    data.name = name;
    if ( GUCEF_NULL != arguments )
        data.arguments = *arguments;
    return pool->QueueTask( CMcpClientTaskConsumer::TaskType, &data );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CMcpClient::ListToolsAsync( void )
{GUCEF_TRACE;

    return QueueAsync( CMcpClientTaskData::OPERATION_LIST_TOOLS, CORE::CString::Empty, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CMcpClient::CallToolAsync( const CORE::CString& toolName, const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    return QueueAsync( CMcpClientTaskData::OPERATION_CALL_TOOL, toolName, &arguments );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CMcpClient::GetTaskAsync( const CORE::CString& taskId )
{GUCEF_TRACE;

    return QueueAsync( CMcpClientTaskData::OPERATION_GET_TASK, taskId, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CMcpClient::CancelTaskAsync( const CORE::CString& taskId )
{GUCEF_TRACE;

    return QueueAsync( CMcpClientTaskData::OPERATION_CANCEL_TASK, taskId, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

bool
CMcpClient::TryGetAsyncResult( const CORE::CFutureResult& future, CMcpClientToolResult& result, CORE::CDataNode* tools )
{GUCEF_TRACE;

    if ( future.HasNoFuture() || !future.IsReady() )
        return false;
    CORE::CTaskPtr task = future.GetResult();
    if ( task.IsNULL() )
        return false;
    const CMcpClientTaskData* data = CORE::CICloneable::CloneableAs< CMcpClientTaskData >( task->GetTaskData() );
    if ( GUCEF_NULL == data )
        return false;
    if ( !data->done )
    {
        // the task ended without making the call: cancelled or forced to stop before it ran
        result.Clear();
        result.SetError( MCPCLIENT_ERROR_TRANSPORT, "the call was not made: its task ended before it ran" );
        return true;
    }
    result = data->result;
    if ( GUCEF_NULL != tools )
        *tools = data->tools;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
