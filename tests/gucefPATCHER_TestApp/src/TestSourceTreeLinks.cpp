/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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

#include <algorithm>

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CARCHIVESETTINGS_H
#include "gucefVFS_CArchiveSettings.h"
#define GUCEF_VFS_CARCHIVESETTINGS_H
#endif /* GUCEF_VFS_CARCHIVESETTINGS_H ? */

#ifndef GUCEF_PATCHER_CSOURCETREEWALKER_H
#include "gucefPATCHER_CSourceTreeWalker.h"
#define GUCEF_PATCHER_CSOURCETREEWALKER_H
#endif /* GUCEF_PATCHER_CSOURCETREEWALKER_H ? */

#include "TestPatcherUtils.h"
#include "TestPublisherFixture.h"
#include "TestSourceTreeLinks.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

namespace {

typedef CSourceTreeWalker TW;
typedef CReleasePublisherSettings TS;

/*-------------------------------------------------------------------------*/

bool
Has( const CORE::CString& text, const char* part )
{GUCEF_TRACE;
    return text.HasSubstr( part ) >= 0;
}

/*-------------------------------------------------------------------------*/

bool
WriteText( const CORE::CString& path, const CORE::CString& text )
{GUCEF_TRACE;
    const CORE::CString dir = CORE::StripFilename( path );
    if ( !CORE::DirExists( dir ) && !CORE::CreateDirs( dir ) )
        return false;
    CORE::CFileAccess file( path, "wb" );
    return file.IsValid() && ( text.ByteSize() <= 1 || ( text.ByteSize() - 1 ) == file.Write( text.C_String(), 1, text.ByteSize() - 1 ) );
}

/*-------------------------------------------------------------------------*/

/** Whether the platform lets the test make a symbolic link to a directory and to a file */
bool
CanMakeLinks( void )
{GUCEF_TRACE;
    static int can = -1;
    if ( can < 0 )
    {
        TESTFW::CScopedTestDir probe( "patcher_link_probe" );
        can = 0;
        if ( CORE::CreateDirs( CORE::CombinePath( probe.GetPath(), "target" ) ) )
        {
            const CORE::CString link = CORE::CombinePath( probe.GetPath(), "link" );
            can = CORE::CreateSymbolicLink( link, "target", true ) && CORE::IsSymbolicLink( link ) ? 1 : 0;
        }
    }
    return 1 == can;
}

/*-------------------------------------------------------------------------*/

bool
MakeLink( const CORE::CString& root, const CORE::CString& relativeLink, const CORE::CString& target, bool toDirectory )
{GUCEF_TRACE;
    const CORE::CString link = CORE::CombinePath( root, relativeLink.ReplaceChar( '/', GUCEF_DIRSEPCHAR ) );
    const CORE::CString dir = CORE::StripFilename( link );
    if ( !CORE::DirExists( dir ) && !CORE::CreateDirs( dir ) )
        return false;
    return CORE::CreateSymbolicLink( link, target, toDirectory );
}

/*-------------------------------------------------------------------------*/

bool
Contains( const CORE::CString::StringVector& list, const CORE::CString& entry )
{GUCEF_TRACE;
    return std::find( list.begin(), list.end(), entry ) != list.end();
}

/*-------------------------------------------------------------------------*/

const TW::SSkipped*
FindSkipped( const TW::SListing& listing, const CORE::CString& path )
{GUCEF_TRACE;
    for ( size_t i=0; i<listing.skipped.size(); ++i )
        if ( listing.skipped[ i ].path == path )
            return &listing.skipped[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CountSkipped( const TW::SListing& listing, TW::TSkipKind kind )
{GUCEF_TRACE;
    UInt32 count = 0;
    for ( size_t i=0; i<listing.skipped.size(); ++i )
        if ( listing.skipped[ i ].kind == kind )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

/**
 *  A tree of the scratch directory with the directory "source" as the tree to list:
 *
 *    source/plain.txt, source/real/x.txt, source/real/sub/y.txt
 *    source/fileLink.txt   -> plain.txt
 *    source/dirLink        -> real
 *    source/ext            -> ../outside            (outside/z.txt: a tree beside the source)
 *    source/real/up        -> ..                    (a parent: a cycle)
 *    source/real/sub/self  -> .                     (itself: a cycle)
 *    source/broken         -> nowhere
 *    source/brokenFile     -> missing.txt
 */
bool
MakeLinkedTree( const CORE::CString& root )
{GUCEF_TRACE;
    const CORE::CString source = CORE::CombinePath( root, "source" );
    return WriteText( CORE::CombinePath( source, "plain.txt" ), "plain" )                                       &&
           WriteText( CORE::CombinePath( CORE::CombinePath( source, "real" ), "x.txt" ), "x" )                  &&
           WriteText( CORE::CombinePath( CORE::CombinePath( source, "real/sub" ), "y.txt" ), "y" )              &&
           WriteText( CORE::CombinePath( CORE::CombinePath( root, "outside" ), "z.txt" ), "z" )                 &&
           MakeLink( source, "fileLink.txt", "plain.txt", false )                                               &&
           MakeLink( source, "dirLink", "real", true )                                                          &&
           MakeLink( source, "ext", "../outside", true )                                                        &&
           MakeLink( source, "real/up", "..", true )                                                            &&
           MakeLink( source, "real/sub/self", ".", true )                                                       &&
           MakeLink( source, "broken", "nowhere", true )                                                        &&
           MakeLink( source, "brokenFile", "missing.txt", false );
}

}

/*-------------------------------------------------------------------------*/

void
PerformSourceTreeLinksTests( void )
{GUCEF_TRACE;
    GUCEF_TESTFW_SUITE_SCOPE( "SourceTreeLinks" );

    GUCEF_TESTFW_TESTCASE( "the links in a path are resolved the way a file system does: relative, absolute, in a chain, with parents, and a loop is no path" )
    GUCEF_TESTFW_SKIP_IF( !CanMakeLinks(), "the platform does not let the test make symbolic links" );
    try
    {
        TESTFW::CScopedTestDir scratch( "patcher_link_resolve" );
        const CORE::CString root = scratch.GetPath();
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( root, "a/b/c" ) ) && CORE::CreateDirs( CORE::CombinePath( root, "other" ) ) );
        CORE::CString realRoot;
        ASSERT_TRUE( TW::ResolveLinks( root, realRoot ) );

        ASSERT_TRUE( MakeLink( root, "a/ln", "b", true ) );                         // relative to the directory of the link
        ASSERT_TRUE( MakeLink( root, "a/ln2", "ln/c", true ) );                     // through another link
        ASSERT_TRUE( MakeLink( root, "abs", CORE::CombinePath( realRoot, "a" ), true ) );
        ASSERT_TRUE( MakeLink( root, "other/up", "../a/b", true ) );
        ASSERT_TRUE( MakeLink( root, "loop1", "loop2", true ) && MakeLink( root, "loop2", "loop1", true ) );
        ASSERT_TRUE( MakeLink( root, "broken", "gone/away", true ) );

        const CORE::CString expected = realRoot + "/a/b/c";
        CORE::CString resolved;
        ASSERT_TRUE( TW::ResolveLinks( CORE::CombinePath( root, "a/ln2" ), resolved ) && expected == resolved );
        ASSERT_TRUE( TW::ResolveLinks( CORE::CombinePath( root, "abs/b/c" ), resolved ) && expected == resolved );
        ASSERT_TRUE( TW::ResolveLinks( CORE::CombinePath( root, "a/ln/../b/c" ), resolved ) && expected == resolved );
        ASSERT_TRUE( TW::ResolveLinks( CORE::CombinePath( root, "other/up/c" ), resolved ) && expected == resolved );
        ASSERT_TRUE( TW::ResolveLinks( CORE::CombinePath( root, "a/b/c" ), resolved ) && expected == resolved );
        ASSERT_TRUE( TW::ResolveLinks( CORE::CombinePath( root, "broken" ), resolved ) && realRoot + "/gone/away" == resolved );   // not there: still a path
        ASSERT_FALSE( TW::ResolveLinks( CORE::CombinePath( root, "loop1" ), resolved ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the listing of a tree with links: copy follows them, skip and error do not, cycles and broken links are named" )
    GUCEF_TESTFW_SKIP_IF( !CanMakeLinks(), "the platform does not let the test make symbolic links" );
    try
    {
        TESTFW::CScopedTestDir scratch( "patcher_link_listing" );
        const CORE::CString root = scratch.GetPath();
        ASSERT_TRUE( MakeLinkedTree( root ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString mount = TESTFW::UniqueTestName( "patcher_link_listing_mount" );
        ASSERT_TRUE( vfs.AddRoot( CORE::CombinePath( root, "source" ), mount, false, false, mount ) );

        // copy
        TW::SListing copy;
        ASSERT_TRUE( TW::List( vfs, mount, TS::SYMLINKS_COPY, 16, copy ) && copy.errors.empty() );
        ASSERT_TRUE( 7 == copy.files.size() );
        ASSERT_TRUE( Contains( copy.files, "plain.txt" ) && Contains( copy.files, "fileLink.txt" ) );
        ASSERT_TRUE( Contains( copy.files, "real/x.txt" ) && Contains( copy.files, "real/sub/y.txt" ) );
        ASSERT_TRUE( Contains( copy.files, "dirLink/x.txt" ) && Contains( copy.files, "dirLink/sub/y.txt" ) );
        ASSERT_TRUE( Contains( copy.files, "ext/z.txt" ) );                         // a tree outside the source, through a link
        ASSERT_TRUE( 1 == copy.linkedFiles && 2 == copy.linkedDirectories );
        ASSERT_TRUE( 4 == CountSkipped( copy, TW::SKIP_LINK_CYCLE ) && 2 == CountSkipped( copy, TW::SKIP_BROKEN_LINK ) && 6 == copy.skipped.size() );
        ASSERT_TRUE( GUCEF_NULL != FindSkipped( copy, "real/up" ) && TW::SKIP_LINK_CYCLE == FindSkipped( copy, "real/up" )->kind );
        ASSERT_TRUE( GUCEF_NULL != FindSkipped( copy, "real/sub/self" ) && GUCEF_NULL != FindSkipped( copy, "dirLink/up" ) && GUCEF_NULL != FindSkipped( copy, "dirLink/sub/self" ) );
        ASSERT_TRUE( GUCEF_NULL != FindSkipped( copy, "broken" ) && GUCEF_NULL != FindSkipped( copy, "brokenFile" ) );
        ASSERT_TRUE( Has( FindSkipped( copy, "broken" )->detail, "nowhere" ) );
        ASSERT_TRUE( 6 == copy.warnings.size() );                                   // a cycle and a broken link are warnings

        // skip
        TW::SListing skip;
        ASSERT_TRUE( TW::List( vfs, mount, TS::SYMLINKS_SKIP, 16, skip ) && skip.errors.empty() );
        ASSERT_TRUE( 3 == skip.files.size() && Contains( skip.files, "plain.txt" ) && Contains( skip.files, "real/x.txt" ) && Contains( skip.files, "real/sub/y.txt" ) );
        ASSERT_TRUE( 0 == skip.linkedFiles && 0 == skip.linkedDirectories );
        ASSERT_TRUE( 1 == CountSkipped( skip, TW::SKIP_FILE_LINK ) && 4 == CountSkipped( skip, TW::SKIP_DIRECTORY_LINK ) && 2 == CountSkipped( skip, TW::SKIP_BROKEN_LINK ) );
        ASSERT_TRUE( GUCEF_NULL != FindSkipped( skip, "dirLink" ) && GUCEF_NULL != FindSkipped( skip, "fileLink.txt" ) && GUCEF_NULL != FindSkipped( skip, "ext" ) );

        // error: every link is an error that names its path, and nothing is listed as a success
        TW::SListing error;
        ASSERT_FALSE( TW::List( vfs, mount, TS::SYMLINKS_ERROR, 16, error ) );
        bool namesFileLink = false, namesDirLink = false, namesBroken = false;
        for ( size_t i=0; i<error.errors.size(); ++i )
        {
            namesFileLink = namesFileLink || Has( error.errors[ i ], "\"fileLink.txt\"" );
            namesDirLink = namesDirLink || Has( error.errors[ i ], "\"dirLink\"" );
            namesBroken = namesBroken || Has( error.errors[ i ], "\"brokenFile\"" );
        }
        ASSERT_TRUE( namesFileLink && namesDirLink && namesBroken );

        // a mount that follows links itself lists the same files: nothing twice, nothing that goes around
        const CORE::CString followMount = TESTFW::UniqueTestName( "patcher_link_listing_follow" );
        {
            VFS::CArchiveSettings settings;
            settings.SetArchiveName( followMount );
            settings.SetArchivePath( "unused" );
            settings.SetActualArchivePath( CORE::CombinePath( root, "source" ) );
            settings.SetArchiveType( "FileSystem" );
            settings.SetMountPath( followMount );
            settings.GetArchiveSpecificSettings().Set( "followSymlinks", CORE::CVariant( "true" ) );
            ASSERT_TRUE( vfs.MountArchive( settings ) );
        }
        TW::SListing following;
        ASSERT_TRUE( TW::List( vfs, followMount, TS::SYMLINKS_COPY, 16, following ) );
        CORE::CString::StringVector a( copy.files ), b( following.files );
        std::sort( a.begin(), a.end() );
        std::sort( b.begin(), b.end() );
        ASSERT_TRUE( a == b );
        TW::SListing followingSkip;
        ASSERT_TRUE( TW::List( vfs, followMount, TS::SYMLINKS_SKIP, 16, followingSkip ) && 3 == followingSkip.files.size() );

        vfs.UnmountArchiveByName( followMount );
        vfs.UnmountArchiveByName( mount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "links in links are followed to the depth of the settings, and a deeper one is skipped with a warning" )
    GUCEF_TESTFW_SKIP_IF( !CanMakeLinks(), "the platform does not let the test make symbolic links" );
    try
    {
        TESTFW::CScopedTestDir scratch( "patcher_link_depth" );
        const CORE::CString root = scratch.GetPath();
        const CORE::CString source = CORE::CombinePath( root, "source" );
        ASSERT_TRUE( WriteText( CORE::CombinePath( CORE::CombinePath( source, "d1" ), "file1.txt" ), "1" ) );
        ASSERT_TRUE( WriteText( CORE::CombinePath( CORE::CombinePath( source, "d2" ), "file2.txt" ), "2" ) );
        ASSERT_TRUE( WriteText( CORE::CombinePath( CORE::CombinePath( source, "d3" ), "file3.txt" ), "3" ) );
        ASSERT_TRUE( MakeLink( source, "l1", "d1", true ) && MakeLink( source, "d1/l2", "../d2", true ) && MakeLink( source, "d2/l3", "../d3", true ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString mount = TESTFW::UniqueTestName( "patcher_link_depth_mount" );
        ASSERT_TRUE( vfs.AddRoot( source, mount, false, false, mount ) );

        TW::SListing deep;
        ASSERT_TRUE( TW::List( vfs, mount, TS::SYMLINKS_COPY, 16, deep ) && deep.skipped.empty() );
        ASSERT_TRUE( Contains( deep.files, "l1/l2/l3/file3.txt" ) && Contains( deep.files, "d1/l2/l3/file3.txt" ) );

        TW::SListing shallow;
        ASSERT_TRUE( TW::List( vfs, mount, TS::SYMLINKS_COPY, 2, shallow ) );
        ASSERT_TRUE( 1 == shallow.skipped.size() && TW::SKIP_LINK_TOO_DEEP == shallow.skipped[ 0 ].kind && "l1/l2/l3" == shallow.skipped[ 0 ].path );
        ASSERT_TRUE( Contains( shallow.files, "l1/l2/file2.txt" ) && !Contains( shallow.files, "l1/l2/l3/file3.txt" ) && Contains( shallow.files, "d1/l2/l3/file3.txt" ) );
        ASSERT_TRUE( 1 == shallow.warnings.size() && Has( shallow.warnings[ 0 ], "l1/l2/l3" ) );

        TW::SListing none;
        ASSERT_TRUE( TW::List( vfs, mount, TS::SYMLINKS_COPY, 0, none ) );
        ASSERT_FALSE( Contains( none.files, "l1/file1.txt" ) );
        ASSERT_TRUE( 3 == CountSkipped( none, TW::SKIP_LINK_TOO_DEEP ) );
        vfs.UnmountArchiveByName( mount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the publisher publishes links as copies by default, leaves them out with skip and stops with error; the result names what was skipped" )
    GUCEF_TESTFW_SKIP_IF( !CanMakeLinks(), "the platform does not let the test make symbolic links" );
    try
    {
        CPublisherFixture fixture( "patcher_link_publish" );
        ASSERT_TRUE( fixture.IsReady() );
        const CORE::CString root = fixture.GetRootDir();
        ASSERT_TRUE( fixture.WriteSourceFile( "plain.txt", "plain" ) && fixture.WriteSourceFile( "real/x.txt", "x" ) && fixture.WriteSourceFile( "real/sub/y.txt", "y" ) );
        ASSERT_TRUE( WriteText( CORE::CombinePath( CORE::CombinePath( root, "outside" ), "z.txt" ), "z" ) );
        const CORE::CString source = fixture.GetSourceDir();
        ASSERT_TRUE( MakeLink( source, "fileLink.txt", "plain.txt", false ) && MakeLink( source, "dirLink", "real", true ) && MakeLink( source, "ext", "../outside", true ) );
        ASSERT_TRUE( MakeLink( source, "real/up", "..", true ) && MakeLink( source, "broken", "nowhere", true ) );

        // copy, the default
        CReleasePublisherSettings settings = fixture.MakeSettings( "game.links", "copy", 1 );
        ASSERT_TRUE( TS::SYMLINKS_COPY == settings.symlinkPolicy );
        CReleasePublishResult result;
        ASSERT_TRUE( fixture.Publish( settings, result ) );
        ASSERT_TRUE( 1 == result.linkedFiles && 2 == result.linkedDirectories );
        ASSERT_TRUE( 3 == result.skipped.size() && 3 == result.warnings.size() );       // two cycles (the link to the parent, once through the link to the directory) and a broken link
        ASSERT_TRUE( GUCEF_NULL != result.manifest.FindFile( "dirLink/sub/y.txt" ) && GUCEF_NULL != result.manifest.FindFile( "ext/z.txt" ) && GUCEF_NULL != result.manifest.FindFile( "fileLink.txt" ) );
        ASSERT_TRUE( 7 == result.manifest.GetFileCount() );
        // a link and its target are one blob
        const CReleaseFileEntry* original = result.manifest.FindFile( "plain.txt" );
        const CReleaseFileEntry* linked = result.manifest.FindFile( "fileLink.txt" );
        ASSERT_TRUE( GUCEF_NULL != original && GUCEF_NULL != linked && original->sha256 == linked->sha256 && original->blob == linked->blob );
        ASSERT_TRUE( 4 == fixture.CountBlobs() );
        bool warnsAboutBrokenLink = false;
        for ( size_t w=0; w<result.warnings.size(); ++w )
            warnsAboutBrokenLink = warnsAboutBrokenLink || ( Has( result.warnings[ w ], "broken" ) && Has( result.warnings[ w ], "nowhere" ) );
        ASSERT_TRUE( warnsAboutBrokenLink );
        CRepositoryVerifier::SReport report;
        ASSERT_TRUE( fixture.VerifyRepository( true, report ) );

        // skip
        settings = fixture.MakeSettings( "game.links", "skip", 1 );
        settings.symlinkPolicy = TS::SYMLINKS_SKIP;
        ASSERT_TRUE( fixture.Publish( settings, result ) );
        ASSERT_TRUE( 3 == result.manifest.GetFileCount() && 0 == result.linkedFiles && 0 == result.linkedDirectories );
        ASSERT_TRUE( GUCEF_NULL == result.manifest.FindFile( "fileLink.txt" ) && GUCEF_NULL == result.manifest.FindFile( "dirLink/x.txt" ) );
        ASSERT_TRUE( 5 == result.skipped.size() && 1 == result.warnings.size() );      // the broken link is the one warning, the links that were left out are named without one

        // error: the publish fails, names the first link, and the pointer of a new channel is not there
        settings = fixture.MakeSettings( "game.links", "strict", 1 );
        settings.symlinkPolicy = TS::SYMLINKS_ERROR;
        ASSERT_FALSE( fixture.Publish( settings, result ) );
        bool namesLink = false;
        for ( size_t e=0; e<result.errors.size(); ++e )
            namesLink = namesLink || Has( result.errors[ e ], "\"fileLink.txt\"" ) || Has( result.errors[ e ], "\"dirLink\"" );
        ASSERT_TRUE( namesLink );
        CORE::CString pointerPath;
        ASSERT_TRUE( CRepositoryLayout::GetPointerPath( "game.links", "strict", pointerPath ) && !fixture.GetRepository().FileExists( pointerPath ) );

        // no link, no problem under error
        ASSERT_TRUE( CORE::DeleteLink( CORE::CombinePath( source, "fileLink.txt" ) ) && CORE::DeleteLink( CORE::CombinePath( source, "dirLink" ) ) );
        ASSERT_TRUE( CORE::DeleteLink( CORE::CombinePath( source, "ext" ) ) && CORE::DeleteLink( CORE::CombinePath( CORE::CombinePath( source, "real" ), "up" ) ) );
        ASSERT_FALSE( fixture.Publish( settings, result ) );                           // the broken link is an error under error
        ASSERT_TRUE( Has( result.GetFirstError(), "\"broken\"" ) && Has( result.GetFirstError(), "nowhere" ) );
        ASSERT_TRUE( CORE::DeleteLink( CORE::CombinePath( source, "broken" ) ) );
        ASSERT_TRUE( fixture.Publish( settings, result ) && 3 == result.manifest.GetFileCount() && result.skipped.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the policy of links is a setting that is written and read, and a bad one is refused" )
    try
    {
        CReleasePublisherSettings settings;
        ASSERT_TRUE( TS::SYMLINKS_COPY == settings.symlinkPolicy && TS::DefaultMaxLinkDepth == settings.maxLinkDepth );
        settings.symlinkPolicy = TS::SYMLINKS_ERROR;
        settings.maxLinkDepth = 3;
        CORE::CDataNode node;
        CORE::CDataNodeSerializableSettings serializeSettings;
        ASSERT_TRUE( settings.Serialize( node, serializeSettings ) );
        CReleasePublisherSettings back;
        ASSERT_TRUE( back.Deserialize( node, serializeSettings ) && TS::SYMLINKS_ERROR == back.symlinkPolicy && 3 == back.maxLinkDepth );
        node.SetAttribute( "symlinks", "follow" );
        ASSERT_FALSE( back.Deserialize( node, serializeSettings ) );

        TS::TSymlinkPolicy policy = TS::SYMLINKS_COPY;
        ASSERT_TRUE( TS::SymlinkPolicyFromString( "SKIP", policy ) && TS::SYMLINKS_SKIP == policy );
        ASSERT_TRUE( TS::SymlinkPolicyFromString( "error", policy ) && TS::SYMLINKS_ERROR == policy );
        ASSERT_FALSE( TS::SymlinkPolicyFromString( "", policy ) );
        ASSERT_TRUE( CORE::CString( "copy" ) == TS::SymlinkPolicyToString( TS::SYMLINKS_COPY ) );

        CORE::CString problem;
        settings = CReleasePublisherSettings();
        settings.sourcePath = "s";
        settings.repositoryPath = "r";
        settings.product = "p";
        settings.channel = "c";
        ASSERT_TRUE( settings.IsValid( problem ) );
        settings.maxLinkDepth = 0;
        ASSERT_FALSE( settings.IsValid( problem ) );
        settings.maxLinkDepth = 1;
        settings.product = "blobs";
        ASSERT_FALSE( settings.IsValid( problem ) );
        settings.product = "keys";
        ASSERT_FALSE( settings.IsValid( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
