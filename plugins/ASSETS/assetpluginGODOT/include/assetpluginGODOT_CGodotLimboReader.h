/*
 *  assetpluginGODOT: behavior trees of the LimboAI addon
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

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTLIMBOREADER_H
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTLIMBOREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTBEHAVIORREADER_H
#include "assetpluginGODOT_CGodotBehaviorReader.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTBEHAVIORREADER_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTBEHAVIORREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace GODOT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a behavior tree of the LimboAI addon: a resource of the type "BehaviorTree" whose "root_task" is a sub resource.
 *
 *  - a task is a sub resource of the type of its class with its children in the array "children", which is the order in which
 *    they run; "custom_name" names it; a task of the project has the type of its base class and a script;
 *  - a parameter of the type BBVariant, BBFloat, ... holds a value or names a variable of the blackboard;
 *  - the variables are the properties "var/<name>/..." of the sub resource of the type "BlackboardPlan";
 *  - a comment (BTComment) is no task: its text goes to the view data. The addon stores no places of the tasks.
 */
class GUCEF_ASSETPLUGIN_GODOT_EXPORT_CPP CGodotLimboReader : public CGodotBehaviorReader
{
    public:

    static const char* const TreeType;      /**< "BehaviorTree" */

    virtual ~CGodotLimboReader();

    /** Imports the tree of a section, which is the main resource of a file or a sub resource */
    static bool Import( CWork& work, const CORE::CDataNode& section, const CORE::CString& name );

    /** The variables of a section of the type "BlackboardPlan" as a blackboard */
    static bool ImportPlan( CWork& work, const CORE::CDataNode& section, const CORE::CString& name );

    protected:

    virtual BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr Convert( const BEHAVETREE::CBehaveSourceNode& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual BEHAVETREE::CBehaviorTreeDecoratorDefinition ConvertCondition( const BEHAVETREE::CBehaveSourceNode& source ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGodotLimboReader( CWork& work, BEHAVETREE::CBehaveTreeImport& result );

    const CORE::CDataNode* FindSubSection( const CORE::CDataNode& section, const CORE::CString& property ) const;

    void ReadPlan( const CORE::CDataNode* plan );

    BEHAVETREE::CBehaveSourceField ReadParameter( const CORE::CString& name, const CORE::CDataNode& value );

    BEHAVETREE::TBehaveSourceNodeNoLockPtr ReadTask( const CORE::CDataNode& value, const UInt32 depth );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr ConvertDecorator( const BEHAVETREE::CBehaveSourceNode& source );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr ConvertTask( const BEHAVETREE::CBehaveSourceNode& source );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr ConvertSetVariable( const BEHAVETREE::CBehaveSourceNode& source );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr ConvertTrigger( const BEHAVETREE::CBehaveSourceNode& source );

    const CGodotDocument& m_document;
    UInt32 m_readCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GODOT */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTLIMBOREADER_H ? */
