/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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
#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CReleasePlanner.h"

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

const CORE::CString CReleasePlanner::UnknownDigest = "unknown";

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CReleaseDocumentRules::SPathLess TPathLess;
typedef GUCEF::vector< CORE::CString > TPathVector;

/** A file of the target, after the deselected optional components are left out */
struct STargetFile
{
    const CReleaseFileEntry* entry;
    const CReleaseComponent* component;
    bool isProtected;
    bool conflicted;
};
typedef GUCEF::map< CORE::CString, STargetFile, TPathLess > TTargetMap;

/** What is at a path of the install as far as the scan and the install state tell */
struct SCurrentFile
{
    CORE::CString path;
    bool exists;                                    /**< false only when a scan said so */
    bool scanned;
    CORE::CString digest;                           /**< known content, empty when unknown */
    const CInstallState::SFileRecord* record;       /**< GUCEF_NULL: not the product's */
    bool protectedRecord;                           /**< the record is of a protected component */
    bool alias;                                     /**< case insensitive target: differs only in case from a target path */
};
typedef GUCEF::map< CORE::CString, SCurrentFile, TPathLess > TCurrentMap;
typedef GUCEF::map< CORE::CString, TPathVector, TPathLess > TPathListMap;

/** A target path whose content has to come from somewhere */
struct SNeed
{
    const CORE::CString* path;
    const STargetFile* target;
    bool blocked;                                   /**< by files that the DELETE or MOVE phase takes away */
};
typedef GUCEF::vector< SNeed > TNeedVector;

/*-------------------------------------------------------------------------*/

/** The place of an operation in the plan: sorting these is cheaper than sorting the operations, which carry their entries */
struct SOperationKey
{
    UInt32 phase;
    const CORE::CString* path;
    size_t index;
};

struct SOperationOrder
{
    bool operator()( const SOperationKey& a, const SOperationKey& b ) const
    {
        if ( a.phase != b.phase )
            return a.phase < b.phase;
        return CReleaseDocumentRules::ComparePaths( *a.path, *b.path ) < 0;
    }
};

/*-------------------------------------------------------------------------*/

struct SIssueOrder
{
    bool operator()( const CReleasePlanner::SIssue& a, const CReleasePlanner::SIssue& b ) const
    {
        Int32 byPath = CReleaseDocumentRules::ComparePaths( a.path, b.path );
        if ( 0 != byPath )
            return byPath < 0;
        if ( a.kind != b.kind )
            return a.kind < b.kind;
        return CReleaseDocumentRules::ComparePaths( a.otherPath, b.otherPath ) < 0;
    }
};

/*-------------------------------------------------------------------------*/

/** The planning of one call: the inputs indexed, and the plan being made */
class CPlanning
{
    public:

    CPlanning( const CReleaseManifest& target                       ,
               const CInstallState& installState                    ,
               const CReleasePlanner::SPolicy& policy               ,
               const CReleasePlanner::TKnownDigestMap& knownDigests ,
               CReleasePlanner::SPlan& plan                         )
        : m_target( target )
        , m_installState( installState )
        , m_policy( policy )
        , m_knownDigests( knownDigests )
        , m_plan( plan )
        , m_targets()
        , m_foldedTargets()
        , m_current()
        , m_occupied()
        , m_byDigest()
        , m_needs()
        , m_usedMoveSources()
        , m_receivesMove()
        , m_fetchedAt()
    {
    }

    bool IndexTargets( void );

    bool IndexCurrent( const CReleasePlanner::TScanResultVector& scanResults, CReleaseValidationReport& report );

    void ClassifyTargets( void );

    void AssignSources( void );

    void PlanDeletes( void );

    void Finish( void );

    private:

    CORE::CString Key( const CORE::CString& path ) const
    {
        return m_policy.caseInsensitiveTarget ? CReleaseDocumentRules::FoldCase( path ) : path;
    }

    bool IsProtected( const CORE::CString& componentName ) const
    {
        return m_policy.protectedComponents.find( componentName ) != m_policy.protectedComponents.end();
    }

    const SCurrentFile* FindCurrent( const CORE::CString& path ) const
    {
        TCurrentMap::const_iterator i = m_current.find( path );
        return i == m_current.end() ? GUCEF_NULL : &(*i).second;
    }

