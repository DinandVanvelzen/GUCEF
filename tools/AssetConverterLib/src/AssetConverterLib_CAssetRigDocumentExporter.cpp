/*
 *  AssetConverterLib: writes the rig documents of a scene as files of the intermediate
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

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H
#include "AssetConverterLib_CAssetRigDocumentExporter.h"
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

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

const CORE::CString CAssetRigDocumentExporter::FolderSuffix = ".rigdocs";

/*-------------------------------------------------------------------------*/

bool
CAssetRigDocumentExporter::AppliesTo( const CAssetScene& scene )
{GUCEF_TRACE;

    return !scene.rigDocuments.empty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRigDocumentExporter::PredictDocumentPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString& kind,
                                                const CORE::CString& documentName, const CORE::CString& codecName )
{GUCEF_TRACE;

    (void) intermediateDir;
    (void) assetPath;
    (void) kind;
    (void) documentName;
    (void) codecName;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRigDocumentExporter::Export( CAssetScene& scene, const CORE::CString& intermediateDir, const CORE::CString& assetPath, CConversionReport& report,
                                   const CORE::CString& codecName )
{GUCEF_TRACE;

    (void) intermediateDir;
    (void) codecName;
    if ( scene.rigDocuments.empty() )
        return true;
    report.AddSkipped( "rigdocs", assetPath, "The export of the " + CORE::UInt64ToString( scene.rigDocuments.size() ) + " rig documents is not implemented yet" );
    return false;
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
