/*
 *  gucefASSETSTORE_TestApp: tests of the gucefASSETSTORE module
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

#include "gucefMT_CScopeMutex.h"
#include "dvcppstringutils.h"
#include "gucefASSETSTORE_CAssetServiceOperations.h"
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefVFS_CVFS.h"

#ifndef TESTASSETSTORESUPPORT_H
#include "TestAssetStoreSupport.h"
#define TESTASSETSTORESUPPORT_H
#endif /* TESTASSETSTORESUPPORT_H ? */

#include "gucefIMAGE_CPixelMap.h"
#include "gucefIMAGE_CPngImageCodec.h"

#include "TestToolsFakeService.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace ASSETSTORETEST {

using namespace GUCEF;
using namespace GUCEF::ASSETSTORE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A PNG of noise, which does not compress */
bool
MakeNoisePng( UInt32 size, CORE::CDynamicBuffer& png )
{
    GUCEF::vector< UInt8 > pixels( (size_t) size * size * 3 );
    UInt32 state = 2463534242u;
    for ( size_t i=0; i<pixels.size(); ++i )
    {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        pixels[ i ] = (UInt8) state;
    }
    IMAGE::CPixelMap map( &pixels[ 0 ], size, size, IMAGE::PSF_RGB, GUCEF::DATATYPE_UINT8 );
    CORE::CString problem;
    return IMAGE::CPngImageCodec::EncodePixelMap( map, png, problem );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CToolsFakeService::CToolsFakeService( void )
    : CFakeAssetStoreService()
    , m_toolsLock()
    , m_pipeline()
    , m_changes()
    , m_pipelineCalls()
    , m_changeCalls()
    , m_lastRequests()
    , m_licences()
    , m_assets()
    , m_packs()
    , m_renders( false )
    , m_renderedTargets( 0 )
    , m_sheets( false )
    , m_sheetWithholdReason()
    , m_cacheOnlyRenders( 0 )
    , m_jobSteps( 3 )
    , m_jobFinalState( ASSETJOB_STATE_DONE )
    , m_jobResult( GUCEF_DATATYPE_OBJECT )
    , m_jobUntilCancelled( false )
    , m_jobProgressMessage()
    , m_jobs()
    , m_jobCounter( 0 )
    , m_cancels( 0 )
    , m_revisions()
    , m_revisionCalls()
    , m_lastRevisionRequests()
    , m_hasServiceInfo( false )
    , m_serviceInfo()
    , m_stagedFound( 0 )
{
}

/*-------------------------------------------------------------------------*/

CToolsFakeService::~CToolsFakeService()
{
}

/*-------------------------------------------------------------------------*/

void
CToolsFakeService::SetPipelineAnswer( const CORE::CString& operation, TAssetStoreStatus status, const CORE::CDataNode& document,
                                      const CORE::CString& message, const CORE::CString& nextPageToken, const CORE::CString& changeToken )
{
    MT::CScopeMutex lock( m_toolsLock );
    SAnswerDocument answer;
    answer.status = status;
    answer.document.status = status;
    answer.document.document = document;
    answer.document.message = message;
    answer.document.nextPageToken = nextPageToken;
    answer.document.changeToken = changeToken;
    m_pipeline[ operation ] = answer;
}

/*-------------------------------------------------------------------------*/

void
CToolsFakeService::SetChangeAnswer( const CORE::CString& operation, TAssetStoreStatus status, const CORE::CDataNode& document, const CORE::CString& message )
{
    MT::CScopeMutex lock( m_toolsLock );
    SAnswerDocument answer;
    answer.status = status;
    answer.document.status = status;
    answer.document.document = document;
    answer.document.message = message;
    m_changes[ operation ] = answer;
}

/*-------------------------------------------------------------------------*/

void
CToolsFakeService::SetConverterLicence( const CORE::CString& packId, bool conversionAllowed, bool contentAllowed, const CORE::CString& reason,
                                        const CORE::CString& restriction )
{
    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "packId", packId );
    document.SetAttribute( "recordId", packId + ".licence" );
    document.SetAttribute( "recordFound", true );
    document.SetAttribute( "conversionAllowed", conversionAllowed );
    document.SetAttribute( "reason", conversionAllowed ? CORE::CString::Empty : reason );
    document.SetAttribute( "contentExposure", contentAllowed ? "allowed" : "withheld" );
    document.SetAttribute( "exposureReason", contentAllowed ? CORE::CString::Empty : reason );
    CORE::CDataNode* restrictions = document.AddChild( "restrictions", GUCEF_DATATYPE_ARRAY );
    if ( !restriction.IsNULLOrEmpty() )
        restrictions->AddValueAsChild( restriction );
    SetPipelineAnswer( CAssetPipelineOperations::LicenceCheck + "/" + packId, ASSETSTORE_STATUS_OK, document );
}

