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

#ifndef GUCEF_ANIMATION_CRIGTEMPLATECATALOGUE_H
#define GUCEF_ANIMATION_CRIGTEMPLATECATALOGUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONSIMILARITY_H
#include "gucefANIMATION_CSkeletonSimilarity.h"
#define GUCEF_ANIMATION_CSKELETONSIMILARITY_H
#endif /* GUCEF_ANIMATION_CSKELETONSIMILARITY_H ? */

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

class CAnimationClip;
class CRigAutoMapper;
class CRigMappingProposal;

/*-------------------------------------------------------------------------*/

/**
 *  Groups the skeletons of the models of licensed packs into rig templates and lists the clips of every template as
 *  clip candidates:
 *
 *  - identical and structurally equal skeletons (CSkeletonSimilarity) form one template; the first member of a
 *    template is the one the others are compared with;
 *  - templates whose representatives are similar are linked as neighbours with their score;
 *  - the representative of a template is the member with the most clips, ties broken by the larger bone count, then
 *    by the order of adding;
 *  - with an auto mapper, the profile the mapper proposes for the representative and the fit of that proposal are
 *    recorded; a template that no profile fits (fit below the setting, default 0.5) is marked as a seed for a new
 *    custom profile;
 *  - the clips of all members become candidates: clips with the same content hash (the curves resampled, see
 *    ComputeClipHash()) are one candidate that lists every source and licence. A clip without a hash is a candidate
 *    of its own. A candidate proposes a tag path from its name through the tag vocabulary of the template's profile.
 *
 *  Candidates are never accepted here; accepting them is up to the caller. Build() may be called again after more
 *  members or clips were added. Not for the hot path.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigTemplateCatalogue
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef CORE::CString::StringVector TStringVector;

    /** A clip of a member as the caller describes it; DescribeClip() fills the measured fields from a clip */
    struct GUCEF_ANIMATION_PUBLIC_CPP SClip
    {
        CORE::CString name;
        CORE::CString source;           /**< the pack and resource (take) it came from */
        CORE::CString licence;          /**< the licence id */
        Float32 duration;               /**< seconds */
        bool loop;                      /**< the first and the last pose agree */
        CORE::CString rootMotion;       /**< a summary: "none", "xz", "xz+yaw", "full" */
        UInt64 contentHash;             /**< of the resampled curves, 0 when unknown */

        SClip( void );
    };
    typedef GUCEF::vector< SClip > TClipVector;

    struct GUCEF_ANIMATION_PUBLIC_CPP SMember
    {
        CORE::CString pack;
        CORE::CString resource;
        CSkeletonDefinition skeleton;
        CSkeletonSignature signature;
        TClipVector clips;
        Int32 templateIndex;            /**< after Build(), -1 before */

        SMember( void );
    };
    typedef GUCEF::vector< SMember > TMemberVector;

    struct GUCEF_ANIMATION_PUBLIC_CPP SCandidate
    {
        CORE::CString name;
        UInt64 contentHash;
        Float32 duration;
        bool loop;
        CORE::CString rootMotion;
        CORE::CString proposedTag;      /**< a tag path such as "humanoid/locomotion/run", empty when none fits */
        TStringVector sources;          /**< every pack and resource that ships the clip */
        TStringVector licences;         /**< the licence of each source, in the order of the sources */
        TUInt32Vector members;          /**< the member of each source */

        SCandidate( void );
    };
    typedef GUCEF::vector< SCandidate > TCandidateVector;

    struct GUCEF_ANIMATION_PUBLIC_CPP SNeighbour
    {
        UInt32 templateIndex;
        Float32 score;

        SNeighbour( void ) : templateIndex( 0 ), score( 0.0f ) {}
    };
    typedef GUCEF::vector< SNeighbour > TNeighbourVector;

    struct GUCEF_ANIMATION_PUBLIC_CPP STemplate
    {
        TUInt32Vector members;          /**< in the order of adding */
        UInt32 representative;          /**< a member index */
        CORE::CString profileId;        /**< the proposal of the auto mapper for the representative, empty without one */
        Float32 profileFit;
        bool customProfileSeed;         /**< no profile fits: offer a new custom profile seeded from the representative */
        TCandidateVector candidates;
        TNeighbourVector neighbours;    /**< similar templates, best first */

        STemplate( void );
    };
    typedef GUCEF::vector< STemplate > TTemplateVector;

    CRigTemplateCatalogue( void );

    explicit CRigTemplateCatalogue( const CSkeletonSimilarity::SSettings& settings );

    void Clear( void );

    CSkeletonSimilarity& GetSimilarity( void );

    /** The fit below which no profile fits a template, default 0.5 */
    void SetCustomProfileFit( Float32 fit );

    Float32 GetCustomProfileFit( void ) const;

    /**
     *  Adds a model and its skeleton; its index. 'roles', a mapping proposal of the skeleton, makes the roles the
     *  comparison terms of the signature (may be NULL).
     */
    UInt32 AddMember( const CORE::CString& pack                ,
                      const CORE::CString& resource            ,
                      const CSkeletonDefinition& skeleton      ,
                      const CRigMappingProposal* roles = GUCEF_NULL );

    /** False for a member index out of range */
    bool AddClip( UInt32 member, const SClip& clip );

    /**
     *  Groups the members into templates, links neighbours and lists the candidates.
     *
     *  @param mapper   proposes the profile of each representative, may be NULL
     */
    void Build( const CRigAutoMapper* mapper = GUCEF_NULL );

    UInt32 GetMemberCount( void ) const;

    const SMember& GetMember( UInt32 index ) const;

    UInt32 GetTemplateCount( void ) const;

    const STemplate& GetTemplate( UInt32 index ) const;

    /**
     *  A content hash of a clip: every track sampled at 'sampleRate' over the duration, the values rounded to 1e-4,
     *  hashed (FNV-1a, 64 bit) together with the track targets and channels. The same in every build and on every
     *  platform; 0 only for a clip without tracks.
     */
    static UInt64 ComputeClipHash( const CAnimationClip& clip, Float32 sampleRate = 30.0f );

    /**
     *  Fills the measured fields of 'description' from a clip: name (when empty), duration, content hash, loop (every
     *  track within 'loopTolerance' between its first and last sample, rotations in radians), and the root motion
     *  summary.
     */
    static void DescribeClip( const CAnimationClip& clip, SClip& description, Float32 loopTolerance = 0.01f );

    private:

    CSkeletonSimilarity m_similarity;
    Float32 m_customProfileFit;
    TMemberVector m_members;
    TTemplateVector m_templates;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGTEMPLATECATALOGUE_H ? */
