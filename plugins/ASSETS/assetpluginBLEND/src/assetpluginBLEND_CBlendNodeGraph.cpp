/*
 *  assetpluginBLEND: The node tree of a material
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
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "assetpluginBLEND_CBlendNodeGraph.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** bNode.flag: the node is the active output of its kind */
static const Int64 NodeActiveOutput = 64;

/** The deepest chain of reroutes and groups that is followed; a longer chain is a loop */
static const UInt32 MaxTraceDepth = 128;

UInt64
AddressOf( const CBlendStructView& view )
{
    return GUCEF_NULL == view.GetFile() ? 0 : view.GetFile()->GetAddressOfOffset( view.GetOffset() );
}

bool
IsSameSocket( const CBlendStructView& socket, UInt64 address )
{
    return 0 != address && socket.IsValid() && AddressOf( socket ) == address;
}

}

/*-------------------------------------------------------------------------*/

CBlendNodeGraph::CSource::CSource( void )
    : m_node()
    , m_outputSocket()
    , m_inputSocket()
    , m_groups()
{GUCEF_TRACE;

}

bool CBlendNodeGraph::CSource::IsLinked( void ) const { return m_node.IsValid(); }
const CBlendStructView& CBlendNodeGraph::CSource::GetNode( void ) const { return m_node; }
const CBlendStructView& CBlendNodeGraph::CSource::GetOutputSocket( void ) const { return m_outputSocket; }
const CBlendStructView& CBlendNodeGraph::CSource::GetInputSocket( void ) const { return m_inputSocket; }
const CBlendNodeGraph::TViewVector& CBlendNodeGraph::CSource::GetGroups( void ) const { return m_groups; }

void
CBlendNodeGraph::CSource::SetNode( const CBlendStructView& node, const CBlendStructView& outputSocket )
{GUCEF_TRACE;

    m_node = node;
    m_outputSocket = outputSocket;
}

void CBlendNodeGraph::CSource::SetInputSocket( const CBlendStructView& inputSocket ) { m_inputSocket = inputSocket; }
void CBlendNodeGraph::CSource::SetGroups( const TViewVector& groups ) { m_groups = groups; }

/*-------------------------------------------------------------------------*/

CBlendNodeGraph::CBlendNodeGraph( const CBlendStructView& tree )
    : m_tree( tree )
{GUCEF_TRACE;

}

bool CBlendNodeGraph::IsValid( void ) const { return m_tree.IsValid(); }
const CBlendStructView& CBlendNodeGraph::GetTree( void ) const { return m_tree; }

/*-------------------------------------------------------------------------*/

void
CBlendNodeGraph::GetNodes( const CBlendStructView& tree, TViewVector& nodes )
{GUCEF_TRACE;

    nodes.clear();
    if ( tree.IsValid() )
        tree.GetList( "nodes", nodes );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendNodeGraph::GetNodeTypeName( const CBlendStructView& node )
{GUCEF_TRACE;

    return node.GetString( "idname" );
}

/*-------------------------------------------------------------------------*/

bool
CBlendNodeGraph::FindOutputNode( const CORE::CString& idName, CBlendStructView& node ) const
{GUCEF_TRACE;

    TViewVector nodes;
    GetNodes( m_tree, nodes );
    bool isFound = false;
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        if ( nodes[ n ].GetString( "idname" ) != idName )
            continue;
        if ( !isFound || 0 != ( nodes[ n ].GetInt( "flag" ) & NodeActiveOutput ) )
        {
            node = nodes[ n ];
            isFound = true;
        }
        if ( 0 != ( nodes[ n ].GetInt( "flag" ) & NodeActiveOutput ) )
            break;
    }
    return isFound;
}

/*-------------------------------------------------------------------------*/

