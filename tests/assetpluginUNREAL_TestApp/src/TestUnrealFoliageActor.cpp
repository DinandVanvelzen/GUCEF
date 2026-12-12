/*
 *  assetpluginUNREAL_TestApp: Tests of the foliage instances of levels (placeholder of the sub work package WS9d)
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
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#include "assetpluginUNREAL_CUnrealFoliageActorReader.h"
#include "assetpluginUNREAL_CUnrealFoliageConverter.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealFoliageActor.h"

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

static UInt32
CountReferences( const CAssetScene& scene, const CORE::CString& kind, bool resolved )
{
    UInt32 count = 0;
    for ( size_t r=0; r<scene.references.size(); ++r )
        if ( scene.references[ r ].kind == kind && scene.references[ r ].IsResolved() == resolved )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

static const char* const MeshPackageName = "/Game/F/SM_T";

/** What the package of the test world holds */
struct SIfaSpec
{
    Int32 legacy;
    Int32 ue4;
    Int32 ue5;
    Int32 foliageVersion;       /**< the FoliageCustomVersion of the package, -1: none stated */
    Int32 implType;             /**< the implementation byte of the info (written from foliage version 12 on) */
    UInt32 declaredInstances;   /**< the instance count written; the instances written are those of the test */
    bool assetType;             /**< the foliage type is an import: the asset /Game/F/FT_Asset */

    SIfaSpec( Int32 l, Int32 u4, Int32 u5, Int32 version )
        : legacy( l ), ue4( u4 ), ue5( u5 ), foliageVersion( version ), implType( 1 ), declaredInstances( 3 ), assetType( false )
    {
    }
};

static void
WriteReals( CTestByteWriter& b, bool doubles, double x, double y, double z )
{
    if ( doubles )
    {
        b.F64( x ); b.F64( y ); b.F64( z );
    }
    else
    {
        b.F32( (Float32) x ); b.F32( (Float32) y ); b.F32( (Float32) z );
    }
}

/** One FFoliageInstance: location, rotation, draw scale, pre align rotation, procedural guid, flags, z offset, base id */
static void
WriteInstance( CTestByteWriter& b, const SIfaSpec& spec, double lx, double ly, double lz, double pitch, double yaw, double roll,
               double sx, double sy, double sz, bool procedural, UInt32 flags )
{
    const bool doubles = spec.ue5 >= UE5_LARGE_WORLD_COORDINATES;
    WriteReals( b, doubles, lx, ly, lz );
    WriteReals( b, doubles, pitch, yaw, roll );
    b.F32( (Float32) sx ); b.F32( (Float32) sy ); b.F32( (Float32) sz );
    WriteReals( b, doubles, 1.0, 2.0, 3.0 );                    // the pre align rotation: editor data
    if ( spec.foliageVersion >= 4 )
    {
        if ( procedural )
            b.Guid( CUnrealGuid( 9, 8, 7, 6 ) );
        else
            b.Guid( CUnrealGuid( 0, 0, 0, 0 ) );
    }
    b.U32( flags );
    b.F32( 5.0f );                                              // z offset
    b.I32( 1 );                                                 // base id
}

/** A soft object path in the form of the versions: the index into the list of the package from 1008, a name (and a string) before */
static void
WriteSoftPath( CTestPackageWriter& writer, CTestByteWriter& body, const SIfaSpec& spec, const char* packageName, const char* assetName )
{
    if ( spec.ue5 >= UE5_ADD_SOFTOBJECTPATH_LIST )
    {
        CUnrealSoftObjectPath path;
        path.packageName = packageName;
        path.assetName = assetName;
        writer.softPaths.push_back( path );
        body.I32( (Int32) writer.softPaths.size() - 1 );
        return;
    }
    if ( spec.ue5 >= UE5_SOFTOBJECTPATH_REMOVE_ASSET_PATH_FNAMES )
    {
        writer.names.WriteName( body, packageName );
        writer.names.WriteName( body, assetName );
    }
    else
        writer.names.WriteName( body, CORE::CString( packageName ) + "." + assetName );
    body.Str( "" );
}

/**
 *  A package with the actor InstancedFoliageActor_0 (export 1), its root component (2), the foliage component (3) and, unless the
 *  type is an asset, the foliage type FT_Local of the level (4). The tail is the native data of the actor.
 */
static void
BuildIfaPackage( const SIfaSpec& spec, UInt32 instancesToWrite, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( spec.legacy, spec.ue4, spec.ue5 );
    writer.packageName = "/Game/Maps/L_Test";
    if ( spec.foliageVersion >= 0 )
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::FoliageCustomVersion(), spec.foliageVersion ) );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Foliage" );
    const Int32 actorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "InstancedFoliageActor" );
    const Int32 sceneClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SceneComponent" );
    const Int32 componentClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "FoliageInstancedStaticMeshComponent" );
    const Int32 typeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "FoliageType_InstancedStaticMesh" );
    const Int32 meshPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, MeshPackageName );
    const Int32 meshObject = writer.AddImport( "/Script/Engine", "StaticMesh", meshPackage, "SM_T" );
    const Int32 assetPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/F/FT_Asset" );
    const Int32 assetObject = writer.AddImport( "/Script/Foliage", "FoliageType_InstancedStaticMesh", assetPackage, "FT_Asset" );
    const bool doubles = spec.ue5 >= UE5_LARGE_WORLD_COORDINATES;

    // 1: the actor
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        {
            CTestPropertyWriter::SOpen o = p.Begin( "RootComponent", T( "ObjectProperty" ) );
            body.I32( 2 );
            p.End( o );
        }
        p.None();
        const Int64 scriptEnd = (Int64) body.Size();

        body.Bool32( false );                                   // the object guid
        body.I32( 0 );
        if ( spec.foliageVersion >= 5 )
        {
            body.I32( 2 );                                      // NextBaseId
            body.I32( 1 );                                      // one base
            body.I32( 1 );
            if ( spec.ue5 > 0 )
                WriteSoftPath( writer, body, spec, "/Game/Maps/L_Test", "Floor" );
            else
            {
                body.Guid( CUnrealGuid( 1, 1, 1, 1 ) );
            }
            WriteReals( body, doubles, 100.0, 200.0, 300.0 );
            WriteReals( body, doubles, 0.0, 0.0, 0.0 );
            WriteReals( body, doubles, 1.0, 1.0, 1.0 );
            if ( spec.ue5 > 0 )
            {
                body.I32( 1 );                                  // the level map: one world with one base component
                WriteSoftPath( writer, body, spec, "/Game/Maps/L_Test", "L_Test" );
                body.I32( 1 );
                WriteSoftPath( writer, body, spec, "/Game/Maps/L_Test", "Floor" );
            }
            else
                body.I32( 0 );
        }
        body.I32( 1 );                                          // one foliage info
        body.I32( spec.assetType ? assetObject : 4 );
        if ( spec.foliageVersion >= 12 )
            body.U8( (UInt8) spec.implType );
        body.I32( 3 );                                          // the component
        body.I32( (Int32) spec.declaredInstances );
        if ( instancesToWrite > 0 )
            WriteInstance( body, spec, 100.0, 0.0, 50.0, 0.0, 90.0, 0.0, 2.0, 2.0, 2.0, false, 1 );
        if ( instancesToWrite > 1 )
            WriteInstance( body, spec, -300.5, 400.25, 0.0, 10.0, 0.0, 0.0, 1.0, 1.0, 1.5, true, 2 );
        if ( instancesToWrite > 2 )
            WriteInstance( body, spec, 7.0, 7.0, 7.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, false, 8 );
        body.Guid( CUnrealGuid( 5, 5, 5, 5 ) );                 // the update guid
        writer.AddExport( actorClass, 0, "InstancedFoliageActor_0", body, scriptEnd );
    }
    // 2: the root component
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        p.None();
        writer.AddExport( sceneClass, 1, "RootComponent0", body );
    }
    // 3: the foliage component
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        {
            CTestPropertyWriter::SOpen o = p.Begin( "StaticMesh", T( "ObjectProperty" ) );
            body.I32( meshObject );
            p.End( o );
            o = p.Begin( "InstanceEndCullDistance", T( "IntProperty" ) );
            body.I32( 25000 );
            p.End( o );
        }
        p.None();
        writer.AddExport( componentClass, 1, "FoliageInstancedStaticMeshComponent_0", body );
    }
    // 4: the foliage type of the level
    if ( !spec.assetType )
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        {
            CTestPropertyWriter::SOpen o = p.Begin( "Density", T( "FloatProperty" ) );
            body.F32( 2.0f );
            p.End( o );
        }
        {
            CTestPropertyWriter::SOpen o = p.Begin( "CullDistance", StructType( "Int32Interval" ) );
            CTestPropertyWriter::SOpen m = p.Begin( "Max", T( "IntProperty" ) );
            body.I32( 30000 );
            p.End( m );
            p.None();
            p.End( o );
        }
        p.None();
        writer.AddExport( typeClass, 1, "FT_Local", body );
    }
    writer.Build( bytes );
}