    const STargetFile* FindTarget( const CORE::CString& path ) const
    {
        TTargetMap::const_iterator i = m_targets.find( path );
        return i == m_targets.end() ? GUCEF_NULL : &(*i).second;
    }

    const SCurrentFile* GetEffectiveCurrent( const CORE::CString& targetPath ) const;

    /** Whether the blocker goes away in the MOVE or DELETE phase; the conflict kind when it does not */
    bool IsRemovable( const SCurrentFile& blocker, CReleasePlanner::TIssueKind& kind ) const;

    /** Whether files are in the way of a file at the path; false with the conflict when one of them stays */
    bool CheckBlockers( const CORE::CString& path, bool& blocked, CReleasePlanner::TIssueKind& kind, CORE::CString& blockerPath ) const;

    void AddOperation( CReleasePlanner::TOperationType type, const CORE::CString& path, const STargetFile& target,
                       CReleasePlanner::TSourceKind sourceKind = CReleasePlanner::SOURCE_NONE, const CORE::CString& sourcePath = CORE::CString::Empty );

    void AddConflict( CReleasePlanner::TIssueKind kind, const CORE::CString& path, const CORE::CString& otherPath, const CORE::CString& component )
    {
        m_plan.conflicts.push_back( CReleasePlanner::SIssue( kind, path, otherPath, component ) );
    }

    const CReleaseManifest& m_target;
    const CInstallState& m_installState;
    const CReleasePlanner::SPolicy& m_policy;
    const CReleasePlanner::TKnownDigestMap& m_knownDigests;
    CReleasePlanner::SPlan& m_plan;

    TTargetMap m_targets;
    TPathListMap m_foldedTargets;                   /**< case insensitive target: folded path to the target paths */
    TCurrentMap m_current;
    TPathListMap m_occupied;                        /**< Key() of an existing file to the files */
    TPathListMap m_byDigest;                        /**< content to the existing files that have it, sorted */
    TNeedVector m_needs;
    CReleaseDocumentRules::TPathSet m_usedMoveSources;
    CReleaseDocumentRules::TPathSet m_receivesMove;
    GUCEF::map< CORE::CString, CORE::CString > m_fetchedAt;
};

/*-------------------------------------------------------------------------*/

