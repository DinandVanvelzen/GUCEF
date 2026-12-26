/*
 *  AssetWorkbenchLib_TestApp: tests of a publication to the asset store of another machine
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#include "gucefAUTH_CMemoryCredentialStore.h"
#define GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#endif /* GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#include "gucefASSETSTORE_CAssetPackProjectOperations.h"
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLICENCE_H
#include "gucefASSETSTORE_CAssetLicence.h"
#define GUCEF_ASSETSTORE_CASSETLICENCE_H
#endif /* GUCEF_ASSETSTORE_CASSETLICENCE_H ? */

#ifndef GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#include "gucefASSETSTORE_CLocalAssetStoreService.h"
#define GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#include "AssetConverterLib_CPackProjectOperations.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHER_H
#include "AssetConverterLib_CPackPublisher.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHER_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#include "AssetConverterLib_CPackPublishTransfer.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPIPELINECONVERTERHOOK_H
#include "AssetStoreConverterHook_CPipelineConverterHook.h"
#define ASSETSTORECONVERTERHOOK_CPIPELINECONVERTERHOOK_H
#endif /* ASSETSTORECONVERTERHOOK_CPIPELINECONVERTERHOOK_H ? */

#include "TestWorkbenchRemoteWorld.h"
#include "TestPackProjectSession.h"
#include "TestPackProjectRemotePublish.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

/** Ends the test case at the first failure: what follows uses the result */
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
using namespace GUCEF::ASSETWORKBENCH;

