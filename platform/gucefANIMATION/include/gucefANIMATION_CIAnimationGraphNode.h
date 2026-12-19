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

#ifndef GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#define GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHNODEDEFINITION_H
#include "gucefANIMATION_CAnimationGraphNodeDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHNODEDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHNODEDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#include "gucefANIMATION_CAnimationParameterBlock.h"
#define GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#endif /* GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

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

class CAnimationBindingCache;
class CAnimationEventBuffer;
class CAnimationGraphDebugState;
class CAnimationGraphDefinition;
class CAnimationGraphInstance;
class CPose;
class CPoseStack;
class CRootMotionAccumulator;

/*-------------------------------------------------------------------------*/

/**
 *  The runtime of one node of an animation graph instance. Instantiate()
 *  prepares the node for one skeleton and allocates everything it will use; it runs after the nodes it takes input
 *  from, which it finds through the instance. Per update the instance runs two passes from the root:
 *  - Update(), top down: the node advances its own time, computes the weights of its inputs from its own weight and
 *    the parameters, and updates the inputs whose weight is above 0 (inputs of weight 0 are skipped and keep their
 *    time);
 *  - Evaluate(), bottom up: the node writes its pose, evaluating its inputs into scratch poses of the pose stack.
 *  Both are realtime-safe once instantiated. A node declares how many scratch poses its subtree needs beyond the pose
 *  it writes (GetPoseStackDepth()); the instance sizes its pose stack from the root.
 *  Parents update their inputs through UpdateNode(), which records the weight for the debug state
 *  (CAnimationGraphDebugState) and calls Update().
 *  Node kinds are made by the abstract factory of CAnimationGraphNodeRegistry, keyed by the kind name; plugins register
 *  kinds of their own. ValidateSettings() is called on an instance made for the purpose when a graph definition is
 *  finalised: it must work on a node that was not instantiated.
 *  The static helpers read settings that several kinds share; they belong to loading and allocate.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CIAnimationGraphNode
{
    public:

    /** What Instantiate() gets */
    struct GUCEF_ANIMATION_PUBLIC_CPP SInstantiateContext
    {
        CAnimationGraphInstance* instance;
        const CAnimationGraphDefinition* graph;
        TSkeletonDefinitionPtr skeleton;
        TRigMappingPtr mapping;                 /**< may be NULL: then role space clips and profile masks fail */
        CAnimationBindingCache* bindings;
        TRootMotionMode rootMotionMode;
        Float32 eventTriggerWeight;             /**< the default of the nodes that state none */
        CORE::CString problem;                  /**< receives why Instantiate() failed */

        SInstantiateContext( void );
    };

    /** What Update() gets */
    struct GUCEF_ANIMATION_PUBLIC_CPP SUpdateContext
    {
        Float32 dt;
        CAnimationParameterBlock* parameters;
        CAnimationEventBuffer* events;
        CRootMotionAccumulator* rootMotion;
        CAnimationGraphInstance* instance;
        CPoseStack* poses;                      /**< the pose stack of the instance, free during the update pass */
        TRotationBlendMode rotationMode;        /**< for poses a node evaluates during the update pass */
        UInt32 updateSerial;                    /**< counts the updates of the instance */

        SUpdateContext( void );
    };

    /** What Evaluate() gets */
    struct GUCEF_ANIMATION_PUBLIC_CPP SEvaluateContext
    {
        CPoseStack* poses;
        TRotationBlendMode rotationMode;

        SEvaluateContext( void );
    };

    /** The playback settings of the kinds that play clips */
    struct GUCEF_ANIMATION_PUBLIC_CPP SPlaybackSettings
    {
        TAnimationLoopMode loopMode;
        bool hasLoopMode;                                   /**< else the clip's own loop flag decides */
        Float32 speed;                                      /**< "speed", a constant or the factor of "speedParam" */
        CAnimationParameterBlock::SReference speedParameter; /**< "speedParam" */
        Float32 eventWeight;                                /**< "eventWeight", below 0 when not given */
        CORE::CString syncGroup;                            /**< "sync", empty for none */
        bool footIk;                                        /**< "footIK": put the feet on the foot goals of a humanoid clip, see CHumanoidFootIk */

        SPlaybackSettings( void );
    };

    CIAnimationGraphNode( void );

    virtual ~CIAnimationGraphNode();

    /**
     *  Checks the settings of a node of this kind and lists the names of the nodes it takes input from, in the order of
     *  its inputs; the problem names the member ("samples[1]: ..."). Called on a node made for the check. Allocates.
     */
    virtual bool ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& parameters      ,
                                   CORE::CString::StringVector& inputs             ,
                                   CORE::CString& problem                          ) const = 0;

    /** Adds the paths of the clips a node of this kind with these settings plays: none by default */
    virtual void GetClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths ) const;

    /** Prepares the node; false, with the reason in the context, when it cannot. Allocates */
    virtual bool Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 nodeIndex, SInstantiateContext& context ) = 0;

    /** Back to the start: times, crossfades and transitions, of this node and of its inputs */
    virtual void Reset( void ) = 0;

    virtual void Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT = 0;

    /** Records the weight of the update for the debug state and runs Update(); parents update their inputs with it */
    void UpdateNode( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The weight of the last UpdateNode() when it was of the update 'updateSerial', else 0 */
    Float32 GetUpdateWeight( UInt32 updateSerial ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Writes the pose of the node; false when a pose does not fit or the pose stack overflowed */
    virtual bool Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT = 0;

    /** The scratch poses the subtree of the node needs at most at once, beyond the pose it writes */
    virtual UInt32 GetPoseStackDepth( void ) const = 0;

    /** The play position as a share of the length, for nodes that play: 0 by default */
    virtual Float32 GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The seconds one pass through the content takes at the current speed, 0 when it is not known (0 by default) */
    virtual Float32 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Moves the content to a share of its length without playing (the start of a transition that has an offset). Nodes
     *  that do not play (procedural, state machine) keep their time. Default: no effect
     */
    virtual void SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Whether the pose of the node depends on the history of updates and not only on the time since Reset() with
     *  constant parameters (state machines, crossfades, stateful modifiers); its inputs are asked separately. False
     *  by default. CAnimationGraphInstance::EvaluateAt() steps through time when a node is history dependent
     */
    virtual bool IsHistoryDependent( void ) const;

    /**
     *  Debug builds: forgets the owner thread of the players and other owner-checked objects of the node, for
     *  CAnimationGraphInstance::ReleaseOwnerThread(). Nothing by default.
     */
    virtual void ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether a node that plays once reached its end: false by default */
    virtual bool HasEnded( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Applies the root motion mode of the instance to the players of the node: nothing by default */
    virtual void SetRootMotionMode( TRootMotionMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The most events other than clip events (state and transition events) the node adds in one update: 0 by default */
    virtual UInt32 GetPendingEventCapacity( void ) const;

    /** The id of a state of the node, for the nodes that have states: NULL by default */
    virtual const CORE::CString* GetStateName( UInt32 state ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Adds the records of the node beyond its weight and time (states, transitions) to a debug state: none by default */
    virtual void FillDebugState( UInt32 nodeIndex, UInt32 updateSerial, CAnimationGraphDebugState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  Helpers for the reading of settings                                */
    /*---------------------------------------------------------------------*/

    /**
     *  Resolves the member 'member' of the node, a parameter name, to a reference to a number: a float, an int, a bool,
     *  or a vector component. An absent or empty member gives an invalid reference and true unless 'required'.
     */
    static bool ReadNumberParameter( const CAnimationGraphNodeDefinition& definition ,
                                     const char* member                              ,
                                     const CAnimationParameterBlock& parameters      ,
                                     bool required                                   ,
                                     CAnimationParameterBlock::SReference& reference ,
                                     CORE::CString& problem                          );

    /** Reads "loop", "speed", "speedParam", "eventWeight", "sync" and "footIK" */
    static bool ReadPlaybackSettings( const CAnimationGraphNodeDefinition& definition ,
                                      const CAnimationParameterBlock& parameters      ,
                                      SPlaybackSettings& settings                     ,
                                      CORE::CString& problem                          );

    /** Reads a member that names one node */
    static bool ReadInputName( const CAnimationGraphNodeDefinition& definition ,
                               const char* member                              ,
                               CORE::CString::StringVector& inputs             ,
                               CORE::CString& problem                          );

    /** Reads a member that is an array of node names; 'minimum' and 'maximum' bound the count (0 for no maximum) */
    static bool ReadInputNames( const CAnimationGraphNodeDefinition& definition ,
                                const char* member                              ,
                                UInt32 minimum                                  ,
                                UInt32 maximum                                  ,
                                CORE::CString::StringVector& inputs             ,
                                CORE::CString& problem                          );

    private:

    CIAnimationGraphNode( const CIAnimationGraphNode& src );                /**< not implemented */
    CIAnimationGraphNode& operator=( const CIAnimationGraphNode& src );     /**< not implemented */

    private:

    Float32 m_updateWeight;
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

#endif /* GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H ? */
