/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefGUI_CGuiChoreographyStep.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGuiChoreographyStep::CGuiChoreographyStep( void )
    : CORE::CIDataNodeSerializable()
    , m_type( STEP_NONE )
    , m_target()
    , m_secondaryTarget()
    , m_text()
    , m_value()
    , m_delta( 0 )
    , m_keyCode( INPUT::KEYCODE_UNASSIGNED )
    , m_modifiers( 0 )
    , m_replaceExisting( false )
    , m_durationMs( 0 )
    , m_timeoutMs( 0 )
    , m_callbackId()
    , m_conditionKind( WAITCOND_TARGET_VISIBLE )
    , m_conditionParam()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiChoreographyStep::CGuiChoreographyStep( TStepType type )
    : CORE::CIDataNodeSerializable()
    , m_type( type )
    , m_target()
    , m_secondaryTarget()
    , m_text()
    , m_value()
    , m_delta( 0 )
    , m_keyCode( INPUT::KEYCODE_UNASSIGNED )
    , m_modifiers( 0 )
    , m_replaceExisting( false )
    , m_durationMs( 0 )
    , m_timeoutMs( 0 )
    , m_callbackId()
    , m_conditionKind( WAITCOND_TARGET_VISIBLE )
    , m_conditionParam()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiChoreographyStep::CGuiChoreographyStep( const CGuiChoreographyStep& src )
    : CORE::CIDataNodeSerializable( src )
    , m_type( src.m_type )
    , m_target( src.m_target )
    , m_secondaryTarget( src.m_secondaryTarget )
    , m_text( src.m_text )
    , m_value( src.m_value )
    , m_delta( src.m_delta )
    , m_keyCode( src.m_keyCode )
    , m_modifiers( src.m_modifiers )
    , m_replaceExisting( src.m_replaceExisting )
    , m_durationMs( src.m_durationMs )
    , m_timeoutMs( src.m_timeoutMs )
    , m_callbackId( src.m_callbackId )
    , m_conditionKind( src.m_conditionKind )
    , m_conditionParam( src.m_conditionParam )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiChoreographyStep::~CGuiChoreographyStep()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiChoreographyStep&
