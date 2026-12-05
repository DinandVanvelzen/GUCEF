/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTASK_H
#include "gucefCORE_CTask.h"
#define GUCEF_CORE_CTASK_H
#endif /* GUCEF_CORE_CTASK_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#include "gucefASSETSTORE_CAssetToolContext.h"
#define GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLJOBTASKDATA_H
#include "gucefASSETSTORE_CAssetToolJobTaskData.h"
#define GUCEF_ASSETSTORE_CASSETTOOLJOBTASKDATA_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLJOBTASKDATA_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETDIGEST_H
#include "gucefASSETSTORE_CAssetDigest.h"
#define GUCEF_ASSETSTORE_CASSETDIGEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDIGEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#include "gucefASSETSTORE_CAssetRootedPath.h"
#define GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#endif /* GUCEF_ASSETSTORE_CASSETROOTEDPATH_H ? */

#include "gucefASSETSTORE_CAssetToolJobTaskConsumer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetToolJobTaskConsumer::ResultReferencePrefix = "assetjob:";
const CORE::CString CAssetToolJobTaskConsumer::FailureReferencePrefix = "assetjob!";
const CORE::CString CAssetToolJobTaskConsumer::DocumentReferencePrefix = "assetdoc:";
const CORE::CString CAssetToolJobTaskConsumer::CompletedReference = "assetjob+completed";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 CycleDelayInMs = 10;
const UInt32 ReportedPaths = 10;

Int64
NowMs( void )
{
    return CAssetToolContext::NowUtcMs();
}

/** The path below the folder, or the path itself when it is not below it */
CORE::CString
RelativeTo( const CORE::CString& folder, const CORE::CString& path )
{
    const CORE::CString base = CAssetRootedPath::NormalizeVfsPath( folder );
    const CORE::CString full = CAssetRootedPath::NormalizeVfsPath( path );
    if ( !base.IsNULLOrEmpty() && 0 == full.HasSubstr( base + "/", true ) )
        return full.CutChars( base.Length() + 1, true );
    return full;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetToolJobTaskConsumer::CAssetToolJobTaskConsumer( void )
    : CORE::CTaskConsumer()
    , m_context( GUCEF_NULL )
    , m_taskTypeName()
    , m_kind()
    , m_commandId()
    , m_serviceJobId()
    , m_mode( MODE_SERVICE_JOB )
    , m_doneSinceMs( 0 )
    , m_uploadId()
    , m_uploadFolder()
    , m_uploadFiles()
    , m_uploadFile( 0 )
    , m_uploadOffset( 0 )
    , m_uploadBytesTotal( 0 )
    , m_uploadBytesDone( 0 )
    , m_uploadIngest()
    , m_reported( false )
    , m_cancelSent( false )
    , m_serviceEnded( false )
    , m_future( CORE::TASKSTATUS_UNDEFINED )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetToolJobTaskConsumer::CAssetToolJobTaskConsumer( CAssetToolContext* context, const CORE::CString& taskTypeName )
    : CORE::CTaskConsumer()
    , m_context( context )
    , m_taskTypeName( taskTypeName )
    , m_kind()
    , m_commandId()
    , m_serviceJobId()
    , m_mode( MODE_SERVICE_JOB )
    , m_doneSinceMs( 0 )
    , m_uploadId()
    , m_uploadFolder()
    , m_uploadFiles()
    , m_uploadFile( 0 )
    , m_uploadOffset( 0 )
    , m_uploadBytesTotal( 0 )
    , m_uploadBytesDone( 0 )
    , m_uploadIngest()
    , m_reported( false )
    , m_cancelSent( false )
    , m_serviceEnded( false )
    , m_future( CORE::TASKSTATUS_UNDEFINED )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetToolJobTaskConsumer::~CAssetToolJobTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolJobTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return m_taskTypeName;
}

/*-------------------------------------------------------------------------*/

