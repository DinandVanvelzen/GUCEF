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


#include "gucefBEHAVETREE_CBehaviorTreeNodeDefinition.h"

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

/**
 *  Reads one operation of the list at the position and the operations that belong to it.
 *  @return false when the list is not well formed
 */
static bool
EvaluateLogic( const CBehaviorTreeNodeDefinition::TDecoratorOpVector& operations ,
               const CBehaviorTreeNodeDefinition::TResultVector& results         ,
               size_t& position                                                   ,
               bool& result                                                       )
{GUCEF_TRACE;

    if ( position >= operations.size() )
        return false;
    const CBehaviorTreeDecoratorOp& operation = operations[ position ];
    ++position;

    switch ( operation.GetOperation() )
    {
        case BTDECORATORLOGIC_TEST:
        {
            if ( operation.GetNumber() >= results.size() )
                return false;
            result = 0 != results[ operation.GetNumber() ];
            return true;
        }
        case BTDECORATORLOGIC_NOT:
        {
            bool operand = false;
            if ( !EvaluateLogic( operations, results, position, operand ) )
                return false;
            result = !operand;
            return true;
        }
        case BTDECORATORLOGIC_AND:
        case BTDECORATORLOGIC_OR:
        {
            const bool isAnd = BTDECORATORLOGIC_AND == operation.GetOperation();
            bool combined = isAnd;
            for ( UInt32 i=0; i<operation.GetNumber(); ++i )
            {
                bool operand = false;
                if ( !EvaluateLogic( operations, results, position, operand ) )
                    return false;
                combined = isAnd ? ( combined && operand ) : ( combined || operand );
            }
            result = combined;
            return true;
        }
        default:
        {
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

CBehaviorTreeNodeDefinition::CBehaviorTreeNodeDefinition( void )
    : m_nodeType( BTNODETYPE_SELECTOR )
    , m_name()
    , m_className()
    , m_parameters( CString( "parameters" ) )
    , m_weight( 1.0f )
    , m_children()
    , m_decorators()
    , m_decoratorOps()
    , m_services()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaviorTreeNodeDefinition::CBehaviorTreeNodeDefinition( const TBehaviorTreeNodeType nodeType, const CString& name )
    : m_nodeType( nodeType )
    , m_name( name )
    , m_className()
    , m_parameters( CString( "parameters" ) )
    , m_weight( 1.0f )
    , m_children()
    , m_decorators()
    , m_decoratorOps()
    , m_services()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaviorTreeNodeDefinition::CBehaviorTreeNodeDefinition( const CBehaviorTreeNodeDefinition& src )
    : m_nodeType( src.m_nodeType )
    , m_name()
    , m_className()
    , m_parameters( CString( "parameters" ) )
    , m_weight( 1.0f )
    , m_children()
    , m_decorators()
    , m_decoratorOps()
    , m_services()
{GUCEF_TRACE;

    CopyFrom( src );
}

/*-------------------------------------------------------------------------*/

CBehaviorTreeNodeDefinition::~CBehaviorTreeNodeDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaviorTreeNodeDefinition&
CBehaviorTreeNodeDefinition::operator=( const CBehaviorTreeNodeDefinition& src )
{GUCEF_TRACE;

    if ( this != &src )
        CopyFrom( src );
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::CopyFrom( const CBehaviorTreeNodeDefinition& src )
{GUCEF_TRACE;

    TChildVector children;
    for ( size_t i=0; i<src.m_children.size(); ++i )
    {
        if ( src.m_children[ i ].IsNULL() )
            children.push_back( TBehaviorTreeNodeDefinitionNoLockPtr() );
        else
            children.push_back( TBehaviorTreeNodeDefinitionNoLockPtr( GUCEF_NEW CBehaviorTreeNodeDefinition( *src.m_children[ i ].GetPointer() ) ) );
    }

    m_nodeType = src.m_nodeType;
    m_name = src.m_name;
    m_className = src.m_className;
    m_parameters = src.m_parameters;
    m_weight = src.m_weight;
    m_children = children;
    m_decorators = src.m_decorators;
    m_decoratorOps = src.m_decoratorOps;
    m_services = src.m_services;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaviorTreeNodeDefinition::Make( const TBehaviorTreeNodeType nodeType, const CString& name )
{GUCEF_TRACE;

    return TBehaviorTreeNodeDefinitionNoLockPtr( GUCEF_NEW CBehaviorTreeNodeDefinition( nodeType, name ) );
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeType
CBehaviorTreeNodeDefinition::GetNodeType( void ) const
{GUCEF_TRACE;

    return m_nodeType;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::SetNodeType( const TBehaviorTreeNodeType nodeType )
{GUCEF_TRACE;

    m_nodeType = nodeType;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaviorTreeNodeDefinition::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::SetName( const CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaviorTreeNodeDefinition::GetClassName( void ) const
{GUCEF_TRACE;

    return m_className;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::SetClassName( const CString& className )
{GUCEF_TRACE;

    m_className = className;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CBehaviorTreeNodeDefinition::GetParameters( void ) const
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::SetParameter( const CString& name, const CString& value )
{GUCEF_TRACE;

    m_parameters.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::SetParameter( const CString& name, const char* value )
{GUCEF_TRACE;

    m_parameters.SetAttribute( name, CString( value ) );
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::SetParameter( const CString& name, const Float32 value )
{GUCEF_TRACE;

    m_parameters.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::SetParameter( const CString& name, const bool value )
{GUCEF_TRACE;

    m_parameters.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::SetParameters( const CORE::CDataNode& parameters )
{GUCEF_TRACE;

    m_parameters = parameters;
    m_parameters.SetName( "parameters" );
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::ClearParameters( void )
{GUCEF_TRACE;

    m_parameters.Clear();
    m_parameters.SetName( "parameters" );
}

/*-------------------------------------------------------------------------*/

Float32
CBehaviorTreeNodeDefinition::GetWeight( void ) const
{GUCEF_TRACE;

    return m_weight;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::SetWeight( const Float32 weight )
{GUCEF_TRACE;

    m_weight = weight;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::AddChild( const TBehaviorTreeNodeDefinitionNoLockPtr& child )
{GUCEF_TRACE;

    m_children.push_back( child );
}

/*-------------------------------------------------------------------------*/

const CBehaviorTreeNodeDefinition::TChildVector&
CBehaviorTreeNodeDefinition::GetChildren( void ) const
{GUCEF_TRACE;

    return m_children;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::AddDecorator( const CBehaviorTreeDecoratorDefinition& decorator )
{GUCEF_TRACE;

    m_decorators.push_back( decorator );
}

/*-------------------------------------------------------------------------*/

const CBehaviorTreeNodeDefinition::TDecoratorVector&
CBehaviorTreeNodeDefinition::GetDecorators( void ) const
{GUCEF_TRACE;

    return m_decorators;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaviorTreeNodeDefinition::Decorate( const TBehaviorTreeNodeDefinitionNoLockPtr& node, const CBehaviorTreeDecoratorDefinition& decorator )
{GUCEF_TRACE;

    if ( node.IsNULL() )
        return node;

    TBehaviorTreeNodeDefinitionNoLockPtr inner( node );
    // a repeat, a forced and an inverted result have to act on a refusal by the conditions inside of them as well, and
    // a test outside of a repeat is made once
    const TBehaviorTreeDecoratorType decoratorType = decorator.GetDecoratorType();
    const bool isResultChange = BTDECORATORTYPE_REPEAT == decoratorType || BTDECORATORTYPE_FORCE_RESULT == decoratorType || BTDECORATORTYPE_INVERT == decoratorType;
    const bool isTest = BTDECORATORTYPE_BLACKBOARD == decoratorType || BTDECORATORTYPE_EXTERNAL == decoratorType;
    bool isWrapped = !inner->m_decoratorOps.empty();
    for ( size_t i=0; i<inner->m_decorators.size(); ++i )
        if ( ( isResultChange && inner->m_decorators[ i ].IsCondition() ) || ( isTest && BTDECORATORTYPE_REPEAT == inner->m_decorators[ i ].GetDecoratorType() ) )
            isWrapped = true;

    if ( isWrapped )
    {
        TBehaviorTreeNodeDefinitionNoLockPtr wrapper = Make( BTNODETYPE_SEQUENCE, inner->m_name );
        wrapper->m_weight = inner->m_weight;
        inner->m_weight = 1.0f;
        wrapper->AddChild( inner );
        wrapper->AddDecorator( decorator );
        return wrapper;
    }
    inner->m_decorators.insert( inner->m_decorators.begin(), decorator );
    return inner;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::AddDecoratorOp( const CBehaviorTreeDecoratorOp& operation )
{GUCEF_TRACE;

    m_decoratorOps.push_back( operation );
}

/*-------------------------------------------------------------------------*/

const CBehaviorTreeNodeDefinition::TDecoratorOpVector&
CBehaviorTreeNodeDefinition::GetDecoratorOps( void ) const
{GUCEF_TRACE;

    return m_decoratorOps;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeNodeDefinition::AddService( const CBehaviorTreeServiceDefinition& service )
{GUCEF_TRACE;

    m_services.push_back( service );
}

/*-------------------------------------------------------------------------*/

const CBehaviorTreeNodeDefinition::TServiceVector&
CBehaviorTreeNodeDefinition::GetServices( void ) const
{GUCEF_TRACE;

    return m_services;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeNodeDefinition::IsComposite( void ) const
{GUCEF_TRACE;

    return BTNODETYPE_SELECTOR == m_nodeType || BTNODETYPE_SEQUENCE == m_nodeType || BTNODETYPE_SIMPLE_PARALLEL == m_nodeType ||
           BTNODETYPE_PARALLEL == m_nodeType || BTNODETYPE_EXTERNAL_COMPOSITE == m_nodeType;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeNodeDefinition::CombineDecoratorResults( const TResultVector& results ) const
{GUCEF_TRACE;

    if ( m_decoratorOps.empty() )
    {
        for ( size_t i=0; i<results.size(); ++i )
            if ( 0 == results[ i ] )
                return false;
        return true;
    }

    size_t position = 0;
    bool result = false;
    return EvaluateLogic( m_decoratorOps, results, position, result ) && result;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeNodeDefinition::Validate( CString& problem ) const
{GUCEF_TRACE;

    const CString label = "the node \"" + m_name + "\" of type " + CBehaveEnumNames::ToString( m_nodeType );

    if ( BTNODETYPE_SIMPLE_PARALLEL == m_nodeType && 2 != m_children.size() )
    {
        problem = label + " needs a main task and a background tree as its two children";
        return false;
    }
    if ( !IsComposite() && !m_children.empty() )
    {
        problem = label + " is a task and has children";
        return false;
    }
    if ( ( BTNODETYPE_EXTERNAL == m_nodeType || BTNODETYPE_EXTERNAL_COMPOSITE == m_nodeType ) && m_className.IsNULLOrEmpty() )
    {
        problem = label + " has no class name";
        return false;
    }
    if ( ( BTNODETYPE_MOVE_TO == m_nodeType || BTNODETYPE_MOVE_DIRECTLY_TOWARD == m_nodeType ) && CBehaveConfigSupport::ReadString( m_parameters, "key" ).IsNULLOrEmpty() )
    {
        problem = label + " has no goal key";
        return false;
    }
    if ( BTNODETYPE_RUN_BEHAVIOR == m_nodeType && CBehaveConfigSupport::ReadString( m_parameters, "tree" ).IsNULLOrEmpty() )
    {
        problem = label + " has no tree name";
        return false;
    }
    if ( BTNODETYPE_START_COOLDOWN == m_nodeType && CBehaveConfigSupport::ReadString( m_parameters, "tag" ).IsNULLOrEmpty() )
    {
        problem = label + " has no cooldown tag";
        return false;
    }
    if ( BTNODETYPE_SELECTOR == m_nodeType || BTNODETYPE_SEQUENCE == m_nodeType )
    {
        TBehaviorTreeChildOrder childOrder = BTCHILDORDER_LISTED;
        const CString childOrderName = CBehaveConfigSupport::ReadString( m_parameters, "childOrder", "listed" );
        if ( !CBehaveEnumNames::FromString( childOrderName, childOrder ) )
        {
            problem = label + " has the unknown child order \"" + childOrderName + "\"";
            return false;
        }
    }

    for ( size_t i=0; i<m_decorators.size(); ++i )
    {
        CString decoratorProblem;
        if ( !m_decorators[ i ].Validate( decoratorProblem ) )
        {
            problem = label + " has " + decoratorProblem;
            return false;
        }
    }
    for ( size_t i=0; i<m_services.size(); ++i )
    {
        if ( m_services[ i ].GetClassName().IsNULLOrEmpty() )
        {
            problem = label + " has a service without a class name";
            return false;
        }
    }

    if ( !m_decoratorOps.empty() )
    {
        // evaluating with every decorator true shows whether the list is well formed and uses only decorators that exist
        TResultVector results( m_decorators.size(), 1 );
        size_t position = 0;
        bool result = false;
        if ( !EvaluateLogic( m_decoratorOps, results, position, result ) || position != m_decoratorOps.size() )
        {
            problem = label + " has decorator operations that are not well formed";
            return false;
        }
    }

    for ( size_t i=0; i<m_children.size(); ++i )
    {
        if ( m_children[ i ].IsNULL() )
        {
            problem = label + " has a child that is not set";
            return false;
        }
        if ( !m_children[ i ]->Validate( problem ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeNodeDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( !node.SetAttribute( "type", CBehaveEnumNames::ToString( m_nodeType ) ) ||
         !CBehaveConfigSupport::WriteString( node, "name", m_name ) ||
         !CBehaveConfigSupport::WriteString( node, "class", m_className ) ||
         !CBehaveConfigSupport::WriteFloat( node, "weight", m_weight, 1.0f ) ||
         !CBehaveConfigSupport::WriteTree( node, "parameters", m_parameters ) )
        return false;

    if ( !m_children.empty() )
    {
        CORE::CDataNode* childrenNode = node.AddChild( "children", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == childrenNode )
            return false;
        for ( size_t i=0; i<m_children.size(); ++i )
        {
            CORE::CDataNode* childNode = childrenNode->AddChild( "node", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == childNode || m_children[ i ].IsNULL() || !m_children[ i ]->Serialize( *childNode ) )
                return false;
        }
    }
    if ( !m_decorators.empty() )
    {
        CORE::CDataNode* decoratorsNode = node.AddChild( "decorators", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == decoratorsNode )
            return false;
        for ( size_t i=0; i<m_decorators.size(); ++i )
        {
            CORE::CDataNode* decoratorNode = decoratorsNode->AddChild( "decorator", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == decoratorNode || !m_decorators[ i ].Serialize( *decoratorNode ) )
                return false;
        }
    }
    if ( !m_decoratorOps.empty() )
    {
        CORE::CDataNode* opsNode = node.AddChild( "decoratorOps", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == opsNode )
            return false;
        for ( size_t i=0; i<m_decoratorOps.size(); ++i )
        {
            CORE::CDataNode* opNode = opsNode->AddChild( "op", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == opNode || !m_decoratorOps[ i ].Serialize( *opNode ) )
                return false;
        }
    }
    if ( !m_services.empty() )
    {
        CORE::CDataNode* servicesNode = node.AddChild( "services", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == servicesNode )
            return false;
        for ( size_t i=0; i<m_services.size(); ++i )
        {
            CORE::CDataNode* serviceNode = servicesNode->AddChild( "service", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == serviceNode || !m_services[ i ].Serialize( *serviceNode ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeNodeDefinition::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CString typeName = CBehaveConfigSupport::ReadString( node, "type" );
    CBehaviorTreeNodeDefinition parsed;
    if ( !CBehaveEnumNames::FromString( typeName, parsed.m_nodeType ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaviorTreeNodeDefinition: the node type \"" << typeName << "\" is not known" );
        return false;
    }
    parsed.m_name = CBehaveConfigSupport::ReadString( node, "name" );
    parsed.m_className = CBehaveConfigSupport::ReadString( node, "class" );
    parsed.m_weight = CBehaveConfigSupport::ReadFloat( node, "weight", 1.0f );
    CBehaveConfigSupport::ReadTree( node, "parameters", parsed.m_parameters );

    const CORE::CDataNode* childrenNode = node.FindChild( "children" );
    if ( GUCEF_NULL != childrenNode )
    {
        for ( CORE::CDataNode::const_iterator i = childrenNode->ConstBegin(); i != childrenNode->ConstEnd(); ++i )
        {
            TBehaviorTreeNodeDefinitionNoLockPtr child( GUCEF_NEW CBehaviorTreeNodeDefinition() );
            if ( !child->Deserialize( *(*i) ) )
                return false;
            parsed.m_children.push_back( child );
        }
    }
    const CORE::CDataNode* decoratorsNode = node.FindChild( "decorators" );
    if ( GUCEF_NULL != decoratorsNode )
    {
        for ( CORE::CDataNode::const_iterator i = decoratorsNode->ConstBegin(); i != decoratorsNode->ConstEnd(); ++i )
        {
            CBehaviorTreeDecoratorDefinition decorator;
            if ( !decorator.Deserialize( *(*i) ) )
                return false;
            parsed.m_decorators.push_back( decorator );
        }
    }
    const CORE::CDataNode* opsNode = node.FindChild( "decoratorOps" );
    if ( GUCEF_NULL != opsNode )
    {
        for ( CORE::CDataNode::const_iterator i = opsNode->ConstBegin(); i != opsNode->ConstEnd(); ++i )
        {
            CBehaviorTreeDecoratorOp operation;
            if ( !operation.Deserialize( *(*i) ) )
                return false;
            parsed.m_decoratorOps.push_back( operation );
        }
    }
    const CORE::CDataNode* servicesNode = node.FindChild( "services" );
    if ( GUCEF_NULL != servicesNode )
    {
        for ( CORE::CDataNode::const_iterator i = servicesNode->ConstBegin(); i != servicesNode->ConstEnd(); ++i )
        {
            CBehaviorTreeServiceDefinition service;
            if ( !service.Deserialize( *(*i) ) )
                return false;
            parsed.m_services.push_back( service );
        }
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeNodeDefinition::operator==( const CBehaviorTreeNodeDefinition& other ) const
{GUCEF_TRACE;

    if ( m_nodeType != other.m_nodeType || m_name != other.m_name || m_className != other.m_className || m_weight != other.m_weight ||
         !( m_parameters == other.m_parameters ) || m_children.size() != other.m_children.size() ||
         m_decorators.size() != other.m_decorators.size() || m_decoratorOps.size() != other.m_decoratorOps.size() ||
         m_services.size() != other.m_services.size() )
        return false;

    for ( size_t i=0; i<m_children.size(); ++i )
    {
        if ( m_children[ i ].IsNULL() != other.m_children[ i ].IsNULL() )
            return false;
        if ( !m_children[ i ].IsNULL() && *m_children[ i ].GetPointer() != *other.m_children[ i ].GetPointer() )
            return false;
    }
    for ( size_t i=0; i<m_decorators.size(); ++i )
        if ( m_decorators[ i ] != other.m_decorators[ i ] )
            return false;
    for ( size_t i=0; i<m_decoratorOps.size(); ++i )
        if ( m_decoratorOps[ i ] != other.m_decoratorOps[ i ] )
            return false;
    for ( size_t i=0; i<m_services.size(); ++i )
        if ( m_services[ i ] != other.m_services[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeNodeDefinition::operator!=( const CBehaviorTreeNodeDefinition& other ) const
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
