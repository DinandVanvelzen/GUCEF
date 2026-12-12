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

#ifndef GUCEF_ANIMATION_CCLIPBINDING_H
#define GUCEF_ANIMATION_CCLIPBINDING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETBINDING_H
#include "gucefANIMATION_CRetargetBinding.h"
#define GUCEF_ANIMATION_CRETARGETBINDING_H
#endif /* GUCEF_ANIMATION_CRETARGETBINDING_H ? */

#ifndef GUCEF_ANIMATION_CCHAINRESAMPLER_H
#include "gucefANIMATION_CChainResampler.h"
#define GUCEF_ANIMATION_CCHAINRESAMPLER_H
#endif /* GUCEF_ANIMATION_CCHAINRESAMPLER_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef GUCEF_ANIMATION_CTRANSLATIONRETARGET_H
#include "gucefANIMATION_CTranslationRetarget.h"
#define GUCEF_ANIMATION_CTRANSLATIONRETARGET_H
#endif /* GUCEF_ANIMATION_CTRANSLATIONRETARGET_H ? */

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

/**
 *  A clip bound to a skeleton: the target of every track resolved once, and for role space clips the retarget binding
 *  that turns the sampled role pose into the skeleton's local pose. Immutable after Bind(), shared through
 *  TClipBindingPtr by every instance that plays the same clip on the same skeleton with the same mapping.
 *
 *  Skeleton space clips: tracks target bones by name; bones without a track keep their bind local transforms.
 *  Role space clips: tracks target the slots of the retarget binding (CRetargetBinding). A chain role binds sample for
 *  sample when the clip has as many samples as the skeleton has chain bones; with another count the samples are
 *  sampled into entries past the slots of the role pose and a CChainResampler maps them onto the bones of the chain by
 *  the arc fractions of both. A clip without chain information for a role is taken to
 *  have its samples at equal spacing. Tracks whose target the skeleton or profile lacks are left out.
 *
 *  What changes per instance (sampling cursors, work poses) lives in an SState that the player owns; PrepareState()
 *  sizes it (allocates) and Sample() is realtime-safe from then on.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CClipBinding
{
    public:

    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** The per instance part of sampling */
    struct GUCEF_ANIMATION_PUBLIC_CPP SState
    {
        TUInt32Vector cursors;      /**< one per track */
        CPose roleLocals;           /**< role space clips: the sampled role pose, slots then the chain samples to resample */
        CPose roleModel;            /**< role space clips: work pose */
        CPose boneModel;            /**< role space clips: work pose */
        SState( void );
    };

    /** A chain role whose sample count in the clip differs from its bone count on the skeleton */
    struct GUCEF_ANIMATION_PUBLIC_CPP SChainResample
    {
        CChainResampler resampler;  /**< clip samples to chain bones */
        UInt32 sourceFirst;         /**< the entry of the first clip sample in the sampled role pose, past the slots */
        UInt32 targetFirst;         /**< the first slot of the role */
        SChainResample( void );
    };

    typedef GUCEF::vector< SChainResample > TChainResampleVector;

    CClipBinding( void );
    ~CClipBinding();

    /**
     *  Binds a clip. Allocates; not for the hot path.
     *
     *  @param retarget required for role space clips: of the clip's profile and of this skeleton; ignored otherwise
     *  @return false, with this binding cleared, when a pointer is NULL or the retarget binding does not fit
     */
    bool Bind( const TAnimationClipPtr& clip                ,
               const TSkeletonDefinitionPtr& skeleton       ,
               const TRetargetBindingPtr& retarget          = TRetargetBindingPtr() );

    /**
     *  Binds a clip that is played on another skeleton than the one it was authored for. Skeleton space clips get the
     *  translation retarget modes of 'sourceSkeleton' applied to their translations (and, for the relative mode, their
     *  rotations) when the bones of the two skeletons differ in reference pose, see CTranslationRetarget. Role space
     *  clips are bound as with the other overload; 'sourceSkeleton' may be NULL, which binds as the other overload.
     *
     *  @param sourceSkeleton   the skeleton the clip was authored for
     */
    bool Bind( const TAnimationClipPtr& clip                ,
               const TSkeletonDefinitionPtr& skeleton       ,
               const TRetargetBindingPtr& retarget          ,
               const TSkeletonDefinitionPtr& sourceSkeleton );

    void Clear( void );

    bool IsBound( void ) const;

    bool IsRetargeted( void ) const;

    const TAnimationClipPtr& GetClip( void ) const;

    const TSkeletonDefinitionPtr& GetSkeleton( void ) const;

    const TRetargetBindingPtr& GetRetargetBinding( void ) const;

    /** The skeleton the clip was authored for when it was bound with one, else NULL */
    const TSkeletonDefinitionPtr& GetSourceSkeleton( void ) const;

    /** The translation retarget modes applied while sampling; empty when none applies */
    const CTranslationRetarget& GetTranslationRetarget( void ) const;

    /** The tracks of the clip that found their target */
    UInt32 GetBoundTrackCount( void ) const;

    /** Per track entry of the clip its bone (skeleton space) or slot (role space), -1 for none */
    const TInt32Vector& GetTrackTargets( void ) const;

    /** The chain roles that are resampled */
    const TChainResampleVector& GetChainResamples( void ) const;

    /** The size of the sampled role pose: the slots of the retarget binding plus the chain samples to resample */
    UInt32 GetSampledSlotCount( void ) const;

    /** The pose under the tracks: the bind pose (skeleton space) or the rest pose of the retarget binding */
    const CPose& GetDefaultPose( void ) const;

    /** Sizes the state for this binding and zeroes its cursors; allocates */
    void PrepareState( SState& state ) const;

    /**
     *  The local pose of the skeleton at a clip-local time. The bones the clip drives are flagged.
     *
     *  @param scalarValues receives the scalar tracks at the index of their entry when given (GetTrackCount() of the clip)
     *  @return false, writing nothing, when the binding is not bound or the state or pose do not fit
     */
    bool Sample( Float32 time                                       ,
                 SState& state                                      ,
                 CPose& pose                                        ,
                 Float32* scalarValues = GUCEF_NULL                 ,
                 TRotationBlendMode mode = ROTATIONBLENDMODE_NLERP  ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The target of every track entry of a clip: a bone of 'skeleton' for skeleton space clips, a slot of 'retarget'
     *  for role space clips (which then needs it). -1 for scalar tracks and targets that are not found.
     *
     *  @param chains           role space clips: receives the chain roles to resample, whose samples target entries
     *                          from GetSlotCount() of 'retarget' on; NULL to leave chains of another count unbound
     *  @param sampledSlotCount receives the size of the sampled role pose, may be NULL
     *  @return the number of tracks that found a target
     */
    static UInt32 ResolveTargets( const CAnimationClip& clip                        ,
                                  const CSkeletonDefinition& skeleton               ,
                                  const CRetargetBinding* retarget                  ,
                                  TInt32Vector& targets                             ,
                                  TChainResampleVector* chains = GUCEF_NULL         ,
                                  UInt32* sampledSlotCount = GUCEF_NULL             );

    /** Resamples the chain samples of a sampled role pose into the slots of their roles */
    static void ResampleChains( const TChainResampleVector& chains, CPose& roleLocals ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CClipBinding( const CClipBinding& src );                /**< not implemented: bindings are shared, not copied */
    CClipBinding& operator=( const CClipBinding& src );     /**< not implemented */

    private:

    TAnimationClipPtr m_clip;
    TSkeletonDefinitionPtr m_skeleton;
    TRetargetBindingPtr m_retarget;
    TInt32Vector m_targets;
    TChainResampleVector m_chains;
    UInt32 m_sampledSlots;
    CPose m_defaultPose;
    UInt32 m_boundTracks;
    TSkeletonDefinitionPtr m_sourceSkeleton;
    CTranslationRetarget m_translationRetarget;
    bool m_bound;
};

/*-------------------------------------------------------------------------*/

/** A shared, immutable clip binding */
typedef CORE::CTSharedPtr< const CClipBinding, MT::CMutex > TClipBindingPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CCLIPBINDING_H ? */
