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

#include "TestArchiveConformance.h"
#include "TestPatcherViewUtils.h"
#include "TestPatcherViewConformance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace PatcherViewTest;

namespace {

/** How the release of the reference tree is published and mounted */
struct SConformanceOptions
{
    bool withBlockCache;
    bool zlibEveryOtherFile;            /**< the files of odd content ids are zlib blobs */
    UInt32 verifyInMemoryMaxBytes;      /**< 0: every identity blob is read by range */

    SConformanceOptions( void ) : withBlockCache( false ), zlibEveryOtherFile( false ), verifyInMemoryMaxBytes( 64 * 1024 * 1024 ) {}
};

/*-------------------------------------------------------------------------*/

/**
 *  The archive conformance fixture of a release view: the reference tree of the suite is published as a release of a
 *  repository on disk (every file a blob, the manifest and the pointer signed) and mounted through its channel pointer.
 *  A release is read only and changes only by a new release, so the cases that write or change the tree behind the archive
 *  are not run; the tree has no empty directories (see TestPatcherConformanceTree.cpp).
 */
class CPatcherViewConformanceFixture : public CArchiveConformanceFixture
{
    public:

    CPatcherViewConformanceFixture( const CORE::CString& name, const SConformanceOptions& options )
        : CArchiveConformanceFixture()
        , m_name( name )
        , m_options( options )
        , m_tree( false )
        , m_capabilities()
        , m_repository( GUCEF_NULL )
        , m_cacheDir( GUCEF_NULL )
        , m_archive( GUCEF_NULL )
    {GUCEF_TRACE;

        m_capabilities.isWritable = false;
        m_capabilities.supportsDirectoryWatching = false;
        m_capabilities.hasModificationTimes = true;             // the time the release was made, for every file
        m_capabilities.modificationTimeResolutionInMs = 1000;
        m_capabilities.revisionIsWeak = false;
        m_capabilities.canMutateTree = false;                   // a release changes only by another release
        m_capabilities.canProvideOutsidePath = false;
        m_capabilities.supportsFileHash = true;                 // the SHA-256 of the manifest
        m_capabilities.fileHashIsMd5 = false;
        m_capabilities.digestAlgorithm = VFS::CVfsDigest::ALGORITHM_SHA256;
        m_capabilities.supportsFileMetaData = true;
        m_capabilities.honoursMaxListEntries = true;
        m_capabilities.dirListHonoursIncludePath = true;
        m_capabilities.dirListRecursesIntoSubDirs = true;
        m_capabilities.dirEntriesHaveTrailingSeparator = true;
        m_capabilities.confinesPathsToArchive = true;
        m_capabilities.readHandlesRefuseWrites = true;
        m_capabilities.supportsLargeFiles = false;
        m_capabilities.storesEmptyFiles = false;
        m_capabilities.supportsPartialWrites = false;
        m_capabilities.supportsAtomicMove = false;
        m_capabilities.supportsDirOperations = false;
        m_capabilities.supportsConcurrentCallers = true;
    }

    virtual ~CPatcherViewConformanceFixture() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Teardown();
    }

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_name;
    }

    virtual bool Setup( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Teardown();
        m_repository = GUCEF_NEW CTestRepository( "patcherview_conformance" );
        if ( !m_repository->IsUsable() )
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
            const bool zlib = m_options.zlibEveryOtherFile && 1 == ( entry.contentId % 2 );
            m_repository->AddFile( entry.path, content, false, zlib );
        }
        if ( !m_repository->Publish( 1 ) )
            return false;

        TViewSettings settings = m_repository->MakePointerSettings();
        settings.verifyInMemoryMaxBytes = m_options.verifyInMemoryMaxBytes;
        if ( m_options.withBlockCache )
        {
            m_cacheDir = GUCEF_NEW TESTFW::CScopedTestDir( "patcherview_conformance_cache" );
            settings.blockCacheFolder = m_cacheDir->GetPath();
        }
        m_archive = GUCEF_NEW TViewArchive();
        if ( !m_archive->LoadArchive( settings, "patcher-conformance" ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewConformance: the release of the reference tree does not mount: " << m_archive->GetLastLoadResult().ToString() );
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
        GUCEF_DELETE m_cacheDir;
        m_cacheDir = GUCEF_NULL;
        GUCEF_DELETE m_repository;
        m_repository = GUCEF_NULL;
    }

    virtual VFS::CArchive* GetArchive( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_archive;
    }

    virtual const CArchiveConformanceTree& GetTree( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_tree;
    }

    virtual const CArchiveConformanceCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_capabilities;
    }

    private:

    CORE::CString m_name;
    SConformanceOptions m_options;
    CArchiveConformanceTree m_tree;
    CArchiveConformanceCapabilities m_capabilities;
    CTestRepository* m_repository;
    TESTFW::CScopedTestDir* m_cacheDir;
    TViewArchive* m_archive;
};

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPatcherViewConformanceTests( void )
{GUCEF_TRACE;

    {
        // identity blobs, each verified whole before it is served, no block cache
        SConformanceOptions options;
        CPatcherViewConformanceFixture fixture( "Release view: identity blobs verified whole, no block cache", options );
        PerformArchiveConformanceSuite( fixture );
    }
    {
        // zlib and identity blobs, the identity blobs read by range, through a block cache
        SConformanceOptions options;
        options.withBlockCache = true;
        options.zlibEveryOtherFile = true;
        options.verifyInMemoryMaxBytes = 0;
        CPatcherViewConformanceFixture fixture( "Release view: zlib blobs and identity blobs read by range, with a block cache", options );
        PerformArchiveConformanceSuite( fixture );
    }
}

/*-------------------------------------------------------------------------*/
