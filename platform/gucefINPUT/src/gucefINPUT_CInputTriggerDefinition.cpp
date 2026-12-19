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

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#include "gucefINPUT_CInputConfigSupport.h"
#define GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#endif /* GUCEF_INPUT_CINPUTCONFIGSUPPORT_H ? */

#include "gucefINPUT_CInputTriggerDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const g_typeNames[ INPUTTRIGGER_COUNT ] =
{
    "down", "pressed", "released", "hold", "holdAndRelease", "tap", "pulse", "chordAction", "combo", "doublePress"
};

const char* const g_kindNames[] = { "explicit", "implicit", "blocker" };

/** Time comparisons tolerate the error of adding up update times */
const Float64 g_timeEpsilon = 0.000000001;

/*-------------------------------------------------------------------------*/

bool
StringToIndex( const CString& text, const char* const* names, const UInt32 count, UInt32& index )
{GUCEF_TRACE;

    const CString lowered = text.Lowercase();
    for ( UInt32 i=0; i<count; ++i )
        if ( lowered == CString( names[ i ] ).Lowercase() )
        {
            index = i;
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

/**
 *  Two presses within the time: ongoing from the first press, triggered at the second, none when the time runs out.
 *  The double press trigger and the press-twice form of the hold trigger use it.
 */
TInputTriggerState
UpdateSecondPress( const bool isActuated, const Float64 deltaSeconds, const Float32 time, CInputTriggerDefinition::SState& state )
{GUCEF_TRACE;

    const bool isPress = isActuated && !state.wasActuated;
    if ( 0 == state.pressCount )
    {
        if ( !isPress )
            return INPUTTRIGGERSTATE_NONE;
        state.pressCount = 1;
        state.pressTimer = 0.0;
        return INPUTTRIGGERSTATE_ONGOING;
    }

    state.pressTimer += deltaSeconds;
    if ( state.pressTimer > time + g_timeEpsilon )
    {
        // too late for a second press: a press now is the first of a new pair
        state.pressCount = isPress ? 1 : 0;
        state.pressTimer = 0.0;
        return isPress ? INPUTTRIGGERSTATE_ONGOING : INPUTTRIGGERSTATE_NONE;
    }
    if ( isPress )
    {
        state.pressCount = 0;
        state.pressTimer = 0.0;
        return INPUTTRIGGERSTATE_TRIGGERED;
    }
    return INPUTTRIGGERSTATE_ONGOING;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputTriggerDefinition::SComboStep::SComboStep( void )
    : actionName()
    , timeToPress( 0.5f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputTriggerDefinition::SComboStep::SComboStep( const CString& action, const Float32 time )
    : actionName( action )
    , timeToPress( time )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputTriggerDefinition::SState::SState( void )
    : heldTime( 0.0 )
    , wasActuated( false )
    , hasTriggeredWhileHeld( false )
    , pulseCount( 0 )
    , pulseTimer( 0.0 )
    , comboStep( 0 )
    , comboTimer( 0.0 )
    , pressCount( 0 )
    , pressTimer( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputTriggerDefinition::CInputTriggerDefinition( const TInputTriggerType triggerType )
    : type( triggerType )
    , kind( INPUTTRIGGER_CHORD_ACTION == triggerType ? INPUTTRIGGERKIND_IMPLICIT : INPUTTRIGGERKIND_EXPLICIT )
    , actuationThreshold( 0.5f )
    , holdTimeThreshold( INPUTTRIGGER_HOLD_AND_RELEASE == triggerType ? 0.5f : 1.0f )
    , isOneShot( false )
    , tapReleaseTimeThreshold( 0.2f )
    , triggerOnStart( true )
    , interval( 1.0f )
    , triggerLimit( 0 )
    , chordAction()
    , comboSteps()
    , comboCancelActions()
    , releaseThreshold( 0.0f )
    , doublePressTime( 0.3f )
    , holdTimeFromPlayer( false )
    , pressTwiceInsteadOfHold( false )
    , pressTwiceTime( 1.5f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CString
CInputTriggerDefinition::TypeToString( const TInputTriggerType type )
{GUCEF_TRACE;

    if ( type < 0 || type >= INPUTTRIGGER_COUNT )
        return CString::Empty;
    return g_typeNames[ type ];
}

/*-------------------------------------------------------------------------*/

bool
CInputTriggerDefinition::StringToType( const CString& text, TInputTriggerType& type )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !StringToIndex( text, g_typeNames, INPUTTRIGGER_COUNT, index ) )
        return false;
    type = (TInputTriggerType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CInputTriggerDefinition::KindToString( const TInputTriggerKind kind )
{GUCEF_TRACE;

    if ( kind < 0 || kind > INPUTTRIGGERKIND_BLOCKER )
        return CString::Empty;
    return g_kindNames[ kind ];
}

/*-------------------------------------------------------------------------*/

bool
CInputTriggerDefinition::StringToKind( const CString& text, TInputTriggerKind& kind )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !StringToIndex( text, g_kindNames, 3, index ) )
        return false;
    kind = (TInputTriggerKind) index;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputTriggerDefinition::DependsOnOtherActions( void ) const
{GUCEF_TRACE;

    return INPUTTRIGGER_CHORD_ACTION == type || INPUTTRIGGER_COMBO == type;
}

/*-------------------------------------------------------------------------*/

bool
CInputTriggerDefinition::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    TInputTriggerType parsedType = INPUTTRIGGER_DOWN;
    const CString typeName = CInputConfigSupport::ReadString( node, "type" );
    if ( !StringToType( typeName, parsedType ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputTriggerDefinition: the trigger type \"" << typeName << "\" is not known" );
        return false;
    }

    CInputTriggerDefinition parsed( parsedType );
    const CString kindName = CInputConfigSupport::ReadString( node, "kind" );
    if ( !kindName.IsNULLOrEmpty() && !StringToKind( kindName, parsed.kind ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputTriggerDefinition: the trigger kind \"" << kindName << "\" is not known" );
        return false;
    }

    parsed.actuationThreshold = CInputConfigSupport::ReadFloat( node, "actuationThreshold", parsed.actuationThreshold );
    parsed.releaseThreshold = CInputConfigSupport::ReadFloat( node, "releaseThreshold", parsed.releaseThreshold );
    switch ( parsedType )
    {
        case INPUTTRIGGER_HOLD:
        {
            parsed.holdTimeThreshold = CInputConfigSupport::ReadFloat( node, "holdTimeThreshold", parsed.holdTimeThreshold );
            parsed.isOneShot = CInputConfigSupport::ReadBool( node, "isOneShot", parsed.isOneShot );
            parsed.holdTimeFromPlayer = CInputConfigSupport::ReadBool( node, "holdTimeFromPlayer", parsed.holdTimeFromPlayer );
            parsed.pressTwiceInsteadOfHold = CInputConfigSupport::ReadBool( node, "pressTwiceInsteadOfHold", parsed.pressTwiceInsteadOfHold );
            parsed.pressTwiceTime = CInputConfigSupport::ReadFloat( node, "pressTwiceTime", parsed.pressTwiceTime );
            break;
        }
        case INPUTTRIGGER_HOLD_AND_RELEASE:
        {
            parsed.holdTimeThreshold = CInputConfigSupport::ReadFloat( node, "holdTimeThreshold", parsed.holdTimeThreshold );
            parsed.holdTimeFromPlayer = CInputConfigSupport::ReadBool( node, "holdTimeFromPlayer", parsed.holdTimeFromPlayer );
            break;
        }
        case INPUTTRIGGER_DOUBLE_PRESS:
        {
            parsed.doublePressTime = CInputConfigSupport::ReadFloat( node, "doublePressTime", parsed.doublePressTime );
            break;
        }
        case INPUTTRIGGER_TAP:
        {
            parsed.tapReleaseTimeThreshold = CInputConfigSupport::ReadFloat( node, "tapReleaseTimeThreshold", parsed.tapReleaseTimeThreshold );
            break;
        }
        case INPUTTRIGGER_PULSE:
        {
            parsed.triggerOnStart = CInputConfigSupport::ReadBool( node, "triggerOnStart", parsed.triggerOnStart );
            parsed.interval = CInputConfigSupport::ReadFloat( node, "interval", parsed.interval );
            parsed.triggerLimit = CInputConfigSupport::ReadUInt32( node, "triggerLimit", parsed.triggerLimit );
            break;
        }
        case INPUTTRIGGER_CHORD_ACTION:
        {
            parsed.chordAction = CInputConfigSupport::ReadString( node, "chordAction" );
            break;
        }
        case INPUTTRIGGER_COMBO:
        {
            const CORE::CDataNode* steps = node.FindChild( "steps" );
            if ( GUCEF_NULL != steps )
            {
                for ( CORE::CDataNode::const_iterator i = steps->ConstBegin(); i != steps->ConstEnd(); ++i )
                    parsed.comboSteps.push_back( SComboStep( CInputConfigSupport::ReadString( *(*i), "action" ), CInputConfigSupport::ReadFloat( *(*i), "timeToPress", 0.5f ) ) );
            }
            const CORE::CDataNode* cancels = node.FindChild( "cancelActions" );
            if ( GUCEF_NULL != cancels )
            {
                for ( CORE::CDataNode::const_iterator i = cancels->ConstBegin(); i != cancels->ConstEnd(); ++i )
                    parsed.comboCancelActions.push_back( CInputConfigSupport::ReadString( *(*i), "action" ) );
            }
            break;
        }
        default:
        {
            break;
        }
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputTriggerDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( type < 0 || type >= INPUTTRIGGER_COUNT )
        return false;
    if ( !node.SetAttribute( "type", TypeToString( type ) ) )
        return false;

    const CInputTriggerDefinition d( type );
    if ( kind != d.kind && !node.SetAttribute( "kind", KindToString( kind ) ) )
        return false;
    if ( !CInputConfigSupport::WriteFloat( node, "actuationThreshold", actuationThreshold, d.actuationThreshold ) ||
         !CInputConfigSupport::WriteFloat( node, "releaseThreshold", releaseThreshold, d.releaseThreshold ) )
        return false;

    switch ( type )
    {
        case INPUTTRIGGER_HOLD:
        {
            return CInputConfigSupport::WriteFloat( node, "holdTimeThreshold", holdTimeThreshold, d.holdTimeThreshold ) &&
                   CInputConfigSupport::WriteBool( node, "isOneShot", isOneShot, d.isOneShot ) &&
                   CInputConfigSupport::WriteBool( node, "holdTimeFromPlayer", holdTimeFromPlayer, d.holdTimeFromPlayer ) &&
                   CInputConfigSupport::WriteBool( node, "pressTwiceInsteadOfHold", pressTwiceInsteadOfHold, d.pressTwiceInsteadOfHold ) &&
                   CInputConfigSupport::WriteFloat( node, "pressTwiceTime", pressTwiceTime, d.pressTwiceTime );
        }
        case INPUTTRIGGER_HOLD_AND_RELEASE:
        {
            return CInputConfigSupport::WriteFloat( node, "holdTimeThreshold", holdTimeThreshold, d.holdTimeThreshold ) &&
                   CInputConfigSupport::WriteBool( node, "holdTimeFromPlayer", holdTimeFromPlayer, d.holdTimeFromPlayer );
        }
        case INPUTTRIGGER_DOUBLE_PRESS:
        {
            return CInputConfigSupport::WriteFloat( node, "doublePressTime", doublePressTime, d.doublePressTime );
        }
        case INPUTTRIGGER_TAP:
        {
            return CInputConfigSupport::WriteFloat( node, "tapReleaseTimeThreshold", tapReleaseTimeThreshold, d.tapReleaseTimeThreshold );
        }
        case INPUTTRIGGER_PULSE:
        {
            return CInputConfigSupport::WriteBool( node, "triggerOnStart", triggerOnStart, d.triggerOnStart ) &&
                   CInputConfigSupport::WriteFloat( node, "interval", interval, d.interval ) &&
                   CInputConfigSupport::WriteUInt32( node, "triggerLimit", triggerLimit, d.triggerLimit );
        }
        case INPUTTRIGGER_CHORD_ACTION:
        {
            return CInputConfigSupport::WriteString( node, "chordAction", chordAction );
        }
        case INPUTTRIGGER_COMBO:
        {
            if ( !comboSteps.empty() )
            {
                CORE::CDataNode* steps = node.AddChild( "steps", GUCEF_DATATYPE_ARRAY );
                if ( GUCEF_NULL == steps )
                    return false;
                for ( size_t i=0; i<comboSteps.size(); ++i )
                {
                    CORE::CDataNode* step = steps->AddChild( "step", GUCEF_DATATYPE_OBJECT );
                    if ( GUCEF_NULL == step || !step->SetAttribute( "action", comboSteps[ i ].actionName ) ||
                         !CInputConfigSupport::WriteFloat( *step, "timeToPress", comboSteps[ i ].timeToPress, 0.5f ) )
                        return false;
                }
            }
            if ( !comboCancelActions.empty() )
            {
                CORE::CDataNode* cancels = node.AddChild( "cancelActions", GUCEF_DATATYPE_ARRAY );
                if ( GUCEF_NULL == cancels )
                    return false;
                for ( size_t i=0; i<comboCancelActions.size(); ++i )
                {
                    CORE::CDataNode* cancel = cancels->AddChild( "cancel", GUCEF_DATATYPE_OBJECT );
                    if ( GUCEF_NULL == cancel || !cancel->SetAttribute( "action", comboCancelActions[ i ] ) )
                        return false;
                }
            }
            return true;
        }
        default:
        {
            return true;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CInputTriggerDefinition::IsActuated( const CInputValue& value ) const
{GUCEF_TRACE;

    if ( actuationThreshold <= 0.0f )
        return value.IsNonZero();
    return value.GetMagnitudeSquared() >= actuationThreshold * actuationThreshold;
}

/*-------------------------------------------------------------------------*/

bool
CInputTriggerDefinition::IsActuated( const CInputValue& value, const bool wasActuated ) const
{GUCEF_TRACE;

    if ( !wasActuated || releaseThreshold <= 0.0f || releaseThreshold >= actuationThreshold )
        return IsActuated( value );
    return value.GetMagnitudeSquared() >= releaseThreshold * releaseThreshold;
}

/*-------------------------------------------------------------------------*/

TInputTriggerState
CInputTriggerDefinition::Update( const CInputValue& value, const Float64 deltaSeconds, const CIInputActionStateProvider* provider, SState& state ) const
{GUCEF_TRACE;

    const bool isActuated = IsActuated( value, state.wasActuated );
    TInputTriggerState result = INPUTTRIGGERSTATE_NONE;

    switch ( type )
    {
        case INPUTTRIGGER_DOWN:
        {
            result = isActuated ? INPUTTRIGGERSTATE_TRIGGERED : INPUTTRIGGERSTATE_NONE;
            break;
        }
        case INPUTTRIGGER_PRESSED:
        {
            result = ( isActuated && !state.wasActuated ) ? INPUTTRIGGERSTATE_TRIGGERED : INPUTTRIGGERSTATE_NONE;
            break;
        }
        case INPUTTRIGGER_RELEASED:
        {
            if ( isActuated )
                result = INPUTTRIGGERSTATE_ONGOING;
            else
                result = state.wasActuated ? INPUTTRIGGERSTATE_TRIGGERED : INPUTTRIGGERSTATE_NONE;
            break;
        }
        case INPUTTRIGGER_HOLD:
        {
            if ( pressTwiceInsteadOfHold )
            {
                result = UpdateSecondPress( isActuated, deltaSeconds, pressTwiceTime, state );
                break;
            }
            if ( isActuated )
            {
                state.heldTime += deltaSeconds;
                if ( state.heldTime + g_timeEpsilon >= holdTimeThreshold )
                {
                    result = ( !state.hasTriggeredWhileHeld || !isOneShot ) ? INPUTTRIGGERSTATE_TRIGGERED : INPUTTRIGGERSTATE_NONE;
                    state.hasTriggeredWhileHeld = true;
                }
                else
                    result = INPUTTRIGGERSTATE_ONGOING;
            }
            else
            {
                state.heldTime = 0.0;
                state.hasTriggeredWhileHeld = false;
            }
            break;
        }
        case INPUTTRIGGER_HOLD_AND_RELEASE:
        {
            if ( isActuated )
            {
                state.heldTime += deltaSeconds;
                result = INPUTTRIGGERSTATE_ONGOING;
            }
            else
            {
                if ( state.wasActuated && state.heldTime + g_timeEpsilon >= holdTimeThreshold )
                    result = INPUTTRIGGERSTATE_TRIGGERED;
                state.heldTime = 0.0;
            }
            break;
        }
        case INPUTTRIGGER_TAP:
        {
            if ( isActuated )
            {
                state.heldTime += deltaSeconds;
                result = ( state.heldTime <= tapReleaseTimeThreshold + g_timeEpsilon ) ? INPUTTRIGGERSTATE_ONGOING : INPUTTRIGGERSTATE_NONE;
            }
            else
            {
                if ( state.wasActuated && state.heldTime <= tapReleaseTimeThreshold + g_timeEpsilon )
                    result = INPUTTRIGGERSTATE_TRIGGERED;
                state.heldTime = 0.0;
            }
            break;
        }
        case INPUTTRIGGER_PULSE:
        {
            if ( isActuated )
            {
                if ( !state.wasActuated )
                {
                    state.pulseCount = 0;
                    state.pulseTimer = 0.0;
                    if ( triggerOnStart )
                    {
                        state.pulseCount = 1;
                        result = INPUTTRIGGERSTATE_TRIGGERED;
                    }
                    else
                    {
                        state.pulseTimer = deltaSeconds;
                        result = INPUTTRIGGERSTATE_ONGOING;
                    }
                }
                else
                {
                    state.pulseTimer += deltaSeconds;
                    result = INPUTTRIGGERSTATE_ONGOING;
                }

                if ( INPUTTRIGGERSTATE_TRIGGERED != result && state.pulseTimer + g_timeEpsilon >= interval )
                {
                    if ( 0 == triggerLimit || state.pulseCount < triggerLimit )
                    {
                        state.pulseTimer -= interval;
                        if ( state.pulseTimer < 0.0 )
                            state.pulseTimer = 0.0;
                        ++state.pulseCount;
                        result = INPUTTRIGGERSTATE_TRIGGERED;
                    }
                    else
                        result = INPUTTRIGGERSTATE_NONE;
                }
                else
                if ( INPUTTRIGGERSTATE_ONGOING == result && 0 != triggerLimit && state.pulseCount >= triggerLimit )
                    result = INPUTTRIGGERSTATE_NONE;
            }
            else
            {
                state.pulseCount = 0;
                state.pulseTimer = 0.0;
            }
            break;
        }
        case INPUTTRIGGER_DOUBLE_PRESS:
        {
            result = UpdateSecondPress( isActuated, deltaSeconds, doublePressTime, state );
            break;
        }
        case INPUTTRIGGER_CHORD_ACTION:
        {
            if ( isActuated && GUCEF_NULL != provider && !chordAction.IsNULLOrEmpty() && provider->IsActionTriggered( chordAction ) )
                result = INPUTTRIGGERSTATE_TRIGGERED;
            break;
        }
        case INPUTTRIGGER_COMBO:
        {
            if ( GUCEF_NULL == provider )
                break;

            bool isCanceled = false;
            for ( size_t i=0; i<comboCancelActions.size() && !isCanceled; ++i )
                isCanceled = provider->HasActionStarted( comboCancelActions[ i ] );
            if ( isCanceled )
            {
                state.comboStep = 0;
                state.comboTimer = 0.0;
                break;
            }

            const UInt32 stepCount = (UInt32) comboSteps.size();
            if ( state.comboStep < stepCount )
            {
                if ( provider->HasActionStarted( comboSteps[ state.comboStep ].actionName ) )
                {
                    ++state.comboStep;
                    state.comboTimer = 0.0;
                }
                else
                if ( state.comboStep > 0 )
                {
                    state.comboTimer += deltaSeconds;
                    if ( state.comboTimer > comboSteps[ state.comboStep ].timeToPress + g_timeEpsilon )
                    {
                        state.comboStep = 0;
                        state.comboTimer = 0.0;
                    }
                }
            }

            if ( 0 == stepCount )
                result = isActuated ? INPUTTRIGGERSTATE_TRIGGERED : INPUTTRIGGERSTATE_NONE;
            else
            if ( 0 == state.comboStep )
                result = INPUTTRIGGERSTATE_NONE;
            else
            if ( state.comboStep < stepCount )
                result = INPUTTRIGGERSTATE_ONGOING;
            else
            if ( isActuated )
            {
                state.comboTimer = 0.0;
                result = INPUTTRIGGERSTATE_TRIGGERED;
            }
            else
            {
                // the sequence is complete, the own input has to follow within the time of the last step
                state.comboTimer += deltaSeconds;
                if ( state.comboTimer > comboSteps[ stepCount - 1 ].timeToPress + g_timeEpsilon )
                {
                    state.comboStep = 0;
                    state.comboTimer = 0.0;
                }
                else
                    result = INPUTTRIGGERSTATE_ONGOING;
            }
            break;
        }
        default:
        {
            break;
        }
    }

    state.wasActuated = isActuated;
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CInputTriggerDefinition::operator==( const CInputTriggerDefinition& other ) const
{GUCEF_TRACE;

    if ( type != other.type || kind != other.kind || actuationThreshold != other.actuationThreshold || releaseThreshold != other.releaseThreshold )
        return false;

    switch ( type )
    {
        case INPUTTRIGGER_HOLD: return holdTimeThreshold == other.holdTimeThreshold && isOneShot == other.isOneShot && holdTimeFromPlayer == other.holdTimeFromPlayer &&
                                       pressTwiceInsteadOfHold == other.pressTwiceInsteadOfHold && pressTwiceTime == other.pressTwiceTime;
        case INPUTTRIGGER_HOLD_AND_RELEASE: return holdTimeThreshold == other.holdTimeThreshold && holdTimeFromPlayer == other.holdTimeFromPlayer;
        case INPUTTRIGGER_DOUBLE_PRESS: return doublePressTime == other.doublePressTime;
        case INPUTTRIGGER_TAP: return tapReleaseTimeThreshold == other.tapReleaseTimeThreshold;
        case INPUTTRIGGER_PULSE: return triggerOnStart == other.triggerOnStart && interval == other.interval && triggerLimit == other.triggerLimit;
        case INPUTTRIGGER_CHORD_ACTION: return chordAction == other.chordAction;
        case INPUTTRIGGER_COMBO:
        {
            if ( comboSteps.size() != other.comboSteps.size() || comboCancelActions.size() != other.comboCancelActions.size() )
                return false;
            for ( size_t i=0; i<comboSteps.size(); ++i )
                if ( comboSteps[ i ].actionName != other.comboSteps[ i ].actionName || comboSteps[ i ].timeToPress != other.comboSteps[ i ].timeToPress )
                    return false;
            for ( size_t i=0; i<comboCancelActions.size(); ++i )
                if ( comboCancelActions[ i ] != other.comboCancelActions[ i ] )
                    return false;
            return true;
        }
        default: return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CInputTriggerDefinition::operator!=( const CInputTriggerDefinition& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
