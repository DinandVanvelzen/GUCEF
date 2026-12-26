/*
 *  assetpluginUNREAL: A Blueprint as the source states it: the component tree, the defaults and the counts of its graphs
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  A Blueprint read from an editor package: the components of its construction script in parent first order (the root has parentIndex
 *  -1), the tagged properties of the class default object, and the counts of what its graphs hold. The logic of the graphs is not
 *  read; the counts are what is reported about it.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealBlueprint
{
    public:

    enum EKind
    {
        KIND_BLUEPRINT = 0,
        KIND_ANIMBLUEPRINT,
        KIND_WIDGETBLUEPRINT,
        KIND_CONTROLRIGBLUEPRINT,
        KIND_EDITORUTILITY,
        KIND_OTHER
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SComponent
    {
        public:

        CORE::CString name;                 /**< the variable name of the component */
        CORE::CString className;            /**< the class of the component, for example StaticMeshComponent */
        Int32 templateExport;               /**< the export of the component template, -1 when there is none */
        Int32 parentIndex;                  /**< the index of the parent in the component list, -1 for a root */
        CORE::CString parentNativeName;     /**< the name of a component of the native parent class that this one attaches to, empty when none */
        CORE::CString attachSocket;         /**< the socket or bone of the parent, empty when none */
        CORE::CDataNode properties;         /**< the tagged properties of the template, the root node holds one child per property */

        SComponent( void );
    };

    typedef GUCEF::vector< SComponent > TComponentVector;

    /** An entry of the InheritableComponentHandler: the template with which this Blueprint overrides a component of a parent Blueprint */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SComponentOverride
    {
        public:

        CORE::CString ownerClass;           /**< the name of the class of the Blueprint that defines the component, for example BP_Base_C */
        CORE::CString variableName;         /**< the variable name of the component in that Blueprint */
        CORE::CString className;            /**< the class of the component, empty when the record states none */
        CORE::CDataNode properties;         /**< the tagged properties of the overriding template: only the properties that differ from the template of the parent */

        SComponentOverride( void );
    };

    typedef GUCEF::vector< SComponentOverride > TOverrideVector;

    CORE::CString name;
    EKind kind;
    CORE::CString parentClassPath;          /**< the object path of the parent class, for example /Script/Engine.Actor */
    CORE::CString generatedClassName;
    TComponentVector components;
    TOverrideVector overrides;              /**< the records of the InheritableComponentHandler: overrides of components of the parent Blueprints */
    CORE::CDataNode defaults;               /**< the tagged properties of the class default object */
    UInt32 eventGraphNodes;
    UInt32 functions;
    UInt32 macros;
    UInt32 timelines;
    UInt32 addComponentNodes;               /**< the components that the graphs add (K2Node_AddComponent) */

    CUnrealBlueprint( void );

    /** The kind of a Blueprint export from its class name (Blueprint, AnimBlueprint, WidgetBlueprint, ControlRigBlueprint, EditorUtility*) */
    static EKind KindOfClass( const CORE::CString& className );

    /** The number of graph nodes, functions, macros, timelines and added components */
    UInt32 GetLogicCount( void ) const;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H ? */
