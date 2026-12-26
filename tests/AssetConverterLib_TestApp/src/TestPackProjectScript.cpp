/*
 *  AssetConverterLib_TestApp: Tests of the script files and the command line of the pack projects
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

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTOPERATIONS_H
#include "TestPackProjectOperations.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTOPERATIONS_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTOPERATIONS_H ? */

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTSCRIPT_H
#include "TestPackProjectScript.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTSCRIPT_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTSCRIPT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/** A step that the test cannot go on without */
#define REQUIRE( expr ) \
    do { \
        if ( !( expr ) ) \
        { \
            ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #expr, __FILE__, __LINE__ ); \
            throw 1; \
        } \
    } while ( 0 )

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

typedef CPackProjectCommandLine C;

/*-------------------------------------------------------------------------*/

/** Runs a command line on the project of a bench; words are separated by blanks, "@" at the start of one is the folder of the bench. -1 for one that is not taken */
static Int32
RunCommand( const CORE::CString& benchName, const CORE::CString& commandLine, CORE::CString& output )
{GUCEF_TRACE;

    CORE::CString::StringVector words = commandLine.ParseElements( ' ', false );
    GUCEF::vector< char* > argv;
    CORE::CString program( "test" );
    argv.push_back( const_cast< char* >( program.C_String() ) );
    for ( size_t w=0; w<words.size(); ++w )
    {
        words[ w ] = words[ w ].ReplaceSubstr( "@", WorkDiskPath( benchName ) + "/" );
        argv.push_back( const_cast< char* >( words[ w ].C_String() ) );
    }
    C command;
    CORE::CString reason;
    output.Clear();
    if ( !command.Parse( (int) argv.size(), &argv[ 0 ], reason ) )
        return -1;
    const Int32 code = command.Run( output );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Command " << commandLine << " ended with " << code << ": " << output );
    return code;
}

/*-------------------------------------------------------------------------*/

