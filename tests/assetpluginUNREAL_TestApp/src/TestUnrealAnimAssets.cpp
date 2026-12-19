/*
 *  assetpluginUNREAL_TestApp: Tests of the dispatch of the animation asset kinds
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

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

#include "TestUnrealAnimAssets.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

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

/** A package of the versions with one top level export of the class and no properties */
static void
BuildKindPackage( Int32 legacy, Int32 ue4, Int32 ue5, const char* className, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = "/Game/Misc/Kind";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 classIndex = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, className );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    p.None();
    writer.AddExport( classIndex, 0, "Thing", body );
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
    manifest.id = "animassets";
    manifest.source = WorkVfsPath( "animassets" );
    manifest.importer = "unreal";
    manifest.intermediate = WorkVfsPath( "animassets_intermediate" );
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealAnimAssetsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.AnimAssets" );

    GUCEF_TESTFW_TESTCASE( "Dispatch: LOD settings, montages and motion matching are skipped once with their reason, without errors" )
    try
    {
        class SCase { public: Int32 legacy; Int32 ue4; Int32 ue5; const char* file; const char* className; const char* reason; };
        const SCase cases[] =
        {
            { -8, 522, 1012, "Content/LODS_Ue5.uasset", "SkeletalMeshLODSettings", "applied through the meshes that use it" },
            { -8, 522, 1012, "Content/AM_Ue5.uasset", "AnimMontage", "montages and composites" },
            { -8, 522, 1012, "Content/AC_Ue5.uasset", "AnimComposite", "montages and composites" },
            { -8, 522, 1012, "Content/PSD_Ue5.uasset", "PoseSearchDatabase", "motion matching" },
            { -8, 522, 1012, "Content/CT_Ue5.uasset", "ChooserTable", "chooser and mirror tables" },
            { -8, 522, 1012, "Content/MDT_Ue5.uasset", "MirrorDataTable", "chooser and mirror tables" }
        };
        for ( UInt32 c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildKindPackage( cases[ c ].legacy, cases[ c ].ue4, cases[ c ].ue5, cases[ c ].className, bytes );
            ASSERT_TRUE( WriteWorkFile( CORE::CString( "animassets/" ) + cases[ c ].file, bytes ) );
            CConversionReport report;
            const TAssetStatus status = ImportKindPackage( cases[ c ].file, report );
            const UInt32 skipped = CountReportItems( report, REPORTITEM_SKIPPED, cases[ c ].reason );
            const UInt32 errors = CountReportItems( report, REPORTITEM_ERROR, "" );
            if ( ASSETSTATUS_SKIPPED != status || 1 != skipped || 0 != errors )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Dispatch of " << cases[ c ].file << ": status " << ToString( status ) << ", " << skipped << " skipped items, " << errors << " errors" );
            ASSERT_TRUE( ASSETSTATUS_SKIPPED == status && 1 == skipped && 0 == errors );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Dispatch: blend spaces, pose assets, AnimBlueprints, Control Rigs reach their converters, which skip an asset without content or not yet implemented without errors" )
    try
    {
        class SCase { public: Int32 legacy; Int32 ue4; Int32 ue5; const char* file; const char* className; const char* reason; };
        const SCase cases[] =
        {
            { -8, 522, 1012, "Content/CR_Ue5.uasset", "ControlRigBlueprint", "Class ControlRigBlueprint: the package holds no RigVM model" },
            { -8, 522, 1012, "Content/BS1_Ue5.uasset", "BlendSpace1D", "has no samples" },
            { -7, 517, 0, "Content/BS1_Ue4.uasset", "BlendSpace1D", "has no samples" },
            { -8, 522, 1012, "Content/BS2_Ue5.uasset", "BlendSpace", "has no samples" },
            { -8, 522, 1012, "Content/AOB_Ue5.uasset", "AimOffsetBlendSpace", "has no samples" },
            { -8, 522, 1012, "Content/AOB1_Ue5.uasset", "AimOffsetBlendSpace1D", "has no samples" },
            { -8, 522, 1012, "Content/PA_Ue5.uasset", "PoseAsset", "holds no poses" },
            { -7, 517, 0, "Content/PA_Ue4.uasset", "PoseAsset", "holds no poses" },
            { -8, 522, 1012, "Content/ABP_Ue5.uasset", "AnimBlueprint", "Class AnimBlueprint: the package holds no AnimGraph" },
            { -7, 517, 0, "Content/ABP_Ue4.uasset", "AnimBlueprint", "Class AnimBlueprint: the package holds no AnimGraph" }
        };
        for ( UInt32 c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildKindPackage( cases[ c ].legacy, cases[ c ].ue4, cases[ c ].ue5, cases[ c ].className, bytes );
            ASSERT_TRUE( WriteWorkFile( CORE::CString( "animassets/" ) + cases[ c ].file, bytes ) );
            CConversionReport report;
            const TAssetStatus status = ImportKindPackage( cases[ c ].file, report );
            const UInt32 skipped = CountReportItems( report, REPORTITEM_SKIPPED, cases[ c ].reason );
            const UInt32 errors = CountReportItems( report, REPORTITEM_ERROR, "" );
            if ( ASSETSTATUS_SKIPPED != status || 1 != skipped || 0 != errors )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Dispatch of " << cases[ c ].file << ": status " << ToString( status ) << ", " << skipped << " skipped items, " << errors << " errors" );
            ASSERT_TRUE( ASSETSTATUS_SKIPPED == status && 1 == skipped && 0 == errors );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Dispatch: a retargeter without content gives an empty document and an IK rig without bones is a read error" )
    try
    {
        class SCase { public: Int32 legacy; Int32 ue4; Int32 ue5; const char* file; const char* className; };
        static const SCase retargeters[] =
        {
            { -8, 522, 1012, "Content/IKR_Ue5.uasset", "IKRetargeter" },
            { -7, 517, 0, "Content/IKR_Ue4.uasset", "IKRetargeter" }
        };
        for ( UInt32 c=0; c<sizeof( retargeters ) / sizeof( retargeters[ 0 ] ); ++c )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildKindPackage( retargeters[ c ].legacy, retargeters[ c ].ue4, retargeters[ c ].ue5, retargeters[ c ].className, bytes );
            ASSERT_TRUE( WriteWorkFile( CORE::CString( "animassets/" ) + retargeters[ c ].file, bytes ) );
            CConversionReport report;
            const TAssetStatus status = ImportKindPackage( retargeters[ c ].file, report );
            if ( 0 != CountReportItems( report, REPORTITEM_ERROR, "" ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Dispatch of " << retargeters[ c ].file << ": status " << ToString( status ) << ", " << CountReportItems( report, REPORTITEM_ERROR, "" ) << " errors" );
            ASSERT_TRUE( ASSETSTATUS_CONVERTED == status && 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) && 0 == CountReportItems( report, REPORTITEM_SKIPPED, "" ) );
        }
        GUCEF::vector< UInt8 > bytes;
        BuildKindPackage( -8, 522, 1012, "IKRigDefinition", bytes );
        ASSERT_TRUE( WriteWorkFile( "animassets/Content/IKD_Ue5.uasset", bytes ) );
        CConversionReport report;
        const TAssetStatus status = ImportKindPackage( "Content/IKD_Ue5.uasset", report );
        ASSERT_TRUE( ASSETSTATUS_FAILED == status && 1 == CountReportItems( report, REPORTITEM_ERROR, "no bones" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Dispatch: the generated class of a Control Rig gives no item of its own" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildKindPackage( -8, 522, 1012, "ControlRigBlueprintGeneratedClass", bytes );
        ASSERT_TRUE( WriteWorkFile( "animassets/Content/CR_Gen_C.uasset", bytes ) );
        CConversionReport report;
        ImportKindPackage( "Content/CR_Gen_C.uasset", report );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_SKIPPED, "" ) && 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Dispatch: the generated class of an AnimBlueprint gives no item of its own" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildKindPackage( -8, 522, 1012, "AnimBlueprintGeneratedClass", bytes );
        ASSERT_TRUE( WriteWorkFile( "animassets/Content/ABP_Gen_C.uasset", bytes ) );
        CConversionReport report;
        ImportKindPackage( "Content/ABP_Gen_C.uasset", report );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_SKIPPED, "" ) && 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
