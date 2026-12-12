/*
 *  vfspluginGIT_TestApp: tests of the git VFS plugin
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestArchiveConformance.h"
#include "vfspluginGIT_CGitArchive.h"
#include "TestGitUtils.h"
#include "TestGitGroups.h"

using namespace GUCEF;
using namespace GitTest;

namespace {

/**
 *  The archive conformance fixture of a git archive: the reference tree of the suite is committed to a repository and the tree of
 *  that commit is mounted. A read only mount does not run the cases that write; a writeable mount (a bare clone, with the writes
 *  committed on its branch) runs them. A commit changes only by another commit, so the cases that change the tree behind the
 *  archive are not run; a git tree has no empty directories (see TestPatcherConformanceTree.cpp, which the tree comes from).
 */
class CGitConformanceFixture : public CArchiveConformanceFixture
{
    public:

    CGitConformanceFixture( const CORE::CString& name, bool remote, bool writeable = false, const char* backend = "git" )
        : CArchiveConformanceFixture()
        , m_name( name )
        , m_remote( remote )
        , m_writeable( writeable )
        , m_backend( backend )
        , m_bare( GUCEF_NULL )
        , m_tree( false )
        , m_capabilities()
        , m_repo( GUCEF_NULL )
        , m_cache( GUCEF_NULL )
        , m_archive( GUCEF_NULL )
    {GUCEF_TRACE;

        m_capabilities.isWritable = writeable;
        m_capabilities.supportsDirectoryWatching = false;
        m_capabilities.hasModificationTimes = true;             // the time of the commit, for every file
        m_capabilities.modificationTimeResolutionInMs = 1000;
        m_capabilities.revisionIsWeak = false;
        m_capabilities.canMutateTree = false;                   // a commit changes only by another commit
        m_capabilities.canProvideOutsidePath = false;
        m_capabilities.supportsFileHash = false;                // object ids are not hashes of the content
        m_capabilities.fileHashIsMd5 = false;
        m_capabilities.supportsFileMetaData = true;
        m_capabilities.honoursMaxListEntries = true;
        m_capabilities.dirListHonoursIncludePath = true;
        m_capabilities.dirListRecursesIntoSubDirs = true;
        m_capabilities.dirEntriesHaveTrailingSeparator = true;
        m_capabilities.confinesPathsToArchive = true;
        m_capabilities.readHandlesRefuseWrites = true;
        m_capabilities.supportsLargeFiles = false;
        m_capabilities.storesEmptyFiles = writeable;           // a git blob can be empty
        m_capabilities.supportsPartialWrites = false;
        m_capabilities.supportsAtomicMove = false;
        m_capabilities.supportsDirOperations = false;
        m_capabilities.supportsConcurrentCallers = true;
    }

