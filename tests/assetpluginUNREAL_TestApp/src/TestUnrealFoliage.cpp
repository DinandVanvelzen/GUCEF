/*
 *  assetpluginUNREAL_TestApp: Tests of the foliage type, grass type and spawner readers and converters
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

#include "AssetConverterLib.h"

#include "assetpluginUNREAL_UnrealVersions.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealFoliageTypeReader.h"
#include "assetpluginUNREAL_CUnrealFoliageConverter.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealFoliage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

static CTestType T( const char* name ) { return CTestType( name ); }
static CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

static bool
Near( Float64 a, Float64 b, Float64 tolerance = 1e-5 )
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

static UInt32
CountReferences( const CAssetScene& scene, const CORE::CString& kind )
{
    UInt32 count = 0;
    for ( size_t r=0; r<scene.references.size(); ++r )
        if ( scene.references[ r ].kind == kind )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

static void
WriteFloat( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, double value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "FloatProperty" ) );
    b.F32( (Float32) value );
    p.End( o );
}

static void
WriteInt( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "IntProperty" ) );
    b.I32( value );
    p.End( o );
}

static void
WriteBool( CTestPropertyWriter& p, const char* name, bool value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "BoolProperty" ), value );
    p.End( o );
}

static void
WriteObject( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 index )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ObjectProperty" ) );
    b.I32( index );
    p.End( o );
}

static void
WriteEnum( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* enumName, const char* value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ByteProperty", T( enumName ) ) );
    package.names.WriteName( b, value );
    p.End( o );
}

/** A FloatInterval or Int32Interval whose members are only written when they differ from the default: a negative flag leaves the member out */
static void
WriteInterval( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, bool integer, bool hasMin, double minimum, bool hasMax, double maximum )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( integer ? "Int32Interval" : "FloatInterval" ) );
    if ( hasMin )
    {
        CTestPropertyWriter::SOpen m = p.Begin( "Min", T( integer ? "IntProperty" : "FloatProperty" ) );
        if ( integer ) b.I32( (Int32) minimum ); else b.F32( (Float32) minimum );
        p.End( m );
    }
    if ( hasMax )
    {
        CTestPropertyWriter::SOpen m = p.Begin( "Max", T( integer ? "IntProperty" : "FloatProperty" ) );
        if ( integer ) b.I32( (Int32) maximum ); else b.F32( (Float32) maximum );
        p.End( m );
    }
    p.None();
    p.End( o );
}

/** A PerPlatformFloat or PerPlatformInt in its editor form: not cooked, the default value and an empty table */
static void
WritePerPlatform( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, bool integer, double value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( integer ? "PerPlatformInt" : "PerPlatformFloat" ), false, 0, p.IsNewLayout() );
    b.Bool32( false );
    if ( integer ) b.I32( (Int32) value ); else b.F32( (Float32) value );
    b.I32( 0 );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

static const char* const MeshPackageName = "/Game/F/SM_A";

/** The package of the foliage type "FT_Test": the settings of the first test case when 'full' is set, none otherwise */
static void
BuildFoliageTypePackage( Int32 legacy, Int32 ue4, Int32 ue5, bool full, const char* className, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = "/Game/F/FT_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Foliage" );
    const Int32 typeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, className );
    const Int32 meshPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, MeshPackageName );
    const Int32 meshObject = writer.AddImport( "/Script/Engine", "StaticMesh", meshPackage, "SM_A" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    if ( full )
    {
        WriteObject( p, body, "Mesh", meshObject );
        WriteFloat( p, body, "Density", 10.0 );
        WriteInterval( p, body, "ScaleX", false, true, 0.8, true, 1.2 );
        WriteBool( p, "AlignToNormal", false );
        WriteInterval( p, body, "CullDistance", true, false, 0.0, true, 21000.0 );
        WriteFloat( p, body, "RandomPitchAngle", 3.0 );
    }
    p.None();
    writer.AddExport( typeClass, 0, "FT_Test", body );
    writer.Build( bytes );
}

/** The values of the full foliage type of the tests, in the units of Unreal */
static bool
CheckFullType( const CAssetFoliageType& type, bool resolved )
{
    if ( !Near( type.density, 1e-5, 1e-9 ) || CAssetFoliageType::SCALING_UNIFORM != type.scaling )
        return false;
    for ( UInt32 a=0; a<3; ++a )
        if ( !Near( type.scaleMin[ a ], 0.8 ) || !Near( type.scaleMax[ a ], 1.2 ) )
            return false;
    if ( type.alignToNormal || !type.randomYaw || !Near( type.cullEnd, 21000.0 ) || !Near( type.cullStart, 0.0 ) )
        return false;
    if ( !Near( type.groundSlopeMax, 45.0 ) || !Near( type.groundSlopeMin, 0.0 ) || "NoCollision" != type.collisionProfile || !type.castShadows )
        return false;
    if ( !Near( type.randomPitchAngle, 3.0 ) || !Near( type.radius, 0.0 ) || !Near( type.minimumLayerWeight, 0.5 ) )
        return false;
    const CORE::CString objectPath = "/Game/F/SM_A.SM_A";
    return resolved ? ( "work/foliage/SM_A.uasset" == type.mesh || type.mesh.HasSubstr( "SM_A.uasset" ) >= 0 ) : objectPath == type.mesh;
}

/*-------------------------------------------------------------------------*/

