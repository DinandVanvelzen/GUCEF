/*
 *  assetpluginBLEND_TestApp: Test application for the Blender file plugin of the asset converter (assetpluginBLEND)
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

#include "TestBlendNodes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestNodeTree::CSocket::CSocket( void )
    : identifier()
    , name()
    , kind( TESTSOCKET_NONE )
    , address( 0 )
{
    values[ 0 ] = values[ 1 ] = values[ 2 ] = values[ 3 ] = 0.0f;
}

CTestNodeTree::CNode::CNode( void )
    : idName()
    , flag( 0 )
    , custom1( 0 )
    , id( 0 )
    , storageName()
    , storageBytes()
    , inputs()
    , outputs()
    , address( 0 )
{
}

/*-------------------------------------------------------------------------*/

CTestNodeTree::CTestNodeTree( CTestBlendBuilder& builder )
    : m_builder( builder )
    , m_nodes()
    , m_links()
{
}

/*-------------------------------------------------------------------------*/

UInt32
CTestNodeTree::AddNode( const CORE::CString& idName, Int64 flag, Int64 custom1 )
{
    CNode node;
    node.idName = idName;
    node.flag = flag;
    node.custom1 = custom1;
    node.address = m_builder.File().NewAddress();
    m_nodes.push_back( node );
    return (UInt32) m_nodes.size() - 1;
}

void CTestNodeTree::SetId( UInt32 node, UInt64 address ) { m_nodes[ node ].id = address; }

void
CTestNodeTree::SetStorage( UInt32 node, const CTestStruct& storage )
{
    m_nodes[ node ].storageName = storage.GetStructName();
    m_nodes[ node ].storageBytes = storage.GetBytes();
}

/*-------------------------------------------------------------------------*/

void
CTestNodeTree::AddSocket( GUCEF::vector< CSocket >& sockets, const CORE::CString& identifier, const CORE::CString& name, ETestSocketKind kind, Float32 a, Float32 b, Float32 c, Float32 d )
{
    CSocket socket;
    socket.identifier = identifier;
    socket.name = name;
    socket.kind = kind;
    socket.values[ 0 ] = a;
    socket.values[ 1 ] = b;
    socket.values[ 2 ] = c;
    socket.values[ 3 ] = d;
    socket.address = m_builder.File().NewAddress();
    sockets.push_back( socket );
}

void CTestNodeTree::AddInput( UInt32 node, const CORE::CString& identifier ) { AddSocket( m_nodes[ node ].inputs, identifier, identifier, TESTSOCKET_NONE, 0, 0, 0, 0 ); }
void CTestNodeTree::AddInputFloat( UInt32 node, const CORE::CString& identifier, Float32 value ) { AddSocket( m_nodes[ node ].inputs, identifier, identifier, TESTSOCKET_FLOAT, value, 0, 0, 0 ); }
void CTestNodeTree::AddInputColor( UInt32 node, const CORE::CString& identifier, Float32 r, Float32 g, Float32 b, Float32 a ) { AddSocket( m_nodes[ node ].inputs, identifier, identifier, TESTSOCKET_COLOR, r, g, b, a ); }
void CTestNodeTree::AddInputVector( UInt32 node, const CORE::CString& identifier, Float32 x, Float32 y, Float32 z ) { AddSocket( m_nodes[ node ].inputs, identifier, identifier, TESTSOCKET_VECTOR, x, y, z, 0 ); }
void CTestNodeTree::AddInputInt( UInt32 node, const CORE::CString& identifier, Int32 value ) { AddSocket( m_nodes[ node ].inputs, identifier, identifier, TESTSOCKET_INT, (Float32) value, 0, 0, 0 ); }
void CTestNodeTree::AddNamedInputFloat( UInt32 node, const CORE::CString& identifier, const CORE::CString& name, Float32 value ) { AddSocket( m_nodes[ node ].inputs, identifier, name, TESTSOCKET_FLOAT, value, 0, 0, 0 ); }
void CTestNodeTree::AddOutput( UInt32 node, const CORE::CString& identifier ) { AddSocket( m_nodes[ node ].outputs, identifier, identifier, TESTSOCKET_NONE, 0, 0, 0, 0 ); }
void CTestNodeTree::AddOutputFloat( UInt32 node, const CORE::CString& identifier, Float32 value ) { AddSocket( m_nodes[ node ].outputs, identifier, identifier, TESTSOCKET_FLOAT, value, 0, 0, 0 ); }
void CTestNodeTree::AddOutputColor( UInt32 node, const CORE::CString& identifier, Float32 r, Float32 g, Float32 b, Float32 a ) { AddSocket( m_nodes[ node ].outputs, identifier, identifier, TESTSOCKET_COLOR, r, g, b, a ); }

