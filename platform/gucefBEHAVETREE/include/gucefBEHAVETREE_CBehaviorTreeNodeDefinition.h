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

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREENODEDEFINITION_H
#define GUCEF_BEHAVETREE_CBEHAVIORTREENODEDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CNOLOCK_H
#include "gucefMT_CNoLock.h"
#define GUCEF_MT_CNOLOCK_H
#endif /* GUCEF_MT_CNOLOCK_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEDECORATORDEFINITION_H
#include "gucefBEHAVETREE_CBehaviorTreeDecoratorDefinition.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREEDECORATORDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEDECORATORDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEDECORATOROP_H
#include "gucefBEHAVETREE_CBehaviorTreeDecoratorOp.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREEDECORATOROP_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEDECORATOROP_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREESERVICEDEFINITION_H
#include "gucefBEHAVETREE_CBehaviorTreeServiceDefinition.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREESERVICEDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREESERVICEDEFINITION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CBehaviorTreeNodeDefinition;

typedef CORE::CTSharedPtr< CBehaviorTreeNodeDefinition, MT::CNoLock >   TBehaviorTreeNodeDefinitionNoLockPtr;

/**
 *  A node of a behavior tree definition.
 *
 *  The composite nodes hold child nodes, the order of the children is the order of the list:
 *  - selector, sequence: a selector runs its children in order until one succeeds, a sequence until one fails. Parameters
 *    childOrder ("listed", "random" or "weighted" with the weights of the children), attempts (0, the number of children that
 *    are tried at most, 0 for all), reactive (false, true starts at the first child again at every update and aborts the
 *    child that runs when one before it decides the result), and for a sequence resume (false, true starts at the
 *    child that failed the previous time).
 *  - simpleParallel: has two children, the main task and the background tree that runs next to it. Parameters finishMode
 *    ("immediate" or "delayed"), backgroundRuns (0, the number of times the background tree runs at most, 0 for no limit).
 *  - parallel: runs all children next to each other. Parameters successCount (0) and failureCount (0), the number of children
 *    that have to succeed or fail for the node to do so, 0 for all, failure is tested first; repeat (false, true runs
 *    the children again at every update). The node fails when all the children finished and neither number was reached.
 *  - externalComposite: the CIExternalCompositeHandler that the CBehaveTaskRegistry has for the class name selects which
 *    child runs. The node fails when there is no handler.
 *  The other nodes are tasks:
 *  - wait: parameters waitTime (5), randomDeviation (0); succeeds after waitTime plus or minus the deviation.
 *  - moveTo, moveDirectlyToward: parameters key (the blackboard key that holds the goal, an object or a vector),
 *    acceptableRadius (5), allowStrafe (false), reachTestIncludesAgentRadius (true), reachTestIncludesGoalRadius (true),
 *    trackMovingGoal (true), projectGoalLocation (true, false for moveDirectlyToward), usePathfinding (true, false for
 *    moveDirectlyToward), allowPartialPath (true), observeBlackboardValue (false), observedValueTolerance (95 percent of
 *    the acceptable radius), filterClass.
 *  - runBehavior: parameter tree, the name of a behavior tree definition of the CBehaviorTreeRegistry.
 *  - startCooldown: starts the time of a shared cooldown tag. Parameters tag, seconds (5), addToExisting (false).
 *  - external: a task of the game, found by the class name of the node in the CBehaveTaskRegistry; the parameters are the values it gets.
 *  The numbers waitTime, randomDeviation, acceptableRadius and seconds can come from the blackboard: a parameter of the same
 *  name with "Key" behind it, for example waitTimeKey, names an int or float key whose value is used while it is set.
 *  The decorators and the operations that combine them decide whether the node may run, the services run while it runs.
 *  Copying a node copies the nodes below it.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaviorTreeNodeDefinition
{
    public:

    typedef GUCEF::vector< TBehaviorTreeNodeDefinitionNoLockPtr >   TChildVector;
    typedef GUCEF::vector< CBehaviorTreeDecoratorDefinition >       TDecoratorVector;
    typedef GUCEF::vector< CBehaviorTreeDecoratorOp >               TDecoratorOpVector;
    typedef GUCEF::vector< CBehaviorTreeServiceDefinition >         TServiceVector;
    typedef GUCEF::vector< UInt8 >                                  TResultVector;

    CBehaviorTreeNodeDefinition( void );

    CBehaviorTreeNodeDefinition( const TBehaviorTreeNodeType nodeType, const CString& name );

    CBehaviorTreeNodeDefinition( const CBehaviorTreeNodeDefinition& src );

    ~CBehaviorTreeNodeDefinition();

    CBehaviorTreeNodeDefinition& operator=( const CBehaviorTreeNodeDefinition& src );

    /** Makes a node of the type, held by a shared pointer so that it can be added as a child */
    static TBehaviorTreeNodeDefinitionNoLockPtr Make( const TBehaviorTreeNodeType nodeType, const CString& name );

    TBehaviorTreeNodeType GetNodeType( void ) const;

    void SetNodeType( const TBehaviorTreeNodeType nodeType );

    const CString& GetName( void ) const;

    void SetName( const CString& name );

    /** The class name of an external task */
    const CString& GetClassName( void ) const;

    void SetClassName( const CString& className );

    const CORE::CDataNode& GetParameters( void ) const;

    void SetParameter( const CString& name, const CString& value );

    /** A text literal is a text: without this overload it would select the bool overload */
    void SetParameter( const CString& name, const char* value );

    void SetParameter( const CString& name, const Float32 value );

    void SetParameter( const CString& name, const bool value );

    /** Replaces the parameters with a copy of the contents of the node: the way to give a task values that are not plain attributes */
    void SetParameters( const CORE::CDataNode& parameters );

    void ClearParameters( void );

    /** The weight of the node among the children of a parent with the child order weighted, 1 by default */
    Float32 GetWeight( void ) const;

    void SetWeight( const Float32 weight );

    void AddChild( const TBehaviorTreeNodeDefinitionNoLockPtr& child );

    const TChildVector& GetChildren( void ) const;

    void AddDecorator( const CBehaviorTreeDecoratorDefinition& decorator );

    const TDecoratorVector& GetDecorators( void ) const;

    /**
     *  Puts the decorator around everything that the node is and has: as its outermost decorator, or as the decorator
     *  of a sequence that has the node as its only child when the decorators of the node would act differently next to it.
     *  @return the node that has the decorator
     */
    static TBehaviorTreeNodeDefinitionNoLockPtr Decorate( const TBehaviorTreeNodeDefinitionNoLockPtr& node, const CBehaviorTreeDecoratorDefinition& decorator );

    void AddDecoratorOp( const CBehaviorTreeDecoratorOp& operation );

    const TDecoratorOpVector& GetDecoratorOps( void ) const;

    void AddService( const CBehaviorTreeServiceDefinition& service );

    const TServiceVector& GetServices( void ) const;

    /** True for the types that have children */
    bool IsComposite( void ) const;

    /**
     *  Combines the results of the decorators ( one per decorator, zero is false ) as the operations of the node say, all
     *  of them have to hold when the node has no operations. The result is false for operations that are not well formed.
     */
    bool CombineDecoratorResults( const TResultVector& results ) const;

    /** Checks the node and the nodes below it: child counts, required parameters and the operations of the decorators */
    bool Validate( CString& problem ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CBehaviorTreeNodeDefinition& other ) const;

    bool operator!=( const CBehaviorTreeNodeDefinition& other ) const;

    private:

    void CopyFrom( const CBehaviorTreeNodeDefinition& src );

    TBehaviorTreeNodeType m_nodeType;
    CString m_name;
    CString m_className;
    CORE::CDataNode m_parameters;
    Float32 m_weight;
    TChildVector m_children;
    TDecoratorVector m_decorators;
    TDecoratorOpVector m_decoratorOps;
    TServiceVector m_services;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREENODEDEFINITION_H ? */
