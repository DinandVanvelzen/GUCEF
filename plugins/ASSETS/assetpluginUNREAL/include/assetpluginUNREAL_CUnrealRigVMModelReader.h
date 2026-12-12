/*
 *  assetpluginUNREAL: Reads the RigVM model of a ControlRigBlueprint export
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODELREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODELREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H
#include "assetpluginUNREAL_CUnrealRigVMModel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H ? */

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
 *  Reads a ControlRigBlueprint export into a CUnrealRigVMModel: the NewVariables, the RigVMGraph exports with the outer chain
 *  that gives the nesting (collapse node contained graphs, function library), the nodes with their pins and the links (read
 *  with CUnrealRigVMLinkReader). The hierarchy (bones, nulls, controls) of the rig is read by the same class from WS17k on.
 *
 *  STUB: filled in by the sub work package WS17j. Until then Read() fails with an error that says "not implemented yet".
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealRigVMModelReader
{
    public:

    CUnrealRigVMModelReader( void );

    bool Read( CUnrealPackage& package, UInt32 exportIndex, CUnrealRigVMModel& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealRigVMModelReader( const CUnrealRigVMModelReader& src );            /**< not implemented */
    CUnrealRigVMModelReader& operator=( const CUnrealRigVMModelReader& src ); /**< not implemented */

    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODELREADER_H ? */