bool
CBlendNodeGraph::FindNode( const CORE::CString& idName, CBlendStructView& node ) const
{GUCEF_TRACE;

    TViewVector nodes;
    GetNodes( m_tree, nodes );
    for ( size_t n=0; n<nodes.size(); ++n )
        if ( nodes[ n ].GetString( "idname" ) == idName )
        {
            node = nodes[ n ];
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CBlendNodeGraph::FindSocket( const CBlendStructView& node, bool isInput, const CORE::CString& name, CBlendStructView& socket )
{GUCEF_TRACE;

    TViewVector sockets;
    if ( !node.GetList( isInput ? "inputs" : "outputs", sockets ) )
        return false;
    for ( size_t s=0; s<sockets.size(); ++s )
        if ( sockets[ s ].GetString( "identifier" ) == name )
        {
            socket = sockets[ s ];
            return true;
        }
    for ( size_t s=0; s<sockets.size(); ++s )
        if ( sockets[ s ].GetString( "name" ) == name )
        {
            socket = sockets[ s ];
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendNodeGraph::ReadSocketValue( const CBlendStructView& socket, Float32 values[ 4 ] )
{GUCEF_TRACE;

    const CBlendStructView value = socket.Deref( "default_value" );
    if ( !value.IsValid() )
        return 0;
    const CORE::CString type = value.GetStructName();
    for ( UInt32 i=0; i<4; ++i )
        values[ i ] = 0.0f;
    if ( "bNodeSocketValueRGBA" == type )
        return value.GetFloats( "value", values, 4 );
    if ( "bNodeSocketValueVector" == type )
        return value.GetFloats( "value", values, 3 );
    if ( "bNodeSocketValueFloat" == type )
    {
        values[ 0 ] = (Float32) value.GetFloat( "value", 0.0 );
        return 1;
    }
    if ( "bNodeSocketValueInt" == type || "bNodeSocketValueBoolean" == type )
    {
        values[ 0 ] = (Float32) value.GetInt( "value", 0 );
        return 1;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

CBlendNodeGraph::CSource
CBlendNodeGraph::Trace( const CBlendStructView& node, const CORE::CString& inputName, const TViewVector& groups ) const
{GUCEF_TRACE;

    CBlendStructView input;
    if ( !FindSocket( node, true, inputName, input ) )
    {
        CSource none;
        none.SetGroups( groups );
        return none;
    }
    return TraceInput( input, groups, 0 );
}

/*-------------------------------------------------------------------------*/

CBlendNodeGraph::CSource
CBlendNodeGraph::TraceSocket( const CBlendStructView& inputSocket, const TViewVector& groups ) const
{GUCEF_TRACE;

    return TraceInput( inputSocket, groups, 0 );
}

/*-------------------------------------------------------------------------*/

CBlendNodeGraph::CSource
CBlendNodeGraph::TraceInput( const CBlendStructView& inputSocket, const TViewVector& groups, UInt32 depth ) const
{GUCEF_TRACE;

    CSource result;
    result.SetInputSocket( inputSocket );
    result.SetGroups( groups );
    if ( depth > MaxTraceDepth )
        return result;

    const CBlendStructView tree = groups.empty() ? m_tree : groups.back().Deref( "id" );
    const UInt64 address = AddressOf( inputSocket );
    TViewVector links;
    if ( !tree.IsValid() || 0 == address || !tree.GetList( "links", links ) )
        return result;
    for ( size_t l=0; l<links.size(); ++l )
    {
        if ( links[ l ].GetPointer( "tosock" ) != address )
            continue;
        const CBlendStructView from = links[ l ].Deref( "fromnode" );
        const CBlendStructView fromSocket = links[ l ].Deref( "fromsock" );
        if ( !from.IsValid() )
            return result;
        const CORE::CString type = from.GetString( "idname" );

        if ( "NodeReroute" == type )
        {
            TViewVector inputs;
            if ( from.GetList( "inputs", inputs ) && !inputs.empty() )
            {
                CSource through = TraceInput( inputs.front(), groups, depth + 1 );
                through.SetInputSocket( inputSocket );
                return through;
            }
            return result;
        }
        if ( "ShaderNodeGroup" == type || "GroupNode" == type )
        {
            // into the group: the input of the output node of the group that has the identifier of the socket
            const CBlendStructView groupTree = from.Deref( "id" );
            TViewVector groupNodes;
            GetNodes( groupTree, groupNodes );
            CBlendStructView outputNode;
            for ( size_t n=0; n<groupNodes.size(); ++n )
                if ( "NodeGroupOutput" == groupNodes[ n ].GetString( "idname" ) && ( !outputNode.IsValid() || 0 != ( groupNodes[ n ].GetInt( "flag" ) & NodeActiveOutput ) ) )
                    outputNode = groupNodes[ n ];
            CBlendStructView groupInput;
            if ( outputNode.IsValid() && FindSocket( outputNode, true, fromSocket.GetString( "identifier" ), groupInput ) )
            {
                TViewVector inside = groups;
                inside.push_back( from );
                CSource through = TraceInput( groupInput, inside, depth + 1 );
                through.SetInputSocket( inputSocket );
                return through;
            }
            return result;
        }
        if ( "NodeGroupInput" == type && !groups.empty() )
        {
            // out of the group: the input of the group node with the identifier of the socket
            CBlendStructView groupNodeInput;
            if ( FindSocket( groups.back(), true, fromSocket.GetString( "identifier" ), groupNodeInput ) )
            {
                TViewVector outside = groups;
                outside.pop_back();
                CSource through = TraceInput( groupNodeInput, outside, depth + 1 );
                through.SetInputSocket( inputSocket );
                return through;
            }
            return result;
        }
        result.SetNode( from, fromSocket );
        return result;
    }
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
