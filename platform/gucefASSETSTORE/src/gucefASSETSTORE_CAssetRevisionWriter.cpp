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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#define GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#include "gucefASSETSTORE_CAssetRevisionRecords.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H ? */

#include "gucefASSETSTORE_CAssetRevisionWriter.h"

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

CORE::CString
Join( const CORE::CString& a, const CORE::CString& b )
{
    return CPackStorageLayout::Join( a, b );
}

CORE::CString
FolderOf( const CORE::CString& path )
{
    const Int32 slash = path.HasChar( '/', false );
    return slash > 0 ? path.SubstrFromRange( 0, (UInt32) slash ) : CORE::CString::Empty;
}

CORE::CString
WithoutExtension( const CORE::CString& path )
{
    const Int32 slash = path.HasChar( '/', false );
    const Int32 dot = path.HasChar( '.', false );
    return ( dot > slash + 1 ) ? path.SubstrFromRange( 0, (UInt32) dot ) : path;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetRevisionWriter::ProblemUnsafePath = "UNSAFE_PATH";
const CORE::CString CAssetRevisionWriter::ProblemUnknownKind = "UNKNOWN_KIND";
const CORE::CString CAssetRevisionWriter::ProblemKindMismatch = "KIND_MISMATCH";
const CORE::CString CAssetRevisionWriter::ProblemPathPattern = "PATH_PATTERN";
const CORE::CString CAssetRevisionWriter::ProblemTooLarge = "TOO_LARGE";
const CORE::CString CAssetRevisionWriter::ProblemInvalidDigest = "INVALID_DIGEST";
const CORE::CString CAssetRevisionWriter::ProblemInvalidRevision = "INVALID_REVISION";
const CORE::CString CAssetRevisionWriter::ProblemMissingObject = "MISSING_OBJECT";

/*-------------------------------------------------------------------------*/

CAssetRevisionWriter::CAssetRevisionWriter( const CPackStorageLayout& layout                  ,
                                            const CORE::CString& locationRoot                 ,
                                            const CAssetAdjustmentKindTable& kinds            ,
                                            const CAssetTargetTable& targets                  )
    : m_layout( layout )
    , m_locationRoot( locationRoot )
    , m_kinds( kinds )
    , m_targets( targets )
    , m_store( layout, locationRoot )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetRevisionStore&
CAssetRevisionWriter::GetStore( void )
{GUCEF_TRACE;

    return m_store;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRevisionWriter::GetAssetStem( const CORE::CString& assetPath )
{GUCEF_TRACE;

    const CORE::CString normalized = CAssetStoreSafeNames::NormalizeSeparators( assetPath );
    const CORE::CString withoutExtension = WithoutExtension( normalized );
    const Int32 slash = withoutExtension.HasChar( '/', false );
    return slash >= 0 ? withoutExtension.CutChars( (UInt32) slash + 1, true ) : withoutExtension;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRevisionWriter::GetTargetPlace( const CORE::CString& assetPath )
{GUCEF_TRACE;

    const CORE::CString withoutExtension = WithoutExtension( CAssetStoreSafeNames::NormalizeSeparators( assetPath ) );
    const CORE::CString::StringVector parts = withoutExtension.ParseElements( '/', false );
    CORE::CString place;
    for ( size_t p=0; p<parts.size(); ++p )
    {
        CORE::CString part;
        const char* c = parts[ p ].C_String();
        for ( ; GUCEF_NULL != c && '\0' != *c; ++c )
        {
            const unsigned char ch = (unsigned char) *c;
            if ( ch < 32 || '"' == ch || '\\' == ch || ':' == ch || '*' == ch || '?' == ch || '<' == ch || '>' == ch || '|' == ch || '&' == ch || '\'' == ch )
                part += '_';
            else
                part += *c;
        }
        part = part.Trim( true ).Trim( false );
        while ( part.Length() > 0 && '.' == part[ part.Length()-1 ] )
            part = part.CutChars( 1, false );
        if ( part.IsNULLOrEmpty() || "." == part || ".." == part )
            part = "_";
        place = place.IsNULLOrEmpty() ? part : place + "/" + part;
    }
    return place.IsNULLOrEmpty() ? CORE::CString( "asset" ) : place;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionWriter::Refuse( const CORE::CString& code, const CORE::CString& text, CORE::CString& problemCode, CORE::CString& problem, TAssetStoreStatus status ) const
{GUCEF_TRACE;

    problemCode = code;
    problem = text;
    if ( ProblemUnsafePath == code )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetRevisionWriter: Refused (" << code << ") for the pack folder " << m_layout.GetPackFolder() << ": " << text );
    }
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionWriter::ResolveEntryPath( const CORE::CString& assetPath      ,
                                        const CAssetRevisionEntry& entry    ,
                                        CORE::CString& vfsPath              ,
                                        CORE::CString& problemCode          ,
                                        CORE::CString& problem              ) const
{GUCEF_TRACE;

    vfsPath.Clear();
    problemCode.Clear();
    problem.Clear();
    if ( !m_layout.IsAreaLayout() )
        return Refuse( ProblemUnsafePath, "the pack is not stored in the areas of a location (layout 2)", problemCode, problem, ASSETSTORE_STATUS_UNSUPPORTED );
    CORE::CString reason;
    if ( !CAssetStoreSafeNames::IsSafeRelativeName( assetPath, reason ) )
        return Refuse( ProblemUnsafePath, "the asset path '" + assetPath + "' is not safe: " + reason, problemCode, problem );
    if ( !CAssetStoreSafeNames::IsSafeRelativeName( entry.relativePath, reason ) )
        return Refuse( ProblemUnsafePath, "the path '" + entry.relativePath + "' of an entry of '" + assetPath + "' is not safe: " + reason, problemCode, problem );

    // the area and the place of the asset in it
    const CORE::CString normalizedAsset = CAssetStoreSafeNames::NormalizeSeparators( assetPath );
    CORE::CString area;
    CORE::CString place;
    if ( CAssetRevisionEntry::TierIntermediate == entry.tier )
    {
        area = CPackStorageLayout::IntermediateArea;
        place = FolderOf( normalizedAsset );
    }
    else
    if ( CAssetRevisionEntry::TierTarget == entry.tier )
    {
        area = m_targets.GetEnabledArea( entry.targetId );
        if ( area.IsNULLOrEmpty() )
            return Refuse( ProblemKindMismatch, "the target '" + entry.targetId + "' of an entry of '" + assetPath + "' is not an enabled target", problemCode, problem );
        place = GetTargetPlace( normalizedAsset );
    }
    else
        return Refuse( ProblemKindMismatch, "the tier '" + entry.tier + "' of an entry of '" + assetPath + "' is unknown", problemCode, problem );

    const CORE::CString placeLogical = Join( Join( area, m_layout.GetPackFolder() ), place );
    const CORE::CString logical = Join( placeLogical, CAssetStoreSafeNames::NormalizeSeparators( entry.relativePath ) );

    // the area of the path decides: only the intermediate area and the areas of enabled targets, of this pack, below the place
    CORE::CString foundArea;
    CORE::CString foundPackFolder;
    CORE::CString rest;
    if ( !CPackStorageLayout::SplitAreaPath( logical, foundArea, foundPackFolder, rest ) )
        return Refuse( ProblemUnsafePath, "the path " + logical + " is in no area of a pack", problemCode, problem );
    const bool writableArea = CPackStorageLayout::IntermediateArea == foundArea || m_targets.IsEnabledTargetArea( foundArea );
    if ( !writableArea || foundArea != area )
        return Refuse( ProblemUnsafePath, "the path " + logical + " is in the area '" + foundArea + "', which revisions never write", problemCode, problem );
    if ( foundPackFolder != m_layout.GetPackFolder() )
        return Refuse( ProblemUnsafePath, "the path " + logical + " is not in the folder of the pack", problemCode, problem );
    const CORE::CString placeRest = place;
    if ( !placeRest.IsNULLOrEmpty() && !rest.StartsWith( placeRest + "/" ) )
        return Refuse( ProblemUnsafePath, "the path " + logical + " is not below the place of the asset", problemCode, problem );
    vfsPath = Join( m_locationRoot, logical );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionWriter::ValidateEntry( const CORE::CString& assetPath     ,
                                     const CAssetRevisionEntry& entry   ,
                                     CORE::CString& problemCode         ,
                                     CORE::CString& problem             ) const
{GUCEF_TRACE;

    problemCode.Clear();
    problem.Clear();
    const CAssetAdjustmentKind* kind = m_kinds.Find( entry.kind );
    if ( GUCEF_NULL == kind )
        return Refuse( ProblemUnknownKind, "the kind '" + entry.kind + "' of an entry of '" + assetPath + "' is unknown", problemCode, problem );
    if ( kind->tier != entry.tier )
        return Refuse( ProblemKindMismatch, "an entry of the kind " + entry.kind + " is of the tier " + kind->tier + ", not '" + entry.tier + "'", problemCode, problem );
    if ( CAssetRevisionEntry::TierIntermediate == entry.tier && !entry.targetId.IsNULLOrEmpty() )
        return Refuse( ProblemKindMismatch, "an entry of the intermediate tier names the target '" + entry.targetId + "'", problemCode, problem );
    if ( entry.IsTargetEntry() )
    {
        if ( kind->targets.end() == kind->targets.find( entry.targetId ) )
            return Refuse( ProblemKindMismatch, "the kind " + entry.kind + " is not valid for the target '" + entry.targetId + "'", problemCode, problem );
        const CAssetTarget* target = m_targets.Find( entry.targetId );
        if ( GUCEF_NULL == target || !target->enabled )
            return Refuse( ProblemKindMismatch, "the target '" + entry.targetId + "' is not an enabled target", problemCode, problem );
        if ( !entry.removes && entry.cookerId != target->cookerId )
            return Refuse( ProblemKindMismatch, "the cooker '" + entry.cookerId + "' of an entry is not " + target->cookerId + ", the cooker of the target " + entry.targetId, problemCode, problem );
        if ( !entry.baseDigest.IsNULLOrEmpty() && !CAssetRevisionStore::IsValidDigest( entry.baseDigest ) )
            return Refuse( ProblemInvalidDigest, "the base digest of an entry is no SHA-256", problemCode, problem );
    }

    CORE::CString vfsPath;
    const TAssetStoreStatus resolved = ResolveEntryPath( assetPath, entry, vfsPath, problemCode, problem );
    if ( ASSETSTORE_STATUS_OK != resolved )
        return resolved;
    if ( !kind->MatchesPlacement( CAssetStoreSafeNames::NormalizeSeparators( entry.relativePath ), GetAssetStem( assetPath ) ) || !kind->MatchesPattern( entry.relativePath ) )
        return Refuse( ProblemPathPattern, "the path '" + entry.relativePath + "' does not fit the placement " + kind->placement + " of the kind " + entry.kind + " for '" + assetPath + "'", problemCode, problem );
    if ( entry.removes )
        return ASSETSTORE_STATUS_OK;
    if ( !CAssetRevisionStore::IsValidDigest( entry.sha256 ) )
        return Refuse( ProblemInvalidDigest, "the entry '" + entry.relativePath + "' has no SHA-256", problemCode, problem );
    if ( kind->maxBytes > 0 && entry.sizeBytes > kind->maxBytes )
        return Refuse( ProblemTooLarge, "the entry '" + entry.relativePath + "' has " + CORE::ToString( entry.sizeBytes ) + " bytes, the kind " + entry.kind + " allows " + CORE::ToString( kind->maxBytes ), problemCode, problem );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionWriter::ValidateRevision( const CAssetRevision& revision, CORE::CString& problemCode, CORE::CString& problem ) const
{GUCEF_TRACE;

    problemCode.Clear();
    problem.Clear();
    if ( revision.assetId.IsNULLOrEmpty() || revision.revision <= 0 || revision.parentRevision < 0 || revision.parentRevision >= revision.revision )
        return Refuse( ProblemInvalidRevision, "the revision " + CORE::ToString( revision.revision ) + " of the asset '" + revision.assetId + "' is not a new revision of the asset", problemCode, problem );
    if ( !CAssetStoreSafeNames::IsSafeRelativeName( revision.assetPath ) )
        return Refuse( ProblemUnsafePath, "the asset path '" + revision.assetPath + "' is not safe", problemCode, problem );
    CORE::CString::StringSet keys;
    for ( size_t e=0; e<revision.entries.size(); ++e )
    {
        const TAssetStoreStatus status = ValidateEntry( revision.assetPath, revision.entries[ e ], problemCode, problem );
        if ( ASSETSTORE_STATUS_OK != status )
            return status;
        if ( !keys.insert( revision.entries[ e ].GetEntryKey() ).second )
            return Refuse( ProblemInvalidRevision, "the revision of '" + revision.assetPath + "' has the entry " + revision.entries[ e ].GetEntryKey() + " twice", problemCode, problem );
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionWriter::StoreSet( CAssetRevisionSet& set                          ,
                                CAssetRevisionStore::TRevisionVector& revisions ,
                                const CORE::CString& sourceVfsFolder            ,
                                bool moveSources                                ,
                                CORE::CString& problemCode                      ,
                                CORE::CString& problem                          )
{GUCEF_TRACE;

    problemCode.Clear();
    problem.Clear();
    if ( !m_store.IsSupported() )
        return Refuse( ProblemUnsafePath, "the pack is not stored in the areas of a location (layout 2)", problemCode, problem, ASSETSTORE_STATUS_UNSUPPORTED );
    if ( !CAssetRevisionSet::IsValidSetId( set.setId ) || set.packId.IsNULLOrEmpty() || revisions.empty() )
        return Refuse( ProblemInvalidRevision, "the set '" + set.setId + "' has no valid id, pack or revisions", problemCode, problem );

    // the rules first: nothing is written for a set with one bad entry
    CORE::CString::StringSet assets;
    set.revisions.clear();
    set.assetPaths.clear();
    for ( size_t r=0; r<revisions.size(); ++r )
    {
        CAssetRevision& revision = revisions[ r ];
        revision.packId = set.packId;
        revision.setId = set.setId;
        if ( 0 == revision.createdUtcMs )
            revision.createdUtcMs = set.createdUtcMs;
        const TAssetStoreStatus status = ValidateRevision( revision, problemCode, problem );
        if ( ASSETSTORE_STATUS_OK != status )
            return status;
        if ( !assets.insert( revision.assetId ).second )
            return Refuse( ProblemInvalidRevision, "the set has the asset " + revision.assetId + " twice", problemCode, problem );
        set.revisions[ revision.assetId ] = revision.revision;
        set.assetPaths[ revision.assetId ] = CAssetStoreSafeNames::NormalizeSeparators( revision.assetPath );
    }

    TAssetStoreStatus status = m_store.WriteJournal( set, CAssetRevisionStore::JournalStoring, problem );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;

    // the content, then the documents that name it
    for ( size_t r=0; r<revisions.size(); ++r )
    {
        const CAssetRevision& revision = revisions[ r ];
        for ( size_t e=0; e<revision.entries.size(); ++e )
        {
            const CAssetRevisionEntry& entry = revision.entries[ e ];
            if ( entry.removes )
                continue;
            TAssetStoreStatus objectStatus = ASSETSTORE_STATUS_OK;
            if ( m_store.HasObject( entry.sha256, entry.sizeBytes, objectStatus ) )
            {
                if ( ASSETSTORE_STATUS_OK != objectStatus )
                    return Refuse( ProblemInvalidDigest, "the stored object " + entry.sha256 + " does not have the size of the entry '" + entry.relativePath + "'", problemCode, problem, objectStatus );
                continue;
            }
            const CORE::CString source = sourceVfsFolder.IsNULLOrEmpty() ? CORE::CString::Empty : Join( sourceVfsFolder, entry.sha256 );
            if ( source.IsNULLOrEmpty() || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( source ) )
                return Refuse( ProblemMissingObject, "the content " + entry.sha256 + " of the entry '" + entry.relativePath + "' of '" + revision.assetPath + "' is not there", problemCode, problem, ASSETSTORE_STATUS_NOT_FOUND );
            status = m_store.PutObject( source, entry.sha256, entry.sizeBytes, moveSources, problem );
            if ( ASSETSTORE_STATUS_OK != status )
            {
                problemCode = ASSETSTORE_STATUS_DIGEST_MISMATCH == status || ASSETSTORE_STATUS_SIZE_MISMATCH == status ? ProblemInvalidDigest : CORE::CString( "IO_ERROR" );
                return status;
            }
        }
    }
    for ( size_t r=0; r<revisions.size(); ++r )
    {
        status = m_store.WriteRevision( revisions[ r ], problem );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            problemCode = ASSETSTORE_STATUS_ALREADY_EXISTS == status ? ProblemInvalidRevision : CORE::CString( "IO_ERROR" );
            return status;
        }
    }
    status = m_store.WriteSet( set, problem );
    if ( ASSETSTORE_STATUS_OK != status )
        problemCode = "IO_ERROR";
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionWriter::RewriteCatalogue( CAssetCatalogue& catalogue, const CAssetRevisionStore& store, const CORE::CString& packId, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    CAssetRevisionStore::TSetVector sets;
    CAssetRevisionStore::TRevisionVector revisions;
    const TAssetStoreStatus listedSets = store.ListSets( sets );
    const TAssetStoreStatus listedRevisions = store.ListRevisions( revisions );
    if ( ASSETSTORE_STATUS_UNSUPPORTED == listedSets )
    {
        problem = "the pack has no revision store";
        return listedSets;
    }
    const TAssetStoreStatus status = CAssetRevisionRecords::RewritePack( catalogue, packId, sets, revisions, problem );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    if ( ASSETSTORE_STATUS_OK != listedSets || ASSETSTORE_STATUS_OK != listedRevisions )
    {
        problem = "documents of the revision store " + store.GetRoot() + " cannot be read";
        return ASSETSTORE_STATUS_IO_ERROR;
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionWriter::RecordStored( CAssetCatalogue& catalogue, const CAssetRevisionSet& set, CORE::CString& problem )
{GUCEF_TRACE;

    TAssetStoreStatus status = RewriteCatalogue( catalogue, m_store, set.packId, problem );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    return m_store.WriteJournal( set, CAssetRevisionStore::JournalStored, problem );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionWriter::MarkJournal( const CAssetRevisionSet& set, const CORE::CString& state, CORE::CString& problem )
{GUCEF_TRACE;

    return m_store.WriteJournal( set, state, problem );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionWriter::FinishSet( CAssetCatalogue& catalogue, const CAssetRevisionSet& set, const CORE::CString& origin, CORE::CString& problem )
{GUCEF_TRACE;

    CAssetRevisionSet finished( set );
    if ( 0 == finished.finishedUtcMs )
        finished.finishedUtcMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    TAssetStoreStatus status = m_store.WriteSet( finished, problem );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    status = RewriteCatalogue( catalogue, m_store, finished.packId, problem );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    CAssetCatalogue::TRowVector history( 1 );
    CAssetRevisionRecords::MakeHistoryRow( finished, origin, (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs(), history[ 0 ] );
    status = catalogue.Write( "ingest_history", history );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        problem = "the entry of ingest_history cannot be written: " + catalogue.GetLastErrorMessage();
        return status;
    }
    return m_store.RemoveJournal( finished.setId );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionWriter::RecordReviewState( CAssetCatalogue& catalogue                      ,
                                         const CORE::CString& packId                     ,
                                         const CORE::CString::StringSet& needsReview     ,
                                         const CORE::CString::StringSet& reviewed        ,
                                         const CORE::CString& jobId                      ,
                                         bool& changed                                   ,
                                         CORE::CString& problem                          )
{GUCEF_TRACE;

    changed = false;
    problem.Clear();
    if ( needsReview.empty() && reviewed.empty() )
        return ASSETSTORE_STATUS_OK;
    CAssetRevisionStore::TSetVector sets;
    TAssetStoreStatus status = m_store.ListSets( sets );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        problem = "the set documents of " + m_store.GetRoot() + " cannot be read";
        return status;
    }

    // per asset the applied set that made its current revision: the last one that holds it
    GUCEF::map< CORE::CString, size_t > madeBy;
    GUCEF::map< CORE::CString, Int64 > madeAt;
    for ( size_t s=0; s<sets.size(); ++s )
    {
        if ( CAssetRevisionSet::StateApplied != sets[ s ].state )
            continue;
        for ( CAssetRevisionSet::TRevisionMap::const_iterator r=sets[ s ].revisions.begin(); r!=sets[ s ].revisions.end(); ++r )
        {
            GUCEF::map< CORE::CString, size_t >::const_iterator known = madeBy.find( (*r).first );
            if ( known != madeBy.end() )
            {
                const CAssetRevisionSet& other = sets[ (*known).second ];
                if ( CAssetRevisionSet::IsAppliedBefore( sets[ s ], other ) )
                    continue;
            }
            madeBy[ (*r).first ] = s;
            madeAt[ (*r).first ] = (*r).second;
        }
    }

    CORE::CString::StringSet assets( needsReview );
    assets.insert( reviewed.begin(), reviewed.end() );
    GUCEF::set< size_t > changedSets;
    CAssetRevisionSet flagged;
    for ( CORE::CString::StringSet::const_iterator a=assets.begin(); a!=assets.end(); ++a )
    {
        GUCEF::map< CORE::CString, size_t >::const_iterator s = madeBy.find( (*a) );
        if ( s == madeBy.end() || madeAt[ (*a) ] <= 0 )
            continue;
        CAssetRevisionSet& set = sets[ (*s).second ];
        const bool want = needsReview.end() != needsReview.find( (*a) );
        const bool has = set.needsReviewAssets.end() != set.needsReviewAssets.find( (*a) );
        if ( want == has )
            continue;
        if ( want )
        {
            set.needsReviewAssets.insert( (*a) );
            flagged.revisions[ (*a) ] = madeAt[ (*a) ];
            flagged.assetPaths[ (*a) ] = set.assetPaths[ (*a) ];
        }
        else
            set.needsReviewAssets.erase( (*a) );
        changedSets.insert( (*s).second );
    }
    if ( changedSets.empty() )
        return ASSETSTORE_STATUS_OK;
    for ( GUCEF::set< size_t >::const_iterator s=changedSets.begin(); s!=changedSets.end(); ++s )
    {
        status = m_store.WriteSet( sets[ (*s) ], problem );
        if ( ASSETSTORE_STATUS_OK != status )
            return status;
    }
    changed = true;
    status = RewriteCatalogue( catalogue, m_store, packId, problem );
    if ( ASSETSTORE_STATUS_OK != status || flagged.revisions.empty() )
        return status;

    const Int64 now = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    flagged.packId = packId;
    flagged.jobId = jobId;
    flagged.state = CAssetRevision::StateNeedsReview;
    flagged.createdUtcMs = now;
    flagged.finishedUtcMs = now;
    CAssetCatalogue::TRowVector history( 1 );
    CAssetRevisionRecords::MakeHistoryRow( flagged, CAssetRevisionRecords::OriginNeedsReview, now, history[ 0 ] );
    status = catalogue.Write( "ingest_history", history );
    if ( ASSETSTORE_STATUS_OK != status )
        problem = "the entry of ingest_history cannot be written: " + catalogue.GetLastErrorMessage();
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
