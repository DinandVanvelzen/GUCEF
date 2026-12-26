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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#define GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#include "gucefASSETSTORE_CAssetRevisionWriter.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONMATERIALIZER_H
#include "gucefASSETSTORE_CAssetRevisionMaterializer.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONMATERIALIZER_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONMATERIALIZER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETDIGEST_H
#include "gucefASSETSTORE_CAssetDigest.h"
#define GUCEF_ASSETSTORE_CASSETDIGEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDIGEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#define GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H ? */

#include "gucefASSETSTORE_CAssetRevisionPlan.h"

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

/**
 *  The rank of the effect of a file that changes: the strongest one decides the job. A file of the intermediate tier always
 *  makes the intermediate of its asset again, which is where it is put in place before the cook
 */
UInt32
RankOfEffect( const CORE::CString& effect, const CORE::CString& tier )
{GUCEF_TRACE;

    if ( CAssetRevisionEntry::TierIntermediate == tier || CAssetAdjustmentKind::EffectReimport == effect )
        return 3;
    if ( CAssetAdjustmentKind::EffectRecook == effect )
        return 2;
    if ( CAssetAdjustmentKind::EffectOverlay == effect )
        return 1;
    return 0;
}

CORE::CString
DescribeEntry( const CAssetRevisionEntry& entry )
{GUCEF_TRACE;

    return entry.GetEntryKey() + "|" + entry.kind + "|" + entry.sha256 + "|" + CORE::ToString( entry.sizeBytes ) + "|" +
           ( entry.removes ? "removes" : "" ) + "|" + entry.cookerId + "|" + CORE::ToString( entry.cookerVersion ) + "|" + entry.baseDigest;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetRevisionPlan::ProblemRevisionConflict = "REVISION_CONFLICT";
const CORE::CString CAssetRevisionPlan::ProblemPreviewStale = "PREVIEW_STALE";
const CORE::CString CAssetRevisionPlan::ProblemLicenceRestricted = "LICENCE_RESTRICTED";
const CORE::CString CAssetRevisionPlan::ProblemInvalidNotes = "INVALID_NOTES";
const CORE::CString CAssetRevisionPlan::ProblemNoChange = "NO_CHANGE";
const CORE::CString CAssetRevisionPlan::ProblemNotInPack = "NOT_IN_PACK";
const CORE::CString CAssetRevisionPlan::ProblemUnknownRevision = "UNKNOWN_REVISION";
const CORE::CString CAssetRevisionPlan::JobIntermediate = "intermediate";
const CORE::CString CAssetRevisionPlan::JobTarget = "target";
const CORE::CString CAssetRevisionPlan::JobOverlay = "overlay";
const CORE::CString CAssetRevisionPlan::JobNone = "none";

/*-------------------------------------------------------------------------*/

CAssetRevisionPlan::CAssetRevisionPlan( CPrimaryAssetStore& store, const CAssetAdjustmentKindTable& kinds, const CAssetTargetTable& targets )
    : m_store( store )
    , m_kinds( kinds )
    , m_targets( targets )
    , m_set()
    , m_revisions()
    , m_missing()
    , m_jobMode( JobNone )
    , m_digest()
    , m_problemCode()
    , m_problem()
    , m_rootPath()
    , m_locationRoot()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionPlan::Refuse( TAssetStoreStatus status, const CORE::CString& code, const CORE::CString& text, CORE::CDataNode& document )
{GUCEF_TRACE;

    m_problemCode = code;
    m_problem = text;
    document.SetAttribute( "problemCode", code );
    document.SetAttribute( "problem", text );
    document.SetAttribute( "status", CORE::CString( AssetStoreStatusToString( status ) ) );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionPlan::Build( const CAssetRevisionRequest& request, bool makeCurrent, const CAssetLicence& licence, CORE::CDataNode& document )
{GUCEF_TRACE;

    m_set.Clear();
    m_revisions.clear();
    m_missing.clear();
    m_jobMode = JobNone;
    m_digest.Clear();
    m_problemCode.Clear();
    m_problem.Clear();
    document.Clear();
    document.SetName( "plan" );
    document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "mode", request.m_mode );
    document.SetAttribute( "packId", request.m_packId );
    document.SetAttribute( "kind", makeCurrent ? CAssetRevisionSet::KindMakeCurrent : CAssetRevisionSet::KindPublish );

    // notes are text, stored as they are and never interpreted
    CORE::CString notes;
    CORE::CString notesProblem;
    if ( !CAssetRevisionSet::CleanNotes( request.m_notes, notes, notesProblem ) )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, ProblemInvalidNotes, notesProblem, document );
    if ( request.m_assets.empty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, ProblemNoChange, "the request names no asset", document );

    CAssetPackRecord pack;
    if ( request.m_packId.IsNULLOrEmpty() || ASSETSTORE_STATUS_OK != m_store.GetPack( request.m_packId, pack ) )
        return Refuse( ASSETSTORE_STATUS_NOT_FOUND, ProblemNotInPack, "there is no pack " + request.m_packId + " in the catalogue", document );
    if ( !m_store.IsLocationOnline( pack.m_locationId ) )
        return Refuse( ASSETSTORE_STATUS_UNAVAILABLE, "UNAVAILABLE", "the storage location " + pack.m_locationId + " of the pack is not reachable", document );
    m_rootPath = pack.m_rootPath;
    m_locationRoot = m_store.GetLocationRoot( pack.m_locationId );
    const CPackStorageLayout layout( pack.m_rootPath );

    // the licence of the pack governs every revision; a machine caller cannot change what it may not read
    CORE::CDataNode* licenceNode = document.AddChild( "licence", GUCEF_DATATYPE_OBJECT );
    licenceNode->SetAttribute( "licenceClass", licence.m_licenceClass );
    licenceNode->SetAttribute( "inherited", true );
    CORE::CString::StringVector restrictions( licence.m_restrictions.begin(), licence.m_restrictions.end() );
    licenceNode->SetValuesOfChildByName( "restrictions", restrictions );
    if ( request.m_machine && licence.m_restrictions.end() != licence.m_restrictions.find( CAssetLicence::NoMachineLearning ) )
        return Refuse( ASSETSTORE_STATUS_REFUSED, ProblemLicenceRestricted, "the licence of pack " + request.m_packId + " carries noMachineLearning: a machine caller cannot change its assets", document );

    CAssetRevisionMaterializer revisions( layout, m_locationRoot, m_kinds, m_targets );
    CORE::CString problem;
    TAssetStoreStatus status = revisions.Load( CAssetRevisionSet::TRevisionMap(), problem );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, "IO_ERROR", problem, document );
    TAssetRecordVector assets;
    if ( ASSETSTORE_STATUS_OK != m_store.GetAssets( pack.m_packId, assets ) )
        return Refuse( ASSETSTORE_STATUS_DATABASE_ERROR, "DATABASE_ERROR", "the assets of pack " + pack.m_packId + " cannot be read", document );

    const CAssetRevisionWriter writer( layout, m_locationRoot, m_kinds, m_targets );
    CAssetRevisionStore store( layout, m_locationRoot );
    const CORE::CString prefix = layout.GetOriginalPrefix() + "/";
    m_set.packId = pack.m_packId;
    m_set.kind = makeCurrent ? CAssetRevisionSet::KindMakeCurrent : CAssetRevisionSet::KindPublish;
    m_set.notes = notes;
    m_set.groupId = request.m_groupId;

    CORE::CDataNode* assetsNode = document.AddChild( "assets", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* conflictsNode = document.AddChild( "conflicts", GUCEF_DATATYPE_ARRAY );
    CORE::CString::StringSet seen;
    CORE::CString::StringSet effects;
    UInt32 rank = 0;
    bool anyChange = false;
    UInt64 totalBytes = 0;
    CORE::CString canonical = pack.m_packId + "\n" + m_set.kind + "\n";
    for ( size_t a=0; a<request.m_assets.size(); ++a )
    {
        const CAssetRevision& item = request.m_assets[ a ];
        if ( !seen.insert( item.assetId ).second )
            return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, CAssetRevisionWriter::ProblemInvalidRevision, "the request names the asset " + item.assetId + " twice", document );
        const CAssetRecord* asset = GUCEF_NULL;
        for ( size_t i=0; i<assets.size() && GUCEF_NULL == asset; ++i )
            if ( assets[ i ].m_assetId == item.assetId )
                asset = &assets[ i ];
        if ( GUCEF_NULL == asset )
            return Refuse( ASSETSTORE_STATUS_NOT_FOUND, ProblemNotInPack, "the asset " + item.assetId + " is not an asset of pack " + pack.m_packId, document );
        CORE::CString assetPath = CAssetStoreSafeNames::NormalizeSeparators( asset->m_originalPath );
        if ( 0 == assetPath.HasSubstr( prefix, true ) )
            assetPath = assetPath.CutChars( prefix.Length(), true );

        const CAssetRevision* current = revisions.FindCurrent( item.assetId );
        const Int64 currentRevision = GUCEF_NULL == current ? 0 : current->revision;
        Int64 latest = 0;
        const CAssetRevision* reverted = GUCEF_NULL;
        for ( size_t r=0; r<revisions.GetAllRevisions().size(); ++r )
        {
            const CAssetRevision& known = revisions.GetAllRevisions()[ r ];
            if ( known.assetId != item.assetId )
                continue;
            if ( known.revision > latest )
                latest = known.revision;
            if ( makeCurrent && known.revision == item.revertsTo )
                reverted = &known;
        }

        CAssetRevision revision;
        revision.assetId = item.assetId;
        revision.assetPath = assetPath;
        revision.packId = pack.m_packId;
        revision.revision = latest + 1;
        revision.parentRevision = currentRevision;
        if ( makeCurrent )
        {
            if ( item.revertsTo < 0 || ( item.revertsTo > 0 && GUCEF_NULL == reverted ) )
                return Refuse( ASSETSTORE_STATUS_NOT_FOUND, ProblemUnknownRevision, "the asset " + item.assetId + " has no revision " + CORE::ToString( item.revertsTo ), document );
            revision.revertsTo = item.revertsTo;
            if ( GUCEF_NULL != reverted )
                revision.entries = reverted->entries;
        }
        else
            revision.entries = item.entries;
        for ( size_t e=0; e<revision.entries.size(); ++e )
        {
            CAssetRevisionEntry& entry = revision.entries[ e ];
            entry.sha256 = entry.sha256.Lowercase();
            entry.baseDigest = entry.baseDigest.Lowercase();
            entry.relativePath = CAssetStoreSafeNames::NormalizeSeparators( entry.relativePath );
            if ( entry.IsTargetEntry() )
                entry.overlayState = CAssetRevisionEntry::OverlayApplied;
        }

        CORE::CDataNode* assetNode = assetsNode->AddChild( "asset", GUCEF_DATATYPE_OBJECT );
        assetNode->SetAttribute( "assetId", item.assetId );
        assetNode->SetAttribute( "assetPath", assetPath );
        assetNode->SetAttribute( "baseRevision", item.parentRevision );
        assetNode->SetAttribute( "currentRevision", currentRevision );
        assetNode->SetAttribute( "revision", revision.revision );
        if ( makeCurrent )
            assetNode->SetAttribute( "revertsTo", revision.revertsTo );

        // the fast check of the base; the job checks it again under the slot of the pack
        if ( item.parentRevision != currentRevision )
        {
            CORE::CDataNode* conflict = conflictsNode->AddChild( "conflict", GUCEF_DATATYPE_OBJECT );
            conflict->SetAttribute( "assetId", item.assetId );
            conflict->SetAttribute( "baseRevision", item.parentRevision );
            conflict->SetAttribute( "currentRevision", currentRevision );
        }

        CORE::CString code;
        status = writer.ValidateRevision( revision, code, problem );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetRevisionPlan: Pack " << pack.m_packId << ": refused " << code << ": " << problem );
            return Refuse( status, code, problem, document );
        }

        // the files against those of the current revision
        CORE::CDataNode* entriesNode = assetNode->AddChild( "entries", GUCEF_DATATYPE_ARRAY );
        CORE::CString::StringSet keys;
        for ( size_t e=0; e<revision.entries.size(); ++e )
        {
            const CAssetRevisionEntry& entry = revision.entries[ e ];
            const CORE::CString key = entry.GetEntryKey();
            keys.insert( key );
            const CAssetRevisionEntry* before = GUCEF_NULL == current ? GUCEF_NULL : current->FindEntry( key );
            CORE::CString change;
            if ( entry.removes )
                change = GUCEF_NULL == before || before->removes ? "unchanged" : "removed";
            else
            if ( GUCEF_NULL == before || before->removes )
                change = "added";
            else
            if ( before->sha256 != entry.sha256 || before->baseDigest != entry.baseDigest )
                change = "changed";
            else
                change = "unchanged";
            CORE::CDataNode* entryNode = entriesNode->AddChild( "entry", GUCEF_DATATYPE_OBJECT );
            entryNode->SetAttribute( "entry", key );
            entryNode->SetAttribute( "kind", entry.kind );
            entryNode->SetAttribute( "tier", entry.tier );
            entryNode->SetAttribute( "targetId", entry.targetId );
            entryNode->SetAttribute( "relativePath", entry.relativePath );
            entryNode->SetAttribute( "sha256", entry.sha256 );
            entryNode->SetAttribute( "sizeBytes", entry.sizeBytes );
            entryNode->SetAttribute( "change", change );
            if ( "unchanged" != change )
            {
                anyChange = true;
                const CAssetAdjustmentKind* kind = m_kinds.Find( entry.kind );
                if ( GUCEF_NULL != kind )
                {
                    effects.insert( kind->effect );
                    if ( RankOfEffect( kind->effect, entry.tier ) > rank )
                        rank = RankOfEffect( kind->effect, entry.tier );
                }
            }
            if ( !entry.removes )
            {
                totalBytes += entry.sizeBytes;
                TAssetStoreStatus objectStatus = ASSETSTORE_STATUS_OK;
                if ( !store.HasObject( entry.sha256, entry.sizeBytes, objectStatus ) )
                    m_missing[ entry.sha256 ] = entry.sizeBytes;
                else
                if ( ASSETSTORE_STATUS_OK != objectStatus )
                    return Refuse( objectStatus, CAssetRevisionWriter::ProblemInvalidDigest, "the stored object " + entry.sha256 + " does not have the size of the entry " + key, document );
            }
            canonical += item.assetId + "|" + CORE::ToString( item.parentRevision ) + "|" + DescribeEntry( entry ) + "\n";
        }
        // the files of the current revision that the new one does not have go
        if ( GUCEF_NULL != current )
        {
            for ( size_t e=0; e<current->entries.size(); ++e )
            {
                const CAssetRevisionEntry& old = current->entries[ e ];
                if ( old.removes || keys.end() != keys.find( old.GetEntryKey() ) )
                    continue;
                CORE::CDataNode* entryNode = entriesNode->AddChild( "entry", GUCEF_DATATYPE_OBJECT );
                entryNode->SetAttribute( "entry", old.GetEntryKey() );
                entryNode->SetAttribute( "kind", old.kind );
                entryNode->SetAttribute( "tier", old.tier );
                entryNode->SetAttribute( "targetId", old.targetId );
                entryNode->SetAttribute( "relativePath", old.relativePath );
                entryNode->SetAttribute( "sha256", old.sha256 );
                entryNode->SetAttribute( "sizeBytes", old.sizeBytes );
                entryNode->SetAttribute( "change", "removed" );
                anyChange = true;
                const CAssetAdjustmentKind* kind = m_kinds.Find( old.kind );
                if ( GUCEF_NULL != kind )
                {
                    effects.insert( kind->effect );
                    if ( RankOfEffect( kind->effect, old.tier ) > rank )
                        rank = RankOfEffect( kind->effect, old.tier );
                }
                canonical += item.assetId + "|removed|" + old.GetEntryKey() + "\n";
            }
        }
        canonical += item.assetId + "|base=" + CORE::ToString( item.parentRevision ) + "|revertsTo=" + CORE::ToString( revision.revertsTo ) + "\n";
        m_set.baseRevisions[ item.assetId ] = item.parentRevision;
        m_set.assetPaths[ item.assetId ] = assetPath;
        m_revisions.push_back( revision );
    }

    m_jobMode = 3 == rank ? JobIntermediate : ( 2 == rank ? JobTarget : ( 1 == rank ? JobOverlay : JobNone ) );
    CORE::CDataNode* missingNode = document.AddChild( "missingObjects", GUCEF_DATATYPE_ARRAY );
    UInt64 uploadBytes = 0;
    for ( TObjectMap::const_iterator m=m_missing.begin(); m!=m_missing.end(); ++m )
    {
        CORE::CDataNode* object = missingNode->AddChild( "object", GUCEF_DATATYPE_OBJECT );
        object->SetAttribute( "sha256", (*m).first );
        object->SetAttribute( "sizeBytes", (*m).second );
        uploadBytes += (*m).second;
        canonical += "missing|" + (*m).first + "|" + CORE::ToString( (*m).second ) + "\n";
    }
    CORE::CDataNode* planNode = document.AddChild( "plan", GUCEF_DATATYPE_OBJECT );
    planNode->SetAttribute( "job", m_jobMode );
    CORE::CString::StringVector effectList( effects.begin(), effects.end() );
    planNode->SetValuesOfChildByName( "effects", effectList );
    CORE::CString::StringVector targetList;
    m_targets.GetEnabledAreas( targetList );
    planNode->SetValuesOfChildByName( "targetAreas", targetList );
    planNode->SetAttribute( "uploadBytes", uploadBytes );
    planNode->SetAttribute( "totalBytes", totalBytes );
    canonical += "job|" + m_jobMode + "\nlicence|" + licence.m_licenceClass;
    for ( size_t r=0; r<restrictions.size(); ++r )
        canonical += "|" + restrictions[ r ];

    CAssetDigest digest( CAssetDigest::Sha256 );
    digest.Update( canonical.C_String(), canonical.ByteSize() > 0 ? canonical.ByteSize() - 1 : 0 );
    m_digest = digest.FinalHex();
    document.SetAttribute( "previewDigest", m_digest );

    if ( conflictsNode->GetNrOfChildNodes() > 0 )
    {
        CORE::CString text = "the base revision is not current any more for";
        for ( CORE::CDataNode::const_iterator c = conflictsNode->ConstBegin(); c != conflictsNode->ConstEnd(); ++c )
            text += " " + (*c)->GetAttributeValueOrChildValueByName( "assetId" ).AsString( CORE::CString::Empty, true ) + " (current " +
                    (*c)->GetAttributeValueOrChildValueByName( "currentRevision" ).AsString( CORE::CString::Empty, true ) + ")";
        return Refuse( ASSETSTORE_STATUS_FAILED, ProblemRevisionConflict, text, document );
    }
    if ( !anyChange && !makeCurrent )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, ProblemNoChange, "the publication changes no file of the current revisions", document );
    document.SetAttribute( "status", CORE::CString( AssetStoreStatusToString( ASSETSTORE_STATUS_OK ) ) );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

