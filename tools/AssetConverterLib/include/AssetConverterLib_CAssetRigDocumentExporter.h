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

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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

class CConversionReport;

/*-------------------------------------------------------------------------*/

/**
 *  The rig document step of a conversion, run by the pipeline for a scene that has rig documents, after the animation
 *  graph exporter and before the sidecar. It writes per document "<stem>.rigdocs/<name>.<kind>.<codec>" (CDataFileCodec
 *  naming: the codec is the data store codec of the last extension, "json" by default), rewrites the references of the
 *  documents to the intermediate VFS paths of the files that the conversion of the referenced asset writes
 *  (PredictDocumentPath()), and validates each document by reading it back through the gucefANIMATION class of its kind.
 *
 *  References: the members "sourceIkRig" and "targetIkRig" of a retargeter hold, as the importer wrote them, the path in
 *  the pack of the asset that holds the IK rig, with the members "sourceIkRigObject" and "targetIkRigObject" naming the IK
 *  rig document in that asset. The exporter makes the members the paths of the files that the conversion of that asset
 *  writes and removes the object members; a reference without an object member (an asset that is not in the pack) stays.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetRigDocumentExporter
{
    public:

    static const CORE::CString FolderSuffix;        /**< ".rigdocs" */
    static const UInt32 Version = 1;

    /** Whether the scene has rig documents */
    static bool AppliesTo( const CAssetScene& scene );

    /**
     *  The file that Export() writes for the document 'documentName' of kind 'kind' of the asset 'assetPath'; empty for an
     *  unknown kind. The same file name rules as Export(): the name is made a file name, an empty codec name is "json".
     */
    static CORE::CString PredictDocumentPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString& kind,
                                              const CORE::CString& documentName, const CORE::CString& codecName );

    /**
     *  Writes every document of the scene and sets CAssetRigDocument::exportedPath and the references of the documents. A
     *  document that its gucefANIMATION class does not accept is an error of the asset that names the problem, and nothing
     *  is written for it.
     *  @return false when a file cannot be written or a document is invalid
     */
    static bool Export( CAssetScene& scene, const CORE::CString& intermediateDir, const CORE::CString& assetPath, CConversionReport& report,
                        const CORE::CString& codecName = "json" );

    private:

    CAssetRigDocumentExporter( void );
    ~CAssetRigDocumentExporter();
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

#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H ? */
