/*
 *  assetpluginUNREAL_TestApp: Tests of the level reader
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib.h"

#include "assetpluginUNREAL_CUnrealLevelReader.h"
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#include "assetpluginUNREAL_UnrealVersions.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealLevelReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

static CTestType
T( const char* name )
{
    return CTestType( name );
}

static CTestType
T( const char* name, const CTestType& a )
{
    return CTestType( name, a );
}

/*-------------------------------------------------------------------------*/

static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) <= 1e-4;
}

/*-------------------------------------------------------------------------*/

static bool
HasNote( const CORE::CString::StringVector& notes, const CORE::CString& text )
{
    for ( size_t n=0; n<notes.size(); ++n )
        if ( notes[ n ].HasSubstr( text ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

static void
WriteReal( CTestPackageWriter& package, CTestByteWriter& b, double value )
{
    if ( package.ue5 >= UE5_LARGE_WORLD_COORDINATES )
        b.F64( value );
    else
        b.F32( (Float32) value );
}

/*-------------------------------------------------------------------------*/

static void
WriteVectorProperty( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, const char* name, double x, double y, double z )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Vector" ), false, 0, p.IsNewLayout() );
    WriteReal( package, b, x ); WriteReal( package, b, y ); WriteReal( package, b, z );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

static void
WriteReference( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 reference )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ObjectProperty" ) );
    b.I32( reference );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

static void
WriteBool( CTestPropertyWriter& p, const char* name, bool value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "BoolProperty" ), value );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

static void
WriteSoftPathValue( CTestPackageWriter& package, CTestByteWriter& b, const CORE::CString& packageName, const CORE::CString& assetName )
{
    CUnrealSoftObjectPath path;
    path.packageName = packageName;
    path.assetName = assetName;
    if ( package.ue5 >= UE5_ADD_SOFTOBJECTPATH_LIST )
    {
        package.softPaths.push_back( path );
        b.I32( (Int32) package.softPaths.size() - 1 );
    }
    else
    if ( package.ue5 >= UE5_SOFTOBJECTPATH_REMOVE_ASSET_PATH_FNAMES )
    {
        package.names.WriteName( b, path.packageName );
        package.names.WriteName( b, path.assetName );
        b.Str( path.subPath );
    }
    else
    if ( package.ue4 >= UE4_ADDED_SOFT_OBJECT_PATH )
    {
        package.names.WriteName( b, path.packageName + "." + path.assetName );
        b.Str( path.subPath );
    }
    else
        b.Str( path.packageName + "." + path.assetName + ":" );
}

/*-------------------------------------------------------------------------*/

struct SWorldForm
{
    Int32 legacy;
    Int32 ue4;
    Int32 ue5;
};

static const SWorldForm Ue5Form = { -8, 522, 1008 };
static const SWorldForm Ue4Form = { -7, 517, 0 };

struct SWorldVariant
{
    bool externalActors;        /**< bUseExternalActors on the level */
    bool blueprintActor;        /**< a fourth actor of the Blueprint class BP_Lamp_C */
    bool selfAttach;            /**< the light component names itself as attach parent */
    bool worldToMeters;         /**< WorldToMeters 50 in the world settings */

    SWorldVariant( void ) : externalActors( false ), blueprintActor( false ), selfAttach( false ), worldToMeters( false ) {}
};

/*-------------------------------------------------------------------------*/

/**
 *  The world package of the tests. Exports: 1 World Main, 2 Level PersistentLevel, 3 WorldSettings, 4 StaticMeshActor SM_A (label Crate),
 *  5 its StaticMeshComponent (root, RelativeLocation 100,0,0), 6 PointLight actor, 7 its PointLightComponent attached to 5,
 *  8 GroupActor (editor only), 9 LevelStreamingAlwaysLoaded (WorldAsset /Game/Maps/Sub.Sub, translation 0,0,50), then with
 *  blueprintActor: 10 the actor BP_Lamp_C_0.
 */
static void
BuildWorldPackage( const SWorldForm& form, const SWorldVariant& variant, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( form.legacy, form.ue4, form.ue5 );
    writer.packageName = "/Game/Maps/Main";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 worldClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "World" );
    const Int32 levelClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Level" );
    const Int32 settingsClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "WorldSettings" );
    const Int32 meshActorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "StaticMeshActor" );
    const Int32 meshComponentClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "StaticMeshComponent" );
    const Int32 lightActorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "PointLight" );
    const Int32 lightComponentClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "PointLightComponent" );
    const Int32 groupClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "GroupActor" );
    const Int32 streamingClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "LevelStreamingAlwaysLoaded" );
    const Int32 meshPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Props/SM_Crate" );
    const Int32 meshObject = writer.AddImport( "/Script/Engine", "StaticMesh", meshPackage, "SM_Crate" );
    Int32 blueprintClass = 0;
    if ( variant.blueprintActor )
    {
        const Int32 blueprintPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/BP/BP_Lamp" );
        blueprintClass = writer.AddImport( "/Script/Engine", "BlueprintGeneratedClass", blueprintPackage, "BP_Lamp_C" );
    }

    CTestByteWriter body;
    CTestPropertyWriter::SOpen o;

    // 1: the world
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( worldClass, 0, "Main", body );

    // 2: the level
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( variant.externalActors )
            WriteBool( p, "bUseExternalActors", true );
        p.None();
    }
    writer.AddExport( levelClass, 1, "PersistentLevel", body );

    // 3: the world settings
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( variant.worldToMeters )
        {
            o = p.Begin( "WorldToMeters", T( "FloatProperty" ) ); body.F32( 50.0f ); p.End( o );
        }
        p.None();
    }
    writer.AddExport( settingsClass, 2, "WorldSettings", body );

    // 4: the mesh actor
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReference( p, body, "RootComponent", 5 );
        o = p.Begin( "ActorLabel", T( "StrProperty" ) ); body.Str( "Crate" ); p.End( o );
        p.None();
    }
    writer.AddExport( meshActorClass, 2, "SM_A", body );

    // 5: its component
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReference( p, body, "StaticMesh", meshObject );
        WriteVectorProperty( writer, p, body, "RelativeLocation", 100, 0, 0 );
        p.None();
    }
    writer.AddExport( meshComponentClass, 4, "StaticMeshComponent0", body );

    // 6: the light actor
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReference( p, body, "RootComponent", 7 );
        p.None();
    }
    writer.AddExport( lightActorClass, 2, "PointLight_0", body );

    // 7: its component, attached to the component of the mesh actor
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReference( p, body, "AttachParent", variant.selfAttach ? 7 : 5 );
        o = p.Begin( "AttachSocketName", T( "NameProperty" ) ); writer.names.WriteName( body, "top" ); p.End( o );
        p.None();
    }
    writer.AddExport( lightComponentClass, 6, "LightComponent0", body );

    // 8: the group actor
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteBool( p, "bIsEditorOnlyActor", true );
        p.None();
    }
    writer.AddExport( groupClass, 2, "GroupActor_0", body );

    // 9: the streaming level
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "WorldAsset", T( "SoftObjectProperty" ) ); WriteSoftPathValue( writer, body, "/Game/Maps/Sub", "Sub" ); p.End( o );
        o = p.Begin( "LevelTransform", StructType( "Transform" ), false, 0, p.IsNewLayout() );
        WriteReal( writer, body, 0 ); WriteReal( writer, body, 0 ); WriteReal( writer, body, 0 ); WriteReal( writer, body, 1 );
        WriteReal( writer, body, 0 ); WriteReal( writer, body, 0 ); WriteReal( writer, body, 50 );
        WriteReal( writer, body, 1 ); WriteReal( writer, body, 1 ); WriteReal( writer, body, 1 );
        p.End( o );
        p.None();
    }
    writer.AddExport( streamingClass, 1, "LevelStreamingAlwaysLoaded_0", body );

    // 10: the Blueprint actor
    if ( variant.blueprintActor )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
        writer.AddExport( blueprintClass, 2, "BP_Lamp_C_0", body );
    }

    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/**
 *  An external actor package: ActorName (a StaticMeshActor whose outer is the PersistentLevel of /Game/Maps/Main, an import) with
 *  its component; with attach the component attaches to StaticMeshComponent0 of SM_A, an import of the level.
 */
