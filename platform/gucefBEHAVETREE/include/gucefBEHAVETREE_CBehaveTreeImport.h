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

#ifndef GUCEF_BEHAVETREE_CBEHAVETREEIMPORT_H
#define GUCEF_BEHAVETREE_CBEHAVETREEIMPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#include "gucefBEHAVETREE_CBehaviorTreeDefinition.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVESOURCENODE_H
#include "gucefBEHAVETREE_CBehaveSourceNode.h"
#define GUCEF_BEHAVETREE_CBEHAVESOURCENODE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVESOURCENODE_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#include "gucefBEHAVETREE_CBlackboardDefinition.h"
#define GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEVIEWDATA_H
#include "gucefBEHAVETREE_CBehaveViewData.h"
#define GUCEF_BEHAVETREE_CBEHAVEVIEWDATA_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEVIEWDATA_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVETYPECATALOGUE_H
#include "gucefBEHAVETREE_CBehaveTypeCatalogue.h"
#define GUCEF_BEHAVETREE_CBEHAVETYPECATALOGUE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVETYPECATALOGUE_H ? */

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
 *  What a program collects while it converts a behavior tree of another engine: the tree, its blackboard, the places and
 *  comments of the source diagram, the descriptions of the node types, the classes that stay external and what the reader
 *  of the result has to know. Finish() completes and checks the documents.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveTreeImport
{
    public:

    typedef GUCEF::map< CString, UInt32 >                                   TClassCountMap;
    typedef GUCEF::map< CString, CString >                                  TClassRoleMap;
    typedef GUCEF::vector< CBehaviorTreeDecoratorDefinition >               TDecoratorVector;

    CBehaveTreeImport( void );

    explicit CBehaveTreeImport( const CString& name );

    CBehaviorTreeDefinition& GetTree( void );

    const CBehaviorTreeDefinition& GetTree( void ) const;

    CBlackboardDefinition& GetBlackboard( void );

    const CBlackboardDefinition& GetBlackboard( void ) const;

    CBehaveViewData& GetViewData( void );

    const CBehaveViewData& GetViewData( void ) const;

    CBehaveTypeCatalogue& GetTypes( void );

    const CBehaveTypeCatalogue& GetTypes( void ) const;

    /** An external task, or an external composite when the source node has children; counted by its class */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeExternal( const CString& className, const CString& name, const CORE::CDataNode& parameters, const bool isComposite );

    /** An external decorator, counted by its class */
    CBehaviorTreeDecoratorDefinition MakeExternalDecorator( const CString& className, const CString& name, const CORE::CDataNode& parameters );

    /** An external task or composite with every property of the source node, its place and its comment */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeExternal( const CBehaveSourceNode& source, const bool isComposite );

    /** An external decorator with every property of the source condition */
    CBehaviorTreeDecoratorDefinition MakeExternalDecorator( const CBehaveSourceNode& source );

    /** A node of the type with the name, the place and the comment of the source node */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeNode( const TBehaviorTreeNodeType nodeType, const CBehaveSourceNode& source );

    /** Sets a number parameter from a property of the source: its value and the blackboard key that gives it ("<parameter>Key") */
    static void SetNumber( const TBehaviorTreeNodeDefinitionNoLockPtr& node, const CString& parameter, const CBehaveSourceNode& source, const CString& field, const Float32 defaultValue );

    static void SetNumber( CBehaviorTreeDecoratorDefinition& decorator, const CString& parameter, const CBehaveSourceNode& source, const CString& field, const Float32 defaultValue );

    /**
     *  Makes a test that compares a blackboard key with a property of the source: with its value, or with the key that gives it.
     *  @return false when values of the type of the key cannot be compared that way, the decorator is left as it was
     */
    bool MakeComparison( const CString& keyName, const TBlackboardOperation operation, const CBehaveSourceNode& source, const CString& field, CBehaviorTreeDecoratorDefinition& decorator ) const;

    /** A task that sets the key to the value of the property, or to the value of the key that gives it; NULL when the key does not take it */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeSetValue( const CString& keyName, const CBehaveSourceNode& source, const CString& field );

    /** A task that succeeds at once while the tests hold and fails otherwise: a condition that is a node of the source tree */
    TBehaviorTreeNodeDefinitionNoLockPtr MakeTestTask( const CBehaveSourceNode& source, const TDecoratorVector& tests, const bool requiresAll, const bool isInverted );

    /** Counts a class that is kept outside of external nodes, decorators and services */
    void CountExternal( const CString& className );

    /** Sets where the node was in the source diagram, to the right and downwards */
    void SetPlace( const TBehaviorTreeNodeDefinitionNoLockPtr& node, const Float32 x, const Float32 y );

    /** Adds a comment of the source to the node, the texts of a node are separated by a line end */
    void AddComment( const TBehaviorTreeNodeDefinitionNoLockPtr& node, const CString& text );

    /** Adds the key unless the blackboard has one of its name; a different type for the same name is noted */
    void AddKey( const CBlackboardKeyDefinition& key );

    /**
     *  Lets the node run only while tests hold.
     *  @param tests the tests, all of them conditions
     *  @param requiresAll false when one of them is enough
     *  @param isInverted true when the node runs if the combination of the tests does not hold
     *  @return the node, or a sequence around it when the node has decorators of its own that do not combine with the tests
     */
    static TBehaviorTreeNodeDefinitionNoLockPtr Guard( const TBehaviorTreeNodeDefinitionNoLockPtr& node, const TDecoratorVector& tests, const bool requiresAll, const bool isInverted );

    /** A task that finishes at once with the result */
    static TBehaviorTreeNodeDefinitionNoLockPtr MakeFinish( const CString& name, const bool isSuccess );

    /** Something of the source that the result does not or not exactly hold; the same text is kept once */
    void AddNote( const CString& note );

    const CString::StringVector& GetNotes( void ) const;

    /** The classes that became external nodes, decorators or services, with the number of objects of the class */
    const TClassCountMap& GetExternalClassCounts( void ) const;

    /** The role of these classes as the type descriptors name it: "task", "composite" or "decorator" */
    const TClassRoleMap& GetExternalClassRoles( void ) const;

    UInt32 GetNodeCount( void ) const;

    /**
     *  Completes the view data and checks the documents.
     *  @return false when the tree or the blackboard is not valid, the problem says why
     */
    bool Finish( CString& problem );

    private:

    static UInt32 CountNodes( const TBehaviorTreeNodeDefinitionNoLockPtr& node );

    CBehaviorTreeDefinition m_tree;
    CBlackboardDefinition m_blackboard;
    CBehaveViewData m_viewData;
    CBehaveTypeCatalogue m_types;
    CBehaveViewData::TPlaceMap m_places;
    CBehaveViewData::TTextMap m_comments;
    TClassCountMap m_externalClassCounts;
    TClassRoleMap m_externalClassRoles;
    CString::StringVector m_notes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVETREEIMPORT_H ? */