/*-------------------------------------------------------------------------*/

void
CToolsFakeService::SetLicence( const CORE::CString& id, const CAssetLicence& licence )
{
    MT::CScopeMutex lock( m_toolsLock );
    m_licences[ id ] = licence;
}

/*-------------------------------------------------------------------------*/

void
CToolsFakeService::SetAsset( const CAssetRecord& asset )
{
    MT::CScopeMutex lock( m_toolsLock );
    m_assets[ asset.m_assetId ] = asset;
}

/*-------------------------------------------------------------------------*/

void
CToolsFakeService::SetPack( const CAssetPackRecord& pack )
{
    MT::CScopeMutex lock( m_toolsLock );
    m_packs[ pack.m_packId ] = pack;
}

/*-------------------------------------------------------------------------*/

void
CToolsFakeService::SetSheets( bool sheets, const CORE::CString& withholdReason )
{
    MT::CScopeMutex lock( m_toolsLock );
    m_sheets = sheets;
    m_sheetWithholdReason = withholdReason;
}

/*-------------------------------------------------------------------------*/

UInt32
CToolsFakeService::GetCacheOnlyRenderCount( void ) const
{
    MT::CScopeMutex lock( m_toolsLock );
    return m_cacheOnlyRenders;
}

/*-------------------------------------------------------------------------*/

void
CToolsFakeService::SetRenders( bool renders )
{
    MT::CScopeMutex lock( m_toolsLock );
    m_renders = renders;
}

/*-------------------------------------------------------------------------*/

UInt32
CToolsFakeService::GetRenderedTargetCount( void ) const
{
    MT::CScopeMutex lock( m_toolsLock );
    return m_renderedTargets;
}

/*-------------------------------------------------------------------------*/

void
CToolsFakeService::SetJobScript( UInt32 steps, TAssetJobState finalState, const CORE::CDataNode& resultDocument, bool runUntilCancelled,
                                 const CORE::CString& progressMessage )
{
    MT::CScopeMutex lock( m_toolsLock );
    m_jobSteps = steps;
    m_jobFinalState = finalState;
    m_jobResult = resultDocument;
    m_jobUntilCancelled = runUntilCancelled;
    m_jobProgressMessage = progressMessage;
}

/*-------------------------------------------------------------------------*/

