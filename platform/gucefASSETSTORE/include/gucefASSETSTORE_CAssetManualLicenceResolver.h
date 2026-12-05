/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETMANUALLICENCERESOLVER_H
#define GUCEF_ASSETSTORE_CASSETMANUALLICENCERESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLICENCE_H
#include "gucefASSETSTORE_CAssetLicence.h"
#define GUCEF_ASSETSTORE_CASSETLICENCE_H
#endif /* GUCEF_ASSETSTORE_CASSETLICENCE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLICENCESETTINGS_H
#include "gucefASSETSTORE_CAssetLicenceSettings.h"
#define GUCEF_ASSETSTORE_CASSETLICENCESETTINGS_H
#endif /* GUCEF_ASSETSTORE_CASSETLICENCESETTINGS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCANSETTINGS_H
#include "gucefASSETSTORE_CAssetStorageScanSettings.h"
#define GUCEF_ASSETSTORE_CASSETSTORAGESCANSETTINGS_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCANSETTINGS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETVOCABULARY_H
#include "gucefASSETSTORE_CAssetVocabulary.h"
#define GUCEF_ASSETSTORE_CASSETVOCABULARY_H
#endif /* GUCEF_ASSETSTORE_CASSETVOCABULARY_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The licence of content that was placed by hand or ingested from disk. The first of these that is there states it:
 *
 *  1. a licence file at the root of the pack: the "licence" section of pack.json, else licence.json (or license.json),
 *     else a text file whose name starts with LICENSE or LICENCE (recorded with its text, its first line as the name);
 *  2. the entry of the vendor folder of the pack in the setting "scan.vendorLicences";
 *  3. the setting "licence.manualDefaultClass".
 *
 *  The licence rules of the vocabulary classify a file that names no class and add the restrictions. A file that cannot
 *  be classified is recorded as "unknown" with its text: it states something else than the default.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetManualLicenceResolver
{
    public:

    static const CORE::CString OriginPackJson;          /**< "pack.json" */
    static const CORE::CString OriginLicenceJson;       /**< "licence.json" */
    static const CORE::CString OriginTextFile;          /**< "licence text" */
    static const CORE::CString OriginVendorSetting;     /**< "vendor setting" */
    static const CORE::CString OriginDefault;           /**< "default" */
    static const UInt32 MaxTextBytes = 65536;           /**< of the text of a licence file that is recorded */

    /** Whether a file at the root of a pack can state its licence, by its name */
    static bool IsLicenceFileName( const CORE::CString& name );

    /**
     *  The licence of the pack whose files are in the VFS folder 'contentFolder' and whose vendor folder is
     *  'vendorFolder'; 'origin' says which of the above stated it (one of the origins)
     */
    static void Resolve( const CORE::CString& contentFolder, const CORE::CString& vendorFolder, const CAssetVocabulary& vocabulary,
                         const CAssetLicenceSettings& licenceSettings, const CAssetStorageScanSettings& scanSettings,
                         CAssetLicence& licence, CORE::CString& origin );

    /** A text that changes when a licence file at the root of the pack changes: names, sizes and modification times */
    static CORE::CString MakeFileBasis( const CORE::CString& contentFolder );

    /** A text that changes when the settings that apply to a pack of the vendor folder change */
    static CORE::CString MakeSettingsBasis( const CORE::CString& vendorFolder, const CAssetLicenceSettings& licenceSettings, const CAssetStorageScanSettings& scanSettings );

    private:

    CAssetManualLicenceResolver( void );      /**< not implemented: static members only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETMANUALLICENCERESOLVER_H ? */
