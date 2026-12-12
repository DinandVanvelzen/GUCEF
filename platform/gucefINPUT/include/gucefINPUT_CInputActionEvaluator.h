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
 *  The events of an update are raised at the end of Update(), in the order of the actions. Not thread safe: use one thread.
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
        bool isDelta;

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

        SActionEntry( void );
    };

    struct SContextEntry
    {
        CInputMappingContext context;
        Int32 priority;
        UInt32 sequence;
        GUCEF::vector< SPipeline > pipelines;       /**< one per mapping of the context */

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
        CString actionName;
        TInputTriggerEvent event;
        CInputValue value;
        Float64 elapsedSeconds;
        Float64 triggeredSeconds;

        SPendingEvent( void );
    };

    typedef GUCEF::map< CString, SActionEntry >     TActionMap;
    typedef GUCEF::map< CString, SControlState >    TControlMap;
    typedef GUCEF::vector< SContextEntry >          TContextVector;
    typedef GUCEF::vector< SActionEntry* >          TActionVector;
    typedef GUCEF::vector< SMappingResult >         TMappingResultVector;
    typedef GUCEF::vector< SPendingEvent >          TPendingEventVector;
    typedef GUCEF::set< CString >                   TStringSet;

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