/*-------------------------------------------------------------------------*/

void
CTestNodeTree::SetInputValue( UInt32 node, const CORE::CString& identifier, Float32 a, Float32 b, Float32 c, Float32 d )
{
    CSocket& socket = m_nodes[ node ].inputs[ FindSocket( m_nodes[ node ].inputs, identifier ) ];
    socket.values[ 0 ] = a;
    socket.values[ 1 ] = b;
    socket.values[ 2 ] = c;
    socket.values[ 3 ] = d;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestNodeTree::FindSocket( const GUCEF::vector< CSocket >& sockets, const CORE::CString& identifier ) const
{
    for ( size_t s=0; s<sockets.size(); ++s )
        if ( sockets[ s ].identifier == identifier )
            return (UInt32) s;
    throw 1;    // a test that links a socket it did not add is wrong
}

void
CTestNodeTree::Link( UInt32 fromNode, const CORE::CString& outputIdentifier, UInt32 toNode, const CORE::CString& inputIdentifier )
{
    CLinkInfo link;
    link.fromNode = fromNode;
    link.fromSocket = FindSocket( m_nodes[ fromNode ].outputs, outputIdentifier );
    link.toNode = toNode;
    link.toSocket = FindSocket( m_nodes[ toNode ].inputs, inputIdentifier );
    m_links.push_back( link );
}

/*-------------------------------------------------------------------------*/

UInt64
CTestNodeTree::WriteSockets( const GUCEF::vector< CSocket >& sockets, UInt64& last )
{
    CTestBlendFile& file = m_builder.File();
    const bool little = file.IsLittleEndian();
    last = 0;
    for ( size_t s=0; s<sockets.size(); ++s )
    {
        const CSocket& item = sockets[ s ];
        CTestStruct socket( file.GetSdna(), "bNodeSocket", little );
        socket.Text( "identifier", item.identifier ).Text( "name", item.name );
        socket.Pointer( "next", s + 1 < sockets.size() ? sockets[ s + 1 ].address : 0 );
        socket.Pointer( "prev", s > 0 ? sockets[ s - 1 ].address : 0 );
        switch ( item.kind )
        {
            case TESTSOCKET_FLOAT:
            {
                CTestStruct value( file.GetSdna(), "bNodeSocketValueFloat", little );
                value.Float( "value", item.values[ 0 ] );
                socket.Pointer( "default_value", file.AddStruct( "DATA", value ) );
                break;
            }
            case TESTSOCKET_COLOR:
            {
                CTestStruct value( file.GetSdna(), "bNodeSocketValueRGBA", little );
                value.Floats( "value", item.values, 4 );
                socket.Pointer( "default_value", file.AddStruct( "DATA", value ) );
                break;
            }
            case TESTSOCKET_VECTOR:
            {
                CTestStruct value( file.GetSdna(), "bNodeSocketValueVector", little );
                value.Floats( "value", item.values, 3 );
                socket.Pointer( "default_value", file.AddStruct( "DATA", value ) );
                break;
            }
            case TESTSOCKET_INT:
            {
                CTestStruct value( file.GetSdna(), "bNodeSocketValueInt", little );
                value.Int( "value", (Int64) item.values[ 0 ] );
                socket.Pointer( "default_value", file.AddStruct( "DATA", value ) );
                break;
            }
            default: break;
        }
        file.AddStruct( "DATA", socket, item.address );
        last = item.address;
    }
    return sockets.empty() ? 0 : sockets.front().address;
}

/*-------------------------------------------------------------------------*/

UInt64
CTestNodeTree::Write( const CORE::CString& name )
{
    CTestBlendFile& file = m_builder.File();
    const bool little = file.IsLittleEndian();
    UInt64 lastNode = 0;
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        const CNode& item = m_nodes[ n ];
        CTestStruct node( file.GetSdna(), "bNode", little );
        node.Text( "idname", item.idName ).Int( "flag", item.flag ).Int( "custom1", item.custom1 ).Pointer( "id", item.id );
        node.Pointer( "next", n + 1 < m_nodes.size() ? m_nodes[ n + 1 ].address : 0 );
        node.Pointer( "prev", n > 0 ? m_nodes[ n - 1 ].address : 0 );
        UInt64 last = 0;
        UInt64 first = WriteSockets( item.inputs, last );
        node.Pointer( "inputs.first", first ).Pointer( "inputs.last", last );
        first = WriteSockets( item.outputs, last );
        node.Pointer( "outputs.first", first ).Pointer( "outputs.last", last );
        if ( !item.storageName.IsNULLOrEmpty() )
            node.Pointer( "storage", file.AddBlock( "DATA", item.storageName, 1, item.storageBytes ) );
        file.AddStruct( "DATA", node, item.address );
        lastNode = item.address;
    }

    GUCEF::vector< CTestStruct > links;
    for ( size_t l=0; l<m_links.size(); ++l )
    {
        const CLinkInfo& info = m_links[ l ];
        CTestStruct link( file.GetSdna(), "bNodeLink", little );
        link.Pointer( "fromnode", m_nodes[ info.fromNode ].address ).Pointer( "tonode", m_nodes[ info.toNode ].address );
        link.Pointer( "fromsock", m_nodes[ info.fromNode ].outputs[ info.fromSocket ].address ).Pointer( "tosock", m_nodes[ info.toNode ].inputs[ info.toSocket ].address );
        links.push_back( link );
    }
    UInt64 lastLink = 0;
    const UInt64 firstLink = m_builder.AddList( "DATA", links, lastLink );

    CTestStruct tree = m_builder.IdStruct( "bNodeTree", "NT", name );
    tree.Pointer( "nodes.first", m_nodes.empty() ? 0 : m_nodes.front().address ).Pointer( "nodes.last", lastNode );
    tree.Pointer( "links.first", firstLink ).Pointer( "links.last", lastLink );
    return file.AddStruct( name.IsNULLOrEmpty() ? "DATA" : "NT", tree );
}

