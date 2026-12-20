/*
 *  assetpluginUNITY: converts Behavior Designer trees to behavior trees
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERREADER_H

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

class CUnityBehaviorDesignerData;

/**
 *  Reads the trees of the "Behavior Designer" package: external tree assets and the trees that components of prefabs and
 *  scenes hold. The conditional tasks that lead a sequence with an abort type become conditions of the sequence that abort.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityBehaviorDesignerReader : public CUnityBehaviorReader
{
    public:

    /** Whether the serialised object holds such a tree */
    static bool IsTreeObject( const CORE::CDataNode& body );

    /** Reads the tree and adds its documents to the scene; false when there is no tree, which the report explains */
    static bool Import( CUnityProject& project, const CORE::CDataNode& body, const CORE::CString& name );

    virtual ~CUnityBehaviorDesignerReader();

    protected:

    virtual BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr Convert( const BEHAVETREE::CBehaveSourceNode& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual BEHAVETREE::CBehaviorTreeDecoratorDefinition ConvertCondition( const BEHAVETREE::CBehaveSourceNode& source ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CUnityBehaviorDesignerReader( CUnityProject& project, BEHAVETREE::CBehaveTreeImport& result, const CUnityBehaviorDesignerData& data );

    /** The task with the names that its script gives and with the assets in place of their numbers, the tasks below it likewise */
    BEHAVETREE::TBehaveSourceNodeNoLockPtr Resolve( const BEHAVETREE::CBehaveSourceNode& source );

    BEHAVETREE::CBehaveSourceField ResolveObject( const BEHAVETREE::CBehaveSourceField& field );

    bool IsConditional( const BEHAVETREE::CBehaveSourceNode& source );

    /** Makes the decorator that tests a condition of the package; false for a condition that stays external */
    bool MakeTest( const BEHAVETREE::CBehaveSourceNode& source, BEHAVETREE::CBehaviorTreeDecoratorDefinition& test );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr ConvertComposite( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& kind );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr ConvertAction( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& kind );

    const CUnityBehaviorDesignerData& m_data;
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERREADER_H ? */