const CORE::CString& CAssetRevisionPlan::GetProblemCode( void ) const { return m_problemCode; }
const CORE::CString& CAssetRevisionPlan::GetProblem( void ) const { return m_problem; }
const CORE::CString& CAssetRevisionPlan::GetDigest( void ) const { return m_digest; }
const CORE::CString& CAssetRevisionPlan::GetJobMode( void ) const { return m_jobMode; }
const CAssetRevisionSet& CAssetRevisionPlan::GetSet( void ) const { return m_set; }
const CAssetRevisionPlan::TRevisionVector& CAssetRevisionPlan::GetRevisions( void ) const { return m_revisions; }
const CAssetRevisionPlan::TObjectMap& CAssetRevisionPlan::GetMissingObjects( void ) const { return m_missing; }
const CORE::CString& CAssetRevisionPlan::GetRootPath( void ) const { return m_rootPath; }
const CORE::CString& CAssetRevisionPlan::GetLocationRoot( void ) const { return m_locationRoot; }

/*-------------------------------------------------------------------------*/

void
CAssetRevisionPlan::GetAssetGlobs( CORE::CString::StringVector& globs ) const
{GUCEF_TRACE;

    globs.clear();
    for ( size_t r=0; r<m_revisions.size(); ++r )
        globs.push_back( m_revisions[ r ].assetPath );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
