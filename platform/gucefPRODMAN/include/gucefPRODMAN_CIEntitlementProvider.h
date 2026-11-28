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

#ifndef GUCEF_PRODMAN_CIENTITLEMENTPROVIDER_H
#define GUCEF_PRODMAN_CIENTITLEMENTPROVIDER_H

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
 *  Which products and add-ons this player may install (gucefPRODMAN design sections 4.1 and 8): the right to a product
 *  by account, owned by whoever sells it. The product layer asks per product and shows one of three states: OWNED
 *  (install and play), PURCHASABLE (the product shows a Buy action that is handed to the store integration) and
 *  LOCKED (the player has no right and cannot buy it here).
 *
 *  The public default is CNullEntitlementProvider: everything in the catalogue is available. A provider that knows the
 *  rights of an account (a purchase record, a store entitlement) arrives as a plugin and registers itself in the
 *  CEntitlementProviderRegistry; the public repository ships the interface only.
 *
 *  GetEntitlement() is called on the owner's thread for every product on every refresh of the model, so it has to be
 *  cheap: a provider answers from a cache and refreshes it in a task of a pool, raising its revision when the answers
 *  may have changed.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CIEntitlementProvider
{
    public:

    enum EEntitlementState
    {
        ENTITLEMENT_OWNED = 0   ,
        ENTITLEMENT_PURCHASABLE ,
        ENTITLEMENT_LOCKED
    };
    typedef enum EEntitlementState TEntitlementState;

    CIEntitlementProvider( void );

    virtual ~CIEntitlementProvider();

    /** The name the provider is registered under: an identifier, "null" for the built in one */
    virtual const CORE::CString& GetProviderId( void ) const = 0;

    /** What the player may do with the product; the answer for a product that needs no entitlement is OWNED and is not asked for */
    virtual TEntitlementState GetEntitlement( const CProductDefinition& product ) = 0;

    /**
     *  A number that changes when the answers of GetEntitlement() may have changed (a refresh of the rights finished, the
     *  player signed in or out). The model that shows the states compares it with the one it saw. The default never changes
     */
    virtual UInt64 GetRevision( void ) const;

    static const char* EntitlementStateToString( TEntitlementState state );

    private:

    CIEntitlementProvider( const CIEntitlementProvider& src );              /**< not implemented */
    CIEntitlementProvider& operator=( const CIEntitlementProvider& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIEntitlementProvider, MT::CMutex > CEntitlementProviderPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CIENTITLEMENTPROVIDER_H ? */
