/*
 *  assetpluginUNREAL_TestApp: Tests of the dispatch of the new asset kinds, the transform helpers and the export property cache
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

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#include "assetpluginUNREAL_CUnrealMovieSceneChannel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#include "TestUnrealSupport.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#include "TestUnrealKinds.h"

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

static bool
Near( Float64 a, Float64 b, Float64 tolerance )
{
    return fabs( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

static bool
NearQuat( const Float64 q[ 4 ], Float64 x, Float64 y, Float64 z, Float64 w, Float64 tolerance )
{
    return Near( q[ 0 ], x, tolerance ) && Near( q[ 1 ], y, tolerance ) && Near( q[ 2 ], z, tolerance ) && Near( q[ 3 ], w, tolerance );
}

/*-------------------------------------------------------------------------*/

static CTestType
T( const char* name )
{
    return CTestType( name );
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

/** The items of the report as text, for the log of a failed expectation */
static CORE::CString
DescribeReportItems( const CConversionReport& report )
{
    CORE::CString text;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            text += CORE::CString( "[" ) + CORE::Int32ToString( (Int32) entries[ e ].items[ i ].kind ) + "] " + entries[ e ].items[ i ].message + "; ";
    return text;
}

/*-------------------------------------------------------------------------*/

/** A package of the versions with one top level export of the class; the export holds the property "Marker" (an integer) when withProperty is set */
static void
BuildKindPackage( Int32 legacy, Int32 ue4, Int32 ue5, const char* className, bool withProperty, GUCEF::vector< UInt8 >& bytes, const char* objectName = "Thing" )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = "/Game/Misc/Kind";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 classIndex = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, className );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    if ( withProperty )
    {
        CTestPropertyWriter::SOpen open = p.Begin( "Marker", T( "IntProperty" ) );
        body.I32( 42 );
        p.End( open );
    }
    p.None();
    writer.AddExport( classIndex, 0, objectName, body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** Imports the package file below the work folder with the importer unreal, as the pipeline does; the status of the asset */
static TAssetStatus
ImportKindPackage( const CORE::CString& relativePath, CConversionReport& report )
{
    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unreal", importer ) )
        return ASSETSTATUS_FAILED;
    CAssetPackManifest manifest;
    manifest.id = "kinds";
    manifest.source = WorkVfsPath( "kinds" );
    manifest.importer = "unreal";
    manifest.intermediate = WorkVfsPath( "kinds_intermediate" );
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

void
PerformUnrealKindsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Kinds" );

    GUCEF_TESTFW_TESTCASE( "TransformMath: a rotator becomes the quaternion of the engine formula, the product of the axis rotations Yaw * Pitch * Roll" )
    try
    {
        Float64 q[ 4 ];
        CUnrealTransformMath::RotatorToQuat( 90.0, 0.0, 0.0, q );
        ASSERT_TRUE( NearQuat( q, 0.0, -0.70711, 0.0, 0.70711, 1e-5 ) );
        CUnrealTransformMath::RotatorToQuat( 0.0, 90.0, 0.0, q );
        ASSERT_TRUE( NearQuat( q, 0.0, 0.0, 0.70711, 0.70711, 1e-5 ) );
        CUnrealTransformMath::RotatorToQuat( 0.0, 0.0, 90.0, q );
        ASSERT_TRUE( NearQuat( q, -0.70711, 0.0, 0.0, 0.70711, 1e-5 ) );

        Float64 full[ 4 ];
        Float64 pitch[ 4 ];
        Float64 yaw[ 4 ];
        Float64 roll[ 4 ];
        CUnrealTransformMath::RotatorToQuat( 30.0, 45.0, 60.0, full );
        CUnrealTransformMath::RotatorToQuat( 30.0, 0.0, 0.0, pitch );
        CUnrealTransformMath::RotatorToQuat( 0.0, 45.0, 0.0, yaw );
        CUnrealTransformMath::RotatorToQuat( 0.0, 0.0, 60.0, roll );
        Float64 product[ 4 ];
        CUnrealTransformMath::QuatMultiply( yaw, pitch, product );
        CUnrealTransformMath::QuatMultiply( product, roll, product );
        ASSERT_TRUE( NearQuat( product, full[ 0 ], full[ 1 ], full[ 2 ], full[ 3 ], 1e-5 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransformMath: vectors and rotators are read from property nodes with defaults, a node transform takes the values" )
    try
    {
        CORE::CDataNode root( "root" );
        CORE::CDataNode* location = root.AddChild( "RelativeLocation" );
        location->SetAttribute( CORE::CString( "x" ), CORE::CVariant( 10.0 ) );
        location->SetAttribute( CORE::CString( "z" ), CORE::CVariant( 5.0 ) );
        CORE::CDataNode* rotation = root.AddChild( "RelativeRotation" );
        rotation->SetAttribute( CORE::CString( "yaw" ), CORE::CVariant( 90.0 ) );
        const CUnrealObjectProperties properties( root );

        const Float64 defaults[ 3 ] = { 1.0, 2.0, 3.0 };
        Float64 v[ 3 ];
        ASSERT_TRUE( CUnrealTransformMath::ReadVector( properties, "RelativeLocation", v, defaults ) );
        ASSERT_TRUE( Near( v[ 0 ], 10.0, 1e-9 ) && Near( v[ 1 ], 2.0, 1e-9 ) && Near( v[ 2 ], 5.0, 1e-9 ) );
        ASSERT_FALSE( CUnrealTransformMath::ReadVector( properties, "RelativeScale3D", v, defaults ) );
        ASSERT_TRUE( Near( v[ 0 ], 1.0, 1e-9 ) && Near( v[ 1 ], 2.0, 1e-9 ) && Near( v[ 2 ], 3.0, 1e-9 ) );
        ASSERT_FALSE( CUnrealTransformMath::ReadVector( properties, "RelativeScale3D", v, GUCEF_NULL ) );
        ASSERT_TRUE( Near( v[ 0 ], 0.0, 1e-9 ) && Near( v[ 1 ], 0.0, 1e-9 ) && Near( v[ 2 ], 0.0, 1e-9 ) );

        Float64 q[ 4 ];
        ASSERT_TRUE( CUnrealTransformMath::ReadRotatorAsQuat( properties, "RelativeRotation", q ) );
        ASSERT_TRUE( NearQuat( q, 0.0, 0.0, 0.70711, 0.70711, 1e-5 ) );
        ASSERT_FALSE( CUnrealTransformMath::ReadRotatorAsQuat( properties, "Missing", q ) );
        ASSERT_TRUE( NearQuat( q, 0.0, 0.0, 0.0, 1.0, 1e-9 ) );

        CAssetNode node;
        const Float64 translation[ 3 ] = { 1.0, 2.0, 3.0 };
        const Float64 scale[ 3 ] = { 2.0, 2.0, 2.0 };
        Float64 turn[ 4 ];
        CUnrealTransformMath::RotatorToQuat( 0.0, 90.0, 0.0, turn );
        CUnrealTransformMath::SetNodeTransform( node, translation, turn, scale );
        ASSERT_TRUE( Near( node.transform.position.x, 1.0, 1e-5 ) && Near( node.transform.position.z, 3.0, 1e-5 ) );
        ASSERT_TRUE( Near( node.transform.rotation.z, 0.70711, 1e-5 ) && Near( node.transform.rotation.w, 0.70711, 1e-5 ) );
        ASSERT_TRUE( Near( node.transform.scale.y, 2.0, 1e-5 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MovieSceneChannel: the channel structs are known by name, their binary form is told by the custom versions" )
    try
    {
        ASSERT_TRUE( CUnrealMovieSceneChannel::IsChannelStruct( "MovieSceneFloatChannel" ) );
        ASSERT_TRUE( CUnrealMovieSceneChannel::IsChannelStruct( "MovieSceneDoubleChannel" ) );
        ASSERT_FALSE( CUnrealMovieSceneChannel::IsChannelStruct( "Vector" ) );

        CUnrealVersionContext none;
        ASSERT_FALSE( CUnrealMovieSceneChannel::IsNativeSerialized( none ) );
        CUnrealVersionContext before;
        before.SetCustomVersion( CUnrealCustomVersionIds::SequencerObjectVersion(), 11 );
        ASSERT_FALSE( CUnrealMovieSceneChannel::IsNativeSerialized( before ) );
        CUnrealVersionContext sequencer;
        sequencer.SetCustomVersion( CUnrealCustomVersionIds::SequencerObjectVersion(), 12 );
        ASSERT_TRUE( CUnrealMovieSceneChannel::IsNativeSerialized( sequencer ) );
        CUnrealVersionContext fortnite;
        fortnite.SetCustomVersion( CUnrealCustomVersionIds::FortniteMainBranchObjectVersion(), 53 );
        ASSERT_TRUE( CUnrealMovieSceneChannel::IsNativeSerialized( fortnite ) );
        ASSERT_TRUE( CORE::CString( CUnrealCustomVersionIds::GetName( CUnrealCustomVersionIds::SequencerObjectVersion() ) ) == "SequencerObjectVersion" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Dispatch: material functions, physics assets and logic only Blueprints are skipped with their reason, converted kinds whose synthetic package holds no data give their own reason or their converted result, without errors" )
    try
    {
        struct SCase { Int32 legacy; Int32 ue4; Int32 ue5; const char* file; const char* className; const char* reason; TAssetStatus status; };
        const SCase cases[] =
        {
            { -8, 522, 1008, "Content/MF_Ue5.uasset", "MaterialFunction", "a material function is converted with the materials that use it", ASSETSTATUS_SKIPPED },
            { -7, 517, 0, "Content/MF_Ue4.uasset", "MaterialFunction", "a material function is converted with the materials that use it", ASSETSTATUS_SKIPPED },
            { -8, 522, 1008, "Content/PA_Ue5.uasset", "PhysicsAsset", "converted with the skeletal meshes that use it", ASSETSTATUS_SKIPPED },
            { -7, 517, 0, "Content/PA_Ue4.uasset", "PhysicsAsset", "converted with the skeletal meshes that use it", ASSETSTATUS_SKIPPED },
            { -8, 522, 1008, "Content/ABP_Ue5.uasset", "AnimBlueprint", "Class AnimBlueprint: the package holds no AnimGraph", ASSETSTATUS_SKIPPED },
            { -7, 517, 0, "Content/ABP_Ue4.uasset", "AnimBlueprint", "Class AnimBlueprint: the package holds no AnimGraph", ASSETSTATUS_SKIPPED },
            { -8, 522, 1008, "Content/AS_Ue5.uasset", "AnimSequence", "Class AnimSequence: the animation cannot be read: The strip flags of the animation sequence cannot be read", ASSETSTATUS_SKIPPED },
            { -7, 517, 0, "Content/AS_Ue4.uasset", "AnimSequence", "Class AnimSequence: the animation cannot be read: The strip flags of the animation sequence cannot be read", ASSETSTATUS_SKIPPED },
            { -8, 522, 1008, "Content/BP_Ue5.uasset", "Blueprint", "Blueprint with 0 components", ASSETSTATUS_CONVERTED },
            { -8, 522, 1008, "Content/PS_Ue5.uasset", "ParticleSystem", "The particle system has no emitters", ASSETSTATUS_SKIPPED }
        };
        for ( UInt32 c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildKindPackage( cases[ c ].legacy, cases[ c ].ue4, cases[ c ].ue5, cases[ c ].className, false, bytes );
            ASSERT_TRUE( WriteWorkFile( CORE::CString( "kinds/" ) + cases[ c ].file, bytes ) );
            CConversionReport report;
            const TAssetStatus status = ImportKindPackage( cases[ c ].file, report );
            const bool isSkip = ASSETSTATUS_SKIPPED == cases[ c ].status;
            const UInt32 skipped = CountReportItems( report, REPORTITEM_SKIPPED, isSkip ? cases[ c ].reason : "" );
            const UInt32 infos = isSkip ? 1 : CountReportItems( report, REPORTITEM_INFO, cases[ c ].reason );
            const UInt32 errors = CountReportItems( report, REPORTITEM_ERROR, "" );
            if ( cases[ c ].status != status || ( isSkip ? 1 : 0 ) != skipped || 1 != infos || 0 != errors )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Dispatch of " << cases[ c ].file << ": status " << ToString( status ) << ", " << skipped << " skipped items, " << errors << " errors: " << DescribeReportItems( report ) );
            ASSERT_TRUE( cases[ c ].status == status && ( isSkip ? 1 : 0 ) == skipped && 1 == infos && 0 == errors );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Dispatch: the generated class of a Blueprint is part of the Blueprint and gives no item of its own" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildKindPackage( -8, 522, 1008, "BP_Lamp_C", false, bytes, "Default__BP_Lamp_C" );
        ASSERT_TRUE( WriteWorkFile( "kinds/Content/BP_Lamp_C.uasset", bytes ) );
        CConversionReport report;
        ImportKindPackage( "Content/BP_Lamp_C.uasset", report );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_SKIPPED, "" ) && 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ExportPropertyCache: two requests for one export read its properties once and give the same node" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildKindPackage( -8, 522, 1008, "Thing", true, bytes );
        ASSERT_TRUE( WriteWorkFile( "kinds/Content/Cache.uasset", bytes ) );
        CUnrealPackage package;
        ASSERT_TRUE( package.Open( WorkVfsPath( "kinds/Content/Cache.uasset" ) ) );
        CUnrealExportPropertyCache cache;
        ASSERT_TRUE( 0 == cache.GetReadCount() );
        const CORE::CDataNode* first = cache.Get( package, 0 );
        ASSERT_TRUE( GUCEF_NULL != first && 1 == cache.GetReadCount() );
        const CORE::CDataNode* second = cache.Get( package, 0 );
        ASSERT_TRUE( first == second && 1 == cache.GetReadCount() );
        ASSERT_TRUE( 42 == CUnrealObjectProperties( *first ).GetInt32( "Marker", 0 ) );
        // an index outside the exports is no read
        ASSERT_TRUE( GUCEF_NULL == cache.Get( package, 7 ) && GUCEF_NULL == cache.Get( package, -1 ) && 1 == cache.GetReadCount() );
        cache.Clear();
        ASSERT_TRUE( GUCEF_NULL != cache.Get( package, 0 ) && 2 == cache.GetReadCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    CORE::DeleteDir( WorkDiskPath( "kinds" ), true );
    CORE::DeleteDir( WorkDiskPath( "kinds_intermediate" ), true );
}

/*-------------------------------------------------------------------------*/
