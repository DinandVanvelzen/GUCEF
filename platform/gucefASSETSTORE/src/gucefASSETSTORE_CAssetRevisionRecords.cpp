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

#include <algorithm>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */
#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */
#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */
#ifndef GUCEF_COMCORE_CDATABASETRANSACTION_H
#include "gucefCOMCORE_CDatabaseTransaction.h"
#define GUCEF_COMCORE_CDATABASETRANSACTION_H
#endif /* GUCEF_COMCORE_CDATABASETRANSACTION_H ? */
#ifndef GUCEF_ASSETSTORE_CASSETDIGEST_H
#include "gucefASSETSTORE_CAssetDigest.h"
#define GUCEF_ASSETSTORE_CASSETDIGEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDIGEST_H ? */
#ifndef GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#include "gucefASSETSTORE_CAssetStoreJson.h"
#define GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREJSON_H ? */
#include "gucefASSETSTORE_CAssetRevisionRecords.h"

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

struct SByApplication
{
    bool operator()( const CAssetRevisionSet& a, const CAssetRevisionSet& b ) const
    {
        return CAssetRevisionSet::IsAppliedBefore( a, b );
    }
};

CORE::CString
HexOf( UInt64 value, UInt32 digits )
{
    static const char hexDigits[] = "0123456789abcdef";
    CORE::CString text;
    for ( Int32 d=(Int32) digits-1; d>=0; --d )
        text += hexDigits[ ( value >> ( d * 4 ) ) & 0xF ];
    return text;
}

