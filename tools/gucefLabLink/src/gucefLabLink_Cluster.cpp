/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_COMCORE_CDISCOVERYENTRY_H
#include "gucefCOMCORE_CDiscoveryEntry.h"
#define GUCEF_COMCORE_CDISCOVERYENTRY_H
#endif /* GUCEF_COMCORE_CDISCOVERYENTRY_H ? */

#ifndef GUCEF_COMCORE_CRPCHOST_H
#include "gucefCOMCORE_CRpcHost.h"
#define GUCEF_COMCORE_CRPCHOST_H
#endif /* GUCEF_COMCORE_CRPCHOST_H ? */

#ifndef GUCEF_COMCORE_CRPCSERVICEIMPL_H
#include "gucefCOMCORE_CRpcServiceImpl.h"
#define GUCEF_COMCORE_CRPCSERVICEIMPL_H
#endif /* GUCEF_COMCORE_CRPCSERVICEIMPL_H ? */

#ifndef GUCEF_COMCORE_CTRPCMETHODHANDLER_H
#include "gucefCOMCORE_CTRpcMethodHandler.h"
#define GUCEF_COMCORE_CTRPCMETHODHANDLER_H
#endif /* GUCEF_COMCORE_CTRPCMETHODHANDLER_H ? */

#ifndef GUCEF_COMCORE_CRPCSERVERCALL_H
#include "gucefCOMCORE_CRpcServerCall.h"
#define GUCEF_COMCORE_CRPCSERVERCALL_H
#endif /* GUCEF_COMCORE_CRPCSERVERCALL_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#ifndef GUCEF_DRN_CDRNPEERLINK_H
#include "gucefDRN_CDRNPeerLink.h"
#define GUCEF_DRN_CDRNPEERLINK_H
#endif /* GUCEF_DRN_CDRNPEERLINK_H ? */

#ifndef GUCEF_DRN_CIDRNACCESSPOLICY_H
#include "gucefDRN_CIDRNAccessPolicy.h"
#define GUCEF_DRN_CIDRNACCESSPOLICY_H
#endif /* GUCEF_DRN_CIDRNACCESSPOLICY_H ? */

#ifndef GUCEF_DRN_CDRNRPCTRANSPORTLISTENER_H
#include "gucefDRN_CDRNRpcTransportListener.h"
#define GUCEF_DRN_CDRNRPCTRANSPORTLISTENER_H
#endif /* GUCEF_DRN_CDRNRPCTRANSPORTLISTENER_H ? */

#ifndef GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H
#include "gucefDRN_CDRNTokenAuthenticator.h"
#define GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H
#endif /* GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#include "gucefLabLink_Cluster.h"
#include "gucefLabLink_HubStore.h"
#include "gucefLabLink_RegistryHubView.h"
#include "gucefLabLink_WebSite.h"
#include "gucefLabLink_CiHub.h"
#include "gucefLabLink_GrantHub.h"
#include "gucefLabLink_FleetHub.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The content of a text file, empty when it cannot be read */
static CORE::CString
ReadText( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    if ( !CORE::FileExists( path ) || !content.LoadContentFromFile( path ) )
        return CORE::CString::Empty;
    return ( 0 == content.GetDataSize() ? CORE::CString::Empty : CORE::CString( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() ) );
}

/*-------------------------------------------------------------------------*/

