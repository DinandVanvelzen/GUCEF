/*
 *  assetpluginUNREAL: An AnimBlueprint of Unreal as the reader gives it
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINS_H
#include "assetpluginUNREAL_CUnrealEdGraphPins.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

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
 *  What an AnimBlueprint holds that the conversion needs, read from its editor graphs: the pose nodes and the nodes of the
 *  rule graphs with their pins (by export index), the state machines with their states and transitions, the variables with
 *  the values of the class default object, the variables the event graphs write and the compiled state machines.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealAnimBlueprint
{
    public:

    /** A node of a graph: the name of its class, its properties with the tagged "Node" struct and its pins */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SPoseNode
    {
        public:

        CORE::CString className;
        Int32 exportIndex;
        CORE::CDataNode node;               /**< the properties of the export, the tagged 'Node' struct among them */
        CUnrealEdGraphPins::TPinVector pins;

        SPoseNode( void );
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SState
    {
        public:

        CORE::CString name;
        Int32 exportIndex;
        Int32 resultNode;                   /**< export index of the AnimGraphNode_StateResult of the state graph, -1 for none */
        bool conduit;
        bool alias;
        bool globalAlias;
        GUCEF::vector< Int32 > aliasedStates;   /**< indices into the states of the machine */
        bool alwaysResetOnEntry;

        SState( void );
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP STransition
    {
        public:

        Int32 exportIndex;
        Int32 fromState;                    /**< index into the states of the machine */
        Int32 toState;
        Float64 crossfade;
        CORE::CString blendMode;
        CORE::CString logicType;
        Int32 priority;
        bool automaticRule;
        bool bidirectional;
        Float64 automaticRuleTime;
        Int32 ruleResultNode;               /**< export index of the AnimGraphNode_TransitionResult, -1 for none */

        STransition( void );
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SStateMachine
    {
        public:

        CORE::CString name;
        Int32 exportIndex;
        Int32 entryState;
        GUCEF::vector< SState > states;
        GUCEF::vector< STransition > transitions;

        SStateMachine( void );
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SVariable
    {
        public:

        CORE::CString name;
        CORE::CString category;
        CORE::CString subCategory;
        CORE::CString subCategoryObject;
        CORE::CString defaultText;
        bool hasCdoValue;
        CORE::CDataNode cdoValue;

        SVariable( void );
    };

    typedef GUCEF::map< Int32, SPoseNode > TNodeMap;
    typedef GUCEF::vector< SStateMachine > TStateMachineVector;
    typedef GUCEF::vector< SVariable > TVariableVector;

    CORE::CString name;
    CORE::CString skeletonPath;
    TNodeMap nodes;                         /**< by export index: the pose nodes and the nodes of the rule graphs */
    TStateMachineVector machines;
    TVariableVector variables;
    Int32 rootNode;                         /**< export index of the AnimGraphNode_Root, -1 for none */
    CORE::CString::StringVector variablesWrittenByLogic;
    CORE::CDataNode baked;                  /**< BakedStateMachines of the generated class as read */
    CORE::CString::StringVector notes;

    CUnrealAnimBlueprint( void );
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H ? */
