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

#ifndef GUCEF_BEHAVETREE_CBEHAVESOURCECONVERTER_H
#define GUCEF_BEHAVETREE_CBEHAVESOURCECONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CBEHAVESOURCENODE_H
#include "gucefBEHAVETREE_CBehaveSourceNode.h"
#define GUCEF_BEHAVETREE_CBEHAVESOURCENODE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVESOURCENODE_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVETREEIMPORT_H
#include "gucefBEHAVETREE_CBehaveTreeImport.h"
#define GUCEF_BEHAVETREE_CBEHAVETREEIMPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVETREEIMPORT_H ? */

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
 *  Converts a tree of CBehaveSourceNode into the document of a CBehaveTreeImport. A class for one engine or program says what
 *  each of its node classes is by implementing Convert() with the help of the Make functions: a node that only acts on its
 *  child becomes a decorator of that child, a class that has no counterpart stays external with everything below it.
 *  The order of the children in the source nodes is the order in the document.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveSourceConverter
{
    public:

    typedef CBehaveTreeImport::TDecoratorVector     TDecoratorVector;

    static const UInt32 MaxDepth;       /**< the depth at which a source tree is refused, 200 */
    static const UInt32 MaxNodeCount;   /**< the number of nodes at which a source tree is refused, 100000 */

    explicit CBehaveSourceConverter( CBehaveTreeImport& result );

    virtual ~CBehaveSourceConverter();

    CBehaveTreeImport& GetResult( void );

    /** Converts the tree below the node and makes it the root of the result; false when the tree is too deep or too large */
    bool ConvertTree( const CBehaveSourceNode& root );

    /** Converts a node that is not connected to the tree and adds it to the view data */
    void ConvertParkedNode( const CBehaveSourceNode& source );

    protected:

    /** Converts one node, the children with the functions below. A NULL result leaves the node out */
    virtual TBehaviorTreeNodeDefinitionNoLockPtr Convert( const CBehaveSourceNode& source ) = 0;

    /** Converts a condition into a decorator that tests it; unless a class does more this is an external decorator */
    virtual CBehaviorTreeDecoratorDefinition ConvertCondition( const CBehaveSourceNode& source );

    /** Convert() with the limits of the size */
    TBehaviorTreeNodeDefinitionNoLockPtr ConvertNode( const CBehaveSourceNode& source );

    TDecoratorVector ConvertConditions( const CBehaveSourceNode& source );

    void AddChildren( TBehaviorTreeNodeDefinitionNoLockPtr node, const CBehaveSourceNode& source );

    /** A composite of the type with the children; without children a task with the result that the composite has then */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeComposite( const TBehaviorTreeNodeType nodeType, const CBehaveSourceNode& source );

    /** All children next to each other; the counts are the numbers of children that decide the result, 0 for all */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeParallel( const CBehaveSourceNode& source, const UInt32 successCount, const UInt32 failureCount );

    /** The only child, a failing task when it is missing; the comment of the source node goes to it */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeChild( const CBehaveSourceNode& source );

    /** The only child with the decorator around it */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeDecorated( const CBehaveSourceNode& source, CBehaviorTreeDecoratorDefinition decorator );

    /** The only child, run only while the conditions of the source node hold */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeGuarded( const CBehaveSourceNode& source, const TBehaviorTreeFlowAbortMode abortMode );

    /** An external composite with the children, or an external task when the source node has none */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeExternalNode( const CBehaveSourceNode& source );

    /** A task that succeeds when the source node, which is a condition, holds */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeCondition( const CBehaveSourceNode& source );

    /** A selector of what runs when the tests hold and what runs when they do not, the tests are made again for the second; a missing one succeeds */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeBranch( const CBehaveSourceNode& source, const TDecoratorVector& tests, const bool requiresAll,
                                                     const TBehaviorTreeNodeDefinitionNoLockPtr& whenTrue, const TBehaviorTreeNodeDefinitionNoLockPtr& whenFalse );

    /** The only child, run until it has the result; then the node succeeds */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeRunUntil( const CBehaveSourceNode& source, const bool untilSuccess );

    static CBehaviorTreeDecoratorDefinition MakeForceResult( const bool isSuccess );

    static CBehaviorTreeDecoratorDefinition MakeRepeat( const UInt32 count, const bool stopOnFailure, const bool stopOnSuccess );

    private:

    CBehaveSourceConverter( const CBehaveSourceConverter& src );              /**< not implemented: refers to a result */
    CBehaveSourceConverter& operator=( const CBehaveSourceConverter& src );   /**< not implemented: refers to a result */

    CBehaveTreeImport& m_result;
    UInt32 m_depth;
    UInt32 m_nodeCount;
    bool m_isTooLarge;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVESOURCECONVERTER_H ? */