/** The package of the grass type "LGT_Test" with two varieties: the first with a mesh and settings, the second with a grid flag only */
static void
BuildGrassTypePackage( Int32 legacy, Int32 ue4, Int32 ue5, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = "/Game/F/LGT_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Landscape" );
    const Int32 typeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "LandscapeGrassType" );
    const Int32 meshPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, MeshPackageName );
    const Int32 meshObject = writer.AddImport( "/Script/Engine", "StaticMesh", meshPackage, "SM_A" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen a = p.Begin( "GrassVarieties", T( "ArrayProperty", StructType( "GrassVariety" ) ) );
    body.I32( 2 );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "GrassVarieties", "GrassVariety" );

    WriteObject( p, body, "GrassMesh", meshObject );
    WritePerPlatform( p, body, "GrassDensity", false, 200.0 );
    WritePerPlatform( p, body, "EndCullDistance", true, 8000.0 );
    WriteEnum( writer, p, body, "Scaling", "EGrassScaling", "EGrassScaling::LockXY" );
    WriteInterval( p, body, "ScaleX", false, true, 0.5, true, 1.0 );
    WriteInterval( p, body, "ScaleZ", false, true, 1.0, true, 2.0 );
    WriteBool( p, "bUseGrid", false );
    WriteFloat( p, body, "PlacementJitter", 0.5 );
    p.None();

    WriteBool( p, "bUseGrid", false );
    p.None();

    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( a );
    p.None();
    writer.AddExport( typeClass, 0, "LGT_Test", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** The package of the spawner "PFS_Test": tile size 5000 and two foliage type assets */
static void
BuildSpawnerPackage( Int32 legacy, Int32 ue4, Int32 ue5, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = "/Game/F/PFS_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Foliage" );
    const Int32 spawnerClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ProceduralFoliageSpawner" );
    const Int32 packageA = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/F/FT_A" );
    const Int32 objectA = writer.AddImport( "/Script/Foliage", "FoliageType_InstancedStaticMesh", packageA, "FT_A" );
    const Int32 packageB = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/F/FT_B" );
    const Int32 objectB = writer.AddImport( "/Script/Foliage", "FoliageType_InstancedStaticMesh", packageB, "FT_B" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    WriteFloat( p, body, "TileSize", 5000.0 );
    CTestPropertyWriter::SOpen a = p.Begin( "FoliageTypes", T( "ArrayProperty", StructType( "FoliageTypeObject" ) ) );
    body.I32( 2 );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "FoliageTypes", "FoliageTypeObject" );
    WriteObject( p, body, "FoliageTypeObject", objectA );
    WriteBool( p, "bIsAsset", true );
    p.None();
    WriteObject( p, body, "FoliageTypeObject", objectB );
    WriteBool( p, "bIsAsset", true );
    p.None();
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( a );
    p.None();
    writer.AddExport( spawnerClass, 0, "PFS_Test", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** Imports a package file below the work folder with the importer unreal, as the pipeline does; the scene the importer made */
static bool
ImportFoliagePackage( const CORE::CString& relativePath, CAssetScene& scene, CConversionReport& report )
{
    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unreal", importer ) )
        return false;
    CAssetPackManifest manifest;
    manifest.id = "foliage";
    manifest.source = WorkVfsPath( "foliage_pack" );
    manifest.importer = "unreal";
    manifest.intermediate = WorkVfsPath( "foliage_intermediate" );
    CAssetPackContext context;
    if ( !context.Open( manifest ) )
        return false;
    importer->IndexPack( context );
    report.SelectAsset( relativePath );
    return importer->Import( context.ToVfsPath( relativePath ), context, scene, report );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealFoliageTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Foliage" );

    GUCEF_TESTFW_TESTCASE( "Foliage: a foliage type of UE 5 takes the values it stores in units of Unreal and the engine defaults for the rest" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildFoliageTypePackage( -8, 522, 1012, true, "FoliageType_InstancedStaticMesh", bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "foliage" ) );
        CAssetFoliageType type;
        CORE::CString::StringVector notes;
        CORE::CString error;
        CUnrealObjectPathResolver resolver;
        ASSERT_TRUE( CUnrealFoliageTypeReader::ReadFoliageType( package, 0, &resolver, type, notes, error ) );
        ASSERT_TRUE( "FT_Test" == type.name && CheckFullType( type, false ) );
        // an unresolved mesh is a warning of the reader and the object path stays in the extras
        ASSERT_TRUE( 1 == notes.size() && 0 == notes[ 0 ].HasSubstr( CUnrealFoliageTypeReader::WarningPrefix ) );

        // the mesh in the pack becomes its VFS path
        resolver.AddPackage( MeshPackageName, "work/foliage/SM_A.uasset" );
        notes.clear();
        ASSERT_TRUE( CUnrealFoliageTypeReader::ReadFoliageType( package, 0, &resolver, type, notes, error ) );
        ASSERT_TRUE( CheckFullType( type, true ) && notes.empty() );
        ASSERT_TRUE( "/Game/F/SM_A.SM_A" == type.extras.GetAttributeValue( "meshObjectPath" ).AsString() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: the UE 4 form gives the same values" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildFoliageTypePackage( -7, 517, 0, true, "FoliageType_InstancedStaticMesh", bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "foliage" ) );
        CAssetFoliageType type;
        CORE::CString::StringVector notes;
        CORE::CString error;
        CUnrealObjectPathResolver resolver;
        ASSERT_TRUE( CUnrealFoliageTypeReader::ReadFoliageType( package, 0, &resolver, type, notes, error ) );
        ASSERT_TRUE( CheckFullType( type, false ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: a foliage type without stored settings has the defaults of the engine" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildFoliageTypePackage( -8, 522, 1012, false, "FoliageType_InstancedStaticMesh", bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "foliage" ) );
        CAssetFoliageType type;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CUnrealFoliageTypeReader::ReadFoliageType( package, 0, GUCEF_NULL, type, notes, error ) );
        ASSERT_TRUE( Near( type.density, 1e-4, 1e-9 ) && Near( type.radius, 0.0 ) && type.mesh.IsNULLOrEmpty() );
        ASSERT_TRUE( type.alignToNormal && type.randomYaw && Near( type.alignMaxAngle, 0.0 ) && Near( type.randomPitchAngle, 0.0 ) );
        ASSERT_TRUE( Near( type.groundSlopeMin, 0.0 ) && Near( type.groundSlopeMax, 45.0 ) && Near( type.heightMin, -262144.0 ) && Near( type.heightMax, 262144.0 ) );
        ASSERT_TRUE( Near( type.zOffsetMin, 0.0 ) && Near( type.zOffsetMax, 0.0 ) && Near( type.cullStart, 0.0 ) && Near( type.cullEnd, 0.0 ) && Near( type.windDisableDistance, 0.0 ) );
        ASSERT_TRUE( type.castShadows && "NoCollision" == type.collisionProfile && type.includeLayers.empty() && type.excludeLayers.empty() );
        ASSERT_TRUE( Near( type.minimumLayerWeight, 0.5 ) && Near( type.minimumExclusionLayerWeight, 0.5 ) && !type.useGrid );
        for ( UInt32 a=0; a<3; ++a )
            ASSERT_TRUE( Near( type.scaleMin[ a ], 1.0 ) && Near( type.scaleMax[ a ], 1.0 ) );
        ASSERT_TRUE( notes.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: a grass type gives one placement rule per variety, a variety without a mesh is kept and warned about" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildGrassTypePackage( -8, 522, 1012, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "foliage" ) );
        CAssetGrassType grass;
        CORE::CString::StringVector notes;
        CORE::CString error;
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( MeshPackageName, "work/foliage/SM_A.uasset" );
        ASSERT_TRUE( CUnrealFoliageTypeReader::ReadGrassType( package, 0, &resolver, grass, notes, error ) );
        ASSERT_TRUE( "LGT_Test" == grass.name && 2 == grass.varieties.size() );
        const CAssetFoliageType& first = grass.varieties[ 0 ];
        ASSERT_TRUE( Near( first.density, 2e-4, 1e-9 ) && Near( first.cullEnd, 8000.0 ) && CAssetFoliageType::SCALING_LOCKXY == first.scaling );
        ASSERT_TRUE( Near( first.scaleMin[ 0 ], 0.5 ) && Near( first.scaleMax[ 0 ], 1.0 ) && Near( first.scaleMin[ 1 ], 0.5 ) && Near( first.scaleMax[ 1 ], 1.0 ) );
        ASSERT_TRUE( Near( first.scaleMin[ 2 ], 1.0 ) && Near( first.scaleMax[ 2 ], 2.0 ) && !first.useGrid && Near( first.placementJitter, 0.5 ) );
        ASSERT_TRUE( first.mesh.HasSubstr( "SM_A.uasset" ) >= 0 && first.randomYaw && first.alignToNormal );
        const CAssetFoliageType& second = grass.varieties[ 1 ];
        ASSERT_TRUE( second.mesh.IsNULLOrEmpty() && !second.useGrid && Near( second.density, 4e-4, 1e-9 ) && Near( second.placementJitter, 1.0 ) );
        ASSERT_TRUE( 1 == notes.size() && notes[ 0 ].HasSubstr( "grass variety 1 of LGT_Test without a mesh" ) >= 0 );

        // the same asset in the UE 4 layout
        GUCEF::vector< UInt8 > bytes4;
        BuildGrassTypePackage( -7, 517, 0, bytes4 );
        CUnrealPackage package4;
        ASSERT_TRUE( package4.OpenMemory( &bytes4[ 0 ], (UInt32) bytes4.size(), "foliage" ) );
        CAssetGrassType grass4;
        notes.clear();
        ASSERT_TRUE( CUnrealFoliageTypeReader::ReadGrassType( package4, 0, &resolver, grass4, notes, error ) );
        ASSERT_TRUE( 2 == grass4.varieties.size() && Near( grass4.varieties[ 0 ].density, 2e-4, 1e-9 ) && Near( grass4.varieties[ 0 ].cullEnd, 8000.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: a procedural foliage spawner keeps its settings as data and relates to its foliage types" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildSpawnerPackage( -8, 522, 1012, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "foliage" ) );
        CUnrealObjectPathResolver resolver;
        CAssetScene scene;
        resolver.SetRecorder( &scene );
        CConversionReport report;
        report.SelectAsset( "PFS_Test" );
        UInt32 rootNode = 99;
        ASSERT_TRUE( CUnrealFoliageConverter::AddProceduralSpawnerAsset( package, 0, resolver, scene, report, rootNode ) );
        ASSERT_TRUE( 0 == rootNode && 1 == scene.nodes.size() && "PFS_Test" == scene.nodes[ 0 ].name );
        const CORE::CDataNode* spawner = scene.extras.FindChild( "proceduralFoliageSpawner" );
        ASSERT_TRUE( GUCEF_NULL != spawner );
        ASSERT_TRUE( Near( spawner->GetAttributeValue( "tileSize" ).AsFloat64(), 5000.0 ) && 10 == spawner->GetAttributeValue( "numUniqueTiles" ).AsInt32() );
        ASSERT_TRUE( Near( spawner->GetAttributeValue( "minimumQuadTreeSize" ).AsFloat64(), 100.0 ) && 42 == spawner->GetAttributeValue( "randomSeed" ).AsInt32() );
        const CORE::CDataNode* types = spawner->FindChild( "types" );
        ASSERT_TRUE( GUCEF_NULL != types && 2 == types->GetNrOfDirectChildNodes() );
        ASSERT_TRUE( "/Game/F/FT_A.FT_A" == types->GetFirstChild()->GetAttributeValue( "path" ).AsString() && types->GetFirstChild()->GetAttributeValue( "isAsset" ).AsBool() );
        ASSERT_TRUE( "/Game/F/FT_B.FT_B" == types->GetFirstChild()->GetNext()->GetAttributeValue( "path" ).AsString() );
        ASSERT_TRUE( 2 == CountReferences( scene, CAssetReference::KindDependsOn ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: the converters make the entry of the scene, the root node and the report items" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildFoliageTypePackage( -8, 522, 1012, true, "FoliageType_InstancedStaticMesh", bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "foliage" ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( MeshPackageName, "work/foliage/SM_A.uasset" );
        CAssetScene scene;
        resolver.SetRecorder( &scene );
        CConversionReport report;
        report.SelectAsset( "FT_Test" );
        UInt32 rootNode = 99;
        ASSERT_TRUE( CUnrealFoliageConverter::AddFoliageTypeAsset( package, 0, resolver, scene, report, rootNode ) );
        ASSERT_TRUE( 1 == scene.foliageTypes.size() && 0 == rootNode && 1 == scene.nodes.size() && scene.meshes.empty() );
        ASSERT_TRUE( "FT_Test" == scene.nodes[ 0 ].name && scene.nodes[ 0 ].prefabInstance.HasSubstr( "SM_A.uasset" ) >= 0 );
        ASSERT_TRUE( 0 == scene.nodes[ 0 ].extras.GetAttributeValue( "foliageType" ).AsInt32() );
        ASSERT_TRUE( 1 == CountReferences( scene, CAssetReference::KindUsesMesh ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "foliage type: mesh" ) && 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        // a collision profile and landscape layer filters are kept as data and reported
        CAssetFoliageType blocking;
        blocking.collisionProfile = "BlockAll";
        blocking.includeLayers.push_back( "Grass" );
        scene.foliageTypes.push_back( blocking );
        GUCEF::vector< UInt8 > actorBytes;
        BuildFoliageTypePackage( -8, 522, 1012, false, "FoliageType_Actor", actorBytes );
        CUnrealPackage actorPackage;
        ASSERT_TRUE( actorPackage.OpenMemory( &actorBytes[ 0 ], (UInt32) actorBytes.size(), "foliage" ) );
        CAssetScene actorScene;
        CConversionReport actorReport;
        actorReport.SelectAsset( "FT_Test" );
        ASSERT_TRUE( CUnrealFoliageConverter::AddFoliageTypeAsset( actorPackage, 0, resolver, actorScene, actorReport, rootNode ) );
        ASSERT_TRUE( 1 == CountReportItems( actorReport, REPORTITEM_APPROXIMATION, "places Blueprint actors" ) );

        // the grass type: a root node with a child per variety
        GUCEF::vector< UInt8 > grassBytes;
        BuildGrassTypePackage( -8, 522, 1012, grassBytes );
        CUnrealPackage grassPackage;
        ASSERT_TRUE( grassPackage.OpenMemory( &grassBytes[ 0 ], (UInt32) grassBytes.size(), "foliage" ) );
        CAssetScene grassScene;
        CConversionReport grassReport;
        grassReport.SelectAsset( "LGT_Test" );
        ASSERT_TRUE( CUnrealFoliageConverter::AddGrassTypeAsset( grassPackage, 0, resolver, grassScene, grassReport, rootNode ) );
        ASSERT_TRUE( 1 == grassScene.grassTypes.size() && 3 == grassScene.nodes.size() && 0 == grassScene.nodes[ 0 ].extras.GetAttributeValue( "grassType" ).AsInt32() );
        ASSERT_TRUE( "LGT_Test_0" == grassScene.nodes[ 1 ].name && grassScene.nodes[ 1 ].prefabInstance.HasSubstr( "SM_A.uasset" ) >= 0 && grassScene.nodes[ 2 ].prefabInstance.IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == CountReportItems( grassReport, REPORTITEM_WARNING, "without a mesh" ) && 0 == grassReport.GetItemCount( REPORTITEM_ERROR ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: the importer converts a package with a foliage type to a scene with one foliage type, one root node and no mesh" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildFoliageTypePackage( -8, 522, 1012, true, "FoliageType_InstancedStaticMesh", bytes );
        ASSERT_TRUE( WriteWorkFile( "foliage_pack/Content/FT_Test.uasset", bytes ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportFoliagePackage( "Content/FT_Test.uasset", scene, report ) );
        ASSERT_TRUE( 1 == scene.foliageTypes.size() && 1 == scene.nodes.size() && scene.meshes.empty() && 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        ASSERT_TRUE( Near( scene.foliageTypes[ 0 ].density, 1e-5, 1e-9 ) && Near( scene.foliageTypes[ 0 ].cullEnd, 21000.0 ) );

        GUCEF::vector< UInt8 > grassBytes;
        BuildGrassTypePackage( -8, 522, 1012, grassBytes );
        ASSERT_TRUE( WriteWorkFile( "foliage_pack/Content/LGT_Test.uasset", grassBytes ) );
        CAssetScene grassScene;
        CConversionReport grassReport;
        ASSERT_TRUE( ImportFoliagePackage( "Content/LGT_Test.uasset", grassScene, grassReport ) );
        ASSERT_TRUE( 1 == grassScene.grassTypes.size() && 2 == grassScene.grassTypes[ 0 ].varieties.size() && 0 == grassReport.GetItemCount( REPORTITEM_ERROR ) );

        GUCEF::vector< UInt8 > spawnerBytes;
        BuildSpawnerPackage( -8, 522, 1012, spawnerBytes );
        ASSERT_TRUE( WriteWorkFile( "foliage_pack/Content/PFS_Test.uasset", spawnerBytes ) );
        CAssetScene spawnerScene;
        CConversionReport spawnerReport;
        ASSERT_TRUE( ImportFoliagePackage( "Content/PFS_Test.uasset", spawnerScene, spawnerReport ) );
        ASSERT_TRUE( GUCEF_NULL != spawnerScene.extras.FindChild( "proceduralFoliageSpawner" ) && 0 == spawnerReport.GetItemCount( REPORTITEM_ERROR ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
