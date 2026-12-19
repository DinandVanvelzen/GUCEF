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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>
#include <algorithm>

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#include "gucefINPUT_CInputActionEvaluator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CInputActionEvaluator::ActionTriggeredEvent = "GUCEF::INPUT::CInputActionEvaluator::ActionTriggeredEvent";
const CORE::CEvent CInputActionEvaluator::ActionStartedEvent = "GUCEF::INPUT::CInputActionEvaluator::ActionStartedEvent";
const CORE::CEvent CInputActionEvaluator::ActionOngoingEvent = "GUCEF::INPUT::CInputActionEvaluator::ActionOngoingEvent";
const CORE::CEvent CInputActionEvaluator::ActionCompletedEvent = "GUCEF::INPUT::CInputActionEvaluator::ActionCompletedEvent";
const CORE::CEvent CInputActionEvaluator::ActionCanceledEvent = "GUCEF::INPUT::CInputActionEvaluator::ActionCanceledEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The part of a control value that a component addresses */
CInputValue
ExtractComponent( const CInputValue& control, const TInputControlComponent component )
{GUCEF_TRACE;

    switch ( component )
    {
        case INPUTCONTROLCOMPONENT_X: return CInputValue( control.GetX() );
        case INPUTCONTROLCOMPONENT_Y: return CInputValue( control.GetY() );
        case INPUTCONTROLCOMPONENT_Z: return CInputValue( control.GetZ() );
        case INPUTCONTROLCOMPONENT_UP: return CInputValue( control.GetY() > 0.0f ? control.GetY() : 0.0f );
        case INPUTCONTROLCOMPONENT_DOWN: return CInputValue( control.GetY() < 0.0f ? -control.GetY() : 0.0f );
        case INPUTCONTROLCOMPONENT_LEFT: return CInputValue( control.GetX() < 0.0f ? -control.GetX() : 0.0f );
        case INPUTCONTROLCOMPONENT_RIGHT: return CInputValue( control.GetX() > 0.0f ? control.GetX() : 0.0f );
        default: return control;
    }
}

/*-------------------------------------------------------------------------*/

/** Sets the part of a control value that a component addresses, up/down and left/right share an axis, the last one set wins */
void
StoreComponent( CInputValue& control, const TInputControlComponent component, const Float32 value )
{GUCEF_TRACE;

    switch ( component )
    {
        case INPUTCONTROLCOMPONENT_X: control.SetComponent( 0, value ); break;
        case INPUTCONTROLCOMPONENT_Y: control.SetComponent( 1, value ); break;
        case INPUTCONTROLCOMPONENT_Z: control.SetComponent( 2, value ); break;
        case INPUTCONTROLCOMPONENT_UP:
        {
            if ( value > 0.0f )
                control.SetComponent( 1, value );
            else
            if ( control.GetY() > 0.0f )
                control.SetComponent( 1, 0.0f );
            break;
        }
        case INPUTCONTROLCOMPONENT_DOWN:
        {
            if ( value > 0.0f )
                control.SetComponent( 1, -value );
            else
            if ( control.GetY() < 0.0f )
                control.SetComponent( 1, 0.0f );
            break;
        }
        case INPUTCONTROLCOMPONENT_RIGHT:
        {
            if ( value > 0.0f )
                control.SetComponent( 0, value );
            else
            if ( control.GetX() > 0.0f )
                control.SetComponent( 0, 0.0f );
            break;
        }
        case INPUTCONTROLCOMPONENT_LEFT:
        {
            if ( value > 0.0f )
                control.SetComponent( 0, -value );
            else
            if ( control.GetX() < 0.0f )
                control.SetComponent( 0, 0.0f );
            break;
        }
        default: break;
    }
}

/*-------------------------------------------------------------------------*/

/** Adds to the part of a control value that a component addresses */
void
AddToComponent( CInputValue& control, const TInputControlComponent component, const Float32 value )
{GUCEF_TRACE;

    switch ( component )
    {
        case INPUTCONTROLCOMPONENT_X: case INPUTCONTROLCOMPONENT_RIGHT: control.SetComponent( 0, control.GetX() + value ); break;
        case INPUTCONTROLCOMPONENT_LEFT: control.SetComponent( 0, control.GetX() - value ); break;
        case INPUTCONTROLCOMPONENT_Y: case INPUTCONTROLCOMPONENT_UP: control.SetComponent( 1, control.GetY() + value ); break;
        case INPUTCONTROLCOMPONENT_DOWN: control.SetComponent( 1, control.GetY() - value ); break;
        case INPUTCONTROLCOMPONENT_Z: control.SetComponent( 2, control.GetZ() + value ); break;
        default: break;
    }
}

