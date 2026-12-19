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
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaviorTreeDecoratorDefinition
{
    public:

    CBehaviorTreeDecoratorDefinition( void );

    /** blackboard or external */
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

    /** The condition of a blackboard decorator */
    const CBlackboardCondition& GetCondition( void ) const;

    void SetCondition( const CBlackboardCondition& value );

    /** The values that the handler of an external decorator gets */
    const CORE::CDataNode& GetParameters( void ) const;

    void SetParameters( const CORE::CDataNode& value );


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