UInt32
CToolsFakeService::CountPipelineCalls( const CORE::CString& operation ) const
{
    MT::CScopeMutex lock( m_toolsLock );
    GUCEF::map< CORE::CString, UInt32 >::const_iterator i = m_pipelineCalls.find( operation );
    return i != m_pipelineCalls.end() ? (*i).second : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CToolsFakeService::CountChangeCalls( const CORE::CString& operation ) const
{
    MT::CScopeMutex lock( m_toolsLock );
    GUCEF::map< CORE::CString, UInt32 >::const_iterator i = m_changeCalls.find( operation );
    return i != m_changeCalls.end() ? (*i).second : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CToolsFakeService::GetStartedJobCount( void ) const
{
    MT::CScopeMutex lock( m_toolsLock );
    return m_jobCounter;
}

/*-------------------------------------------------------------------------*/

UInt32
CToolsFakeService::GetCancelCount( void ) const
{
    MT::CScopeMutex lock( m_toolsLock );
    return m_cancels;
}

/*-------------------------------------------------------------------------*/

bool
CToolsFakeService::GetLastPipelineRequest( const CORE::CString& operation, CAssetPipelineRequest& request ) const
{
    MT::CScopeMutex lock( m_toolsLock );
    GUCEF::map< CORE::CString, CAssetPipelineRequest >::const_iterator i = m_lastRequests.find( operation );
    if ( i == m_lastRequests.end() )
        return false;
    request = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::RunPipelineQuery( const CAssetPipelineRequest& request, CAssetServiceDocument& result )
{
    CFakeAssetStoreService::RunPipelineQuery( request, result );
    MT::CScopeMutex lock( m_toolsLock );
    ++m_pipelineCalls[ request.operation ];
    m_lastRequests[ request.operation ] = request;
    result.Clear();
    // a decision per pack first (licence_check/<packId>), then the answer of the operation
    TDocumentMap::const_iterator i = m_pipeline.find( request.operation + "/" + request.packId );
    if ( i == m_pipeline.end() )
        i = m_pipeline.find( request.operation );
    if ( i == m_pipeline.end() )
    {
        result.status = ASSETSTORE_STATUS_UNSUPPORTED;
        result.message = "the fake has no answer for " + request.operation;
        return result.status;
    }
    result = (*i).second.document;
    return (*i).second.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::ApplyPipelineChange( const CORE::CString& commandId, const CAssetPipelineRequest& request, CAssetServiceDocument& result )
{
    CFakeAssetStoreService::ApplyPipelineChange( commandId, request, result );
    MT::CScopeMutex lock( m_toolsLock );
    ++m_changeCalls[ request.operation ];
    m_lastRequests[ "apply:" + request.operation ] = request;
    result.Clear();
    TDocumentMap::const_iterator i = m_changes.find( request.operation );
    if ( i == m_changes.end() )
    {
        result.status = ASSETSTORE_STATUS_UNSUPPORTED;
        return result.status;
    }
    result = (*i).second.document;
    return (*i).second.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::StartPipelineJob( const CORE::CString& commandId, const CAssetPipelineRequest& request, CAssetServiceResult& result )
{
    CFakeAssetStoreService::StartPipelineJob( commandId, request, result );
    MT::CScopeMutex lock( m_toolsLock );
    result.Clear();
    // a command id seen before gives the job of that start
    TJobMap::const_iterator seen = m_jobs.find( "cmd:" + commandId );
    if ( !commandId.IsNULLOrEmpty() && seen != m_jobs.end() )
    {
        result.status = ASSETSTORE_STATUS_OK;
        result.id = (*seen).second.jobId;
        result.replayed = true;
        return result.status;
    }
    SJob job;
    job.jobId = "pipeline:pj" + CORE::ToString( ++m_jobCounter );
    job.step = 0;
    job.cancelled = false;
    job.request = request;
    m_jobs[ job.jobId ] = job;
    if ( !commandId.IsNULLOrEmpty() )
        m_jobs[ "cmd:" + commandId ] = job;
    result.status = ASSETSTORE_STATUS_OK;
    result.id = job.jobId;
    return result.status;
}

/*-------------------------------------------------------------------------*/

void
CToolsFakeService::SetJobEntry( const CAssetJobEntry& entry )
{
    MT::CScopeMutex lock( m_toolsLock );
    m_jobEntries[ entry.jobId ] = entry;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::GetJob( const CORE::CString& jobId, CAssetJobEntry& result )
{
    CFakeAssetStoreService::GetJob( jobId, result );
    MT::CScopeMutex lock( m_toolsLock );
    GUCEF::map< CORE::CString, CAssetJobEntry >::const_iterator entry = m_jobEntries.find( jobId );
    if ( entry != m_jobEntries.end() )
    {
        result = (*entry).second;
        return ASSETSTORE_STATUS_OK;
    }
    TJobMap::iterator i = m_jobs.find( jobId );
    if ( i == m_jobs.end() )
        return ASSETSTORE_STATUS_NOT_FOUND;
    SJob& job = (*i).second;
    result.Clear();
    result.jobId = jobId;
    result.kind = "pipeline";
    result.packId = job.request.packId;
    result.detail = job.request.operation;
    if ( job.cancelled )
    {
        result.state = ASSETJOB_STATE_CANCELLED;
        result.message = "cancelled";
        return ASSETSTORE_STATUS_OK;
    }
    if ( job.step < m_jobSteps || m_jobUntilCancelled )
    {
        if ( job.step < m_jobSteps )
            ++job.step;
        result.state = ASSETJOB_STATE_RUNNING;
        result.itemsDone = job.step;
        result.itemsTotal = m_jobSteps;
        result.message = m_jobProgressMessage.IsNULLOrEmpty() ? "asset" + CORE::ToString( job.step ) : m_jobProgressMessage;
        return ASSETSTORE_STATUS_OK;
    }
    result.state = m_jobFinalState;
    result.itemsDone = m_jobSteps;
    result.itemsTotal = m_jobSteps;
    result.message = ASSETJOB_STATE_DONE == m_jobFinalState ? CORE::CString::Empty : m_jobProgressMessage;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::ControlJob( const CORE::CString& commandId, const CORE::CString& jobId, TAssetJobAction action, CAssetServiceResult& result )
{
    CFakeAssetStoreService::ControlJob( commandId, jobId, action, result );
    MT::CScopeMutex lock( m_toolsLock );
    result.Clear();
    TJobMap::iterator i = m_jobs.find( jobId );
    if ( i == m_jobs.end() )
        return ASSETSTORE_STATUS_NOT_FOUND;
    if ( ASSETJOB_ACTION_CANCEL == action )
    {
        (*i).second.cancelled = true;
        ++m_cancels;
    }
    result.status = ASSETSTORE_STATUS_OK;
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::GetJobResult( const CORE::CString& jobId, const CORE::CString& section, const CORE::CString& pageToken, UInt32 maxEntries, CAssetServiceDocument& result )
{
    CFakeAssetStoreService::GetJobResult( jobId, section, pageToken, maxEntries, result );
    MT::CScopeMutex lock( m_toolsLock );
    result.Clear();
    if ( m_jobs.end() == m_jobs.find( jobId ) )
        return ASSETSTORE_STATUS_NOT_FOUND;
    result.status = ASSETSTORE_STATUS_OK;
    result.jobId = jobId;
    result.document = m_jobResult;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::RenderSheet( const CAssetPipelineRequest& request, CAssetServiceDocument& result )
{
    CFakeAssetStoreService::RenderSheet( request, result );
    MT::CScopeMutex lock( m_toolsLock );
    result.Clear();
    if ( !m_renders )
    {
        result.status = ASSETSTORE_STATUS_UNSUPPORTED;
        result.message = "no renderer is given to the service";
        return result.status;
    }
    const CORE::CDataNode* targets = request.arguments.FindChild( "targets" );
    const UInt32 count = GUCEF_NULL != targets ? targets->GetNrOfDirectChildNodes() : 0;
    if ( m_sheets )
    {
        const UInt32 tile = request.arguments.GetAttributeValueOrChildValueByName( "tile" ).AsUInt32( 256, true );
        if ( request.arguments.GetAttributeValueOrChildValueByName( "cacheOnly" ).AsBool( false, true ) )
            ++m_cacheOnlyRenders;
        result.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* list = result.document.AddChild( "targets", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 i=0; i<count; ++i )
        {
            const CORE::CDataNode* target = targets->GetChildAtIndex( i );
            const CORE::CString assetPath = target->GetAttributeValueOrChildValueByName( "assetPath" ).AsString( CORE::CString::Empty, true );
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            CAssetThumbnail image;
            image.kind = "sheet";
            if ( !m_sheetWithholdReason.IsNULLOrEmpty() )
            {
                entry->SetAttribute( "withheld", true );
                entry->SetAttribute( "reason", m_sheetWithholdReason );
                image.status = ASSETSTORE_STATUS_REFUSED;
            }
            else
            {
                entry->SetAttribute( "stage", "source" );
                entry->SetAttribute( "captureId", "cap-" + assetPath.ReplaceChar( '.', '-' ) + "-" + CORE::ToString( tile ) );
                image.status = ASSETSTORE_STATUS_OK;
                MakeNoisePng( tile * 2 + 12, image.encoded );
                ++m_renderedTargets;
            }
            result.images.push_back( image );
        }
        result.status = ASSETSTORE_STATUS_OK;
        return result.status;
    }
    for ( UInt32 i=0; i<count; ++i )
    {
        CAssetThumbnail image;
        image.kind = "sheet";
        image.status = ASSETSTORE_STATUS_OK;
        // a target with this asset path has no picture: its place among the pictures stays empty
        const CORE::CDataNode* target = targets->GetChildAtIndex( i );
        if ( GUCEF_NULL == target || "unrenderable.fbx" != target->GetAttributeValueOrChildValueByName( "assetPath" ).AsString( CORE::CString::Empty, true ) )
            MakePng( 16, 16, false, image.encoded );
        result.images.push_back( image );
        ++m_renderedTargets;
    }
    result.status = ASSETSTORE_STATUS_OK;
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::GetLicence( const CORE::CString& licenceOrPackId, CAssetLicence& result )
{
    CFakeAssetStoreService::GetLicence( licenceOrPackId, result );
    MT::CScopeMutex lock( m_toolsLock );
    GUCEF::map< CORE::CString, CAssetLicence >::const_iterator i = m_licences.find( licenceOrPackId );
    if ( i == m_licences.end() )
        return ASSETSTORE_STATUS_NOT_FOUND;
    result = (*i).second;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::GetAsset( const CORE::CString& assetId, CAssetRecord& result )
{
    CFakeAssetStoreService::GetAsset( assetId, result );
    MT::CScopeMutex lock( m_toolsLock );
    GUCEF::map< CORE::CString, CAssetRecord >::const_iterator i = m_assets.find( assetId );
    if ( i == m_assets.end() )
        return ASSETSTORE_STATUS_NOT_FOUND;
    result = (*i).second;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::GetPack( const CORE::CString& packId, CAssetPackRecord& result )
{
    CFakeAssetStoreService::GetPack( packId, result );
    MT::CScopeMutex lock( m_toolsLock );
    GUCEF::map< CORE::CString, CAssetPackRecord >::const_iterator i = m_packs.find( packId );
    if ( i == m_packs.end() )
        return ASSETSTORE_STATUS_NOT_FOUND;
    result = (*i).second;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

void
CToolsFakeService::SetRevisionAnswer( const CORE::CString& operation, const CORE::CString& mode, TAssetStoreStatus status, const CORE::CDataNode& document,
                                      const CORE::CString& message, const CORE::CString& jobId )
{
    MT::CScopeMutex lock( m_toolsLock );
    SAnswerDocument answer;
    answer.status = status;
    answer.document.status = status;
    answer.document.document = document;
    answer.document.message = message;
    answer.document.jobId = jobId;
    m_revisions[ operation + "|" + mode ] = answer;
}

/*-------------------------------------------------------------------------*/

void
CToolsFakeService::SetServiceInfo( const CAssetServiceInfo& info )
{
    MT::CScopeMutex lock( m_toolsLock );
    m_serviceInfo = info;
    m_hasServiceInfo = true;
}

/*-------------------------------------------------------------------------*/

UInt32
CToolsFakeService::CountRevisionCalls( const CORE::CString& operation, const CORE::CString& mode ) const
{
    MT::CScopeMutex lock( m_toolsLock );
    GUCEF::map< CORE::CString, UInt32 >::const_iterator i = m_revisionCalls.find( operation + "|" + mode );
    return i == m_revisionCalls.end() ? 0 : (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CToolsFakeService::GetLastRevisionRequest( const CORE::CString& operation, CAssetRevisionRequest& request ) const
{
    MT::CScopeMutex lock( m_toolsLock );
    GUCEF::map< CORE::CString, CAssetRevisionRequest >::const_iterator i = m_lastRevisionRequests.find( operation );
    if ( i == m_lastRevisionRequests.end() )
        return false;
    request = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CToolsFakeService::GetStagedContentFound( void ) const
{
    MT::CScopeMutex lock( m_toolsLock );
    return m_stagedFound;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::AnswerRevision( const CORE::CString& operation, const CORE::CString& mode, CAssetServiceDocument& result )
{
    MT::CScopeMutex lock( m_toolsLock );
    ++m_revisionCalls[ operation + "|" + mode ];
    TDocumentMap::const_iterator i = m_revisions.find( operation + "|" + mode );
    if ( i == m_revisions.end() )
    {
        result.status = ASSETSTORE_STATUS_UNSUPPORTED;
        result.message = "unsupported by the fake";
        return result.status;
    }
    result = (*i).second.document;
    return (*i).second.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::GetServiceInfo( CAssetServiceInfo& result )
{
    {
        MT::CScopeMutex lock( m_toolsLock );
        if ( m_hasServiceInfo )
        {
            result = m_serviceInfo;
            return ASSETSTORE_STATUS_OK;
        }
    }
    return CFakeAssetStoreService::GetServiceInfo( result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::PublishRevision( const CORE::CString& commandId, const CAssetRevisionRequest& request, CAssetServiceDocument& result )
{
    {
        MT::CScopeMutex lock( m_toolsLock );
        m_lastRevisionRequests[ CAssetServiceOperations::PublishRevision ] = request;
        if ( request.IsApply() )
        {
            m_stagedFound = 0;
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            for ( size_t a=0; a<request.m_assets.size(); ++a )
                for ( size_t e=0; e<request.m_assets[ a ].entries.size(); ++e )
                    if ( !request.m_assets[ a ].entries[ e ].removes && !request.m_sourceVfsFolder.IsNULLOrEmpty() &&
                         vfs.FileExists( request.m_sourceVfsFolder + "/" + request.m_assets[ a ].entries[ e ].sha256 ) )
                        ++m_stagedFound;
        }
    }
    return AnswerRevision( CAssetServiceOperations::PublishRevision, request.m_mode, result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::SetCurrentRevision( const CORE::CString& commandId, const CAssetRevisionRequest& request, CAssetServiceDocument& result )
{
    {
        MT::CScopeMutex lock( m_toolsLock );
        m_lastRevisionRequests[ CAssetServiceOperations::SetCurrentRevision ] = request;
    }
    return AnswerRevision( CAssetServiceOperations::SetCurrentRevision, request.m_mode, result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::GetAssetRevisions( const CORE::CString& assetId, UInt32 pageIndex, UInt32 pageSize, CAssetServiceDocument& result )
{
    const TAssetStoreStatus status = AnswerRevision( CAssetServiceOperations::GetAssetRevisions, CORE::CString::Empty, result );
    // pages after the first are empty
    if ( ASSETSTORE_STATUS_OK == status && pageIndex > 0 )
    {
        CORE::CDataNode* revisions = result.document.FindChild( "revisions" );
        if ( GUCEF_NULL != revisions )
            revisions->DelSubTree();
    }
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CToolsFakeService::GetRevisionFile( const CORE::CString& assetId, Int64 revision, const CORE::CString& entry, UInt64 offset, UInt32 length, CAssetServiceDocument& result )
{
    return AnswerRevision( CAssetServiceOperations::GetRevisionFile, CORE::CString::Empty, result );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORETEST */

/*-------------------------------------------------------------------------*/
