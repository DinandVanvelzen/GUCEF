/*
 *  vfspluginPATCHER_TestApp: tests of the release view VFS plugin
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

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWINDEX_H
#include "vfspluginPATCHER_CPatcherViewIndex.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWINDEX_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWINDEX_H ? */

#include "TestPatcherViewUtils.h"
#include "TestPatcherViewRefresh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace PatcherViewTest;

typedef VFSPLUGIN::PATCHERVIEW::CPatcherViewIndex TIndex;

namespace {

/** The pointer as it is on disk, with its signature, to put back later */
struct SSavedPointer
{
    CORE::CDynamicBuffer pointer;
    CORE::CDynamicBuffer signature;

    bool Save( const CTestRepository& repository )
    {
        return ReadFileBytes( repository.GetPointerFilePath(), pointer ) &&
               ReadFileBytes( PATCHER::CRepositoryLayout::GetSignaturePath( repository.GetPointerFilePath() ), signature );
    }

    bool Restore( const CTestRepository& repository ) const
    {
        return WriteFileBytes( repository.GetPointerFilePath(), pointer ) &&
               WriteFileBytes( PATCHER::CRepositoryLayout::GetSignaturePath( repository.GetPointerFilePath() ), signature );
    }
};

/*-------------------------------------------------------------------------*/

TViewSettings
RefreshSettings( const CTestRepository& repository )
{GUCEF_TRACE;

    TViewSettings settings = repository.MakePointerSettings();
    settings.verifyInMemoryMaxBytes = 512 * 1024;
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
ContentIs( VFS::CArchive& archive, const CORE::CString& path, const CORE::CDynamicBuffer& expected )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    return ReadArchiveFile( archive, path, content ) && SameBytes( content, expected );
}

/*-------------------------------------------------------------------------*/

void
TestSwitching( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Refresh: a newer release is verified and served at once; the same pointer again changes nothing" )
    try
    {
        CTestRepository repository( "patcherview_refresh_switch" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( RefreshSettings( repository ), "patcher-test" ) );
        TLoadResult result;
        ASSERT_TRUE( TViewArchive::REFRESH_UNCHANGED == archive.Refresh( &result ) );
        ASSERT_TRUE( TLoadResult::LOADRESULT_UNCHANGED == result.code );

        // the next release: a changed file, a file gone, a file added, an executable bit set
        const CORE::CDynamicBuffer changed = TextBuffer( "hello release view, second edition" );
        ASSERT_TRUE( repository.ChangeFile( SmallFile, changed ) );
        ASSERT_TRUE( repository.RemoveFile( EmptyFile ) );
        repository.AddFile( "new/file.txt", TextBuffer( "added in release 2" ), true );
        ASSERT_TRUE( repository.Publish( 2 ) );

        // nothing changes before the refresh
        ASSERT_TRUE( 1 == archive.GetRelease()->sequence );
        ASSERT_FALSE( archive.FileExists( "new/file.txt" ) );

        ASSERT_TRUE( TViewArchive::REFRESH_SWITCHED == archive.Refresh( &result ) );
        ASSERT_TRUE( TLoadResult::LOADRESULT_OK == result.code );
        ASSERT_TRUE( 2 == archive.GetRelease()->sequence );
        ASSERT_TRUE( archive.FileExists( "new/file.txt" ) );
        ASSERT_TRUE( archive.DirExists( "new" ) );
        ASSERT_FALSE( archive.FileExists( EmptyFile ) );
        ASSERT_TRUE( ContentIs( archive, SmallFile, changed ) );
        ASSERT_TRUE( archive.GetFileSize( SmallFile ) == changed.GetDataSize() );
        ASSERT_TRUE( archive.GetFileDigest( SmallFile ).value == Sha256Hex( changed ) );
        ASSERT_TRUE( ContentIs( archive, MidFile, repository.FindFile( MidFile )->content ) );
        CORE::CResourceMetaData metaData;
        ASSERT_TRUE( archive.GetFileMetaData( "new/file.txt", metaData ) && metaData.hasIsExecutable && metaData.isExecutable );
        ASSERT_TRUE( ContentIs( archive, TIndex::ManifestDocumentPath, repository.GetLastManifestBytes() ) );
        ASSERT_TRUE( ContentIs( archive, TIndex::PointerDocumentPath, repository.GetLastPointerBytes() ) );

        ASSERT_TRUE( TViewArchive::REFRESH_UNCHANGED == archive.Refresh( &result ) );
        ASSERT_TRUE( 2 == archive.GetRelease()->sequence );

        // a jump of several sequences is a newer release like any other; a mount by the root refreshes the same way
        ASSERT_TRUE( repository.ChangeFile( SmallFile, TextBuffer( "third" ) ) );
        ASSERT_TRUE( repository.Publish( 7 ) );
        TViewArchive byRoot;
        TViewSettings rootSettings = repository.MakeRootSettings();
        ASSERT_TRUE( byRoot.LoadArchive( rootSettings, "patcher-root" ) );
        ASSERT_TRUE( TViewArchive::REFRESH_SWITCHED == archive.Refresh() );
        ASSERT_TRUE( 7 == archive.GetRelease()->sequence && 7 == byRoot.GetRelease()->sequence );
        ASSERT_TRUE( ContentIs( archive, SmallFile, TextBuffer( "third" ) ) );
        repository.AddFile( "later.txt", TextBuffer( "later" ) );
        ASSERT_TRUE( repository.Publish( 8 ) );
        ASSERT_TRUE( TViewArchive::REFRESH_SWITCHED == byRoot.Refresh() );
        ASSERT_TRUE( byRoot.FileExists( "later.txt" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Refresh: the generic Refresh() of the archive base class switches to a newer release and gives the reason of a refresh that is refused" )
    try
    {
        CTestRepository repository( "patcherview_refresh_generic" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        SSavedPointer first;
        ASSERT_TRUE( first.Save( repository ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( RefreshSettings( repository ), "patcher-test" ) );

        // called as the VFS calls it, through the base class: no new release, so the view is current
        VFS::CArchive& generic = archive;
        CORE::CString reason( "stale text" );
        ASSERT_TRUE( generic.Refresh( reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == archive.GetRelease()->sequence );

        // a newer release is switched to
        ASSERT_TRUE( repository.ChangeFile( SmallFile, TextBuffer( "generic second" ) ) );
        ASSERT_TRUE( repository.Publish( 2 ) );
        ASSERT_TRUE( generic.Refresh( reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( 2 == archive.GetRelease()->sequence );
        ASSERT_TRUE( ContentIs( archive, SmallFile, TextBuffer( "generic second" ) ) );

        // an older pointer is refused: false, with the reason of the load result, and the release served stays
        SSavedPointer second;
        ASSERT_TRUE( second.Save( repository ) );
        ASSERT_TRUE( first.Restore( repository ) );
        ASSERT_FALSE( generic.Refresh( reason ) );
        ASSERT_TRUE( !reason.IsNULLOrEmpty() );
        ASSERT_TRUE( reason == archive.GetLastLoadResult().ToString() );
        ASSERT_TRUE( 2 == archive.GetRelease()->sequence );
        ASSERT_TRUE( second.Restore( repository ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Refresh through the VFS: a newer release is changed, the same one unchanged, a pointer that is refused fails with the reason" )
    try
    {
        CTestRepository repository( "patcherview_refresh_vfs" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        SSavedPointer first;
        ASSERT_TRUE( first.Save( repository ) );

        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        VFS::CArchiveSettings archiveSettings;
        archiveSettings.SetArchiveName( "patcherview_refresh_vfs" );
        archiveSettings.SetArchiveType( TViewArchive::ArchiveTypeName );
        archiveSettings.SetArchivePath( repository.GetPointerUri() );
        archiveSettings.SetActualArchivePath( repository.GetPointerUri() );
        archiveSettings.SetMountPath( "/patcherview_refresh_vfs/" );
        archiveSettings.SetWriteableRequested( false );
        RefreshSettings( repository ).SaveToArchiveSettings( archiveSettings );
        ASSERT_TRUE( vfs.MountArchive( archiveSettings ) );

        CORE::CString reason( "stale text" );
        ASSERT_TRUE( VFS::REFRESH_UNCHANGED == vfs.RefreshArchiveWithResult( "patcherview_refresh_vfs", reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );

        ASSERT_TRUE( repository.ChangeFile( SmallFile, TextBuffer( "vfs second" ) ) );
        ASSERT_TRUE( repository.Publish( 2 ) );
        ASSERT_TRUE( VFS::REFRESH_CHANGED == vfs.RefreshArchiveWithResult( "patcherview_refresh_vfs", reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( VFS::REFRESH_UNCHANGED == vfs.RefreshArchiveWithResult( "patcherview_refresh_vfs", reason ) );
        ASSERT_TRUE( vfs.RefreshArchive( "patcherview_refresh_vfs", reason ) );

        // an older pointer is refused: the VFS says failed, with the text of the load result
        SSavedPointer second;
        ASSERT_TRUE( second.Save( repository ) );
        ASSERT_TRUE( first.Restore( repository ) );
        ASSERT_TRUE( VFS::REFRESH_FAILED == vfs.RefreshArchiveWithResult( "patcherview_refresh_vfs", reason ) );
        ASSERT_TRUE( reason.HasSubstr( "LOADRESULT_ROLLBACK" ) >= 0 );
        ASSERT_FALSE( vfs.RefreshArchive( "patcherview_refresh_vfs", reason ) );
        ASSERT_TRUE( second.Restore( repository ) );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "patcherview_refresh_vfs" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Refresh: a lower sequence and a reused one are refused, the release served stays" )
    try
    {
        CTestRepository repository( "patcherview_refresh_rollback" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        SSavedPointer first;
        ASSERT_TRUE( first.Save( repository ) );

        ASSERT_TRUE( repository.ChangeFile( SmallFile, TextBuffer( "release 2" ) ) );
        ASSERT_TRUE( repository.Publish( 2 ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( RefreshSettings( repository ), "patcher-test" ) );
        ASSERT_TRUE( 2 == archive.GetRelease()->sequence );

        // the old pointer, still validly signed, is put back: an older release is never taken
        SSavedPointer second;
        ASSERT_TRUE( second.Save( repository ) );
        ASSERT_TRUE( first.Restore( repository ) );
        TLoadResult result;
        ASSERT_TRUE( TViewArchive::REFRESH_REFUSED == archive.Refresh( &result ) );
        ASSERT_TRUE( TLoadResult::LOADRESULT_ROLLBACK == result.code && !result.reason.IsNULLOrEmpty() );
        ASSERT_TRUE( 2 == archive.GetRelease()->sequence );
        ASSERT_TRUE( ContentIs( archive, SmallFile, TextBuffer( "release 2" ) ) );
        ASSERT_TRUE( TLoadResult::LOADRESULT_ROLLBACK == archive.GetLastLoadResult().code );

        // sequence 2 again with another manifest: a sequence is never reused
        ASSERT_TRUE( repository.ChangeFile( SmallFile, TextBuffer( "another release 2" ) ) );
        ASSERT_TRUE( repository.Publish( 2 ) );
        ASSERT_TRUE( TViewArchive::REFRESH_REFUSED == archive.Refresh( &result ) );
        ASSERT_TRUE( TLoadResult::LOADRESULT_ROLLBACK == result.code );
        ASSERT_TRUE( ContentIs( archive, SmallFile, TextBuffer( "release 2" ) ) );

        // the pointer of sequence 2 that was served, re-signed: the same release, nothing to do
        ASSERT_TRUE( second.Restore( repository ) );
        ASSERT_TRUE( TViewArchive::REFRESH_UNCHANGED == archive.Refresh( &result ) );

        // a new release after all that is taken
        ASSERT_TRUE( repository.Publish( 3 ) );
        ASSERT_TRUE( TViewArchive::REFRESH_SWITCHED == archive.Refresh( &result ) );
        ASSERT_TRUE( ContentIs( archive, SmallFile, TextBuffer( "another release 2" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Refresh: a newer release that does not verify is not taken, the release served stays" )
    try
    {
        CTestRepository repository( "patcherview_refresh_fail" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( RefreshSettings( repository ), "patcher-test" ) );
        TLoadResult result;

        // a pointer changed after signing
        ASSERT_TRUE( repository.ChangeFile( SmallFile, TextBuffer( "release 2" ) ) );
        ASSERT_TRUE( repository.Publish( 2 ) );
        ASSERT_TRUE( CorruptFileByte( repository.GetPointerFilePath(), 10 ) );
        ASSERT_TRUE( TViewArchive::REFRESH_FAILED == archive.Refresh( &result ) );
        ASSERT_TRUE( TLoadResult::LOADRESULT_SIGNATURE_REFUSED == result.code );
        ASSERT_TRUE( 1 == archive.GetRelease()->sequence );
        ASSERT_TRUE( ContentIs( archive, SmallFile, TextBuffer( "hello release view" ) ) );

        // a manifest that is not there
        ASSERT_TRUE( repository.Publish( 2 ) );
        ASSERT_TRUE( CORE::DeleteFile( repository.GetLastManifestFilePath() ) );
        ASSERT_TRUE( TViewArchive::REFRESH_FAILED == archive.Refresh( &result ) );
        ASSERT_TRUE( TLoadResult::LOADRESULT_FETCH_FAILED == result.code );
        ASSERT_TRUE( 1 == archive.GetRelease()->sequence );

        // a manifest that expired
        CTestRepository::SPublishOptions expired;
        expired.createdUtc = 1000000;
        expired.expiresUtc = 2000000;
        ASSERT_TRUE( repository.Publish( 2, expired ) );
        ASSERT_TRUE( TViewArchive::REFRESH_FAILED == archive.Refresh( &result ) );
        ASSERT_TRUE( TLoadResult::LOADRESULT_EXPIRED == result.code );
        ASSERT_TRUE( 1 == archive.GetRelease()->sequence );
        ASSERT_TRUE( archive.FileExists( EmptyFile ) );

        // a pointer that is not there
        ASSERT_TRUE( CORE::DeleteFile( repository.GetPointerFilePath() ) );
        ASSERT_TRUE( TViewArchive::REFRESH_FAILED == archive.Refresh( &result ) );
        ASSERT_TRUE( TLoadResult::LOADRESULT_FETCH_FAILED == result.code );

        // and then a good one
        ASSERT_TRUE( repository.Publish( 2 ) );
        ASSERT_TRUE( TViewArchive::REFRESH_SWITCHED == archive.Refresh( &result ) );
        ASSERT_TRUE( ContentIs( archive, SmallFile, TextBuffer( "release 2" ) ) );

        // a view that is not loaded has nothing to refresh
        archive.UnloadArchive();
        ASSERT_TRUE( TViewArchive::REFRESH_FAILED == archive.Refresh( &result ) );
        ASSERT_TRUE( TLoadResult::LOADRESULT_NOT_SUPPORTED == result.code );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestOpenFiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Refresh: a file that is open when its content changes fails as changed, an unchanged open file reads on" )
    try
    {
        CTestRepository repository( "patcherview_refresh_open" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        const CORE::CDynamicBuffer oldMid = repository.FindFile( MidFile )->content;
        const CORE::CDynamicBuffer range = repository.FindFile( RangeFile )->content;

        TESTFW::CScopedTestDir cacheDir( "patcherview_refresh_cache" );
        for ( UInt32 withCache=0; withCache<2; ++withCache )
        {
            if ( 1 == withCache )
            {
                // the same again with a block cache, from release 1
                repository.ChangeFile( MidFile, oldMid );
                ASSERT_TRUE( repository.Publish( 10 ) );
            }
            TViewSettings settings = RefreshSettings( repository );
            if ( 1 == withCache )
                settings.blockCacheFolder = cacheDir.GetPath();
            TViewArchive archive;
            ASSERT_TRUE( archive.LoadArchive( settings, "patcher-test" ) );
            const UInt64 firstSequence = archive.GetRelease()->sequence;

            VFS::TBasicVfsResourcePtr changing = archive.GetFile( MidFile );
            VFS::TBasicVfsResourcePtr steady = archive.GetFile( RangeFile );
            ASSERT_TRUE( !changing.IsNULL() && !steady.IsNULL() );
            if ( changing.IsNULL() || steady.IsNULL() )
                continue;
            UInt8 chunk[ 1000 ];
            ASSERT_TRUE( 1000 == changing->GetAccess()->Read( chunk, 1, 1000 ) && SameBytes( oldMid, 0, chunk, 1000 ) );
            ASSERT_TRUE( 1000 == steady->GetAccess()->Read( chunk, 1, 1000 ) && SameBytes( range, 0, chunk, 1000 ) );

            // the next release changes MidFile and keeps RangeFile
            const CORE::CDynamicBuffer newMid = MakeContent( 100 + withCache, 300000 );
            ASSERT_TRUE( repository.ChangeFile( MidFile, newMid ) );
            ASSERT_TRUE( repository.Publish( firstSequence + 1 ) );
            ASSERT_TRUE( TViewArchive::REFRESH_SWITCHED == archive.Refresh() );

            // past the first block: bytes of the old content that are not held any more
            ASSERT_TRUE( 0 == changing->GetAccess()->Setpos( 280000 ) );
            ASSERT_TRUE( 0 == changing->GetAccess()->Read( chunk, 1, 1000 ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED == GetAccessResult( changing->GetAccess() ).result );
            // and it stays failed
            ASSERT_TRUE( 0 == changing->GetAccess()->Setpos( 0 ) );
            ASSERT_TRUE( 0 == changing->GetAccess()->Read( chunk, 1, 1000 ) );

            // the file that did not change reads on, also bytes it never read before
            ASSERT_TRUE( 0 == steady->GetAccess()->Setpos( 600000 ) );
            ASSERT_TRUE( 1000 == steady->GetAccess()->Read( chunk, 1, 1000 ) && SameBytes( range, 600000, chunk, 1000 ) );

            // opened again: the new content
            ASSERT_TRUE( ContentIs( archive, MidFile, newMid ) );
            archive.UnloadArchive();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPatcherViewRefreshTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "vfspluginPATCHER.Refresh" );

    TestSwitching();
    TestOpenFiles();
}

/*-------------------------------------------------------------------------*/
