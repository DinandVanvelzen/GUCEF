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
 *  with CUnrealRigVMLinkReader). The functions of the function library are read as graphs of their own (isFunction), the
 *  nodes injected on pins (the editor puts nodes such as debug drawing and interpolation on the pin of another node) as nodes
 *  of the graph that hold the name of the host node and pin. Function reference nodes get the graph of the function they
 *  refer to as 'containedGraph'.
 *
 *  Forms: UE 5.0 (the Model and FunctionLibrary properties of the blueprint), UE 5.1 and later (RigVMClient with Models and
 *  FunctionLibrary; the referenced function as ReferencedNodePtr or, from UE 5.3, as the library pointer of the function
 *  header). The hierarchy of the rig (bones, nulls, controls, curves) is read from the RigHierarchy export of the blueprint
 *  with CUnrealRigHierarchyReader into 'hierarchy'; a hierarchy that cannot be read leaves it empty and adds a note.
 */
class CIUnrealOodleProvider;

class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealRigVMModelReader
{
    public:

    CUnrealRigVMModelReader( void );

    bool Read( CUnrealPackage& package, UInt32 exportIndex, CUnrealRigVMModel& out );

    /** The Oodle provider for compressed hierarchies; NULL (the default): such a hierarchy is left out with a note */
    void SetOodleProvider( CIUnrealOodleProvider* provider );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealRigVMModelReader( const CUnrealRigVMModelReader& src );            /**< not implemented */
    CUnrealRigVMModelReader& operator=( const CUnrealRigVMModelReader& src ); /**< not implemented */

    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
    CIUnrealOodleProvider* m_oodle;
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
