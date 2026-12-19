/*
 *  assetpluginUNREAL: Compiles a RigVM model into a rig program document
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGPROGRAMCOMPILER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGPROGRAMCOMPILER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H
#include "assetpluginUNREAL_CUnrealRigVMModel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#include "AssetConverterLib_CAssetRigDocument.h"
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H ? */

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
 *  Compiles the model into the "rigprogram" document of gucefANIMATION (ANIMATION::CRigProgramDefinition): collapse nodes and
 *  function references are inlined, reroutes removed, the execute chains ordered per event (forward, backward,
 *  construction), the literals parsed from the default value text of the pins ("(X=1,Y=2,Z=3)", "(Type=Bone,Name=\"x\")"),
 *  the variables written with their defaults. Units that the runtime does not know are written to the program and listed in
 *  'unsupported' by name.
 *
 *  Execution: the nodes an event (BeginExecution: "forward", PrepareForExecution: "construction", InverseExecution:
 *  "backward") reaches through its execute pins are listed in the order they run. A branch (a unit node or a
 *  RigVMBranchNode) is a node of the program whose True and False outputs gate the nodes of its branches (the "$run" input
 *  of those nodes, combined with the gate of an enclosing branch by a MathBoolAnd node); the nodes behind its Completed pin
 *  run with the gate of the branch itself. Data nodes are not listed: the runtime runs them before their first user. Debug
 *  drawing nodes (names that start with "VisualDebug", "Debug" or "Draw") are left out and pass their value through.
 *
 *  Function references, collapse nodes and aggregate nodes are inlined, their node ids prefixed with the name of the node
 *  ("FootTrace/Add"); the local variables of a function become variables of the program named in the same way. The
 *  execute outputs of an inlined node all continue the chain, in pin order, whichever execute input of its return node
 *  the inner chain reaches.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealRigProgramCompiler
{
    public:

    /** 'notes' receives what was approximated or left out that is no unit: a node reached by several execution paths, a function that is not in the library, ... */
    static bool Compile( const CUnrealRigVMModel& model, ASSETCONVERTER::CAssetRigDocument& program, CORE::CString::StringVector& unsupported, CORE::CString::StringVector& notes, CORE::CString& error );

    static bool Compile( const CUnrealRigVMModel& model, ASSETCONVERTER::CAssetRigDocument& program, CORE::CString::StringVector& unsupported, CORE::CString& error );

    private:
    CUnrealRigProgramCompiler( void );      /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGPROGRAMCOMPILER_H ? */
