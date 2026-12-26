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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_PRODMAN_CFLEETORDERSTATE_H
#include "gucefPRODMAN_CFleetOrderState.h"
#define GUCEF_PRODMAN_CFLEETORDERSTATE_H
#endif /* GUCEF_PRODMAN_CFLEETORDERSTATE_H ? */

#include "gucefLabLink_Protocol.h"
#include "gucefLabLink_CiRegistryFile.h"
#include "gucefLabLink_FleetRequests.h"
#include "gucefLabLink_FleetCommands.h"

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

/** An order document is a small JSON file */
static const UInt32 MaxOrderFileBytes = 256 * 1024;

/*-------------------------------------------------------------------------*/

static CORE::CString
Text( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
RequestCommandOf( const CORE::CString& command )
{GUCEF_TRACE;

    if ( command == "--fleet-pair" ) return "pair";
    if ( command == "--fleet-devices" ) return "devices";
    if ( command == "--fleet-revoke" ) return "revoke";
    if ( command == "--fleet-nodes" ) return "nodes";
    if ( command == "--fleet-order" ) return "order";
    if ( command == "--fleet-status" ) return "status";
    if ( command == "--fleet-halt" ) return "halt";
    if ( command == "--fleet-resume" ) return "resume";
    if ( command == "--fleet-cancel" ) return "cancel";
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** The lines of the state of one order */
static void
DescribeOrder( const PRODMAN::CFleetOrderState& state, CORE::CString::StringVector& lines )
{GUCEF_TRACE;

    const PRODMAN::CFleetOrder& order = state.order;
    CORE::CString line = order.orderId + ": " + PRODMAN::FleetOrderKindToString( order.kind ) + " " + order.product + " " + order.channel + " " + CORE::ToString( order.sequence ) + ", " +
                         PRODMAN::FleetOrderModeToString( order.mode ) + ", " + PRODMAN::FleetOrderStrategyToString( order.strategy ) + ", " +
                         PRODMAN::FleetOrderStatusToString( state.status );
    if ( !state.statusReason.IsNULLOrEmpty() )
        line += " (" + state.statusReason + ")";
    if ( PRODMAN::FLEETORDERSTRATEGY_WAVES == order.strategy )
        line += ", wave " + CORE::ToString( state.currentWave + 1 ) + " of " + CORE::ToString( state.waveCount );
    lines.push_back( line );
    if ( state.nodes.empty() )
        lines.push_back( "  no node is addressed yet" );
    for ( size_t i=0; i<state.nodes.size(); ++i )
    {
        const PRODMAN::CFleetNodeOrderState& node = state.nodes[ i ];
        lines.push_back( "  " + node.name + "  " + node.machineId + "  " + PRODMAN::FleetNodeStateToString( node.GetDisplayState() ) +
                         "  wave " + CORE::ToString( node.wave + 1 ) + ( node.detail.IsNULLOrEmpty() ? CORE::CString::Empty : "  " + node.detail ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CFleetCommands::IsFlag( const CORE::CString& arg )
{GUCEF_TRACE;

    return arg == "--no-patch" || arg == "--fleet-pair" || arg == "--fleet-devices" || arg == "--fleet-nodes" || arg == "--fleet-status" || arg == "--dry-run";
}

/*-------------------------------------------------------------------------*/

bool
CFleetCommands::ParseOption( const CORE::CString& arg, const CORE::CString& value, SPatchSettings& patch, SFleetCommandOptions& options,
                             CORE::CString& command, CORE::CString& commandArgument )
{GUCEF_TRACE;

    if ( arg == "--no-patch" ) patch.enabled = false;
    else if ( arg == "--patch-port" ) patch.port = (UInt16) CORE::StringToUInt32( value, DefaultPatchPort );
    else if ( arg == "--patch-pairing-port" ) patch.pairingPort = (UInt16) CORE::StringToUInt32( value, DefaultPatchPairingPort );
    else if ( arg == "--patch-listen" ) patch.listenAddress = value;
    else if ( arg == "--patch-host" ) patch.host = value;
    else if ( arg == "--patch-repository" ) patch.repositoryDir = value;
    else if ( arg == "--patch-machinery" ) patch.machinery = value;
    else if ( arg == "--fleet-pair-seconds" ) options.pairSeconds = CORE::StringToUInt32( value, 0 );
    else if ( arg == "--fleet-wait" ) options.waitSeconds = CORE::StringToUInt32( value, 30 );
    else if ( arg == "--dry-run" ) options.dryRun = true;
    else if ( arg == "--fleet-pair" || arg == "--fleet-devices" || arg == "--fleet-nodes" || arg == "--fleet-status" || arg == "--fleet-revoke" ||
              arg == "--fleet-order" || arg == "--fleet-halt" || arg == "--fleet-resume" || arg == "--fleet-cancel" )
    {
        command = arg;
        commandArgument = value;
    }
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetCommands::IsCommand( const CORE::CString& command )
{GUCEF_TRACE;

    return !RequestCommandOf( command ).IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

const char*
CFleetCommands::Usage( void )
{GUCEF_TRACE;

    return "Patch endpoint (cluster): --no-patch, --patch-port N, --patch-pairing-port N, --patch-listen ADDR, --patch-host HOST, --patch-repository DIR, --patch-machinery NAME.\n"
           "Fleet (cluster, act on the running hub): --fleet-pair [--fleet-pair-seconds N], --fleet-devices, --fleet-revoke ID|NAME, --fleet-nodes,\n"
           "  --fleet-order FILE [--dry-run], --fleet-status[=ORDER], --fleet-halt ORDER, --fleet-resume ORDER, --fleet-cancel ORDER, --fleet-wait SECONDS.\n";
}

/*-------------------------------------------------------------------------*/

int
CFleetCommands::Run( const CStore& store, const SFleetCommandOptions& options, const CORE::CString& command, const CORE::CString& argument,
                     CORE::CString::StringVector& lines )
{GUCEF_TRACE;

    lines.clear();
    const CORE::CString requestCommand = RequestCommandOf( command );
    if ( requestCommand.IsNULLOrEmpty() )
    {
        lines.push_back( "gucefLabLink: " + command + " is not a command of the fleet" );
        return 2;
    }
    if ( !CCiRegistryFile::IsJsonCodecAvailable() )
    {
        lines.push_back( "gucefLabLink: the plugin dstorepluginJSONPARSER is not there: the commands of the fleet need it" );
        return 1;
    }

    CORE::CDataNode request( "request", GUCEF_DATATYPE_OBJECT );
    request.SetAttribute( "command", requestCommand );
    request.SetAttribute( "argument", argument );
    if ( requestCommand == "pair" )
        request.SetAttribute( "seconds", options.pairSeconds );
    if ( requestCommand == "revoke" || requestCommand == "halt" || requestCommand == "resume" || requestCommand == "cancel" || requestCommand == "order" )
    {
        if ( argument.IsNULLOrEmpty() )
        {
            lines.push_back( "gucefLabLink: " + command + " needs " + ( requestCommand == "order" ? "a file" : requestCommand == "revoke" ? "a device" : "an order id" ) );
            return 2;
        }
    }
    if ( requestCommand == "order" )
    {
        // the file of the operator, wherever it is: read as the other files the command line is given
        CORE::CDynamicBuffer bytes;
        if ( !CORE::FileExists( argument ) || !bytes.LoadContentFromFile( argument ) )
        {
            lines.push_back( "gucefLabLink: the order document " + argument + " cannot be read" );
            return 1;
        }
        if ( bytes.GetDataSize() > MaxOrderFileBytes )
        {
            lines.push_back( "gucefLabLink: the order document " + argument + " is larger than " + CORE::ToString( MaxOrderFileBytes / 1024 ) + " KiB" );
            return 1;
        }
        CORE::CDataNode order;
        const CORE::CString json = 0 == bytes.GetDataSize() ? CORE::CString::Empty : CORE::CString( static_cast< const char* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize() );
        if ( !CFleetRequests::FromJson( json, order ) )
        {
            lines.push_back( "gucefLabLink: the order document " + argument + " is not a JSON document" );
            return 1;
        }
        order.SetName( "order" );
        request.AddChild( order );
        request.SetAttribute( "dryRun", options.dryRun );
        request.SetAttribute( "argument", CORE::CString::Empty );
    }

    CORE::CString id;
    CORE::CString problem;
    if ( !CFleetRequests::Submit( store, request, id, problem ) )
    {
        lines.push_back( "gucefLabLink: the request cannot be handed to the hub: " + problem );
        return 1;
    }
    const UInt64 end = NowInMs() + (UInt64) options.waitSeconds * 1000;
    CORE::CDataNode answer;
    for ( ;; )
    {
        bool ready = false;
        if ( !CFleetRequests::Collect( store, id, answer, ready, problem ) )
        {
            lines.push_back( "gucefLabLink: " + problem );
            return 1;
        }
        if ( ready )
            break;
        if ( NowInMs() >= end )
        {
            CFleetRequests::Withdraw( store, id );
            lines.push_back( "gucefLabLink: the hub did not answer within " + CORE::ToString( options.waitSeconds ) + " seconds: is the service running as the cluster, "
                             "with this state directory (" + store.GetStateDir() + ")?" );
            return 1;
        }
        MT::ThreadDelay( 50 );
    }
    if ( !answer.GetAttributeValueOrChildValueByName( "ok" ).AsBool( false, true ) )
    {
        lines.push_back( "gucefLabLink: " + Text( answer, "error" ) );
        return 1;
    }
    Describe( requestCommand, answer, options.dryRun, lines );
    return 0;
}

/*-------------------------------------------------------------------------*/

void
CFleetCommands::Describe( const CORE::CString& command, const CORE::CDataNode& answer, bool dryRun, CORE::CString::StringVector& lines )
{GUCEF_TRACE;

    const CORE::CDataNodeSerializableSettings serializable;
    if ( command == "pair" )
    {
        const UInt64 expires = answer.GetAttributeValueOrChildValueByName( "expiresUtcMs" ).AsUInt64( 0, true );
        const UInt64 now = CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
        CORE::CString::StringVector endpoints;
        answer.GetValuesOfChildByName( "pairingEndpoints", endpoints );
        CORE::CString hub = endpoints.empty() ? CORE::CString( "<hub>:47815" ) : endpoints[ 0 ];
        if ( hub.StartsWith( "tcp://" ) )
            hub = hub.CutChars( 6, true );
        const CORE::CString code = Text( answer, "code" );
        lines.push_back( "A pairing window for one fleet node is open for " + CORE::ToString( ( expires > now ? expires - now : 0 ) / 1000 ) + " seconds." );
        lines.push_back( "" );
        lines.push_back( "  " + code );
        lines.push_back( "" );
        lines.push_back( "On the node: GUPPatchingService pair --hub " + hub + " --code " + code );
        lines.push_back( "The key of the hub, which the node pins: " + Text( answer, "keyFingerprint" ) );
        return;
    }
    if ( command == "devices" )
    {
        const CORE::CDataNode* devices = answer.FindChild( "devices" );
        if ( GUCEF_NULL == devices || 0 == devices->GetNrOfChildNodes() )
        {
            lines.push_back( "No device paired with the patch endpoint." );
            return;
        }
        for ( CORE::CDataNode::const_iterator i = devices->ConstBegin(); i != devices->ConstEnd(); ++i )
        {
            const CORE::CDataNode& device = *(*i);
            CORE::CString::StringSet roles;
            device.GetValuesOfChildByName( "roles", roles );
            CORE::CString roleText;
            for ( CORE::CString::StringSet::const_iterator r = roles.begin(); r != roles.end(); ++r )
                roleText += ( roleText.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( "," ) ) + (*r);
            lines.push_back( Text( device, "deviceId" ) + "  " + Text( device, "status" ) + "  " + Text( device, "kind" ) + "  " + roleText + "  " +
                             Text( device, "name" ) + "  " + Text( device, "lastAddress" ) );
        }
        return;
    }
    if ( command == "revoke" )
    {
        lines.push_back( Text( answer, "deviceId" ) + " is revoked: its links are closed and it is refused from now on." );
        return;
    }
    if ( command == "order" )
    {
        if ( !dryRun )
        {
            lines.push_back( "The order " + Text( answer, "orderId" ) + " is taken on; follow it with --fleet-status=" + Text( answer, "orderId" ) );
            return;
        }
        PRODMAN::CFleetOrderState preview;
        const CORE::CDataNode* node = answer.FindChild( "preview" );
        if ( GUCEF_NULL == node || !preview.Deserialize( *node, serializable ) )
        {
            lines.push_back( "The hub gave no preview." );
            return;
        }
        lines.push_back( "Dry run, nothing is taken on. The order would address " + CORE::ToString( (UInt32) preview.nodes.size() ) + " nodes:" );
        DescribeOrder( preview, lines );
        return;
    }
    if ( command == "status" )
    {
        const CORE::CDataNode* orders = answer.FindChild( "orders" );
        if ( GUCEF_NULL == orders || 0 == orders->GetNrOfChildNodes() )
        {
            lines.push_back( "The hub holds no order." );
            return;
        }
        for ( CORE::CDataNode::const_iterator i = orders->ConstBegin(); i != orders->ConstEnd(); ++i )
        {
            PRODMAN::CFleetOrderState state;
            if ( state.Deserialize( *(*i), serializable ) )
                DescribeOrder( state, lines );
        }
        return;
    }
    if ( command == "halt" || command == "resume" || command == "cancel" )
    {
        lines.push_back( "The order " + Text( answer, "orderId" ) + " is " + Text( answer, "status" ) + "." );
        return;
    }
    if ( command == "nodes" )
    {
        const CORE::CDataNode* fleet = answer.FindChild( "fleet" );
        const CORE::CDataNode* nodes = GUCEF_NULL != fleet ? fleet->FindChild( "nodes" ) : GUCEF_NULL;
        if ( GUCEF_NULL != fleet && !fleet->GetAttributeValueOrChildValueByName( "served" ).AsBool( false, true ) )
            lines.push_back( "The patch endpoint of the hub does not run." );
        if ( GUCEF_NULL == nodes || 0 == nodes->GetNrOfChildNodes() )
        {
            lines.push_back( "No node paired with the patch endpoint." );
            return;
        }
        for ( CORE::CDataNode::const_iterator i = nodes->ConstBegin(); i != nodes->ConstEnd(); ++i )
        {
            const CORE::CDataNode& node = *(*i);
            const bool announced = node.GetAttributeValueOrChildValueByName( "announced" ).AsBool( false, true );
            const bool connected = node.GetAttributeValueOrChildValueByName( "connected" ).AsBool( false, true );
            const CORE::CString name = announced ? Text( node, "name" ) : Text( node, "deviceName" );
            lines.push_back( Text( node, "deviceId" ) + "  " + name + "  " + Text( node, "status" ) + "  " +
                             ( connected ? "connected" : announced ? "not connected" : "never announced" ) +
                             ( announced ? "  " + Text( node, "os" ) + "/" + Text( node, "arch" ) : CORE::CString::Empty ) );
            if ( !Text( node, "labMachineId" ).IsNULLOrEmpty() )
                lines.push_back( "  is the machine " + Text( node, "labMachineId" ) + " of the lab" );
            const CORE::CDataNode* targets = node.FindChild( "targets" );
            if ( GUCEF_NULL != targets )
            {
                for ( CORE::CDataNode::const_iterator t = targets->ConstBegin(); t != targets->ConstEnd(); ++t )
                {
                    const CORE::CDataNode& target = *(*t);
                    lines.push_back( "  runs " + Text( target, "product" ) + " " + Text( target, "channel" ) + " " + Text( target, "installedSequence" ) +
                                     " (" + Text( target, "installedVersion" ) + "), force push " + Text( target, "forcePush" ) );
                }
            }
            const CORE::CDataNode* inOrders = node.FindChild( "orders" );
            if ( GUCEF_NULL != inOrders )
            {
                for ( CORE::CDataNode::const_iterator o = inOrders->ConstBegin(); o != inOrders->ConstEnd(); ++o )
                {
                    const CORE::CDataNode& entry = *(*o);
                    lines.push_back( "  " + Text( entry, "kind" ) + " order " + Text( entry, "orderId" ) + " (" + Text( entry, "orderStatus" ) + "): " + Text( entry, "state" ) +
                                     ( Text( entry, "detail" ).IsNULLOrEmpty() ? CORE::CString::Empty : ", " + Text( entry, "detail" ) ) );
                }
            }
        }
        return;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/
