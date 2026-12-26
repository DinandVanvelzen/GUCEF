/*
 *  AssetConverterLib_TestApp: Tests of the publication of pack projects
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

#ifndef ASSETCONVERTERLIB_CINTERMEDIATELOCK_H
#include "AssetConverterLib_CIntermediateLock.h"
#define ASSETCONVERTERLIB_CINTERMEDIATELOCK_H
#endif /* ASSETCONVERTERLIB_CINTERMEDIATELOCK_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#include "AssetConverterLib_CPackBuildMountDescription.h"
#define ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRUN_H
#include "AssetConverterLib_CPackBuildRun.h"
#define ASSETCONVERTERLIB_CPACKBUILDRUN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRUN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHFILE_H
#include "AssetConverterLib_CPackPublishFile.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHFILE_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHFILE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#include "AssetConverterLib_CPackPublishLayout.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHER_H
#include "AssetConverterLib_CPackPublisher.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHER_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#include "AssetConverterLib_CPackPublishTransfer.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H ? */

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTOPERATIONS_H
#include "TestPackProjectOperations.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTOPERATIONS_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTOPERATIONS_H ? */

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTPUBLISH_H
#include "TestPackProjectPublish.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTPUBLISH_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTPUBLISH_H ? */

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

/*-------------------------------------------------------------------------*/

static VFS::CVFS&
GetVfs( void )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs();
}

/*-------------------------------------------------------------------------*/

/** A bench with a storage location beside the project, and the paths in it */
class CPublishBench : public CPackOperationBench
{
    public:

    CORE::CString store;
    CORE::CString publication;
    CORE::CString generations;

    CPublishBench( void )
        : CPackOperationBench()
        , store()
        , publication()
        , generations()
    {GUCEF_TRACE;

    }

    ~CPublishBench()
    {GUCEF_TRACE;

    }

    bool SetUpStore( const CORE::CString& name )
    {GUCEF_TRACE;

        if ( !SetUp( name ) )
            return false;
        store = rig.folder + "/store";
        publication = store + "/projects/example/";
        generations = store + "/generations/projects/example/";
        host.SetPublishFolder( store );
        return GetVfs().CreateDir( store );
    }

    bool HasPublished( const CORE::CString& path ) const {GUCEF_TRACE; return GetVfs().FileExists( publication + path ); }

    CORE::CString GetSnapshot( void ) const
    {GUCEF_TRACE;

        CORE::CDataNode files( "files", GUCEF_DATATYPE_OBJECT );
        CPackBuildRig::ReadFolder( store, files );
        return CCanonicalJson::ToJson( files );
    }

    /** The files of the project in the store without the list of them, in which a file that was changed by hand gets its own digest */
    CORE::CString GetPublication( void ) const
    {GUCEF_TRACE;

        CORE::CDataNode files( "files", GUCEF_DATATYPE_OBJECT );
        CPackBuildRig::ReadFolder( store + "/projects", files );
        files.DelAttribute( "/" + publication + "publication.json" );
        return CCanonicalJson::ToJson( files );
    }

    CORE::CString GetLicenceText( void ) const {GUCEF_TRACE; return ReadVfsText( publication + "licence.json" ); }

    /** Of the licence record, with commas */
    CORE::CString GetRestrictions( void ) const
    {GUCEF_TRACE;

        CORE::CDataNode record;
        CORE::CString::StringVector restrictions;
        if ( !CCanonicalJson::Parse( GetLicenceText(), record ) )
            return "no record";
        CPackProject::ReadTextList( record, "restrictions", restrictions );
        CORE::CString text;
        for ( size_t r=0; r<restrictions.size(); ++r )
            text += ( 0 == r ? CORE::CString::Empty : CORE::CString( "," ) ) + restrictions[ r ];
        return text;
    }

    /** Of the last result */
    Int32 GetFileCount( const char* state ) const
    {GUCEF_TRACE;

        const CORE::CDataNode* counts = result.GetDocument().FindChild( "counts" );
        return GUCEF_NULL != counts ? counts->GetAttributeValue( state, (Int32) -1 ).AsInt32() : -1;
    }

    bool WasPublished( void ) const {GUCEF_TRACE; return CPackProject::ReadFlag( result.GetDocument(), "published", false ); }
};

/*-------------------------------------------------------------------------*/

/** Asks for the end as soon as the files are written */
class CCancellingObserver : public CIPackBuildObserver
{
    public:

    CCancellingObserver( void )
        : CIPackBuildObserver()
        , m_isCancelled( false )
    {GUCEF_TRACE;

    }

