/*
 *  assetpluginUNREAL_TestApp: Tests of the Blueprint actors of levels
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

#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib.h"

#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_UnrealVersions.h"
#include "assetpluginUNREAL_CUnrealLevelConverter.h"
#include "assetpluginUNREAL_CUnrealSceneAssetCache.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#include "assetpluginUNREAL_CUnrealStaticMeshConverter.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealBlueprintConverter.h"
#include "TestUnrealLevelBlueprints.h"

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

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

static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) <= 1e-3;
}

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
CountNodesNamed( const CAssetScene& scene, const char* name )
{
    UInt32 count = 0;
    for ( size_t n=0; n<scene.nodes.size(); ++n )
        if ( scene.nodes[ n ].name == name )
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

/** The first node with the name in the subtree below the node (the node itself included), -1 when there is none */
static Int32
FindBelow( const CAssetScene& scene, UInt32 node, const char* name )
{
    if ( scene.nodes[ node ].name == name )
        return (Int32) node;
    for ( size_t c=0; c<scene.nodes[ node ].children.size(); ++c )
    {
        const Int32 found = FindBelow( scene, scene.nodes[ node ].children[ c ], name );
        if ( found >= 0 )
            return found;
    }
    return -1;
}

static Float64
LightIntensityBelow( const CAssetScene& scene, UInt32 actor, const char* componentName )
{
    const Int32 component = FindBelow( scene, actor, componentName );
    if ( component < 0 )
        return -1.0;
    Int32 light = scene.nodes[ (size_t) component ].light;
    if ( light < 0 )
    {
        const Int32 child = FindBelow( scene, (UInt32) component, ( CORE::CString( componentName ) + ".light" ).C_String() );
        if ( child >= 0 )
            light = scene.nodes[ (size_t) child ].light;
    }
    return light >= 0 ? (Float64) scene.lights[ (size_t) light ].intensity : -1.0;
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

static void
WriteVectorProperty( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, const char* name, double x, double y, double z )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Vector" ), false, 0, p.IsNewLayout() );
    WriteReal( package, b, x ); WriteReal( package, b, y ); WriteReal( package, b, z );
    p.End( o );
}

static void
WriteReference( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 reference )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ObjectProperty" ) );
    b.I32( reference );
    p.End( o );
}

static void
WriteReferenceArray( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 first, Int32 second )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", T( "ObjectProperty" ) ) );
    const Int32 count = 0 == first ? 0 : ( 0 == second ? 1 : 2 );
    b.I32( count );
    if ( count > 0 ) b.I32( first );
    if ( count > 1 ) b.I32( second );
    p.End( o );
}

/** An object of another package: the package import first, then the object below it; both are made once per package writer */
class CImports
{
    public:

    CImports( CTestPackageWriter& writer ) : m_writer( writer ), m_script( 0 ), m_classes(), m_objects()
    {
        m_script = m_writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    }

    Int32 Class( const char* className )
    {
        GUCEF::map< CORE::CString, Int32 >::const_iterator known = m_classes.find( className );
        if ( known != m_classes.end() )
            return (*known).second;
        const Int32 index = m_writer.AddImport( "/Script/CoreUObject", "Class", m_script, className );
        m_classes[ className ] = index;
        return index;
    }

    Int32 Object( const char* className, const char* packageName, const char* objectName )
    {
        const CORE::CString key = CORE::CString( packageName ) + "." + objectName;
        GUCEF::map< CORE::CString, Int32 >::const_iterator known = m_objects.find( key );
        if ( known != m_objects.end() )
            return (*known).second;
        const Int32 package = m_writer.AddImport( "/Script/CoreUObject", "Package", 0, packageName );
        const Int32 index = m_writer.AddImport( "/Script/Engine", className, package, objectName );
        m_objects[ key ] = index;
        return index;
    }

    private:

    CTestPackageWriter& m_writer;
    Int32 m_script;
    GUCEF::map< CORE::CString, Int32 > m_classes;
    GUCEF::map< CORE::CString, Int32 > m_objects;
};

/** UE 5.1 with the custom versions that the instanced mesh components need */
static void
InitWriter( CTestPackageWriter& writer, const char* packageName )
{
    writer.packageName = packageName;
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::FortniteMainBranchObjectVersion(), 134 ) );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::FortniteReleaseBranchObjectVersion(), 13 ) );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::EditorObjectVersion(), 37 ) );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::RenderingObjectVersion(), 48 ) );
}

/** The native data of an instanced mesh component: the instances (translation x = first + 10 i) when 'hasData', else the flag that says there are none */
static void
WriteInstanceTail( CTestByteWriter& body, UInt32 count, bool hasData, double first )
{
    body.Bool32( false );                       // UObject guid
    body.I32( 0 );                              // UCS modified properties
    body.I32( 1 );                              // LODData
    body.U8( 0 ); body.U8( 0 );
    body.Guid( CUnrealGuid( 7, 7, 7, 0 ) );
    body.U8( 0 );                               // bLoadVertexColorData
    body.I32( 0 );                              // painted vertices
    body.Bool32( false );                       // bCooked
    body.Bool32( hasData );
    if ( !hasData )
        return;
    body.I32( 128 );
    body.I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float64 m[ 16 ] = { 1, 0, 0, 0,  0, 1, 0, 0,  0, 0, 1, 0,  first + 10.0 * i, 0, 0, 1 };
        for ( UInt32 c=0; c<16; ++c )
            body.F64( m[ c ] );
    }
    body.I32( 4 );                              // custom data: none
    body.I32( 0 );
}

/*-------------------------------------------------------------------------*/

static const char* const MeshFile = "lvlbp/Content/Props/SM_Base.uasset";
static const char* const LampFile = "lvlbp/Content/BP/BP_Lamp.uasset";
static const char* const FieldFile = "lvlbp/Content/BP/BP_Field.uasset";
static const char* const MapFile = "lvlbp/Content/Maps/Main.umap";
static const char* const PipeMeshFile = "lvlbp/Content/Props/SM_Pipe.uasset";
static const char* const PipeFile = "lvlbp/Content/Props/BP_Pipe.uasset";

static void
Cleanup( void )
{
    DeleteWorkFile( MeshFile );
    DeleteWorkFile( LampFile );
    DeleteWorkFile( FieldFile );
    DeleteWorkFile( MapFile );
    DeleteWorkFile( PipeMeshFile );
    DeleteWorkFile( PipeFile );
}

static bool
Publish( CUnrealObjectPathResolver& resolver, const char* packageName, const char* relativeFile, const GUCEF::vector< UInt8 >& bytes )
{
    if ( !WriteWorkFile( relativeFile, bytes ) )
        return false;
    resolver.AddPackage( packageName, WorkVfsPath( relativeFile ) );
    return true;
}

/** One mesh with two slots: body (default material M_Base) and head (no default) */
static void
BuildMeshPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1012 );
    InitWriter( writer, "/Game/Props/SM_Base" );
    CImports imports( writer );
    const Int32 meshClass = imports.Class( "StaticMesh" );
    const Int32 baseMaterial = imports.Object( "Material", "/Game/Materials/M_Base", "M_Base" );

    CTestByteWriter body;
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen a = p.Begin( "StaticMaterials", T( "ArrayProperty", StructType( "StaticMaterial" ) ) );
        body.I32( 2 );
        CTestPropertyWriter::SOpen inner;
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "StaticMaterials", "StaticMaterial" );
        for ( UInt32 s=0; s<2; ++s )
        {
            WriteReference( p, body, "MaterialInterface", 0 == s ? baseMaterial : 0 );
            CTestPropertyWriter::SOpen n = p.Begin( "MaterialSlotName", T( "NameProperty" ) );
            writer.names.WriteName( body, 0 == s ? "body" : "head" );
            p.End( n );
            p.None();
        }
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( a );
        p.None();
    }
    writer.AddExport( meshClass, 0, "SM_Base", body );
    writer.Build( bytes );
}

/**
 *  BP_Lamp: DefaultSceneRoot -> Base (a StaticMeshComponent of SM_Base at (0,0,10)) -> Light (a PointLightComponent with the default intensity).
 *  The exports (1 based): 1 Blueprint, 2 class, 3 script, 4-6 script nodes, 7-9 templates, 10 class default object.
 */
