/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#include "gucefBEHAVETREE_CBehaveEnumNames.h"
#define GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */


#include "gucefBEHAVETREE_CBehaviorTreeDecoratorDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBehaviorTreeDecoratorDefinition::CBehaviorTreeDecoratorDefinition( void )
    : m_decoratorType( BTDECORATORTYPE_BLACKBOARD )
    , m_name()
    , m_className()
    , m_flowAbortMode( BTFLOWABORT_NONE )
    , m_conditionInverted( false )
    , m_observerNotify( BTOBSERVERNOTIFY_ON_RESULT_CHANGE )
    , m_condition()
    , m_parameters( CString( "parameters" ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaviorTreeDecoratorDefinition::CBehaviorTreeDecoratorDefinition( const TBehaviorTreeDecoratorType decoratorType )
    : m_decoratorType( decoratorType )
    , m_name()
    , m_className()
    , m_flowAbortMode( BTFLOWABORT_NONE )
    , m_conditionInverted( false )
    , m_observerNotify( BTOBSERVERNOTIFY_ON_RESULT_CHANGE )
    , m_condition()
    , m_parameters( CString( "parameters" ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDecoratorDefinition::IsCondition( void ) const
{GUCEF_TRACE;

    return BTDECORATORTYPE_BLACKBOARD == m_decoratorType || BTDECORATORTYPE_EXTERNAL == m_decoratorType ||
           BTDECORATORTYPE_COOLDOWN == m_decoratorType || BTDECORATORTYPE_CHANCE == m_decoratorType ||
           BTDECORATORTYPE_RUN_LIMIT == m_decoratorType;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeDecoratorType
CBehaviorTreeDecoratorDefinition::GetDecoratorType( void ) const
{GUCEF_TRACE;

    return m_decoratorType;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorDefinition::SetDecoratorType( const TBehaviorTreeDecoratorType value )
{GUCEF_TRACE;

    m_decoratorType = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaviorTreeDecoratorDefinition::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorDefinition::SetName( const CString& value )
{GUCEF_TRACE;

    m_name = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaviorTreeDecoratorDefinition::GetClassName( void ) const
{GUCEF_TRACE;

    return m_className;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorDefinition::SetClassName( const CString& value )
{GUCEF_TRACE;

    m_className = value;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeFlowAbortMode
CBehaviorTreeDecoratorDefinition::GetFlowAbortMode( void ) const
{GUCEF_TRACE;

    return m_flowAbortMode;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorDefinition::SetFlowAbortMode( const TBehaviorTreeFlowAbortMode value )
{GUCEF_TRACE;

    m_flowAbortMode = value;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDecoratorDefinition::IsConditionInverted( void ) const
{GUCEF_TRACE;

    return m_conditionInverted;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorDefinition::SetConditionInverted( const bool value )
{GUCEF_TRACE;

    m_conditionInverted = value;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeObserverNotify
CBehaviorTreeDecoratorDefinition::GetObserverNotify( void ) const
{GUCEF_TRACE;

    return m_observerNotify;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorDefinition::SetObserverNotify( const TBehaviorTreeObserverNotify value )
{GUCEF_TRACE;

    m_observerNotify = value;
}

/*-------------------------------------------------------------------------*/

const CBlackboardCondition&
CBehaviorTreeDecoratorDefinition::GetCondition( void ) const
{GUCEF_TRACE;

    return m_condition;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorDefinition::SetCondition( const CBlackboardCondition& value )
{GUCEF_TRACE;

    m_condition = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CBehaviorTreeDecoratorDefinition::GetParameters( void ) const
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorDefinition::SetParameters( const CORE::CDataNode& value )
{GUCEF_TRACE;

    m_parameters = value;
    m_parameters.SetName( "parameters" );
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorDefinition::SetParameter( const CString& name, const CString& value )
{GUCEF_TRACE;

    m_parameters.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorDefinition::SetParameter( const CString& name, const char* value )
{GUCEF_TRACE;

    m_parameters.SetAttribute( name, CString( value ) );
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorDefinition::SetParameter( const CString& name, const Float32 value )
{GUCEF_TRACE;

    m_parameters.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorDefinition::SetParameter( const CString& name, const bool value )
{GUCEF_TRACE;

    m_parameters.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDecoratorDefinition::Validate( CString& problem ) const
{GUCEF_TRACE;

    const CString typeName = CBehaveEnumNames::ToString( m_decoratorType );
    if ( BTDECORATORTYPE_EXTERNAL == m_decoratorType && m_className.IsNULLOrEmpty() )
    {
        problem = "an external decorator without a class name";
        return false;
    }
    if ( BTDECORATORTYPE_BLACKBOARD == m_decoratorType && m_condition.GetKeyName().IsNULLOrEmpty() )
    {
        problem = "a blackboard decorator without a key";
        return false;
    }
    if ( BTDECORATORTYPE_FORCE_RESULT == m_decoratorType )
    {
        const CString result = CBehaveConfigSupport::ReadString( m_parameters, "result", "succeeded" );
        if ( result != "succeeded" && result != "failed" )
        {
            problem = "a " + typeName + " decorator with the unknown result \"" + result + "\"";
            return false;
        }
    }
    if ( BTDECORATORTYPE_RUN_LIMIT == m_decoratorType )
    {
        TBehaviorTreeRunCountMode countMode = BTRUNCOUNT_ALL;
        const CString countModeName = CBehaveConfigSupport::ReadString( m_parameters, "counts", "all" );
        if ( !CBehaveEnumNames::FromString( countModeName, countMode ) )
        {
            problem = "a " + typeName + " decorator that counts the unknown runs \"" + countModeName + "\"";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDecoratorDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( !node.SetAttribute( "type", CBehaveEnumNames::ToString( m_decoratorType ) ) ||
         !CBehaveConfigSupport::WriteString( node, "name", m_name ) ||
         !CBehaveConfigSupport::WriteString( node, "class", m_className ) ||
         !CBehaveConfigSupport::WriteText( node, "flowAbortMode", CBehaveEnumNames::ToString( m_flowAbortMode ), "none" ) ||
         !CBehaveConfigSupport::WriteBool( node, "inverse", m_conditionInverted, false ) ||
         !CBehaveConfigSupport::WriteText( node, "notify", CBehaveEnumNames::ToString( m_observerNotify ), "onResultChange" ) )
        return false;

    if ( BTDECORATORTYPE_BLACKBOARD == m_decoratorType )
    {
        CORE::CDataNode* parameters = node.AddChild( "parameters", GUCEF_DATATYPE_OBJECT );
        return GUCEF_NULL != parameters && m_condition.Serialize( *parameters );
    }
    if ( BTDECORATORTYPE_REPEAT == m_decoratorType && !m_condition.GetKeyName().IsNULLOrEmpty() )
    {
        CORE::CDataNode* condition = node.AddChild( "condition", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == condition || !m_condition.Serialize( *condition ) )
            return false;
    }
    return CBehaveConfigSupport::WriteTree( node, "parameters", m_parameters );
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDecoratorDefinition::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    TBehaviorTreeDecoratorType decoratorType = BTDECORATORTYPE_BLACKBOARD;
    const CString typeName = CBehaveConfigSupport::ReadString( node, "type", "blackboard" );
    TBehaviorTreeFlowAbortMode flowAbortMode = BTFLOWABORT_NONE;
    const CString abortName = CBehaveConfigSupport::ReadString( node, "flowAbortMode", "none" );
    TBehaviorTreeObserverNotify observerNotify = BTOBSERVERNOTIFY_ON_RESULT_CHANGE;
    const CString notifyName = CBehaveConfigSupport::ReadString( node, "notify", "onResultChange" );
    if ( !CBehaveEnumNames::FromString( typeName, decoratorType ) || !CBehaveEnumNames::FromString( abortName, flowAbortMode ) ||
         !CBehaveEnumNames::FromString( notifyName, observerNotify ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaviorTreeDecoratorDefinition: the type \"" << typeName << "\", flow abort mode \"" << abortName << "\" or notification \"" << notifyName << "\" is not known" );
        return false;
    }

    CBlackboardCondition condition;
    CORE::CDataNode parameters( "parameters" );
    CBehaveConfigSupport::ReadTree( node, "parameters", parameters );
    if ( BTDECORATORTYPE_BLACKBOARD == decoratorType && !condition.Deserialize( parameters ) )
        return false;
    const CORE::CDataNode* conditionNode = BTDECORATORTYPE_REPEAT == decoratorType ? node.FindChild( "condition" ) : GUCEF_NULL;
    if ( GUCEF_NULL != conditionNode && !condition.Deserialize( *conditionNode ) )
        return false;

    m_decoratorType = decoratorType;
    m_flowAbortMode = flowAbortMode;
    m_observerNotify = observerNotify;
    m_name = CBehaveConfigSupport::ReadString( node, "name" );
    m_className = CBehaveConfigSupport::ReadString( node, "class" );
    m_conditionInverted = CBehaveConfigSupport::ReadBool( node, "inverse", false );
    m_condition = condition;
    m_parameters = parameters;
    if ( BTDECORATORTYPE_BLACKBOARD == decoratorType )
        m_parameters.Clear();
    m_parameters.SetName( "parameters" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDecoratorDefinition::operator==( const CBehaviorTreeDecoratorDefinition& other ) const
{GUCEF_TRACE;

    return m_decoratorType == other.m_decoratorType && m_name == other.m_name && m_className == other.m_className &&
           m_flowAbortMode == other.m_flowAbortMode && m_conditionInverted == other.m_conditionInverted &&
           m_observerNotify == other.m_observerNotify && m_condition == other.m_condition && m_parameters == other.m_parameters;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDecoratorDefinition::operator!=( const CBehaviorTreeDecoratorDefinition& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
