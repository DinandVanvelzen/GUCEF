/*
 *  assetpluginUNREAL_TestApp: Tests of the groom reader, converter and the hair root binding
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

#include "gucef_test_framework.h"
#include "AssetConverterLib_CHairRootBinder.h"
#include "assetpluginUNREAL_CUnrealGroomConverter.h"
#include "assetpluginUNREAL_CUnrealGroomMeshImporter.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "TestUnrealGroom.h"
#include "TestUnrealWriter.h"
#include "TestUnrealSupport.h"
#include "TestUnrealBlueprintConverter.h"
#include "TestUnrealTexture.h"

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Writes the little endian hair description layout */
class CHairDescriptionWriter
{
    public:
    GUCEF::vector< UInt8 > bytes;

    void Int( Int32 value ) { const UInt8* p = reinterpret_cast< const UInt8* >( &value ); bytes.insert( bytes.end(), p, p + 4 ); }
    void Float( Float32 value ) { const UInt8* p = reinterpret_cast< const UInt8* >( &value ); bytes.insert( bytes.end(), p, p + 4 ); }
    void Text( const char* text ) { const Int32 n = (Int32) strlen( text ) + 1; Int( n ); bytes.insert( bytes.end(), text, text + n ); }

    /** An attribute of floats or ints (type 1 vec3, 2 vec2, 3 float, 4 int32) */
    void Values( const char* name, UInt32 type, UInt32 components, const Float32* floats, const Int32* ints, UInt32 count )
    {
        Text( name ); Int( (Int32) type ); Int( 1 ); Int( (Int32) count ); Int( 1 );
        Int( 1 ); Int( (Int32) ( 4 * components ) ); Int( (Int32) count );
        for ( UInt32 i=0; i<count * components; ++i )
        {
            if ( GUCEF_NULL != floats )
                Float( floats[ i ] );
            else
                Int( ints[ i ] );
        }
        for ( UInt32 c=0; c<components; ++c )
            Int( 0 );       // default value
        Int( 0 );           // flags
    }

    /** An attribute of names (type 6) */
    void Names( const char* name, const char* const* values, UInt32 count )
    {
        Text( name ); Int( 6 ); Int( 1 ); Int( (Int32) count ); Int( 1 );
        Int( 1 ); Int( (Int32) count );
        for ( UInt32 i=0; i<count; ++i )
            Text( values[ i ] );
        Text( "None" );
        Int( 0 );
    }
};

/** 3 strands: 2 points (group 0), 3 points (group 0, guide), 2 points (group 1); basis and curve type as given */
void
WriteHairDescription( CHairDescriptionWriter& w, const char* basis, const char* curve )
{
    const Float32 positions[ 21 ] = { 0,0,0, 0,0,1,  1,0,0, 1,0,1, 1,0,2,  2,0,0, 2,0,1 };
    const Float32 widths[ 7 ] = { 0.01f, 0.02f, 0.03f, 0.04f, 0.05f, 0.06f, 0.07f };
    const Float32 colours[ 21 ] = { 0.1f,0.2f,0.3f, 0,0,0, 0,0,0, 0,0,0, 0,0,0, 0,0,0, 0.4f,0.5f,0.6f };
    const Int32 counts[ 3 ] = { 2, 3, 2 };
    const Int32 groupIds[ 3 ] = { 0, 0, 1 };
    const Int32 guides[ 3 ] = { 0, 1, 0 };
    const Int32 ids[ 3 ] = { 7, 8, 9 };
    const Float32 rootUVs[ 6 ] = { 0.25f, 0.5f, 0.75f, 1.0f, 0.0f, 0.125f };
    const char* const groupNames[ 3 ] = { "front", "front", "back" };
    const char* const bases[ 3 ] = { basis, basis, basis };
    const char* const curves[ 3 ] = { curve, curve, curve };
    w.Int( 7 ); w.Int( 3 );
    w.Int( 7 ); w.Int( 3 );
    w.Values( "position", 1, 3, positions, GUCEF_NULL, 7 );
    w.Values( "groom_width", 3, 1, widths, GUCEF_NULL, 7 );
    w.Values( "groom_color", 1, 3, colours, GUCEF_NULL, 7 );
    w.Int( 3 ); w.Int( 8 );
    w.Values( "vertexcount", 4, 1, GUCEF_NULL, counts, 3 );
    w.Names( "groom_basis_type", bases, 3 );
    w.Names( "groom_curve_type", curves, 3 );
    w.Values( "groom_group_id", 4, 1, GUCEF_NULL, groupIds, 3 );
    w.Names( "groom_group_name", groupNames, 3 );
    w.Values( "groom_guide", 4, 1, GUCEF_NULL, guides, 3 );
    w.Values( "groom_id", 4, 1, GUCEF_NULL, ids, 3 );
    w.Values( "groom_root_uv", 2, 2, rootUVs, GUCEF_NULL, 3 );
    w.Int( 1 ); w.Int( 0 );
}

/** Two triangles in the plane z = 0 over the unit square; vertex 0, 1 on joint 0, vertex 2, 3 on joint 1 */
void
MakeSquare( ASSETCONVERTER::CAssetSubMesh& mesh, Float32 dx )
{
    const Float32 positions[ 12 ] = { 0,0,0, 1,0,0, 1,1,0, 0,1,0 };
    const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    mesh.positions.assign( positions, positions + 12 );
    for ( UInt32 v=0; v<4; ++v )
        mesh.positions[ v * 3 ] += dx;
    mesh.indices.assign( indices, indices + 6 );
    mesh.influencesPerVertex = 1;
    const UInt32 joints[ 4 ] = { 0, 0, 1, 1 };
    mesh.joints.assign( joints, joints + 4 );
    mesh.weights.assign( 4, 1.0f );
}

