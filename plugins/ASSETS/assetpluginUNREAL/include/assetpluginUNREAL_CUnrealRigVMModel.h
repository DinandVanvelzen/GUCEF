/*
 *  assetpluginUNREAL: The RigVM editor model of a Control Rig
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  What the RigVM model of a ControlRigBlueprint holds that the conversion needs, read from the editor objects (not from the
 *  compiled VM): the graphs (the main graph, the contained graphs of collapse nodes, the function library), their nodes
 *  (unit nodes by the resolved function name, dispatch, select, reroute, variable, array, collapse, function reference and
 *  function entry/return nodes) with their pins, the links between pins and the variables of the rig.
 *
 *  Pins of a node form a tree: 'parent' is the index of the owning pin in the same node, -1 for a top level pin. The path
 *  of a pin is "Node.Pin.SubPin" as the links name it.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealRigVMModel
{
    public:

    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SPin
    {
        CORE::CString name;
        CORE::CString direction;                /**< "Input", "Output", "IO", "Visible", "Hidden" */
        CORE::CString cppType;
        CORE::CString defaultValue;             /**< the text form of the default, per leaf pin ("(X=1,Y=2,Z=3)") */
        Int32 parent;                           /**< index of the owning pin in the node, -1 for none */

        SPin( void );
    };

    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SNode
    {
        CORE::CString objectName;               /**< the name of the node in its graph */
        CORE::CString className;                /**< RigVMUnitNode, RigVMDispatchNode, RigVMCollapseNode, ... */
        CORE::CString unitName;                 /**< ResolvedFunctionName of a unit node ("FRigUnit_GetTransform::Execute"), the dispatch notation of a dispatch node */
        CORE::CString templateNotation;
        CORE::CString nodeTitle;
        Int32 graph;                            /**< index of the graph that holds the node */
        Int32 containedGraph;                   /**< collapse node: the graph it contains; function reference: the graph of the function it refers to; -1 otherwise */
        GUCEF::vector< SPin > pins;

        SNode( void );
    };

    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SLink
    {
        Int32 graph;
        CORE::CString sourcePinPath;            /**< "Node.Pin.SubPin" */
        CORE::CString targetPinPath;

        SLink( void );
    };

    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SGraph
    {
        CORE::CString name;
        Int32 parentGraph;                      /**< the graph that holds the collapse node of this graph, -1 for a root graph */
        Int32 ownerNode;                        /**< the collapse node of the parent graph, -1 for none */
        bool isFunction;                        /**< a graph of the function library */

        SGraph( void );
    };

    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SVariable
    {
        CORE::CString name;
        CORE::CString typeCategory;             /**< the pin category of the variable type ("bool", "real", "struct", ...) */
        CORE::CString typeObject;               /**< the struct or enum of the type, empty for none */
        CORE::CString defaultValue;

        SVariable( void );
    };

    typedef GUCEF::vector< SNode > TNodeVector;
    typedef GUCEF::vector< SLink > TLinkVector;
    typedef GUCEF::vector< SGraph > TGraphVector;
    typedef GUCEF::vector< SVariable > TVariableVector;

    CORE::CString name;                         /**< the name of the Control Rig asset */
    CORE::CString generatedClassPath;           /**< the generated class an AnimBlueprint node refers to (ControlRigClass) */
    CORE::CString previewMeshPath;
    TGraphVector graphs;
    TNodeVector nodes;
    TLinkVector links;
    TVariableVector variables;
    CORE::CString::StringVector notes;

    CUnrealRigVMModel( void );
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H ? */
