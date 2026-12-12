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

#ifndef GUCEF_ANIMATION_CTRACKSAMPLER_H
#include "gucefANIMATION_CTrackSampler.h"
#define GUCEF_ANIMATION_CTRACKSAMPLER_H
#endif /* GUCEF_ANIMATION_CTRACKSAMPLER_H ? */

#include "gucefANIMATION_CClipBinding.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CClipBinding::SState::SState( void )
    : cursors()
    , roleLocals()
    , roleModel()
    , boneModel()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CClipBinding::SChainResample::SChainResample( void )
    : resampler()
    , sourceFirst( 0 )
    , targetFirst( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CClipBinding::CClipBinding( void )
    : m_clip()
    , m_skeleton()
    , m_retarget()
    , m_targets()
    , m_chains()
    , m_sampledSlots( 0 )
    , m_defaultPose()
    , m_boundTracks( 0 )
    , m_sourceSkeleton()
    , m_translationRetarget()
    , m_bound( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CClipBinding::~CClipBinding()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CClipBinding::Clear( void )
{GUCEF_TRACE;

    m_clip = TAnimationClipPtr();
    m_skeleton = TSkeletonDefinitionPtr();
    m_retarget = TRetargetBindingPtr();
    m_targets.clear();
    m_chains.clear();
    m_sampledSlots = 0;
    m_defaultPose.Reserve( 0 );
    m_boundTracks = 0;
    m_sourceSkeleton = TSkeletonDefinitionPtr();
    m_translationRetarget.Clear();
    m_bound = false;
}

/*-------------------------------------------------------------------------*/

UInt32
CClipBinding::ResolveTargets( const CAnimationClip& clip              ,
                              const CSkeletonDefinition& skeleton     ,
                              const CRetargetBinding* retarget        ,
                              TInt32Vector& targets                   ,
                              TChainResampleVector* chains            ,
                              UInt32* sampledSlotCount                )
{GUCEF_TRACE;

    const bool roleSpace = ANIMATIONCLIPSPACE_ROLE == clip.GetInfo().space;
    const UInt32 count = clip.GetTrackCount();
    targets.assign( count, -1 );
    if ( GUCEF_NULL != chains )
        chains->clear();
    UInt32 sampledSlots = GUCEF_NULL != retarget ? retarget->GetSlotCount() : 0;

    // the sample count of every chain role of the clip: from its chain information, else from its tracks
    typedef GUCEF::map< CORE::CString, UInt32 > TCountMap;
    typedef GUCEF::map< CORE::CString, Int32 > TIndexMap;
    TCountMap samplesOfRole;
    TIndexMap planOfRole;
    if ( roleSpace )
    {
        for ( UInt32 i=0; i<count; ++i )
        {
            const CAnimationClip::STrackEntry& entry = clip.GetTrackEntry( i );
            if ( entry.chainSample >= 0 )
            {
                UInt32& samples = samplesOfRole[ entry.target ];
                if ( static_cast< UInt32 >( entry.chainSample ) + 1 > samples )
                    samples = static_cast< UInt32 >( entry.chainSample ) + 1;
            }
        }
        for ( UInt32 c=0; c<clip.GetChainCount(); ++c )
            samplesOfRole[ clip.GetChain( c ).role ] = static_cast< UInt32 >( clip.GetChain( c ).arcFractions.size() );
    }

    UInt32 bound = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        const CAnimationClip::STrackEntry& entry = clip.GetTrackEntry( i );
        if ( ANIMATIONTRACKCHANNEL_SCALAR == entry.channel )
            continue;
        Int32 target = -1;
        if ( !roleSpace )
        {
            target = skeleton.FindBone( entry.target );
        }
        else
        if ( GUCEF_NULL != retarget )
        {
            const Int32 first = retarget->FindSlot( entry.target );
            if ( first >= 0 )
            {
                if ( entry.chainSample < 0 )
                {
                    target = first;
                }
                else
                {
                    const UInt32 samples = samplesOfRole[ entry.target ];
                    const UInt32 slots = retarget->GetSlotCountOfRole( entry.target );
                    const UInt32 sample = static_cast< UInt32 >( entry.chainSample );
                    if ( samples == slots )
                    {
                        // sample for sample
                        if ( sample < slots )
                            target = first + entry.chainSample;
                    }
                    else
                    if ( GUCEF_NULL != chains && sample < samples && ANIMATIONTRACKCHANNEL_ROTATION == entry.channel )
                    {
                        TIndexMap::iterator plan = planOfRole.find( entry.target );
                        if ( plan == planOfRole.end() )
                        {
                            // the arc fractions of both chains
                            GUCEF::vector< Float32 > source( samples, 0.0f );
                            GUCEF::vector< Float32 > bones( slots, 0.0f );
                            bool known = false;
                            for ( UInt32 c=0; c<clip.GetChainCount() && !known; ++c )
                            {
                                const CAnimationClip::SChain& chain = clip.GetChain( c );
                                if ( chain.role == entry.target )
                                {
                                    source = chain.arcFractions;
                                    known = true;
                                }
                            }
                            for ( UInt32 k=1; !known && k<samples; ++k )
                                source[ k ] = static_cast< Float32 >( k ) / static_cast< Float32 >( samples - 1 );
                            for ( UInt32 j=0; j<slots; ++j )
                                bones[ j ] = retarget->GetArcFractionOfSlot( static_cast< UInt32 >( first ) + j );

                            SChainResample made;
                            made.sourceFirst = sampledSlots;
                            made.targetFirst = static_cast< UInt32 >( first );
                            Int32 index = -1;
                            if ( made.resampler.Build( &source[ 0 ], samples, &bones[ 0 ], slots ) )
                            {
                                index = static_cast< Int32 >( chains->size() );
                                chains->push_back( made );
                                sampledSlots += samples;
                            }
                            else
                            {
                                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ClipBinding: The chain samples of role \"" << entry.target << "\" of clip \"" <<
                                    clip.GetInfo().name << "\" have invalid arc fractions; the chain is not driven" );
                            }
                            plan = planOfRole.insert( TIndexMap::value_type( entry.target, index ) ).first;
                        }
                        if ( (*plan).second >= 0 )
                            target = static_cast< Int32 >( (*chains)[ (*plan).second ].sourceFirst + sample );
                    }
                }
            }
        }
        targets[ i ] = target;
        if ( target >= 0 )
            ++bound;
    }
    if ( GUCEF_NULL != sampledSlotCount )
        *sampledSlotCount = sampledSlots;
    return bound;
}

