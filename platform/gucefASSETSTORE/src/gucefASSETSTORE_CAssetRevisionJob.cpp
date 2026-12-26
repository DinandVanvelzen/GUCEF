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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#include "gucefASSETSTORE_CLocalAssetStoreService.h"
#define GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#define GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKREGENERATION_H
#include "gucefASSETSTORE_CAssetPackRegeneration.h"
#define GUCEF_ASSETSTORE_CASSETPACKREGENERATION_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKREGENERATION_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECOVERY_H
#include "gucefASSETSTORE_CAssetRevisionRecovery.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONRECOVERY_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECOVERY_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#include "gucefASSETSTORE_CAssetRevisionRecords.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETOVERLAY_H
#include "gucefASSETSTORE_CAssetTargetOverlay.h"
#define GUCEF_ASSETSTORE_CASSETTARGETOVERLAY_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETOVERLAY_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONPLAN_H
#include "gucefASSETSTORE_CAssetRevisionPlan.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONPLAN_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONPLAN_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKINDEXOPTIONS_H
#include "gucefASSETSTORE_CAssetPackIndexOptions.h"
#define GUCEF_ASSETSTORE_CASSETPACKINDEXOPTIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKINDEXOPTIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKINDEXOUTCOME_H
#include "gucefASSETSTORE_CAssetPackIndexOutcome.h"
#define GUCEF_ASSETSTORE_CASSETPACKINDEXOUTCOME_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKINDEXOUTCOME_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#include "gucefASSETSTORE_CAssetRevisionJob.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Holds the journal of the revisions of a pack for the life of the job (CPrimaryAssetStore::HoldRevisionJournal()) */
class CRevisionJournalHold
{
    public:

    CRevisionJournalHold( CPrimaryAssetStore& store, const CORE::CString& packId )
        : m_store( store )
        , m_packId( packId )
    {
        m_store.HoldRevisionJournal( m_packId );
    }

    ~CRevisionJournalHold()
    {
        m_store.ReleaseRevisionJournal( m_packId );
    }

    private:

    CRevisionJournalHold( const CRevisionJournalHold& src );
    CRevisionJournalHold& operator=( const CRevisionJournalHold& src );

    CPrimaryAssetStore& m_store;
    CORE::CString m_packId;
};

