/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSREMOTEPATH_H
#include "gucefVFS_CVfsRemotePath.h"
#define GUCEF_VFS_CVFSREMOTEPATH_H
#endif /* GUCEF_VFS_CVFSREMOTEPATH_H ? */

#ifndef GUCEF_VFS_CVFSREMOTESTATISTICS_H
#include "gucefVFS_CVfsRemoteStatistics.h"
#define GUCEF_VFS_CVFSREMOTESTATISTICS_H
#endif /* GUCEF_VFS_CVFSREMOTESTATISTICS_H ? */

#include "vfspluginPATCHER_CPatcherViewBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPatcherViewBackendPtr
CPatcherViewBackend::Create( const CPatcherViewSettings& settings )
{GUCEF_TRACE;

    CPatcherViewBackendPtr backend( GUCEF_NEW CPatcherViewBackend( settings ) );
    backend->m_self = backend;
    return backend;
}

/*-------------------------------------------------------------------------*/

CPatcherViewBackend::CPatcherViewBackend( const CPatcherViewSettings& settings )
    : VFS::CIVfsRemoteBackend()
    , m_settings( settings )
    , m_blobStore( settings.blobMemoryMaxBytes, settings.maxDecodedBlobBytes )
    , m_lock()
    , m_release()
    , m_self()
    , m_shutdown( false )
    , m_statCalls( 0 )
    , m_listCalls( 0 )
    , m_openCalls( 0 )
    , m_rangeFetches( 0 )
    , m_rangeBytes( 0 )
    , m_bytesServed( 0 )
    , m_corruptBlobs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewBackend::~CPatcherViewBackend()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewBackend::SetRelease( const CPatcherViewReleasePtr& release )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_release = release;
}

/*-------------------------------------------------------------------------*/

CPatcherViewReleasePtr
CPatcherViewBackend::GetRelease( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_release;
}

/*-------------------------------------------------------------------------*/

const CPatcherViewSettings&
CPatcherViewBackend::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

CPatcherViewBlobStore&
CPatcherViewBackend::GetBlobStore( void )
{GUCEF_TRACE;

    return m_blobStore;
}

/*-------------------------------------------------------------------------*/

