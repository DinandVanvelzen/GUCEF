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

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTOREPROVIDER_H
#include "gucefASSETSTORE_CIAssetStoreProvider.h"
#define GUCEF_ASSETSTORE_CIASSETSTOREPROVIDER_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTOREPROVIDER_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF { namespace CORE { class CDataNode; } }
namespace GUCEF { namespace AUTH { class ICredentialStore; } }

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAssetTargetTable;
class CAssetAdjustmentKindTable;
class CModule;
class CAssetStoreRegistry;
class CAssetContentAnalyzerRegistry;

/**
 *  The global systems of gucefASSETSTORE, created on first use after the globals of the modules it depends on and
 *  destroyed when the module unloads. It owns, made in this order: the factory of the store providers (store plugins
 *  register their concrete factories in it), the registry of the stores, the registry of the content analysers with the
 *  built in texture analyser (analyser plugins add theirs), and the factories of the task types of the module, which it
 *  registers with the task manager. The module is listed for plugin link-back, so store and analyser plugins find it.
 *
 *  It also owns the factory of the implementations of the asset store service (CIAssetStoreService) by implementation
 *  id, with the in-process implementation registered as "local" (CLocalAssetStoreService). An implementation that
 *  reaches the store of a server registers its concrete factory under its own id ("remote") when it is built and
 *  loaded, and unregisters it before it goes; an application chooses the implementation by id from its settings
 *  (CreateService()).
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetStoreGlobal
{
    public:

    static CAssetStoreGlobal* Instance( void );

    /** The concrete factories of the store providers by provider id */
    CAssetStoreProviderFactory& GetProviderFactory( void );

    /** The stores the application works with */
    CAssetStoreRegistry& GetRegistry( void );

    /** The content analysers of the ingest pipeline */
    CAssetContentAnalyzerRegistry& GetContentAnalyzerRegistry( void );

    /** The concrete factories of the implementations of the asset store service by implementation id ("local", "remote") */
    CAssetStoreServiceFactory& GetServiceFactory( void );

    /**
     *  Makes the implementation of the asset store service that config.implementationId names (the local one for an empty id);
     *  null with the reason in 'error' when no implementation of that id is registered in this build
     */
    TAssetStoreServicePtr CreateService( const CAssetStoreServiceConfig& config, CORE::CString& error );

    /**
     *  The credential stores of the web session sign ins (CWebSessionAssetStoreProvider::ConfigureWebSignIn() uses them
     *  when it is given none), set by the application before the store plugins make their providers: the session store
     *  (a key file store, so a session is used again without the keyring code) and the store of saved credentials (the
     *  keyring code store). Not owned, they must outlive the providers; GUCEF_NULL for none
     */
    void SetWebSignInStores( AUTH::ICredentialStore* sessionStore, AUTH::ICredentialStore* credentialStore );
    AUTH::ICredentialStore* GetWebSessionStore( void ) const;
    AUTH::ICredentialStore* GetWebCredentialStore( void ) const;

    /**
     *  The kinds of the adjustment files of asset revisions and the targets the store cooks for, with their built-in rows;
     *  they do not change while the module is loaded (CPackStorageLayout reads them on every call)
     */
    const CAssetAdjustmentKindTable& GetAdjustmentKindTable( void ) const;
    const CAssetTargetTable& GetTargetTable( void ) const;

    /**
     *  The tables as the built-in rows with the rows of a configuration applied: the array "kinds" adds to or narrows the
     *  adjustment kinds, the array "targets" the targets. All or nothing: false with the problem leaves the tables as they
     *  were. Called by a service as it opens, before any job reads the tables
     */
    bool ApplyRevisionConfiguration( const CORE::CDataNode& configuration, CORE::CString& problem );

    private:

    friend class CModule;

    static void Deinstance( void );

    void Initialize( void );

    CAssetStoreGlobal( void );
    ~CAssetStoreGlobal();
    CAssetStoreGlobal( const CAssetStoreGlobal& src );              /**< not implemented */
    CAssetStoreGlobal& operator=( const CAssetStoreGlobal& src );   /**< not implemented */

    private:

    CAssetStoreProviderFactory* m_providerFactory;
    CAssetStoreRegistry* m_registry;
    CAssetContentAnalyzerRegistry* m_analyzerRegistry;
    CORE::CTaskManager::TTaskConsumerFactory* m_providerOperationFactory;
    CORE::CTaskManager::TTaskConsumerFactory* m_downloadTaskFactory;
    CORE::CTaskManager::TTaskConsumerFactory* m_primaryStoreOperationFactory;
    CORE::CTaskManager::TTaskConsumerFactory* m_analysisTaskFactory;
    CORE::CTaskManager::TTaskConsumerFactory* m_serviceOperationFactory;
    CORE::CTaskManager::TTaskConsumerFactory* m_remoteFileTransferFactory;
    CORE::CTaskManager::TTaskConsumerFactory* m_syncScheduleTaskFactory;
    CORE::CTaskManager::TTaskDataFactory* m_syncScheduleTaskDataFactory;
    CORE::CTaskManager::TTaskConsumerFactory* m_scanScheduleTaskFactory;
    CORE::CTaskManager::TTaskDataFactory* m_scanScheduleTaskDataFactory;
    CAssetStoreServiceFactory* m_serviceFactory;
    CAssetStoreServiceFactory::TFactory* m_localServiceFactory;
    CAssetStoreServiceFactory::TFactory* m_remoteServiceFactory;
    AUTH::ICredentialStore* m_webSessionStore;
    AUTH::ICredentialStore* m_webCredentialStore;
    mutable MT::CMutex m_webStoreLock;
    CAssetAdjustmentKindTable* m_adjustmentKinds;
    CAssetTargetTable* m_targets;

    static MT::CMutex g_dataLock;
    static CAssetStoreGlobal* g_instance;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */
