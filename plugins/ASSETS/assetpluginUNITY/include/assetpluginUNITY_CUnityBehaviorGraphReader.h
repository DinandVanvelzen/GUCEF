/*
 *  assetpluginUNITY: converts graphs of the Unity Behavior package to behavior trees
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORGRAPHREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORGRAPHREADER_H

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
 *  Reads the graph asset of the Unity package "Behavior": the runtime graph that the editor stores in the asset, with the
 *  places, notes and node descriptions of the authoring graph beside it. Every graph module of the asset is a tree: the
 *  first one has the name of the asset, the others, which nodes of the first run, that name with a number.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityBehaviorGraphReader : public CUnityBehaviorReader
{
    public:

    /** Whether the file holds such a graph */
    static bool IsGraphFile( const CUnityYamlFile& file );

    /** Reads the graph and adds its documents to the scene; false when there is no tree, which the report explains */
    static bool Import( CUnityProject& project, const CUnityYamlFile& file, const CORE::CString& name );

    virtual ~CUnityBehaviorGraphReader();

    protected:

    virtual BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr Convert( const BEHAVETREE::CBehaveSourceNode& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual BEHAVETREE::CBehaviorTreeDecoratorDefinition ConvertCondition( const BEHAVETREE::CBehaveSourceNode& source ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< Int64, CORE::CString >                              TTreeNameMap;
    typedef GUCEF::map< CORE::CString, const CORE::CDataNode* >             TDataMap;

    CUnityBehaviorGraphReader( CUnityProject& project, BEHAVETREE::CBehaveTreeImport& result, const CUnityManagedReferences& references, const TTreeNameMap& treeNames );

    static CORE::CString GetIdText( const CORE::CDataNode& mapping, const CORE::CString& member );

    void ReadAuthoringGraph( const CUnityYamlFile& file, const bool hasNotes );

    void ReadVariables( const Int64 blackboardReference );

    BEHAVETREE::CBehaveSourceField ReadVariable( const CORE::CString& name, const Int64 id );

    BEHAVETREE::TBehaveSourceNodeNoLockPtr ReadNode( const Int64 id, const UInt32 depth );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr ConvertBranch( const BEHAVETREE::CBehaveSourceNode& source );

    const CUnityManagedReferences& m_objects;
    const TTreeNameMap& m_treeNames;
    TDataMap m_places;
    UInt32 m_readCount;
    bool m_isStartRoot;     /**< the root itself is the start node */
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORGRAPHREADER_H ? */