/*-------------------------------------------------------------------------*/

TInputTriggerState
BestState( const TInputTriggerState a, const TInputTriggerState b )
{GUCEF_TRACE;

    return a > b ? a : b;
}

/*-------------------------------------------------------------------------*/

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputActionEvaluator::SControlState::SControlState( void )
    : value()
    , releasedValue()
    , isDelta( false )
    , isPressLatched( false )
    , hasPendingRelease( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputActionEvaluator::SActionEntry::SActionEntry( void )
    : definition()
    , pipeline()
    , state( INPUTTRIGGERSTATE_NONE )
    , lastEvent( INPUTTRIGGEREVENT_NONE )
    , value()
    , elapsedSeconds( 0.0 )
    , triggeredSeconds( 0.0 )
    , hasStartedInUpdate( false )
    , key( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputActionEvaluator::SContextEntry::SContextEntry( void )
    : context()
    , priority( 0 )
    , sequence( 0 )
    , pipelines()
    , isActiveDuringTextEntry( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputActionEvaluator::SMappingResult::SMappingResult( void )
    : action( GUCEF_NULL )
    , mapping( GUCEF_NULL )
    , pipeline( GUCEF_NULL )
    , value()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputActionEvaluator::SPendingEvent::SPendingEvent( void )
    : eventId( GUCEF_NULL )
    , actionName( GUCEF_NULL )
    , event( INPUTTRIGGEREVENT_NONE )
    , value()
    , elapsedSeconds( 0.0 )
    , triggeredSeconds( 0.0 )
    , holdProgress( -1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::RegisterEvents( void )
{GUCEF_TRACE;

    ActionTriggeredEvent.Initialize();
    ActionStartedEvent.Initialize();
    ActionOngoingEvent.Initialize();
    ActionCompletedEvent.Initialize();
    ActionCanceledEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CInputActionEvaluator::CInputActionEvaluator( void )
    : CORE::CObservingNotifier()
    , CIInputActionStateProvider()
    , m_actions()
    , m_contexts()
    , m_controls()
    , m_evaluationOrder()
    , m_reportedUnknownActions()
    , m_nextContextSequence( 0 )
    , m_fieldOfView( 90.0f )
    , m_isPaused( false )
    , m_isOrderDirty( false )
    , m_isTextEntryActive( false )
    , m_isRaisingEvents( false )
    , m_isClearDeferred( false )
    , m_contextsActiveDuringTextEntry()
    , m_deferredRemovals()
    , m_results()
    , m_events()
    , m_consumed()
    , m_consumedByContext()
    , m_latchedControls()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputActionEvaluator::~CInputActionEvaluator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::Clear( void )
{GUCEF_TRACE;

    if ( m_isRaisingEvents )
    {
        m_isClearDeferred = true;
        return;
    }
    m_results.clear();
    m_events.clear();
    m_consumed.clear();
    m_consumedByContext.clear();
    m_latchedControls.clear();
    m_actions.clear();
    m_contexts.clear();
    m_controls.clear();
    m_evaluationOrder.clear();
    m_reportedUnknownActions.clear();
    m_isOrderDirty = false;
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::ResetPipeline( SPipeline& pipeline, const CInputActionDefinition::TModifierVector& modifiers, const CInputActionDefinition::TTriggerVector& triggers ) const
{GUCEF_TRACE;

    pipeline.modifierStates.assign( modifiers.size(), CInputModifierDefinition::SState() );
    pipeline.triggerStates.assign( triggers.size(), CInputTriggerDefinition::SState() );
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::AddAction( const CInputActionDefinition& action )
{GUCEF_TRACE;

    TActionMap::iterator found = m_actions.find( action.name );
    if ( found == m_actions.end() )
        found = m_actions.insert( TActionMap::value_type( action.name, SActionEntry() ) ).first;
    SActionEntry& entry = found->second;
    entry = SActionEntry();
    entry.key = &found->first;
    entry.definition = action;
    ResetPipeline( entry.pipeline, action.modifiers, action.triggers );
    m_isOrderDirty = true;
    m_reportedUnknownActions.erase( action.name );
}

/*-------------------------------------------------------------------------*/

bool
CInputActionEvaluator::RemoveAction( const CString& name )
{GUCEF_TRACE;

    if ( m_isRaisingEvents )
    {
        // the events of the update refer to the names of the actions
        if ( m_actions.end() == m_actions.find( name ) )
            return false;
        m_deferredRemovals.push_back( name );
        return true;
    }
    if ( 0 == m_actions.erase( name ) )
        return false;
    m_isOrderDirty = true;
    return true;
}

/*-------------------------------------------------------------------------*/

const CInputActionDefinition*
CInputActionEvaluator::GetActionDefinition( const CString& name ) const
{GUCEF_TRACE;

    const SActionEntry* action = FindAction( name );
    return GUCEF_NULL != action ? &action->definition : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CInputMapping*
CInputActionEvaluator::FindMapping( const CString& actionName, const CInputControlPath& control ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<m_contexts.size(); ++c )
    {
        const CInputMappingContext::TMappingVector& mappings = m_contexts[ c ].context.mappings;
        for ( size_t m=0; m<mappings.size(); ++m )
            if ( mappings[ m ].actionName == actionName && mappings[ m ].control == control )
                return &mappings[ m ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CInputActionEvaluator::HasAction( const CString& name ) const
{GUCEF_TRACE;

    return m_actions.end() != m_actions.find( name );
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::AddBindingSet( const CInputBindingSet& set, const bool addContexts )
{GUCEF_TRACE;

    for ( size_t i=0; i<set.GetActions().size(); ++i )
        AddAction( set.GetActions()[ i ] );
    if ( addContexts )
        for ( size_t i=0; i<set.GetContexts().size(); ++i )
            AddContext( set.GetContexts()[ i ] );
}

/*-------------------------------------------------------------------------*/



/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::SortContexts( void )
{GUCEF_TRACE;

    // insertion sort keeps the order of equals: higher priority first, then the one added first
    for ( size_t i=1; i<m_contexts.size(); ++i )
    {
        size_t j = i;
        while ( j > 0 && ( m_contexts[ j ].priority > m_contexts[ j - 1 ].priority ||
                           ( m_contexts[ j ].priority == m_contexts[ j - 1 ].priority && m_contexts[ j ].sequence < m_contexts[ j - 1 ].sequence ) ) )
        {
            std::swap( m_contexts[ j ], m_contexts[ j - 1 ] );
            --j;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::AddContext( const CInputMappingContext& context )
{GUCEF_TRACE;

    AddContext( context, context.priority );
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::AddContext( const CInputMappingContext& context, const Int32 priority )
{GUCEF_TRACE;

    RemoveContext( context.name );

    SContextEntry entry;
    entry.context = context;
    entry.priority = priority;
    entry.sequence = m_nextContextSequence++;
    entry.isActiveDuringTextEntry = m_contextsActiveDuringTextEntry.end() != m_contextsActiveDuringTextEntry.find( context.name );
    entry.pipelines.resize( context.mappings.size() );
    for ( size_t i=0; i<context.mappings.size(); ++i )
        ResetPipeline( entry.pipelines[ i ], context.mappings[ i ].modifiers, context.mappings[ i ].triggers );

    m_contexts.push_back( entry );
    SortContexts();
    m_isOrderDirty = true;
}

/*-------------------------------------------------------------------------*/

bool
CInputActionEvaluator::RemoveContext( const CString& name )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_contexts.size(); ++i )
        if ( m_contexts[ i ].context.name == name )
        {
            m_contexts.erase( m_contexts.begin() + i );
            m_isOrderDirty = true;
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CInputActionEvaluator::HasContext( const CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_contexts.size(); ++i )
        if ( m_contexts[ i ].context.name == name )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputActionEvaluator::GetContextCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_contexts.size();
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::SetControlValue( const CInputControlPath& path, const CInputValue& value )
{GUCEF_TRACE;

    if ( !path.IsValid() )
        return;

    SControlState& control = m_controls[ path.GetBasePathText() ];
    control.isDelta = path.IsDeltaControl();

    // the value as the caller set it so far: a release within the update is pending
    CInputValue newValue = control.hasPendingRelease ? control.releasedValue : control.value;
    if ( path.IsComponent() )
        StoreComponent( newValue, path.GetComponent(), value.GetX() );
    else
        newValue = value.Reshape( path.GetValueDimension() );

    if ( !control.isDelta )
    {
        if ( control.isPressLatched && !newValue.IsNonZero() )
        {
            // pressed and released within one update: the update sees the press, the release follows after it
            control.releasedValue = newValue;
            control.hasPendingRelease = true;
            return;
        }
        if ( !control.isPressLatched && !control.value.IsNonZero() && newValue.IsNonZero() )
        {
            control.isPressLatched = true;
            m_latchedControls.push_back( &control );
        }
    }
    control.value = newValue;
    control.hasPendingRelease = false;
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::AddControlDelta( const CInputControlPath& path, const CInputValue& value )
{GUCEF_TRACE;

    if ( !path.IsValid() )
        return;

    SControlState& control = m_controls[ path.GetBasePathText() ];
    control.isDelta = true;
    if ( path.IsComponent() )
        AddToComponent( control.value, path.GetComponent(), value.GetX() );
    else
        control.value = control.value + value.Reshape( path.GetValueDimension() );
}

/*-------------------------------------------------------------------------*/

CInputValue
CInputActionEvaluator::GetControlValue( const CInputControlPath& path ) const
{GUCEF_TRACE;

    return GetControlValue( path, false );
}

/*-------------------------------------------------------------------------*/

CInputValue
CInputActionEvaluator::GetControlValue( const CInputControlPath& path, const bool asEvaluated ) const
{GUCEF_TRACE;

    if ( !path.IsValid() )
        return CInputValue();

    TControlMap::const_iterator i = m_controls.find( path.GetBasePathText() );
    if ( i == m_controls.end() )
        return CInputValue();

    const SControlState& control = i->second;
    const CInputValue& value = ( control.hasPendingRelease && !asEvaluated ) ? control.releasedValue : control.value;
    if ( path.IsComponent() )
        return ExtractComponent( value, path.GetComponent() );
    return value;
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::SetPaused( const bool isPaused )
{GUCEF_TRACE;

    m_isPaused = isPaused;
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::SetTextEntryActive( const bool isActive )
{GUCEF_TRACE;

    m_isTextEntryActive = isActive;
}

/*-------------------------------------------------------------------------*/

bool
CInputActionEvaluator::IsTextEntryActive( void ) const
{GUCEF_TRACE;

    return m_isTextEntryActive;
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::SetContextActiveDuringTextEntry( const CString& contextName, const bool isActive )
{GUCEF_TRACE;

    if ( isActive )
        m_contextsActiveDuringTextEntry.insert( contextName );
    else
        m_contextsActiveDuringTextEntry.erase( contextName );
    for ( size_t i=0; i<m_contexts.size(); ++i )
        if ( m_contexts[ i ].context.name == contextName )
            m_contexts[ i ].isActiveDuringTextEntry = isActive;
}

/*-------------------------------------------------------------------------*/

bool
CInputActionEvaluator::IsSuspendedByTextEntry( const SContextEntry& context, const CInputMapping& mapping, const SActionEntry& action ) const
{GUCEF_TRACE;

    static const CString keyboardDevice( "keyboard" );
    if ( !m_isTextEntryActive || context.isActiveDuringTextEntry || mapping.control.GetDevice() != keyboardDevice )
        return false;
    for ( size_t i=0; i<mapping.triggers.size(); ++i )
        if ( INPUTTRIGGER_CHORD_ACTION == mapping.triggers[ i ].type )
            return false;
    for ( size_t i=0; i<action.definition.triggers.size(); ++i )
        if ( INPUTTRIGGER_CHORD_ACTION == action.definition.triggers[ i ].type )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CInputActionEvaluator::GetHoldProgress( const CInputActionDefinition::TTriggerVector& triggers, const SPipeline& pipeline )
{GUCEF_TRACE;

    for ( size_t i=0; i<triggers.size() && i<pipeline.triggerStates.size(); ++i )
    {
        const CInputTriggerDefinition& trigger = triggers[ i ];
        const bool isHold = ( INPUTTRIGGER_HOLD == trigger.type && !trigger.pressTwiceInsteadOfHold ) || INPUTTRIGGER_HOLD_AND_RELEASE == trigger.type;
        if ( !isHold || trigger.holdTimeThreshold <= 0.0f )
            continue;
        const Float64 progress = pipeline.triggerStates[ i ].heldTime / trigger.holdTimeThreshold;
        return progress >= 1.0 ? 1.0f : (Float32) progress;
    }
    return -1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CInputActionEvaluator::IsPaused( void ) const
{GUCEF_TRACE;

    return m_isPaused;
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::SetFieldOfView( const Float32 degrees )
{GUCEF_TRACE;

    m_fieldOfView = degrees;
}

/*-------------------------------------------------------------------------*/

Float32
CInputActionEvaluator::GetFieldOfView( void ) const
{GUCEF_TRACE;

    return m_fieldOfView;
}

/*-------------------------------------------------------------------------*/

const CInputActionEvaluator::SActionEntry*
CInputActionEvaluator::FindAction( const CString& name ) const
{GUCEF_TRACE;

    TActionMap::const_iterator i = m_actions.find( name );
    return i == m_actions.end() ? GUCEF_NULL : &i->second;
}

/*-------------------------------------------------------------------------*/

CInputValue
CInputActionEvaluator::GetActionValue( const CString& name ) const
{GUCEF_TRACE;

    const SActionEntry* action = FindAction( name );
    return GUCEF_NULL == action ? CInputValue() : action->value;
}

/*-------------------------------------------------------------------------*/

TInputTriggerState
CInputActionEvaluator::GetActionState( const CString& name ) const
{GUCEF_TRACE;

    const SActionEntry* action = FindAction( name );
    return GUCEF_NULL == action ? INPUTTRIGGERSTATE_NONE : action->state;
}

/*-------------------------------------------------------------------------*/

TInputTriggerEvent
CInputActionEvaluator::GetActionEvent( const CString& name ) const
{GUCEF_TRACE;

    const SActionEntry* action = FindAction( name );
    return GUCEF_NULL == action ? INPUTTRIGGEREVENT_NONE : action->lastEvent;
}

/*-------------------------------------------------------------------------*/

Float64
CInputActionEvaluator::GetActionElapsedSeconds( const CString& name ) const
{GUCEF_TRACE;

    const SActionEntry* action = FindAction( name );
    return GUCEF_NULL == action ? 0.0 : action->elapsedSeconds;
}

/*-------------------------------------------------------------------------*/

Float64
CInputActionEvaluator::GetActionTriggeredSeconds( const CString& name ) const
{GUCEF_TRACE;

    const SActionEntry* action = FindAction( name );
    return GUCEF_NULL == action ? 0.0 : action->triggeredSeconds;
}

/*-------------------------------------------------------------------------*/

bool
CInputActionEvaluator::IsActionTriggered( const CString& actionName ) const
{GUCEF_TRACE;

    const SActionEntry* action = FindAction( actionName );
    return GUCEF_NULL != action && INPUTTRIGGERSTATE_TRIGGERED == action->state;
}

/*-------------------------------------------------------------------------*/

bool
CInputActionEvaluator::HasActionStarted( const CString& actionName ) const
{GUCEF_TRACE;

    const SActionEntry* action = FindAction( actionName );
    return GUCEF_NULL != action && action->hasStartedInUpdate;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputActionEvaluator::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::INPUT::CInputActionEvaluator";
    return typeName;
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::CollectDependencies( const CInputActionDefinition::TTriggerVector& triggers, GUCEF::vector< CString >& dependencies ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<triggers.size(); ++i )
    {
        const CInputTriggerDefinition& trigger = triggers[ i ];
        if ( INPUTTRIGGER_CHORD_ACTION == trigger.type )
            dependencies.push_back( trigger.chordAction );
        else
        if ( INPUTTRIGGER_COMBO == trigger.type )
        {
            for ( size_t s=0; s<trigger.comboSteps.size(); ++s )
                dependencies.push_back( trigger.comboSteps[ s ].actionName );
            for ( size_t c=0; c<trigger.comboCancelActions.size(); ++c )
                dependencies.push_back( trigger.comboCancelActions[ c ] );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::VisitForOrder( SActionEntry* action, TStringSet& visited, TActionVector& order )
{GUCEF_TRACE;

    if ( !visited.insert( action->definition.name ).second )
        return;

    // actions that this action reads the state of are evaluated first
    GUCEF::vector< CString > dependencies;
    CollectDependencies( action->definition.triggers, dependencies );
    for ( size_t c=0; c<m_contexts.size(); ++c )
    {
        const CInputMappingContext& context = m_contexts[ c ].context;
        for ( size_t m=0; m<context.mappings.size(); ++m )
            if ( context.mappings[ m ].actionName == action->definition.name )
                CollectDependencies( context.mappings[ m ].triggers, dependencies );
    }

    for ( size_t i=0; i<dependencies.size(); ++i )
    {
        TActionMap::iterator dependency = m_actions.find( dependencies[ i ] );
        if ( dependency != m_actions.end() )
            VisitForOrder( &dependency->second, visited, order );
    }
    order.push_back( action );
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::UpdateEvaluationOrder( void )
{GUCEF_TRACE;

    m_evaluationOrder.clear();
    TStringSet visited;
    for ( TActionMap::iterator i = m_actions.begin(); i != m_actions.end(); ++i )
        VisitForOrder( &i->second, visited, m_evaluationOrder );
    m_isOrderDirty = false;
}

/*-------------------------------------------------------------------------*/

CInputValue
CInputActionEvaluator::ApplyModifiers( const CInputActionDefinition::TModifierVector& modifiers, SPipeline& pipeline, const CInputValue& value, const Float64 deltaSeconds ) const
{GUCEF_TRACE;

    CInputValue result = value;
    for ( size_t i=0; i<modifiers.size() && i<pipeline.modifierStates.size(); ++i )
        result = modifiers[ i ].Apply( result, (Float32) deltaSeconds, m_fieldOfView, pipeline.modifierStates[ i ] );
    return result;
}

/*-------------------------------------------------------------------------*/

TInputTriggerState
CInputActionEvaluator::EvaluateTriggers( const CInputActionDefinition::TTriggerVector& triggers, SPipeline& pipeline, const CInputValue& value, const Float64 deltaSeconds ) const
{GUCEF_TRACE;

    bool hasExplicit = false;
    bool hasImplicit = false;
    bool anyExplicitTriggered = false;
    bool allImplicitTriggered = true;
    bool anyOngoing = false;
    bool isBlocked = false;

    for ( size_t i=0; i<triggers.size() && i<pipeline.triggerStates.size(); ++i )
    {
        const TInputTriggerState state = triggers[ i ].Update( value, deltaSeconds, this, pipeline.triggerStates[ i ] );
        switch ( triggers[ i ].kind )
        {
            case INPUTTRIGGERKIND_IMPLICIT:
            {
                hasImplicit = true;
                if ( INPUTTRIGGERSTATE_TRIGGERED != state )
                    allImplicitTriggered = false;
                if ( INPUTTRIGGERSTATE_ONGOING == state )
                    anyOngoing = true;
                break;
            }
            case INPUTTRIGGERKIND_BLOCKER:
            {
                if ( INPUTTRIGGERSTATE_TRIGGERED == state )
                    isBlocked = true;
                break;
            }
            case INPUTTRIGGERKIND_EXPLICIT:
            default:
            {
                hasExplicit = true;
                if ( INPUTTRIGGERSTATE_TRIGGERED == state )
                    anyExplicitTriggered = true;
                else
                if ( INPUTTRIGGERSTATE_ONGOING == state )
                    anyOngoing = true;
                break;
            }
        }
    }

    if ( isBlocked )
        return INPUTTRIGGERSTATE_NONE;

    if ( !hasExplicit && !hasImplicit )
        return value.IsNonZero() ? INPUTTRIGGERSTATE_TRIGGERED : INPUTTRIGGERSTATE_NONE;

    if ( ( !hasExplicit || anyExplicitTriggered ) && ( !hasImplicit || allImplicitTriggered ) )
        return INPUTTRIGGERSTATE_TRIGGERED;
    return anyOngoing ? INPUTTRIGGERSTATE_ONGOING : INPUTTRIGGERSTATE_NONE;
}

/*-------------------------------------------------------------------------*/

CInputValue
CInputActionEvaluator::Accumulate( const CInputValue& current, const CInputValue& addition, const TInputAccumulationBehavior behavior )
{GUCEF_TRACE;

    if ( INPUTACCUMULATION_CUMULATIVE == behavior )
        return current + addition;

    CInputValue result = current;
    for ( UInt32 i=0; i<3; ++i )
        if ( fabsf( addition.GetComponent( i ) ) > fabsf( current.GetComponent( i ) ) )
            result.SetComponent( i, addition.GetComponent( i ) );
    return result;
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::CollectMappingResults( const Float64 deltaSeconds, TMappingResultVector& results )
{GUCEF_TRACE;

    m_consumed.clear();
    for ( size_t c=0; c<m_contexts.size(); ++c )
    {
        SContextEntry& context = m_contexts[ c ];
        m_consumedByContext.clear();

        for ( size_t m=0; m<context.context.mappings.size(); ++m )
        {
            const CInputMapping& mapping = context.context.mappings[ m ];
            TActionMap::iterator actionIterator = m_actions.find( mapping.actionName );
            if ( actionIterator == m_actions.end() )
            {
                if ( m_reportedUnknownActions.insert( mapping.actionName ).second )
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InputActionEvaluator: context \"" << context.context.name << "\" maps the control \"" << mapping.control.GetPath() << "\" to the action \"" << mapping.actionName << "\" which is not defined, the mapping is ignored" );
                }
                continue;
            }
            if ( !mapping.control.IsValid() )
                continue;

            SActionEntry& action = actionIterator->second;
            const bool isBlockedByPause = m_isPaused && !action.definition.triggerWhenPaused;
            bool isConsumed = false;
            for ( size_t k=0; k<m_consumed.size() && !isConsumed; ++k )
                isConsumed = *m_consumed[ k ] == mapping.control.GetPath() ||
                             ( mapping.control.IsComponent() && *m_consumed[ k ] == mapping.control.GetBasePathText() );
            const bool isSuspended = IsSuspendedByTextEntry( context, mapping, action );

            CInputValue raw;
            if ( !isBlockedByPause && !isConsumed && !isSuspended )
                raw = GetControlValue( mapping.control, true );

            SMappingResult result;
            result.action = &action;
            result.mapping = &mapping;
            result.pipeline = &context.pipelines[ m ];
            result.value = ApplyModifiers( mapping.modifiers, context.pipelines[ m ], raw, deltaSeconds );
            results.push_back( result );

            if ( !isBlockedByPause && !isConsumed && action.definition.consumeInput &&
                 ( result.value.IsNonZero() || action.definition.reserveAllMappings ) )
                m_consumedByContext.push_back( &mapping.control.GetPath() );
        }

        // the controls an action used are not available to the contexts of lower priority
        for ( size_t i=0; i<m_consumedByContext.size(); ++i )
            m_consumed.push_back( m_consumedByContext[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::EvaluateAction( SActionEntry& action, const TMappingResultVector& results, const Float64 deltaSeconds, TPendingEventVector& events )
{GUCEF_TRACE;

    const CInputActionDefinition& definition = action.definition;

    // the values of the mappings combine and the mapping triggers decide
    CInputValue combined;
    bool hasMappingTriggers = false;
    for ( size_t i=0; i<results.size(); ++i )
        if ( results[ i ].action == &action && !results[ i ].mapping->triggers.empty() )
            hasMappingTriggers = true;

    TInputTriggerState mappingState = INPUTTRIGGERSTATE_NONE;
    for ( size_t i=0; i<results.size(); ++i )
    {
        const SMappingResult& result = results[ i ];
        if ( result.action != &action )
            continue;

        combined = Accumulate( combined, result.value, definition.accumulation );
        if ( !result.mapping->triggers.empty() )
            mappingState = BestState( mappingState, EvaluateTriggers( result.mapping->triggers, *result.pipeline, result.value, deltaSeconds ) );
        else
        if ( hasMappingTriggers && result.value.IsNonZero() )
            mappingState = BestState( mappingState, INPUTTRIGGERSTATE_TRIGGERED );
    }

    // the combined value takes the shape of the action
    CInputValue value = INPUTVALUETYPE_BOOL == definition.valueType ? combined.ConvertTo( INPUTVALUETYPE_BOOL ) : combined.Reshape( CInputValue::GetDimensions( definition.valueType ) );
    value = ApplyModifiers( definition.modifiers, action.pipeline, value, deltaSeconds ).ConvertTo( definition.valueType );

    TInputTriggerState newState = INPUTTRIGGERSTATE_NONE;
    const bool hasActionTriggers = !definition.triggers.empty();
    if ( hasActionTriggers )
    {
        const TInputTriggerState actionState = EvaluateTriggers( definition.triggers, action.pipeline, value, deltaSeconds );
        if ( hasMappingTriggers )
        {
            if ( INPUTTRIGGERSTATE_NONE == actionState || INPUTTRIGGERSTATE_NONE == mappingState )
                newState = INPUTTRIGGERSTATE_NONE;
            else
                newState = ( INPUTTRIGGERSTATE_TRIGGERED == actionState && INPUTTRIGGERSTATE_TRIGGERED == mappingState ) ? INPUTTRIGGERSTATE_TRIGGERED : INPUTTRIGGERSTATE_ONGOING;
        }
        else
            newState = actionState;
    }
    else
    if ( hasMappingTriggers )
        newState = mappingState;
    else
        newState = value.IsNonZero() ? INPUTTRIGGERSTATE_TRIGGERED : INPUTTRIGGERSTATE_NONE;

    // the progress of a hold, of the action's triggers or else of its mappings
    Float32 holdProgress = GetHoldProgress( definition.triggers, action.pipeline );
    for ( size_t i=0; i<results.size() && holdProgress < 0.0f; ++i )
        if ( results[ i ].action == &action )
            holdProgress = GetHoldProgress( results[ i ].mapping->triggers, *results[ i ].pipeline );

    // the change of state decides the events
    const TInputTriggerState previousState = action.state;
    Float64 elapsed = action.elapsedSeconds;
    Float64 triggeredTime = action.triggeredSeconds;
    if ( INPUTTRIGGERSTATE_NONE != newState )
        elapsed += deltaSeconds;
    if ( INPUTTRIGGERSTATE_TRIGGERED == newState )
        triggeredTime += deltaSeconds;

    TInputTriggerEvent raised[ 2 ] = { INPUTTRIGGEREVENT_NONE, INPUTTRIGGEREVENT_NONE };
    switch ( previousState )
    {
        case INPUTTRIGGERSTATE_NONE:
        {
            if ( INPUTTRIGGERSTATE_ONGOING == newState )
                raised[ 0 ] = INPUTTRIGGEREVENT_STARTED;
            else
            if ( INPUTTRIGGERSTATE_TRIGGERED == newState )
            {
                raised[ 0 ] = INPUTTRIGGEREVENT_STARTED;
                raised[ 1 ] = INPUTTRIGGEREVENT_TRIGGERED;
            }
            break;
        }
        case INPUTTRIGGERSTATE_ONGOING:
        {
            if ( INPUTTRIGGERSTATE_NONE == newState )
                raised[ 0 ] = INPUTTRIGGEREVENT_CANCELED;
            else
                raised[ 0 ] = INPUTTRIGGERSTATE_TRIGGERED == newState ? INPUTTRIGGEREVENT_TRIGGERED : INPUTTRIGGEREVENT_ONGOING;
            break;
        }
        case INPUTTRIGGERSTATE_TRIGGERED:
        default:
        {
            if ( INPUTTRIGGERSTATE_NONE == newState )
                raised[ 0 ] = INPUTTRIGGEREVENT_COMPLETED;
            else
                raised[ 0 ] = INPUTTRIGGERSTATE_TRIGGERED == newState ? INPUTTRIGGEREVENT_TRIGGERED : INPUTTRIGGEREVENT_ONGOING;
            break;
        }
    }

    action.lastEvent = INPUTTRIGGEREVENT_NONE;
    action.hasStartedInUpdate = false;
    for ( UInt32 e=0; e<2; ++e )
    {
        if ( INPUTTRIGGEREVENT_NONE == raised[ e ] )
            continue;

        SPendingEvent pending;
        switch ( raised[ e ] )
        {
            case INPUTTRIGGEREVENT_TRIGGERED: pending.eventId = &ActionTriggeredEvent; break;
            case INPUTTRIGGEREVENT_STARTED: pending.eventId = &ActionStartedEvent; break;
            case INPUTTRIGGEREVENT_ONGOING: pending.eventId = &ActionOngoingEvent; break;
            case INPUTTRIGGEREVENT_COMPLETED: pending.eventId = &ActionCompletedEvent; break;
            default: pending.eventId = &ActionCanceledEvent; break;
        }
        pending.actionName = action.key;
        pending.event = raised[ e ];
        pending.value = value;
        pending.elapsedSeconds = elapsed;
        pending.triggeredSeconds = triggeredTime;
        pending.holdProgress = holdProgress;
        events.push_back( pending );

        action.lastEvent = raised[ e ];
        if ( INPUTTRIGGEREVENT_STARTED == raised[ e ] )
            action.hasStartedInUpdate = true;
    }

    action.state = newState;
    action.value = value;
    action.elapsedSeconds = INPUTTRIGGERSTATE_NONE == newState ? 0.0 : elapsed;
    action.triggeredSeconds = INPUTTRIGGERSTATE_TRIGGERED == newState ? triggeredTime : 0.0;
}

/*-------------------------------------------------------------------------*/

void
CInputActionEvaluator::Update( const Float64 deltaSeconds )
{GUCEF_TRACE;

    if ( m_isRaisingEvents )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputActionEvaluator: Update() called by an observer of an action event is ignored" );
        return;
    }
    if ( m_isOrderDirty )
        UpdateEvaluationOrder();

    for ( TActionMap::iterator i = m_actions.begin(); i != m_actions.end(); ++i )
    {
        i->second.hasStartedInUpdate = false;
        i->second.lastEvent = INPUTTRIGGEREVENT_NONE;
    }

    m_results.clear();
    CollectMappingResults( deltaSeconds, m_results );

    m_events.clear();
    for ( size_t i=0; i<m_evaluationOrder.size(); ++i )
        EvaluateAction( *m_evaluationOrder[ i ], m_results, deltaSeconds, m_events );

    // delta controls report the change since the previous update
    for ( TControlMap::iterator i = m_controls.begin(); i != m_controls.end(); ++i )
        if ( i->second.isDelta )
            i->second.value = CInputValue();

    // a press and release within the update: the release takes effect now
    for ( size_t i=0; i<m_latchedControls.size(); ++i )
    {
        SControlState& control = *m_latchedControls[ i ];
        control.isPressLatched = false;
        if ( control.hasPendingRelease )
        {
            control.value = control.releasedValue;
            control.hasPendingRelease = false;
        }
    }
    m_latchedControls.clear();

    m_isRaisingEvents = true;
    for ( size_t i=0; i<m_events.size(); ++i )
    {
        const SPendingEvent& pending = m_events[ i ];
        CInputActionEventData data( CString::Empty, pending.event, pending.value, pending.elapsedSeconds, pending.triggeredSeconds, pending.holdProgress );
        data.m_actionName.LinkTo( *pending.actionName );
        NotifyObservers( *pending.eventId, &data );
    }
    m_isRaisingEvents = false;

    if ( m_isClearDeferred )
    {
        m_isClearDeferred = false;
        m_deferredRemovals.clear();
        Clear();
    }
    else
    if ( !m_deferredRemovals.empty() )
    {
        for ( size_t i=0; i<m_deferredRemovals.size(); ++i )
            RemoveAction( m_deferredRemovals[ i ] );
        m_deferredRemovals.clear();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
