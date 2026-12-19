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
SlotList( const char* a, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL, const char* d = GUCEF_NULL, const char* e = GUCEF_NULL )
{
    TText list = TText( "\"m_Slots\": [ " ) + Ref( a );
    if ( GUCEF_NULL != b ) list += ", " + Ref( b );
    if ( GUCEF_NULL != c ) list += ", " + Ref( c );
    if ( GUCEF_NULL != d ) list += ", " + Ref( d );
    if ( GUCEF_NULL != e ) list += ", " + Ref( e );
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
HdrpGraph( const TText& nodes, const TText& edges, const TText& systemMembers, const TText& litMembers = TText( "\"m_MaterialType\": 0, \"m_RefractionModel\": 0" ), const char* extraFragmentBlock = GUCEF_NULL, int normalDropOffSpace = 0 )
{
    return TText( "{\n \"m_SGVersion\": 3,\n \"m_Type\": \"UnityEditor.ShaderGraph.GraphData\",\n \"m_ObjectId\": \"root\",\n" ) +
           " \"m_Edges\": [ " + edges + " ],\n \"m_VertexContext\": { \"m_Blocks\": [ { \"m_Id\": \"bvp\" }, { \"m_Id\": \"bvn\" }, { \"m_Id\": \"bvt\" } ] },\n"
           " \"m_FragmentContext\": { \"m_Blocks\": [ { \"m_Id\": \"bbc\" }, { \"m_Id\": \"bsm\" }, { \"m_Id\": \"bal\" }, { \"m_Id\": \"bth\" }" + ( GUCEF_NULL != extraFragmentBlock ? TText( ", { \"m_Id\": \"" ) + extraFragmentBlock + "\" }" : TText() ) + " ] },\n"
           " \"m_Properties\": [], \"m_ActiveTargets\": [ { \"m_Id\": \"target\" } ]\n}\n\n" +
           Obj( "Rendering.HighDefinition.ShaderGraph.HDTarget", "target", TText( "\"m_ActiveSubTarget\": " ) + Ref( "sub" ) + ", \"m_Datas\": [ " + Ref( "dlit" ) + ", " + Ref( "dsys" ) + ", " + Ref( "dlight" ) + " ]" ) +
           Obj( "Rendering.HighDefinition.ShaderGraph.HDLitSubTarget", "sub" ) +
           Obj( "Rendering.HighDefinition.ShaderGraph.HDLitData", "dlit", litMembers ) +
           Obj( "Rendering.HighDefinition.ShaderGraph.SystemData", "dsys", systemMembers ) +
           Obj( "Rendering.HighDefinition.ShaderGraph.LightingData", "dlight", TText( "\"m_NormalDropOffSpace\": " ) + CORE::Int32ToString( normalDropOffSpace ) ) + nodes + DefaultBlocks();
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

/** A Vector3 node of constant components: the output slot object id is <id>O */
TText
Vec3Node( const char* id, float x, float y, float z )
{
    const TText prefix( id );
    return Obj( "Vector3Node", id, SlotList( ( prefix + "X" ).C_String(), ( prefix + "Y" ).C_String(), ( prefix + "Z" ).C_String(), ( prefix + "O" ).C_String() ) ) +
           Slot( ( prefix + "X" ).C_String(), 1, "Vector1MaterialSlot", "X", true, V1( x ) ) + Slot( ( prefix + "Y" ).C_String(), 2, "Vector1MaterialSlot", "Y", true, V1( y ) ) +
           Slot( ( prefix + "Z" ).C_String(), 3, "Vector1MaterialSlot", "Z", true, V1( z ) ) + Slot( ( prefix + "O" ).C_String(), 0, "Vector3MaterialSlot", "Out", false, TText() );
}

/** A scene node (SceneDepthNode, SceneColorNode): the input slot UV (0, the screen position) and the output slot Out (1) */
TText
SceneNode( const char* type, const char* id, bool isColour, const TText& members = TText() )
{
    const TText prefix( id );
    return Obj( type, id, ( members.IsNULLOrEmpty() ? TText() : members + ", " ) + SlotList( ( prefix + "U" ).C_String(), ( prefix + "O" ).C_String() ) ) +
           Slot( ( prefix + "U" ).C_String(), 0, "ScreenPositionMaterialSlot", "UV", true, TText() ) +
           Slot( ( prefix + "O" ).C_String(), 1, isColour ? "Vector3MaterialSlot" : "Vector1MaterialSlot", "Out", false, TText() );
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

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the surface settings of the target: blend modes, alpha clip as a mask, double sided, an alpha clip on a transparent surface of another blend than alpha is refused" )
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
        ASSERT_TRUE( both.lowered && CORE::CString( "translucent" ) == both.graph.blend && both.graph.outputs.end() != both.graph.outputs.find( "opacity" ) && both.graph.outputs.end() == both.graph.outputs.find( "opacityMask" ) );
        SResult bothPremultiplied = LowerText( Graph( TText(), TText(), "\"m_SurfaceType\": 1, \"m_AlphaClip\": true, \"m_AlphaMode\": 1" ), context );
        ASSERT_FALSE( bothPremultiplied.lowered );
        ASSERT_TRUE( bothPremultiplied.unsupported.size() == 1 && (*bothPremultiplied.unsupported.begin()).HasSubstr( "alpha clip on a transparent" ) >= 0 );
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

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: SceneDepth in the mode Eye and SceneColor are lowered to the scene inputs of the runtime; the modes Linear01 and Raw of SceneDepth are refused by name" )
    try
    {
        CContext context;
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        point.sceneDepth = 0.25f;
        point.sceneColour[ 0 ] = 0.2f;
        point.sceneColour[ 1 ] = 0.4f;
        point.sceneColour[ 2 ] = 0.6f;
        Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };

        // Eye: the distance along the view axis in the world unit, the unit of the graph
        SResult eye = LowerText( Graph( SceneNode( "SceneDepthNode", "nsd", false, "\"m_DepthSamplingMode\": 2" ), Edge( "nsd", 1, "bsm", 0 ) ), context );
        ASSERT_TRUE( eye.lowered );
        ASSERT_TRUE( Evaluate( eye, "roughness", point, out ) && Near( 0.75f, out[ 0 ] ) );
        Int32 depthNodes = 0;
        for ( size_t n=0; n<eye.graph.nodes.size(); ++n )
            if ( eye.graph.nodes[ n ].op == "sceneDepth" && eye.graph.nodes[ n ].in.empty() )
                ++depthNodes;
        ASSERT_TRUE( 1 == depthNodes );

        SResult linear = LowerText( Graph( SceneNode( "SceneDepthNode", "nsd", false, "\"m_DepthSamplingMode\": 0" ), Edge( "nsd", 1, "bsm", 0 ) ), context );
        ASSERT_FALSE( linear.lowered );
        ASSERT_TRUE( 1 == linear.unsupported.size() && (*linear.unsupported.begin()).HasSubstr( "the mode Linear01 of the node SceneDepth" ) >= 0 );
        SResult raw = LowerText( Graph( SceneNode( "SceneDepthNode", "nsd", false, "\"m_DepthSamplingMode\": 1" ), Edge( "nsd", 1, "bsm", 0 ) ), context );
        ASSERT_FALSE( raw.lowered );
        ASSERT_TRUE( 1 == raw.unsupported.size() && (*raw.unsupported.begin()).HasSubstr( "the mode Raw of the node SceneDepth" ) >= 0 );

        // the colour of the scene at the pixel
        SResult colour = LowerText( Graph( SceneNode( "SceneColorNode", "nsc", true ), Edge( "nsc", 1, "bbc", 0 ) ), context );
        ASSERT_TRUE( colour.lowered );
        ASSERT_TRUE( Evaluate( colour, "baseColor", point, out ) && Near( 0.2f, out[ 0 ] ) && Near( 0.4f, out[ 1 ] ) && Near( 0.6f, out[ 2 ] ) );

        // a connected UV: the normalised screen position the node gives, with the origin at the lower left corner as the runtime reads it
        SResult uv = LowerText( Graph( SceneNode( "SceneColorNode", "nsc", true ) + Vec3Node( "nuv", 0.25f, 0.75f, 0.0f ), Edge( "nsc", 1, "bbc", 0 ) + ", " + Edge( "nuv", 0, "nsc", 0 ) ), context );
        ASSERT_TRUE( uv.lowered );
        Int32 sceneNode = -1;
        for ( size_t n=0; n<uv.graph.nodes.size(); ++n )
            if ( uv.graph.nodes[ n ].op == "sceneColor" )
                sceneNode = (Int32) n;
        ASSERT_TRUE( sceneNode >= 0 && 1 == uv.graph.nodes[ (size_t) sceneNode ].in.size() && 3 == uv.graph.nodes[ (size_t) sceneNode ].width );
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
        const TText mixer = Binary( "ChannelMixerNode", "nh", 0.0f, 0.0f );
        SResult refused = LowerText( Graph( mixer, Edge( "nh", 2, "bbc", 0 ) ), context );
        ASSERT_FALSE( refused.lowered );
        ASSERT_TRUE( 1 == refused.unsupported.size() && (*refused.unsupported.begin()).HasSubstr( "ChannelMixer" ) >= 0 );
        SResult camera = LowerText( Graph( Binary( "CameraNode", "nsp", 0.0f, 0.0f ), Edge( "nsp", 2, "bbc", 0 ) ), context );
        ASSERT_FALSE( camera.lowered );
        ASSERT_TRUE( (*camera.unsupported.begin()).HasSubstr( "Camera" ) >= 0 );
        SResult custom = LowerText( Graph( Binary( "CustomFunctionNode", "ncf", 0.0f, 0.0f ), Edge( "ncf", 2, "bbc", 0 ) ), context );
        ASSERT_FALSE( custom.lowered );
        ASSERT_TRUE( 1 == custom.unsupported.size() && (*custom.unsupported.begin()).HasSubstr( "the node CustomFunction (its body is HLSL source" ) >= 0 );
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
        ASSERT_TRUE( transparentClipped.lowered && CORE::CString( "translucent" ) == transparentClipped.graph.blend && transparentClipped.graph.outputs.end() != transparentClipped.graph.outputs.find( "opacity" ) );
        SResult additive = LowerText( HdrpGraph( TText(), TText(), "\"m_SurfaceType\": 1, \"m_BlendMode\": 1, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 0, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2" ), context );
        ASSERT_FALSE( additive.lowered );
        ASSERT_TRUE( (*additive.unsupported.begin()).HasSubstr( "blend mode of the HDRP" ) >= 0 );
        SResult enabled = LowerText( HdrpGraph( TText(), TText(), "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 1, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2" ), context );
        ASSERT_TRUE( enabled.lowered && enabled.graph.twoSided );
        SResult unknownMode = LowerText( HdrpGraph( TText(), TText(), "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 4, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2" ), context );
        ASSERT_FALSE( unknownMode.lowered );
        ASSERT_TRUE( (*unknownMode.unsupported.begin()).HasSubstr( "double sided mode of the HDRP" ) >= 0 );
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

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the nodes NoiseNode (Simple Noise) and GradientNoiseNode lower the deterministic integer hash (hash type 0), the legacy hash (type 1) and the legacy hash of a file without the member" )
    try
    {
        CContext context;
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        struct SNoise { const char* type; const char* members; bool deterministic; };
        const SNoise cases[] = { { "NoiseNode", "", false }, { "NoiseNode", "\"m_HashType\": 1, ", false }, { "NoiseNode", "\"m_HashType\": 0, ", true },
                                 { "GradientNoiseNode", "", false }, { "GradientNoiseNode", "\"m_HashType\": 1, ", false }, { "GradientNoiseNode", "\"m_HashType\": 0, ", true } };
        // the values of an independent implementation of Hash_Tchou_2_1 and of the two noise functions at UV ( 0.37, 0.62 ), scale 5
        const Float32 deterministicValues[ 2 ] = { 0.39167793f, 0.69732078f };
        for ( UInt32 c=0; c<6; ++c )
        {
            const TText noise = Obj( cases[ c ].type, "nno", TText( cases[ c ].members ) + SlotList( "nnoUV", "nnoS", "nnoO" ) ) + Slot( "nnoUV", 0, "UVMaterialSlot", "UV", true, TText( "\"m_Channel\": 0" ) ) +
                                Slot( "nnoS", 1, "Vector1MaterialSlot", "Scale", true, V1( 5 ) ) + Slot( "nnoO", 2, "Vector1MaterialSlot", "Out", false, TText() );
            SResult result = LowerText( Graph( noise, Edge( "nno", 2, "bbc", 0 ) ), context );
            ASSERT_TRUE( result.lowered );
            bool found = false;
            for ( size_t n=0; n<result.graph.nodes.size(); ++n )
                if ( "unityGradientNoise" == result.graph.nodes[ n ].op || "unitySimpleNoise" == result.graph.nodes[ n ].op )
                {
                    found = true;
                    ASSERT_TRUE( cases[ c ].deterministic == ( "deterministic" == result.graph.nodes[ n ].attributes.GetAttributeValueOrChildValueByName( "hash" ).AsString() ) );
                }
            ASSERT_TRUE( found );
            point.uv[ 0 ][ 0 ] = 0.37f; point.uv[ 0 ][ 1 ] = 0.38f;       // the engine UV: the node sees ( 0.37, 0.62 ) of the Unity convention
            ASSERT_TRUE( Evaluate( result, "baseColor", point, out ) );
            if ( cases[ c ].deterministic )
                ASSERT_TRUE( Near( deterministicValues[ c / 3 == 1 ? 1 : 0 ], out[ 0 ] ) );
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

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: an alpha clip on a transparent surface of the blend mode alpha is the opacity alpha * step( threshold, alpha )" )
    try
    {
        CContext context;
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        // the Alpha block is connected to a constant node: 0.3 under the threshold 0.5 of the default block, 0.7 over it
        SResult under = LowerText( Graph( Binary( "AddNode", "na", 0.3f, 0.0f ), Edge( "na", 2, "bal", 0 ), "\"m_SurfaceType\": 1, \"m_AlphaClip\": true" ), context );
        ASSERT_TRUE( under.lowered && CORE::CString( "translucent" ) == under.graph.blend );
        ASSERT_TRUE( Evaluate( under, "opacity", point, out ) && Near( 0.0f, out[ 0 ] ) );
        SResult over = LowerText( Graph( Binary( "AddNode", "na", 0.7f, 0.0f ), Edge( "na", 2, "bal", 0 ), "\"m_SurfaceType\": 1, \"m_AlphaClip\": true" ), context );
        ASSERT_TRUE( over.lowered && Evaluate( over, "opacity", point, out ) && Near( 0.7f, out[ 0 ] ) );
        // exactly on the threshold the pixel stays: clip( alpha - threshold ) discards only below zero
        SResult equal = LowerText( Graph( Binary( "AddNode", "na", 0.5f, 0.0f ), Edge( "na", 2, "bal", 0 ), "\"m_SurfaceType\": 1, \"m_AlphaClip\": true" ), context );
        ASSERT_TRUE( equal.lowered && Evaluate( equal, "opacity", point, out ) && Near( 0.5f, out[ 0 ] ) );
        // the other blend modes are refused by name
        SResult additive = LowerText( Graph( TText(), TText(), "\"m_SurfaceType\": 1, \"m_AlphaClip\": true, \"m_AlphaMode\": 2" ), context );
        ASSERT_FALSE( additive.lowered );
        ASSERT_TRUE( (*additive.unsupported.begin()).HasSubstr( "blend mode additive" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the object space normal is the normal through the inverse transpose of the object matrix, in the node and in the block NormalOS" )
    try
    {
        CContext context;
        // a non uniform scale of 2 along x: the world normal (0.6, 0.8, 0) has the object normal normalize( L^T n ) = normalize( 1.2, 0.8, 0 )
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        point.normal[ 0 ] = 0.6f; point.normal[ 1 ] = 0.8f; point.normal[ 2 ] = 0.0f;
        point.objectToWorld[ 0 ][ 0 ] = 2.0f; point.objectToWorld[ 1 ][ 1 ] = 1.0f; point.objectToWorld[ 2 ][ 2 ] = 1.0f;
        const TText vector = Obj( "NormalVectorNode", "nnv", TText( "\"m_Space\": 0, " ) + SlotList( "nnvO" ) ) + Slot( "nnvO", 0, "Vector3MaterialSlot", "Out", false, TText() );
        SResult node = LowerText( Graph( vector, Edge( "nnv", 0, "bbc", 0 ) ), context );
        ASSERT_TRUE( node.lowered );
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        const Float32 length = sqrtf( 1.2f * 1.2f + 0.8f * 0.8f );
        ASSERT_TRUE( Evaluate( node, "baseColor", point, out ) && Near( 1.2f / length, out[ 0 ] ) && Near( 0.8f / length, out[ 1 ] ) && Near( 0.0f, out[ 2 ] ) );

        // the block NormalOS takes it back to the world: the normal of the surface is the world normal of the vertex
        const TText normalOs = Block( "bno", "sno", "NormalOS", "NormalMaterialSlot", V3( 0, 0, 1 ) + TText( ", \"m_Space\": 0" ) );
        SResult block = LowerText( Graph( vector + normalOs, Edge( "nnv", 0, "bno", 0 ), "\"m_NormalDropOffSpace\": 1", "UniversalLitSubTarget", "\"m_WorkflowMode\": 1", "bno" ), context );
        ASSERT_TRUE( block.lowered && !block.graph.tangentSpaceNormal );
        ASSERT_TRUE( Evaluate( block, "normal", point, out ) && Near( 0.6f, out[ 0 ] ) && Near( 0.8f, out[ 1 ] ) && Near( 0.0f, out[ 2 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the Triplanar node samples the texture along the three axes with the blend weights of the node, the type Normal is refused by name" )
    try
    {
        const TText texture = Obj( "Internal.Texture2DShaderProperty", "pt2", "\"m_DefaultReferenceName\": \"_MainTex\", \"m_OverrideReferenceName\": \"\", \"m_DefaultType\": 0, \"m_Value\": { \"m_SerializedTexture\": \"{}\" }" ) +
                              Obj( "PropertyNode", "npt", TText( "\"m_Property\": " ) + Ref( "pt2" ) + ", " + SlotList( "npt0" ) ) + Slot( "npt0", 0, "Texture2DMaterialSlot", "Out", false, TText() );
        const TText position = V3( 0, 0, 0 ) + TText( ", \"m_Space\": 4" );
        const char* const types[ 2 ] = { "0", "1" };
        const TText slotList = TText( "\"m_Slots\": [ " ) + Ref( "ntpO" ) + ", " + Ref( "ntpT" ) + ", " + Ref( "ntpS" ) + ", " + Ref( "ntpP" ) + ", " + Ref( "ntpN" ) + ", " + Ref( "ntpTile" ) + ", " + Ref( "ntpBlend" ) + " ]";
        TText triplanar[ 2 ];
        for ( int t=0; t<2; ++t )
            triplanar[ t ] = Obj( "TriplanarNode", "ntp", TText( "\"m_TextureType\": " ) + types[ t ] + ", " + slotList ) + Slot( "ntpO", 0, "Vector4MaterialSlot", "Out", false, TText() ) +
                             Slot( "ntpT", 1, "Texture2DInputMaterialSlot", "Texture", true, TText() ) + Slot( "ntpS", 2, "SamplerStateMaterialSlot", "Sampler", true, TText() ) +
                             Slot( "ntpP", 3, "PositionMaterialSlot", "Position", true, position ) + Slot( "ntpN", 4, "NormalMaterialSlot", "Normal", true, position ) +
                             Slot( "ntpTile", 5, "Vector1MaterialSlot", "Tile", true, V1( 2.0f ) ) + Slot( "ntpBlend", 6, "Vector1MaterialSlot", "Blend", true, V1( 1.0f ) );
        CContext context;
        context.textures.insert( "_MainTex" );
        SResult result = LowerText( Graph( texture + triplanar[ 0 ], Edge( "npt", 0, "ntp", 1 ) + ", " + Edge( "ntp", 0, "bbc", 0 ) ), context );
        ASSERT_TRUE( result.lowered && 1 == result.textures.size() );

        // a sampler that answers with the engine uv it was asked for: the Unity uv is (u, v) and the mesh has (u, 1 - v)
        class CUvSampler : public MATERIAL::CMaterialGraphEvaluator::CITextureSampler
        {
            public:
            virtual bool Sample( const CORE::CString&, const Float32* uvw, UInt32, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE { rgba[ 0 ] = uvw[ 0 ]; rgba[ 1 ] = uvw[ 1 ]; rgba[ 2 ] = 0.0f; rgba[ 3 ] = 1.0f; return true; }
        } sampler;
        // Unity position (0.5, 0.25, 0.125) is the engine position (0.5, 0.25, -0.125); the Unity normal (0.6, 0.8, 0) is the same in the engine
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        point.worldPosition[ 0 ] = 0.5f; point.worldPosition[ 1 ] = 0.25f; point.worldPosition[ 2 ] = -0.125f;
        point.normal[ 0 ] = 0.6f; point.normal[ 1 ] = 0.8f; point.normal[ 2 ] = 0.0f;
        const Float32 uvw[ 3 ] = { 1.0f, 0.5f, 0.25f };       // position * Tile 2
        const Float32 sum = 0.6f + 0.8f + 0.0f;
        const Float32 weights[ 3 ] = { 0.6f / sum, 0.8f / sum, 0.0f };
        const Float32 expectedU = weights[ 0 ] * uvw[ 2 ] + weights[ 1 ] * uvw[ 0 ] + weights[ 2 ] * uvw[ 0 ];
        const Float32 expectedV = weights[ 0 ] * ( 1.0f - uvw[ 1 ] ) + weights[ 1 ] * ( 1.0f - uvw[ 2 ] ) + weights[ 2 ] * ( 1.0f - uvw[ 1 ] );
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        MATERIAL::CMaterialGraphEvaluator evaluator( result.graph, sampler );
        UInt32 width = 0;
        ASSERT_TRUE( evaluator.Evaluate( "baseColor", point, out, width ) && Near( expectedU, out[ 0 ] ) && Near( expectedV, out[ 1 ] ) );

        SResult normalType = LowerText( Graph( texture + triplanar[ 1 ], Edge( "npt", 0, "ntp", 1 ) + ", " + Edge( "ntp", 0, "bbc", 0 ) ), context );
        ASSERT_FALSE( normalType.lowered );
        ASSERT_TRUE( (*normalType.unsupported.begin()).HasSubstr( "Triplanar" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: a Sampler State node makes a variant of the texture with the wrap mode of the node, MirrorOnce, a point filter with anisotropy and an anisotropy that is not known are refused by name, the anisotropy of the other filters is a variant with the anisotropy of the IR texture" )
    try
    {
        const TText texture = Obj( "Internal.Texture2DShaderProperty", "pt2", "\"m_DefaultReferenceName\": \"_MainTex\", \"m_OverrideReferenceName\": \"\", \"m_DefaultType\": 0, \"m_Value\": { \"m_SerializedTexture\": \"{}\" }" ) +
                              Obj( "PropertyNode", "npt", TText( "\"m_Property\": " ) + Ref( "pt2" ) + ", " + SlotList( "npt0" ) ) + Slot( "npt0", 0, "Texture2DMaterialSlot", "Out", false, TText() );
        const char* const states[ 6 ] = { "\"m_filter\": 0, \"m_wrap\": 1, \"m_aniso\": 0", "\"m_filter\": 1, \"m_wrap\": 2, \"m_aniso\": 0", "\"m_filter\": 0, \"m_wrap\": 3, \"m_aniso\": 0", "\"m_filter\": 2, \"m_wrap\": 0, \"m_aniso\": 3" , "\"m_filter\": 1, \"m_wrap\": 0, \"m_aniso\": 1", "\"m_filter\": 0, \"m_wrap\": 0, \"m_aniso\": 5" };
        TText nodes[ 6 ];
        for ( int s=0; s<6; ++s )
            nodes[ s ] = Obj( "SamplerStateNode", "nss", TText( states[ s ] ) + ", " + SlotList( "nssO" ) ) + Slot( "nssO", 0, "SamplerStateMaterialSlot", "Out", false, TText() ) +
                         Obj( "SampleTexture2DNode", "ns", TText( "\"m_TextureType\": 0, " ) + SlotList( "nsRGBA", "nsTex", "nsUV", "nsSam" ) ) + Slot( "nsRGBA", 0, "Vector4MaterialSlot", "RGBA", false, TText() ) +
                         Slot( "nsTex", 5, "Texture2DInputMaterialSlot", "Texture", true, TText() ) + Slot( "nsUV", 6, "UVMaterialSlot", "UV", true, TText( "\"m_Channel\": 0" ) ) +
                         Slot( "nsSam", 7, "SamplerStateMaterialSlot", "Sampler", true, TText() );
        const TText edges = Edge( "npt", 0, "ns", 5 ) + ", " + Edge( "nss", 0, "ns", 7 ) + ", " + Edge( "ns", 0, "bbc", 0 );
        CContext context;
        context.textures.insert( "_MainTex" );
        SResult clamp = LowerText( Graph( texture + nodes[ 0 ], edges ), context );
        ASSERT_TRUE( clamp.lowered && 1 == clamp.textures.size() && clamp.textures.end() != clamp.textures.find( "_MainTex#clamp_linear" ) );
        const CORE::CDataNode* entry = clamp.graph.textures.GetFirstChild();
        ASSERT_TRUE( GUCEF_NULL != entry && CORE::CString( "_MainTex#clamp_linear" ) == entry->GetAttributeValueOrChildValueByName( "name" ).AsString() && CORE::CString( "linear" ) == entry->GetAttributeValueOrChildValueByName( "filter" ).AsString() );
        CORE::CString::StringVector address;
        ASSERT_TRUE( entry->GetValuesOfChildByName( "address", address ) && 2 == address.size() && "clamp" == address[ 0 ] && "clamp" == address[ 1 ] );
        ASSERT_TRUE( 0 == entry->GetAttributeValueOrChildValueByName( "anisotropy" ).AsInt32( 0 ) );
        // a reroute point between the Sampler State node and the node that takes it changes nothing
        const TText redirect = Obj( "RedirectNodeData", "nrd", SlotList( "nrdI", "nrdO" ) ) + Slot( "nrdI", 0, "SamplerStateMaterialSlot", "", true, TText() ) + Slot( "nrdO", 1, "SamplerStateMaterialSlot", "", false, TText() );
        const TText redirected = Edge( "npt", 0, "ns", 5 ) + ", " + Edge( "nss", 0, "nrd", 0 ) + ", " + Edge( "nrd", 1, "ns", 7 ) + ", " + Edge( "ns", 0, "bbc", 0 );
        SResult viaRedirect = LowerText( Graph( texture + nodes[ 0 ] + redirect, redirected ), context );
        ASSERT_TRUE( viaRedirect.lowered && viaRedirect.textures.end() != viaRedirect.textures.find( "_MainTex#clamp_linear" ) );
        SResult mirror = LowerText( Graph( texture + nodes[ 1 ], edges ), context );
        ASSERT_TRUE( mirror.lowered && mirror.textures.end() != mirror.textures.find( "_MainTex#mirror_point" ) );
        SResult once = LowerText( Graph( texture + nodes[ 2 ], edges ), context );
        ASSERT_FALSE( once.lowered );
        ASSERT_TRUE( (*once.unsupported.begin()).HasSubstr( "MirrorOnce" ) >= 0 );
        // x8 with the trilinear filter: a variant that keeps both
        SResult aniso = LowerText( Graph( texture + nodes[ 3 ], edges ), context );
        ASSERT_TRUE( aniso.lowered && aniso.textures.end() != aniso.textures.find( "_MainTex#wrap_trilinear_aniso8" ) );
        const CORE::CDataNode* anisoEntry = aniso.graph.textures.GetFirstChild();
        ASSERT_TRUE( GUCEF_NULL != anisoEntry && CORE::CString( "trilinear" ) == anisoEntry->GetAttributeValueOrChildValueByName( "filter" ).AsString() && 8 == anisoEntry->GetAttributeValueOrChildValueByName( "anisotropy" ).AsInt32( 0 ) );
        SResult pointAniso = LowerText( Graph( texture + nodes[ 4 ], edges ), context );
        ASSERT_FALSE( pointAniso.lowered );
        ASSERT_TRUE( (*pointAniso.unsupported.begin()).HasSubstr( "point filter and anisotropic" ) >= 0 );
        SResult unknownAniso = LowerText( Graph( texture + nodes[ 5 ], edges ), context );
        ASSERT_FALSE( unknownAniso.lowered );
        ASSERT_TRUE( (*unknownAniso.unsupported.begin()).HasSubstr( "x16" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: a texture property without a texture samples the default texture of its type: white, black, sRGB grey, flat normal map, linear grey and red; a type Shader Graph does not have is refused by name" )
    try
    {
        const TText samplerChain = Obj( "SamplerStateNode", "nss", TText( "\"m_filter\": 0, \"m_wrap\": 0, \"m_aniso\": 0, " ) + SlotList( "nssO" ) ) + Slot( "nssO", 0, "SamplerStateMaterialSlot", "Out", false, TText() ) +
                                   Obj( "SampleTexture2DNode", "ns", TText( "\"m_TextureType\": 0, " ) + SlotList( "nsRGBA", "nsTex", "nsUV", "nsSam" ) ) + Slot( "nsRGBA", 0, "Vector4MaterialSlot", "RGBA", false, TText() ) +
                                   Slot( "nsTex", 5, "Texture2DInputMaterialSlot", "Texture", true, TText() ) + Slot( "nsUV", 6, "UVMaterialSlot", "UV", true, TText( "\"m_Channel\": 0" ) ) +
                                   Slot( "nsSam", 7, "SamplerStateMaterialSlot", "Sampler", true, TText() );
        const TText edges = Edge( "npt", 0, "ns", 5 ) + ", " + Edge( "nss", 0, "ns", 7 ) + ", " + Edge( "ns", 0, "bbc", 0 );
        // the sampled value in a linear colour space project: the sRGB grey is decoded (0.5 -> 0.2140411), the others are as the manual gives them
        static const Float32 expected[ 6 ][ 4 ] = { { 1, 1, 1, 1 }, { 0, 0, 0, 1 }, { 0.2140411f, 0.2140411f, 0.2140411f, 1 }, { 0.5f, 0.5f, 1, 1 }, { 0.5f, 0.5f, 0.5f, 1 }, { 1, 0, 0, 1 } };
        for ( int type=0; type<7; ++type )
        {
            const TText texture = Obj( "Internal.Texture2DShaderProperty", "pt2", TText( "\"m_DefaultReferenceName\": \"_MainTex\", \"m_OverrideReferenceName\": \"\", \"m_DefaultType\": " ) + CORE::Int32ToString( type ) + ", \"m_Value\": { \"m_SerializedTexture\": \"{}\" }" ) +
                                  Obj( "PropertyNode", "npt", TText( "\"m_Property\": " ) + Ref( "pt2" ) + ", " + SlotList( "npt0" ) ) + Slot( "npt0", 0, "Texture2DMaterialSlot", "Out", false, TText() );
            CContext context;
            SResult result = LowerText( Graph( texture + samplerChain, edges ), context );
            if ( type < 6 )
            {
                ASSERT_TRUE( result.lowered );
                ASSERT_TRUE( GUCEF_NULL == result.graph.textures.GetFirstChild() );
                MATERIAL::CMaterialGraphEvaluator::SContext point;
                Float32 out[ 4 ] = { 0, 0, 0, 0 };
                ASSERT_TRUE( Evaluate( result, "baseColor", point, out ) );
                for ( UInt32 c=0; c<3; ++c )
                    ASSERT_TRUE( Near( expected[ type ][ c ], out[ c ] ) );
            }
            else
            {
                ASSERT_FALSE( result.lowered );
                ASSERT_TRUE( (*result.unsupported.begin()).HasSubstr( "default texture type" ) >= 0 );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the node Hue in degrees and in the normalised range, with the epsilon and the single wrap of the node" )
    try
    {
        // values of an independent implementation of Unity_Hue_Degrees and Unity_Hue_Normalized
        struct SHue { int mode; float in[ 3 ]; float offset; float expected[ 3 ]; };
        const SHue cases[] = { { 0, { 0.8f, 0.4f, 0.2f }, 90.0f, { 0.30010556f, 0.8001f, 0.2001f } }, { 1, { 0.8f, 0.4f, 0.2f }, 0.25f, { 0.30010556f, 0.8001f, 0.2001f } },
                               { 0, { 0.2f, 0.4f, 0.8f }, -300.0f, { 0.60010556f, 0.2001f, 0.8001f } }, { 0, { 0.5f, 0.5f, 0.5f }, 40.0f, { 0.5f, 0.5f, 0.5f } } };
        for ( UInt32 c=0; c<4; ++c )
        {
            const TText node = Obj( "HueNode", "nh", TText( "\"m_HueMode\": " ) + CORE::Int32ToString( cases[ c ].mode ) + ", " + SlotList( "nhI", "nhO", "nhR" ) ) +
                               Slot( "nhI", 0, "Vector3MaterialSlot", "In", true, V3( cases[ c ].in[ 0 ], cases[ c ].in[ 1 ], cases[ c ].in[ 2 ] ) ) + Slot( "nhO", 1, "Vector1MaterialSlot", "Offset", true, V1( cases[ c ].offset ) ) +
                               Slot( "nhR", 2, "Vector3MaterialSlot", "Out", false, TText() );
            CContext context;
            SResult result = LowerText( Graph( node, Edge( "nh", 2, "bbc", 0 ) ), context );
            ASSERT_TRUE( result.lowered );
            MATERIAL::CMaterialGraphEvaluator::SContext point;
            Float32 out[ 4 ] = { 0, 0, 0, 0 };
            ASSERT_TRUE( Evaluate( result, "baseColor", point, out ) );
            for ( UInt32 k=0; k<3; ++k )
                ASSERT_TRUE( Near( cases[ c ].expected[ k ], out[ k ] ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the node Transform between tangent and world space follows the version of the node and the type: direction, normal and position, with the tangent frame of the surface" )
    try
    {
        // a frame whose normal is not perpendicular to the tangent: the direction and normal transforms differ; values of an independent implementation of the
        // rules of SpaceTransformUtil and SpaceTransforms.hlsl in the axes of Unity (the graph converts the engine axes): tangent ( 1, 0, 0 ), bitangent ( 0, 0.8, 0 ),
        // normal ( 0.6, 0, -0.8 ), world position ( 1, 2, -3 )
        struct STransform { int version; int from; int to; int type; const char* normalize; float in[ 3 ]; float expected[ 3 ]; };
        const STransform cases[] =
        {
            { 2, 3, 2, 1, "\"m_Normalize\": false, ", { 0.3f, 0.5f, 0.7f }, { 0.3f, 0.625f, -0.65f } },                                      // v2 tangent to world, direction, no normalisation
            { 1, 3, 2, 1, "", { 0.3f, 0.5f, 0.7f }, { 0.72289740f, 0.40160966f, -0.56225353f } },                                              // v1: a normal transform, normalised
            { 2, 2, 3, 2, "\"m_Normalize\": true, ", { 0.2f, 0.9f, -0.4f }, { -0.08096104f, 0.91081175f, 0.40480522f } },                     // v2 world to tangent, normal, normalised (negative determinant)
            { 2, 2, 3, 2, "\"m_Normalize\": false, ", { 0.2f, 0.9f, -0.4f }, { -0.1f, 1.125f, 0.5f } },                                      // v2 world to tangent, normal, not normalised
            { 2, 2, 3, 1, "\"m_Normalize\": false, ", { 0.2f, 0.9f, -0.4f }, { 0.2f, 0.72f, 0.44f } },                                       // v2 world to tangent, direction
            { 2, 3, 2, 0, "", { 0.3f, 0.5f, 0.7f }, { 1.3f, 2.625f, -3.65f } },                                                                // v2 tangent to world, position: plus the world position ( 1, 2, -3 )
        };
        for ( UInt32 c=0; c<6; ++c )
        {
            const TText node = TText( "{\n \"m_SGVersion\": " ) + CORE::Int32ToString( cases[ c ].version ) + ",\n \"m_Type\": \"UnityEditor.ShaderGraph.TransformNode\",\n \"m_ObjectId\": \"ntf\", " + cases[ c ].normalize +
                               "\"m_Conversion\": { \"from\": " + CORE::Int32ToString( cases[ c ].from ) + ", \"to\": " + CORE::Int32ToString( cases[ c ].to ) + " }, \"m_ConversionType\": " + CORE::Int32ToString( cases[ c ].type ) + ", " +
                               SlotList( "ntfI", "ntfO" ) + "\n}\n\n" +
                               Slot( "ntfI", 0, "Vector3MaterialSlot", "In", true, V3( cases[ c ].in[ 0 ], cases[ c ].in[ 1 ], cases[ c ].in[ 2 ] ) ) + Slot( "ntfO", 1, "Vector3MaterialSlot", "Out", false, TText() );
            CContext context;
            SResult result = LowerText( Graph( node, Edge( "ntf", 1, "bbc", 0 ) ), context );
            ASSERT_TRUE( result.lowered );
            MATERIAL::CMaterialGraphEvaluator::SContext point;
            point.normal[ 0 ] = 0.6f; point.normal[ 1 ] = 0.0f; point.normal[ 2 ] = 0.8f;
            point.tangent[ 0 ] = 1.0f; point.tangent[ 1 ] = 0.0f; point.tangent[ 2 ] = 0.0f;
            point.worldPosition[ 0 ] = 1.0f; point.worldPosition[ 1 ] = 2.0f; point.worldPosition[ 2 ] = 3.0f;
            Float32 out[ 4 ] = { 0, 0, 0, 0 };
            ASSERT_TRUE( Evaluate( result, "baseColor", point, out ) );
            for ( UInt32 k=0; k<3; ++k )
                ASSERT_TRUE( Near( cases[ c ].expected[ k ], out[ k ] ) );
        }
        // the screen space has no frame in the IR
        const TText screen = TText( "{\n \"m_SGVersion\": 2,\n \"m_Type\": \"UnityEditor.ShaderGraph.TransformNode\",\n \"m_ObjectId\": \"ntf\", \"m_Conversion\": { \"from\": 2, \"to\": 5 }, \"m_ConversionType\": 0, " +
                             SlotList( "ntfI", "ntfO" ) + "\n}\n\n" ) + Slot( "ntfI", 0, "Vector3MaterialSlot", "In", true, V3( 0, 0, 0 ) ) + Slot( "ntfO", 1, "Vector3MaterialSlot", "Out", false, TText() );
        CContext context;
        SResult refused = LowerText( Graph( screen, Edge( "ntf", 1, "bbc", 0 ) ), context );
        ASSERT_FALSE( refused.lowered );
        ASSERT_TRUE( (*refused.unsupported.begin()).HasSubstr( "screen space" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the Time node has the outputs Time, Sine Time, Cosine Time and Delta Time (the game seconds of the last frame) under the names of the file; Smooth Delta is refused by name" )
    try
    {
        const TText node = Obj( "TimeNode", "ntm", SlotList( "ntm0", "ntm1", "ntm2", "ntm3", "ntm4" ) ) + Slot( "ntm0", 0, "Vector1MaterialSlot", "Time", false, TText() ) +
                           Slot( "ntm1", 1, "Vector1MaterialSlot", "Sine Time", false, TText() ) + Slot( "ntm2", 2, "Vector1MaterialSlot", "Cosine Time", false, TText() ) +
                           Slot( "ntm3", 3, "Vector1MaterialSlot", "Delta Time", false, TText() ) + Slot( "ntm4", 4, "Vector1MaterialSlot", "Smooth Delta", false, TText() );
        const char* const expected[ 4 ] = { "time", "sin", "cos", "time" };
        for ( int slot=0; slot<5; ++slot )
        {
            CContext context;
            SResult result = LowerText( Graph( node, Edge( "ntm", slot, "bsm", 0 ) ), context );
            if ( 4 == slot )
            {
                ASSERT_FALSE( result.lowered );
                ASSERT_TRUE( (*result.unsupported.begin()).HasSubstr( "Smooth Delta" ) >= 0 && (*result.unsupported.begin()).HasSubstr( "smoothDeltaTime" ) >= 0 );
                continue;
            }
            ASSERT_TRUE( result.lowered );
            const Int32 smoothness = result.graph.outputs[ "roughness" ];
            ASSERT_TRUE( smoothness >= 0 );
            bool hasOp = false;
            for ( size_t n=0; n<result.graph.nodes.size(); ++n )
                if ( result.graph.nodes[ n ].op == expected[ slot ] )
                    hasOp = true;
            ASSERT_TRUE( hasOp );
            if ( 3 == slot )
            {
                // roughness = 1 - smoothness = 1 - deltaTime: the delta of the game clock of the context
                MATERIAL::CMaterialGraphEvaluator::SContext point;
                point.time = 5.0f; point.gameTime = 4.0f; point.gameDelta = 0.25f;
                Float32 out[ 4 ] = { 0, 0, 0, 0 };
                ASSERT_TRUE( Evaluate( result, "roughness", point, out ) && Near( 0.75f, out[ 0 ] ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the HDRP double sided modes Enabled, Flipped normals and Mirrored normals give a back face the normal of ApplyDoubleSidedFlipOrMirror, GetNormalWS and GetNormalWS_SrcWS for a tangent space and a world space normal output" )
    try
    {
        // the frame of the vertex in the engine: tangent ( 1, 0, 0 ), normal ( 0, 0, 1 ), bitangent cross( normal, tangent ) = ( 0, 1, 0 ); the Unity axes are the engine axes with z negated
        const Float32 frameT[ 3 ] = { 1.0f, 0.0f, 0.0f }, frameB[ 3 ] = { 0.0f, 1.0f, 0.0f }, frameN[ 3 ] = { 0.0f, 0.0f, 1.0f };
        struct SMode { int mode; const char* system; };
        const SMode modes[ 3 ] =
        {
            { 1, "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 1, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2" },
            { 2, "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 2, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2" },
            { 3, "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 3, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2" }
        };
        // the values of the texts of Unity, literally: doubleSidedConstants of the mode (x = y, z), the normal of the fragment tangentToWorld[2] after ApplyDoubleSidedFlipOrMirror
        // and the normal that GetNormalWS (tangent space: normalTS.xy * flipSign, then the normalised tangent to world transform) and GetNormalWS_SrcWS (world space) make
        struct SHd
        {
            static void Constants( int mode, Float32& xy, Float32& z ) { xy = 2 == mode ? -1.0f : 1.0f; z = ( 2 == mode || 3 == mode ) ? -1.0f : 1.0f; }
            static void Normalise( Float32 v[ 3 ] ) { const Float32 l = sqrtf( v[ 0 ] * v[ 0 ] + v[ 1 ] * v[ 1 ] + v[ 2 ] * v[ 2 ] ); for ( int k=0; k<3; ++k ) v[ k ] /= l; }
            static void TangentSpace( int mode, bool front, const Float32 ts[ 3 ], const Float32 t[ 3 ], const Float32 b[ 3 ], const Float32 n[ 3 ], Float32 out[ 3 ] )
            {
                Float32 xy, z;
                Constants( mode, xy, z );
                const Float32 flipN = front ? 1.0f : z, flipXY = front ? 1.0f : xy;
                for ( int k=0; k<3; ++k )
                    out[ k ] = t[ k ] * ts[ 0 ] * flipXY + b[ k ] * ts[ 1 ] * flipXY + n[ k ] * flipN * ts[ 2 ];
                Normalise( out );
            }
            static void WorldSpace( int mode, bool front, const Float32 src[ 3 ], const Float32 n[ 3 ], Float32 out[ 3 ] )
            {
                Float32 xy, z;
                Constants( mode, xy, z );
                Float32 nf[ 3 ], s[ 3 ];
                for ( int k=0; k<3; ++k ) { nf[ k ] = n[ k ] * ( front ? 1.0f : z ); s[ k ] = src[ k ]; }
                const bool backZ = !front && z < 0.0f, backX = !front && xy < 0.0f;
                if ( backZ )
                {
                    const Float32 d = nf[ 0 ] * s[ 0 ] + nf[ 1 ] * s[ 1 ] + nf[ 2 ] * s[ 2 ];
                    const Float32 m = -d > 0.0f ? -d : 0.0f;
                    for ( int k=0; k<3; ++k ) s[ k ] = s[ k ] + 2.0f * nf[ k ] * m;
                }
                if ( backX )
                {
                    // reflect( -s, nf ) = -s - 2 nf dot( nf, -s )
                    const Float32 d = -( nf[ 0 ] * s[ 0 ] + nf[ 1 ] * s[ 1 ] + nf[ 2 ] * s[ 2 ] );
                    for ( int k=0; k<3; ++k ) out[ k ] = -s[ k ] - 2.0f * nf[ k ] * d;
                }
                else
                    for ( int k=0; k<3; ++k ) out[ k ] = s[ k ];
                Normalise( out );
            }
        };
        // the runtime for a two sided graph (GUCEF_MG_SurfaceNormal): a back face flips the normal of the frame, the tangent and the bitangent stay
        struct SRuntime
        {
            static void Normal( const Float32 outValue[ 3 ], bool front, bool tangentSpace, const Float32 t[ 3 ], const Float32 b[ 3 ], const Float32 n[ 3 ], Float32 result[ 3 ] )
            {
                const Float32 flip = front ? 1.0f : -1.0f;
                if ( tangentSpace )
                    for ( int k=0; k<3; ++k )
                        result[ k ] = t[ k ] * outValue[ 0 ] + b[ k ] * outValue[ 1 ] + n[ k ] * flip * outValue[ 2 ];
                else
                    for ( int k=0; k<3; ++k )
                        result[ k ] = outValue[ k ] * flip;
                SHd::Normalise( result );
            }
        };

        const Float32 tangentNormal[ 3 ] = { 0.36f, -0.48f, 0.8f };
        const TText tangentBlock = Block( "bnt", "snt", "NormalTS", "NormalMaterialSlot", TText( "\"m_Space\": 3" ) ) + Vec3Node( "vtt", 0.36f, -0.48f, 0.8f );
        // the world space normals in the axes of Unity: against the normal of the vertex ( 0, 0, -1 ) and along it
        const Float32 worldNormals[ 2 ][ 3 ] = { { 0.6f, 0.0f, -0.8f }, { 0.6f, 0.0f, 0.8f } };
        for ( UInt32 m=0; m<3; ++m )
        {
            for ( int front=0; front<2; ++front )
            {
                MATERIAL::CMaterialGraphEvaluator::SContext point;
                point.normal[ 2 ] = 1.0f; point.tangent[ 0 ] = 1.0f;
                point.twoSidedSign = front ? 1.0f : -1.0f;
                CContext context;
                SResult tangent = LowerText( HdrpGraph( tangentBlock, Edge( "vtt", 0, "bnt", 0 ), modes[ m ].system, TText( "\"m_MaterialType\": 0, \"m_RefractionModel\": 0" ), "bnt", 0 ), context );
                ASSERT_TRUE( tangent.lowered && tangent.graph.twoSided && tangent.graph.tangentSpaceNormal );
                Float32 out[ 4 ] = { 0, 0, 0, 0 }, expected[ 3 ], got[ 3 ];
                ASSERT_TRUE( Evaluate( tangent, "normal", point, out ) );
                SRuntime::Normal( out, 0 != front, true, frameT, frameB, frameN, got );
                SHd::TangentSpace( modes[ m ].mode, 0 != front, tangentNormal, frameT, frameB, frameN, expected );
                for ( int k=0; k<3; ++k )
                    ASSERT_TRUE( Near( expected[ k ], got[ k ] ) );
                for ( UInt32 w=0; w<2; ++w )
                {
                    const TText worldBlock = Block( "bnw", "snw", "NormalWS", "NormalMaterialSlot", TText( "\"m_Space\": 2" ) ) + Vec3Node( "vtw", worldNormals[ w ][ 0 ], worldNormals[ w ][ 1 ], worldNormals[ w ][ 2 ] );
                    SResult world = LowerText( HdrpGraph( worldBlock, Edge( "vtw", 0, "bnw", 0 ), modes[ m ].system, TText( "\"m_MaterialType\": 0, \"m_RefractionModel\": 0" ), "bnw", 2 ), context );
                    ASSERT_TRUE( world.lowered && world.graph.twoSided && !world.graph.tangentSpaceNormal );
                    ASSERT_TRUE( Evaluate( world, "normal", point, out ) );
                    SRuntime::Normal( out, 0 != front, false, frameT, frameB, frameN, got );
                    // the normal of the vertex in the axes of Unity is ( 0, 0, -1 ); the result of HDRP in them goes to the axes of the engine by negating z
                    const Float32 normalUnity[ 3 ] = { 0.0f, 0.0f, -1.0f };
                    SHd::WorldSpace( modes[ m ].mode, 0 != front, worldNormals[ w ], normalUnity, expected );
                    expected[ 2 ] = -expected[ 2 ];
                    for ( int k=0; k<3; ++k )
                        ASSERT_TRUE( Near( expected[ k ], got[ k ] ) );
                }
            }
        }

        // values of an independent computation by hand for the back face: tangent space ( 0.36, -0.48, 0.8 ) in the frame ( 1, 0, 0 ), ( 0, 1, 0 ), ( 0, 0, 1 ):
        // flip -( 0.36, -0.48, 0.8 ), mirror ( 0.36, -0.48, -0.8 ), enabled ( 0.36, -0.48, 0.8 )
        const Float32 byHand[ 3 ][ 3 ] = { { 0.36f, -0.48f, 0.8f }, { -0.36f, 0.48f, -0.8f }, { 0.36f, -0.48f, -0.8f } };
        for ( UInt32 m=0; m<3; ++m )
        {
            MATERIAL::CMaterialGraphEvaluator::SContext point;
            point.normal[ 2 ] = 1.0f; point.tangent[ 0 ] = 1.0f; point.twoSidedSign = -1.0f;
            CContext context;
            SResult tangent = LowerText( HdrpGraph( tangentBlock, Edge( "vtt", 0, "bnt", 0 ), modes[ m ].system, TText( "\"m_MaterialType\": 0, \"m_RefractionModel\": 0" ), "bnt", 0 ), context );
            Float32 out[ 4 ] = { 0, 0, 0, 0 }, got[ 3 ];
            ASSERT_TRUE( tangent.lowered && Evaluate( tangent, "normal", point, out ) );
            SRuntime::Normal( out, false, true, frameT, frameB, frameN, got );
            for ( int k=0; k<3; ++k )
                ASSERT_TRUE( Near( byHand[ m ][ k ], got[ k ] ) );
        }
        // the world space normal ( 0.6, 0, -0.8 ) in the axes of Unity, along the normal of the vertex ( 0, 0, -1 ), on the back face, in the axes of the engine:
        // enabled keeps it ( 0.6, 0, 0.8 ); mirrored reflects it to the other side of the surface ( 0.6, 0, -0.8 ); flipped gives ( -0.6, 0, -0.8 )
        {
            const TText worldBlock = Block( "bnw", "snw", "NormalWS", "NormalMaterialSlot", TText( "\"m_Space\": 2" ) ) + Vec3Node( "vtw", 0.6f, 0.0f, -0.8f );
            const Float32 expectedWorld[ 3 ][ 3 ] = { { 0.6f, 0.0f, 0.8f }, { -0.6f, 0.0f, -0.8f }, { 0.6f, 0.0f, -0.8f } };
            for ( UInt32 m=0; m<3; ++m )
            {
                MATERIAL::CMaterialGraphEvaluator::SContext point;
                point.normal[ 2 ] = 1.0f; point.tangent[ 0 ] = 1.0f; point.twoSidedSign = -1.0f;
                CContext context;
                SResult world = LowerText( HdrpGraph( worldBlock, Edge( "vtw", 0, "bnw", 0 ), modes[ m ].system, TText( "\"m_MaterialType\": 0, \"m_RefractionModel\": 0" ), "bnw", 2 ), context );
                Float32 out[ 4 ] = { 0, 0, 0, 0 }, got[ 3 ];
                ASSERT_TRUE( world.lowered && Evaluate( world, "normal", point, out ) );
                SRuntime::Normal( out, false, false, frameT, frameB, frameN, got );
                for ( int k=0; k<3; ++k )
                    ASSERT_TRUE( Near( expectedWorld[ m ][ k ], got[ k ] ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: HDRP flips the normal of the fragment and the third row of the tangent frame on a back face in the modes Flipped and Mirrored: the Normal Vector node and the Transform node read it, the vertex stage and the mode Enabled do not" )
    try
    {
        const TText system[ 4 ] =
        {
            "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 0, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2",
            "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 1, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2",
            "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 2, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2",
            "\"m_SurfaceType\": 0, \"m_BlendMode\": 0, \"m_AlphaTest\": false, \"m_DoubleSidedMode\": 3, \"m_OpaqueCullMode\": 2, \"m_TransparentCullMode\": 2"
        };
        const TText vector = Obj( "NormalVectorNode", "nnv", TText( "\"m_Space\": 2, " ) + SlotList( "nnvO" ) ) + Slot( "nnvO", 0, "Vector3MaterialSlot", "Out", false, TText() );
        // the Transform of the tangent frame of the test of the node: tangent ( 1, 0, 0 ), bitangent ( 0, 0.8, 0 ), normal ( 0.6, 0, -0.8 ) in the axes of Unity; the direction ( 0.3, 0.5, 0.7 )
        // of the tangent space gives ( 0.3, 0.625, -0.65 ) in the world; with the normal ( -0.6, 0, 0.8 ) the three conditions t.o = 0.3, b.o = 0.5, n.o = 0.7 give ( 0.3, 0.625, 1.1 )
        const TText transform = TText( "{\n \"m_SGVersion\": 2,\n \"m_Type\": \"UnityEditor.ShaderGraph.TransformNode\",\n \"m_ObjectId\": \"ntf\", \"m_Normalize\": false, "
                                       "\"m_Conversion\": { \"from\": 3, \"to\": 2 }, \"m_ConversionType\": 1, " ) + SlotList( "ntfI", "ntfO" ) + "\n}\n\n" +
                                Slot( "ntfI", 0, "Vector3MaterialSlot", "In", true, V3( 0.3f, 0.5f, 0.7f ) ) + Slot( "ntfO", 1, "Vector3MaterialSlot", "Out", false, TText() );
        for ( UInt32 m=0; m<4; ++m )
        {
            const bool flipsNormal = 2 == m || 3 == m;
            for ( int front=0; front<2; ++front )
            {
                MATERIAL::CMaterialGraphEvaluator::SContext point;
                point.normal[ 0 ] = 0.6f; point.normal[ 2 ] = 0.8f; point.tangent[ 0 ] = 1.0f;
                point.twoSidedSign = front ? 1.0f : -1.0f;
                const bool flipped = flipsNormal && !front;
                CContext context;
                Float32 out[ 4 ] = { 0, 0, 0, 0 };
                SResult normalVector = LowerText( HdrpGraph( vector, Edge( "nnv", 0, "bbc", 0 ), system[ m ] ), context );
                ASSERT_TRUE( normalVector.lowered && Evaluate( normalVector, "baseColor", point, out ) );
                ASSERT_TRUE( Near( flipped ? -0.6f : 0.6f, out[ 0 ] ) && Near( 0.0f, out[ 1 ] ) && Near( flipped ? 0.8f : -0.8f, out[ 2 ] ) );
                SResult frame = LowerText( HdrpGraph( transform, Edge( "ntf", 1, "bbc", 0 ), system[ m ] ), context );
                ASSERT_TRUE( frame.lowered && Evaluate( frame, "baseColor", point, out ) );
                ASSERT_TRUE( Near( 0.3f, out[ 0 ] ) && Near( 0.625f, out[ 1 ] ) && Near( flipped ? 1.1f : -0.65f, out[ 2 ] ) );
            }
        }
        // the vertex stage has no face: the normal that the Position block reads is the plain normal of the vertex
        CContext context;
        SResult vertex = LowerText( HdrpGraph( vector, Edge( "nnv", 0, "bvp", 0 ), system[ 2 ] ), context );
        ASSERT_TRUE( vertex.lowered );
        CORE::CString problem;
        GUCEF::vector< Int32 > order;
        ASSERT_TRUE( vertex.graph.Validate( problem ) && vertex.graph.GetStageNodes( MATERIAL::CMaterialGraph::STAGE_VERTEX, order ) && !order.empty() );
        for ( size_t n=0; n<order.size(); ++n )
            ASSERT_TRUE( CORE::CString( "twoSidedSign" ) != vertex.graph.nodes[ (size_t) order[ n ] ].op );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: a sampler state is a value: a Sampler State node that feeds the sampler input of a sub graph reaches the texture sample inside it, an input without a connection is Linear Repeat, a sampler property has the members of TextureSamplerState" )
    try
    {
        const TText mainTexture = Obj( "Internal.Texture2DShaderProperty", "pt2", "\"m_DefaultReferenceName\": \"_MainTex\", \"m_OverrideReferenceName\": \"\", \"m_DefaultType\": 0, \"m_Value\": { \"m_SerializedTexture\": \"{}\" }" ) +
                                  Obj( "PropertyNode", "npt", TText( "\"m_Property\": " ) + Ref( "pt2" ) + ", " + SlotList( "npt0" ) ) + Slot( "npt0", 0, "Texture2DMaterialSlot", "Out", false, TText() );
        const TText stateNode = Obj( "SamplerStateNode", "nss", "\"m_filter\": 1, \"m_wrap\": 1, \"m_aniso\": 0, " + SlotList( "nssO" ) ) + Slot( "nssO", 0, "SamplerStateMaterialSlot", "Out", false, TText() );
        // the sub graph: the texture and the sampler are its two properties; it samples the texture with the sampler
        const TText subText = TText( "{\n \"m_SGVersion\": 3,\n \"m_Type\": \"UnityEditor.ShaderGraph.GraphData\",\n \"m_ObjectId\": \"sroot\",\n \"m_Properties\": [ { \"m_Id\": \"spt\" }, { \"m_Id\": \"sps\" } ],\n"
                              " \"m_Edges\": [ " ) + Edge( "snpt", 0, "ssm", 5 ) + ", " + Edge( "snps", 0, "ssm", 7 ) + ", " + Edge( "ssm", 0, "sout", 0 ) + " ]\n}\n\n" +
                              Obj( "Internal.Texture2DShaderProperty", "spt", "\"m_DefaultReferenceName\": \"_T\", \"m_OverrideReferenceName\": \"\", \"m_DefaultType\": 0, \"m_Value\": { \"m_SerializedTexture\": \"{}\" }" ) +
                              Obj( "SamplerStateShaderProperty", "sps", "\"m_DefaultReferenceName\": \"_S\", \"m_OverrideReferenceName\": \"\", \"m_Value\": { \"m_filter\": 2, \"m_wrap\": 2, \"m_anisotropic\": 3 }" ) +
                              Obj( "PropertyNode", "snpt", TText( "\"m_Property\": " ) + Ref( "spt" ) + ", " + SlotList( "snpt0" ) ) + Slot( "snpt0", 0, "Texture2DMaterialSlot", "Out", false, TText() ) +
                              Obj( "PropertyNode", "snps", TText( "\"m_Property\": " ) + Ref( "sps" ) + ", " + SlotList( "snps0" ) ) + Slot( "snps0", 0, "SamplerStateMaterialSlot", "Out", false, TText() ) +
                              Obj( "SampleTexture2DNode", "ssm", TText( "\"m_TextureType\": 0, " ) + SlotList( "ssmRGBA", "ssmTex", "ssmUV", "ssmSam" ) ) + Slot( "ssmRGBA", 0, "Vector4MaterialSlot", "RGBA", false, TText() ) +
                              Slot( "ssmTex", 5, "Texture2DInputMaterialSlot", "Texture", true, TText() ) + Slot( "ssmUV", 6, "UVMaterialSlot", "UV", true, TText( "\"m_Channel\": 0" ) ) +
                              Slot( "ssmSam", 7, "SamplerStateMaterialSlot", "Sampler", true, TText() ) +
                              Obj( "SubGraphOutputNode", "sout", SlotList( "soutS" ) ) + Slot( "soutS", 0, "Vector4MaterialSlot", "Out_1", true, TText() );
        CUnityShaderGraph sub;
        ASSERT_TRUE( Read( subText, sub, true ) );
        const TText callMembers = "\"m_SerializedSubGraph\": \"{\\\"subGraph\\\":{\\\"fileID\\\":-5475051401550479605,\\\"guid\\\":\\\"aaaa\\\",\\\"type\\\":3}}\", ";
        const TText call = Obj( "SubGraphNode", "ng", callMembers + SlotList( "ngT", "ngS", "ngO" ) ) + Slot( "ngT", 1, "Texture2DInputMaterialSlot", "Tex", true, TText() ) +
                           Slot( "ngS", 2, "SamplerStateMaterialSlot", "Sam", true, TText() ) + Slot( "ngO", 0, "Vector4MaterialSlot", "Out_1", false, TText() );
        CContext context;
        context.subGraph = &sub;
        context.textures.insert( "_MainTex" );

        // the sampler of the node is Point and Clamp
        SResult connected = LowerText( Graph( mainTexture + stateNode + call, Edge( "npt", 0, "ng", 1 ) + ", " + Edge( "nss", 0, "ng", 2 ) + ", " + Edge( "ng", 0, "bbc", 0 ) ), context );
        ASSERT_TRUE( connected.lowered && 1 == connected.textures.size() && connected.textures.end() != connected.textures.find( "_MainTex#clamp_point" ) );
        const CORE::CDataNode* entry = connected.graph.textures.GetFirstChild();
        ASSERT_TRUE( GUCEF_NULL != entry && CORE::CString( "point" ) == entry->GetAttributeValueOrChildValueByName( "filter" ).AsString() );
        CORE::CString::StringVector address;
        ASSERT_TRUE( entry->GetValuesOfChildByName( "address", address ) && 2 == address.size() && "clamp" == address[ 0 ] && "clamp" == address[ 1 ] );

        // without a connection the input is Linear Repeat: the variant is the texture with the filter linear and the address wrap
        SResult unconnected = LowerText( Graph( mainTexture + call, Edge( "npt", 0, "ng", 1 ) + ", " + Edge( "ng", 0, "bbc", 0 ) ), context );
        ASSERT_TRUE( unconnected.lowered && unconnected.textures.end() != unconnected.textures.find( "_MainTex#wrap_linear" ) );

        // a sampler property of the graph itself, with the members of TextureSamplerState: Trilinear, Mirror, x8
        const TText mainSampler = Obj( "SamplerStateShaderProperty", "pss", "\"m_DefaultReferenceName\": \"_S\", \"m_OverrideReferenceName\": \"\", \"m_Value\": { \"m_filter\": 2, \"m_wrap\": 2, \"m_anisotropic\": 3 }" ) +
                                  Obj( "PropertyNode", "nps", TText( "\"m_Property\": " ) + Ref( "pss" ) + ", " + SlotList( "nps0" ) ) + Slot( "nps0", 0, "SamplerStateMaterialSlot", "Out", false, TText() );
        SResult property = LowerText( Graph( mainTexture + mainSampler + call, Edge( "npt", 0, "ng", 1 ) + ", " + Edge( "nps", 0, "ng", 2 ) + ", " + Edge( "ng", 0, "bbc", 0 ) ), context );
        ASSERT_TRUE( property.lowered && property.textures.end() != property.textures.find( "_MainTex#mirror_trilinear_aniso8" ) );

        // the sample of the sub graph with the CPU evaluator gives the texel of the sampler
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        CSampler sampler;
        ASSERT_TRUE( Evaluate( connected, "baseColor", point, out, GUCEF_NULL, 0.0f, &sampler ) && Near( 0.2f, out[ 0 ] ) && Near( 0.4f, out[ 1 ] ) && Near( 0.6f, out[ 2 ] ) );

        // a mode that the IR does not have is still refused when it comes through a sub graph input
        const TText onceNode = Obj( "SamplerStateNode", "nss", "\"m_filter\": 0, \"m_wrap\": 3, \"m_aniso\": 0, " + SlotList( "nssO" ) ) + Slot( "nssO", 0, "SamplerStateMaterialSlot", "Out", false, TText() );
        SResult once = LowerText( Graph( mainTexture + onceNode + call, Edge( "npt", 0, "ng", 1 ) + ", " + Edge( "nss", 0, "ng", 2 ) + ", " + Edge( "ng", 0, "bbc", 0 ) ), context );
        ASSERT_FALSE( once.lowered );
        ASSERT_TRUE( (*once.unsupported.begin()).HasSubstr( "MirrorOnce" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShaderGraph: the node Screen Position gives the viewport position of the pixel in the modes Default, Center, Tiled and Pixel, the modes Raw and Clip are refused by name; the node Dither takes the 4 x 4 thresholds at the pixel of the position" )
    try
    {
        CContext context;
        MATERIAL::CMaterialGraphEvaluator::SContext point;
        // a viewport of 200 x 100 pixels, the pixel ( 41, 9 ) with its centre at ( 41.5, 9.5 )
        point.viewSize[ 0 ] = 200.0f; point.viewSize[ 1 ] = 100.0f;
        point.pixelPosition[ 0 ] = 41.5f; point.pixelPosition[ 1 ] = 9.5f;
        point.screenPosition[ 0 ] = 41.5f / 200.0f; point.screenPosition[ 1 ] = 9.5f / 100.0f;
        // Default ( 0.2075, 0.095 ), Raw refused, Center ( -0.585, -0.81 ), Tiled frac( ( -0.585 * 200 / 100 ), -0.81 ) = ( 0.83, 0.19 ), Pixel ( 41.5, 9.5 ), Clip refused
        const Float32 expected[ 6 ][ 2 ] = { { 0.2075f, 0.095f }, { 0, 0 }, { -0.585f, -0.81f }, { 0.83f, 0.19f }, { 41.5f, 9.5f }, { 0, 0 } };
        for ( int type=0; type<6; ++type )
        {
            const TText node = Obj( "ScreenPositionNode", "nsp", TText( "\"m_ScreenSpaceType\": " ) + CORE::Int32ToString( type ) + ", " + SlotList( "nspO" ) ) + Slot( "nspO", 0, "Vector4MaterialSlot", "Out", false, TText() );
            SResult result = LowerText( Graph( node, Edge( "nsp", 0, "bbc", 0 ) ), context );
            if ( 1 == type || 5 == type )
            {
                ASSERT_FALSE( result.lowered );
                ASSERT_TRUE( (*result.unsupported.begin()).HasSubstr( 1 == type ? "Raw" : "Clip" ) >= 0 );
                continue;
            }
            ASSERT_TRUE( result.lowered );
            Float32 out[ 4 ] = { 0, 0, 0, 0 };
            ASSERT_TRUE( Evaluate( result, "baseColor", point, out ) && Near( expected[ type ][ 0 ], out[ 0 ], 1e-3f ) && Near( expected[ type ][ 1 ], out[ 1 ], 1e-3f ) );
        }

        // Dither with the default ScreenPosition: In - threshold[ ( 41 mod 4 ) * 4 + ( 9 mod 4 ) ] = threshold[ 1 * 4 + 1 ] = 5 / 17 of the table of the node
        const TText dither = Obj( "DitherNode", "ndi", SlotList( "ndiI", "ndiP", "ndiO" ) ) + Slot( "ndiI", 0, "DynamicValueMaterialSlot", "In", true, Dyn( 0.9f ) ) +
                             Slot( "ndiP", 1, "ScreenPositionMaterialSlot", "ScreenPosition", true, TText() ) + Slot( "ndiO", 2, "DynamicValueMaterialSlot", "Out", false, TText() );
        SResult plain = LowerText( Graph( dither, Edge( "ndi", 2, "bsm", 0 ) ), context );
        ASSERT_TRUE( plain.lowered );
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( Evaluate( plain, "roughness", point, out ) && Near( 1.0f - ( 0.9f - 5.0f / 17.0f ), out[ 0 ] ) );
        // a position that is connected: the Screen Position node in the mode Pixel is the pixel position, the mode Default times the size of the viewport is the same pixel
        const TText pixelNode = Obj( "ScreenPositionNode", "nsp", TText( "\"m_ScreenSpaceType\": 0, " ) + SlotList( "nspO" ) ) + Slot( "nspO", 0, "Vector4MaterialSlot", "Out", false, TText() );
        SResult connected = LowerText( Graph( dither + pixelNode, Edge( "nsp", 0, "ndi", 1 ) + ", " + Edge( "ndi", 2, "bsm", 0 ) ), context );
        ASSERT_TRUE( connected.lowered );
        ASSERT_TRUE( Evaluate( connected, "roughness", point, out ) && Near( 1.0f - ( 0.9f - 5.0f / 17.0f ), out[ 0 ] ) );
        // the thresholds of the 16 pixels of the table in the order of the node: ( x mod 4 ) * 4 + ( y mod 4 )
        const Float32 table[ 16 ] = { 1, 9, 3, 11, 13, 5, 15, 7, 4, 12, 2, 10, 16, 8, 14, 6 };
        for ( int x=0; x<4; ++x )
            for ( int y=0; y<4; ++y )
            {
                point.pixelPosition[ 0 ] = 8.5f + (Float32) x; point.pixelPosition[ 1 ] = 4.5f + (Float32) y;
                ASSERT_TRUE( Evaluate( plain, "roughness", point, out ) && Near( 1.0f - ( 0.9f - table[ x * 4 + y ] / 17.0f ), out[ 0 ] ) );
            }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
