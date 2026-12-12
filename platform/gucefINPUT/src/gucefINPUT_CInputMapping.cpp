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

#include "gucefINPUT_CInputMapping.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputMapping::CInputMapping( void )
    : actionName()
    , control()
    , modifiers()
    , triggers()
    , mappableName()
    , displayName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputMapping::CInputMapping( const CString& action, const CInputControlPath& controlPath )
    : actionName( action )
    , control( controlPath )
    , modifiers()
    , triggers()
    , mappableName()
    , displayName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CInputMapping::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CInputMapping parsed;
    parsed.actionName = CInputConfigSupport::ReadString( node, "action" );
    if ( parsed.actionName.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputMapping: a mapping names no action" );
        return false;
    }

    const CString controlText = CInputConfigSupport::ReadString( node, "control" );
    if ( !parsed.control.Parse( controlText ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputMapping: the mapping of action \"" << parsed.actionName << "\" has the control path \"" << controlText << "\" which is not valid" );
        return false;
    }

    parsed.mappableName = CInputConfigSupport::ReadString( node, "mappableName" );
    parsed.displayName = CInputConfigSupport::ReadString( node, "displayName" );

    const CORE::CDataNode* modifiersNode = node.FindChild( "modifiers" );
    if ( GUCEF_NULL != modifiersNode )
    {
        for ( CORE::CDataNode::const_iterator i = modifiersNode->ConstBegin(); i != modifiersNode->ConstEnd(); ++i )
        {
            CInputModifierDefinition modifier;
            if ( !modifier.Deserialize( *(*i) ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputMapping: the mapping of action \"" << parsed.actionName << "\" has a modifier that cannot be read" );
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
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputMapping: the mapping of action \"" << parsed.actionName << "\" has a trigger that cannot be read" );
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
CInputMapping::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( actionName.IsNULLOrEmpty() || !control.IsValid() )
        return false;

    if ( !node.SetAttribute( "action", actionName ) || !node.SetAttribute( "control", control.GetPath() ) ||
         !CInputConfigSupport::WriteString( node, "mappableName", mappableName ) ||
         !CInputConfigSupport::WriteString( node, "displayName", displayName ) )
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
CInputMapping::operator==( const CInputMapping& other ) const
{GUCEF_TRACE;

    if ( actionName != other.actionName || control != other.control || mappableName != other.mappableName ||
         displayName != other.displayName || modifiers.size() != other.modifiers.size() || triggers.size() != other.triggers.size() )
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
CInputMapping::operator!=( const CInputMapping& other ) const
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