bool
CPlanning::IndexTargets( void )
{GUCEF_TRACE;

    for ( size_t c=0; c<m_target.components.size(); ++c )
    {
        const CReleaseComponent& component = m_target.components[ c ];
        if ( m_policy.IsComponentLeftOut( component ) )
            continue;
        bool isProtected = IsProtected( component.name );
        for ( size_t f=0; f<component.files.size(); ++f )
        {
            STargetFile target;
            target.entry = &component.files[ f ];
            target.component = &component;
            target.isProtected = isProtected;
            target.conflicted = false;
            m_targets[ component.files[ f ].path ] = target;
        }
    }

    if ( !m_policy.caseInsensitiveTarget )
        return true;

    // target paths that are one file, or a file and its own directory, on a case insensitive file system
    TTargetMap::const_iterator t = m_targets.begin();
    while ( t != m_targets.end() )
    {
        m_foldedTargets[ CReleaseDocumentRules::FoldCase( (*t).first ) ].push_back( (*t).first );
        ++t;
    }
    TPathListMap::const_iterator f = m_foldedTargets.begin();
    while ( f != m_foldedTargets.end() )
    {
        const TPathVector& paths = (*f).second;
        if ( paths.size() > 1 )
        {
            for ( size_t p=0; p<paths.size(); ++p )
            {
                STargetFile& target = m_targets[ paths[ p ] ];
                target.conflicted = true;
                AddConflict( CReleasePlanner::CONFLICT_CASE_COLLISION_IN_MANIFEST, paths[ p ], paths[ 0 == p ? 1 : 0 ], target.component->name );
            }
        }

        const CORE::CString& folded = (*f).first;
        const char* chars = folded.C_String();
        UInt32 length = folded.ByteSize() > 0 ? folded.ByteSize() - 1 : 0;
        for ( UInt32 i=0; i<length; ++i )
        {
            if ( '/' != chars[ i ] )
                continue;
            CORE::CString ancestor;
            ancestor.Set( chars, i );
            TPathListMap::const_iterator clash = m_foldedTargets.find( ancestor );
            if ( clash == m_foldedTargets.end() )
                continue;
            for ( size_t p=0; p<paths.size(); ++p )
            {
                STargetFile& target = m_targets[ paths[ p ] ];
                target.conflicted = true;
                AddConflict( CReleasePlanner::CONFLICT_CASE_COLLISION_IN_MANIFEST, paths[ p ], (*clash).second[ 0 ], target.component->name );
            }
            for ( size_t p=0; p<(*clash).second.size(); ++p )
            {
                STargetFile& target = m_targets[ (*clash).second[ p ] ];
                target.conflicted = true;
                AddConflict( CReleasePlanner::CONFLICT_CASE_COLLISION_IN_MANIFEST, (*clash).second[ p ], paths[ 0 ], target.component->name );
            }
        }
        ++f;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPlanning::IndexCurrent( const CReleasePlanner::TScanResultVector& scanResults, CReleaseValidationReport& report )
{GUCEF_TRACE;

    for ( size_t s=0; s<scanResults.size(); ++s )
    {
        const CReleasePlanner::SScanResult& scan = scanResults[ s ];
        if ( CReleaseValidationReport::ISSUE_NONE != CReleaseDocumentRules::CheckRelativePath( scan.path ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CReleasePlanner: a scan result of a path that is not a valid relative path is left alone: " << scan.path );
            continue;
        }
        if ( m_current.find( scan.path ) != m_current.end() )
        {
            report.Add( CReleaseValidationReport::ISSUE_DUPLICATE_PATH, scan.path, "the scan results hold the path twice" );
            return false;
        }

        SCurrentFile current;
        current.path = scan.path;
        current.exists = scan.exists;
        current.scanned = true;
        current.record = m_installState.FindFile( scan.path );
        current.protectedRecord = GUCEF_NULL != current.record && IsProtected( current.record->component );
        current.alias = false;
        if ( scan.exists )
        {
            if ( CORE::IsLowerHexDigest( scan.sha256, CReleaseDocumentRules::DigestHexDigits ) )
                current.digest = scan.sha256;
            else
            if ( GUCEF_NULL != current.record                                                                   &&
                 0 != scan.modifiedUtc                                                                          &&
                 current.record->modifiedUtc == scan.modifiedUtc                                                &&
                 current.record->size == scan.size                                                              &&
                 CORE::IsLowerHexDigest( current.record->sha256, CReleaseDocumentRules::DigestHexDigits ) )
                current.digest = current.record->sha256;
        }
        m_current[ scan.path ] = current;
    }

    const CInstallState::TFileRecordMap& records = m_installState.GetFiles();
    CInstallState::TFileRecordMap::const_iterator r = records.begin();
    while ( r != records.end() )
    {
        const CInstallState::SFileRecord& record = (*r).second;
        if ( m_current.find( record.path ) == m_current.end() &&
             CReleaseValidationReport::ISSUE_NONE == CReleaseDocumentRules::CheckRelativePath( record.path ) )
        {
            SCurrentFile current;
            current.path = record.path;
            current.exists = true;
            current.scanned = false;
            current.record = &record;
            current.protectedRecord = IsProtected( record.component );
            current.alias = false;
            m_current[ record.path ] = current;
        }
        ++r;
    }

    TCurrentMap::iterator c = m_current.begin();
    while ( c != m_current.end() )
    {
        SCurrentFile& current = (*c).second;
        if ( m_policy.caseInsensitiveTarget && GUCEF_NULL == FindTarget( current.path ) )
        {
            TPathListMap::const_iterator folded = m_foldedTargets.find( CReleaseDocumentRules::FoldCase( current.path ) );
            if ( folded != m_foldedTargets.end() )
            {
                current.alias = true;
                m_plan.notices.push_back( CReleasePlanner::SIssue( CReleasePlanner::NOTICE_CASE_COLLISION_WITH_EXISTING, (*folded).second[ 0 ], current.path,
                                                                    m_targets[ (*folded).second[ 0 ] ].component->name ) );
            }
        }
        if ( current.exists )
        {
            m_occupied[ Key( current.path ) ].push_back( current.path );
            if ( !current.digest.IsNULLOrEmpty() )
                m_byDigest[ current.digest ].push_back( current.path );
        }
        ++c;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const SCurrentFile*
CPlanning::GetEffectiveCurrent( const CORE::CString& targetPath ) const
{GUCEF_TRACE;

    const SCurrentFile* exact = FindCurrent( targetPath );
    if ( GUCEF_NULL != exact && exact->exists )
        return exact;
    if ( !m_policy.caseInsensitiveTarget )
        return GUCEF_NULL;

    // on a case insensitive file system a file that differs only in case is the file of the path
    TPathListMap::const_iterator occupied = m_occupied.find( Key( targetPath ) );
    if ( occupied == m_occupied.end() || (*occupied).second.empty() )
        return GUCEF_NULL;
    return FindCurrent( (*occupied).second[ 0 ] );
}

/*-------------------------------------------------------------------------*/

bool
CPlanning::IsRemovable( const SCurrentFile& blocker, CReleasePlanner::TIssueKind& kind ) const
{GUCEF_TRACE;

    if ( blocker.protectedRecord )
    {
        kind = CReleasePlanner::CONFLICT_PATH_BLOCKED_BY_PROTECTED;
        return false;
    }
    if ( GUCEF_NULL == blocker.record || blocker.alias || GUCEF_NULL != FindTarget( blocker.path ) )
    {
        kind = CReleasePlanner::CONFLICT_PATH_BLOCKED_BY_UNOWNED;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPlanning::CheckBlockers( const CORE::CString& path, bool& blocked, CReleasePlanner::TIssueKind& kind, CORE::CString& blockerPath ) const
{GUCEF_TRACE;

    blocked = false;
    CORE::CString key = Key( path );
    const char* chars = key.C_String();
    UInt32 length = key.ByteSize() > 0 ? key.ByteSize() - 1 : 0;

    // files where the directories of the path are
    for ( UInt32 i=0; i<length; ++i )
    {
        if ( '/' != chars[ i ] )
            continue;
        CORE::CString ancestor;
        ancestor.Set( chars, i );
        TPathListMap::const_iterator occupied = m_occupied.find( ancestor );
        if ( occupied == m_occupied.end() )
            continue;
        for ( size_t p=0; p<(*occupied).second.size(); ++p )
        {
            blocked = true;
            if ( !IsRemovable( *FindCurrent( (*occupied).second[ p ] ), kind ) )
            {
                blockerPath = (*occupied).second[ p ];
                return false;
            }
        }
    }

    // files below the path, as if it were a directory
    CORE::CString below = key + "/";
    UInt32 belowLength = length + 1;
    TPathListMap::const_iterator occupied = m_occupied.lower_bound( below );
    while ( occupied != m_occupied.end() && 0 == strncmp( (*occupied).first.C_String(), below.C_String(), belowLength ) )
    {
        for ( size_t p=0; p<(*occupied).second.size(); ++p )
        {
            blocked = true;
            if ( !IsRemovable( *FindCurrent( (*occupied).second[ p ] ), kind ) )
            {
                blockerPath = (*occupied).second[ p ];
                return false;
            }
        }
        ++occupied;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPlanning::AddOperation( CReleasePlanner::TOperationType type, const CORE::CString& path, const STargetFile& target,
                         CReleasePlanner::TSourceKind sourceKind, const CORE::CString& sourcePath )
{GUCEF_TRACE;

    m_plan.operations.push_back( CReleasePlanner::SOperation() );
    CReleasePlanner::SOperation& operation = m_plan.operations.back();
    operation.type = type;
    operation.path = path;
    operation.component = target.component->name;
    operation.entry = *target.entry;
    operation.sourceKind = sourceKind;
    operation.sourcePath = sourcePath;
}

/*-------------------------------------------------------------------------*/

void
CPlanning::ClassifyTargets( void )
{GUCEF_TRACE;

    m_plan.operations.reserve( m_targets.size() + m_current.size() );
    TTargetMap::const_iterator t = m_targets.begin();
    while ( t != m_targets.end() )
    {
        const CORE::CString& path = (*t).first;
        const STargetFile& target = (*t).second;
        const CReleaseFileEntry& entry = *target.entry;
        ++t;
        if ( target.conflicted )
            continue;

        const SCurrentFile* current = GetEffectiveCurrent( path );
        bool sameContent = GUCEF_NULL != current && !current->digest.IsNULLOrEmpty() && current->digest == entry.sha256;

        if ( target.isProtected )
        {
            if ( sameContent )
                AddOperation( CReleasePlanner::OPERATION_KEEP, path, target );
            else
            if ( GUCEF_NULL != current && current->digest.IsNULLOrEmpty() )
                AddConflict( CReleasePlanner::CONFLICT_PROTECTED_COMPONENT_UNVERIFIED, path, CORE::CString::Empty, target.component->name );
            else
                AddConflict( CReleasePlanner::CONFLICT_PROTECTED_COMPONENT_DIFFERS, path, CORE::CString::Empty, target.component->name );
            continue;
        }
        if ( GUCEF_NULL != current && current->protectedRecord )
        {
            AddConflict( CReleasePlanner::CONFLICT_PATH_OWNED_BY_PROTECTED, path, current->record->component, target.component->name );
            continue;
        }
        if ( sameContent )
        {
            bool sameAttributes = GUCEF_NULL != current->record ? entry.HasSameAttributes( current->record->executable, current->record->attributes )
                                                                : ( !entry.executable && entry.attributes.empty() );
            AddOperation( sameAttributes ? CReleasePlanner::OPERATION_KEEP : CReleasePlanner::OPERATION_SET_ATTRIBUTES, path, target );
            continue;
        }

        SNeed need;
        need.path = &path;
        need.target = &target;
        CReleasePlanner::TIssueKind kind = CReleasePlanner::CONFLICT_PATH_BLOCKED_BY_UNOWNED;
        CORE::CString blockerPath;
        if ( !CheckBlockers( path, need.blocked, kind, blockerPath ) )
        {
            AddConflict( kind, path, blockerPath, target.component->name );
            continue;
        }
        m_needs.push_back( need );
    }
}

/*-------------------------------------------------------------------------*/

void
CPlanning::AssignSources( void )
{GUCEF_TRACE;

    for ( size_t n=0; n<m_needs.size(); ++n )
    {
        const CORE::CString& path = *m_needs[ n ].path;
        const STargetFile& target = *m_needs[ n ].target;
        const CORE::CString& digest = target.entry->sha256;
        TPathListMap::const_iterator holders = m_byDigest.find( digest );

        // a file of the product whose content the target wants elsewhere: rename it into place
        if ( !m_needs[ n ].blocked && holders != m_byDigest.end() && m_usedMoveSources.find( path ) == m_usedMoveSources.end() )
        {
            const TPathVector& candidates = (*holders).second;
            bool moved = false;
            for ( size_t c=0; c<candidates.size() && !moved; ++c )
            {
                const CORE::CString& source = candidates[ c ];
                const SCurrentFile* current = FindCurrent( source );
                if ( source == path || GUCEF_NULL == current || GUCEF_NULL == current->record || current->protectedRecord || current->alias )
                    continue;
                if ( m_usedMoveSources.find( source ) != m_usedMoveSources.end() || m_receivesMove.find( source ) != m_receivesMove.end() )
                    continue;
                const STargetFile* sourceTarget = FindTarget( source );
                if ( GUCEF_NULL != sourceTarget && ( sourceTarget->conflicted || sourceTarget->isProtected || sourceTarget->entry->sha256 == digest ) )
                    continue;

                AddOperation( CReleasePlanner::OPERATION_MOVE, path, target, CReleasePlanner::SOURCE_INSTALL, source );
                m_usedMoveSources.insert( source );
                m_receivesMove.insert( path );
                moved = true;
            }
            if ( moved )
                continue;
        }

        // a copy of a file of the install, as it is before the apply step
        if ( holders != m_byDigest.end() )
        {
            const TPathVector& candidates = (*holders).second;
            const CORE::CString* source = GUCEF_NULL;
            for ( size_t c=0; c<candidates.size() && GUCEF_NULL == source; ++c )
                if ( candidates[ c ] != path )
                    source = &candidates[ c ];
            if ( GUCEF_NULL != source )
            {
                AddOperation( CReleasePlanner::OPERATION_LOCAL_COPY, path, target, CReleasePlanner::SOURCE_INSTALL, *source );
                continue;
            }
        }

        // a copy the caller knows of: a cache, a backup
        CReleasePlanner::TKnownDigestMap::const_iterator known = m_knownDigests.find( digest );
        if ( known != m_knownDigests.end() && !(*known).second.IsNULLOrEmpty() )
        {
            AddOperation( CReleasePlanner::OPERATION_LOCAL_COPY, path, target, CReleasePlanner::SOURCE_KNOWN_LOCAL, (*known).second );
            continue;
        }

        // the content is fetched once per plan
        GUCEF::map< CORE::CString, CORE::CString >::const_iterator fetched = m_fetchedAt.find( digest );
        if ( fetched != m_fetchedAt.end() )
        {
            AddOperation( CReleasePlanner::OPERATION_LOCAL_COPY, path, target, CReleasePlanner::SOURCE_STAGED_FETCH, (*fetched).second );
            continue;
        }
        AddOperation( CReleasePlanner::OPERATION_FETCH, path, target );
        m_fetchedAt[ digest ] = path;
    }
}

/*-------------------------------------------------------------------------*/

void
CPlanning::PlanDeletes( void )
{GUCEF_TRACE;

    TCurrentMap::const_iterator c = m_current.begin();
    while ( c != m_current.end() )
    {
        const SCurrentFile& current = (*c).second;
        ++c;
        if ( !current.exists || GUCEF_NULL == current.record || current.protectedRecord || current.alias )
            continue;
        if ( GUCEF_NULL != FindTarget( current.path ) || m_usedMoveSources.find( current.path ) != m_usedMoveSources.end() )
            continue;

        m_plan.operations.push_back( CReleasePlanner::SOperation() );
        CReleasePlanner::SOperation& operation = m_plan.operations.back();
        operation.type = CReleasePlanner::OPERATION_DELETE;
        operation.path = current.path;
        operation.component = current.record->component;
        operation.entry.path = current.path;
        operation.entry.size = current.record->size;
        operation.entry.sha256 = current.digest.IsNULLOrEmpty() ? current.record->sha256 : current.digest;
        operation.entry.blob.Clear();
        operation.entry.storedSize = 0;
    }
}

/*-------------------------------------------------------------------------*/

void
CPlanning::Finish( void )
{GUCEF_TRACE;

    GUCEF::vector< SOperationKey > keys;
    keys.reserve( m_plan.operations.size() );
    for ( size_t i=0; i<m_plan.operations.size(); ++i )
    {
        SOperationKey key;
        key.phase = CReleasePlanner::GetApplyPhase( m_plan.operations[ i ].type );
        key.path = &m_plan.operations[ i ].path;
        key.index = i;
        keys.push_back( key );
    }
    std::sort( keys.begin(), keys.end(), SOperationOrder() );
    CReleasePlanner::TOperationVector sorted;
    sorted.reserve( m_plan.operations.size() );
    for ( size_t i=0; i<keys.size(); ++i )
        sorted.push_back( m_plan.operations[ keys[ i ].index ] );
    m_plan.operations.swap( sorted );
    std::sort( m_plan.conflicts.begin(), m_plan.conflicts.end(), SIssueOrder() );
    std::sort( m_plan.notices.begin(), m_plan.notices.end(), SIssueOrder() );

    CReleasePlanner::STotals& totals = m_plan.totals;
    for ( size_t i=0; i<m_plan.operations.size(); ++i )
    {
        const CReleasePlanner::SOperation& operation = m_plan.operations[ i ];
        switch ( operation.type )
        {
            case CReleasePlanner::OPERATION_KEEP:           ++totals.keepCount; break;
            case CReleasePlanner::OPERATION_SET_ATTRIBUTES: ++totals.setAttributesCount; break;
            case CReleasePlanner::OPERATION_DELETE:         ++totals.deleteCount; break;
            case CReleasePlanner::OPERATION_FETCH:
            {
                ++totals.fetchCount;
                CReleaseDocumentRules::AddWithLimit( totals.fetchStoredBytes, operation.entry.storedSize, GUCEF_UINT64MAX );
                CReleaseDocumentRules::AddWithLimit( totals.fetchContentBytes, operation.entry.size, GUCEF_UINT64MAX );
                break;
            }
            case CReleasePlanner::OPERATION_LOCAL_COPY:
            {
                ++totals.localCopyCount;
                CReleaseDocumentRules::AddWithLimit( totals.localCopyBytes, operation.entry.size, GUCEF_UINT64MAX );
                break;
            }
            case CReleasePlanner::OPERATION_MOVE:
            {
                ++totals.moveCount;
                CReleaseDocumentRules::AddWithLimit( totals.moveBytes, operation.entry.size, GUCEF_UINT64MAX );
                break;
            }
            default: break;
        }
    }
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleasePlanner::SScanResult::SScanResult( void )
    : path()
    , exists( false )
    , size( 0 )
    , modifiedUtc( 0 )
    , sha256()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePlanner::SScanResult::SScanResult( const CORE::CString& scanPath, bool scanExists, UInt64 scanSize, const CORE::CString& scanSha256, UInt64 scanModifiedUtc )
    : path( scanPath )
    , exists( scanExists )
    , size( scanSize )
    , modifiedUtc( scanModifiedUtc )
    , sha256( scanSha256 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePlanner::SPolicy::SPolicy( void )
    : protectedComponents()
    , deselectedOptionalComponents()
    , excludedComponents()
    , caseInsensitiveTarget( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CReleasePlanner::SPolicy::ExcludeStoreOwnedComponents( const CReleaseManifest& manifest )
{GUCEF_TRACE;

    for ( size_t c=0; c<manifest.components.size(); ++c )
        if ( manifest.components[ c ].IsStoreOwned() )
            excludedComponents.insert( manifest.components[ c ].name );
}

/*-------------------------------------------------------------------------*/

bool
CReleasePlanner::SPolicy::IsComponentLeftOut( const CReleaseComponent& component ) const
{GUCEF_TRACE;

    return excludedComponents.find( component.name ) != excludedComponents.end() ||
           ( component.optional && deselectedOptionalComponents.find( component.name ) != deselectedOptionalComponents.end() );
}

/*-------------------------------------------------------------------------*/

void
CReleasePlanner::SPolicy::ProtectStoreOwnedComponents( const CReleaseManifest& manifest )
{GUCEF_TRACE;

    for ( size_t c=0; c<manifest.components.size(); ++c )
        if ( manifest.components[ c ].IsStoreOwned() )
            protectedComponents.insert( manifest.components[ c ].name );
}

/*-------------------------------------------------------------------------*/

CReleasePlanner::SOperation::SOperation( void )
    : type( OPERATION_KEEP )
    , path()
    , component()
    , entry()
    , sourceKind( SOURCE_NONE )
    , sourcePath()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CReleasePlanner::SOperation::operator==( const SOperation& other ) const
{GUCEF_TRACE;

    return type == other.type                   &&
           path == other.path                   &&
           component == other.component         &&
           entry == other.entry                 &&
           sourceKind == other.sourceKind       &&
           sourcePath == other.sourcePath;
}

/*-------------------------------------------------------------------------*/

CReleasePlanner::SIssue::SIssue( void )
    : kind( CONFLICT_PROTECTED_COMPONENT_DIFFERS )
    , path()
    , otherPath()
    , component()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePlanner::SIssue::SIssue( TIssueKind issueKind, const CORE::CString& issuePath, const CORE::CString& issueOtherPath, const CORE::CString& issueComponent )
    : kind( issueKind )
    , path( issuePath )
    , otherPath( issueOtherPath )
    , component( issueComponent )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CReleasePlanner::SIssue::operator==( const SIssue& other ) const
{GUCEF_TRACE;

    return kind == other.kind && path == other.path && otherPath == other.otherPath && component == other.component;
}

/*-------------------------------------------------------------------------*/

CReleasePlanner::STotals::STotals( void )
    : fetchStoredBytes( 0 )
    , fetchContentBytes( 0 )
    , localCopyBytes( 0 )
    , moveBytes( 0 )
    , keepCount( 0 )
    , fetchCount( 0 )
    , localCopyCount( 0 )
    , moveCount( 0 )
    , deleteCount( 0 )
    , setAttributesCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CReleasePlanner::STotals::operator==( const STotals& other ) const
{GUCEF_TRACE;

    return fetchStoredBytes == other.fetchStoredBytes       &&
           fetchContentBytes == other.fetchContentBytes     &&
           localCopyBytes == other.localCopyBytes           &&
           moveBytes == other.moveBytes                     &&
           keepCount == other.keepCount                     &&
           fetchCount == other.fetchCount                   &&
           localCopyCount == other.localCopyCount           &&
           moveCount == other.moveCount                     &&
           deleteCount == other.deleteCount                 &&
           setAttributesCount == other.setAttributesCount;
}

/*-------------------------------------------------------------------------*/

CReleasePlanner::SPlan::SPlan( void )
    : operations()
    , conflicts()
    , notices()
    , totals()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CReleasePlanner::SPlan::Clear( void )
{GUCEF_TRACE;

    operations.clear();
    conflicts.clear();
    notices.clear();
    totals = STotals();
}

/*-------------------------------------------------------------------------*/

bool
CReleasePlanner::SPlan::HasConflicts( void ) const
{GUCEF_TRACE;

    return !conflicts.empty();
}

/*-------------------------------------------------------------------------*/

bool
CReleasePlanner::SPlan::operator==( const SPlan& other ) const
{GUCEF_TRACE;

    return operations == other.operations && conflicts == other.conflicts && notices == other.notices && totals == other.totals;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePlanner::Plan( const CReleaseManifest& target                ,
                       const CInstallState& installState             ,
                       const TScanResultVector& scanResults          ,
                       const SPolicy& policy                         ,
                       const TKnownDigestMap& knownLocalDigests      ,
                       SPlan& plan                                   ,
                       CReleaseValidationReport* report              )
{GUCEF_TRACE;

    plan.Clear();
    CReleaseValidationReport localReport;
    CReleaseValidationReport& validation = GUCEF_NULL != report ? *report : localReport;
    validation.Clear();

    target.Validate( validation );
    if ( !validation.IsValid() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CReleasePlanner: the target manifest is not valid: " << validation.GetFirstErrorDescription() );
        return false;
    }

    CPlanning planning( target, installState, policy, knownLocalDigests, plan );
    if ( !planning.IndexTargets() || !planning.IndexCurrent( scanResults, validation ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CReleasePlanner: cannot plan: " << validation.GetFirstErrorDescription() );
        plan.Clear();
        return false;
    }
    planning.ClassifyTargets();
    planning.AssignSources();
    planning.PlanDeletes();
    planning.Finish();

    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CReleasePlanner: plan to " << target.product << "/" << target.channel << " sequence " << target.sequence <<
                     ": keep " << plan.totals.keepCount << ", fetch " << plan.totals.fetchCount << " (" << plan.totals.fetchStoredBytes << " bytes), local copy " <<
                     plan.totals.localCopyCount << ", move " << plan.totals.moveCount << ", delete " << plan.totals.deleteCount << ", set attributes " <<
                     plan.totals.setAttributesCount << ", conflicts " << (UInt32) plan.conflicts.size() );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CReleasePlanner::GetApplyPhase( TOperationType type )
{GUCEF_TRACE;

    switch ( type )
    {
        case OPERATION_MOVE:            return 0;
        case OPERATION_DELETE:          return 1;
        case OPERATION_FETCH:           return 2;
        case OPERATION_LOCAL_COPY:      return 2;
        case OPERATION_SET_ATTRIBUTES:  return 3;
        case OPERATION_KEEP:            return 4;
        default:                        return 5;
    }
}

/*-------------------------------------------------------------------------*/

const char*
CReleasePlanner::OperationTypeToString( TOperationType type )
{GUCEF_TRACE;

    switch ( type )
    {
        case OPERATION_KEEP:            return "keep";
        case OPERATION_FETCH:           return "fetch";
        case OPERATION_LOCAL_COPY:      return "local copy";
        case OPERATION_MOVE:            return "move";
        case OPERATION_DELETE:          return "delete";
        case OPERATION_SET_ATTRIBUTES:  return "set attributes";
        default:                        return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

const char*
CReleasePlanner::SourceKindToString( TSourceKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case SOURCE_NONE:           return "none";
        case SOURCE_INSTALL:        return "install";
        case SOURCE_KNOWN_LOCAL:    return "known local";
        case SOURCE_STAGED_FETCH:   return "staged fetch";
        default:                    return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

const char*
CReleasePlanner::IssueKindToString( TIssueKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case CONFLICT_PROTECTED_COMPONENT_DIFFERS:      return "protected component differs";
        case CONFLICT_PROTECTED_COMPONENT_UNVERIFIED:   return "protected component unverified";
        case CONFLICT_PATH_OWNED_BY_PROTECTED:          return "path owned by a protected component";
        case CONFLICT_PATH_BLOCKED_BY_UNOWNED:          return "path blocked by a file the product does not own";
        case CONFLICT_PATH_BLOCKED_BY_PROTECTED:        return "path blocked by a file of a protected component";
        case CONFLICT_CASE_COLLISION_IN_MANIFEST:       return "case collision in the manifest";
        case NOTICE_CASE_COLLISION_WITH_EXISTING:       return "case collision with an existing file";
        default:                                        return "unknown";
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