const CPatcherViewBlobStore&
CPatcherViewBackend::GetBlobStore( void ) const
{GUCEF_TRACE;

    return m_blobStore;
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewBackend::Shutdown( void )
{GUCEF_TRACE;

    m_shutdown.Store( true );
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewBackend::IsShutdown( void ) const
{GUCEF_TRACE;

    return m_shutdown.Load();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPatcherViewBackend::GetFileRevision( const CPatcherViewIndex::SEntry& entry )
{GUCEF_TRACE;

    return CPatcherViewIndex::GetSha256Hex( entry );
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewBackend::IsCurrent( const CORE::CString& path, const CORE::CString& revision ) const
{GUCEF_TRACE;

    CPatcherViewReleasePtr release = GetRelease();
    if ( release.IsNULL() )
        return false;
    const CPatcherViewIndex::SEntry* file = release->index.FindFile( path );
    return GUCEF_NULL != file && GetFileRevision( *file ) == revision;
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewBackend::IsExecutable( const CORE::CString& path ) const
{GUCEF_TRACE;

    CPatcherViewReleasePtr release = GetRelease();
    if ( release.IsNULL() )
        return false;
    const CPatcherViewIndex::SEntry* file = release->index.FindFile( path );
    return GUCEF_NULL != file && 0 != ( file->flags & CPatcherViewIndex::FlagExecutable );
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewBackend::IsLinkUp( void ) const
{GUCEF_TRACE;

    // the documents are verified and the tree is in memory: the place is there as long as the view is. A blob that
    // cannot be fetched fails its read, it is not an outage of the release
    return !m_shutdown.Load();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPatcherViewBackend::GetPlaceDescription( void ) const
{GUCEF_TRACE;

    CPatcherViewReleasePtr release = GetRelease();
    if ( release.IsNULL() )
        return "a release view that is not loaded";
    return "release " + CORE::ToString( release->sequence ) + " of " + release->product + "/" + release->channel + " (blobs at " + release->blobBase + ")";
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewBackend::ToRemoteEntry( const CPatcherViewRelease& release, const CORE::CString& name, const CPatcherViewIndex::SEntry* file, VFS::CVfsRemoteEntry& entry ) const
{GUCEF_TRACE;

    entry = VFS::CVfsRemoteEntry();
    entry.name = name;
    entry.exists = true;
    entry.modifiedUtcMs = release.createdUtc;
    entry.attributesKnown = true;
    if ( GUCEF_NULL == file )
    {
        entry.isDirectory = true;
        entry.size = 0;
        entry.revision = release.GetRevision();
        return;
    }
    entry.isDirectory = false;
    entry.size = file->size;
    entry.revision = GetFileRevision( *file );
    entry.digest = VFS::CVfsDigest( VFS::CVfsDigest::ALGORITHM_SHA256, entry.revision );
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CPatcherViewBackend::Stat( const CORE::CString& path, VFS::CVfsRemoteEntry& entry )
{GUCEF_TRACE;

    m_statCalls.FetchAdd( 1 );
    entry = VFS::CVfsRemoteEntry();
    entry.exists = false;

    CPatcherViewReleasePtr release = GetRelease();
    if ( m_shutdown.Load() || release.IsNULL() )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the release view is not loaded" );

    const CORE::CString name = VFS::CVfsRemotePath::LeafOf( path );
    const CPatcherViewIndex::SEntry* file = release->index.FindFile( path );
    if ( GUCEF_NULL != file )
    {
        ToRemoteEntry( *release, name, file, entry );
        return VFS::CVfsCallResult();
    }
    if ( release->index.IsDirectory( path ) )
    {
        ToRemoteEntry( *release, name, GUCEF_NULL, entry );
        return VFS::CVfsCallResult();
    }
    entry.name = name;
    return VFS::CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CPatcherViewBackend::List( const CORE::CString& dirPath, VFS::CVfsRemoteEntry::TVector& entries, bool& dirExists )
{GUCEF_TRACE;

    m_listCalls.FetchAdd( 1 );
    entries.clear();
    dirExists = false;

    CPatcherViewReleasePtr release = GetRelease();
    if ( m_shutdown.Load() || release.IsNULL() )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the release view is not loaded" );

    CPatcherViewIndex::TChildVector children;
    if ( !release->index.ListDirectory( dirPath, children ) )
        return VFS::CVfsCallResult();

    dirExists = true;
    const bool hideReserved = dirPath.IsNULLOrEmpty() && !m_settings.listReleaseFiles;
    entries.reserve( children.size() );
    for ( CPatcherViewIndex::TChildVector::const_iterator i = children.begin(); i != children.end(); ++i )
    {
        if ( hideReserved && (*i).isDirectory && (*i).name == CPatcherViewIndex::ReservedDirectory )
            continue;
        VFS::CVfsRemoteEntry entry;
        ToRemoteEntry( *release, (*i).name, (*i).entry, entry );
        entries.push_back( entry );
    }
    return VFS::CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

VFS::CIVfsBlockSourcePtr
CPatcherViewBackend::OpenBlockSource( const CORE::CString& path, const CORE::CString& revision, VFS::CVfsCallResult& result )
{GUCEF_TRACE;

    m_openCalls.FetchAdd( 1 );

    CPatcherViewReleasePtr release = GetRelease();
    CPatcherViewBackendPtr self = m_self.GetSharedPtr();
    if ( m_shutdown.Load() || release.IsNULL() || self.IsNULL() )
    {
        result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the release view is not loaded" );
        return VFS::CIVfsBlockSourcePtr();
    }

    const CPatcherViewIndex::SEntry* file = release->index.FindFile( path );
    if ( GUCEF_NULL == file )
    {
        // a file that was there at the revision the reader has and is gone in the release served now changed for that reader
        if ( revision.IsNULLOrEmpty() )
            result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_FOUND, "\"" + path + "\" is not a file of the release" );
        else
            result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED, "\"" + path + "\" is not a file of the release the view serves now" );
        return VFS::CIVfsBlockSourcePtr();
    }

    const CORE::CString fileRevision = GetFileRevision( *file );
    if ( !revision.IsNULLOrEmpty() && revision != fileRevision )
    {
        result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED, "\"" + path + "\" has another version in the release the view serves now" );
        return VFS::CIVfsBlockSourcePtr();
    }

    CPatcherViewBlobStore::SRequest blob;
    blob.sha256 = fileRevision;
    blob.size = file->size;
    blob.storedSize = file->storedSize;
    blob.zlib = CPatcherViewIndex::ENCODING_ZLIB == file->encoding;
    blob.verify = m_settings.verifyBlobs;

    CPatcherViewBlobStore::TContentPtr memory;
    CPatcherViewBlockSource::TMode mode = CPatcherViewBlockSource::MODE_WHOLE;
    switch ( file->source )
    {
        case CPatcherViewIndex::SOURCE_POINTER_DOCUMENT:
        {
            memory = CPatcherViewBlobStore::TContentPtr( GUCEF_NEW CORE::CDynamicBuffer( release->pointerBytes ) );
            mode = CPatcherViewBlockSource::MODE_MEMORY;
            break;
        }
        case CPatcherViewIndex::SOURCE_SUMMARY_DOCUMENT:
        {
            memory = CPatcherViewBlobStore::TContentPtr( GUCEF_NEW CORE::CDynamicBuffer( release->summaryBytes ) );
            mode = CPatcherViewBlockSource::MODE_MEMORY;
            break;
        }
        case CPatcherViewIndex::SOURCE_MANIFEST_DOCUMENT:
        {
            // the manifest the mount verified: kept in the blob store, fetched and verified again when it was dropped from there
            blob.uri = release->manifestUri;
            blob.zlib = false;
            blob.verify = true;
            mode = CPatcherViewBlockSource::MODE_WHOLE;
            break;
        }
        case CPatcherViewIndex::SOURCE_BLOB:
        default:
        {
            if ( !release->GetBlobUri( *file, blob.uri ) )
            {
                result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "\"" + path + "\" has no blob path" );
                return VFS::CIVfsBlockSourcePtr();
            }
            if ( !blob.zlib && ( !m_settings.verifyBlobs || file->size > m_settings.verifyInMemoryMaxBytes ) )
                mode = CPatcherViewBlockSource::MODE_RANGE;
            break;
        }
    }

    result = VFS::CVfsCallResult();
    return VFS::CIVfsBlockSourcePtr( GUCEF_NEW CPatcherViewBlockSource( self, path, fileRevision, file->size, mode, blob, memory ) );
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewBackend::GetBackendStatistics( VFS::CVfsRemoteStatistics& statistics ) const
{GUCEF_TRACE;

    statistics.statCalls = m_statCalls.Load();
    statistics.listCalls = m_listCalls.Load();
    statistics.openCalls = m_openCalls.Load();
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewBackend::NoteRangeFetched( UInt64 bytes )
{GUCEF_TRACE;

    m_rangeFetches.FetchAdd( 1 );
    m_rangeBytes.FetchAdd( bytes );
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewBackend::NoteBytesServed( UInt64 bytes )
{GUCEF_TRACE;

    m_bytesServed.FetchAdd( bytes );
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewBackend::NoteCorruptBlob( void )
{GUCEF_TRACE;

    m_corruptBlobs.FetchAdd( 1 );
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewBackend::GetStatCallCount( void ) const
{GUCEF_TRACE;

    return m_statCalls.Load();
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewBackend::GetListCallCount( void ) const
{GUCEF_TRACE;

    return m_listCalls.Load();
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewBackend::GetSourceOpenCount( void ) const
{GUCEF_TRACE;

    return m_openCalls.Load();
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewBackend::GetRangeFetchCount( void ) const
{GUCEF_TRACE;

    return m_rangeFetches.Load();
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewBackend::GetRangeBytesFetched( void ) const
{GUCEF_TRACE;

    return m_rangeBytes.Load();
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewBackend::GetBytesServed( void ) const
{GUCEF_TRACE;

    return m_bytesServed.Load();
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewBackend::GetCorruptBlobCount( void ) const
{GUCEF_TRACE;

    return m_corruptBlobs.Load() + m_blobStore.GetCorruptCount();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