static void
BuildExternalActorPackage( const SWorldForm& form, const char* actorName, bool attach, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( form.legacy, form.ue4, form.ue5 );
    writer.packageName = CORE::CString( "/Game/__ExternalActors__/Maps/Main/" ) + actorName;
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 actorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "StaticMeshActor" );
    const Int32 componentClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "StaticMeshComponent" );
    const Int32 mapPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Maps/Main" );
    const Int32 levelObject = writer.AddImport( "/Script/Engine", "Level", mapPackage, "PersistentLevel" );
    const Int32 parentActor = writer.AddImport( "/Script/Engine", "StaticMeshActor", levelObject, "SM_A" );
    const Int32 parentComponent = writer.AddImport( "/Script/Engine", "StaticMeshComponent", parentActor, "StaticMeshComponent0" );

    CTestByteWriter body;
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReference( p, body, "RootComponent", 2 );
        p.None();
    }
    writer.AddExport( actorClass, levelObject, actorName, body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( attach )
            WriteReference( p, body, "AttachParent", parentComponent );
        WriteVectorProperty( writer, p, body, "RelativeLocation", 0, 5, 0 );
        p.None();
    }
    writer.AddExport( componentClass, 1, "StaticMeshComponent0", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** Reads the world of the memory package: the package is kept in 'package', the result in 'level' */
static bool
ReadWorld( CUnrealPackage& package, CUnrealLevelReader& reader, CUnrealLevel& level, const SWorldForm& form, const SWorldVariant& variant, UInt32 exportIndex = 0 )
{
    GUCEF::vector< UInt8 > bytes;
    BuildWorldPackage( form, variant, bytes );
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "world" ) )
        return false;
    CUnrealObjectPathResolver resolver;
    return reader.Read( package, exportIndex, resolver, level );
}

