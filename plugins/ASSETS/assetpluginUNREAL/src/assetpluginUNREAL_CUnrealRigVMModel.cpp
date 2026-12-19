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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H
#include "assetpluginUNREAL_CUnrealRigVMModel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealRigVMModel::SPin::SPin( void )
    : name()
    , direction()
    , cppType()
    , defaultValue()
    , boundVariablePath()
    , parent( -1 )
    , injectedNode( -1 )
    , injectionInputPin()
    , injectionOutputPin()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealRigVMModel::SNode::SNode( void )
    : objectName()
    , className()
    , unitName()
    , templateNotation()
    , nodeTitle()
    , opCode()
    , referencedFunction()
    , preferredTypes()
    , graph( -1 )
    , containedGraph( -1 )
    , injectedOnNode( -1 )
    , injectedOnPin()
    , pins()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealRigVMModel::SLink::SLink( void )
    : graph( -1 )
    , sourcePinPath()
    , targetPinPath()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealRigVMModel::SGraph::SGraph( void )
    : name()
    , parentGraph( -1 )
    , ownerNode( -1 )
    , isFunction( false )
    , localVariables()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealRigVMModel::SHierarchyElement::SHierarchyElement( void )
    : type()
    , name()
    , parentType()
    , parentName()
    , otherParents()
    , initial()
    , isInitialGlobal( false )
    , offset()
    , controlType()
    , animationType()
    , primaryAxis()
    , isShapeVisible( true )
    , curveValue( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealRigVMModel::SVariable::SVariable( void )
    : name()
    , typeCategory()
    , typeSubCategory()
    , typeObject()
    , cppType()
    , isArray( false )
    , defaultValue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealRigVMModel::CUnrealRigVMModel( void )
    : name()
    , generatedClassPath()
    , previewMeshPath()
    , graphs()
    , nodes()
    , links()
    , variables()
    , hierarchy()
    , notes()
{GUCEF_TRACE;

}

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