/*-------------------------------------------------------------------------*/

void
CClipBinding::ResampleChains( const TChainResampleVector& chains, CPose& roleLocals ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    MATH::TFloat32Quaternion* rotations = roleLocals.GetRotations();
    UInt8* flags = roleLocals.GetFlagArray();
    const UInt32 size = roleLocals.GetBoneCount();
    for ( size_t c=0; c<chains.size(); ++c )
    {
        const SChainResample& chain = chains[ c ];
        if ( chain.sourceFirst + chain.resampler.GetSourceCount() > size || chain.targetFirst + chain.resampler.GetTargetCount() > size )
            continue;
        chain.resampler.Resample( rotations + chain.sourceFirst, rotations + chain.targetFirst );
        chain.resampler.ResampleFlags( flags + chain.sourceFirst, flags + chain.targetFirst, static_cast< UInt8 >( CPose::POSEFLAG_WRITTEN ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CClipBinding::Bind( const TAnimationClipPtr& clip          ,
                    const TSkeletonDefinitionPtr& skeleton ,
                    const TRetargetBindingPtr& retarget    )
{GUCEF_TRACE;

    return Bind( clip, skeleton, retarget, TSkeletonDefinitionPtr() );
}

/*-------------------------------------------------------------------------*/

bool
CClipBinding::Bind( const TAnimationClipPtr& clip               ,
                    const TSkeletonDefinitionPtr& skeleton      ,
                    const TRetargetBindingPtr& retarget         ,
                    const TSkeletonDefinitionPtr& sourceSkeleton )
{GUCEF_TRACE;

    Clear();
    if ( clip.IsNULL() || skeleton.IsNULL() )
        return false;

    const CAnimationClipInfo& info = clip->GetInfo();
    if ( ANIMATIONCLIPSPACE_ROLE == info.space )
    {
        if ( retarget.IsNULL() || !retarget->IsValid() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ClipBinding: Role space clip \"" << info.name << "\" needs a retarget binding" );
            return false;
        }
        if ( retarget->GetProfileId() != info.profileId || retarget->GetSkeletonHash() != skeleton->GetContentHash() ||
             retarget->GetBoneCount() != skeleton->GetBoneCount() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ClipBinding: The retarget binding of profile \"" << retarget->GetProfileId() <<
                "\" does not fit clip \"" << info.name << "\" (profile \"" << info.profileId << "\") on \"" << skeleton->GetId() << "\"" );
            return false;
        }
        m_retarget = retarget;
        retarget->GetRestPose( m_defaultPose );
    }
    else
    {
        if ( 0 != info.skeletonHash && info.skeletonHash != skeleton->GetContentHash() )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ClipBinding: Clip \"" << info.name << "\" was made for another skeleton than \"" << skeleton->GetId() << "\"; its tracks bind by bone name" );
        skeleton->GetBindPose( m_defaultPose );
    }

    m_boundTracks = ResolveTargets( *clip, *skeleton, m_retarget.GetPointerAlways(), m_targets, &m_chains, &m_sampledSlots );
    if ( m_boundTracks < clip->GetTrackCount() )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "ClipBinding: " << ( clip->GetTrackCount() - m_boundTracks ) << " of the " << clip->GetTrackCount() <<
            " tracks of clip \"" << info.name << "\" have no target on \"" << skeleton->GetId() << "\"" );
    }
    m_clip = clip;
    m_skeleton = skeleton;
    if ( ANIMATIONCLIPSPACE_ROLE != info.space && !sourceSkeleton.IsNULL() )
    {
        m_sourceSkeleton = sourceSkeleton;
        m_translationRetarget.Build( *clip, *sourceSkeleton, *skeleton );
    }
    m_bound = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClipBinding::IsBound( void ) const
{GUCEF_TRACE;

    return m_bound;
}

