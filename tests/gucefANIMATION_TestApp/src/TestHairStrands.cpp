/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestHairStrands.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CHairStrandsDefinition::TUInt32Vector TUInt32Vector;

static TUInt32Vector
List( const UInt32* values, size_t count )
{
    return TUInt32Vector( values, values + count );
}

/**
 *  A bound groom of one group: 12 strands of 6 points, strands 3 and 9 are guides. Point i of strand s lies at (s, 0.1 i, 0.5),
 *  the bind triangle of strand s is 100 + s. Three levels: all, 0.7 of the strands with 0.7 of the points, 0.5 of the points.
 */
static CHairStrandsDefinition::SContent
MakeContent( void )
{
    CHairStrandsDefinition::SContent c;
    c.name = "synthetic";
    c.nodeName = "head";
    c.bindMesh = "scalp";
    c.bindSubMesh = 1;
    c.boneNames.push_back( "head" );
    c.boneNames.push_back( "neck" );
    c.bakedTexture = "baked";
    c.bakedTextureMinLod = 2;
    c.basisType = "BezierBasis";
    c.curveType = "VariableOrder";

    CHairStrandsDefinition::SGroup g;
    g.name = "front";
    g.material = "hair_mat";
    g.width = 0.002f;
    g.widthOverride = true;
    g.rootScale = 1.5f;
    g.tipScale = 0.25f;
    g.shadowDensity = 0.5f;
    g.bindInfluences = 2;
    for ( UInt32 s=0; s<12; ++s )
    {
        g.strandFirstPoint.push_back( s * 6 );
        g.strandPointCount.push_back( 6 );
        g.guide.push_back( ( 3 == s || 9 == s ) ? 1 : 0 );
        g.rootUVs.push_back( 0.01f * s );
        g.rootUVs.push_back( 1.0f - 0.01f * s );
        for ( UInt32 i=0; i<6; ++i )
        {
            g.points.push_back( (Float32) s );
            g.points.push_back( 0.1f * i );
            g.points.push_back( 0.5f );
            g.widths.push_back( 0.002f * ( 1.0f - 0.1f * i ) );
            g.colours.push_back( 0.1f * i );
            g.colours.push_back( 0.2f );
            g.colours.push_back( 0.3f );
        }
        g.bindTriangles.push_back( 100 + s );
        g.bindBarycentrics.push_back( 0.2f );
        g.bindBarycentrics.push_back( 0.3f );
        g.bindBarycentrics.push_back( 0.5f );
        g.bindJoints.push_back( 0 );
        g.bindJoints.push_back( 1 );
        g.bindWeights.push_back( 0.75f );
        g.bindWeights.push_back( 0.25f );
    }
    g.physics.SetAttribute( "iterations", (UInt32) 4 );
    CORE::CDataNode* solver = g.physics.AddChild( "solver" );
    solver->SetAttribute( "damping", CORE::CString( "0.2" ) );
    g.interpolation.SetAttribute( "pointRatio", CORE::CString( "0.5" ) );
    c.groups.push_back( g );

    CHairStrandsDefinition::SLod all;
    all.sourceLod = 0;
    CHairStrandsDefinition::SLod reduced;
    reduced.sourceLod = 1;
    reduced.screenSize = 0.5f;
    reduced.curveDecimation = 0.7f;
    reduced.vertexDecimation = 0.7f;
    reduced.thicknessScale = 1.1f;
    reduced.angularThreshold = 2.0f;
    CHairStrandsDefinition::SLod half;
    half.sourceLod = 3;
    half.screenSize = 0.25f;
    half.vertexDecimation = 0.5f;
    half.visible = false;
    c.lods.push_back( all );
    c.lods.push_back( reduced );
    c.lods.push_back( half );
    return c;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHairStrandsTests( void )
{
    GUCEF_TESTFW_TESTCASE( "DataNodeArrays: lists are base64 text of little-endian values, empty lists are absent, damage is named" )
    try
    {
        typedef CDataNodeArrays A;
        CORE::CDataNode node;
        CORE::CString problem;

        CDataNodeArrays::TUInt32Vector u32;
        u32.push_back( 1 );
        u32.push_back( 2 );
        ASSERT_TRUE( CORE::CString( "AQAAAAIAAAA=" ) == A::EncodeUInt32s( u32 ) );
        CDataNodeArrays::TUInt16Vector u16( 1, 0x0102 );
        ASSERT_TRUE( CORE::CString( "AgE=" ) == A::EncodeUInt16s( u16 ) );
        CDataNodeArrays::TUInt8Vector u8;
        u8.push_back( 1 );
        u8.push_back( 2 );
        u8.push_back( 3 );
        ASSERT_TRUE( CORE::CString( "AQID" ) == A::EncodeUInt8s( u8 ) );
        ASSERT_TRUE( CORE::CString( "AACAPw==" ) == A::EncodeFloat( 1.0f ) );
        ASSERT_TRUE( A::EncodeUInt32s( CDataNodeArrays::TUInt32Vector() ).IsNULLOrEmpty() );

        CDataNodeArrays::TFloat32Vector floats;
        floats.push_back( -0.0f );
        floats.push_back( 1.0e-30f );
        floats.push_back( 3.0e38f );
        floats.push_back( -2.25f );
        A::PutFloats( node, "floats", floats );
        A::PutUInt32s( node, "u32", u32 );
        A::PutUInt16s( node, "u16", u16 );
        A::PutUInt8s( node, "u8", u8 );
        A::PutFloat( node, "one", 0.5f );
        A::PutFloats( node, "empty", CDataNodeArrays::TFloat32Vector() );
        ASSERT_TRUE( node.GetAttributeValueOrChildValueByName( "empty" ).IsNULLOrEmpty() );

        CDataNodeArrays::TFloat32Vector readFloats;
        ASSERT_TRUE( A::GetFloats( node, "floats", readFloats, problem ) && 4 == readFloats.size() );
        ASSERT_TRUE( 0 == memcmp( &floats[ 0 ], &readFloats[ 0 ], 4 * sizeof( Float32 ) ) );          // bit exact, the sign of the zero too
        CDataNodeArrays::TUInt32Vector read32;
        CDataNodeArrays::TUInt16Vector read16;
        CDataNodeArrays::TUInt8Vector read8;
        ASSERT_TRUE( A::GetUInt32s( node, "u32", read32, problem ) && read32 == u32 );
        ASSERT_TRUE( A::GetUInt16s( node, "u16", read16, problem ) && read16 == u16 );
        ASSERT_TRUE( A::GetUInt8s( node, "u8", read8, problem ) && read8 == u8 );
        Float32 one = 0.0f;
        ASSERT_TRUE( A::GetFloat( node, "one", one, problem ) && 0.5f == one );
        Float32 untouched = 7.0f;
        ASSERT_TRUE( A::GetFloat( node, "absent", untouched, problem ) && 7.0f == untouched );
        ASSERT_TRUE( A::GetFloats( node, "absent", readFloats, problem ) && readFloats.empty() );

        // text that is not base64, a byte count that is not a whole number of values, a scalar that is not one value
        node.SetAttribute( "bad", CORE::CString( "not base64 !!" ) );
        ASSERT_FALSE( A::GetUInt32s( node, "bad", read32, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "bad" ) >= 0 && problem.HasSubstr( "UInt32" ) >= 0 );
        node.SetAttribute( "odd", CORE::CString( "AQID" ) );
        ASSERT_FALSE( A::GetUInt16s( node, "odd", read16, problem ) );
        ASSERT_FALSE( A::GetFloats( node, "odd", readFloats, problem ) );
        ASSERT_TRUE( A::GetUInt8s( node, "odd", read8, problem ) && 3 == read8.size() );
        ASSERT_FALSE( A::GetFloat( node, "floats", one, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "floats" ) >= 0 );

        // string lists
        CORE::CString::StringVector names;
        names.push_back( "a" );
        names.push_back( "b c" );
        A::PutStrings( node, "names", names );
        CORE::CString::StringVector readNames;
        A::GetStrings( node, "names", readNames );
        ASSERT_TRUE( readNames == names );
        A::GetStrings( node, "absent", readNames );
        ASSERT_TRUE( readNames.empty() );

        // the encoding of a document
        ASSERT_TRUE( A::CheckEncoding( node, problem ) );
        node.SetAttribute( "encoding", CORE::CString( "base64-le" ) );
        ASSERT_TRUE( A::CheckEncoding( node, problem ) );
        node.SetAttribute( "encoding", CORE::CString( "base64-be" ) );
        ASSERT_FALSE( A::CheckEncoding( node, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "base64-be" ) >= 0 );
        ASSERT_TRUE( A::IsEncodable( 1000, 4 ) && !A::IsEncodable( 0x40000000u, 4 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hair: The counts of a fraction are rounded to the nearest, never below 1 strand or 2 points" )
    try
    {
        typedef CHairStrandsDefinition H;
        ASSERT_TRUE( 10 == H::KeptStrandCount( 10, 1.0f ) && 7 == H::KeptStrandCount( 10, 0.7f ) && 0 == H::KeptStrandCount( 10, 0.0f ) );
        ASSERT_TRUE( 1 == H::KeptStrandCount( 10, 0.04f ) );                                           // a fraction above 0 keeps one strand
        ASSERT_TRUE( 4 == H::KeptStrandCount( 10, 0.35f ) );                                           // 3.5 rounds half up
        ASSERT_TRUE( 0 == H::KeptStrandCount( 0, 1.0f ) && 3 == H::KeptStrandCount( 3, 5.0f ) );
        ASSERT_TRUE( 6 == H::KeptPointCount( 6, 1.0f ) && 4 == H::KeptPointCount( 6, 0.7f ) && 3 == H::KeptPointCount( 6, 0.5f ) );
        ASSERT_TRUE( 2 == H::KeptPointCount( 6, 0.1f ) && 2 == H::KeptPointCount( 6, 0.0f ) );          // root and tip stay
        ASSERT_TRUE( 2 == H::KeptPointCount( 2, 0.0f ) && 1 == H::KeptPointCount( 1, 0.0f ) && 0 == H::KeptPointCount( 0, 1.0f ) );
        ASSERT_TRUE( 6 == H::KeptPointCount( 6, 3.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hair: A level keeps the strands and points that the fractions name, spread uniformly, guides are not thinned" )
    try
    {
        CHairStrandsDefinition definition;
        definition.SetContent( MakeContent() );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );
        ASSERT_TRUE( 12 == definition.GetStrandCount() && 72 == definition.GetPointCount() && definition.IsBound() && 0 == definition.FindGroup( "front" ) );
        ASSERT_TRUE( CHairStrandsDefinition::InvalidIndex == definition.FindGroup( "back" ) );

        TUInt32Vector strands;
        ASSERT_TRUE( definition.GetGuideStrands( 0, strands ) );
        const UInt32 guides[] = { 3, 9 };
        ASSERT_TRUE( strands == List( guides, 2 ) );
        ASSERT_TRUE( definition.GetDrawnStrands( 0, strands ) );
        const UInt32 drawn[] = { 0, 1, 2, 4, 5, 6, 7, 8, 10, 11 };
        ASSERT_TRUE( strands == List( drawn, 10 ) );

        // level 0 keeps all 10 drawn strands, 1 keeps 7 of 10: positions floor( j * 10 / 7 ) = 0 1 2 4 5 7 8 of the drawn list
        ASSERT_TRUE( definition.GetLodStrands( 0, 0, strands ) && strands == List( drawn, 10 ) );
        ASSERT_TRUE( definition.GetLodStrands( 0, 1, strands ) );
        const UInt32 reduced[] = { 0, 1, 2, 5, 6, 8, 10 };
        ASSERT_TRUE( strands == List( reduced, 7 ) );
        // a level that keeps all fractions of the strands lists no guide
        for ( size_t i=0; i<strands.size(); ++i )
            ASSERT_TRUE( 3 != strands[ i ] && 9 != strands[ i ] );

        // the points of strand 2 (points 12 .. 17): level 0 keeps 6, level 1 keeps 4 of 6 at 0 2 3 5, level 2 keeps 3 of 6 at 0 3 5
        TUInt32Vector points;
        ASSERT_TRUE( definition.GetLodStrandPoints( 0, 2, 0, points ) );
        const UInt32 allPoints[] = { 12, 13, 14, 15, 16, 17 };
        ASSERT_TRUE( points == List( allPoints, 6 ) );
        ASSERT_TRUE( definition.GetLodStrandPoints( 0, 2, 1, points ) );
        const UInt32 fourPoints[] = { 12, 14, 15, 17 };
        ASSERT_TRUE( points == List( fourPoints, 4 ) );
        ASSERT_TRUE( definition.GetLodStrandPoints( 0, 2, 2, points ) );
        const UInt32 threePoints[] = { 12, 15, 17 };
        ASSERT_TRUE( points == List( threePoints, 3 ) );

        // the level of the half is hidden but still lists its subsets; the unknown group, strand or level fail
        ASSERT_TRUE( !definition.GetContent().lods[ 2 ].visible );
        ASSERT_FALSE( definition.GetLodStrands( 1, 0, strands ) );
        ASSERT_FALSE( definition.GetLodStrands( 0, 3, strands ) );
        ASSERT_FALSE( definition.GetLodStrandPoints( 0, 12, 0, points ) );
        ASSERT_FALSE( definition.GetLodStrandPoints( 0, 0, 3, points ) );
        ASSERT_TRUE( points.empty() );

        // fractions at the edges: a tiny fraction keeps the first drawn strand, 0 keeps none, 2 points stay at 0
        CHairStrandsDefinition::SContent edge = MakeContent();
        edge.lods[ 1 ].curveDecimation = 0.04f;
        edge.lods[ 1 ].vertexDecimation = 0.0f;
        edge.lods[ 2 ].curveDecimation = 0.0f;
        CHairStrandsDefinition edged;
        edged.SetContent( edge );
        ASSERT_TRUE( edged.GetLodStrands( 0, 1, strands ) && 1 == strands.size() && 0 == strands[ 0 ] );
        ASSERT_TRUE( edged.GetLodStrands( 0, 2, strands ) && strands.empty() );
        ASSERT_TRUE( edged.GetLodStrandPoints( 0, 0, 1, points ) );
        const UInt32 ends[] = { 0, 5 };
        ASSERT_TRUE( points == List( ends, 2 ) );

        // a strand of one point keeps it, a strand without points keeps none, a strand of 3 points at 0.5 keeps the ends
        CHairStrandsDefinition::SContent mixed;
        CHairStrandsDefinition::SGroup g;
        const UInt32 counts[] = { 1, 0, 3, 5 };
        UInt32 first = 0;
        for ( UInt32 s=0; s<4; ++s )
        {
            g.strandFirstPoint.push_back( first );
            g.strandPointCount.push_back( counts[ s ] );
            first += counts[ s ];
        }
        g.points.assign( first * 3, 0.0f );
        mixed.groups.push_back( g );
        CHairStrandsDefinition::SLod lod;
        lod.vertexDecimation = 0.5f;
        mixed.lods.push_back( lod );
        CHairStrandsDefinition mixedDefinition;
        mixedDefinition.SetContent( mixed );
        ASSERT_TRUE( mixedDefinition.IsValid( problem ) );
        ASSERT_TRUE( mixedDefinition.GetLodStrandPoints( 0, 0, 0, points ) && 1 == points.size() && 0 == points[ 0 ] );
        ASSERT_TRUE( mixedDefinition.GetLodStrandPoints( 0, 1, 0, points ) && points.empty() );
        ASSERT_TRUE( mixedDefinition.GetLodStrandPoints( 0, 2, 0, points ) );
        const UInt32 threeStrand[] = { 1, 3 };                                                           // 3 points at 0.5: round( 1.5 ) = 2 points, the root and the tip
        ASSERT_TRUE( points == List( threeStrand, 2 ) );
        ASSERT_TRUE( mixedDefinition.GetLodStrandPoints( 0, 3, 0, points ) );
        const UInt32 fiveStrand[] = { 4, 6, 8 };                                                         // 5 points at 0.5: round( 2.5 ) = 3 points at 0 2 4
        ASSERT_TRUE( points == List( fiveStrand, 3 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hair: The document form round trips and every damage is refused by name" )
    try
    {
        CHairStrandsDefinition definition;
        definition.SetContent( MakeContent() );
        CORE::CDataNode tree;
        CORE::CString problem;
        ASSERT_TRUE( definition.Serialize( tree ) );
        ASSERT_TRUE( GUCEF_DATATYPE_OBJECT == tree.GetNodeType() && "hair" == tree.GetAttributeValueOrChildValueByName( "format" ).AsString() && "base64-le" == tree.GetAttributeValueOrChildValueByName( "encoding" ).AsString() );
        ASSERT_TRUE( 1 == tree.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 ) );

        // the guide flags are base64 of bytes, the first strand points 0 1 2 are 3 floats of 4 bytes each
        const CORE::CDataNode* groupNode = tree.FindChild( "groups" )->GetFirstChild();
        CDataNodeArrays::TUInt8Vector flags;
        ASSERT_TRUE( CDataNodeArrays::DecodeUInt8s( groupNode->GetAttributeValueOrChildValueByName( "guide" ).AsString(), flags ) && 12 == flags.size() && 1 == flags[ 3 ] && 0 == flags[ 4 ] );

        CHairStrandsDefinition read;
        ASSERT_TRUE( read.Deserialize( tree, problem ) );
        CORE::CDataNode again;
        ASSERT_TRUE( read.Serialize( again ) && again == tree );
        const CHairStrandsDefinition::SContent expected = MakeContent();
        const CHairStrandsDefinition::SContent& r = read.GetContent();
        ASSERT_TRUE( "synthetic" == r.name && "head" == r.nodeName && "scalp" == r.bindMesh && 1 == r.bindSubMesh && r.boneNames == expected.boneNames );
        ASSERT_TRUE( "baked" == r.bakedTexture && 2 == r.bakedTextureMinLod && "BezierBasis" == r.basisType && "VariableOrder" == r.curveType );
        ASSERT_TRUE( 1 == r.groups.size() && 3 == r.lods.size() );
        const CHairStrandsDefinition::SGroup& g = r.groups[ 0 ];
        const CHairStrandsDefinition::SGroup& e = expected.groups[ 0 ];
        ASSERT_TRUE( "front" == g.name && "hair_mat" == g.material && g.widthOverride && 0.002f == g.width && 1.5f == g.rootScale && 0.25f == g.tipScale && 0.5f == g.shadowDensity );
        ASSERT_TRUE( g.strandFirstPoint == e.strandFirstPoint && g.strandPointCount == e.strandPointCount && g.rootUVs == e.rootUVs && g.guide == e.guide );
        ASSERT_TRUE( g.points == e.points && g.widths == e.widths && g.colours == e.colours );
        ASSERT_TRUE( g.bindTriangles == e.bindTriangles && g.bindBarycentrics == e.bindBarycentrics && 2 == g.bindInfluences && g.bindJoints == e.bindJoints && g.bindWeights == e.bindWeights );
        ASSERT_TRUE( 4 == g.physics.GetAttributeValueOrChildValueByName( "iterations" ).AsUInt32( 0 ) && GUCEF_NULL != g.physics.FindChild( "solver" ) );
        ASSERT_TRUE( g.interpolation.GetAttributeValueOrChildValueByName( "pointRatio" ).AsString() == "0.5" );
        ASSERT_TRUE( 1 == r.lods[ 1 ].sourceLod && 0.7f == r.lods[ 1 ].curveDecimation && 0.7f == r.lods[ 1 ].vertexDecimation && 1.1f == r.lods[ 1 ].thicknessScale && 2.0f == r.lods[ 1 ].angularThreshold );
        ASSERT_TRUE( 3 == r.lods[ 2 ].sourceLod && !r.lods[ 2 ].visible && r.lods[ 0 ].visible );

        // the subsets of the level read back are the subsets of the definition that was written
        TUInt32Vector a, b;
        ASSERT_TRUE( definition.GetLodStrands( 0, 1, a ) && read.GetLodStrands( 0, 1, b ) && a == b );
        ASSERT_TRUE( definition.GetLodStrandPoints( 0, 5, 1, a ) && read.GetLodStrandPoints( 0, 5, 1, b ) && a == b );

        // an unbound groom has no bind data and no bind mesh
        CHairStrandsDefinition::SContent unbound = MakeContent();
        unbound.bindMesh = CORE::CString::Empty;
        unbound.bindSubMesh = -1;
        unbound.boneNames.clear();
        unbound.groups[ 0 ].bindTriangles.clear();
        unbound.groups[ 0 ].bindBarycentrics.clear();
        unbound.groups[ 0 ].bindJoints.clear();
        unbound.groups[ 0 ].bindWeights.clear();
        unbound.groups[ 0 ].bindInfluences = 0;
        CHairStrandsDefinition unboundDefinition;
        unboundDefinition.SetContent( unbound );
        CORE::CDataNode unboundTree;
        ASSERT_TRUE( unboundDefinition.Serialize( unboundTree ) );
        CHairStrandsDefinition unboundRead;
        ASSERT_TRUE( unboundRead.Deserialize( unboundTree, problem ) && !unboundRead.IsBound() && -1 == unboundRead.GetContent().bindSubMesh );

        // an array that is not base64 of whole values, a document of another format, an unknown encoding
        {
            CHairStrandsDefinition target;
            CORE::CDataNode damaged( tree );
            damaged.FindChild( "groups" )->GetFirstChild()->SetAttribute( "points", CORE::CString( "AACAPwAAAD8AACBBAA==" ) );
            ASSERT_FALSE( target.Deserialize( damaged, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "points" ) >= 0 );
            damaged.FindChild( "groups" )->GetFirstChild()->SetAttribute( "points", CORE::CString( "not base64 !!" ) );
            ASSERT_FALSE( target.Deserialize( damaged, problem ) );
            ASSERT_TRUE( target.GetContent().groups.empty() );                                           // unchanged when it fails
            CORE::CDataNode other( tree );
            other.SetAttribute( "format", CORE::CString( "cloth" ) );
            ASSERT_FALSE( target.Deserialize( other, problem ) );
            CORE::CDataNode encoding( tree );
            encoding.SetAttribute( "encoding", CORE::CString( "base64-be" ) );
            ASSERT_FALSE( target.Deserialize( encoding, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "base64-be" ) >= 0 );
        }
        // the sizes of the arrays are checked: a strand beyond the points, a cut weight list, a joint beyond the bone names, a bind without a mesh
        {
            CHairStrandsDefinition target;
            CORE::CDataNode fewer( tree );
            fewer.FindChild( "groups" )->GetFirstChild()->SetAttribute( "strandPointCount", CORE::CString( "AQAAAAEAAAA=" ) );      // 2 counts for 12 strands
            ASSERT_FALSE( target.Deserialize( fewer, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "strandPointCount" ) >= 0 );
            CHairStrandsDefinition::SContent beyondContent = MakeContent();
            beyondContent.groups[ 0 ].strandPointCount[ 11 ] = 7;
            CHairStrandsDefinition beyondDefinition;
            beyondDefinition.SetContent( beyondContent );
            CORE::CDataNode beyond;
            ASSERT_TRUE( beyondDefinition.Serialize( beyond ) );
            ASSERT_FALSE( target.Deserialize( beyond, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "beyond the points" ) >= 0 );
            CORE::CDataNode cut( tree );
            cut.FindChild( "groups" )->GetFirstChild()->SetAttribute( "bindWeights", CORE::CString( "AACAPw==" ) );
            ASSERT_FALSE( target.Deserialize( cut, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "bindInfluences" ) >= 0 );
            CHairStrandsDefinition::SContent shortBones = MakeContent();
            shortBones.boneNames.resize( 1 );
            CHairStrandsDefinition shortDefinition;
            shortDefinition.SetContent( shortBones );
            CORE::CDataNode shortTree;
            ASSERT_TRUE( shortDefinition.Serialize( shortTree ) );
            ASSERT_FALSE( target.Deserialize( shortTree, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "boneNames" ) >= 0 );
            CORE::CDataNode noMesh( tree );
            noMesh.SetAttribute( "bindMesh", CORE::CString::Empty );
            ASSERT_FALSE( target.Deserialize( noMesh, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "bind mesh" ) >= 0 );
            CORE::CDataNode noGroups( tree );
            noGroups.DelChild( "groups" );
            ASSERT_FALSE( target.Deserialize( noGroups, problem ) );
        }
        // a level that draws cards or meshes is a mesh of the scene: refused by name, as is an unknown geometry type and a fraction beyond 1
        {
            CHairStrandsDefinition target;
            CORE::CDataNode cards( tree );
            cards.FindChild( "lods" )->GetFirstChild()->SetAttribute( "geometryType", CORE::CString( "cards" ) );
            ASSERT_FALSE( target.Deserialize( cards, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "cards" ) >= 0 && problem.HasSubstr( "level 0" ) >= 0 );
            CORE::CDataNode meshes( tree );
            meshes.FindChild( "lods" )->GetFirstChild()->GetNext()->SetAttribute( "geometryType", CORE::CString( "meshes" ) );
            ASSERT_FALSE( target.Deserialize( meshes, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "meshes" ) >= 0 && problem.HasSubstr( "level 1" ) >= 0 );
            CORE::CDataNode unknown( tree );
            unknown.FindChild( "lods" )->GetFirstChild()->SetAttribute( "geometryType", CORE::CString( "ribbons" ) );
            ASSERT_FALSE( target.Deserialize( unknown, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "ribbons" ) >= 0 );
            CORE::CDataNode strands( tree );
            strands.FindChild( "lods" )->GetFirstChild()->SetAttribute( "geometryType", CORE::CString( "strands" ) );
            ASSERT_TRUE( target.Deserialize( strands, problem ) );
            CHairStrandsDefinition::SContent fraction = MakeContent();
            fraction.lods[ 1 ].curveDecimation = 1.5f;
            CHairStrandsDefinition fractionDefinition;
            fractionDefinition.SetContent( fraction );
            ASSERT_FALSE( fractionDefinition.IsValid( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "curveDecimation" ) >= 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
