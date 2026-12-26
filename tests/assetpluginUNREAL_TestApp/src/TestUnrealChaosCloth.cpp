/*
 *  assetpluginUNREAL_TestApp: Tests of the Chaos cloth and outfit assets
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
#include <algorithm>

#include "gucef_test_framework.h"

#include "AssetConverterLib.h"

#include "assetpluginUNREAL_CUnrealOutfitConverter.h"
#include "assetpluginUNREAL_CUnrealOutfitResizer.h"
#include "assetpluginUNREAL_CUnrealOutfitSelection.h"
#include "assetpluginUNREAL_UnrealVersions.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"
#include "TestUnrealChaosCloth.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

static const UInt32 BoneCount = 13;
static const UInt32 Influences = 12;

/** The kinds of cloth collection the tests write */
enum ECollectionKind
{
    COLLECTION_TWO_PATTERNS = 0,        /**< two render patterns, twelve influences, every storage kind */
    COLLECTION_TWO_PATTERNS_BAD,        /**< the same with an attribute of an unknown type that holds data */
    COLLECTION_SIMULATED                /**< one render pattern of a square and a simulation mesh of the same square */
};

/*-------------------------------------------------------------------------*/

static bool
Near( Float64 a, Float64 b, Float64 tolerance )
{
    return fabs( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

static UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

/** The key and value header of one attribute of a collection, saved, array version 1 */
static void
Attribute( CTestByteWriter& w, CTestNames& names, const char* name, const char* group, Int32 type )
{
    names.WriteName( w, name );
    names.WriteName( w, group );
    w.I32( 4 );
    w.I32( type );
    names.WriteName( w, "None" );
    w.U32( 1 );
    w.I32( 1 );
}

/*-------------------------------------------------------------------------*/

static void
IntBulk( CTestByteWriter& w, const Int32* values, UInt32 count, UInt32 components )
{
    w.I32( (Int32) ( 4 * components ) );
    w.I32( (Int32) count );
    for ( UInt32 i=0; i<count*components; ++i )
        w.I32( values[ i ] );
}

/*-------------------------------------------------------------------------*/

static void
FloatBulk( CTestByteWriter& w, const Float32* values, UInt32 count, UInt32 components )
{
    w.I32( (Int32) ( 4 * components ) );
    w.I32( (Int32) count );
    for ( UInt32 i=0; i<count*components; ++i )
        w.F32( values[ i ] );
}

/*-------------------------------------------------------------------------*/

static void
Strings( CTestByteWriter& w, const char* const* values, UInt32 count )
{
    w.I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
        w.Str( values[ i ] );
}

/*-------------------------------------------------------------------------*/

/** The groups of a collection: version, then name, version and size per group */
static void
Groups( CTestByteWriter& w, CTestNames& names, Int32 version, const char* const* groups, const Int32* sizes, UInt32 count )
{
    w.I32( version );
    w.I32( (Int32) count );
    for ( UInt32 g=0; g<count; ++g )
    {
        names.WriteName( w, groups[ g ] );
        w.I32( 4 );
        w.I32( sizes[ g ] );
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  A cloth collection of two render patterns of three vertices and one face each, every vertex with twelve influences;
 *  pattern 0 uses the second material. With 'unknownWithData' an attribute of an unknown type holds an element.
 */
static void
WriteTwoPatternCollection( CTestByteWriter& w, CTestNames& names, bool unknownWithData )
{
    const char* groups[] = { "Lods", "RenderPatterns", "RenderFaces", "RenderVertices" };
    const Int32 sizes[] = { 1, 2, 2, 6 };
    Groups( w, names, 9, groups, sizes, 4 );
    w.I32( 15 );

    const Int32 vertexStarts[] = { 0, 3 }, vertexEnds[] = { 2, 5 }, faceStarts[] = { 0, 1 }, faceEnds[] = { 0, 1 };
    Attribute( w, names, "RenderVerticesStart", "RenderPatterns", 5 ); IntBulk( w, vertexStarts, 2, 1 );
    Attribute( w, names, "RenderVerticesEnd", "RenderPatterns", 5 ); IntBulk( w, vertexEnds, 2, 1 );
    Attribute( w, names, "RenderFacesStart", "RenderPatterns", 5 ); IntBulk( w, faceStarts, 2, 1 );
    Attribute( w, names, "RenderFacesEnd", "RenderPatterns", 5 ); IntBulk( w, faceEnds, 2, 1 );
    Attribute( w, names, "RenderMaterialSoftObjectPathName", "RenderPatterns", 54 ); w.I32( 2 ); w.I32( 1 ); w.I32( 0 );
    const Int32 faces[] = { 0, 1, 2, 3, 5, 4 };
    Attribute( w, names, "RenderIndices", "RenderFaces", 2 ); IntBulk( w, faces, 2, 3 );

    Attribute( w, names, "RenderPosition", "RenderVertices", 1 );
    w.I32( 12 ); w.I32( 6 );
    for ( UInt32 v=0; v<6; ++v ) { w.F32( (Float32) v ); w.F32( (Float32) ( v % 3 ) ); w.F32( 100.0f + (Float32) v ); }
    Attribute( w, names, "RenderNormal", "RenderVertices", 1 );
    w.I32( 12 ); w.I32( 6 );
    for ( UInt32 v=0; v<6; ++v ) { w.F32( 0.0f ); w.F32( 0.0f ); w.F32( 1.0f ); }
    Attribute( w, names, "RenderUVs", "RenderVertices", 31 );
    w.I32( 6 );
    for ( UInt32 v=0; v<6; ++v )
    {
        const UInt32 channels = 0 == v ? 2 : 1;
        w.I32( (Int32) channels );
        for ( UInt32 c=0; c<channels; ++c ) { w.F32( 0.25f * (Float32) ( c + 1 ) ); w.F32( 0.5f ); }
    }
    Attribute( w, names, "RenderColor", "RenderVertices", 4 );
    w.I32( 6 );
    for ( UInt32 v=0; v<6; ++v ) { w.F32( 1.0f ); w.F32( 0.5f ); w.F32( 0.0f ); w.F32( 1.0f ); }
    Attribute( w, names, "RenderBoneIndices", "RenderVertices", 37 );
    w.I32( 6 );
    for ( UInt32 v=0; v<6; ++v ) { w.I32( (Int32) Influences ); for ( UInt32 n=0; n<Influences; ++n ) w.I32( (Int32) ( n + 1 ) ); }
    Attribute( w, names, "RenderBoneWeights", "RenderVertices", 38 );
    w.I32( 6 );
    for ( UInt32 v=0; v<6; ++v ) { w.I32( (Int32) Influences ); for ( UInt32 n=0; n<Influences; ++n ) w.F32( 1.0f / (Float32) Influences ); }
    Attribute( w, names, "RenderLabels", "RenderVertices", 53 );
    w.I32( 1 ); names.WriteName( w, "label" );

    // a value that is not saved, then a type the reader does not know
    names.WriteName( w, "Unsaved" ); names.WriteName( w, "Lods" ); w.I32( 4 ); w.I32( 9 ); names.WriteName( w, "None" ); w.U32( 0 );
    Attribute( w, names, "FutureAttribute", "Lods", 77 );
    w.I32( unknownWithData ? 1 : 0 );
    if ( unknownWithData )
        w.I32( 0 );
}

/*-------------------------------------------------------------------------*/

/**
 *  A cloth collection with a simulation mesh: a square of 10 cm at height 100 cm, two faces, rendered by a square
 *  'renderOffset' above it. Every vertex has two influences (bone_1 0.75, bone_2 0.25); vertices 2 and 3 are tethered
 *  to vertex 0; the weight map MaxDistance is 0, 0, 1, 1. The properties: MaxDistance 0..5 by the map MaxDistance,
 *  DampingCoefficient 0.2 (no counterpart in the solver), EdgeSpringStiffness 0.8 not enabled.
 *  'stringPaths' writes the form of UE 5.6 (version 0, paths as strings), else that of UE 5.7 (version 9, soft paths).
 */
static void
WriteSimulatedCollection( CTestByteWriter& w, CTestNames& names, bool stringPaths, Float32 renderOffset )
{
    const char* groups[] = { "Lods", "RenderPatterns", "RenderFaces", "RenderVertices", "SimFaces", "SimVertices2D", "SimVertices3D", "Property" };
    const Int32 sizes[] = { 1, 1, 2, 4, 2, 4, 4, 3 };
    Groups( w, names, stringPaths ? 0 : 9, groups, sizes, 8 );
    w.I32( 27 );

    if ( stringPaths )
    {
        const char* none[] = { "" };
        Attribute( w, names, "PhysicsAssetPathName", "Lods", 8 ); Strings( w, none, 1 );
    }
    else
    {
        Attribute( w, names, "PhysicsAssetSoftObjectPathName", "Lods", 54 ); w.I32( 1 ); w.I32( -1 );
    }
    const Int32 zero[] = { 0 }, three[] = { 3 }, one[] = { 1 };
    Attribute( w, names, "RenderVerticesStart", "RenderPatterns", 5 ); IntBulk( w, zero, 1, 1 );
    Attribute( w, names, "RenderVerticesEnd", "RenderPatterns", 5 ); IntBulk( w, three, 1, 1 );
    Attribute( w, names, "RenderFacesStart", "RenderPatterns", 5 ); IntBulk( w, zero, 1, 1 );
    Attribute( w, names, "RenderFacesEnd", "RenderPatterns", 5 ); IntBulk( w, one, 1, 1 );
    if ( stringPaths )
    {
        const char* material[] = { "/Game/M/MI_A.MI_A" };
        Attribute( w, names, "RenderMaterialPathName", "RenderPatterns", 8 ); Strings( w, material, 1 );
    }
    else
    {
        Attribute( w, names, "RenderMaterialSoftObjectPathName", "RenderPatterns", 54 ); w.I32( 1 ); w.I32( 0 );
    }
    const Int32 faces[] = { 0, 1, 2, 0, 2, 3 };
    Attribute( w, names, "RenderIndices", "RenderFaces", 2 ); IntBulk( w, faces, 2, 3 );

    const Float32 square[] = { 0.0f, 0.0f, 100.0f,  10.0f, 0.0f, 100.0f,  10.0f, 10.0f, 100.0f,  0.0f, 10.0f, 100.0f };
    const Float32 up[] = { 0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f };
    Float32 render[ 12 ];
    for ( UInt32 i=0; i<12; ++i )
        render[ i ] = square[ i ] + ( 2 == i % 3 ? renderOffset : 0.0f );
    Attribute( w, names, "RenderPosition", "RenderVertices", 1 ); FloatBulk( w, render, 4, 3 );
    Attribute( w, names, "RenderNormal", "RenderVertices", 1 ); FloatBulk( w, up, 4, 3 );
    Attribute( w, names, "RenderBoneIndices", "RenderVertices", 37 );
    w.I32( 4 );
    for ( UInt32 v=0; v<4; ++v ) { w.I32( 2 ); w.I32( 1 ); w.I32( 2 ); }
    Attribute( w, names, "RenderBoneWeights", "RenderVertices", 38 );
    w.I32( 4 );
    for ( UInt32 v=0; v<4; ++v ) { w.I32( 2 ); w.F32( 0.75f ); w.F32( 0.25f ); }

    Attribute( w, names, "SimIndices2D", "SimFaces", 2 ); IntBulk( w, faces, 2, 3 );
    Attribute( w, names, "SimIndices3D", "SimFaces", 2 ); IntBulk( w, faces, 2, 3 );
    const Float32 pattern[] = { 0.0f, 0.0f,  10.0f, 0.0f,  10.0f, 10.0f,  0.0f, 10.0f };
    const Int32 lookup[] = { 0, 1, 2, 3 };
    Attribute( w, names, "SimPosition2D", "SimVertices2D", 3 ); FloatBulk( w, pattern, 4, 2 );
    Attribute( w, names, "SimVertex3DLookup", "SimVertices2D", 5 ); IntBulk( w, lookup, 4, 1 );
    Attribute( w, names, "SimPosition3D", "SimVertices3D", 1 ); FloatBulk( w, square, 4, 3 );
    Attribute( w, names, "SimNormal", "SimVertices3D", 1 ); FloatBulk( w, up, 4, 3 );
    Attribute( w, names, "SimBoneIndices", "SimVertices3D", 37 );
    w.I32( 4 );
    for ( UInt32 v=0; v<4; ++v ) { w.I32( 2 ); w.I32( 1 ); w.I32( 2 ); }
    Attribute( w, names, "SimBoneWeights", "SimVertices3D", 38 );
    w.I32( 4 );
    for ( UInt32 v=0; v<4; ++v ) { w.I32( 2 ); w.F32( 0.75f ); w.F32( 0.25f ); }
    Attribute( w, names, "TetherKinematicIndex", "SimVertices3D", 37 );
    w.I32( 4 ); w.I32( 0 ); w.I32( 0 ); w.I32( 1 ); w.I32( 0 ); w.I32( 1 ); w.I32( 0 );
    Attribute( w, names, "TetherReferenceLength", "SimVertices3D", 38 );
    w.I32( 4 ); w.I32( 0 ); w.I32( 0 ); w.I32( 1 ); w.F32( 14.142136f ); w.I32( 1 ); w.F32( 10.0f );
    const Float32 maxDistance[] = { 0.0f, 0.0f, 1.0f, 1.0f };
    Attribute( w, names, "MaxDistance", "SimVertices3D", 9 ); FloatBulk( w, maxDistance, 4, 1 );

    const char* keys[] = { "MaxDistance", "DampingCoefficient", "EdgeSpringStiffness" };
    const char* texts[] = { "MaxDistance", "", "" };
    const Float32 lows[] = { 0.0f, 0.0f, 0.0f,  0.2f, 0.0f, 0.0f,  0.8f, 0.0f, 0.0f };
    const Float32 highs[] = { 5.0f, 0.0f, 0.0f,  0.2f, 0.0f, 0.0f,  0.8f, 0.0f, 0.0f };
    Attribute( w, names, "Key", "Property", 8 ); Strings( w, keys, 3 );
    Attribute( w, names, "LowValue", "Property", 1 ); FloatBulk( w, lows, 3, 3 );
    Attribute( w, names, "HighValue", "Property", 1 ); FloatBulk( w, highs, 3, 3 );
    Attribute( w, names, "StringValue", "Property", 8 ); Strings( w, texts, 3 );
    Attribute( w, names, "Flags", "Property", 16 ); w.I32( 1 ); w.I32( 3 ); w.U8( 1 ); w.U8( 1 ); w.U8( 0 );
}

/*-------------------------------------------------------------------------*/

/** The reference skeleton of the assets: a root and a chain of twelve bones 5 cm apart, then the empty count that follows it */
static void
WriteReferenceSkeleton( CTestByteWriter& body, CTestNames& names )
{
    body.I32( (Int32) BoneCount );
    for ( UInt32 b=0; b<BoneCount; ++b )
    {
        const CORE::CString boneName = 0 == b ? CORE::CString( "root" ) : "bone_" + CORE::UInt32ToString( b );
        names.WriteName( body, boneName );
        body.I32( (Int32) b - 1 );
        body.Str( boneName );
    }
    body.I32( (Int32) BoneCount );
    for ( UInt32 b=0; b<BoneCount; ++b )
    {
        const Float64 pose[] = { 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0 == b ? 0.0 : 5.0, 1.0, 1.0, 1.0 };
        for ( UInt32 i=0; i<10; ++i )
            body.F64( pose[ i ] );
    }
    body.I32( (Int32) BoneCount );
    for ( UInt32 b=0; b<BoneCount; ++b ) { names.WriteName( body, 0 == b ? CORE::CString( "root" ) : "bone_" + CORE::UInt32ToString( b ) ); body.I32( (Int32) b ); }
    body.I32( 0 );
}

/*-------------------------------------------------------------------------*/

static void
WriteCollection( CTestByteWriter& w, CTestNames& names, ECollectionKind kind, bool stringPaths, Float32 renderOffset )
{
    if ( COLLECTION_SIMULATED == kind )
        WriteSimulatedCollection( w, names, stringPaths, renderOffset );
    else
        WriteTwoPatternCollection( w, names, COLLECTION_TWO_PATTERNS_BAD == kind );
}

/*-------------------------------------------------------------------------*/

/**
 *  A ChaosClothAsset package with two materials (MI_A, MI_B) and one cloth collection; 'stringPaths' writes UE 5.6
 *  (string paths), else UE 5.7 (soft object paths)
 */
static void
BuildClothAssetPackage( ECollectionKind kind, bool stringPaths, Float32 renderOffset, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, stringPaths ? 1017 : 1018 );
    const Int32 script = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/ChaosClothAssetEngine" );
    const Int32 clothClass = writer.AddImport( "/Script/CoreUObject", "Class", script, "ChaosClothAsset" );
    const Int32 packageA = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/M/MI_A" );
    const Int32 materialA = writer.AddImport( "/Script/Engine", "MaterialInstanceConstant", packageA, "MI_A" );
    const Int32 packageB = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/M/MI_B" );
    const Int32 materialB = writer.AddImport( "/Script/Engine", "MaterialInstanceConstant", packageB, "MI_B" );
    if ( !stringPaths )
    {
        CUnrealSoftObjectPath pathA, pathB;
        pathA.packageName = "/Game/M/MI_A"; pathA.assetName = "MI_A";
        pathB.packageName = "/Game/M/MI_B"; pathB.assetName = "MI_B";
        writer.softPaths.push_back( pathA );
        writer.softPaths.push_back( pathB );
    }

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen materials = p.Begin( "Materials", CTestType( "ArrayProperty", StructType( "SkeletalMaterial" ) ) );
    body.I32( 2 );
    const Int32 slotMaterials[] = { materialA, materialB };
    const char* slotNames[] = { "slot_a", "slot_b" };
    for ( UInt32 m=0; m<2; ++m )
    {
        CTestPropertyWriter::SOpen o = p.Begin( "MaterialInterface", CTestType( "ObjectProperty" ) );
        body.I32( slotMaterials[ m ] );
        p.End( o );
        o = p.Begin( "MaterialSlotName", CTestType( "NameProperty" ) );
        writer.names.WriteName( body, slotNames[ m ] );
        p.End( o );
        p.None();
    }
    p.End( materials );
    p.None();
    const Int64 scriptEnd = (Int64) body.Size();

    // the native data: no object guid, the reference skeleton, one LOD
    body.Bool32( false );
    WriteReferenceSkeleton( body, writer.names );
    body.I32( 1 );
    WriteCollection( body, writer.names, kind, stringPaths, renderOffset );
    writer.AddExport( clothClass, 0, "CA_Test", body, scriptEnd );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** The body of the resizing tests: the corners of a cube of 10 cm, the samples of the RBF are six of them */
static const UInt32 BodyVertexCount = 8;
static const UInt32 SampleCount = 6;
static const Int32 SampleVertices[ SampleCount ] = { 0, 1, 2, 4, 7, 5 };

static void
BodyVertex( UInt32 v, Float64* p )
{
    p[ 0 ] = 0 != ( v & 1 ) ? 10.0 : 0.0;
    p[ 1 ] = 0 != ( v & 2 ) ? 10.0 : 0.0;
    p[ 2 ] = 100.0 + ( 0 != ( v & 4 ) ? 10.0 : 0.0 );
}

/*-------------------------------------------------------------------------*/

/** The affine map the target body is made with: a scale, a shear and a translation */
static void
TargetOf( const Float64* p, Float64* out )
{
    out[ 0 ] = 1.1 * p[ 0 ] + 0.05 * p[ 2 ] + 1.0;
    out[ 1 ] = 0.9 * p[ 1 ] - 2.0;
    out[ 2 ] = 1.2 * p[ 2 ] + 0.1 * p[ 0 ] + 3.0;
}

/*-------------------------------------------------------------------------*/

/**
 *  The weights of the resizing RBF of the samples: the inverse of the interpolation matrix [ Phi P; P^T 0 ] with
 *  Phi_ij = sqrt( |s_i - s_j|^2 + 1 ) and the rows of P ( 1, x, y, z ), by Gauss-Jordan elimination
 */
static void
RbfWeights( GUCEF::vector< Float64 >& inverse )
{
    const UInt32 m = SampleCount + 4;
    GUCEF::vector< Float64 > a( m * m, 0.0 );
    inverse.assign( m * m, 0.0 );
    for ( UInt32 i=0; i<SampleCount; ++i )
    {
        Float64 si[ 3 ];
        BodyVertex( (UInt32) SampleVertices[ i ], si );
        for ( UInt32 j=0; j<SampleCount; ++j )
        {
            Float64 sj[ 3 ];
            BodyVertex( (UInt32) SampleVertices[ j ], sj );
            const Float64 dx = si[ 0 ] - sj[ 0 ], dy = si[ 1 ] - sj[ 1 ], dz = si[ 2 ] - sj[ 2 ];
            a[ i * m + j ] = sqrt( dx * dx + dy * dy + dz * dz + 1.0 );
        }
        const Float64 row[] = { 1.0, si[ 0 ], si[ 1 ], si[ 2 ] };
        for ( UInt32 k=0; k<4; ++k )
        {
            a[ i * m + SampleCount + k ] = row[ k ];
            a[ ( SampleCount + k ) * m + i ] = row[ k ];
        }
    }
    for ( UInt32 i=0; i<m; ++i )
        inverse[ i * m + i ] = 1.0;
    for ( UInt32 c=0; c<m; ++c )
    {
        UInt32 pivot = c;
        for ( UInt32 r=c+1; r<m; ++r )
            if ( fabs( a[ r * m + c ] ) > fabs( a[ pivot * m + c ] ) )
                pivot = r;
        for ( UInt32 k=0; k<m; ++k )
        {
            std::swap( a[ c * m + k ], a[ pivot * m + k ] );
            std::swap( inverse[ c * m + k ], inverse[ pivot * m + k ] );
        }
        const Float64 scale = 1.0 / a[ c * m + c ];
        for ( UInt32 k=0; k<m; ++k )
        {
            a[ c * m + k ] *= scale;
            inverse[ c * m + k ] *= scale;
        }
        for ( UInt32 r=0; r<m; ++r )
        {
            if ( r == c )
                continue;
            const Float64 factor = a[ r * m + c ];
            for ( UInt32 k=0; k<m; ++k )
            {
                a[ r * m + k ] -= factor * a[ c * m + k ];
                inverse[ r * m + k ] -= factor * inverse[ c * m + k ];
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  A ChaosOutfitAsset package of UE 5.6 (string paths): one piece "Top" with the simulated collection, an outfit
 *  collection with one outfit and one body part with a resizing RBF of six samples, one material (MI_A)
 */
static void
BuildOutfitAssetPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1017 );
    const Int32 script = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/ChaosOutfitAssetEngine" );
    const Int32 outfitClass = writer.AddImport( "/Script/CoreUObject", "Class", script, "ChaosOutfitAsset" );
    const Int32 packageA = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/M/MI_A" );
    const Int32 materialA = writer.AddImport( "/Script/Engine", "MaterialInstanceConstant", packageA, "MI_A" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );

    // the pieces: per piece two tag lists, the number of LODs and a collection per LOD
    CTestPropertyWriter::SOpen pieces = p.Begin( "Pieces", CTestType( "ArrayProperty", StructType( "ChaosOutfitPiece" ) ), false, 0, true );
    body.I32( 1 );
    CTestPropertyWriter::SOpen o = p.Begin( "Name", CTestType( "StrProperty" ) );
    body.Str( "Top" );
    p.End( o );
    p.None();
    o = p.Begin( "UsedBoneNames", CTestType( "ArrayProperty", CTestType( "NameProperty" ) ) );
    body.I32( 2 );
    writer.names.WriteName( body, "root" );
    writer.names.WriteName( body, "bone_1" );
    p.End( o );
    p.None();
    body.I32( 1 );
    WriteSimulatedCollection( body, writer.names, true, 0.0f );
    p.End( pieces );

    // the outfit collection: one outfit
    CTestPropertyWriter::SOpen outfitCollection = p.Begin( "OutfitCollection", StructType( "ManagedArrayCollection" ), false, 0, true );
    {
        const char* groups[] = { "OutfitCollection::Outfits", "OutfitCollection::BodyParts" };
        const Int32 sizes[] = { 1, 1 };
        Groups( body, writer.names, 0, groups, sizes, 2 );
        body.I32( 4 );
        const char* outfitNames[] = { "Outfit" };
        Attribute( body, writer.names, "Name", "OutfitCollection::Outfits", 8 ); Strings( body, outfitNames, 1 );

        // the resizing RBF of the one body part: six samples of the cube body
        Attribute( body, writer.names, "RBFInterpolationSampleIndices", "OutfitCollection::BodyParts", 37 );
        body.I32( 1 ); body.I32( (Int32) SampleCount );
        for ( UInt32 i=0; i<SampleCount; ++i )
            body.I32( SampleVertices[ i ] );
        Attribute( body, writer.names, "RBFInterpolationSampleRestPositions", "OutfitCollection::BodyParts", 40 );
        body.I32( 1 ); body.I32( (Int32) SampleCount );
        for ( UInt32 i=0; i<SampleCount; ++i )
        {
            Float64 p[ 3 ];
            BodyVertex( (UInt32) SampleVertices[ i ], p );
            body.F32( (Float32) p[ 0 ] ); body.F32( (Float32) p[ 1 ] ); body.F32( (Float32) p[ 2 ] );
        }
        GUCEF::vector< Float64 > weights;
        RbfWeights( weights );
        Attribute( body, writer.names, "RBFInterpolationWeights", "OutfitCollection::BodyParts", 38 );
        body.I32( 1 ); body.I32( (Int32) weights.size() );
        for ( size_t i=0; i<weights.size(); ++i )
            body.F32( (Float32) weights[ i ] );
    }
    p.End( outfitCollection );

    CTestPropertyWriter::SOpen materials = p.Begin( "Materials", CTestType( "ArrayProperty", StructType( "SkeletalMaterial" ) ) );
    body.I32( 1 );
    o = p.Begin( "MaterialInterface", CTestType( "ObjectProperty" ) );
    body.I32( materialA );
    p.End( o );
    o = p.Begin( "MaterialSlotName", CTestType( "NameProperty" ) );
    writer.names.WriteName( body, "slot_a" );
    p.End( o );
    p.None();
    p.End( materials );
    p.None();
    const Int64 scriptEnd = (Int64) body.Size();

    // the native data: no object guid, the reference skeleton
    body.Bool32( false );
    WriteReferenceSkeleton( body, writer.names );
    writer.AddExport( outfitClass, 0, "OA_Test", body, scriptEnd );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A Dataflow package: the graph with three nodes that imports two skeletal meshes */
static void
BuildDataflowPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1018 );
    const Int32 script = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/DataflowEngine" );
    const Int32 graphClass = writer.AddImport( "/Script/CoreUObject", "Class", script, "Dataflow" );
    const Int32 nodeClass = writer.AddImport( "/Script/CoreUObject", "Class", script, "DataflowEdNode" );
    const Int32 packageA = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/C/SKM_Shirt" );
    writer.AddImport( "/Script/Engine", "SkeletalMesh", packageA, "SKM_Shirt" );
    const Int32 packageB = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/C/SKM_Trousers" );
    writer.AddImport( "/Script/Engine", "SkeletalMesh", packageB, "SKM_Trousers" );

    const char* nodes[] = { "DF_Test", "SkeletalMeshImport", "SkeletalMeshImport_0", "ClothAssetTerminal" };
    for ( UInt32 n=0; n<4; ++n )
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        p.None();
        writer.AddExport( 0 == n ? graphClass : nodeClass, 0 == n ? 0 : 1, nodes[ n ], body );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** Imports a package written to the work folder with the importer of the plugin */
static bool
ImportPackage( const CORE::CString& relativePath, const GUCEF::vector< UInt8 >& bytes, CAssetScene& scene, CConversionReport& report )
{
    if ( !WriteWorkFile( relativePath, bytes ) )
        return false;
    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unreal", importer ) )
        return false;
    CAssetPackContext context;
    return importer->Import( WorkVfsPath( relativePath ), context, scene, report );
}

/*-------------------------------------------------------------------------*/

/** Checks the cloth of the simulated collection that is common to both mappings */
static bool
IsSimulatedCloth( const CAssetScene& scene, const CAssetCloth& cloth )
{
    CORE::CString problem;
    if ( !cloth.IsValid( problem ) || CLOTHSOURCE_CHAOS != cloth.source || cloth.mesh < 0 || cloth.skin < 0 || 4 != cloth.GetSimVertexCount() )
        return false;
    if ( 1 != cloth.subMeshes.size() || 4 != scene.meshes[ (size_t) cloth.mesh ].subMeshes[ 0 ].GetVertexCount() )
        return false;

    // the faces turned into the counter-clockwise order of the scene, the 2D pattern too
    const UInt32 triangles[] = { 0, 2, 1, 0, 3, 2 };
    for ( UInt32 i=0; i<6; ++i )
        if ( cloth.simTriangles[ i ] != triangles[ i ] || cloth.simPatternTriangles[ i ] != triangles[ i ] )
            return false;
    if ( 4 != cloth.simPatternToSim.size() || 3 != cloth.simPatternToSim[ 3 ] || 8 != cloth.simPatternPositions.size() )
        return false;

    // the skinning on the joints of the skin by bone name: bone_1 and bone_2 are joints 1 and 2 of the garment's own skin
    const CAssetSkin& skin = scene.skins[ (size_t) cloth.skin ];
    if ( 2 != cloth.simInfluencesPerVertex || "bone_1" != scene.nodes[ skin.joints[ cloth.simJoints[ 0 ] ] ].name || "bone_2" != scene.nodes[ skin.joints[ cloth.simJoints[ 1 ] ] ].name )
        return false;
    if ( !Near( cloth.simWeights[ 0 ], 0.75, 1e-6 ) || !Near( cloth.simWeights[ 1 ], 0.25, 1e-6 ) )
        return false;

    // the tethers of vertices 2 and 3 to vertex 0
    if ( 5 != cloth.tetherStarts.size() || 0 != cloth.tetherStarts[ 2 ] || 1 != cloth.tetherStarts[ 3 ] || 2 != cloth.tetherStarts[ 4 ] )
        return false;
    if ( 0 != cloth.tetherAnchors[ 0 ] || 0 != cloth.tetherAnchors[ 1 ] || !Near( cloth.tetherLengths[ 1 ], 10.0, 1e-6 ) )
        return false;

    // the weight map and the one property with a counterpart; the enabled one without stays in the extras, the disabled one is left
    if ( 1 != cloth.weightMaps.size() || "MaxDistance" != cloth.weightMaps[ 0 ].name || 1.0f != cloth.weightMaps[ 0 ].values[ 3 ] )
        return false;
    if ( 1 != cloth.parameters.size() )
        return false;
    const CAssetClothParameter& maxDistance = cloth.parameters[ 0 ];
    if ( "maxDistance" != maxDistance.name || "MaxDistance" != maxDistance.weightMap || !maxDistance.isDistance || 0.0f != maxDistance.low || 5.0f != maxDistance.high )
        return false;
    const CORE::CDataNode* facts = cloth.extras.FindChild( "unreal" );
    const CORE::CDataNode* kept = GUCEF_NULL != facts ? facts->FindChild( "properties" ) : GUCEF_NULL;
    if ( GUCEF_NULL == kept || 1 != kept->GetNrOfDirectChildNodes() )
        return false;
    return "DampingCoefficient" == ( *kept->ConstBegin() )->GetAttributeValue( "key" ).AsString();
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealChaosClothTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.ChaosCloth" );

    GUCEF_TESTFW_TESTCASE( "Chaos cloth asset: collection of every storage kind, garment per render pattern with 12 influences" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildClothAssetPackage( COLLECTION_TWO_PATTERNS, false, 0.0f, bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "CA_Test.uasset" ) );
            CUnrealChaosClothReader reader;
            CORE::CString error;
            const bool read = reader.ReadClothAsset( package, 0, error );
            if ( !read )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "Chaos cloth test: " << error );
            ASSERT_TRUE( read );
            ASSERT_TRUE( reader.GetSkeleton().GetBones().size() == BoneCount && reader.GetPieces().size() == 1 && reader.GetPieces()[ 0 ].GetLods().size() == 1 );
            ASSERT_TRUE( reader.GetMaterials().size() == 2 && reader.GetMaterials()[ 1 ].GetSlotName() == "slot_b" && reader.GetMaterials()[ 1 ].GetMaterialPath() == "/Game/M/MI_B.MI_B" );

            // the collection keeps every attribute: soft paths and names as text, the empty unknown type and the unsaved one
            const CUnrealManagedArrayCollection& collection = reader.GetPieces()[ 0 ].GetLods()[ 0 ];
            ASSERT_TRUE( 9 == collection.GetVersion() && collection.GetGroupSize( "RenderVertices" ) == 6 && collection.GetAttributes().size() == 15 );
            CORE::CString::StringVector strings;
            ASSERT_TRUE( collection.GetStrings( "RenderPatterns", "RenderMaterialSoftObjectPathName", strings ) && strings.size() == 2 && strings[ 0 ] == "/Game/M/MI_B.MI_B" );
            ASSERT_TRUE( collection.GetStrings( "RenderVertices", "RenderLabels", strings ) && strings.size() == 1 && strings[ 0 ] == "label" );
            const CUnrealManagedArrayCollection::CAttribute* future = collection.Find( "Lods", "FutureAttribute" );
            ASSERT_TRUE( GUCEF_NULL != future && 77 == future->GetType() && 0 == future->GetCount() );
            CUnrealManagedArrayCollection::TUInt32Vector starts;
            CUnrealManagedArrayCollection::TFloatVector uvs;
            ASSERT_TRUE( collection.GetFloatArrays( "RenderVertices", "RenderUVs", starts, uvs ) && starts.size() == 7 && starts[ 1 ] == 2 && uvs.size() == 14 );

            // the garment: a section per pattern, the material by its path, all twelve influences summing to one
            CUnrealSkeletalMesh garment;
            CORE::CString::StringVector notes;
            ASSERT_TRUE( CUnrealOutfitConverter::ToGarment( reader, 0, garment, notes, error ) );
            ASSERT_TRUE( garment.GetLods().size() == 1 && garment.GetLods()[ 0 ].sections.size() == 2 && garment.GetVertexCount( 0 ) == 6 && garment.GetTriangleCount( 0 ) == 2 );
            const CUnrealSkeletalMesh::SSection& second = garment.GetLods()[ 0 ].sections[ 1 ];
            ASSERT_TRUE( 1 == garment.GetLods()[ 0 ].sections[ 0 ].materialIndex && 0 == second.materialIndex && 3 == second.baseVertexIndex );
            ASSERT_TRUE( garment.GetLods()[ 0 ].indices.size() == 6 && garment.GetLods()[ 0 ].indices[ 4 ] == 5 && garment.GetLods()[ 0 ].indices[ 5 ] == 4 );
            ASSERT_TRUE( second.maxInfluences == Influences && second.boneMap.size() == Influences && garment.GetLods()[ 0 ].uvSetCount == 2 );
            UInt32 sum = 0;
            for ( UInt32 n=0; n<Influences; ++n )
                sum += second.vertices[ 0 ].weights[ n ];
            ASSERT_TRUE( 65535 == sum && second.boneMap[ second.vertices[ 0 ].bones[ 11 ] ] == 12 );
            ASSERT_TRUE( second.vertices[ 2 ].position[ 2 ] == 105.0f && second.vertices[ 0 ].colour[ 1 ] == 128 && garment.GetLods()[ 0 ].sections[ 0 ].vertices[ 0 ].uv[ 1 ][ 0 ] == 0.5f );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Chaos cloth asset: an attribute of an unknown type with data is an error naming the type" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildClothAssetPackage( COLLECTION_TWO_PATTERNS_BAD, false, 0.0f, bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "CA_Bad.uasset" ) );
            CUnrealChaosClothReader reader;
            CORE::CString error;
            ASSERT_FALSE( reader.ReadClothAsset( package, 0, error ) );
            ASSERT_TRUE( error.HasSubstr( "FutureAttribute" ) >= 0 && error.HasSubstr( "77" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Chaos outfit asset (UE 5.6, string paths): the piece, its collection, the outfit collection, the garment with the material by its path" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildOutfitAssetPackage( bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "OA_Test.uasset" ) );
            CUnrealChaosClothReader reader;
            CORE::CString error;
            const bool read = reader.ReadOutfitAsset( package, 0, error );
            if ( !read )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "Chaos outfit test: " << error );
            ASSERT_TRUE( read );
            ASSERT_TRUE( "ChaosOutfitAsset" == reader.GetClassName() && "OA_Test" == reader.GetName() && reader.GetSkeleton().GetBones().size() == BoneCount );
            ASSERT_TRUE( reader.GetNotes().empty() );
            ASSERT_TRUE( 1 == reader.GetPieces().size() && "Top" == reader.GetPieces()[ 0 ].GetName() && 2 == reader.GetPieces()[ 0 ].GetUsedBoneNames().size() );
            ASSERT_TRUE( "bone_1" == reader.GetPieces()[ 0 ].GetUsedBoneNames()[ 1 ] && 1 == reader.GetPieces()[ 0 ].GetLods().size() );
            const CUnrealManagedArrayCollection& collection = reader.GetPieces()[ 0 ].GetLods()[ 0 ];
            ASSERT_TRUE( 0 == collection.GetVersion() && 4 == CUnrealOutfitConverter::GetSimVertexCount( collection ) );
            ASSERT_TRUE( CUnrealOutfitConverter::GetPhysicsAssetPath( collection ).IsNULLOrEmpty() );
            CORE::CString::StringVector strings;
            ASSERT_TRUE( reader.GetOutfitCollection().GetStrings( "OutfitCollection::Outfits", "Name", strings ) && 1 == strings.size() && "Outfit" == strings[ 0 ] );
            ASSERT_TRUE( 1 == reader.GetMaterials().size() && "/Game/M/MI_A.MI_A" == reader.GetMaterials()[ 0 ].GetMaterialPath() );

            CUnrealSkeletalMesh garment;
            CORE::CString::StringVector notes;
            ASSERT_TRUE( CUnrealOutfitConverter::ToGarment( reader, 0, garment, notes, error ) );
            ASSERT_TRUE( "OA_Test" == garment.GetName() && 1 == garment.GetLods().size() && 1 == garment.GetLods()[ 0 ].sections.size() && 4 == garment.GetVertexCount( 0 ) && 2 == garment.GetTriangleCount( 0 ) );
            ASSERT_TRUE( 0 == garment.GetLods()[ 0 ].sections[ 0 ].materialIndex && 2 == garment.GetLods()[ 0 ].sections[ 0 ].maxInfluences );

            // imported on its own: the garment on its own skeleton with its cloth
            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( ImportPackage( "chaos/OA_Test.uasset", bytes, scene, report ) );
            ASSERT_TRUE( 1 == scene.cloths.size() && 1 == scene.skins.size() );
            ASSERT_TRUE( IsSimulatedCloth( scene, scene.cloths[ 0 ] ) );
            ASSERT_TRUE( CLOTHMAPPING_DIRECT == scene.cloths[ 0 ].mapping );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Chaos cloth asset with a simulation mesh: a cloth with the render vertices on the simulation vertices, weight map, tethers, properties" )
        try
        {
            for ( UInt32 form=0; form<2; ++form )
            {
                const bool stringPaths = 1 == form;
                GUCEF::vector< UInt8 > bytes;
                BuildClothAssetPackage( COLLECTION_SIMULATED, stringPaths, 0.0f, bytes );
                CAssetScene scene;
                CConversionReport report;
                ASSERT_TRUE( ImportPackage( "chaos/CA_Sim.uasset", bytes, scene, report ) );
                ASSERT_TRUE( 1 == scene.cloths.size() );
                const CAssetCloth& cloth = scene.cloths[ 0 ];
                ASSERT_TRUE( IsSimulatedCloth( scene, cloth ) );
                ASSERT_TRUE( CLOTHMAPPING_DIRECT == cloth.mapping && 4 == cloth.renderToSim.size() );
                for ( UInt32 r=0; r<4; ++r )
                    ASSERT_TRUE( r == cloth.renderToSim[ r ] );
                ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "DampingCoefficient" ) );
                ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "not enabled: EdgeSpringStiffness" ) );
                ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Chaos cloth asset on a skin that writes its joint names in another case: the bones of the simulation vertices are joints by name without regard to case" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildClothAssetPackage( COLLECTION_SIMULATED, false, 0.0f, bytes );
            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( ImportPackage( "chaos/CA_Case.uasset", bytes, scene, report ) );
            ASSERT_TRUE( 1 == scene.cloths.size() );
            const CAssetCloth first = scene.cloths[ 0 ];
            ASSERT_TRUE( first.skin >= 0 && !first.simJoints.empty() );

            // the joints of the skin are named in capitals, the skeleton of the asset keeps its own case
            const CAssetSkin& skin = scene.skins[ (size_t) first.skin ];
            for ( size_t j=0; j<skin.joints.size(); ++j )
                scene.nodes[ skin.joints[ j ] ].name = scene.nodes[ skin.joints[ j ] ].name.Uppercase();

            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "CA_Case.uasset" ) );
            CUnrealChaosClothReader reader;
            CORE::CString error;
            ASSERT_TRUE( reader.ReadClothAsset( package, 0, error ) );
            Int32 clothIndex = -1;
            CConversionReport second;
            ASSERT_TRUE( CUnrealOutfitConverter::AddCloth( reader, 0, 0, (UInt32) first.mesh, (UInt32) first.skin, CUnrealOutfitConverter::TUInt32Vector(), GUCEF_NULL, scene, second, clothIndex ) );
            ASSERT_TRUE( clothIndex >= 0 && 0 == CountReportItems( second, REPORTITEM_ERROR, "" ) );
            const CAssetCloth& again = scene.cloths[ (size_t) clothIndex ];
            ASSERT_TRUE( again.simJoints == first.simJoints && again.simWeights == first.simWeights );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Chaos cloth asset with render vertices off the simulation mesh: each on its nearest simulation triangle, given back in the reference pose" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildClothAssetPackage( COLLECTION_SIMULATED, false, 0.5f, bytes );
            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( ImportPackage( "chaos/CA_Proxy.uasset", bytes, scene, report ) );
            ASSERT_TRUE( 1 == scene.cloths.size() );
            const CAssetCloth& cloth = scene.cloths[ 0 ];
            ASSERT_TRUE( IsSimulatedCloth( scene, cloth ) );
            ASSERT_TRUE( CLOTHMAPPING_PROXY == cloth.mapping && 1 == cloth.proxyInfluences && 4 == cloth.proxyTriangles.size() && cloth.renderToSim.empty() );
            const CAssetSubMesh& render = scene.meshes[ (size_t) cloth.mesh ].subMeshes[ 0 ];
            for ( UInt32 r=0; r<4; ++r )
            {
                // b0 A + b1 B + b2 C + d n: the simulation normals point up, so n is up
                const Float32* data = &cloth.proxyData[ r * CAssetCloth::ProxyDataStride ];
                const UInt32 triangle = cloth.proxyTriangles[ r ];
                Float64 position[ 3 ] = { 0.0, 0.0, 0.0 };
                for ( UInt32 k=0; k<3; ++k )
                    for ( UInt32 c=0; c<3; ++c )
                        position[ c ] += data[ k ] * cloth.simPositions[ cloth.simTriangles[ triangle * 3 + k ] * 3 + c ];
                position[ 2 ] += data[ 3 ];
                ASSERT_TRUE( Near( data[ 0 ] + data[ 1 ] + data[ 2 ], 1.0, 1e-5 ) && Near( data[ 3 ], 0.5, 1e-4 ) && 1.0f == data[ 4 ] );
                for ( UInt32 c=0; c<3; ++c )
                    ASSERT_TRUE( Near( position[ c ], render.positions[ r * 3 + c ], 1e-4 ) );
            }
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "nearest simulation triangle" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Outfit resizing: the RBF of a body part moves positions onto a body made by an affine map exactly; another topology is an error" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildOutfitAssetPackage( bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "OA_Test.uasset" ) );
            CUnrealChaosClothReader reader;
            CORE::CString error;
            ASSERT_TRUE( reader.ReadOutfitAsset( package, 0, error ) );
            ASSERT_TRUE( 1 == CUnrealOutfitConverter::GetBodyPartCount( reader.GetOutfitCollection() ) );
            ASSERT_FALSE( CUnrealOutfitConverter::HasCustomResizing( reader.GetPieces()[ 0 ].GetLods()[ 0 ] ) );

            CUnrealOutfitConverter::TFloatVector target;
            for ( UInt32 v=0; v<BodyVertexCount; ++v )
            {
                Float64 p[ 3 ], t[ 3 ];
                BodyVertex( v, p );
                TargetOf( p, t );
                for ( UInt32 c=0; c<3; ++c )
                    target.push_back( (Float32) t[ c ] );
            }

            // garment positions in and around the body, the samples themselves among them
            const Float64 garment[] = { 5.0, 5.0, 105.0,  -3.0, 12.0, 98.0,  0.0, 0.0, 100.0,  14.0, -2.0, 111.0,  10.0, 10.0, 110.0 };
            CUnrealOutfitConverter::TFloatVector positions( garment, garment + 15 );
            ASSERT_TRUE( CUnrealOutfitConverter::ResizeToBody( reader.GetOutfitCollection(), 0, target, positions, error ) );
            for ( UInt32 v=0; v<5; ++v )
            {
                Float64 expected[ 3 ];
                TargetOf( &garment[ v * 3 ], expected );
                for ( UInt32 c=0; c<3; ++c )
                    ASSERT_TRUE( Near( positions[ v * 3 + c ], expected[ c ], 1e-3 ) );
            }

            // the target body is the body the outfit was made on: nothing moves
            CUnrealOutfitConverter::TFloatVector same;
            for ( UInt32 v=0; v<BodyVertexCount; ++v )
            {
                Float64 p[ 3 ];
                BodyVertex( v, p );
                for ( UInt32 c=0; c<3; ++c )
                    same.push_back( (Float32) p[ c ] );
            }
            positions.assign( garment, garment + 15 );
            ASSERT_TRUE( CUnrealOutfitConverter::ResizeToBody( reader.GetOutfitCollection(), 0, same, positions, error ) );
            for ( UInt32 i=0; i<15; ++i )
                ASSERT_TRUE( Near( positions[ i ], garment[ i ], 1e-4 ) );

            // a body with fewer vertices than the samples name, a part that does not exist
            same.resize( 6 * 3 );
            ASSERT_FALSE( CUnrealOutfitConverter::ResizeToBody( reader.GetOutfitCollection(), 0, same, positions, error ) );
            ASSERT_TRUE( error.HasSubstr( "another topology" ) >= 0 );
            ASSERT_FALSE( CUnrealOutfitConverter::ResizeToBody( reader.GetOutfitCollection(), 1, target, positions, error ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Outfit resizer: a body that is the body of the outfit leaves the garment, another body moves it with its normals and tangents; custom resizing and missing resizing data are refused" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildOutfitAssetPackage( bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "OA_Test.uasset" ) );
            CUnrealChaosClothReader reader;
            CORE::CString error;
            ASSERT_TRUE( reader.ReadOutfitAsset( package, 0, error ) );

            // bodies of one section and one bone: the body of the outfit, and the body made by the affine map
            CUnrealReferenceSkeleton::TBoneVector bones( 1 );
            memset( &bones[ 0 ].rotation, 0, sizeof( bones[ 0 ].rotation ) );
            memset( &bones[ 0 ].translation, 0, sizeof( bones[ 0 ].translation ) );
            bones[ 0 ].name = "root";
            bones[ 0 ].parent = -1;
            bones[ 0 ].rotation[ 3 ] = 1.0;
            bones[ 0 ].scale[ 0 ] = bones[ 0 ].scale[ 1 ] = bones[ 0 ].scale[ 2 ] = 1.0;
            CUnrealSkeletalMesh same, other;
            same.SetName( "SKM_Body" );
            other.SetName( "SKM_Body" );
            same.GetSkeleton().SetBones( bones );
            other.GetSkeleton().SetBones( bones );
            CUnrealSkeletalMesh::SLod lod;
            lod.sections.resize( 1 );
            lod.sections[ 0 ].boneMap.push_back( 0 );
            CUnrealSkeletalMesh::SLod lodOther = lod;
            for ( UInt32 v=0; v<BodyVertexCount; ++v )
            {
                CUnrealSkeletalMesh::SVertex vertex;
                memset( &vertex, 0, sizeof( vertex ) );
                vertex.weights[ 0 ] = 65535;
                Float64 p[ 3 ], t[ 3 ];
                BodyVertex( v, p );
                TargetOf( p, t );
                for ( UInt32 c=0; c<3; ++c )
                    vertex.position[ c ] = (Float32) p[ c ];
                lod.sections[ 0 ].vertices.push_back( vertex );
                for ( UInt32 c=0; c<3; ++c )
                    vertex.position[ c ] = (Float32) t[ c ];
                lodOther.sections[ 0 ].vertices.push_back( vertex );
            }
            same.GetLods().push_back( lod );
            other.GetLods().push_back( lodOther );

            CUnrealOutfitConverter::CResizeField field;
            CUnrealOutfitResizer::SPlan plan;
            CORE::CString refusal;
            ASSERT_TRUE( CUnrealOutfitResizer::Prepare( reader.GetOutfitCollection(), false, same, same.GetSkeleton(), field, plan, refusal ) );
            ASSERT_TRUE( !plan.resize && 6 == plan.sampleCount && plan.largestDisplacement < 1e-4 && 0 == plan.bodyPart );
            ASSERT_TRUE( CUnrealOutfitResizer::Prepare( reader.GetOutfitCollection(), false, other, other.GetSkeleton(), field, plan, refusal ) );
            ASSERT_TRUE( plan.resize && plan.largestDisplacement > 1.0 );

            // a garment vertex at a corner of the body with the normal up and tangents along x and y
            CUnrealSkeletalMesh garment;
            garment.SetName( "G" );
            garment.GetSkeleton().SetBones( bones );
            CUnrealSkeletalMesh::SLod garmentLod;
            garmentLod.sections.resize( 1 );
            CUnrealSkeletalMesh::SVertex vertex;
            memset( &vertex, 0, sizeof( vertex ) );
            vertex.position[ 0 ] = 5.0f; vertex.position[ 1 ] = 5.0f; vertex.position[ 2 ] = 105.0f;
            vertex.tangentX[ 0 ] = 1.0f;
            vertex.tangentY[ 1 ] = 1.0f;
            vertex.tangentZ[ 2 ] = 1.0f;
            vertex.tangentZ[ 3 ] = 1.0f;
            garmentLod.sections[ 0 ].vertices.push_back( vertex );
            garment.GetLods().push_back( garmentLod );
            CUnrealOutfitResizer::ResizeGarment( field, garment );
            const CUnrealSkeletalMesh::SVertex& moved = garment.GetLods()[ 0 ].sections[ 0 ].vertices[ 0 ];
            Float64 expected[ 3 ], at[ 3 ] = { 5.0, 5.0, 105.0 };
            TargetOf( at, expected );
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( Near( moved.position[ c ], expected[ c ], 1e-3 ) );
            // the tangents are the columns of the Jacobian of the map, the normal is perpendicular to both: ( -0.09, 0, 0.99 ) of unit length
            const Float64 length = sqrt( 1.1 * 1.1 + 0.1 * 0.1 );
            ASSERT_TRUE( Near( moved.tangentX[ 0 ], 1.1 / length, 1e-3 ) && Near( moved.tangentX[ 2 ], 0.1 / length, 1e-3 ) && Near( moved.tangentY[ 1 ], 1.0, 1e-3 ) );
            const Float64 normalLength = sqrt( 0.09 * 0.09 + 0.99 * 0.99 );
            ASSERT_TRUE( Near( moved.tangentZ[ 0 ], -0.09 / normalLength, 1e-3 ) && Near( moved.tangentZ[ 1 ], 0.0, 1e-3 ) && Near( moved.tangentZ[ 2 ], 0.99 / normalLength, 1e-3 ) && Near( moved.tangentZ[ 3 ], 1.0, 1e-6 ) );

            // refusals by name
            ASSERT_FALSE( CUnrealOutfitResizer::Prepare( reader.GetOutfitCollection(), true, other, other.GetSkeleton(), field, plan, refusal ) );
            ASSERT_TRUE( refusal.HasSubstr( "custom resizing" ) >= 0 );
            CUnrealManagedArrayCollection empty;
            ASSERT_FALSE( CUnrealOutfitResizer::Prepare( empty, false, other, other.GetSkeleton(), field, plan, refusal ) );
            ASSERT_TRUE( refusal.HasSubstr( "no body part" ) >= 0 );
            CUnrealSkeletalMesh smaller = other;
            smaller.GetLods()[ 0 ].sections[ 0 ].vertices.resize( 4 );
            ASSERT_FALSE( CUnrealOutfitResizer::Prepare( reader.GetOutfitCollection(), false, smaller, smaller.GetSkeleton(), field, plan, refusal ) );
            ASSERT_TRUE( refusal.HasSubstr( "another topology" ) >= 0 );

            // the part is the one whose skeletal mesh names the body, else the first
            CORE::CString source;
            bool names = true;
            ASSERT_TRUE( 0 == CUnrealOutfitResizer::ChoosePart( reader.GetOutfitCollection(), "SKM_Body", source, names ) && !names );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Outfit selection: the worn outfit by wardrobe item, else the outfit assets; the skeletal meshes the outfits and their Dataflow graphs import are its sources" )
        try
        {
            CORE::CString::StringVector none;
            CORE::CString::StringVector shirt;
            shirt.push_back( "/Game/C/SKM_Shirt" );
            CORE::CString::StringVector graphMeshes;
            graphMeshes.push_back( "/Game/C/SKM_Shirt" );
            graphMeshes.push_back( "/Game/C/SKM_Trousers" );
            CORE::CString::StringVector otherMeshes;
            otherMeshes.push_back( "/Game/Other/SKM_Hat" );

            // no wardrobe item names an outfit: the outfit asset is worn, its cloth asset is a source of it
            CUnrealOutfitSelection selection;
            const UInt32 outfit = selection.AddOutfit( "/Game/C/OA_Outfit", "ChaosOutfitAsset", "/Game/C/DF_Outfit", none );
            const UInt32 cloth = selection.AddOutfit( "/Game/C/CA_Outfit", "ChaosClothAsset", CORE::CString::Empty, shirt );
            selection.AddDataflowGraph( "/Game/C/DF_Outfit", graphMeshes, true );
            selection.AddDataflowGraph( "/Game/Other/DF_Other", otherMeshes, false );
            selection.Select();
            ASSERT_TRUE( 2 == selection.GetOutfitCount() && selection.IsWorn( outfit ) && !selection.IsWorn( cloth ) && selection.IsAnyWorn() );
            ASSERT_TRUE( selection.IsOutfitSource( "/Game/C/SKM_Shirt" ) && selection.IsOutfitSource( "/Game/C/SKM_Trousers" ) );
            ASSERT_FALSE( selection.IsOutfitSource( "/Game/Other/SKM_Hat" ) || selection.IsOutfitSource( "/Game/C/SKM_Body" ) );

            // a wardrobe item puts on the cloth asset: only that is worn
            selection.AddWardrobePrincipal( "/Game/C/CA_Outfit.CA_Outfit" );
            selection.Select();
            ASSERT_TRUE( !selection.IsWorn( outfit ) && selection.IsWorn( cloth ) && selection.IsOutfitSource( "/Game/C/SKM_Trousers" ) );

            // only cloth assets: they are worn; a graph of the character that no outfit names still feeds them
            CUnrealOutfitSelection clothOnly;
            const UInt32 only = clothOnly.AddOutfit( "/Game/C/CA_Outfit", "ChaosClothAsset", CORE::CString::Empty, none );
            clothOnly.AddDataflowGraph( "/Game/C/DF_Cloth", graphMeshes, true );
            clothOnly.Select();
            ASSERT_TRUE( clothOnly.IsWorn( only ) && clothOnly.IsOutfitSource( "/Game/C/SKM_Trousers" ) );

            // no outfit: no skeletal mesh is a source
            CUnrealOutfitSelection empty;
            empty.AddDataflowGraph( "/Game/C/DF_Cloth", graphMeshes, true );
            empty.Select();
            ASSERT_FALSE( empty.IsAnyWorn() || empty.IsOutfitSource( "/Game/C/SKM_Shirt" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Dataflow graph on its own: converted as a recipe, its nodes and imported skeletal meshes in the extras of the scene" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildDataflowPackage( bytes );
            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( ImportPackage( "chaos/DF_Test.uasset", bytes, scene, report ) );
            const CORE::CDataNode* graphs = scene.extras.FindChild( "dataflowGraphs" );
            ASSERT_TRUE( GUCEF_NULL != graphs && 1 == graphs->GetNrOfDirectChildNodes() );
            const CORE::CDataNode* graph = *graphs->ConstBegin();
            ASSERT_TRUE( "DF_Test" == graph->GetAttributeValue( "name" ).AsString() && 3 == graph->GetAttributeValue( "nodes" ).AsUInt32() );
            ASSERT_TRUE( "ClothAssetTerminal, SkeletalMeshImport" == graph->GetAttributeValue( "nodeKinds" ).AsString() );
            const CORE::CDataNode* meshes = graph->FindChild( "skeletalMeshes" );
            ASSERT_TRUE( GUCEF_NULL != meshes && 2 == meshes->GetNrOfDirectChildNodes() && "/Game/C/SKM_Shirt" == ( *meshes->ConstBegin() )->GetValue().AsString() );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Converted as a recipe" ) && 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