/** Reads the actor, converts it and checks the values of the first test: two instances left, the deleted one counted */
static bool
CheckInstances( const CAssetInstanceBatch& batch )
{
    if ( 2 != batch.GetInstanceCount() )
        return false;
    Float32 t[ 3 ], r[ 4 ], s[ 3 ];
    batch.GetInstance( 0, t, r, s );
    if ( !Near( t[ 0 ], 100.0 ) || !Near( t[ 1 ], 0.0 ) || !Near( t[ 2 ], 50.0 ) )
        return false;
    if ( !Near( r[ 0 ], 0.0 ) || !Near( r[ 1 ], 0.0 ) || !Near( r[ 2 ], 0.7071068 ) || !Near( r[ 3 ], 0.7071068 ) || !Near( s[ 0 ], 2.0 ) || !Near( s[ 1 ], 2.0 ) || !Near( s[ 2 ], 2.0 ) )
        return false;
    batch.GetInstance( 1, t, r, s );
    if ( !Near( t[ 0 ], -300.5 ) || !Near( t[ 1 ], 400.25 ) || !Near( t[ 2 ], 0.0 ) )
        return false;
    return Near( r[ 0 ], 0.0 ) && Near( r[ 1 ], -0.0871557 ) && Near( r[ 2 ], 0.0 ) && Near( r[ 3 ], 0.9961947 ) && Near( s[ 0 ], 1.0 ) && Near( s[ 1 ], 1.0 ) && Near( s[ 2 ], 1.5 );
}

/** The reading and the conversion of a test world in the versions the spec states; 'resolved' registers the mesh in the pack */
static bool
ConvertIfa( const SIfaSpec& spec, bool resolved, CAssetScene& scene, CConversionReport& report, UInt32& batches )
{
    GUCEF::vector< UInt8 > bytes;
    BuildIfaPackage( spec, 3, bytes );
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "ifa" ) )
        return false;
    CUnrealObjectPathResolver resolver;
    resolver.SetRecorder( &scene );
    if ( resolved )
        resolver.AddPackage( MeshPackageName, "work/f/SM_T.uasset" );
    CUnrealExportPropertyCache cache;
    report.SelectAsset( "ifa" );
    const UInt32 parent = scene.AddNode( "Level" );
    batches = CUnrealFoliageConverter::AddFoliageActor( package, 0, resolver, cache, parent, scene, report );
    return true;
}

