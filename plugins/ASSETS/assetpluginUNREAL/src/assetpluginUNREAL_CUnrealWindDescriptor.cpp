/*
 *  assetpluginUNREAL: Describes the wind of a material: its world position offset as data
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALWINDDESCRIPTOR_H
#include "assetpluginUNREAL_CUnrealWindDescriptor.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALWINDDESCRIPTOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALWINDDESCRIPTOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CUnrealWindDescriptor::ExtensionName = "GUCEF_foliage_wind";

static const char* const SourceName = "unreal";
static const UInt32 MaxDepth = 64;

typedef CUnrealMaterialGraph::SNode TNode;
typedef CUnrealMaterialGraph::SLink TLink;

/** What the offset is made of, collected over the expressions below the WorldPositionOffset output */
struct SScan
{
    const CUnrealMaterialGraph* graph;
    const CUnrealResolvedMaterial* resolved;
    GUCEF::set< CORE::CString > visited;
    CORE::CString::StringVector functions;
    CORE::CString::StringVector collections;
    CORE::CString::StringVector parameterNames;
    GUCEF::vector< Float64 > parameterValues;
    const TNode* simpleGrassCall;
    const CUnrealMaterialGraph* simpleGrassGraph;
    bool pivotPainter;
    bool speedTree;

    SScan( void ) : graph( GUCEF_NULL ), resolved( GUCEF_NULL ), visited(), functions(), collections(), parameterNames(), parameterValues(),
                    simpleGrassCall( GUCEF_NULL ), simpleGrassGraph( GUCEF_NULL ), pivotPainter( false ), speedTree( false ) {}
};

/*-------------------------------------------------------------------------*/

static void
AddUnique( CORE::CString::StringVector& list, const CORE::CString& value )
{GUCEF_TRACE;

    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ] == value )
            return;
    list.push_back( value );
}

/*-------------------------------------------------------------------------*/

/** The name of a function from its object path: what follows the last dot, else what follows the last slash */
static CORE::CString
FunctionNameOf( const CORE::CString& objectPath )
{GUCEF_TRACE;

    Int32 at = objectPath.HasChar( '.', false );
    if ( at < 0 )
        at = objectPath.HasChar( '/', false );
    return at < 0 ? objectPath : objectPath.SubstrFromRange( (UInt32) at + 1, objectPath.Length() );
}

/*-------------------------------------------------------------------------*/

