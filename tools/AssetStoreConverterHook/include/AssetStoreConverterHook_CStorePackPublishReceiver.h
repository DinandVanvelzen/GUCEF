/*
 *  AssetStoreConverterHook: publishes a pack project through the service of an asset store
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

#ifndef ASSETSTORECONVERTERHOOK_CSTOREPACKPUBLISHRECEIVER_H
#define ASSETSTORECONVERTERHOOK_CSTOREPACKPUBLISHRECEIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKPUBLISHRECEIVER_H
#include "AssetConverterLib_CIPackPublishReceiver.h"
#define ASSETCONVERTERLIB_CIPACKPUBLISHRECEIVER_H
#endif /* ASSETCONVERTERLIB_CIPACKPUBLISHRECEIVER_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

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
 *  Publishes to the asset store of another machine: the list of the files and their content go there as an upload of the service,
 *  which checks the digests, and the job CAssetPackProjectOperations::Receive of that service writes the files into its storage
 *  location. An upload has two files whatever the number of files of the publication: neither a message nor an upload limits it.
 *
 *  Send() waits for the network: it is called in a task, never on the thread of a user interface or of the service.
 */
class ASSETSTORECONVERTERHOOK_PUBLIC_CPP CStorePackPublishReceiver : public ASSETCONVERTER::CIPackPublishReceiver
{
    public:

    CStorePackPublishReceiver( void );

    virtual ~CStorePackPublishReceiver() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  This receiver for the service, which is not owned and outlives its use. NULL when a publication does not go through the service:
     *  there is none, its storage locations can be written here, or 'diskFolder' names the folder to publish to
     */
    ASSETCONVERTER::CIPackPublishReceiver* For( ASSETSTORE::CIAssetStoreService* service, const CORE::CString& diskFolder );

    virtual bool Send( const CORE::CDataNode& request, const ASSETCONVERTER::TPackPublishFileVector& files, ASSETCONVERTER::CIPackBuildObserver* observer, CORE::CDataNode& answer, CORE::CString& code, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** Sends the list and the content of the files as an upload; what was sent of one that fails is dropped */
    bool Upload( const CORE::CString& name, const CORE::CDataNode& list, const ASSETCONVERTER::TPackPublishFileVector& files, ASSETCONVERTER::CIPackBuildObserver* observer, CORE::CString& uploadId, CORE::CString& code, CORE::CString& reason );

    /** Begins an upload. The service ends the one before it a moment after its job, and allows one at a time */
    bool BeginUpload( const CORE::CString& name, const ASSETSTORE::CAssetFileStatPage& entries, ASSETCONVERTER::CIPackBuildObserver* observer, CORE::CString& uploadId, CORE::CString& reason );

    /** The files one after the other as one file of the upload; without an upload it is only read, for its digest */
    bool SendContent( const CORE::CString& uploadId, const CORE::CString& path, const ASSETCONVERTER::TPackPublishFileVector& files, UInt64 totalBytes, ASSETCONVERTER::CIPackBuildObserver* observer, CORE::CString& sha256, CORE::CString& reason );

    /** Sends what is in the window, or takes it into the digest when there is no upload */
    bool SendWindow( const CORE::CString& uploadId, const CORE::CString& path, CORE::CDynamicBuffer& window, UInt32& filled, UInt64& offset, UInt64 totalBytes, CORE::CSha256& digest, ASSETCONVERTER::CIPackBuildObserver* observer, CORE::CString& reason );

    CStorePackPublishReceiver( const CStorePackPublishReceiver& src );              /**< not implemented */
    CStorePackPublishReceiver& operator=( const CStorePackPublishReceiver& src );   /**< not implemented */

    ASSETSTORE::CIAssetStoreService* m_service;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETSTORECONVERTERHOOK_CSTOREPACKPUBLISHRECEIVER_H ? */
