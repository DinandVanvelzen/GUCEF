/*
 *  assetpluginUNREAL_TestApp: Tests of the level converter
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

#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_UnrealVersions.h"
#include "assetpluginUNREAL_CUnrealLevelConverter.h"
#include "assetpluginUNREAL_CUnrealLevelReader.h"
#include "assetpluginUNREAL_CUnrealLevel.h"
#include "assetpluginUNREAL_CUnrealSceneAssetCache.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#include "assetpluginUNREAL_CUnrealSoftObjectPath.h"
#include "assetpluginUNREAL_CUnrealStaticMeshConverter.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"
#include "TestUnrealMesh.h"

#include "TestUnrealLevelConverter.h"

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
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

static UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && ( text.IsNULLOrEmpty() || entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 ) )
                ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

/** A package of the versions with one top level World export and its level, without properties */
static void
BuildWorldPackage( Int32 legacy, Int32 ue4, Int32 ue5, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = "/Game/Maps/Main";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 classIndex = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "World" );
    const Int32 levelClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Level" );
    CTestByteWriter body;
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        p.None();
    }
    writer.AddExport( classIndex, 0, "Main", body );
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        p.None();
    }
    writer.AddExport( levelClass, 1, "PersistentLevel", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** Imports the package file below the work folder with the importer unreal, as the pipeline does; the status of the asset */
static TAssetStatus
ImportWorldPackage( const CORE::CString& relativePath, CConversionReport& report )
{
    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unreal", importer ) )
        return ASSETSTATUS_FAILED;
    CAssetPackManifest manifest;
    manifest.id = "levels";
    manifest.source = WorkVfsPath( "levels" );
    manifest.importer = "unreal";
    manifest.intermediate = WorkVfsPath( "levels_intermediate" );
    CAssetPackContext context;
    if ( !context.Open( manifest ) )
        return ASSETSTATUS_FAILED;
    importer->IndexPack( context );
    CConversionReportEntry& entry = report.SelectAsset( relativePath );
    CAssetScene scene;
    const bool imported = importer->Import( context.ToVfsPath( relativePath ), context, scene, report );
    if ( !imported && !entry.skipped && !entry.HasErrors() )
        report.AddError( "unreal", relativePath, "the import failed" );
    return entry.GetStatus();
}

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

static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) <= 1e-3;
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
WriteSoftPathValue( CTestPackageWriter& package, CTestByteWriter& b, const CORE::CString& packageName, const CORE::CString& assetName )
{
    CUnrealSoftObjectPath path;
    path.packageName = packageName;
    path.assetName = assetName;
    package.softPaths.push_back( path );
    b.I32( (Int32) package.softPaths.size() - 1 );
}

/*-------------------------------------------------------------------------*/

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

/*-------------------------------------------------------------------------*/

/** The versions of the tests: UE 5.1 with the custom versions that the instanced mesh components need */
static void
InitWriter( CTestPackageWriter& writer, const char* packageName )
{
    writer.packageName = packageName;
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::FortniteMainBranchObjectVersion(), 134 ) );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::FortniteReleaseBranchObjectVersion(), 13 ) );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::EditorObjectVersion(), 37 ) );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::RenderingObjectVersion(), 48 ) );
}

/*-------------------------------------------------------------------------*/