/*-------------------------------------------------------------------------*/

bool
CClipBinding::IsRetargeted( void ) const
{GUCEF_TRACE;

    return !m_retarget.IsNULL();
}

/*-------------------------------------------------------------------------*/

const TAnimationClipPtr&
CClipBinding::GetClip( void ) const
{GUCEF_TRACE;

    return m_clip;
}

/*-------------------------------------------------------------------------*/

const TSkeletonDefinitionPtr&
CClipBinding::GetSkeleton( void ) const
{GUCEF_TRACE;

    return m_skeleton;
}

/*-------------------------------------------------------------------------*/

const TRetargetBindingPtr&
CClipBinding::GetRetargetBinding( void ) const
{GUCEF_TRACE;

    return m_retarget;
}

/*-------------------------------------------------------------------------*/

const TSkeletonDefinitionPtr&
CClipBinding::GetSourceSkeleton( void ) const
{GUCEF_TRACE;

    return m_sourceSkeleton;
}

/*-------------------------------------------------------------------------*/

const CTranslationRetarget&
CClipBinding::GetTranslationRetarget( void ) const
{GUCEF_TRACE;

    return m_translationRetarget;
}

/*-------------------------------------------------------------------------*/

UInt32
CClipBinding::GetBoundTrackCount( void ) const
{GUCEF_TRACE;

    return m_boundTracks;
}

/*-------------------------------------------------------------------------*/

const CClipBinding::TInt32Vector&
CClipBinding::GetTrackTargets( void ) const
{GUCEF_TRACE;

    return m_targets;
}

/*-------------------------------------------------------------------------*/

const CClipBinding::TChainResampleVector&
CClipBinding::GetChainResamples( void ) const
{GUCEF_TRACE;

    return m_chains;
}

/*-------------------------------------------------------------------------*/

UInt32
CClipBinding::GetSampledSlotCount( void ) const
{GUCEF_TRACE;

    return m_sampledSlots;
}

/*-------------------------------------------------------------------------*/

const CPose&
CClipBinding::GetDefaultPose( void ) const
{GUCEF_TRACE;

    return m_defaultPose;
}

/*-------------------------------------------------------------------------*/

void
CClipBinding::PrepareState( SState& state ) const
{GUCEF_TRACE;

    state.cursors.assign( m_targets.size(), 0 );
    if ( m_retarget.IsNULL() )
        return;
    if ( state.roleLocals.GetBoneCount() != m_sampledSlots )
        state.roleLocals.Reserve( m_sampledSlots );
    m_retarget->PrepareWorkPoses( state.roleModel, state.boneModel );
}

/*-------------------------------------------------------------------------*/

bool
CClipBinding::Sample( Float32 time                  ,
                      SState& state                 ,
                      CPose& pose                   ,
                      Float32* scalarValues         ,
                      TRotationBlendMode mode       ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const bool fits = m_bound && state.cursors.size() == m_targets.size() && pose.GetBoneCount() == m_defaultPose.GetBoneCount();
    GUCEF_ANIMATION_ASSERT( fits );
    if ( !fits )
        return false;

    const Int32* targets = m_targets.empty() ? GUCEF_NULL : &m_targets[ 0 ];
    UInt32* cursors = state.cursors.empty() ? GUCEF_NULL : &state.cursors[ 0 ];
    const CAnimationClip& clip = *m_clip;
    const CRetargetBinding* retarget = m_retarget.GetPointerAlways();
    if ( GUCEF_NULL == retarget )
    {
        pose.CopyFrom( m_defaultPose );
        CTrackSampler::SampleClip( clip, time, targets, cursors, pose, scalarValues, mode );
        if ( !m_translationRetarget.IsEmpty() )
            m_translationRetarget.Apply( pose );
        return true;
    }

    if ( state.roleLocals.GetBoneCount() != m_sampledSlots )
        return false;
    state.roleLocals.SetIdentity();
    CTrackSampler::SampleClip( clip, time, targets, cursors, state.roleLocals, scalarValues, mode );
    if ( !m_chains.empty() )
        ResampleChains( m_chains, state.roleLocals );
    return retarget->Apply( state.roleLocals, state.roleModel, state.boneModel, pose );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
