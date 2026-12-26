/*
 *  AssetStoreConverterHook: the asset store that a program builds packs from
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

#ifndef ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H
#define ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSTORESOURCE_H
#include "AssetConverterLib_CIPackBuildStoreSource.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSTORESOURCE_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSTORESOURCE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CSTOREPACKPUBLISHRECEIVER_H
#include "AssetStoreConverterHook_CStorePackPublishReceiver.h"
#define ASSETSTORECONVERTERHOOK_CSTOREPACKPUBLISHRECEIVER_H
#endif /* ASSETSTORECONVERTERHOOK_CSTOREPACKPUBLISHRECEIVER_H ? */

#ifndef ASSETSTORECONVERTERHOOK_MACROS_H
#include "AssetStoreConverterHook_macros.h"
#define ASSETSTORECONVERTERHOOK_MACROS_H
#endif /* ASSETSTORECONVERTERHOOK_MACROS_H ? */

namespace GUCEF { namespace CORE { class CDataNode; } }
namespace GUCEF { namespace ASSETSTORE { class CRemoteAssetShares; } }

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

class CPipelineConverterHook;

/*-------------------------------------------------------------------------*/

/**
 *  Opens the asset store a program without a store service of its own builds packs from: a local store by its folder or a
 *  remote service by its address and paired device. Used by the command line converter.
 *
 *  The settings file is a JSON file of the disk with the sections of the settings of the store programs, all optional:
 *  "AssetStoreService" (CAssetStoreServiceConfig: the database and the locations of a local store), "RemoteAssetStore"
 *  (CRemoteAssetStoreServiceSettings: the credentials of this device), "RemoteFiles" (CRemoteFilesSettings) and
 *  "ConverterHook" (CConverterHookSettings). A local store without settings is one with its catalogue in the folder
 *  "catalogue" of the store. Such a store has one writer: no other program may have the catalogue open.
 *
 *  A local service opened here converts past the licence rules of the store: a licence is information for a pack build, and
 *  the report of the conversion notes it. A remote service decides by its own settings.
 *
 *  A local service does its work on the pulses of the program: resolvers and builds that use it run as tasks.
 */
class ASSETSTORECONVERTERHOOK_PUBLIC_CPP CStorePackConnection : public ASSETCONVERTER::CIPackBuildStoreSource
{
    public:

    CStorePackConnection( void );

    virtual ~CStorePackConnection() GUCEF_VIRTUAL_OVERRIDE;

    /** 'store' as "--store" gives it: a folder or "<host>:<port>" */
    bool Open( const CORE::CString& store, const CORE::CString& settingsFile, CORE::CString& reason );

    void Close( void );

    /** NULL while nothing is open */
    ASSETSTORE::CIAssetStoreService* GetService( void ) const;

    /** The files of a remote store as they are mounted here, for CStorePackSourceResolver::SetRemoteFiles(); NULL for a local store */
    ASSETSTORE::CRemoteAssetShares* GetRemoteFiles( void ) const;

    /** The store that is open as the source of a mount; NULL while nothing is open. The connection outlives it */
    virtual ASSETCONVERTER::TIPackBuildSourceResolverPtr CreateResolver( const CORE::CString& mountName ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetPublishFolder( CORE::CString& vfsFolder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    /** The service of a remote store, which writes for this program */
    virtual ASSETCONVERTER::CIPackPublishReceiver* GetPublishReceiver( void ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The VFS folder of the storage location that pack projects are published to: 'diskFolder' when it is given, which is mounted
     *  for as long as the program runs, else the default location of a store of this process while it is online and can be written.
     *  The files of a store of another machine can be read only: its service publishes (CStorePackPublishReceiver). 'service' may be NULL
     */
    static bool FindPublishFolder( ASSETSTORE::CIAssetStoreService* service, const CORE::CString& diskFolder, CORE::CString& vfsFolder, CORE::CString& reason );

    /** Whether the text is "<host>:<port>" and not a folder */
    static bool IsRemoteAddress( const CORE::CString& store );

    private:

    bool OpenLocal( const CORE::CString& folder, const CORE::CDataNode& settings, CORE::CString& reason );

    bool OpenRemote( const CORE::CString& address, const CORE::CDataNode& settings, CORE::CString& reason );

    CStorePackConnection( const CStorePackConnection& src );              /**< not implemented */
    CStorePackConnection& operator=( const CStorePackConnection& src );   /**< not implemented */

    ASSETSTORE::TAssetStoreServicePtr m_service;
    CPipelineConverterHook* m_hook;                /**< converts for a local store; outlives the service */
    ASSETSTORE::CRemoteAssetShares* m_remoteFiles;
    CStorePackPublishReceiver m_publishReceiver;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H ? */