/** The machine id in the subject of a token peer, "drn:<machine id>" */
static CORE::CString
MachineIdOf( const CORE::CString& subject )
{GUCEF_TRACE;

    return subject.StartsWith( "drn:" ) ? subject.CutChars( 4, true ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Who may join the sessions of an endpoint: addresses in the allowed ranges; on the lab endpoint only peers whose
 *  token is of the lab secret or of a machine that is still approved. Neither endpoint publishes data items
 */
class CJoinPolicy : public DRN::CIDRNAccessPolicy
{
    public:

    CJoinPolicy( CClusterRole& role, bool lab ) : DRN::CIDRNAccessPolicy(), m_role( role ), m_lab( lab ) {}

    virtual bool MayJoin( const DRN::CDRNPeerLink& link, const CORE::CString& sessionName ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::CString address = link.GetRemoteEndpoint().GetHost();
        if ( !m_role.GetSettings().allowedRanges.Allows( address ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Refused " << address << ": not in the allowed ranges (" << m_role.GetSettings().allowedRanges.Describe() << ")" );
            return false;
        }
        if ( !m_lab )
            return sessionName == AccessSessionName;

        const DRN::CDRNAuthResult& auth = link.GetAuthResult();
        CORE::CString::StringSet roles;
        roles.insert( auth.role );
        if ( sessionName != LabSessionName || !m_role.IsAllowed( "drn:" + auth.userId, roles ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Refused " << address << ": its token is not of the lab secret or of an approved machine" );
            return false;
        }
        return true;
    }

    virtual bool MaySubscribe( UInt32 peerId, const CORE::CString& itemName ) GUCEF_VIRTUAL_OVERRIDE { return false; }

    virtual bool MayWrite( UInt32 peerId, const CORE::CString& itemName, UInt32 keyIndex ) GUCEF_VIRTUAL_OVERRIDE { return false; }

    private:

    CClusterRole& m_role;
    bool m_lab;
};

/*-------------------------------------------------------------------------*/

/** The service of the lab endpoint */
class CLabService : public COMCORE::CRpcServiceImpl
{
    public:

    typedef COMCORE::CTRpcMethodHandler< CLabService > THandler;

    explicit CLabService( CClusterRole& role )
        : COMCORE::CRpcServiceImpl()
        , m_role( role )
    {
        BindMethod( "Hello", GUCEF_NEW THandler( this, &CLabService::OnHello ) );
        BindMethod( "Join", GUCEF_NEW THandler( this, &CLabService::OnJoin ) );
        BindMethod( "ClientConfig", GUCEF_NEW THandler( this, &CLabService::OnClientConfig ) );
        BindMethod( "Report", GUCEF_NEW THandler( this, &CLabService::OnReport ) );
        // minor 2; a hub that offers an older minor (tests of older hubs) has no such method
        if ( m_role.GetSettings().offeredLabMinor >= 2 )
            BindMethod( "CiConfig", GUCEF_NEW THandler( this, &CLabService::OnCiConfig ) );
        // minor 4: the runner configuration and the LLM servers of the lab
        if ( m_role.GetSettings().offeredLabMinor >= 4 )
        {
            BindMethod( "RunnerConfig", GUCEF_NEW THandler( this, &CLabService::OnRunnerConfig ) );
            BindMethod( "LlmConfig", GUCEF_NEW THandler( this, &CLabService::OnLlmConfig ) );
        }
        // minor 3, and only on a hub whose patch endpoint enrolls machines: without it the call is answered as not implemented
        if ( m_role.GetSettings().offeredLabMinor >= 3 && m_role.GetSettings().patch.enabled && m_role.GetSettings().enroll.grant )
            BindMethod( "PatchEnrollment", GUCEF_NEW THandler( this, &CLabService::OnPatchEnrollment ) );
    }

    /** A call of a peer that may not use the service any more is refused: the approval was taken back */
    bool Refuse( COMCORE::CRpcServerCall& call )
    {
        const COMCORE::CRpcPrincipal& principal = call.GetPrincipal();
        if ( principal.isAuthenticated && m_role.IsAllowed( principal.subject, principal.roles ) )
            return false;
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_PERMISSION_DENIED, "not a machine of this lab" ) );
        return true;
    }

    COMCORE::TRpcHandlerResult OnHello( COMCORE::CRpcServerCall& call )
    {
        if ( Refuse( call ) )
            return COMCORE::RPC_HANDLER_DONE;
        COMCORE::CRpcMessage response = call.NewResponse();
        response.SetString( 1, m_role.GetSettings().clusterName );
        response.SetString( 2, m_role.GetK3sVersion() );
        response.SetString( 3, MakeClusterProof( m_role.GetSecret(), m_role.GetLabKey() ) );
        call.Reply( response );
        return COMCORE::RPC_HANDLER_DONE;
    }

    COMCORE::TRpcHandlerResult OnJoin( COMCORE::CRpcServerCall& call )
    {
        if ( Refuse( call ) )
            return COMCORE::RPC_HANDLER_DONE;
        const COMCORE::CRpcMessage& request = call.GetRequest();
        const CORE::CString name = request.GetString( 1 );
        const bool ephemeral = request.GetBool( 4 );
        if ( m_role.GetSettings().joinCommand.IsNULLOrEmpty() )
        {
            call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_FAILED_PRECONDITION, "this cluster does not let machines join" ) );
            return COMCORE::RPC_HANDLER_DONE;
        }

        // a bootstrap token for this one join, valid for an hour
        CORE::CProcess::TStringVector args;
        args.push_back( "--values" );
        args.push_back( "--ttl" );
        args.push_back( "1h" );
        if ( ephemeral )
            args.push_back( "--ephemeral" );
        // the node name the machine joins with: what a join of it that did not complete left behind is cleaned up
        if ( !name.IsNULLOrEmpty() )
        {
            args.push_back( "--node" );
            args.push_back( name.Lowercase() );
        }
        std::string output;
        Int32 exitCode = -1;
        if ( !RunProgram( m_role.GetSettings().joinCommand, args, CORE::CProcess::TStringMap(), 60000, output, exitCode ) || 0 != exitCode ||
             ValueOfLine( output, "token" ).IsNULLOrEmpty() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_role.GetSettings().joinCommand << " failed for " << name << ": " << output.c_str() );
            call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNAVAILABLE, "the cluster could not make a join token" ) );
            return COMCORE::RPC_HANDLER_DONE;
        }
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Join of " << name << " (" << request.GetString( 2 ) << ", " << request.GetString( 3 ) <<
                          ( ephemeral ? ", ephemeral" : "" ) << ") for " << call.GetPrincipal().subject );

        COMCORE::CRpcMessage response = call.NewResponse();
        response.SetString( 1, ValueOfLine( output, "server" ) );
        response.SetString( 2, ValueOfLine( output, "version" ) );
        response.SetString( 3, ValueOfLine( output, "token" ) );
        response.SetBool( 4, ValueOfLine( output, "ephemeral" ) == "true" );
        call.Reply( response );
        return COMCORE::RPC_HANDLER_DONE;
    }

    COMCORE::TRpcHandlerResult OnClientConfig( COMCORE::CRpcServerCall& call )
    {
        if ( Refuse( call ) )
            return COMCORE::RPC_HANDLER_DONE;
        const CORE::CString& mcpDir = m_role.GetSettings().mcpDir;
        COMCORE::CRpcMessage response = call.NewResponse();
        response.SetString( 1, ReadText( CORE::CombinePath( mcpDir, "tls/ca.crt" ) ) );
        response.SetString( 2, StripText( ReadText( CORE::CombinePath( mcpDir, "lab-token" ) ) ) );
        CORE::CString::StringVector lines = ReadText( CORE::CombinePath( mcpDir, "mcp-nodes" ) ).ParseElements( '\n', false );
        for ( size_t i=0; i<lines.size(); ++i )
        {
            const CORE::CString line = StripText( lines[ i ] );
            if ( !line.IsNULLOrEmpty() && '#' != line[ 0 ] )
                response.Add( 3, CORE::CVariant( line ) );
        }
        call.Reply( response );
        return COMCORE::RPC_HANDLER_DONE;
    }

    /**
     *  The report of a node. A token made with the lab secret is made by the machine itself, with a machine id of its
     *  own choosing: its report is kept as unverified and cannot take the place of a node that was approved. A token
     *  of an approval is bound to one machine id, which the report has to carry.
     */
    COMCORE::TRpcHandlerResult OnReport( COMCORE::CRpcServerCall& call )
    {
        if ( Refuse( call ) )
            return COMCORE::RPC_HANDLER_DONE;
        const COMCORE::CRpcPrincipal& principal = call.GetPrincipal();
        const bool verified = principal.roles.find( RoleApproved ) != principal.roles.end() && principal.roles.find( RoleLab ) == principal.roles.end();

        SNodeReport report;
        if ( !NodeReportFromMessage( call.GetRequest(), report ) )
        {
            call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_INVALID_ARGUMENT, "a report needs a machine id" ) );
            return COMCORE::RPC_HANDLER_DONE;
        }
        if ( verified && MachineIdOf( principal.subject ) != report.machineId )
        {
            call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_PERMISSION_DENIED, "the report is of another machine than the one that was approved" ) );
            return COMCORE::RPC_HANDLER_DONE;
        }

        switch ( m_role.GetRegistry().OnReport( report, verified, m_role.GetLabPeerAddress( principal ), NowInMs(), NowInUnixSecs() ) )
        {
            case REPORT_ACCEPTED:
            {
                COMCORE::CRpcMessage response = call.NewResponse();
                response.SetUInt64( 1, NowInUnixSecs() );
                response.SetBool( 2, verified );
                response.SetUInt32( 3, m_role.GetSettings().reportIntervalInSecs );
                call.Reply( response );
                break;
            }
            case REPORT_DUPLICATE_INSTANCE:
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << report.name << " (" << report.machineId << "): another instance of this machine id reports as well, refused (a cloned disk?)" );
                call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_ALREADY_EXISTS, "another instance of this machine reports already" ) );
                break;
            }
            case REPORT_UNVERIFIED_CLAIM:
            {
                call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_PERMISSION_DENIED, "this machine id belongs to a machine that was approved" ) );
                break;
            }
            case REPORT_TABLE_FULL:
            {
                call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_RESOURCE_EXHAUSTED, "the hub knows as many nodes as it takes" ) );
                break;
            }
            default:
            {
                call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_INVALID_ARGUMENT, "the report is not valid" ) );
                break;
            }
        }
        return COMCORE::RPC_HANDLER_DONE;
    }

    /**
     *  The CI configuration: for a token of an approval only, whose machine id is the identity the gateway token is
     *  made for. A token of the lab secret is refused, with a line in the log (see CCiHub)
     */
    COMCORE::TRpcHandlerResult OnCiConfig( COMCORE::CRpcServerCall& call )
    {
        if ( Refuse( call ) )
            return COMCORE::RPC_HANDLER_DONE;
        const COMCORE::CRpcPrincipal& principal = call.GetPrincipal();
        CCiHub* hub = m_role.GetCiHub();
        if ( GUCEF_NULL == hub )
        {
            call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNAVAILABLE, "the cluster is not ready" ) );
            return COMCORE::RPC_HANDLER_DONE;
        }
        SCiConfigAnswer answer;
        const COMCORE::CRpcStatus status = hub->Answer( principal.subject, principal.roles, m_role.GetLabPeerAddress( principal ), answer );
        if ( !status.IsOk() )
        {
            call.Fail( status );
            return COMCORE::RPC_HANDLER_DONE;
        }
        COMCORE::CRpcMessage response = call.NewResponse();
        response.SetString( 1, answer.registry );
        response.SetString( 2, answer.gatewayToken );
        response.SetString( 3, answer.caCertificate );
        response.SetString( 4, answer.gatewayUrl );
        call.Reply( response );
        return COMCORE::RPC_HANDLER_DONE;
    }

    /** The runner configuration: for a token of an approval only, for every solution of --runner that fits the machine and the os and arch it names (see CGrantHub) */
    COMCORE::TRpcHandlerResult OnRunnerConfig( COMCORE::CRpcServerCall& call )
    {
        if ( Refuse( call ) )
            return COMCORE::RPC_HANDLER_DONE;
        const COMCORE::CRpcPrincipal& principal = call.GetPrincipal();
        CGrantHub* hub = m_role.GetGrantHub();
        if ( GUCEF_NULL == hub )
        {
            call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNAVAILABLE, "the cluster is not ready" ) );
            return COMCORE::RPC_HANDLER_DONE;
        }
        SRunnerConfigAnswer answer;
        const COMCORE::CRpcStatus status = hub->AnswerRunner( principal.subject, principal.roles, m_role.GetLabPeerAddress( principal ),
                                                                  call.GetRequest().GetString( 1 ), call.GetRequest().GetString( 2 ), answer );
        if ( !status.IsOk() )
        {
            call.Fail( status );
            return COMCORE::RPC_HANDLER_DONE;
        }
        COMCORE::CRpcMessage response = call.NewResponse();
        for ( size_t r=0; r<answer.runners.size(); ++r )
        {
            COMCORE::CRpcMessage* entry = response.AddMessage( 1 );
            if ( GUCEF_NULL == entry )
                continue;
            entry->SetString( 1, answer.runners[ r ].name );
            entry->SetString( 2, answer.runners[ r ].url );
            entry->SetString( 3, answer.runners[ r ].registrationToken );
            for ( size_t i=0; i<answer.runners[ r ].labels.size(); ++i )
                entry->Add( 4, CORE::CVariant( answer.runners[ r ].labels[ i ] ) );
            entry->SetString( 5, answer.runners[ r ].caCertificate );
        }
        call.Reply( response );
        return COMCORE::RPC_HANDLER_DONE;
    }

    /** The LLM servers of the lab: for a token of an approval only (see CGrantHub) */
    COMCORE::TRpcHandlerResult OnLlmConfig( COMCORE::CRpcServerCall& call )
    {
        if ( Refuse( call ) )
            return COMCORE::RPC_HANDLER_DONE;
        const COMCORE::CRpcPrincipal& principal = call.GetPrincipal();
        CGrantHub* hub = m_role.GetGrantHub();
        if ( GUCEF_NULL == hub )
        {
            call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNAVAILABLE, "the cluster is not ready" ) );
            return COMCORE::RPC_HANDLER_DONE;
        }
        SLlmConfigAnswer answer;
        const COMCORE::CRpcStatus status = hub->AnswerLlm( principal.subject, principal.roles, m_role.GetLabPeerAddress( principal ), answer );
        if ( !status.IsOk() )
        {
            call.Fail( status );
            return COMCORE::RPC_HANDLER_DONE;
        }
        COMCORE::CRpcMessage response = call.NewResponse();
        response.SetString( 1, answer.endpoints );
        response.SetString( 2, answer.apiKey );
        call.Reply( response );
        return COMCORE::RPC_HANDLER_DONE;
    }

    /**
     *  The pairing code of the update service of an approved machine (see CFleetEnrollment). The patch endpoint answers it
     *  from the main loop: the host of that endpoint lives there, and this runs on a thread of the RPC pool
     */
    COMCORE::TRpcHandlerResult OnPatchEnrollment( COMCORE::CRpcServerCall& call )
    {
        if ( Refuse( call ) )
            return COMCORE::RPC_HANDLER_DONE;
        CFleetHub* hub = m_role.GetFleetHub();
        if ( GUCEF_NULL == hub )
        {
            call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNAVAILABLE, "the cluster has no patch endpoint" ) );
            return COMCORE::RPC_HANDLER_DONE;
        }
        return hub->Enroll( call, m_role.GetLabPeerAddress( call.GetPrincipal() ) );
    }

    private:

    CClusterRole& m_role;
};

