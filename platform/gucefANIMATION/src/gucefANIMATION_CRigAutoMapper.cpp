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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H
#include "gucefANIMATION_CReferencePoseSolver.h"
#define GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H
#endif /* GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H ? */

#include "gucefANIMATION_CRigAutoMapper.h"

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

const UInt32 CRigAutoMapper::SerpentTailMinimum;

/* the weights of the fit of a candidate */
static const Float32 ConflictPenalty = 0.02f;
static const UInt32 ConflictPenaltyLimit = 5;
static const Float32 LooseChainPenalty = 0.05f;
static const UInt32 LooseChainPenaltyLimit = 4;
static const UInt32 LooseChainLength = 4;
static const Float32 FitTolerance = 1.0e-5f;

/* structure that agrees with the name raises the confidence by this much */
static const Float32 AgreementBonus = 0.1f;

/* a named bone on the other side of the body than its role */
static const Float32 GeometricSideConflictFactor = 0.6f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Per bone whether a part gave it a role (1) or says it takes none (2) */
static void
UseOfBones( const CRigNameMatcher::SResult& result, GUCEF::vector< UInt8 >& use )
{GUCEF_TRACE;

    for ( size_t i=0; i<result.ignoredBones.size(); ++i )
    {
        if ( 0 == use[ result.ignoredBones[ i ] ] )
            use[ result.ignoredBones[ i ] ] = 2;
    }
    for ( size_t m=0; m<result.matches.size(); ++m )
    {
        for ( size_t i=0; i<result.matches[ m ].bones.size(); ++i )
            use[ result.matches[ m ].bones[ i ] ] = 1;
    }
}

/*-------------------------------------------------------------------------*/

static inline UInt32
ReasonBit( TMappingConfidenceReason reason )
{GUCEF_TRACE;

    return 1u << static_cast< UInt32 >( reason );
}

/*-------------------------------------------------------------------------*/

/** Whether the name states its side itself rather than inheriting it */
static bool
NameStatesSide( const CRigNameMatcher::SBoneInfo& bone )
{GUCEF_TRACE;

    return ( BONESIDESOURCE_WORD == bone.name.sideSource || BONESIDESOURCE_PREFIX == bone.name.sideSource ||
             BONESIDESOURCE_SUFFIX == bone.name.sideSource ) && ROLESIDE_CENTER != bone.name.side;
}

/*-------------------------------------------------------------------------*/

/**
 *  Name evidence first; structure that agrees raises the confidence, a bone on the other side of the body than its
 *  role lowers it; roles without names take the structural bone when it is free
 */
