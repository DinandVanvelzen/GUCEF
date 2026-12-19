/*
 *  assetpluginUNREAL: Reads an IKRigDefinition export into an IK rig document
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALIKRIGREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALIKRIGREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#include "AssetConverterLib_CAssetRigDocument.h"
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H ? */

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
 *  Reads an IKRigDefinition export (every release: 5.0 to 5.6) into the "ikrig" document: the skeleton of the rig (bones, parents,
 *  reference pose), the retarget root, the retarget chains, the goals and the solvers (the object solvers of 5.1 to 5.5, the
 *  InstancedStruct solver stack of 5.6), with the members that a release does not write at their defaults.
 *
 *  The document is the form of ANIMATION::CIkRigDefinition in the units and axes of Unreal (centimetres, Z up); the normaliser
 *  converts them. The full body IK solver (the PBIK solver of 5.1 to 5.3, the FBIK solver of 5.4 and 5.5, the full body IK solver
 *  struct of 5.6) becomes the solver of type "fullBodyIK" with its goals and per bone settings (CFullBodyIkSolver); a solver of
 *  another class is kept as an entry of that type without settings and named in the notes. The document name is the name of
 *  the IKRigDefinition object; "previewMesh" holds the object path of the preview mesh of the rig.
 *
 *  Read() fails, with the reason in GetError(), for a rig without bones, with parent indices that do not match the bones or that
 *  ANIMATION::CIkRigDefinition::Validate() refuses.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealIkRigReader
{
    public:

    CUnrealIkRigReader( void );

    bool Read( CUnrealPackage& package, UInt32 exportIndex, ASSETCONVERTER::CAssetRigDocument& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealIkRigReader( const CUnrealIkRigReader& src );            /**< not implemented */
    CUnrealIkRigReader& operator=( const CUnrealIkRigReader& src ); /**< not implemented */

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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALIKRIGREADER_H ? */