/*-------------------------------------------------------------------------*/

/** The service of the access endpoint: machines without the lab secret ask for access, and wait for the approval */
class CAccessService : public COMCORE::CRpcServiceImpl
{
    public:

    typedef COMCORE::CTRpcMethodHandler< CAccessService > THandler;

    explicit CAccessService( CClusterRole& role )
        : COMCORE::CRpcServiceImpl()
        , m_role( role )
    {
        BindMethod( "RequestAccess", GUCEF_NEW THandler( this, &CAccessService::OnRequestAccess ) );
    }

    COMCORE::TRpcHandlerResult OnRequestAccess( COMCORE::CRpcServerCall& call )
    {
        const COMCORE::CRpcMessage& request = call.GetRequest();
        const CORE::CString machineId = StripText( request.GetString( 1 ) );
        const CORE::CString name = StripText( request.GetString( 2 ) );
        if ( machineId.Length() < 16 || machineId.Length() > 64 || name.IsNULLOrEmpty() || name.Length() > 64 )
        {
            call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_INVALID_ARGUMENT, "a machine id and a name are needed" ) );
            return COMCORE::RPC_HANDLER_DONE;
        }

        CORE::CString problem;
        GUCEF::vector< SApproval > approvals;
        if ( !m_role.GetStore().LoadApprovals( approvals, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << problem );
            call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNAVAILABLE, "the cluster cannot read its approvals" ) );
            return COMCORE::RPC_HANDLER_DONE;
        }

        const CORE::CString address = m_role.GetAccessPeerAddress( call.GetPrincipal() );
        SApproval* known = GUCEF_NULL;
        for ( size_t i=0; i<approvals.size(); ++i )
            if ( approvals[ i ].machineId == machineId )
                known = &approvals[ i ];

        COMCORE::CRpcMessage response = call.NewResponse();
        response.SetString( 4, m_role.GetSettings().clusterName );
        if ( GUCEF_NULL == known )
        {
            SApproval approval;
            approval.state = AccessPending;
            approval.machineId = machineId;
            approval.name = name;
            approval.address = address;
            approval.os = request.GetString( 3 );
            approvals.push_back( approval );
            if ( !m_role.GetStore().SaveApprovals( approvals, problem ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << problem );
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << name << " (" << approval.os << ") asks for access; approve it with: gucefLabLink --approve " << name );
            response.SetString( 1, AccessPending );
        }
        else
        if ( known->state == AccessApproved )
        {
            // the token is made when it is first collected, for the key of the moment
            if ( known->token.IsNULLOrEmpty() )
            {
                known->token = DRN::CDRNTokenAuthenticator::IssueToken( m_role.GetTokenKey(), LabSessionName, machineId, RoleApproved,
                                                                        DRN::CDRNTokenAuthenticator::GetUnixTimeNow() + ApprovedTokenLifetimeInSecs );
                if ( !m_role.GetStore().SaveApprovals( approvals, problem ) )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << problem );
            }
            response.SetString( 1, AccessApproved );
            response.SetString( 2, known->token );
            response.SetString( 3, m_role.GetLabKey() );
        }
        else
        {
            response.SetString( 1, known->state == AccessRefused ? AccessRefused : AccessPending );
        }
        call.Reply( response );
        return COMCORE::RPC_HANDLER_DONE;
    }

    private:

    CClusterRole& m_role;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
