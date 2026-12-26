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

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKGENERATIONS_H
#include "gucefASSETSTORE_CAssetPackGenerations.h"
#define GUCEF_ASSETSTORE_CASSETPACKGENERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKGENERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#include "gucefASSETSTORE_CAssetRevisionRecords.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#include "gucefASSETSTORE_CAssetRevisionWriter.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H ? */

#include "gucefASSETSTORE_CAssetRevisionRecovery.h"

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

bool
CatalogueHasSet( CAssetCatalogue* catalogue, const CORE::CString& setId )
{
    if ( GUCEF_NULL == catalogue || catalogue->GetSchemaVersion() < CAssetRevisionRecords::SchemaVersion )
        return false;
    CORE::CDataTableQuery query;
    query.WhereEquals( "set_id", CORE::CVariant( setId ) );
    CAssetCatalogue::TRowVector rows;
    return ASSETSTORE_STATUS_OK == catalogue->Select( CAssetRevisionRecords::SetsTable, query, rows ) && !rows.empty();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetRevisionRecovery::ProblemInterruptedStoring = "interrupted while storing";
const CORE::CString CAssetRevisionRecovery::ProblemInterrupted = "interrupted";

/*-------------------------------------------------------------------------*/

CAssetRevisionRecovery::CAssetRevisionRecovery( const CPackStorageLayout& layout, const CORE::CString& locationRoot )
    : m_layout( layout )
    , m_locationRoot( locationRoot )
    , m_store( layout, locationRoot )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionRecovery::Recover( CAssetCatalogue* catalogue, const CORE::CString& packId, UInt32& recovered, CORE::CString& note,
                                 const CORE::CString& resumeSetId )
{GUCEF_TRACE;

    recovered = 0;
    note.Clear();
    if ( !m_store.IsSupported() )
        return ASSETSTORE_STATUS_OK;
    CORE::CString::StringVector setIds;
    m_store.ListJournal( setIds );
    if ( setIds.empty() )
        return ASSETSTORE_STATUS_OK;

    TAssetStoreStatus result = ASSETSTORE_STATUS_OK;
    GUCEF::vector< CAssetRevisionSet > finished;
    for ( size_t s=0; s<setIds.size(); ++s )
    {
        CORE::CString state;
        CAssetRevisionSet marked;
        if ( ASSETSTORE_STATUS_OK != m_store.ReadJournal( setIds[ s ], state, marked ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetRevisionRecovery: The journal marker of the set " << setIds[ s ] << " of pack " << packId << " cannot be read" );
            result = ASSETSTORE_STATUS_IO_ERROR;
            continue;
        }
        if ( !resumeSetId.IsNULLOrEmpty() && marked.setId == resumeSetId && CAssetRevisionStore::JournalStored == state )
            continue;
        CAssetRevisionSet set;
        if ( ASSETSTORE_STATUS_OK != m_store.ReadSet( marked.setId, set ) )
            set = marked;
        CORE::CString problem;
        CORE::CString done;
        if ( CAssetRevisionStore::JournalStoring == state )
        {
            // the revision documents this set wrote, not those of another set
            for ( CAssetRevisionSet::TRevisionMap::const_iterator r=marked.revisions.begin(); r!=marked.revisions.end(); ++r )
            {
                CORE::CString::StringMap::const_iterator path = marked.assetPaths.find( (*r).first );
                if ( path == marked.assetPaths.end() )
                    continue;
                CAssetRevision stored;
                if ( ASSETSTORE_STATUS_OK == m_store.ReadRevision( (*path).second, (*r).second, stored ) && stored.setId == marked.setId )
                    m_store.RemoveRevision( (*path).second, (*r).second );
            }
            if ( CatalogueHasSet( catalogue, marked.setId ) )
            {
                set.state = CAssetRevisionSet::StateFailed;
                set.problem = ProblemInterruptedStoring;
                set.finishedUtcMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
                if ( ASSETSTORE_STATUS_OK != m_store.WriteSet( set, problem ) )
                    result = ASSETSTORE_STATUS_IO_ERROR;
                finished.push_back( set );
            }
            else
                m_store.RemoveSet( marked.setId );
            done = "removed the documents of the set " + marked.setId + ", interrupted while storing";
        }
        else
        if ( CAssetRevisionStore::JournalSwapped == state )
        {
            // the outputs are in place: the set is applied
            CAssetPackGenerations( m_layout, m_locationRoot ).Commit();
            set.state = CAssetRevisionSet::StateApplied;
            set.problem.Clear();
            set.finishedUtcMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
            if ( ASSETSTORE_STATUS_OK != m_store.WriteSet( set, problem ) )
                result = ASSETSTORE_STATUS_IO_ERROR;
            finished.push_back( set );
            done = "applied the set " + marked.setId + ", whose outputs were in place";
        }
        else
        {
            // stored, or a state this build does not know: the set did not reach its swap
            CORE::CString generationsNote;
            if ( CAssetPackGenerations( m_layout, m_locationRoot ).Recover( generationsNote ) )
                done = generationsNote + "; ";
            set.state = CAssetRevisionSet::StateFailed;
            set.problem = ProblemInterrupted;
            set.finishedUtcMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
            if ( ASSETSTORE_STATUS_OK != m_store.WriteSet( set, problem ) )
                result = ASSETSTORE_STATUS_IO_ERROR;
            finished.push_back( set );
            done += "failed the set " + marked.setId + ", interrupted before its outputs were in place";
        }
        m_store.RemoveJournal( marked.setId );
        ++recovered;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetRevisionRecovery: Pack " << packId << ": " << done );
        if ( !note.IsNULLOrEmpty() )
            note += "; ";
        note += done;
    }

    if ( GUCEF_NULL != catalogue && catalogue->GetSchemaVersion() >= CAssetRevisionRecords::SchemaVersion )
    {
        CORE::CString problem;
        const TAssetStoreStatus rewritten = CAssetRevisionWriter::RewriteCatalogue( *catalogue, m_store, packId, problem );
        if ( ASSETSTORE_STATUS_OK != rewritten )
        {
            note += "; the revision rows cannot be rewritten: " + problem;
            result = rewritten;
        }
        CAssetCatalogue::TRowVector history;
        for ( size_t f=0; f<finished.size(); ++f )
        {
            history.push_back( CAssetCatalogue::TRow() );
            CAssetRevisionRecords::MakeHistoryRow( finished[ f ], CAssetRevisionRecords::OriginRecover, (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs(), history.back() );
        }
        if ( ASSETSTORE_STATUS_OK != catalogue->Write( "ingest_history", history ) )
            result = ASSETSTORE_STATUS_DATABASE_ERROR;
    }
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
