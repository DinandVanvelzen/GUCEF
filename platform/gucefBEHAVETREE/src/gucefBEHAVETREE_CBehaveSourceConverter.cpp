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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#include "gucefBEHAVETREE_CBehaveBuiltInTasks.h"
#define GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H ? */

#include "gucefBEHAVETREE_CBehaveSourceConverter.h"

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

const UInt32 CBehaveSourceConverter::MaxDepth = 200;
const UInt32 CBehaveSourceConverter::MaxNodeCount = 100000;

/*-------------------------------------------------------------------------*/

CBehaveSourceConverter::CBehaveSourceConverter( CBehaveTreeImport& result )
    : m_result( result )
    , m_depth( 0 )
    , m_nodeCount( 0 )
    , m_isTooLarge( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaveSourceConverter::~CBehaveSourceConverter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaveTreeImport&
CBehaveSourceConverter::GetResult( void )
{GUCEF_TRACE;

    return m_result;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveSourceConverter::ConvertTree( const CBehaveSourceNode& root )
{GUCEF_TRACE;

    m_result.GetTree().SetRoot( ConvertNode( root ) );
    return !m_isTooLarge && !m_result.GetTree().GetRoot().IsNULL();
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceConverter::ConvertParkedNode( const CBehaveSourceNode& source )
{GUCEF_TRACE;

    TBehaviorTreeNodeDefinitionNoLockPtr node = ConvertNode( source );
    if ( !node.IsNULL() )
        m_result.GetViewData().AddParkedNode( CBehaveViewParkedNode( node, source.GetX(), source.GetY() ) );
}

/*-------------------------------------------------------------------------*/

CBehaviorTreeDecoratorDefinition
CBehaveSourceConverter::ConvertCondition( const CBehaveSourceNode& source )
{GUCEF_TRACE;

    return m_result.MakeExternalDecorator( source );
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveSourceConverter::ConvertNode( const CBehaveSourceNode& source )
{GUCEF_TRACE;

    if ( m_depth >= MaxDepth || m_nodeCount >= MaxNodeCount )
    {
        m_isTooLarge = true;
        return TBehaviorTreeNodeDefinitionNoLockPtr();
    }
    ++m_nodeCount;
    ++m_depth;
    TBehaviorTreeNodeDefinitionNoLockPtr node = Convert( source );
    --m_depth;
    return node;
}

/*-------------------------------------------------------------------------*/

CBehaveSourceConverter::TDecoratorVector
CBehaveSourceConverter::ConvertConditions( const CBehaveSourceNode& source )
{GUCEF_TRACE;

    TDecoratorVector tests;
    const CBehaveSourceNode::TNodeVector& conditions = source.GetConditions();
    for ( size_t i=0; i<conditions.size(); ++i )
    {
        CBehaviorTreeDecoratorDefinition test = ConvertCondition( *conditions[ i ] );
        if ( test.GetName().IsNULLOrEmpty() )
            test.SetName( conditions[ i ]->GetName() );
        tests.push_back( test );
    }
    return tests;
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceConverter::AddChildren( TBehaviorTreeNodeDefinitionNoLockPtr node, const CBehaveSourceNode& source )
{GUCEF_TRACE;

    const CBehaveSourceNode::TNodeVector& children = source.GetChildren();
    for ( size_t i=0; i<children.size(); ++i )
    {
        TBehaviorTreeNodeDefinitionNoLockPtr child = ConvertNode( *children[ i ] );
        if ( !child.IsNULL() )
            node->AddChild( child );
    }
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveSourceConverter::MakeComposite( const TBehaviorTreeNodeType nodeType, const CBehaveSourceNode& source )
{GUCEF_TRACE;

    TBehaviorTreeNodeDefinitionNoLockPtr node = m_result.MakeNode( nodeType, source );
    AddChildren( node, source );
    if ( !node->GetChildren().empty() )
        return node;
    m_result.AddNote( "The composite " + source.GetName() + " has no children: it is a task that " + ( BTNODETYPE_SELECTOR == nodeType ? "fails" : "succeeds" ) );
    node->SetNodeType( BTNODETYPE_EXTERNAL );
    node->SetClassName( CBehaveBuiltInTasks::FinishClass );
    node->SetParameter( "result", BTNODETYPE_SELECTOR == nodeType ? "failed" : "succeeded" );
    return node;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveSourceConverter::MakeParallel( const CBehaveSourceNode& source, const UInt32 successCount, const UInt32 failureCount )
{GUCEF_TRACE;

    TBehaviorTreeNodeDefinitionNoLockPtr node = MakeComposite( BTNODETYPE_PARALLEL, source );
    if ( BTNODETYPE_PARALLEL == node->GetNodeType() )
    {
        node->SetParameter( "successCount", CORE::UInt32ToString( successCount ) );
        node->SetParameter( "failureCount", CORE::UInt32ToString( failureCount ) );
    }
    return node;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveSourceConverter::MakeChild( const CBehaveSourceNode& source )
{GUCEF_TRACE;

    TBehaviorTreeNodeDefinitionNoLockPtr child;
    const CBehaveSourceNode::TNodeVector& children = source.GetChildren();
    if ( !children.empty() )
        child = ConvertNode( *children[ 0 ] );
    if ( child.IsNULL() )
    {
        m_result.AddNote( "The node " + source.GetName() + " has no child: a task that fails takes its place" );
        child = CBehaveTreeImport::MakeFinish( source.GetName(), false );
        if ( source.HasPlace() )
            m_result.SetPlace( child, source.GetX(), source.GetY() );
    }
    if ( children.size() > 1 )
        m_result.AddNote( "The node " + source.GetName() + " takes one child and has " + CORE::UInt32ToString( (UInt32) children.size() ) + ": the first is kept" );
    m_result.AddComment( child, source.GetComment() );
    return child;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveSourceConverter::MakeDecorated( const CBehaveSourceNode& source, CBehaviorTreeDecoratorDefinition decorator )
{GUCEF_TRACE;

    if ( decorator.GetName().IsNULLOrEmpty() )
        decorator.SetName( source.GetName() );
    return CBehaviorTreeNodeDefinition::Decorate( MakeChild( source ), decorator );
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveSourceConverter::MakeGuarded( const CBehaveSourceNode& source, const TBehaviorTreeFlowAbortMode abortMode )
{GUCEF_TRACE;

    TDecoratorVector tests = ConvertConditions( source );
    for ( size_t i=0; i<tests.size(); ++i )
        tests[ i ].SetFlowAbortMode( abortMode );
    return CBehaveTreeImport::Guard( MakeChild( source ), tests, source.IsEveryConditionRequired(), source.IsInverted() );
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveSourceConverter::MakeExternalNode( const CBehaveSourceNode& source )
{GUCEF_TRACE;

    const bool isComposite = !source.GetChildren().empty();
    TBehaviorTreeNodeDefinitionNoLockPtr node = m_result.MakeExternal( source, isComposite );
    if ( isComposite )
        AddChildren( node, source );
    if ( isComposite && node->GetChildren().empty() )
        node->SetNodeType( BTNODETYPE_EXTERNAL );
    if ( source.GetConditions().empty() )
        return node;
    return CBehaveTreeImport::Guard( node, ConvertConditions( source ), source.IsEveryConditionRequired(), source.IsInverted() );
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveSourceConverter::MakeCondition( const CBehaveSourceNode& source )
{GUCEF_TRACE;

    CBehaviorTreeDecoratorDefinition test = ConvertCondition( source );
    if ( test.GetName().IsNULLOrEmpty() )
        test.SetName( source.GetName() );
    return m_result.MakeTestTask( source, TDecoratorVector( 1, test ), true, false );
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveSourceConverter::MakeBranch( const CBehaveSourceNode& source, const TDecoratorVector& tests, const bool requiresAll,
                                    const TBehaviorTreeNodeDefinitionNoLockPtr& whenTrue, const TBehaviorTreeNodeDefinitionNoLockPtr& whenFalse )
{GUCEF_TRACE;

    TBehaviorTreeNodeDefinitionNoLockPtr first = whenTrue.IsNULL() ? CBehaveTreeImport::MakeFinish( source.GetName() + " true", true ) : whenTrue;
    TBehaviorTreeNodeDefinitionNoLockPtr second = whenFalse.IsNULL() ? CBehaveTreeImport::MakeFinish( source.GetName() + " false", true ) : whenFalse;
    TBehaviorTreeNodeDefinitionNoLockPtr node = m_result.MakeNode( BTNODETYPE_SELECTOR, source );
    node->AddChild( CBehaveTreeImport::Guard( first, tests, requiresAll, false ) );
    node->AddChild( CBehaveTreeImport::Guard( second, tests, requiresAll, true ) );
    return node;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveSourceConverter::MakeRunUntil( const CBehaveSourceNode& source, const bool untilSuccess )
{GUCEF_TRACE;

    TBehaviorTreeNodeDefinitionNoLockPtr child = MakeDecorated( source, MakeRepeat( 0, !untilSuccess, untilSuccess ) );
    return untilSuccess ? child : CBehaviorTreeNodeDefinition::Decorate( child, MakeForceResult( true ) );
}

/*-------------------------------------------------------------------------*/

CBehaviorTreeDecoratorDefinition
CBehaveSourceConverter::MakeForceResult( const bool isSuccess )
{GUCEF_TRACE;

    CBehaviorTreeDecoratorDefinition decorator( BTDECORATORTYPE_FORCE_RESULT );
    decorator.SetParameter( "result", isSuccess ? "succeeded" : "failed" );
    return decorator;
}

/*-------------------------------------------------------------------------*/

CBehaviorTreeDecoratorDefinition
CBehaveSourceConverter::MakeRepeat( const UInt32 count, const bool stopOnFailure, const bool stopOnSuccess )
{GUCEF_TRACE;

    CBehaviorTreeDecoratorDefinition decorator( BTDECORATORTYPE_REPEAT );
    decorator.SetParameter( "count", CORE::UInt32ToString( count ) );
    if ( stopOnFailure )
        decorator.SetParameter( "stopOnFailure", true );
    if ( stopOnSuccess )
        decorator.SetParameter( "stopOnSuccess", true );
    return decorator;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
