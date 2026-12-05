/*
 *  AssetConverterLib: the built-in post-processor that applies the rig edit document of an asset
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

#ifndef ASSETCONVERTERLIB_CRIGEDITPOSTPROCESSOR_H
#define ASSETCONVERTERLIB_CRIGEDITPOSTPROCESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#include "AssetConverterLib_CIAssetPostProcessor.h"
#define ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H ? */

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
 *  "RigEdit": applies the rig edit document of the asset (CRigEditDocument, <intermediate>/<asset path without its
 *  extension>.rigedit.json) with CRigEditApplier. The pipeline runs it first among the post-processors, right after the
 *  normalisation, because the coordinates of the document are those of the normalised scene.
 *
 *  It is active only for an asset that has a document (IsActiveFor()), so it is part of the cache key of those assets
 *  alone. The document becomes a dependency of the import: its SHA-256 is in the cache key, and a change of the
 *  document converts exactly this asset again. A document that cannot be read is reported as skipped and the asset is
 *  converted without rig edits; each operation that is skipped or degraded is in the report (and so in the "lossySteps"
 *  of the sidecar). The roles of bones and the outcomes of the operations go to CAssetScene::rig, which the sidecar
 *  carries as "rig": { "roles": { bone: role }, "edits": { "document", "sha256", "version", "applied", "skipped",
 *  "degraded", "operations": [ { "id", "op", "outcome", "message" } ] } }.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CRigEditPostProcessor : public CIAssetPostProcessor
{
    public:

    static const CORE::CString TypeName;    /**< "RigEdit" */
    static const CORE::CString IndexTag;    /**< "rig/edited": the tag of the pack index record of an asset with a rig edit document */

    CRigEditPostProcessor( void );

    virtual ~CRigEditPostProcessor() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the asset has a rig edit document in the intermediate the settings name */
    virtual bool IsActiveFor( const CAssetScene& scene, const CORE::CDataNode& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Process( CAssetScene& scene, const CORE::CDataNode& settings, CConversionReport& report ) GUCEF_VIRTUAL_OVERRIDE;

    /** The VFS path of the rig edit document of an asset of the pack; empty when either is empty */
    static CORE::CString GetDocumentPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath );

    /** GetDocumentPath() of the intermediate and asset the settings of a post-processor name (SettingIntermediateDir, SettingAssetPath) */
    static CORE::CString GetDocumentPath( const CORE::CDataNode& settings );

    /** The rig edit documents below the intermediate folder, as paths relative to it, sorted */
    static void ListDocuments( const CORE::CString& intermediateDir, CORE::CString::StringVector& relativePaths );

    /**
     *  The hash of the authored inputs below the intermediate folder, the rig edit documents and the rig mapping files
     *  (their relative paths and SHA-256): what the pack index adds to its key, so a file written or removed outside a
     *  conversion makes the index stale. Empty when the folder holds none.
     */
    static CORE::CString HashDocuments( const CORE::CString& intermediateDir );

    /**
     *  The hash of the authored inputs below the intermediate folder as HashDocuments( intermediateDir ), with the files
     *  the placements name (CAuthoredInputFiles) after those, sorted. The same as HashDocuments( intermediateDir ) when
     *  the placements name no other files. Empty when the folder holds none.
     */
    static CORE::CString HashDocuments( const CORE::CString& intermediateDir, const CORE::CString::StringVector& placements );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CRIGEDITPOSTPROCESSOR_H ? */