CORE::CString
DigestOf( const CORE::CString& text )
{
    CAssetDigest digest( CAssetDigest::Sha256 );
    digest.Update( text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
    return digest.FinalHex();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetRevisionRecords::SetsTable = "revision_sets";
const CORE::CString CAssetRevisionRecords::RevisionsTable = "asset_revisions";
const CORE::CString CAssetRevisionRecords::FilesTable = "revision_files";
const CORE::CString CAssetRevisionRecords::AssetStateTable = "asset_revision_state";
const CORE::CString CAssetRevisionRecords::PackStateTable = "pack_revision_state";
const CORE::CString CAssetRevisionRecords::OriginPublish = "revision:publish";
const CORE::CString CAssetRevisionRecords::OriginMakeCurrent = "revision:make-current";
const CORE::CString CAssetRevisionRecords::OriginNeedsReview = "revision:needs-review";
const CORE::CString CAssetRevisionRecords::OriginRollback = "revision:rollback";
const CORE::CString CAssetRevisionRecords::OriginRecover = "revision:recover";

/*-------------------------------------------------------------------------*/

void
CAssetRevisionRecords::DeriveStates( const CORE::CString& packId                   ,
                                     TSetVector& sets                              ,
                                     TRevisionVector& revisions                    ,
                                     Int64 nowMs                                   ,
                                     CAssetCatalogue::TRowVector& assetStateRows   ,
                                     CAssetCatalogue::TRowVector& packStateRows    )
{GUCEF_TRACE;

    assetStateRows.clear();
    packStateRows.clear();
    std::sort( sets.begin(), sets.end(), SByApplication() );

    // the current revision of every asset: that of the last applied set that holds it
    GUCEF::map< CORE::CString, Int64 > current;
    CORE::CString::StringSet needsReview;
    GUCEF::map< CORE::CString, size_t > setIndex;
    for ( size_t s=0; s<sets.size(); ++s )
    {
        setIndex[ sets[ s ].setId ] = s;
        if ( CAssetRevisionSet::StateApplied != sets[ s ].state )
            continue;
        for ( CAssetRevisionSet::TRevisionMap::const_iterator r=sets[ s ].revisions.begin(); r!=sets[ s ].revisions.end(); ++r )
        {
            current[ (*r).first ] = (*r).second;
            if ( sets[ s ].needsReviewAssets.end() != sets[ s ].needsReviewAssets.find( (*r).first ) )
                needsReview.insert( (*r).first );
            else
                needsReview.erase( (*r).first );
        }
    }

    // the state of every revision, and per asset its count, latest revision and whether its current one has content
    GUCEF::map< CORE::CString, Int64 > latest;
    GUCEF::map< CORE::CString, Int64 > counts;
    CORE::CString::StringSet adjusted;
    for ( size_t r=0; r<revisions.size(); ++r )
    {
        CAssetRevision& revision = revisions[ r ];
        GUCEF::map< CORE::CString, size_t >::const_iterator s = setIndex.find( revision.setId );
        if ( s == setIndex.end() )
            revision.state = CAssetRevision::StateFailed;
        else
        {
            const CAssetRevisionSet& set = sets[ (*s).second ];
            CAssetRevisionSet::TRevisionMap::const_iterator made = set.revisions.find( revision.assetId );
            const bool inSet = made != set.revisions.end() && (*made).second == revision.revision;
            if ( !inSet || CAssetRevisionSet::StateFailed == set.state )
                revision.state = CAssetRevision::StateFailed;
            else
            if ( CAssetRevisionSet::StateApplied == set.state )
            {
                GUCEF::map< CORE::CString, Int64 >::const_iterator c = current.find( revision.assetId );
                if ( c != current.end() && (*c).second == revision.revision )
                    revision.state = needsReview.end() != needsReview.find( revision.assetId ) ? CAssetRevision::StateNeedsReview : CAssetRevision::StateCurrent;
                else
                    revision.state = CAssetRevision::StateSuperseded;
            }
            else
            if ( CAssetRevisionSet::StateCooking == set.state )
                revision.state = CAssetRevision::StateCooking;
            else
                revision.state = CAssetRevision::StatePending;
        }
        ++counts[ revision.assetId ];
        if ( latest[ revision.assetId ] < revision.revision )
            latest[ revision.assetId ] = revision.revision;
        if ( ( CAssetRevision::StateCurrent == revision.state || CAssetRevision::StateNeedsReview == revision.state ) && revision.HasContent() )
            adjusted.insert( revision.assetId );
    }

    Int64 adjustedAssets = 0;
    Int64 needsReviewAssets = 0;
    for ( GUCEF::map< CORE::CString, Int64 >::const_iterator a=counts.begin(); a!=counts.end(); ++a )
    {
        const CORE::CString& assetId = (*a).first;
        GUCEF::map< CORE::CString, Int64 >::const_iterator c = current.find( assetId );
        const bool isAdjusted = adjusted.end() != adjusted.find( assetId );
        const bool isNeedsReview = needsReview.end() != needsReview.find( assetId ) && c != current.end() && (*c).second > 0;
        CAssetCatalogue::TRow row;
        row[ "asset_id" ] = CORE::CVariant( assetId );
        row[ "pack_id" ] = CORE::CVariant( packId );
        row[ "current_revision" ] = CORE::CVariant( c == current.end() ? (Int64) 0 : (*c).second );
        row[ "latest_revision" ] = CORE::CVariant( latest[ assetId ] );
        row[ "revision_count" ] = CORE::CVariant( (*a).second );
        row[ "adjusted" ] = CORE::CVariant( isAdjusted );
        row[ "needs_review" ] = CORE::CVariant( isNeedsReview );
        row[ "updated_ms" ] = CORE::CVariant( nowMs );
        assetStateRows.push_back( row );
        if ( isAdjusted )
            ++adjustedAssets;
        if ( isNeedsReview )
            ++needsReviewAssets;
    }
    if ( sets.empty() && revisions.empty() )
        return;
    CAssetCatalogue::TRow row;
    row[ "pack_id" ] = CORE::CVariant( packId );
    row[ "adjusted_assets" ] = CORE::CVariant( adjustedAssets );
    row[ "needs_review_assets" ] = CORE::CVariant( needsReviewAssets );
    size_t newest = 0;
    for ( size_t s=1; s<sets.size(); ++s )
        if ( sets[ s ].createdUtcMs > sets[ newest ].createdUtcMs || ( sets[ s ].createdUtcMs == sets[ newest ].createdUtcMs && sets[ newest ].setId < sets[ s ].setId ) )
            newest = s;
    row[ "latest_set_id" ] = CORE::CVariant( sets.empty() ? CORE::CString::Empty : sets[ newest ].setId );
    row[ "set_count" ] = CORE::CVariant( (Int64) sets.size() );
    row[ "updated_ms" ] = CORE::CVariant( nowMs );
    packStateRows.push_back( row );
}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionRecords::MakeSetRow( const CAssetRevisionSet& set, CAssetCatalogue::TRow& row )
{GUCEF_TRACE;

    row.clear();
    CORE::CDataNode bases( "baseRevisions", GUCEF_DATATYPE_OBJECT );
    for ( CAssetRevisionSet::TRevisionMap::const_iterator b=set.baseRevisions.begin(); b!=set.baseRevisions.end(); ++b )
        bases.SetAttribute( (*b).first, (*b).second );
    CORE::CString basesText;
    if ( !CAssetStoreJson::ToText( bases, basesText ) )
        basesText.Clear();
    row[ "set_id" ] = CORE::CVariant( set.setId );
    row[ "pack_id" ] = CORE::CVariant( set.packId );
    row[ "group_id" ] = CORE::CVariant( set.groupId );
    row[ "kind" ] = CORE::CVariant( set.kind );
    row[ "state" ] = CORE::CVariant( set.state );
    row[ "author_kind" ] = CORE::CVariant( set.authorKind );
    row[ "author_device" ] = CORE::CVariant( set.authorDevice );
    row[ "author_client" ] = CORE::CVariant( set.authorClient );
    row[ "author_caller" ] = CORE::CVariant( set.authorCaller );
    row[ "notes" ] = CORE::CVariant( set.notes );
    row[ "base_revisions" ] = CORE::CVariant( basesText );
    row[ "created_ms" ] = CORE::CVariant( set.createdUtcMs );
    row[ "finished_ms" ] = CORE::CVariant( set.finishedUtcMs );
    row[ "job_id" ] = CORE::CVariant( set.jobId );
    row[ "command_id" ] = CORE::CVariant( set.commandId );
    row[ "problem" ] = CORE::CVariant( set.problem );
    row[ "report_path" ] = CORE::CVariant( set.reportPath );
}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionRecords::SetFromRow( const CAssetCatalogue::TRow& row, CAssetRevisionSet& set )
{GUCEF_TRACE;

    set.Clear();
    set.setId = CAssetCatalogue::GetText( row, "set_id" );
    set.packId = CAssetCatalogue::GetText( row, "pack_id" );
    set.groupId = CAssetCatalogue::GetText( row, "group_id" );
    set.kind = CAssetCatalogue::GetText( row, "kind" );
    set.state = CAssetCatalogue::GetText( row, "state" );
    set.authorKind = CAssetCatalogue::GetText( row, "author_kind" );
    set.authorDevice = CAssetCatalogue::GetText( row, "author_device" );
    set.authorClient = CAssetCatalogue::GetText( row, "author_client" );
    set.authorCaller = CAssetCatalogue::GetText( row, "author_caller" );
    set.notes = CAssetCatalogue::GetText( row, "notes" );
    set.createdUtcMs = CAssetCatalogue::GetInt( row, "created_ms" );
    set.finishedUtcMs = CAssetCatalogue::GetInt( row, "finished_ms" );
    set.jobId = CAssetCatalogue::GetText( row, "job_id" );
    set.commandId = CAssetCatalogue::GetText( row, "command_id" );
    set.problem = CAssetCatalogue::GetText( row, "problem" );
    set.reportPath = CAssetCatalogue::GetText( row, "report_path" );
    CORE::CDataNode bases;
    const CORE::CString basesText = CAssetCatalogue::GetText( row, "base_revisions" );
    if ( !basesText.IsNULLOrEmpty() && CAssetStoreJson::FromText( basesText, bases ) )
    {
        for ( UInt32 a=0; a<bases.GetAttCount(); ++a )
            set.baseRevisions[ bases.GetAttribute( a )->first ] = bases.GetAttribute( a )->second.AsInt64( 0, true );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionRecords::MakeRevisionRow( const CAssetRevision& revision, Int64 stateMs, CAssetCatalogue::TRow& row )
{GUCEF_TRACE;

    row.clear();
    row[ "asset_id" ] = CORE::CVariant( revision.assetId );
    row[ "revision" ] = CORE::CVariant( revision.revision );
    row[ "pack_id" ] = CORE::CVariant( revision.packId );
    row[ "set_id" ] = CORE::CVariant( revision.setId );
    row[ "parent_revision" ] = CORE::CVariant( revision.parentRevision );
    row[ "reverts_to" ] = CORE::CVariant( revision.revertsTo );
    row[ "state" ] = CORE::CVariant( revision.state );
    row[ "created_ms" ] = CORE::CVariant( revision.createdUtcMs );
    row[ "state_ms" ] = CORE::CVariant( stateMs );
    row[ "document_digest" ] = CORE::CVariant( revision.documentDigest );
    row[ "entry_count" ] = CORE::CVariant( (Int64) revision.entries.size() );
    row[ "total_bytes" ] = CORE::CVariant( (Int64) revision.GetTotalBytes() );
}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionRecords::MakeFileRows( const CAssetRevision& revision, CAssetCatalogue::TRowVector& rows )
{GUCEF_TRACE;

    for ( size_t e=0; e<revision.entries.size(); ++e )
    {
        const CAssetRevisionEntry& entry = revision.entries[ e ];
        CAssetCatalogue::TRow row;
        row[ "asset_id" ] = CORE::CVariant( revision.assetId );
        row[ "revision" ] = CORE::CVariant( revision.revision );
        row[ "entry" ] = CORE::CVariant( entry.GetEntryKey() );
        row[ "pack_id" ] = CORE::CVariant( revision.packId );
        row[ "kind" ] = CORE::CVariant( entry.kind );
        row[ "tier" ] = CORE::CVariant( entry.tier );
        row[ "target_id" ] = CORE::CVariant( entry.targetId );
        row[ "relative_path" ] = CORE::CVariant( entry.relativePath );
        row[ "sha256" ] = CORE::CVariant( entry.sha256 );
        row[ "size_bytes" ] = CORE::CVariant( (Int64) entry.sizeBytes );
        row[ "removes" ] = CORE::CVariant( entry.removes );
        row[ "cooker_id" ] = CORE::CVariant( entry.cookerId );
        row[ "cooker_version" ] = CORE::CVariant( entry.cookerVersion );
        row[ "base_digest" ] = CORE::CVariant( entry.baseDigest );
        row[ "overlay_state" ] = CORE::CVariant( entry.overlayState );
        rows.push_back( row );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionRecords::MakeHistoryRow( const CAssetRevisionSet& set, const CORE::CString& origin, Int64 nowMs, CAssetCatalogue::TRow& row )
{GUCEF_TRACE;

    CORE::CString assets;
    for ( CAssetRevisionSet::TRevisionMap::const_iterator r=set.revisions.begin(); r!=set.revisions.end(); ++r )
    {
        if ( !assets.IsNULLOrEmpty() )
            assets += ',';
        assets += (*r).first + ":r" + CORE::ToString( (*r).second );
    }
    row.clear();
    row[ "entry_id" ] = CORE::CVariant( "ih" + HexOf( (UInt64) nowMs, 11 ) + HexOf( CORE::CRandom::GetRandomUInt32(), 8 ) );
    row[ "ingest_id" ] = CORE::CVariant( set.jobId );
    row[ "pack_id" ] = CORE::CVariant( set.packId );
    row[ "origin" ] = CORE::CVariant( origin );
    row[ "policy" ] = CORE::CVariant( "set=" + set.setId + ";author=" + set.authorKind + ";device=" + set.authorDevice + ";client=" + set.authorClient +
                                      ";caller=" + set.authorCaller + ";assets=" + assets + ";notesSha256=" + DigestOf( set.notes ) );
    row[ "started_ms" ] = CORE::CVariant( set.createdUtcMs );
    row[ "duration_ms" ] = CORE::CVariant( set.finishedUtcMs > set.createdUtcMs ? set.finishedUtcMs - set.createdUtcMs : (Int64) 0 );
    row[ "outcome" ] = CORE::CVariant( set.state );
    row[ "step" ] = CORE::CVariant( set.kind );
    row[ "problems" ] = CORE::CVariant( set.problem );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionRecords::RewritePack( CAssetCatalogue& catalogue        ,
                                    const CORE::CString& packId       ,
                                    const TSetVector& sets            ,
                                    const TRevisionVector& revisions  ,
                                    CORE::CString& problem            )
{GUCEF_TRACE;

    problem.Clear();
    if ( !catalogue.IsOpen() || catalogue.GetSchemaVersion() < SchemaVersion )
    {
        problem = "the catalogue has no tables of the asset revisions (schema version 9)";
        return ASSETSTORE_STATUS_UNSUPPORTED;
    }

    TSetVector orderedSets( sets );
    TRevisionVector derived( revisions );
    const Int64 nowMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    GUCEF::map< CORE::CString, CAssetCatalogue::TRowVector > rows;
    DeriveStates( packId, orderedSets, derived, nowMs, rows[ AssetStateTable ], rows[ PackStateTable ] );
    GUCEF::map< CORE::CString, Int64 > setTimes;
    for ( size_t s=0; s<orderedSets.size(); ++s )
    {
        CAssetCatalogue::TRow row;
        MakeSetRow( orderedSets[ s ], row );
        rows[ SetsTable ].push_back( row );
        setTimes[ orderedSets[ s ].setId ] = orderedSets[ s ].finishedUtcMs > 0 ? orderedSets[ s ].finishedUtcMs : orderedSets[ s ].createdUtcMs;
    }
    for ( size_t r=0; r<derived.size(); ++r )
    {
        CAssetCatalogue::TRow row;
        GUCEF::map< CORE::CString, Int64 >::const_iterator t = setTimes.find( derived[ r ].setId );
        MakeRevisionRow( derived[ r ], t == setTimes.end() ? derived[ r ].createdUtcMs : (*t).second, row );
        rows[ RevisionsTable ].push_back( row );
        MakeFileRows( derived[ r ], rows[ FilesTable ] );
    }

    CORE::CString::StringVector tables;
    CAssetCatalogue::GetPackRevisionTables( tables );
    COMCORE::CDatabaseTransaction* transaction = catalogue.HasTransactions() ? GUCEF_NEW COMCORE::CDatabaseTransaction( catalogue.GetClient() ) : GUCEF_NULL;
    if ( GUCEF_NULL != transaction && !transaction->IsActive() )
    {
        GUCEF_DELETE transaction;
        problem = "the transaction of the revision rows cannot begin";
        return ASSETSTORE_STATUS_DATABASE_ERROR;
    }
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;
    for ( size_t t=0; ASSETSTORE_STATUS_OK == status && t<tables.size(); ++t )
    {
        status = catalogue.DeleteWhereEquals( tables[ t ], "pack_id", CORE::CVariant( packId ) );
        if ( ASSETSTORE_STATUS_OK != status )
            problem = "the rows of " + tables[ t ] + " cannot be removed: " + catalogue.GetLastErrorMessage();
    }
    for ( size_t t=tables.size(); ASSETSTORE_STATUS_OK == status && t>0; --t )
    {
        status = catalogue.Write( tables[ t-1 ], rows[ tables[ t-1 ] ] );
        if ( ASSETSTORE_STATUS_OK != status )
            problem = "the rows of " + tables[ t-1 ] + " cannot be written: " + catalogue.GetLastErrorMessage();
    }
    if ( GUCEF_NULL != transaction )
    {
        if ( ASSETSTORE_STATUS_OK == status && CORE::DATATABLE_STATUS_OK != transaction->Commit() )
        {
            status = ASSETSTORE_STATUS_DATABASE_ERROR;
            problem = "the transaction of the revision rows was not committed: " + catalogue.GetClient()->GetLastErrorMessage();
        }
        GUCEF_DELETE transaction;
    }
    return status;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