static bool
CheckConverted( const CAssetScene& scene, UInt32 batches, bool resolved )
{
    if ( 1 != batches || 1 != scene.instanceBatches.size() || 1 != scene.foliageTypes.size() )
        return false;
    const CAssetInstanceBatch& batch = scene.instanceBatches[ 0 ];
    if ( !CheckInstances( batch ) || 0 != batch.foliageType || !Near( batch.cullEnd, 25000.0 ) || !Near( batch.cullStart, 0.0 ) || !batch.castShadows )
        return false;
    if ( batch.extras.GetAttributeValue( "procedural" ).AsUInt32() != 1 || batch.extras.GetAttributeValue( "deleted" ).AsUInt32() != 1 )
        return false;
    if ( "FoliageInstancedStaticMeshComponent_0" != batch.extras.GetAttributeValue( "component" ).AsString() )
        return false;
    if ( !Near( scene.foliageTypes[ 0 ].density, 2e-6, 1e-10 ) || !Near( scene.foliageTypes[ 0 ].cullEnd, 30000.0 ) )
        return false;
    if ( "Foliage/FT_Local" != scene.nodes[ batch.node ].name || 0 != scene.nodes[ batch.node ].parent )
        return false;
    if ( resolved )
        return "work/f/SM_T.uasset" == batch.source && 1 == CountReferences( scene, CAssetReference::KindUsesMesh, true );
    return "/Game/F/SM_T.SM_T" == batch.source && 1 == CountReferences( scene, CAssetReference::KindUsesMesh, false );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealFoliageActorTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.FoliageActor" );

    GUCEF_TESTFW_TESTCASE( "FoliageActor: UE 5.1 data with the soft path list gives one batch of the instances that are not deleted, with the component values winning over the type" )
    try
    {
        const SIfaSpec spec( -8, 522, 1012, 15 );
        GUCEF::vector< UInt8 > bytes;
        BuildIfaPackage( spec, 3, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "ifa" ) );
        CUnrealFoliageActorReader reader;
        ASSERT_TRUE( reader.Read( package, 0 ) );
        ASSERT_TRUE( 1 == reader.GetBaseCount() && 1 == reader.GetInfos().size() && !reader.IsIncomplete() );
        const CUnrealFoliageActorReader::SInfo& info = reader.GetInfos()[ 0 ];
        ASSERT_TRUE( 4 == info.foliageType && 1 == info.implType && 3 == info.component && 2 == info.instances.size() && 1 == info.deleted );
        ASSERT_TRUE( !info.instances[ 0 ].procedural && info.instances[ 1 ].procedural && 1 == info.instances[ 0 ].flags && 2 == info.instances[ 1 ].flags );
        ASSERT_TRUE( Near( info.instances[ 0 ].rotation[ 1 ], 90.0 ) && Near( info.instances[ 1 ].rotation[ 0 ], 10.0 ) && Near( info.instances[ 1 ].location[ 1 ], 400.25 ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 batches = 0;
        ASSERT_TRUE( ConvertIfa( spec, false, scene, report, batches ) );
        ASSERT_TRUE( CheckConverted( scene, batches, false ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 foliage types, 2 instances" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FoliageActor: a mesh in the pack is the source of the batch as its VFS path" )
    try
    {
        const SIfaSpec spec( -8, 522, 1012, 15 );
        CAssetScene scene;
        CConversionReport report;
        UInt32 batches = 0;
        ASSERT_TRUE( ConvertIfa( spec, true, scene, report, batches ) );
        ASSERT_TRUE( CheckConverted( scene, batches, true ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FoliageActor: UE 5.0 data with inline soft paths and double vectors gives the same values" )
    try
    {
        const SIfaSpec spec( -8, 522, 1004, 15 );
        CAssetScene scene;
        CConversionReport report;
        UInt32 batches = 0;
        ASSERT_TRUE( ConvertIfa( spec, false, scene, report, batches ) );
        ASSERT_TRUE( CheckConverted( scene, batches, false ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FoliageActor: the UE 4 layout with float vectors and no implementation byte gives the same values" )
    try
    {
        const SIfaSpec spec( -7, 522, 0, 11 );
        CAssetScene scene;
        CConversionReport report;
        UInt32 batches = 0;
        ASSERT_TRUE( ConvertIfa( spec, false, scene, report, batches ) );
        ASSERT_TRUE( CheckConverted( scene, batches, false ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FoliageActor: a foliage type that is an asset is a relation and the batch keeps its path, without a type of the scene" )
    try
    {
        SIfaSpec spec( -8, 522, 1012, 15 );
        spec.assetType = true;
        GUCEF::vector< UInt8 > bytes;
        BuildIfaPackage( spec, 3, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "ifa" ) );
        CAssetScene scene;
        CConversionReport report;
        CUnrealObjectPathResolver resolver;
        resolver.SetRecorder( &scene );
        resolver.AddPackage( "/Game/F/FT_Asset", "work/f/FT_Asset.uasset" );
        CUnrealExportPropertyCache cache;
        const UInt32 parent = scene.AddNode( "Level" );
        ASSERT_TRUE( 1 == CUnrealFoliageConverter::AddFoliageActor( package, 0, resolver, cache, parent, scene, report ) );
        ASSERT_TRUE( scene.foliageTypes.empty() && 1 == scene.instanceBatches.size() && -1 == scene.instanceBatches[ 0 ].foliageType );
        ASSERT_TRUE( "Foliage/FT_Asset" == scene.nodes[ scene.instanceBatches[ 0 ].node ].name );
        ASSERT_TRUE( "work/f/FT_Asset.uasset" == scene.instanceBatches[ 0 ].extras.GetAttributeValue( "foliageType" ).AsString() );
        ASSERT_TRUE( 1 == CountReferences( scene, CAssetReference::KindDependsOn, true ) && Near( scene.instanceBatches[ 0 ].cullEnd, 25000.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FoliageActor: an instance array that lies past the end of the export is an error that names the actor, and no batch is made" )
    try
    {
        SIfaSpec spec( -8, 522, 1012, 15 );
        spec.declaredInstances = 100000;
        GUCEF::vector< UInt8 > bytes;
        BuildIfaPackage( spec, 3, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "ifa" ) );
        CUnrealFoliageActorReader reader;
        ASSERT_FALSE( reader.Read( package, 0 ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "InstancedFoliageActor_0" ) >= 0 && reader.GetInfos().empty() );

        CAssetScene scene;
        CConversionReport report;
        CUnrealObjectPathResolver resolver;
        CUnrealExportPropertyCache cache;
        ASSERT_TRUE( 0 == CUnrealFoliageConverter::AddFoliageActor( package, 0, resolver, cache, 0, scene, report ) );
        ASSERT_TRUE( scene.instanceBatches.empty() && scene.nodes.empty() && 1 == CountReportItems( report, REPORTITEM_ERROR, "InstancedFoliageActor_0" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FoliageActor: foliage of actors is reported as skipped and gives no batch, a foliage version before the hierarchical instances is not read" )
    try
    {
        SIfaSpec spec( -8, 522, 1012, 15 );
        spec.implType = 2;
        GUCEF::vector< UInt8 > bytes;
        BuildIfaPackage( spec, 0, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "ifa" ) );
        CAssetScene scene;
        CConversionReport report;
        CUnrealObjectPathResolver resolver;
        CUnrealExportPropertyCache cache;
        ASSERT_TRUE( 0 == CUnrealFoliageConverter::AddFoliageActor( package, 0, resolver, cache, 0, scene, report ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "foliage of actors" ) && scene.instanceBatches.empty() && 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );

        const SIfaSpec old( -7, 522, 0, 0 );
        BuildIfaPackage( old, 3, bytes );
        CUnrealPackage oldPackage;
        ASSERT_TRUE( oldPackage.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "ifa" ) );
        CUnrealFoliageActorReader reader;
        ASSERT_FALSE( reader.Read( oldPackage, 0 ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "not read" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
