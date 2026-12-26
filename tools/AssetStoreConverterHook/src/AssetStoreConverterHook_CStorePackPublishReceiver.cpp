/*
 *  AssetStoreConverterHook: publishes a pack project through the service of an asset store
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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#include "AssetConverterLib_CPackProjectOperationResult.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#include "AssetConverterLib_CPackPublishTransfer.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#include "gucefASSETSTORE_CAssetPackProjectOperations.h"
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H
#include "gucefASSETSTORE_CAssetServiceDocument.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H ? */

#include "AssetStoreConverterHook_CStorePackPublishReceiver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** What is read and sent at a time: some blocks of the service, so that not every block waits for the one before it */
const UInt32 WindowBytes = 2 * 1024 * 1024;

const UInt32 PollDelayInMs = 100;

/** How often the state of the job may fail to be read before the publication counts as lost */
const UInt32 MaxFailedPolls = 50;

const UInt32 ProgressParts = 1000;

/** How long an upload waits for the end of the one before it */
const UInt32 MaxUploadWaitInMs = 30000;

/** What the service says about an upload that has to wait, as CRemoteServiceDetailCodes of gucefDRNUTILS has it */
const char* const UploadLimitCode = "UPLOAD_LIMIT";

} // anonymous namespace

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStorePackPublishReceiver::CStorePackPublishReceiver( void )
    : ASSETCONVERTER::CIPackPublishReceiver()
    , m_service( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStorePackPublishReceiver::~CStorePackPublishReceiver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CIPackPublishReceiver*
CStorePackPublishReceiver::For( ASSETSTORE::CIAssetStoreService* service, const CORE::CString& diskFolder )
{GUCEF_TRACE;

    m_service = service;
    return GUCEF_NULL != service && !service->IsInProcess() && diskFolder.IsNULLOrEmpty() ? this : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CStorePackPublishReceiver::SendContent( const CORE::CString& uploadId, const CORE::CString& path, const ASSETCONVERTER::TPackPublishFileVector& files, UInt64 totalBytes, ASSETCONVERTER::CIPackBuildObserver* observer, CORE::CString& sha256, CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CSha256 digest;
    CORE::CDynamicBuffer window;
    window.SetBufferSize( WindowBytes );
    UInt32 filled = 0;
    UInt64 offset = 0;
    for ( size_t f=0; f<files.size(); ++f )
    {
        const ASSETCONVERTER::CPackPublishFile& file = files[ f ];
        VFS::TBasicVfsResourcePtr resource;
        CORE::IOAccessPtr access;
        const bool isText = file.GetSourceVfsPath().IsNULLOrEmpty();
        if ( !isText && 0 != file.GetSize() )
        {
            resource = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( file.GetSourceVfsPath(), "rb", false );
            if ( !resource.IsNULL() )
                access = resource->GetAccess();
            if ( access.IsNULL() )
            {
                reason = "The file \"" + file.GetPath() + "\" cannot be read";
                return false;
            }
        }
        for ( UInt64 done=0; done<file.GetSize(); )
        {
            if ( GUCEF_NULL != observer && observer->IsCancelRequested() )
            {
                reason = "The publication was cancelled";
                return false;
            }
            const UInt64 left = file.GetSize() - done;
            const UInt32 room = WindowBytes - filled;
            const UInt32 wanted = left > room ? room : (UInt32) left;
            if ( isText )
                memcpy( static_cast< char* >( window.GetBufferPtr() ) + filled, file.GetText().C_String() + done, wanted );
            else
            if ( access->Read( static_cast< char* >( window.GetBufferPtr() ) + filled, 1, wanted ) != wanted )
            {
                reason = "The file \"" + file.GetPath() + "\" cannot be read to its end";
                return false;
            }
            done += wanted;
            filled += wanted;
            if ( filled == WindowBytes && !SendWindow( uploadId, path, window, filled, offset, totalBytes, digest, observer, reason ) )
                return false;
        }
    }
    if ( filled > 0 && !SendWindow( uploadId, path, window, filled, offset, totalBytes, digest, observer, reason ) )
        return false;
    UInt8 bytes[ CORE::CSha256::DigestSize ];
    digest.Final( bytes );
    sha256 = CORE::ConvertBytesToLowerHexString( bytes, sizeof( bytes ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStorePackPublishReceiver::SendWindow( const CORE::CString& uploadId, const CORE::CString& path, CORE::CDynamicBuffer& window, UInt32& filled, UInt64& offset, UInt64 totalBytes, CORE::CSha256& digest, ASSETCONVERTER::CIPackBuildObserver* observer, CORE::CString& reason )
{GUCEF_TRACE;

    window.SetDataSize( filled );
    if ( uploadId.IsNULLOrEmpty() )
        digest.Update( window.GetConstBufferPtr(), filled );
    else
    {
        ASSETSTORE::CAssetServiceResult written;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK != m_service->WriteUploadBlock( uploadId, path, offset, window, written ) )
        {
            reason = "The asset store did not take the files: " + written.message;
            return false;
        }
    }
    offset += filled;
    filled = 0;
    if ( GUCEF_NULL != observer && totalBytes > 0 )
        observer->OnProgress( (UInt32) ( offset * ProgressParts / totalBytes ), ProgressParts, uploadId.IsNULLOrEmpty() ? "Reading what is sent" : "Sending the files" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStorePackPublishReceiver::BeginUpload( const CORE::CString& name, const ASSETSTORE::CAssetFileStatPage& entries, ASSETCONVERTER::CIPackBuildObserver* observer, CORE::CString& uploadId, CORE::CString& reason )
{GUCEF_TRACE;

    ASSETSTORE::CAssetServiceResult result;
    for ( UInt32 waited=0; ; waited+=PollDelayInMs )
    {
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == m_service->BeginUploadFiles( CORE::CString::Empty, name, entries, result ) )
        {
            uploadId = result.id;
            return true;
        }
        const bool isOtherOpen = 0 <= result.message.HasSubstr( UploadLimitCode, true );
        if ( !isOtherOpen || waited >= MaxUploadWaitInMs || ( GUCEF_NULL != observer && observer->IsCancelRequested() ) )
            break;
        MT::ThreadDelay( PollDelayInMs );
    }
    reason = "The asset store takes no files: " + result.message;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CStorePackPublishReceiver::Upload( const CORE::CString& name, const CORE::CDataNode& list, const ASSETCONVERTER::TPackPublishFileVector& files, ASSETCONVERTER::CIPackBuildObserver* observer, CORE::CString& uploadId, CORE::CString& code, CORE::CString& reason )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CPackPublishTransfer TTransfer;

    // the list is a file with a text; the content is all files one after the other
    ASSETCONVERTER::TPackPublishFileVector request( 1 );
    request[ 0 ].SetPath( TTransfer::RequestFileName );
    request[ 0 ].SetText( ASSETCONVERTER::CCanonicalJson::ToJson( list ) );
    request[ 0 ].SetSize( request[ 0 ].GetText().ByteSize() - 1 );
    const ASSETCONVERTER::TPackPublishFileVector* const parts[] = { &request, &files };
    const CORE::CString* const paths[] = { &TTransfer::RequestFileName, &TTransfer::ContentFileName };
    UInt64 sizes[] = { request[ 0 ].GetSize(), 0 };
    for ( size_t f=0; f<files.size(); ++f )
        sizes[ 1 ] += files[ f ].GetSize();

    bool isSent = true;
    ASSETSTORE::CAssetFileStatPage entries;
    for ( UInt32 p=0; p<2 && isSent; ++p )
    {
        if ( 0 == sizes[ p ] )
            continue;
        ASSETSTORE::CAssetFileRecord entry;
        entry.path = *paths[ p ];
        entry.sizeBytes = (Int64) sizes[ p ];
        isSent = SendContent( CORE::CString::Empty, *paths[ p ], *parts[ p ], sizes[ p ], observer, entry.digest, reason );
        entries.entries.push_back( entry );
    }
    isSent = isSent && BeginUpload( name, entries, observer, uploadId, reason );
    CORE::CString ignored;
    for ( UInt32 p=0; p<2 && isSent; ++p )
        isSent = 0 == sizes[ p ] || SendContent( uploadId, *paths[ p ], *parts[ p ], sizes[ p ], observer, ignored, reason );
    if ( isSent )
        return true;
    if ( GUCEF_NULL != observer && observer->IsCancelRequested() )
        code = ASSETCONVERTER::CPackProjectOperationResult::CodeCancelled;
    ASSETSTORE::CAssetServiceResult aborted;
    if ( !uploadId.IsNULLOrEmpty() )
        m_service->AbortUpload( CORE::CString::Empty, uploadId, aborted );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CStorePackPublishReceiver::Send( const CORE::CDataNode& request, const ASSETCONVERTER::TPackPublishFileVector& files, ASSETCONVERTER::CIPackBuildObserver* observer, CORE::CDataNode& answer, CORE::CString& code, CORE::CString& reason )
{GUCEF_TRACE;

    code = ASSETCONVERTER::CPackProjectProblem::CodeOutput;
    if ( GUCEF_NULL == m_service )
    {
        reason = "No asset store is open";
        return false;
    }
    ASSETSTORE::CAssetPipelineRequest call;
    call.operation = ASSETSTORE::CAssetPackProjectOperations::Receive;
    call.arguments = request;
    call.apply = true;
    CORE::CString uploadId;
    if ( GUCEF_NULL != request.FindChild( "files" ) )
    {
        CORE::CDataNode list;
        ASSETCONVERTER::CPackPublishTransfer::SplitRequest( call.arguments, files, list );
        if ( !Upload( "project:" + request.GetAttributeValue( "project" ).AsString( CORE::CString::Empty, true ), list, files, observer, uploadId, code, reason ) )
            return false;
        call.arguments.SetAttribute( "uploadId", uploadId );
    }
    ASSETSTORE::CAssetServiceResult started;
    const ASSETSTORE::TAssetStoreStatus status = m_service->StartPipelineJob( CORE::CString::Empty, call, started );
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
    {
        reason = "The asset store does not publish projects: " + started.message;
        code = ASSETSTORE::ASSETSTORE_STATUS_UNSUPPORTED == status || ASSETSTORE::ASSETSTORE_STATUS_INVALID_ARGUMENT == status ? ASSETCONVERTER::CPackProjectOperationResult::CodeNotAvailable
                                                                                                                              : ASSETCONVERTER::CPackProjectOperationResult::CodeRefused;
        // a service that knows the operation has dropped the upload by itself
        if ( !uploadId.IsNULLOrEmpty() )
            m_service->AbortUpload( CORE::CString::Empty, uploadId, started );
        return false;
    }
    const CORE::CString jobId = started.id;
    ASSETSTORE::CAssetJobEntry job;
    bool isCancelSent = false;
    for ( UInt32 failedPolls=0; !job.IsEnded(); )
    {
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK != m_service->GetJob( jobId, job ) )
        {
            if ( ++failedPolls > MaxFailedPolls )
            {
                reason = "The asset store does not say how the publication goes on: compare again (dry run) before it is repeated";
                return false;
            }
        }
        else
        {
            failedPolls = 0;
            if ( GUCEF_NULL != observer && !job.message.IsNULLOrEmpty() && !job.IsEnded() )
                observer->OnProgress( job.itemsDone, job.itemsTotal, job.message );
        }
        if ( !isCancelSent && !job.IsEnded() && GUCEF_NULL != observer && observer->IsCancelRequested() )
        {
            ASSETSTORE::CAssetServiceResult ignored;
            m_service->ControlJob( CORE::CString::Empty, jobId, ASSETSTORE::ASSETJOB_ACTION_CANCEL, ignored );
            isCancelSent = true;
        }
        if ( !job.IsEnded() )
            MT::ThreadDelay( PollDelayInMs );
    }
    ASSETSTORE::CAssetServiceDocument document;
    const ASSETSTORE::TAssetStoreStatus outcome = m_service->GetJobResult( jobId, CORE::CString::Empty, CORE::CString::Empty, 0, document );
    answer = document.document;
    if ( ASSETSTORE::ASSETJOB_STATE_DONE == job.state && ASSETSTORE::ASSETSTORE_STATUS_OK == outcome )
    {
        code.Clear();
        return true;
    }
    const CORE::CString said = answer.GetAttributeValue( "code" ).AsString( CORE::CString::Empty, true );
    if ( ASSETSTORE::ASSETJOB_STATE_CANCELLED == job.state )
        code = ASSETCONVERTER::CPackProjectOperationResult::CodeCancelled;
    else
    if ( !said.IsNULLOrEmpty() )
        code = said;
    reason = !document.message.IsNULLOrEmpty() ? document.message : ( !job.message.IsNULLOrEmpty() ? job.message : CORE::CString( "The asset store did not publish the project" ) );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
