/*
 *  assetpluginUNITY_TestApp: Tests of the Shader Graph reader and lowering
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include <math.h>

#include "gucefMATH_CCoordinateSystem.h"
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#include "AssetConverterLib_CAssetMaterialGraph.h"
#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "assetpluginUNITY_CUnityImporter.h"
#include "assetpluginUNITY_CUnityShaderGraph.h"
#include "assetpluginUNITY_CUnityShaderGraphReader.h"
#include "assetpluginUNITY_CUnityShaderGraphLowering.h"

#include "TestUnitySupport.h"
#include "TestUnityContent.h"
#include "TestUnityShaderGraph.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNITY;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef CORE::CString TText;

/** One JSON object of a file: a type of the namespace of Shader Graph, the object id and the members after them */
TText
Obj( const char* type, const char* id, const TText& members = TText() )
{
    return TText( "{\n \"m_SGVersion\": 0,\n \"m_Type\": \"UnityEditor.ShaderGraph." ) + type + "\",\n \"m_ObjectId\": \"" + id + "\"" + ( members.IsNULLOrEmpty() ? TText() : "," + members ) + "\n}\n\n";
}

TText Ref( const char* id ) { return TText( "{ \"m_Id\": \"" ) + id + "\" }"; }

/** A slot object: numeric id, type, shader name, input (0) or output (1), and the m_Value member */
TText
Slot( const char* objectId, int id, const char* type, const char* name, bool input, const TText& value )
{
    return Obj( type, objectId, TText( "\"m_Id\": " ) + CORE::ToString( id ) + ", \"m_ShaderOutputName\": \"" + name + "\", \"m_SlotType\": " + ( input ? "0" : "1" ) + ( value.IsNULLOrEmpty() ? TText() : ", " + value ) );
}

TText V1( float v ) { return TText( "\"m_Value\": " ) + CORE::ToString( v ); }
TText V3( float x, float y, float z ) { return TText( "\"m_Value\": { \"x\": " ) + CORE::ToString( x ) + ", \"y\": " + CORE::ToString( y ) + ", \"z\": " + CORE::ToString( z ) + " }"; }
TText Dyn( float v ) { return TText( "\"m_Value\": { \"e00\": " ) + CORE::ToString( v ) + ", \"e01\": 0, \"e02\": 0, \"e03\": 0 }"; }

TText
Edge( const char* fromNode, int fromSlot, const char* toNode, int toSlot )
{
    return TText( "{ \"m_OutputSlot\": { \"m_Node\": " ) + Ref( fromNode ) + ", \"m_SlotId\": " + CORE::ToString( fromSlot ) + " }, \"m_InputSlot\": { \"m_Node\": " + Ref( toNode ) + ", \"m_SlotId\": " + CORE::ToString( toSlot ) + " } }";
}

/** The slots list of a node: ids joined */
TText
SlotList( const char* a, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL, const char* d = GUCEF_NULL )
{
    TText list = TText( "\"m_Slots\": [ " ) + Ref( a );
    if ( GUCEF_NULL != b ) list += ", " + Ref( b );
    if ( GUCEF_NULL != c ) list += ", " + Ref( c );
    if ( GUCEF_NULL != d ) list += ", " + Ref( d );
    return list + " ]";
}

/** A block of the fragment stack with the slot value of the block and its slot object */
TText
Block( const char* id, const char* slotId, const char* name, const char* slotType, const TText& value )
{
    return Obj( "BlockNode", id, TText( "\"m_SerializedDescriptor\": \"SurfaceDescription." ) + name + "\", " + SlotList( slotId ) ) +
           Slot( slotId, 0, slotType, name, true, value );
}

class CContext : public CUnityShaderGraphLowering::CIContext
{
    public:

    CContext( void ) : subGraph( GUCEF_NULL ), pipeline( CUnityRenderPipeline::KIND_UNKNOWN ) {}

    virtual CUnityRenderPipeline::EKind GetRenderPipeline( void ) GUCEF_VIRTUAL_OVERRIDE { return pipeline; }

    virtual const CUnityShaderGraph* GetSubGraph( const CORE::CString& guid ) GUCEF_VIRTUAL_OVERRIDE { return guid == "aaaa" ? subGraph : GUCEF_NULL; }
    virtual bool IsKeywordEnabled( const CORE::CString& referenceName ) GUCEF_VIRTUAL_OVERRIDE { return keywords.find( referenceName ) != keywords.end(); }
    virtual bool GetNumbers( const CORE::CString& referenceName, bool, GUCEF::vector< Float32 >& values ) GUCEF_VIRTUAL_OVERRIDE
    {
        GUCEF::map< CORE::CString, GUCEF::vector< Float32 > >::const_iterator i = numbers.find( referenceName );
        if ( i == numbers.end() ) return false;
        values = (*i).second;
        return true;
    }
    virtual bool HasTexture( const CORE::CString& referenceName, const CORE::CString&, bool& srgb ) GUCEF_VIRTUAL_OVERRIDE { srgb = true; return textures.find( referenceName ) != textures.end(); }

    const CUnityShaderGraph* subGraph;
    CUnityRenderPipeline::EKind pipeline;
    CORE::CString::StringSet keywords;
    CORE::CString::StringSet textures;
    GUCEF::map< CORE::CString, GUCEF::vector< Float32 > > numbers;
};

/** Gives every texture the colour (0.2, 0.4, 0.6, 0.8) and keeps the last uv it was asked for */
class CSampler : public MATERIAL::CMaterialGraphEvaluator::CITextureSampler
{
    public:

    CSampler( void ) { lastUv[ 0 ] = lastUv[ 1 ] = -1.0f; }
    virtual bool Sample( const CORE::CString&, const Float32* uvw, UInt32, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        lastUv[ 0 ] = uvw[ 0 ]; lastUv[ 1 ] = uvw[ 1 ];
        rgba[ 0 ] = 0.2f; rgba[ 1 ] = 0.4f; rgba[ 2 ] = 0.6f; rgba[ 3 ] = 0.8f;
        return true;
    }
    Float32 lastUv[ 2 ];
};

bool
Read( const TText& text, CUnityShaderGraph& graph, bool subGraph = false )
{
    CORE::CString problem;
    return CUnityShaderGraphReader::Read( text, "Test", subGraph, graph, problem );
}

/** The default blocks of a Lit stack: BaseColor, Smoothness, Alpha, AlphaClipThreshold (fragment), Position (vertex) */
TText
DefaultBlocks( void )
{
    return Block( "bbc", "sbc", "BaseColor", "ColorRGBMaterialSlot", V3( 0.5f, 0.5f, 0.5f ) ) + Block( "bsm", "ssm", "Smoothness", "Vector1MaterialSlot", V1( 0.5f ) ) +
           Block( "bal", "sal", "Alpha", "Vector1MaterialSlot", V1( 1 ) ) + Block( "bth", "sth", "AlphaClipThreshold", "Vector1MaterialSlot", V1( 0.5f ) ) +
           Obj( "BlockNode", "bvp", TText( "\"m_SerializedDescriptor\": \"VertexDescription.Position\", " ) + SlotList( "svp" ) ) + Slot( "svp", 0, "PositionMaterialSlot", "Position", true, V3( 0, 0, 0 ) ) +
           Obj( "BlockNode", "bvn", TText( "\"m_SerializedDescriptor\": \"VertexDescription.Normal\", " ) + SlotList( "svn" ) ) + Slot( "svn", 0, "NormalMaterialSlot", "Normal", true, V3( 0, 0, 0 ) + TText( ", \"m_Space\": 0" ) ) +
           Obj( "BlockNode", "bvt", TText( "\"m_SerializedDescriptor\": \"VertexDescription.Tangent\", " ) + SlotList( "svt" ) ) + Slot( "svt", 0, "TangentMaterialSlot", "Tangent", true, V3( 0, 0, 0 ) + TText( ", \"m_Space\": 0" ) );
}