CGuiChoreographyStep::operator=( const CGuiChoreographyStep& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_type = src.m_type;
        m_target = src.m_target;
        m_secondaryTarget = src.m_secondaryTarget;
        m_text = src.m_text;
        m_value = src.m_value;
        m_delta = src.m_delta;
        m_keyCode = src.m_keyCode;
        m_modifiers = src.m_modifiers;
        m_replaceExisting = src.m_replaceExisting;
        m_durationMs = src.m_durationMs;
        m_timeoutMs = src.m_timeoutMs;
        m_callbackId = src.m_callbackId;
        m_conditionKind = src.m_conditionKind;
        m_conditionParam = src.m_conditionParam;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CGuiChoreographyStep::operator==( const CGuiChoreographyStep& other ) const
{GUCEF_TRACE;

    return m_type == other.m_type &&
           m_target == other.m_target &&
           m_secondaryTarget == other.m_secondaryTarget &&
           m_text == other.m_text &&
           m_value == other.m_value &&
           m_delta == other.m_delta &&
           m_keyCode == other.m_keyCode &&
           m_modifiers == other.m_modifiers &&
           m_replaceExisting == other.m_replaceExisting &&
           m_durationMs == other.m_durationMs &&
           m_timeoutMs == other.m_timeoutMs &&
           m_callbackId == other.m_callbackId &&
           m_conditionKind == other.m_conditionKind &&
           m_conditionParam == other.m_conditionParam;
}

/*-------------------------------------------------------------------------*/

bool
CGuiChoreographyStep::operator!=( const CGuiChoreographyStep& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

CString
CGuiChoreographyStep::StepTypeToString( TStepType type )
{GUCEF_TRACE;

    switch ( type )
    {
        case STEP_MOVE_TO:      return "MoveTo";
        case STEP_CLICK:        return "Click";
        case STEP_DOUBLE_CLICK: return "DoubleClick";
        case STEP_RIGHT_CLICK:  return "RightClick";
        case STEP_DRAG:         return "Drag";
        case STEP_WHEEL:        return "Wheel";
        case STEP_TYPE_TEXT:    return "TypeText";
        case STEP_SET_VALUE:    return "SetValue";
        case STEP_KEY_PRESS:    return "KeyPress";
        case STEP_WAIT_FOR:     return "WaitFor";
        case STEP_PAUSE:        return "Pause";
        case STEP_ANNOTATE:     return "Annotate";
        case STEP_INVOKE:       return "Invoke";
        case STEP_NONE:
        default:                return "None";
    }
}

/*-------------------------------------------------------------------------*/

CGuiChoreographyStep::TStepType
CGuiChoreographyStep::StringToStepType( const CString& text )
{GUCEF_TRACE;

    if ( text == "MoveTo" )      return STEP_MOVE_TO;
    if ( text == "Click" )       return STEP_CLICK;
    if ( text == "DoubleClick" ) return STEP_DOUBLE_CLICK;
    if ( text == "RightClick" )  return STEP_RIGHT_CLICK;
    if ( text == "Drag" )        return STEP_DRAG;
    if ( text == "Wheel" )       return STEP_WHEEL;
    if ( text == "TypeText" )    return STEP_TYPE_TEXT;
    if ( text == "SetValue" )    return STEP_SET_VALUE;
    if ( text == "KeyPress" )    return STEP_KEY_PRESS;
    if ( text == "WaitFor" )     return STEP_WAIT_FOR;
    if ( text == "Pause" )       return STEP_PAUSE;
    if ( text == "Annotate" )    return STEP_ANNOTATE;
    if ( text == "Invoke" )      return STEP_INVOKE;
    return STEP_NONE;
}

/*-------------------------------------------------------------------------*/

CString
CGuiChoreographyStep::WaitConditionToString( TWaitCondition condition )
{GUCEF_TRACE;

    switch ( condition )
    {
        case WAITCOND_FORM_OPEN:      return "FormOpen";
        case WAITCOND_CUSTOM:         return "Custom";
        case WAITCOND_TARGET_VISIBLE:
        default:                      return "TargetVisible";
    }
}

/*-------------------------------------------------------------------------*/

CGuiChoreographyStep::TWaitCondition
CGuiChoreographyStep::StringToWaitCondition( const CString& text )
{GUCEF_TRACE;

    if ( text == "FormOpen" ) return WAITCOND_FORM_OPEN;
    if ( text == "Custom" )   return WAITCOND_CUSTOM;
    return WAITCOND_TARGET_VISIBLE;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetType( TStepType type )
{GUCEF_TRACE;

    m_type = type;
}

/*-------------------------------------------------------------------------*/

CGuiChoreographyStep::TStepType
CGuiChoreographyStep::GetType( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetTarget( const CGuiTarget& target )
{GUCEF_TRACE;

    m_target = target;
}

/*-------------------------------------------------------------------------*/

const CGuiTarget&
CGuiChoreographyStep::GetTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetSecondaryTarget( const CGuiTarget& target )
{GUCEF_TRACE;

    m_secondaryTarget = target;
}

/*-------------------------------------------------------------------------*/

const CGuiTarget&
CGuiChoreographyStep::GetSecondaryTarget( void ) const
{GUCEF_TRACE;

    return m_secondaryTarget;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetText( const CString& text )
{GUCEF_TRACE;

    m_text = text;
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiChoreographyStep::GetText( void ) const
{GUCEF_TRACE;

    return m_text;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetValue( const CString& value )
{GUCEF_TRACE;

    m_value = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiChoreographyStep::GetValue( void ) const
{GUCEF_TRACE;

    return m_value;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetDelta( Int32 delta )
{GUCEF_TRACE;

    m_delta = delta;
}

/*-------------------------------------------------------------------------*/

Int32
CGuiChoreographyStep::GetDelta( void ) const
{GUCEF_TRACE;

    return m_delta;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetKeyCode( INPUT::KeyCode keyCode )
{GUCEF_TRACE;

    m_keyCode = keyCode;
}

/*-------------------------------------------------------------------------*/

INPUT::KeyCode
CGuiChoreographyStep::GetKeyCode( void ) const
{GUCEF_TRACE;

    return m_keyCode;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetModifiers( UInt32 modifiers )
{GUCEF_TRACE;

    m_modifiers = modifiers;
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiChoreographyStep::GetModifiers( void ) const
{GUCEF_TRACE;

    return m_modifiers;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetReplaceExisting( bool replaceExisting )
{GUCEF_TRACE;

    m_replaceExisting = replaceExisting;
}

/*-------------------------------------------------------------------------*/

bool
CGuiChoreographyStep::GetReplaceExisting( void ) const
{GUCEF_TRACE;

    return m_replaceExisting;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetDurationMs( UInt32 durationMs )
{GUCEF_TRACE;

    m_durationMs = durationMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiChoreographyStep::GetDurationMs( void ) const
{GUCEF_TRACE;

    return m_durationMs;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetTimeoutMs( UInt32 timeoutMs )
{GUCEF_TRACE;

    m_timeoutMs = timeoutMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiChoreographyStep::GetTimeoutMs( void ) const
{GUCEF_TRACE;

    return m_timeoutMs;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetCallbackId( const CString& callbackId )
{GUCEF_TRACE;

    m_callbackId = callbackId;
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiChoreographyStep::GetCallbackId( void ) const
{GUCEF_TRACE;

    return m_callbackId;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetConditionKind( TWaitCondition conditionKind )
{GUCEF_TRACE;

    m_conditionKind = conditionKind;
}

/*-------------------------------------------------------------------------*/

CGuiChoreographyStep::TWaitCondition
CGuiChoreographyStep::GetConditionKind( void ) const
{GUCEF_TRACE;

    return m_conditionKind;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::SetConditionParam( const CString& conditionParam )
{GUCEF_TRACE;

    m_conditionParam = conditionParam;
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiChoreographyStep::GetConditionParam( void ) const
{GUCEF_TRACE;

    return m_conditionParam;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreographyStep::Clear( void )
{GUCEF_TRACE;

    m_type = STEP_NONE;
    m_target.Clear();
    m_secondaryTarget.Clear();
    m_text.Clear();
    m_value.Clear();
    m_delta = 0;
    m_keyCode = INPUT::KEYCODE_UNASSIGNED;
    m_modifiers = 0;
    m_replaceExisting = false;
    m_durationMs = 0;
    m_timeoutMs = 0;
    m_callbackId.Clear();
    m_conditionKind = WAITCOND_TARGET_VISIBLE;
    m_conditionParam.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CGuiChoreographyStep::Serialize( CORE::CDataNode& domRootNode                        ,
                                 const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "type", StepTypeToString( m_type ) );

    if ( m_target.GetKind() != CGuiTarget::TARGETKIND_NONE )
    {
        CORE::CDataNode* targetNode = domRootNode.AddChild( "Target" );
        if ( GUCEF_NULL == targetNode || !m_target.Serialize( *targetNode, settings ) )
            return false;
    }

    if ( m_secondaryTarget.GetKind() != CGuiTarget::TARGETKIND_NONE )
    {
        CORE::CDataNode* secondaryNode = domRootNode.AddChild( "SecondaryTarget" );
        if ( GUCEF_NULL == secondaryNode || !m_secondaryTarget.Serialize( *secondaryNode, settings ) )
            return false;
    }

    if ( !m_text.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "text", m_text );
    if ( !m_value.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "value", m_value );
    domRootNode.SetAttribute( "delta", m_delta );
    domRootNode.SetAttribute( "keyCode", (Int32) m_keyCode );
    domRootNode.SetAttribute( "modifiers", m_modifiers );
    domRootNode.SetAttribute( "replaceExisting", m_replaceExisting );
    domRootNode.SetAttribute( "durationMs", m_durationMs );
    domRootNode.SetAttribute( "timeoutMs", m_timeoutMs );
    if ( !m_callbackId.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "callbackId", m_callbackId );
    domRootNode.SetAttribute( "conditionKind", WaitConditionToString( m_conditionKind ) );
    if ( !m_conditionParam.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "conditionParam", m_conditionParam );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiChoreographyStep::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                   const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    Clear();
    m_type = StringToStepType( domRootNode.GetAttributeValueOrChildValueByName( "type" ).AsString( "None", true ) );

    const CORE::CDataNode* targetNode = domRootNode.FindChild( "Target" );
    if ( GUCEF_NULL != targetNode && !m_target.Deserialize( *targetNode, settings ) )
        return false;

    const CORE::CDataNode* secondaryNode = domRootNode.FindChild( "SecondaryTarget" );
    if ( GUCEF_NULL != secondaryNode && !m_secondaryTarget.Deserialize( *secondaryNode, settings ) )
        return false;

    m_text = domRootNode.GetAttributeValueOrChildValueByName( "text" ).AsString( CString::Empty, true );
    m_value = domRootNode.GetAttributeValueOrChildValueByName( "value" ).AsString( CString::Empty, true );
    m_delta = domRootNode.GetAttributeValueOrChildValueByName( "delta" ).AsInt32( 0, true );
    m_keyCode = (INPUT::KeyCode) domRootNode.GetAttributeValueOrChildValueByName( "keyCode" ).AsInt32( (Int32) INPUT::KEYCODE_UNASSIGNED, true );
    m_modifiers = domRootNode.GetAttributeValueOrChildValueByName( "modifiers" ).AsUInt32( 0, true );
    m_replaceExisting = domRootNode.GetAttributeValueOrChildValueByName( "replaceExisting" ).AsBool( false, true );
    m_durationMs = domRootNode.GetAttributeValueOrChildValueByName( "durationMs" ).AsUInt32( 0, true );
    m_timeoutMs = domRootNode.GetAttributeValueOrChildValueByName( "timeoutMs" ).AsUInt32( 0, true );
    m_callbackId = domRootNode.GetAttributeValueOrChildValueByName( "callbackId" ).AsString( CString::Empty, true );
    m_conditionKind = StringToWaitCondition( domRootNode.GetAttributeValueOrChildValueByName( "conditionKind" ).AsString( "TargetVisible", true ) );
    m_conditionParam = domRootNode.GetAttributeValueOrChildValueByName( "conditionParam" ).AsString( CString::Empty, true );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CGuiChoreographyStep::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CGuiChoreographyStep( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGuiChoreographyStep::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::GUI::CGuiChoreographyStep";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