/** One triangle (0,0,0) (1,1,0) (-1,1,0) or the same corners moved to 'b' and 'c', all vertices on joint 0 */
void
MakeTriangle( ASSETCONVERTER::CAssetSubMesh& mesh, const Float32* b, const Float32* c )
{
    const Float32 positions[ 9 ] = { 0,0,0, b[ 0 ],b[ 1 ],b[ 2 ], c[ 0 ],c[ 1 ],c[ 2 ] };
    const UInt32 indices[ 3 ] = { 0, 1, 2 };
    mesh.positions.assign( positions, positions + 9 );
    mesh.indices.assign( indices, indices + 3 );
    mesh.influencesPerVertex = 1;
    mesh.joints.assign( 3, 0 );
    mesh.weights.assign( 3, 1.0f );
}

/** Whether three floats are the unit direction of (x, y, z) */
bool
IsDirection( const Float32* v, Float64 x, Float64 y, Float64 z )
{
    const Float64 length = sqrt( x * x + y * y + z * z );
    return fabs( v[ 0 ] - x / length ) < 1e-4 && fabs( v[ 1 ] - y / length ) < 1e-4 && fabs( v[ 2 ] - z / length ) < 1e-4;
}

bool
IsNear( Float32 a, Float32 b )
{
    return fabs( a - b ) < 1e-5f;
}


static CTestType T( const char* name ) { return CTestType( name ); }
static CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

/** The tag of an array of structs and the opening of its elements (the tag of the elements is part of the old layout only) */
static CTestPropertyWriter::SOpen
BeginStructArray( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* structName, Int32 count, CTestPropertyWriter::SOpen& inner )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", StructType( structName ) ) );
    b.I32( count );
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( name, structName );
    return o;
}

static void
EndStructArray( CTestPropertyWriter& p, const CTestPropertyWriter::SOpen& o, const CTestPropertyWriter::SOpen& inner )
{
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
}

/** One element of HairGroupsLOD: the levels as geometry types, screen size 1 / (level + 1) */
static void
WriteLodEntry( CTestPackageWriter& writer, CTestPropertyWriter& p, CTestByteWriter& b, const char* const* types, Int32 count )
{
    CTestPropertyWriter::SOpen inner;
    CTestPropertyWriter::SOpen o = BeginStructArray( p, b, "LODs", "HairLODSettings", count, inner );
    for ( Int32 l=0; l<count; ++l )
    {
        CTestPropertyWriter::SOpen a = p.Begin( "ScreenSize", T( "FloatProperty" ) ); b.F32( 1.0f / (Float32) ( l + 1 ) ); p.End( a );
        a = p.Begin( "GeometryType", T( "ByteProperty", T( "EGroomGeometryType" ) ) ); writer.names.WriteName( b, CORE::CString( "EGroomGeometryType::" ) + types[ l ] ); p.End( a );
        p.None();
    }
    EndStructArray( p, o, inner );
    p.None();
}

/** One element of HairGroupsCards or HairGroupsMeshes */
static void
WriteSource( CTestPackageWriter& writer, CTestPropertyWriter& p, CTestByteWriter& b, Int32 group, Int32 lod, Int32 meshImport )
{
    CTestPropertyWriter::SOpen a = p.Begin( "GroupIndex", T( "IntProperty" ) ); b.I32( group ); p.End( a );
    a = p.Begin( "LODIndex", T( "IntProperty" ) ); b.I32( lod ); p.End( a );
    a = p.Begin( "ImportedMesh", T( "ObjectProperty" ) ); b.I32( meshImport ); p.End( a );
    a = p.Begin( "MaterialSlotName", T( "NameProperty" ) ); writer.names.WriteName( b, "HairSlot" ); p.End( a );
    p.None();
}

/**
 *  A GroomAsset of 2 hair groups (the strands of WriteHairDescription). Level table: group 0 has cards at level 0 and helmet meshes at
 *  level 1; group 1 has cards at both. Sources: cards for (0, 0) and (1, 0); helmet meshes for (0, 1) and (1, 1); a card for level 5
 *  and one for group 4, that the groom cannot carry; a helmet mesh for (0, 0), a level that is cards in the group and in the table, which
 *  the engine does not draw. Group 0 uses the material slot HairSlot.
 */
