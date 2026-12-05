/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#include "gucefANIMATION_CRigNameMatcher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CRigNameMatcher::AliasConfidence = 1.0f;
const Float32 CRigNameMatcher::SynonymConfidence = 0.8f;
const Float32 CRigNameMatcher::PartialConfidence = 0.5f;

/** The fewest roles an alias table has to fit to be taken as the family of a skeleton */
static const UInt32 DominantFamilyMinimum = 3;

/* factors on the confidence of a doubtful match */
static const Float32 AmbiguityFactor = 0.9f;
static const Float32 SideConflictFactor = 0.6f;

/* the strength of the kinds of evidence of equal confidence, the lowest wins */
static const UInt32 PriorityHint = 0;
static const UInt32 PriorityDominantAlias = 1;
static const UInt32 PriorityRoleId = 2;
static const UInt32 PriorityOtherAlias = 3;
static const UInt32 PrioritySynonym = 4;
static const UInt32 PriorityPartial = 5;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SCompiledAlias
{
    UInt32 role;
    UInt32 position;                        /**< the place in the list of the role */
    bool isWildcard;
    CORE::CString pattern;                  /**< lower case, for wildcards */
    CBoneNameNormalizer::SBoneName name;
    TRoleSide side;                         /**< the side it stands for */
    bool statesSide;
};

struct SCompiledTable
{
    TRigAliasTablePtr table;
    GUCEF::vector< SCompiledAlias > aliases;
    GUCEF::vector< CBoneNameNormalizer::SBoneName > boneNames;      /**< per bone, with the prefixes of the family cut off */
};

struct SRoleName
{
    CBoneNameNormalizer::SBoneName name;
    TRoleSide side;
    CRigNameMatcher::TStringVector meaning;
    CORE::CString meaningKey;
};

struct SCandidate
{
    UInt32 bone;
    UInt32 role;
    Float32 confidence;
    UInt32 priority;
    UInt32 position;
    UInt32 reasons;

    bool operator<( const SCandidate& other ) const
    {
        if ( confidence != other.confidence )
            return confidence > other.confidence;
        if ( priority != other.priority )
            return priority < other.priority;
        if ( position != other.position )
            return position < other.position;
        if ( bone != other.bone )
            return bone < other.bone;
        return role < other.role;
    }
};
typedef GUCEF::vector< SCandidate > TCandidateVector;

