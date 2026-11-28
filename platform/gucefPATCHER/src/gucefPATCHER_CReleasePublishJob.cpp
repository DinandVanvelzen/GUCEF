/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#include <string.h>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#include "gucefPATCHER_CReleasePublishJob.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** How long the job waits for a task at once before it looks at cancellation again */
const Int32 AwaitSliceInMs = 50;

/*-------------------------------------------------------------------------*/

CORE::CString
FirstSegment( const CORE::CString& path )
{GUCEF_TRACE;

    Int32 slash = path.HasChar( '/', true );
    return slash < 0 ? path : path.SubstrToIndex( (UInt32) slash, true );
}

/*-------------------------------------------------------------------------*/

/** The extension of the name of a path, lower case, without the dot; empty when there is none */
CORE::CString
LowerExtension( const CORE::CString& path )
{GUCEF_TRACE;

    Int32 slash = path.HasChar( '/', false );
    const CORE::CString name = slash < 0 ? path : path.CutChars( (UInt32) slash + 1, true );
    Int32 dot = name.HasChar( '.', false );
    if ( dot <= 0 )
        return CORE::CString::Empty;
    return name.CutChars( (UInt32) dot + 1, true ).Lowercase();
}

/*-------------------------------------------------------------------------*/

bool
SameTime( const CORE::CDateTime& a, const CORE::CDateTime& b )
{GUCEF_TRACE;

    return a.ToUnixEpochBasedTicksInMillisecs() == b.ToUnixEpochBasedTicksInMillisecs();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleasePublishJob::SUnit::SUnit( void )
    : kind( UNIT_HASH_FILE )
    , file( GUCEF_NULL )
    , firstLeaf( 0 )
    , leafCount( 0 )
    , encoding()
    , ran( false )
    , ok( false )
    , error()
    , storedEncoding()
    , storedSize( 0 )
    , leafOutput( GUCEF_NULL )
{GUCEF_TRACE;

    ::memset( sha256, 0, sizeof( sha256 ) );
}

/*-------------------------------------------------------------------------*/

CReleasePublishJob::SFile::SFile( void )
    : path()
    , vfsPath()
    , size( 0 )
    , executable( false )
    , modified()
    , hasModified( false )
    , component( 0 )
    , stage( STAGE_WAITING )
    , leafHashes()
    , sha256()
    , merkleRoot()
    , encoding()
    , storedSize( 0 )
    , sameContentAs( GUCEF_NULL )
    , units()
    , futures()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePublishJob::SFile::~SFile()
{GUCEF_TRACE;

    ClearUnits();
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishJob::SFile::ClearUnits( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<units.size(); ++i )
        GUCEF_DELETE units[ i ];
    units.clear();
    futures.clear();
}

/*-------------------------------------------------------------------------*/

CReleasePublishJob::CReleasePublishJob( void )
    : CORE::CTSharedObjCreator< CReleasePublishJob, MT::CMutex >( this )
    , m_vfs( GUCEF_NULL )
    , m_settings()
    , m_hasSeed( false )
    , m_sourcePath()
    , m_repositoryPath()
    , m_components()
    , m_componentGlobs()
    , m_includes()
    , m_excludes()
    , m_sequence( 0 )
    , m_previousSequence( 0 )
    , m_createdUtc( 0 )
    , m_zlibAvailable( false )
    , m_maxFilesInFlight( 1 )
    , m_cpuPool()
    , m_files()
    , m_blobOwners()
    , m_inFlight()
    , m_progress()
    , m_futureSource()
    , m_hasFutureSource( false )
    , m_result()
    , m_finished( false )
    , m_lock()
{GUCEF_TRACE;

    ::memset( m_seed, 0, sizeof( m_seed ) );
}

/*-------------------------------------------------------------------------*/

CReleasePublishJob::~CReleasePublishJob()
{GUCEF_TRACE;

    Cleanup();
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishJob::Setup( VFS::CVFS& vfs, const CReleasePublisherSettings& settings, const UInt8* privateKeySeed )
{GUCEF_TRACE;

    m_vfs = &vfs;
    m_settings = settings;
    m_hasSeed = GUCEF_NULL != privateKeySeed;
    if ( m_hasSeed )
        ::memcpy( m_seed, privateKeySeed, sizeof( m_seed ) );
    m_progress.Reset();
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishJob::SetFutureSource( const CORE::CFutureResultSource& source )
{GUCEF_TRACE;

    m_futureSource = source;
    m_hasFutureSource = true;
}

/*-------------------------------------------------------------------------*/

CReleasePublishProgress&
CReleasePublishJob::GetProgress( void )
{GUCEF_TRACE;

    return m_progress;
}

/*-------------------------------------------------------------------------*/

const CReleasePublishProgress&
CReleasePublishJob::GetProgress( void ) const
{GUCEF_TRACE;

    return m_progress;
}

/*-------------------------------------------------------------------------*/

CReleasePublishResult
CReleasePublishJob::GetResult( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_result;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::IsFinished( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_finished;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::Run( void )
{GUCEF_TRACE;

    CReleasePublishResult result;
    bool ok = false;
    try
    {
        ok = RunPublish( result );
    }
    catch ( const std::exception& e )
    {
        AddError( result, CORE::CString( "an exception ended the publish: " ) + e.what() );
        ok = false;
    }
    catch ( ... )
    {
        AddError( result, "an exception ended the publish" );
        ok = false;
    }

    // no task may outlive the files it works on
    WaitForAllUnits();
    Cleanup();

    result.success = ok;
    result.cancelled = !ok && m_progress.IsCancellationRequested();
    if ( result.cancelled && result.errors.empty() )
        result.errors.push_back( "the publish was cancelled" );
    m_progress.SetPhase( CReleasePublishProgress::PHASE_DONE );
    result.counters = m_progress.GetCounters();

    if ( ok )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePublisher: published " << m_settings.product << "/" << m_settings.channel << " sequence "
            << result.sequence << " as " << result.manifestName << ": " << result.counters.filesTotal << " files, "
            << result.counters.blobsWritten << " new blobs, " << result.counters.blobsReused << " reused" );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ReleasePublisher: the publish of " << m_settings.product << "/" << m_settings.channel
            << ( result.cancelled ? " was cancelled" : " failed" ) << ": " << result.GetFirstError() );
    }

    MT::CScopeMutex lock( m_lock );
    m_result = result;
    m_finished = true;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::RunAsync( void )
{GUCEF_TRACE;

    const bool ok = Run();
    if ( m_hasFutureSource )
    {
        const CReleasePublishResult result = GetResult();
        if ( ok )
            m_futureSource.Complete();
        else
        if ( result.cancelled )
            m_futureSource.Cancel();
        else
            m_futureSource.Fail( CORE::TASKSTATUS_EXCEPTION_DURING_RUN, result.GetFirstError() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::IsCancelled( void )
{GUCEF_TRACE;

    if ( m_hasFutureSource && m_futureSource.IsCancellationRequested() )
        m_progress.RequestCancellation();
    return m_progress.IsCancellationRequested();
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishJob::AddError( CReleasePublishResult& result, const CORE::CString& error )
{GUCEF_TRACE;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePublisher: " << error );
    if ( result.errors.size() < 1000 )
        result.errors.push_back( error );
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishJob::AddWarning( CReleasePublishResult& result, const CORE::CString& warning )
{GUCEF_TRACE;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePublisher: " << warning );
    if ( result.warnings.size() < 1000 )
        result.warnings.push_back( warning );
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishJob::WaitForAllUnits( void )
{GUCEF_TRACE;

    m_inFlight.AwaitAll( -1 );
    m_inFlight.Clear();
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishJob::Cleanup( void )
{GUCEF_TRACE;

    CORE::SecureWipe( m_seed, sizeof( m_seed ) );
    m_hasSeed = false;
    for ( size_t i=0; i<m_files.size(); ++i )
        GUCEF_DELETE m_files[ i ];
    m_files.clear();
    m_blobOwners.clear();
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::Matches( const TGlobVector& globs, const CORE::CString& path ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<globs.size(); ++i )
        if ( globs[ i ].IsMatch( path ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::RunPublish( CReleasePublishResult& result )
{GUCEF_TRACE;

    m_progress.SetPhase( CReleasePublishProgress::PHASE_SCANNING );
    if ( !PrepareSettings( result ) )
        return false;

    CReleaseRepository repository( *m_vfs, m_repositoryPath );
    if ( !repository.IsWriteable() )
    {
        AddError( result, "the repository \"" + m_repositoryPath + "\" is not on a writeable mount of the VFS" );
        return false;
    }
    if ( !ReadCurrentPointer( repository, result ) )
        return false;
    if ( !Scan( result ) )
        return false;
    if ( IsCancelled() )
        return false;

    m_progress.SetPhase( CReleasePublishProgress::PHASE_HASHING );
    if ( !ProcessFiles( repository, result ) )
        return false;
    if ( IsCancelled() )
        return false;
    return WriteDocuments( repository, result );
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::PrepareSettings( CReleasePublishResult& result )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( GUCEF_NULL == m_vfs )
    {
        AddError( result, "the job has no VFS" );
        return false;
    }
    if ( !m_settings.IsValid( problem ) )
    {
        AddError( result, "the settings are not valid: " + problem );
        return false;
    }
    if ( !m_hasSeed )
    {
        AddError( result, "no private key is given" );
        return false;
    }
    if ( !DRN::CDRNCrypto::IsSignatureAvailable() )
    {
        AddError( result, "there is no ed25519 signature codec (codecspluginMONOCYPHER): the release cannot be signed" );
        return false;
    }
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( m_settings.documentCodec, codec, false ) || codec.IsNULL() )
    {
        AddError( result, "there is no data store codec \"" + m_settings.documentCodec + "\" for the manifest (dstorepluginJSONPARSER for json)" );
        return false;
    }

    m_sourcePath = CReleaseRepository::NormaliseVfsPath( m_settings.sourcePath );
    m_repositoryPath = CReleaseRepository::NormaliseVfsPath( m_settings.repositoryPath );
    m_createdUtc = 0 != m_settings.createdUtc ? m_settings.createdUtc : CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    if ( 0 != m_settings.expiresUtc && m_settings.expiresUtc <= m_createdUtc )
    {
        AddError( result, "the expiry is not after the creation time of the release" );
        return false;
    }

    m_includes.clear();
    m_excludes.clear();
    for ( size_t i=0; i<m_settings.includes.size(); ++i )
        m_includes.push_back( CORE::CGlobPattern( m_settings.includes[ i ], m_settings.caseSensitiveRules ) );
    for ( size_t i=0; i<m_settings.excludes.size(); ++i )
        m_excludes.push_back( CORE::CGlobPattern( m_settings.excludes[ i ], m_settings.caseSensitiveRules ) );
    m_settings.GetEffectiveComponents( m_components );
    m_componentGlobs.clear();
    for ( size_t c=0; c<m_components.size(); ++c )
    {
        m_componentGlobs.push_back( TGlobVector() );
        for ( size_t i=0; i<m_components[ c ].includes.size(); ++i )
            m_componentGlobs.back().push_back( CORE::CGlobPattern( m_components[ c ].includes[ i ], m_settings.caseSensitiveRules ) );
    }

    m_zlibAvailable = CReleaseBlobIO::IsZlibAvailable();
    if ( 0 != m_settings.zlibBelowBytes && !m_zlibAvailable )
        AddWarning( result, "there is no zlib codec (codecspluginZLIB): every blob is stored as identity" );

    // the pool of the hashing: one thread at least, or nothing would ever run
    m_cpuPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( m_settings.cpuThreadPoolName, true );
    if ( m_cpuPool.IsNULL() )
    {
        AddError( result, "there is no thread pool \"" + m_settings.cpuThreadPoolName + "\"" );
        return false;
    }
    if ( m_settings.cpuThreads > 0 )
    {
        m_cpuPool->SetDesiredMaxTotalNrOfThreads( (Int32) m_settings.cpuThreads );
        m_cpuPool->SetDesiredMinNrOfWorkerThreads( m_settings.cpuThreads );
    }
    else
    if ( 0 == m_cpuPool->GetDesiredMinNrOfWorkerThreads() )
    {
        m_cpuPool->SetNrOfWorkerThreadsToLogicalCPUs( 1 );
    }
    UInt32 threads = m_cpuPool->GetDesiredMinNrOfWorkerThreads();
    if ( 0 == threads )
    {
        threads = 1;
        m_cpuPool->SetDesiredMinNrOfWorkerThreads( 1 );
    }
    m_maxFilesInFlight = 0 != m_settings.maxFilesInFlight ? m_settings.maxFilesInFlight : 2 * threads;
    if ( m_maxFilesInFlight < 1 )
        m_maxFilesInFlight = 1;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::ReadCurrentPointer( const CReleaseRepository& repository, CReleasePublishResult& result )
{GUCEF_TRACE;

    CORE::CString pointerPath;
    CRepositoryLayout::GetPointerPath( m_settings.product, m_settings.channel, pointerPath );
    result.pointerPath = repository.GetVfsPath( pointerPath );

    UInt64 current = 0;
    if ( repository.FileExists( pointerPath ) )
    {
        CORE::CDynamicBuffer bytes;
        CORE::CString error;
        CChannelPointer pointer;
        if ( !repository.ReadDocument( pointerPath, bytes, error ) || !CReleaseRepository::DocumentFromBytes( bytes, m_settings.documentCodec, pointer ) )
        {
            AddError( result, "the pointer \"" + pointerPath + "\" of the channel cannot be read: check the repository (verify-repo) before publishing" );
            return false;
        }
        if ( pointer.product != m_settings.product || pointer.channel != m_settings.channel )
        {
            AddError( result, "the pointer \"" + pointerPath + "\" names another product or channel" );
            return false;
        }
        current = pointer.sequence;
    }

    if ( 0 == m_settings.sequence )
    {
        if ( current == GUCEF_UINT64MAX )
        {
            AddError( result, "the channel has the highest sequence there is" );
            return false;
        }
        m_sequence = current + 1;
    }
    else
    {
        m_sequence = m_settings.sequence;
        if ( m_sequence <= current )
        {
            AddError( result, "the sequence " + CORE::ToString( m_sequence ) + " is not higher than the sequence " + CORE::ToString( current ) +
                              " of the pointer of " + m_settings.product + "/" + m_settings.channel + ": a sequence is never reused" );
            return false;
        }
    }
    m_previousSequence = current;
    result.previousSequence = current;
    result.sequence = m_sequence;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::Scan( CReleasePublishResult& result )
{GUCEF_TRACE;

    if ( !m_vfs->DirExists( m_sourcePath ) )
    {
        AddError( result, "the source \"" + m_sourcePath + "\" is not a directory of the VFS" );
        return false;
    }

    CORE::CString::StringVector listed;
    if ( !m_vfs->GetFileList( listed, m_sourcePath, true, true, CORE::CString::EmptyStringSet ) )
    {
        AddError( result, "the source \"" + m_sourcePath + "\" cannot be listed" );
        return false;
    }
    CORE::CString::StringVector relativeFiles;
    CReleaseRepository::MakeRelativeList( listed, m_sourcePath, relativeFiles );

    // what the file system lists as neither a file nor a directory (a device, a pipe, a socket, a link that leads nowhere)
    CORE::CString::StringVector listedDirs;
    CORE::CString::StringVector relativeDirs;
    m_vfs->GetDirList( listedDirs, m_sourcePath, true, true, CORE::CString::EmptyStringSet );
    CReleaseRepository::MakeRelativeList( listedDirs, m_sourcePath, relativeDirs );
    for ( size_t i=0; i<relativeDirs.size(); ++i )
    {
        if ( FirstSegment( relativeDirs[ i ] ) == CReleaseDocumentRules::ReservedTopLevelSegment )
            continue;
        if ( !m_vfs->DirExists( CReleaseRepository::JoinVfsPath( m_sourcePath, relativeDirs[ i ] ) ) )
            AddWarning( result, "\"" + relativeDirs[ i ] + "\" is neither a regular file nor a directory: it is skipped" );
    }

    // the repository is not published when it is in the source
    CORE::CString repositoryInSource;
    const bool repositoryIsInSource = CReleaseRepository::MakeRelativeVfsPath( m_repositoryPath, m_sourcePath, repositoryInSource );
    if ( m_repositoryPath == m_sourcePath )
    {
        AddError( result, "the source and the repository are the same directory" );
        return false;
    }

    CReleaseDocumentRules::TPathSet paths;
    for ( size_t i=0; i<relativeFiles.size(); ++i )
        paths.insert( relativeFiles[ i ] );

    bool ok = true;
    UInt64 totalBytes = 0;
    UInt32 reservedSkipped = 0;
    CReleaseDocumentRules::TPathSet::const_iterator p = paths.begin();
    while ( p != paths.end() )
    {
        const CORE::CString& path = (*p);
        ++p;

        if ( FirstSegment( path ) == CReleaseDocumentRules::ReservedTopLevelSegment )
        {
            ++reservedSkipped;
            continue;
        }
        CORE::CString below;
        if ( repositoryIsInSource && CReleaseRepository::MakeRelativeVfsPath( path, repositoryInSource, below ) )
            continue;
        if ( !m_includes.empty() && !Matches( m_includes, path ) )
            continue;
        if ( Matches( m_excludes, path ) )
            continue;

        CReleaseValidationReport::TIssueCode issue = CReleaseDocumentRules::CheckRelativePath( path );
        if ( CReleaseValidationReport::ISSUE_NONE != issue )
        {
            AddError( result, "the file \"" + path + "\" cannot be in a release: " + CReleaseValidationReport::IssueCodeToString( issue ) );
            ok = false;
            continue;
        }

        UInt32 component = (UInt32) m_components.size();
        for ( size_t c=0; c<m_components.size(); ++c )
        {
            if ( m_componentGlobs[ c ].empty() || Matches( m_componentGlobs[ c ], path ) )
            {
                component = (UInt32) c;
                break;
            }
        }
        if ( component == m_components.size() )
        {
            AddError( result, "the file \"" + path + "\" belongs to no component" );
            ok = false;
            continue;
        }

        const CORE::CString vfsPath = CReleaseRepository::JoinVfsPath( m_sourcePath, path );
        CORE::CResourceMetaData metaData;
        if ( !m_vfs->GetFileMetaData( vfsPath, metaData ) || !metaData.hasResourceSizeInBytes )
        {
            AddError( result, "the size of the file \"" + path + "\" cannot be read: it may have gone while the source was scanned" );
            ok = false;
            continue;
        }

        SFile* file = GUCEF_NEW SFile();
        file->path = path;
        file->vfsPath = vfsPath;
        file->size = metaData.resourceSizeInBytes;
        file->executable = metaData.hasIsExecutable && metaData.isExecutable;
        file->hasModified = metaData.hasModifiedDateTime;
        file->modified = metaData.modifiedDateTime;
        file->component = component;
        m_files.push_back( file );
        totalBytes += file->size;
    }

    if ( reservedSkipped > 0 )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePublisher: " << reservedSkipped << " files of the reserved directory "
            << CReleaseDocumentRules::ReservedTopLevelSegment << " are not published" );
    if ( !ok )
        return false;
    if ( m_files.empty() )
    {
        AddError( result, "the source \"" + m_sourcePath + "\" has no file to publish" );
        return false;
    }
    m_progress.SetTotals( m_files.size(), totalBytes );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePublisher: " << m_files.size() << " files of " << totalBytes << " bytes to publish from " << m_sourcePath );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::QueueUnit( SFile& file, SUnit* unit )
{GUCEF_TRACE;

    unit->file = &file;
    file.units.push_back( unit );

    CORE::CASync async( m_cpuPool );
    CORE::CFutureResult future = async.QueueMemberCallback( CreateSharedPtr(), &CReleasePublishJob::RunUnit, unit );
    if ( future.HasNoFuture() )
    {
        // the pool refused it: the work is done here, the future that says so is ready already
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePublisher: a task for \"" << file.path << "\" could not be queued, it runs on the thread of the job" );
        RunUnit( unit );
    }
    file.futures.push_back( future );
    m_inFlight.Add( future );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::AreUnitsReady( const SFile& file ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<file.futures.size(); ++i )
        if ( !file.futures[ i ].IsReady() )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::StartHashing( SFile& file )
{GUCEF_TRACE;

    const UInt64 leafCount = CReleaseBlobIO::GetLeafCount( file.size );
    const UInt64 leafBytes = leafCount * CReleaseBlobIO::HashSize;
    if ( leafBytes > GUCEF_UINT32MAX )
        return false;
    if ( leafBytes > 0 && !file.leafHashes.SetBufferSize( (UInt32) leafBytes, false, true ) )
        return false;
    file.leafHashes.SetDataSize( (UInt32) leafBytes );
    UInt8* leaves = static_cast< UInt8* >( file.leafHashes.GetBufferPtr() );
    file.stage = STAGE_HASHING;

    if ( leafCount <= m_settings.leavesPerTask )
    {
        SUnit* unit = GUCEF_NEW SUnit();
        unit->kind = UNIT_HASH_FILE;
        unit->leafCount = leafCount;
        unit->leafOutput = leaves;
        return QueueUnit( file, unit );
    }

    // a large file: the SHA-256 of the whole in one task, the leaves in ranges on the others
    SUnit* content = GUCEF_NEW SUnit();
    content->kind = UNIT_HASH_CONTENT;
    if ( !QueueUnit( file, content ) )
        return false;
    for ( UInt64 first=0; first<leafCount; first+=m_settings.leavesPerTask )
    {
        SUnit* range = GUCEF_NEW SUnit();
        range->kind = UNIT_HASH_LEAVES;
        range->firstLeaf = first;
        range->leafCount = ( leafCount - first ) < m_settings.leavesPerTask ? ( leafCount - first ) : m_settings.leavesPerTask;
        range->leafOutput = leaves + first * CReleaseBlobIO::HashSize;
        if ( !QueueUnit( file, range ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::RunUnit( SUnit* unit )
{GUCEF_TRACE;

    if ( GUCEF_NULL == unit || GUCEF_NULL == unit->file )
        return true;
    unit->ran = true;
    SFile& file = *unit->file;
    const UInt32 chunk = m_settings.readChunkBytes;
    bool ok = false;
    CORE::CString error;
    try
    {
        switch ( unit->kind )
        {
            case UNIT_HASH_FILE:
            {
                ok = CReleaseBlobIO::HashFile( *m_vfs, file.vfsPath, file.size, chunk, unit->sha256, unit->leafOutput, &m_progress, error );
                break;
            }
            case UNIT_HASH_CONTENT:
            {
                ok = CReleaseBlobIO::HashFile( *m_vfs, file.vfsPath, file.size, chunk, unit->sha256, GUCEF_NULL, &m_progress, error );
                break;
            }
            case UNIT_HASH_LEAVES:
            {
                ok = CReleaseBlobIO::HashLeafRange( *m_vfs, file.vfsPath, file.size, unit->firstLeaf, unit->leafCount, chunk, unit->leafOutput, &m_progress, error );
                break;
            }
            case UNIT_STORE_BLOB:
            {
                CORE::CString encoding = unit->encoding;
                CORE::CString blobPath;
                CRepositoryLayout::GetBlobPath( file.sha256, encoding, blobPath );
                CORE::CString partialPath = CReleaseRepository::JoinVfsPath( m_repositoryPath, CReleaseRepository::MakePartialPath( blobPath ) );
                UInt64 storedSize = 0;
                if ( encoding == CReleaseFileEntry::EncodingZlib )
                {
                    ok = CReleaseBlobIO::ZlibEncodeFile( *m_vfs, file.vfsPath, partialPath, file.size, chunk, unit->sha256, storedSize, &m_progress, error );
                    if ( ok && storedSize >= file.size )
                    {
                        // zlib does not make it smaller: the blob is the file itself
                        m_vfs->DeleteFile( partialPath, true );
                        encoding = CReleaseFileEntry::EncodingIdentity;
                        CRepositoryLayout::GetBlobPath( file.sha256, encoding, blobPath );
                        partialPath = CReleaseRepository::JoinVfsPath( m_repositoryPath, CReleaseRepository::MakePartialPath( blobPath ) );
                    }
                    else
                    if ( !ok )
                    {
                        m_vfs->DeleteFile( partialPath, true );
                    }
                }
                if ( encoding == CReleaseFileEntry::EncodingIdentity )
                {
                    ok = CReleaseBlobIO::CopyContent( *m_vfs, file.vfsPath, partialPath, file.size, chunk, unit->sha256, &m_progress, error );
                    storedSize = file.size;
                }
                if ( ok && DRN::CDRNCrypto::ToHex( unit->sha256, CReleaseBlobIO::HashSize ) != file.sha256 )
                {
                    ok = false;
                    error = "\"" + file.path + "\" changed while it was published: its content is not the one that was hashed";
                }
                if ( ok && !m_vfs->MoveFileAtomically( partialPath, CReleaseRepository::JoinVfsPath( m_repositoryPath, blobPath ), true ) )
                {
                    ok = false;
                    error = "the blob \"" + blobPath + "\" cannot be renamed into place";
                }
                if ( !ok )
                    m_vfs->DeleteFile( partialPath, true );
                unit->storedEncoding = encoding;
                unit->storedSize = storedSize;
                break;
            }
            default:
            {
                error = "unknown task";
                break;
            }
        }
    }
    catch ( ... )
    {
        ok = false;
        error = "an exception ended the task";
    }
    unit->ok = ok;
    unit->error = error;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::CollectUnitErrors( SFile& file, CReleasePublishResult& result )
{GUCEF_TRACE;

    bool ok = true;
    for ( size_t i=0; i<file.units.size(); ++i )
    {
        const SUnit& unit = *file.units[ i ];
        if ( !unit.ran )
        {
            if ( !m_progress.IsCancellationRequested() )
                AddError( result, "a task for \"" + file.path + "\" did not run" );
            ok = false;
        }
        else
        if ( !unit.ok )
        {
            if ( unit.error != CReleaseBlobIO::CancelledError )
                AddError( result, unit.error );
            ok = false;
        }
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleasePublishJob::ChooseEncoding( const SFile& file ) const
{GUCEF_TRACE;

    if ( !m_zlibAvailable || 0 == m_settings.zlibBelowBytes || 0 == file.size || file.size >= m_settings.zlibBelowBytes )
        return CReleaseFileEntry::EncodingIdentity;
    const CORE::CString extension = LowerExtension( file.path );
    if ( !extension.IsNULLOrEmpty() && m_settings.zlibDenyExtensions.find( extension ) != m_settings.zlibDenyExtensions.end() )
        return CReleaseFileEntry::EncodingIdentity;
    return CReleaseFileEntry::EncodingZlib;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::FindExistingBlob( const CReleaseRepository& repository, const CORE::CString& sha256, UInt64 size,
                                      const CORE::CString& preferredEncoding, CORE::CString& encoding, UInt64& storedSize,
                                      CReleasePublishResult& result )
{GUCEF_TRACE;

    const CORE::CString candidates[ 2 ] = { preferredEncoding, preferredEncoding == CReleaseFileEntry::EncodingIdentity ? CReleaseFileEntry::EncodingZlib : CReleaseFileEntry::EncodingIdentity };
    for ( int i=0; i<2; ++i )
    {
        CORE::CString blobPath;
        UInt64 fileSize = 0;
        if ( !CRepositoryLayout::GetBlobPath( sha256, candidates[ i ], blobPath ) || !repository.GetFileSize( blobPath, fileSize ) )
            continue;
        if ( candidates[ i ] == CReleaseFileEntry::EncodingIdentity )
        {
            // an identity blob is the file: its size must be the file's
            if ( fileSize != size )
            {
                AddWarning( result, "the blob \"" + blobPath + "\" has " + CORE::ToString( fileSize ) + " bytes, not " + CORE::ToString( size ) + ": it is written again" );
                continue;
            }
        }
        else
        if ( 0 == fileSize )
        {
            AddWarning( result, "the blob \"" + blobPath + "\" is empty: it is not used" );
            continue;
        }
        // a zlib blob is trusted by its name, which is the digest of what it decodes to
        encoding = candidates[ i ];
        storedSize = fileSize;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::WriteTreeFile( SFile& file, const CReleaseRepository& repository, CReleasePublishResult& result )
{GUCEF_TRACE;

    if ( CReleasePublisherSettings::NeverBytes == m_settings.treeSidecarFromBytes || file.size < m_settings.treeSidecarFromBytes || 0 == file.leafHashes.GetDataSize() )
        return true;
    CORE::CString treePath;
    if ( !CRepositoryLayout::GetBlobTreePath( file.sha256, treePath ) )
        return false;
    UInt64 existingSize = 0;
    if ( repository.GetFileSize( treePath, existingSize ) && existingSize == file.leafHashes.GetDataSize() )
        return true;
    CORE::CString error;
    if ( !repository.WriteFileAtomically( treePath, file.leafHashes, error ) )
    {
        AddError( result, "the leaf hashes of \"" + file.path + "\" cannot be written: " + error );
        return false;
    }
    m_progress.AddTreeWritten();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::FinishHashing( SFile& file, const CReleaseRepository& repository, CReleasePublishResult& result )
{GUCEF_TRACE;

    if ( !CollectUnitErrors( file, result ) )
        return false;

    const SUnit* contentUnit = GUCEF_NULL;
    for ( size_t i=0; i<file.units.size(); ++i )
        if ( UNIT_HASH_FILE == file.units[ i ]->kind || UNIT_HASH_CONTENT == file.units[ i ]->kind )
            contentUnit = file.units[ i ];
    if ( GUCEF_NULL == contentUnit )
    {
        AddError( result, "\"" + file.path + "\" was not hashed" );
        return false;
    }
    file.sha256 = DRN::CDRNCrypto::ToHex( contentUnit->sha256, CReleaseBlobIO::HashSize );

    // what was hashed is the file that was scanned, or the file changed in between
    CORE::CResourceMetaData metaData;
    if ( !m_vfs->FileExists( file.vfsPath ) || !m_vfs->GetFileMetaData( file.vfsPath, metaData ) ||
         !metaData.hasResourceSizeInBytes || metaData.resourceSizeInBytes != file.size ||
         ( file.hasModified && ( !metaData.hasModifiedDateTime || !SameTime( metaData.modifiedDateTime, file.modified ) ) ) )
    {
        // say what was seen: a vanished file, another size and another modification time are different stories
        CORE::CString seen = m_vfs->FileExists( file.vfsPath ) ? "it is there" : "it is not there";
        if ( metaData.hasResourceSizeInBytes )
            seen += ", size " + CORE::UInt64ToString( metaData.resourceSizeInBytes ) + " (scanned " + CORE::UInt64ToString( file.size ) + ")";
        else
            seen += ", no size";
        if ( metaData.hasModifiedDateTime )
            seen += ", modified at " + CORE::UInt64ToString( metaData.modifiedDateTime.ToUnixEpochBasedTicksInMillisecs() ) + " ms (scanned " + CORE::UInt64ToString( file.modified.ToUnixEpochBasedTicksInMillisecs() ) + " ms)";
        else
            seen += ", no modification time";
        AddError( result, "\"" + file.path + "\" changed or went while it was published: " + seen );
        return false;
    }

    if ( !CReleaseBlobIO::ComputeMerkleRoot( file.size, static_cast< const UInt8* >( file.leafHashes.GetConstBufferPtr() ), file.merkleRoot ) )
    {
        AddError( result, "the hash tree of \"" + file.path + "\" cannot be made" );
        return false;
    }
    file.ClearUnits();

    // the same content in another file of the release: one blob
    TBlobOwnerMap::iterator owner = m_blobOwners.find( file.sha256 );
    if ( owner != m_blobOwners.end() )
    {
        file.sameContentAs = (*owner).second;
        m_progress.AddBlobReused();
        file.stage = STAGE_DONE;
        return true;
    }
    m_blobOwners[ file.sha256 ] = &file;

    // the same content in the repository: from an earlier release, or of another product
    const CORE::CString preferred = ChooseEncoding( file );
    if ( FindExistingBlob( repository, file.sha256, file.size, preferred, file.encoding, file.storedSize, result ) )
    {
        m_progress.AddBlobReused();
        file.stage = STAGE_DONE;
        return WriteTreeFile( file, repository, result );
    }

    if ( IsCancelled() )
        return false;
    SUnit* store = GUCEF_NEW SUnit();
    store->kind = UNIT_STORE_BLOB;
    store->encoding = preferred;
    file.stage = STAGE_STORING;
    return QueueUnit( file, store );
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::FinishStoring( SFile& file, CReleasePublishResult& result )
{GUCEF_TRACE;

    if ( !CollectUnitErrors( file, result ) || file.units.empty() )
        return false;
    const SUnit& unit = *file.units.back();
    file.encoding = unit.storedEncoding;
    file.storedSize = unit.storedSize;
    file.ClearUnits();
    m_progress.AddBlobWritten( file.storedSize );
    file.stage = STAGE_DONE;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::ProcessFiles( const CReleaseRepository& repository, CReleasePublishResult& result )
{GUCEF_TRACE;

    TFileVector inFlight;
    size_t next = 0;
    bool failed = false;
    for ( ;; )
    {
        const bool cancelled = IsCancelled();
        while ( !cancelled && !failed && inFlight.size() < m_maxFilesInFlight && next < m_files.size() )
        {
            SFile& file = *m_files[ next++ ];
            if ( !StartHashing( file ) )
            {
                AddError( result, "\"" + file.path + "\" is too large to hash" );
                file.stage = STAGE_FAILED;
                failed = true;
                break;
            }
            inFlight.push_back( &file );
        }
        if ( inFlight.empty() )
            break;

        m_inFlight.AwaitAny( AwaitSliceInMs );
        m_inFlight.RemoveReady();

        size_t i = 0;
        while ( i < inFlight.size() )
        {
            SFile& file = *inFlight[ i ];
            if ( !AreUnitsReady( file ) )
            {
                ++i;
                continue;
            }
            if ( failed || IsCancelled() )
            {
                // nothing new is started; what the tasks of the file made is left for the end of the job
                CollectUnitErrors( file, result );
                file.ClearUnits();
                file.stage = STAGE_FAILED;
            }
            else
            if ( STAGE_HASHING == file.stage )
            {
                if ( !FinishHashing( file, repository, result ) )
                {
                    file.stage = STAGE_FAILED;
                    failed = true;
                }
            }
            else
            if ( STAGE_STORING == file.stage )
            {
                if ( !FinishStoring( file, result ) || !WriteTreeFile( file, repository, result ) )
                {
                    file.stage = STAGE_FAILED;
                    failed = true;
                }
            }

            if ( STAGE_DONE == file.stage || STAGE_FAILED == file.stage )
            {
                if ( STAGE_DONE == file.stage )
                    m_progress.AddFileDone();
                file.ClearUnits();
                inFlight.erase( inFlight.begin() + i );
            }
            else
            {
                ++i;
            }
        }
    }
    return !failed && !IsCancelled();
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::BuildManifest( CReleaseManifest& manifest, CReleasePublishResult& result )
{GUCEF_TRACE;

    manifest = CReleaseManifest();
    manifest.product = m_settings.product;
    manifest.channel = m_settings.channel;
    manifest.sequence = m_sequence;
    manifest.version = m_settings.version.IsNULLOrEmpty() ? CORE::ToString( m_sequence ) : m_settings.version;
    manifest.createdUtc = m_createdUtc;
    manifest.expiresUtc = m_settings.expiresUtc;
    manifest.platforms = m_settings.platforms;
    manifest.minimumEngineVersion = m_settings.minimumEngineVersion;

    TReleaseComponentVector components;
    for ( size_t c=0; c<m_components.size(); ++c )
    {
        CReleaseComponent component;
        component.name = m_components[ c ].name;
        component.ownership = m_components[ c ].ownership;
        component.optional = m_components[ c ].optional;
        components.push_back( component );
    }

    for ( size_t i=0; i<m_files.size(); ++i )
    {
        const SFile& file = *m_files[ i ];
        const SFile& blobOwner = GUCEF_NULL != file.sameContentAs ? *file.sameContentAs : file;
        if ( STAGE_DONE != file.stage || STAGE_DONE != blobOwner.stage )
        {
            AddError( result, "\"" + file.path + "\" was not completed" );
            return false;
        }
        CReleaseFileEntry entry;
        entry.path = file.path;
        entry.size = file.size;
        entry.sha256 = file.sha256;
        entry.merkleRoot = file.merkleRoot;
        entry.blob = file.sha256;
        entry.encoding = blobOwner.encoding;
        entry.storedSize = blobOwner.storedSize;
        entry.executable = file.executable;
        components[ file.component ].files.push_back( entry );
    }

    for ( size_t c=0; c<components.size(); ++c )
    {
        if ( components[ c ].files.empty() )
            AddWarning( result, "the component \"" + components[ c ].name + "\" has no files: it is left out of the release" );
        else
            manifest.components.push_back( components[ c ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishJob::WriteDocuments( const CReleaseRepository& repository, CReleasePublishResult& result )
{GUCEF_TRACE;

    m_progress.SetPhase( CReleasePublishProgress::PHASE_WRITING_MANIFEST );

    CReleaseManifest manifest;
    if ( !BuildManifest( manifest, result ) )
        return false;
    CReleaseValidationReport report;
    manifest.Validate( report );
    if ( !report.IsValid() )
    {
        AddError( result, "the manifest is not valid: " + report.GetFirstErrorDescription() );
        return false;
    }
    for ( size_t w=0; w<report.GetWarnings().size(); ++w )
        AddWarning( result, CORE::CString( CReleaseValidationReport::IssueCodeToString( report.GetWarnings()[ w ].code ) ) + ": " + report.GetWarnings()[ w ].subject );

    CORE::CDynamicBuffer manifestBytes;
    CReleaseManifest readBack;
    if ( !CReleaseRepository::DocumentToBytes( manifest, m_settings.documentCodec, manifestBytes ) ||
         !CReleaseRepository::DocumentFromBytes( manifestBytes, m_settings.documentCodec, readBack ) )
    {
        AddError( result, "the manifest cannot be written with the codec \"" + m_settings.documentCodec + "\" and read back" );
        return false;
    }
    const CORE::CString manifestSha256 = CReleaseRepository::Sha256Hex( manifestBytes );
    CORE::CString manifestName;
    CORE::CString manifestPath;
    if ( !CRepositoryLayout::GetManifestName( m_sequence, manifestSha256, manifestName ) ||
         !CRepositoryLayout::GetManifestPath( m_settings.product, manifestName, manifestPath ) )
    {
        AddError( result, "the manifest cannot be named" );
        return false;
    }

    // a sequence is never reused on a channel: another manifest of the channel with this sequence is from a publish
    // that did not reach its pointer. One that cannot be read may be of the channel too
    CORE::CString::StringVector manifestNames;
    repository.ListManifestNames( m_settings.product, manifestNames );
    const CORE::CString sequencePrefix = CORE::ToString( m_sequence ) + "-";
    for ( size_t i=0; i<manifestNames.size(); ++i )
    {
        if ( manifestNames[ i ] == manifestName || !manifestNames[ i ].StartsWith( sequencePrefix ) )
            continue;
        CORE::CString otherPath;
        CORE::CString readError;
        CORE::CDynamicBuffer otherBytes;
        CReleaseManifest other;
        const bool readable = CRepositoryLayout::GetManifestPath( m_settings.product, manifestNames[ i ], otherPath ) &&
                              repository.ReadDocument( otherPath, otherBytes, readError ) &&
                              CReleaseRepository::DocumentFromBytes( otherBytes, m_settings.documentCodec, other );
        if ( !readable || other.channel == m_settings.channel )
        {
            AddError( result, "the repository has another manifest of the sequence " + CORE::ToString( m_sequence ) + " for the channel " +
                              m_settings.channel + " (" + manifestNames[ i ] + "): publish with a higher sequence" );
            return false;
        }
    }

    CSignedDocument signedManifest;
    signedManifest.SetDocument( manifestBytes );
    if ( !signedManifest.Sign( CSignedDocument::DOCUMENTKIND_MANIFEST, m_seed ) )
    {
        AddError( result, "the manifest cannot be signed" );
        return false;
    }
    if ( IsCancelled() )
        return false;
    CORE::CString error;
    if ( !repository.WriteSignedDocument( manifestPath, signedManifest, error ) )
    {
        AddError( result, "the manifest cannot be written: " + error );
        return false;
    }

    m_progress.SetPhase( CReleasePublishProgress::PHASE_WRITING_POINTER );
    CChannelPointer pointer;
    pointer.product = m_settings.product;
    pointer.channel = m_settings.channel;
    pointer.sequence = m_sequence;
    pointer.manifestName = manifestName;
    pointer.manifestSha256 = manifestSha256;
    pointer.createdUtc = m_createdUtc;
    CReleaseValidationReport pointerReport;
    pointer.Validate( pointerReport );
    CORE::CDynamicBuffer pointerBytes;
    if ( !pointerReport.IsValid() || !CReleaseRepository::DocumentToBytes( pointer, m_settings.documentCodec, pointerBytes ) )
    {
        AddError( result, "the pointer cannot be made: " + pointerReport.GetFirstErrorDescription() );
        return false;
    }
    CSignedDocument signedPointer;
    signedPointer.SetDocument( pointerBytes );
    if ( !signedPointer.Sign( CSignedDocument::DOCUMENTKIND_POINTER, m_seed ) )
    {
        AddError( result, "the pointer cannot be signed" );
        return false;
    }

    // another publisher of the channel since the start: its release stays the current one
    CReleasePublishResult recheck;
    const UInt64 sequenceAtStart = m_previousSequence;
    if ( !ReadCurrentPointer( repository, recheck ) || m_previousSequence != sequenceAtStart )
    {
        m_previousSequence = sequenceAtStart;
        AddError( result, "the pointer of the channel changed while this release was published: publish again with a higher sequence" );
        return false;
    }
    m_sequence = result.sequence;

    if ( IsCancelled() )
        return false;
    CORE::CString pointerPath;
    CRepositoryLayout::GetPointerPath( m_settings.product, m_settings.channel, pointerPath );
    if ( !repository.WriteSignedDocument( pointerPath, signedPointer, error ) )
    {
        AddError( result, "the pointer cannot be written: " + error );
        return false;
    }

    result.manifestName = manifestName;
    result.manifestPath = repository.GetVfsPath( manifestPath );
    result.manifestSha256 = manifestSha256;
    result.pointerPath = repository.GetVfsPath( pointerPath );
    result.manifestBytes = manifestBytes;
    result.pointerBytes = pointerBytes;
    result.manifest = manifest;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
