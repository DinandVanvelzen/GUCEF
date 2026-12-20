/*
 *  assetpluginUNITY: converts NodeCanvas behavior trees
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYNODECANVASREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYNODECANVASREADER_H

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

/**
 *  Reads the behaviour trees of the "NodeCanvas" package: the JSON text of a graph asset, and the graphs that components of
 *  prefabs and scenes hold themselves. The connections of a node run in the order of the file, not by the places of the nodes.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityNodeCanvasReader : public CUnityBehaviorReader
{
    public:

    /** Whether the serialised object holds the text of a behaviour tree; the state machines and dialogue trees of the package are none */
    static bool IsTreeObject( const CORE::CDataNode& body );

    /** Reads the tree and adds its documents to the scene; false when there is no tree, which the report explains */
    static bool Import( CUnityProject& project, const CORE::CDataNode& body, const CORE::CString& name );

    virtual ~CUnityNodeCanvasReader();

    protected:

    virtual BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr Convert( const BEHAVETREE::CBehaveSourceNode& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual BEHAVETREE::CBehaviorTreeDecoratorDefinition ConvertCondition( const BEHAVETREE::CBehaveSourceNode& source ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::vector< CUnityReference >                    TReferenceVector;
    typedef GUCEF::map< CORE::CString, size_t >                 TIndexMap;
    typedef GUCEF::vector< GUCEF::vector< size_t > >            TLinkVector;
    typedef GUCEF::vector< const CORE::CDataNode* >             TNodeList;

    CUnityNodeCanvasReader( CUnityProject& project, BEHAVETREE::CBehaveTreeImport& result, const TReferenceVector& objects );

    static CORE::CString GetGraphText( const CORE::CDataNode& body );

    void ReadVariables( const CORE::CDataNode& graph );

    void ReadGroups( const CORE::CDataNode& graph );

    /** Reads the properties of a node or a task */
    void ReadFields( BEHAVETREE::CBehaveSourceNode& node, const CORE::CDataNode& data );

    BEHAVETREE::TBehaveSourceNodeNoLockPtr ReadTask( const CORE::CDataNode& task, const UInt32 depth );

    BEHAVETREE::TBehaveSourceNodeNoLockPtr ReadNode( const size_t index, const UInt32 depth );

    bool MakeTest( const BEHAVETREE::CBehaveSourceNode& source, BEHAVETREE::CBehaviorTreeDecoratorDefinition& test );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr ConvertTask( const BEHAVETREE::CBehaveSourceNode& source );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr ConvertDecorator( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& kind );

    const TReferenceVector& m_objects;
    TNodeList m_nodes;
    TLinkVector m_links;
    GUCEF::vector< bool > m_isReached;
    UInt32 m_readCount;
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYNODECANVASREADER_H ? */