static bool
EndsWith( const CORE::CString& text, const CORE::CString& suffix )
{GUCEF_TRACE;

    return text.Length() >= suffix.Length() && text.SubstrFromRange( text.Length() - suffix.Length(), text.Length() ) == suffix;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
ParameterNameOf( const TNode& node )
{GUCEF_TRACE;

    const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
    return GUCEF_NULL != name ? name->GetValue().AsString() : CORE::CString();
}

/*-------------------------------------------------------------------------*/

/** The value of a scalar parameter after the material instance chain, else the default of the expression */
static Float64
ParameterValueOf( const TNode& node, const CORE::CString& name, const CUnrealResolvedMaterial& resolved )
{GUCEF_TRACE;

    CUnrealResolvedMaterial::TScalarMap::const_iterator found = resolved.scalars.find( name );
    if ( found != resolved.scalars.end() )
        return (*found).second;
    const CORE::CDataNode* defaultValue = node.properties.FindChild( "DefaultValue" );
    return GUCEF_NULL != defaultValue ? defaultValue->GetValue().AsFloat64( 0.0 ) : 0.0;
}

/*-------------------------------------------------------------------------*/

static void
WalkNode( SScan& scan, const CUnrealMaterialGraph& graph, Int32 index, UInt32 depth );

/** Walks every expression of a function of the pack: the outputs of a function are not links of the graph */
static void
WalkFunction( SScan& scan, const CORE::CString& functionPath, UInt32 depth )
{GUCEF_TRACE;

    CUnrealMaterialGraph::TFunctionMap::const_iterator function = scan.graph->functions.find( functionPath );
    if ( function == scan.graph->functions.end() )
        return;
    for ( CUnrealMaterialGraph::TNodeMap::const_iterator n = (*function).second.nodes.begin(); n != (*function).second.nodes.end(); ++n )
        WalkNode( scan, (*function).second, (*n).first, depth + 1 );
}

/*-------------------------------------------------------------------------*/

static void
WalkNode( SScan& scan, const CUnrealMaterialGraph& graph, Int32 index, UInt32 depth )
{GUCEF_TRACE;

    if ( depth > MaxDepth )
        return;
    const TNode* node = graph.FindNode( index );
    if ( GUCEF_NULL == node )
        return;
    const CORE::CString key = graph.path + "#" + CORE::Int32ToString( index );
    if ( !scan.visited.insert( key ).second )
        return;

    if ( "MaterialFunctionCall" == node->className )
    {
        const CORE::CDataNode* function = node->properties.FindChild( "MaterialFunction" );
        const CORE::CString functionPath = GUCEF_NULL != function ? function->GetAttributeValue( "path" ).AsString() : CORE::CString();
        if ( !functionPath.IsNULLOrEmpty() )
        {
            AddUnique( scan.functions, FunctionNameOf( functionPath ) );
            if ( EndsWith( functionPath, "SimpleGrassWind" ) )
            {
                if ( GUCEF_NULL == scan.simpleGrassCall )
                {
                    scan.simpleGrassCall = node;
                    scan.simpleGrassGraph = &graph;
                }
            }
            else
            if ( functionPath.HasSubstr( "PivotPainter2" ) >= 0 )
                scan.pivotPainter = true;
            else
            if ( functionPath.HasSubstr( "SpeedTree" ) >= 0 )
                scan.speedTree = true;
            WalkFunction( scan, functionPath, depth );
        }
    }
    else
    if ( "SpeedTree" == node->className )
        scan.speedTree = true;
    else
    if ( "ScalarParameter" == node->className )
    {
        const CORE::CString name = ParameterNameOf( *node );
        if ( !name.IsNULLOrEmpty() )
        {
            bool known = false;
            for ( size_t p=0; p<scan.parameterNames.size() && !known; ++p )
                known = scan.parameterNames[ p ] == name;
            if ( !known )
            {
                scan.parameterNames.push_back( name );
                scan.parameterValues.push_back( ParameterValueOf( *node, name, *scan.resolved ) );
            }
        }
    }
    else
    if ( "CollectionParameter" == node->className )
    {
        const CORE::CDataNode* collection = node->properties.FindChild( "Collection" );
        const CORE::CString path = GUCEF_NULL != collection ? collection->GetAttributeValue( "path" ).AsString() : CORE::CString();
        if ( !path.IsNULLOrEmpty() )
            AddUnique( scan.collections, path );
    }

    for ( CUnrealMaterialGraph::TLinkMap::const_iterator i = node->inputs.begin(); i != node->inputs.end(); ++i )
        if ( (*i).second.IsConnected() )
            WalkNode( scan, graph, (*i).second.node, depth + 1 );
}

/*-------------------------------------------------------------------------*/

/** What feeds an input of the wind function: its value when it is a constant or a parameter, and where the weights come from */
struct SSource
{
    bool hasValue;
    Float64 value;
    CORE::CString kind;

    SSource( void ) : hasValue( false ), value( 1.0 ), kind( "constant" ) {}
};

/*-------------------------------------------------------------------------*/

static const char* const g_colourChannels[ 4 ] = { "r", "g", "b", "a" };
static const char* const g_coordinateChannels[ 4 ] = { "x", "y", "z", "w" };

/** The only channel a mask takes, -1 when it takes none or several */
static Int32
SingleChannel( const bool* components )
{GUCEF_TRACE;

    Int32 channel = -1;
    for ( Int32 c=0; c<4; ++c )
        if ( components[ c ] )
        {
            if ( channel >= 0 )
                return -1;
            channel = c;
        }
    return channel;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
SourceOfNode( const CUnrealMaterialGraph& graph, const TNode& node, const TLink& link, Int32 maskChannel )
{GUCEF_TRACE;

    if ( "VertexColor" == node.className )
    {
        if ( maskChannel >= 0 )
            return CORE::CString( "vertexColor." ) + g_colourChannels[ maskChannel ];
        if ( link.outputIndex >= 1 && link.outputIndex <= 4 )
            return CORE::CString( "vertexColor." ) + g_colourChannels[ link.outputIndex - 1 ];
        return "vertexColor.rgb";
    }
    if ( "TextureCoordinate" == node.className )
    {
        const CORE::CDataNode* index = node.properties.FindChild( "CoordinateIndex" );
        const CORE::CString base = "uv" + CORE::Int32ToString( GUCEF_NULL != index ? index->GetValue().AsInt32( 0 ) : 0 );
        return maskChannel >= 0 ? base + "." + g_coordinateChannels[ maskChannel ] : base;
    }
    (void) graph;
    return "expression";
}

/*-------------------------------------------------------------------------*/

static void
DescribeSource( const CUnrealMaterialGraph& graph, const TLink& link, const CUnrealResolvedMaterial& resolved, SSource& out )
{GUCEF_TRACE;

    out = SSource();
    if ( !link.IsConnected() )
        return;
    const TNode* node = graph.FindNode( link.node );
    if ( GUCEF_NULL == node )
    {
        out.kind = "expression";
        return;
    }
    const Int32 linkChannel = link.masked ? SingleChannel( link.components ) : -1;
    if ( "Constant" == node->className )
    {
        const CORE::CDataNode* r = node->properties.FindChild( "R" );
        out.hasValue = true;
        out.value = GUCEF_NULL != r ? r->GetValue().AsFloat64( 0.0 ) : 0.0;
        return;
    }
    if ( "ScalarParameter" == node->className )
    {
        const CORE::CString name = ParameterNameOf( *node );
        out.hasValue = true;
        out.value = ParameterValueOf( *node, name, resolved );
        out.kind = "parameter:" + name;
        return;
    }
    if ( "ComponentMask" == node->className )
    {
        bool mask[ 4 ] = { false, false, false, false };
        static const char* const names[ 4 ] = { "R", "G", "B", "A" };
        for ( UInt32 c=0; c<4; ++c )
        {
            const CORE::CDataNode* member = node->properties.FindChild( names[ c ] );
            mask[ c ] = GUCEF_NULL != member && member->GetValue().AsBool( false );
        }
        CUnrealMaterialGraph::TLinkMap::const_iterator input = node->inputs.find( "Input" );
        const Int32 channel = SingleChannel( mask );
        if ( input != node->inputs.end() && (*input).second.IsConnected() && channel >= 0 )
        {
            const TNode* inner = graph.FindNode( (*input).second.node );
            if ( GUCEF_NULL != inner )
                out.kind = SourceOfNode( graph, *inner, (*input).second, channel );
            else
                out.kind = "expression";
        }
        else
            out.kind = "expression";
        return;
    }
    out.kind = SourceOfNode( graph, *node, link, linkChannel );
}

/*-------------------------------------------------------------------------*/

/** The link of the call that feeds the input of the function with the name */
static const TLink*
FindCallInput( const TNode& call, const char* inputName )
{GUCEF_TRACE;

    for ( CUnrealMaterialGraph::TLinkMap::const_iterator i = call.inputs.begin(); i != call.inputs.end(); ++i )
        if ( (*i).second.inputName.Equals( inputName, false ) )
            return &(*i).second;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealWindDescriptor::Describe( const CUnrealMaterialGraph& graph, const CUnrealResolvedMaterial& resolved, CORE::CDataNode& wind )
{GUCEF_TRACE;

    wind.Clear();
    wind.SetName( ExtensionName );
    CUnrealMaterialGraph::TLinkMap::const_iterator offset = graph.outputs.find( "WorldPositionOffset" );
    if ( offset == graph.outputs.end() || !(*offset).second.IsConnected() )
        return false;

    SScan scan;
    scan.graph = &graph;
    scan.resolved = &resolved;
    WalkNode( scan, graph, (*offset).second.node, 0 );

    CORE::CString model = "custom";
    if ( GUCEF_NULL != scan.simpleGrassCall )
        model = "simpleGrassWind";
    else
    if ( scan.pivotPainter )
        model = "pivotPainter2";
    else
    if ( scan.speedTree )
        model = "speedTree";
    wind.SetAttribute( "model", model );

    bool additional = false;
    if ( GUCEF_NULL != scan.simpleGrassCall )
    {
        static const char* const inputs[ 3 ] = { "WindIntensity", "WindSpeed", "WindWeight" };
        static const char* const members[ 3 ] = { "intensity", "speed", "weight" };
        for ( UInt32 i=0; i<3; ++i )
        {
            SSource source;
            const TLink* link = FindCallInput( *scan.simpleGrassCall, inputs[ i ] );
            if ( GUCEF_NULL != link )
                DescribeSource( *scan.simpleGrassGraph, *link, resolved, source );
            wind.SetAttribute( members[ i ], (Float32) ( source.hasValue ? source.value : 1.0 ) );
            if ( 2 == i )
                wind.SetAttribute( "weightSource", source.kind );
        }
        const TLink* extra = FindCallInput( *scan.simpleGrassCall, "AdditionalWPO" );
        additional = GUCEF_NULL != extra && extra->IsConnected();
    }
    wind.SetAttribute( "additionalOffset", additional );

    CORE::CDataNode* parameters = wind.AddChild( "parameters", GUCEF_DATATYPE_OBJECT );
    for ( size_t p=0; p<scan.parameterNames.size(); ++p )
        parameters->SetAttribute( scan.parameterNames[ p ], (Float32) scan.parameterValues[ p ] );
    CORE::CDataNode* collections = wind.AddChild( "parameterCollections", GUCEF_DATATYPE_ARRAY );
    for ( size_t c=0; c<scan.collections.size(); ++c )
        collections->AddValueAsChild( scan.collections[ c ] );
    CORE::CDataNode* functions = wind.AddChild( "functions", GUCEF_DATATYPE_ARRAY );
    for ( size_t f=0; f<scan.functions.size(); ++f )
        functions->AddValueAsChild( scan.functions[ f ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealWindDescriptor::Apply( const CUnrealMaterialGraph& graph, const CUnrealResolvedMaterial& resolved, ASSETCONVERTER::CAssetMaterial& out,
                              ASSETCONVERTER::CConversionReport& report, bool hasOffsetGraph )
{GUCEF_TRACE;

    CORE::CDataNode wind( ExtensionName, GUCEF_DATATYPE_OBJECT );
    if ( !Describe( graph, resolved, wind ) )
        return false;
    out.m_extensions.DelChild( ExtensionName );
    out.m_extensions.AddChild( wind );
    if ( !hasOffsetGraph )
        report.AddApproximation( SourceName, out.m_name, "world position offset (wind, model " + wind.GetAttributeValue( "model" ).AsString() + ") is described in " + ExtensionName + "; the engine has no wind shader yet" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
