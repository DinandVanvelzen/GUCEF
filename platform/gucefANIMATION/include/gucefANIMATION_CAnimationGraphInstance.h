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

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#define GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHEVENTDATA_H
#include "gucefANIMATION_CAnimationGraphEventData.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHEVENTDATA_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHEVENTDATA_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONEVENTBUFFER_H
#include "gucefANIMATION_CAnimationEventBuffer.h"
#define GUCEF_ANIMATION_CANIMATIONEVENTBUFFER_H
#endif /* GUCEF_ANIMATION_CANIMATIONEVENTBUFFER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONSYNCGROUP_H
#include "gucefANIMATION_CAnimationSyncGroup.h"
#define GUCEF_ANIMATION_CANIMATIONSYNCGROUP_H
#endif /* GUCEF_ANIMATION_CANIMATIONSYNCGROUP_H ? */

#ifndef GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#include "gucefANIMATION_CIAnimationGraphNode.h"
#define GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#endif /* GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHNODEREGISTRY_H
#include "gucefANIMATION_CAnimationGraphNodeRegistry.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHNODEREGISTRY_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHNODEREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CPOSESTACK_H
#include "gucefANIMATION_CPoseStack.h"
#define GUCEF_ANIMATION_CPOSESTACK_H
#endif /* GUCEF_ANIMATION_CPOSESTACK_H ? */

#ifndef GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H
#include "gucefANIMATION_CRootMotionAccumulator.h"
#define GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H
#endif /* GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H ? */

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
class CAnimationGraphDebugState;
class CIAnimationGroundProbe;

/*-------------------------------------------------------------------------*/

