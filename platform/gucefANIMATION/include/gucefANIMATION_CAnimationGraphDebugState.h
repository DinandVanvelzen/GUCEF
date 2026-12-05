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

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEBUGSTATE_H
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEBUGSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  A snapshot of a graph instance for tools: the weight and normalised time of every node
 *  of the last update, and per state machine node its current state, the states that blend with their weights and
 *  times and the transitions that run. The caller owns it and has CAnimationGraphInstance::GetDebugState() fill it;
 *  after the first fill (or Reserve()) refilling allocates nothing, so a tool may take one every frame. The texts are
 *  references into the graph definition and the nodes, valid while the instance keeps them.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationGraphDebugState
{
    public:

    /** A node of the instance */
    struct GUCEF_ANIMATION_PUBLIC_CPP SNodeRecord
    {
        UInt32 node;                            /**< the index of the node in the definition */
        const CORE::CString* id;
        Float32 weight;                         /**< of the last update, 0 when the node was not updated */
        Float32 normalizedTime;

        SNodeRecord( void );
    };

    /** A state of a state machine that blends in the last update */
    struct GUCEF_ANIMATION_PUBLIC_CPP SStateRecord
    {
        UInt32 stateMachineNode;
        UInt32 state;
        const CORE::CString* stateId;
        Float32 weight;                         /**< the share of the state in the pose of the state machine */
        Float32 normalizedTime;
        Int32 transitionFrom;                   /**< the state the transition into this one came from, -1 for none */
        Float32 transitionProgress;             /**< the eased blend of that transition, 1 without one */
        Float32 transitionElapsed;              /**< seconds */
        Float32 transitionDuration;             /**< seconds */
        bool interrupted;                       /**< another transition started after that one */

        SStateRecord( void );
    };

    /** A state machine node */
    struct GUCEF_ANIMATION_PUBLIC_CPP SStateMachineRecord
    {
        UInt32 node;
        UInt32 currentState;                    /**< the state the newest transition goes to */
        const CORE::CString* currentStateId;
        UInt32 firstState;                      /**< the index of its first SStateRecord */
        UInt32 stateCount;                      /**< the number of its SStateRecords, oldest first */
        UInt32 runningTransitions;
        Float32 frozenWeight;                   /**< the share of the frozen pose of dropped transitions, 0 without one */

        SStateMachineRecord( void );
    };

    CAnimationGraphDebugState( void );

    /** Empties the snapshot and keeps the room */
    void Clear( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Makes room so that a fill allocates nothing; allocates */
    void Reserve( UInt32 nodes, UInt32 stateMachines, UInt32 states );

    /** The update of the instance the snapshot shows */
    UInt32 GetUpdateSerial( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetNodeCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    const SNodeRecord& GetNode( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The record of the node with the definition index, NULL when there is none */
    const SNodeRecord* FindNode( UInt32 node ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetStateMachineCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    const SStateMachineRecord& GetStateMachine( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The record of the state machine with the node index, NULL when there is none */
    const SStateMachineRecord* FindStateMachine( UInt32 node ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetStateCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    const SStateRecord& GetState( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  For the instance and the nodes that fill it                        */
    /*---------------------------------------------------------------------*/

    void SetUpdateSerial( UInt32 updateSerial ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void AddNode( const SNodeRecord& record ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void AddStateMachine( const SStateMachineRecord& record ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void AddState( const SStateRecord& record ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< SNodeRecord > TNodeVector;
    typedef GUCEF::vector< SStateMachineRecord > TStateMachineVector;
    typedef GUCEF::vector< SStateRecord > TStateVector;

    TNodeVector m_nodes;
    TStateMachineVector m_stateMachines;
    TStateVector m_states;
    UInt32 m_updateSerial;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEBUGSTATE_H ? */