/** One mesh with two slots: body (default material M_Base) and head (no default) */
static void
BuildMeshPackage( const char* packageName, const char* meshName, GUCEF::vector< UInt8 >& bytes, bool withSocket = false )
{
    CTestPackageWriter writer( -8, 522, 1012 );
    InitWriter( writer, packageName );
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
        if ( withSocket )
        {
            // the socket "muzzle" is the export 2 of the package
            CTestPropertyWriter::SOpen sockets = p.Begin( "Sockets", T( "ArrayProperty", T( "ObjectProperty" ) ) );
            body.I32( 1 );
            body.I32( 2 );
            p.End( sockets );
        }
        p.None();
    }
    writer.AddExport( meshClass, 0, meshName, body );
    if ( withSocket )
    {
        CTestByteWriter socketBody;
        writer.BeginBody( socketBody );
        {
            CTestPropertyWriter q( socketBody, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen n = q.Begin( "SocketName", T( "NameProperty" ) );
            writer.names.WriteName( socketBody, "muzzle" );
            q.End( n );
            WriteVectorProperty( writer, q, socketBody, "RelativeLocation", 10.0, 0.0, 5.0 );
            q.None();
        }
        writer.AddExport( imports.Class( "StaticMeshSocket" ), 1, "muzzle", socketBody );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** The actor of a test world with its root component */
struct SActor
{
    const char* name;
    const char* label;
    const char* actorClass;
    const char* componentClass;
    Float64 location[ 3 ];
    const char* meshPackage;                /**< the StaticMesh of the component, NULL: none */
    const char* meshName;
    UInt32 overrideCount;                   /**< entries of OverrideMaterials: the first is a null reference, the second M_Red */
    UInt32 instances;                       /**< instance matrices of an instanced component: translation (10 i, 0, 0) */
    Int32 endCull;                          /**< InstanceEndCullDistance, 0: not written */
    Int32 attachToActor;                    /**< the root component attaches to the component of this actor, -1: none */
    const char* attachSocket;               /**< AttachSocketName of the root component, NULL: none */
    const char* worldPackage;               /**< WorldAsset of the actor, NULL: none */
    const char* worldName;

    SActor( void )
        : name( "Actor" ), label( GUCEF_NULL ), actorClass( "StaticMeshActor" ), componentClass( "StaticMeshComponent" )
        , meshPackage( GUCEF_NULL ), meshName( GUCEF_NULL ), overrideCount( 0 ), instances( 0 ), endCull( 0 ), attachToActor( -1 ), attachSocket( GUCEF_NULL )
        , worldPackage( GUCEF_NULL ), worldName( GUCEF_NULL )
    {
        location[ 0 ] = location[ 1 ] = location[ 2 ] = 0.0;
    }
};

struct SStreaming
{
    const char* package;
    const char* name;
    Float64 z;
    const char* className;
};

static const SActor
MeshActor( const char* name, const char* label, Float64 x, Float64 y, Float64 z )
{
    SActor actor;
    actor.name = name;
    actor.label = label;
    actor.meshPackage = "/Game/Props/SM_Crate";
    actor.meshName = "SM_Crate";
    actor.location[ 0 ] = x; actor.location[ 1 ] = y; actor.location[ 2 ] = z;
    return actor;
}

/*-------------------------------------------------------------------------*/

static void
WriteInstanceTail( CTestPackageWriter& writer, CTestByteWriter& body, UInt32 count )
{
    body.Bool32( false );                       // UObject guid
    body.I32( 0 );                              // UCS modified properties
    body.I32( 1 );                              // LODData
    body.U8( 0 ); body.U8( 0 );
    body.Guid( CUnrealGuid( 7, 7, 7, 0 ) );
    body.U8( 0 );                               // bLoadVertexColorData
    body.I32( 0 );                              // painted vertices
    body.Bool32( false );                       // bCooked
    body.Bool32( true );                        // the instance data is there
    body.I32( 128 );
    body.I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float64 m[ 16 ] = { 1, 0, 0, 0,  0, 1, 0, 0,  0, 0, 1, 0,  10.0 * i, 0, 0, 1 };
        for ( UInt32 c=0; c<16; ++c )
            body.F64( m[ c ] );
    }
    body.I32( 4 );                              // custom data: none
    body.I32( 0 );
}

/**
 *  A world package: exports 1 World, 2 PersistentLevel, then per actor k its actor (3 + 2k) and its root component (4 + 2k), then the
 *  streaming levels below the world.
 */
static void
BuildWorld( const char* packageName, const char* worldName, const GUCEF::vector< SActor >& actors, const GUCEF::vector< SStreaming >& streaming, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1012 );
    InitWriter( writer, packageName );
    CImports imports( writer );

    CTestByteWriter body;
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( imports.Class( "World" ), 0, worldName, body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( imports.Class( "Level" ), 1, "PersistentLevel", body );

    for ( size_t k=0; k<actors.size(); ++k )
    {
        const SActor& actor = actors[ k ];
        const Int32 actorExport = 3 + 2 * (Int32) k;
        const Int32 componentExport = actorExport + 1;

        body = CTestByteWriter();
        writer.BeginBody( body );
        {
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            WriteReference( p, body, "RootComponent", componentExport );
            if ( GUCEF_NULL != actor.label )
            {
                CTestPropertyWriter::SOpen o = p.Begin( "ActorLabel", T( "StrProperty" ) ); body.Str( actor.label ); p.End( o );
            }
            if ( GUCEF_NULL != actor.worldPackage )
            {
                CTestPropertyWriter::SOpen o = p.Begin( "WorldAsset", T( "SoftObjectProperty" ) );
                WriteSoftPathValue( writer, body, actor.worldPackage, actor.worldName );
                p.End( o );
            }
            p.None();
        }
        writer.AddExport( imports.Class( actor.actorClass ), 2, actor.name, body );

        body = CTestByteWriter();
        writer.BeginBody( body );
        {
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            if ( actor.attachToActor >= 0 )
                WriteReference( p, body, "AttachParent", 4 + 2 * actor.attachToActor );
            if ( GUCEF_NULL != actor.attachSocket )
            {
                CTestPropertyWriter::SOpen o = p.Begin( "AttachSocketName", T( "NameProperty" ) );
                writer.names.WriteName( body, actor.attachSocket );
                p.End( o );
            }
            WriteVectorProperty( writer, p, body, "RelativeLocation", actor.location[ 0 ], actor.location[ 1 ], actor.location[ 2 ] );
            if ( GUCEF_NULL != actor.meshPackage )
                WriteReference( p, body, "StaticMesh", imports.Object( "StaticMesh", actor.meshPackage, actor.meshName ) );
            if ( actor.overrideCount > 0 )
            {
                CTestPropertyWriter::SOpen a = p.Begin( "OverrideMaterials", T( "ArrayProperty", T( "ObjectProperty" ) ) );
                body.I32( (Int32) actor.overrideCount );
                body.I32( 0 );
                if ( actor.overrideCount > 1 )
                    body.I32( imports.Object( "Material", "/Game/Materials/M_Red", "M_Red" ) );
                p.End( a );
            }
            if ( actor.endCull > 0 )
            {
                CTestPropertyWriter::SOpen o = p.Begin( "InstanceEndCullDistance", T( "IntProperty" ) ); body.I32( actor.endCull ); p.End( o );
            }
            p.None();
        }
        const Int64 scriptEnd = (Int64) body.Size();
        if ( actor.instances > 0 )
            WriteInstanceTail( writer, body, actor.instances );
        const CORE::CString componentName = CORE::CString( actor.name ) + "_Comp";
        writer.AddExport( imports.Class( actor.componentClass ), actorExport, componentName, body, actor.instances > 0 ? scriptEnd : -1 );
    }

    for ( size_t s=0; s<streaming.size(); ++s )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        {
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen o = p.Begin( "WorldAsset", T( "SoftObjectProperty" ) ); WriteSoftPathValue( writer, body, streaming[ s ].package, streaming[ s ].name ); p.End( o );
            o = p.Begin( "LevelTransform", StructType( "Transform" ), false, 0, p.IsNewLayout() );
            WriteReal( writer, body, 0 ); WriteReal( writer, body, 0 ); WriteReal( writer, body, 0 ); WriteReal( writer, body, 1 );
            WriteReal( writer, body, 0 ); WriteReal( writer, body, 0 ); WriteReal( writer, body, streaming[ s ].z );
            WriteReal( writer, body, 1 ); WriteReal( writer, body, 1 ); WriteReal( writer, body, 1 );
            p.End( o );
            p.None();
        }
        writer.AddExport( imports.Class( streaming[ s ].className ), 1, CORE::CString( "Streaming_" ) + CORE::UInt64ToString( s ), body );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

static bool
Publish( CUnrealObjectPathResolver& resolver, const char* packageName, const char* relativeFile, const GUCEF::vector< UInt8 >& bytes )
{
    if ( !WriteWorkFile( relativeFile, bytes ) )
        return false;
    resolver.AddPackage( packageName, WorkVfsPath( relativeFile ) );
    return true;
}

static const char* const MapFile = "levelconv/Content/Maps/Main.umap";
static const char* const MeshFile = "levelconv/Content/Props/SM_Crate.uasset";
static const char* const SubFile = "levelconv/Content/Maps/Sub.umap";
static const char* const InstFile = "levelconv/Content/Maps/Inst.umap";

static void
Cleanup( void )
{
    DeleteWorkFile( MapFile );
    DeleteWorkFile( MeshFile );
    DeleteWorkFile( SubFile );
    DeleteWorkFile( InstFile );
}

/** Opens the map file and converts its world; the audio files go to 'folder' */
static bool
ConvertWithFolder( CUnrealObjectPathResolver& resolver, CAssetScene& scene, CConversionReport& report, UInt32& root, const CORE::CString& folder )
{
    CUnrealPackage package;
    if ( !package.Open( WorkVfsPath( MapFile ) ) )
        return false;
    report.SelectAsset( "levelconv" );
    return CUnrealLevelConverter::AddToScene( package, 0, resolver, GUCEF_NULL, folder, scene, report, root );
}

static bool
Convert( CUnrealObjectPathResolver& resolver, CAssetScene& scene, CConversionReport& report, UInt32& root )
{
    return ConvertWithFolder( resolver, scene, report, root, CORE::CString::Empty );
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

/** Makes the mesh package and registers it */
static bool
PublishMesh( CUnrealObjectPathResolver& resolver, bool withSocket = false )
{
    GUCEF::vector< UInt8 > bytes;
    BuildMeshPackage( "/Game/Props/SM_Crate", "SM_Crate", bytes, withSocket );
    return Publish( resolver, "/Game/Props/SM_Crate", MeshFile, bytes );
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

/** Writes the properties of a component or an actor of the generic world */
typedef void (*TPropertyWriter)( CTestPackageWriter& writer, CTestPropertyWriter& p, CTestByteWriter& body, CImports& imports );

struct SGenComponent
{
    const char* className;
    const char* name;
    TPropertyWriter write;

    SGenComponent( const char* c, const char* n, TPropertyWriter w ) : className( c ), name( n ), write( w ) {}
};

struct SGenActor
{
    const char* name;
    const char* actorClass;
    TPropertyWriter write;
    GUCEF::vector< SGenComponent > components;     /**< the first one is the root component */
    bool hasBuilder;                               /**< a CubeBuilder export of the actor, named by its BrushBuilder property */
    Float64 builder[ 3 ];

    SGenActor( const char* n, const char* c ) : name( n ), actorClass( c ), write( GUCEF_NULL ), components(), hasBuilder( false )
    {
        builder[ 0 ] = builder[ 1 ] = builder[ 2 ] = 200.0;
    }
};

/** A world package with the actors and their components as the generic description says */
static void
BuildGeneric( const char* packageName, const char* worldName, const GUCEF::vector< SGenActor >& actors, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1012 );
    InitWriter( writer, packageName );
    CImports imports( writer );

    CTestByteWriter body;
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( imports.Class( "World" ), 0, worldName, body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( imports.Class( "Level" ), 1, "PersistentLevel", body );

    Int32 next = 3;
    for ( size_t k=0; k<actors.size(); ++k )
    {
        const SGenActor& actor = actors[ k ];
        const Int32 actorExport = next;
        const Int32 count = (Int32) actor.components.size();

        body = CTestByteWriter();
        writer.BeginBody( body );
        {
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            if ( count > 0 )
                WriteReference( p, body, "RootComponent", actorExport + 1 );
            if ( actor.hasBuilder )
                WriteReference( p, body, "BrushBuilder", actorExport + count + 1 );
            if ( GUCEF_NULL != actor.write )
                actor.write( writer, p, body, imports );
            p.None();
        }
        writer.AddExport( imports.Class( actor.actorClass ), 2, actor.name, body );

        for ( size_t c=0; c<actor.components.size(); ++c )
        {
            body = CTestByteWriter();
            writer.BeginBody( body );
            {
                CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
                if ( GUCEF_NULL != actor.components[ c ].write )
                    actor.components[ c ].write( writer, p, body, imports );
                p.None();
            }
            writer.AddExport( imports.Class( actor.components[ c ].className ), actorExport, actor.components[ c ].name, body );
        }
        if ( actor.hasBuilder )
        {
            body = CTestByteWriter();
            writer.BeginBody( body );
            {
                CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
                WriteFloat( p, body, "X", actor.builder[ 0 ] );
                WriteFloat( p, body, "Y", actor.builder[ 1 ] );
                WriteFloat( p, body, "Z", actor.builder[ 2 ] );
                p.None();
            }
            writer.AddExport( imports.Class( "CubeBuilder" ), actorExport, "CubeBuilder_0", body );
        }
        next += 1 + count + ( actor.hasBuilder ? 1 : 0 );
    }
    writer.Build( bytes );
}

static void
WriteAffectsWorldFalse( CTestPackageWriter&, CTestPropertyWriter& p, CTestByteWriter&, CImports& )
{
    WriteBool( p, "bAffectsWorld", false );
}

static void
WriteFogDensity( CTestPackageWriter&, CTestPropertyWriter& p, CTestByteWriter& body, CImports& )
{
    WriteFloat( p, body, "FogDensity", 0.02 );
}

static void
WriteParticleTemplate( CTestPackageWriter&, CTestPropertyWriter& p, CTestByteWriter& body, CImports& imports )
{
    WriteReference( p, body, "Template", imports.Object( "ParticleSystem", "/Game/FX/PS_Test", "PS_Test" ) );
}

static void
WriteAmbientSound( CTestPackageWriter&, CTestPropertyWriter& p, CTestByteWriter& body, CImports& imports )
{
    WriteReference( p, body, "Sound", imports.Object( "SoundWave", "/Game/Audio/SW_Test", "SW_Test" ) );
    WriteFloat( p, body, "VolumeMultiplier", 0.5 );
    WriteFloat( p, body, "PitchMultiplier", 2.0 );
}

static void
WriteDecalProperties( CTestPackageWriter&, CTestPropertyWriter& p, CTestByteWriter& body, CImports& imports )
{
    WriteReference( p, body, "DecalMaterial", imports.Object( "Material", "/Game/Decals/M_Decal", "M_Decal" ) );
    WriteInt( p, body, "SortOrder", 3 );
}

static void
WriteCineProperties( CTestPackageWriter&, CTestPropertyWriter& p, CTestByteWriter& body, CImports& )
{
    WriteFloat( p, body, "CurrentFocalLength", 50.0 );
}

static void
WriteTextProperties( CTestPackageWriter&, CTestPropertyWriter& p, CTestByteWriter& body, CImports& )
{
    WriteFloat( p, body, "WorldSize", 40.0 );
}

static void
WriteSplineMeshProperties( CTestPackageWriter&, CTestPropertyWriter& p, CTestByteWriter& body, CImports& imports )
{
    WriteReference( p, body, "StaticMesh", imports.Object( "StaticMesh", "/Game/Props/SM_Crate", "SM_Crate" ) );
}

static void
WriteSkeletalProperties( CTestPackageWriter&, CTestPropertyWriter& p, CTestByteWriter& body, CImports& imports )
{
    WriteReference( p, body, "SkeletalMeshAsset", imports.Object( "SkeletalMesh", "/Game/Chars/SK_Test", "SK_Test" ) );
    CTestPropertyWriter::SOpen s = p.Begin( "AnimationData", StructType( "SingleAnimationPlayData" ) );
    WriteReference( p, body, "AnimToPlay", imports.Object( "AnimSequence", "/Game/Chars/A_Walk", "A_Walk" ) );
    p.None();
    p.End( s );
}

static void
WriteLevelSequenceProperties( CTestPackageWriter& writer, CTestPropertyWriter& p, CTestByteWriter& body, CImports& )
{
    CTestPropertyWriter::SOpen o = p.Begin( "LevelSequenceAsset", T( "SoftObjectProperty" ) );
    WriteSoftPathValue( writer, body, "/Game/Cine/LS_Test", "LS_Test" );
    p.End( o );
}

static void
WriteDataLayerProperties( CTestPackageWriter&, CTestPropertyWriter& p, CTestByteWriter& body, CImports& imports )
{
    CTestPropertyWriter::SOpen a = p.Begin( "DataLayerAssets", T( "ArrayProperty", T( "ObjectProperty" ) ) );
    body.I32( 1 );
    body.I32( imports.Object( "DataLayerAsset", "/Game/DL/DL_Interior", "DL_Interior" ) );
    p.End( a );
}

/** A mono 16 bit PCM WAV file of 64 samples */
static void
MakeTinyWav( GUCEF::vector< UInt8 >& bytes )
{
    bytes.clear();
    const UInt32 samples = 64;
    const UInt32 dataSize = samples * 2;
    const UInt32 rate = 8000;
    #define PUT32( v ) bytes.push_back( (UInt8) ( (v) & 0xFF ) ); bytes.push_back( (UInt8) ( ( (v) >> 8 ) & 0xFF ) ); bytes.push_back( (UInt8) ( ( (v) >> 16 ) & 0xFF ) ); bytes.push_back( (UInt8) ( ( (v) >> 24 ) & 0xFF ) )
    #define PUT16( v ) bytes.push_back( (UInt8) ( (v) & 0xFF ) ); bytes.push_back( (UInt8) ( ( (v) >> 8 ) & 0xFF ) )
    bytes.push_back( 'R' ); bytes.push_back( 'I' ); bytes.push_back( 'F' ); bytes.push_back( 'F' );
    PUT32( 36 + dataSize );
    bytes.push_back( 'W' ); bytes.push_back( 'A' ); bytes.push_back( 'V' ); bytes.push_back( 'E' );
    bytes.push_back( 'f' ); bytes.push_back( 'm' ); bytes.push_back( 't' ); bytes.push_back( ' ' );
    PUT32( 16 ); PUT16( 1 ); PUT16( 1 ); PUT32( rate ); PUT32( rate * 2 ); PUT16( 2 ); PUT16( 16 );
    bytes.push_back( 'd' ); bytes.push_back( 'a' ); bytes.push_back( 't' ); bytes.push_back( 'a' );
    PUT32( dataSize );
    for ( UInt32 i=0; i<samples; ++i )
    {
        const Int32 value = (Int32) ( i % 32 ) * 400 - 6000;
        PUT16( (UInt16) (Int16) value );
    }
    #undef PUT32
    #undef PUT16
}

/** A SoundWave with its imported WAV file as editor bulk data (UE 5.5 form) */
static void
BuildSoundWavePackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1018 );
    writer.packageName = "/Game/Audio/SW_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 waveClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SoundWave" );
    GUCEF::vector< UInt8 > wav;
    MakeTinyWav( wav );
    const UInt32 payload = writer.AddPayload( wav, true );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    p.None();
    const Int64 scriptEnd = (Int64) body.Size();
    body.Bool32( false );
    body.Bool32( false );
    writer.WriteEditorBulkData( body, payload );
    body.Zero( 8 );
    writer.AddExport( waveClass, 0, "SW_Test", body, scriptEnd );
    writer.Build( bytes );
}

/** A Cascade particle system PS_Test with one emitter that has a required module and a spawn module without properties */
static void
BuildCascadePackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1012 );
    writer.packageName = "/Game/FX/PS_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 requiredClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleRequired" );
    const Int32 spawnClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleSpawn" );
    const Int32 levelClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleLODLevel" );
    const Int32 emitterClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleSpriteEmitter" );
    const Int32 systemClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleSystem" );
    #define BEGIN_BODY CTestByteWriter body; writer.BeginBody( body ); CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    { BEGIN_BODY p.None(); writer.AddExport( requiredClass, 0, "ParticleModuleRequired_0", body ); }
    { BEGIN_BODY p.None(); writer.AddExport( spawnClass, 0, "ParticleModuleSpawn_0", body ); }
    { BEGIN_BODY WriteInt( p, body, "Level", 0 ); WriteReference( p, body, "RequiredModule", 1 ); WriteReference( p, body, "SpawnModule", 2 ); p.None(); writer.AddExport( levelClass, 0, "ParticleLODLevel_0", body ); }
    {
        BEGIN_BODY
        CTestPropertyWriter::SOpen a = p.Begin( "LODLevels", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( 1 ); body.I32( 3 );
        p.End( a );
        p.None();
        writer.AddExport( emitterClass, 0, "ParticleSpriteEmitter_0", body );
    }
    {
        BEGIN_BODY
        CTestPropertyWriter::SOpen a = p.Begin( "Emitters", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( 1 ); body.I32( 4 );
        p.End( a );
        p.None();
        writer.AddExport( systemClass, 0, "PS_Test", body );
    }
    #undef BEGIN_BODY
    writer.Build( bytes );
}

static const char* const SoundFile = "levelconv/Content/Audio/SW_Test.uasset";
static const char* const CascadeFile = "levelconv/Content/FX/PS_Test.uasset";
static const char* const SkeletalFile = "levelconv/Content/Chars/SK_Test.uasset";

static void
CleanupKinds( void )
{
    Cleanup();
    DeleteWorkFile( SoundFile );
    DeleteWorkFile( CascadeFile );
    DeleteWorkFile( SkeletalFile );
}

static const CORE::CDataNode*
ChildOfNode( const CAssetScene& scene, const char* nodeName, const char* childName )
{
    const Int32 node = scene.FindNode( nodeName );
    if ( node < 0 )
        return GUCEF_NULL;
    return scene.nodes[ (size_t) node ].extras.FindChild( childName );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A world with an InstancedFoliageActor and a Landscape actor: exports 1 World, 2 PersistentLevel, 3 the foliage actor, 4 its root component,
 *  5 its foliage component (with the native data of an instanced mesh, which must not be read as a batch), 6 the foliage type of the level,
 *  7 the landscape actor, 8 a ProceduralFoliageVolume with its component 9.
 */
static void
BuildFoliageWorld( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1012 );
    InitWriter( writer, "/Game/Maps/Main" );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::FoliageCustomVersion(), 15 ) );
    CImports imports( writer );
    const Int32 meshObject = imports.Object( "StaticMesh", "/Game/Props/SM_Crate", "SM_Crate" );

    CTestByteWriter body;
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( imports.Class( "World" ), 0, "Main", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( imports.Class( "Level" ), 1, "PersistentLevel", body );

    // 3: the foliage actor with its native data: one info of 2 instances
    body = CTestByteWriter();
    writer.BeginBody( body );
    Int64 scriptEnd = 0;
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReference( p, body, "RootComponent", 4 );
        p.None();
        scriptEnd = (Int64) body.Size();
        body.Bool32( false );
        body.I32( 0 );
        body.I32( 2 );              // NextBaseId
        body.I32( 0 );              // no bases
        body.I32( 0 );              // no level map
        body.I32( 1 );              // one info
        body.I32( 6 );              // the foliage type of the level
        body.U8( 1 );
        body.I32( 5 );              // the component
        body.I32( 2 );
        for ( UInt32 i=0; i<2; ++i )
        {
            body.F64( 1000.0 * ( i + 1 ) ); body.F64( 0.0 ); body.F64( 10.0 );
            body.F64( 0.0 ); body.F64( 0.0 ); body.F64( 0.0 );
            body.F32( 1.0f ); body.F32( 1.0f ); body.F32( 1.0f );
            body.F64( 0.0 ); body.F64( 0.0 ); body.F64( 0.0 );
            body.Guid( CUnrealGuid( 0, 0, 0, 0 ) );
            body.U32( 0 );
            body.F32( 0.0f );
            body.I32( 1 );
        }
        body.Guid( CUnrealGuid( 5, 5, 5, 5 ) );
    }
    writer.AddExport( imports.Class( "InstancedFoliageActor" ), 2, "InstancedFoliageActor_0", body, scriptEnd );

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( imports.Class( "SceneComponent" ), 3, "RootComponent0", body );

    // 5: the foliage component, with instance data of its own that the foliage converter owns
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReference( p, body, "StaticMesh", meshObject );
        p.None();
    }
    scriptEnd = (Int64) body.Size();
    WriteInstanceTail( writer, body, 2 );
    writer.AddExport( imports.Class( "FoliageInstancedStaticMeshComponent" ), 3, "FoliageInstancedStaticMeshComponent_0", body, scriptEnd );

    // 6: the foliage type of the level
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteFloat( p, body, "Density", 2.0 );
        p.None();
    }
    writer.AddExport( imports.Class( "FoliageType_InstancedStaticMesh" ), 3, "FT_Level", body );

    // 7: a landscape actor without components
    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( imports.Class( "Landscape" ), 2, "Landscape_0", body );

    // 8, 9: a procedural foliage volume
    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); WriteReference( p, body, "RootComponent", 9 ); p.None(); }
    writer.AddExport( imports.Class( "ProceduralFoliageVolume" ), 2, "ProceduralFoliageVolume_0", body );
    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( imports.Class( "ProceduralFoliageComponent" ), 8, "ProceduralFoliageComponent_0", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealLevelConverterTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.LevelConverter" );

    GUCEF_TESTFW_TESTCASE( "LevelConverter: two actors of one mesh give two actor nodes with a component node that names the mesh package, no scene mesh and one mesh relation" )
    try
    {
        CUnrealObjectPathResolver resolver;
        ASSERT_TRUE( PublishMesh( resolver ) );
        GUCEF::vector< SActor > actors;
        actors.push_back( MeshActor( "SM_A", "Crate", 100, 0, 0 ) );
        actors.push_back( MeshActor( "SM_B", GUCEF_NULL, 0, 200, 0 ) );
        GUCEF::vector< UInt8 > bytes;
        BuildWorld( "/Game/Maps/Main", "Main", actors, GUCEF::vector< SStreaming >(), bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        Cleanup();
        ASSERT_TRUE( ok );

        ASSERT_TRUE( 0 == scene.meshes.size() && scene.coordinateSystem == CUnrealStaticMeshConverter::GetCoordinateSystem() );
        ASSERT_TRUE( "Main" == scene.nodes[ root ].name && -1 == scene.nodes[ root ].parent );
        const Int32 crate = scene.FindNode( "Crate" );
        const Int32 second = scene.FindNode( "SM_B" );
        ASSERT_TRUE( crate >= 0 && second >= 0 );
        ASSERT_TRUE( (Int32) root == scene.nodes[ (size_t) crate ].parent && (Int32) root == scene.nodes[ (size_t) second ].parent );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) crate ].transform.position.x, 100.0 ) && Near( scene.nodes[ (size_t) crate ].transform.position.y, 0.0 ) );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) second ].transform.position.x, 0.0 ) && Near( scene.nodes[ (size_t) second ].transform.position.y, 200.0 ) );
        ASSERT_TRUE( "SM_A" == scene.nodes[ (size_t) crate ].extras.GetAttributeValue( "unrealName" ).AsString() );

        const CORE::CString meshVfs = WorkVfsPath( MeshFile );
        ASSERT_TRUE( 2 == CountNodesNamed( scene, "SM_A_Comp" ) + CountNodesNamed( scene, "SM_B_Comp" ) );
        const Int32 component = scene.FindNode( "SM_A_Comp" );
        ASSERT_TRUE( component >= 0 && scene.nodes[ (size_t) component ].parent == crate && scene.nodes[ (size_t) component ].prefabInstance == meshVfs );
        const Int32 secondComponent = scene.FindNode( "SM_B_Comp" );
        ASSERT_TRUE( secondComponent >= 0 && scene.nodes[ (size_t) secondComponent ].prefabInstance == meshVfs );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) component ].transform.position.x, 0.0 ) );

        ASSERT_TRUE( 1 == CountReferences( scene, CAssetReference::KindUsesMesh, true ) && 0 == CountReferences( scene, CAssetReference::KindUsesMesh, false ) );
        ASSERT_TRUE( 1 == scene.prefabs.size() && root == scene.prefabs[ 0 ].rootNode && scene.prefabs[ 0 ].instances.empty() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Level Main: 2 actors: 2 static mesh components" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 distinct meshes referenced" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) && 0 == CountReportItems( report, REPORTITEM_WARNING, "" ) );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: OverrideMaterials [none, M_Red] on a two slot mesh gives the overrides of the prefab instance and one scene material for two actors" )
    try
    {
        CUnrealObjectPathResolver resolver;
        ASSERT_TRUE( PublishMesh( resolver ) );
        GUCEF::vector< SActor > actors;
        actors.push_back( MeshActor( "SM_A", GUCEF_NULL, 0, 0, 0 ) );
        actors.push_back( MeshActor( "SM_B", GUCEF_NULL, 50, 0, 0 ) );
        actors[ 0 ].overrideCount = 2;
        actors[ 1 ].overrideCount = 2;
        GUCEF::vector< UInt8 > bytes;
        BuildWorld( "/Game/Maps/Main", "Main", actors, GUCEF::vector< SStreaming >(), bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        Cleanup();
        ASSERT_TRUE( ok );

        // M_Red is not in the pack: one default material named after it, made once
        ASSERT_TRUE( 1 == scene.materials.size() && "M_Red" == scene.materials[ 0 ].name );
        ASSERT_TRUE( 1 == scene.prefabs.size() && 2 == scene.prefabs[ 0 ].instances.size() );
        for ( size_t i=0; i<2; ++i )
        {
            const CAssetPrefabInstance& instance = scene.prefabs[ 0 ].instances[ i ];
            CORE::CString::StringVector names;
            instance.overrides.GetValuesOfChildByName( "materials", names );
            ASSERT_TRUE( 2 == names.size() && names[ 0 ].IsNULLOrEmpty() && "M_Red" == names[ 1 ] );
            ASSERT_TRUE( instance.sourcePrefab == WorkVfsPath( MeshFile ) && scene.nodes[ instance.node ].prefabInstance == instance.sourcePrefab );
        }
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: a HISM component of 3 instances gives one batch on the component node with the mesh, the cull distance and the transforms" )
    try
    {
        CUnrealObjectPathResolver resolver;
        ASSERT_TRUE( PublishMesh( resolver ) );
        GUCEF::vector< SActor > actors;
        actors.push_back( MeshActor( "Rocks", GUCEF_NULL, 0, 0, 0 ) );
        actors[ 0 ].componentClass = "HierarchicalInstancedStaticMeshComponent";
        actors[ 0 ].instances = 3;
        actors[ 0 ].endCull = 5000;
        GUCEF::vector< UInt8 > bytes;
        BuildWorld( "/Game/Maps/Main", "Main", actors, GUCEF::vector< SStreaming >(), bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        Cleanup();
        ASSERT_TRUE( ok );

        ASSERT_TRUE( 1 == scene.instanceBatches.size() );
        const CAssetInstanceBatch& batch = scene.instanceBatches[ 0 ];
        const Int32 component = scene.FindNode( "Rocks_Comp" );
        ASSERT_TRUE( component >= 0 && batch.node == (UInt32) component && scene.IsInstanceBatchNode( (UInt32) component ) );
        ASSERT_TRUE( 3 == batch.GetInstanceCount() && batch.source == WorkVfsPath( MeshFile ) );
        ASSERT_TRUE( Near( batch.cullEnd, 5000.0 ) && Near( batch.cullStart, 0.0 ) && batch.castShadows );
        Float32 t[ 3 ], r[ 4 ], s[ 3 ];
        batch.GetInstance( 2, t, r, s );
        ASSERT_TRUE( Near( t[ 0 ], 20.0 ) && Near( r[ 3 ], 1.0 ) && Near( s[ 0 ], 1.0 ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "3 instances in 1 batches" ) );
        ASSERT_TRUE( scene.nodes[ (size_t) component ].prefabInstance.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: an always loaded sublevel is a node at the level transform; a level instance used twice reads its world once" )
    try
    {
        CUnrealObjectPathResolver resolver;
        ASSERT_TRUE( PublishMesh( resolver ) );
        GUCEF::vector< UInt8 > bytes;

        GUCEF::vector< SActor > subActors;
        subActors.push_back( MeshActor( "SM_Sub", GUCEF_NULL, 5, 0, 0 ) );
        BuildWorld( "/Game/Maps/Sub", "Sub", subActors, GUCEF::vector< SStreaming >(), bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Sub", SubFile, bytes ) );
        GUCEF::vector< SActor > instActors;
        instActors.push_back( MeshActor( "SM_Inst", GUCEF_NULL, 0, 7, 0 ) );
        BuildWorld( "/Game/Maps/Inst", "Inst", instActors, GUCEF::vector< SStreaming >(), bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Inst", InstFile, bytes ) );

        GUCEF::vector< SActor > actors;
        for ( UInt32 i=0; i<2; ++i )
        {
            SActor instance;
            instance.name = 0 == i ? "Inst_A" : "Inst_B";
            instance.actorClass = "LevelInstance";
            instance.componentClass = "SceneComponent";
            instance.location[ 0 ] = 1000.0 * ( i + 1 );
            instance.worldPackage = "/Game/Maps/Inst";
            instance.worldName = "Inst";
            actors.push_back( instance );
        }
        GUCEF::vector< SStreaming > streaming;
        SStreaming sub = { "/Game/Maps/Sub", "Sub", 50.0, "LevelStreamingAlwaysLoaded" };
        streaming.push_back( sub );
        BuildWorld( "/Game/Maps/Main", "Main", actors, streaming, bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        Cleanup();
        ASSERT_TRUE( ok );

        const Int32 subNode = scene.FindNode( "Sub" );
        ASSERT_TRUE( subNode >= 0 && scene.nodes[ (size_t) subNode ].parent == (Int32) root );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) subNode ].transform.position.z, 50.0 ) && Near( scene.nodes[ (size_t) subNode ].transform.position.x, 0.0 ) );
        ASSERT_TRUE( "alwaysLoaded" == scene.nodes[ (size_t) subNode ].extras.GetAttributeValue( "streaming" ).AsString() );
        const Int32 subActor = scene.FindNode( "SM_Sub" );
        ASSERT_TRUE( subActor >= 0 && scene.nodes[ (size_t) subActor ].parent == subNode && Near( scene.nodes[ (size_t) subActor ].transform.position.x, 5.0 ) );

        // two level instances: two subtrees of the same world
        ASSERT_TRUE( 2 == CountNodesNamed( scene, "Inst" ) && 2 == CountNodesNamed( scene, "SM_Inst" ) );
        const Int32 instA = scene.FindNode( "Inst_A" );
        const Int32 instB = scene.FindNode( "Inst_B" );
        ASSERT_TRUE( instA >= 0 && instB >= 0 && Near( scene.nodes[ (size_t) instA ].transform.position.x, 1000.0 ) && Near( scene.nodes[ (size_t) instB ].transform.position.x, 2000.0 ) );
        ASSERT_TRUE( 2 == scene.nodes[ (size_t) instA ].children.size() && 2 == scene.nodes[ (size_t) instB ].children.size() );
        const Int32 instWorld = scene.nodes[ (size_t) instA ].children[ 1 ];
        ASSERT_TRUE( "Inst" == scene.nodes[ (size_t) instWorld ].name && "levelInstance" == scene.nodes[ (size_t) instWorld ].extras.GetAttributeValue( "streaming" ).AsString() );

        // the world of the instances was read once
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Level Inst: " ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Level Sub: " ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Level Main: 2 actors: 0 static mesh components, 0 Blueprint actors; 0 instances in 0 batches; 3 sublevels/level instances" ) );
        ASSERT_TRUE( 2 == CountReferences( scene, CAssetReference::KindDependsOn, true ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) && 0 == CountReportItems( report, REPORTITEM_WARNING, "" ) );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: a world that instances itself is reported and not expanded" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< SActor > actors;
        SActor instance;
        instance.name = "Self";
        instance.actorClass = "LevelInstance";
        instance.componentClass = "SceneComponent";
        instance.worldPackage = "/Game/Maps/Main";
        instance.worldName = "Main";
        actors.push_back( instance );
        GUCEF::vector< SStreaming > streaming;
        SStreaming again = { "/Game/Maps/Main", "Main", 0.0, "LevelStreamingDynamic" };
        streaming.push_back( again );
        GUCEF::vector< UInt8 > bytes;
        BuildWorld( "/Game/Maps/Main", "Main", actors, streaming, bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        Cleanup();
        ASSERT_TRUE( ok );

        ASSERT_TRUE( 1 == CountNodesNamed( scene, "Main" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "2 sublevels or level instances name a world that contains them" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: the root of an actor that attaches to another actor hangs below the component node of that actor" )
    try
    {
        CUnrealObjectPathResolver resolver;
        ASSERT_TRUE( PublishMesh( resolver ) );
        GUCEF::vector< SActor > actors;
        actors.push_back( MeshActor( "SM_A", GUCEF_NULL, 100, 0, 0 ) );
        actors.push_back( MeshActor( "SM_B", GUCEF_NULL, 0, 10, 0 ) );
        actors[ 1 ].attachToActor = 0;
        GUCEF::vector< UInt8 > bytes;
        BuildWorld( "/Game/Maps/Main", "Main", actors, GUCEF::vector< SStreaming >(), bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        Cleanup();
        ASSERT_TRUE( ok );

        const Int32 a = scene.FindNode( "SM_A" );
        const Int32 aComponent = scene.FindNode( "SM_A_Comp" );
        const Int32 b = scene.FindNode( "SM_B" );
        ASSERT_TRUE( a >= 0 && aComponent >= 0 && b >= 0 );
        ASSERT_TRUE( scene.nodes[ (size_t) aComponent ].parent == a && scene.nodes[ (size_t) b ].parent == aComponent );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) b ].transform.position.y, 10.0 ) && Near( scene.nodes[ (size_t) b ].transform.position.x, 0.0 ) );
        const MATH::TFloat32Matrix4D world = scene.GetWorldMatrix( (UInt32) b );
        ASSERT_TRUE( Near( world.GetData()[ 12 ], 100.0 ) && Near( world.GetData()[ 13 ], 10.0 ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_INFO, "attach to a component that is not converted" ) );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: an actor that attaches to a socket of the static mesh of another actor is placed at the socket, a socket that the mesh does not have keeps the offset and is reported" )
    try
    {
        CUnrealObjectPathResolver resolver;
        ASSERT_TRUE( PublishMesh( resolver, true ) );
        GUCEF::vector< SActor > actors;
        actors.push_back( MeshActor( "SM_A", GUCEF_NULL, 100, 0, 0 ) );
        actors.push_back( MeshActor( "SM_B", GUCEF_NULL, 0, 20, 0 ) );
        actors.push_back( MeshActor( "SM_C", GUCEF_NULL, 0, 30, 0 ) );
        actors[ 1 ].attachToActor = 0;
        actors[ 1 ].attachSocket = "muzzle";
        actors[ 2 ].attachToActor = 0;
        actors[ 2 ].attachSocket = "missing";
        GUCEF::vector< UInt8 > bytes;
        BuildWorld( "/Game/Maps/Main", "Main", actors, GUCEF::vector< SStreaming >(), bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        Cleanup();
        ASSERT_TRUE( ok );

        const Int32 aComponent = scene.FindNode( "SM_A_Comp" );
        const Int32 b = scene.FindNode( "SM_B" );
        const Int32 c = scene.FindNode( "SM_C" );
        ASSERT_TRUE( aComponent >= 0 && b >= 0 && c >= 0 );
        ASSERT_TRUE( scene.nodes[ (size_t) b ].parent == aComponent && scene.nodes[ (size_t) c ].parent == aComponent );
        // the socket is at (10, 0, 5) cm of the mesh: the actor at (0, 20, 0) of the socket is at (10, 20, 5) of the component
        const CAssetNode& placed = scene.nodes[ (size_t) b ];
        ASSERT_TRUE( Near( placed.transform.position.x, 10.0 ) && Near( placed.transform.position.y, 20.0 ) && Near( placed.transform.position.z, 5.0 ) );
        const CAssetNode& kept = scene.nodes[ (size_t) c ];
        ASSERT_TRUE( Near( kept.transform.position.x, 0.0 ) && Near( kept.transform.position.y, 30.0 ) && Near( kept.transform.position.z, 0.0 ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 components attach to a socket and are placed at it" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "1 components attach to a socket that cannot be found" ) );
        ASSERT_TRUE( "muzzle" == scene.nodes[ (size_t) b ].extras.GetAttributeValue( "attachSocket" ).AsString() );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: a mesh that is not in the pack leaves the node, an unresolved relation and a warning, without an error" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< SActor > actors;
        actors.push_back( MeshActor( "SM_A", GUCEF_NULL, 1, 2, 3 ) );
        GUCEF::vector< UInt8 > bytes;
        BuildWorld( "/Game/Maps/Main", "Main", actors, GUCEF::vector< SStreaming >(), bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        Cleanup();
        ASSERT_TRUE( ok );

        const Int32 component = scene.FindNode( "SM_A_Comp" );
        ASSERT_TRUE( component >= 0 && scene.nodes[ (size_t) component ].prefabInstance.IsNULLOrEmpty() );
        ASSERT_TRUE( "/Game/Props/SM_Crate.SM_Crate" == scene.nodes[ (size_t) component ].extras.GetAttributeValue( "staticMesh" ).AsString() );
        ASSERT_TRUE( 0 == CountReferences( scene, CAssetReference::KindUsesMesh, true ) && 1 == CountReferences( scene, CAssetReference::KindUsesMesh, false ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "1 static mesh components refer to 1 meshes that are not in the pack" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: Blueprint actors, other component kinds and a world that cannot be read are reported per class" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< SActor > actors;
        SActor lamp;
        lamp.name = "Lamp";
        lamp.actorClass = "ArrowActor";
        lamp.componentClass = "ArrowComponent";
        actors.push_back( lamp );
        lamp.name = "Lamp2";
        actors.push_back( lamp );
        SActor foliage;
        foliage.name = "Foliage";
        foliage.actorClass = "LandscapeGizmoActiveActor";
        foliage.componentClass = "SceneComponent";
        actors.push_back( foliage );
        SActor missing;
        missing.name = "Missing";
        missing.actorClass = "LevelInstance";
        missing.componentClass = "SceneComponent";
        missing.worldPackage = "/Game/Maps/Nowhere";
        missing.worldName = "Nowhere";
        actors.push_back( missing );
        GUCEF::vector< UInt8 > bytes;
        BuildWorld( "/Game/Maps/Main", "Main", actors, GUCEF::vector< SStreaming >(), bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        Cleanup();
        ASSERT_TRUE( ok );

        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "Class ArrowComponent: 2 components not converted" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "Class LandscapeGizmoActiveActor: 1 actors not converted" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "The world /Game/Maps/Nowhere.Nowhere is used 1 times and cannot be read" ) );
        ASSERT_TRUE( 1 == CountReferences( scene, CAssetReference::KindDependsOn, false ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( scene.FindNode( "Lamp" ) >= 0 && scene.FindNode( "Foliage" ) < 0 );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: light components give lights on child nodes, a light that does not affect the world is counted, environment components fill the environment and a second fog is noted" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< SGenActor > actors;
        SGenActor lamp( "Lamp", "PointLight" );
        lamp.components.push_back( SGenComponent( "PointLightComponent", "Lamp_Light", GUCEF_NULL ) );
        actors.push_back( lamp );
        SGenActor dark( "Dark", "PointLight" );
        dark.components.push_back( SGenComponent( "PointLightComponent", "Dark_Light", WriteAffectsWorldFalse ) );
        actors.push_back( dark );
        SGenActor fog( "Fog", "ExponentialHeightFog" );
        fog.components.push_back( SGenComponent( "ExponentialHeightFogComponent", "Fog_Comp", WriteFogDensity ) );
        actors.push_back( fog );
        SGenActor fog2( "Fog2", "ExponentialHeightFog" );
        fog2.components.push_back( SGenComponent( "ExponentialHeightFogComponent", "Fog2_Comp", WriteFogDensity ) );
        actors.push_back( fog2 );
        GUCEF::vector< UInt8 > bytes;
        BuildGeneric( "/Game/Maps/Main", "Main", actors, bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        CleanupKinds();
        ASSERT_TRUE( ok );

        ASSERT_TRUE( 1 == scene.lights.size() );
        ASSERT_TRUE( Near( 8.0, scene.lights[ 0 ].intensity ) );
        const Int32 lightNode = scene.FindNode( "Lamp_Light.light" );
        ASSERT_TRUE( lightNode >= 0 && scene.nodes[ (size_t) lightNode ].light == 0 );
        ASSERT_TRUE( scene.nodes[ (size_t) lightNode ].parent == scene.FindNode( "Lamp_Light" ) );
        ASSERT_TRUE( scene.FindNode( "Dark_Light.light" ) < 0 );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 lights do not affect the world" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Level Main: 4 actors" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 lights, 2 environment components" ) );
        ASSERT_TRUE( CAssetEnvironment::FOGMODE_EXP == scene.environment.fogMode );
        ASSERT_TRUE( Near( 0.0013863, scene.environment.fogDensity ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "second exponential height fog left out" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_SKIPPED, "PointLightComponent" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        CleanupKinds();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: a Cascade system used by two actors is converted once into the templates and placed twice" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< UInt8 > fxBytes;
        BuildCascadePackage( fxBytes );
        ASSERT_TRUE( Publish( resolver, "/Game/FX/PS_Test", CascadeFile, fxBytes ) );
        GUCEF::vector< SGenActor > actors;
        for ( UInt32 a=0; a<2; ++a )
        {
            SGenActor emitter( 0 == a ? "FxA" : "FxB", "Emitter" );
            emitter.components.push_back( SGenComponent( "ParticleSystemComponent", 0 == a ? "FxA_Comp" : "FxB_Comp", WriteParticleTemplate ) );
            actors.push_back( emitter );
        }
        SGenActor missing( "FxC", "Emitter" );
        missing.components.push_back( SGenComponent( "NiagaraComponent", "FxC_Comp", GUCEF_NULL ) );
        actors.push_back( missing );
        GUCEF::vector< UInt8 > bytes;
        BuildGeneric( "/Game/Maps/Main", "Main", actors, bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        CleanupKinds();
        ASSERT_TRUE( ok );

        ASSERT_TRUE( 1 == scene.particleSystems.size() );
        UInt32 usingNodes = 0;
        for ( size_t n=0; n<scene.nodes.size(); ++n )
            if ( scene.nodes[ n ].particleSystem >= 0 )
                ++usingNodes;
        ASSERT_TRUE( 3 == usingNodes );                 // the template and the two copies
        const Int32 templates = scene.FindNode( "templates" );
        ASSERT_TRUE( templates >= 0 && 1 == scene.nodes[ (size_t) templates ].children.size() );
        ASSERT_TRUE( 1 == CountReferences( scene, CAssetReference::KindDependsOn, true ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "2 particle systems" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "Class NiagaraComponent: 1 components not converted: the component names no particle system" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        CleanupKinds();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: an ambient sound gives one sound emitter on the component node with the audio effect of its sound" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< UInt8 > soundBytes;
        BuildSoundWavePackage( soundBytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Audio/SW_Test", SoundFile, soundBytes ) );
        GUCEF::vector< SGenActor > actors;
        SGenActor ambient( "Ambient", "AmbientSound" );
        ambient.components.push_back( SGenComponent( "AudioComponent", "Ambient_Audio", WriteAmbientSound ) );
        actors.push_back( ambient );
        GUCEF::vector< UInt8 > bytes;
        BuildGeneric( "/Game/Maps/Main", "Main", actors, bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = ConvertWithFolder( resolver, scene, report, root, WorkVfsPath( "levelconv/audio" ) );
        CleanupKinds();
        ASSERT_TRUE( ok );

        ASSERT_TRUE( 1 == scene.audioEffects.size() && 1 == scene.soundEmitters.size() );
        ASSERT_TRUE( scene.soundEmitters[ 0 ].node == scene.FindNode( "Ambient_Audio" ) );
        ASSERT_TRUE( 0 == scene.soundEmitters[ 0 ].audioEffect );
        ASSERT_TRUE( Near( 0.5, scene.soundEmitters[ 0 ].volume ) && Near( 2.0, scene.soundEmitters[ 0 ].pitch ) );
        ASSERT_TRUE( ASSETCONVERTER::SOUNDEMITTERTRIGGER_START == scene.soundEmitters[ 0 ].trigger );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 sound emitters" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        CleanupKinds();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: decals, cameras, texts, reflection captures, level sequences and data layers are data of their nodes, a spline mesh is reported" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< SGenActor > actors;
        SGenActor decal( "Decal", "DecalActor" );
        decal.components.push_back( SGenComponent( "DecalComponent", "Decal_Comp", WriteDecalProperties ) );
        decal.write = WriteDataLayerProperties;
        actors.push_back( decal );
        SGenActor camera( "Camera", "CineCameraActor" );
        camera.components.push_back( SGenComponent( "CineCameraComponent", "Camera_Comp", WriteCineProperties ) );
        actors.push_back( camera );
        SGenActor text( "Text", "TextRenderActor" );
        text.components.push_back( SGenComponent( "TextRenderComponent", "Text_Comp", WriteTextProperties ) );
        actors.push_back( text );
        SGenActor capture( "Capture", "SphereReflectionCapture" );
        capture.components.push_back( SGenComponent( "SphereReflectionCaptureComponent", "Capture_Comp", GUCEF_NULL ) );
        actors.push_back( capture );
        SGenActor sequence( "Sequence", "LevelSequenceActor" );
        sequence.write = WriteLevelSequenceProperties;
        actors.push_back( sequence );
        SGenActor splines( "Splines", "Pipe" );
        splines.components.push_back( SGenComponent( "SplineMeshComponent", "Splines_A", WriteSplineMeshProperties ) );
        splines.components.push_back( SGenComponent( "SplineMeshComponent", "Splines_B", WriteSplineMeshProperties ) );
        actors.push_back( splines );
        GUCEF::vector< UInt8 > bytes;
        BuildGeneric( "/Game/Maps/Main", "Main", actors, bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        CleanupKinds();
        ASSERT_TRUE( ok );

        const Int32 decalNode = scene.FindNode( "Decal_Comp" );
        ASSERT_TRUE( decalNode >= 0 );
        ASSERT_TRUE( scene.nodes[ (size_t) decalNode ].extras.GetAttributeValue( "decalMaterial" ).AsString().HasSubstr( "M_Decal" ) >= 0 );
        // the decal is a child node that carries the projected decal: the full size in cm from the half extents, the sort order kept
        const Int32 decalChild = scene.FindNode( "Decal_Comp.decal" );
        ASSERT_TRUE( decalChild >= 0 && scene.nodes[ (size_t) decalChild ].parent == decalNode );
        ASSERT_TRUE( scene.nodes[ (size_t) decalChild ].decal >= 0 && scene.decals.size() == 1 );
        const CAssetDecal& projected = scene.decals[ (size_t) scene.nodes[ (size_t) decalChild ].decal ];
        ASSERT_TRUE( Near( 512.0, projected.size[ 0 ] ) && Near( 512.0, projected.size[ 1 ] ) && Near( 256.0, projected.size[ 2 ] ) );
        ASSERT_TRUE( 3 == projected.sortOrder );
        ASSERT_TRUE( 1 == CountReferences( scene, CAssetReference::KindUsesMaterial, false ) );
        ASSERT_TRUE( scene.nodes[ (size_t) scene.FindNode( "Decal" ) ].extras.GetAttributeValue( "dataLayers" ).AsString().HasSubstr( "DL_Interior" ) >= 0 );

        const CORE::CDataNode* cine = ChildOfNode( scene, "Camera_Comp", "camera" );
        ASSERT_TRUE( GUCEF_NULL != cine );
        ASSERT_TRUE( Near( 50.0, cine->GetAttributeValue( "focalLength" ).AsFloat64() ) && Near( 90.0, cine->GetAttributeValue( "fieldOfView" ).AsFloat64() ) );
        const CORE::CDataNode* label = ChildOfNode( scene, "Text_Comp", "text" );
        ASSERT_TRUE( GUCEF_NULL != label && Near( 40.0, label->GetAttributeValue( "worldSize" ).AsFloat64() ) );
        const CORE::CDataNode* reflection = ChildOfNode( scene, "Capture_Comp", "reflectionCapture" );
        ASSERT_TRUE( GUCEF_NULL != reflection && Near( 3000.0, reflection->GetAttributeValue( "influenceRadius" ).AsFloat64() ) );
        const Int32 sequenceNode = scene.FindNode( "Sequence" );
        ASSERT_TRUE( sequenceNode >= 0 && scene.nodes[ (size_t) sequenceNode ].extras.GetAttributeValue( "levelSequence" ).AsString().HasSubstr( "LS_Test" ) >= 0 );
        ASSERT_TRUE( 1 == CountReferences( scene, CAssetReference::KindDependsOn, false ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "Class SplineMeshComponent: 2 components not converted" ) );
        ASSERT_TRUE( scene.FindNode( "Splines_A" ) >= 0 && scene.nodes[ (size_t) scene.FindNode( "Splines_A" ) ].prefabInstance.IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "5 other actors and components" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        CleanupKinds();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: a blocking volume with a cube builder gets a box collider of the half sizes, other volumes are kept as nodes" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< SGenActor > actors;
        SGenActor blocking( "Blocker", "BlockingVolume" );
        blocking.components.push_back( SGenComponent( "BrushComponent", "Blocker_Brush", GUCEF_NULL ) );
        blocking.hasBuilder = true;
        blocking.builder[ 0 ] = 400.0; blocking.builder[ 1 ] = 200.0; blocking.builder[ 2 ] = 100.0;
        actors.push_back( blocking );
        SGenActor trigger( "Trigger", "TriggerVolume" );
        trigger.components.push_back( SGenComponent( "BrushComponent", "Trigger_Brush", GUCEF_NULL ) );
        actors.push_back( trigger );
        GUCEF::vector< UInt8 > bytes;
        BuildGeneric( "/Game/Maps/Main", "Main", actors, bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        CleanupKinds();
        ASSERT_TRUE( ok );

        const Int32 node = scene.FindNode( "Blocker" );
        ASSERT_TRUE( node >= 0 && 1 == scene.nodes[ (size_t) node ].colliders.size() );
        const CAssetCollider& collider = scene.nodes[ (size_t) node ].colliders[ 0 ];
        ASSERT_TRUE( COLLIDERSHAPE_BOX == collider.shape );
        ASSERT_TRUE( Near( 200.0, collider.halfExtents[ 0 ] ) && Near( 100.0, collider.halfExtents[ 1 ] ) && Near( 50.0, collider.halfExtents[ 2 ] ) );
        ASSERT_TRUE( scene.nodes[ (size_t) scene.FindNode( "Trigger" ) ].colliders.empty() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Class TriggerVolume: 1 volumes" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "1 blocking volumes are boxes" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_SKIPPED, "BrushComponent" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        CleanupKinds();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: a post process volume with a cube builder becomes a look volume of the size of its brush, the decal and the level are counted" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< SGenActor > actors;
        SGenActor look( "Look", "PostProcessVolume" );
        look.components.push_back( SGenComponent( "BrushComponent", "Look_Brush", GUCEF_NULL ) );
        look.hasBuilder = true;
        look.builder[ 0 ] = 400.0; look.builder[ 1 ] = 200.0; look.builder[ 2 ] = 100.0;
        actors.push_back( look );
        SGenActor decal( "Decal", "DecalActor" );
        decal.components.push_back( SGenComponent( "DecalComponent", "Decal_Comp", WriteDecalProperties ) );
        actors.push_back( decal );
        GUCEF::vector< UInt8 > bytes;
        BuildGeneric( "/Game/Maps/Main", "Main", actors, bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        CleanupKinds();
        ASSERT_TRUE( ok );

        ASSERT_TRUE( 1 == scene.lookVolumes.size() );
        const Int32 node = scene.FindNode( "Look" );
        ASSERT_TRUE( node >= 0 && scene.lookVolumes[ 0 ].node == node );
        ASSERT_TRUE( Near( 400.0, scene.lookVolumes[ 0 ].extents[ 0 ] ) && Near( 200.0, scene.lookVolumes[ 0 ].extents[ 1 ] ) && Near( 100.0, scene.lookVolumes[ 0 ].extents[ 2 ] ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 post process volumes are converted into look volumes" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 decals are converted into projected decals" ) );
        ASSERT_TRUE( "physical" == scene.environment.lightingUnits );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        CleanupKinds();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: a skeletal mesh component is converted per actor with its own skin, the animation is kept as extras and a relation" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< UInt8 > meshBytes;
        BuildSyntheticSkeletalMeshPackage( meshBytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Chars/SK_Test", SkeletalFile, meshBytes ) );
        GUCEF::vector< SGenActor > actors;
        for ( UInt32 a=0; a<2; ++a )
        {
            SGenActor character( 0 == a ? "CharA" : "CharB", "SkeletalMeshActor" );
            character.components.push_back( SGenComponent( "SkeletalMeshComponent", 0 == a ? "CharA_Mesh" : "CharB_Mesh", WriteSkeletalProperties ) );
            actors.push_back( character );
        }
        GUCEF::vector< UInt8 > bytes;
        BuildGeneric( "/Game/Maps/Main", "Main", actors, bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = Convert( resolver, scene, report, root );
        CleanupKinds();
        ASSERT_TRUE( ok );

        ASSERT_TRUE( 2 == scene.skins.size() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "2 skeletal meshes" ) );
        const Int32 holder = scene.FindNode( "CharA_Mesh" );
        ASSERT_TRUE( holder >= 0 && !scene.nodes[ (size_t) holder ].children.empty() );
        ASSERT_TRUE( scene.nodes[ (size_t) holder ].extras.GetAttributeValue( "animation" ).AsString().HasSubstr( "A_Walk" ) >= 0 );
        ASSERT_TRUE( 1 == CountReferences( scene, CAssetReference::KindUsesAnimation, false ) );
        ASSERT_TRUE( 1 == CountReferences( scene, CAssetReference::KindUsesMesh, true ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        CleanupKinds();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneAssetCache: the slots of a mesh are read once, a material is converted once per path, Place clones a subtree" )
    try
    {
        CUnrealObjectPathResolver resolver;
        ASSERT_TRUE( PublishMesh( resolver ) );
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "cache" );
        CUnrealSceneAssetCache cache( resolver, GUCEF_NULL, CORE::CString::Empty, scene, report );

        CORE::CString::StringVector slotNames;
        CORE::CString::StringVector defaults;
        const bool slots = cache.GetMeshSlots( "/Game/Props/SM_Crate.SM_Crate", slotNames, defaults );
        const bool missing = cache.GetMeshSlots( "/Game/Props/SM_Nothing.SM_Nothing", slotNames, defaults );
        CORE::CString::StringVector again;
        CORE::CString::StringVector againDefaults;
        const bool slotsAgain = cache.GetMeshSlots( "/Game/Props/SM_Crate.SM_Crate", again, againDefaults );
        ASSERT_TRUE( slots && !missing && slotsAgain && slotNames.empty() );
        ASSERT_TRUE( 2 == again.size() && "body" == again[ 0 ] && "head" == again[ 1 ] );
        ASSERT_TRUE( 2 == againDefaults.size() && againDefaults[ 0 ].HasSubstr( "M_Base" ) >= 0 && againDefaults[ 1 ].IsNULLOrEmpty() );

        const Int32 first = cache.GetMaterial( "/Game/Materials/M_Red.M_Red" );
        const Int32 second = cache.GetMaterial( "/Game/Materials/M_Red.M_Red" );
        const Int32 other = cache.GetMaterial( "/Game/Materials/M_Blue.M_Blue" );
        ASSERT_TRUE( 0 == first && first == second && 1 == other && 2 == scene.materials.size() );
        ASSERT_TRUE( -1 == cache.GetMaterial( CORE::CString::Empty ) );
        ASSERT_TRUE( -1 == cache.GetParticleTemplate( "/Game/FX/NS_Fire.NS_Fire", false ) && -1 == cache.GetBlueprintTemplate( "/Game/BP/BP_A.BP_A_C" ) );

        const UInt32 templates = cache.GetTemplatesRoot();
        ASSERT_TRUE( templates == cache.GetTemplatesRoot() && "true" == scene.nodes[ templates ].extras.GetAttributeValue( "gucefTemplates" ).AsString().Lowercase() );
        const UInt32 original = scene.AddNode( "Original", (Int32) templates );
        scene.AddNode( "Child", (Int32) original );
        const UInt32 holder = scene.AddNode( "Holder" );
        UInt32 clone = 0;
        ASSERT_TRUE( cache.Place( original, holder, clone ) );
        ASSERT_TRUE( scene.nodes[ clone ].parent == (Int32) holder && 1 == scene.nodes[ clone ].children.size() && "Original" == scene.nodes[ clone ].name );
        ASSERT_FALSE( cache.Place( 9999, holder, clone ) );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Dispatch: a World export of an empty level is imported as a level node without errors and without the not implemented item" )
    try
    {
        struct SCase { Int32 legacy; Int32 ue4; Int32 ue5; const char* file; };
        const SCase cases[] =
        {
            { -8, 522, 1008, "Content/World_Ue5.uasset" },
            { -7, 517, 0, "Content/World_Ue4.uasset" }
        };
        for ( UInt32 c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildWorldPackage( cases[ c ].legacy, cases[ c ].ue4, cases[ c ].ue5, bytes );
            ASSERT_TRUE( WriteWorkFile( CORE::CString( "levels/" ) + cases[ c ].file, bytes ) );
            CConversionReport report;
            const TAssetStatus status = ImportWorldPackage( cases[ c ].file, report );
            const UInt32 notImplemented = CountReportItems( report, REPORTITEM_SKIPPED, "not implemented yet" );
            const UInt32 errors = CountReportItems( report, REPORTITEM_ERROR, "" );
            const UInt32 levels = CountReportItems( report, REPORTITEM_INFO, "Level Main: 0 actors" );
            ASSERT_TRUE( ( ASSETSTATUS_CONVERTED == status || ASSETSTATUS_APPROXIMATED == status ) && 0 == notImplemented && 0 == errors && 1 == levels );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelConverter: a foliage actor gives batches through the foliage converter and its components are not read as instanced meshes, a landscape actor goes to the landscape converter once" )
    try
    {
        CUnrealObjectPathResolver resolver;
        ASSERT_TRUE( PublishMesh( resolver ) );
        GUCEF::vector< UInt8 > bytes;
        BuildFoliageWorld( bytes );
        ASSERT_TRUE( Publish( resolver, "/Game/Maps/Main", MapFile, bytes ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        const bool ok = ConvertWithFolder( resolver, scene, report, root, WorkVfsPath( "levelconv_terrain" ) );
        Cleanup();
        ASSERT_TRUE( ok );

        // the foliage converter: one batch of the two instances of the actor, the foliage component made no batch of its own
        ASSERT_TRUE( 1 == scene.instanceBatches.size() && 2 == scene.instanceBatches[ 0 ].GetInstanceCount() );
        ASSERT_TRUE( "FT_Level" == scene.instanceBatches[ 0 ].name && 1 == scene.foliageTypes.size() && 0 == scene.instanceBatches[ 0 ].foliageType );
        ASSERT_TRUE( scene.instanceBatches[ 0 ].source.HasSubstr( "SM_Crate" ) >= 0 && scene.instanceBatches[ 0 ].source != "/Game/Props/SM_Crate.SM_Crate" );
        ASSERT_TRUE( "Foliage/FT_Level" == scene.nodes[ scene.instanceBatches[ 0 ].node ].name );
        ASSERT_TRUE( (Int32) root == scene.nodes[ scene.instanceBatches[ 0 ].node ].parent );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Class InstancedFoliageActor: 1 foliage types, 2 instances" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 foliage actors are converted by the foliage converter into 1 instance batches" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "2 instances in 1 batches" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_SKIPPED, "InstancedFoliageActor" ) && 0 == CountReportItems( report, REPORTITEM_SKIPPED, "Class FoliageInstancedStaticMeshComponent" ) );

        // the landscape converter was called once: the actor has no components, which its reader reports
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_ERROR, "the landscape has no component that could be read" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 landscape actors are converted by the landscape converter" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_SKIPPED, "Class Landscape" ) && scene.terrains.empty() );

        // the procedural foliage volume is counted, not converted
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 procedural foliage volumes and 1 procedural foliage components" ) );
    }
    catch ( ... )
    {
        Cleanup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Level data: a new CUnrealLevel is empty with identity streaming transforms, Clear restores that" )
    try
    {
        CUnrealLevel level;
        ASSERT_TRUE( level.actors.empty() && level.components.empty() && level.streamingLevels.empty() && !level.usesExternalActors && !level.partitioned );
        CUnrealLevel::SStreamingLevel streaming;
        ASSERT_TRUE( 1.0 == streaming.rotation[ 3 ] && 1.0 == streaming.scale[ 2 ] && 0.0 == streaming.translation[ 1 ] );
        CUnrealLevel::SActor actor;
        ASSERT_TRUE( -1 == actor.rootComponent && -1 == actor.attachParentActor && !actor.editorOnly );
        level.name = "Main";
        level.actors.push_back( actor );
        level.Clear();
        ASSERT_TRUE( level.name.IsNULLOrEmpty() && level.actors.empty() );
        CUnrealLevelReader reader;
        ASSERT_TRUE( reader.GetPackages().empty() && reader.GetError().IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
