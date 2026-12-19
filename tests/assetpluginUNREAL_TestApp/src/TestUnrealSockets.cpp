/*
 *  assetpluginUNREAL_TestApp: Tests of the socket reader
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
#include "assetpluginUNREAL_CUnrealSocketReader.h"
#include "assetpluginUNREAL_CUnrealBlueprint.h"
#include "assetpluginUNREAL_CUnrealBlueprintConverter.h"
#include "assetpluginUNREAL_CUnrealTransformMath.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealSockets.h"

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

static CTestType T( const char* name ) { return CTestType( name ); }
static CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

static const char* const SkeletonPackageName = "/Game/Sock/SK_Test";

static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) < 1e-3;
}

/*-------------------------------------------------------------------------*/

/** A socket as the test packages store it; a NULL bone ends the list */
struct STestSocket
{
    const char* name;
    const char* bone;
    double location[ 3 ];
    double rotator[ 3 ];        /**< pitch, yaw, roll; all NaN-free, written only when 'rotated' */
    bool rotated;
    bool scaled;
    double scale[ 3 ];
};

static void
WriteMember( CTestPropertyWriter& p, CTestByteWriter& b, bool wide, const char* member, const char* structName, const double* values )
{
    CTestPropertyWriter::SOpen o = p.Begin( member, StructType( structName ), false, 0, p.IsNewLayout() );
    for ( UInt32 c=0; c<3; ++c )
    {
        if ( wide ) b.F64( values[ c ] );
        else b.F32( (Float32) values[ c ] );
    }
    p.End( o );
}

/**
 *  The package of an owner (a skeleton, a skeletal mesh or a static mesh) with its socket sub objects (SkeletalMeshSocket, or
 *  StaticMeshSocket without a bone). The owner is export 0, its sockets are the exports 1 to n. A mesh owner names the skeleton
 *  package it uses.
 */