CORE::CString
OriginOf( const CAssetRevisionSet& set )
{GUCEF_TRACE;

    return CAssetRevisionSet::KindMakeCurrent == set.kind ? CAssetRevisionRecords::OriginMakeCurrent : CAssetRevisionRecords::OriginPublish;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetRevisionJob::ProblemTargetBaseChanged = "TARGET_BASE_CHANGED";

/*-------------------------------------------------------------------------*/

CAssetRevisionJob::CAssetRevisionJob( CLocalAssetStoreService& service, const CORE::CString& jobId, const CAssetPipelineRequest& request,
                                      CIAssetConversionObserver* observer )
    : m_service( service )
    , m_jobId( jobId )
    , m_request( request )
    , m_observer( observer )
    , m_threads( 0 )
    , m_threadPoolName()
    , m_set()
    , m_revisions()
    , m_jobMode()
    , m_rootPath()
    , m_locationRoot()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionJob::SetThreadShare( UInt32 threads, const CORE::CString& threadPoolName )
{GUCEF_TRACE;

    m_threads = threads;
    m_threadPoolName = threadPoolName;
}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionJob::MakeRequest( const CAssetRevisionSet& set, const GUCEF::vector< CAssetRevision >& revisions, const CORE::CString& jobMode,
                                const CORE::CString& caller, bool machine, CAssetPipelineRequest& request )
{GUCEF_TRACE;

    request.Clear();
    request.operation = CAssetPipelineOperations::RevisionApply;
    request.packId = set.packId;
    request.machineCaller = machine;
    for ( size_t r=0; r<revisions.size(); ++r )
        request.assets.push_back( revisions[ r ].assetPath );
    request.arguments.Clear();
    request.arguments.SetName( "arguments" );
    request.arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
    request.arguments.SetAttribute( "packId", set.packId );
    request.arguments.SetAttribute( "caller", caller );
    request.arguments.SetAttribute( "machine", machine );
    request.arguments.SetAttribute( "jobMode", jobMode );
    CORE::CDataNodeSerializableSettings settings;
    CORE::CDataNode* setNode = request.arguments.AddChild( "set", GUCEF_DATATYPE_OBJECT );
    set.Serialize( *setNode, settings );
    CORE::CDataNode* revisionsNode = request.arguments.AddChild( "revisions", GUCEF_DATATYPE_ARRAY );
    for ( size_t r=0; r<revisions.size(); ++r )
        revisions[ r ].Serialize( *revisionsNode->AddChild( "revision", GUCEF_DATATYPE_OBJECT ), settings );
}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionJob::Progress( const CORE::CString& text )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_observer )
        m_observer->OnConversionProgress( 0, 0, text );
}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionJob::ReloadIndex( void )
{GUCEF_TRACE;

    CPrimaryAssetStore* store = m_service.GetPrimaryStore();
    if ( GUCEF_NULL == store )
        return;
    // the document the regenerated intermediate holds is loaded; nothing is built here
    CAssetPackIndexOptions options;
    options.allowBuild = false;
    options.notify = true;
    try
    {
        CAssetPackIndexOutcome outcome;
        store->RunIndexPack( m_set.packId, options, outcome, GUCEF_NULL, store->GetStorageScanSettings().lockWaitMs );
    }
    catch ( const timeout_exception& )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetRevisionJob: " << m_jobId << ": the pack index of pack " << m_set.packId << " was not loaded (run the job index-pack)" );
    }
    m_service.RecordChange( ASSETCHANGE_PACK_UPDATED, m_set.packId );
    m_service.RecordChange( ASSETCHANGE_PACK_INDEX_UPDATED, m_set.packId );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionJob::Finish( TAssetStoreStatus status, CAssetServiceDocument& result )
{GUCEF_TRACE;

    CORE::CDataNode& document = result.document;
    document.SetAttribute( "setId", m_set.setId );
    document.SetAttribute( "state", m_set.state );
    document.SetAttribute( "status", CORE::CString( AssetStoreStatusToString( status ) ) );
    if ( !m_set.problem.IsNULLOrEmpty() )
        document.SetAttribute( "problem", m_set.problem );
    CORE::CDataNode* revisionsNode = document.AddChild( "revisions", GUCEF_DATATYPE_OBJECT );
    revisionsNode->SetAttribute( "setId", m_set.setId );
    revisionsNode->SetAttribute( "kind", m_set.kind );
    revisionsNode->SetAttribute( "state", m_set.state );
    CORE::CDataNode* assetsNode = revisionsNode->AddChild( "assets", GUCEF_DATATYPE_ARRAY );
    for ( CAssetRevisionSet::TRevisionMap::const_iterator r=m_set.revisions.begin(); r!=m_set.revisions.end(); ++r )
    {
        CORE::CDataNode* assetNode = assetsNode->AddChild( "asset", GUCEF_DATATYPE_OBJECT );
        const bool review = m_set.needsReviewAssets.end() != m_set.needsReviewAssets.find( (*r).first );
        assetNode->SetAttribute( "assetId", (*r).first );
        assetNode->SetAttribute( "revision", (*r).second );
        assetNode->SetAttribute( "state", CAssetRevisionSet::StateApplied == m_set.state ? ( review ? CAssetRevision::StateNeedsReview : CAssetRevision::StateCurrent ) :
                                          ( CAssetRevisionSet::StateFailed == m_set.state ? CAssetRevision::StateFailed : m_set.state ) );
    }
    ReportStorage( *revisionsNode );
    // the entries withheld by the overlay of the cook
    const CORE::CDataNode* regeneration = document.FindChild( "regeneration" );
    if ( GUCEF_NULL != regeneration )
    {
        // one overlay report per target that was cooked
        const CORE::CDataNode::TConstDataNodeSet overlays = regeneration->FindChildrenOfType( "overlay" );
        for ( CORE::CDataNode::TConstDataNodeSet::const_iterator o=overlays.begin(); o!=overlays.end(); ++o )
            if ( GUCEF_NULL != (*o)->FindChild( "withheldEntries" ) )
                revisionsNode->AddChild( *(*o)->FindChild( "withheldEntries" ) );
    }
    CORE::CString text = m_set.kind + " " + m_set.setId + " of pack " + m_set.packId + ": " + m_set.state;
    if ( !m_set.needsReviewAssets.empty() )
        text += ", " + CORE::ToString( (UInt32) m_set.needsReviewAssets.size() ) + " asset(s) need review";
    if ( !m_set.problem.IsNULLOrEmpty() )
        text += " (" + m_set.problem + ")";
    document.SetAttribute( "summary", text );
    result.message = text;
    result.jobId = m_jobId;
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetRevisionJob: " << m_jobId << " " << text );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionJob::Interrupted( CAssetServiceDocument& result )
{GUCEF_TRACE;

    // the close of the service stopped the job: the set stays stored with its journal marker, the job of the restored queue
    // goes on with its cook
    result.document.SetAttribute( "setId", m_set.setId );
    result.document.SetAttribute( "state", m_set.state );
    result.document.SetAttribute( "interrupted", true );
    result.message = m_set.kind + " " + m_set.setId + " of pack " + m_set.packId + ": interrupted by the close of the service, it goes on after the restart";
    result.jobId = m_jobId;
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetRevisionJob: " << m_jobId << " " << result.message );
    return ASSETSTORE_STATUS_CANCELLED;
}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionJob::ReportStorage( CORE::CDataNode& revisionsNode )
{GUCEF_TRACE;

    if ( m_rootPath.IsNULLOrEmpty() )
        return;
    CAssetRevisionStore store( CPackStorageLayout( m_rootPath ), m_locationRoot );
    UInt64 bytes = 0;
    UInt32 objects = 0;
    if ( ASSETSTORE_STATUS_OK != store.MeasureObjects( bytes, objects ) )
        return;
    const UInt64 warningBytes = m_service.GetRevisionStoreWarningBytes();
    revisionsNode.SetAttribute( "packStoredBytes", bytes );
    revisionsNode.SetAttribute( "packStoredObjects", objects );
    if ( warningBytes > 0 && bytes > warningBytes )
    {
        revisionsNode.SetAttribute( "packStoreAboveWarning", true );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetRevisionJob: The revision store of pack " << m_set.packId << " holds " << bytes << " bytes in " << objects <<
                           " file(s), more than the warning size of " << warningBytes << " bytes (revisions storeWarningBytes); all revisions are kept" );
    }
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionJob::Fail( const CORE::CString& code, const CORE::CString& problem, bool stored, CAssetServiceDocument& result )
{GUCEF_TRACE;

    m_set.state = CAssetRevisionSet::StateFailed;
    m_set.problem = code + ": " + problem;
    m_set.finishedUtcMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    if ( !stored )
        m_set.revisions.clear();
    CPrimaryAssetStore* store = m_service.GetPrimaryStore();
    if ( GUCEF_NULL != store && !m_rootPath.IsNULLOrEmpty() )
    {
        CAssetRevisionWriter writer( CPackStorageLayout( m_rootPath ), m_locationRoot, CAssetStoreGlobal::Instance()->GetAdjustmentKindTable(),
                                     CAssetStoreGlobal::Instance()->GetTargetTable() );
        CORE::CString written;
        MT::CScopeMutex indexLock( store->GetIndexLock() );
        if ( ASSETSTORE_STATUS_OK != writer.FinishSet( store->GetCatalogue(), m_set, OriginOf( m_set ), written ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetRevisionJob: " << m_jobId << ": the failed set " << m_set.setId << " cannot be recorded: " << written );
    }
    return Finish( "CANCELLED" == code ? ASSETSTORE_STATUS_CANCELLED : ASSETSTORE_STATUS_FAILED, result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionJob::Run( CAssetServiceDocument& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CDataNode& document = result.document;
    document.SetName( "result" );
    document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "operation", m_request.operation );

    CORE::CDataNodeSerializableSettings settings;
    const CORE::CDataNode* setNode = m_request.arguments.FindChild( "set" );
    if ( GUCEF_NULL == setNode || !m_set.Deserialize( *setNode, settings ) || !CAssetRevisionSet::IsValidSetId( m_set.setId ) )
    {
        result.message = "the job carries no valid change set";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    m_set.jobId = m_jobId;
    m_jobMode = m_request.arguments.GetAttributeValueOrChildValueByName( "jobMode" ).AsString( CAssetRevisionPlan::JobIntermediate, true );
    const CORE::CDataNode* revisionsNode = m_request.arguments.FindChild( "revisions" );
    if ( GUCEF_NULL != revisionsNode )
    {
        for ( CORE::CDataNode::const_iterator i = revisionsNode->ConstBegin(); i != revisionsNode->ConstEnd(); ++i )
        {
            CAssetRevision revision;
            revision.Deserialize( *(*i), settings );
            if ( !revision.assetId.IsNULLOrEmpty() )
                m_revisions.push_back( revision );
        }
    }
    document.SetAttribute( "packId", m_set.packId );
    document.SetAttribute( "jobMode", m_jobMode );

    CPrimaryAssetStore* store = m_service.GetPrimaryStore();
    CAssetPackRecord pack;
    if ( GUCEF_NULL == store || ASSETSTORE_STATUS_OK != store->GetPack( m_set.packId, pack ) )
    {
        result.message = "there is no pack " + m_set.packId + " in the catalogue";
        return ASSETSTORE_STATUS_NOT_FOUND;
    }
    if ( !store->IsLocationOnline( pack.m_locationId ) )
    {
        result.message = "the storage location " + pack.m_locationId + " of pack " + pack.m_packId + " is not reachable";
        return ASSETSTORE_STATUS_UNAVAILABLE;
    }
    m_rootPath = pack.m_rootPath;
    m_locationRoot = store->GetLocationRoot( pack.m_locationId );
    CRevisionJournalHold journalHold( *store, pack.m_packId );
    const CPackStorageLayout layout( m_rootPath );
    const CAssetAdjustmentKindTable& kinds = CAssetStoreGlobal::Instance()->GetAdjustmentKindTable();
    const CAssetTargetTable& targets = CAssetStoreGlobal::Instance()->GetTargetTable();
    CAssetRevisionWriter writer( layout, m_locationRoot, kinds, targets );
    CAssetRevisionStore& revisionStore = writer.GetStore();
    CORE::CString code;
    CORE::CString problem;

    // the markers a crash left; the stored set of this job goes on
    CORE::CString::StringVector markers;
    revisionStore.ListJournal( markers );
    if ( !markers.empty() )
    {
        UInt32 recovered = 0;
        CORE::CString note;
        MT::CScopeMutex indexLock( store->GetIndexLock() );
        CAssetRevisionRecovery( layout, m_locationRoot ).Recover( &store->GetCatalogue(), pack.m_packId, recovered, note, m_set.setId );
        if ( recovered > 0 )
            document.SetAttribute( "recovered", note );
    }

    // a set the store has: this job ran before
    CAssetRevisionSet known;
    bool resume = false;
    if ( ASSETSTORE_STATUS_OK == revisionStore.ReadSet( m_set.setId, known ) )
    {
        if ( CAssetRevisionSet::StateApplied == known.state || CAssetRevisionSet::StateFailed == known.state )
        {
            m_set = known;
            return Finish( CAssetRevisionSet::StateApplied == known.state ? ASSETSTORE_STATUS_OK : ASSETSTORE_STATUS_FAILED, result );
        }
        const CORE::CString jobId = m_set.jobId;
        m_set = known;
        m_set.jobId = jobId;
        m_revisions.clear();
        for ( CAssetRevisionSet::TRevisionMap::const_iterator r=m_set.revisions.begin(); r!=m_set.revisions.end(); ++r )
        {
            CAssetRevision revision;
            CORE::CString::StringMap::const_iterator path = m_set.assetPaths.find( (*r).first );
            if ( path == m_set.assetPaths.end() || ASSETSTORE_STATUS_OK != revisionStore.ReadRevision( (*path).second, (*r).second, revision ) )
                return Fail( "IO_ERROR", "the revision " + CORE::ToString( (*r).second ) + " of " + (*r).first + " cannot be read", true, result );
            m_revisions.push_back( revision );
        }
        resume = true;
        document.SetAttribute( "resumed", true );
    }

    if ( !resume )
    {
        // the authoritative check of the bases, under the slot of the pack, and the numbers of the new revisions
        Progress( "checking the base revisions" );
        CAssetRevisionMaterializer current( layout, m_locationRoot, kinds, targets );
        if ( ASSETSTORE_STATUS_OK != current.Load( CAssetRevisionSet::TRevisionMap(), problem ) )
            return Fail( "IO_ERROR", problem, false, result );
        CORE::CString conflicts;
        for ( size_t r=0; r<m_revisions.size(); ++r )
        {
            CAssetRevision& revision = m_revisions[ r ];
            const CAssetRevision* now = current.FindCurrent( revision.assetId );
            const Int64 nowRevision = GUCEF_NULL == now ? 0 : now->revision;
            CAssetRevisionSet::TRevisionMap::const_iterator base = m_set.baseRevisions.find( revision.assetId );
            if ( base == m_set.baseRevisions.end() || (*base).second != nowRevision )
                conflicts += " " + revision.assetId + " (current " + CORE::ToString( nowRevision ) + ")";
            Int64 latest = 0;
            for ( size_t a=0; a<current.GetAllRevisions().size(); ++a )
                if ( current.GetAllRevisions()[ a ].assetId == revision.assetId && current.GetAllRevisions()[ a ].revision > latest )
                    latest = current.GetAllRevisions()[ a ].revision;
            revision.revision = latest + 1;
            revision.parentRevision = nowRevision;
            revision.setId = m_set.setId;
            revision.createdUtcMs = m_set.createdUtcMs;
        }
        if ( !conflicts.IsNULLOrEmpty() )
            return Fail( CAssetRevisionPlan::ProblemRevisionConflict, "the base revision is not current any more for" + conflicts, false, result );

        // the documents, with the journal marker, then the rows
        Progress( "storing the revisions" );
        m_set.state = CAssetRevisionSet::StatePending;
        MT::CScopeMutex indexLock( store->GetIndexLock() );
        if ( ASSETSTORE_STATUS_OK != writer.StoreSet( m_set, m_revisions, CORE::CString::Empty, false, code, problem ) )
        {
            indexLock.EarlyUnlock();
            return Fail( code.IsNULLOrEmpty() ? CORE::CString( "IO_ERROR" ) : code, problem, true, result );
        }
        if ( ASSETSTORE_STATUS_OK != writer.RecordStored( store->GetCatalogue(), m_set, problem ) )
        {
            indexLock.EarlyUnlock();
            return Fail( "DATABASE_ERROR", problem, true, result );
        }
    }

    // the cook
    m_set.state = CAssetRevisionSet::StateCooking;
    if ( ASSETSTORE_STATUS_OK == revisionStore.WriteSet( m_set, problem ) )
    {
        MT::CScopeMutex indexLock( store->GetIndexLock() );
        CAssetRevisionWriter::RewriteCatalogue( store->GetCatalogue(), revisionStore, m_set.packId, problem );
    }
    if ( GUCEF_NULL != m_observer && m_observer->IsCancelRequested() )
    {
        if ( m_service.IsClosing() )
            return Interrupted( result );
        return Fail( "CANCELLED", "the job was cancelled before its cook", true, result );
    }

    CORE::CString::StringVector globs;
    for ( size_t r=0; r<m_revisions.size(); ++r )
        globs.push_back( m_revisions[ r ].assetPath );

    if ( CAssetRevisionPlan::JobNone == m_jobMode )
    {
        // no file changes: the set is applied as it is
        writer.MarkJournal( m_set, CAssetRevisionStore::JournalSwapped, problem );
        m_set.state = CAssetRevisionSet::StateApplied;
        m_set.finishedUtcMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
        MT::CScopeMutex indexLock( store->GetIndexLock() );
        if ( ASSETSTORE_STATUS_OK != writer.FinishSet( store->GetCatalogue(), m_set, OriginOf( m_set ), problem ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetRevisionJob: " << m_jobId << ": the set " << m_set.setId << " is applied, its record waits for the recovery: " << problem );
        indexLock.EarlyUnlock();
        return Finish( ASSETSTORE_STATUS_OK, result );
    }
    if ( CAssetRevisionPlan::JobOverlay == m_jobMode )
    {
        // only target files change: their bases must be the cooked files of now
        CAssetRevisionMaterializer next( layout, m_locationRoot, kinds, targets );
        if ( ASSETSTORE_STATUS_OK != next.Load( m_set.revisions, problem ) )
            return Fail( "IO_ERROR", problem, true, result );
        // every target that has an entry among the revisions, each against its own cooked area
        CORE::CString::StringVector entryTargets;
        for ( size_t r=0; r<m_revisions.size(); ++r )
        {
            for ( size_t e=0; e<m_revisions[ r ].entries.size(); ++e )
            {
                const CAssetRevisionEntry& entry = m_revisions[ r ].entries[ e ];
                if ( entry.IsTargetEntry() && entryTargets.end() == std::find( entryTargets.begin(), entryTargets.end(), entry.targetId ) )
                    entryTargets.push_back( entry.targetId );
            }
        }
        if ( entryTargets.empty() )
            entryTargets.push_back( CAssetTargetTable::DefaultTargetId );
        for ( size_t t=0; t<entryTargets.size(); ++t )
        {
            const CORE::CString cooked = layout.GetCookedFolder( m_locationRoot, CORE::CString::Empty, entryTargets[ t ] );
            if ( ASSETSTORE_STATUS_OK != CAssetTargetOverlay( next ).CheckBases( m_revisions, entryTargets[ t ], cooked, code, problem ) )
                return Fail( code.IsNULLOrEmpty() ? ProblemTargetBaseChanged : code, problem, true, result );
        }
    }

    Progress( "regenerating the adjusted assets" );
    const bool intermediate = CAssetRevisionPlan::JobIntermediate == m_jobMode;
    CAssetPackRegeneration regeneration( *store, GUCEF_NULL, m_observer );
    regeneration.SetJob( m_jobId, "reprocess:" + CORE::CString( intermediate ? "intermediate" : "target" ), "caller=" + m_set.authorCaller + ";set=" + m_set.setId );
    regeneration.SetThreadShare( m_threads, m_threadPoolName );
    regeneration.SetMachineCaller( m_request.machineCaller );
    regeneration.SetRevisionSet( m_set );
    regeneration.SetOverlayOnly( CAssetRevisionPlan::JobOverlay == m_jobMode );
    CORE::CDataNode made( "made", GUCEF_DATATYPE_OBJECT );
    made.SetAttribute( "operation", m_request.operation );
    made.SetAttribute( "step", m_set.kind );
    made.SetAttribute( "jobId", m_jobId );
    made.SetAttribute( "caller", m_set.authorCaller );
    made.SetAttribute( "machine", CAssetRevisionSet::AuthorAgent == m_set.authorKind );
    made.SetAttribute( "atMs", (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() );
    made.SetAttribute( "arguments", "set=" + m_set.setId );
    CAssetConversionOutcome outcome;
    const TAssetStoreStatus status = regeneration.Regenerate( m_set.packId, intermediate ? CAssetPackRegeneration::MODE_INTERMEDIATE : CAssetPackRegeneration::MODE_TARGET,
                                                              globs, true, CORE::CString::StringVector(), false, made, outcome );
    CORE::CDataNode* regenerated = document.AddChild( regeneration.GetReport() );
    if ( GUCEF_NULL != regenerated )
    {
        regenerated->SetName( "regeneration" );
        regenerated->SetAttribute( "status", CORE::CString( AssetStoreStatusToString( status ) ) );
        regenerated->SetAttribute( "message", outcome.message );
    }
    if ( regeneration.IsRevisionSetApplied() )
    {
        m_set = regeneration.GetRevisionSet();
        ReloadIndex();
        return Finish( ASSETSTORE_STATUS_OK, result );
    }

    // the outputs are in place while the record of the set is not: the recovery applies it
    CORE::CString journalState;
    CAssetRevisionSet marked;
    if ( ASSETSTORE_STATUS_OK == revisionStore.ReadJournal( m_set.setId, journalState, marked ) && CAssetRevisionStore::JournalSwapped == journalState )
    {
        UInt32 recovered = 0;
        CORE::CString note;
        {
            MT::CScopeMutex indexLock( store->GetIndexLock() );
            CAssetRevisionRecovery( layout, m_locationRoot ).Recover( &store->GetCatalogue(), pack.m_packId, recovered, note );
        }
        revisionStore.ReadSet( m_set.setId, m_set );
        ReloadIndex();
        return Finish( CAssetRevisionSet::StateApplied == m_set.state ? ASSETSTORE_STATUS_OK : ASSETSTORE_STATUS_FAILED, result );
    }
    if ( ASSETSTORE_STATUS_CANCELLED == status && m_service.IsClosing() )
        return Interrupted( result );
    CORE::CString reason = outcome.message;
    if ( reason.IsNULLOrEmpty() )
        reason = "the regeneration of the assets did not put outputs in place (" + CORE::CString( AssetStoreStatusToString( status ) ) + ")";
    return Fail( ASSETSTORE_STATUS_CANCELLED == status ? CORE::CString( "CANCELLED" ) : CORE::CString( "COOK_FAILED" ), reason, true, result );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