static void
BuildGroomPackage( GUCEF::vector< UInt8 >& bytes )
{
    CHairDescriptionWriter description;
    WriteHairDescription( description, "NoBasis", "Linear" );
    GUCEF::vector< UInt8 > compressed;
    BuildStoredCompressedBuffer( description.bytes, compressed );

    CTestPackageWriter writer( -9, 522, 1018 );
    writer.packageName = "/Game/Hair/Groom_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/HairStrandsCore" );
    writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "GroomAsset" );
    const Int32 meshPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Hair/SM_Cards" );
    const Int32 meshImport = writer.AddImport( "/Script/Engine", "StaticMesh", meshPackage, "SM_Cards" );
    const UInt32 payload = writer.AddPayload( compressed, false );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen inner;
    CTestPropertyWriter::SOpen o = BeginStructArray( p, body, "HairGroupsInfo", "HairGroupsInfo", 2, inner );
    for ( Int32 g=0; g<2; ++g )
    {
        CTestPropertyWriter::SOpen a = p.Begin( "GroupID", T( "IntProperty" ) ); body.I32( g ); p.End( a );
        p.None();
    }
    EndStructArray( p, o, inner );

    o = BeginStructArray( p, body, "HairGroupsRendering", "HairGroupsRendering", 2, inner );
    for ( Int32 g=0; g<2; ++g )
    {
        CTestPropertyWriter::SOpen a = p.Begin( "MaterialSlotName", T( "NameProperty" ) ); writer.names.WriteName( body, 0 == g ? "HairSlot" : "OtherSlot" ); p.End( a );
        p.None();
    }
    EndStructArray( p, o, inner );

    o = BeginStructArray( p, body, "HairGroupsLOD", "HairGroupsLOD", 2, inner );
    {
        const char* const group0[ 2 ] = { "Cards", "Meshes" };
        const char* const group1[ 2 ] = { "Cards", "Cards" };
        WriteLodEntry( writer, p, body, group0, 2 );
        WriteLodEntry( writer, p, body, group1, 2 );
    }
    EndStructArray( p, o, inner );

    o = BeginStructArray( p, body, "HairGroupsCards", "HairGroupsCardsSourceDescription", 4, inner );
    WriteSource( writer, p, body, 0, 0, meshImport );
    WriteSource( writer, p, body, 1, 0, meshImport );
    WriteSource( writer, p, body, 0, 5, meshImport );
    WriteSource( writer, p, body, 4, 0, meshImport );
    EndStructArray( p, o, inner );

    o = BeginStructArray( p, body, "HairGroupsMeshes", "HairGroupsMeshesSourceDescription", 3, inner );
    WriteSource( writer, p, body, 0, 0, meshImport );
    WriteSource( writer, p, body, 0, 1, meshImport );
    WriteSource( writer, p, body, 1, 1, meshImport );
    EndStructArray( p, o, inner );

    o = BeginStructArray( p, body, "HairGroupsMaterials", "HairGroupsMaterial", 1, inner );
    {
        CTestPropertyWriter::SOpen a = p.Begin( "Material", T( "ObjectProperty" ) ); body.I32( 0 ); p.End( a );
        a = p.Begin( "SlotName", T( "NameProperty" ) ); writer.names.WriteName( body, "HairSlot" ); p.End( a );
        p.None();
    }
    EndStructArray( p, o, inner );
    p.None();
    const Int64 scriptEnd = (Int64) body.Size();
    for ( UInt32 b=0; b<6; ++b )
        body.U8( 0 );
    body.U8( 1 );
    writer.WriteEditorBulkData( body, payload );
    writer.AddExport( -2, 0, "Groom_Test", body, scriptEnd );
    writer.Build( bytes );
}

/** Whether the submesh carries 8 skin influences per vertex */
static bool
IsInsideSkinnedHead( const ASSETCONVERTER::CAssetSubMesh& subMesh )
{
    return subMesh.influencesPerVertex == 8 && subMesh.joints.size() == (size_t) subMesh.GetVertexCount() * 8 && subMesh.weights.size() == subMesh.joints.size();
}


/** The report items of a kind whose message holds the text */
static UInt32
CountItems( const ASSETCONVERTER::CConversionReport& report, ASSETCONVERTER::TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const ASSETCONVERTER::CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

/** Reads the groom of a package file of the work folder */
static bool
ReadGroom( const char* file, CUnrealGroomReader& groom )
{
    CUnrealPackage package;
    CORE::CString error;
    return package.Open( WorkVfsPath( file ) ) && groom.Read( package, 0, GUCEF_NULL, GUCEF_NULL, error );
}

/** A head: the unit square of MakeSquare, its two triangles skinned by joint 0 (vertices 0, 1) and joint 1 (vertices 2, 3) */
static void
AddHead( ASSETCONVERTER::CAssetScene& scene )
{
    ASSETCONVERTER::CAssetMesh head;
    head.name = "head";
    ASSETCONVERTER::CAssetSubMesh subMesh;
    MakeSquare( subMesh, 0.0f );
    head.subMeshes.push_back( subMesh );
    scene.meshes.push_back( head );
}

}

/*-------------------------------------------------------------------------*/

