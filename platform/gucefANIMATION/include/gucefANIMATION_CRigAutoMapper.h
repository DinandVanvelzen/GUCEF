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

#ifndef GUCEF_ANIMATION_CRIGAUTOMAPPER_H
#define GUCEF_ANIMATION_CRIGAUTOMAPPER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_CRIGNAMEMATCHER_H
#include "gucefANIMATION_CRigNameMatcher.h"
#define GUCEF_ANIMATION_CRIGNAMEMATCHER_H
#endif /* GUCEF_ANIMATION_CRIGNAMEMATCHER_H ? */

#ifndef GUCEF_ANIMATION_CRIGSTRUCTUREMATCHER_H
#include "gucefANIMATION_CRigStructureMatcher.h"
#define GUCEF_ANIMATION_CRIGSTRUCTUREMATCHER_H
#endif /* GUCEF_ANIMATION_CRIGSTRUCTUREMATCHER_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H
#include "gucefANIMATION_CSkeletonTopologyAnalyzer.h"
#define GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H
#endif /* GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#include "gucefANIMATION_CRigMappingProposal.h"
#define GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#endif /* GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CSkeletonDefinition;

/*-------------------------------------------------------------------------*/

/**
 *  Proposes a rig mapping for a skeleton. Every registered profile is tried alone and, where a composite rule applies,
 *  with a second profile for a chain on the bones left over (a humanoid with a serpent tail); the candidate that
 *  explains the skeleton best wins.
 *
 *  Evidence: the bone names and the role hints of the skeleton (CRigNameMatcher), and the structure of the skeleton:
 *  hierarchy, symmetry and bind positions (CSkeletonTopologyAnalyzer, CRigStructureMatcher). Per role the name
 *  evidence comes first; structure that agrees raises its confidence, a bone on the other side of the body than its
 *  role lowers it (SIDE_CONFLICT), and roles without name evidence take the structural bone when it is still free.
 *  Generic names ("Bone_012") are mapped by structure alone. When most bones that name a side lie on the other side,
 *  the skeleton faces backwards and its forward axis is turned around before the structural stage.
 *
 *  The mapping of a proposal carries the reference corrections of CReferencePoseSolver, so that it binds as it is: the
 *  rest pose of the skeleton (arms that hang, for one) need not be the reference pose of the profile.
 *
 *  The fit of a candidate weighs the share of the bones that got a role twice against the share of the required roles
 *  that got a bone, both counted by confidence, less a little for names that conflict and for long chains left over.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigAutoMapper
{
    public:

    class SCompositeRule
    {
        public:

        CORE::CString primaryProfile;
        CORE::CString secondaryProfile;
        CORE::CString secondaryChain;   /**< the chain role of the secondary profile */
        CORE::CString attachRole;       /**< the role of the primary profile the chain hangs below */
        UInt32 minimumBones;            /**< the rule applies to chains in this range of bone counts */
        UInt32 maximumBones;

        SCompositeRule( void ) : primaryProfile(), secondaryProfile(), secondaryChain(), attachRole(), minimumBones( 1 ), maximumBones( GUCEF_UINT32MAX ) {}
    };
    typedef GUCEF::vector< SCompositeRule > TCompositeRuleVector;

    /** The chain length from which a tail on a humanoid is taken as the body of a serpent */
    static const UInt32 SerpentTailMinimum = 6;

    /** Uses the registry of the module */
    CRigAutoMapper( void );

    /** The registry must outlive the mapper */
    explicit CRigAutoMapper( const CRigProfileRegistry& profiles );

    CRigNameMatcher& GetNameMatcher( void );

    CSkeletonTopologyAnalyzer& GetTopologyAnalyzer( void );

    CRigStructureMatcher& GetStructureMatcher( void );

    /** Starts with: a humanoid with a short tail (the quadruped's "Tail") or a long one (the serpent's "Body") below the hips */
    TCompositeRuleVector& GetCompositeRules( void );

    /** False, with an empty proposal and a warning, when no profile fits any bone */
    bool Propose( const CSkeletonDefinition& skeleton, CRigMappingProposal& proposal ) const;

    /** As Propose() with one primary profile, composites of its rules included */
    bool ProposeForProfile( const CSkeletonDefinition& skeleton, const CORE::CString& profileId, CRigMappingProposal& proposal ) const;

    private:

    class SPart
    {
        public:

        TRigProfilePtr profile;
        CRigNameMatcher::SResult result;
        CORE::CString attach;

        SPart( void ) : profile(), result(), attach() {}
    };
    typedef GUCEF::vector< SPart > TPartVector;

    void AddDefaultRules( void );

    bool ProposeFrom( const CSkeletonDefinition& skeleton                   ,
                      const CRigProfileRegistry::TProfileVector& primaries  ,
                      CRigMappingProposal& proposal                         ) const;

    bool MatchProfile( const CSkeletonDefinition& skeleton                    ,
                       const CRigNameMatcher::TBoneInfoVector& bones           ,
                       const CSkeletonTopologyAnalyzer::SAnalysis& analysis    ,
                       const CRigSynonymTable& synonyms                       ,
                       const CRigProfile& profile                             ,
                       const CRigNameMatcher::SOptions& options               ,
                       CRigNameMatcher::SResult& result                       ) const;

    void Analyze( const CSkeletonDefinition& skeleton                 ,
                  const CRigNameMatcher::TBoneInfoVector& bones        ,
                  CSkeletonTopologyAnalyzer::SAnalysis& analysis       ) const;

    Float32 ComputeFit( const CSkeletonDefinition& skeleton           ,
                        const CRigNameMatcher::TBoneInfoVector& bones ,
                        const TPartVector& parts                      ) const;

    void Fill( const CSkeletonDefinition& skeleton           ,
               const CRigNameMatcher::TBoneInfoVector& bones ,
               const TPartVector& parts                      ,
               CRigMappingProposal& proposal                 ) const;

    private:

    const CRigProfileRegistry* m_profiles;
    CRigNameMatcher m_matcher;
    CSkeletonTopologyAnalyzer m_analyzer;
    CRigStructureMatcher m_structure;
    TCompositeRuleVector m_rules;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGAUTOMAPPER_H ? */