    virtual ~CGitConformanceFixture() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Teardown();
    }

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_name; }

    virtual bool Setup( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Teardown();
        m_repo = GUCEF_NEW CTestGitRepo( "vfsgit_conformance" );
        if ( !m_repo->IsUsable() )
            return false;

        const CArchiveConformanceTree::TEntryVector& entries = m_tree.GetEntries();
        for ( CArchiveConformanceTree::TEntryVector::const_iterator i = entries.begin(); i != entries.end(); ++i )
        {
            const CArchiveConformanceTree::SEntry& entry = (*i);
            if ( entry.isDirectory )
                continue;
            CORE::CDynamicBuffer content( (UInt32) entry.size, true );
            content.SetDataSize( (UInt32) entry.size );
            if ( entry.size > 0 )
                CArchiveConformanceTree::FillEntryContent( entry, 0, content.GetBufferPtr(), (UInt32) entry.size );
            if ( !m_repo->WriteFile( entry.path, content ) )
                return false;
        }
        if ( m_repo->Commit( "the reference tree" ).IsNULLOrEmpty() )
            return false;

        VFSPLUGIN::GIT::CGitSettings settings;
        settings.backend = m_backend;
        CORE::CString repositoryPath = m_repo->GetPath();
        if ( m_writeable )
        {
            // a branch that is checked out is not written to: the writes go to a bare clone
            m_bare = GUCEF_NEW TESTFW::CScopedTestDir( "vfsgit_conformance_bare" );
            repositoryPath = CORE::CombinePath( m_bare->GetPath(), "repo.git" );
            std::string branchName;
            if ( !RunGit( m_repo->GetPath(), MakeArgs( "rev-parse", "--abbrev-ref", "HEAD" ), &branchName ) ||
                 !RunGit( CORE::CString(), MakeArgs( "clone", "--quiet", "--bare", m_repo->GetPath().C_String(), repositoryPath.C_String() ) ) )
                return false;
            while ( !branchName.empty() && ::isspace( (unsigned char) branchName[ branchName.size() - 1 ] ) )
                branchName.erase( branchName.size() - 1 );
            settings.writeable = true;
            settings.branch = branchName.c_str();
        }
        if ( m_remote )
        {
            m_cache = GUCEF_NEW TESTFW::CScopedTestDir( "vfsgit_conformance_cache" );
            settings.repository = "file://" + repositoryPath;
            settings.cacheFolder = m_cache->GetPath();
        }
        else
            settings.repository = repositoryPath;

        m_archive = GUCEF_NEW VFSPLUGIN::GIT::CGitArchive();
        if ( !m_archive->LoadArchive( settings, "git-conformance" ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GitConformance: the reference tree does not mount: " << m_archive->GetLastLoadFailureReason() );
            return false;
        }
        return true;
    }

    virtual void Teardown( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_archive )
        {
            m_archive->UnloadArchive();
            GUCEF_DELETE m_archive;
            m_archive = GUCEF_NULL;
        }
        GUCEF_DELETE m_cache;
        m_cache = GUCEF_NULL;
        GUCEF_DELETE m_bare;
        m_bare = GUCEF_NULL;
        GUCEF_DELETE m_repo;
        m_repo = GUCEF_NULL;
    }

    virtual VFS::CArchive* GetArchive( void ) GUCEF_VIRTUAL_OVERRIDE { return m_archive; }
    virtual const CArchiveConformanceTree& GetTree( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_tree; }
    virtual const CArchiveConformanceCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_capabilities; }

    private:

    CORE::CString m_name;
    bool m_remote;
    bool m_writeable;
    CORE::CString m_backend;
    TESTFW::CScopedTestDir* m_bare;
    CArchiveConformanceTree m_tree;
    CArchiveConformanceCapabilities m_capabilities;
    CTestGitRepo* m_repo;
    TESTFW::CScopedTestDir* m_cache;
    VFSPLUGIN::GIT::CGitArchive* m_archive;
};

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
PerformGitConformanceTests( void )
{GUCEF_TRACE;

    if ( !IsGitAvailable() )
        return;
    {
        CGitConformanceFixture fixture( "Git: the tree of a commit of a local repository", false );
        PerformArchiveConformanceSuite( fixture );
    }
    {
        CGitConformanceFixture fixture( "Git: the tree of a commit of a remote (file://) repository, file contents fetched when read", true );
        PerformArchiveConformanceSuite( fixture );
    }

    // writeable mounts, which run the cases of writing: a bare repository and a clone of a remote, with every backend of the build
    const char* backends[] = { "git", "libgit2" };
    for ( int b = 0; b < 2; ++b )
    {
        if ( 1 == b && !VFSPLUGIN::GIT::CGitRepository::IsLibgit2Available() )
            continue;
        {
            CGitConformanceFixture fixture( CORE::CString( "Git (" ) + backends[ b ] + "): a writeable bare repository, the writes are commits", false, true, backends[ b ] );
            PerformArchiveConformanceSuite( fixture );
        }
        {
            CGitConformanceFixture fixture( CORE::CString( "Git (" ) + backends[ b ] + "): a writeable clone of a remote (file://), the writes are commits of the clone", true, true, backends[ b ] );
            PerformArchiveConformanceSuite( fixture );
        }
    }
}
