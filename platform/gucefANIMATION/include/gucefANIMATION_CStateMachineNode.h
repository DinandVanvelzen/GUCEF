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

#ifndef GUCEF_ANIMATION_CSTATEMACHINENODE_H
#define GUCEF_ANIMATION_CSTATEMACHINENODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#include "gucefANIMATION_CIAnimationGraphNode.h"
#define GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#endif /* GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONSTATEMACHINEDEFINITION_H
#include "gucefANIMATION_CAnimationStateMachineDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONSTATEMACHINEDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONSTATEMACHINEDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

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
 *  Node kind "stateMachine": states that play nodes, and transitions between
 *  them on conditions, exit times and triggers. The settings are those of CAnimationStateMachineDefinition; the nodes
 *  of the states are the inputs of this node, one per state.
 *  Per update, after the transitions that run advanced, the states that blend are updated with their share of the
 *  weight, and then the candidates are tried in order: the first whose exit time is reached and whose conditions hold
 *  fires and consumes the triggers it tested. A transition restarts its destination state and blends from the pose of
 *  the state machine to it over its duration and curve (a duration of 0 cuts).
 *  Running transitions stack: a transition that interrupts another (as its interruption mode allows: transitions of
 *  the source state, of the destination state, or both, those from "any" included; never the running transition
 *  itself) blends from the blended pose of the stack, while the older ones keep blending. When a transition completes,
 *  everything below it leaves the stack. Beyond the stack capacity the oldest is frozen: its pose, blended with what
 *  is below it, is evaluated once into a pose of the node and replaces them. A transition to a state that is still in
 *  the stack freezes the whole stack first, so that every state blends once; that is also how a state restarts itself
 *  ("canTransitionToSelf").
 *  Events (through the instance, dispatched by DispatchEvents()): StateEnteredEvent when a transition to a state
 *  starts (and for the entry state at the first update), StateExitedEvent when a state leaves the stack,
 *  TransitionStartedEvent (flag: it interrupts another), TransitionEndedEvent when a transition completes or another
 *  one interrupts it (flag). Update and Evaluate allocate nothing; a freeze evaluates poses during the update through
 *  the pose stack of the instance.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CStateMachineNode : public CIAnimationGraphNode
{
    public:

    static const char* const KindName;

    CStateMachineNode( void );

    virtual ~CStateMachineNode() GUCEF_VIRTUAL_OVERRIDE;

    static bool ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                    const CAnimationParameterBlock& parameters      ,
                                    CORE::CString::StringVector& inputs             ,
                                    CORE::CString& problem                          );

    virtual bool ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& parameters      ,
                                   CORE::CString::StringVector& inputs             ,
                                   CORE::CString& problem                          ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 nodeIndex, SInstantiateContext& context ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPoseStackDepth( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** True: the pose depends on when transitions started */
    virtual bool IsHistoryDependent( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The normalised time of the current state */
    virtual Float32 GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** The seconds one pass through the content takes at the current speed, 0 when it is not known */
    virtual Float32 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the current state ended */
    virtual bool HasEnded( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPendingEventCapacity( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString* GetStateName( UInt32 state ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void FillDebugState( UInt32 nodeIndex, UInt32 updateSerial, CAnimationGraphDebugState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    const CAnimationStateMachineDefinition& GetDefinition( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The state the newest transition goes to, the only state without a transition */
    UInt32 GetCurrentState( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    const CORE::CString& GetCurrentStateName( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The transitions that blend now, the frozen ones not counted */
    UInt32 GetRunningTransitionCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The share of a state in the pose of the node after the last update, 0 for states not in the stack */
    Float32 GetStateWeight( UInt32 state ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The share of the frozen pose after the last update, 0 without one */
    Float32 GetFrozenWeight( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Statistics since instantiation: the transitions started, and how often the stack was frozen */
    UInt32 GetTransitionsStarted( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    UInt32 GetFreezeCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    /** A state in the stack; the oldest first. Every entry but the base (the first, without a frozen pose) runs a transition */
    struct SEntry
    {
        UInt32 state;
        Int32 transition;               /**< the index of the transition into the state, -1 for the base */
        UInt32 from;                    /**< the state the transition fired from */
        Float32 elapsed;
        Float32 duration;               /**< seconds of the blend: the transition's, or its share of the length of the source */
        Float32 alpha;                  /**< the eased blend towards the state */
        Float32 weight;                 /**< the share of the state in the pose */
        bool ended;                     /**< TransitionEndedEvent sent (interrupted) */
    };

    typedef GUCEF::vector< SEntry > TEntryVector;
    typedef GUCEF::vector< CIAnimationGraphNode* > TNodeVector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    void StartAtEntry( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void AdvanceTransitions( SUpdateContext& context, Float32 dt ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void ComputeWeights( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool TryTransitions( SUpdateContext& context, UInt32 source, Int32 running ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool IsExitTimeReached( UInt32 state, Float32 exitTime ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool IsExitRemainingReached( UInt32 state, Float32 seconds ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void RestartState( UInt32 state, Float32 offset ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void StartTransition( SUpdateContext& context, UInt32 transition, UInt32 source ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool IsInStack( UInt32 state ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void Freeze( SUpdateContext& context, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void RemoveOldest( SUpdateContext& context, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CAnimationStateMachineDefinition m_definition;
    TNodeVector m_states;
    TEntryVector m_entries;             /**< sized at instantiation: stack capacity + 1 */
    UInt32 m_entryCount;
    bool m_hasFrozen;
    CPose m_frozenPose;
    Float32 m_frozenWeight;
    TFloat32Vector m_stateWeights;
    TFloat32Vector m_previousTimes;     /**< per state, its normalised time before the update of this update */
    TUInt32Vector m_loops;              /**< per state, the loops it completed since it started */
    UInt32 m_nodeIndex;
    bool m_enterPending;
    UInt32 m_transitionsStarted;
    UInt32 m_freezes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSTATEMACHINENODE_H ? */
