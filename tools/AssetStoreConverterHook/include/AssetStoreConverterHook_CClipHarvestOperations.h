/*
 *  AssetStoreConverterHook: the converter pipeline as the conversion step of the primary asset store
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

#ifndef ASSETSTORECONVERTERHOOK_CCLIPHARVESTOPERATIONS_H
#define ASSETSTORECONVERTERHOOK_CCLIPHARVESTOPERATIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#include "gucefASSETSTORE_CAssetPipelineRequest.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H
#include "gucefASSETSTORE_CAssetServiceDocument.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H
#include "gucefASSETSTORE_CIAssetConversionObserver.h"
#define GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H
#endif /* GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H ? */

#ifndef ASSETSTORECONVERTERHOOK_MACROS_H
#include "AssetStoreConverterHook_macros.h"
#define ASSETSTORECONVERTERHOOK_MACROS_H
#endif /* ASSETSTORECONVERTERHOOK_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The part of the clip harvest that needs the converter: gucefASSETSTORE does not link
 *  gucefANIMATION, so the service gives the packs and the paths to the hook as the arguments of the operations, and the hook
 *  carries them out with ASSETCONVERTER::CClipHarvester.
 *
 *  - harvest-clips (the job of the service): the arguments "packs" (packId, title, indexPath, generation, licenceId,
 *    licenceName, licenceClass, restrictions) and "templatesPath"; the result is the summary of the harvest.
 *  - harvest_decide (a write): the arguments "candidateId", "templateId", "action" (accept, reject, tag, reset), "tags",
 *    "source", "name", "mappingThreshold", and the paths "templatesPath", "decisionsPath" and "clipsFolder" that the service
 *    sets; request.apply false is a preview. The decisions of one hook are made one at a time.
 *
 *  The paths come from the service only: it overwrites what a caller sent.
 */
class ASSETSTORECONVERTERHOOK_PUBLIC_CPP CClipHarvestOperations
{
    public:

    CClipHarvestOperations( void );
    ~CClipHarvestOperations();

    static bool IsHarvestOperation( const CORE::CString& operation );

    ASSETSTORE::TAssetStoreStatus Run( const ASSETSTORE::CAssetPipelineRequest& request    ,
                                       ASSETSTORE::CIAssetConversionObserver* observer     ,
                                       ASSETSTORE::CAssetServiceDocument& result           );

    private:

    ASSETSTORE::TAssetStoreStatus Harvest( const ASSETSTORE::CAssetPipelineRequest& request    ,
                                           ASSETSTORE::CIAssetConversionObserver* observer     ,
                                           ASSETSTORE::CAssetServiceDocument& result           );

    ASSETSTORE::TAssetStoreStatus Decide( const ASSETSTORE::CAssetPipelineRequest& request    ,
                                          ASSETSTORE::CAssetServiceDocument& result           );

    CClipHarvestOperations( const CClipHarvestOperations& src );              /**< not implemented */
    CClipHarvestOperations& operator=( const CClipHarvestOperations& src );   /**< not implemented */

    MT::CMutex m_decideLock;
    MT::CMutex m_harvestLock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETSTORECONVERTERHOOK_CCLIPHARVESTOPERATIONS_H ? */
