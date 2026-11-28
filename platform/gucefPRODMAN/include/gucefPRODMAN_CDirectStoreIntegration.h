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

#ifndef GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H
#define GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CISTOREINTEGRATION_H
#include "gucefPRODMAN_CIStoreIntegration.h"
#define GUCEF_PRODMAN_CISTOREINTEGRATION_H
#endif /* GUCEF_PRODMAN_CISTOREINTEGRATION_H ? */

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
 *  The built in store integration "direct": the product is installed by the launcher from the publisher's own
 *  repository and no store owns any file of it.
 *
 *  - Detect() never claims an install as store-managed: the answer is false and the detection describes a direct
 *    install (the registry falls back to this integration when no store claims one).
 *  - GetOwnedComponents() is empty: the launcher owns everything it installs.
 *  - GetLaunchPlan() is the launch plan of the catalogue, started as a process of the launcher.
 *  - GetPurchaseAction() offers a purchase only for a product whose entitlement hint says it is purchasable and
 *    that lists the store "direct" with a page URL; the price is not known here, so the text is empty.
 *  - BeginPurchase() hands the page URL back for the caller to open with the system: the launcher has no payment
 *    flow of its own.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CDirectStoreIntegration : public CIStoreIntegration
{
    public:

    CDirectStoreIntegration( void );

    virtual ~CDirectStoreIntegration();

    virtual const CORE::CString& GetStoreId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Detect( const CProductDefinition& product, const CStoreInstallContext& install, CStoreDetection& result ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetOwnedComponents( const CProductDefinition& product, CORE::CString::StringVector& components ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetLaunchPlan( const CProductDefinition& product, const CStoreInstallContext& install, const CStoreDetection& detection, CStoreLaunchPlan& plan ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetStoreInfo( CStoreInfo& info ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetPurchaseAction( const CProductDefinition& product, CStorePurchaseAction& action ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BeginPurchase( const CProductDefinition& product, CORE::CString& openUri, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H ? */