namespace {

/** The host of the store lives on the pulses of this thread, the publication runs in a task */
bool
WaitForSession( WBREMOTETEST::CRemoteWorld& world, CPackProjectSession& session, UInt32 maxMs = 120000 )
{GUCEF_TRACE;

    for ( UInt32 waited=0; waited<maxMs; waited+=5 )
    {
        world.Pump( 5 );
        session.Update();
        if ( !session.IsBusy() )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
Connect( WBREMOTETEST::CRemoteWorld& world, CWorkbenchStoreConnection& connection, AUTH::ICredentialStore& store )
{GUCEF_TRACE;

    CORE::CString code;
    CORE::CString error;
    if ( !connection.Initialize( &store ) || !world.OpenPairing( code, error ) )
        return false;
    connection.SetSettings( world.MakeConnectionSettings() );
    AUTH::CSecretString secret( code );
    if ( !connection.Pair( secret ) )
        return false;
    for ( UInt32 waited=0; waited<20000 && CWorkbenchStoreConnection::STATE_CONNECTED != connection.GetState(); waited+=5 )
        world.Pump( 5 );
    return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState();
}

/*-------------------------------------------------------------------------*/

/** Whether a folder has no folder in it */
bool
HasNoFolders( const CORE::CString& folder )
{GUCEF_TRACE;

    CORE::CFileSystemIterator entry;
    if ( !entry.FindFirst( folder ) )
        return true;
    do
    {
        const CORE::CString name = entry.GetResourceName();
        if ( entry.IsADirectory() && "." != name && ".." != name && !name.IsNULLOrEmpty() )
            return false;
    }
    while ( entry.FindNext() );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Starts a job of the service and waits for its end; false when it did not start or failed. 'message' is why */
bool
RunJob( WBREMOTETEST::CRemoteWorld& world, ASSETSTORE::CIAssetStoreService& service, const CORE::CDataNode& arguments, CORE::CString& message )
{GUCEF_TRACE;

    ASSETSTORE::CAssetPipelineRequest request;
    request.operation = ASSETSTORE::CAssetPackProjectOperations::Receive;
    request.arguments = arguments;
    ASSETSTORE::CAssetServiceResult started;
    message.Clear();
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != service.StartPipelineJob( CORE::CString::Empty, request, started ) )
    {
        message = started.message;
        return false;
    }
    ASSETSTORE::CAssetJobEntry job;
    for ( UInt32 waited=0; waited<20000 && !job.IsEnded(); waited+=20 )
    {
        world.Pump( 20 );
        service.GetJob( started.id, job );
    }
    message = job.message;
    return ASSETSTORE::ASSETJOB_STATE_DONE == job.state;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackProjectRemotePublishTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.PackProjectRemotePublish" );

    GUCEF_TESTFW_TESTCASE( "A project is published through the service of a store on another machine: once, not over other files, and with one generation kept" )
        try
        {
            LoadCommonTestPlugins();
            REQUIRE( CPackSessionBench::LoadBuildPlugins() );
            ASSETSTORECONVERTER::CPipelineConverterHook hook;
            WBREMOTETEST::CRemoteWorld world( "publish" );
            world.serverConfig.converterHook = &hook;
            CORE::CString error;
            REQUIRE( world.StartServer( error ) );
            AUTH::CMemoryCredentialStore credentials;
            CWorkbenchStoreConnection connection;
            REQUIRE( Connect( world, connection, credentials ) );
            ASSETSTORE::TAssetStoreServicePtr service = connection.GetService();
            REQUIRE( !service.IsNULL() && !service->IsInProcess() );

            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "remotepublish" ) );
            REQUIRE( bench.EditItem( "{\"action\":\"remove\",\"id\":\"cube\"}" ) && bench.EditItem( "{\"action\":\"remove\",\"id\":\"intro\"}" ) );
            bench.session.SetStore( service, GUCEF_NULL );
            CORE::CDataNode arguments( "arguments", GUCEF_DATATYPE_OBJECT );
            CORE::CString reason;
            REQUIRE( WaitForSession( world, bench.session ) && bench.session.BeginBuild( arguments, reason ) );
            REQUIRE( WaitForSession( world, bench.session ) && bench.session.GetBuildResult().IsSuccess() );

            const CORE::CString location = world.directory + "/store";
            const CORE::CString published = location + "/projects/example/";
            const CORE::CString pack = published + "packages/desktop/modern/assets.guppack";
            const CORE::CString readme = published + "sources/articles/texts/readme.txt";

            CORE::CDataNode dryRun( arguments );
            dryRun.SetAttribute( "dryRun", true );
            REQUIRE( bench.session.BeginPublish( dryRun, reason ) && WaitForSession( world, bench.session ) );
            if ( !bench.session.GetPublishResult().IsSuccess() )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectRemotePublish: " << bench.session.GetPublishResult().GetMessage() );
            REQUIRE( bench.session.GetPublishResult().IsSuccess() && !CORE::DirExists( location + "/projects/example" ) );

            REQUIRE( bench.session.BeginPublish( arguments, reason ) && WaitForSession( world, bench.session ) );
            if ( !bench.session.GetPublishResult().IsSuccess() )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectRemotePublish: " << bench.session.GetPublishResult().GetMessage() );
            REQUIRE( bench.session.GetPublishResult().IsSuccess() );
            ASSERT_TRUE( CPackProject::ReadFlag( bench.session.GetPublishResult().GetDocument(), "published", false ) );
            ASSERT_TRUE( CORE::FileExists( pack ) && CORE::FileExists( readme ) && CORE::FileExists( published + "example.packproject.json" ) && CORE::FileExists( published + "publication.json" ) );
            world.Pump( 200 );
            ASSERT_TRUE( HasNoFolders( world.directory + "/staging" ) );

            // who published it is said by the service, which knows the device
            CORE::CString licence;
            CORE::CDataNode record;
            REQUIRE( CORE::LoadTextFileAsString( published + "licence.json", licence ) && CCanonicalJson::Parse( licence, record ) );
            ASSERT_TRUE( 0 < CPackProject::ReadText( record, "owner" ).HasSubstr( "[", true ) );

            // the sources are of the disk, whose licence nobody stated: they are not passed on. Without the record nothing is
            ASSETSTORE::CLocalAssetStoreService& server = static_cast< ASSETSTORE::CLocalAssetStoreService& >( *world.serverService );
            const CORE::CString root = world.serverConfig.primaryStore.locations[ 0 ].vfsRoot;
            CORE::CString::StringSet flags;
            ASSERT_TRUE( server.GetRestrictionsOfPath( root + "/projects/example/packages/desktop/modern/assets.guppack", flags ) );
            ASSERT_TRUE( 0 < flags.count( ASSETSTORE::CAssetLicence::NoRedistribution ) && 0 < flags.count( ASSETSTORE::CAssetLicence::NoMachineLearning ) );
            REQUIRE( CORE::MoveFile( published + "licence.json", world.directory + "/licence.json", true ) );
            bool isInPack = false;
            const char* const guarded[] = { "/projects/example/publication.json", "/generations/projects/example/previous/a.txt", "/staging/publish-example/a.txt" };
            for ( size_t g=0; g<3; ++g )
            {
                ASSERT_TRUE( server.TryGetRestrictionsOfPathKept( root + guarded[ g ], flags, isInPack ) && isInPack );
                ASSERT_TRUE( 0 < flags.count( ASSETSTORE::CAssetLicence::NoRedistribution ) && 0 < flags.count( ASSETSTORE::CAssetLicence::NoMachineLearning ) );
            }
            REQUIRE( CORE::MoveFile( world.directory + "/licence.json", published + "licence.json", true ) );

            // the same once more
            REQUIRE( bench.session.BeginPublish( arguments, reason ) && WaitForSession( world, bench.session ) );
            ASSERT_TRUE( bench.session.GetPublishResult().IsSuccess() && !CPackProject::ReadFlag( bench.session.GetPublishResult().GetDocument(), "published", true ) );

            // a file that differs stays until it may be replaced
            REQUIRE( CORE::WriteStringAsTextFile( readme, "changed by hand" ) );
            REQUIRE( bench.session.BeginPublish( arguments, reason ) && WaitForSession( world, bench.session ) );
            CORE::CString text;
            ASSERT_TRUE( CPackProjectOperationResult::CodeExists == bench.session.GetPublishResult().GetCode() );
            REQUIRE( CORE::LoadTextFileAsString( readme, text ) && 0 <= text.HasSubstr( "changed by hand", true ) );
            REQUIRE( bench.session.BeginReplacingPublish( reason ) && WaitForSession( world, bench.session ) );
            ASSERT_TRUE( bench.session.GetPublishResult().IsSuccess() );
            REQUIRE( CORE::LoadTextFileAsString( readme, text ) && 0 > text.HasSubstr( "changed by hand", true ) );
            REQUIRE( CORE::LoadTextFileAsString( location + "/generations/projects/example/previous/sources/articles/texts/readme.txt", text ) && 0 <= text.HasSubstr( "changed by hand", true ) );
            world.Pump( 200 );
            ASSERT_TRUE( HasNoFolders( world.directory + "/staging" ) );

            // the generation that was replaced comes back, and again
            CORE::CDataNode restore( "arguments", GUCEF_DATATYPE_OBJECT );
            restore.SetAttribute( "restore", true );
            for ( UInt32 round=0; round<2; ++round )
            {
                REQUIRE( bench.session.BeginPublish( restore, reason ) && WaitForSession( world, bench.session ) );
                ASSERT_TRUE( bench.session.GetPublishResult().IsSuccess() && CPackProject::ReadFlag( bench.session.GetPublishResult().GetDocument(), "published", false ) );
                REQUIRE( CORE::LoadTextFileAsString( readme, text ) );
                ASSERT_TRUE( ( 0 == round ) == ( 0 <= text.HasSubstr( "changed by hand", true ) ) );
            }

            // the licence that the project states is what the store holds to
            REQUIRE( bench.Edit( "{\"set\":\"settings\",\"value\":{\"licence\":{\"name\":\"CC BY 4.0\",\"restrictions\":[\"attributionRequired\"]}}}" ) );
            REQUIRE( WaitForSession( world, bench.session ) && bench.session.BeginBuild( arguments, reason ) );
            REQUIRE( WaitForSession( world, bench.session ) && bench.session.GetBuildResult().IsSuccess() );
            CORE::CDataNode replacing( arguments );
            replacing.SetAttribute( "replace", true );
            REQUIRE( bench.session.BeginPublish( replacing, reason ) && WaitForSession( world, bench.session ) && bench.session.GetPublishResult().IsSuccess() );
            ASSERT_TRUE( server.GetRestrictionsOfPath( root + "/projects/example/packages/desktop/modern/assets.guppack", flags ) );
            ASSERT_TRUE( 1 == flags.size() && 0 < flags.count( ASSETSTORE::CAssetLicence::AttributionRequired ) );

            // a client that says itself where the content is, or who it is
            CORE::CString message;
            TPackPublishFileVector files( 1 );
            files[ 0 ].SetPath( "sources/other/first.txt" );
            files[ 0 ].SetKind( CPackPublishFile::KindSource );
            files[ 0 ].SetText( "the first" );
            REQUIRE( CPackPublisher::Measure( files, GUCEF_NULL, message ) );
            CORE::CDataNode request;
            CPackPublishTransfer::WriteRequest( "other", files, CORE::CString::StringSet(), CORE::CDataNode( "licences", GUCEF_DATATYPE_OBJECT ), true, false, request );
            request.SetAttribute( CPackPublishTransfer::ContentFolder, root + "/projects/example" );
            ASSERT_TRUE( !RunJob( world, *service, request, message ) && !CORE::DirExists( location + "/projects/other" ) );
            request.SetAttribute( "uploadId", CORE::CString( "u-nobody" ) );
            ASSERT_TRUE( !RunJob( world, *service, request, message ) && !message.IsNULLOrEmpty() && !CORE::DirExists( location + "/projects/other" ) );

            // it is a job, not a query
            ASSETSTORE::CAssetPipelineRequest query;
            query.operation = ASSETSTORE::CAssetPackProjectOperations::Receive;
            query.arguments = request;
            ASSETSTORE::CAssetServiceDocument answer;
            ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK != service->RunPipelineQuery( query, answer ) );

            bench.session.Shutdown();
            service.Unlink();
            connection.Disconnect();
            world.StopServer();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A project with very many files is published through the service" )
        try
        {
            LoadCommonTestPlugins();
            REQUIRE( CPackSessionBench::LoadBuildPlugins() );
            const UInt32 fileCount = CORE::StringToUInt32( CORE::GetEnv( "GUCEF_TEST_PUBLISH_FILES" ), 30000 );
            ASSETSTORECONVERTER::CPipelineConverterHook hook;
            WBREMOTETEST::CRemoteWorld world( "publishmany" );
            world.serverConfig.converterHook = &hook;
            CORE::CString error;
            REQUIRE( world.StartServer( error ) );
            AUTH::CMemoryCredentialStore credentials;
            CWorkbenchStoreConnection connection;
            REQUIRE( Connect( world, connection, credentials ) );
            ASSETSTORE::TAssetStoreServicePtr service = connection.GetService();
            REQUIRE( !service.IsNULL() );

            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "remotepublishmany" ) );
            REQUIRE( bench.EditItem( "{\"action\":\"remove\",\"id\":\"cube\"}" ) && bench.EditItem( "{\"action\":\"remove\",\"id\":\"intro\"}" ) );
            const CORE::CString manyFolder = bench.folder + "/profiles/many";
            REQUIRE( CORE::CreateDirs( manyFolder ) );
            for ( UInt32 f=0; f<fileCount; ++f )
                REQUIRE( CORE::WriteStringAsTextFile( manyFolder + "/a file with a name of a usual length " + CORE::UInt32ToString( f ) + ".txt", "file " + CORE::UInt32ToString( f ) ) );
            bench.session.SetStore( service, GUCEF_NULL );
            CORE::CDataNode arguments( "arguments", GUCEF_DATATYPE_OBJECT );
            CORE::CString reason;
            REQUIRE( WaitForSession( world, bench.session ) && bench.session.BeginBuild( arguments, reason ) );
            REQUIRE( WaitForSession( world, bench.session ) && bench.session.GetBuildResult().IsSuccess() );
            const UInt32 maxMs = 300000;
            for ( UInt32 pass=0; pass<2; ++pass )
            {
                REQUIRE( bench.session.BeginPublish( arguments, reason ) && WaitForSession( world, bench.session, maxMs ) );
                const CPackProjectOperationResult& result = bench.session.GetPublishResult();
                if ( !result.IsSuccess() )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectRemotePublish: " << fileCount << " files: " << result.GetMessage() );
                REQUIRE( result.IsSuccess() );
                ASSERT_TRUE( ( 0 == pass ) == CPackProject::ReadFlag( result.GetDocument(), "published", false ) );
                const CORE::CDataNode* counts = result.GetDocument().FindChild( "counts" );
                REQUIRE( GUCEF_NULL != counts );
                ASSERT_TRUE( fileCount < counts->GetAttributeValue( 0 == pass ? "new" : "same", (Int32) 0 ).AsUInt32() );
            }
            CORE::CString text;
            const CORE::CString last = CORE::UInt32ToString( fileCount - 1 );
            ASSERT_TRUE( CORE::LoadTextFileAsString( world.directory + "/store/projects/example/profiles/many/a file with a name of a usual length " + last + ".txt", text ) && "file " + last == text );
            world.Pump( 200 );
            ASSERT_TRUE( HasNoFolders( world.directory + "/staging" ) );
            bench.session.Shutdown();
            service.Unlink();
            connection.Disconnect();
            world.StopServer();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