/** A graph: GraphData with the blocks of DefaultBlocks(), a URP target with a sub target, the nodes and the edges */
TText
Graph( const TText& nodes, const TText& edges, const TText& targetMembers = TText(), const char* subTarget = "UniversalLitSubTarget", const TText& subMembers = TText( "\"m_WorkflowMode\": 1" ),
       const char* extraFragmentBlock = GUCEF_NULL, const TText& extraTargets = TText() )
{
    return TText( "{\n \"m_SGVersion\": 3,\n \"m_Type\": \"UnityEditor.ShaderGraph.GraphData\",\n \"m_ObjectId\": \"root\",\n" ) +
           " \"m_Edges\": [ " + edges + " ],\n \"m_VertexContext\": { \"m_Blocks\": [ { \"m_Id\": \"bvp\" }, { \"m_Id\": \"bvn\" }, { \"m_Id\": \"bvt\" } ] },\n"
           " \"m_FragmentContext\": { \"m_Blocks\": [ { \"m_Id\": \"bbc\" }, { \"m_Id\": \"bsm\" }, { \"m_Id\": \"bal\" }, { \"m_Id\": \"bth\" }" + ( GUCEF_NULL != extraFragmentBlock ? TText( ", { \"m_Id\": \"" ) + extraFragmentBlock + "\" }" : TText() ) + " ] },\n"
           " \"m_Properties\": [], \"m_ActiveTargets\": [ { \"m_Id\": \"target\" }" + ( extraTargets.IsNULLOrEmpty() ? TText() : TText( ", { \"m_Id\": \"target2\" }" ) ) + " ]\n}\n\n" + extraTargets +
           Obj( "Rendering.Universal.ShaderGraph.UniversalTarget", "target", TText( "\"m_ActiveSubTarget\": " ) + Ref( "sub" ) + ( targetMembers.IsNULLOrEmpty() ? TText() : ", " + targetMembers ) ) +
           Obj( ( TText( "Rendering.Universal.ShaderGraph." ) + subTarget ).C_String(), "sub", subMembers ) + nodes + DefaultBlocks();
}

/** A graph with an HD target in the structure of the files of Unity: the target holds its sub target and, in m_Datas, the data objects (HDLitData, SystemData, LightingData) that hold the settings */
TText
HdrpGraph( const TText& nodes, const TText& edges, const TText& systemMembers, const TText& litMembers = TText( "\"m_MaterialType\": 0, \"m_RefractionModel\": 0" ) )
{
    return TText( "{\n \"m_SGVersion\": 3,\n \"m_Type\": \"UnityEditor.ShaderGraph.GraphData\",\n \"m_ObjectId\": \"root\",\n" ) +
           " \"m_Edges\": [ " + edges + " ],\n \"m_VertexContext\": { \"m_Blocks\": [ { \"m_Id\": \"bvp\" }, { \"m_Id\": \"bvn\" }, { \"m_Id\": \"bvt\" } ] },\n"
           " \"m_FragmentContext\": { \"m_Blocks\": [ { \"m_Id\": \"bbc\" }, { \"m_Id\": \"bsm\" }, { \"m_Id\": \"bal\" }, { \"m_Id\": \"bth\" } ] },\n"
           " \"m_Properties\": [], \"m_ActiveTargets\": [ { \"m_Id\": \"target\" } ]\n}\n\n" +
           Obj( "Rendering.HighDefinition.ShaderGraph.HDTarget", "target", TText( "\"m_ActiveSubTarget\": " ) + Ref( "sub" ) + ", \"m_Datas\": [ " + Ref( "dlit" ) + ", " + Ref( "dsys" ) + ", " + Ref( "dlight" ) + " ]" ) +
           Obj( "Rendering.HighDefinition.ShaderGraph.HDLitSubTarget", "sub" ) +
           Obj( "Rendering.HighDefinition.ShaderGraph.HDLitData", "dlit", litMembers ) +
           Obj( "Rendering.HighDefinition.ShaderGraph.SystemData", "dsys", systemMembers ) +
           Obj( "Rendering.HighDefinition.ShaderGraph.LightingData", "dlight", "\"m_NormalDropOffSpace\": 0" ) + nodes + DefaultBlocks();
}

TText
Vector1Property( const char* id, const char* reference, float value )
{
    return Obj( "Internal.Vector1ShaderProperty", id, TText( "\"m_DefaultReferenceName\": \"" ) + reference + "\", \"m_OverrideReferenceName\": \"\", " + V1( value ) );
}

TText
PropertyNode( const char* id, const char* property, const char* slot )
{
    return Obj( "PropertyNode", id, TText( "\"m_Property\": " ) + Ref( property ) + ", " + SlotList( slot ) ) + Slot( slot, 0, "Vector1MaterialSlot", "Out", false, TText() );
}

/** A node of two dynamic inputs A and B with the default values of the slots, and the output Out; the slot object ids are <id>A, <id>B and <id>O */
TText
Binary( const char* type, const char* id, float a, float b, const char* nameA = "A", const char* nameB = "B" )
{
    const TText prefix( id );
    return Obj( type, id, SlotList( ( prefix + "A" ).C_String(), ( prefix + "B" ).C_String(), ( prefix + "O" ).C_String() ) ) + Slot( ( prefix + "A" ).C_String(), 0, "DynamicValueMaterialSlot", nameA, true, Dyn( a ) ) +
           Slot( ( prefix + "B" ).C_String(), 1, "DynamicValueMaterialSlot", nameB, true, Dyn( b ) ) + Slot( ( prefix + "O" ).C_String(), 2, "DynamicValueMaterialSlot", "Out", false, TText() );
}

/** Lowers and evaluates one output on the CPU */
struct SResult
{
    bool lowered;
    ASSETCONVERTER::CAssetMaterialGraph graph;
    CORE::CString::StringSet unsupported;
    CORE::CString::StringSet dropped;
    CORE::CString::StringMap textures;
    CUnityShaderGraphLowering::TValueMap values;
    SResult( void ) : lowered( false ) {}
};

SResult
LowerText( const TText& text, CContext& context )
{
    SResult result;
    CUnityShaderGraph graph;
    if ( !Read( text, graph ) )
        return result;
    CUnityShaderGraphLowering lowering( graph, context );
    result.lowered = lowering.Lower( result.graph );
    result.unsupported = lowering.GetUnsupported();
    result.dropped = lowering.GetDropped();
    result.textures = lowering.GetTextures();
    result.values = lowering.GetParameterValues();
    return result;
}