void
PerformUnrealGroomTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Groom: hair description of 3 strands in 2 groups with guides, root UVs and colours" )
        try
        {
            CHairDescriptionWriter w;
            WriteHairDescription( w, "NoBasis", "Linear" );
            CUnrealGroomReader reader;
            CORE::CString error;
            ASSERT_TRUE( reader.ReadHairDescription( &w.bytes[ 0 ], w.bytes.size(), error ) );
            ASSERT_TRUE( 7 == reader.GetVertexCount() && 3 == reader.GetStrandCount() );
            ASSERT_TRUE( 21 == reader.GetPositions().size() && IsNear( reader.GetPositions()[ 14 ], 2.0f ) );
            ASSERT_TRUE( 7 == reader.GetWidths().size() && IsNear( reader.GetWidths()[ 6 ], 0.07f ) );
            ASSERT_TRUE( 21 == reader.GetColours().size() && IsNear( reader.GetColours()[ 20 ], 0.6f ) );
            ASSERT_TRUE( 3 == reader.GetStrandVertexCounts()[ 1 ] && 1 == reader.GetStrandGroupIds()[ 2 ] && 1 == reader.GetStrandGuides()[ 1 ] );
            ASSERT_TRUE( 6 == reader.GetRootUVs().size() && IsNear( reader.GetRootUVs()[ 5 ], 0.125f ) );
            ASSERT_TRUE( 3 == reader.GetStrandGroupNames().size() && "back" == reader.GetStrandGroupNames()[ 2 ] );
            ASSERT_TRUE( 1 == reader.GetBasisTypes().size() && 1 == reader.GetBasisTypes().count( "NoBasis" ) && 1 == reader.GetCurveTypes().count( "Linear" ) );
            ASSERT_TRUE( 1 == reader.GetIgnoredAttributes().size() && "strand/groom_id" == reader.GetIgnoredAttributes()[ 0 ] );

            // damaged forms: cut off, a trailing byte, a wrong vertex count per strand
            ASSERT_FALSE( reader.ReadHairDescription( &w.bytes[ 0 ], w.bytes.size() - 3, error ) );
            CHairDescriptionWriter longer;
            WriteHairDescription( longer, "NoBasis", "Linear" );
            longer.bytes.push_back( 0 );
            ASSERT_FALSE( reader.ReadHairDescription( &longer.bytes[ 0 ], longer.bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "follow the attributes" ) >= 0 );
            CHairDescriptionWriter wrongCount;
            WriteHairDescription( wrongCount, "NoBasis", "Linear" );
            wrongCount.bytes[ 0 ] = 8;
            ASSERT_FALSE( reader.ReadHairDescription( &wrongCount.bytes[ 0 ], wrongCount.bytes.size(), error ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Groom: Bezier curves of variable order are refused by name" )
        try
        {
            CHairDescriptionWriter w;
            WriteHairDescription( w, "BezierBasis", "VariableOrder" );
            CUnrealGroomReader reader;
            CORE::CString error;
            ASSERT_TRUE( reader.ReadHairDescription( &w.bytes[ 0 ], w.bytes.size(), error ) );
            ASSETCONVERTER::CAssetScene scene;
            ASSETCONVERTER::CConversionReport report;
            Int32 groomIndex = 0;
            ASSERT_FALSE( CUnrealGroomConverter::AddGroom( reader, GUCEF_NULL, -1, -1, -1, -1, GUCEF_NULL, scene, report, groomIndex ) );
            ASSERT_TRUE( -1 == groomIndex && scene.grooms.empty() );
            ASSERT_TRUE( CUnrealGroomConverter::GeometryTypeOf( "EGroomGeometryType::Cards" ) == "cards" && CUnrealGroomConverter::GeometryTypeOf( "EGroomGeometryType::Other" ).IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Hair root binder: closest triangle, barycentrics, blended weights and template transfer" )
        try
        {
            ASSETCONVERTER::CAssetSubMesh target;
            MakeSquare( target, 0.0f );
            ASSETCONVERTER::CHairRootBinder binder;
            CORE::CString problem;
            ASSERT_TRUE( binder.SetTarget( target, GUCEF_NULL, problem ) );
            // (0.75, 0.25, 0.5) lies over triangle 0 at barycentrics (0.25, 0.5, 0.25), 0.5 above it
            const Float32 points[ 3 ] = { 0.75f, 0.25f, 0.5f };
            ASSETCONVERTER::CHairRootBinder::TFloatVector roots( points, points + 3 );
            ASSETCONVERTER::CHairRootBinder::TUInt32Vector triangles, joints;
            ASSETCONVERTER::CHairRootBinder::TFloatVector bary, weights, moved, distances;
            ASSERT_TRUE( binder.Bind( roots, 2, triangles, bary, joints, weights, moved, distances, problem ) );
            ASSERT_TRUE( 0 == triangles[ 0 ] && IsNear( bary[ 0 ], 0.25f ) && IsNear( bary[ 1 ], 0.5f ) && IsNear( bary[ 2 ], 0.25f ) );
            ASSERT_TRUE( 0 == joints[ 0 ] && IsNear( weights[ 0 ], 0.75f ) && 1 == joints[ 1 ] && IsNear( weights[ 1 ], 0.25f ) );
            ASSERT_TRUE( IsNear( distances[ 0 ], 0.5f ) && IsNear( moved[ 2 ], 0.5f ) );

            // a source of the same topology 2 units along x: the point is carried by the frame of its triangle
            ASSETCONVERTER::CAssetSubMesh source;
            MakeSquare( source, -2.0f );
            const Float32 onSource[ 3 ] = { -1.25f, 0.25f, 0.5f };
            roots.assign( onSource, onSource + 3 );
            ASSERT_TRUE( binder.SetTarget( target, &source, problem ) );
            ASSERT_TRUE( binder.Bind( roots, 2, triangles, bary, joints, weights, moved, distances, problem ) );
            ASSERT_TRUE( IsNear( moved[ 0 ], 0.75f ) && IsNear( moved[ 1 ], 0.25f ) && IsNear( moved[ 2 ], 0.5f ) );

            // refusals: another topology, a target without influences
            ASSETCONVERTER::CAssetSubMesh other;
            MakeSquare( other, 0.0f );
            other.indices.resize( 3 );
            ASSERT_FALSE( binder.SetTarget( target, &other, problem ) );
            other.influencesPerVertex = 0;
            ASSERT_FALSE( binder.SetTarget( other, GUCEF_NULL, problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Hair root binder: normals and tangents follow the deformation gradient of the root triangle (non-uniform scale and shear)" )
        try
        {
            // source triangle (0,0,0) (1,1,0) (-1,1,0); the target stretches the first edge to (3,1,0.5): a non-uniform scale plus shear and a tilt
            const Float32 sourceB[ 3 ] = { 1, 1, 0 }, sourceC[ 3 ] = { -1, 1, 0 };
            const Float32 targetB[ 3 ] = { 3, 1, 0.5f }, targetC[ 3 ] = { -1, 1, 0 };
            ASSETCONVERTER::CAssetSubMesh source, target;
            MakeTriangle( source, sourceB, sourceC );
            MakeTriangle( target, targetB, targetC );

            // the target normal is (3,1,.5) x (-1,1,0) = (-.5,-.5,4); a tangent (1,0,0) = .5 first edge - .5 second edge carries to .5 (3,1,.5) - .5 (-1,1,0) = (2,0,.25)
            Float32 normal[ 3 ] = { 0, 0, 1 };
            Float32 tangent[ 3 ] = { 1, 0, 0 };
            ASSERT_TRUE( ASSETCONVERTER::CHairRootBinder::TransferDirections( source, target, 0, normal, tangent ) );
            ASSERT_TRUE( IsDirection( normal, -0.5, -0.5, 4.0 ) );
            ASSERT_TRUE( IsDirection( tangent, 2.0, 0.0, 0.25 ) );

            // a tilted normal (0,.6,.8) with the tangents (1,0,0) and (0,.8,-.6) of its plane: the carried normal stays perpendicular to the carried tangents
            // (0,.8,-.6) = .4 first edge + .4 second edge - .6 normal, carried to .4 (3,1,.5) + .4 (-1,1,0) - .6 n' with n' the unit target normal
            Float32 tiltedNormal[ 3 ] = { 0.0f, 0.6f, 0.8f };
            Float32 tangentA[ 3 ] = { 1, 0, 0 };
            Float32 tangentB[ 3 ] = { 0.0f, 0.8f, -0.6f };
            ASSERT_TRUE( ASSETCONVERTER::CHairRootBinder::TransferDirections( source, target, 0, tiltedNormal, GUCEF_NULL ) );
            ASSERT_TRUE( ASSETCONVERTER::CHairRootBinder::TransferDirections( source, target, 0, GUCEF_NULL, tangentA ) );
            ASSERT_TRUE( ASSETCONVERTER::CHairRootBinder::TransferDirections( source, target, 0, GUCEF_NULL, tangentB ) );
            const Float64 targetNormalLength = sqrt( 0.25 + 0.25 + 16.0 );
            ASSERT_TRUE( IsDirection( tangentA, 2.0, 0.0, 0.25 ) );
            ASSERT_TRUE( IsDirection( tangentB, 0.4 * 3.0 + 0.4 * -1.0 - 0.6 * ( -0.5 / targetNormalLength ), 0.4 * 1.0 + 0.4 * 1.0 - 0.6 * ( -0.5 / targetNormalLength ), 0.4 * 0.5 - 0.6 * ( 4.0 / targetNormalLength ) ) );
            ASSERT_TRUE( fabs( tiltedNormal[ 0 ] * tangentA[ 0 ] + tiltedNormal[ 1 ] * tangentA[ 1 ] + tiltedNormal[ 2 ] * tangentA[ 2 ] ) < 1e-5 );
            ASSERT_TRUE( fabs( tiltedNormal[ 0 ] * tangentB[ 0 ] + tiltedNormal[ 1 ] * tangentB[ 1 ] + tiltedNormal[ 2 ] * tangentB[ 2 ] ) < 1e-5 );
            ASSERT_TRUE( fabs( tiltedNormal[ 0 ] * tiltedNormal[ 0 ] + tiltedNormal[ 1 ] * tiltedNormal[ 1 ] + tiltedNormal[ 2 ] * tiltedNormal[ 2 ] - 1.0 ) < 1e-5 );

            // the tangent comes out orthogonal to the normal and of unit length
            Float32 n2[ 3 ] = { 0, 0, 1 };
            Float32 t2[ 3 ] = { 1, 0, 0.5f };
            ASSERT_TRUE( ASSETCONVERTER::CHairRootBinder::TransferDirections( source, target, 0, n2, t2 ) );
            ASSERT_TRUE( fabs( n2[ 0 ] * t2[ 0 ] + n2[ 1 ] * t2[ 1 ] + n2[ 2 ] * t2[ 2 ] ) < 1e-5 );
            ASSERT_TRUE( fabs( t2[ 0 ] * t2[ 0 ] + t2[ 1 ] * t2[ 1 ] + t2[ 2 ] * t2[ 2 ] - 1.0 ) < 1e-5 );

            // identity: nothing moves; a normal or a tangent alone is carried; a degenerate triangle leaves the directions as they are
            Float32 n3[ 3 ] = { 0, 0, 1 };
            Float32 t3[ 3 ] = { 1, 0, 0 };
            ASSERT_TRUE( ASSETCONVERTER::CHairRootBinder::TransferDirections( source, source, 0, n3, t3 ) );
            ASSERT_TRUE( IsDirection( n3, 0, 0, 1 ) && IsDirection( t3, 1, 0, 0 ) );
            Float32 onlyTangent[ 3 ] = { 1, 0, 0 };
            ASSERT_TRUE( ASSETCONVERTER::CHairRootBinder::TransferDirections( source, target, 0, GUCEF_NULL, onlyTangent ) );
            ASSERT_TRUE( IsDirection( onlyTangent, 2.0, 0.0, 0.25 ) );
            ASSETCONVERTER::CAssetSubMesh line;
            const Float32 lineB[ 3 ] = { 1, 0, 0 }, lineC[ 3 ] = { 2, 0, 0 };
            MakeTriangle( line, lineB, lineC );
            Float32 n4[ 3 ] = { 0, 0, 1 };
            Float32 t4[ 3 ] = { 1, 0, 0 };
            ASSERT_FALSE( ASSETCONVERTER::CHairRootBinder::TransferDirections( source, line, 0, n4, t4 ) );
            ASSERT_TRUE( IsDirection( n4, 0, 0, 1 ) && IsDirection( t4, 1, 0, 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Groom: cards and helmet meshes of a GroomAsset package are imported per group and level, bound per vertex to the head, and the sources the groom cannot carry are refused by name" )
        try
        {
            GUCEF::vector< UInt8 > groomBytes, meshBytes;
            BuildGroomPackage( groomBytes );
            BuildSyntheticStaticMeshPackage( "/Game/Hair/SM_Cards", "SM_Cards", meshBytes );
            ASSERT_TRUE( WriteWorkFile( "groomtest/Content/Hair/Groom_Test.uasset", groomBytes ) );
            ASSERT_TRUE( WriteWorkFile( "groomtest/Content/Hair/SM_Cards.uasset", meshBytes ) );
            CUnrealObjectPathResolver resolver;
            resolver.AddPackage( "/Game/Hair/SM_Cards", WorkVfsPath( "groomtest/Content/Hair/SM_Cards.uasset" ) );

            CUnrealGroomReader groom;
            ASSERT_TRUE( ReadGroom( "groomtest/Content/Hair/Groom_Test.uasset", groom ) );
            ASSERT_TRUE( 3 == groom.GetStrandCount() );

            ASSETCONVERTER::CAssetScene scene;
            ASSETCONVERTER::CConversionReport report;
            AddHead( scene );
            Int32 groomIndex = -1;
            ASSERT_TRUE( CUnrealGroomConverter::AddGroom( groom, GUCEF_NULL, 0, 0, 0, -1, GUCEF_NULL, scene, report, groomIndex ) );
            ASSERT_TRUE( 0 == groomIndex && 2 == scene.grooms[ 0 ].groups.size() && 2 == scene.grooms[ 0 ].lods.size() );
            ASSERT_TRUE( "cards" == scene.grooms[ 0 ].lods[ 0 ].geometryType && "meshes" == scene.grooms[ 0 ].lods[ 1 ].geometryType );
            ASSERT_TRUE( -1 == scene.grooms[ 0 ].lods[ 0 ].groupMeshes[ 0 ] && 0 == CountItems( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "" ) );

            CUnrealGroomMeshImporter::SBinding binding;
            binding.mesh = 0;
            binding.subMesh = 0;
            binding.skin = 0;
            const UInt32 placed = CUnrealGroomMeshImporter::AddMeshes( groom, groomIndex, binding, resolver, GUCEF_NULL, scene, report );

            // the cards of both groups at level 0 and the helmet mesh of group 0 at level 1; one mesh in the scene besides the head, imported once
            ASSERT_TRUE( 3 == placed );
            ASSERT_TRUE( 2 == scene.meshes.size() );
            const ASSETCONVERTER::CAssetGroom& placedGroom = scene.grooms[ 0 ];
            ASSERT_TRUE( 1 == placedGroom.lods[ 0 ].groupMeshes[ 0 ] && 1 == placedGroom.lods[ 0 ].groupMeshes[ 1 ] );
            ASSERT_TRUE( 1 == placedGroom.lods[ 1 ].groupMeshes[ 0 ] && -1 == placedGroom.lods[ 1 ].groupMeshes[ 1 ] );
            CORE::CString problem;
            ASSERT_TRUE( placedGroom.IsValid( problem ) );

            // every vertex has the 8 influences of the head, and the mesh nodes carry the skin
            const ASSETCONVERTER::CAssetSubMesh& card = scene.meshes[ 1 ].subMeshes[ 0 ];
            ASSERT_TRUE( card.GetVertexCount() > 0 && IsInsideSkinnedHead( card ) );
            for ( size_t v=0; v<card.GetVertexCount(); ++v )
            {
                Float32 sum = 0.0f;
                for ( UInt32 i=0; i<8; ++i )
                    sum += card.weights[ v * 8 + i ];
                ASSERT_TRUE( IsNear( sum, 1.0f ) );
            }
            UInt32 skinned = 0;
            for ( size_t n=0; n<scene.nodes.size(); ++n )
                if ( 1 == scene.nodes[ n ].mesh && 0 == scene.nodes[ n ].skin )
                    ++skinned;
            ASSERT_TRUE( skinned > 0 );

            // refusals by name: level 5 beyond the table, group 4, and the helmet mesh of group 1 whose own level is cards
            ASSERT_TRUE( 1 == CountItems( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "level 5 of group 0, the level table of the groom" ) );
            ASSERT_TRUE( 1 == CountItems( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "names group 4" ) );
            ASSERT_TRUE( 1 == CountItems( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "gives meshes for level 1 of group 1" ) );
            ASSERT_TRUE( 0 == CountItems( report, ASSETCONVERTER::REPORTITEM_ERROR, "" ) );

            // a source for a level that draws another geometry in the asset is not drawn by the engine: information, not a refusal
            ASSERT_TRUE( 1 == CountItems( report, ASSETCONVERTER::REPORTITEM_INFO, "the engine does not draw the source at that level" ) );
            ASSERT_TRUE( 0 == CountItems( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "gives meshes for level 0 of group 0" ) );

            // the same groom without a binding: the mesh is imported and not skinned
            ASSETCONVERTER::CAssetScene freeScene;
            ASSETCONVERTER::CConversionReport freeReport;
            Int32 freeIndex = -1;
            ASSERT_TRUE( CUnrealGroomConverter::AddGroom( groom, GUCEF_NULL, -1, -1, -1, -1, GUCEF_NULL, freeScene, freeReport, freeIndex ) );
            ASSERT_TRUE( 3 == CUnrealGroomMeshImporter::AddMeshes( groom, freeIndex, CUnrealGroomMeshImporter::SBinding(), resolver, GUCEF_NULL, freeScene, freeReport ) );
            ASSERT_TRUE( 1 == freeScene.meshes.size() && !IsInsideSkinnedHead( freeScene.meshes[ 0 ].subMeshes[ 0 ] ) );

            // without the mesh in the pack nothing is placed and the source is named
            CUnrealObjectPathResolver empty;
            ASSETCONVERTER::CAssetScene bareScene;
            ASSETCONVERTER::CConversionReport bareReport;
            Int32 bareIndex = -1;
            ASSERT_TRUE( CUnrealGroomConverter::AddGroom( groom, GUCEF_NULL, -1, -1, -1, -1, GUCEF_NULL, bareScene, bareReport, bareIndex ) );
            ASSERT_TRUE( 0 == CUnrealGroomMeshImporter::AddMeshes( groom, bareIndex, CUnrealGroomMeshImporter::SBinding(), empty, GUCEF_NULL, bareScene, bareReport ) );
            ASSERT_TRUE( bareReport.GetEntries().size() > 0 && CountItems( bareReport, ASSETCONVERTER::REPORTITEM_SKIPPED, "is not in the pack: not imported" ) >= 1 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        DeleteWorkFile( "groomtest/Content/Hair/Groom_Test.uasset" );
        DeleteWorkFile( "groomtest/Content/Hair/SM_Cards.uasset" );
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Groom: cards carried from a template head with a non-uniform scaled, sheared root triangle get normals and tangents of the deformed surface" )
        try
        {
            GUCEF::vector< UInt8 > groomBytes, meshBytes;
            BuildGroomPackage( groomBytes );
            BuildSyntheticStaticMeshPackage( "/Game/Hair/SM_Cards", "SM_Cards", meshBytes );
            ASSERT_TRUE( WriteWorkFile( "groomtest/Content/Hair/Groom_Test.uasset", groomBytes ) );
            ASSERT_TRUE( WriteWorkFile( "groomtest/Content/Hair/SM_Cards.uasset", meshBytes ) );
            CUnrealObjectPathResolver resolver;
            resolver.AddPackage( "/Game/Hair/SM_Cards", WorkVfsPath( "groomtest/Content/Hair/SM_Cards.uasset" ) );
            CUnrealGroomReader groom;
            ASSERT_TRUE( ReadGroom( "groomtest/Content/Hair/Groom_Test.uasset", groom ) );

            // a head of one triangle: the template (0,0,0) (1,1,0) (-1,1,0) and the character with the first corner moved to (3,1,0.5)
            const Float32 sourceB[ 3 ] = { 1, 1, 0 }, sourceC[ 3 ] = { -1, 1, 0 };
            const Float32 targetB[ 3 ] = { 3, 1, 0.5f }, targetC[ 3 ] = { -1, 1, 0 };
            ASSETCONVERTER::CAssetSubMesh source;
            MakeTriangle( source, sourceB, sourceC );
            ASSETCONVERTER::CAssetScene scene;
            ASSETCONVERTER::CAssetMesh head;
            head.name = "head";
            head.subMeshes.resize( 1 );
            MakeTriangle( head.subMeshes[ 0 ], targetB, targetC );
            scene.meshes.push_back( head );
            ASSETCONVERTER::CConversionReport report;
            Int32 groomIndex = -1;
            ASSERT_TRUE( CUnrealGroomConverter::AddGroom( groom, GUCEF_NULL, -1, -1, -1, -1, GUCEF_NULL, scene, report, groomIndex ) );

            // the cards of the package have the normal (0,0,1), the tangent (1,0,0) and a handedness sign on every vertex: the reference is the unbound import
            ASSETCONVERTER::CAssetScene freeScene;
            ASSETCONVERTER::CConversionReport freeReport;
            Int32 freeIndex = -1;
            ASSERT_TRUE( CUnrealGroomConverter::AddGroom( groom, GUCEF_NULL, -1, -1, -1, -1, GUCEF_NULL, freeScene, freeReport, freeIndex ) );
            ASSERT_TRUE( CUnrealGroomMeshImporter::AddMeshes( groom, freeIndex, CUnrealGroomMeshImporter::SBinding(), resolver, GUCEF_NULL, freeScene, freeReport ) > 0 );
            const ASSETCONVERTER::CAssetSubMesh& reference = freeScene.meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( reference.GetVertexCount() > 0 && reference.normals.size() == reference.GetVertexCount() * 3 && reference.tangents.size() == reference.GetVertexCount() * 4 );
            ASSERT_TRUE( IsDirection( &reference.normals[ 0 ], 0, 0, 1 ) && IsDirection( &reference.tangents[ 0 ], 1, 0, 0 ) );

            CUnrealGroomMeshImporter::SBinding binding;
            binding.mesh = 0;
            binding.subMesh = 0;
            binding.skin = 0;
            binding.source = &source;
            ASSERT_TRUE( CUnrealGroomMeshImporter::AddMeshes( groom, groomIndex, binding, resolver, GUCEF_NULL, scene, report ) > 0 );
            const ASSETCONVERTER::CAssetSubMesh& card = scene.meshes[ 1 ].subMeshes[ 0 ];
            ASSERT_TRUE( card.GetVertexCount() == reference.GetVertexCount() );
            for ( size_t v=0; v<card.GetVertexCount(); ++v )
            {
                // every vertex sits on the one triangle: the unit normal of the deformed surface, the tangent (1,0,0) = .5 first edge - .5 second edge carried to (2,0,.25)
                ASSERT_TRUE( IsDirection( &card.normals[ v * 3 ], -0.5, -0.5, 4.0 ) );
                ASSERT_TRUE( IsDirection( &card.tangents[ v * 4 ], 2.0, 0.0, 0.25 ) );
                ASSERT_TRUE( fabs( card.normals[ v * 3 ] * card.tangents[ v * 4 ] + card.normals[ v * 3 + 1 ] * card.tangents[ v * 4 + 1 ] + card.normals[ v * 3 + 2 ] * card.tangents[ v * 4 + 2 ] ) < 1e-5 );
                ASSERT_TRUE( card.tangents[ v * 4 + 3 ] == reference.tangents[ v * 4 + 3 ] );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        DeleteWorkFile( "groomtest/Content/Hair/Groom_Test.uasset" );
        DeleteWorkFile( "groomtest/Content/Hair/SM_Cards.uasset" );
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Groom: the material of a group, the baked groom texture and the highlights mask are imported, and a texture that is not in the pack is a warning" )
        try
        {
            GUCEF::vector< UInt8 > groomBytes, textureBytes;
            BuildGroomPackage( groomBytes );
            BuildSyntheticTexturePackage( 4, 2, textureBytes );
            ASSERT_TRUE( WriteWorkFile( "groomtest/Content/Hair/Groom_Test.uasset", groomBytes ) );
            ASSERT_TRUE( WriteWorkFile( "groomtest/Content/Textures/T_Test.uasset", textureBytes ) );
            CUnrealObjectPathResolver resolver;
            resolver.AddPackage( "/Game/Textures/T_Test", WorkVfsPath( "groomtest/Content/Textures/T_Test.uasset" ) );

            CUnrealGroomReader groom;
            ASSERT_TRUE( ReadGroom( "groomtest/Content/Hair/Groom_Test.uasset", groom ) );
            ASSETCONVERTER::CAssetScene scene;
            ASSETCONVERTER::CConversionReport report;
            Int32 groomIndex = -1;
            ASSERT_TRUE( CUnrealGroomConverter::AddGroom( groom, GUCEF_NULL, -1, -1, -1, -1, GUCEF_NULL, scene, report, groomIndex ) );
            ASSERT_TRUE( "HairSlot" == scene.grooms[ 0 ].groups[ 0 ].extras.GetAttributeValue( "materialSlot" ).AsString() );

            // the material of the group: a path that is not in the pack gives the default material named after the slot, with a warning
            scene.grooms[ 0 ].groups[ 0 ].extras.SetAttribute( "material", "/Game/Hair/M_Hair.M_Hair" );
            CUnrealGroomMeshImporter::AddMaterials( groomIndex, resolver, scene, report );
            ASSERT_TRUE( 1 == scene.materials.size() && "HairSlot" == scene.materials[ 0 ].name );
            ASSERT_TRUE( 0 == scene.grooms[ 0 ].groups[ 0 ].extras.GetAttributeValue( "materialIndex" ).AsInt32() );
            ASSERT_TRUE( !scene.grooms[ 0 ].groups[ 1 ].extras.IsAttribute( "materialIndex" ) );
            ASSERT_TRUE( 1 == CountItems( report, ASSETCONVERTER::REPORTITEM_WARNING, "M_Hair.M_Hair is not in the pack" ) );

            // the baked texture is converted into the scene; the mask that is not in the pack is named and leaves the groom without it
            const CORE::CString folder = WorkVfsPath( "groomtest/out" );
            CUnrealGroomMeshImporter::AddTextures( groomIndex, "/Game/Textures/T_Test.T_Test", "/Game/Textures/T_Mask.T_Mask", resolver, GUCEF_NULL, folder, scene, report );
            ASSERT_TRUE( 1 == scene.textures.size() && 0 == scene.grooms[ 0 ].bakedTexture );
            ASSERT_FALSE( scene.grooms[ 0 ].extras.IsAttribute( "highlightsMaskTexture" ) );
            ASSERT_TRUE( 1 == CountItems( report, ASSETCONVERTER::REPORTITEM_WARNING, "T_Mask.T_Mask is not in the pack" ) );

            // a mask that is the texture already in the scene shares it
            CUnrealGroomMeshImporter::AddTextures( groomIndex, CORE::CString::Empty, "/Game/Textures/T_Test.T_Test", resolver, GUCEF_NULL, folder, scene, report );
            ASSERT_TRUE( 1 == scene.textures.size() && 0 == scene.grooms[ 0 ].extras.GetAttributeValue( "highlightsMaskTexture" ).AsInt32() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        DeleteWorkFile( "groomtest/Content/Hair/Groom_Test.uasset" );
        DeleteWorkFile( "groomtest/Content/Textures/T_Test.uasset" );
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
