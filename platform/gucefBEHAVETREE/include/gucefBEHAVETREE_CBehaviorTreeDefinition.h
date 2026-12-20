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

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#define GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREENODEDEFINITION_H
#include "gucefBEHAVETREE_CBehaviorTreeNodeDefinition.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREENODEDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREENODEDEFINITION_H ? */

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

class CBehaviorTreeDefinition;

typedef CORE::CTSharedPtr< CBehaviorTreeDefinition, MT::CNoLock >   TBehaviorTreeDefinitionNoLockPtr;

/**
 *  A behavior tree: the name of its blackboard and its root node, the contents of a behavior tree file.
 *
 *  A behavior tree file is named "<name>.gupbt.<codec>", for example "wolf.gupbt.json". The last extension names the
 *  data store codec of the CORE codec registry that reads and writes the file ("json", "dnc" for the binary data node
 *  form, "xml", ...). The contents are a data tree, shown here in its JSON form:
 *    { "format": "gupbt", "version": 1, "name": "wolf", "blackboard": "wolf",
 *      "root": { "type", "name", "class", "weight", "parameters": { ... },
 *                "children": [ { node } ],
 *                "decorators": [ { "type", "name", "class", "flowAbortMode", "inverse", "notify", "parameters": { ... }, "condition": { ... } } ],
 *                "decoratorOps": [ { "operation", "number" } ],
 *                "services": [ { "class", "name", "interval", "randomDeviation", "parameters": { ... } } ] } }
 *  Members that equal their default are left out. Members this version does not know are ignored.
 *  The root node is shared by the copies of a definition.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaviorTreeDefinition : public CORE::CIConfigurable
{
    public:

    static const CString FormatName;        /**< "gupbt" */
    static const CString FileExtension;     /**< ".gupbt", followed by the extension of the codec */
    static const CString DefaultCodecName;  /**< "json" */
    static const UInt32 FormatVersion;      /**< the version this class writes, 1 */

    CBehaviorTreeDefinition( void );

    explicit CBehaviorTreeDefinition( const CString& name );

    virtual ~CBehaviorTreeDefinition();

    const CString& GetName( void ) const;

    void SetName( const CString& name );

    /** The name of the blackboard definition that the tree reads and writes */
    const CString& GetBlackboardName( void ) const;

    void SetBlackboardName( const CString& blackboardName );

    const TBehaviorTreeNodeDefinitionNoLockPtr& GetRoot( void ) const;

    void SetRoot( const TBehaviorTreeNodeDefinitionNoLockPtr& root );

    /** Checks that the tree has a root and checks the nodes of the tree */
    bool Validate( CString& problem ) const;

    /**
     *  Replaces the contents with the tree, when the tree cannot be read the contents are left as they were.
     *  The tree is the document itself or has the document as its only child.
     */
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The file name of a behavior tree named so in the given codec, "<name>.gupbt.<codec>" */
    static CString MakeFileName( const CString& name, const CString& codecName = DefaultCodecName );

    /** Reads a behavior tree file from disk with the codec selected by the last extension of the file name */
    bool LoadFromFile( const CString& path );

    /** Writes a behavior tree file to disk with the codec selected by the last extension of the file name */
    bool SaveToFile( const CString& path ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    bool operator==( const CBehaviorTreeDefinition& other ) const;

    bool operator!=( const CBehaviorTreeDefinition& other ) const;

    private:

    CString m_name;
    CString m_blackboardName;
    TBehaviorTreeNodeDefinitionNoLockPtr m_root;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H ? */
