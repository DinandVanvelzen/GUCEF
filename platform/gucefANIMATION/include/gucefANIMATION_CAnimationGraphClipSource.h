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

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHCLIPSOURCE_H
#define GUCEF_ANIMATION_CANIMATIONGRAPHCLIPSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONPLAYER_H
#include "gucefANIMATION_CAnimationPlayer.h"
#define GUCEF_ANIMATION_CANIMATIONPLAYER_H
#endif /* GUCEF_ANIMATION_CANIMATIONPLAYER_H ? */

#ifndef GUCEF_ANIMATION_CHUMANOIDFOOTIK_H
#include "gucefANIMATION_CHumanoidFootIk.h"
#define GUCEF_ANIMATION_CHUMANOIDFOOTIK_H
#endif /* GUCEF_ANIMATION_CHUMANOIDFOOTIK_H ? */

#ifndef GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#include "gucefANIMATION_CIAnimationGraphNode.h"
#define GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#endif /* GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H ? */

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
 *  A clip of a graph node on the skeleton of the instance: the player of the clip bound through the binding cache of
 *  the instance, with the playback settings of the node. An additive clip (CAnimationClipInfo::additiveKind) gives its
 *  pose as a delta against its reference, sampled once when it is bound: the clip at its reference time, or the
 *  reference clip (which the graph must hold too) at its start. Bind() allocates; the rest is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationGraphClipSource
{
    public:

    CAnimationGraphClipSource( void );

    /**
     *  Binds the clip of the graph at 'clipPath' and applies the settings.
     *
     *  @param sourceId the source id of the event records, the node index
     *  @return false, with the reason in the context, when the clip is not in the graph or cannot be bound
     */
    bool Bind( const CORE::CString& clipPath                                 ,
               const CIAnimationGraphNode::SPlaybackSettings& settings      ,
               UInt32 sourceId                                              ,
               CIAnimationGraphNode::SInstantiateContext& context           );

    CAnimationPlayer& GetPlayer( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    const CAnimationPlayer& GetPlayer( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether the pose is a delta pose */
    bool IsAdditive( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Sets the speed of the player: the constant of the settings times the rate scale of the clip times the speed parameter when there is one */
    void ApplySpeed( const CIAnimationGraphNode::SPlaybackSettings& settings, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The pose at the position of the player, a delta pose for an additive clip; with the feet on the goals of the clip for the setting "footIK" */
    bool Evaluate( CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CAnimationGraphClipSource( const CAnimationGraphClipSource& src );              /**< not implemented */
    CAnimationGraphClipSource& operator=( const CAnimationGraphClipSource& src );   /**< not implemented */

    private:

    CAnimationPlayer m_player;
    CPose m_reference;              /**< additive clips: the pose the deltas are taken against */
    bool m_additive;
    Float32 m_rateScale;            /**< the "rateScale" member of the extras of the clip (the play rate it is authored with), 1 when absent */
    mutable CHumanoidFootIk m_footIk;   /**< bound when the settings ask for foot IK and the clip has goals */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHCLIPSOURCE_H ? */