static void
BuildOwnerPackage( Int32 ue4, Int32 ue5, const char* packageName, const char* ownerClass, const char* ownerName, bool usesSkeleton, const STestSocket* sockets, UInt32 count, GUCEF::vector< UInt8 >& bytes, const char* socketClassName = "SkeletalMeshSocket", bool writeBone = true )
{
    CTestPackageWriter writer( -8, ue4, ue5 );
    writer.packageName = packageName;
    const bool wide = writer.ue5 >= UE5_LARGE_WORLD_COORDINATES;
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 ownerClassIndex = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, ownerClass );
    const Int32 socketClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, socketClassName );
    Int32 skeletonObject = 0;
    if ( usesSkeleton )
    {
        const Int32 skeletonPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, SkeletonPackageName );
        skeletonObject = writer.AddImport( "/Script/Engine", "Skeleton", skeletonPackage, "SK_Test" );
    }

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    if ( usesSkeleton )
    {
        CTestPropertyWriter::SOpen o = p.Begin( "Skeleton", T( "ObjectProperty" ) );
        body.I32( skeletonObject );
        p.End( o );
    }
    if ( count > 0 )
    {
        CTestPropertyWriter::SOpen o = p.Begin( "Sockets", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( (Int32) count );
        for ( UInt32 s=0; s<count; ++s )
            body.I32( (Int32) s + 2 );
        p.End( o );
    }
    p.None();
    body.Bool32( false );
    writer.AddExport( ownerClassIndex, 0, ownerName, body );

    for ( UInt32 s=0; s<count; ++s )
    {
        CTestByteWriter socketBody;
        writer.BeginBody( socketBody );
        CTestPropertyWriter q( socketBody, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = q.Begin( "SocketName", T( "NameProperty" ) );
        writer.names.WriteName( socketBody, sockets[ s ].name );
        q.End( o );
        if ( writeBone )
        {
            o = q.Begin( "BoneName", T( "NameProperty" ) );
            writer.names.WriteName( socketBody, sockets[ s ].bone );
            q.End( o );
        }
        WriteMember( q, socketBody, wide, "RelativeLocation", "Vector", sockets[ s ].location );
        if ( sockets[ s ].rotated )
            WriteMember( q, socketBody, wide, "RelativeRotation", "Rotator", sockets[ s ].rotator );
        if ( sockets[ s ].scaled )
            WriteMember( q, socketBody, wide, "RelativeScale", "Vector", sockets[ s ].scale );
        q.None();
        socketBody.Bool32( false );
        writer.AddExport( socketClass, 1, sockets[ s ].name, socketBody );
    }
    writer.Build( bytes );
}

/** A scene with the node 'mesh' holding the bones root, hand_r and head, as the skeletal mesh converter lays them out */
static UInt32
BuildScene( CAssetScene& scene, bool withHead )
{
    const UInt32 mesh = scene.AddNode( "SK_Mesh" );
    const UInt32 root = scene.AddNode( "root", (Int32) mesh );
    scene.AddNode( "hand_r", (Int32) root );
    if ( withHead )
        scene.AddNode( "head", (Int32) root );
    return mesh;
}

static Int32
FindSocket( const CAssetScene& scene, const char* name )
{
    for ( size_t s=0; s<scene.sockets.size(); ++s )
        if ( scene.sockets[ s ].name == name )
            return (Int32) s;
    return -1;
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

/** The sockets of the skeleton: weapon_r on hand_r, yaw 90 */
static const STestSocket SkeletonSockets[ 1 ] =
{
    { "weapon_r", "hand_r", { 10.0, 0.0, 0.0 }, { 0.0, 90.0, 0.0 }, true, false, { 1.0, 1.0, 1.0 } }
};

/** The sockets of the mesh: weapon_r moved to 12, and fx_head on the head */
static const STestSocket MeshSockets[ 2 ] =
{
    { "weapon_r", "hand_r", { 12.0, 0.0, 0.0 }, { 0.0, 0.0, 0.0 }, false, false, { 1.0, 1.0, 1.0 } },
    { "fx_head", "head", { 0.0, 0.0, 5.0 }, { 90.0, 0.0, 0.0 }, true, true, { 2.0, 2.0, 2.0 } }
};

/** Writes the skeleton package, adds a mesh package to the scene's sockets and returns whether that worked */
static bool
AddMeshSockets( Int32 ue4, Int32 ue5, bool withSkeleton, const STestSocket* meshSockets, UInt32 meshSocketCount, bool withHead, CAssetScene& scene, CConversionReport& report, UInt32& added )
{
    GUCEF::vector< UInt8 > skeleton;
    BuildOwnerPackage( ue4, ue5, SkeletonPackageName, "Skeleton", "SK_Test", false, SkeletonSockets, 1, skeleton );
    if ( !WriteWorkFile( "sock/SK_Test.uasset", skeleton ) )
        return false;
    CUnrealObjectPathResolver resolver;
    if ( withSkeleton )
        resolver.AddPackage( SkeletonPackageName, WorkVfsPath( "sock/SK_Test.uasset" ) );
    GUCEF::vector< UInt8 > mesh;
    BuildOwnerPackage( ue4, ue5, "/Game/Sock/SKM_Test", "SkeletalMesh", "SKM_Test", true, meshSockets, meshSocketCount, mesh );
    CUnrealPackage package;
    if ( !package.OpenMemory( &mesh[ 0 ], (UInt32) mesh.size(), "mesh" ) )
        return false;
    const UInt32 root = BuildScene( scene, withHead );
    // the Skeleton object is the import of the mesh package that names the skeleton package
    CUnrealPackageIndex skeletonAsset;
    for ( size_t i=0; i<package.GetImports().size(); ++i )
        if ( package.GetImportPath( (UInt32) i ) == "/Game/Sock/SK_Test.SK_Test" )
            skeletonAsset = CUnrealPackageIndex( -(Int32) i - 1 );
    added = CUnrealSocketReader::AddToScene( package, 0, skeletonAsset, resolver, root, scene, report );
    return true;
}

static bool
CheckSockets( const CAssetScene& scene )
{
    const Int32 weapon = FindSocket( scene, "weapon_r" );
    const Int32 fx = FindSocket( scene, "fx_head" );
    if ( 2 != scene.sockets.size() || weapon < 0 || fx < 0 )
        return false;
    const CAssetSocket& w = scene.sockets[ weapon ];
    const CAssetSocket& f = scene.sockets[ fx ];
    // the mesh version of weapon_r: 12 cm, no rotation; in the axes of Unreal as stored
    if ( !Near( w.translation[ 0 ], 12.0 ) || !Near( w.translation[ 1 ], 0.0 ) || !Near( w.rotation[ 3 ], 1.0 ) || !Near( w.scale[ 0 ], 1.0 ) || "hand_r" != scene.nodes[ w.node ].name )
        return false;
    Float64 quat[ 4 ];
    CUnrealTransformMath::RotatorToQuat( 90.0, 0.0, 0.0, quat );
    for ( UInt32 c=0; c<4; ++c )
        if ( !Near( f.rotation[ c ], quat[ c ] ) )
            return false;
    return Near( f.translation[ 2 ], 5.0 ) && Near( f.scale[ 1 ], 2.0 ) && "head" == scene.nodes[ f.node ].name;
}

/*-------------------------------------------------------------------------*/

/** A mesh placer that puts an empty node for the mesh */
class CEmptyPlacer : public CUnrealBlueprintConverter::IMeshPlacer
{
    public:

    virtual bool PlaceStaticMesh( const CORE::CString&, const CORE::CString::StringVector&, UInt32 parentNode, CAssetScene& scene, CConversionReport& )
    {
        scene.AddNode( "mesh", (Int32) parentNode );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

static void
SetPath( CORE::CDataNode& properties, const char* name, const char* path )
{
    CORE::CDataNode* node = properties.AddChild( name );
    node->SetValue( CORE::CVariant( (Int32) -1 ) );
    node->SetAttribute( CORE::CString( "path" ), CORE::CVariant( CORE::CString( path ) ) );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealSocketsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Sockets" );

    GUCEF_TESTFW_TESTCASE( "Sockets: a mesh socket replaces the skeleton socket of the same name, UE 5.4 form" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        UInt32 added = 0;
        ASSERT_TRUE( AddMeshSockets( 522, 1012, true, MeshSockets, 2, true, scene, report, added ) );
        ASSERT_TRUE( 2 == added && CheckSockets( scene ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "2 sockets (2 from the mesh)" ) && 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: the UE 4 form with single precision vectors gives the same sockets" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        UInt32 added = 0;
        ASSERT_TRUE( AddMeshSockets( 517, 0, true, MeshSockets, 2, true, scene, report, added ) );
        ASSERT_TRUE( 2 == added && CheckSockets( scene ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: the skeleton socket stays when the mesh has no socket of that name, with its rotation" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        UInt32 added = 0;
        ASSERT_TRUE( AddMeshSockets( 522, 1012, true, MeshSockets + 1, 1, true, scene, report, added ) );
        ASSERT_TRUE( 2 == added && 2 == scene.sockets.size() );
        const Int32 weapon = FindSocket( scene, "weapon_r" );
        ASSERT_TRUE( weapon >= 0 && Near( scene.sockets[ weapon ].translation[ 0 ], 10.0 ) );
        Float64 quat[ 4 ];
        CUnrealTransformMath::RotatorToQuat( 0.0, 90.0, 0.0, quat );
        for ( UInt32 c=0; c<4; ++c )
            ASSERT_TRUE( Near( scene.sockets[ weapon ].rotation[ c ], quat[ c ] ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "2 sockets (1 from the mesh)" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: a skeleton that is not in the pack leaves the sockets of the mesh; a bone that is not in the scene is reported" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        UInt32 added = 0;
        ASSERT_TRUE( AddMeshSockets( 522, 1012, false, MeshSockets, 2, false, scene, report, added ) );
        ASSERT_TRUE( 1 == added && 1 == scene.sockets.size() && "weapon_r" == scene.sockets[ 0 ].name );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "fx_head hangs below the bone head" ) && 0 == report.GetItemCount( REPORTITEM_ERROR ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: an owner without the Sockets property gives none, and an export that does not exist gives none" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildOwnerPackage( 522, 1012, "/Game/Sock/SKM_Empty", "SkeletalMesh", "SKM_Empty", false, MeshSockets, 0, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "empty" ) );
        CAssetSocket::TSocketVector sockets;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( 0 == CUnrealSocketReader::ReadSockets( package, 0, sockets, notes ) && sockets.empty() );
        ASSERT_TRUE( 0 == CUnrealSocketReader::ReadSockets( package, 77, sockets, notes ) && sockets.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: the sockets of a static mesh hang below the root node of the mesh, in both package forms" )
    try
    {
        // StaticMeshSocket objects have no bone
        static const STestSocket staticSockets[ 2 ] =
        {
            { "Muzzle", GUCEF_NULL, { 6.0, 0.0, -3.0 }, { 0.0, 0.0, 0.0 }, false, false, { 1.0, 1.0, 1.0 } },
            { "Scope", GUCEF_NULL, { 0.0, 0.0, 8.0 }, { 0.0, 90.0, 0.0 }, true, true, { 2.0, 2.0, 2.0 } }
        };
        const Int32 forms[ 2 ][ 2 ] = { { 522, 1012 }, { 517, 0 } };
        for ( UInt32 f=0; f<2; ++f )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildOwnerPackage( forms[ f ][ 0 ], forms[ f ][ 1 ], "/Game/Sock/SM_Gun", "StaticMesh", "SM_Gun", false, staticSockets, 2, bytes, "StaticMeshSocket", false );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "static" ) );
            CAssetScene scene;
            CConversionReport report;
            const UInt32 mesh = scene.AddNode( "SM_Gun" );
            scene.AddNode( "Other" );
            ASSERT_TRUE( 2 == CUnrealSocketReader::AddStaticMeshSockets( package, 0, mesh, scene, report ) );
            ASSERT_TRUE( 2 == scene.sockets.size() );
            const Int32 muzzle = FindSocket( scene, "Muzzle" );
            const Int32 scope = FindSocket( scene, "Scope" );
            ASSERT_TRUE( muzzle >= 0 && scope >= 0 );
            if ( muzzle >= 0 && scope >= 0 )
            {
                const CAssetSocket& m = scene.sockets[ muzzle ];
                ASSERT_TRUE( mesh == m.node && Near( m.translation[ 0 ], 6.0 ) && Near( m.translation[ 1 ], 0.0 ) && Near( m.translation[ 2 ], -3.0 ) && Near( m.rotation[ 3 ], 1.0 ) && Near( m.scale[ 2 ], 1.0 ) );
                const CAssetSocket& sc = scene.sockets[ scope ];
                Float64 quat[ 4 ];
                CUnrealTransformMath::RotatorToQuat( 0.0, 90.0, 0.0, quat );
                ASSERT_TRUE( mesh == sc.node && Near( sc.translation[ 2 ], 8.0 ) && Near( sc.scale[ 0 ], 2.0 ) );
                for ( UInt32 c=0; c<4; ++c )
                    ASSERT_TRUE( Near( sc.rotation[ c ], quat[ c ] ) );
            }
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "2 static mesh sockets" ) && 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: a static mesh socket name that is there already is reported, a mesh without sockets or a node that does not exist gives none" )
    try
    {
        static const STestSocket twins[ 2 ] =
        {
            { "Muzzle", GUCEF_NULL, { 6.0, 0.0, -3.0 }, { 0.0, 0.0, 0.0 }, false, false, { 1.0, 1.0, 1.0 } },
            { "Muzzle", GUCEF_NULL, { 1.0, 0.0, 0.0 }, { 0.0, 0.0, 0.0 }, false, false, { 1.0, 1.0, 1.0 } }
        };
        GUCEF::vector< UInt8 > bytes;
        BuildOwnerPackage( 522, 1012, "/Game/Sock/SM_Twin", "StaticMesh", "SM_Twin", false, twins, 2, bytes, "StaticMeshSocket", false );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "twin" ) );
        CAssetScene scene;
        CConversionReport report;
        const UInt32 mesh = scene.AddNode( "SM_Twin" );
        ASSERT_TRUE( 1 == CUnrealSocketReader::AddStaticMeshSockets( package, 0, mesh, scene, report ) && 1 == scene.sockets.size() );
        ASSERT_TRUE( Near( scene.sockets[ 0 ].translation[ 0 ], 6.0 ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "The socket Muzzle is there already" ) );
        ASSERT_TRUE( 0 == CUnrealSocketReader::AddStaticMeshSockets( package, 0, 99, scene, report ) );
        ASSERT_TRUE( 0 == CUnrealSocketReader::AddStaticMeshSockets( package, 77, mesh, scene, report ) );

        GUCEF::vector< UInt8 > none;
        BuildOwnerPackage( 522, 1012, "/Game/Sock/SM_None", "StaticMesh", "SM_None", false, twins, 0, none, "StaticMeshSocket", false );
        CUnrealPackage emptyPackage;
        ASSERT_TRUE( emptyPackage.OpenMemory( &none[ 0 ], (UInt32) none.size(), "none" ) );
        CAssetScene emptyScene;
        CConversionReport emptyReport;
        ASSERT_TRUE( 0 == CUnrealSocketReader::AddStaticMeshSockets( emptyPackage, 0, emptyScene.AddNode( "SM_None" ), emptyScene, emptyReport ) && emptyScene.sockets.empty() );
        ASSERT_TRUE( 0 == emptyReport.GetItemCount( REPORTITEM_INFO ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: the sockets of a static mesh are read by its object path, the sockets of a skeletal mesh on the scene are found below a node by name" )
    try
    {
        static const STestSocket staticSockets[ 1 ] =
        {
            { "Muzzle", GUCEF_NULL, { 6.0, 0.0, -3.0 }, { 0.0, 0.0, 0.0 }, false, false, { 1.0, 1.0, 1.0 } }
        };
        GUCEF::vector< UInt8 > bytes;
        BuildOwnerPackage( 522, 1012, "/Game/Sock/SM_Gun", "StaticMesh", "SM_Gun", false, staticSockets, 1, bytes, "StaticMeshSocket", false );
        ASSERT_TRUE( WriteWorkFile( "sock/SM_Gun.uasset", bytes ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Sock/SM_Gun", WorkVfsPath( "sock/SM_Gun.uasset" ) );
        CAssetSocket::TSocketVector sockets;
        ASSERT_TRUE( CUnrealSocketReader::ReadStaticMeshSockets( resolver, "/Game/Sock/SM_Gun.SM_Gun", sockets ) );
        ASSERT_TRUE( 1 == sockets.size() && "Muzzle" == sockets[ 0 ].name && Near( sockets[ 0 ].translation[ 0 ], 6.0 ) && Near( sockets[ 0 ].translation[ 2 ], -3.0 ) );
        ASSERT_TRUE( !CUnrealSocketReader::ReadStaticMeshSockets( resolver, "/Game/Sock/SM_Missing.SM_Missing", sockets ) && sockets.empty() );

        CAssetScene scene;
        CConversionReport report;
        UInt32 added = 0;
        ASSERT_TRUE( AddMeshSockets( 522, 1012, true, MeshSockets, 2, true, scene, report, added ) );
        ASSERT_TRUE( 2 == added );
        const CAssetSocket* weapon = CUnrealSocketReader::FindSceneSocket( scene, 0, "weapon_r" );
        ASSERT_TRUE( GUCEF_NULL != weapon && "hand_r" == scene.nodes[ weapon->node ].name );
        ASSERT_TRUE( GUCEF_NULL == CUnrealSocketReader::FindSceneSocket( scene, 0, "nothing" ) );
        // below the bone itself, but not below the other bone
        ASSERT_TRUE( GUCEF_NULL != CUnrealSocketReader::FindSceneSocket( scene, weapon->node, "weapon_r" ) );
        const CAssetSocket* fx = CUnrealSocketReader::FindSceneSocket( scene, 0, "fx_head" );
        ASSERT_TRUE( GUCEF_NULL != fx && GUCEF_NULL == CUnrealSocketReader::FindSceneSocket( scene, weapon->node, "fx_head" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: a Blueprint component that attaches to a socket of the static mesh of its parent is placed at the socket, an unknown socket keeps the offset" )
    try
    {
        static const STestSocket staticSockets[ 1 ] =
        {
            { "Muzzle", GUCEF_NULL, { 6.0, 0.0, -3.0 }, { 0.0, 90.0, 0.0 }, true, true, { 1.0, 1.0, 1.0 } }
        };
        GUCEF::vector< UInt8 > bytes;
        BuildOwnerPackage( 522, 1012, "/Game/Sock/SM_Gun", "StaticMesh", "SM_Gun", false, staticSockets, 1, bytes, "StaticMeshSocket", false );
        ASSERT_TRUE( WriteWorkFile( "sock/SM_Gun.uasset", bytes ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Sock/SM_Gun", WorkVfsPath( "sock/SM_Gun.uasset" ) );

        CUnrealBlueprint blueprint;
        blueprint.name = "BP_Gun";
        blueprint.parentClassPath = "/Script/Engine.Actor";
        CUnrealBlueprint::SComponent gun;
        gun.name = "Gun"; gun.className = "StaticMeshComponent"; gun.parentIndex = -1;
        SetPath( gun.properties, "StaticMesh", "/Game/Sock/SM_Gun.SM_Gun" );
        blueprint.components.push_back( gun );
        CUnrealBlueprint::SComponent flash;
        flash.name = "Flash"; flash.className = "SceneComponent"; flash.parentIndex = 0; flash.attachSocket = "Muzzle";
        CORE::CDataNode* offset = flash.properties.AddChild( "RelativeLocation" );
        offset->SetAttribute( "x", (Float32) 1.0f ); offset->SetAttribute( "y", (Float32) 0.0f ); offset->SetAttribute( "z", (Float32) 0.0f );
        blueprint.components.push_back( flash );
        CUnrealBlueprint::SComponent unknown = flash;
        unknown.name = "Unknown"; unknown.attachSocket = "Nowhere";
        blueprint.components.push_back( unknown );

        CEmptyPlacer placer;
        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( blueprint, resolver, placer, scene, report, root ) );
        const Int32 flashNode = scene.FindNode( "Flash" );
        const Int32 unknownNode = scene.FindNode( "Unknown" );
        ASSERT_TRUE( flashNode >= 0 && unknownNode >= 0 );
        // the socket (6, 0, -3) turned 90 degrees about Z: the offset (1, 0, 0) of the component becomes (0, 1, 0) of the mesh
        const CAssetNode& placed = scene.nodes[ (size_t) flashNode ];
        ASSERT_TRUE( Near( placed.transform.position.x, 6.0 ) && Near( placed.transform.position.y, 1.0 ) && Near( placed.transform.position.z, -3.0 ) );
        const CAssetNode& kept = scene.nodes[ (size_t) unknownNode ];
        ASSERT_TRUE( Near( kept.transform.position.x, 1.0 ) && Near( kept.transform.position.y, 0.0 ) && Near( kept.transform.position.z, 0.0 ) );
        ASSERT_TRUE( "Muzzle" == placed.extras.GetAttributeValue( "attachSocket" ).AsString() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 components attach to a socket of the static mesh" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
