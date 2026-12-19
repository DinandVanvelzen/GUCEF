/*
 *  assetpluginUNITY: lowers a Unity Shader Graph to the material graph IR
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

#include <string.h>
#include <math.h>

#ifndef GUCEF_MATH_CCOORDINATESYSTEM_H
#include "gucefMATH_CCoordinateSystem.h"
#define GUCEF_MATH_CCOORDINATESYSTEM_H
#endif /* GUCEF_MATH_CCOORDINATESYSTEM_H ? */

#include "assetpluginUNITY_CUnityMaterialReader.h"
#include "assetpluginUNITY_CUnityShaderGraphLowering.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Int32 NoTextureBase = -10;        /**< SVal ids at or below this are a texture property without a texture: -10 - the default type */
const UInt32 MaxDepth = 64;

/** The asset GUID of a serialised texture reference: {"texture":{"fileID":2800000,"guid":"...","type":3}} */
CORE::CString
GuidOfSerialized( const CORE::CString& text )
{
    const char* begin = text.C_String();
    if ( GUCEF_NULL == begin )
        return CORE::CString::Empty;
    const char* found = strstr( begin, "\"guid\"" );
    if ( GUCEF_NULL == found )
        return CORE::CString::Empty;
    found += 6;
    while ( '\0' != *found && '"' != *found )
        ++found;
    if ( '"' != *found )
        return CORE::CString::Empty;
    ++found;
    const char* end = found;
    while ( '\0' != *end && '"' != *end )
        ++end;
    return CORE::CString( found, (UInt32) ( end - found ) );
}

bool
IsZeroGuid( const CORE::CString& guid )
{
    if ( guid.IsNULLOrEmpty() )
        return true;
    for ( UInt32 i=0; i<guid.Length(); ++i )
        if ( '0' != guid[ i ] )
            return false;
    return true;
}

