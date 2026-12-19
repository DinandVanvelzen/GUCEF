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

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SPin
    {
        public:

        CORE::CString name;
        CORE::CString direction;                /**< "Input", "Output", "IO", "Visible", "Hidden" */
        CORE::CString cppType;
        CORE::CString defaultValue;             /**< the text form of the default, per leaf pin ("(X=1,Y=2,Z=3)") */
        CORE::CString boundVariablePath;        /**< the variable the pin is bound to, empty for none */
        Int32 parent;                           /**< index of the owning pin in the node, -1 for none */
        Int32 injectedNode;                     /**< index (in the nodes of the model) of the node injected on the pin, -1 for none */
        CORE::CString injectionInputPin;        /**< the pin of the injected node that takes the value of the pin, as a path within that node */
        CORE::CString injectionOutputPin;       /**< the pin of the injected node that gives the value back */

        SPin( void );
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SNode
    {
        public:

        CORE::CString objectName;               /**< the name of the node in its graph */
        CORE::CString className;                /**< RigVMUnitNode, RigVMDispatchNode, RigVMCollapseNode, ... */
        CORE::CString unitName;                 /**< ResolvedFunctionName of a unit node ("FRigUnit_GetTransform::Execute"), the dispatch notation of a dispatch node */
        CORE::CString templateNotation;
        CORE::CString nodeTitle;
        CORE::CString opCode;                   /**< array node: the operation without its enum prefix ("ArrayGetAtIndex") */
        CORE::CString referencedFunction;       /**< function reference: the name of the function in the function library */
        CORE::CString::StringVector preferredTypes;   /**< "Argument=Type" of the permutation the node was resolved to ("True=float,None") */
        Int32 graph;                            /**< index of the graph that holds the node */
        Int32 containedGraph;                   /**< collapse node: the graph it contains; function reference: the graph of the function it refers to; -1 otherwise */
        Int32 injectedOnNode;                   /**< injected node: the node whose pin it is injected on, -1 for a node of the graph */
        CORE::CString injectedOnPin;            /**< injected node: the path of that pin within its node */
        GUCEF::vector< SPin > pins;

        SNode( void );
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SLink
    {
        public:

        Int32 graph;
        CORE::CString sourcePinPath;            /**< "Node.Pin.SubPin" */
        CORE::CString targetPinPath;

        SLink( void );
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SVariable
    {
        public:

        CORE::CString name;
        CORE::CString typeCategory;             /**< the pin category of the variable type ("bool", "real", "struct", ...); empty for a variable that only has a C++ type */
        CORE::CString typeSubCategory;          /**< "double", "float", ... */
        CORE::CString typeObject;               /**< the struct or enum of the type (its object path), empty for none */
        CORE::CString cppType;                  /**< the C++ type text of a variable of a function ("float", "FVector", "TArray<FRigElementKey>") */
        bool isArray;
        CORE::CString defaultValue;

        SVariable( void );
    };

    typedef GUCEF::vector< SNode > TNodeVector;
    typedef GUCEF::vector< SLink > TLinkVector;
    typedef GUCEF::vector< SVariable > TVariableVector;

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SGraph
    {
        public:

        CORE::CString name;
        Int32 parentGraph;                      /**< the graph that holds the collapse node of this graph, -1 for a root graph */
        Int32 ownerNode;                        /**< the collapse node of the parent graph, -1 for none */
        bool isFunction;                        /**< a graph of the function library */
        TVariableVector localVariables;         /**< the variables local to the graph (of a function) */

        SGraph( void );
    };

    typedef GUCEF::vector< SGraph > TGraphVector;

    /**
     *  An element of the hierarchy of the rig (bone, null, control, curve, ...). Transforms are in the Unreal text form of
     *  a transform ("(Rotation=(X=0,Y=0,Z=0,W=1),Translation=(X=0,Y=0,Z=0),Scale3D=(X=1,Y=1,Z=1))"), centimetres and
     *  Unreal axes, as the literals of the program.
     */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SHierarchyElement
    {
        public:

        CORE::CString type;                     /**< "Bone", "Null", "Control", "Curve", "Reference", "RigidBody", "Connector", "Socket" */
        CORE::CString name;
        CORE::CString parentType;               /**< the type of the parent that drives the element ("Bone", ...), empty for none */
        CORE::CString parentName;
        CORE::CString::StringVector otherParents;   /**< "Type:Name:Weight" of the parents of a multi parent element that do not drive it */
        CORE::CString initial;                  /**< the initial transform, empty for an element without a transform */
        bool isInitialGlobal;                   /**< the initial transform is the global one: the archive did not hold the local one */
        CORE::CString offset;                   /**< control: the initial offset transform, local to the parent */
        CORE::CString controlType;              /**< control: "Bool", "Float", "Integer", "Vector2D", "Position", "Scale", "Rotator", "Transform", ... */
        CORE::CString animationType;            /**< control: "AnimationControl", "AnimationChannel", "ProxyControl", "VisualCue" */
        CORE::CString primaryAxis;              /**< control: "X", "Y", "Z" */
        bool isShapeVisible;                    /**< control */
        Float32 curveValue;                     /**< curve: the stored value */

        SHierarchyElement( void );
    };

    typedef GUCEF::vector< SHierarchyElement > THierarchyElementVector;

    CORE::CString name;                         /**< the name of the Control Rig asset */
    CORE::CString generatedClassPath;           /**< the generated class an AnimBlueprint node refers to (ControlRigClass) */
    CORE::CString previewMeshPath;
    TGraphVector graphs;
    TNodeVector nodes;
    TLinkVector links;
    TVariableVector variables;
    THierarchyElementVector hierarchy;          /**< the elements of the rig hierarchy in the order of the asset, parents first */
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