static void
CombineEvidence( const CSkeletonTopologyAnalyzer::SAnalysis& analysis ,
                 const CRigProfile& profile                           ,
                 const CRigNameMatcher::SResult& names                ,
                 const CRigNameMatcher::SResult& structure            ,
                 CRigNameMatcher::SResult& result                     )
{GUCEF_TRACE;

    result.aliasTableId = names.aliasTableId;
    result.ignoredBones = names.ignoredBones;
    result.conflicts = names.conflicts;
    result.matches.clear();

    GUCEF::vector< UInt8 > taken( analysis.GetBoneCount(), 0 );
    for ( size_t i=0; i<names.ignoredBones.size(); ++i )
        taken[ names.ignoredBones[ i ] ] = 1;
    for ( size_t m=0; m<names.matches.size(); ++m )
    {
        for ( size_t i=0; i<names.matches[ m ].bones.size(); ++i )
            taken[ names.matches[ m ].bones[ i ] ] = 1;
    }

    for ( UInt32 r=0; r<profile.GetRoleCount(); ++r )
    {
        const CRigRole& role = profile.GetRole( r );
        const CRigNameMatcher::SRoleMatch* named = names.FindRole( r );
        const CRigNameMatcher::SRoleMatch* structural = structure.FindRole( r );
        if ( GUCEF_NULL != named )
        {
            CRigNameMatcher::SRoleMatch match = *named;
            if ( GUCEF_NULL != structural && structural->bones[ 0 ] == match.bones[ 0 ] )
            {
                const Float32 best = match.confidence > structural->confidence ? match.confidence : structural->confidence;
                match.confidence = best + AgreementBonus > 1.0f ? 1.0f : best + AgreementBonus;
                match.reasons |= structural->reasons & ~ReasonBit( MAPPINGREASON_AMBIGUOUS );
            }
            const TRoleSide side = analysis.sides.empty() ? ROLESIDE_CENTER : analysis.sides[ match.bones[ 0 ] ];
            if ( ROLESIDE_CENTER != role.side && ROLESIDE_CENTER != side && side != role.side &&
                 0 == ( match.reasons & ReasonBit( MAPPINGREASON_SIDE_CONFLICT ) ) )
            {
                match.confidence *= GeometricSideConflictFactor;
                match.reasons |= ReasonBit( MAPPINGREASON_SIDE_CONFLICT ) | ReasonBit( MAPPINGREASON_GEOMETRY );
            }
            result.matches.push_back( match );
        }
        else
        if ( GUCEF_NULL != structural )
        {
            bool free = true;
            for ( size_t i=0; i<structural->bones.size() && free; ++i )
                free = 0 == taken[ structural->bones[ i ] ];
            if ( !free )
                continue;
            for ( size_t i=0; i<structural->bones.size(); ++i )
                taken[ structural->bones[ i ] ] = 1;
            result.matches.push_back( *structural );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigAutoMapper::CRigAutoMapper( void )
    : m_profiles( &CAnimationGlobal::Instance()->GetRigProfileRegistry() )
    , m_matcher()
    , m_analyzer()
    , m_structure()
    , m_rules()
{GUCEF_TRACE;

    AddDefaultRules();
}

/*-------------------------------------------------------------------------*/

CRigAutoMapper::CRigAutoMapper( const CRigProfileRegistry& profiles )
    : m_profiles( &profiles )
    , m_matcher()
    , m_analyzer()
    , m_structure()
    , m_rules()
{GUCEF_TRACE;

    AddDefaultRules();
}

/*-------------------------------------------------------------------------*/

void
CRigAutoMapper::AddDefaultRules( void )
{GUCEF_TRACE;

    SCompositeRule rule;
    rule.primaryProfile = "humanoid";
    rule.attachRole = "Hips";
    rule.secondaryProfile = "serpent";
    rule.secondaryChain = "Body";
    rule.minimumBones = SerpentTailMinimum;
    rule.maximumBones = GUCEF_UINT32MAX;
    m_rules.push_back( rule );
    rule.secondaryProfile = "quadruped";
    rule.secondaryChain = "Tail";
    rule.minimumBones = 1;
    rule.maximumBones = SerpentTailMinimum - 1;
    m_rules.push_back( rule );
}

/*-------------------------------------------------------------------------*/

CRigNameMatcher&
CRigAutoMapper::GetNameMatcher( void )
{GUCEF_TRACE;

    return m_matcher;
}

/*-------------------------------------------------------------------------*/

CSkeletonTopologyAnalyzer&
CRigAutoMapper::GetTopologyAnalyzer( void )
{GUCEF_TRACE;

    return m_analyzer;
}

/*-------------------------------------------------------------------------*/

CRigStructureMatcher&
CRigAutoMapper::GetStructureMatcher( void )
{GUCEF_TRACE;

    return m_structure;
}

/*-------------------------------------------------------------------------*/

CRigAutoMapper::TCompositeRuleVector&
CRigAutoMapper::GetCompositeRules( void )
{GUCEF_TRACE;

    return m_rules;
}

/*-------------------------------------------------------------------------*/

bool
CRigAutoMapper::MatchProfile( const CSkeletonDefinition& skeleton                  ,
                              const CRigNameMatcher::TBoneInfoVector& bones        ,
                              const CSkeletonTopologyAnalyzer::SAnalysis& analysis ,
                              const CRigSynonymTable& synonyms                     ,
                              const CRigProfile& profile                           ,
                              const CRigNameMatcher::SOptions& options             ,
                              CRigNameMatcher::SResult& result                     ) const
{GUCEF_TRACE;

    CRigProfileRegistry::TAliasTableVector tables;
    m_profiles->ObtainAliasTablesOfProfile( profile, tables );
    CRigNameMatcher::SResult names;
    if ( !m_matcher.Match( skeleton, bones, profile, tables, synonyms, options, names ) )
        return false;
    CRigNameMatcher::SResult structure;
    if ( !m_structure.Match( analysis, profile, options, structure ) )
        return false;
    CombineEvidence( analysis, profile, names, structure, result );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigAutoMapper::Analyze( const CSkeletonDefinition& skeleton           ,
                         const CRigNameMatcher::TBoneInfoVector& bones ,
                         CSkeletonTopologyAnalyzer::SAnalysis& analysis ) const
{GUCEF_TRACE;

    m_analyzer.Analyze( skeleton, analysis );
    if ( !analysis.hasGeometry )
        return;

    // names that state a side say which way the skeleton faces
    UInt32 agree = 0;
    UInt32 disagree = 0;
    for ( size_t b=0; b<bones.size(); ++b )
    {
        if ( !NameStatesSide( bones[ b ] ) || ROLESIDE_CENTER == analysis.sides[ b ] )
            continue;
        if ( analysis.sides[ b ] == bones[ b ].name.side )
            ++agree;
        else
            ++disagree;
    }
    if ( disagree > agree )
    {
        CSkeletonTopologyAnalyzer::SSettings turned = m_analyzer.GetSettings();
        turned.forward = analysis.forward * -1.0f;
        turned.up = analysis.up;
        turned.checkAxes = false;
        CSkeletonTopologyAnalyzer( turned ).Analyze( skeleton, analysis );
        analysis.axesFromConvention = false;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RigAutoMapper: The bone names of \"" << skeleton.GetId() << "\" say it faces backwards, " <<
                   disagree << " bones name the other side than their position, " << agree << " the same side" );
    }
}

/*-------------------------------------------------------------------------*/

Float32
CRigAutoMapper::ComputeFit( const CSkeletonDefinition& skeleton           ,
                            const CRigNameMatcher::TBoneInfoVector& bones ,
                            const TPartVector& parts                      ) const
{GUCEF_TRACE;

    const UInt32 boneCount = skeleton.GetBoneCount();
    GUCEF::vector< UInt8 > use( boneCount, 0 );
    Float32 assigned = 0.0f;
    Float32 requiredConfidence = 0.0f;
    UInt32 requiredCount = 0;
    UInt32 conflicts = 0;
    for ( size_t p=0; p<parts.size(); ++p )
    {
        const CRigProfile& profile = *parts[ p ].profile;
        const CRigNameMatcher::SResult& result = parts[ p ].result;
        UseOfBones( result, use );
        for ( size_t m=0; m<result.matches.size(); ++m )
        {
            assigned += result.matches[ m ].confidence * static_cast< Float32 >( result.matches[ m ].bones.size() );
            if ( profile.GetRole( result.matches[ m ].role ).required )
            {
                requiredConfidence += result.matches[ m ].confidence;
                if ( p > 0 )
                    ++requiredCount;
            }
        }
        // of a further profile only the chain is asked for, so only it counts
        if ( 0 == p )
            requiredCount += profile.GetRequiredRoleCount();
        // the bones left over of the primary profile are the candidates of the others, so only its conflicts count
        if ( 0 == p )
            conflicts = result.conflicts;
    }

    UInt32 ignored = 0;
    UInt32 looseChains = 0;
    GUCEF::vector< UInt32 > run( boneCount, 0 );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        if ( 2 == use[ b ] )
            ++ignored;
        if ( 0 != use[ b ] || bones[ b ].name.isGeneric )
            continue;
        const Int32 parent = skeleton.GetBone( b ).parent;
        run[ b ] = 1 + ( parent >= 0 ? run[ parent ] : 0 );
        if ( LooseChainLength == run[ b ] )
            ++looseChains;
    }

    const Float32 mappable = boneCount > ignored ? static_cast< Float32 >( boneCount - ignored ) : 1.0f;
    Float32 boneShare = assigned / mappable;
    if ( boneShare > 1.0f )
        boneShare = 1.0f;
    const Float32 requiredShare = requiredCount > 0 ? requiredConfidence / static_cast< Float32 >( requiredCount ) : 0.0f;
    if ( conflicts > ConflictPenaltyLimit )
        conflicts = ConflictPenaltyLimit;
    if ( looseChains > LooseChainPenaltyLimit )
        looseChains = LooseChainPenaltyLimit;
    return ( 2.0f * boneShare + requiredShare ) / 3.0f -
           ConflictPenalty * static_cast< Float32 >( conflicts ) - LooseChainPenalty * static_cast< Float32 >( looseChains );
}

/*-------------------------------------------------------------------------*/

void
CRigAutoMapper::Fill( const CSkeletonDefinition& skeleton           ,
                      const CRigNameMatcher::TBoneInfoVector& bones ,
                      const TPartVector& parts                      ,
                      CRigMappingProposal& proposal                 ) const
{GUCEF_TRACE;

    GUCEF::vector< UInt8 > use( skeleton.GetBoneCount(), 0 );
    for ( size_t p=0; p<parts.size(); ++p )
    {
        const CRigProfile& profile = *parts[ p ].profile;
        const CRigNameMatcher::SResult& result = parts[ p ].result;
        UseOfBones( result, use );

        CRigMapping::SBinding binding;
        binding.profileId = profile.id;
        binding.attach = parts[ p ].attach;
        for ( size_t m=0; m<result.matches.size(); ++m )
        {
            const CRigNameMatcher::SRoleMatch& match = result.matches[ m ];
            const CRigRole& role = profile.GetRole( match.role );
            CRigMappingProposal::SRole entry;
            entry.profileId = profile.id;
            entry.role = role.id;
            entry.confidence = match.confidence;
            entry.reasons = match.reasons;
            for ( size_t i=0; i<match.bones.size(); ++i )
                entry.bones.push_back( skeleton.GetBone( match.bones[ i ] ).name );
            if ( ROLEKIND_CHAIN == role.kind )
                binding.chains[ role.id ] = entry.bones;
            else
                binding.roles[ role.id ] = entry.bones[ 0 ];
            if ( entry.HasReason( MAPPINGREASON_AMBIGUOUS ) )
                proposal.warnings.push_back( CORE::CString( "role \"" ) + role.id + "\": more than one bone fits, \"" + entry.bones[ 0 ] + "\" was taken" );
            if ( entry.HasReason( MAPPINGREASON_SIDE_CONFLICT ) )
                proposal.warnings.push_back( CORE::CString( "role \"" ) + role.id + "\": bone \"" + entry.bones[ 0 ] + "\" names the other side than its ancestors" );
            proposal.roles.push_back( entry );
        }
        for ( UInt32 r=0; r<profile.GetRoleCount(); ++r )
        {
            if ( profile.GetRole( r ).required && GUCEF_NULL == result.FindRole( r ) )
            {
                binding.partial = true;
                if ( 0 == p )
                    proposal.warnings.push_back( CORE::CString( "required role \"" ) + profile.GetRole( r ).id + "\" of profile \"" + profile.id + "\" has no bone" );
            }
        }
        proposal.mapping.bindings.push_back( binding );
        proposal.aliasTableIds.push_back( result.aliasTableId );
    }

    for ( UInt32 b=0; b<skeleton.GetBoneCount(); ++b )
    {
        if ( 0 == use[ b ] )
            proposal.unassignedBones.push_back( skeleton.GetBone( b ).name );
        else
        if ( 2 == use[ b ] )
            proposal.ignoredBones.push_back( skeleton.GetBone( b ).name );
    }

    // a bone called "root" above the root role carries the root motion
    const CRigProfile& primary = *parts[ 0 ].profile;
    const Int32 rootRole = primary.FindRole( primary.rootRole );
    if ( rootRole >= 0 )
    {
        const CRigNameMatcher::SRoleMatch* match = parts[ 0 ].result.FindRole( static_cast< UInt32 >( rootRole ) );
        if ( GUCEF_NULL != match )
        {
            Int32 ancestor = skeleton.GetBone( match->bones[ 0 ] ).parent;
            while ( ancestor >= 0 && !( bones[ ancestor ].name.key == "root" ) )
                ancestor = skeleton.GetBone( ancestor ).parent;
            if ( ancestor >= 0 )
                proposal.mapping.rootMotionBone = skeleton.GetBone( ancestor ).name;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigAutoMapper::ProposeFrom( const CSkeletonDefinition& skeleton                  ,
                             const CRigProfileRegistry::TProfileVector& primaries ,
                             CRigMappingProposal& proposal                        ) const
{GUCEF_TRACE;

    proposal.Clear();
    proposal.mapping.SetSkeleton( skeleton );

    const TRigSynonymTablePtr synonyms = m_profiles->GetSynonymTable();
    CRigNameMatcher::TBoneInfoVector bones;
    m_matcher.AnalyzeBones( skeleton, *synonyms, bones );
    CSkeletonTopologyAnalyzer::SAnalysis analysis;
    Analyze( skeleton, bones, analysis );

    TPartVector best;
    Float32 bestFit = 0.0f;
    for ( size_t p=0; p<primaries.size(); ++p )
    {
        TPartVector alone( 1 );
        alone[ 0 ].profile = primaries[ p ];
        const CRigNameMatcher::SOptions all;
        if ( !MatchProfile( skeleton, bones, analysis, *synonyms, *primaries[ p ], all, alone[ 0 ].result ) || alone[ 0 ].result.matches.empty() )
            continue;

        GUCEF::vector< TPartVector > candidates( 1, alone );
        for ( size_t n=0; n<m_rules.size(); ++n )
        {
            const SCompositeRule& rule = m_rules[ n ];
            TRigProfilePtr secondary;
            if ( !( rule.primaryProfile == primaries[ p ]->id ) || !m_profiles->TryGetProfile( rule.secondaryProfile, secondary ) )
                continue;
            const Int32 chain = secondary->FindRole( rule.secondaryChain );
            const Int32 attach = primaries[ p ]->FindRole( rule.attachRole );
            if ( chain < 0 || attach < 0 )
                continue;
            const CRigNameMatcher::SRoleMatch* attachMatch = alone[ 0 ].result.FindRole( static_cast< UInt32 >( attach ) );
            if ( GUCEF_NULL == attachMatch )
                continue;

            GUCEF::vector< UInt8 > use( skeleton.GetBoneCount(), 0 );
            UseOfBones( alone[ 0 ].result, use );
            CRigNameMatcher::SOptions options;
            options.excludedBones = &use;
            options.onlyRole = chain;
            options.belowBone = static_cast< Int32 >( attachMatch->bones[ 0 ] );
            SPart part;
            part.profile = secondary;
            part.attach = rule.attachRole;
            if ( !MatchProfile( skeleton, bones, analysis, *synonyms, *secondary, options, part.result ) )
                continue;
            const CRigNameMatcher::SRoleMatch* tail = part.result.FindRole( static_cast< UInt32 >( chain ) );
            if ( GUCEF_NULL == tail || tail->bones.size() < rule.minimumBones || tail->bones.size() > rule.maximumBones )
                continue;
            TPartVector composite = alone;
            composite.push_back( part );
            candidates.push_back( composite );
        }

        for ( size_t c=0; c<candidates.size(); ++c )
        {
            const Float32 fit = ComputeFit( skeleton, bones, candidates[ c ] );
            // ties keep the earlier profile and the fewer bindings
            if ( best.empty() || fit > bestFit + FitTolerance ||
                 ( fit >= bestFit - FitTolerance && candidates[ c ].size() < best.size() ) )
            {
                best = candidates[ c ];
                bestFit = fit;
            }
        }
    }

    UInt32 generic = 0;
    for ( size_t b=0; b<bones.size(); ++b )
    {
        if ( bones[ b ].name.isGeneric )
            ++generic;
    }
    if ( generic > 0 )
    {
        CORE::CString warning;
        warning += CORE::UInt32ToString( generic );
        warning += " bones have generic names, which say nothing about their roles; their roles come from the structure of the skeleton";
        proposal.warnings.push_back( warning );
    }

    if ( best.empty() )
    {
        proposal.warnings.push_back( "no profile fits any bone, by name or by structure" );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RigAutoMapper: No profile fits any bone of \"" << skeleton.GetId() << "\", by name or by structure" );
        return false;
    }

    proposal.fit = bestFit;
    Fill( skeleton, bones, best, proposal );

    // role space is relative to the reference pose of the profile: without the corrections that turn the bind pose into
    // it, a binding would take the bind pose (arms that hang) for the reference pose (a T pose)
    if ( !CReferencePoseSolver().Solve( skeleton, *m_profiles, proposal.mapping ) )
        proposal.warnings.push_back( "the reference corrections of the mapping cannot be solved" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigAutoMapper::Propose( const CSkeletonDefinition& skeleton, CRigMappingProposal& proposal ) const
{GUCEF_TRACE;

    CRigProfileRegistry::TProfileVector profiles;
    m_profiles->ObtainProfiles( profiles );
    return ProposeFrom( skeleton, profiles, proposal );
}

/*-------------------------------------------------------------------------*/

bool
CRigAutoMapper::ProposeForProfile( const CSkeletonDefinition& skeleton, const CORE::CString& profileId, CRigMappingProposal& proposal ) const
{GUCEF_TRACE;

    TRigProfilePtr profile;
    if ( !m_profiles->TryGetProfile( profileId, profile ) )
    {
        proposal.Clear();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigAutoMapper: Profile \"" << profileId << "\" is not registered" );
        return false;
    }
    const CRigProfileRegistry::TProfileVector profiles( 1, profile );
    return ProposeFrom( skeleton, profiles, proposal );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