AddDiscoveryClients( const SSettings& settings, const CORE::CString& namePrefix, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    COMCORE::CDiscoveryManager& manager = COMCORE::CComCoreGlobal::Instance()->GetDiscoveryManager();
    bool any = false;
    if ( settings.useMdns )
    {
        CORE::CDataNode config;
        config.SetAttribute( "name", namePrefix + "-mdns" );
        if ( !manager.CreateDiscoveryClient( "mdns", &config ).IsNULL() )
        {
            names.push_back( namePrefix + "-mdns" );
            any = true;
        }
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: mDNS discovery is not available" );
    }
    if ( settings.useBroadcast )
    {
        CORE::CDataNode config;
        config.SetAttribute( "name", namePrefix + "-broadcast" );
        config.SetAttribute( "port", (UInt32) settings.broadcastPort );
        if ( !manager.CreateDiscoveryClient( "broadcast", &config ).IsNULL() )
        {
            names.push_back( namePrefix + "-broadcast" );
            any = true;
        }
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: UDP broadcast discovery is not available" );
    }
    return any;
}

/*-------------------------------------------------------------------------*/

/** A node that is silent for three report intervals is offline */
static SRegistryLimits
MakeRegistryLimits( const SSettings& settings )
{GUCEF_TRACE;

    SRegistryLimits limits;
    limits.offlineAfterInSecs = 3 * ( settings.reportIntervalInSecs < 1 ? 1 : settings.reportIntervalInSecs );
    return limits;
}

