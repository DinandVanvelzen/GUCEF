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

#ifndef GUCEF_ANIMATION_CANIMATIONSTATEMACHINEDEFINITION_H
#define GUCEF_ANIMATION_CANIMATIONSTATEMACHINEDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_EASINGFUNCTIONS_H
#include "gucefMATH_EasingFunctions.h"
#define GUCEF_MATH_EASINGFUNCTIONS_H
#endif /* GUCEF_MATH_EASINGFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCONDITIONSET_H
#include "gucefANIMATION_CAnimationConditionSet.h"
#define GUCEF_ANIMATION_CANIMATIONCONDITIONSET_H
#endif /* GUCEF_ANIMATION_CANIMATIONCONDITIONSET_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHNODEDEFINITION_H
#include "gucefANIMATION_CAnimationGraphNodeDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHNODEDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHNODEDEFINITION_H ? */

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
 *  The states and transitions of a state machine node, read from the settings of the
 *  node:
 *  - "states": an array of { "id": state id, "node": the node the state plays }, at least one; ids are unique and
 *    every state has a node of its own;
 *  - "entry": the state to start in, the first state by default;
 *  - "transitions": an array of { "from": a state id or "any", "to": a state id, "when": conditions (the form of
 *    CAnimationConditionSet), "exitTime": the normalised time of the source after which the transition may fire,
 *    "exitRemaining": the seconds before the end of the source (of a loop for content that loops) from which the
 *    transition may fire, "durationFraction": the duration as a share of the length of the source when the transition
 *    fires (replaces "duration"), "offset": the normalised time the destination starts at (default 0),
 *    "duration": seconds (default 0, a cut), "curve": an easing ("Linear" by default), "interruption": "none"
 *    (default), "source", "destination" or "both", "priority": an int, lower first (default the place in the file),
 *    "canTransitionToSelf": whether a transition from "any" may restart the current state (default false) }; a
 *    transition needs "when", "exitTime", "exitRemaining" or a combination: with an exit time and an exit remaining
 *    both must hold. An "exitTime" below 1 fires at that share of every loop of the source, 1 at the end of a loop,
 *    above 1 once, when the time of the source counted over its loops since the state was entered reaches it (1.5:
 *    halfway through the second loop);
 *  - "stackCapacity": the most transitions that blend at once (default 4, at least 1); beyond it the oldest is
 *    frozen into one pose and dropped.
 *  States the entry state cannot reach are allowed (a warning is logged by the node). The candidates of a state are
 *  its own transitions and those from "any", ordered by priority and then by their place in the file: that order
 *  decides, deterministically, which of several transitions that hold fires. Reading allocates; the rest is
 *  realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationStateMachineDefinition
{
    public:

    /** The "from" of a transition from any state */
    static const Int32 AnyState = -1;

    /** The default of "stackCapacity" */
    static const UInt32 DefaultStackCapacity = 4;

    struct GUCEF_ANIMATION_PUBLIC_CPP SState
    {
        CORE::CString id;
        CORE::CString node;             /**< the name of the node in the graph */

        SState( void );
    };

    struct GUCEF_ANIMATION_PUBLIC_CPP STransition
    {
        Int32 from;                                 /**< a state index or AnyState */
        UInt32 to;
        CAnimationConditionSet conditions;          /**< empty when "when" is not given */
        bool hasExitTime;
        Float32 exitTime;
        bool hasExitRemaining;
        Float32 exitRemaining;                      /**< seconds */
        Float32 duration;
        bool hasDurationFraction;
        Float32 durationFraction;
        Float32 offset;                             /**< the normalised start time of the destination */
        MATH::TEasingFunction curve;
        TAnimationTransitionInterruption interruption;
        Int32 priority;
        bool canTransitionToSelf;

        STransition( void );
    };

    typedef GUCEF::vector< SState > TStateVector;
    typedef GUCEF::vector< STransition > TTransitionVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    CAnimationStateMachineDefinition( void );

    void Clear( void );

    /**
     *  Reads the settings of a state machine node, resolving parameter names with 'parameters'. False, with the reason
     *  naming the member ("transitions[2]: when[0][0]: ..."), leaves the definition cleared.
     */
    bool Read( const CAnimationGraphNodeDefinition& node, const CAnimationParameterBlock& parameters, CORE::CString& problem );

    UInt32 GetStateCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    const SState& GetState( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The index of the state with the id, -1 when there is none */
    Int32 FindState( const CORE::CString& id ) const;

    UInt32 GetEntryState( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetTransitionCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    const STransition& GetTransition( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The candidate transitions of a state in the order they are tried: 'count' indices from 'first' on */
    void GetCandidates( UInt32 state, const UInt32*& first, UInt32& count ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetStackCapacity( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether the entry state reaches the state through transitions (transitions from "any" reach every state they name) */
    bool IsReachable( UInt32 state ) const;

    private:

    TStateVector m_states;
    TTransitionVector m_transitions;
    TUInt32Vector m_candidates;             /**< per state, its candidates in order */
    TUInt32Vector m_candidateStarts;        /**< per state, the first candidate; one more entry for the end */
    TUInt32Vector m_reachable;              /**< per state, 1 when the entry state reaches it */
    UInt32 m_entry;
    UInt32 m_stackCapacity;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONSTATEMACHINEDEFINITION_H ? */
