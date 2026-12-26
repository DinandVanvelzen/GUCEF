/*
 *  AssetConverterLib_TestApp: Test application for the asset converter library (AssetConverterLib)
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

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterCli.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

/** A command line: the texts and the char pointers a program gets */
class CCommandLine
{
    public:

    CCommandLine( void )
        : m_texts()
        , m_pointers()
    {
        Add( "AssetConverter" );
    }

    CCommandLine& Add( const CORE::CString& argument )
    {
        m_texts.push_back( argument );
        return *this;
    }

    int GetCount( void ) const
    {
        return (int) m_texts.size();
    }

    char** GetArguments( void )
    {
        m_pointers.clear();
        for ( size_t i=0; i<m_texts.size(); ++i )
            m_pointers.push_back( const_cast< char* >( m_texts[ i ].C_String() ) );
        m_pointers.push_back( GUCEF_NULL );
        return &m_pointers[ 0 ];
    }

    private:

    CORE::CString::StringVector m_texts;
    GUCEF::vector< char* > m_pointers;
};

bool
Parses( CCommandLine& commandLine )
{
    CAssetConverterApp app( commandLine.GetCount(), commandLine.GetArguments() );
    return app.ParseCommandLine();
}

Int32
RunCommandLine( CCommandLine& commandLine, CConversionReport* report = GUCEF_NULL )
{
    CAssetConverterApp app( commandLine.GetCount(), commandLine.GetArguments() );
    if ( !app.ParseCommandLine() )
        return -1;
    const Int32 exitCode = app.Run();
    if ( GUCEF_NULL != report )
        *report = app.GetReport();
    app.Unmount();
    return exitCode;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetConverterCliTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.Cli" );

    GUCEF_TESTFW_TESTCASE( "CLI: the command line is read; bad command lines and help are refused; the settings give defaults" )
    try
    {
        CCommandLine none;
        ASSERT_FALSE( Parses( none ) );
        CCommandLine both;
        both.Add( "--manifest" ).Add( "a.json" ).Add( "--input" ).Add( "b.stub" );
        ASSERT_FALSE( Parses( both ) );
        CCommandLine inputOnly;
        inputOnly.Add( "--input" ).Add( "b.stub" ).Add( "--out" ).Add( "o" );
        ASSERT_FALSE( Parses( inputOnly ) );
        CCommandLine noOutput;
        noOutput.Add( "--input" ).Add( "b.stub" ).Add( "--importer" ).Add( "stub" ).Add( "--licence" ).Add( "l.json" );
        ASSERT_FALSE( Parses( noOutput ) );
        CCommandLine unknown;
        unknown.Add( "--manifest" ).Add( "a.json" ).Add( "--bogus" );
        ASSERT_FALSE( Parses( unknown ) );
        CCommandLine missingValue;
        missingValue.Add( "--manifest" );
        ASSERT_FALSE( Parses( missingValue ) );
        CCommandLine help;
        help.Add( "--manifest" ).Add( "a.json" ).Add( "--help" );
        ASSERT_FALSE( Parses( help ) );

        CCommandLine full;
        full.Add( "--manifest" ).Add( "a.json" ).Add( "--cook" ).Add( "ogre, ogrenext" ).Add( "--cook" ).Add( "stubcook" ).Add( "--force" ).Add( "--reimport" )
            .Add( "--threads" ).Add( "3" ).Add( "--out" ).Add( "o" ).Add( "--report" ).Add( "r.json" ).Add( "--log" ).Add( "x.log" ).Add( "--bootstrap" ).Add( "b.ini" ).Add( "--config" ).Add( "c.json" );
        CAssetConverterApp app( full.GetCount(), full.GetArguments() );
        ASSERT_TRUE( app.ParseCommandLine() );
        const CAssetPipelineOptions& options = app.GetOptions();
        ASSERT_TRUE( 3 == options.cookTargets.size() && "ogre" == options.cookTargets[ 0 ] && "ogrenext" == options.cookTargets[ 1 ] && "stubcook" == options.cookTargets[ 2 ] );
        ASSERT_TRUE( options.force && options.reimport && 3 == options.threads );
        ASSERT_TRUE( "x.log" == app.GetLogFile() && "b.ini" == app.GetBootstrapConfigFile() && "c.json" == app.GetConfigFile() );

        // the settings: the command line wins; what it leaves open the settings fill
        CORE::CDataNode config( "config", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* section = config.AddChild( CAssetConverterApp::AppName, GUCEF_DATATYPE_OBJECT );
        section->SetAttribute( "threads", (UInt32) 7 );
        section->SetAttribute( "threadPoolName", "Converters" );
        ASSERT_TRUE( app.LoadConfig( config ) );
        ASSERT_TRUE( 3 == app.GetOptions().threads && "Converters" == app.GetOptions().threadPoolName );
        CCommandLine plain;
        plain.Add( "--manifest" ).Add( "a.json" );
        CAssetConverterApp other( plain.GetCount(), plain.GetArguments() );
        ASSERT_TRUE( other.ParseCommandLine() && other.LoadConfig( config ) && 7 == other.GetOptions().threads );
        CORE::CDataNode saved( "config", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( other.SaveConfig( saved ) && GUCEF_NULL != saved.FindChild( CAssetConverterApp::AppName ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CLI: a manifest runs end to end, with the exit codes of success, cache, refusal, failures and an unreadable manifest" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        WriteStandardPack( "cli", CORE::CString::Empty );
        const CORE::CString manifestFile = WorkDiskPath( "cli/pack.assetpack.json" );
        const CORE::CString outFolder = WorkDiskPath( "cli/cooked" );
        const CORE::CString reportFile = WorkDiskPath( "cli/reports/run.json" );

        CCommandLine commandLine;
        commandLine.Add( "--manifest" ).Add( manifestFile ).Add( "--out" ).Add( outFolder ).Add( "--report" ).Add( reportFile ).Add( "--threads" ).Add( "2" );
        CConversionReport report;
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( commandLine, &report ) );
        ASSERT_TRUE( 2 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) );
        ASSERT_TRUE( CORE::FileExists( reportFile ) && CORE::FileExists( WorkDiskPath( "cli/reports/run.txt" ) ) );
        ASSERT_TRUE( CORE::FileExists( WorkDiskPath( "cli/intermediate/props/rock.gltf" ) ) && CORE::FileExists( WorkDiskPath( "cli/intermediate/props/rock.conversion.json" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( outFolder, "cli/rock.mesh" ) ) && CORE::FileExists( CORE::CombinePath( outFolder, "references.json" ) ) );
        ASSERT_FALSE( VFS::CVfsGlobal::Instance()->GetVfs().IsMountedArchive( "out" ) );

        // again: from the cache
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( commandLine, &report ) );
        ASSERT_TRUE( 2 == report.GetAssetCount( ASSETSTATUS_CACHED ) );

        // without the licence record: refused
        CORE::DeleteFile( WorkDiskPath( "cli/licences/rec.licence.json" ) );
        ASSERT_TRUE( CAssetConverterApp::ExitRefused == RunCommandLine( commandLine, &report ) );
        ASSERT_TRUE( report.IsRefused() );

        // with an asset that fails
        WriteLicence( "cli/licences", "rec", false, false, false, false );
        WriteWorkFile( "cli/src/props/broken.stub", "{ \"fail\": true }" );
        ASSERT_TRUE( CAssetConverterApp::ExitFailures == RunCommandLine( commandLine, &report ) );
        ASSERT_TRUE( 1 == report.GetAssetCount( ASSETSTATUS_FAILED ) && 2 == report.GetAssetCount( ASSETSTATUS_CACHED ) );

        // a manifest that is not there
        CCommandLine missing;
        missing.Add( "--manifest" ).Add( WorkDiskPath( "cli/none.assetpack.json" ) );
        ASSERT_TRUE( CAssetConverterApp::ExitConfig == RunCommandLine( missing ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CLI: --intermediate replaces the folder of the intermediate the manifest names" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        WriteStandardPack( "cliinter", CORE::CString::Empty );
        const CORE::CString outFolder = WorkDiskPath( "cliinter/cooked" );
        const CORE::CString ownFolder = WorkDiskPath( "cliinter/own" );
        CCommandLine commandLine;
        commandLine.Add( "--manifest" ).Add( WorkDiskPath( "cliinter/pack.assetpack.json" ) ).Add( "--out" ).Add( outFolder ).Add( "--intermediate" ).Add( ownFolder );
        CConversionReport report;
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( commandLine, &report ) && 2 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( ownFolder, "props/rock.gltf" ) ) && CORE::FileExists( CORE::CombinePath( ownFolder, "props/rock.conversion.json" ) ) );
        ASSERT_FALSE( CORE::DirExists( WorkDiskPath( "cliinter/intermediate" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( outFolder, "cliinter/rock.mesh" ) ) );
        ASSERT_FALSE( VFS::CVfsGlobal::Instance()->GetVfs().IsMountedArchive( "intermediate" ) );

        // again: from the cache of that folder
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( commandLine, &report ) && 2 == report.GetAssetCount( ASSETSTATUS_CACHED ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CLI: --target-out puts the cooked files of a target into a folder of its own, instead of the one of the manifest" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const char* const bad[] = { "stubcook", "=folder", "stubcook=" };
        for ( UInt32 b=0; b<3; ++b )
        {
            CCommandLine refused;
            refused.Add( "--manifest" ).Add( "a.json" ).Add( "--target-out" ).Add( bad[ b ] );
            ASSERT_FALSE( Parses( refused ) );
        }
        WriteStandardPack( "clitarget", CORE::CString::Empty );
        const CORE::CString outFolder = WorkDiskPath( "clitarget/cooked" );
        const CORE::CString ownFolder = WorkDiskPath( "clitarget/own" );
        CCommandLine commandLine;
        commandLine.Add( "--manifest" ).Add( WorkDiskPath( "clitarget/pack.assetpack.json" ) ).Add( "--out" ).Add( outFolder ).Add( "--target-out" ).Add( "stubcook=" + ownFolder );
        CConversionReport report;
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( commandLine, &report ) && 2 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( ownFolder, "clitarget/rock.mesh" ) ) && CORE::FileExists( CORE::CombinePath( ownFolder, "references.json" ) ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( outFolder, "clitarget/rock.mesh" ) ) );
        ASSERT_FALSE( VFS::CVfsGlobal::Instance()->GetVfs().IsMountedArchive( "out-stubcook" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CLI: --simplify, --simplify-error and --simplify-set reduce the meshes that are converted, the sources stay as they are, and values that are not allowed are refused" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const char* const bad[][ 2 ] = { { "--simplify", "0" }, { "--simplify", "many" }, { "--simplify", "150%" }, { "--simplify-error", "-1" }, { "--simplify-set", "foliage" }, { "--simplify-set", "foliage=perhaps" } };
        for ( UInt32 b=0; b<6; ++b )
        {
            CCommandLine refused;
            refused.Add( "--manifest" ).Add( "none.assetpack.json" ).Add( bad[ b ][ 0 ] ).Add( bad[ b ][ 1 ] );
            ASSERT_FALSE( Parses( refused ) );
        }

        WriteStandardPack( "clisimplify", CORE::CString::Empty );
        const CORE::CString source = "{ \"nodes\": [ { \"name\": \"Sheet\", \"mesh\": true, \"grid\": 40, \"material\": 0 } ], \"materials\": [ { \"name\": \"SheetMaterial\", \"baseColor\": \"rock.png\" } ] }";
        WriteWorkFile( "clisimplify/src/props/sheet.stub", source );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString sourceHash = vfs.GetFileHash( "work/clisimplify/src/props/sheet.stub" );
        const char* const names[ 3 ] = { "whole", "part", "flat" };
        CORE::CString messages[ 3 ];
        UInt32 triangles[ 3 ] = { 0, 0, 0 };
        for ( UInt32 r=0; r<3; ++r )
        {
            CCommandLine commandLine;
            commandLine.Add( "--manifest" ).Add( WorkDiskPath( "clisimplify/pack.assetpack.json" ) ).Add( "--out" ).Add( WorkDiskPath( "clisimplify/cooked" ) ).Add( "--intermediate" ).Add( WorkDiskPath( "clisimplify/" + CORE::CString( names[ r ] ) ) );
            if ( 1 == r )
                commandLine.Add( "--simplify" ).Add( "25%" ).Add( "--simplify-set" ).Add( "lockBorders=true" );
            if ( 2 == r )
                commandLine.Add( "--simplify-error" ).Add( "0.001" );
            CConversionReport report;
            ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( commandLine, &report ) );
            for ( size_t e=0; e<report.GetEntries().size(); ++e )
            {
                const CConversionReportEntry& entry = report.GetEntries()[ e ];
                for ( size_t i=0; "props/sheet.stub" == entry.assetPath && i<entry.items.size(); ++i )
                    if ( CSimplifyMeshesPostProcessor::TypeName == entry.items[ i ].source )
                        messages[ r ] = entry.items[ i ].message;
            }
            CORE::CDataNode written;
            ASSERT_TRUE( CCanonicalJson::Load( "work/clisimplify/" + CORE::CString( names[ r ] ) + "/props/sheet.gltf", written ) );
            const CORE::CDataNode* meshes = written.FindChild( "meshes" );
            ASSERT_TRUE( GUCEF_NULL != meshes && GUCEF_NULL != meshes->GetFirstChild() );
            triangles[ r ] = meshes->GetFirstChild()->GetAttributeValue( "triangles" ).AsUInt32();
        }
        ASSERT_TRUE( messages[ 0 ].IsNULLOrEmpty() && !messages[ 1 ].IsNULLOrEmpty() && !messages[ 2 ].IsNULLOrEmpty() );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLI reduction: " << messages[ 1 ] << " / " << messages[ 2 ] << ", triangles " << triangles[ 0 ] << " / " << triangles[ 1 ] << " / " << triangles[ 2 ] );
        // a quarter of the triangles with the border held, and a flat sheet that needs next to none
        ASSERT_TRUE( 3200 == triangles[ 0 ] && triangles[ 1 ] > 700 && triangles[ 1 ] <= 800 && triangles[ 2 ] >= 2 && triangles[ 2 ] <= 8 );
        ASSERT_TRUE( !sourceHash.IsNULLOrEmpty() && sourceHash == vfs.GetFileHash( "work/clisimplify/src/props/sheet.stub" ) );
        // the sidecar says what was reduced, that of the whole model says nothing
        CORE::CDataNode reducedSidecar, wholeSidecar;
        ASSERT_TRUE( CCanonicalJson::Load( CConversionSidecar::GetPath( "work/clisimplify/part", "props/sheet.stub" ), reducedSidecar ) );
        ASSERT_TRUE( CCanonicalJson::Load( CConversionSidecar::GetPath( "work/clisimplify/whole", "props/sheet.stub" ), wholeSidecar ) );
        const CORE::CDataNode* extras = reducedSidecar.FindChild( "extras" );
        const CORE::CDataNode* list = GUCEF_NULL == extras ? GUCEF_NULL : extras->FindChild( CSimplifyMeshesPostProcessor::ExtrasName );
        ASSERT_TRUE( GUCEF_NULL != list && GUCEF_NULL != list->GetFirstChild() );
        if ( GUCEF_NULL != list && GUCEF_NULL != list->GetFirstChild() )
        {
            const CORE::CDataNode& made = *list->GetFirstChild();
            ASSERT_TRUE( 3200 == made.GetAttributeValue( "sourceTriangles" ).AsUInt32() && triangles[ 1 ] == made.GetAttributeValue( "triangles" ).AsUInt32() );
            ASSERT_TRUE( messages[ 1 ] == made.GetAttributeValue( "result" ).AsString() );
        }
        extras = wholeSidecar.FindChild( "extras" );
        ASSERT_TRUE( GUCEF_NULL == extras || GUCEF_NULL == extras->FindChild( CSimplifyMeshesPostProcessor::ExtrasName ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CLI: one source with an importer and a licence record runs as a pack of its own" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        WriteStandardPack( "clisingle", CORE::CString::Empty );
        const CORE::CString outFolder = WorkDiskPath( "clisingle/cooked" );
        CCommandLine commandLine;
        commandLine.Add( "--mount" ).Add( "single=" + WorkDiskPath( "clisingle/src" ) ).Add( "--input" ).Add( "single/props/crate.stub" )
                   .Add( "--importer" ).Add( "stub" ).Add( "--licence" ).Add( WorkDiskPath( "clisingle/licences/rec.licence.json" ) )
                   .Add( "--out" ).Add( outFolder ).Add( "--cook" ).Add( "stubcook" );
        CConversionReport report;
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( commandLine, &report ) );
        ASSERT_TRUE( "crate" == report.GetPackId() && "rec" == report.GetLicenceRecordId() && 1 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( outFolder, "intermediate/crate.gltf" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( outFolder, "crate/crate.mesh" ) ) );
        ASSERT_FALSE( VFS::CVfsGlobal::Instance()->GetVfs().IsMountedArchive( "single" ) );

        // an intermediate folder of its own
        const CORE::CString interFolder = WorkDiskPath( "clisingle/inter" );
        commandLine.Add( "--intermediate" ).Add( interFolder ).Add( "--pack" ).Add( "single" );
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( commandLine, &report ) );
        ASSERT_TRUE( "single" == report.GetPackId() && CORE::FileExists( CORE::CombinePath( interFolder, "crate.gltf" ) ) );

        // an importer that is not there fails, a licence record that is not there is a config error
        CCommandLine noImporter;
        noImporter.Add( "--mount" ).Add( "single=" + WorkDiskPath( "clisingle/src" ) ).Add( "--input" ).Add( "single/props/crate.stub" )
                  .Add( "--importer" ).Add( "nosuchimporter" ).Add( "--licence" ).Add( WorkDiskPath( "clisingle/licences/rec.licence.json" ) ).Add( "--out" ).Add( outFolder );
        ASSERT_TRUE( CAssetConverterApp::ExitFailures == RunCommandLine( noImporter ) );
        CCommandLine noLicence;
        noLicence.Add( "--input" ).Add( "single/props/crate.stub" ).Add( "--importer" ).Add( "stub" ).Add( "--licence" ).Add( WorkDiskPath( "clisingle/none.licence.json" ) ).Add( "--out" ).Add( outFolder );
        ASSERT_TRUE( CAssetConverterApp::ExitConfig == RunCommandLine( noLicence ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CLI: --mount takes [<mount point>=]<folder>; a folder whose path contains '=' mounts with and without a mount point" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        WriteStandardPack( "cli=eq", CORE::CString::Empty );
        const CORE::CString source = WorkDiskPath( "cli=eq/src" );
        const CORE::CString outFolder = WorkDiskPath( "cli=eq/cooked" );

        // no mount point: the text before the first '=' holds a path separator, so it is all folder, mounted by its last directory name
        CCommandLine plain;
        plain.Add( "--mount" ).Add( source ).Add( "--input" ).Add( "src/props/crate.stub" ).Add( "--importer" ).Add( "stub" )
             .Add( "--licence" ).Add( WorkDiskPath( "cli=eq/licences/rec.licence.json" ) ).Add( "--out" ).Add( outFolder );
        CConversionReport report;
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( plain, &report ) );
        ASSERT_TRUE( 1 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) );

        // a mount point before the first '=', the rest is the folder, '=' included
        CCommandLine named;
        named.Add( "--mount" ).Add( "eqpoint=" + source ).Add( "--input" ).Add( "eqpoint/props/crate.stub" ).Add( "--importer" ).Add( "stub" )
             .Add( "--licence" ).Add( WorkDiskPath( "cli=eq/licences/rec.licence.json" ) ).Add( "--out" ).Add( WorkDiskPath( "cli=eq/cooked_named" ) );
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( named, &report ) );
        ASSERT_TRUE( 1 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) );
        ASSERT_FALSE( VFS::CVfsGlobal::Instance()->GetVfs().IsMountedArchive( "eqpoint" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CLI: --dry-run, --only, --validate-only and --cook-only, and the exit code of a locked intermediate" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        WriteStandardPack( "climodes", CORE::CString::Empty );
        const CORE::CString manifestFile = WorkDiskPath( "climodes/pack.assetpack.json" );
        const CORE::CString planFile = WorkDiskPath( "climodes/reports/plan.json" );

        // a dry run: the plan, nothing else
        CCommandLine dryRun;
        dryRun.Add( "--manifest" ).Add( manifestFile ).Add( "--dry-run" ).Add( "--report" ).Add( planFile );
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( dryRun ) );
        ASSERT_TRUE( CORE::FileExists( planFile ) && !CORE::DirExists( WorkDiskPath( "climodes/intermediate" ) ) && !CORE::DirExists( WorkDiskPath( "climodes/out" ) ) );
        CCommandLine parsedDryRun;
        parsedDryRun.Add( "--manifest" ).Add( manifestFile ).Add( "--dry-run" ).Add( "--only" ).Add( "props/rock*" ).Add( "--only" ).Add( "props/crate.stub" ).Add( "--validate-only" );
        {
            CAssetConverterApp app( parsedDryRun.GetCount(), parsedDryRun.GetArguments() );
            ASSERT_TRUE( app.ParseCommandLine() && app.IsDryRun() && 2 == app.GetOptions().assetGlobs.size() && PIPELINEMODE_VALIDATE_ONLY == app.GetOptions().mode );
        }

        // validate-only writes nothing without a report file
        CCommandLine validate;
        validate.Add( "--manifest" ).Add( manifestFile ).Add( "--validate-only" );
        CConversionReport report;
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( validate, &report ) );
        ASSERT_TRUE( PIPELINEMODE_VALIDATE_ONLY == report.GetMode() && !CORE::DirExists( WorkDiskPath( "climodes/intermediate" ) ) );

        // one asset only
        CCommandLine only;
        only.Add( "--manifest" ).Add( manifestFile ).Add( "--only" ).Add( "props/rock.stub" );
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( only, &report ) );
        ASSERT_TRUE( GUCEF_NULL != report.FindEntry( "props/rock.stub" ) && GUCEF_NULL == report.FindEntry( "props/crate.stub" ) );

        // all, then cook-only
        CCommandLine all;
        all.Add( "--manifest" ).Add( manifestFile );
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( all, &report ) );
        CCommandLine cookOnly;
        cookOnly.Add( "--manifest" ).Add( manifestFile ).Add( "--cook-only" );
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( cookOnly, &report ) );
        ASSERT_TRUE( PIPELINEMODE_COOK_ONLY == report.GetMode() && 2 == report.GetAssetCount( ASSETSTATUS_CACHED ) );

        // both modes at once: refused
        CCommandLine both;
        both.Add( "--manifest" ).Add( manifestFile ).Add( "--cook-only" ).Add( "--validate-only" );
        ASSERT_FALSE( Parses( both ) );

        // the intermediate locked by another run
        {
            CIntermediateLock lock( "work/climodes/intermediate" );
            ASSERT_TRUE( lock.IsHeld() );
            ASSERT_TRUE( CAssetConverterApp::ExitBusy == RunCommandLine( all, &report ) );
            ASSERT_TRUE( report.IsLocked() );
        }
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunCommandLine( all, &report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