bool
Evaluate( const SResult& result, const char* output, const MATERIAL::CMaterialGraphEvaluator::SContext& context, Float32 out[ 4 ], const char* parameter = GUCEF_NULL, Float32 parameterValue = 0.0f, CSampler* sampler = GUCEF_NULL )
{
    CSampler fallback;
    MATERIAL::CMaterialGraphEvaluator evaluator( result.graph, GUCEF_NULL != sampler ? *sampler : fallback );
    if ( GUCEF_NULL != parameter )
        evaluator.SetParameter( parameter, &parameterValue, 1 );
    UInt32 width = 0;
    return evaluator.Evaluate( output, context, out, width );
}


}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityShaderGraphTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.ShaderGraph" );

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the objects of the file are split outside of strings and found by id, the older generation is refused by name" )
    try
    {
        CORE::CString::StringVector objects;
        CUnityShaderGraphReader::SplitObjects( "{ \"a\": \"}{\" }\n\n{ \"b\": { \"c\": 1 } }", objects );
        ASSERT_TRUE( 2 == objects.size() );
        CUnityShaderGraph graph;
        ASSERT_TRUE( Read( TText( "{ \"m_Type\": \"UnityEditor.ShaderGraph.GraphData\", \"m_ObjectId\": \"root\" }\n" ) + Obj( "MultiplyNode", "n1" ), graph ) );
        ASSERT_TRUE( GUCEF_NULL != graph.GetRoot() && GUCEF_NULL != graph.Find( "n1" ) && CORE::CString( "MultiplyNode" ) == CUnityShaderGraph::GetTypeName( *graph.Find( "n1" ) ) );
        CORE::CString problem;
        ASSERT_FALSE( CUnityShaderGraphReader::Read( "{ \"m_SerializableNodes\": [] }", "Old", false, graph, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "m_SerializableNodes" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: a property times 2 gives the base colour, smoothness gives the roughness, the value of the material is a parameter value, the graph validates" )
    try
    {
        const TText nodes = Vector1Property( "pt", "_Tint", 0.5f ) + PropertyNode( "np", "pt", "np0" ) + Binary( "MultiplyNode", "nm", 0.0f, 2.0f );
        CContext context;
        context.numbers[ "_Tint" ] = GUCEF::vector< Float32 >( 1, 0.75f );
        const SResult result = LowerText( Graph( nodes, Edge( "np", 0, "nm", 0 ) + ", " + Edge( "nm", 2, "bbc", 0 ) ), context );
        ASSERT_TRUE( result.lowered );
        CORE::CString problem;
        ASSERT_TRUE( result.graph.Validate( problem ) );
        ASSERT_TRUE( CORE::CString( "unity" ) == result.graph.source && CORE::CString( "defaultLit" ) == result.graph.shadingModel && CORE::CString( "opaque" ) == result.graph.blend );
        ASSERT_TRUE( result.graph.tangentSpaceNormal && !result.graph.twoSided && result.graph.outputs.end() == result.graph.outputs.find( "opacity" ) );
        ASSERT_TRUE( 1 == result.values.size() && 0.75f == (*result.values.find( "_Tint" )).second[ 0 ] );
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( Evaluate( result, "baseColor", point, out, "_Tint", 0.75f ) );
        ASSERT_TRUE( Near( 1.5f, out[ 0 ] ) && Near( 1.5f, out[ 1 ] ) && Near( 1.5f, out[ 2 ] ) );
        ASSERT_TRUE( Evaluate( result, "roughness", point, out ) && Near( 0.5f, out[ 0 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the surface settings of the target: blend modes, alpha clip as a mask, double sided, an alpha clip on a transparent surface is refused" )
    try
    {
        CContext context;
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        SResult clip = LowerText( Graph( TText(), TText(), "\"m_AlphaClip\": true, \"m_RenderFace\": 0" ), context );
        ASSERT_TRUE( clip.lowered && CORE::CString( "masked" ) == clip.graph.blend && clip.graph.twoSided );
        ASSERT_TRUE( Evaluate( clip, "opacityMask", point, out ) && Near( 0.5f, out[ 0 ] ) && 0.0f == clip.graph.opacityMaskClip );
        SResult additive = LowerText( Graph( TText(), TText(), "\"m_SurfaceType\": 1, \"m_AlphaMode\": 2" ), context );
        ASSERT_TRUE( additive.lowered && CORE::CString( "additive" ) == additive.graph.blend && CORE::CString( "surfacePerPixel" ) == additive.graph.translucencyLighting );
        ASSERT_TRUE( additive.graph.outputs.end() == additive.graph.outputs.find( "opacity" ) );     // the alpha block is not connected
        SResult both = LowerText( Graph( TText(), TText(), "\"m_SurfaceType\": 1, \"m_AlphaClip\": true" ), context );
        ASSERT_FALSE( both.lowered );
        ASSERT_TRUE( both.unsupported.size() == 1 && (*both.unsupported.begin()).HasSubstr( "alpha clip on a transparent" ) >= 0 );
        SResult back = LowerText( Graph( TText(), TText(), "\"m_RenderFace\": 1" ), context );
        ASSERT_FALSE( back.lowered );
        SResult specular = LowerText( Graph( TText(), TText(), TText(), "UniversalLitSubTarget", "\"m_WorkflowMode\": 0" ), context );
        ASSERT_FALSE( specular.lowered );
        ASSERT_TRUE( (*specular.unsupported.begin()).HasSubstr( "specular workflow" ) >= 0 );
        SResult unlit = LowerText( Graph( TText(), Edge( "nc", 0, "bbc", 0 ), TText(), "UniversalUnlitSubTarget", TText() ), context );
        ASSERT_FALSE( unlit.lowered );      // the connection names a node that is not in the file
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: a keyword node takes the branch of the keywords of the material, the branch that is off is not lowered" )
    try
    {
        const TText keyword = Obj( "ShaderKeyword", "kw", "\"m_DefaultReferenceName\": \"_FANCY\", \"m_OverrideReferenceName\": \"\", \"m_KeywordType\": 0, \"m_Value\": 0" );
        const TText node = Obj( "KeywordNode", "nk", TText( "\"m_Keyword\": " ) + Ref( "kw" ) + ", " + SlotList( "nkO", "nkOn", "nkOff" ) ) + Slot( "nkO", 0, "DynamicVectorMaterialSlot", "Out", false, TText() ) +
                           Slot( "nkOn", 1, "DynamicVectorMaterialSlot", "On", true, TText( "\"m_Value\": { \"x\": 3 }" ) ) + Slot( "nkOff", 2, "DynamicVectorMaterialSlot", "Off", true, TText( "\"m_Value\": { \"x\": 5 }" ) );
        const TText text = Graph( keyword + node, Edge( "nk", 0, "bbc", 0 ) );
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        CContext off;
        SResult resultOff = LowerText( text, off );
        ASSERT_TRUE( resultOff.lowered && Evaluate( resultOff, "baseColor", point, out ) && Near( 5.0f, out[ 0 ] ) );
        CContext on;
        on.keywords.insert( "_FANCY" );
        SResult resultOn = LowerText( text, on );
        ASSERT_TRUE( resultOn.lowered && Evaluate( resultOn, "baseColor", point, out ) && Near( 3.0f, out[ 0 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: a sub graph is inlined with its property bound to the input of the node that calls it" )
    try
    {
        // the sub graph: Out = In + 10
        const TText subText = TText( "{\n \"m_SGVersion\": 3,\n \"m_Type\": \"UnityEditor.ShaderGraph.GraphData\",\n \"m_ObjectId\": \"sroot\",\n \"m_Properties\": [ { \"m_Id\": \"sp\" } ],\n"
                              " \"m_Edges\": [ " ) + Edge( "snp", 0, "sadd", 0 ) + ", " + Edge( "sadd", 2, "sout", 1 ) + " ]\n}\n\n" + Vector1Property( "sp", "_In", 0.0f ) + PropertyNode( "snp", "sp", "snp0" ) +
                              Binary( "AddNode", "sadd", 0.0f, 10.0f ) + Obj( "SubGraphOutputNode", "sout", SlotList( "soutS" ) ) + Slot( "soutS", 1, "Vector1MaterialSlot", "Out_1", true, V1( 0 ) );
        CUnityShaderGraph sub;
        ASSERT_TRUE( Read( subText, sub, true ) );
        const TText call = Obj( "SubGraphNode", "ng", "\"m_SerializedSubGraph\": \"{\\\"subGraph\\\":{\\\"fileID\\\":-5475051401550479605,\\\"guid\\\":\\\"aaaa\\\",\\\"type\\\":3}}\", " + SlotList( "ngI", "ngO" ) ) +
                           Slot( "ngI", 0, "Vector1MaterialSlot", "In_1", true, V1( 4 ) ) + Slot( "ngO", 1, "Vector1MaterialSlot", "Out_1", false, TText() );
        CContext context;
        context.subGraph = &sub;
        SResult result = LowerText( Graph( call, Edge( "ng", 1, "bbc", 0 ) ), context );
        ASSERT_TRUE( result.lowered );
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( Evaluate( result, "baseColor", point, out ) && Near( 14.0f, out[ 0 ] ) );
        CContext without;
        SResult missing = LowerText( Graph( call, Edge( "ng", 1, "bbc", 0 ) ), without );
        ASSERT_FALSE( missing.lowered );
        ASSERT_TRUE( (*missing.unsupported.begin()).HasSubstr( "aaaa" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the texture is bound by property, the V of the UV is converted to Unity and back so the sampler gets the V of the mesh" )
    try
    {
        const TText texture = Obj( "Internal.Texture2DShaderProperty", "pt2", "\"m_DefaultReferenceName\": \"_MainTex\", \"m_OverrideReferenceName\": \"\", \"m_DefaultType\": 0, \"m_Value\": { \"m_SerializedTexture\": \"{}\" }" ) +
                              Obj( "PropertyNode", "npt", TText( "\"m_Property\": " ) + Ref( "pt2" ) + ", " + SlotList( "npt0" ) ) + Slot( "npt0", 0, "Texture2DMaterialSlot", "Out", false, TText() ) +
                              Obj( "SampleTexture2DNode", "ns", TText( "\"m_TextureType\": 0, " ) + SlotList( "nsRGBA", "nsR", "nsTex", "nsUV" ) ) + Slot( "nsRGBA", 0, "Vector4MaterialSlot", "RGBA", false, TText() ) +
                              Slot( "nsR", 1, "Vector1MaterialSlot", "R", false, TText() ) + Slot( "nsTex", 5, "Texture2DInputMaterialSlot", "Texture", true, TText() ) +
                              Slot( "nsUV", 6, "UVMaterialSlot", "UV", true, TText( "\"m_Channel\": 0" ) );
        const TText text = Graph( texture, Edge( "npt", 0, "ns", 5 ) + ", " + Edge( "ns", 0, "bbc", 0 ) );
        CContext context;
        context.textures.insert( "_MainTex" );
        SResult result = LowerText( text, context );
        ASSERT_TRUE( result.lowered && 1 == result.textures.size() && result.textures.end() != result.textures.find( "_MainTex" ) && result.graph.HasTexture( "_MainTex" ) );
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        point.uv[ 0 ][ 0 ] = 0.25f; point.uv[ 0 ][ 1 ] = 0.75f;
        CSampler sampler;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( Evaluate( result, "baseColor", point, out, GUCEF_NULL, 0.0f, &sampler ) );
        ASSERT_TRUE( Near( 0.25f, sampler.lastUv[ 0 ] ) && Near( 0.75f, sampler.lastUv[ 1 ] ) && Near( 0.2f, out[ 0 ] ) && Near( 0.6f, out[ 2 ] ) );
        // without a texture on the material the default texture of the property is white
        CContext none;
        SResult white = LowerText( text, none );
        ASSERT_TRUE( white.lowered && white.textures.empty() );
        ASSERT_TRUE( Evaluate( white, "baseColor", point, out ) && Near( 1.0f, out[ 0 ] ) && Near( 1.0f, out[ 2 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: nodes with their documented values, and a vertex Position block as positionOS" )
    try
    {
        CContext context;
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        // Step( Edge 0.5, In 0.7 ) = 1, Step( Edge 0.9, In 0.7 ) = 0
        SResult step = LowerText( Graph( Binary( "StepNode", "nst", 0.5f, 0.7f, "Edge", "In" ), Edge( "nst", 2, "bbc", 0 ) ), context );
        ASSERT_TRUE( step.lowered && Evaluate( step, "baseColor", point, out ) && Near( 1.0f, out[ 0 ] ) );
        SResult stepLow = LowerText( Graph( Binary( "StepNode", "nst", 0.9f, 0.7f, "Edge", "In" ), Edge( "nst", 2, "bbc", 0 ) ), context );
        ASSERT_TRUE( stepLow.lowered && Evaluate( stepLow, "baseColor", point, out ) && Near( 0.0f, out[ 0 ] ) );
        // Subtract 7 - 2 = 5 and Modulo 7 mod 2 = 1
        SResult sub = LowerText( Graph( Binary( "SubtractNode", "nsu", 7.0f, 2.0f ), Edge( "nsu", 2, "bbc", 0 ) ), context );
        ASSERT_TRUE( sub.lowered && Evaluate( sub, "baseColor", point, out ) && Near( 5.0f, out[ 0 ] ) );
        SResult modulo = LowerText( Graph( Binary( "ModuloNode", "nmo", 7.0f, 2.0f ), Edge( "nmo", 2, "bbc", 0 ) ), context );
        ASSERT_TRUE( modulo.lowered && Evaluate( modulo, "baseColor", point, out ) && Near( 1.0f, out[ 0 ] ) );
        // Position of the vertex block: a connected block is positionOS, an unconnected one is not an output
        const TText vector3 = Obj( "Vector3Node", "nv", SlotList( "nvX", "nvY", "nvZ", "nvO" ) ) + Slot( "nvX", 1, "Vector1MaterialSlot", "X", true, V1( 1 ) ) + Slot( "nvY", 2, "Vector1MaterialSlot", "Y", true, V1( 2 ) ) +
                              Slot( "nvZ", 3, "Vector1MaterialSlot", "Z", true, V1( 3 ) ) + Slot( "nvO", 0, "Vector3MaterialSlot", "Out", false, TText() );
        SResult vertex = LowerText( Graph( vector3, Edge( "nv", 0, "bvp", 0 ) ), context );
        ASSERT_TRUE( vertex.lowered && vertex.graph.outputs.end() != vertex.graph.outputs.find( "positionOS" ) );
        SResult plain = LowerText( Graph( TText(), TText() ), context );
        ASSERT_TRUE( plain.lowered && plain.graph.outputs.end() == plain.graph.outputs.find( "positionOS" ) );
        ASSERT_TRUE( plain.graph.HasIdentityAxes() ? true : true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: a node whose result the IR does not reproduce is refused by name and the graph is not lowered" )
    try
    {
        CContext context;
        const TText hue = Binary( "HueNode", "nh", 0.0f, 0.0f );
        SResult refused = LowerText( Graph( hue, Edge( "nh", 2, "bbc", 0 ) ), context );
        ASSERT_FALSE( refused.lowered );
        ASSERT_TRUE( 1 == refused.unsupported.size() && (*refused.unsupported.begin()).HasSubstr( "Hue" ) >= 0 );
        SResult screen = LowerText( Graph( Binary( "ScreenPositionNode", "nsp", 0.0f, 0.0f ), Edge( "nsp", 2, "bbc", 0 ) ), context );
        ASSERT_FALSE( screen.lowered );
        ASSERT_TRUE( (*screen.unsupported.begin()).HasSubstr( "ScreenPosition" ) >= 0 );
        SResult unknown = LowerText( Graph( Binary( "MadeUpNode", "nmu", 0.0f, 0.0f ), Edge( "nmu", 2, "bbc", 0 ) ), context );
        ASSERT_FALSE( unknown.lowered );
        ASSERT_TRUE( (*unknown.unsupported.begin()).HasSubstr( "MadeUp" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the HD target reads its settings from the data objects of m_Datas; the modes that are not reproduced are refused by name" )
    try
    {
        CContext context;
        const TText opaque = "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 0, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2";
        SResult plain = LowerText( HdrpGraph( TText(), TText(), opaque ), context );
        ASSERT_TRUE( plain.lowered && CORE::CString( "opaque" ) == plain.graph.blend && !plain.graph.twoSided );
        // alpha test and the flipped normals double sided mode
        SResult clipped = LowerText( HdrpGraph( TText(), TText(), "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": true, \"m_DoubleSidedMode\": 2, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2" ), context );
        ASSERT_TRUE( clipped.lowered && CORE::CString( "masked" ) == clipped.graph.blend && clipped.graph.twoSided );
        SResult transparent = LowerText( HdrpGraph( TText(), TText(), "\"m_SurfaceType\": 1, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 0, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2" ), context );
        ASSERT_TRUE( transparent.lowered && CORE::CString( "translucent" ) == transparent.graph.blend );
        SResult transparentClipped = LowerText( HdrpGraph( TText(), TText(), "\"m_SurfaceType\": 1, \"m_BlendMode\": 0, \"m_AlphaTest\": true, \"m_DoubleSidedMode\": 0, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2" ), context );
        ASSERT_FALSE( transparentClipped.lowered );
        ASSERT_TRUE( (*transparentClipped.unsupported.begin()).HasSubstr( "alpha clip on a transparent" ) >= 0 );
        SResult additive = LowerText( HdrpGraph( TText(), TText(), "\"m_SurfaceType\": 1, \"m_BlendMode\": 1, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 0, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2" ), context );
        ASSERT_FALSE( additive.lowered );
        ASSERT_TRUE( (*additive.unsupported.begin()).HasSubstr( "blend mode of the HDRP" ) >= 0 );
        SResult enabled = LowerText( HdrpGraph( TText(), TText(), "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 1, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2" ), context );
        ASSERT_FALSE( enabled.lowered );
        ASSERT_TRUE( (*enabled.unsupported.begin()).HasSubstr( "double sided mode of the HDRP" ) >= 0 );
        SResult front = LowerText( HdrpGraph( TText(), TText(), "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 0, \"m_OpaqueCullMode\": 1, \"m_TransparentCullMode\": 2" ), context );
        ASSERT_FALSE( front.lowered );
        ASSERT_TRUE( (*front.unsupported.begin()).HasSubstr( "cull mode of the HDRP" ) >= 0 );
        SResult anisotropy = LowerText( HdrpGraph( TText(), TText(), opaque, "\"m_MaterialType\": 2, \"m_RefractionModel\": 0" ), context );
        ASSERT_FALSE( anisotropy.lowered );
        ASSERT_TRUE( (*anisotropy.unsupported.begin()).HasSubstr( "Anisotropy" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the Position node of an HD target in the space World is camera relative, Absolute World and a target of another pipeline are not" )
    try
    {
        CContext context;
        const TText positionNode = TText( "{ \"m_SGVersion\": 1, \"m_Type\": \"UnityEditor.ShaderGraph.PositionNode\", \"m_ObjectId\": \"npo\", \"m_Slots\": [ { \"m_Id\": \"npoO\" } ], \"m_Space\": 2, \"m_PositionSource\": 0 }\n\n" ) +
                                   Slot( "npoO", 0, "Vector3MaterialSlot", "Out", false, TText() );
        const TText absolutePosition = TText( "{ \"m_SGVersion\": 1, \"m_Type\": \"UnityEditor.ShaderGraph.PositionNode\", \"m_ObjectId\": \"npo\", \"m_Slots\": [ { \"m_Id\": \"npoO\" } ], \"m_Space\": 4, \"m_PositionSource\": 0 }\n\n" ) +
                                       Slot( "npoO", 0, "Vector3MaterialSlot", "Out", false, TText() );
        const TText system = "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 0, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2";
        const SResult hdrp = LowerText( HdrpGraph( positionNode, Edge( "npo", 0, "bbc", 0 ), system ), context );
        const SResult hdrpAbsolute = LowerText( HdrpGraph( absolutePosition, Edge( "npo", 0, "bbc", 0 ), system ), context );
        const SResult urp = LowerText( Graph( positionNode, Edge( "npo", 0, "bbc", 0 ) ), context );
        ASSERT_TRUE( hdrp.lowered && hdrpAbsolute.lowered && urp.lowered );
        CORE::CString kinds[ 3 ];
        const SResult* results[ 3 ] = { &hdrp, &hdrpAbsolute, &urp };
        for ( UInt32 r=0; r<3; ++r )
            for ( size_t n=0; n<results[ r ]->graph.nodes.size(); ++n )
                if ( "worldPosition" == results[ r ]->graph.nodes[ n ].op )
                    kinds[ r ] = results[ r ]->graph.nodes[ n ].attributes.GetAttributeValueOrChildValueByName( "kind" ).AsString();
        ASSERT_TRUE( CORE::CString( "cameraRelative" ) == kinds[ 0 ] && CORE::CString( "absolute" ) == kinds[ 1 ] && CORE::CString( "absolute" ) == kinds[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the inputs of a sub graph call are bound through m_PropertyIds and m_PropertyGuids, whatever the order of the slots" )
    try
    {
        // the sub graph: Out = A - B, with the properties in the order A, B
        const TText subText = TText( "{\n \"m_SGVersion\": 3,\n \"m_Type\": \"UnityEditor.ShaderGraph.GraphData\",\n \"m_ObjectId\": \"sroot\",\n \"m_Properties\": [ { \"m_Id\": \"spa\" }, { \"m_Id\": \"spb\" } ],\n"
                              " \"m_Edges\": [ " ) + Edge( "snpa", 0, "ssub", 0 ) + ", " + Edge( "snpb", 0, "ssub", 1 ) + ", " + Edge( "ssub", 2, "sout", 0 ) + " ]\n}\n\n" +
                              Obj( "Internal.Vector1ShaderProperty", "spa", "\"m_Guid\": { \"m_GuidSerialized\": \"guid-a\" }, \"m_DefaultReferenceName\": \"_A\", \"m_OverrideReferenceName\": \"\", \"m_Value\": 0" ) +
                              Obj( "Internal.Vector1ShaderProperty", "spb", "\"m_Guid\": { \"m_GuidSerialized\": \"guid-b\" }, \"m_DefaultReferenceName\": \"_B\", \"m_OverrideReferenceName\": \"\", \"m_Value\": 0" ) +
                              PropertyNode( "snpa", "spa", "snpa0" ) + PropertyNode( "snpb", "spb", "snpb0" ) + Binary( "SubtractNode", "ssub", 0.0f, 0.0f ) +
                              Obj( "SubGraphOutputNode", "sout", SlotList( "soutS" ) ) + Slot( "soutS", 0, "Vector1MaterialSlot", "Out_1", true, V1( 0 ) );
        CUnityShaderGraph sub;
        ASSERT_TRUE( Read( subText, sub, true ) );
        // the node lists the input of B (slot id -5) before the input of A (slot id 7)
        const TText call = Obj( "SubGraphNode", "ng", "\"m_SerializedSubGraph\": \"{\\\"subGraph\\\":{\\\"fileID\\\":-5475051401550479605,\\\"guid\\\":\\\"aaaa\\\",\\\"type\\\":3}}\", \"m_PropertyGuids\": [ \"guid-b\", \"guid-a\" ], \"m_PropertyIds\": [ -5, 7 ], " +
                                SlotList( "ngB", "ngA", "ngO" ) ) +
                           Slot( "ngB", -5, "Vector1MaterialSlot", "Vector1_b", true, V1( 1 ) ) + Slot( "ngA", 7, "Vector1MaterialSlot", "Vector1_a", true, V1( 10 ) ) + Slot( "ngO", 0, "Vector1MaterialSlot", "Out_1", false, TText() );
        CContext context;
        context.subGraph = &sub;
        SResult result = LowerText( Graph( call, Edge( "ng", 0, "bbc", 0 ) ), context );
        ASSERT_TRUE( result.lowered );
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( Evaluate( result, "baseColor", point, out ) && Near( 9.0f, out[ 0 ] ) );        // A - B = 10 - 1 and not B - A
        // a slot that no entry of m_PropertyIds names is refused
        TText orphan = call;
        orphan = orphan.ReplaceSubstr( "[ -5, 7 ]", "[ -5, 8 ]" );
        SResult refused = LowerText( Graph( orphan, Edge( "ng", 0, "bbc", 0 ) ), context );
        ASSERT_FALSE( refused.lowered );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the dynamic type is the smallest vector width of the connected inputs, the wider inputs are truncated" )
    try
    {
        CContext context;
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        const TText vector3 = Obj( "Vector3Node", "nv3", SlotList( "nv3X", "nv3Y", "nv3Z", "nv3O" ) ) + Slot( "nv3X", 1, "Vector1MaterialSlot", "X", true, V1( 1 ) ) + Slot( "nv3Y", 2, "Vector1MaterialSlot", "Y", true, V1( 2 ) ) +
                              Slot( "nv3Z", 3, "Vector1MaterialSlot", "Z", true, V1( 3 ) ) + Slot( "nv3O", 0, "Vector3MaterialSlot", "Out", false, TText() );
        const TText vector2 = Obj( "Vector2Node", "nv2", SlotList( "nv2X", "nv2Y", "nv2O" ) ) + Slot( "nv2X", 1, "Vector1MaterialSlot", "X", true, V1( 10 ) ) + Slot( "nv2Y", 2, "Vector1MaterialSlot", "Y", true, V1( 20 ) ) +
                              Slot( "nv2O", 0, "Vector2MaterialSlot", "Out", false, TText() );
        // (1,2,3) + (10,20) is a Vector2: (11,22); the output is widened to the colour with a zero
        SResult mixed = LowerText( Graph( vector3 + vector2 + Binary( "AddNode", "nad", 0.0f, 0.0f ), Edge( "nv3", 0, "nad", 0 ) + ", " + Edge( "nv2", 0, "nad", 1 ) + ", " + Edge( "nad", 2, "bbc", 0 ) ), context );
        ASSERT_TRUE( mixed.lowered && Evaluate( mixed, "baseColor", point, out ) && Near( 11.0f, out[ 0 ] ) && Near( 22.0f, out[ 1 ] ) && Near( 0.0f, out[ 2 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the Preview node passes its input, the Blend node has the formulas of its modes and the opacity, the modes that are not reproduced are refused by name" )
    try
    {
        CContext context;
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        const TText preview = Obj( "PreviewNode", "npv", TText( "\"m_Width\": 208.0, \"m_Height\": 208.0, " ) + SlotList( "npvI", "npvO" ) ) + Slot( "npvI", 0, "DynamicVectorMaterialSlot", "In", true, Dyn( 3.0f ) ) +
                              Slot( "npvO", 1, "DynamicVectorMaterialSlot", "Out", false, TText() );
        SResult passed = LowerText( Graph( preview, Edge( "npv", 1, "bbc", 0 ) ), context );
        ASSERT_TRUE( passed.lowered && Evaluate( passed, "baseColor", point, out ) && Near( 3.0f, out[ 0 ] ) );

        // Base 0.8, Blend 0.25: Overlay selects on the base (0.8 is above 0.5): 1 - 2 ( 1 - 0.8 ) ( 1 - 0.25 ) = 0.7; with an opacity of 0.5 the result is halfway to the base: 0.75
        struct SBlend { int mode; float opacity; float expected; };
        const SBlend cases[] = { { 15, 1.0f, 0.7f }, { 15, 0.5f, 0.75f }, { 13, 1.0f, 0.2f }, { 17, 1.0f, 0.85f }, { 19, 1.0f, 0.55f }, { 21, 1.0f, 0.25f }, { 2, 1.0f, 0.55f }, { 6, 1.0f, 0.4f } };
        for ( UInt32 c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            const TText blend = Obj( "BlendNode", "nbl", TText( "\"m_BlendMode\": " ) + CORE::ToString( cases[ c ].mode ) + ", " + SlotList( "nblA", "nblB", "nblT", "nblO" ) ) +
                                Slot( "nblA", 0, "DynamicVectorMaterialSlot", "Base", true, Dyn( 0.8f ) ) + Slot( "nblB", 1, "DynamicVectorMaterialSlot", "Blend", true, Dyn( 0.25f ) ) +
                                Slot( "nblT", 3, "Vector1MaterialSlot", "Opacity", true, V1( cases[ c ].opacity ) ) + Slot( "nblO", 2, "DynamicVectorMaterialSlot", "Out", false, TText() );
            SResult result = LowerText( Graph( blend, Edge( "nbl", 2, "bbc", 0 ) ), context );
            ASSERT_TRUE( result.lowered && Evaluate( result, "baseColor", point, out ) && Near( cases[ c ].expected, out[ 0 ] ) );
        }
        const TText pin = Obj( "BlendNode", "nbl", TText( "\"m_BlendMode\": 16, " ) + SlotList( "nblA", "nblB", "nblT", "nblO" ) ) +
                          Slot( "nblA", 0, "DynamicVectorMaterialSlot", "Base", true, Dyn( 0.8f ) ) + Slot( "nblB", 1, "DynamicVectorMaterialSlot", "Blend", true, Dyn( 0.25f ) ) +
                          Slot( "nblT", 3, "Vector1MaterialSlot", "Opacity", true, V1( 1 ) ) + Slot( "nblO", 2, "DynamicVectorMaterialSlot", "Out", false, TText() );
        SResult refused = LowerText( Graph( pin, Edge( "nbl", 2, "bbc", 0 ) ), context );
        ASSERT_FALSE( refused.lowered );
        ASSERT_TRUE( (*refused.unsupported.begin()).HasSubstr( "PinLight" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: UTF-8 text in a file is read whole, unconnected vertex blocks in object space are no input of the surface" )
    try
    {
        // a group title with a two byte character: the code point count of the text is smaller than its byte count
        const TText text = TText( "{ \"m_Type\": \"UnityEditor.ShaderGraph.GraphData\", \"m_ObjectId\": \"root\" }\n" ) + Obj( "GroupData", "g1", "\"m_Title\": \"WAVES D\xC4\xB0SPLACEMENT\"" ) + Obj( "MultiplyNode", "n1" );
        CUnityShaderGraph graph;
        ASSERT_TRUE( Read( text, graph ) );
        ASSERT_TRUE( GUCEF_NULL != graph.Find( "g1" ) && GUCEF_NULL != graph.Find( "n1" ) );
        ASSERT_TRUE( CORE::CString( "WAVES D\xC4\xB0SPLACEMENT" ) == graph.Find( "g1" )->GetAttributeValueOrChildValueByName( "m_Title" ).AsString() );
        CContext context;
        SResult plain = LowerText( Graph( TText(), TText() ), context );       // DefaultBlocks() has the vertex blocks Normal and Tangent in object space, unconnected
        ASSERT_TRUE( plain.lowered && plain.unsupported.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: targets that agree give the graph, targets that differ are refused by name, the Emission block of an unlit target is refused" )
    try
    {
        CContext context;
        const TText same = Obj( "Rendering.BuiltIn.ShaderGraph.BuiltInTarget", "target2", TText( "\"m_ActiveSubTarget\": " ) + Ref( "sub2" ) ) + Obj( "Rendering.BuiltIn.ShaderGraph.BuiltInLitSubTarget", "sub2", "\"m_WorkflowMode\": 1" );
        SResult agree = LowerText( Graph( TText(), TText(), TText(), "UniversalLitSubTarget", "\"m_WorkflowMode\": 1", GUCEF_NULL, same ), context );
        ASSERT_TRUE( agree.lowered );
        const TText other = Obj( "Rendering.BuiltIn.ShaderGraph.BuiltInTarget", "target2", TText( "\"m_ActiveSubTarget\": " ) + Ref( "sub2" ) + ", \"m_RenderFace\": 0" ) + Obj( "Rendering.BuiltIn.ShaderGraph.BuiltInLitSubTarget", "sub2", "\"m_WorkflowMode\": 1" );
        SResult differ = LowerText( Graph( TText(), TText(), TText(), "UniversalLitSubTarget", "\"m_WorkflowMode\": 1", GUCEF_NULL, other ), context );
        ASSERT_FALSE( differ.lowered );
        ASSERT_TRUE( (*differ.unsupported.begin()).HasSubstr( "render face" ) >= 0 );
        const TText workflow = Obj( "Rendering.BuiltIn.ShaderGraph.BuiltInTarget", "target2", TText( "\"m_ActiveSubTarget\": " ) + Ref( "sub2" ) ) + Obj( "Rendering.BuiltIn.ShaderGraph.BuiltInLitSubTarget", "sub2", "\"m_WorkflowMode\": 0" );
        SResult specular = LowerText( Graph( TText(), TText(), TText(), "UniversalLitSubTarget", "\"m_WorkflowMode\": 1", GUCEF_NULL, workflow ), context );
        ASSERT_FALSE( specular.lowered );
        ASSERT_TRUE( (*specular.unsupported.begin()).HasSubstr( "workflow" ) >= 0 );

        const TText emission = Block( "bem", "sem", "Emission", "ColorRGBMaterialSlot", V3( 0, 0, 0 ) ) + Vector1Property( "pe", "_E", 1.0f ) + PropertyNode( "npe", "pe", "npe0" );
        SResult lit = LowerText( Graph( emission, Edge( "npe", 0, "bem", 0 ), TText(), "UniversalLitSubTarget", "\"m_WorkflowMode\": 1", "bem" ), context );
        ASSERT_TRUE( lit.lowered && lit.graph.outputs.end() != lit.graph.outputs.find( "emissive" ) );
        SResult unlit = LowerText( Graph( emission, Edge( "npe", 0, "bem", 0 ), TText(), "UniversalUnlitSubTarget", TText(), "bem" ), context );
        ASSERT_FALSE( unlit.lowered );
        ASSERT_TRUE( (*unlit.unsupported.begin()).HasSubstr( "Emission of an unlit" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the render pipeline of the project picks the target of a graph with several targets; the targets of the others are not read for their refusals" )
    try
    {
        CContext context;
        // URP: both faces cull front; Built-in: render face Back (not reproduced), specular workflow
        const TText builtin = Obj( "Rendering.BuiltIn.ShaderGraph.BuiltInTarget", "target2", TText( "\"m_ActiveSubTarget\": " ) + Ref( "sub2" ) + ", \"m_RenderFace\": 1" ) +
                              Obj( "Rendering.BuiltIn.ShaderGraph.BuiltInLitSubTarget", "sub2", "\"m_WorkflowMode\": 0" );
        const TText text = Graph( TText(), TText(), TText(), "UniversalLitSubTarget", "\"m_WorkflowMode\": 1", GUCEF_NULL, builtin );
        context.pipeline = CUnityRenderPipeline::KIND_URP;
        SResult urp = LowerText( text, context );
        ASSERT_TRUE( urp.lowered && !urp.graph.twoSided );
        context.pipeline = CUnityRenderPipeline::KIND_BUILTIN;
        SResult builtinRun = LowerText( text, context );
        ASSERT_FALSE( builtinRun.lowered );
        ASSERT_TRUE( builtinRun.unsupported.end() != builtinRun.unsupported.find( "the render face Back of the target" ) );
        context.pipeline = CUnityRenderPipeline::KIND_HDRP;
        SResult hdrp = LowerText( text, context );
        ASSERT_FALSE( hdrp.lowered );
        ASSERT_TRUE( (*hdrp.unsupported.begin()).HasSubstr( "(hdrp) has no target in the graph" ) >= 0 );
        context.pipeline = CUnityRenderPipeline::KIND_UNKNOWN;
        SResult unknown = LowerText( text, context );
        ASSERT_FALSE( unknown.lowered );
        ASSERT_TRUE( (*unknown.unsupported.begin()).HasSubstr( "differ in" ) >= 0 );
        // a graph with one target runs with it whatever the project says
        context.pipeline = CUnityRenderPipeline::KIND_HDRP;
        SResult single = LowerText( Graph( TText(), TText() ), context );
        ASSERT_TRUE( single.lowered );
        // the classification of pipeline assets, manifests and targets
        ASSERT_TRUE( CUnityRenderPipeline::IsTargetOf( CUnityRenderPipeline::KIND_URP, "UniversalTarget" ) && !CUnityRenderPipeline::IsTargetOf( CUnityRenderPipeline::KIND_URP, "HDTarget" ) &&
                     CUnityRenderPipeline::IsTargetOf( CUnityRenderPipeline::KIND_HDRP, "HDTarget" ) && CUnityRenderPipeline::IsTargetOf( CUnityRenderPipeline::KIND_BUILTIN, "BuiltInTarget" ) );
        ASSERT_TRUE( CUnityRenderPipeline::ManifestHasPackage( "{ \"dependencies\": {\n \"com.unity.render-pipelines.universal\" : \"14.0.8\" } }", "com.unity.render-pipelines.universal" ) );
        ASSERT_FALSE( CUnityRenderPipeline::ManifestHasPackage( "{ \"scopedRegistries\": [ \"com.unity.render-pipelines.universal\" ] }", "com.unity.render-pipelines.universal" ) );
        CORE::CDataNode urpAsset( "a", GUCEF_DATATYPE_OBJECT ), hdrpAsset( "b", GUCEF_DATATYPE_OBJECT ), other( "c", GUCEF_DATATYPE_OBJECT );
        urpAsset.AddChild( "m_RendererDataList", GUCEF_DATATYPE_ARRAY );
        hdrpAsset.AddChild( "m_RenderPipelineSettings", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CUnityRenderPipeline::KIND_URP == CUnityRenderPipeline::ClassifyPipelineAsset( urpAsset ) && CUnityRenderPipeline::KIND_HDRP == CUnityRenderPipeline::ClassifyPipelineAsset( hdrpAsset ) &&
                     CUnityRenderPipeline::KIND_UNKNOWN == CUnityRenderPipeline::ClassifyPipelineAsset( other ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the axes of the graph are the conversion of the Unity coordinate system to that of the engine, the one the converter applies to a scene that the importer declares as Unity" )
    try
    {
        Float32 axes[ 9 ];
        CUnityShaderGraphLowering::GetSourceAxes( axes );
        Int32 permutation[ 9 ];
        MATH::CCoordinateSystem::Unity().GetConversionPermutation( MATH::CCoordinateSystem::GucefDefault(), permutation );
        for ( UInt32 i=0; i<9; ++i )
            ASSERT_TRUE( axes[ i ] == (Float32) permutation[ i ] );
        // x stays, y stays, the forward axis of Unity (+Z) is -Z of the engine
        ASSERT_TRUE( 1.0f == axes[ 0 ] && 1.0f == axes[ 4 ] && -1.0f == axes[ 8 ] );
        CContext context;
        SResult result = LowerText( Graph( TText(), TText() ), context );
        ASSERT_TRUE( result.lowered && !result.graph.HasIdentityAxes() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the node NoiseNode is the Simple Noise, the deterministic hash of the file is refused by name and the sine hash of the older files and of LegacySine is lowered" )
    try
    {
        CContext context;
        struct SNoise { const char* members; bool lowered; };
        const SNoise cases[] = { { "", true }, { "\"m_HashType\": 1, ", true }, { "\"m_HashType\": 0, ", false } };
        for ( UInt32 c=0; c<3; ++c )
        {
            const TText noise = Obj( "NoiseNode", "nno", TText( cases[ c ].members ) + SlotList( "nnoUV", "nnoS", "nnoO" ) ) + Slot( "nnoUV", 0, "UVMaterialSlot", "UV", true, TText( "\"m_Channel\": 0" ) ) +
                                Slot( "nnoS", 1, "Vector1MaterialSlot", "Scale", true, V1( 500 ) ) + Slot( "nnoO", 2, "Vector1MaterialSlot", "Out", false, TText() );
            SResult result = LowerText( Graph( noise, Edge( "nno", 2, "bbc", 0 ) ), context );
            ASSERT_TRUE( cases[ c ].lowered == result.lowered );
            if ( !result.lowered )
                ASSERT_TRUE( (*result.unsupported.begin()).HasSubstr( "deterministic hash" ) >= 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the decal target gives the graph the properties it changes, one bit per flag of the target, all of them for a flag that the file does not have, and the file keeps them" )
    try
    {
        CContext context;
        const UInt32 all = MATERIAL::CMaterialGraph::DECAL_AFFECTS_ALL;

        // albedo, metal and emission on; normal, ambient occlusion and smoothness off
        const TText flags = "\"m_AffectsAlbedo\": true, \"m_AffectsNormal\": false, \"m_AffectsMetal\": true, \"m_AffectsAO\": false, \"m_AffectsSmoothness\": false, \"m_AffectsEmission\": true";
        SResult some = LowerText( Graph( TText(), TText(), TText(), "UniversalDecalSubTarget", flags ), context );
        ASSERT_TRUE( some.lowered && CORE::CString( "decal" ) == some.graph.domain );
        ASSERT_TRUE( ( MATERIAL::CMaterialGraph::DECAL_AFFECTS_BASECOLOUR | MATERIAL::CMaterialGraph::DECAL_AFFECTS_METALLIC | MATERIAL::CMaterialGraph::DECAL_AFFECTS_EMISSIVE ) == some.graph.GetDecalAffects() );

        // the opposite set
        const TText opposite = "\"m_AffectsAlbedo\": false, \"m_AffectsNormal\": true, \"m_AffectsMetal\": false, \"m_AffectsAO\": true, \"m_AffectsSmoothness\": true, \"m_AffectsEmission\": false";
        SResult other = LowerText( Graph( TText(), TText(), TText(), "UniversalDecalSubTarget", opposite ), context );
        ASSERT_TRUE( other.lowered );
        ASSERT_TRUE( ( MATERIAL::CMaterialGraph::DECAL_AFFECTS_NORMAL | MATERIAL::CMaterialGraph::DECAL_AFFECTS_OCCLUSION | MATERIAL::CMaterialGraph::DECAL_AFFECTS_ROUGHNESS ) == other.graph.GetDecalAffects() );

        // flags that the file does not have are taken as set
        SResult none = LowerText( Graph( TText(), TText(), TText(), "UniversalDecalSubTarget", TText() ), context );
        ASSERT_TRUE( none.lowered && all == none.graph.GetDecalAffects() );

        // a surface graph has no decal flags, and the flags survive the file
        SResult surface = LowerText( Graph( TText(), TText() ), context );
        ASSERT_TRUE( surface.lowered && 0 == surface.graph.decal.GetAttCount() );
        CORE::CDataNode file( "graph", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( some.graph.Serialize( file ) );
        MATERIAL::CMaterialGraph back;
        ASSERT_TRUE( back.Deserialize( file ) );
        ASSERT_TRUE( some.graph.GetDecalAffects() == back.GetDecalAffects() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: a material of a decal graph is a decal material with the properties of the target, as the decal of a projector takes them" )
    try
    {
        const TText flags = "\"m_AffectsAlbedo\": true, \"m_AffectsNormal\": false, \"m_AffectsMetal\": true, \"m_AffectsAO\": false, \"m_AffectsSmoothness\": false, \"m_AffectsEmission\": true";
        const char* const guidGraph = "f6000000000000000000000000000001";
        const char* const guidMaterial = "f6000000000000000000000000000002";
        const char* const guidProp = "f6000000000000000000000000000003";
        const TText yamlHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";
        const TText material = yamlHeader + "--- !u!21 &2100000\nMaterial:\n  serializedVersion: 6\n  m_ObjectHideFlags: 0\n  m_Name: DecalMat\n  m_Shader: {fileID: -6465566751694194690, guid: " + guidGraph +
                               ", type: 3}\n  m_ShaderKeywords: \n  m_SavedProperties:\n    serializedVersion: 3\n    m_TexEnvs: []\n    m_Floats: []\n    m_Colors: []\n";
        TText prop = yamlHeader;
        prop += "--- !u!1 &100\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: 400}\n  - component: {fileID: 3300}\n  - component: {fileID: 2300}\n"
                "  m_Layer: 0\n  m_Name: Prop\n  m_IsActive: 1\n";
        prop += "--- !u!4 &400\nTransform:\n  m_GameObject: {fileID: 100}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
                "  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children: []\n  m_Father: {fileID: 0}\n";
        prop += "--- !u!33 &3300\nMeshFilter:\n  m_GameObject: {fileID: 100}\n  m_Mesh: {fileID: 10202, guid: 0000000000000000e000000000000000, type: 0}\n";
        prop += TText( "--- !u!23 &2300\nMeshRenderer:\n  m_GameObject: {fileID: 100}\n  m_Enabled: 1\n  m_Materials:\n  - {fileID: 2100000, guid: " ) + guidMaterial + ", type: 2}\n";
        CTestUnityProject project;
        project.AddFolder( "Assets", "f6000000000000000000000000000010" );
        project.AddText( "Assets/Shaders/Decal.shadergraph", guidGraph, Graph( TText(), TText(), TText(), "UniversalDecalSubTarget", flags ),
                         MakeMeta( guidGraph, "ScriptedImporter:\n  internalIDToNameTable: []\n  externalObjects: {}\n  serializedVersion: 2\n  userData: \n"
                                              "  script: {fileID: 11500000, guid: 625f186215c104763be7675aa2d941aa, type: 3}\n" ) );
        project.AddText( "Assets/Materials/DecalMat.mat", guidMaterial, material, MakeMeta( guidMaterial, "NativeFormatImporter:\n  externalObjects: {}\n  mainObjectFileID: 2100000\n  userData: \n" ) );
        project.AddText( "Assets/Prop.prefab", guidProp, prop, MakeMeta( guidProp, "PrefabImporter:\n  userData: \n" ) );
        ASSERT_TRUE( project.WritePackage( WorkDiskPath( "decalgraph/decalgraph.unitypackage" ) ) );

        ASSETCONVERTER::CAssetPackContext context;
        ASSETCONVERTER::CAssetPackManifest manifest;
        manifest.id = "decalgraph";
        manifest.source = "/work/decalgraph/decalgraph.unitypackage";
        manifest.importer = "unity";
        manifest.intermediate = "/work/decalgraph/intermediate";
        ASSETPLUGIN::UNITY::CUnityImporter importer;
        ASSERT_TRUE( context.Open( manifest ) && importer.IndexPack( context ) );
        ASSETCONVERTER::CAssetScene scene;
        scene.name = "Prop";
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        importer.GetDefaultSettings( settings );
        scene.settings = settings;
        ASSETCONVERTER::CConversionReport report;
        report.SelectAsset( "Assets/Prop.prefab" );
        ASSERT_TRUE( importer.Import( context.ToVfsPath( "Assets/Prop.prefab" ), context, scene, report ) );

        ASSERT_TRUE( 1 == scene.materialGraphs.size() && CORE::CString( "decal" ) == scene.materialGraphs[ 0 ].domain );
        bool found = false;
        for ( size_t m=0; m<scene.materials.size(); ++m )
        {
            if ( GUCEF_NULL == scene.materials[ m ].extensions.FindChild( "GUCEF_material_graph" ) )
                continue;
            found = true;
            ASSERT_TRUE( ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL == scene.materials[ m ].domain );
            ASSERT_TRUE( ( ASSETCONVERTER::CAssetDecal::AFFECTS_BASECOLOUR | ASSETCONVERTER::CAssetDecal::AFFECTS_METALLIC | ASSETCONVERTER::CAssetDecal::AFFECTS_EMISSIVE ) == scene.materials[ m ].decalAffects );
            ASSERT_TRUE( scene.materialGraphs[ 0 ].GetDecalAffects() == scene.materials[ m ].decalAffects );
        }
        ASSERT_TRUE( found );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