/*-------------------------------------------------------------------------*/

/** The checks of the basic world that hold for every layout */
static bool
CheckBasicWorld( const CUnrealLevel& level, const CUnrealLevelReader& reader, UInt32 expectedActors )
{
    if ( "Main" != level.name || level.usesExternalActors || level.partitioned )
        return false;
    if ( expectedActors != level.actors.size() || 2 != level.components.size() )
        return false;

    const CUnrealLevel::SActor& crate = level.actors[ 0 ];
    if ( "SM_A" != crate.name || "Crate" != crate.label || "StaticMeshActor" != crate.className || !crate.classPath.IsNULLOrEmpty() || crate.editorOnly )
        return false;
    if ( 3 != crate.exportIndex || 0 != crate.packageSlot || 0 != crate.rootComponent || 1 != crate.components.size() || -1 != crate.attachParentActor )
        return false;
    const CUnrealLevel::SActor& lamp = level.actors[ 1 ];
    if ( "PointLight_0" != lamp.name || !lamp.label.IsNULLOrEmpty() || 1 != lamp.rootComponent )
        return false;
    // the root component of the lamp attaches to the component of the crate: the crate is the parent actor of the lamp
    if ( 0 != lamp.attachParentActor )
        return false;
    const CUnrealLevel::SActor& group = level.actors[ 2 ];
    if ( "GroupActor_0" != group.name || !group.editorOnly || -1 != group.rootComponent || !group.components.empty() )
        return false;

    const CUnrealLevel::SComponent& mesh = level.components[ 0 ];
    if ( "StaticMeshComponent0" != mesh.name || "StaticMeshComponent" != mesh.className || -1 != mesh.parent || !mesh.attachSocket.IsNULLOrEmpty() )
        return false;
    CUnrealObjectProperties meshProperties( mesh.properties );
    if ( !Near( meshProperties.GetComponent( "RelativeLocation", "x" ), 100.0 ) || "/Game/Props/SM_Crate.SM_Crate" != meshProperties.GetString( "StaticMesh" ) )
        return false;
    const CUnrealLevel::SComponent& light = level.components[ 1 ];
    if ( "LightComponent0" != light.name || "PointLightComponent" != light.className || 0 != light.parent || "top" != light.attachSocket )
        return false;

    if ( 1 != level.streamingLevels.size() )
        return false;
    const CUnrealLevel::SStreamingLevel& streaming = level.streamingLevels[ 0 ];
    if ( "/Game/Maps/Sub.Sub" != streaming.worldPath || "LevelStreamingAlwaysLoaded" != streaming.className )
        return false;
    if ( !Near( streaming.translation[ 0 ], 0 ) || !Near( streaming.translation[ 2 ], 50 ) || !Near( streaming.rotation[ 3 ], 1 ) || !Near( streaming.scale[ 1 ], 1 ) )
        return false;

    return HasNote( reader.GetNotes(), "GroupActor" ) && 1 == reader.GetPackages().size();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealLevelReaderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.LevelReader" );

    GUCEF_TESTFW_TESTCASE( "LevelReader: a UE 5.0 world gives its actors, components with parents, streaming level and the info note" )
    try
    {
        CUnrealPackage package;
        CUnrealLevelReader reader;
        CUnrealLevel level;
        ASSERT_TRUE( ReadWorld( package, reader, level, Ue5Form, SWorldVariant() ) );
        ASSERT_TRUE( CheckBasicWorld( level, reader, 3 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelReader: the UE 4 layout (float vectors) of the same world reads the same" )
    try
    {
        CUnrealPackage package;
        CUnrealLevelReader reader;
        CUnrealLevel level;
        ASSERT_TRUE( ReadWorld( package, reader, level, Ue4Form, SWorldVariant() ) );
        ASSERT_TRUE( CheckBasicWorld( level, reader, 3 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelReader: an actor of a Blueprint class has the object path of the class, and the world settings are reported" )
    try
    {
        SWorldVariant variant;
        variant.blueprintActor = true;
        variant.worldToMeters = true;
        CUnrealPackage package;
        CUnrealLevelReader reader;
        CUnrealLevel level;
        ASSERT_TRUE( ReadWorld( package, reader, level, Ue5Form, variant ) );
        ASSERT_TRUE( 4 == level.actors.size() );
        ASSERT_TRUE( "BP_Lamp_C_0" == level.actors[ 3 ].name && "BP_Lamp_C" == level.actors[ 3 ].className );
        ASSERT_TRUE( "/Game/BP/BP_Lamp.BP_Lamp_C" == level.actors[ 3 ].classPath );
        ASSERT_TRUE( level.actors[ 0 ].classPath.IsNULLOrEmpty() );
        ASSERT_TRUE( Near( CUnrealObjectProperties( level.worldSettings ).GetDouble( "WorldToMeters" ), 50.0 ) );
        ASSERT_TRUE( HasNote( reader.GetNotes(), "WorldToMeters" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelReader: a component that names itself as attach parent is cut loose, an export that is no World is an error" )
    try
    {
        SWorldVariant variant;
        variant.selfAttach = true;
        CUnrealPackage package;
        CUnrealLevelReader reader;
        CUnrealLevel level;
        ASSERT_TRUE( ReadWorld( package, reader, level, Ue5Form, variant ) );
        ASSERT_TRUE( -1 == level.components[ 1 ].parent );

        CUnrealLevelReader failing;
        CUnrealLevel unused;
        CUnrealObjectPathResolver resolver;
        ASSERT_FALSE( failing.Read( package, 1, resolver, unused ) );
        ASSERT_FALSE( failing.GetError().IsNULLOrEmpty() );
        ASSERT_FALSE( failing.Read( package, 99, resolver, unused ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelReader: external actor packages are read in the order of their paths, with attachment to an actor of the level" )
    try
    {
        const char* const mapFile = "levelreader/Content/Maps/Main.umap";
        const char* const fileA = "levelreader/Content/__ExternalActors__/Maps/Main/A/0B/x.uasset";
        const char* const fileB = "levelreader/Content/__ExternalActors__/Maps/Main/B/1C/y.uasset";

        SWorldVariant variant;
        variant.externalActors = true;
        GUCEF::vector< UInt8 > bytes;
        BuildWorldPackage( Ue5Form, variant, bytes );
        ASSERT_TRUE( WriteWorkFile( mapFile, bytes ) );
        // written in the reverse order of their paths
        BuildExternalActorPackage( Ue5Form, "ActorB", false, bytes );
        ASSERT_TRUE( WriteWorkFile( fileB, bytes ) );
        BuildExternalActorPackage( Ue5Form, "ActorA", true, bytes );
        ASSERT_TRUE( WriteWorkFile( fileA, bytes ) );

        CUnrealPackage package;
        ASSERT_TRUE( package.Open( WorkVfsPath( mapFile ) ) );
        CUnrealLevelReader reader;
        CUnrealLevel level;
        CUnrealObjectPathResolver resolver;
        const bool ok = reader.Read( package, 0, resolver, level );

        DeleteWorkFile( fileA );
        DeleteWorkFile( fileB );
        DeleteWorkFile( mapFile );

        ASSERT_TRUE( ok );
        ASSERT_TRUE( level.usesExternalActors );
        ASSERT_TRUE( 2 == level.externalPackages.size() );
        ASSERT_TRUE( level.externalPackages[ 0 ].HasSubstr( "/A/0B/x.uasset" ) >= 0 && level.externalPackages[ 1 ].HasSubstr( "/B/1C/y.uasset" ) >= 0 );
        ASSERT_TRUE( 3 == reader.GetPackages().size() && &package == reader.GetPackages()[ 0 ] );
        ASSERT_TRUE( 5 == level.actors.size() );
        ASSERT_TRUE( "ActorA" == level.actors[ 3 ].name && 1 == level.actors[ 3 ].packageSlot );
        ASSERT_TRUE( "ActorB" == level.actors[ 4 ].name && 2 == level.actors[ 4 ].packageSlot );
        ASSERT_TRUE( 4 == level.components.size() );
        ASSERT_TRUE( 2 == level.actors[ 3 ].rootComponent && 3 == level.actors[ 4 ].rootComponent );
        // ActorA attaches to the component of SM_A that is in the level package
        ASSERT_TRUE( 0 == level.components[ 2 ].parent && 0 == level.actors[ 3 ].attachParentActor );
        ASSERT_TRUE( -1 == level.components[ 3 ].parent && -1 == level.actors[ 4 ].attachParentActor );
        ASSERT_TRUE( Near( CUnrealObjectProperties( level.components[ 2 ].properties ).GetComponent( "RelativeLocation", "y" ), 5.0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
