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

#include <algorithm>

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

#ifndef GUCEF_CORE_CFUTURERESULTGROUP_H
#include "gucefCORE_CFutureResultGroup.h"
#define GUCEF_CORE_CFUTURERESULTGROUP_H
#endif /* GUCEF_CORE_CFUTURERESULTGROUP_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CInstallScanner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CInstallScanner::DefaultThreadPoolName = "patcher.cpu";
const UInt32 CInstallScanner::DefaultChunkSize = 1024 * 1024;
const UInt32 CInstallScanner::DefaultMaxFilesInFlight = 64;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** How long the scan waits for a task to end before it looks at cancellation and progress again */
const Int32 AwaitSliceInMs = 50;

/** How often the listener gets a progress tick */
const UInt64 TickIntervalInMs = 100;

const UInt32 MinChunkSize = 4096;

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** Reads until the buffer is full or the content ends */
UInt32
ReadFully( CORE::CIOAccess& access, UInt8* buffer, UInt32 size )
{GUCEF_TRACE;

    UInt32 total = 0;
    while ( total < size )
    {
        UInt32 read = access.Read( buffer + total, 1, size - total );
        if ( 0 == read )
            break;
        total += read;
    }
    return total;
}

/*-------------------------------------------------------------------------*/

/** The size and modification time of a file through the VFS; false when the VFS has no meta data of it */
bool
GetStamp( VFS::CVFS& vfs, const CORE::CString& vfsPath, UInt64& size, UInt64& modifiedUtc )
{GUCEF_TRACE;

    CORE::CResourceMetaData metaData;
    if ( !vfs.GetFileMetaData( vfsPath, metaData ) || !metaData.hasResourceSizeInBytes )
        return false;
    size = metaData.resourceSizeInBytes;
    modifiedUtc = metaData.hasModifiedDateTime ? metaData.modifiedDateTime.ToUnixEpochBasedTicksInMillisecs() : 0;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FirstSegment( const CORE::CString& path )
{GUCEF_TRACE;

    Int32 slash = path.HasChar( '/', true );
    return slash < 0 ? path : path.SubstrToIndex( (UInt32) slash, true );
}

/*-------------------------------------------------------------------------*/

bool
ScanResultLess( const CReleasePlanner::SScanResult& a, const CReleasePlanner::SScanResult& b )
{
    return CReleaseDocumentRules::ComparePaths( a.path, b.path ) < 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInstallScanner::SSettings::SSettings( void )
    : threadPoolName( DefaultThreadPoolName )
    , threads( 0 )
    , maxFilesInFlight( DefaultMaxFilesInFlight )
    , chunkSize( DefaultChunkSize )
    , verifyMode( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallScanner::SIssue::SIssue( void )
    : kind( ISSUE_VANISHED )
    , path()
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallScanner::SIssue::SIssue( TIssueKind issueKind, const CORE::CString& issuePath, const CORE::CString& issueDetail )
    : kind( issueKind )
    , path( issuePath )
    , detail( issueDetail )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallScanner::SProgress::SProgress( void )
    : filesListed( 0 )
    , filesDone( 0 )
    , filesHashed( 0 )
    , filesTrusted( 0 )
    , filesNotOfInterest( 0 )
    , filesMissing( 0 )
    , issueCount( 0 )
    , bytesToHash( 0 )
    , bytesHashed( 0 )
    , peakChunkBufferBytes( 0 )
    , elapsedMs( 0 )
    , running( false )
    , cancelled( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallScanner::SItem::SItem( void )
    : path()
    , vfsPath()
    , size( 0 )
    , modifiedUtc( 0 )
    , ok( false )
    , exists( true )
    , hasIssue( false )
    , issue( ISSUE_VANISHED )
    , detail()
    , sha256()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallScanner::CInstallScanner( void )
    : m_settings()
    , m_listener( GUCEF_NULL )
    , m_pathsOfInterest()
    , m_cancellationSource()
    , m_hasCancellationSource( false )
    , m_cancel( false )
    , m_progress()
    , m_startMs( 0 )
    , m_lastTickMs( 0 )
    , m_issues()
    , m_lastError()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallScanner::~CInstallScanner()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInstallScanner::SetSettings( const SSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
    if ( m_settings.threadPoolName.IsNULLOrEmpty() )
        m_settings.threadPoolName = DefaultThreadPoolName;
    if ( 0 == m_settings.maxFilesInFlight )
        m_settings.maxFilesInFlight = 1;
    if ( m_settings.chunkSize < MinChunkSize )
        m_settings.chunkSize = MinChunkSize;
}

/*-------------------------------------------------------------------------*/

const CInstallScanner::SSettings&
CInstallScanner::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CInstallScanner::SetListener( IUpdateStageListener* listener )
{GUCEF_TRACE;

    m_listener = listener;
}

/*-------------------------------------------------------------------------*/

void
CInstallScanner::SetPathsOfInterest( const CReleaseDocumentRules::TPathSet& paths )
{GUCEF_TRACE;

    m_pathsOfInterest = paths;
}

/*-------------------------------------------------------------------------*/

void
CInstallScanner::SetCancellationSource( const CORE::CFutureResultSource& source )
{GUCEF_TRACE;

    m_cancellationSource = source;
    m_hasCancellationSource = true;
}

/*-------------------------------------------------------------------------*/

void
CInstallScanner::ClearCancellationSource( void )
{GUCEF_TRACE;

    m_cancellationSource = CORE::CFutureResultSource();
    m_hasCancellationSource = false;
}

/*-------------------------------------------------------------------------*/

void
CInstallScanner::RequestCancellation( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_cancel = true;
}

/*-------------------------------------------------------------------------*/

bool
CInstallScanner::IsCancellationRequested( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_cancel;
}

/*-------------------------------------------------------------------------*/

bool
CInstallScanner::PollCancellation( void )
{GUCEF_TRACE;

    if ( m_hasCancellationSource && m_cancellationSource.IsCancellationRequested() )
        RequestCancellation();
    return IsCancellationRequested();
}

/*-------------------------------------------------------------------------*/

CInstallScanner::SProgress
CInstallScanner::GetProgress( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    SProgress progress = m_progress;
    if ( progress.running )
        progress.elapsedMs = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() - m_startMs;
    return progress;
}

/*-------------------------------------------------------------------------*/

const CInstallScanner::TIssueVector&
CInstallScanner::GetIssues( void ) const
{GUCEF_TRACE;

    return m_issues;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstallScanner::GetLastError( void ) const
{GUCEF_TRACE;

    return m_lastError;
}

/*-------------------------------------------------------------------------*/

void
CInstallScanner::AddBytesHashed( UInt64 bytes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_progress.bytesHashed += bytes;
}

/*-------------------------------------------------------------------------*/

void
CInstallScanner::NoteChunkBuffer( UInt64 bytes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( bytes > m_progress.peakChunkBufferBytes )
        m_progress.peakChunkBufferBytes = bytes;
}

/*-------------------------------------------------------------------------*/

void
CInstallScanner::Notify( IUpdateStageListener::TFileEventKind kind  ,
                         const CORE::CString& path                  ,
                         const CORE::CString& digest                ,
                         const CORE::CString& detail                )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_listener )
        return;
    IUpdateStageListener::SFileEvent fileEvent;
    fileEvent.kind = kind;
    fileEvent.path = path;
    fileEvent.digest = digest;
    fileEvent.detail = detail;
    m_listener->OnStageFileEvent( fileEvent );
}

/*-------------------------------------------------------------------------*/

void
CInstallScanner::Tick( bool force )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_listener )
        return;
    const UInt64 now = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
    if ( !force && now - m_lastTickMs < TickIntervalInMs )
        return;
    m_lastTickMs = now;
    m_listener->OnStageProgress();
}

/*-------------------------------------------------------------------------*/

bool
CInstallScanner::HashItem( SItem* item )
{GUCEF_TRACE;

    // a pool task: it touches its item, the counters under the lock, and nothing else
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    item->ok = false;

    VFS::TBasicVfsResourcePtr file = vfs.GetFile( item->vfsPath, "rb", false );
    CORE::IOAccessPtr access;
    if ( !file.IsNULL() )
        access = file->GetAccess();
    if ( file.IsNULL() || access.IsNULL() || !access->IsValid() )
    {
        item->hasIssue = true;
        if ( !vfs.FileExists( item->vfsPath ) )
        {
            item->exists = false;
            item->issue = ISSUE_VANISHED;
            item->detail = "the file went away before it was read";
        }
        else
        {
            item->issue = ISSUE_UNREADABLE;
            item->detail = "the file cannot be opened for reading";
        }
        return true;
    }

    // a small file gets a small buffer; one byte more than the size sees a file that grew in the same read
    UInt32 bufferSize = m_settings.chunkSize;
    if ( item->size < (UInt64) bufferSize )
        bufferSize = (UInt32) item->size + 1;
    CORE::CDynamicBuffer buffer( bufferSize, true );
    NoteChunkBuffer( buffer.GetBufferSize() );
    UInt8* chunk = static_cast< UInt8* >( buffer.GetBufferPtr() );

    CORE::CSha256 sha256;
    UInt64 total = 0;
    for ( ;; )
    {
        if ( IsCancellationRequested() )
        {
            item->detail = "cancelled";
            return true;
        }
        const UInt32 read = ReadFully( *access, chunk, bufferSize );
        if ( 0 == read )
            break;
        total += read;
        sha256.Update( chunk, read );
        AddBytesHashed( read );
        if ( total > item->size || read < bufferSize )
            break;
    }
    access->Close();
    access.Unlink();
    file.Unlink();

    // the stamp after the read: a file that changed while it was read has no known content
    UInt64 sizeAfter = 0;
    UInt64 modifiedAfter = 0;
    if ( !GetStamp( vfs, item->vfsPath, sizeAfter, modifiedAfter ) )
    {
        item->hasIssue = true;
        item->exists = vfs.FileExists( item->vfsPath );
        item->issue = item->exists ? ISSUE_CHANGED : ISSUE_VANISHED;
        item->detail = item->exists ? "the meta data of the file cannot be read after it was hashed" : "the file went away while it was read";
        return true;
    }
    if ( total != item->size || sizeAfter != item->size || modifiedAfter != item->modifiedUtc )
    {
        item->hasIssue = true;
        item->issue = ISSUE_CHANGED;
        item->detail = "the file changed while it was read: " + CORE::ToString( item->size ) + " bytes listed, " + CORE::ToString( total ) +
                       " read, " + CORE::ToString( sizeAfter ) + " after";
        return true;
    }

    UInt8 digest[ CORE::CSha256::DigestSize ];
    sha256.Final( digest );
    item->sha256 = CORE::ConvertBytesToLowerHexString( digest, CORE::CSha256::DigestSize );
    item->ok = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInstallScanner::FinishItem( SItem& item, CReleasePlanner::TScanResultVector& results )
{GUCEF_TRACE;

    if ( item.ok )
    {
        results.push_back( CReleasePlanner::SScanResult( item.path, true, item.size, item.sha256, item.modifiedUtc ) );
        Notify( IUpdateStageListener::FILE_SCAN_HASHED, item.path, item.sha256, CORE::CString::Empty );
    }
    else
    {
        // unknown content: the planner never uses the file as a source and replaces it where the target has the path
        results.push_back( CReleasePlanner::SScanResult( item.path, item.exists, item.size, CReleasePlanner::UnknownDigest, 0 ) );
        if ( item.hasIssue )
        {
            m_issues.push_back( SIssue( item.issue, item.path, item.detail ) );
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "InstallScanner: \"" << item.path << "\" " << IssueKindToString( item.issue ) << ": " << item.detail );
            IUpdateStageListener::TFileEventKind kind = IUpdateStageListener::FILE_SCAN_VANISHED;
            if ( ISSUE_CHANGED == item.issue )
                kind = IUpdateStageListener::FILE_SCAN_CHANGED;
            else
            if ( ISSUE_UNREADABLE == item.issue )
                kind = IUpdateStageListener::FILE_SCAN_UNREADABLE;
            Notify( kind, item.path, CORE::CString::Empty, item.detail );
        }
    }

    MT::CScopeMutex lock( m_lock );
    ++m_progress.filesDone;
    if ( item.ok )
        ++m_progress.filesHashed;
    if ( item.hasIssue )
        ++m_progress.issueCount;
}

/*-------------------------------------------------------------------------*/

bool
CInstallScanner::Scan( const CORE::CString& contentRoot             ,
                       const CInstallState& state                   ,
                       CReleasePlanner::TScanResultVector& results  )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    results.clear();
    m_issues.clear();
    m_lastError.Clear();
    {
        MT::CScopeMutex lock( m_lock );
        m_progress = SProgress();
        m_progress.running = true;
        m_startMs = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
        m_lastTickMs = m_startMs;
    }
    const CORE::CString root = CReleaseRepository::NormaliseVfsPath( contentRoot );

    // the listing: a content root that is not there is an install without files
    CORE::CString::StringVector relative;
    if ( vfs.DirExists( root ) )
    {
        CORE::CString::StringVector listed;
        if ( !vfs.GetFileList( listed, root, true, true, CORE::CString::EmptyStringSet ) )
        {
            m_lastError = "the install \"" + root + "\" cannot be listed";
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "InstallScanner: " << m_lastError );
            MT::CScopeMutex lock( m_lock );
            m_progress.running = false;
            return false;
        }
        CReleaseRepository::MakeRelativeList( listed, root, relative );
    }
    CReleaseDocumentRules::TPathSet paths;
    for ( size_t i=0; i<relative.size(); ++i )
    {
        if ( FirstSegment( relative[ i ] ) != CReleaseDocumentRules::ReservedTopLevelSegment )
            paths.insert( relative[ i ] );
    }

    // what is trusted, what is not of interest and what is hashed
    TItemVector items;
    UInt64 bytesToHash = 0;
    UInt32 trusted = 0;
    UInt32 notOfInterest = 0;
    UInt32 missing = 0;
    for ( CReleaseDocumentRules::TPathSet::const_iterator p = paths.begin(); p != paths.end(); ++p )
    {
        const CORE::CString& path = (*p);
        const CORE::CString vfsPath = CReleaseRepository::JoinVfsPath( root, path );
        UInt64 size = 0;
        UInt64 modifiedUtc = 0;
        if ( !GetStamp( vfs, vfsPath, size, modifiedUtc ) )
        {
            const bool exists = vfs.FileExists( vfsPath );
            results.push_back( CReleasePlanner::SScanResult( path, exists, 0, CReleasePlanner::UnknownDigest, 0 ) );
            SIssue issue( exists ? ISSUE_UNREADABLE : ISSUE_VANISHED, path, exists ? "the meta data of the file cannot be read" : "the file went away while the scan ran" );
            m_issues.push_back( issue );
            Notify( exists ? IUpdateStageListener::FILE_SCAN_UNREADABLE : IUpdateStageListener::FILE_SCAN_VANISHED, path, CORE::CString::Empty, issue.detail );
            MT::CScopeMutex lock( m_lock );
            ++m_progress.issueCount;
            ++m_progress.filesDone;
            continue;
        }

        const CInstallState::SFileRecord* record = state.FindFile( path );
        if ( !m_settings.verifyMode && GUCEF_NULL != record && !record->sha256.IsNULLOrEmpty() && 0 != modifiedUtc &&
             record->size == size && record->modifiedUtc == modifiedUtc )
        {
            results.push_back( CReleasePlanner::SScanResult( path, true, size, record->sha256, modifiedUtc ) );
            Notify( IUpdateStageListener::FILE_SCAN_TRUSTED, path, record->sha256, CORE::CString::Empty );
            ++trusted;
            continue;
        }
        if ( GUCEF_NULL == record && !m_pathsOfInterest.empty() && m_pathsOfInterest.find( path ) == m_pathsOfInterest.end() )
        {
            results.push_back( CReleasePlanner::SScanResult( path, true, size, CReleasePlanner::UnknownDigest, modifiedUtc ) );
            ++notOfInterest;
            continue;
        }

        SItem* item = GUCEF_NEW SItem();
        item->path = path;
        item->vfsPath = vfsPath;
        item->size = size;
        item->modifiedUtc = modifiedUtc;
        items.push_back( item );
        bytesToHash += size;
    }

    // a recorded file that is not there
    const CInstallState::TFileRecordMap& records = state.GetFiles();
    for ( CInstallState::TFileRecordMap::const_iterator r = records.begin(); r != records.end(); ++r )
    {
        if ( paths.find( (*r).first ) == paths.end() )
        {
            results.push_back( CReleasePlanner::SScanResult( (*r).first, false, 0, CReleasePlanner::UnknownDigest, 0 ) );
            ++missing;
        }
    }

    {
        MT::CScopeMutex lock( m_lock );
        m_progress.filesListed = (UInt32) paths.size();
        m_progress.filesTrusted = trusted;
        m_progress.filesNotOfInterest = notOfInterest;
        m_progress.filesMissing = missing;
        m_progress.filesDone += trusted + notOfInterest;
        m_progress.bytesToHash = bytesToHash;
    }
    Tick( true );

    // the hashing, a bounded number of files at once
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( m_settings.threadPoolName, true );
    if ( !pool.IsNULL() )
    {
        if ( m_settings.threads > 0 )
        {
            pool->SetDesiredMaxTotalNrOfThreads( (Int32) m_settings.threads );
            pool->SetDesiredMinNrOfWorkerThreads( m_settings.threads );
        }
        else
        if ( 0 == pool->GetDesiredMinNrOfWorkerThreads() )
        {
            pool->SetNrOfWorkerThreadsToLogicalCPUs( 1 );
        }
        if ( 0 == pool->GetDesiredMinNrOfWorkerThreads() )
            pool->SetDesiredMinNrOfWorkerThreads( 1 );
    }

    CORE::CFutureResultGroup inFlight;
    typedef GUCEF::vector< std::pair< SItem*, CORE::CFutureResult > > TRunningVector;
    TRunningVector running;
    size_t next = 0;
    bool cancelled = false;
    for ( ;; )
    {
        cancelled = PollCancellation();
        while ( !cancelled && running.size() < m_settings.maxFilesInFlight && next < items.size() )
        {
            SItem* item = items[ next++ ];
            CORE::CFutureResult future( CORE::TASKSTATUS_QUEUEING_FAILED );
            if ( !pool.IsNULL() )
            {
                CORE::CASync async( pool );
                future = async.QueueMemberCallback( this, &CInstallScanner::HashItem, item );
            }
            if ( future.HasNoFuture() )
            {
                // the pool refused it: the work is done here, the future that says so is ready already
                HashItem( item );
            }
            running.push_back( std::pair< SItem*, CORE::CFutureResult >( item, future ) );
            inFlight.Add( future );
        }
        if ( running.empty() )
            break;

        inFlight.AwaitAny( AwaitSliceInMs );
        inFlight.RemoveReady();

        size_t i = 0;
        while ( i < running.size() )
        {
            if ( !running[ i ].second.IsReady() )
            {
                ++i;
                continue;
            }
            SItem* item = running[ i ].first;
            if ( !cancelled && !IsCancellationRequested() )
                FinishItem( *item, results );
            running.erase( running.begin() + i );
        }
        Tick( false );
    }

    for ( size_t i=0; i<items.size(); ++i )
        GUCEF_DELETE items[ i ];
    items.clear();

    cancelled = cancelled || IsCancellationRequested();
    std::sort( results.begin(), results.end(), ScanResultLess );
    {
        MT::CScopeMutex lock( m_lock );
        m_progress.running = false;
        m_progress.cancelled = cancelled;
        m_progress.elapsedMs = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() - m_startMs;
    }
    Tick( true );

    if ( cancelled )
    {
        m_lastError = "the scan was cancelled";
        results.clear();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InstallScanner: The scan of \"" << root << "\" was cancelled" );
        return false;
    }

    const SProgress progress = GetProgress();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InstallScanner: Scanned \"" << root << "\": " << progress.filesListed << " files, " << progress.filesHashed <<
        " hashed (" << progress.bytesHashed << " bytes), " << progress.filesTrusted << " trusted by their record, " << progress.filesMissing <<
        " recorded files missing, " << progress.issueCount << " issues, in " << progress.elapsedMs << " ms" );
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CInstallScanner::IssueKindToString( TIssueKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case ISSUE_VANISHED:    return "vanished";
        case ISSUE_CHANGED:     return "changed";
        case ISSUE_UNREADABLE:  return "unreadable";
        default:                return "unknown";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
