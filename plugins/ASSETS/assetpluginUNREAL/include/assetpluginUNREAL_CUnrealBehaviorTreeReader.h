/*
 *  assetpluginUNREAL: reader of the BehaviorTree assets of Unreal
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORTREEREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORTREEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#include "gucefBEHAVETREE_CBehaviorTreeDefinition.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#include "gucefBEHAVETREE_CBlackboardDefinition.h"
#define GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H
#include "assetpluginUNREAL_CUnrealAiAssetReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#include "assetpluginUNREAL_CUnrealDataExporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a BehaviorTree export and the nodes that its package holds into a BEHAVETREE::CBehaviorTreeDefinition.
 *
 *  The tree: RootNode (with RootDecorators and RootDecoratorOps), BlackboardAsset (its name is the blackboard of the definition,
 *  its package a reference, its key types decide which comparison a blackboard decorator makes). A composite holds its Children,
 *  each a BTCompositeChild with a ChildComposite or a ChildTask, the Decorators and DecoratorOps of that link and the Services
 *  of the composite itself.
 *
 *  Converted with the semantics of the runtime: BTComposite_Selector, _Sequence, _SimpleParallel (FinishMode), BTTask_Wait,
 *  BTTask_MoveTo, BTTask_MoveDirectlyToward, BTTask_RunBehavior (BehaviorAsset, a reference), BTDecorator_Blackboard (key,
 *  operation of the key type, IntValue, FloatValue, StringValue, FlowAbortMode, bInverseCondition, NotifyObserver).
 *  The defaults of the properties that the editor does not store are the defaults of the classes of the engine.
 *
 *  Every other class becomes an external node, decorator or service of the same class name whose parameters are the properties
 *  of the object (values as attributes, enumerations by their entry with the enumeration name as "<name>Enum", structures and
 *  arrays as child nodes of the data form of CUnrealDataExporter). That covers the Blueprint classes (BTT_*_C, BTD_*_C, BTS_*_C),
 *  whose logic the game provides through the task registry of gucefBEHAVETREE, and the native classes that the runtime has no
 *  implementation for. GetExternalClassCounts() lists them by class name with the number of objects.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealBehaviorTreeReader : public CUnrealAiAssetReader
{
    public:

    typedef GUCEF::map< CORE::CString, UInt32 > TClassCountMap;

    CUnrealBehaviorTreeReader( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver );

    virtual ~CUnrealBehaviorTreeReader();

    /** Reads the BehaviorTree export; false when the tree cannot be read or has no root node */
    bool Read( UInt32 exportIndex, BEHAVETREE::CBehaviorTreeDefinition& tree );

    /** Every node, decorator and service class that was read, with the number of objects of the class */
    const TClassCountMap& GetClassCounts( void ) const;

    /** The classes that became external nodes, decorators or services, with the number of objects of the class */
    const TClassCountMap& GetExternalClassCounts( void ) const;

    UInt32 GetNodeCount( void ) const;

    UInt32 GetDecoratorCount( void ) const;

    UInt32 GetServiceCount( void ) const;

    /** The blackboard definition that the tree named, when its package was found and read; NULL otherwise */
    const BEHAVETREE::CBlackboardDefinition* GetBlackboard( void ) const;

    private:

    typedef BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr TNodePtr;

    TNodePtr ReadNode( const CORE::CDataNode* reference, const CORE::CDataNode* decorators, const CORE::CDataNode* decoratorOps, UInt32 depth );

    void ReadComposite( BEHAVETREE::CBehaviorTreeNodeDefinition& node, const CORE::CDataNode& properties, UInt32 depth );

    bool ReadDecorators( BEHAVETREE::CBehaviorTreeNodeDefinition& node, const CORE::CDataNode* decorators, const CORE::CDataNode* decoratorOps );

    bool ReadDecorator( const CORE::CDataNode* reference, BEHAVETREE::CBehaviorTreeDecoratorDefinition& decorator );

    void ReadBlackboardCondition( const CORE::CString& className, const CORE::CDataNode& properties, BEHAVETREE::CBehaviorTreeDecoratorDefinition& decorator );

    void ReadServices( BEHAVETREE::CBehaviorTreeNodeDefinition& node, const CORE::CDataNode* services );

    void ReadExternalParameters( const CORE::CDataNode& properties, const char* const* skipped, CORE::CDataNode& parameters );

    void ReadBlackboard( const CORE::CDataNode& properties, BEHAVETREE::CBehaviorTreeDefinition& tree );

    void CountExternal( const CORE::CString& className );

    /** The type of the blackboard key; false when the blackboard is not known or has no such key */
    bool FindKeyType( const CORE::CString& keyName, BEHAVETREE::TBlackboardKeyType& keyType ) const;

    private:

    CUnrealDataExporter m_exporter;
    BEHAVETREE::CBlackboardDefinition m_blackboard;
    bool m_isBlackboardKnown;
    TClassCountMap m_classCounts;
    TClassCountMap m_externalClassCounts;
    UInt32 m_nodeCount;
    UInt32 m_decoratorCount;
    UInt32 m_serviceCount;
    GUCEF::vector< UInt32 > m_path;     /**< the exports of the nodes that are being read, from the root */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORTREEREADER_H ? */