void
CAssetToolJobTaskConsumer::FailRun( CORE::CTaskPtr task, TAssetStoreStatus status, const CORE::CString& message )
{GUCEF_TRACE;

    const CORE::CString redacted = m_context->GetRedaction().ForResult( message ).SubstrToIndex( 800, true );
    m_serviceEnded = true;
    ReportRunResultDocument( FailureReferencePrefix + CAssetToolContext::GetErrorCodeOfStatus( status ) + ":" + redacted );
    task->SetTaskStatusExtraInfo( CAssetToolContext::GetErrorCodeOfStatus( status ) + ": " + redacted );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolJobTaskConsumer::OnTaskStart( CORE::CTaskPtr task )
{GUCEF_TRACE;

    // a pool may hand this consumer the next task: every task starts from nothing
    m_kind.Clear();
    m_commandId.Clear();
    m_serviceJobId.Clear();
    m_mode = MODE_SERVICE_JOB;
    m_doneSinceMs = 0;
    m_uploadId.Clear();
    m_uploadFolder.Clear();
    m_uploadFiles.Clear();
    m_uploadFile = 0;
    m_uploadOffset = 0;
    m_uploadBytesTotal = 0;
    m_uploadBytesDone = 0;
    m_uploadIngest = CAssetIngestRequest();
    m_reported = false;
    m_cancelSent = false;
    m_serviceEnded = false;
    m_future = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );

    if ( !CORE::CTaskConsumer::OnTaskStart( task ) )
        return false;
    const CAssetToolJobTaskData* data = task.IsNULL() ? GUCEF_NULL : CORE::CICloneable::CloneableAs< CAssetToolJobTaskData >( task->GetTaskData() );
    if ( GUCEF_NULL == data || GUCEF_NULL == m_context )
    {
        if ( !task.IsNULL() )
            task->SetTaskStatusExtraInfo( "failed: the job has no data or no tool set" );
        return false;
    }
    m_kind = data->kind;
    m_commandId = data->commandId;
    CIAssetStoreService& service = m_context->GetService();
    CORE::CDataNodeSerializableSettings settings;

    if ( "store_ingest" == m_kind )
    {
        CAssetIngestRequest request;
        request.Deserialize( data->request, settings );
        m_future = service.IngestAsync( m_commandId, request );
        m_mode = MODE_INGEST;
        return true;
    }
    if ( "store_ingest_resume" == m_kind )
    {
        const CORE::CString ingestId = data->request.GetAttributeValueOrChildValueByName( "ingestId" ).AsString( CORE::CString::Empty, true );
        m_future = service.ResumeIngestAsync( m_commandId, ingestId );
        m_mode = MODE_INGEST;
        return true;
    }
    if ( "location_verify" == m_kind )
    {
        const CORE::CString locationId = data->request.GetAttributeValueOrChildValueByName( "locationId" ).AsString( CORE::CString::Empty, true );
        m_future = service.VerifyLocationAsync( m_commandId, locationId );
        m_mode = MODE_VERIFY;
        return true;
    }
    if ( "online_import" == m_kind )
    {
        CAssetDownloadRequest request;
        request.Deserialize( data->request, settings );
        CAssetServiceResult started;
        const TAssetStoreStatus status = service.EnqueueDownload( m_commandId, request, started );
        if ( ASSETSTORE_STATUS_OK != status || started.id.IsNULLOrEmpty() )
        {
            task->SetTaskStatusExtraInfo( m_context->GetRedaction().ForResult( CAssetToolContext::GetErrorCodeOfStatus( status ) + ": " +
                ( started.message.IsNULLOrEmpty() ? CORE::CString( "the service did not queue the download" ) : started.message ) ) );
            return false;
        }
        m_serviceJobId = started.id;
        m_mode = MODE_IMPORT;
        return true;
    }
    if ( "local_upload" == m_kind )
        return StartUpload( task, data->request );

    CAssetPipelineRequest request;
    request.Deserialize( data->request, settings );
    CAssetServiceResult started;
    const TAssetStoreStatus status = service.StartPipelineJob( m_commandId, request, started );
    if ( ASSETSTORE_STATUS_OK != status || started.id.IsNULLOrEmpty() )
    {
        task->SetTaskStatusExtraInfo( m_context->GetRedaction().ForResult( CAssetToolContext::GetErrorCodeOfStatus( status ) + ": " +
            ( started.message.IsNULLOrEmpty() ? CORE::CString( "the service did not start the job" ) : started.message ) ) );
        return false;
    }
    m_serviceJobId = started.id;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolJobTaskConsumer::StartUpload( CORE::CTaskPtr task, const CORE::CDataNode& request )
{GUCEF_TRACE;

    CIAssetStoreService& service = m_context->GetService();
    const CORE::CString vfsPath = request.GetAttributeValueOrChildValueByName( "vfsPath" ).AsString( CORE::CString::Empty, true );
    const bool folder = request.GetAttributeValueOrChildValueByName( "folder" ).AsBool( false, true );
    m_uploadIngest = CAssetIngestRequest();
    m_uploadIngest.sourceId = CPrimaryAssetStoreSettings::DiskSourceId;
    m_uploadIngest.item.title = request.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
    m_uploadIngest.licenceClass = request.GetAttributeValueOrChildValueByName( "licenceClass" ).AsString( CORE::CString::Empty, true );
    m_uploadIngest.machineCaller = true;
    m_uploadIngest.copyContent = 1;

    if ( service.IsInProcess() )
    {
        // the store of this process ingests the files where they are: copied into the store, the upload root stays as it is
        m_uploadIngest.contentPath = vfsPath;
        m_future = service.IngestAsync( m_commandId, m_uploadIngest );
        m_mode = MODE_INGEST;
        return true;
    }

    // a remote service: the files go up with their sizes and SHA-256 digests, a block per cycle
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringVector paths;
    if ( folder )
    {
        m_uploadFolder = vfsPath;
        VFS::CVFS::TStringVector files;
        vfs.GetFileList( files, vfsPath, true, true, CORE::CString::Empty, MaxUploadFiles + 1 );
        for ( size_t f=0; f<files.size(); ++f )
            paths.push_back( files[ f ] );
    }
    else
    {
        const Int32 slash = CAssetRootedPath::NormalizeVfsPath( vfsPath ).HasChar( '/', false );
        m_uploadFolder = slash > 0 ? CAssetRootedPath::NormalizeVfsPath( vfsPath ).SubstrToIndex( (UInt32) slash, true ) : CORE::CString::Empty;
        paths.push_back( vfsPath );
    }
    if ( paths.empty() || paths.size() > MaxUploadFiles )
    {
        FailRun( task, ASSETSTORE_STATUS_INVALID_ARGUMENT, paths.empty() ? CORE::CString( "the folder has no files" ) :
                 "the folder has more than " + CORE::ToString( MaxUploadFiles ) + " files" );
        return true;
    }
    for ( size_t p=0; p<paths.size(); ++p )
    {
        if ( task->IsCancellationRequested() )
            return false;
        CAssetFileRecord file;
        UInt64 size = 0;
        const CORE::CString full = folder ? CAssetRootedPath::JoinVfsPath( vfsPath, RelativeTo( vfsPath, paths[ p ] ) ) : paths[ p ];
        if ( !CAssetDigest::ComputeVfsFileDigest( full, CAssetDigest::Sha256, file.digest, &size ) )
        {
            FailRun( task, ASSETSTORE_STATUS_IO_ERROR, "the file " + RelativeTo( m_uploadFolder, full ) + " cannot be read" );
            return true;
        }
        file.path = RelativeTo( m_uploadFolder, full );
        file.sizeBytes = (Int64) size;
        m_uploadFiles.entries.push_back( file );
        m_uploadBytesTotal += size;
    }
    CAssetServiceResult begun;
    const TAssetStoreStatus status = service.BeginUploadFiles( m_commandId.IsNULLOrEmpty() ? CORE::CString::Empty : m_commandId + ".begin",
                                                               m_uploadIngest.item.title, m_uploadFiles, begun );
    if ( ASSETSTORE_STATUS_OK != status || begun.id.IsNULLOrEmpty() )
    {
        FailRun( task, ASSETSTORE_STATUS_OK == status ? ASSETSTORE_STATUS_FAILED : status, begun.message.IsNULLOrEmpty() ? CORE::CString( "the upload cannot begin" ) : begun.message );
        return true;
    }
    m_uploadId = begun.id;
    m_mode = MODE_UPLOAD;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolJobTaskConsumer::CycleIngest( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( !m_future.IsReady() && !m_future.HasNoFuture() )
    {
        MT::ThreadDelay( CycleDelayInMs );
        return false;
    }
    CAssetIngestResult outcome;
    const bool hasOutcome = CIAssetStoreService::TryGetFutureResult( m_future, outcome );
    const TAssetStoreStatus status = hasOutcome ? outcome.status : CIAssetStoreService::GetStatusOfFuture( m_future );
    if ( hasOutcome && !outcome.ingestId.IsNULLOrEmpty() && ASSETSTORE_STATUS_OK != status && ASSETSTORE_STATUS_DUPLICATE != status )
    {
        // the run fails with the ingest: the service may list the ingest only a moment later, the run says it at once
        FailRun( task, status, "ingest " + outcome.ingestId + ": " + outcome.message );
        return true;
    }
    if ( hasOutcome && !outcome.ingestId.IsNULLOrEmpty() )
    {
        m_serviceEnded = true;
        const CORE::CString packId = outcome.packId.IsNULLOrEmpty() ? outcome.duplicateOfPackId : outcome.packId;
        ReportRunResultDocument( ResultReferencePrefix + "ingest:" + outcome.ingestId +
                                 ( packId.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( PackSeparator ) + packId ) );
        task->SetTaskStatusExtraInfo( m_context->GetRedaction().ForResult( CORE::CString( AssetStoreStatusToString( status ) ) + ": " + outcome.message ) );
        return true;
    }
    FailRun( task, status, hasOutcome ? outcome.message : CIAssetStoreService::GetMessageOfFuture( m_future ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolJobTaskConsumer::CycleVerify( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( !m_future.IsReady() && !m_future.HasNoFuture() )
    {
        MT::ThreadDelay( CycleDelayInMs );
        return false;
    }
    CAssetVerificationReport report;
    if ( !CIAssetStoreService::TryGetFutureResult( m_future, report ) || ASSETSTORE_STATUS_OK != CIAssetStoreService::GetStatusOfFuture( m_future ) )
    {
        FailRun( task, CIAssetStoreService::GetStatusOfFuture( m_future ), CIAssetStoreService::GetMessageOfFuture( m_future ) );
        return true;
    }
    // the report is the result: counts and the first paths, bounded
    CORE::CDataNode summary( "summary", GUCEF_DATATYPE_OBJECT );
    summary.SetAttribute( "locationId", report.locationId );
    summary.SetAttribute( "intact", report.IsIntact() );
    summary.SetAttribute( "packsChecked", report.packsChecked );
    summary.SetAttribute( "filesChecked", report.filesChecked );
    summary.SetAttribute( "missingCount", (UInt32) report.missingFiles.size() );
    summary.SetAttribute( "mismatchedCount", (UInt32) report.mismatchedFiles.size() );
    CORE::CString::StringVector missing;
    for ( size_t i=0; i<report.missingFiles.size() && i<ReportedPaths; ++i )
        missing.push_back( m_context->GetRedaction().ForResult( report.missingFiles[ i ] ).SubstrToIndex( 300, true ) );
    CORE::CString::StringVector mismatched;
    for ( size_t i=0; i<report.mismatchedFiles.size() && i<ReportedPaths; ++i )
        mismatched.push_back( m_context->GetRedaction().ForResult( report.mismatchedFiles[ i ] ).SubstrToIndex( 300, true ) );
    summary.SetValuesOfChildByName( "missing", missing );
    summary.SetValuesOfChildByName( "mismatched", mismatched );
    CORE::CString text;
    COM::CJsonRpcEndpoint::ToJsonText( summary, text );
    m_serviceEnded = true;
    ReportRunResultDocument( DocumentReferencePrefix + text );
    task->SetTaskStatusExtraInfo( report.IsIntact() ? CORE::CString( "the location is intact" ) :
        CORE::ToString( (UInt32) report.missingFiles.size() ) + " missing and " + CORE::ToString( (UInt32) report.mismatchedFiles.size() ) + " changed files" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolJobTaskConsumer::CycleImport( CORE::CTaskPtr task )
{GUCEF_TRACE;

    CIAssetStoreService& service = m_context->GetService();
    if ( !m_reported )
    {
        ReportRunResultDocument( ResultReferencePrefix + m_serviceJobId );
        m_reported = true;
    }
    CAssetJobEntry job;
    if ( ASSETSTORE_STATUS_OK != service.GetJob( m_serviceJobId, job ) )
    {
        m_serviceEnded = true;
        task->SetTaskStatusExtraInfo( "not-found: the service no longer knows the job" );
        return true;
    }
    ReportRunProgress( job.itemsDone, job.itemsTotal, m_context->GetRedaction().ForResult( job.kind + ": " + job.message ).SubstrToIndex( 400, true ) );
    if ( !job.IsEnded() )
    {
        MT::ThreadDelay( CycleDelayInMs );
        return false;
    }
    if ( "download" != job.kind || ASSETJOB_STATE_DONE != job.state )
    {
        // the ingest ended, or the download failed or was cancelled: the job of the service says how
        m_serviceEnded = true;
        task->SetTaskStatusExtraInfo( m_context->GetRedaction().ForResult( CORE::CString( AssetJobStateToString( job.state ) ) +
            ( job.message.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + job.message ) ).SubstrToIndex( 400, true ) );
        return true;
    }
    if ( !job.followJobId.IsNULLOrEmpty() )
    {
        // the ingest took the files over: the run follows it, and names it as its result
        m_serviceJobId = job.followJobId;
        ReportRunResultDocument( ResultReferencePrefix + m_serviceJobId );
        return false;
    }
    if ( 0 == m_doneSinceMs )
        m_doneSinceMs = NowMs();
    if ( NowMs() - m_doneSinceMs > (Int64) FollowWaitMs )
    {
        FailRun( task, ASSETSTORE_STATUS_FAILED, "the download is done but no ingest took its files over: see transfer_queue" );
        return true;
    }
    MT::ThreadDelay( CycleDelayInMs );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolJobTaskConsumer::CycleUpload( CORE::CTaskPtr task )
{GUCEF_TRACE;

    CIAssetStoreService& service = m_context->GetService();
    if ( m_uploadFile < m_uploadFiles.entries.size() )
    {
        const CAssetFileRecord& file = m_uploadFiles.entries[ m_uploadFile ];
        const UInt64 size = (UInt64) file.sizeBytes;
        CORE::CDynamicBuffer block;
        if ( size > 0 )
        {
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            VFS::TBasicVfsResourcePtr resource = vfs.GetFile( CAssetRootedPath::JoinVfsPath( m_uploadFolder, file.path ), "rb", false );
            CORE::IOAccessPtr access = resource.IsNULL() ? CORE::IOAccessPtr() : resource->GetAccess();
            const UInt64 left = size - m_uploadOffset;
            const UInt32 wanted = left > UploadBlockBytes ? UploadBlockBytes : (UInt32) left;
            block.SetBufferSize( wanted );
            UInt32 read = 0;
            if ( !access.IsNULL() && 0 == access->Setpos( m_uploadOffset ) )
                read = access->Read( block.GetBufferPtr(), 1, wanted );
            if ( read != wanted )
            {
                CAssetServiceResult aborted;
                service.AbortUpload( CORE::CString::Empty, m_uploadId, aborted );
                FailRun( task, ASSETSTORE_STATUS_IO_ERROR, "the file " + file.path + " cannot be read" );
                return true;
            }
            block.SetDataSize( read );
        }
        CAssetServiceResult written;
        const TAssetStoreStatus status = service.WriteUploadBlock( m_uploadId, file.path, m_uploadOffset, block, written );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            CAssetServiceResult aborted;
            service.AbortUpload( CORE::CString::Empty, m_uploadId, aborted );
            FailRun( task, status, written.message.IsNULLOrEmpty() ? CORE::CString( "the upload of " ) + file.path + " failed" : written.message );
            return true;
        }
        m_uploadOffset += block.GetDataSize();
        m_uploadBytesDone += block.GetDataSize();
        if ( m_uploadOffset >= size )
        {
            ++m_uploadFile;
            m_uploadOffset = 0;
        }
        ReportRunProgress( (UInt32) m_uploadFile, (UInt32) m_uploadFiles.entries.size(), "upload: " + CORE::ToString( m_uploadBytesDone ) + " of " +
                           CORE::ToString( m_uploadBytesTotal ) + " bytes" );
        return false;
    }

    // every file is there: the commit checks the digests and ingests the upload
    CAssetServiceResult committed;
    const TAssetStoreStatus status = service.CommitUpload( m_commandId.IsNULLOrEmpty() ? CORE::CString::Empty : m_commandId + ".commit", m_uploadId, m_uploadIngest, committed );
    m_uploadId.Clear();
    if ( committed.id.IsNULLOrEmpty() )
    {
        FailRun( task, ASSETSTORE_STATUS_OK == status ? ASSETSTORE_STATUS_FAILED : status, committed.message.IsNULLOrEmpty() ? CORE::CString( "the upload was not ingested" ) : committed.message );
        return true;
    }
    m_serviceEnded = true;
    ReportRunResultDocument( ResultReferencePrefix + "ingest:" + committed.id +
                             ( committed.relatedId.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( PackSeparator ) + committed.relatedId ) );
    task->SetTaskStatusExtraInfo( m_context->GetRedaction().ForResult( CORE::CString( AssetStoreStatusToString( status ) ) + ": " + committed.message ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolJobTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context )
        return true;
    CIAssetStoreService& service = m_context->GetService();

    // asked to cancel: the job of the service is told, and the task is not done (see the class description)
    if ( task->IsCancellationRequested() )
    {
        CancelServiceJob();
        return false;
    }
    if ( m_serviceEnded )
        return true;

    switch ( m_mode )
    {
        case MODE_INGEST:   return CycleIngest( task );
        case MODE_VERIFY:   return CycleVerify( task );
        case MODE_IMPORT:   return CycleImport( task );
        case MODE_UPLOAD:   return CycleUpload( task );
        default:            break;
    }

    if ( !m_reported )
    {
        ReportRunResultDocument( ResultReferencePrefix + m_serviceJobId );
        m_reported = true;
    }
    CAssetJobEntry job;
    if ( ASSETSTORE_STATUS_OK != service.GetJob( m_serviceJobId, job ) )
    {
        m_serviceEnded = true;
        task->SetTaskStatusExtraInfo( "not-found: the service no longer knows the job" );
        return true;
    }
    ReportRunProgress( job.itemsDone, job.itemsTotal, m_context->GetRedaction().ForResult( job.message ).SubstrToIndex( 400, true ) );
    if ( job.IsEnded() )
    {
        m_serviceEnded = true;
        task->SetTaskStatusExtraInfo( m_context->GetRedaction().ForResult( CORE::CString( AssetJobStateToString( job.state ) ) +
            ( job.message.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + job.message ) ).SubstrToIndex( 400, true ) );
        return true;
    }
    MT::ThreadDelay( CycleDelayInMs );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CAssetToolJobTaskConsumer::CancelServiceJob( void )
{GUCEF_TRACE;

    if ( m_cancelSent || m_serviceEnded || GUCEF_NULL == m_context )
        return;
    m_cancelSent = true;
    if ( !m_serviceJobId.IsNULLOrEmpty() )
    {
        CAssetServiceResult cancelled;
        m_context->GetService().ControlJob( m_commandId.IsNULLOrEmpty() ? CORE::CString::Empty : m_commandId + ".cancel", m_serviceJobId, ASSETJOB_ACTION_CANCEL, cancelled );
    }
    if ( !m_uploadId.IsNULLOrEmpty() )
    {
        CAssetServiceResult aborted;
        m_context->GetService().AbortUpload( CORE::CString::Empty, m_uploadId, aborted );
        m_uploadId.Clear();
    }
    if ( !m_future.HasNoFuture() )
        m_future.RequestCancellation();
}

/*-------------------------------------------------------------------------*/

void
CAssetToolJobTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

    // a task that ends before the job of the service did (a cancellation the delegator acted on before a cycle of
    // this consumer saw it, a stop of the scheduler) leaves no job of the service running
    CancelServiceJob();
    CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetToolJobTaskConsumer::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetToolJobTaskConsumer";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