static void
BuildLampPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1012 );
    InitWriter( writer, "/Game/BP/BP_Lamp" );
    CImports imports( writer );
    const Int32 blueprintClass = imports.Class( "Blueprint" );
    const Int32 generatedClassClass = imports.Class( "BlueprintGeneratedClass" );
    const Int32 scsClass = imports.Class( "SimpleConstructionScript" );
    const Int32 scsNodeClass = imports.Class( "SCS_Node" );
    const Int32 actorClass = imports.Class( "Actor" );
    const Int32 meshObject = imports.Object( "StaticMesh", "/Game/Props/SM_Base", "SM_Base" );
    const char* variableNames[] = { "DefaultSceneRoot", "Base", "Light" };
    const Int32 componentClasses[] = { imports.Class( "SceneComponent" ), imports.Class( "StaticMeshComponent" ), imports.Class( "PointLightComponent" ) };

    CTestByteWriter body;
    CTestPropertyWriter::SOpen o;
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "ParentClass", T( "ObjectProperty" ) ); body.I32( actorClass ); p.End( o );
        o = p.Begin( "SimpleConstructionScript", T( "ObjectProperty" ) ); body.I32( 3 ); p.End( o );
        o = p.Begin( "GeneratedClass", T( "ObjectProperty" ) ); body.I32( 2 ); p.End( o );
        p.None();
    }
    writer.AddExport( blueprintClass, 0, "BP_Lamp", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( generatedClassClass, 0, "BP_Lamp_C", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReferenceArray( p, body, "RootNodes", 4, 0 );
        WriteReferenceArray( p, body, "AllNodes", 4, 5 );
        p.None();
    }
    writer.AddExport( scsClass, 2, "SimpleConstructionScript_0", body );

    for ( Int32 n=0; n<3; ++n )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "ComponentClass", T( "ObjectProperty" ) ); body.I32( componentClasses[ n ] ); p.End( o );
        o = p.Begin( "ComponentTemplate", T( "ObjectProperty" ) ); body.I32( 7 + n ); p.End( o );
        if ( n < 2 )
            WriteReferenceArray( p, body, "ChildNodes", 5 + n, 0 );
        o = p.Begin( "InternalVariableName", T( "NameProperty" ) ); writer.names.WriteName( body, variableNames[ n ] ); p.End( o );
        p.None();
        writer.AddExport( scsNodeClass, 3, "SCS_Node_" + CORE::Int32ToString( n ), body );
    }
    for ( Int32 n=0; n<3; ++n )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( 1 == n )
        {
            WriteReference( p, body, "StaticMesh", meshObject );
            WriteVectorProperty( writer, p, body, "RelativeLocation", 0, 0, 10 );
        }
        p.None();
        writer.AddExport( componentClasses[ n ], 2, CORE::CString( variableNames[ n ] ) + "_GEN_VARIABLE", body );
    }

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( 2, 0, "Default__BP_Lamp_C", body );
    writer.Build( bytes );
}

/**
 *  BP_Field: DefaultSceneRoot -> Rocks (a HierarchicalInstancedStaticMeshComponent of SM_Base whose template holds 4 instances at x = 0, 10, 20, 30).
 *  The exports (1 based): 1 Blueprint, 2 class, 3 script, 4-5 script nodes, 6-7 templates, 8 class default object.
 */