/**
 *  One character's run of an animation graph: the node instances, the parameters, the pose stack, the event buffer,
 *  the root motion accumulator and the sync groups. An instance: one owner thread at a time (checked in debug
 *  builds), never shared.
 *  Instantiate() allocates everything; from then on Update(), Evaluate() and DispatchEvents() allocate nothing.
 *  - Update( dt ) runs the update pass from the root (times, weights, sync groups), collects the clip events crossed
 *    into the event buffer and the root motion into the accumulator, and clears the triggers at its end. It may run
 *    on any thread, as long as one thread at a time uses the instance.
 *  - Evaluate( pose ) runs the evaluate pass into the local pose of the skeleton.
 *  - DispatchEvents() notifies the events of the last Update(), in the order they happened, as GUCEF events on the
 *    calling thread, which must be the owner thread; observers subscribe with CTEventHandlerFunctor. The event data
 *    is one reused CAnimationGraphEventData per kind (clone it to keep it). Events not dispatched before the next
 *    Update() are dropped by it.
 *  Events: AnimationNotifyEvent (clip events), ClipEndedEvent (a once clip reached its end), and StateEnteredEvent,
 *  StateExitedEvent, TransitionStartedEvent, TransitionEndedEvent for state machine nodes.
 *  The nodes are made by the node registry of the module (CAnimationGraphNodeRegistry); a plugin that registered a
 *  kind keeps it registered while instances hold nodes of it.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationGraphInstance : public CORE::CNotifier
{
    public:

    static const CORE::CEvent AnimationNotifyEvent;
    static const CORE::CEvent StateEnteredEvent;
    static const CORE::CEvent StateExitedEvent;
    static const CORE::CEvent TransitionStartedEvent;
    static const CORE::CEvent TransitionEndedEvent;
    static const CORE::CEvent ClipEndedEvent;

    static void RegisterEvents( void );

    CAnimationGraphInstance( void );

    virtual ~CAnimationGraphInstance() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Builds the node instances of a finalised definition for a skeleton. Allocates.
     *
     *  @param mapping      the rig mapping of the skeleton, for role space clips and profile masks; may be NULL
     *  @param bindings     the cache to share clip bindings through; NULL for one of this call only
     *  @param problem      receives why it failed
     *  @return false, with the instance released, when the definition is not finalised, a clip is missing or a node
     *          cannot be instantiated
     */
    bool Instantiate( const TAnimationGraphDefinitionPtr& definition    ,
                      const TSkeletonDefinitionPtr& skeleton            ,
                      const TRigMappingPtr& mapping = TRigMappingPtr()  ,
                      CAnimationBindingCache* bindings = GUCEF_NULL      ,
                      CORE::CString* problem = GUCEF_NULL                );

    void Release( void );

    bool IsInstantiated( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    const TAnimationGraphDefinitionPtr& GetDefinition( void ) const;
    const TSkeletonDefinitionPtr& GetSkeleton( void ) const;

    CAnimationParameterBlock& GetParameters( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    const CAnimationParameterBlock& GetParameters( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The root motion mode of every clip player; EXTRACT by default. Applies at once and to later instantiations */
    void SetRootMotionMode( TRootMotionMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    TRootMotionMode GetRootMotionMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetRotationBlendMode( TRotationBlendMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    TRotationBlendMode GetRotationBlendMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The capacity of the event buffer (default CAnimationEventBuffer::DefaultCapacity); allocates */
    void SetEventBufferCapacity( UInt32 capacity );

    /** The default event trigger weight of the clip nodes that state none; takes effect at the next instantiation */
    void SetEventTriggerWeight( Float32 weight );

    /**
     *  Whether a trigger that no transition or node consumed in an update stays set for one more update; false by
     *  default: cleared at the end of the update
     */
    void SetKeepUnusedTriggers( bool keep ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool GetKeepUnusedTriggers( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Fills a snapshot of the last update: the weight and time of every node, the states and transitions of the state
     *  machines. Allocates nothing once the snapshot has room (after a first fill).
     */
    void GetDebugState( CAnimationGraphDebugState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The number of updates since instantiation */
    UInt32 GetUpdateSerial( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Every node back to its start, the parameters to their defaults, no events pending */
    void Reset( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The update pass; see the class description */
    void Update( Float32 dt ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The evaluate pass: the local pose of the skeleton.
     *
     *  @return false, with 'out' undefined, when not instantiated, the pose has another bone count than the skeleton or
     *          the pose stack overflowed
     */
    bool Evaluate( CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The default fixed step of EvaluateAt(): 1/120 s */
    static const Float32 DefaultCaptureStep;

    /**
     *  The pose at time 't' from the start with constant parameters, independent of earlier updates: resets the
     *  instance, takes the values of 'parameters' (a block of the same graph, as GetParameters() gives) and runs Update() from 0 to t in fixed steps of 'step' seconds, then Evaluate(). A graph without history
     *  dependent nodes (IsHistoryDependent()) is updated in one step. Repeated calls give identical poses. Events of
     *  the steps are dropped; the root motion total of the run stays readable. Realtime-safe once instantiated.
     *
     *  @return false as Evaluate(), or for a parameter block of another graph, the block of this instance itself (keep
     *          a copy of it) or a step that is not positive
     */
    bool EvaluateAt( Float64 t, const CAnimationParameterBlock& parameters, CPose& out, Float32 step = DefaultCaptureStep ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether a node of the instance is history dependent; known after Instantiate() */
    bool IsHistoryDependent( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The ground for modifiers in foot mode (CIAnimationGroundProbe), NULL for none (default). The probe stays owned
     *  by the caller and must outlive its use by the instance
     */
    void SetGroundProbe( const CIAnimationGroundProbe* probe ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    const CIAnimationGroundProbe* GetGroundProbe( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Notifies the events of the last Update() on the calling thread (the owner thread).
     *
     *  @return false when an observer destroyed the instance during the notification: then touch nothing of it
     */
    bool DispatchEvents( void );

    /** The events of the last Update() as records */
    const CAnimationEventBuffer& GetEventBuffer( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The events of the last Update() that DispatchEvents() has not notified */
    UInt32 GetPendingEventCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The root motion of the last Update() and the total since instantiation, Reset() or ResetTotal() on it */
    const CRootMotionAccumulator& GetRootMotion( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    SRootMotionSample GetRootMotionDelta( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The node instances by definition index; NULL for nodes the root does not reach */
    UInt32 GetNodeCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    CIAnimationGraphNode* GetNode( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    CIAnimationGraphNode* FindNode( const CORE::CString& id ) const;

    const CPoseStack& GetPoseStack( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  For node implementations                                           */
    /*---------------------------------------------------------------------*/

    /** During Instantiate(): reserves room for 'count' members in a sync group of the definition */
    bool ReserveSyncMembers( UInt32 group, UInt32 count );

    /** During Update(): a sync group of the definition, NULL for an index out of range */
    CAnimationSyncGroup* GetSyncGroup( UInt32 group ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** During Update(): a once clip of the node reached its end */
    void AddClipEnded( UInt32 nodeIndex ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** During Update(): a state machine node entered or left a state; the names come from GetStateName() of the node */
    void AddStateEntered( UInt32 nodeIndex, UInt32 state ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void AddStateExited( UInt32 nodeIndex, UInt32 state ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** During Update(): a transition of a state machine node started, or ended ('interrupted': another one started) */
    void AddTransitionStarted( UInt32 nodeIndex, UInt32 from, UInt32 to, bool interrupting ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void AddTransitionEnded( UInt32 nodeIndex, UInt32 from, UInt32 to, bool interrupted ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The events other than clip events that did not fit the pending list since instantiation */
    UInt32 GetPendingOverflowCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Debug builds: forgets the owner thread, so the next thread that mutates the instance becomes its owner. For
     *  schedulers such as CAnimationUpdateBatch that hand an instance from thread to thread while guaranteeing that one
     *  thread at a time uses it (with a happens-before between the uses). No effect in release builds.
     */
    void ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAnimationGraphInstance( const CAnimationGraphInstance& src );              /**< not implemented */
    CAnimationGraphInstance& operator=( const CAnimationGraphInstance& src );   /**< not implemented */

    void CheckOwner( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    enum EPendingKind
    {
        PENDING_CLIP_ENDED = 0          ,
        PENDING_STATE_ENTERED           ,
        PENDING_STATE_EXITED            ,
        PENDING_TRANSITION_STARTED      ,
        PENDING_TRANSITION_ENDED
    };

    /** An event that is not a clip event, at its place among the clip events */
    struct SPending
    {
        UInt32 kind;
        UInt32 node;
        UInt32 from;                    /**< states: the state; transitions: the source state */
        UInt32 to;
        bool flag;                      /**< transitions: interrupting (started) or interrupted (ended) */
        UInt32 clipEventsBefore;
    };

    void AddPending( UInt32 kind, UInt32 nodeIndex, UInt32 from, UInt32 to, bool flag ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    typedef CAnimationGraphNodeRegistry::TNodePtr TNodePtr;
    typedef GUCEF::vector< TNodePtr > TNodePtrVector;
    typedef GUCEF::vector< CIAnimationGraphNode* > TNodeVector;
    typedef GUCEF::vector< CAnimationSyncGroup > TSyncGroupVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< SPending > TPendingVector;

    TAnimationGraphDefinitionPtr m_definition;
    TSkeletonDefinitionPtr m_skeleton;
    CAnimationParameterBlock m_parameters;
    TNodePtrVector m_nodeObjects;           /**< own the nodes */
    TNodeVector m_nodes;
    CIAnimationGraphNode* m_root;
    TSyncGroupVector m_syncGroups;
    TUInt32Vector m_syncCapacities;
    CPoseStack m_poses;
    CAnimationEventBuffer m_events;
    CRootMotionAccumulator m_rootMotion;
    TPendingVector m_pending;               /**< sized once */
    UInt32 m_pendingCount;
    UInt32 m_pendingOverflow;
    bool m_eventsPending;
    CAnimationGraphEventData m_notifyData;
    CAnimationGraphEventData m_clipEndedData;
    CAnimationGraphEventData m_stateData;
    CAnimationGraphEventData m_transitionData;
    UInt32 m_updateSerial;
    bool m_keepUnusedTriggers;
    TRootMotionMode m_rootMotionMode;
    TRotationBlendMode m_rotationMode;
    UInt32 m_eventCapacity;
    Float32 m_eventTriggerWeight;
    const CIAnimationGroundProbe* m_groundProbe;
    bool m_historyDependent;
    mutable GUCEF::TThreadId m_owner;       /**< debug builds: the thread that mutates the instance */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H ? */
