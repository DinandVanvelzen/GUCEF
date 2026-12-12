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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGPROGRAMCOMPILER_H
#include "assetpluginUNREAL_CUnrealRigProgramCompiler.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGPROGRAMCOMPILER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGPROGRAMCOMPILER_H ? */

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

bool
CUnrealRigProgramCompiler::Compile( const CUnrealRigVMModel& model, ASSETCONVERTER::CAssetRigDocument& program, CORE::CString::StringVector& unsupported, CORE::CString& error )
{GUCEF_TRACE;

    (void) model;
    (void) program;
    unsupported.clear();
    error = "Compiling a rig program is not implemented yet";
    return false;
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
