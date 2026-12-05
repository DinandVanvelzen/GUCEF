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

#ifndef GUCEF_ANIMATION_CRIGNAMEMATCHER_H
#define GUCEF_ANIMATION_CRIGNAMEMATCHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_CBONENAMENORMALIZER_H
#include "gucefANIMATION_CBoneNameNormalizer.h"
#define GUCEF_ANIMATION_CBONENAMENORMALIZER_H
#endif /* GUCEF_ANIMATION_CBONENAMENORMALIZER_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#ifndef GUCEF_ANIMATION_CRIGALIASTABLE_H
#include "gucefANIMATION_CRigAliasTable.h"
#define GUCEF_ANIMATION_CRIGALIASTABLE_H
#endif /* GUCEF_ANIMATION_CRIGALIASTABLE_H ? */

#ifndef GUCEF_ANIMATION_CRIGSYNONYMTABLE_H
#include "gucefANIMATION_CRigSynonymTable.h"
#define GUCEF_ANIMATION_CRIGSYNONYMTABLE_H
#endif /* GUCEF_ANIMATION_CRIGSYNONYMTABLE_H ? */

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
 *  The name stage of the auto mapper: gives roles of one profile to bones of a skeleton by their names.
 *
 *  Evidence in the order of its strength:
 *    - the role hint of the skeleton (importer supplied), confidence 1
 *    - an alias of the dominant family, the alias table that fits the most roles of this skeleton; its ignore patterns
 *      and derived aliases apply
 *    - the role id itself, then an alias of another family, confidence 1
 *    - for chain roles, the longest parent to child run of bones that carry a name of the chain
 *    - words that mean the same as the role id (synonym table), also counted through numbered series, confidence 0.8
 *    - a name that holds the words of the role and at most two more, confidence 0.5
 *  A bone has at most one role and a role at most one bone, a chain role a list. A bone without a side in its name
 *  has the side of the nearest ancestor that names one. Generic names ("Bone_012") are left to the structural stages.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigNameMatcher
{
    public:

    typedef CORE::CString::StringVector TStringVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< UInt8 > TFlagVector;
    typedef GUCEF::vector< TRigAliasTablePtr > TAliasTableVector;

    static const Float32 AliasConfidence;       /**< 1.0 */
    static const Float32 SynonymConfidence;     /**< 0.8 */
    static const Float32 PartialConfidence;     /**< 0.5 */

    struct SBoneInfo
    {
        CBoneNameNormalizer::SBoneName name;
        TRoleSide effectiveSide;        /**< the side of the name, else the inherited one */
        TBoneSideSource sideSource;     /**< BONESIDESOURCE_INHERITED for an inherited side */
        TStringVector meaning;          /**< the canonical words of the synonym table */

        SBoneInfo( void ) : name(), effectiveSide( ROLESIDE_CENTER ), sideSource( BONESIDESOURCE_NONE ), meaning() {}
    };
    typedef GUCEF::vector< SBoneInfo > TBoneInfoVector;

    struct SRoleMatch
    {
        UInt32 role;                    /**< index in the profile */
        TUInt32Vector bones;            /**< one, for a chain role the bones in order */
        Float32 confidence;             /**< in [0, 1] */
        UInt32 reasons;                 /**< a bit (1 << TMappingConfidenceReason) per reason */

        SRoleMatch( void ) : role( 0 ), bones(), confidence( 0.0f ), reasons( 0 ) {}
    };
    typedef GUCEF::vector< SRoleMatch > TRoleMatchVector;

    struct SOptions
    {
        const TFlagVector* excludedBones;   /**< per bone non zero when it may not be used, may be NULL */
        Int32 onlyRole;                     /**< only this role of the profile, -1 for all */
        Int32 belowBone;                    /**< only descendants of this bone, -1 for all */

        SOptions( void ) : excludedBones( GUCEF_NULL ), onlyRole( -1 ), belowBone( -1 ) {}
    };

    struct SResult
    {
        CORE::CString aliasTableId;     /**< the dominant family, empty when none fits */
        TRoleMatchVector matches;       /**< in the order of the roles of the profile */
        TUInt32Vector ignoredBones;     /**< bones the dominant family says take no role */
        UInt32 conflicts;               /**< bones with an exact name of a role that another bone got */

        SResult( void ) : aliasTableId(), matches(), ignoredBones(), conflicts( 0 ) {}

        /** NULL when the role has no bone */
        const SRoleMatch* FindRole( UInt32 role ) const;
    };

    CRigNameMatcher( void );

    CBoneNameNormalizer& GetNormalizer( void );

    const CBoneNameNormalizer& GetNormalizer( void ) const;

    /** The normalised names, sides and meanings of the bones of a skeleton */
    void AnalyzeBones( const CSkeletonDefinition& skeleton, const CRigSynonymTable& synonyms, TBoneInfoVector& bones ) const;

    /**
     *  @param bones    what AnalyzeBones() gave for this skeleton and synonym table
     *  @param tables   the alias tables of the profile, the preferred one first
     *  @return         false when the arguments do not fit together
     */
    bool Match( const CSkeletonDefinition& skeleton     ,
                const TBoneInfoVector& bones            ,
                const CRigProfile& profile              ,
                const TAliasTableVector& tables         ,
                const CRigSynonymTable& synonyms        ,
                const SOptions& options                 ,
                SResult& result                         ) const;

    private:

    CBoneNameNormalizer m_normalizer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGNAMEMATCHER_H ? */
