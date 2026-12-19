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

#include "gucefINPUT_CInputActionDefinition.h"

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

const char* const g_valueTypeNames[] = { "bool", "axis1D", "axis2D", "axis3D" };

const char* const g_accumulationNames[] = { "highestAbsolute", "cumulative" };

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

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputActionDefinition::CInputActionDefinition( void )
    : name()
    , valueType( INPUTVALUETYPE_BOOL )
    , consumeInput( true )
    , triggerWhenPaused( false )
    , reserveAllMappings( false )
    , accumulation( INPUTACCUMULATION_HIGHEST_ABSOLUTE )
    , description()
    , modifiers()
    , triggers()
    , isRemappable( true )
    , isConsequential( false )
    , isHidden( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputActionDefinition::CInputActionDefinition( const CString& actionName, const TInputValueType type )
    : name( actionName )
    , valueType( type )
    , consumeInput( true )
    , triggerWhenPaused( false )
    , reserveAllMappings( false )
    , accumulation( INPUTACCUMULATION_HIGHEST_ABSOLUTE )
    , description()
    , modifiers()
    , triggers()
    , isRemappable( true )
    , isConsequential( false )
    , isHidden( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CString
CInputActionDefinition::ValueTypeToString( const TInputValueType valueType )
{GUCEF_TRACE;

    if ( valueType < 0 || valueType > INPUTVALUETYPE_AXIS3D )
        return CString::Empty;
    return g_valueTypeNames[ valueType ];
}

/*-------------------------------------------------------------------------*/

bool
CInputActionDefinition::StringToValueType( const CString& text, TInputValueType& valueType )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !StringToIndex( text, g_valueTypeNames, 4, index ) )
        return false;
    valueType = (TInputValueType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CInputActionDefinition::AccumulationToString( const TInputAccumulationBehavior accumulation )
{GUCEF_TRACE;

    if ( accumulation < 0 || accumulation > INPUTACCUMULATION_CUMULATIVE )
        return CString::Empty;
    return g_accumulationNames[ accumulation ];
}

/*-------------------------------------------------------------------------*/

bool
CInputActionDefinition::StringToAccumulation( const CString& text, TInputAccumulationBehavior& accumulation )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !StringToIndex( text, g_accumulationNames, 2, index ) )
        return false;
    accumulation = (TInputAccumulationBehavior) index;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputActionDefinition::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CInputActionDefinition parsed;
    parsed.name = CInputConfigSupport::ReadString( node, "name" );
    if ( parsed.name.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputActionDefinition: an action has no name" );
        return false;
    }

    const CString valueTypeName = CInputConfigSupport::ReadString( node, "valueType" );
    if ( !valueTypeName.IsNULLOrEmpty() && !StringToValueType( valueTypeName, parsed.valueType ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputActionDefinition: action \"" << parsed.name << "\": the value type \"" << valueTypeName << "\" is not known" );
        return false;
    }
    const CString accumulationName = CInputConfigSupport::ReadString( node, "accumulation" );
    if ( !accumulationName.IsNULLOrEmpty() && !StringToAccumulation( accumulationName, parsed.accumulation ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputActionDefinition: action \"" << parsed.name << "\": the accumulation \"" << accumulationName << "\" is not known" );
        return false;
    }

    parsed.consumeInput = CInputConfigSupport::ReadBool( node, "consumeInput", parsed.consumeInput );
    parsed.triggerWhenPaused = CInputConfigSupport::ReadBool( node, "triggerWhenPaused", parsed.triggerWhenPaused );
    parsed.reserveAllMappings = CInputConfigSupport::ReadBool( node, "reserveAllMappings", parsed.reserveAllMappings );
    parsed.description = CInputConfigSupport::ReadString( node, "description" );
    parsed.isRemappable = CInputConfigSupport::ReadBool( node, "remappable", parsed.isRemappable );
    parsed.isConsequential = CInputConfigSupport::ReadBool( node, "consequential", parsed.isConsequential );
    parsed.isHidden = CInputConfigSupport::ReadBool( node, "hidden", parsed.isHidden );

    const CORE::CDataNode* modifiersNode = node.FindChild( "modifiers" );
    if ( GUCEF_NULL != modifiersNode )
    {
        for ( CORE::CDataNode::const_iterator i = modifiersNode->ConstBegin(); i != modifiersNode->ConstEnd(); ++i )
        {
            CInputModifierDefinition modifier;
            if ( !modifier.Deserialize( *(*i) ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputActionDefinition: action \"" << parsed.name << "\": a modifier cannot be read" );
                return false;
            }
            parsed.modifiers.push_back( modifier );
        }
    }
    const CORE::CDataNode* triggersNode = node.FindChild( "triggers" );
    if ( GUCEF_NULL != triggersNode )
    {
        for ( CORE::CDataNode::const_iterator i = triggersNode->ConstBegin(); i != triggersNode->ConstEnd(); ++i )
        {
            CInputTriggerDefinition trigger;
            if ( !trigger.Deserialize( *(*i) ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputActionDefinition: action \"" << parsed.name << "\": a trigger cannot be read" );
                return false;
            }
            parsed.triggers.push_back( trigger );
        }
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputActionDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return false;

    const CInputActionDefinition d;
    if ( !node.SetAttribute( "name", name ) ||
         ( valueType != d.valueType && !node.SetAttribute( "valueType", ValueTypeToString( valueType ) ) ) ||
         !CInputConfigSupport::WriteBool( node, "consumeInput", consumeInput, d.consumeInput ) ||
         !CInputConfigSupport::WriteBool( node, "triggerWhenPaused", triggerWhenPaused, d.triggerWhenPaused ) ||
         !CInputConfigSupport::WriteBool( node, "reserveAllMappings", reserveAllMappings, d.reserveAllMappings ) ||
         ( accumulation != d.accumulation && !node.SetAttribute( "accumulation", AccumulationToString( accumulation ) ) ) ||
         !CInputConfigSupport::WriteString( node, "description", description ) ||
         !CInputConfigSupport::WriteBool( node, "remappable", isRemappable, d.isRemappable ) ||
         !CInputConfigSupport::WriteBool( node, "consequential", isConsequential, d.isConsequential ) ||
         !CInputConfigSupport::WriteBool( node, "hidden", isHidden, d.isHidden ) )
        return false;

    if ( !modifiers.empty() )
    {
        CORE::CDataNode* modifiersNode = node.AddChild( "modifiers", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == modifiersNode )
            return false;
        for ( size_t i=0; i<modifiers.size(); ++i )
        {
            CORE::CDataNode* modifierNode = modifiersNode->AddChild( "modifier", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == modifierNode || !modifiers[ i ].Serialize( *modifierNode ) )
                return false;
        }
    }
    if ( !triggers.empty() )
    {
        CORE::CDataNode* triggersNode = node.AddChild( "triggers", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == triggersNode )
            return false;
        for ( size_t i=0; i<triggers.size(); ++i )
        {
            CORE::CDataNode* triggerNode = triggersNode->AddChild( "trigger", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == triggerNode || !triggers[ i ].Serialize( *triggerNode ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputActionDefinition::operator==( const CInputActionDefinition& other ) const
{GUCEF_TRACE;

    if ( name != other.name || valueType != other.valueType || consumeInput != other.consumeInput ||
         triggerWhenPaused != other.triggerWhenPaused || reserveAllMappings != other.reserveAllMappings ||
         accumulation != other.accumulation || description != other.description ||
         isRemappable != other.isRemappable || isConsequential != other.isConsequential || isHidden != other.isHidden ||
         modifiers.size() != other.modifiers.size() || triggers.size() != other.triggers.size() )
        return false;

    for ( size_t i=0; i<modifiers.size(); ++i )
        if ( modifiers[ i ] != other.modifiers[ i ] )
            return false;
    for ( size_t i=0; i<triggers.size(); ++i )
        if ( triggers[ i ] != other.triggers[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputActionDefinition::operator!=( const CInputActionDefinition& other ) const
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
