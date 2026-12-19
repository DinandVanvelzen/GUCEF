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

#ifndef GUCEF_ANIMATION_CCLIPNODE_H
#define GUCEF_ANIMATION_CCLIPNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHCLIPSOURCE_H
#include "gucefANIMATION_CAnimationGraphClipSource.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHCLIPSOURCE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHCLIPSOURCE_H ? */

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
 *  Node kind "clip": plays one clip.
 *  Settings: "clip" (the path, required), "loop" (once, loop, ping-pong, clamp-forever; the clip's own loop flag when
 *  absent), "speed" (constant, default 1) and "speedParam" (a parameter that multiplies it), "restartOn" (a trigger
 *  that restarts the clip), "eventWeight" (the weight from which its events fire), "sync" (a sync group shared with
 *  other nodes: the clip then follows the leader of that group instead of playing on its own), "footIK" (true: the
 *  feet of a humanoid role space clip are put on the foot goals the clip carries, see CHumanoidFootIk; a clip without
 *  goals plays as it is).
 *  A once clip that reaches its end tells the instance once (ClipEndedEvent); a restart arms that again.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CClipNode : public CIAnimationGraphNode
{
    public:

    static const char* const KindName;

    /** The input names (none) and the validation of the settings */
    static bool ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                    const CAnimationParameterBlock& parameters      ,
                                    CORE::CString::StringVector& inputs             ,
                                    CORE::CString& problem                          );

    static void CollectClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths );

    CClipNode( void );

    virtual ~CClipNode() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& parameters      ,
                                   CORE::CString::StringVector& inputs             ,
                                   CORE::CString& problem                          ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 nodeIndex, SInstantiateContext& context ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPoseStackDepth( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** The seconds one pass through the content takes at the current speed, 0 when it is not known */
    virtual Float32 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasEnded( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetRootMotionMode( TRootMotionMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    CAnimationPlayer& GetPlayer( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    virtual void ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAnimationGraphClipSource m_source;
    SPlaybackSettings m_settings;
    UInt32 m_restartTrigger;        /**< parameter index, CAnimationParameterBlock::InvalidIndex for none */
    Int32 m_syncGroup;              /**< of the instance, -1 for none */
    UInt32 m_nodeIndex;
    bool m_endReported;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CCLIPNODE_H ? */