/** Stores the project of a bench after a change of it */
static bool
StoreProject( CPackOperationBench& bench )
{GUCEF_TRACE;

    CORE::CString revision;
    CORE::CString newRevision;
    TPackProjectProblemVector problems;
    CPackProject old;
    const bool isStored = CPackProjectStorage::Load( bench.GetProjectPath(), old, revision, problems ) && CPackProjectStorage::Save( bench.GetProjectPath(), bench.rig.project, revision, newRevision, problems );
    for ( size_t p=0; p<problems.size(); ++p )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Storing the project: " << problems[ p ].GetText() << " at " << problems[ p ].GetPlace() );
    return isStored;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackProjectScriptTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackProjectScript" );

    const CORE::CString projectWords = "--pack-project @example.packproject.json ";

    GUCEF_TESTFW_TESTCASE( "Script: the plugins of the steps load" )
        try
        {
            REQUIRE( CPackBuildRig::LoadPlugins() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Script: placeholders take members of earlier results with their type" )
        try
        {
            CORE::CDataNode values;
            REQUIRE( CCanonicalJson::Parse( "{\"name\":\"a b\",\"plan\":{\"count\":3,\"isDone\":false,\"list\":[{\"x\":\"first\"},{\"x\":\"second\"}],\"words\":[\"w0\",\"w1\"]}}", values ) );
            CORE::CVariant result;
            CORE::CString reason;
            ASSERT_TRUE( CPackProjectScript::Substitute( "${plan.count}", values, result, reason ) && result.IsInteger() && 3 == result.AsInt32() );
            ASSERT_TRUE( CPackProjectScript::Substitute( "${plan.isDone}", values, result, reason ) && result.IsBoolean() && !result.AsBool() );
            ASSERT_TRUE( CPackProjectScript::Substitute( "x-${name}-${plan.list.1.x}", values, result, reason ) && "x-a b-second" == result.AsString() );
            ASSERT_TRUE( CPackProjectScript::Substitute( "${plan.words.1}", values, result, reason ) && "w1" == result.AsString() );
            ASSERT_TRUE( CPackProjectScript::Substitute( "no placeholder", values, result, reason ) && "no placeholder" == result.AsString() );
            reason.Clear();
            ASSERT_TRUE( !CPackProjectScript::Substitute( "${plan.nobody}", values, result, reason ) && !reason.IsNULLOrEmpty() );
            reason.Clear();
            ASSERT_TRUE( !CPackProjectScript::Substitute( "${plan.count", values, result, reason ) && !reason.IsNULLOrEmpty() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Script: a script goes from a table to a pack, and leaves the build out when the plan finds problems" )
        try
        {
            CPackOperationBench b;
            REQUIRE( b.SetUp( "scriptrun" ) );
            const CORE::CString script = "{\"format\":\"gucef-pack-script\",\"formatVersion\":1,\"parameters\":{\"project\":\"example.packproject.json\",\"variant\":\"desktop/legacy\",\"table\":\"good.csv\"},\"steps\":["
                "{\"op\":\"packproject_csv_import\",\"with\":{\"project\":\"${project}\",\"file\":\"${table}\",\"apply\":true}},"
                "{\"op\":\"packproject_plan\",\"id\":\"plan\",\"with\":{\"project\":\"${project}\",\"variants\":[\"${variant}\"]}},"
                "{\"op\":\"packproject_build\",\"id\":\"build\",\"unless\":\"${plan.problemCount}\",\"with\":{\"project\":\"${project}\",\"variants\":[\"${variant}\"]}},"
                "{\"op\":\"packproject_verify\",\"unless\":\"${plan.problemCount}\",\"with\":{\"project\":\"${project}\",\"record\":\"${build.outputs.0.record}\"}}]}";
            REQUIRE( WriteWorkFile( "scriptrun/run.packscript.json", script ) );
            REQUIRE( WriteWorkFile( "scriptrun/good.csv", "AssetType,PackPath,SourcePath\nimage,pictures/more.dds,articles/pictures/checker.png\n" ) );
            REQUIRE( WriteWorkFile( "scriptrun/open.csv", "AssetType,PackPath,SourcePath\nimage,pictures/open.dds,\n" ) );
            CORE::CString output;
            REQUIRE( C::ExitSuccess == RunCommand( "scriptrun", "--pack-run @run.packscript.json --json", output ) );
            CORE::CDataNode answer;
            REQUIRE( CCanonicalJson::Parse( output, answer ) );
            const CORE::CDataNode* steps = answer.Search( "result/steps", '/', false );
            REQUIRE( GUCEF_NULL != steps && 4 == steps->GetNrOfDirectChildNodes() );
            const CORE::CString pack = b.rig.folder + "/build/example-base-desktop-legacy.guppack";
            REQUIRE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( pack ) );
            REQUIRE( CPackBuildRig::Mount( pack, "runpack" ) );
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( "runpack/pictures/more.dds" ) );
            CPackBuildRig::Unmount( "runpack" );

            ASSERT_TRUE( C::ExitIncomplete == RunCommand( "scriptrun", "--pack-run @run.packscript.json --set table=open.csv --json", output ) );
            REQUIRE( CCanonicalJson::Parse( output, answer ) );
            ASSERT_TRUE( 0 <= output.HasSubstr( "\"skipped\": true", true ) );
            ASSERT_TRUE( C::ExitUsage == RunCommand( "scriptrun", "--pack-run @run.packscript.json --set nobody=1", output ) );
            ASSERT_TRUE( C::ExitUnreadable == RunCommand( "scriptrun", "--pack-run @nobody.packscript.json", output ) );
            ASSERT_TRUE( C::ExitUnreadable == RunCommand( "scriptrun", "--pack-run @run.packscript.json --set table=nobody.csv", output ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Script: a step that fails stops the script unless it may, and a caller without rights changes nothing" )
        try
        {
            CPackOperationBench b;
            REQUIRE( b.SetUp( "scriptstop" ) );
            CPackProjectOperations operations( b.host );
            CPackProjectOperationRequest request;
            request.SetMayWrite( true );
            CPackProjectScript script;
            TPackProjectProblemVector problems;
            const CORE::CString head = "{\"format\":\"gucef-pack-script\",\"formatVersion\":1,\"steps\":[{\"op\":\"packproject_get\",\"with\":{\"project\":\"nobody\"}";
            const CORE::CString tail = "},{\"op\":\"packproject_items_edit\",\"with\":{\"project\":\"example\",\"apply\":true,\"operations\":[{\"action\":\"remove\",\"id\":\"box\"}]}}]}";
            const CORE::CString before = b.GetProjectText();
            CORE::CDataNode results( "results", GUCEF_DATATYPE_OBJECT );
            REQUIRE( script.Load( head + tail, problems ) );
            ASSERT_FALSE( script.Run( operations, request, results ) );
            ASSERT_TRUE( 1 == results.FindChild( "steps" )->GetNrOfDirectChildNodes() && before == b.GetProjectText() );
            CPackProjectScript lenient;
            REQUIRE( lenient.Load( head + ",\"continueOnFailure\":true" + tail, problems ) );
            CORE::CDataNode refused( "results", GUCEF_DATATYPE_OBJECT );
            request.SetMayWrite( false );
            ASSERT_FALSE( lenient.Run( operations, request, refused ) );
            ASSERT_TRUE( before == b.GetProjectText() );
            request.SetMayWrite( true );
            CORE::CDataNode done( "results", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( lenient.Run( operations, request, done ) );
            ASSERT_TRUE( 2 == done.FindChild( "steps" )->GetNrOfDirectChildNodes() && before != b.GetProjectText() );

            CPackProjectScript wrong;
            ASSERT_FALSE( wrong.Load( "{\"format\":\"gucef-pack-script\",\"formatVersion\":2,\"steps\":[]}", problems ) );
            ASSERT_FALSE( wrong.Load( "{\"format\":\"gucef-pack-script\",\"formatVersion\":1,\"steps\":[{\"op\":\"packproject_nobody\"}]}", problems ) );
            ASSERT_FALSE( wrong.Load( "not json", problems ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Command line: every verb does its work, and --json gives one document" )
        try
        {
            CPackOperationBench b;
            REQUIRE( b.SetUp( "cliverbs" ) );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            CORE::CString output;
            CORE::CDataNode answer;
            const char* const calls[] =
            {
                "--pack-validate --json",
                "--pack-build --dry-run --json",
                "--pack-build --json --out @out --cache @cache",
                "--pack-verify @out/example-base-desktop-legacy.guppack.build.json --json",
                "--pack-export-csv @items.csv --json",
                "--pack-import-csv @items.csv --dry-run --json",
                "--pack-flow checker --out @flow.png --json",
                "--pack-update --json",
                "--pack-build --locked --json --out @out --cache @cache"
            };
            for ( size_t c=0; c<sizeof( calls )/sizeof( calls[ 0 ] ); ++c )
            {
                ASSERT_TRUE( C::ExitSuccess == RunCommand( "cliverbs", projectWords + calls[ c ], output ) );
                ASSERT_TRUE( CCanonicalJson::Parse( output, answer ) && output.StartsWith( "{" ) && output.EndsWith( "\n}\n" ) );
                ASSERT_TRUE( GUCEF_NULL != answer.FindChild( "result" ) && CPackProject::ReadFlag( answer, "success", false ) );
                ASSERT_TRUE( 0 > output.HasSubstr( "pack-projects/", true ) && 0 > output.HasSubstr( "packoutput", true ) );       // the paths of the caller, not those of the VFS
            }
            ASSERT_TRUE( vfs.FileExists( "work/cliverbs/items.csv" ) && vfs.FileExists( "work/cliverbs/flow.png" ) && vfs.FileExists( "work/cliverbs/out/example-base-desktop-modern.guppack" ) );
            ASSERT_FALSE( vfs.DirExists( "work/cliverbs/build" ) );

            // the report has what --json has
            REQUIRE( C::ExitSuccess == RunCommand( "cliverbs", projectWords + "--pack-validate --report @report.json", output ) );
            ASSERT_TRUE( CCanonicalJson::Parse( ReadVfsText( "work/cliverbs/report.json" ), answer ) && GUCEF_NULL != answer.FindChild( "result" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Command line: each exit code" )
        try
        {
            CPackOperationBench b;
            REQUIRE( b.SetUp( "cliexit" ) );
            CORE::CString output;
            ASSERT_TRUE( -1 == RunCommand( "cliexit", projectWords, output ) );
            ASSERT_TRUE( -1 == RunCommand( "cliexit", projectWords + "--pack-build --nobody", output ) );
            ASSERT_TRUE( C::ExitUsage == RunCommand( "cliexit", projectWords + "--pack-build --variant nobody/x", output ) );
            ASSERT_TRUE( C::ExitUnreadable == RunCommand( "cliexit", "--pack-project @nobody.json --pack-build", output ) );
            ASSERT_TRUE( C::ExitLockedDifference == RunCommand( "cliexit", projectWords + "--pack-build --locked", output ) );
            ASSERT_TRUE( C::ExitKey == RunCommand( "cliexit", projectWords + "--pack-build --release", output ) );
            CPackProjectOperationResult busy;
            busy.SetError( CPackProjectOperationResult::CodeBusy, "busy" );
            ASSERT_TRUE( C::ExitBusy == C::GetExitCode( busy ) );

            // a step that fails: a picture that is none
            REQUIRE( WriteWorkFile( "cliexit/articles/pictures/checker.png", "not a picture" ) );
            ASSERT_TRUE( C::ExitIncomplete == RunCommand( "cliexit", projectWords + "--pack-build --variant desktop/legacy", output ) );      // it changed
            REQUIRE( b.Call( CPackProjectOperations::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"accept\",\"id\":\"checker\"}]}" ) );
            ASSERT_TRUE( C::ExitFailures == RunCommand( "cliexit", projectWords + "--pack-build --variant desktop/legacy", output ) );
            ASSERT_FALSE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( "work/cliexit/build/example-base-desktop-legacy.guppack" ) );

            // an item without its source
            REQUIRE( CORE::DeleteFile( WorkDiskPath( "cliexit/articles/pictures/checker.png" ) ) );
            ASSERT_TRUE( C::ExitIncomplete == RunCommand( "cliexit", projectWords + "--pack-build --variant desktop/legacy", output ) );
            ASSERT_TRUE( C::ExitIncomplete == RunCommand( "cliexit", projectWords + "--pack-validate", output ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Command line: a machine with a folder for the store and an empty cache makes the missing intermediates" )
        try
        {
            CPackOperationBench b;
            REQUIRE( b.SetUp( "climount" ) );
            b.rig.project.GetMounts()[ 0 ].SetKind( PACKMOUNTKIND_ASSET_STORE );
            b.rig.project.GetMounts()[ 0 ].GetPath().Clear();
            b.rig.project.GetMounts()[ 0 ].SetStoreId( "0123456789abcdef0123456789abcdef" );
            REQUIRE( StoreProject( b ) );
            CORE::CString output;
            ASSERT_TRUE( C::ExitIncomplete == RunCommand( "climount", projectWords + "--pack-build --out @out --cache @cache", output ) );
            REQUIRE( C::ExitSuccess == RunCommand( "climount", projectWords + "--pack-build --out @out --cache @cache --mount articles=@articles --json", output ) );
            ASSERT_TRUE( 0 <= output.HasSubstr( "\"convert\"", true ) );
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( "work/climount/out/example-base-desktop-legacy.guppack" ) );
            REQUIRE( C::ExitSuccess == RunCommand( "climount", projectWords + "--pack-build --out @out --cache @cache --mount articles=@articles --json", output ) );
            ASSERT_TRUE( 0 > output.HasSubstr( "\"convert\"", true ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Command line: a publication goes to a folder of a store, and replaces only when it is told to" )
        try
        {
            CPackOperationBench b;
            REQUIRE( b.SetUp( "clipublish" ) );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            const CORE::CString publish = projectWords + "--pack-publish --publish-to @store";
            const CORE::CString published = "work/clipublish/store/projects/example/";
            CORE::CString output;
            CORE::CDataNode answer;
            ASSERT_TRUE( C::ExitSuccess != RunCommand( "clipublish", publish, output ) );      // there is no such folder
            REQUIRE( vfs.CreateDir( "work/clipublish/store" ) );
            ASSERT_TRUE( C::ExitFailures == RunCommand( "clipublish", publish, output ) );     // nothing is built
            ASSERT_TRUE( C::ExitSuccess != RunCommand( "clipublish", projectWords + "--pack-publish", output ) );
            ASSERT_TRUE( -1 == RunCommand( "clipublish", projectWords + "--pack-build --publish-to @store", output ) );
            ASSERT_TRUE( -1 == RunCommand( "clipublish", projectWords + "--pack-build --replace", output ) );
            REQUIRE( C::ExitSuccess == RunCommand( "clipublish", projectWords + "--pack-build", output ) );
            REQUIRE( C::ExitSuccess == RunCommand( "clipublish", publish + " --dry-run", output ) );
            ASSERT_FALSE( vfs.DirExists( "work/clipublish/store/projects" ) );
            REQUIRE( C::ExitSuccess == RunCommand( "clipublish", publish + " --variant desktop/legacy --json", output ) );
            REQUIRE( CCanonicalJson::Parse( output, answer ) );
            ASSERT_TRUE( 0 > output.HasSubstr( "packpublish", true ) && 0 <= output.HasSubstr( "projects/example/packages/desktop/legacy/assets.guppack", true ) );
            ASSERT_TRUE( vfs.FileExists( published + "packages/desktop/legacy/assets.guppack" ) && !vfs.FileExists( published + "packages/desktop/modern/assets.guppack" ) );

            REQUIRE( b.Call( CPackProjectOperations::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"remove\",\"id\":\"readme\"}]}" ) );
            REQUIRE( C::ExitSuccess == RunCommand( "clipublish", projectWords + "--pack-build", output ) );
            ASSERT_TRUE( C::ExitRefused == RunCommand( "clipublish", publish, output ) );
            ASSERT_TRUE( 0 <= output.HasSubstr( "differs example.packproject.json", true ) );
            ASSERT_TRUE( C::ExitSuccess == RunCommand( "clipublish", publish + " --replace", output ) );
            ASSERT_TRUE( vfs.FileExists( "work/clipublish/store/generations/projects/example/previous/packages/desktop/legacy/assets.guppack" ) );

            // and back
            ASSERT_TRUE( -1 == RunCommand( "clipublish", publish + " --restore --replace", output ) && -1 == RunCommand( "clipublish", projectWords + "--pack-build --restore", output ) );
            const CORE::CString project = ReadVfsText( published + "example.packproject.json" );
            ASSERT_TRUE( C::ExitSuccess == RunCommand( "clipublish", publish + " --restore", output ) && project != ReadVfsText( published + "example.packproject.json" ) );
            ASSERT_TRUE( C::ExitSuccess == RunCommand( "clipublish", publish + " --restore", output ) && project == ReadVfsText( published + "example.packproject.json" ) );

            // a script builds and publishes
            const CORE::CString script = "{\"format\":\"gucef-pack-script\",\"formatVersion\":1,\"parameters\":{\"project\":\"example.packproject.json\"},\"steps\":["
                "{\"op\":\"packproject_build\",\"with\":{\"project\":\"${project}\"}},"
                "{\"op\":\"packproject_publish\",\"id\":\"publish\",\"with\":{\"project\":\"${project}\"}}]}";
            REQUIRE( WriteWorkFile( "clipublish/run.packscript.json", script ) && vfs.CreateDir( "work/clipublish/second" ) );
            REQUIRE( C::ExitSuccess == RunCommand( "clipublish", "--pack-run @run.packscript.json --publish-to @second --json", output ) );
            ASSERT_TRUE( vfs.FileExists( "work/clipublish/second/projects/example/packages/desktop/modern/assets.guppack" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CPackBuildRig::UnloadPlugins();
}

/*-------------------------------------------------------------------------*/