/*-------------------------------------------------------------------------*/

UInt32
CTestNodeTree::AddPrincipled( bool isVersion2 )
{
    const UInt32 node = AddNode( "ShaderNodeBsdfPrincipled" );
    AddInputColor( node, "Base Color", 0.8f, 0.8f, 0.8f );
    AddInputFloat( node, "Metallic", 0.0f );
    AddInputFloat( node, "Roughness", 0.5f );
    AddInputFloat( node, "IOR", 1.5f );
    AddInputFloat( node, "Alpha", 1.0f );
    AddInputVector( node, "Normal", 0, 0, 0 );
    AddInputFloat( node, isVersion2 ? "Subsurface Weight" : "Subsurface", 0.0f );
    AddInputFloat( node, isVersion2 ? "Specular IOR Level" : "Specular", 0.5f );
    if ( isVersion2 )
        AddInputColor( node, "Specular Tint", 1.0f, 1.0f, 1.0f );
    AddInputFloat( node, isVersion2 ? "Transmission Weight" : "Transmission", 0.0f );
    AddInputFloat( node, isVersion2 ? "Coat Weight" : "Clearcoat", 0.0f );
    AddInputFloat( node, isVersion2 ? "Coat Roughness" : "Clearcoat Roughness", 0.03f );
    AddInputFloat( node, isVersion2 ? "Sheen Weight" : "Sheen", 0.0f );
    if ( isVersion2 )
    {
        AddInputFloat( node, "Sheen Roughness", 0.5f );
        AddInputColor( node, "Sheen Tint", 1.0f, 1.0f, 1.0f );
    }
    else
        AddInputFloat( node, "Sheen Tint", 0.5f );
    AddInputFloat( node, "Anisotropic", 0.0f );
    AddInputFloat( node, "Anisotropic Rotation", 0.0f );
    AddInputColor( node, isVersion2 ? "Emission Color" : "Emission", 0.0f, 0.0f, 0.0f );
    AddInputFloat( node, "Emission Strength", isVersion2 ? 0.0f : 1.0f );
    AddOutput( node, "BSDF" );
    return node;
}

UInt32
CTestNodeTree::AddMaterialOutput( void )
{
    const UInt32 node = AddNode( "ShaderNodeOutputMaterial", 64 );
    AddInput( node, "Surface" );
    AddInput( node, "Volume" );
    AddInput( node, "Displacement" );
    return node;
}

UInt32
CTestNodeTree::AddImageTexture( UInt64 image, Int32 extension, Int32 interpolation, Int32 projection )
{
    const UInt32 node = AddNode( "ShaderNodeTexImage" );
    SetId( node, image );
    CTestStruct storage( m_builder.File().GetSdna(), "NodeTexImage", m_builder.File().IsLittleEndian() );
    storage.Int( "extension", extension ).Int( "interpolation", interpolation ).Int( "projection", projection );
    SetStorage( node, storage );
    AddInput( node, "Vector" );
    AddOutput( node, "Color" );
    AddOutput( node, "Alpha" );
    return node;
}

/*-------------------------------------------------------------------------*/
