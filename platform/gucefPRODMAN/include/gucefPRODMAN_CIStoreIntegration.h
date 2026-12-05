/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CISTOREINTEGRATION_H
#define GUCEF_PRODMAN_CISTOREINTEGRATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#include "gucefPRODMAN_CProductDefinition.h"
#define GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#endif /* GUCEF_PRODMAN_CPRODUCTDEFINITION_H ? */

#ifndef GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H
#include "gucefPRODMAN_CStoreInstallContext.h"
#define GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H
#endif /* GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H ? */

#ifndef GUCEF_PRODMAN_CSTOREDETECTION_H
#include "gucefPRODMAN_CStoreDetection.h"
#define GUCEF_PRODMAN_CSTOREDETECTION_H
#endif /* GUCEF_PRODMAN_CSTOREDETECTION_H ? */

#ifndef GUCEF_PRODMAN_CSTORELAUNCHPLAN_H
#include "gucefPRODMAN_CStoreLaunchPlan.h"
#define GUCEF_PRODMAN_CSTORELAUNCHPLAN_H
#endif /* GUCEF_PRODMAN_CSTORELAUNCHPLAN_H ? */

#ifndef GUCEF_PRODMAN_CSTOREINFO_H
#include "gucefPRODMAN_CStoreInfo.h"
#define GUCEF_PRODMAN_CSTOREINFO_H
#endif /* GUCEF_PRODMAN_CSTOREINFO_H ? */

#ifndef GUCEF_PRODMAN_CSTOREPURCHASEACTION_H
#include "gucefPRODMAN_CStorePurchaseAction.h"
#define GUCEF_PRODMAN_CSTOREPURCHASEACTION_H
#endif /* GUCEF_PRODMAN_CSTOREPURCHASEACTION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The seam between the product layer and a store (gucefPRODMAN design section 4): what the layer needs to know of
 *  the store that sold a product and may own its files, without naming any store. "direct" (CDirectStoreIntegration)
 *  is built in; a provider for a store is a plugin that implements this interface, links whatever detection code it
 *  needs and registers itself in the CStoreIntegrationRegistry when it loads. gucefPRODMAN contains no code of a store.
 *
 *  What a provider answers:
 *  - Detect(): is this install owned by this store (marker files in the install root, environment variables and
 *    arguments of the program that started the launcher), under which application id, and which components the store
 *    verifies and updates. True when the store owns the install.
 *  - GetOwnedComponents(): the components of the product the store verifies and updates, so the update path never
 *    writes them.
 *  - GetLaunchPlan(): how the product is started in the world of the store (a process, a store URI, a child process
 *    that gets the arguments of the store).
 *  - GetStoreInfo(): the store, its user and its running state, for display.
 *  - GetPurchaseAction() and BeginPurchase(): whether the product can be bought through this store, the price as text
 *    the store formats (opaque), and the hand-off of the purchase to the store.
 *
 *  Store-managed mode, enforced by the update path (CUpdateTargetBuilder) and not by the provider: components the store
 *  owns are never written, deleted or moved; the components the launcher owns are patched into a content root outside
 *  the install directory of the store; the launcher does not update itself. A provider that is wrong about
 *  GetOwnedComponents() therefore makes the launcher write less, never more.
 *
 *  Threading: every function is called on the owner's thread and has to be quick: a provider that needs I/O keeps a
 *  cache and refreshes it in a task of a pool. A secret that arrives in the arguments of a store (an exchange code) is
 *  never logged or kept longer than needed.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CIStoreIntegration
{
    public:

    CIStoreIntegration( void );

    virtual ~CIStoreIntegration();

    /** The id of the store and the name the integration is registered under: an identifier, "direct" for the built in one */
    virtual const CORE::CString& GetStoreId( void ) const = 0;

    /** Whether the store owns the install; fills the detection also when it does not (the detail says what was seen) */
    virtual bool Detect( const CProductDefinition& product, const CStoreInstallContext& install, CStoreDetection& result ) = 0;

    /** The components of the product the store verifies and updates */
    virtual void GetOwnedComponents( const CProductDefinition& product, CORE::CString::StringVector& components ) const = 0;

    /** How the product is started; false with the reason in the detail of the plan when it cannot be */
    virtual bool GetLaunchPlan( const CProductDefinition& product, const CStoreInstallContext& install, const CStoreDetection& detection, CStoreLaunchPlan& plan ) = 0;

    /** The store, for display; false when nothing is known of it */
    virtual bool GetStoreInfo( CStoreInfo& info ) = 0;

    /**
     *  Whether the product can be bought through this store. The default says no, so a provider of a store that does not
     *  sell through the launcher need not implement it
     */
    virtual bool GetPurchaseAction( const CProductDefinition& product, CStorePurchaseAction& action );

    /**
     *  Hands the purchase to the store: the provider does what its store needs (opens the store page in its client, asks
     *  the client to start the purchase) and returns true when it did. A provider that cannot do that itself may return
     *  an address in 'openUri' that the caller opens with the system (a web page); both may be used together. The
     *  default refuses with a reason
     */
    virtual bool BeginPurchase( const CProductDefinition& product, CORE::CString& openUri, CORE::CString& error );

    private:

    CIStoreIntegration( const CIStoreIntegration& src );                /**< not implemented */
    CIStoreIntegration& operator=( const CIStoreIntegration& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIStoreIntegration, MT::CMutex > CStoreIntegrationPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CISTOREINTEGRATION_H ? */