Float32 GetMember( const CORE::CDataNode& node, const char* name, Float32 defaultValue )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsFloat32( defaultValue );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::CIContext::~CIContext()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityRenderPipeline::EKind
CUnityShaderGraphLowering::CIContext::GetRenderPipeline( void )
{GUCEF_TRACE;

    return CUnityRenderPipeline::KIND_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::STarget::STarget( void )
    : known( false )
    , hdrp( false )
    , fullscreen( false )
    , targetType()
    , subTarget()
    , transparent( false )
    , alphaMode( "alpha" )
    , alphaClip( false )
    , twoSided( false )
    , normalSpace( 0 )
    , materialType( 0 )
    , affectsNormal( true )
    , affectsMaos( true )
    , decalAffects( MATERIAL::CMaterialGraph::DECAL_AFFECTS_ALL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::CUnityShaderGraphLowering( const CUnityShaderGraph& graph, CIContext& context )
    : m_source( graph )
    , m_context( context )
    , m_graph( GUCEF_NULL )
    , m_frames()
    , m_target()
    , m_unsupported()
    , m_dropped()
    , m_values()
    , m_textures()
    , m_parameters()
    , m_textureNodes()
    , m_calls()
    , m_depth( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::~CUnityShaderGraphLowering()
{GUCEF_TRACE;

    for ( size_t f=0; f<m_frames.size(); ++f )
        GUCEF_DELETE m_frames[ f ];
    m_frames.clear();
    m_calls.clear();
}

/*-------------------------------------------------------------------------*/

void
CUnityShaderGraphLowering::GetSourceAxes( Float32 axes[ 9 ] )
{GUCEF_TRACE;

    Int32 permutation[ 9 ];
    MATH::CCoordinateSystem::Unity().GetConversionPermutation( MATH::CCoordinateSystem::GucefDefault(), permutation );
    for ( UInt32 i=0; i<9; ++i )
        axes[ i ] = (Float32) permutation[ i ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CUnityShaderGraphLowering::GetUnsupported( void ) const
{GUCEF_TRACE;

    return m_unsupported;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CUnityShaderGraphLowering::GetDropped( void ) const
{GUCEF_TRACE;

    return m_dropped;
}

/*-------------------------------------------------------------------------*/

const CUnityShaderGraphLowering::TValueMap&
CUnityShaderGraphLowering::GetParameterValues( void ) const
{GUCEF_TRACE;

    return m_values;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringMap&
CUnityShaderGraphLowering::GetTextures( void ) const
{GUCEF_TRACE;

    return m_textures;
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::Unsupported( const CORE::CString& what )
{GUCEF_TRACE;

    m_unsupported.insert( what );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUnityShaderGraphLowering::Drop( const CORE::CString& what )
{GUCEF_TRACE;

    m_dropped.insert( what );
}

/*-------------------------------------------------------------------------//
//      Building the IR                                                    //
//-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::Node( const char* op, const SVal* in, UInt32 count, UInt32 width, const CORE::CDataNode* attributes )
{GUCEF_TRACE;

    GUCEF::vector< Int32 > operands;
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( !in[ i ].Ok() )
            return SVal();
        operands.push_back( in[ i ].id );
    }
    return SVal( m_graph->AddNode( op, operands, width, attributes ), width );
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::ConstN( const Float32* values, UInt32 count )
{GUCEF_TRACE;

    return SVal( m_graph->AddConstant( values, count ), count );
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::Const( Float32 value )
{GUCEF_TRACE;

    return ConstN( &value, 1 );
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::Op1( const char* op, const SVal& a )
{GUCEF_TRACE;

    return Node( op, &a, 1, a.width );
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::Op2( const char* op, const SVal& a, const SVal& b )
{GUCEF_TRACE;

    const SVal in[ 2 ] = { a, b };
    return Node( op, in, 2, a.width > b.width ? a.width : b.width );
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::Op3( const char* op, const SVal& a, const SVal& b, const SVal& c )
{GUCEF_TRACE;

    const SVal in[ 3 ] = { a, b, c };
    UInt32 width = a.width > b.width ? a.width : b.width;
    width = width > c.width ? width : c.width;
    return Node( op, in, 3, width );
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::Swz( const SVal& a, const char* mask )
{GUCEF_TRACE;

    CORE::CDataNode attributes;
    attributes.SetAttribute( "mask", mask );
    return Node( "swizzle", &a, 1, (UInt32) strlen( mask ), &attributes );
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::Append( const SVal* parts, UInt32 count )
{GUCEF_TRACE;

    UInt32 width = 0;
    for ( UInt32 i=0; i<count; ++i )
        width += parts[ i ].width;
    if ( 1 == count )
        return parts[ 0 ];
    return Node( "append", parts, count, width );
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::Component( const SVal& value, UInt32 index )
{GUCEF_TRACE;

    if ( 1 == value.width )
        return value;
    static const char* const masks[ 4 ] = { "x", "y", "z", "w" };
    return Swz( value, masks[ index & 3 ] );
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::Fit( const SVal& value, UInt32 width )
{GUCEF_TRACE;

    // the rules of the generated code of Shader Graph for a connection between slots of different widths
    if ( !value.Ok() || value.width == width )
        return value;
    if ( 1 == value.width )
    {
        static const char* const spread[ 4 ] = { "x", "xx", "xxx", "xxxx" };
        return Swz( value, spread[ width - 1 ] );
    }
    if ( value.width > width )
    {
        static const char* const first[ 4 ] = { "x", "xy", "xyz", "xyzw" };
        return Swz( value, first[ width - 1 ] );
    }
    SVal parts[ 3 ];
    parts[ 0 ] = value;
    if ( 2 == value.width && 3 == width )
    {
        parts[ 1 ] = Const( 0.0f );
        return Append( parts, 2 );
    }
    if ( 2 == value.width && 4 == width )
    {
        parts[ 1 ] = Const( 0.0f );
        parts[ 2 ] = Const( 1.0f );
        return Append( parts, 3 );
    }
    parts[ 1 ] = Const( 1.0f );         // 3 to 4
    return Append( parts, 2 );
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::UnityUv( const SVal& engineUv )
{GUCEF_TRACE;

    // the mesh data has its UV origin at the top, Unity at the bottom
    const SVal parts[ 2 ] = { Swz( engineUv, "x" ), Op1( "oneMinus", Swz( engineUv, "y" ) ) };
    return Append( parts, 2 );
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::EngineUv( const SVal& unityUv )
{GUCEF_TRACE;

    return UnityUv( unityUv );
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::SpaceValue( SFrame& frame, const CORE::CString& what, Int32 space )
{GUCEF_TRACE;

    (void) frame;
    // the spaces of the Position, Normal Vector and View Direction nodes: object 0, view 1, world 2, tangent 3, absolute world 4
    CORE::CDataNode attributes;
    if ( "position" == what )
    {
        if ( 3 == space )
        {
            Unsupported( "a position in tangent space" );
            return SVal();
        }
        CORE::CDataNode worldAttributes;
        worldAttributes.SetAttribute( "kind", ( 2 == space && m_target.hdrp ) ? "cameraRelative" : "absolute" );
        const SVal world = Node( "worldPosition", GUCEF_NULL, 0, 3, &worldAttributes );
        if ( 0 != space && 1 != space )
            return world;
        attributes.SetAttribute( "from", "world" );
        attributes.SetAttribute( "to", 0 == space ? "local" : "view" );
        attributes.SetAttribute( "kind", "position" );
        return Node( "transform", &world, 1, 3, &attributes );
    }
    SVal vector;
    if ( "normal" == what )
    {
        if ( 3 == space )
        {
            static const Float32 up[ 3 ] = { 0.0f, 0.0f, 1.0f };
            return ConstN( up, 3 );
        }
        if ( 0 == space )
        {
            Unsupported( "a normal in object space (the transform of a normal by the inverse transpose of the object matrix)" );
            return SVal();
        }
        vector = Node( "vertexNormalWS", GUCEF_NULL, 0, 3 );
    }
    else
        vector = Node( "cameraVector", GUCEF_NULL, 0, 3 );
    if ( 2 == space || 4 == space )
        return vector;
    attributes.SetAttribute( "from", "world" );
    attributes.SetAttribute( "to", 0 == space ? "local" : ( 1 == space ? "view" : "tangent" ) );
    attributes.SetAttribute( "kind", "vector" );
    return Node( "transform", &vector, 1, 3, &attributes );
}

/*-------------------------------------------------------------------------//
//      Objects, slots and edges                                           //
//-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::BuildEdges( SFrame& frame ) const
{GUCEF_TRACE;

    const CORE::CDataNode* root = frame.graph->GetRoot();
    const CORE::CDataNode* edges = GUCEF_NULL != root ? root->FindChild( "m_Edges" ) : GUCEF_NULL;
    if ( GUCEF_NULL == edges )
        return true;
    for ( const CORE::CDataNode* edge = edges->GetFirstChild(); GUCEF_NULL != edge; edge = edge->GetNext() )
    {
        const CORE::CDataNode* from = edge->FindChild( "m_OutputSlot" );
        const CORE::CDataNode* to = edge->FindChild( "m_InputSlot" );
        if ( GUCEF_NULL == from || GUCEF_NULL == to )
            continue;
        SEdgeEnd end;
        end.node = CUnityShaderGraph::GetId( *from, "m_Node" );
        end.slot = from->GetAttributeValueOrChildValueByName( "m_SlotId" ).AsInt32( 0 );
        const CORE::CString key = CUnityShaderGraph::GetId( *to, "m_Node" ) + "|" + CORE::ToString( to->GetAttributeValueOrChildValueByName( "m_SlotId" ).AsInt32( 0 ) );
        frame.edges[ key ] = end;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnityShaderGraphLowering::FindSlotById( SFrame& frame, const CORE::CDataNode& node, Int32 slotId ) const
{GUCEF_TRACE;

    CORE::CString::StringVector ids;
    CUnityShaderGraph::GetIds( node, "m_Slots", ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const CORE::CDataNode* slot = frame.graph->Find( ids[ i ] );
        if ( GUCEF_NULL != slot && slot->GetAttributeValueOrChildValueByName( "m_Id" ).AsInt32( -1 ) == slotId )
            return slot;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnityShaderGraphLowering::FindSlot( SFrame& frame, const CORE::CDataNode& node, const CORE::CString& name, bool input ) const
{GUCEF_TRACE;

    CORE::CString::StringVector ids;
    CUnityShaderGraph::GetIds( node, "m_Slots", ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const CORE::CDataNode* slot = frame.graph->Find( ids[ i ] );
        if ( GUCEF_NULL == slot || ( 0 == slot->GetAttributeValueOrChildValueByName( "m_SlotType" ).AsInt32( 0 ) ) != input )
            continue;
        if ( slot->GetAttributeValueOrChildValueByName( "m_ShaderOutputName" ).AsString() == name )
            return slot;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnityShaderGraphLowering::SlotWidth( const CORE::CString& type, bool& dynamic, bool& known )
{GUCEF_TRACE;

    dynamic = false;
    known = true;
    if ( "Vector1MaterialSlot" == type || "BooleanMaterialSlot" == type ) return 1;
    if ( "Vector2MaterialSlot" == type || "UVMaterialSlot" == type ) return 2;
    if ( "Vector3MaterialSlot" == type || "ColorRGBMaterialSlot" == type || "PositionMaterialSlot" == type || "NormalMaterialSlot" == type ||
         "ViewDirectionMaterialSlot" == type || "TangentMaterialSlot" == type || "BitangentMaterialSlot" == type ) return 3;
    if ( "Vector4MaterialSlot" == type || "ColorRGBAMaterialSlot" == type ) return 4;
    if ( "DynamicVectorMaterialSlot" == type || "DynamicValueMaterialSlot" == type )
    {
        dynamic = true;
        return 1;
    }
    known = false;
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::ReadSlotValue( const CORE::CDataNode& slot, Float32 values[ 4 ] ) const
{GUCEF_TRACE;

    values[ 0 ] = values[ 1 ] = values[ 2 ] = values[ 3 ] = 0.0f;
    const CORE::CDataNode* value = slot.FindChild( "m_Value" );
    if ( GUCEF_NULL == value )
    {
        values[ 0 ] = slot.GetAttributeValueOrChildValueByName( "m_Value" ).AsFloat32( 0.0f );
        return true;
    }
    if ( GUCEF_NULL != value->FindChild( "e00" ) || value->IsAttribute( "e00" ) )
    {
        static const char* const names[ 4 ] = { "e00", "e01", "e02", "e03" };
        for ( UInt32 c=0; c<4; ++c )
            values[ c ] = GetMember( *value, names[ c ], 0.0f );
        return true;
    }
    static const char* const names[ 4 ] = { "x", "y", "z", "w" };
    for ( UInt32 c=0; c<4; ++c )
        values[ c ] = GetMember( *value, names[ c ], 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

CUnityShaderGraphLowering::SVal
CUnityShaderGraphLowering::SlotDefault( SFrame& frame, const CORE::CDataNode& slot, UInt32 width )
{GUCEF_TRACE;

    const CORE::CString type = CUnityShaderGraph::GetTypeName( slot );
    const Int32 space = slot.GetAttributeValueOrChildValueByName( "m_Space" ).AsInt32( 0 );
    if ( "UVMaterialSlot" == type )
    {
        CORE::CDataNode attributes;
        attributes.SetAttribute( "set", slot.GetAttributeValueOrChildValueByName( "m_Channel" ).AsInt32( 0 ) );
        return UnityUv( Node( "texCoord", GUCEF_NULL, 0, 2, &attributes ) );
    }
    if ( "PositionMaterialSlot" == type )
        return SpaceValue( frame, "position", space );
    if ( "NormalMaterialSlot" == type )
        return SpaceValue( frame, "normal", space );
    if ( "ViewDirectionMaterialSlot" == type )
        return SpaceValue( frame, "view", space );
    if ( "TangentMaterialSlot" == type || "BitangentMaterialSlot" == type )
    {
        Unsupported( "the default tangent or bitangent of an input slot" );
        return SVal();
    }
    Float32 values[ 4 ];
    ReadSlotValue( slot, values );
    return ConstN( values, width );
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::GetInput( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const char* name, SIn& in )
{GUCEF_TRACE;

    in = SIn();
    const CORE::CDataNode* slot = FindSlot( frame, node, name, true );
    if ( GUCEF_NULL == slot )
        return Unsupported( "the node " + CUnityShaderGraph::GetTypeName( node ) + " without an input " + name );
    in.slot = slot;
    bool dynamic = false, known = false;
    const UInt32 width = SlotWidth( CUnityShaderGraph::GetTypeName( *slot ), dynamic, known );
    in.dynamic = dynamic;
    const CORE::CString key = nodeId + "|" + CORE::ToString( slot->GetAttributeValueOrChildValueByName( "m_Id" ).AsInt32( 0 ) );
    TEdgeMap::const_iterator edge = frame.edges.find( key );
    if ( edge != frame.edges.end() )
    {
        in.connected = true;
        if ( !OutputOf( frame, (*edge).second.node, (*edge).second.slot, in.value ) )
            return false;
        if ( !dynamic && known )
            in.value = Fit( in.value, width );
        return in.value.Ok() || in.value.id <= NoTextureBase;
    }
    const CORE::CString type = CUnityShaderGraph::GetTypeName( *slot );
    if ( !known )
        return Unsupported( "the input slot type " + type + " of " + CUnityShaderGraph::GetTypeName( node ) + " (" + CORE::CString( name ) + ") without a connection" );
    if ( !dynamic )
    {
        in.value = SlotDefault( frame, *slot, width );
        return in.value.Ok();
    }
    return true;        // dynamic and unconnected: MakeDynamic() fills it
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::GetFixed( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const char* name, UInt32 width, SVal& out )
{GUCEF_TRACE;

    SIn in;
    if ( !GetInput( frame, nodeId, node, name, in ) )
        return false;
    if ( in.dynamic && !in.connected )
    {
        Float32 values[ 4 ];
        ReadSlotValue( *in.slot, values );
        out = ConstN( values, width );
        return true;
    }
    out = Fit( in.value, width );
    return out.Ok();
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::MakeDynamic( SIn* inputs, UInt32 count, UInt32& width )
{GUCEF_TRACE;

    // the dynamic type of Shader Graph is the smallest width of the connected inputs that are not scalars (a scalar promotes to it);
    // the wider inputs are truncated to their first components, as the implicit conversion of the generated code does
    width = 1;
    UInt32 vectorWidth = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( !inputs[ i ].connected )
            continue;
        const UInt32 w = inputs[ i ].value.width;
        if ( w > 1 && ( 0 == vectorWidth || w < vectorWidth ) )
            vectorWidth = w;
    }
    if ( 0 != vectorWidth )
        width = vectorWidth;
    for ( UInt32 i=0; i<count; ++i )
        if ( inputs[ i ].connected && inputs[ i ].value.Ok() && inputs[ i ].value.width > width )
            inputs[ i ].value = Fit( inputs[ i ].value, width );
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( inputs[ i ].connected )
            continue;
        Float32 values[ 4 ];
        ReadSlotValue( *inputs[ i ].slot, values );
        inputs[ i ].value = ConstN( values, width );
        inputs[ i ].connected = true;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//      Nodes                                                              //
//-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::OutputOf( SFrame& frame, const CORE::CString& nodeId, Int32 slotId, SVal& out )
{GUCEF_TRACE;

    const CORE::CDataNode* node = frame.graph->Find( nodeId );
    if ( GUCEF_NULL == node )
        return Unsupported( "a connection to a node that the file does not hold" );
    const CORE::CDataNode* slot = FindSlotById( frame, *node, slotId );
    const CORE::CString output = GUCEF_NULL != slot ? slot->GetAttributeValueOrChildValueByName( "m_ShaderOutputName" ).AsString() : CORE::CString::Empty;
    const CORE::CString key = nodeId + "|" + output;
    TValueCache::const_iterator known = frame.cache.find( key );
    if ( known != frame.cache.end() )
    {
        out = (*known).second;
        return true;
    }
    if ( frame.active.find( key ) != frame.active.end() )
        return Unsupported( "a graph with a cycle" );
    if ( m_depth > 1500 )
        return Unsupported( "a graph with a chain of more than 1500 nodes" );
    frame.active.insert( key );
    ++m_depth;
    const bool ok = LowerNode( frame, nodeId, *node, output, out );
    --m_depth;
    frame.active.erase( key );
    if ( ok )
        frame.cache[ key ] = out;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::LowerProperty( SFrame& frame, const CORE::CDataNode& property, const CORE::CString& propertyId, SVal& out )
{GUCEF_TRACE;

    TValueCache::const_iterator bound = frame.inputs.find( propertyId );
    if ( bound != frame.inputs.end() )
    {
        out = (*bound).second;
        return true;
    }
    const CORE::CString type = CUnityShaderGraph::GetTypeName( property );
    CORE::CString reference = property.GetAttributeValueOrChildValueByName( "m_OverrideReferenceName" ).AsString();
    if ( reference.IsNULLOrEmpty() )
        reference = property.GetAttributeValueOrChildValueByName( "m_DefaultReferenceName" ).AsString();
    if ( reference.IsNULLOrEmpty() )
        return Unsupported( "a property without a reference name" );
    const bool exposed = property.GetAttributeValueOrChildValueByName( "m_GeneratePropertyBlock" ).AsBool( true );

    if ( "Texture2DShaderProperty" == type )
    {
        GUCEF::map< CORE::CString, SVal >::const_iterator known = m_textureNodes.find( reference );
        if ( known != m_textureNodes.end() )
        {
            out = (*known).second;
            return true;
        }
        const CORE::CDataNode* value = property.FindChild( "m_Value" );
        const CORE::CString guid = GuidOfSerialized( GUCEF_NULL != value ? value->GetAttributeValueOrChildValueByName( "m_SerializedTexture" ).AsString() : CORE::CString::Empty );
        const Int32 defaultType = property.GetAttributeValueOrChildValueByName( "m_DefaultType" ).AsInt32( 0 );
        bool srgb = true;
        if ( !m_context.HasTexture( reference, IsZeroGuid( guid ) ? CORE::CString::Empty : guid, srgb ) )
        {
            if ( 0 != defaultType && 1 != defaultType )
                return Unsupported( "the texture property " + reference + " without a texture and with the default texture grey or bump" );
            out = SVal( NoTextureBase - defaultType, 1 );
        }
        else
        {
            m_graph->AddTexture( reference, "2d", srgb );
            out = SVal( m_graph->AddTextureNode( reference ), 1 );
            m_textures[ reference ] = IsZeroGuid( guid ) ? CORE::CString::Empty : guid;
        }
        m_textureNodes[ reference ] = out;
        return true;
    }

    GUCEF::map< CORE::CString, SVal >::const_iterator known = m_parameters.find( reference );
    if ( known != m_parameters.end() )
    {
        out = (*known).second;
        return true;
    }
    UInt32 count = 0;
    CORE::CString irType;
    Float32 defaults[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    const CORE::CDataNode* value = property.FindChild( "m_Value" );
    if ( "Vector1ShaderProperty" == type || "FloatShaderProperty" == type )
    {
        count = 1; irType = "float";
        defaults[ 0 ] = property.GetAttributeValueOrChildValueByName( "m_Value" ).AsFloat32( 0.0f );
    }
    else
    if ( "BooleanShaderProperty" == type )
    {
        count = 1; irType = "bool";
        defaults[ 0 ] = property.GetAttributeValueOrChildValueByName( "m_Value" ).AsBool( false ) ? 1.0f : 0.0f;
    }
    else
    if ( ( "Vector2ShaderProperty" == type || "Vector3ShaderProperty" == type || "Vector4ShaderProperty" == type ) && GUCEF_NULL != value )
    {
        count = "Vector2ShaderProperty" == type ? 2 : ( "Vector3ShaderProperty" == type ? 3 : 4 );
        irType = 2 == count ? "float2" : ( 3 == count ? "float3" : "float4" );
        static const char* const names[ 4 ] = { "x", "y", "z", "w" };
        for ( UInt32 c=0; c<count; ++c )
            defaults[ c ] = GetMember( *value, names[ c ], 0.0f );
    }
    else
    if ( "ColorShaderProperty" == type && GUCEF_NULL != value )
    {
        count = 4; irType = "float4";
        static const char* const names[ 4 ] = { "r", "g", "b", "a" };
        for ( UInt32 c=0; c<4; ++c )
            defaults[ c ] = GetMember( *value, names[ c ], c < 3 ? 0.0f : 1.0f );
        for ( UInt32 c=0; c<3; ++c )
            defaults[ c ] = CUnityMaterialReader::SrgbToLinear( defaults[ c ] );
    }
    else
        return Unsupported( "the property type " + type + " (" + reference + ")" );

    m_graph->AddParameter( reference, irType, defaults, count );
    GUCEF::vector< Float32 > materialValues;
    GUCEF::vector< Float32 > chosen( defaults, defaults + count );
    if ( exposed && m_context.GetNumbers( reference, "ColorShaderProperty" == type, materialValues ) && materialValues.size() >= count )
        chosen.assign( materialValues.begin(), materialValues.begin() + count );
    m_values[ reference ] = chosen;
    out = SVal( m_graph->AddParameterNode( reference ), count );
    m_parameters[ reference ] = out;
    return out.Ok();
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::LowerKeyword( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, SVal& out )
{GUCEF_TRACE;

    const CORE::CDataNode* keyword = frame.graph->Find( CUnityShaderGraph::GetId( node, "m_Keyword" ) );
    if ( GUCEF_NULL == keyword )
        return Unsupported( "a keyword node without its keyword" );
    CORE::CString reference = keyword->GetAttributeValueOrChildValueByName( "m_OverrideReferenceName" ).AsString();
    if ( reference.IsNULLOrEmpty() )
        reference = keyword->GetAttributeValueOrChildValueByName( "m_DefaultReferenceName" ).AsString();
    CORE::CString inputName;
    if ( 0 == keyword->GetAttributeValueOrChildValueByName( "m_KeywordType" ).AsInt32( 0 ) )
    {
        inputName = m_context.IsKeywordEnabled( reference ) ? "On" : "Off";
    }
    else
    {
        const CORE::CDataNode* entries = keyword->FindChild( "m_Entries" );
        Int32 chosen = keyword->GetAttributeValueOrChildValueByName( "m_Value" ).AsInt32( 0 );
        Int32 index = 0;
        CORE::CString firstName;
        CORE::CString chosenName;
        for ( const CORE::CDataNode* entry = GUCEF_NULL != entries ? entries->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != entry; entry = entry->GetNext(), ++index )
        {
            const CORE::CString entryReference = entry->GetAttributeValueOrChildValueByName( "referenceName" ).AsString();
            if ( m_context.IsKeywordEnabled( reference + "_" + entryReference ) )
            {
                inputName = entryReference;
                break;
            }
            if ( index == chosen )
                chosenName = entryReference;
        }
        if ( inputName.IsNULLOrEmpty() )
            inputName = chosenName;
    }
    SIn in;
    if ( inputName.IsNULLOrEmpty() || !GetInput( frame, nodeId, node, inputName.C_String(), in ) )
        return inputName.IsNULLOrEmpty() ? Unsupported( "the keyword " + reference + " without a selectable entry" ) : false;
    UInt32 width = 1;
    if ( !MakeDynamic( &in, 1, width ) )
        return false;
    out = in.value;
    return out.Ok();
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::LowerSubGraph( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& output, SVal& out )
{GUCEF_TRACE;

    const CORE::CString guid = GuidOfSerialized( node.GetAttributeValueOrChildValueByName( "m_SerializedSubGraph" ).AsString() );
    const CUnityShaderGraph* sub = guid.IsNULLOrEmpty() ? GUCEF_NULL : m_context.GetSubGraph( guid );
    if ( GUCEF_NULL == sub )
        return Unsupported( "the sub graph " + ( guid.IsNULLOrEmpty() ? CORE::CString( "(without a reference)" ) : guid ) + " (not in the package, or not readable)" );

    const CORE::CString callKey = CORE::PointerToString( &frame ) + '|' + nodeId;
    SFrame* call = GUCEF_NULL;
    GUCEF::map< CORE::CString, SFrame* >::const_iterator known = m_calls.find( callKey );
    if ( known != m_calls.end() )
        call = (*known).second;
    else
    {
        call = GUCEF_NEW SFrame();
        m_frames.push_back( call );
        m_calls[ callKey ] = call;
        call->graph = sub;
        BuildEdges( *call );
        // the inputs of the node go to the properties of the sub graph: the slot id of an input is an entry of m_PropertyIds of the
        // node and m_PropertyGuids holds the guid of its property at the same index; without those lists the inputs follow the order of the properties
        const CORE::CDataNode* subRoot = sub->GetRoot();
        CORE::CString::StringVector properties;
        if ( GUCEF_NULL != subRoot )
            CUnityShaderGraph::GetIds( *subRoot, "m_Properties", properties );
        CORE::CString::StringVector propertyGuids, propertyIds;
        node.GetValuesOfChildByName( "m_PropertyGuids", propertyGuids );
        node.GetValuesOfChildByName( "m_PropertyIds", propertyIds );
        const bool byIds = !propertyIds.empty() && propertyIds.size() == propertyGuids.size();
        CORE::CString::StringVector slotIds;
        CUnityShaderGraph::GetIds( node, "m_Slots", slotIds );
        UInt32 index = 0;
        for ( size_t s=0; s<slotIds.size(); ++s )
        {
            const CORE::CDataNode* slot = frame.graph->Find( slotIds[ s ] );
            if ( GUCEF_NULL == slot || 0 != slot->GetAttributeValueOrChildValueByName( "m_SlotType" ).AsInt32( 0 ) )
                continue;
            CORE::CString propertyObjectId;
            if ( byIds )
            {
                const CORE::CString slotNumber = slot->GetAttributeValueOrChildValueByName( "m_Id" ).AsString();
                CORE::CString guidOfProperty;
                for ( size_t i=0; i<propertyIds.size(); ++i )
                    if ( propertyIds[ i ] == slotNumber )
                    {
                        guidOfProperty = propertyGuids[ i ];
                        break;
                    }
                for ( size_t i=0; i<properties.size() && propertyObjectId.IsNULLOrEmpty(); ++i )
                {
                    const CORE::CDataNode* candidate = sub->Find( properties[ i ] );
                    const CORE::CDataNode* candidateGuid = GUCEF_NULL != candidate ? candidate->FindChild( "m_Guid" ) : GUCEF_NULL;
                    if ( GUCEF_NULL != candidateGuid && !guidOfProperty.IsNULLOrEmpty() && candidateGuid->GetAttributeValueOrChildValueByName( "m_GuidSerialized" ).AsString() == guidOfProperty )
                        propertyObjectId = properties[ i ];
                }
                if ( propertyObjectId.IsNULLOrEmpty() )
                    return Unsupported( "a sub graph call with an input that no property of the sub graph has" );
            }
            else
            {
                if ( index >= properties.size() )
                    return Unsupported( "a sub graph call with more inputs than the sub graph has properties" );
                propertyObjectId = properties[ index ];
            }
            SIn in;
            if ( !GetInput( frame, nodeId, node, slot->GetAttributeValueOrChildValueByName( "m_ShaderOutputName" ).AsString().C_String(), in ) )
                return false;
            if ( in.dynamic && !in.connected )
            {
                Float32 values[ 4 ];
                ReadSlotValue( *slot, values );
                const CORE::CDataNode* property = sub->Find( propertyObjectId );
                const CORE::CString propertyType = GUCEF_NULL != property ? CUnityShaderGraph::GetTypeName( *property ) : CORE::CString::Empty;
                in.value = ConstN( values, "Vector1ShaderProperty" == propertyType ? 1 : ( "Vector2ShaderProperty" == propertyType ? 2 : ( "Vector3ShaderProperty" == propertyType ? 3 : 4 ) ) );
            }
            call->inputs[ propertyObjectId ] = in.value;
            ++index;
        }
    }

    // the output node of the sub graph: its slot with the id of the output of the node
    const CORE::CDataNode* outerSlot = FindSlot( frame, node, output, false );
    if ( GUCEF_NULL == outerSlot )
        return Unsupported( "a sub graph call without the output " + output );
    const Int32 outerId = outerSlot->GetAttributeValueOrChildValueByName( "m_Id" ).AsInt32( 0 );
    for ( CUnityShaderGraph::TObjectMap::const_iterator o = sub->objects.begin(); o != sub->objects.end(); ++o )
    {
        if ( CUnityShaderGraph::GetTypeName( (*o).second ) != "SubGraphOutputNode" )
            continue;
        const CORE::CDataNode* inner = FindSlotById( *call, (*o).second, outerId );
        if ( GUCEF_NULL == inner )
            return Unsupported( "a sub graph without the output " + output );
        const CORE::CString innerName = inner->GetAttributeValueOrChildValueByName( "m_ShaderOutputName" ).AsString();
        SIn in;
        if ( !GetInput( *call, (*o).first, (*o).second, innerName.C_String(), in ) )
            return false;
        UInt32 width = 1;
        if ( !MakeDynamic( &in, 1, width ) )
            return false;
        out = in.value;
        return out.Ok();
    }
    return Unsupported( "a sub graph without an output node" );
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::LowerNode( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& output, SVal& out )
{GUCEF_TRACE;

    CORE::CString type = CUnityShaderGraph::GetTypeName( node );
    if ( "PropertyNode" == type )
    {
        const CORE::CString propertyId = CUnityShaderGraph::GetId( node, "m_Property" );
        const CORE::CDataNode* property = frame.graph->Find( propertyId );
        if ( GUCEF_NULL == property )
            return Unsupported( "a property node without its property" );
        return LowerProperty( frame, *property, propertyId, out );
    }
    if ( "KeywordNode" == type )
        return LowerKeyword( frame, nodeId, node, out );
    if ( "SubGraphNode" == type )
        return LowerSubGraph( frame, nodeId, node, output, out );
    if ( "RedirectNodeData" == type )
    {
        // the reroute point: its one input is its output
        CORE::CString::StringVector ids;
        CUnityShaderGraph::GetIds( node, "m_Slots", ids );
        for ( size_t s=0; s<ids.size(); ++s )
        {
            const CORE::CDataNode* slot = frame.graph->Find( ids[ s ] );
            if ( GUCEF_NULL == slot || 0 != slot->GetAttributeValueOrChildValueByName( "m_SlotType" ).AsInt32( 0 ) )
                continue;
            const CORE::CString key = nodeId + "|" + CORE::ToString( slot->GetAttributeValueOrChildValueByName( "m_Id" ).AsInt32( 0 ) );
            TEdgeMap::const_iterator edge = frame.edges.find( key );
            if ( edge == frame.edges.end() )
                return Unsupported( "a reroute point without an input" );
            return OutputOf( frame, (*edge).second.node, (*edge).second.slot, out );
        }
        return Unsupported( "a reroute point without an input" );
    }
    if ( type.Length() > 4 && 0 == strcmp( type.C_String() + ( type.Length() - 4 ), "Node" ) )
        type = CORE::CString( type.C_String(), type.Length() - 4 );

    bool handled = false;
    bool ok = LowerSimple( frame, nodeId, node, type, output, out, handled );
    if ( handled )
        return ok;
    ok = LowerSceneInput( frame, nodeId, node, type, output, out, handled );
    if ( handled )
        return ok;
    ok = LowerColour( frame, nodeId, node, type, output, out, handled );
    if ( handled )
        return ok;
    ok = LowerTexture( frame, nodeId, node, type, output, out, handled );
    if ( handled )
        return ok;
    ok = LowerUv( frame, nodeId, node, type, out, handled );
    if ( handled )
        return ok;
    return Unsupported( "the node " + type );
}

/*-------------------------------------------------------------------------*/

namespace {

struct SSimpleNode
{
    const char* type;
    const char* op;
    UInt32 inputs;
    const char* in0;
    const char* in1;
    const char* in2;
};

/** The nodes that apply one op of the IR to dynamic vector inputs; the output slot is "Out" */
const SSimpleNode SimpleNodes[] =
{
    { "Add", "add", 2, "A", "B", GUCEF_NULL }, { "Subtract", "sub", 2, "A", "B", GUCEF_NULL }, { "Multiply", "mul", 2, "A", "B", GUCEF_NULL },
    { "Divide", "div", 2, "A", "B", GUCEF_NULL }, { "Power", "pow", 2, "A", "B", GUCEF_NULL }, { "Minimum", "min", 2, "A", "B", GUCEF_NULL },
    { "Maximum", "max", 2, "A", "B", GUCEF_NULL }, { "Modulo", "fmod", 2, "A", "B", GUCEF_NULL }, { "Arctangent2", "atan2", 2, "A", "B", GUCEF_NULL },
    { "Step", "step", 2, "Edge", "In", GUCEF_NULL }, { "And", "min", 2, "A", "B", GUCEF_NULL }, { "Or", "max", 2, "A", "B", GUCEF_NULL },
    { "Absolute", "abs", 1, "In", GUCEF_NULL, GUCEF_NULL }, { "Negate", "negate", 1, "In", GUCEF_NULL, GUCEF_NULL },
    { "OneMinus", "oneMinus", 1, "In", GUCEF_NULL, GUCEF_NULL }, { "Not", "oneMinus", 1, "In", GUCEF_NULL, GUCEF_NULL },
    { "Sine", "sin", 1, "In", GUCEF_NULL, GUCEF_NULL }, { "Cosine", "cos", 1, "In", GUCEF_NULL, GUCEF_NULL },
    { "Tangent", "tan", 1, "In", GUCEF_NULL, GUCEF_NULL }, { "Floor", "floor", 1, "In", GUCEF_NULL, GUCEF_NULL },
    { "Ceiling", "ceil", 1, "In", GUCEF_NULL, GUCEF_NULL }, { "Fraction", "frac", 1, "In", GUCEF_NULL, GUCEF_NULL },
    { "Saturate", "saturate", 1, "In", GUCEF_NULL, GUCEF_NULL }, { "Sign", "sign", 1, "In", GUCEF_NULL, GUCEF_NULL },
    { "SquareRoot", "sqrt", 1, "In", GUCEF_NULL, GUCEF_NULL }, { "Arcsine", "asin", 1, "In", GUCEF_NULL, GUCEF_NULL },
    { "Arccosine", "acos", 1, "In", GUCEF_NULL, GUCEF_NULL }, { "Arctangent", "atan", 1, "In", GUCEF_NULL, GUCEF_NULL },
    { "Normalize", "normalize", 1, "In", GUCEF_NULL, GUCEF_NULL },
    { "Clamp", "clamp", 3, "In", "Min", "Max" }, { "Lerp", "lerp", 3, "A", "B", "T" }, { "Smoothstep", "smoothstep", 3, "Edge1", "Edge2", "In" },
    { GUCEF_NULL, GUCEF_NULL, 0, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL }
};

}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::LowerSimple( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& type, const CORE::CString& output, SVal& out, bool& handled )
{GUCEF_TRACE;

    handled = true;
    for ( const SSimpleNode* simple = SimpleNodes; GUCEF_NULL != simple->type; ++simple )
    {
        if ( type != simple->type )
            continue;
        SIn in[ 3 ];
        const char* names[ 3 ] = { simple->in0, simple->in1, simple->in2 };
        for ( UInt32 i=0; i<simple->inputs; ++i )
            if ( !GetInput( frame, nodeId, node, names[ i ], in[ i ] ) )
                return false;
        UInt32 width = 1;
        if ( !MakeDynamic( in, simple->inputs, width ) )
            return false;
        // the 'and' and 'or' of booleans are min and max
        out = 1 == simple->inputs ? Op1( simple->op, in[ 0 ].value ) : ( 2 == simple->inputs ? Op2( simple->op, in[ 0 ].value, in[ 1 ].value ) : Op3( simple->op, in[ 0 ].value, in[ 1 ].value, in[ 2 ].value ) );
        return out.Ok();
    }

    SIn in[ 3 ];
    UInt32 width = 1;
    if ( "DotProduct" == type || "Distance" == type )
    {
        if ( !GetInput( frame, nodeId, node, "A", in[ 0 ] ) || !GetInput( frame, nodeId, node, "B", in[ 1 ] ) || !MakeDynamic( in, 2, width ) )
            return false;
        const SVal operands[ 2 ] = { Fit( in[ 0 ].value, width ), Fit( in[ 1 ].value, width ) };
        out = Node( "DotProduct" == type ? "dot" : "distance", operands, 2, 1 );
        return out.Ok();
    }
    if ( "CrossProduct" == type )
    {
        SVal a, b;
        if ( !GetFixed( frame, nodeId, node, "A", 3, a ) || !GetFixed( frame, nodeId, node, "B", 3, b ) )
            return false;
        const SVal operands[ 2 ] = { a, b };
        out = Node( "cross", operands, 2, 3 );
        return out.Ok();
    }
    if ( "Length" == type )
    {
        if ( !GetInput( frame, nodeId, node, "In", in[ 0 ] ) || !MakeDynamic( in, 1, width ) )
            return false;
        out = Node( "length", &in[ 0 ].value, 1, 1 );
        return out.Ok();
    }
    if ( "Blend" == type )
    {
        // the modes of the Blend node, in the order of its enum: Burn, Darken, Difference, Dodge, Divide, Exclusion, HardLight, HardMix, Lighten, LinearBurn,
        // LinearDodge, LinearLight, LinearLightAddSub, Multiply, Negation, Overlay, PinLight, Screen, SoftLight, Subtract, VividLight, Overwrite
        static const char* const modeNames[ 22 ] = { "Burn", "Darken", "Difference", "Dodge", "Divide", "Exclusion", "HardLight", "HardMix", "Lighten", "LinearBurn", "LinearDodge",
                                                     "LinearLight", "LinearLightAddSub", "Multiply", "Negation", "Overlay", "PinLight", "Screen", "SoftLight", "Subtract", "VividLight", "Overwrite" };
        const Int32 mode = node.GetAttributeValueOrChildValueByName( "m_BlendMode" ).AsInt32( 0 );
        if ( mode < 0 || mode > 21 || 11 == mode || 16 == mode || 18 == mode || 20 == mode )
            return Unsupported( CORE::CString( "the node Blend in the mode " ) + ( mode >= 0 && mode <= 21 ? modeNames[ mode ] : "(unknown)" ) + " (its result is not reproduced by the IR)" );
        SVal opacity;
        if ( !GetInput( frame, nodeId, node, "Base", in[ 0 ] ) || !GetInput( frame, nodeId, node, "Blend", in[ 1 ] ) || !MakeDynamic( in, 2, width ) ||
             !GetFixed( frame, nodeId, node, "Opacity", 1, opacity ) )
            return false;
        const SVal base = in[ 0 ].value;
        const SVal blend = in[ 1 ].value;
        const SVal one = Const( 1.0f );
        const SVal two = Const( 2.0f );
        const SVal half = Const( 0.5f );
        SVal result;
        switch ( mode )
        {
            case 0 : result = Op2( "sub", one, Op2( "div", Op2( "sub", one, blend ), Op2( "add", base, Const( 1.0e-12f ) ) ) ); break;
            case 1 : result = Op2( "min", blend, base ); break;
            case 2 : result = Op1( "abs", Op2( "sub", blend, base ) ); break;
            case 3 : result = Op2( "div", base, Op2( "sub", one, Op3( "clamp", blend, Const( 0.000001f ), Const( 0.999999f ) ) ) ); break;
            case 4 : result = Op2( "div", base, Op2( "add", blend, Const( 1.0e-12f ) ) ); break;
            case 5 : result = Op2( "sub", Op2( "add", blend, base ), Op2( "mul", two, Op2( "mul", blend, base ) ) ); break;
            case 6 :
            case 15 :
            {
                // HardLight switches on the blend colour, Overlay on the base colour
                const SVal selector = 6 == mode ? blend : base;
                const SVal result1 = Op2( "sub", one, Op2( "mul", two, Op2( "mul", Op2( "sub", one, base ), Op2( "sub", one, blend ) ) ) );
                const SVal result2 = Op2( "mul", two, Op2( "mul", base, blend ) );
                const SVal zeroOrOne = Op2( "step", selector, half );
                result = Op2( "add", Op2( "mul", result2, zeroOrOne ), Op2( "mul", Op2( "sub", one, zeroOrOne ), result1 ) );
                break;
            }
            case 7 : result = Op2( "step", Op2( "sub", one, base ), blend ); break;
            case 8 : result = Op2( "max", blend, base ); break;
            case 9 : result = Op2( "sub", Op2( "add", base, blend ), one ); break;
            case 10 : result = Op2( "add", base, blend ); break;
            case 12 : result = Op2( "sub", Op2( "add", blend, Op2( "mul", two, base ) ), one ); break;
            case 13 : result = Op2( "mul", base, blend ); break;
            case 14 : result = Op2( "sub", one, Op1( "abs", Op2( "sub", Op2( "sub", one, blend ), base ) ) ); break;
            case 17 : result = Op2( "sub", one, Op2( "mul", Op2( "sub", one, blend ), Op2( "sub", one, base ) ) ); break;
            case 19 : result = Op2( "sub", base, blend ); break;
            default : result = blend; break;        // 21 Overwrite
        }
        out = Op3( "lerp", base, result, opacity );
        return out.Ok();
    }
    if ( "Preview" == type )
    {
        // the preview node passes its input through
        if ( !GetInput( frame, nodeId, node, "In", in[ 0 ] ) || !MakeDynamic( in, 1, width ) )
            return false;
        out = in[ 0 ].value;
        return out.Ok();
    }
    if ( "InverseLerp" == type )
    {
        if ( !GetInput( frame, nodeId, node, "A", in[ 0 ] ) || !GetInput( frame, nodeId, node, "B", in[ 1 ] ) || !GetInput( frame, nodeId, node, "T", in[ 2 ] ) || !MakeDynamic( in, 3, width ) )
            return false;
        out = Op2( "div", Op2( "sub", in[ 2 ].value, in[ 0 ].value ), Op2( "sub", in[ 1 ].value, in[ 0 ].value ) );
        return out.Ok();
    }
    if ( "Reciprocal" == type )
    {
        if ( 0 != node.GetAttributeValueOrChildValueByName( "m_ReciprocalMethod" ).AsInt32( 0 ) )
            return Unsupported( "the node Reciprocal with the fast method (the hardware approximation)" );
        if ( !GetInput( frame, nodeId, node, "In", in[ 0 ] ) || !MakeDynamic( in, 1, width ) )
            return false;
        out = Op2( "div", Const( 1.0f ), in[ 0 ].value );
        return out.Ok();
    }
    if ( "DegreesToRadians" == type )
    {
        if ( !GetInput( frame, nodeId, node, "In", in[ 0 ] ) || !MakeDynamic( in, 1, width ) )
            return false;
        out = Op2( "mul", in[ 0 ].value, Const( 0.0174532925f ) );
        return out.Ok();
    }
    if ( "Remap" == type )
    {
        SVal inRange, outRange;
        if ( !GetInput( frame, nodeId, node, "In", in[ 0 ] ) || !MakeDynamic( in, 1, width ) ||
             !GetFixed( frame, nodeId, node, "InMinMax", 2, inRange ) || !GetFixed( frame, nodeId, node, "OutMinMax", 2, outRange ) )
            return false;
        const SVal operands[ 5 ] = { in[ 0 ].value, Swz( inRange, "x" ), Swz( inRange, "y" ), Swz( outRange, "x" ), Swz( outRange, "y" ) };
        out = Node( "remap", operands, 5, width );
        return out.Ok();
    }
    if ( "Posterize" == type )
    {
        if ( !GetInput( frame, nodeId, node, "In", in[ 0 ] ) || !GetInput( frame, nodeId, node, "Steps", in[ 1 ] ) || !MakeDynamic( in, 2, width ) )
            return false;
        const SVal step = Op2( "div", Const( 1.0f ), in[ 1 ].value );
        out = Op2( "mul", Op1( "floor", Op2( "div", in[ 0 ].value, step ) ), step );
        return out.Ok();
    }
    if ( "Exponential" == type )
    {
        if ( !GetInput( frame, nodeId, node, "In", in[ 0 ] ) || !MakeDynamic( in, 1, width ) )
            return false;
        out = Op1( 0 == node.GetAttributeValueOrChildValueByName( "m_ExponentBase" ).AsInt32( 0 ) ? "exp" : "exp2", in[ 0 ].value );
        return out.Ok();
    }
    if ( "Log" == type )
    {
        const Int32 base = node.GetAttributeValueOrChildValueByName( "m_LogBase" ).AsInt32( 0 );
        if ( base > 1 )
            return Unsupported( "the node Log with base 10 (the constant of log10 of the hardware)" );
        if ( !GetInput( frame, nodeId, node, "In", in[ 0 ] ) || !MakeDynamic( in, 1, width ) )
            return false;
        out = Op1( 0 == base ? "log" : "log2", in[ 0 ].value );
        return out.Ok();
    }
    if ( "Branch" == type )
    {
        SVal predicate;
        if ( !GetFixed( frame, nodeId, node, "Predicate", 1, predicate ) || !GetInput( frame, nodeId, node, "True", in[ 0 ] ) ||
             !GetInput( frame, nodeId, node, "False", in[ 1 ] ) || !MakeDynamic( in, 2, width ) )
            return false;
        CORE::CDataNode attributes;
        attributes.SetAttribute( "threshold", 0.0f );
        const SVal operands[ 5 ] = { predicate, Const( 0.5f ), Fit( in[ 0 ].value, width ), Fit( in[ 1 ].value, width ), Fit( in[ 1 ].value, width ) };
        out = Node( "if", operands, 5, width, &attributes );
        return out.Ok();
    }
    if ( "Comparison" == type )
    {
        SVal a, b;
        if ( !GetFixed( frame, nodeId, node, "A", 1, a ) || !GetFixed( frame, nodeId, node, "B", 1, b ) )
            return false;
        // Equal, NotEqual, Less, LessOrEqual, Greater, GreaterOrEqual: the result when A > B, A = B and A < B
        static const Float32 results[ 6 ][ 3 ] = { { 0, 1, 0 }, { 1, 0, 1 }, { 0, 0, 1 }, { 0, 1, 1 }, { 1, 0, 0 }, { 1, 1, 0 } };
        const Int32 kind = node.GetAttributeValueOrChildValueByName( "m_ComparisonType" ).AsInt32( 0 );
        if ( kind < 0 || kind > 5 )
            return Unsupported( "the node Comparison with the comparison type " + CORE::ToString( kind ) );
        CORE::CDataNode attributes;
        attributes.SetAttribute( "threshold", 0.0f );
        const SVal operands[ 5 ] = { a, b, Const( results[ kind ][ 0 ] ), Const( results[ kind ][ 1 ] ), Const( results[ kind ][ 2 ] ) };
        out = Node( "if", operands, 5, 1, &attributes );
        return out.Ok();
    }
    if ( "Combine" == type )
    {
        SVal parts[ 4 ];
        static const char* const names[ 4 ] = { "R", "G", "B", "A" };
        for ( UInt32 c=0; c<4; ++c )
            if ( !GetFixed( frame, nodeId, node, names[ c ], 1, parts[ c ] ) )
                return false;
        out = Append( parts, "RG" == output ? 2 : ( "RGB" == output ? 3 : 4 ) );
        return out.Ok();
    }
    if ( "Split" == type )
    {
        // the channels the input does not have are 0
        if ( !GetInput( frame, nodeId, node, "In", in[ 0 ] ) || !MakeDynamic( in, 1, width ) )
            return false;
        const UInt32 channel = "R" == output ? 0 : ( "G" == output ? 1 : ( "B" == output ? 2 : 3 ) );
        out = channel < in[ 0 ].value.width ? Component( in[ 0 ].value, channel ) : Const( 0.0f );
        return true;
    }
    if ( "Swizzle" == type )
    {
        CORE::CString mask = node.GetAttributeValueOrChildValueByName( "_maskInput" ).AsString();
        if ( mask.IsNULLOrEmpty() )
            mask = node.GetAttributeValueOrChildValueByName( "m_MaskInput" ).AsString();
        if ( mask.IsNULLOrEmpty() )
            return Unsupported( "the node Swizzle without a mask" );
        if ( !GetInput( frame, nodeId, node, "In", in[ 0 ] ) || !MakeDynamic( in, 1, width ) )
            return false;
        CORE::CString normalised;
        for ( UInt32 c=0; c<mask.Length(); ++c )
        {
            const char ch = mask[ c ];
            const char* found = strchr( "xyzw", ch );
            const char* foundColour = strchr( "rgba", ch );
            const UInt32 index = GUCEF_NULL != found && '\0' != ch ? (UInt32) ( found - "xyzw" ) : ( GUCEF_NULL != foundColour && '\0' != ch ? (UInt32) ( foundColour - "rgba" ) : 4 );
            if ( index >= in[ 0 ].value.width )
                return Unsupported( "the node Swizzle with the mask " + mask + " on an input with fewer channels" );
            normalised += CORE::CString( "xyzw" + index, 1 );
        }
        if ( normalised.IsNULLOrEmpty() || normalised.Length() > 4 )
            return Unsupported( "the node Swizzle with the mask " + mask );
        out = Swz( in[ 0 ].value, normalised.C_String() );
        return out.Ok();
    }
    if ( "Vector1" == type || "Vector2" == type || "Vector3" == type || "Vector4" == type )
    {
        const UInt32 count = (UInt32) ( type.C_String()[ 6 ] - '0' );
        static const char* const names[ 4 ] = { "X", "Y", "Z", "W" };
        SVal parts[ 4 ];
        for ( UInt32 c=0; c<count; ++c )
            if ( !GetFixed( frame, nodeId, node, names[ c ], 1, parts[ c ] ) )
                return false;
        out = Append( parts, count );
        return out.Ok();
    }
    if ( "Integer" == type || "Slider" == type )
    {
        const CORE::CDataNode* value = node.FindChild( "m_Value" );
        out = Const( GUCEF_NULL != value ? GetMember( *value, "x", 0.0f ) : node.GetAttributeValueOrChildValueByName( "m_Value" ).AsFloat32( 0.0f ) );
        return true;
    }
    if ( "Boolean" == type )
    {
        out = Const( node.GetAttributeValueOrChildValueByName( "m_Value" ).AsBool( false ) ? 1.0f : 0.0f );
        return true;
    }
    if ( "Constant" == type )
    {
        static const Float32 constants[ 5 ] = { 3.14159265359f, 6.28318530718f, 1.61803398875f, 2.71828182846f, 1.41421356237f };
        const Int32 kind = node.GetAttributeValueOrChildValueByName( "m_ConstantType" ).AsInt32( 0 );
        out = Const( constants[ kind < 0 || kind > 4 ? 0 : kind ] );
        return true;
    }
    handled = false;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::LowerSceneInput( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& type, const CORE::CString& output, SVal& out, bool& handled )
{GUCEF_TRACE;

    handled = true;
    if ( "Time" == type )
    {
        CORE::CDataNode attributes;
        attributes.SetAttribute( "kind", "game" );
        const SVal time = Node( "time", GUCEF_NULL, 0, 1, &attributes );
        if ( "Time" == output )
            out = time;
        else
        if ( "SineTime" == output )
            out = Op1( "sin", time );
        else
        if ( "CosineTime" == output )
            out = Op1( "cos", time );
        else
            return Unsupported( "the output " + output + " of the node Time" );
        return out.Ok();
    }
    if ( "Position" == type || "NormalVector" == type || "ViewDirection" == type )
    {
        out = SpaceValue( frame, "Position" == type ? "position" : ( "NormalVector" == type ? "normal" : "view" ), node.GetAttributeValueOrChildValueByName( "m_Space" ).AsInt32( 0 ) );
        return out.Ok();
    }
    if ( "VertexColor" == type )
    {
        out = Node( "vertexColor", GUCEF_NULL, 0, 4 );
        return out.Ok();
    }
    if ( "Fresnel" == type )
    {
        SVal normal, view, power;
        if ( !GetFixed( frame, nodeId, node, "Normal", 3, normal ) || !GetFixed( frame, nodeId, node, "ViewDir", 3, view ) || !GetFixed( frame, nodeId, node, "Power", 1, power ) )
            return false;
        const SVal facingOperands[ 2 ] = { Op1( "normalize", normal ), Op1( "normalize", view ) };
        const SVal facing = Node( "dot", facingOperands, 2, 1 );
        out = Op2( "pow", Op1( "oneMinus", Op1( "saturate", facing ) ), power );
        return out.Ok();
    }
    static const char* const refused[] = { "ScreenPosition", "SceneColor", "SceneDepth", "Dither", "Camera", "Fog", "ReflectionProbe", "BakedGI", "ScreenBlend", GUCEF_NULL };
    for ( const char* const* r = refused; GUCEF_NULL != *r; ++r )
        if ( type == *r )
            return Unsupported( "the node " + type + " (the material graph state of the runtime does not have its input)" );
    handled = false;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::LowerColour( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& type, const CORE::CString& output, SVal& out, bool& handled )
{GUCEF_TRACE;

    (void) output;
    handled = true;
    if ( "Color" == type )
    {
        const CORE::CDataNode* colour = node.FindChild( "m_Color" );
        const CORE::CDataNode* value = GUCEF_NULL != colour ? colour->FindChild( "color" ) : GUCEF_NULL;
        if ( GUCEF_NULL == value )
            return Unsupported( "the node Color without a colour" );
        Float32 rgba[ 4 ] = { GetMember( *value, "r", 0.0f ), GetMember( *value, "g", 0.0f ), GetMember( *value, "b", 0.0f ), GetMember( *value, "a", 1.0f ) };
        for ( UInt32 c=0; c<3; ++c )
            rgba[ c ] = CUnityMaterialReader::SrgbToLinear( rgba[ c ] );
        out = ConstN( rgba, 4 );
        return true;
    }
    if ( "ColorspaceConversion" == type )
    {
        SVal colour;
        if ( !GetFixed( frame, nodeId, node, "In", 3, colour ) )
            return false;
        static const char* const spaces[ 3 ] = { "rgb", "linear", "hsv" };
        const Int32 from = node.GetAttributeValueOrChildValueByName( "m_From" ).AsInt32( 0 );
        const Int32 to = node.GetAttributeValueOrChildValueByName( "m_To" ).AsInt32( 0 );
        if ( from < 0 || from > 2 || to < 0 || to > 2 )
            return Unsupported( "the node ColorspaceConversion with a colour space it does not know" );
        if ( from == to )
        {
            out = colour;
            return true;
        }
        CORE::CDataNode attributes;
        attributes.SetAttribute( "from", spaces[ from ] );
        attributes.SetAttribute( "to", spaces[ to ] );
        out = Node( "colourSpace", &colour, 1, 3, &attributes );
        return out.Ok();
    }
    if ( "Contrast" == type )
    {
        SVal colour, contrast;
        if ( !GetFixed( frame, nodeId, node, "In", 3, colour ) || !GetFixed( frame, nodeId, node, "Contrast", 1, contrast ) )
            return false;
        const SVal midpoint = Const( powf( 0.5f, 2.2f ) );
        out = Op2( "add", Op2( "mul", Op2( "sub", colour, midpoint ), contrast ), midpoint );
        return out.Ok();
    }
    if ( "Saturation" == type )
    {
        SVal colour, saturation;
        if ( !GetFixed( frame, nodeId, node, "In", 3, colour ) || !GetFixed( frame, nodeId, node, "Saturation", 1, saturation ) )
            return false;
        static const Float32 weights[ 3 ] = { 0.2126729f, 0.7151522f, 0.0721750f };
        const SVal weightsValue = ConstN( weights, 3 );
        const SVal lumaOperands[ 2 ] = { colour, weightsValue };
        const SVal luma = Node( "dot", lumaOperands, 2, 1 );
        out = Op2( "add", luma, Op2( "mul", saturation, Op2( "sub", colour, luma ) ) );
        return out.Ok();
    }
    if ( "NormalStrength" == type )
    {
        SVal normal, strength;
        if ( !GetFixed( frame, nodeId, node, "In", 3, normal ) || !GetFixed( frame, nodeId, node, "Strength", 1, strength ) )
            return false;
        const SVal parts[ 2 ] = { Op2( "mul", Swz( normal, "xy" ), strength ), Op3( "lerp", Const( 1.0f ), Swz( normal, "z" ), Op1( "saturate", strength ) ) };
        out = Append( parts, 2 );
        return out.Ok();
    }
    if ( "NormalBlend" == type )
    {
        if ( 0 != node.GetAttributeValueOrChildValueByName( "m_BlendMode" ).AsInt32( 0 ) )
            return Unsupported( "the node NormalBlend in the mode Reoriented" );
        SVal a, b;
        if ( !GetFixed( frame, nodeId, node, "A", 3, a ) || !GetFixed( frame, nodeId, node, "B", 3, b ) )
            return false;
        const SVal parts[ 2 ] = { Op2( "add", Swz( a, "xy" ), Swz( b, "xy" ) ), Op2( "mul", Swz( a, "z" ), Swz( b, "z" ) ) };
        out = Op1( "normalize", Append( parts, 2 ) );
        return out.Ok();
    }
    static const char* const refused[] = { "Hue", "ChannelMixer", "WhiteBalance", "ReplaceColor", "InvertColors", "Transform", "ParallaxOcclusionMapping", "ParallaxMapping", "CustomFunction",
                                           "Flipbook", "Twirl", "Spherize", "PolarCoordinates", "RadialShear", "Ellipse", "Rectangle", "Polygon", "Checkerboard", "NormalFromTexture",
                                           "NormalReconstructZ", "NormalFromHeight", "NormalUnpack", "SampleTexture2DLOD", "SampleTexture2DArray", "SampleTexture3D", "SampleCubemap", "Round", "Truncate", "SamplerState", GUCEF_NULL };
    for ( const char* const* r = refused; GUCEF_NULL != *r; ++r )
        if ( type == *r )
            return Unsupported( "the node " + type + " (its result is not reproduced by the IR)" );
    handled = false;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::LowerTexture( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& type, const CORE::CString& output, SVal& out, bool& handled )
{GUCEF_TRACE;

    handled = true;
    if ( "Texture2DAsset" == type )
    {
        const CORE::CString reference = "TextureAsset_" + nodeId;
        GUCEF::map< CORE::CString, SVal >::const_iterator known = m_textureNodes.find( reference );
        if ( known != m_textureNodes.end() )
        {
            out = (*known).second;
            return true;
        }
        const CORE::CDataNode* texture = node.FindChild( "m_Texture" );
        const CORE::CString guid = GuidOfSerialized( GUCEF_NULL != texture ? texture->GetAttributeValueOrChildValueByName( "m_SerializedTexture" ).AsString() : CORE::CString::Empty );
        bool srgb = true;
        if ( IsZeroGuid( guid ) || !m_context.HasTexture( reference, guid, srgb ) )
            return Unsupported( "the node Texture2DAsset without a texture" );
        m_graph->AddTexture( reference, "2d", srgb );
        out = SVal( m_graph->AddTextureNode( reference ), 1 );
        m_textures[ reference ] = guid;
        m_textureNodes[ reference ] = out;
        return true;
    }
    if ( "SampleTexture2D" == type )
    {
        // a sampler state node would change the wrap mode and the filter of the texture
        const CORE::CDataNode* samplerSlot = FindSlot( frame, node, "Sampler", true );
        if ( GUCEF_NULL != samplerSlot && frame.edges.find( nodeId + "|" + CORE::ToString( samplerSlot->GetAttributeValueOrChildValueByName( "m_Id" ).AsInt32( 0 ) ) ) != frame.edges.end() )
            return Unsupported( "the node SampleTexture2D with a sampler state node (the wrap mode and the filter of the sampler state)" );
        if ( 0 != node.GetAttributeValueOrChildValueByName( "m_NormalMapSpace" ).AsInt32( 0 ) && 1 == node.GetAttributeValueOrChildValueByName( "m_TextureType" ).AsInt32( 0 ) )
            return Unsupported( "the node SampleTexture2D with the texture type Normal in object space" );
        SIn texture;
        SVal uv;
        if ( !GetInput( frame, nodeId, node, "Texture", texture ) || !GetFixed( frame, nodeId, node, "UV", 2, uv ) )
            return false;
        SVal rgba;
        if ( texture.value.id <= NoTextureBase )
        {
            const Float32 white[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
            const Float32 black[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
            rgba = ConstN( NoTextureBase - texture.value.id == 1 ? black : white, 4 );
        }
        else
        {
            const SVal operands[ 2 ] = { texture.value, EngineUv( uv ) };
            rgba = Node( "sample2d", operands, 2, 4 );
        }
        if ( !rgba.Ok() )
            return false;
        if ( 1 == node.GetAttributeValueOrChildValueByName( "m_TextureType" ).AsInt32( 0 ) )
        {
            // UnpackNormal of the shader library: a = a * r (the two channel and the RGB encodings), xy = ag * 2 - 1, z = max( 1e-16, sqrt( 1 - saturate( dot( xy, xy ) ) ) )
            const SVal packedParts[ 2 ] = { Op2( "mul", Component( rgba, 3 ), Component( rgba, 0 ) ), Component( rgba, 1 ) };
            const SVal xy = Op2( "sub", Op2( "mul", Append( packedParts, 2 ), Const( 2.0f ) ), Const( 1.0f ) );
            const SVal squaredOperands[ 2 ] = { xy, xy };
            const SVal squared = Node( "dot", squaredOperands, 2, 1 );
            const SVal z = Op2( "max", Const( 1.0e-16f ), Op1( "sqrt", Op2( "sub", Const( 1.0f ), Op1( "saturate", squared ) ) ) );
            const SVal parts[ 3 ] = { xy, z, Component( rgba, 3 ) };
            rgba = Append( parts, 3 );
        }
        if ( "RGBA" == output ) out = rgba;
        else if ( "R" == output ) out = Component( rgba, 0 );
        else if ( "G" == output ) out = Component( rgba, 1 );
        else if ( "B" == output ) out = Component( rgba, 2 );
        else if ( "A" == output ) out = Component( rgba, 3 );
        else return Unsupported( "the output " + output + " of the node SampleTexture2D" );
        return out.Ok();
    }
    if ( "GradientNoise" == type || "Noise" == type )
    {
        // the file of a graph of before the hash type has no m_HashType and is the sine hash; the IR has the sine hash only (HashType: 0 Deterministic, 1 LegacySine)
        if ( ( node.IsAttribute( "m_HashType" ) || GUCEF_NULL != node.FindChild( "m_HashType" ) ) && 1 != node.GetAttributeValueOrChildValueByName( "m_HashType" ).AsInt32( 1 ) )
            return Unsupported( "the node " + type + " with the deterministic hash (the IR has the legacy sine hash)" );
        SVal uv, scale;
        if ( !GetFixed( frame, nodeId, node, "UV", 2, uv ) || !GetFixed( frame, nodeId, node, "Scale", 1, scale ) )
            return false;
        const SVal operands[ 2 ] = { uv, scale };
        out = Node( "GradientNoise" == type ? "unityGradientNoise" : "unitySimpleNoise", operands, 2, 1 );     // the node "Noise" is the Simple Noise
        return out.Ok();
    }
    if ( "Voronoi" == type )
    {
        SVal uv, angle, density;
        if ( !GetFixed( frame, nodeId, node, "UV", 2, uv ) || !GetFixed( frame, nodeId, node, "AngleOffset", 1, angle ) || !GetFixed( frame, nodeId, node, "CellDensity", 1, density ) )
            return false;
        const SVal operands[ 3 ] = { uv, angle, density };
        const SVal both = Node( "unityVoronoi", operands, 3, 2 );
        out = Swz( both, "Cells" == output ? "y" : "x" );
        return out.Ok();
    }
    handled = false;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::LowerUv( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& type, SVal& out, bool& handled )
{GUCEF_TRACE;

    handled = true;
    if ( "UV" == type )
    {
        CORE::CDataNode attributes;
        attributes.SetAttribute( "set", node.GetAttributeValueOrChildValueByName( "m_OutputChannel" ).AsInt32( 0 ) );
        const SVal parts[ 3 ] = { UnityUv( Node( "texCoord", GUCEF_NULL, 0, 2, &attributes ) ), Const( 0.0f ), Const( 0.0f ) };
        out = Append( parts, 3 );
        return out.Ok();
    }
    if ( "TilingAndOffset" == type )
    {
        SVal uv, tiling, offset;
        if ( !GetFixed( frame, nodeId, node, "UV", 2, uv ) || !GetFixed( frame, nodeId, node, "Tiling", 2, tiling ) || !GetFixed( frame, nodeId, node, "Offset", 2, offset ) )
            return false;
        out = Op2( "add", Op2( "mul", uv, tiling ), offset );
        return out.Ok();
    }
    if ( "Rotate" == type )
    {
        SVal uv, center, rotation;
        if ( !GetFixed( frame, nodeId, node, "UV", 2, uv ) || !GetFixed( frame, nodeId, node, "Center", 2, center ) || !GetFixed( frame, nodeId, node, "Rotation", 1, rotation ) )
            return false;
        if ( 1 == node.GetAttributeValueOrChildValueByName( "m_Unit" ).AsInt32( 0 ) )
            rotation = Op2( "mul", rotation, Const( 3.1415926f / 180.0f ) );
        const SVal shifted = Op2( "sub", uv, center );
        const SVal s = Op1( "sin", rotation );
        const SVal c = Op1( "cos", rotation );
        const SVal x = Swz( shifted, "x" );
        const SVal y = Swz( shifted, "y" );
        const SVal parts[ 2 ] = { Op2( "add", Op2( "mul", x, c ), Op2( "mul", y, s ) ), Op2( "add", Op2( "mul", x, Op1( "negate", s ) ), Op2( "mul", y, c ) ) };
        out = Op2( "add", Append( parts, 2 ), center );
        return out.Ok();
    }
    handled = false;
    return false;
}

/*-------------------------------------------------------------------------//
//      The master stack                                                   //
//-------------------------------------------------------------------------*/

namespace {

/** The member of the sub target, its data blocks or the target; NULL when none has it */
const CORE::CDataNode*
FindMemberHolder( const CORE::CDataNode* const* holders, UInt32 count, const char* name )
{
    for ( UInt32 h=0; h<count; ++h )
        if ( GUCEF_NULL != holders[ h ] && ( holders[ h ]->IsAttribute( name ) || GUCEF_NULL != holders[ h ]->FindChild( name ) ) )
            return holders[ h ];
    return GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::ReadOneTarget( const CORE::CDataNode& target, STarget& result, bool& specularWorkflow, CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    result = STarget();
    specularWorkflow = false;
    {
        {
        const CORE::CString targetType = CUnityShaderGraph::GetTypeName( target );
        const bool urp = targetType.HasSubstr( "Universal" ) >= 0;
        const bool builtin = targetType.HasSubstr( "BuiltIn" ) >= 0;
        const bool hdrp = targetType == "HDTarget";
        const bool fullscreen = targetType.HasSubstr( "Fullscreen" ) >= 0;
        if ( !urp && !builtin && !hdrp && !fullscreen )
            return false;
        const CORE::CDataNode* sub = m_source.Find( CUnityShaderGraph::GetId( target, "m_ActiveSubTarget" ) );
        const CORE::CString subType = GUCEF_NULL != sub ? CUnityShaderGraph::GetTypeName( *sub ) : CORE::CString::Empty;
        result.known = true;
        result.targetType = targetType;
        result.hdrp = hdrp;
        result.fullscreen = fullscreen || subType.HasSubstr( "Fullscreen" ) >= 0;
        if ( result.fullscreen ) result.subTarget = "Fullscreen";
        else if ( subType.HasSubstr( "Decal" ) >= 0 ) result.subTarget = "Decal";
        else if ( subType.HasSubstr( "Unlit" ) >= 0 ) result.subTarget = "Unlit";
        else if ( subType.HasSubstr( "Sprite" ) < 0 && subType.HasSubstr( "Lit" ) >= 0 ) result.subTarget = "Lit";
        else result.subTarget = subType;

        // the members of the target are in the target, its sub target and the data objects of the target (m_Datas: HDRP SystemData, BuiltinData,
        // LightingData and the data of the sub target)
        const CORE::CDataNode* holders[ 16 ];
        UInt32 holderCount = 0;
        holders[ holderCount++ ] = sub;
        holders[ holderCount++ ] = &target;
        CORE::CString::StringVector dataIds;
        CUnityShaderGraph::GetIds( target, "m_Datas", dataIds );
        for ( size_t d=0; d<dataIds.size() && holderCount < 16; ++d )
            holders[ holderCount++ ] = m_source.Find( dataIds[ d ] );
        const CORE::CDataNode* holder = FindMemberHolder( holders, holderCount, "m_SurfaceType" );
        result.transparent = GUCEF_NULL != holder && 1 == holder->GetAttributeValueOrChildValueByName( "m_SurfaceType" ).AsInt32( 0 );
        holder = FindMemberHolder( holders, holderCount, "m_AlphaClip" );
        if ( GUCEF_NULL == holder )
            holder = FindMemberHolder( holders, holderCount, "m_AlphaTest" );
        if ( GUCEF_NULL != holder )
            result.alphaClip = holder->GetAttributeValueOrChildValueByName( holder->IsAttribute( "m_AlphaClip" ) || GUCEF_NULL != holder->FindChild( "m_AlphaClip" ) ? "m_AlphaClip" : "m_AlphaTest" ).AsBool( false );
        holder = FindMemberHolder( holders, holderCount, "m_NormalDropOffSpace" );
        if ( GUCEF_NULL != holder )
            result.normalSpace = holder->GetAttributeValueOrChildValueByName( "m_NormalDropOffSpace" ).AsInt32( 0 );
        // the blend of a transparent surface: URP m_AlphaMode (alpha, premultiply, additive, multiply); HDRP m_BlendMode of the SystemData
        // (0 is alpha; the other entries of its enum are not read: a transparent surface with one is refused)
        if ( hdrp )
        {
            holder = FindMemberHolder( holders, holderCount, "m_BlendMode" );
            const Int32 mode = GUCEF_NULL != holder ? holder->GetAttributeValueOrChildValueByName( "m_BlendMode" ).AsInt32( 0 ) : 0;
            result.alphaMode = "alpha";
            if ( 0 != mode && result.transparent )
                problems.push_back( "the blend mode of the HDRP target other than alpha" );
            // the double sided mode of the SystemData: 0 disabled, 1 enabled, 2 flipped normals, 3 mirrored normals; the runtime flips the normal of a back face of a two sided surface
            holder = FindMemberHolder( holders, holderCount, "m_DoubleSidedMode" );
            const Int32 sided = GUCEF_NULL != holder ? holder->GetAttributeValueOrChildValueByName( "m_DoubleSidedMode" ).AsInt32( 0 ) : 0;
            result.twoSided = 2 == sided;
            if ( 1 == sided || sided > 2 )
                problems.push_back( "the double sided mode of the HDRP target other than disabled and flipped normals" );
            // the cull mode (0 off, 1 front, 2 back) of the surface type; only back face culling is the surface of the stack
            holder = FindMemberHolder( holders, holderCount, result.transparent ? "m_TransparentCullMode" : "m_OpaqueCullMode" );
            if ( GUCEF_NULL != holder && 2 != holder->GetAttributeValueOrChildValueByName( result.transparent ? "m_TransparentCullMode" : "m_OpaqueCullMode" ).AsInt32( 2 ) )
                problems.push_back( "the cull mode of the HDRP target other than back" );
        }
        else
        {
            holder = FindMemberHolder( holders, holderCount, "m_AlphaMode" );
            const Int32 mode = GUCEF_NULL != holder ? holder->GetAttributeValueOrChildValueByName( "m_AlphaMode" ).AsInt32( 0 ) : 0;
            result.alphaMode = 1 == mode ? "premultiply" : ( 2 == mode ? "additive" : ( 3 == mode ? "multiply" : "alpha" ) );
            holder = FindMemberHolder( holders, holderCount, "m_RenderFace" );
            if ( GUCEF_NULL != holder )
            {
                const Int32 face = holder->GetAttributeValueOrChildValueByName( "m_RenderFace" ).AsInt32( 2 );
                result.twoSided = 0 == face;
                if ( 1 == face )
                    problems.push_back( "the render face Back of the target" );
            }
            holder = FindMemberHolder( holders, holderCount, "m_TwoSided" );
            if ( GUCEF_NULL != holder )
                result.twoSided = holder->GetAttributeValueOrChildValueByName( "m_TwoSided" ).AsBool( false );
            holder = FindMemberHolder( holders, holderCount, "m_WorkflowMode" );
            specularWorkflow = GUCEF_NULL != holder && 0 == holder->GetAttributeValueOrChildValueByName( "m_WorkflowMode" ).AsInt32( 1 );
            holder = FindMemberHolder( holders, holderCount, "m_MaterialType" );
            (void) holder;
        }
        if ( "Decal" == result.subTarget )
        {
            // the channels the decal changes; a flag that is not in the file is taken as set
            holder = FindMemberHolder( holders, holderCount, "m_AffectsNormal" );
            result.affectsNormal = GUCEF_NULL == holder || holder->GetAttributeValueOrChildValueByName( "m_AffectsNormal" ).AsBool( true );
            const char* const maos[ 3 ] = { "m_AffectsMetal", "m_AffectsAO", "m_AffectsSmoothness" };
            result.affectsMaos = false;
            for ( UInt32 m=0; m<3; ++m )
            {
                holder = FindMemberHolder( holders, holderCount, maos[ m ] );
                if ( GUCEF_NULL == holder || holder->GetAttributeValueOrChildValueByName( maos[ m ] ).AsBool( true ) )
                    result.affectsMaos = true;
            }

            // the property bits of the decal, one per flag of the target
            static const struct { const char* member; UInt32 bit; } flags[ 6 ] =
            {
                { "m_AffectsAlbedo", MATERIAL::CMaterialGraph::DECAL_AFFECTS_BASECOLOUR }, { "m_AffectsNormal", MATERIAL::CMaterialGraph::DECAL_AFFECTS_NORMAL },
                { "m_AffectsSmoothness", MATERIAL::CMaterialGraph::DECAL_AFFECTS_ROUGHNESS }, { "m_AffectsMetal", MATERIAL::CMaterialGraph::DECAL_AFFECTS_METALLIC },
                { "m_AffectsAO", MATERIAL::CMaterialGraph::DECAL_AFFECTS_OCCLUSION }, { "m_AffectsEmission", MATERIAL::CMaterialGraph::DECAL_AFFECTS_EMISSIVE }
            };
            result.decalAffects = 0;
            for ( UInt32 f=0; f<6; ++f )
            {
                holder = FindMemberHolder( holders, holderCount, flags[ f ].member );
                if ( GUCEF_NULL == holder || holder->GetAttributeValueOrChildValueByName( flags[ f ].member ).AsBool( true ) )
                    result.decalAffects |= flags[ f ].bit;
            }
        }
        if ( hdrp )
        {
            holder = FindMemberHolder( holders, holderCount, "m_MaterialType" );
            const Int32 materialType = GUCEF_NULL != holder ? holder->GetAttributeValueOrChildValueByName( "m_MaterialType" ).AsInt32( 0 ) : 0;
            result.materialType = materialType;
            // the material types of HDRP Lit; the runtime lighting (CPbrLightingSubRenderState) has the standard surface only
            static const char* const types[ 6 ] = { "", "Subsurface Scattering", "Anisotropy", "Iridescence", "Specular Color", "Translucent" };
            static const char* const reasons[ 6 ] = { "", " (the diffusion profile scattering is a screen space pass that the runtime lighting does not have)", "", "", "",
                                                      " (its transmission takes the thickness and the transmission tint of a diffusion profile, which the runtime lighting does not have)" };
            if ( materialType >= 1 && materialType <= 5 )
                problems.push_back( CORE::CString( "the HDRP material type " ) + types[ materialType ] + reasons[ materialType ] );
            holder = FindMemberHolder( holders, holderCount, "m_RefractionModel" );
            if ( GUCEF_NULL != holder && 0 != holder->GetAttributeValueOrChildValueByName( "m_RefractionModel" ).AsInt32( 0 ) )
                problems.push_back( "the refraction model of the HDRP target" );
        }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityShaderGraphLowering::ReadTarget( void )
{GUCEF_TRACE;

    m_target = STarget();
    const CORE::CDataNode* root = m_source.GetRoot();
    if ( GUCEF_NULL == root )
        return;
    CORE::CString::StringVector targets;
    CUnityShaderGraph::GetIds( *root, "m_ActiveTargets", targets );

    // every target the graph has: the stack is shared by them and each render pipeline gives it the surface of its own settings
    GUCEF::vector< SRead > reads;
    for ( size_t t=0; t<targets.size(); ++t )
    {
        const CORE::CDataNode* target = m_source.Find( targets[ t ] );
        if ( GUCEF_NULL == target )
            continue;
        SRead read;
        read.specular = false;
        if ( ReadOneTarget( *target, read.target, read.specular, read.problems ) )
            reads.push_back( read );
    }
    if ( reads.empty() )
        return;

    // the project decides which target runs; a graph with one target has no choice
    const CUnityRenderPipeline::EKind pipeline = m_context.GetRenderPipeline();
    GUCEF::vector< size_t > chosen;
    if ( reads.size() > 1 && CUnityRenderPipeline::KIND_UNKNOWN != pipeline )
    {
        for ( size_t r=0; r<reads.size(); ++r )
            if ( CUnityRenderPipeline::IsTargetOf( pipeline, reads[ r ].target.targetType ) )
                chosen.push_back( r );
        if ( chosen.empty() )
        {
            Unsupported( CORE::CString( "the render pipeline of the project (" ) + CUnityRenderPipeline::GetKindName( pipeline ) + ") has no target in the graph" );
            m_target = reads[ 0 ].target;
            return;
        }
    }
    else
        for ( size_t r=0; r<reads.size(); ++r )
            chosen.push_back( r );

    m_target = reads[ chosen[ 0 ] ].target;
    for ( size_t p=0; p<reads[ chosen[ 0 ] ].problems.size(); ++p )
        Unsupported( reads[ chosen[ 0 ] ].problems[ p ] );
    // targets that are still in the choice have to agree: without a render pipeline of the project nothing tells which one runs
    for ( size_t c=1; c<chosen.size(); ++c )
    {
        const STarget& read = reads[ chosen[ c ] ].target;
        CORE::CString differing;
        if ( read.subTarget != m_target.subTarget ) differing += " sub target";
        if ( read.transparent != m_target.transparent ) differing += " surface type";
        if ( read.alphaClip != m_target.alphaClip ) differing += " alpha clip";
        if ( read.twoSided != m_target.twoSided ) differing += " render face";
        if ( read.normalSpace != m_target.normalSpace ) differing += " normal space";
        if ( read.transparent && read.alphaMode != m_target.alphaMode ) differing += " alpha mode";
        if ( reads[ chosen[ c ] ].specular != reads[ chosen[ 0 ] ].specular ) differing += " workflow";
        if ( !differing.IsNULLOrEmpty() )
            Unsupported( "targets of the graph that differ in:" + differing + " (the render pipeline of the project is " +
                         ( CUnityRenderPipeline::KIND_UNKNOWN == pipeline ? CORE::CString( "not known" ) : CORE::CString( CUnityRenderPipeline::GetKindName( pipeline ) ) ) + ")" );
    }
    if ( reads[ chosen[ 0 ] ].specular )
        Unsupported( "the specular workflow of the Lit target (the Specular block)" );
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::LowerBlock( SFrame& frame, const CORE::CString& blockId, const CORE::CDataNode& block, bool needsDefault, SVal& out, bool& connected )
{GUCEF_TRACE;

    connected = false;
    CORE::CString::StringVector ids;
    CUnityShaderGraph::GetIds( block, "m_Slots", ids );
    const CORE::CDataNode* slot = ids.empty() ? GUCEF_NULL : frame.graph->Find( ids[ 0 ] );
    if ( GUCEF_NULL == slot )
        return Unsupported( "a block without a slot" );
    bool dynamic = false, known = false;
    const UInt32 width = SlotWidth( CUnityShaderGraph::GetTypeName( *slot ), dynamic, known );
    if ( !known )
        return Unsupported( "a block with the slot type " + CUnityShaderGraph::GetTypeName( *slot ) );
    const CORE::CString key = blockId + "|" + CORE::ToString( slot->GetAttributeValueOrChildValueByName( "m_Id" ).AsInt32( 0 ) );
    TEdgeMap::const_iterator edge = frame.edges.find( key );
    if ( edge != frame.edges.end() )
    {
        connected = true;
        if ( !OutputOf( frame, (*edge).second.node, (*edge).second.slot, out ) )
            return false;
        out = Fit( out, width );
        return out.Ok();
    }
    if ( !needsDefault )
        return true;
    out = SlotDefault( frame, *slot, width );
    return out.Ok();
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::LowerMasterStack( MATERIAL::CMaterialGraph& graph )
{GUCEF_TRACE;

    ReadTarget();
    if ( !m_target.known )
        return Unsupported( "a graph without a Universal, HD, BuiltIn or Fullscreen target" );
    const CORE::CString& sub = m_target.subTarget;
    if ( "Lit" != sub && "Unlit" != sub && "Decal" != sub && "Fullscreen" != sub )
        return Unsupported( "the sub target " + sub );

    graph.source = "unity";
    graph.unitsPerMetre = 1.0f;
    Float32 axes[ 9 ];
    GetSourceAxes( axes );
    graph.SetSourceAxes( axes );
    graph.domain = "Decal" == sub ? "decal" : ( "Fullscreen" == sub ? "postProcess" : "surface" );
    if ( "Decal" == sub )
        graph.SetDecalAffects( m_target.decalAffects );
    graph.shadingModel = "Lit" == sub || "Decal" == sub ? "defaultLit" : "unlit";
    graph.twoSided = m_target.twoSided;
    graph.opacityMaskClip = 0.0f;
    graph.tangentSpaceNormal = 0 == m_target.normalSpace;

    const bool translucent = m_target.transparent || "Decal" == sub;
    if ( m_target.alphaClip && translucent )
        Unsupported( "an alpha clip on a transparent surface (the IR has one blend state per graph)" );
    if ( m_target.alphaClip )
        graph.blend = "masked";
    else
    if ( translucent )
        graph.blend = !m_target.transparent || "alpha" == m_target.alphaMode ? "translucent" : ( "additive" == m_target.alphaMode ? "additive" : ( "premultiply" == m_target.alphaMode ? "alphaComposite" : "modulate" ) );
    else
        graph.blend = "opaque";
    if ( translucent && "defaultLit" == graph.shadingModel && "Decal" != sub )
        graph.translucencyLighting = "surfacePerPixel";

    SFrame& frame = *m_frames[ 0 ];
    const CORE::CDataNode* root = frame.graph->GetRoot();
    CORE::CString::StringVector blocks, fragment;
    CUnityShaderGraph::GetIds( *root, "m_VertexContext", blocks );
    const CORE::CDataNode* contexts[ 2 ] = { root->FindChild( "m_VertexContext" ), root->FindChild( "m_FragmentContext" ) };
    blocks.clear();
    for ( UInt32 c=0; c<2; ++c )
        if ( GUCEF_NULL != contexts[ c ] )
        {
            CUnityShaderGraph::GetIds( *contexts[ c ], "m_Blocks", fragment );
            blocks.insert( blocks.end(), fragment.begin(), fragment.end() );
        }

    SVal alpha, threshold;
    bool alphaConnected = false;
    Float32 alphaDefault = 1.0f;
    struct SAlphaLike
    {
        bool present, connected;
        SVal value;
        Float32 defaultValue;
        SAlphaLike( void ) : present( false ), connected( false ), defaultValue( 1.0f ) {}
    };
    SAlphaLike normalAlpha, maosAlpha;
    for ( size_t b=0; b<blocks.size(); ++b )
    {
        const CORE::CDataNode* block = frame.graph->Find( blocks[ b ] );
        if ( GUCEF_NULL == block )
            continue;
        const CORE::CDataNode* descriptor = block->FindChild( "m_Descriptor" );
        CORE::CString full = block->GetAttributeValueOrChildValueByName( "m_SerializedDescriptor" ).AsString();
        if ( full.IsNULLOrEmpty() && GUCEF_NULL != descriptor )
            full = descriptor->GetAttributeValueOrChildValueByName( "m_Tag" ).AsString() + "." + descriptor->GetAttributeValueOrChildValueByName( "m_Name" ).AsString();
        const Int32 dot = full.HasChar( '.' );
        const CORE::CString name = dot >= 0 ? full.SubstrFromRange( (UInt32) dot + 1, full.Length() ) : full;
        const bool vertex = full.StartsWith( "VertexDescription" );

        const bool lit = "defaultLit" == graph.shadingModel;
        SVal value;
        bool connected = false;
        // the blocks the IR has an output for
        if ( vertex && "Position" == name )
        {
            if ( !LowerBlock( frame, blocks[ b ], *block, false, value, connected ) )
                continue;
            if ( connected )
                graph.outputs[ "positionOS" ] = value.id;
            continue;
        }
        if ( vertex )
        {
            if ( !LowerBlock( frame, blocks[ b ], *block, false, value, connected ) )
                continue;
            if ( connected )
                Drop( "the vertex block " + name );
            continue;
        }
        // the blocks of the surface that have a value without a connection; the others are looked at only when connected
        const bool needsDefault = "BaseColor" == name || "Metallic" == name || "Smoothness" == name || "Occlusion" == name || "AmbientOcclusion" == name || "Emission" == name ||
                                  "NormalTS" == name || "NormalWS" == name || "Alpha" == name || "AlphaClipThreshold" == name;
        if ( !LowerBlock( frame, blocks[ b ], *block, needsDefault, value, connected ) )
            continue;
        if ( "BaseColor" == name )
            graph.outputs[ lit ? "baseColor" : "emissive" ] = Fit( value, 3 ).id;
        else
        if ( "Metallic" == name && lit )
            graph.outputs[ "metallic" ] = value.id;
        else
        if ( "Smoothness" == name && lit )
            graph.outputs[ "roughness" ] = Op1( "oneMinus", value ).id;
        else
        if ( ( "Occlusion" == name || "AmbientOcclusion" == name ) && lit )
            graph.outputs[ "ambientOcclusion" ] = value.id;
        else
        if ( "Emission" == name && lit )
            graph.outputs[ "emissive" ] = Fit( value, 3 ).id;
        else
        if ( "NormalTS" == name && ( lit || "Decal" == sub ) )
            graph.outputs[ "normal" ] = value.id;
        else
        if ( "NormalWS" == name && lit )
            graph.outputs[ "normal" ] = value.id;
        else
        if ( "NormalOS" == name )
        {
            if ( connected )
                Unsupported( "the block NormalOS (the object space normal of the surface)" );
        }
        else
        if ( "Alpha" == name )
        {
            alpha = value;
            alphaConnected = connected;
            const CORE::CDataNode* alphaSlot = FindSlotById( frame, *block, 0 );
            Float32 alphaValues[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
            if ( GUCEF_NULL != alphaSlot && ReadSlotValue( *alphaSlot, alphaValues ) )
                alphaDefault = alphaValues[ 0 ];
        }
        else
        if ( "AlphaClipThreshold" == name )
            threshold = value;
        else
        if ( "Specular" == name || "CoatMask" == name || "CoatSmoothness" == name || "Anisotropy" == name || "Tangent" == name || "DepthOffset" == name || "IridescenceMask" == name ||
             "IridescenceThickness" == name || "SpecularColor" == name )
        {
            Float32 values[ 4 ];
            const CORE::CDataNode* slot = FindSlotById( frame, *block, 0 );
            const bool nonZero = GUCEF_NULL != slot && ( ReadSlotValue( *slot, values ), 0.0f != values[ 0 ] || 0.0f != values[ 1 ] || 0.0f != values[ 2 ] );
            if ( connected || ( nonZero && "CoatSmoothness" != name && "Specular" != name ) )
                Unsupported( "the block " + name + ( "DepthOffset" == name ? " (the pixel depth offset)" : " (the runtime has no such surface input)" ) );
        }
        else
        if ( "Emission" == name && !lit )
        {
            if ( connected )
                Unsupported( "the block Emission of an unlit target (the unlit output of the runtime is the base color)" );
        }
        else
        if ( "NormalAlpha" == name || "MAOSAlpha" == name )
        {
            // the blend opacity of a channel group of a decal: it is the opacity of the surface when it is the opacity of the Alpha block
            SAlphaLike& like = "NormalAlpha" == name ? normalAlpha : maosAlpha;
            like.present = true;
            like.connected = connected;
            like.value = value;
            const CORE::CDataNode* slot = FindSlotById( frame, *block, 0 );
            Float32 values[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
            like.defaultValue = GUCEF_NULL != slot && ReadSlotValue( *slot, values ) ? values[ 0 ] : 1.0f;
        }
        else
        if ( "SubsurfaceMask" == name || "DiffusionProfileHash" == name || "Thickness" == name || "TransmissionTint" == name )
        {
            // the blocks of the material types with a diffusion profile, which are refused with their type: on the others the blocks are not active
        }
        else
        if ( "BentNormal" == name || "SpecularOcclusion" == name )
        {
            if ( connected )
                Unsupported( "the block " + name + ( "BentNormal" == name ? " (the runtime lighting has no bent normal)" : " (the runtime lighting has no custom specular occlusion)" ) );
        }
        else
        if ( "MAOSAlpha" == name || "Smoothness" == name || "Metallic" == name || "Occlusion" == name || "Emission" == name || "NormalTS" == name )
        {
            if ( connected )
                Drop( "the block " + name );
        }
        else
        if ( connected )
            Unsupported( "the block " + name );
    }

    // the opacities of the channel groups of a decal: the IR has one opacity per surface
    if ( "Decal" == sub )
    {
        const struct { const SAlphaLike* like; bool affects; const char* name; } groups[ 2 ] =
        {
            { &normalAlpha, m_target.affectsNormal, "NormalAlpha" }, { &maosAlpha, m_target.affectsMaos, "MAOSAlpha" }
        };
        for ( UInt32 g=0; g<2; ++g )
        {
            if ( !groups[ g ].like->present || !groups[ g ].affects )
                continue;
            const bool same = groups[ g ].like->connected == alphaConnected &&
                              ( alphaConnected ? groups[ g ].like->value.id == alpha.id : fabsf( groups[ g ].like->defaultValue - alphaDefault ) < 1.0e-6f );
            if ( !same )
                Unsupported( CORE::CString( "the block " ) + groups[ g ].name + " that differs from the block Alpha (the decal blends its channel group with an opacity of its own, the IR has one opacity per surface)" );
        }
    }

    // alpha: the opacity of a transparent surface, the mask of an alpha clip
    if ( alpha.Ok() && m_target.alphaClip )
    {
        if ( !threshold.Ok() )
            Unsupported( "an alpha clip without the block AlphaClipThreshold" );
        else
            graph.outputs[ "opacityMask" ] = Op2( "sub", alpha, threshold ).id;
    }
    else
    if ( alpha.Ok() && translucent && ( alphaConnected || "Decal" == sub || "Fullscreen" == sub ) )
        graph.outputs[ "opacity" ] = alpha.id;
    return m_unsupported.empty();
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphLowering::Lower( MATERIAL::CMaterialGraph& graph )
{GUCEF_TRACE;

    graph = MATERIAL::CMaterialGraph();
    m_graph = &graph;
    m_unsupported.clear();
    m_dropped.clear();
    m_values.clear();
    m_textures.clear();
    m_parameters.clear();
    m_textureNodes.clear();
    m_calls.clear();
    for ( size_t f=0; f<m_frames.size(); ++f )
        GUCEF_DELETE m_frames[ f ];
    m_frames.clear();
    m_depth = 0;

    graph.name = m_source.name;
    if ( m_source.isSubGraph || GUCEF_NULL == m_source.GetRoot() )
        return Unsupported( "a graph that is not a shader graph" );
    SFrame* top = GUCEF_NEW SFrame();
    top->graph = &m_source;
    m_frames.push_back( top );
    BuildEdges( *top );
    LowerMasterStack( graph );
    m_graph = GUCEF_NULL;
    if ( !m_unsupported.empty() )
        return false;
    if ( graph.outputs.empty() )
        return Unsupported( "a graph with no output of the master stack that the IR has" );

    // the textures no node samples go
    CORE::CString::StringSet sampled;
    for ( size_t n=0; n<graph.nodes.size(); ++n )
        if ( "textureObject" == graph.nodes[ n ].op )
            sampled.insert( graph.nodes[ n ].attributes.GetAttributeValueOrChildValueByName( "texture" ).AsString() );
    CORE::CDataNode::TDataNodeVector unsampled;
    for ( CORE::CDataNode* t = graph.textures.GetFirstChild(); GUCEF_NULL != t; t = t->GetNext() )
    {
        const CORE::CString textureName = t->GetAttributeValueOrChildValueByName( "name" ).AsString();
        if ( sampled.end() == sampled.find( textureName ) )
        {
            unsampled.push_back( t );
            m_textures.erase( textureName );
        }
    }
    for ( size_t u=0; u<unsampled.size(); ++u )
        GUCEF_DELETE unsampled[ u ];        // the destructor detaches the entry from the list

    CORE::CString problem;
    if ( !graph.Validate( problem ) )
        return Unsupported( "a graph the IR refuses: " + problem );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
