/*
 *  assetpluginUNITY: converts behavior trees whose nodes are objects or components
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYNODEASSETTREEREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYNODEASSETTREEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORREADER_H
#include "assetpluginUNITY_CUnityBehaviorReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CUnityManagedReferences;
class CUnityYamlFile;

/**
 *  Reads behavior trees that a project builds from script objects of its own, the form that many small packages and tutorials
 *  share: a tree object with a root node, nodes that hold their child or the list of their children, each an object of the
 *  same file or an object that the tree holds by reference. What a node does is told by the name of its class: the usual
 *  names of composites, decorators and waiting tasks are converted, every other class is a task or composite of the product.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityNodeAssetTreeReader : public CUnityBehaviorReader
{
    public:

    /** Whether the file holds such a tree */
    static bool IsTreeFile( const CUnityYamlFile& file );

    /** Reads the tree and adds its documents to the scene; false when there is no tree, which the report explains */
    static bool Import( CUnityProject& project, const CUnityYamlFile& file, const CORE::CString& name );

    virtual ~CUnityNodeAssetTreeReader();

    protected:

    virtual BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr Convert( const BEHAVETREE::CBehaveSourceNode& source ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** A node of the file: its members, its class and what it is found by */
    class CNodeObject
    {
        public:

        const CORE::CDataNode* body;
        CORE::CString className;
        CORE::CString name;

        CNodeObject( void );
    };

    CUnityNodeAssetTreeReader( CUnityProject& project, BEHAVETREE::CBehaveTreeImport& result, const CUnityYamlFile& file, const CUnityManagedReferences& objects );

    static const CORE::CDataNode* FindRootMember( const CORE::CDataNode& body );

    static bool IsNodeBody( const CORE::CDataNode& body );

    /** The node that a member refers to, by file ID or by reference */
    bool FindNode( const CORE::CDataNode* reference, CNodeObject& node );

    BEHAVETREE::TBehaveSourceNodeNoLockPtr ReadNode( const CNodeObject& object, const UInt32 depth );

    void ReadBlackboard( const CORE::CDataNode& tree );

    const CUnityYamlFile& m_file;
    const CUnityManagedReferences& m_objects;
    GUCEF::set< const CORE::CDataNode* > m_read;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace UNITY */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYNODEASSETTREEREADER_H ? */
