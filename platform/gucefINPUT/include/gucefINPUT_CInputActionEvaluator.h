/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#define GUCEF_INPUT_CINPUTACTIONEVALUATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_INPUT_CINPUTBINDINGSET_H
#include "gucefINPUT_CInputBindingSet.h"
#define GUCEF_INPUT_CINPUTBINDINGSET_H
#endif /* GUCEF_INPUT_CINPUTBINDINGSET_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONEVENTDATA_H
#include "gucefINPUT_CInputActionEventData.h"
#define GUCEF_INPUT_CINPUTACTIONEVENTDATA_H
#endif /* GUCEF_INPUT_CINPUTACTIONEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CIINPUTACTIONSTATEPROVIDER_H
#include "gucefINPUT_CIInputActionStateProvider.h"
#define GUCEF_INPUT_CIINPUTACTIONSTATEPROVIDER_H
#endif /* GUCEF_INPUT_CIINPUTACTIONSTATEPROVIDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns the values of controls into the values and events of actions.
 *
 *  Controls are fed with SetControlValue() (the state of a control) and AddControlDelta() (a change of a delta
 *  control such as the mouse movement), by hand or by a CInputControllerBridge. Every Update() runs, per action:
 *    the value of the control of each mapping of the contexts that are on, from the highest priority to the lowest
 *    -> the modifiers of the mapping -> the triggers of the mapping
 *    -> the values of the mappings of the action combine (accumulation behavior) and take the shape of the value type
 *    -> the modifiers of the action -> the triggers of the action
 *    -> the state of the action: none, ongoing or triggered -> the events of the change of state.
 *
 *  Delta controls start every update at zero: what was added since the previous update is what the update sees.
 *  A control that goes from zero to a value and back to zero between two updates keeps its value for one update, so a
 *  short press is not lost; GetControlValue() reports the value as it was set.
 *
 *  Contexts are evaluated in order of priority, the context added first first among equals. An action that consumes
 *  its input keeps the controls it uses (while they have a value that is not zero, or always for an action that reserves all
 *  mappings) from the mappings of the contexts after its context.
 *
 *  The state of an action follows the triggers:
 *    no triggers at all: triggered while the value is not zero
 *    triggers of the mappings only: the best state of the mappings, a mapping without triggers is triggered while its value is not zero
 *    triggers of the action only: the state the triggers give for the combined value
 *    both: both have to trigger, ongoing while neither is none
 *  Of a list of triggers all implicit triggers have to trigger and at least one explicit trigger, a trigger of the
 *  blocker kind that triggers blocks the list. A list with only blockers acts as a list with no triggers.
 *
 *  While text entry is active (SetTextEntryActive) the mappings of keyboard controls see zero, except mappings with a
 *  chord action trigger and the mappings of contexts marked with SetContextActiveDuringTextEntry.
 *
 *  The events of an update are raised at the end of Update(), in the order of the actions. An action removed by an
 *  observer of these events is removed after the last event of the update; Update() called from an observer is ignored.
 *  Once the actions, contexts and controls are known an update allocates no memory. Not thread safe: use one thread.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputActionEvaluator : public CORE::CObservingNotifier ,
                                                     public CIInputActionStateProvider
{
    public:

    static const CORE::CEvent ActionTriggeredEvent;     /**< eventdata = CInputActionEventData */
    static const CORE::CEvent ActionStartedEvent;
    static const CORE::CEvent ActionOngoingEvent;
    static const CORE::CEvent ActionCompletedEvent;
    static const CORE::CEvent ActionCanceledEvent;

    static void RegisterEvents( void );

    public:

    CInputActionEvaluator( void );

    virtual ~CInputActionEvaluator();

    /** Removes all actions, contexts and control values */
    void Clear( void );

    /** Adds the action, an action of the same name is replaced and starts over */
    void AddAction( const CInputActionDefinition& action );

    bool RemoveAction( const CString& name );

    bool HasAction( const CString& name ) const;

    /** The definition of the action, NULL for actions that do not exist */
    const CInputActionDefinition* GetActionDefinition( const CString& name ) const;

    /** The mapping of the control to the action in the contexts that are on, the highest priority first; NULL when there is none */
    const CInputMapping* FindMapping( const CString& actionName, const CInputControlPath& control ) const;

    /** Adds the actions of the set, and when asked also all its contexts at their own priority */
    void AddBindingSet( const CInputBindingSet& set, const bool addContexts = false );

    /** Switches the context on at the priority of the context, a context of the same name is replaced */
    void AddContext( const CInputMappingContext& context );

    /** Switches the context on at the given priority, a context of the same name is replaced */
    void AddContext( const CInputMappingContext& context, const Int32 priority );

    /** Switches the context off, the triggers of its mappings forget their progress */
    bool RemoveContext( const CString& name );

    bool HasContext( const CString& name ) const;

    UInt32 GetContextCount( void ) const;

    /** Sets the state of a control, a component path sets that part of its control */
    void SetControlValue( const CInputControlPath& path, const CInputValue& value );

    /** Adds to the value a control has since the previous update: for delta controls such as the mouse movement */
    void AddControlDelta( const CInputControlPath& path, const CInputValue& value );

    /** The value of the control as it is now, zero for controls that were never set */
    CInputValue GetControlValue( const CInputControlPath& path ) const;

    /** Evaluates all actions for a step of the given length and raises the events of the changes */
    void Update( const Float64 deltaSeconds );

    /** While text entry is active the mappings of keyboard controls see zero, see the class description */
    void SetTextEntryActive( const bool isActive );

    bool IsTextEntryActive( void ) const;

    /** Whether the keyboard mappings of the context stay active during text entry, false */
    void SetContextActiveDuringTextEntry( const CString& contextName, const bool isActive );

    /** While paused only the actions that trigger when paused see their controls, the others see zero */
    void SetPaused( const bool isPaused );

    bool IsPaused( void ) const;

    /** The field of view in degrees that the field of view scaling modifier uses, 90 */
    void SetFieldOfView( const Float32 degrees );

    Float32 GetFieldOfView( void ) const;

    /** The value of the action in the last update, zero for actions that do not exist */
    CInputValue GetActionValue( const CString& name ) const;

    TInputTriggerState GetActionState( const CString& name ) const;

    /** The last event the action had in the last update, none when it had none */
    TInputTriggerEvent GetActionEvent( const CString& name ) const;

    Float64 GetActionElapsedSeconds( const CString& name ) const;

    Float64 GetActionTriggeredSeconds( const CString& name ) const;

    /** Whether the action is triggered, in the update that is being evaluated for actions evaluated before */
    virtual bool IsActionTriggered( const CString& actionName ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasActionStarted( const CString& actionName ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    struct SPipeline
    {
        GUCEF::vector< CInputModifierDefinition::SState > modifierStates;
        GUCEF::vector< CInputTriggerDefinition::SState > triggerStates;
    };

    struct SControlState
    {
        CInputValue value;
        CInputValue releasedValue;  /**< the value set after a press within one update, taken at the end of the update */
        bool isDelta;
        bool isPressLatched;        /**< went from zero to a value since the last update */
        bool hasPendingRelease;

        SControlState( void );
    };

    struct SActionEntry
    {
        CInputActionDefinition definition;
        SPipeline pipeline;
        TInputTriggerState state;
        TInputTriggerEvent lastEvent;
        CInputValue value;
        Float64 elapsedSeconds;
        Float64 triggeredSeconds;
        bool hasStartedInUpdate;
        const CString* key;         /**< the key of the entry in the action map, the name the events carry */

        SActionEntry( void );
    };

    struct SContextEntry
    {
        CInputMappingContext context;
        Int32 priority;
        UInt32 sequence;
        GUCEF::vector< SPipeline > pipelines;       /**< one per mapping of the context */
        bool isActiveDuringTextEntry;

        SContextEntry( void );
    };

    struct SMappingResult
    {
        SActionEntry* action;
        const CInputMapping* mapping;
        SPipeline* pipeline;
        CInputValue value;

        SMappingResult( void );
    };

    struct SPendingEvent
    {
        const CORE::CEvent* eventId;
        const CString* actionName;  /**< the key of the action in the action map */
        TInputTriggerEvent event;
        CInputValue value;
        Float64 elapsedSeconds;
        Float64 triggeredSeconds;
        Float32 holdProgress;

        SPendingEvent( void );
    };

    typedef GUCEF::map< CString, SActionEntry >     TActionMap;
    typedef GUCEF::map< CString, SControlState >    TControlMap;
    typedef GUCEF::vector< SContextEntry >          TContextVector;
    typedef GUCEF::vector< SActionEntry* >          TActionVector;
    typedef GUCEF::vector< SMappingResult >         TMappingResultVector;
    typedef GUCEF::vector< SPendingEvent >          TPendingEventVector;
    typedef GUCEF::set< CString >                   TStringSet;
    typedef GUCEF::vector< const CString* >         TStringPtrVector;
    typedef GUCEF::vector< SControlState* >         TControlStatePtrVector;
    typedef GUCEF::vector< CString >                TStringVector;

    private:

    CInputActionEvaluator( const CInputActionEvaluator& src );              /**< not implemented */
    CInputActionEvaluator& operator=( const CInputActionEvaluator& src );   /**< not implemented */

    const SActionEntry* FindAction( const CString& name ) const;

    void SortContexts( void );

    void ResetPipeline( SPipeline& pipeline, const CInputActionDefinition::TModifierVector& modifiers, const CInputActionDefinition::TTriggerVector& triggers ) const;

    void UpdateEvaluationOrder( void );

    void VisitForOrder( SActionEntry* action, TStringSet& visited, TActionVector& order );

    void CollectDependencies( const CInputActionDefinition::TTriggerVector& triggers, GUCEF::vector< CString >& dependencies ) const;

    CInputValue ApplyModifiers( const CInputActionDefinition::TModifierVector& modifiers, SPipeline& pipeline, const CInputValue& value, const Float64 deltaSeconds ) const;

    TInputTriggerState EvaluateTriggers( const CInputActionDefinition::TTriggerVector& triggers, SPipeline& pipeline, const CInputValue& value, const Float64 deltaSeconds ) const;

    void CollectMappingResults( const Float64 deltaSeconds, TMappingResultVector& results );

    void EvaluateAction( SActionEntry& action, const TMappingResultVector& results, const Float64 deltaSeconds, TPendingEventVector& events );

    static CInputValue Accumulate( const CInputValue& current, const CInputValue& addition, const TInputAccumulationBehavior behavior );

    static Float32 GetHoldProgress( const CInputActionDefinition::TTriggerVector& triggers, const SPipeline& pipeline );

    /** The value as the caller set it, or with asEvaluated the value the next update sees (a press within the update kept) */
    CInputValue GetControlValue( const CInputControlPath& path, const bool asEvaluated ) const;

    bool IsSuspendedByTextEntry( const SContextEntry& context, const CInputMapping& mapping, const SActionEntry& action ) const;

    private:

    TActionMap m_actions;
    TContextVector m_contexts;
    TControlMap m_controls;
    TActionVector m_evaluationOrder;
    TStringSet m_reportedUnknownActions;
    UInt32 m_nextContextSequence;
    Float32 m_fieldOfView;
    bool m_isPaused;
    bool m_isOrderDirty;
    bool m_isTextEntryActive;
    bool m_isRaisingEvents;
    bool m_isClearDeferred;
    TStringSet m_contextsActiveDuringTextEntry;
    TStringVector m_deferredRemovals;
    TMappingResultVector m_results;             /**< reused by every update */
    TPendingEventVector m_events;               /**< reused by every update */
    TStringPtrVector m_consumed;                /**< reused by every update */
    TStringPtrVector m_consumedByContext;       /**< reused by every update */
    TControlStatePtrVector m_latchedControls;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTACTIONEVALUATOR_H ? */
