/*
 *  AssetConverterLib_TestApp: Tests of the material graph as the converters use it: the file through the JSON codec and the hash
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

#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#include "AssetConverterLib_CAssetMaterialGraph.h"
#define ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetMaterialGraph.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

/** Gives a colour that depends on the uv, so the tests can see which uv a graph used */
class CTestSampler : public MATERIAL::CMaterialGraphEvaluator::CITextureSampler
{
    public:

    virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) dims;
        if ( "Known" != texture )
            return false;
        rgba[ 0 ] = uvw[ 0 ]; rgba[ 1 ] = uvw[ 1 ]; rgba[ 2 ] = 0.5f; rgba[ 3 ] = 1.0f;
        return true;
    }
};

typedef GUCEF::vector< Int32 > TIds;

TIds Ids( Int32 a, Int32 b = -1 )
{
    TIds ids;
    const Int32 all[ 2 ] = { a, b };
    for ( UInt32 i=0; i<2; ++i )
        if ( all[ i ] >= 0 )
            ids.push_back( all[ i ] );
    return ids;
}

/** Adds the node of an op with the width that follows from its operands; -1 when the operands do not fit */
Int32 Op( CAssetMaterialGraph& graph, const char* op, const TIds& in, const CORE::CDataNode* attributes = GUCEF_NULL )
{
    GUCEF::vector< UInt32 > widths;
    for ( size_t i=0; i<in.size(); ++i )
        widths.push_back( graph.nodes[ in[ i ] ].width );
    CORE::CDataNode none;
    const UInt32 width = CAssetMaterialGraph::WidthOf( op, widths, GUCEF_NULL != attributes ? *attributes : none );
    return 0 == width ? -1 : graph.AddNode( op, in, width, attributes );
}

Int32 Swz( CAssetMaterialGraph& graph, Int32 a, const char* mask )
{
    CORE::CDataNode attributes( "attributes", GUCEF_DATATYPE_OBJECT );
    attributes.SetAttribute( "mask", mask );
    return Op( graph, "swizzle", Ids( a ), &attributes );
}

Int32 K1( CAssetMaterialGraph& graph, Float32 a ) { return graph.AddConstant( &a, 1 ); }

CAssetMaterialGraph
MakeSmallGraph( void )
{
    CAssetMaterialGraph graph;
    graph.name = "Small";
    graph.domain = "surface";
    const Float32 defaults[ 3 ] = { 0.1f, 0.2f, 0.3f };
    graph.AddParameter( "Tint", "float3", defaults, 3 );
    graph.AddTexture( "Known", "2d", true );
    const Int32 tint = graph.AddParameterNode( "Tint" );
    const Int32 uv = Op( graph, "texCoord", TIds() );
    const Int32 sample = Op( graph, "sample2d", Ids( graph.AddTextureNode( "Known" ), uv ) );
    const Int32 mixed = Op( graph, "mul", Ids( tint, Swz( graph, sample, "rgb" ) ) );
    graph.outputs[ "baseColor" ] = mixed;
    graph.outputs[ "roughness" ] = K1( graph, 0.25f );
    return graph;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetMaterialGraphTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graph: Serialize and Deserialize round trip, also through the JSON text, and the hash ignores the name" )
    try
    {
        const CAssetMaterialGraph graph = MakeSmallGraph();
        CORE::CDataNode node( "graph", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( graph.Serialize( node ) );
        ASSERT_TRUE( "gupmatgraph" == node.GetAttributeValueOrChildValueByName( "format" ).AsString() );

        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetMaterialGraph back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        CORE::CString problem;
        ASSERT_TRUE( back.Validate( problem ) );
        ASSERT_TRUE( graph.nodes.size() == back.nodes.size() && graph.outputs == back.outputs && "Small" == back.name );
        ASSERT_TRUE( graph.GetHash() == back.GetHash() );

        // the same values after the round trip
        CTestSampler sampler;
        MATERIAL::CMaterialGraphEvaluator before( graph, sampler ), after( back, sampler );
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        context.uv[ 0 ][ 0 ] = 0.3f; context.uv[ 0 ][ 1 ] = 0.9f;
        Float32 a[ 4 ], b[ 4 ];
        UInt32 widthA = 0, widthB = 0;
        ASSERT_TRUE( before.Evaluate( "baseColor", context, a, widthA ) && after.Evaluate( "baseColor", context, b, widthB ) );
        ASSERT_TRUE( widthA == widthB && Near( a[ 0 ], b[ 0 ] ) && Near( a[ 1 ], b[ 1 ] ) && Near( a[ 2 ], b[ 2 ] ) );

        // the hash: SHA-256 as 64 hex characters, equal for graphs that differ only in the name, different for another value
        ASSERT_TRUE( 64 == graph.GetHash().Length() );
        CAssetMaterialGraph renamed = graph;
        renamed.name = "Other";
        ASSERT_TRUE( graph.GetHash() == renamed.GetHash() );
        CAssetMaterialGraph changed = graph;
        const Float32 other = 0.26f;
        changed.nodes[ changed.outputs[ "roughness" ] ].attributes.DelChild( "value" );
        changed.nodes[ changed.outputs[ "roughness" ] ].attributes.SetValuesOfChildByName( "value", CORE::CDataNode::TVariantVector( 1, CORE::CVariant( other ) ) );
        ASSERT_TRUE( graph.GetHash() != changed.GetHash() );

        // a document that is not a gupmatgraph is refused
        CORE::CDataNode foreign( "graph", GUCEF_DATATYPE_OBJECT );
        foreign.SetAttribute( "format", "other" );
        CAssetMaterialGraph refused;
        ASSERT_FALSE( refused.Deserialize( foreign ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: the hash of a graph with the identity axes is that of a document without axes, other axes and units change it" )
    try
    {
        const CAssetMaterialGraph graph = MakeSmallGraph();

        // the document of a graph with the identity axes has no axes member: a graph file written before the axes existed keeps its hash
        CORE::CDataNode node( "graph", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( graph.Serialize( node ) );
        ASSERT_TRUE( GUCEF_NULL == node.FindChild( "sourceAxes" ) );
        CORE::CDataNode withoutName( node );
        withoutName.DelAttribute( "name" );
        ASSERT_TRUE( CCanonicalJson::Hash( withoutName ) == graph.GetHash() );

        // a file without axes reads as the identity and hashes the same
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetMaterialGraph back;
        ASSERT_TRUE( back.Deserialize( parsed ) && back.HasIdentityAxes() );
        ASSERT_TRUE( graph.GetHash() == back.GetHash() );

        // other axes are part of the hash, and are written to the JSON and read back as nine floats
        CAssetMaterialGraph unreal = graph;
        const Float32 axes[ 9 ] = { 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
        unreal.SetSourceAxes( axes );
        ASSERT_TRUE( unreal.GetHash() != graph.GetHash() );
        CORE::CDataNode unrealNode( "graph", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( unreal.Serialize( unrealNode ) );
        CORE::CDataNode unrealParsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( unrealNode ), unrealParsed ) );
        CAssetMaterialGraph unrealBack;
        ASSERT_TRUE( unrealBack.Deserialize( unrealParsed ) && !unrealBack.HasIdentityAxes() );
        for ( UInt32 i=0; i<9; ++i )
            ASSERT_TRUE( Near( axes[ i ], unrealBack.sourceAxes[ i ] ) );
        ASSERT_TRUE( unrealBack.GetHash() == unreal.GetHash() );
        CAssetMaterialGraph scaled = graph;
        scaled.unitsPerMetre = 100.0f;
        ASSERT_TRUE( scaled.GetHash() != graph.GetHash() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