/*-------------------------------------------------------------------------*/

CClusterRole::CClusterRole( const SSettings& settings, CStore& store )
    : m_settings( settings )
    , m_store( store )
    , m_registry( MakeRegistryLimits( settings ) )
    , m_hubStore( GUCEF_NULL )
    , m_nextEvaluationInMs( 0 )
    , m_nextStoreOpenInMs( 0 )
    , m_nextPurgeInMs( 0 )
    , m_storeProblemReported( false )
    , m_pendingEvents()
    , m_pendingForgotten()
    , m_secret()
    , m_tokenKey()
    , m_k3sVersion()
    , m_labNode( GUCEF_NULL )
    , m_accessNode( GUCEF_NULL )
    , m_labSession( GUCEF_NULL )
    , m_accessSession( GUCEF_NULL )
    , m_labPolicy( GUCEF_NULL )
    , m_accessPolicy( GUCEF_NULL )
    , m_labHost( GUCEF_NULL )
    , m_accessHost( GUCEF_NULL )
    , m_labService( GUCEF_NULL )
    , m_accessService( GUCEF_NULL )
    , m_entry()
    , m_discoveryClients()
    , m_hubView( GUCEF_NULL )
    , m_web( GUCEF_NULL )
    , m_ciHub( GUCEF_NULL )
    , m_grantHub( GUCEF_NULL )
    , m_fleetHub( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CClusterRole::~CClusterRole()
{GUCEF_TRACE;

    Stop();
}

/*-------------------------------------------------------------------------*/

const SSettings& CClusterRole::GetSettings( void ) const { return m_settings; }
CStore& CClusterRole::GetStore( void ) { return m_store; }
const CORE::CString& CClusterRole::GetSecret( void ) const { return m_secret; }
const CORE::CString& CClusterRole::GetTokenKey( void ) const { return m_tokenKey; }
const CORE::CString& CClusterRole::GetK3sVersion( void ) const { return m_k3sVersion; }

/*-------------------------------------------------------------------------*/

CORE::CString
CClusterRole::GetLabKey( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_labNode ? m_labNode->GetPublicKeyString() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CClusterRole::GetAccessPeerAddress( const COMCORE::CRpcPrincipal& principal ) const
{GUCEF_TRACE;

    CORE::CValueList attributes = principal.attributes;
    CORE::CVariant peerId;
    if ( GUCEF_NULL == m_accessSession || !attributes.TryGetValue( "drn.peerId", peerId ) )
        return CORE::CString::Empty;
    // the session is the node's: read under its lock, the call runs on a thread of the pool
    MT::CScopeMutex lock( m_accessNode->GetLock() );
    DRN::CDRNPeerLinkPtr link = m_accessSession->GetLinkToMember( peerId.AsUInt32() );
    return link.IsNULL() ? CORE::CString::Empty : link->GetRemoteEndpoint().GetHost();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CClusterRole::GetLabPeerAddress( const COMCORE::CRpcPrincipal& principal ) const
{GUCEF_TRACE;

    CORE::CValueList attributes = principal.attributes;
    CORE::CVariant peerId;
    if ( GUCEF_NULL == m_labSession || !attributes.TryGetValue( "drn.peerId", peerId ) )
        return CORE::CString::Empty;
    // the session is the node's: read under its lock, the call runs on a thread of the pool
    MT::CScopeMutex lock( m_labNode->GetLock() );
    DRN::CDRNPeerLinkPtr link = m_labSession->GetLinkToMember( peerId.AsUInt32() );
    return link.IsNULL() ? CORE::CString::Empty : link->GetRemoteEndpoint().GetHost();
}

/*-------------------------------------------------------------------------*/

CNodeRegistry&
CClusterRole::GetRegistry( void )
{GUCEF_TRACE;

    return m_registry;
}

/*-------------------------------------------------------------------------*/

CLabWebSite*
CClusterRole::GetWebSite( void )
{GUCEF_TRACE;

    return m_web;
}

/*-------------------------------------------------------------------------*/

CCiHub*
CClusterRole::GetCiHub( void )
{GUCEF_TRACE;

    return m_ciHub;
}

/*-------------------------------------------------------------------------*/

CGrantHub*
CClusterRole::GetGrantHub( void )
{GUCEF_TRACE;

    return m_grantHub;
}

/*-------------------------------------------------------------------------*/

CFleetHub*
CClusterRole::GetFleetHub( void )
{GUCEF_TRACE;

    return m_fleetHub;
}

/*-------------------------------------------------------------------------*/

void
CClusterRole::StartWebSite( void )
{GUCEF_TRACE;

    if ( !m_settings.web.enabled )
        return;
    m_hubView = GUCEF_NEW CRegistryHubView( m_registry, m_settings.clusterName );
    m_hubView->SetFleetHub( m_fleetHub );
    m_web = GUCEF_NEW CLabWebSite( m_settings.web, m_settings.allowedRanges, *m_hubView, m_store, m_settings.mcpDir,
                                   CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
    CORE::CString problem;
    if ( m_web->Start( problem ) )
        return;
    // the lab goes on without its website: linking, approvals and joining do not depend on it
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefLabLink: The website does not start: " << problem );
    GUCEF_DELETE m_web;
    m_web = GUCEF_NULL;
    GUCEF_DELETE m_hubView;
    m_hubView = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CClusterRole::Update( void )
{GUCEF_TRACE;

    // the fleet follows its sessions and the commands of the command line at every turn of the main loop
    if ( GUCEF_NULL != m_fleetHub )
        m_fleetHub->Update();

    const UInt64 now = NowInMs();
    if ( now < m_nextEvaluationInMs )
        return;
    m_nextEvaluationInMs = now + 1000;
    const UInt64 unixNow = NowInUnixSecs();

    m_registry.Evaluate( now, unixNow );
    if ( GUCEF_NULL != m_ciHub )
        m_ciHub->Update( now );

    vector< SNodeEvent > events;
    m_registry.TakeEvents( events );
    for ( size_t i=0; i<events.size(); ++i )
    {
        SNodeEntry entry;
        const CORE::CString name = m_registry.Find( events[ i ].machineId, entry ) ? entry.report.name : events[ i ].machineId;
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Node " << name << ": " << events[ i ].kind << " (" << events[ i ].detail << ")" );
        // what waits for the database is bounded, the oldest go first
        if ( m_pendingEvents.size() >= 4096 )
            m_pendingEvents.erase( m_pendingEvents.begin() );
        m_pendingEvents.push_back( events[ i ] );
    }
    CORE::CString::StringVector forgotten;
    m_registry.TakeForgotten( forgotten );
    for ( size_t i=0; i<forgotten.size(); ++i )
        m_pendingForgotten.push_back( forgotten[ i ] );

    UpdateStore( now, unixNow );
}

/*-------------------------------------------------------------------------*/

void
CClusterRole::OpenStore( void )
{GUCEF_TRACE;

    if ( m_settings.dbType == "none" )
        return;
    if ( GUCEF_NULL == m_hubStore )
        m_hubStore = GUCEF_NEW CHubStore( m_settings );
    CORE::CString problem;
    if ( !m_hubStore->Open( problem ) )
    {
        // the hub goes on with the nodes in memory; the database is tried again
        if ( !m_storeProblemReported )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The nodes are kept in memory only, the database is not available: " << problem );
        m_storeProblemReported = true;
        m_nextStoreOpenInMs = NowInMs() + 60000;
        return;
    }
    if ( m_storeProblemReported )
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The database is available again" );
    m_storeProblemReported = false;

    // what is stored is what this hub knew before; what it knows now is written again
    vector< SNodeEntry > nodes;
    if ( m_hubStore->LoadNodes( nodes, problem ) )
    {
        m_registry.Load( nodes, NowInMs() );
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << (UInt32) nodes.size() << " nodes were known before" );
    }
    else
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The stored nodes cannot be read: " << problem );
    m_registry.MarkAllDirty();
    m_nextPurgeInMs = 0;
}

/*-------------------------------------------------------------------------*/

void
CClusterRole::UpdateStore( UInt64 monoNowInMs, UInt64 unixNowInSecs )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_hubStore )
    {
        m_pendingEvents.clear();
        m_pendingForgotten.clear();
        return;
    }
    if ( !m_hubStore->IsOpen() )
    {
        if ( monoNowInMs < m_nextStoreOpenInMs )
            return;
        OpenStore();
        if ( !m_hubStore->IsOpen() )
            return;
    }

    CORE::CString problem;
    bool failed = false;
    if ( !m_pendingEvents.empty() )
    {
        if ( m_hubStore->AppendEvents( m_pendingEvents, problem ) )
            m_pendingEvents.clear();
        else
            failed = true;
    }
    if ( !failed && !m_pendingForgotten.empty() )
    {
        if ( m_hubStore->DeleteNodes( m_pendingForgotten, problem ) )
            m_pendingForgotten.clear();
        else
            failed = true;
    }
    if ( !failed )
    {
        vector< SNodeEntry > entries;
        m_registry.CollectForPersist( unixNowInSecs, entries );
        if ( !entries.empty() && !m_hubStore->SaveNodes( entries, problem ) )
        {
            m_registry.MarkAllDirty();
            failed = true;
        }
    }
    if ( !failed && monoNowInMs >= m_nextPurgeInMs )
    {
        m_nextPurgeInMs = monoNowInMs + 3600 * 1000;
        if ( !m_hubStore->PurgeEvents( unixNowInSecs, m_settings.eventRetentionInDays, m_settings.maxStoredEvents, problem ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The history of the nodes cannot be trimmed: " << problem );
    }
    if ( failed )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The nodes cannot be stored, they are kept in memory until the database is back: " << problem );
        m_storeProblemReported = true;
        m_hubStore->Close();
        m_nextStoreOpenInMs = monoNowInMs + 60000;
    }
}

/*-------------------------------------------------------------------------*/

bool
CClusterRole::IsAllowed( const CORE::CString& subject, const CORE::CString::StringSet& roles ) const
{GUCEF_TRACE;

    if ( roles.find( RoleLab ) != roles.end() )
        return true;
    if ( roles.find( RoleApproved ) == roles.end() )
        return false;

    // an approval that was taken back refuses its token
    const CORE::CString machineId = MachineIdOf( subject );
    CORE::CString problem;
    GUCEF::vector< SApproval > approvals;
    if ( machineId.IsNULLOrEmpty() || !m_store.LoadApprovals( approvals, problem ) )
        return false;
    for ( size_t i=0; i<approvals.size(); ++i )
        if ( approvals[ i ].machineId == machineId )
            return approvals[ i ].state == AccessApproved;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CClusterRole::StartEndpoint( bool lab, CORE::CString& problem )
{GUCEF_TRACE;

    const UInt16 port = lab ? m_settings.labPort : m_settings.accessPort;
    DRN::CDRNNodeSettings nodeSettings;
    nodeSettings.serviceName = "gucef-lab";
    nodeSettings.securityPolicy.requireEncryption = true;
    if ( lab )
    {
        // HMAC tokens of the lab secret, for this session only; a key of its own that stays, so machines can pin it
        nodeSettings.auth.authenticatorType = "token";
        nodeSettings.auth.SetSetting( "key", CORE::CVariant( m_tokenKey ) );
        nodeSettings.auth.SetSetting( "expectedSession", CORE::CVariant( LabSessionName ) );
        nodeSettings.staticKeyFile = m_store.GetPath( "lab.key" );
    }
    else
    {
        nodeSettings.auth.authenticatorType = "anonymous";
    }

    DRN::CDRNNode* node = GUCEF_NEW DRN::CDRNNode();
    if ( !node->SetSettings( nodeSettings ) || !node->Start() )
    {
        problem = CORE::CString( "the DRN node of the " ) + ( lab ? "lab" : "access" ) + " endpoint cannot start (is codecspluginMONOCYPHER there?)";
        GUCEF_DELETE node;
        return false;
    }
    CJoinPolicy* policy = GUCEF_NEW CJoinPolicy( *this, lab );
    node->SetAccessPolicy( policy );
    if ( !node->Listen( DRN::CDRNEndpoint( "tcp://0.0.0.0:" + CORE::ToString( port ) ) ) )
    {
        problem = "cannot listen on port " + CORE::ToString( port );
        node->Stop();
        GUCEF_DELETE node;
        GUCEF_DELETE policy;
        return false;
    }

    DRN::CDRNSession* session = node->CreateSession();
    DRN::CDRNSessionSettings sessionSettings;
    sessionSettings.sessionName = lab ? LabSessionName : AccessSessionName;
    sessionSettings.topology = DRN::DRN_TOPOLOGY_CLIENT_SERVER;
    if ( GUCEF_NULL == session || !session->Host( sessionSettings ) )
    {
        problem = "cannot host the DRN session " + sessionSettings.sessionName;
        node->Stop();
        GUCEF_DELETE node;
        GUCEF_DELETE policy;
        return false;
    }

    COMCORE::CRpcHostSettings hostSettings;
    hostSettings.endpointSettings.nodeName = m_settings.clusterName;
    hostSettings.endpointSettings.requireSecureTransport = true;
    COMCORE::CRpcHost* host = GUCEF_NEW COMCORE::CRpcHost( node->GetPulseGenerator(), hostSettings );
    COMCORE::CRpcServiceImpl* service = GUCEF_NULL;
    CORE::CString error;
    COMCORE::CRpcContractPtr contract = lab ? BuildLabContractOfMinor( m_settings.offeredLabMinor, error ) : BuildAccessContract( error );
    if ( lab )
        service = m_labService = GUCEF_NEW CLabService( *this );
    else
        service = m_accessService = GUCEF_NEW CAccessService( *this );
    CORE::CTSharedPtr< DRN::CDRNRpcTransportListener, MT::CMutex > drnListener( GUCEF_NEW DRN::CDRNRpcTransportListener( *session ) );
    COMCORE::CIRpcTransportListenerPtr listener;
    listener = drnListener;
    if ( contract.IsNULL() || !host->RegisterService( contract, lab ? "Lab" : "Access", service, COMCORE::RPC_EXECUTION_THREAD_POOL ) ||
         !host->Start() || !host->AddListener( listener ) || !listener->Listen( CORE::CUri() ) )
    {
        problem = "the RPC service of the " + CORE::CString( lab ? "lab" : "access" ) + " endpoint cannot start " + error;
        GUCEF_DELETE host;
        node->Stop();
        GUCEF_DELETE node;
        GUCEF_DELETE policy;
        return false;
    }

    if ( lab )
    {
        m_labNode = node; m_labSession = session; m_labPolicy = policy; m_labHost = host;
    }
    else
    {
        m_accessNode = node; m_accessSession = session; m_accessPolicy = policy; m_accessHost = host;
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The " << ( lab ? "lab" : "access" ) << " endpoint listens on port " << port );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CClusterRole::Advertise( void )
{GUCEF_TRACE;

    COMCORE::CDiscoveryEntry* entry = GUCEF_NEW COMCORE::CDiscoveryEntry();
    entry->SetServiceType( ServiceType );
    entry->SetApplicationInstanceId( m_settings.clusterName );
    entry->SetInstanceName( m_settings.clusterName );
    entry->SetTtlInSecs( 120 );
    // the host of an endpoint is the address the entry is seen from
    entry->GetEndpoints().push_back( "tcp://0.0.0.0:" + CORE::ToString( m_settings.labPort ) );
    entry->GetAttributes().Set( AttributeCluster, CORE::CVariant( m_settings.clusterName ) );
    entry->GetAttributes().Set( AttributeKey, CORE::CVariant( GetLabKey() ) );
    entry->GetAttributes().Set( AttributeLabPort, CORE::CVariant( CORE::ToString( m_settings.labPort ) ) );
    entry->GetAttributes().Set( AttributeAccessPort, CORE::CVariant( CORE::ToString( m_settings.accessPort ) ) );
    if ( GUCEF_NULL != m_web && m_web->GetPort() > 0 )
        entry->GetAttributes().Set( AttributeWebPort, CORE::CVariant( CORE::ToString( m_web->GetPort() ) ) );
    m_entry = COMCORE::CIDiscoveryEntryPtr( entry );
    COMCORE::CComCoreGlobal::Instance()->GetDiscoveryManager().Advertise( m_entry );
}

/*-------------------------------------------------------------------------*/

bool
CClusterRole::Start( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_store.ReadSecret( m_secret, problem ) )
    {
        problem += ": make one with gucefLabLink --init";
        return false;
    }
    m_tokenKey = DeriveTokenKey( m_secret );
    if ( m_tokenKey.IsNULLOrEmpty() )
    {
        problem = "the key of the tokens cannot be derived (HKDF)";
        return false;
    }

    // the version machines join with is that of the k3s of this node
    std::string output;
    Int32 exitCode = -1;
    CORE::CProcess::TStringVector args;
    args.push_back( "--version" );
    if ( RunProgram( m_settings.k3sBin, args, CORE::CProcess::TStringMap(), 10000, output, exitCode ) && 0 == exitCode )
    {
        CORE::CString::StringVector words = CORE::CString( output.c_str() ).ParseElements( ' ', false );
        if ( words.size() >= 3 )
            m_k3sVersion = words[ 2 ];
    }

    // the nodes this hub knew before are loaded before any report arrives
    OpenStore();

    // the CI configuration, before the lab endpoint answers CiConfig
    if ( GUCEF_NULL == m_ciHub )
        m_ciHub = GUCEF_NEW CCiHub( m_settings, m_store );
    m_ciHub->Start();
    if ( GUCEF_NULL == m_grantHub )
        m_grantHub = GUCEF_NEW CGrantHub( m_settings, m_store );
    m_grantHub->Start();

    if ( !StartEndpoint( true, problem ) || !StartEndpoint( false, problem ) )
    {
        Stop();
        return false;
    }
    if ( !AddDiscoveryClients( m_settings, "gucef-lablink", m_discoveryClients ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: No discovery is available: machines find the cluster only when they are told where it is" );

    // the patch endpoint: the lab goes on without it, linking, approvals and joining do not depend on it, and it is tried again
    if ( m_settings.patch.enabled )
    {
        SSettings fleetSettings = m_settings;
        fleetSettings.patch.lanDiscovery = fleetSettings.patch.lanDiscovery && ( m_settings.useMdns || m_settings.useBroadcast );
        m_fleetHub = GUCEF_NEW CFleetHub( fleetSettings, m_store, CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
        m_fleetHub->SetMachineNames( &m_registry );
        CORE::CString fleetProblem;
        if ( !m_fleetHub->Start( fleetProblem ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefLabLink: The patch endpoint does not start, it is tried again in " <<
                             ( m_settings.patch.retryStartMs / 1000 ) << " seconds: " << fleetProblem );
    }
    StartWebSite();
    Advertise();
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Cluster " << m_settings.clusterName << " (k3s " << m_k3sVersion << ") answers machines in " <<
                      m_settings.allowedRanges.Describe() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CClusterRole::Stop( void )
{GUCEF_TRACE;

    COMCORE::CDiscoveryManager& manager = COMCORE::CComCoreGlobal::Instance()->GetDiscoveryManager();
    if ( !m_entry.IsNULL() )
    {
        manager.Withdraw( m_entry );
        m_entry.Unlink();
    }
    for ( size_t i=0; i<m_discoveryClients.size(); ++i )
        manager.UnregisterDiscoveryClient( m_discoveryClients[ i ] );
    m_discoveryClients.clear();

    GUCEF_DELETE m_web;
    m_web = GUCEF_NULL;
    GUCEF_DELETE m_hubView;
    m_hubView = GUCEF_NULL;

    // the orders are written, the nodes are told the hub goes
    GUCEF_DELETE m_fleetHub;
    m_fleetHub = GUCEF_NULL;

    COMCORE::CRpcHost** hosts[ 2 ] = { &m_labHost, &m_accessHost };
    DRN::CDRNNode** nodes[ 2 ] = { &m_labNode, &m_accessNode };
    CJoinPolicy** policies[ 2 ] = { &m_labPolicy, &m_accessPolicy };
    for ( int i=0; i<2; ++i )
    {
        if ( GUCEF_NULL != *hosts[ i ] )
        {
            (*hosts[ i ])->Stop();
            GUCEF_DELETE *hosts[ i ];
            *hosts[ i ] = GUCEF_NULL;
        }
        if ( GUCEF_NULL != *nodes[ i ] )
        {
            (*nodes[ i ])->Stop();
            (*nodes[ i ])->SetAccessPolicy( GUCEF_NULL );
            GUCEF_DELETE *nodes[ i ];
            *nodes[ i ] = GUCEF_NULL;
        }
        GUCEF_DELETE *policies[ i ];
        *policies[ i ] = GUCEF_NULL;
    }
    m_labSession = m_accessSession = GUCEF_NULL;
    GUCEF_DELETE m_labService;
    m_labService = GUCEF_NULL;
    GUCEF_DELETE m_accessService;
    m_accessService = GUCEF_NULL;
    GUCEF_DELETE m_ciHub;
    m_ciHub = GUCEF_NULL;
    GUCEF_DELETE m_grantHub;
    m_grantHub = GUCEF_NULL;

    // the last changes go to the database, and it is closed
    if ( GUCEF_NULL != m_hubStore )
    {
        if ( m_hubStore->IsOpen() )
        {
            vector< SNodeEvent > events;
            m_registry.TakeEvents( events );
            for ( size_t i=0; i<events.size(); ++i )
                m_pendingEvents.push_back( events[ i ] );
            m_registry.Evaluate( NowInMs(), NowInUnixSecs() );
            m_nextPurgeInMs = NowInMs() + 3600 * 1000;
            UpdateStore( NowInMs(), NowInUnixSecs() );
        }
        GUCEF_DELETE m_hubStore;
        m_hubStore = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/