/** The roles and bones given out so far */
struct SAssignmentState
{
    GUCEF::vector< Int32 > matchOfRole;             /**< per role the index in the matches, -1 while free */
    CRigNameMatcher::TFlagVector boneTaken;
    CRigNameMatcher::TRoleMatchVector matches;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt32
ReasonBit( TMappingConfidenceReason reason )
{
    return static_cast< UInt32 >( 1 ) << reason;
}

/*-------------------------------------------------------------------------*/

static bool
StatesSide( TBoneSideSource source )
{
    return BONESIDESOURCE_WORD == source || BONESIDESOURCE_PREFIX == source || BONESIDESOURCE_SUFFIX == source;
}

/*-------------------------------------------------------------------------*/

/** Whether a bone can be on the side asked for. A side of the alias itself is never met by an inherited side */
static bool
SideFits( const CBoneNameNormalizer::SBoneName& name, const CRigNameMatcher::SBoneInfo& bone, TRoleSide wanted, bool aliasStatesSide )
{
    if ( StatesSide( name.sideSource ) )
        return name.side == wanted;
    if ( ROLESIDE_CENTER == wanted )
        return true;
    return !aliasStatesSide && BONESIDESOURCE_INHERITED == bone.sideSource && bone.effectiveSide == wanted;
}

/*-------------------------------------------------------------------------*/

/** Equal numbers; a number the alias writes padded ("spine_01", "spine.001") matches only written the same way */
static bool
NumbersMatch( const CBoneNameNormalizer::SBoneName& name, const CBoneNameNormalizer::SBoneName& alias )
{
    if ( !( name.numbers == alias.numbers ) )
        return false;
    for ( size_t i=0; i<alias.paddedWidths.size(); ++i )
    {
        if ( 0 != alias.paddedWidths[ i ] && alias.paddedWidths[ i ] != name.paddedWidths[ i ] )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
AliasMatches( const SCompiledAlias& alias              ,
              const SCompiledTable& table              ,
              const CRigNameMatcher::SBoneInfo& bone   ,
              UInt32 boneIndex                         ,
              const CRigRole& role                     ,
              bool ignoreNumbers                       )
{GUCEF_TRACE;

    const CBoneNameNormalizer::SBoneName& name = table.boneNames[ boneIndex ];
    if ( alias.isWildcard )
    {
        if ( ROLESIDE_CENTER != role.side && StatesSide( name.sideSource ) && name.side != role.side )
            return false;
        return name.strippedName.Lowercase().WildcardEquals( alias.pattern );
    }
    return name.key == alias.name.key &&
           ( ignoreNumbers || NumbersMatch( name, alias.name ) ) &&
           SideFits( name, bone, alias.side, alias.statesSide );
}

/*-------------------------------------------------------------------------*/

static void
CompileAliases( const CRigAliasTable::TRoleAliasMap& map ,
                const CRigProfile& profile               ,
                const CBoneNameNormalizer& normalizer    ,
                SCompiledTable& compiled                 )
{GUCEF_TRACE;

    CRigAliasTable::TRoleAliasMap::const_iterator i = map.begin();
    while ( i != map.end() )
    {
        const Int32 role = profile.FindRole( (*i).first );
        if ( role >= 0 )
        {
            for ( size_t n=0; n<(*i).second.size(); ++n )
            {
                SCompiledAlias alias;
                alias.role = static_cast< UInt32 >( role );
                alias.position = static_cast< UInt32 >( n );
                alias.isWildcard = (*i).second[ n ].HasChar( '*', true ) >= 0;
                if ( alias.isWildcard )
                    alias.pattern = (*i).second[ n ].Lowercase();
                else
                    normalizer.Normalize( (*i).second[ n ], alias.name );
                alias.statesSide = !alias.isWildcard && StatesSide( alias.name.sideSource );
                alias.side = alias.statesSide ? alias.name.side : profile.GetRole( alias.role ).side;
                compiled.aliases.push_back( alias );
            }
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

static void
CompileTable( const CSkeletonDefinition& skeleton               ,
              const CRigNameMatcher::TBoneInfoVector& bones     ,
              const CRigProfile& profile                        ,
              const CBoneNameNormalizer& normalizer             ,
              const TRigAliasTablePtr& table                    ,
              SCompiledTable& compiled                          )
{GUCEF_TRACE;

    compiled.table = table;
    CompileAliases( table->aliases, profile, normalizer, compiled );
    CompileAliases( table->derived, profile, normalizer, compiled );

    compiled.boneNames.reserve( bones.size() );
    for ( size_t b=0; b<bones.size(); ++b )
    {
        compiled.boneNames.push_back( bones[ b ].name );
        for ( size_t p=0; p<table->prefixes.size(); ++p )
        {
            const CORE::CString& prefix = table->prefixes[ p ];
            const CORE::CString& original = skeleton.GetBone( static_cast< UInt32 >( b ) ).name;
            if ( original.Length() > prefix.Length() && original.Lowercase().StartsWith( prefix.Lowercase() ) )
            {
                normalizer.Normalize( original.CutChars( prefix.Length(), true ), compiled.boneNames.back() );
                break;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

static void
AddCandidate( TCandidateVector& candidates, UInt32 bone, UInt32 role, Float32 confidence, UInt32 priority, UInt32 position, TMappingConfidenceReason reason )
{
    SCandidate candidate;
    candidate.bone = bone;
    candidate.role = role;
    candidate.confidence = confidence;
    candidate.priority = priority;
    candidate.position = position;
    candidate.reasons = ReasonBit( reason );
    candidates.push_back( candidate );
}

/*-------------------------------------------------------------------------*/

static void
Assign( SAssignmentState& state, UInt32 role, const CRigNameMatcher::TUInt32Vector& bones, Float32 confidence, UInt32 reasons )
{GUCEF_TRACE;

    CRigNameMatcher::SRoleMatch match;
    match.role = role;
    match.bones = bones;
    match.confidence = confidence;
    match.reasons = reasons;
    state.matchOfRole[ role ] = static_cast< Int32 >( state.matches.size() );
    state.matches.push_back( match );
    for ( size_t i=0; i<bones.size(); ++i )
        state.boneTaken[ bones[ i ] ] = 1;
}

/*-------------------------------------------------------------------------*/

/** Gives out the candidates best first, one bone per role and one role per bone */
static void
AssignGreedily( SAssignmentState& state, TCandidateVector& candidates )
{GUCEF_TRACE;

    std::sort( candidates.begin(), candidates.end() );
    for ( size_t i=0; i<candidates.size(); ++i )
    {
        const SCandidate& c = candidates[ i ];
        if ( state.matchOfRole[ c.role ] >= 0 || 0 != state.boneTaken[ c.bone ] )
            continue;
        Float32 confidence = c.confidence;
        UInt32 reasons = c.reasons;
        for ( size_t n=i+1; n<candidates.size(); ++n )
        {
            const SCandidate& other = candidates[ n ];
            if ( other.confidence != c.confidence || other.priority != c.priority || other.position != c.position )
                break;
            if ( other.role == c.role && other.bone != c.bone && 0 == state.boneTaken[ other.bone ] )
            {
                confidence *= AmbiguityFactor;
                reasons |= ReasonBit( MAPPINGREASON_AMBIGUOUS );
                break;
            }
        }
        CRigNameMatcher::TUInt32Vector bones( 1, c.bone );
        Assign( state, c.role, bones, confidence, reasons );
    }
}

/*-------------------------------------------------------------------------*/

/** Whether 'inner' is contained in 'outer', both sorted; 'extra' receives the rest of 'outer' */
static bool
Contains( const CRigNameMatcher::TStringVector& outer, const CRigNameMatcher::TStringVector& inner, CRigNameMatcher::TStringVector& extra )
{GUCEF_TRACE;

    extra.clear();
    size_t i = 0;
    for ( size_t o=0; o<outer.size(); ++o )
    {
        if ( i < inner.size() && outer[ o ] == inner[ i ] )
            ++i;
        else
            extra.push_back( outer[ o ] );
    }
    return i == inner.size();
}

/*-------------------------------------------------------------------------*/

/** A bone of a numbered series, ordered by its numbers and then by its place in the skeleton */
struct SSeriesBone
{
    CBoneNameNormalizer::TNumberVector numbers;
    UInt32 bone;

    bool operator<( const SSeriesBone& other ) const
    {
        if ( numbers != other.numbers )
            return std::lexicographical_compare( numbers.begin(), numbers.end(), other.numbers.begin(), other.numbers.end() );
        return bone < other.bone;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CRigNameMatcher::SRoleMatch*
CRigNameMatcher::SResult::FindRole( UInt32 role ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<matches.size(); ++i )
    {
        if ( matches[ i ].role == role )
            return &matches[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CRigNameMatcher::CRigNameMatcher( void )
    : m_normalizer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoneNameNormalizer&
CRigNameMatcher::GetNormalizer( void )
{GUCEF_TRACE;

    return m_normalizer;
}

/*-------------------------------------------------------------------------*/

const CBoneNameNormalizer&
CRigNameMatcher::GetNormalizer( void ) const
{GUCEF_TRACE;

    return m_normalizer;
}

/*-------------------------------------------------------------------------*/

void
CRigNameMatcher::AnalyzeBones( const CSkeletonDefinition& skeleton, const CRigSynonymTable& synonyms, TBoneInfoVector& bones ) const
{GUCEF_TRACE;

    const UInt32 count = skeleton.GetBoneCount();
    bones.clear();
    bones.resize( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        SBoneInfo& info = bones[ i ];
        m_normalizer.Normalize( skeleton.GetBone( i ).name, info.name );
        synonyms.Canonicalize( info.name.words, info.meaning );
        info.effectiveSide = info.name.side;
        info.sideSource = info.name.sideSource;
        const Int32 parent = skeleton.GetBone( i ).parent;
        if ( BONESIDESOURCE_NONE == info.sideSource && parent >= 0 && ROLESIDE_CENTER != bones[ parent ].effectiveSide )
        {
            info.effectiveSide = bones[ parent ].effectiveSide;
            info.sideSource = BONESIDESOURCE_INHERITED;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigNameMatcher::Match( const CSkeletonDefinition& skeleton ,
                        const TBoneInfoVector& bones        ,
                        const CRigProfile& profile          ,
                        const TAliasTableVector& tables     ,
                        const CRigSynonymTable& synonyms    ,
                        const SOptions& options             ,
                        SResult& result                     ) const
{GUCEF_TRACE;

    result = SResult();
    const UInt32 boneCount = skeleton.GetBoneCount();
    const UInt32 roleCount = profile.GetRoleCount();
    if ( bones.size() != boneCount || !profile.IsFinalized() ||
         ( GUCEF_NULL != options.excludedBones && options.excludedBones->size() != boneCount ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigNameMatcher: The bones, profile \"" << profile.id << "\" and options do not fit skeleton \"" << skeleton.GetId() << "\"" );
        return false;
    }
    const Int32* parents = skeleton.GetParentArray();

    // the bones that may be used at all
    TFlagVector blocked( boneCount, 0 );
    TFlagVector below( boneCount, 0 );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        if ( options.belowBone >= 0 )
        {
            below[ b ] = parents[ b ] == options.belowBone || ( parents[ b ] >= 0 && 0 != below[ parents[ b ] ] ) ? 1 : 0;
            blocked[ b ] = 0 == below[ b ] ? 1 : 0;
        }
        if ( GUCEF_NULL != options.excludedBones && 0 != (*options.excludedBones)[ b ] )
            blocked[ b ] = 1;
    }

    GUCEF::vector< SRoleName > roles( roleCount );
    GUCEF::set< CORE::CString > roleWords;
    for ( UInt32 r=0; r<roleCount; ++r )
    {
        const CRigRole& role = profile.GetRole( r );
        SRoleName& name = roles[ r ];
        m_normalizer.Normalize( role.id, name.name );
        name.side = ROLESIDE_CENTER != role.side ? role.side : name.name.side;
        synonyms.Canonicalize( name.name.words, name.meaning );
        name.meaningKey = CRigSynonymTable::JoinWords( name.meaning );
        roleWords.insert( name.meaning.begin(), name.meaning.end() );
    }

    GUCEF::vector< SCompiledTable > compiled( tables.size() );
    for ( size_t t=0; t<tables.size(); ++t )
    {
        if ( tables[ t ].IsNULL() )
            return false;
        CompileTable( skeleton, bones, profile, m_normalizer, tables[ t ], compiled[ t ] );
    }

    // the dominant family: the table that fits the most roles, one bone each
    Int32 dominant = -1;
    UInt32 dominantStrength = DominantFamilyMinimum - 1;
    for ( size_t t=0; t<compiled.size(); ++t )
    {
        SAssignmentState trial;
        trial.matchOfRole.assign( roleCount, -1 );
        trial.boneTaken.assign( boneCount, 0 );
        TCandidateVector candidates;
        for ( size_t a=0; a<compiled[ t ].aliases.size(); ++a )
        {
            const SCompiledAlias& alias = compiled[ t ].aliases[ a ];
            const CRigRole& role = profile.GetRole( alias.role );
            if ( ROLEKIND_DERIVED == role.kind )
                continue;
            for ( UInt32 b=0; b<boneCount; ++b )
            {
                if ( 0 == blocked[ b ] && !bones[ b ].name.isGeneric &&
                     AliasMatches( alias, compiled[ t ], bones[ b ], b, role, ROLEKIND_CHAIN == role.kind ) )
                    AddCandidate( candidates, b, alias.role, AliasConfidence, 0, alias.position, MAPPINGREASON_ALIAS );
            }
        }
        AssignGreedily( trial, candidates );
        if ( trial.matches.size() > dominantStrength )
        {
            dominant = static_cast< Int32 >( t );
            dominantStrength = static_cast< UInt32 >( trial.matches.size() );
        }
    }
    if ( dominant >= 0 )
        result.aliasTableId = compiled[ dominant ].table->id;

    // importer hints name roles; they count for any bone name
    TCandidateVector exact;
    TFlagVector hinted( boneCount, 0 );
    GUCEF::vector< CBoneNameNormalizer::SBoneName > hints( boneCount );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const CORE::CString& hint = skeleton.GetBone( b ).roleHint;
        if ( 0 != blocked[ b ] || hint.IsNULLOrEmpty() )
            continue;
        m_normalizer.Normalize( hint, hints[ b ] );
        for ( UInt32 r=0; r<roleCount; ++r )
        {
            if ( hints[ b ].key == roles[ r ].name.key && hints[ b ].numbers == roles[ r ].name.numbers && hints[ b ].side == roles[ r ].side )
            {
                hinted[ b ] = 1;
                if ( ROLEKIND_CHAIN != profile.GetRole( r ).kind )
                    AddCandidate( exact, b, r, AliasConfidence, PriorityHint, 0, MAPPINGREASON_IMPORTER_HINT );
            }
        }
    }

    // bones the dominant family says take no role
    TFlagVector ignored( boneCount, 0 );
    if ( dominant >= 0 )
    {
        const SCompiledTable& family = compiled[ dominant ];
        for ( UInt32 b=0; b<boneCount; ++b )
        {
            if ( 0 != blocked[ b ] || 0 != hinted[ b ] )
                continue;
            bool named = false;
            for ( size_t a=0; a<family.aliases.size() && !named; ++a )
            {
                const CRigRole& role = profile.GetRole( family.aliases[ a ].role );
                named = AliasMatches( family.aliases[ a ], family, bones[ b ], b, role, ROLEKIND_CHAIN == role.kind );
            }
            if ( named )
                continue;
            const CORE::CString lowerName = family.boneNames[ b ].strippedName.Lowercase();
            for ( size_t p=0; p<family.table->ignore.size(); ++p )
            {
                if ( lowerName.WildcardEquals( family.table->ignore[ p ].Lowercase() ) )
                {
                    ignored[ b ] = 1;
                    result.ignoredBones.push_back( b );
                    break;
                }
            }
        }
    }

    TFlagVector named( boneCount, 0 );          // the bones whose names are evidence
    for ( UInt32 b=0; b<boneCount; ++b )
        named[ b ] = 0 == blocked[ b ] && 0 == ignored[ b ] && !bones[ b ].name.isGeneric ? 1 : 0;

    // exact names of bone roles
    for ( size_t t=0; t<compiled.size(); ++t )
    {
        const bool isDominant = static_cast< Int32 >( t ) == dominant;
        for ( size_t a=0; a<compiled[ t ].aliases.size(); ++a )
        {
            const SCompiledAlias& alias = compiled[ t ].aliases[ a ];
            const CRigRole& role = profile.GetRole( alias.role );
            if ( ROLEKIND_CHAIN == role.kind )
                continue;
            for ( UInt32 b=0; b<boneCount; ++b )
            {
                if ( 0 != named[ b ] && AliasMatches( alias, compiled[ t ], bones[ b ], b, role, false ) )
                    AddCandidate( exact, b, alias.role, AliasConfidence, isDominant ? PriorityDominantAlias : PriorityOtherAlias,
                                  isDominant ? alias.position : static_cast< UInt32 >( t * 1000 ) + alias.position, MAPPINGREASON_ALIAS );
            }
        }
    }
    for ( UInt32 r=0; r<roleCount; ++r )
    {
        if ( ROLEKIND_CHAIN == profile.GetRole( r ).kind )
            continue;
        for ( UInt32 b=0; b<boneCount; ++b )
        {
            const CBoneNameNormalizer::SBoneName& name = bones[ b ].name;
            if ( 0 != named[ b ] && name.key == roles[ r ].name.key && name.numbers == roles[ r ].name.numbers &&
                 SideFits( name, bones[ b ], roles[ r ].side, false ) )
                AddCandidate( exact, b, r, AliasConfidence, PriorityRoleId, 0, MAPPINGREASON_ALIAS );
        }
    }
    if ( options.onlyRole >= 0 )
    {
        TCandidateVector kept;
        for ( size_t i=0; i<exact.size(); ++i )
        {
            if ( exact[ i ].role == static_cast< UInt32 >( options.onlyRole ) )
                kept.push_back( exact[ i ] );
        }
        exact.swap( kept );
    }

    SAssignmentState state;
    state.matchOfRole.assign( roleCount, -1 );
    state.boneTaken.assign( boneCount, 0 );
    AssignGreedily( state, exact );

    // chain roles: the longest parent to child run of bones that carry a name of the chain
    for ( UInt32 r=0; r<roleCount; ++r )
    {
        const CRigRole& role = profile.GetRole( r );
        if ( ROLEKIND_CHAIN != role.kind || ( options.onlyRole >= 0 && static_cast< UInt32 >( options.onlyRole ) != r ) )
            continue;

        GUCEF::vector< Float32 > confidence( boneCount, 0.0f );
        GUCEF::vector< UInt32 > reasons( boneCount, 0 );
        for ( UInt32 b=0; b<boneCount; ++b )
        {
            if ( 0 != blocked[ b ] || 0 != state.boneTaken[ b ] )
                continue;
            if ( 0 != hinted[ b ] && hints[ b ].key == roles[ r ].name.key && hints[ b ].side == roles[ r ].side )
            {
                confidence[ b ] = AliasConfidence;
                reasons[ b ] = ReasonBit( MAPPINGREASON_IMPORTER_HINT );
                continue;
            }
            if ( 0 == named[ b ] )
                continue;
            bool isAlias = bones[ b ].name.key == roles[ r ].name.key && SideFits( bones[ b ].name, bones[ b ], roles[ r ].side, false );
            for ( size_t t=0; t<compiled.size() && !isAlias; ++t )
            {
                for ( size_t a=0; a<compiled[ t ].aliases.size() && !isAlias; ++a )
                    isAlias = compiled[ t ].aliases[ a ].role == r && AliasMatches( compiled[ t ].aliases[ a ], compiled[ t ], bones[ b ], b, role, true );
            }
            if ( isAlias )
            {
                confidence[ b ] = AliasConfidence;
                reasons[ b ] = ReasonBit( MAPPINGREASON_ALIAS );
            }
            else
            if ( !roles[ r ].meaning.empty() && bones[ b ].meaning == roles[ r ].meaning && SideFits( bones[ b ].name, bones[ b ], roles[ r ].side, false ) )
            {
                confidence[ b ] = SynonymConfidence;
                reasons[ b ] = ReasonBit( MAPPINGREASON_SYNONYM );
            }
        }

        // parent-first order: the length of the run that ends at each bone is one more than that of its parent
        GUCEF::vector< UInt32 > length( boneCount, 0 );
        GUCEF::vector< Float32 > sum( boneCount, 0.0f );
        Int32 best = -1;
        for ( UInt32 b=0; b<boneCount; ++b )
        {
            if ( !( confidence[ b ] > 0.0f ) )
                continue;
            const Int32 parent = parents[ b ];
            length[ b ] = 1 + ( parent >= 0 ? length[ parent ] : 0 );
            sum[ b ] = confidence[ b ] + ( parent >= 0 && length[ parent ] > 0 ? sum[ parent ] : 0.0f );
            if ( best < 0 || length[ b ] > length[ best ] || ( length[ b ] == length[ best ] && sum[ b ] > sum[ best ] ) )
                best = static_cast< Int32 >( b );
        }
        if ( best < 0 || length[ best ] < role.chainMinimum )
            continue;

        TUInt32Vector run( length[ best ], 0 );
        Int32 at = best;
        for ( size_t i=run.size(); i>0; --i )
        {
            run[ i-1 ] = static_cast< UInt32 >( at );
            at = parents[ at ];
        }
        if ( run.size() > role.chainMaximum )
            run.resize( role.chainMaximum );
        Float32 total = 0.0f;
        UInt32 runReasons = 0;
        for ( size_t i=0; i<run.size(); ++i )
        {
            total += confidence[ run[ i ] ];
            runReasons |= reasons[ run[ i ] ];
        }
        Assign( state, r, run, total / static_cast< Float32 >( run.size() ), runReasons );
    }

    // words that mean the same as the role; numbered names of a series are counted through afterwards
    TCandidateVector similar;
    TStringVector series;
    for ( UInt32 r=0; r<roleCount; ++r )
    {
        if ( ROLEKIND_CHAIN == profile.GetRole( r ).kind || roles[ r ].meaning.empty() ||
             ( options.onlyRole >= 0 && static_cast< UInt32 >( options.onlyRole ) != r ) )
            continue;
        for ( UInt32 b=0; b<boneCount; ++b )
        {
            if ( 0 != named[ b ] && bones[ b ].meaning == roles[ r ].meaning && SideFits( bones[ b ].name, bones[ b ], roles[ r ].side, false ) &&
                 ( bones[ b ].name.numbers.empty() || !synonyms.FindSeries( roles[ r ].meaningKey, series ) ) )
                AddCandidate( similar, b, r, SynonymConfidence, PrioritySynonym, 0, MAPPINGREASON_SYNONYM );
        }
    }
    AssignGreedily( state, similar );

    if ( options.onlyRole < 0 )
    {
        typedef GUCEF::map< CORE::CString, GUCEF::vector< SSeriesBone > > TGroupMap;
        TGroupMap groups[ ROLESIDE_COUNT ];
        for ( UInt32 b=0; b<boneCount; ++b )
        {
            if ( 0 == named[ b ] || 0 != state.boneTaken[ b ] )
                continue;
            SSeriesBone entry;
            entry.numbers = bones[ b ].name.numbers;
            entry.bone = b;
            groups[ bones[ b ].effectiveSide ][ CRigSynonymTable::JoinWords( bones[ b ].meaning ) ].push_back( entry );
        }
        for ( Int32 side=0; side<ROLESIDE_COUNT; ++side )
        {
            TGroupMap::iterator group = groups[ side ].begin();
            while ( group != groups[ side ].end() )
            {
                if ( synonyms.FindSeries( (*group).first, series ) )
                {
                    GUCEF::vector< SSeriesBone >& members = (*group).second;
                    std::sort( members.begin(), members.end() );
                    size_t next = 0;
                    for ( size_t s=0; s<series.size() && next<members.size(); ++s )
                    {
                        for ( UInt32 r=0; r<roleCount; ++r )
                        {
                            if ( ROLEKIND_CHAIN != profile.GetRole( r ).kind && state.matchOfRole[ r ] < 0 &&
                                 roles[ r ].meaningKey == series[ s ] && roles[ r ].side == static_cast< TRoleSide >( side ) )
                            {
                                const TUInt32Vector one( 1, members[ next ].bone );
                                Assign( state, r, one, SynonymConfidence, ReasonBit( MAPPINGREASON_SYNONYM ) );
                                ++next;
                                break;
                            }
                        }
                    }
                }
                ++group;
            }
        }

        // names that hold the words of a role and a little more
        TCandidateVector partial;
        TStringVector extra;
        for ( UInt32 r=0; r<roleCount; ++r )
        {
            if ( ROLEKIND_BONE != profile.GetRole( r ).kind || roles[ r ].meaning.empty() )
                continue;
            for ( UInt32 b=0; b<boneCount; ++b )
            {
                if ( 0 == named[ b ] || !bones[ b ].name.numbers.empty() || !SideFits( bones[ b ].name, bones[ b ], roles[ r ].side, false ) ||
                     !Contains( bones[ b ].meaning, roles[ r ].meaning, extra ) || extra.empty() || extra.size() > 2 )
                    continue;
                bool allowed = true;
                for ( size_t i=0; i<extra.size(); ++i )
                    allowed = allowed && !synonyms.IsExclusionWord( extra[ i ] ) && roleWords.find( extra[ i ] ) == roleWords.end();
                if ( allowed )
                    AddCandidate( partial, b, r, PartialConfidence, PriorityPartial, 0, MAPPINGREASON_SYNONYM );
            }
        }
        AssignGreedily( state, partial );
    }

    // bones that were called by the exact name of a role and were left without one
    TFlagVector counted( boneCount, 0 );
    for ( size_t i=0; i<exact.size(); ++i )
    {
        if ( 0 == state.boneTaken[ exact[ i ].bone ] && 0 == counted[ exact[ i ].bone ] )
        {
            counted[ exact[ i ].bone ] = 1;
            ++result.conflicts;
        }
    }

    // a bone that names the other side than the nearest ancestor with a side
    for ( size_t m=0; m<state.matches.size(); ++m )
    {
        SRoleMatch& match = state.matches[ m ];
        for ( size_t i=0; i<match.bones.size(); ++i )
        {
            const SBoneInfo& bone = bones[ match.bones[ i ] ];
            if ( !StatesSide( bone.name.sideSource ) || ROLESIDE_CENTER == bone.name.side )
                continue;
            Int32 ancestor = parents[ match.bones[ i ] ];
            while ( ancestor >= 0 && ( !StatesSide( bones[ ancestor ].name.sideSource ) || ROLESIDE_CENTER == bones[ ancestor ].name.side ) )
                ancestor = parents[ ancestor ];
            if ( ancestor >= 0 && bones[ ancestor ].name.side != bone.name.side )
            {
                match.confidence *= SideConflictFactor;
                match.reasons |= ReasonBit( MAPPINGREASON_SIDE_CONFLICT );
                break;
            }
        }
    }

    for ( UInt32 r=0; r<roleCount; ++r )
    {
        if ( state.matchOfRole[ r ] >= 0 )
            result.matches.push_back( state.matches[ state.matchOfRole[ r ] ] );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
