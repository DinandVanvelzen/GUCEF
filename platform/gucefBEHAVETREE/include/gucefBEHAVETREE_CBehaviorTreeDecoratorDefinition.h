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

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEDECORATORDEFINITION_H
#define GUCEF_BEHAVETREE_CBEHAVIORTREEDECORATORDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDCONDITION_H
#include "gucefBEHAVETREE_CBlackboardCondition.h"
#define GUCEF_BEHAVETREE_CBLACKBOARDCONDITION_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARDCONDITION_H ? */

#ifndef GUCEF_BEHAVETREE_ETYPES_H
#include "gucefBEHAVETREE_ETypes.h"
#define GUCEF_BEHAVETREE_ETYPES_H
#endif /* GUCEF_BEHAVETREE_ETYPES_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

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

/**
 *  A decorator of a node of a behavior tree: a condition that has to hold for the node to run.
 *
 *  A blackboard decorator holds a condition on a key of the blackboard. An external decorator is evaluated by the handler
 *  that is registered for its class name in the CBehaveTaskRegistry. The flow abort mode says what the tree does when the
 *  condition changes while the tree runs: self aborts the decorated node when the condition stops to hold, lower
 *  priority makes the parent run the decorated node when the condition starts to hold while a lower priority
 *  sibling runs. The observer notification says whether a change of the result of the condition or any change of
 *  the observed value counts as a change.
 *
 *  The other types change how often the node runs or what it returns. In the list of decorators of a node the first one is the
 *  outermost: it acts on the result that the ones after it give. They act on a node that ran, a node that was refused by a
 *  condition fails.
 *  - repeat: runs the node again, at the update after the one it finished in. Parameters count (0, the number of runs, 0 for
 *    no limit), stopOnFailure (false), stopOnSuccess (false), timeLimit (0, seconds after which the node is not run again, 0
 *    for no limit). With a condition the node is run again only while the condition holds. The result is that of the last run.
 *    The conditions of the node are tested before every run, the node fails when they do not hold.
 *  - cooldown: a condition that holds when the time passed since the node finished or was aborted. Parameters seconds (5),
 *    onSuccessOnly (false, true starts the time only when the node succeeded), startOnAbort (true), startCooled (false, true
 *    starts the time when the tree instance is made). With the parameter tag the time belongs to the tag, which all the nodes
 *    of the outermost tree share: startsCooldown (true), addToExisting (false, true adds the seconds to the time that is left).
 *  - timeLimit: aborts the node when it ran for the parameter seconds (5), the node then fails.
 *  - forceResult: the parameter result is "succeeded" (default) or "failed".
 *  - invert: a node that succeeded fails, a node that failed succeeds.
 *  - chance: a condition that holds with the parameter probability (0.5), drawn when the node starts.
 *  - runLimit: a condition that holds until the node finished the parameter count (1) times; the parameter counts is "all"
 *    (default), "succeeded" or "failed". The count is kept as long as the tree instance exists.
 *  The numbers seconds, timeLimit, probability and the counts of repeat and runLimit can come from the blackboard: a parameter of the
 *  same name with "Key" behind it, for example secondsKey, names an int or float key whose value is used while it is set.
 *  Inverting the condition applies to the types that are conditions.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaviorTreeDecoratorDefinition
{
    public:

    CBehaviorTreeDecoratorDefinition( void );

    explicit CBehaviorTreeDecoratorDefinition( const TBehaviorTreeDecoratorType decoratorType );

    TBehaviorTreeDecoratorType GetDecoratorType( void ) const;

    void SetDecoratorType( const TBehaviorTreeDecoratorType value );

    /** The name of the decorator in the tree */
    const CString& GetName( void ) const;

    void SetName( const CString& value );

    /** The class name that the handler of an external decorator is registered for */
    const CString& GetClassName( void ) const;

    void SetClassName( const CString& value );

    /** What happens when the condition changes while the tree runs */
    TBehaviorTreeFlowAbortMode GetFlowAbortMode( void ) const;

    void SetFlowAbortMode( const TBehaviorTreeFlowAbortMode value );

    /** True when the decorator holds if the condition does not */
    bool IsConditionInverted( void ) const;

    void SetConditionInverted( const bool value );

    /** Which change of the observed condition counts as a change */
    TBehaviorTreeObserverNotify GetObserverNotify( void ) const;

    void SetObserverNotify( const TBehaviorTreeObserverNotify value );

    /** True for the types that decide whether the node may run */
    bool IsCondition( void ) const;

    /** The condition of a blackboard decorator, or the condition under which a repeat decorator goes on */
    const CBlackboardCondition& GetCondition( void ) const;

    void SetCondition( const CBlackboardCondition& value );

    /** The values that the handler of an external decorator gets, or the parameters of the other types */
    const CORE::CDataNode& GetParameters( void ) const;

    void SetParameters( const CORE::CDataNode& value );

    void SetParameter( const CString& name, const CString& value );

    /** A text literal is a text: without this overload it would select the bool overload */
    void SetParameter( const CString& name, const char* value );

    void SetParameter( const CString& name, const Float32 value );

    void SetParameter( const CString& name, const bool value );

    /** The problem of the first member that cannot be used, false when there is one */
    bool Validate( CString& problem ) const;

    /**
     *  Writes the members that differ from their default. The parameters of a blackboard decorator are the members of
     *  its condition.
     */
    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CBehaviorTreeDecoratorDefinition& other ) const;

    bool operator!=( const CBehaviorTreeDecoratorDefinition& other ) const;

    private:

    TBehaviorTreeDecoratorType m_decoratorType;
    CString m_name;
    CString m_className;
    TBehaviorTreeFlowAbortMode m_flowAbortMode;
    bool m_conditionInverted;
    TBehaviorTreeObserverNotify m_observerNotify;
    CBlackboardCondition m_condition;
    CORE::CDataNode m_parameters;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEDECORATORDEFINITION_H ? */