static void
BuildFieldPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1012 );
    InitWriter( writer, "/Game/BP/BP_Field" );
    CImports imports( writer );
    const Int32 blueprintClass = imports.Class( "Blueprint" );
    const Int32 generatedClassClass = imports.Class( "BlueprintGeneratedClass" );
    const Int32 scsClass = imports.Class( "SimpleConstructionScript" );
    const Int32 scsNodeClass = imports.Class( "SCS_Node" );
    const Int32 actorClass = imports.Class( "Actor" );
    const Int32 meshObject = imports.Object( "StaticMesh", "/Game/Props/SM_Base", "SM_Base" );
    const char* variableNames[] = { "DefaultSceneRoot", "Rocks" };
    const Int32 componentClasses[] = { imports.Class( "SceneComponent" ), imports.Class( "HierarchicalInstancedStaticMeshComponent" ) };

    CTestByteWriter body;
    CTestPropertyWriter::SOpen o;
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "ParentClass", T( "ObjectProperty" ) ); body.I32( actorClass ); p.End( o );
        o = p.Begin( "SimpleConstructionScript", T( "ObjectProperty" ) ); body.I32( 3 ); p.End( o );
        o = p.Begin( "GeneratedClass", T( "ObjectProperty" ) ); body.I32( 2 ); p.End( o );
        p.None();
    }
    writer.AddExport( blueprintClass, 0, "BP_Field", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( generatedClassClass, 0, "BP_Field_C", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReferenceArray( p, body, "RootNodes", 4, 0 );
        WriteReferenceArray( p, body, "AllNodes", 4, 5 );
        p.None();
    }
    writer.AddExport( scsClass, 2, "SimpleConstructionScript_0", body );

    for ( Int32 n=0; n<2; ++n )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "ComponentClass", T( "ObjectProperty" ) ); body.I32( componentClasses[ n ] ); p.End( o );
        o = p.Begin( "ComponentTemplate", T( "ObjectProperty" ) ); body.I32( 6 + n ); p.End( o );
        if ( 0 == n )
            WriteReferenceArray( p, body, "ChildNodes", 5, 0 );
        o = p.Begin( "InternalVariableName", T( "NameProperty" ) ); writer.names.WriteName( body, variableNames[ n ] ); p.End( o );
        p.None();
        writer.AddExport( scsNodeClass, 3, "SCS_Node_" + CORE::Int32ToString( n ), body );
    }
    for ( Int32 n=0; n<2; ++n )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        {
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            if ( 1 == n )
                WriteReference( p, body, "StaticMesh", meshObject );
            p.None();
        }
        const Int64 scriptEnd = (Int64) body.Size();
        if ( 1 == n )
            WriteInstanceTail( body, 4, true, 0.0 );
        writer.AddExport( componentClasses[ n ], 2, CORE::CString( variableNames[ n ] ) + "_GEN_VARIABLE", body, 1 == n ? scriptEnd : -1 );
    }

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( 2, 0, "Default__BP_Field_C", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A Blueprint actor of the test level and what the level saves for its components */
struct SPlaced
{
    const char* blueprint;                  /**< the package name of the Blueprint, for example /Game/BP/BP_Lamp: the class is <blueprint>.<name>_C */
    const char* name;
    Float64 location[ 3 ];
    Float64 lightIntensity;                 /**< > 0: the level saves the Intensity of the component Light */
    bool moveBase;                          /**< the level saves RelativeLocation (0,0,baseZ) of the component Base */
    Float64 baseZ;
    bool overrideMaterials;                 /**< the level saves OverrideMaterials [none, M_Red] on Base */
    bool addedLight;                        /**< the level holds a light component Added that attaches to Base and is not in the Blueprint */
    Int32 rocks;                            /**< -1: no export of the component Rocks, 0: an export without instance data, n: n instances at x = 1000 + 10 i */

    SPlaced( void )
        : blueprint( "/Game/BP/BP_Lamp" ), name( "Lamp" ), lightIntensity( 0.0 ), moveBase( false ), baseZ( 0.0 ), overrideMaterials( false ), addedLight( false ), rocks( -1 )
    {
        location[ 0 ] = location[ 1 ] = location[ 2 ] = 0.0;
    }
};

static CORE::CString
ObjectNameOfBlueprint( const char* packageName )
{
    const CORE::CString path = packageName;
    Int32 slash = -1;
    for ( UInt32 i=0; i<path.Length(); ++i )
        if ( '/' == path[ i ] )
            slash = (Int32) i;
    return slash >= 0 ? path.SubstrFromRange( (UInt32) slash + 1, path.Length() ) : path;
}

/** The world: exports 1 World, 2 PersistentLevel, then per actor the actor, its DefaultSceneRoot and the components that the level saves */
static void
BuildWorld( const GUCEF::vector< SPlaced >& placed, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1012 );
    InitWriter( writer, "/Game/Maps/Main" );
    CImports imports( writer );

    CTestByteWriter body;
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( imports.Class( "World" ), 0, "Main", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( imports.Class( "Level" ), 1, "PersistentLevel", body );

    Int32 next = 3;
    for ( size_t k=0; k<placed.size(); ++k )
    {
        const SPlaced& actor = placed[ k ];
        const Int32 actorExport = next;
        const Int32 rootExport = actorExport + 1;
        Int32 following = rootExport + 1;
        const Int32 baseExport = actor.moveBase || actor.overrideMaterials || actor.addedLight ? following++ : 0;
        const Int32 lightExport = actor.lightIntensity > 0.0 ? following++ : 0;
        const Int32 addedExport = actor.addedLight ? following++ : 0;
        const Int32 rocksExport = actor.rocks >= 0 ? following++ : 0;
        next = following;

        const CORE::CString name = ObjectNameOfBlueprint( actor.blueprint );
        const Int32 actorClass = imports.Object( "BlueprintGeneratedClass", actor.blueprint, ( name + "_C" ).C_String() );

        body = CTestByteWriter();
        writer.BeginBody( body );
        {
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            WriteReference( p, body, "RootComponent", rootExport );
            p.None();
        }
        writer.AddExport( actorClass, 2, actor.name, body );

        body = CTestByteWriter();
        writer.BeginBody( body );
        {
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            WriteVectorProperty( writer, p, body, "RelativeLocation", actor.location[ 0 ], actor.location[ 1 ], actor.location[ 2 ] );
            p.None();
        }
        writer.AddExport( imports.Class( "SceneComponent" ), actorExport, "DefaultSceneRoot", body );

        if ( baseExport > 0 )
        {
            body = CTestByteWriter();
            writer.BeginBody( body );
            {
                CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
                if ( actor.moveBase )
                    WriteVectorProperty( writer, p, body, "RelativeLocation", 0, 0, actor.baseZ );
                if ( actor.overrideMaterials )
                {
                    CTestPropertyWriter::SOpen a = p.Begin( "OverrideMaterials", T( "ArrayProperty", T( "ObjectProperty" ) ) );
                    body.I32( 2 );
                    body.I32( 0 );
                    body.I32( imports.Object( "Material", "/Game/Materials/M_Red", "M_Red" ) );
                    p.End( a );
                }
                p.None();
            }
            writer.AddExport( imports.Class( "StaticMeshComponent" ), actorExport, "Base", body );
        }
        if ( lightExport > 0 )
        {
            body = CTestByteWriter();
            writer.BeginBody( body );
            {
                CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
                CTestPropertyWriter::SOpen o = p.Begin( "Intensity", T( "FloatProperty" ) ); body.F32( (Float32) actor.lightIntensity ); p.End( o );
                p.None();
            }
            writer.AddExport( imports.Class( "PointLightComponent" ), actorExport, "Light", body );
        }
        if ( addedExport > 0 )
        {
            body = CTestByteWriter();
            writer.BeginBody( body );
            {
                CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
                WriteReference( p, body, "AttachParent", baseExport );
                WriteVectorProperty( writer, p, body, "RelativeLocation", 5, 0, 0 );
                p.None();
            }
            writer.AddExport( imports.Class( "PointLightComponent" ), actorExport, "Added", body );
        }
        if ( rocksExport > 0 )
        {
            body = CTestByteWriter();
            writer.BeginBody( body );
            { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
            const Int64 scriptEnd = (Int64) body.Size();
            WriteInstanceTail( body, (UInt32) actor.rocks, actor.rocks > 0, 1000.0 );
            writer.AddExport( imports.Class( "HierarchicalInstancedStaticMeshComponent" ), actorExport, "Rocks", body, scriptEnd );
        }
    }
    writer.Build( bytes );
}

/** Makes the packages that a test needs and converts the level; the report is selected for the asset "lvlbp" */
static bool
ConvertLevel( const GUCEF::vector< SPlaced >& placed, bool withLamp, bool withField, CAssetScene& scene, CConversionReport& report, UInt32& root )
{
    CUnrealObjectPathResolver resolver;
    GUCEF::vector< UInt8 > bytes;
    BuildMeshPackage( bytes );
    if ( !Publish( resolver, "/Game/Props/SM_Base", MeshFile, bytes ) )
        return false;
    if ( withLamp )
    {
        BuildLampPackage( bytes );
        if ( !Publish( resolver, "/Game/BP/BP_Lamp", LampFile, bytes ) )
            return false;
    }
    if ( withField )
    {
        BuildFieldPackage( bytes );
        if ( !Publish( resolver, "/Game/BP/BP_Field", FieldFile, bytes ) )
            return false;
    }
    BuildWorld( placed, bytes );
    if ( !Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) )
        return false;

    CUnrealPackage package;
    if ( !package.Open( WorkVfsPath( MapFile ) ) )
        return false;
    report.SelectAsset( "lvlbp" );
    return CUnrealLevelConverter::AddToScene( package, 0, resolver, GUCEF_NULL, CORE::CString::Empty, scene, report, root );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealLevelBlueprintsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.LevelBlueprints" );

    GUCEF_TESTFW_TESTCASE( "LevelBlueprints: a Blueprint placed three times is one template and three clones, with the light and the Base of the instances overridden" )
    try
    {
        GUCEF::vector< SPlaced > placed;
        SPlaced lamp;
        lamp.name = "Lamp_A"; lamp.location[ 0 ] = 100; lamp.addedLight = true;
        placed.push_back( lamp );
        lamp = SPlaced();
        lamp.name = "Lamp_B"; lamp.location[ 1 ] = 200; lamp.lightIntensity = 10000.0; lamp.moveBase = true; lamp.baseZ = 20.0;
        placed.push_back( lamp );
        lamp = SPlaced();
        lamp.name = "Lamp_C"; lamp.location[ 2 ] = 300; lamp.overrideMaterials = true;
        placed.push_back( lamp );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = ConvertLevel( placed, true, false, scene, report, root );
        Cleanup();
        ASSERT_TRUE( ok );

        // one template below the templates root, not drawn: BP_Lamp with its three components
        const Int32 templates = scene.FindNode( "templates" );
        ASSERT_TRUE( templates >= 0 && scene.nodes[ (size_t) templates ].extras.GetAttributeValue( "gucefTemplates" ).AsBool( false, true ) );
        ASSERT_TRUE( 1 == scene.nodes[ (size_t) templates ].children.size() && "BP_Lamp" == scene.nodes[ scene.nodes[ (size_t) templates ].children[ 0 ] ].name );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Blueprint with 3 components: 1 meshes, 1 lights" ) );
        ASSERT_TRUE( 0 == scene.meshes.size() );

        // three clones at the places of the actors, named after them
        const Int32 a = scene.FindNode( "Lamp_A" );
        const Int32 b = scene.FindNode( "Lamp_B" );
        const Int32 c = scene.FindNode( "Lamp_C" );
        ASSERT_TRUE( a >= 0 && b >= 0 && c >= 0 );
        ASSERT_TRUE( (Int32) root == scene.nodes[ (size_t) a ].parent && (Int32) root == scene.nodes[ (size_t) b ].parent && (Int32) root == scene.nodes[ (size_t) c ].parent );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) a ].transform.position.x, 100.0 ) && Near( scene.nodes[ (size_t) b ].transform.position.y, 200.0 ) && Near( scene.nodes[ (size_t) c ].transform.position.z, 300.0 ) );
        ASSERT_TRUE( "Lamp_B" == scene.nodes[ (size_t) b ].extras.GetAttributeValue( "unrealName" ).AsString() );
        ASSERT_TRUE( scene.nodes[ (size_t) b ].extras.GetAttributeValue( "blueprint" ).AsString() == WorkVfsPath( LampFile ) );
        ASSERT_TRUE( 4 == CountNodesNamed( scene, "Base" ) && 4 == CountNodesNamed( scene, "Light" ) && 4 == CountNodesNamed( scene, "DefaultSceneRoot" ) );

        // the lights: 5000 unitless is 8 candela, the instance that saves 10000 has 16
        ASSERT_TRUE( Near( LightIntensityBelow( scene, (UInt32) a, "Light" ), 8.0 ) );
        ASSERT_TRUE( Near( LightIntensityBelow( scene, (UInt32) b, "Light" ), 16.0 ) );
        ASSERT_TRUE( Near( LightIntensityBelow( scene, (UInt32) c, "Light" ), 8.0 ) );
        ASSERT_TRUE( Near( LightIntensityBelow( scene, (UInt32) scene.nodes[ (size_t) templates ].children[ 0 ], "Light" ), 8.0 ) );

        // the Base of the second instance moved to (0,0,20), the others stay at (0,0,10); every Base names the mesh package
        const CORE::CString meshVfs = WorkVfsPath( MeshFile );
        const Int32 baseA = FindBelow( scene, (UInt32) a, "Base" );
        const Int32 baseB = FindBelow( scene, (UInt32) b, "Base" );
        const Int32 baseC = FindBelow( scene, (UInt32) c, "Base" );
        ASSERT_TRUE( baseA >= 0 && baseB >= 0 && baseC >= 0 );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) baseA ].transform.position.z, 10.0 ) && Near( scene.nodes[ (size_t) baseB ].transform.position.z, 20.0 ) && Near( scene.nodes[ (size_t) baseC ].transform.position.z, 10.0 ) );
        ASSERT_TRUE( scene.nodes[ (size_t) baseA ].prefabInstance == meshVfs && scene.nodes[ (size_t) baseB ].prefabInstance == meshVfs && scene.nodes[ (size_t) baseC ].prefabInstance == meshVfs );
        ASSERT_TRUE( scene.nodes[ (size_t) FindBelow( scene, (UInt32) scene.nodes[ (size_t) templates ].children[ 0 ], "Base" ) ].prefabInstance == meshVfs );

        // the light of the Base hangs below Base in every clone
        const Int32 lightA = FindBelow( scene, (UInt32) a, "Light" );
        ASSERT_TRUE( lightA >= 0 && scene.nodes[ (size_t) lightA ].parent == baseA );

        // a component that only the level knows hangs below the Base it attaches to
        const Int32 added = FindBelow( scene, (UInt32) a, "Added" );
        ASSERT_TRUE( added >= 0 && scene.nodes[ (size_t) added ].parent == baseA && Near( scene.nodes[ (size_t) added ].transform.position.x, 5.0 ) );
        ASSERT_TRUE( Near( LightIntensityBelow( scene, (UInt32) a, "Added" ), 8.0 ) );

        // the saved materials of the third instance: one instance of the level prefab with the overrides, M_Red once
        ASSERT_TRUE( 2 == scene.prefabs.size() && 0 == scene.prefabs[ 1 ].instances.size() && 1 == scene.prefabs[ 0 ].instances.size() );
        const CAssetPrefabInstance& instance = scene.prefabs[ 0 ].instances[ 0 ];
        CORE::CString::StringVector names;
        instance.overrides.GetValuesOfChildByName( "materials", names );
        ASSERT_TRUE( (Int32) instance.node == baseC && instance.sourcePrefab == meshVfs );
        ASSERT_TRUE( 2 == names.size() && names[ 0 ].IsNULLOrEmpty() && "M_Red" == names[ 1 ] );
        ASSERT_TRUE( 1 == scene.materials.size() && "M_Red" == scene.materials[ 0 ].name );

        // relations: the mesh and the Blueprint once
        ASSERT_TRUE( 1 == CountReferences( scene, CAssetReference::KindUsesMesh, true ) && 1 == CountReferences( scene, CAssetReference::KindInstancesPrefab, true ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Level Main: 3 actors: 3 static mesh components, 3 Blueprint actors" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) && 0 == CountReportItems( report, REPORTITEM_WARNING, "" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_SKIPPED, "" ) );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelBlueprints: a Blueprint with an instanced mesh template placed three times gives a batch per actor, from the template when the level holds no instances and from the level when it does" )
    try
    {
        GUCEF::vector< SPlaced > placed;
        SPlaced field;
        field.blueprint = "/Game/BP/BP_Field";
        field.name = "Field_A"; field.rocks = -1;
        placed.push_back( field );
        field.name = "Field_B"; field.rocks = 0; field.location[ 0 ] = 500;
        placed.push_back( field );
        field.name = "Field_C"; field.rocks = 2; field.location[ 0 ] = 1000;
        placed.push_back( field );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = ConvertLevel( placed, false, true, scene, report, root );
        Cleanup();
        ASSERT_TRUE( ok );

        ASSERT_TRUE( 3 == scene.instanceBatches.size() );
        const CORE::CString meshVfs = WorkVfsPath( MeshFile );
        const Int32 templates = scene.FindNode( "templates" );
        ASSERT_TRUE( templates >= 0 );
        UInt32 total = 0;
        for ( size_t i=0; i<3; ++i )
        {
            const CAssetInstanceBatch& batch = scene.instanceBatches[ i ];
            ASSERT_TRUE( "Rocks" == scene.nodes[ batch.node ].name && batch.source == meshVfs );
            ASSERT_TRUE( !scene.IsInSubtree( batch.node, (UInt32) templates ) );
            ASSERT_TRUE( scene.IsInstanceBatchNode( batch.node ) );
            total += batch.GetInstanceCount();
        }
        ASSERT_TRUE( 4 == scene.instanceBatches[ 0 ].GetInstanceCount() && 4 == scene.instanceBatches[ 1 ].GetInstanceCount() && 2 == scene.instanceBatches[ 2 ].GetInstanceCount() );
        ASSERT_TRUE( 10 == total );

        // the batches sit at the Rocks nodes of their own actors
        const Int32 a = scene.FindNode( "Field_A" );
        const Int32 b = scene.FindNode( "Field_B" );
        const Int32 c = scene.FindNode( "Field_C" );
        ASSERT_TRUE( a >= 0 && b >= 0 && c >= 0 );
        ASSERT_TRUE( (Int32) scene.instanceBatches[ 0 ].node == FindBelow( scene, (UInt32) a, "Rocks" ) );
        ASSERT_TRUE( (Int32) scene.instanceBatches[ 1 ].node == FindBelow( scene, (UInt32) b, "Rocks" ) );
        ASSERT_TRUE( (Int32) scene.instanceBatches[ 2 ].node == FindBelow( scene, (UInt32) c, "Rocks" ) );

        // the template instances: x = 0, 10, 20, 30; the level instances of the third actor: x = 1000, 1010
        Float32 t[ 3 ], r[ 4 ], s[ 3 ];
        scene.instanceBatches[ 0 ].GetInstance( 3, t, r, s );
        ASSERT_TRUE( Near( t[ 0 ], 30.0 ) && Near( r[ 3 ], 1.0 ) );
        scene.instanceBatches[ 1 ].GetInstance( 0, t, r, s );
        ASSERT_TRUE( Near( t[ 0 ], 0.0 ) );
        scene.instanceBatches[ 2 ].GetInstance( 1, t, r, s );
        ASSERT_TRUE( Near( t[ 0 ], 1010.0 ) );

        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "3 Blueprint actors; 10 instances in 3 batches" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 instanced mesh components" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_APPROXIMATION, "instanced static mesh component draws" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) && 0 == CountReportItems( report, REPORTITEM_WARNING, "" ) );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelBlueprints: a Blueprint that is not in the pack leaves the actor node, an unresolved relation and a skip item, without an error" )
    try
    {
        GUCEF::vector< SPlaced > placed;
        SPlaced lamp;
        lamp.name = "Lamp_A"; lamp.location[ 0 ] = 100;
        placed.push_back( lamp );
        lamp.name = "Lamp_B";
        placed.push_back( lamp );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = ConvertLevel( placed, false, false, scene, report, root );
        Cleanup();
        ASSERT_TRUE( ok );

        ASSERT_TRUE( scene.FindNode( "Lamp_A" ) >= 0 && scene.FindNode( "Lamp_B" ) >= 0 && scene.FindNode( "templates" ) < 0 );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) scene.FindNode( "Lamp_A" ) ].transform.position.x, 100.0 ) );
        ASSERT_TRUE( 1 == CountReferences( scene, CAssetReference::KindInstancesPrefab, false ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "Class BP_Lamp_C: 2 actors not converted: the Blueprint is not converted: the Blueprint /Game/BP/BP_Lamp.BP_Lamp is not in the pack" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneAssetCache: a Blueprint template is made once per class path and holds the components with their template nodes" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< UInt8 > bytes;
        BuildMeshPackage( bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Props/SM_Base", MeshFile, bytes ) );
        BuildLampPackage( bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/BP/BP_Lamp", LampFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "lvlbp" );
        CUnrealSceneAssetCache cache( resolver, GUCEF_NULL, CORE::CString::Empty, scene, report );
        const Int32 first = cache.GetBlueprintTemplate( "/Game/BP/BP_Lamp.BP_Lamp_C" );
        const Int32 second = cache.GetBlueprintTemplate( "/Game/BP/BP_Lamp.BP_Lamp_C" );
        const Int32 missing = cache.GetBlueprintTemplate( "/Game/BP/BP_Nowhere.BP_Nowhere_C" );
        Cleanup();

        ASSERT_TRUE( first >= 0 && first == second && missing < 0 );
        ASSERT_TRUE( 1 == scene.prefabs.size() && (UInt32) first == scene.prefabs[ 0 ].rootNode );
        ASSERT_TRUE( (Int32) cache.GetTemplatesRoot() == scene.nodes[ (size_t) first ].parent );
        const CUnrealSceneAssetCache::SBlueprintTemplate* info = cache.GetBlueprintInfo( "/Game/BP/BP_Lamp.BP_Lamp_C" );
        ASSERT_TRUE( GUCEF_NULL != info && 3 == info->components.size() && info->root == first );
        ASSERT_TRUE( "DefaultSceneRoot" == info->components[ 0 ].name && "Base" == info->components[ 1 ].name && "Light" == info->components[ 2 ].name );
        ASSERT_TRUE( -1 == info->components[ 0 ].parentIndex && 0 == info->components[ 1 ].parentIndex && 1 == info->components[ 2 ].parentIndex );
        ASSERT_TRUE( "/Game/Props/SM_Base.SM_Base" == info->components[ 1 ].meshPath && info->components[ 1 ].meshVfsPath == WorkVfsPath( MeshFile ) );
        ASSERT_TRUE( GUCEF_NULL != cache.GetBlueprintInfo( "/Game/BP/BP_Nowhere.BP_Nowhere_C" ) && cache.GetBlueprintInfo( "/Game/BP/BP_Nowhere.BP_Nowhere_C" )->problem.HasSubstr( "is not in the pack" ) >= 0 );
        ASSERT_TRUE( GUCEF_NULL == cache.GetBlueprintInfo( "/Game/BP/BP_Other.BP_Other_C" ) );

        // the node of a clone is the new root plus the order index of the template node
        UInt32 copy = 0;
        ASSERT_TRUE( cache.Place( (UInt32) first, cache.GetTemplatesRoot(), copy ) );
        ASSERT_TRUE( "Base" == scene.nodes[ copy + info->components[ 1 ].orderIndex ].name && "Light" == scene.nodes[ copy + info->components[ 2 ].orderIndex ].name );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneAssetCache: the SplineMeshComponent node of a Blueprint is baked along its spline: the corners of the mesh lie on the spline, the template holds the baked mesh and no approximation is reported" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< UInt8 > bytes;
        BuildSyntheticSplineMeshPackage( "/Game/Props/SM_Pipe", "SM_Pipe", bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Props/SM_Pipe", PipeMeshFile, bytes ) );
        BuildSyntheticPipeBlueprintPackage( bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Props/BP_Pipe", PipeFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "lvlbp" );
        CUnrealSceneAssetCache cache( resolver, GUCEF_NULL, CORE::CString::Empty, scene, report );
        const Int32 first = cache.GetBlueprintTemplate( "/Game/Props/BP_Pipe.BP_Pipe_C" );
        const CUnrealSceneAssetCache::SBlueprintTemplate* info = cache.GetBlueprintInfo( "/Game/Props/BP_Pipe.BP_Pipe_C" );
        Cleanup();

        ASSERT_TRUE( first >= 0 && GUCEF_NULL != info && 2 == info->components.size() && "Pipe" == info->components[ 1 ].name );
        ASSERT_TRUE( "SplineMeshComponent" == info->components[ 1 ].className && "/Game/Props/SM_Pipe.SM_Pipe" == info->components[ 1 ].meshPath );
        const UInt32 pipe = (UInt32) first + info->components[ 1 ].orderIndex;
        ASSERT_TRUE( "Pipe" == scene.nodes[ pipe ].name && scene.nodes[ pipe ].extras.GetAttributeValue( "splineMesh" ).AsBool() );
        ASSERT_TRUE( "/Game/Props/SM_Pipe.SM_Pipe" == scene.nodes[ pipe ].extras.GetAttributeValue( "staticMesh" ).AsString() );

        // the geometry of the baked mesh: start (0,0,0), end (100,100,0), the middle corner at the middle of the curve (62.5,37.5) plus 100 along the normal (-1,1)/sqrt(2)
        UInt32 vertexCount = 0;
        ASSERT_TRUE( CheckBentQuadBake( scene, pipe, 62.5 - 100.0 / sqrt( 2.0 ), 37.5 + 100.0 / sqrt( 2.0 ), vertexCount ) );
        ASSERT_TRUE( 6 == vertexCount );
        ASSERT_TRUE( 1 == cache.GetSplineTemplateCount() && 6 == cache.GetSplineBakedVertexCount() && 6 == cache.GetSplineSourceVertexCount() );
        size_t approximations = 0;
        for ( size_t e=0; e<report.GetEntries().size(); ++e )
            for ( size_t i=0; i<report.GetEntries()[ e ].items.size(); ++i )
                if ( REPORTITEM_APPROXIMATION == report.GetEntries()[ e ].items[ i ].kind || REPORTITEM_ERROR == report.GetEntries()[ e ].items[ i ].kind )
                    ++approximations;
        ASSERT_TRUE( 0 == approximations );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
