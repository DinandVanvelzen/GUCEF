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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#include "AssetConverterLib_CAssetRigDocument.h"
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetRigDocument::KindIkRig = "ikrig";
const CORE::CString CAssetRigDocument::KindRetargeter = "retargeter";
const CORE::CString CAssetRigDocument::KindRigProgram = "rigprogram";

/*-------------------------------------------------------------------------*/

CAssetRigDocument::CAssetRigDocument( void )
    : kind()
    , name()
    , document( "document", GUCEF_DATATYPE_OBJECT )
    , references()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetRigDocument::IsKnownKind( const CORE::CString& kind )
{GUCEF_TRACE;

    return KindIkRig == kind || KindRetargeter == kind || KindRigProgram == kind;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
