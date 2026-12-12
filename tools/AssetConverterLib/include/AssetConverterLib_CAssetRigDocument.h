/*
 *  AssetConverterLib: a rig document (IK rig, retargeter, rig program) of the intermediate model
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

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H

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

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A document that gucefANIMATION reads and executes to rig a skeleton: an IK rig (ANIMATION::CIkRigDefinition), a
 *  retargeter (ANIMATION::CRetargeterDefinition) or a rig program (ANIMATION::CRigProgramDefinition). The importer of the
 *  source fills 'document' in the GUCEF form of the kind ({ "format", "version", ... }); the rig document exporter writes it
 *  as "<name>.<kind>.<codec>" next to the asset (the data node file naming of the converter: the codec is the data store
 *  codec of the last extension, see CDataFileCodec).
 *
 *  'references' are the assets the document names (the IK rigs of a retargeter, the program of a rig node), as paths in
 *  the pack while the importer fills them and as intermediate VFS paths after the exporter rewrote them.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetRigDocument
{
    public:

    typedef GUCEF::vector< CAssetRigDocument > TRigDocumentVector;

    static const CORE::CString KindIkRig;           /**< "ikrig": first extension of "<name>.ikrig.<codec>" */
    static const CORE::CString KindRetargeter;      /**< "retargeter": "<name>.retargeter.<codec>" */
    static const CORE::CString KindRigProgram;      /**< "rigprogram": "<name>.rigprogram.<codec>" */

    CORE::CString kind;                             /**< KindIkRig, KindRetargeter or KindRigProgram */
    CORE::CString name;                             /**< the name of the document; unique per kind within a scene */
    CORE::CDataNode document;                       /**< the document of the kind */
    CORE::CString::StringVector references;         /**< the assets the document names */

    CAssetRigDocument( void );

    /** Whether the kind is one of the three above */
    static bool IsKnownKind( const CORE::CString& kind );
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H ? */