    virtual ~CCancellingObserver() GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; }

    virtual bool IsCancelRequested( void ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_isCancelled; }

    virtual void OnStepStateChanged( const CORE::CString& stepId, EPackBuildStepState state, const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; }

    virtual void OnProgress( UInt32 stepsDone, UInt32 stepsTotal, const CORE::CString& activity ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_isCancelled = m_isCancelled || ( stepsDone > 0 && activity.StartsWith( "Writing" ) );
    }

    private:

    bool m_isCancelled;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackProjectPublishTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackProjectPublish" );

    typedef CPackProjectOperations O;
    const CORE::CString dropReadme = "{\"apply\":true,\"operations\":[{\"action\":\"remove\",\"id\":\"readme\"}]}";
    const CORE::CString modernPack = "packages/desktop/modern/assets.guppack";
    const CORE::CString legacyPack = "packages/desktop/legacy/assets.guppack";

    GUCEF_TESTFW_TESTCASE( "Publish: the plugins of the steps load" )
        try
        {
            REQUIRE( CPackBuildRig::LoadPlugins() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Publish: the layout names the files after what the project has" )
        try
        {
            CPackProject project;
            CORE::CString path;
            CORE::CString reason;
            project.SetName( "example" );
            project.GetPacks().push_back( CPackProjectPack() );
            project.GetPacks()[ 0 ].SetId( "base" );
            CPackProjectTarget target;
            target.SetId( "desktop" );
            target.GetVariants().push_back( CPackProjectVariant() );
            target.GetVariants()[ 0 ].SetId( "modern" );
            project.GetTargets().push_back( target );
            REQUIRE( CPackPublishLayout::GetPackagePath( project, "base", "desktop", "modern", path, reason ) );
            ASSERT_TRUE( "packages/desktop/assets.guppack" == path );
            project.GetTargets()[ 0 ].GetVariants().push_back( CPackProjectVariant() );
            project.GetTargets()[ 0 ].GetVariants()[ 1 ].SetId( "legacy" );
            REQUIRE( CPackPublishLayout::GetPackagePath( project, "base", "desktop", "legacy", path, reason ) );
            ASSERT_TRUE( "packages/desktop/legacy/assets.guppack" == path );
            project.GetPacks().push_back( CPackProjectPack() );
            project.GetPacks()[ 1 ].SetId( "extra" );
            REQUIRE( CPackPublishLayout::GetPackagePath( project, "extra", "desktop", "modern", path, reason ) );
            ASSERT_TRUE( "packages/desktop/modern/extra.guppack" == path );
            ASSERT_TRUE( "location/projects/example" == CPackPublishLayout::GetProjectFolder( "location", "example" ) );
            const char* const refused[] = { "", "..", "a/b", "a\\b", "a:b", "con", "ends." };
            for ( size_t r=0; r<sizeof( refused )/sizeof( refused[ 0 ] ); ++r )
            {
                reason.Clear();
                ASSERT_TRUE( !CPackPublishLayout::IsFolderName( refused[ r ], reason ) && !reason.IsNULLOrEmpty() );
            }
            ASSERT_TRUE( CPackPublishLayout::IsFolderName( "My project 2", reason ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Publish: a project goes to the store with its packs and sources, once, and can be built again from there" )
        try
        {
            CPublishBench b;
            REQUIRE( b.SetUpStore( "pubfirst" ) );
            const CORE::CString empty = b.GetSnapshot();

            // nothing is built
            ASSERT_TRUE( b.Refuses( O::Publish, "{}", CPackProjectProblem::CodeOutput ) && empty == b.GetSnapshot() );
            REQUIRE( b.Call( O::Build, "{}" ) );
            REQUIRE( b.Call( O::Publish, "{\"dryRun\":true}" ) );
            ASSERT_TRUE( !b.WasPublished() && 0 < b.GetFileCount( "new" ) && 0 == b.GetFileCount( "differs" ) && empty == b.GetSnapshot() );

            REQUIRE( b.Call( O::Publish, "{}" ) );
            ASSERT_TRUE( b.WasPublished() && 2 == b.Count( "outputs" ) && "projects/example" == b.Text( "publication" ) && 0 == b.Number( "problemCount" ) );
            ASSERT_TRUE( GUCEF_NULL != b.Find( "outputs", "file", "projects/example/" + modernPack ) );
            const char* const files[] = { "example.packproject.json", "publication.json", "packages/desktop/modern/assets.guppack", "packages/desktop/legacy/assets.guppack", "packages/desktop/modern/assets.guppack.mount.json",
                                          "packages/desktop/modern/assets.guppack.build.json", "sources/articles/pictures/checker.png", "sources/articles/models/box.stub", "sources/articles/models/box.png",
                                          "profiles/example-desktop-2026.platformprofile.json" };
            for ( size_t f=0; f<sizeof( files )/sizeof( files[ 0 ] ); ++f )
            {
                ASSERT_TRUE( b.HasPublished( files[ f ] ) );
                if ( !b.HasPublished( files[ f ] ) )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Not published: " << files[ f ] );
            }
            ASSERT_TRUE( !GetVfs().DirExists( b.store + "/staging/publish-example" ) && !GetVfs().DirExists( b.generations + "previous" ) );
            REQUIRE( CPackBuildRig::Mount( b.publication + modernPack, "runpack" ) );
            ASSERT_TRUE( GetVfs().FileExists( "runpack/pictures/checker.dds" ) && GetVfs().FileExists( "runpack/models/box.mesh" ) );
            CPackBuildRig::Unmount( "runpack" );

            // the same once more writes nothing
            const CORE::CString first = b.GetSnapshot();
            REQUIRE( b.Call( O::Publish, "{}" ) );
            ASSERT_TRUE( !b.WasPublished() && 0 == b.GetFileCount( "new" ) && 0 == b.GetFileCount( "differs" ) && first == b.GetSnapshot() );
            REQUIRE( b.Call( O::Build, "{}" ) );
            REQUIRE( b.Call( O::Publish, "{}" ) );
            ASSERT_TRUE( !b.WasPublished() && first == b.GetSnapshot() );

            // the published project makes the same packs, without the folders it came from
            CPackOperationBench other;
            other.host.AddProjectFolder( b.store + "/projects/example" );
            other.host.SetOutputFolder( b.rig.folder + "/again" );
            other.host.SetCacheFolder( b.rig.folder + "/againcache" );
            REQUIRE( GetVfs().DeleteDir( b.rig.folder + "/articles", true ) );
            REQUIRE( other.Call( O::Build, "{\"project\":\"example.packproject.json\"}" ) );
            ASSERT_TRUE( 2 == other.Count( "outputs" ) && 0 == other.Number( "problemCount" ) );
            CORE::CDataNode entries[ 2 ];
            const CORE::CString packs[] = { b.publication + modernPack, other.GetPackPath( "desktop/modern" ) };
            for ( size_t p=0; p<2; ++p )
            {
                REQUIRE( CPackBuildRig::Mount( packs[ p ], "runpack" ) );
                CPackBuildRig::ReadFolder( "runpack", entries[ p ] );
                CPackBuildRig::Unmount( "runpack" );
            }
            ASSERT_TRUE( 0 <= CCanonicalJson::ToJson( entries[ 0 ] ).HasSubstr( "checker.dds", true ) );
            ASSERT_TRUE( CCanonicalJson::ToJson( entries[ 0 ] ) == CCanonicalJson::ToJson( entries[ 1 ] ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Publish: files that differ stay until they may be replaced, and are kept then" )
        try
        {
            CPublishBench b;
            REQUIRE( b.SetUpStore( "pubreplace" ) );
            REQUIRE( b.Call( O::Build, "{}" ) && b.Call( O::Publish, "{}" ) );
            REQUIRE( b.HasPublished( "sources/articles/texts/readme.txt" ) );
            const CORE::CString foreign = b.publication + "notes.txt";
            REQUIRE( WriteWorkFile( "pubreplace/store/projects/example/notes.txt", "of somebody else" ) );
            const CORE::CString before = b.GetSnapshot();
            const CORE::CString oldPack = CContentHash::HashFile( b.publication + modernPack );
            const CORE::CString oldProject = ReadVfsText( b.publication + "example.packproject.json" );

            // the packs are those of the project before the change
            REQUIRE( b.Call( O::ItemsEdit, dropReadme ) );
            ASSERT_TRUE( b.Refuses( O::Publish, "{\"replace\":true}", CPackProjectProblem::CodeOutput ) && before == b.GetSnapshot() );
            REQUIRE( b.Call( O::Build, "{}" ) );
            REQUIRE( b.Call( O::Publish, "{\"dryRun\":true}" ) );
            ASSERT_TRUE( 0 < b.GetFileCount( "differs" ) && 1 == b.GetFileCount( "surplus" ) && before == b.GetSnapshot() );
            ASSERT_TRUE( b.Refuses( O::Publish, "{}", CPackProjectOperationResult::CodeExists ) && before == b.GetSnapshot() );
            const CORE::CDataNode* listed = b.Find( "files", "path", modernPack );
            ASSERT_TRUE( GUCEF_NULL != listed && CPackPublishFile::StateDiffers == CPackProject::ReadText( *listed, "state" ) );

            REQUIRE( b.Call( O::Publish, "{\"replace\":true}" ) );
            ASSERT_TRUE( b.WasPublished() && "generations/projects/example/previous" == b.Text( "previous" ) );
            const CORE::CString newPack = CContentHash::HashFile( b.publication + modernPack );
            ASSERT_TRUE( oldPack != newPack && oldPack == CContentHash::HashFile( b.generations + "previous/" + modernPack ) );
            ASSERT_TRUE( oldProject == ReadVfsText( b.generations + "previous/example.packproject.json" ) );
            ASSERT_TRUE( !b.HasPublished( "sources/articles/texts/readme.txt" ) && GetVfs().FileExists( b.generations + "previous/sources/articles/texts/readme.txt" ) );
            ASSERT_TRUE( GetVfs().FileExists( b.generations + "previous/generation.json" ) && !GetVfs().FileExists( b.generations + "swap.json" ) && !GetVfs().FileExists( b.generations + "complete.json" ) );
            ASSERT_TRUE( "of somebody else" == ReadVfsText( foreign ) );

            // one generation is kept: that of the last replacement
            REQUIRE( b.Call( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"remove\",\"id\":\"box\"}]}" ) );
            REQUIRE( b.Call( O::Build, "{}" ) && b.Call( O::Publish, "{\"replace\":true}" ) );
            ASSERT_TRUE( newPack == CContentHash::HashFile( b.generations + "previous/" + modernPack ) );
            ASSERT_TRUE( !GetVfs().FileExists( b.generations + "previous/sources/articles/texts/readme.txt" ) && !GetVfs().DirExists( b.generations + "older" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Publish: a part of the packs leaves the others where they are" )
        try
        {
            CPublishBench b;
            REQUIRE( b.SetUpStore( "pubpart" ) );
            REQUIRE( b.Call( O::Build, "{}" ) );
            REQUIRE( b.Call( O::Publish, "{\"variants\":[\"desktop/legacy\"]}" ) );
            ASSERT_TRUE( 1 == b.Count( "outputs" ) && b.HasPublished( legacyPack ) && !b.HasPublished( modernPack ) );
            REQUIRE( b.Call( O::Publish, "{\"packs\":[\"base\"],\"variants\":[\"desktop/modern\"],\"replace\":true}" ) );
            ASSERT_TRUE( b.HasPublished( legacyPack ) && b.HasPublished( modernPack ) && 0 == b.GetFileCount( "surplus" ) && 0 == b.GetFileCount( "differs" ) );
            const CORE::CString list = ReadVfsText( b.publication + "publication.json" );
            ASSERT_TRUE( 0 <= list.HasSubstr( legacyPack, true ) && 0 <= list.HasSubstr( modernPack, true ) );
            ASSERT_FALSE( b.Call( O::Publish, "{\"packs\":[\"nobody\"]}" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Publish: what cannot be published is refused with its reason and writes nothing" )
        try
        {
            CPublishBench b;
            REQUIRE( b.SetUpStore( "pubrefuse" ) );
            REQUIRE( b.Call( O::Build, "{}" ) );
            const CORE::CString before = b.GetSnapshot();
            const CORE::CString pack = b.GetPackPath( "desktop/modern" );

            b.mayWrite = false;
            ASSERT_TRUE( b.Refuses( O::Publish, "{}", CPackProjectOperationResult::CodeRefused ) );
            b.mayWrite = true;
            b.host.SetPublishFolder( CORE::CString::Empty );
            ASSERT_TRUE( b.Refuses( O::Publish, "{}", CPackProjectOperationResult::CodeNotAvailable ) );
            b.host.SetPublishFolder( b.store );

            // a pack that lies over another one
            const CORE::CString description = ReadVfsText( pack + ".mount.json" );
            const CORE::CString inWork = "pubrefuse/build/" + CVfsPaths::NameOf( pack );
            REQUIRE( 0 <= description.HasSubstr( CVfsPaths::NameOf( pack ), true ) );
            REQUIRE( WriteWorkFile( inWork + ".mount.json", description.ReplaceSubstr( CVfsPaths::NameOf( pack ), "other.guppack" ) ) );
            ASSERT_FALSE( b.Call( O::Publish, "{}" ) );
            REQUIRE( WriteWorkFile( inWork + ".mount.json", description ) );

            // a source that is not what the packs were made of
            const CORE::CString readme = ReadVfsText( b.rig.folder + "/articles/texts/readme.txt" );
            REQUIRE( WriteWorkFile( "pubrefuse/articles/texts/readme.txt", "another text" ) );
            ASSERT_TRUE( b.Refuses( O::Publish, "{}", CPackProjectProblem::CodeItemChanged ) );
            REQUIRE( WriteWorkFile( "pubrefuse/articles/texts/readme.txt", readme ) );

            // a pack that is damaged
            CORE::CDynamicBuffer bytes( true );
            REQUIRE( GetVfs().LoadFile( bytes, pack ) );
            bytes.AsType< UInt8 >( 100 ) ^= 0x40;
            REQUIRE( GetVfs().StoreAsFile( pack, bytes, 0, true ) );
            ASSERT_FALSE( b.Call( O::Publish, "{}" ) );
            bytes.AsType< UInt8 >( 100 ) ^= 0x40;
            REQUIRE( GetVfs().StoreAsFile( pack, bytes, 0, true ) );
            ASSERT_TRUE( before == b.GetSnapshot() );

            // another publication of the project runs
            {
                REQUIRE( GetVfs().CreateDir( b.store + "/generations/projects/example" ) );
                const CIntermediateLock lock( b.store + "/generations/projects/example" );
                REQUIRE( lock.IsHeld() );
                ASSERT_TRUE( b.Refuses( O::Publish, "{}", CPackProjectOperationResult::CodeBusy ) && !b.HasPublished( modernPack ) );
            }

            // one that is cancelled
            CCancellingObserver observer;
            CPackProjectOperationRequest request;
            request.SetOperation( O::Publish );
            request.SetMayWrite( true );
            request.SetObserver( &observer );
            request.GetArguments().SetNodeType( GUCEF_DATATYPE_OBJECT );
            request.GetArguments().SetAttribute( "project", CORE::CString( "example" ) );
            CPackProjectOperationResult cancelled;
            ASSERT_FALSE( CPackProjectOperations( b.host ).Run( request, cancelled ) );
            ASSERT_TRUE( CPackProjectOperationResult::CodeCancelled == cancelled.GetCode() && !b.HasPublished( modernPack ) && !GetVfs().DirExists( b.store + "/staging/publish-example" ) );
            ASSERT_TRUE( b.Call( O::Publish, "{}" ) && b.HasPublished( modernPack ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Publish: a publication that was cut off is undone, or finished when its files were in place" )
        try
        {
            CPublishBench b;
            REQUIRE( b.SetUpStore( "pubcut" ) );
            REQUIRE( b.Call( O::Build, "{}" ) && b.Call( O::Publish, "{}" ) );
            const CORE::CString project = b.publication + "example.packproject.json";
            const CORE::CString before = ReadVfsText( project );

            // the project file was moved aside, a new one is there, a new source as well, and the pack was not touched yet
            REQUIRE( GetVfs().CreateDir( b.generations + "incoming" ) && GetVfs().MoveFile( project, b.generations + "incoming/example.packproject.json", false ) );
            REQUIRE( WriteWorkFile( "pubcut/store/projects/example/example.packproject.json", "half a publication" ) );
            REQUIRE( WriteWorkFile( "pubcut/store/projects/example/sources/articles/late.txt", "late" ) );
            REQUIRE( WriteWorkFile( "pubcut/store/staging/publish-example/" + modernPack, "not placed" ) );
            const CORE::CString marker = "{\"placed\":[\"example.packproject.json\",\"sources/articles/late.txt\",\"" + modernPack + "\"],\"setAside\":[\"example.packproject.json\",\"" + modernPack + "\"]}";
            REQUIRE( WriteWorkFile( "pubcut/store/generations/projects/example/swap.json", marker ) );
            REQUIRE( b.Call( O::Publish, "{}" ) );
            ASSERT_TRUE( !b.WasPublished() && before == ReadVfsText( project ) && b.HasPublished( modernPack ) && !b.HasPublished( "sources/articles/late.txt" ) );
            ASSERT_TRUE( !GetVfs().FileExists( b.generations + "swap.json" ) && !GetVfs().DirExists( b.generations + "incoming" ) && !GetVfs().DirExists( b.store + "/staging/publish-example" ) );

            // every file was in place: what they replaced becomes the previous generation
            REQUIRE( WriteWorkFile( "pubcut/store/generations/projects/example/incoming/example.packproject.json", "the project before" ) );
            REQUIRE( WriteWorkFile( "pubcut/store/generations/projects/example/incoming/generation.json", "{}" ) );
            REQUIRE( WriteWorkFile( "pubcut/store/generations/projects/example/previous/example.packproject.json", "the one before that" ) );
            REQUIRE( WriteWorkFile( "pubcut/store/generations/projects/example/swap.json", marker ) );
            REQUIRE( WriteWorkFile( "pubcut/store/generations/projects/example/complete.json", "{}" ) );
            REQUIRE( b.Call( O::Publish, "{}" ) );
            ASSERT_TRUE( !b.WasPublished() && before == ReadVfsText( project ) && "the project before" == ReadVfsText( b.generations + "previous/example.packproject.json" ) );
            ASSERT_TRUE( !GetVfs().FileExists( b.generations + "swap.json" ) && !GetVfs().FileExists( b.generations + "complete.json" ) && !GetVfs().DirExists( b.generations + "older" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Publish: the used files of every folder mount go along, and the project file names them there" )
        try
        {
            CPublishBench b;
            REQUIRE( b.SetUpStore( "pubmounts" ) );
            const CORE::CString text = "a text of another folder";
            REQUIRE( WriteWorkFile( "pubmounts/client/notes/second.txt", text ) && WriteWorkFile( "pubmounts/client/notes/unused.txt", "of no item" ) );
            REQUIRE( b.Call( O::Edit, "{\"apply\":true,\"operations\":[{\"set\":\"mount\",\"id\":\"client\",\"value\":{\"kind\":\"folder\",\"path\":\"client\"}}]}" ) );
            REQUIRE( b.Call( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"add\",\"id\":\"second\",\"item\":{\"type\":\"document\",\"link\":{\"original\":{\"mount\":\"client\",\"assetPath\":\"notes/second.txt\",\"sha256\":\"" +
                             CContentHash::HashFile( b.rig.folder + "/client/notes/second.txt" ) + "\"},\"picked\":{\"stage\":\"original\",\"path\":\"notes/second.txt\"}},"
                             "\"placements\":[{\"pack\":\"base\",\"path\":\"texts/second.txt\",\"format\":\"copy\"}]}}]}" ) );
            REQUIRE( b.Call( O::Build, "{}" ) && b.Call( O::Publish, "{}" ) );
            ASSERT_TRUE( text == ReadVfsText( b.publication + "sources/client/notes/second.txt" ) && b.HasPublished( "sources/articles/texts/readme.txt" ) );
            ASSERT_TRUE( !b.HasPublished( "sources/client/notes/unused.txt" ) );
            CPackProject published;
            CORE::CString revision;
            TPackProjectProblemVector problems;
            REQUIRE( CPackProjectStorage::Load( b.publication + "example.packproject.json", published, revision, problems ) );
            REQUIRE( 2 == published.GetMounts().size() );
            for ( size_t m=0; m<published.GetMounts().size(); ++m )
                ASSERT_TRUE( "sources/" + published.GetMounts()[ m ].GetName() == published.GetMounts()[ m ].GetPath() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Publish: what another program sends is checked before anything is written, and says who published it" )
        try
        {
            CPublishBench b;
            REQUIRE( b.SetUpStore( "pubreceive" ) );
            const CORE::CString path = "sources/client/first.txt";
            const CORE::CString content = b.rig.folder + "/content";
            REQUIRE( WriteWorkFile( "pubreceive/content/" + path, "the first" ) );
            TPackPublishFileVector files( 1 );
            files[ 0 ].SetPath( path );
            files[ 0 ].SetKind( CPackPublishFile::KindSource );
            files[ 0 ].SetSourceVfsPath( content + "/" + path );
            CORE::CString reason;
            CORE::CString code;
            REQUIRE( CPackPublisher::Measure( files, GUCEF_NULL, reason ) );
            CORE::CDataNode licences( "licence", GUCEF_DATATYPE_OBJECT );
            CPackProject::WriteTextList( licences, "restrictions", CORE::CString::StringVector( 1, "noMachineLearning" ) );
            const CORE::CString before = b.GetSnapshot();

            // paths and digests that are not those of a publication
            const char* const paths[] = { "../first.txt", "/first.txt", "sources/../../first.txt", "elsewhere/first.txt", "licence.json", "publication.json", "packages", "sources/CON/first.txt", "" };
            for ( size_t p=0; p<sizeof( paths )/sizeof( paths[ 0 ] ); ++p )
            {
                TPackPublishFileVector wrong( files );
                wrong[ 0 ].SetPath( paths[ p ] );
                CORE::CDataNode request;
                CORE::CDataNode answer;
                CPackPublishTransfer::WriteRequest( "sample", wrong, CORE::CString::StringSet(), licences, true, false, request );
                request.SetAttribute( CPackPublishTransfer::ContentFolder, content );
                const bool isRefused = !CPackPublishTransfer::Receive( request, b.store, GUCEF_NULL, answer, code, reason );
                ASSERT_TRUE( isRefused && !reason.IsNULLOrEmpty() );
                if ( !isRefused )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Not refused: " << paths[ p ] );
            }
            for ( UInt32 w=0; w<6; ++w )
            {
                TPackPublishFileVector wrong( files );
                if ( 0 == w )
                    wrong[ 0 ].SetSha256( "abc" );
                if ( 1 == w )
                    wrong[ 0 ].SetSha256( CContentHash::HashText( "another text" ) );
                if ( 2 == w )
                {
                    wrong.push_back( files[ 0 ] );
                    wrong[ 1 ].SetPath( "sources/client/First.txt" );
                }
                CORE::CDataNode request;
                CORE::CDataNode answer;
                CPackPublishTransfer::WriteRequest( 3 == w ? "../sample" : "sample", 4 == w ? TPackPublishFileVector() : wrong, CORE::CString::StringSet(), licences, true, false, request );
                if ( 5 != w )
                    request.SetAttribute( CPackPublishTransfer::ContentFolder, content );
                ASSERT_TRUE( !CPackPublishTransfer::Receive( request, b.store, GUCEF_NULL, answer, code, reason ) && !reason.IsNULLOrEmpty() );
            }
            ASSERT_TRUE( !GetVfs().FileExists( b.store + "/projects/sample/" + path ) && !GetVfs().FileExists( b.store + "/projects/sample/licence.json" ) );

            // a comparison needs no content and writes nothing; the owner stays the one of the first publication
            const char* const owners[] = { "first device", "second device" };
            for ( UInt32 o=0; o<2; ++o )
                for ( UInt32 dry=0; dry<2; ++dry )
                {
                    CORE::CDataNode request;
                    CORE::CDataNode answer;
                    CPackPublishTransfer::WriteRequest( "sample", files, CORE::CString::StringSet(), licences, false, 0 == dry, request );
                    request.SetAttribute( CPackPublishTransfer::Owner, CORE::CString( owners[ o ] ) );
                    if ( 1 == dry && 0 == o )
                        request.SetAttribute( CPackPublishTransfer::ContentFolder, content );
                    REQUIRE( CPackPublishTransfer::Receive( request, b.store, GUCEF_NULL, answer, code, reason ) );
                    TPackPublishFileVector states( files );
                    ASSERT_TRUE( CPackPublishTransfer::ReadStates( answer, states ) && ( 0 == o ? CPackPublishFile::StateNew : CPackPublishFile::StateSame ) == states[ 0 ].GetState() );
                    ASSERT_TRUE( ( 1 == dry && 0 == o ) == CPackProject::ReadFlag( answer, "published", false ) );
                    ASSERT_TRUE( ( 1 == dry || 1 == o ) == GetVfs().FileExists( b.store + "/projects/sample/" + path ) );
                }
            CORE::CDataNode record;
            REQUIRE( CCanonicalJson::Parse( ReadVfsText( b.store + "/projects/sample/licence.json" ), record ) );
            CORE::CString::StringVector restrictions;
            CPackProject::ReadTextList( record, "restrictions", restrictions );
            ASSERT_TRUE( "first device" == CPackProject::ReadText( record, "owner" ) && "sample" == CPackProject::ReadText( record, "project" ) && 1 == restrictions.size() && "noMachineLearning" == restrictions[ 0 ] );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Publish: the project says what the licence of its own files is, and without a word they are not passed on" )
        try
        {
            CPublishBench b;
            REQUIRE( b.SetUpStore( "publicence" ) );
            const CORE::CString keep = "noMachineLearning,noRedistribution";
            REQUIRE( b.Call( O::Build, "{}" ) && b.Call( O::Publish, "{}" ) );
            ASSERT_TRUE( keep == b.GetRestrictions() && 0 <= b.GetLicenceText().HasSubstr( "\"articles:\"", true ) );

            // what is no restriction, or leaves out whether there are any, is not taken for an answer
            const CORE::CString before = b.GetProjectText();
            ASSERT_FALSE( b.Call( O::Edit, "{\"apply\":true,\"operations\":[{\"set\":\"settings\",\"value\":{\"licence\":{\"restrictions\":[\"noRedistributon\"]}}}]}" ) );
            ASSERT_FALSE( b.Call( O::Edit, "{\"apply\":true,\"operations\":[{\"set\":\"settings\",\"value\":{\"licence\":{\"name\":\"CC0\"}}}]}" ) );
            ASSERT_FALSE( b.Call( O::Edit, "{\"apply\":true,\"operations\":[{\"set\":\"mount\",\"id\":\"articles\",\"value\":{\"licence\":{\"restrictions\":[\"nothing\"]}}}]}" ) );
            ASSERT_TRUE( before == b.GetProjectText() );

            // of the project, of one mount in its place, and none again
            const char* const edits[] = { "{\"set\":\"settings\",\"value\":{\"licence\":{\"name\":\"CC BY 4.0\",\"restrictions\":[\"attributionRequired\"]}}}",
                                          "{\"set\":\"mount\",\"id\":\"articles\",\"value\":{\"licence\":{\"name\":\"CC0\",\"restrictions\":[]}}}",
                                          "{\"set\":\"mount\",\"id\":\"articles\",\"value\":{\"licence\":null}},{\"set\":\"settings\",\"value\":{\"licence\":null}}" };
            const CORE::CString wanted[] = { "attributionRequired", "", keep };
            const char* const names[] = { "CC BY 4.0", "CC0", GUCEF_NULL };
            for ( size_t e=0; e<sizeof( edits )/sizeof( edits[ 0 ] ); ++e )
            {
                REQUIRE( b.Call( O::Edit, CORE::CString( "{\"apply\":true,\"operations\":[" ) + edits[ e ] + "]}" ) );
                CPackProject project;
                CORE::CString revision;
                TPackProjectProblemVector problems;
                REQUIRE( CPackProjectStorage::Load( b.GetProjectPath(), project, revision, problems ) && problems.empty() );
                ASSERT_TRUE( ( 2 != e ) == project.GetLicence().IsStated() && ( 1 == e ) == project.GetMounts()[ 0 ].GetLicence().IsStated() );
                REQUIRE( b.Call( O::Build, "{}" ) && b.Call( O::Publish, "{\"replace\":true}" ) );
                ASSERT_TRUE( wanted[ e ] == b.GetRestrictions() );
                ASSERT_TRUE( 2 == e ? before == b.GetProjectText() : 0 <= b.GetLicenceText().HasSubstr( names[ e ], true ) );
            }
            ASSERT_TRUE( before == b.GetProjectText() );

            // a text that a link has of its own is not what the project says about its files
            REQUIRE( b.Call( O::Edit, CORE::CString( "{\"apply\":true,\"operations\":[" ) + edits[ 0 ] + "]}" ) );
            CPackProject project;
            CORE::CString revision;
            TPackProjectProblemVector problems;
            REQUIRE( CPackProjectStorage::Load( b.GetProjectPath(), project, revision, problems ) && GUCEF_NULL != project.FindItem( "readme" ) );
            project.FindItem( "readme" )->GetLink().SetLicence( "of somebody else" );
            REQUIRE( CPackProjectStorage::Save( b.GetProjectPath(), project, revision, revision, problems ) );
            REQUIRE( b.Call( O::Build, "{}" ) && b.Call( O::Publish, "{\"replace\":true}" ) );
            ASSERT_TRUE( "attributionRequired,noMachineLearning,noRedistribution" == b.GetRestrictions() );
            ASSERT_TRUE( 0 <= b.GetLicenceText().HasSubstr( "of somebody else", true ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Publish: the previous generation comes back, and the present one takes its place" )
        try
        {
            CPublishBench b;
            REQUIRE( b.SetUpStore( "pubrestore" ) );
            const CORE::CString restore = "{\"restore\":true}";
            ASSERT_TRUE( b.Refuses( O::Publish, restore, CPackProjectOperationResult::CodeNotAvailable ) );
            REQUIRE( b.Call( O::Build, "{}" ) && b.Call( O::Publish, "{}" ) );
            ASSERT_TRUE( b.Refuses( O::Publish, restore, CPackProjectOperationResult::CodeNotAvailable ) );
            // the first generation has a source that somebody changed, and another licence than the second
            const CORE::CString readme = b.publication + "sources/articles/texts/readme.txt";
            REQUIRE( WriteWorkFile( "pubrestore/store/projects/example/sources/articles/texts/readme.txt", "changed by hand" ) );
            const CORE::CString first = b.GetPublication();
            REQUIRE( b.Call( O::Edit, "{\"apply\":true,\"operations\":[{\"set\":\"settings\",\"value\":{\"licence\":{\"name\":\"CC0\",\"restrictions\":[]}}}]}" ) );
            REQUIRE( b.Call( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"remove\",\"id\":\"box\"}]}" ) );
            REQUIRE( b.Call( O::Build, "{}" ) && b.Call( O::Publish, "{\"replace\":true}" ) );
            const CORE::CString second = b.GetPublication();
            const CORE::CString allOfSecond = b.GetSnapshot();
            ASSERT_TRUE( first != second && b.GetRestrictions().IsNULLOrEmpty() && "changed by hand" != ReadVfsText( readme ) );

            // it goes with no choice of packs, and a comparison writes nothing
            ASSERT_TRUE( b.Refuses( O::Publish, "{\"restore\":true,\"packs\":[\"base\"]}", CPackProjectOperationResult::CodeArguments ) );
            ASSERT_TRUE( b.Refuses( O::Publish, "{\"restore\":true,\"replace\":true}", CPackProjectOperationResult::CodeArguments ) );
            REQUIRE( b.Call( O::Publish, "{\"restore\":true,\"dryRun\":true}" ) );
            ASSERT_TRUE( !b.WasPublished() && 0 < b.GetFileCount( "differs" ) && 0 < b.GetFileCount( "new" ) && allOfSecond == b.GetSnapshot() );

            const CORE::CString project = b.GetProjectText();
            REQUIRE( b.Call( O::Publish, restore ) );
            ASSERT_TRUE( b.WasPublished() && "generations/projects/example/previous" == b.Text( "previous" ) && "changed by hand" == ReadVfsText( readme ) );
            ASSERT_TRUE( first == b.GetPublication() && 0 <= b.GetRestrictions().HasSubstr( "noRedistribution", true ) );
            ASSERT_TRUE( project == b.GetProjectText() );
            REQUIRE( CPackBuildRig::Mount( b.publication + modernPack, "runpack" ) );
            ASSERT_TRUE( GetVfs().FileExists( "runpack/models/box.mesh" ) );
            CPackBuildRig::Unmount( "runpack" );
            REQUIRE( b.Call( O::Publish, restore ) );
            ASSERT_TRUE( second == b.GetPublication() && b.GetRestrictions().IsNULLOrEmpty() );

            // a file that only the present folder has is checked
            const CORE::CString shared = "sources/articles/pictures/checker.png";
            REQUIRE( b.HasPublished( shared ) && !GetVfs().FileExists( b.generations + "previous/" + shared ) );
            REQUIRE( WriteWorkFile( "pubrestore/store/projects/example/" + shared, "another picture" ) );
            const CORE::CString damaged = b.GetSnapshot();
            ASSERT_FALSE( b.Call( O::Publish, restore ) );
            ASSERT_TRUE( damaged == b.GetSnapshot() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Publish: a pack that lies over another one goes with it, and is mounted from the store" )
        try
        {
            CPublishBench b;
            REQUIRE( b.SetUpStore( "puboverlay" ) );
            b.keySource->SetKeyFolder( WorkDiskPath( "puboverlay/keys" ) );
            REQUIRE( b.Call( O::Edit, "{\"apply\":true,\"operations\":[{\"set\":\"pack\",\"id\":\"base\",\"value\":{\"configuration\":{\"extends\":\"signed\"}}},"
                                      "{\"set\":\"pack\",\"id\":\"patch\",\"value\":{\"variants\":[\"desktop/modern\"],\"outputs\":{\"desktop/modern\":{\"packId\":\"200102030405060708090a0b0c0d0e0f\",\"generation\":2}},"
                                      "\"configuration\":{\"extends\":\"signed\",\"overlay\":{\"base\":\"" +
                                      CVfsPaths::NameOf( CPackBuildRun::MakeRecordPath( "example-base-desktop-modern.guppack" ) ) + "\"}}}}]}" ) );
            REQUIRE( b.Call( O::KeyCreate, "{\"pack\":\"base\",\"purpose\":\"signing\",\"signingKey\":\"dev-sign\",\"apply\":true}" ) );
            REQUIRE( b.Call( O::KeyCreate, "{\"pack\":\"patch\",\"purpose\":\"signing\",\"signingKey\":\"dev-sign\",\"reuse\":true,\"apply\":true}" ) );
            REQUIRE( b.Call( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"add\",\"mount\":\"articles\",\"path\":\"texts/readme.txt\",\"item\":{\"id\":\"more\","
                                           "\"placements\":[{\"pack\":\"patch\",\"path\":\"texts/more.txt\",\"format\":\"copy\"}]}}]}" ) );
            REQUIRE( b.Call( O::Build, "{}" ) && 3 == b.Count( "outputs" ) );

            // a key for the signature leaves the protection of the preset as it is
            ASSERT_TRUE( 0 > b.GetProjectText().HasSubstr( "\"protected\"", true ) );

            // it is of no use without the pack below it
            const CORE::CString empty = b.GetSnapshot();
            ASSERT_TRUE( b.Refuses( O::Publish, "{\"packs\":[\"patch\"]}", CPackProjectProblem::CodeOutput ) && empty == b.GetSnapshot() );
            REQUIRE( b.Call( O::Publish, "{}" ) && 0 == b.Number( "problemCount" ) );
            const CORE::CString folder = b.publication + "packages/desktop/modern/";
            CPackBuildMountDescription description;
            REQUIRE( description.Load( folder + "patch.guppack.mount.json" ) );
            ASSERT_TRUE( "base.guppack" == description.GetFileName() && "patch.guppack" == CPackProject::ReadText( description.GetSettings(), CPackBuildMountDescription::SettingPatches ) );
            REQUIRE( CPackBuildRig::Mount( folder + "patch.guppack", "runpack" ) );
            ASSERT_TRUE( ReadVfsText( b.rig.folder + "/articles/texts/readme.txt" ) == ReadVfsText( "runpack/texts/more.txt" ) && !GetVfs().FileExists( "runpack/pictures/checker.dds" ) );
            CPackBuildRig::Unmount( "runpack" );
            REQUIRE( CPackBuildRig::Mount( folder + "base.guppack", "runpack" ) );
            ASSERT_TRUE( GetVfs().FileExists( "runpack/pictures/checker.dds" ) && !GetVfs().FileExists( "runpack/texts/more.txt" ) );
            CPackBuildRig::Unmount( "runpack" );

            // an output that is a folder is for development
            REQUIRE( b.Call( O::Edit, "{\"apply\":true,\"operations\":[{\"remove\":\"pack\",\"id\":\"patch\"},{\"set\":\"pack\",\"id\":\"base\",\"value\":{\"configuration\":{\"extends\":\"open\",\"security\":null,\"outputKind\":\"folder\"}}}]}" ) );
            REQUIRE( b.Call( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"remove\",\"id\":\"more\"}]}" ) );
            REQUIRE( b.Call( O::Build, "{}" ) );
            ASSERT_TRUE( b.Refuses( O::Publish, "{\"replace\":true}", CPackProjectProblem::CodeOutput ) && 0 <= b.result.GetMessage().HasSubstr( "a folder is for development", true ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Publish: the list and the content of the files can come as two files, whatever their number" )
        try
        {
            CPublishBench b;
            REQUIRE( b.SetUpStore( "pubsplit" ) );
            const UInt32 fileCount = 3000;
            TPackPublishFileVector files( fileCount );
            CORE::CString content;
            for ( UInt32 f=0; f<fileCount; ++f )
            {
                files[ f ].SetPath( "sources/client/" + CORE::UInt32ToString( f ) + ".txt" );
                files[ f ].SetKind( CPackPublishFile::KindSource );
                files[ f ].SetText( 7 == f ? CORE::CString::Empty : "file " + CORE::UInt32ToString( f ) );     // one is empty
                content += files[ f ].GetText();
            }
            CORE::CString reason;
            CORE::CString code;
            REQUIRE( CPackPublisher::Measure( files, GUCEF_NULL, reason ) );
            CORE::CDataNode licences( "licence", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNode whole;
            CPackPublishTransfer::WriteRequest( "sample", files, CORE::CString::StringSet(), licences, false, false, whole );
            whole.SetAttribute( CPackPublishTransfer::ContentFolder, b.rig.folder + "/content" );
            CORE::CDataNode request( whole );
            CORE::CDataNode list;
            CPackPublishTransfer::SplitRequest( request, files, list );
            ASSERT_TRUE( GUCEF_NULL == request.FindChild( "files" ) && GUCEF_NULL != list.FindChild( "files" ) );

            // no list, content that is too short, and content of something else
            CORE::CDataNode answer;
            ASSERT_FALSE( CPackPublishTransfer::Receive( request, b.store, GUCEF_NULL, answer, code, reason ) );
            REQUIRE( WriteWorkFile( "pubsplit/content/" + CPackPublishTransfer::RequestFileName, CCanonicalJson::ToJson( list ) ) );
            const CORE::CString contents[] = { "file 0", CORE::CString( "x" ) + content.CutChars( 1, true ), content };
            for ( size_t c=0; c<3; ++c )
            {
                REQUIRE( WriteWorkFile( "pubsplit/content/" + CPackPublishTransfer::ContentFileName, contents[ c ] ) );
                answer.Clear();
                ASSERT_TRUE( ( 2 == c ) == CPackPublishTransfer::Receive( request, b.store, GUCEF_NULL, answer, code, reason ) );
                ASSERT_TRUE( ( 2 == c ) == GetVfs().FileExists( b.store + "/projects/sample/publication.json" ) );
            }
            TPackPublishFileVector states( files );
            REQUIRE( CPackPublishTransfer::ReadStates( answer, states ) && fileCount == CPackPublishTransfer::ReadCount( answer, CPackPublishFile::StateNew ) );
            ASSERT_TRUE( CPackPublishFile::StateNew == states.back().GetState() && CPackPublishTransfer::MaxListedFiles == answer.FindChild( "files" )->GetNrOfChildNodes() );
            const CORE::CString folder = b.store + "/projects/sample/sources/client/";
            ASSERT_TRUE( "file 0" == ReadVfsText( folder + "0.txt" ) && "file 2999" == ReadVfsText( folder + "2999.txt" ) && GetVfs().FileExists( folder + "7.txt" ) && 0 == GetVfs().GetFileSize( folder + "7.txt" ) );
            states.pop_back();
            ASSERT_FALSE( CPackPublishTransfer::ReadStates( answer, states ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CPackBuildRig::UnloadPlugins();
}

/*-------------------------------------------------------------------------*/
