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

#ifndef GUCEF_PRODMAN_CSTOREINTEGRATIONREGISTRY_H
#define GUCEF_PRODMAN_CSTOREINTEGRATIONREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#include "gucefPRODMAN_CTProviderRegistry.h"
#define GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#endif /* GUCEF_PRODMAN_CTPROVIDERREGISTRY_H ? */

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
 *  The store integrations by store id. "direct" (CDirectStoreIntegration) is registered by CProdManGlobal; the provider
 *  of a store registers itself when its plugin loads and unregisters when it unloads.
 *
 *  DetectOwner() answers which integration owns an install. Only the integrations of stores that sell the product
 *  (the catalogue lists the store for the product) are asked, in the order they were registered; the catalogue is the
 *  authority on where a product is sold. The first that claims the install is its owner. When more than one claims it
 *  the install is ambiguous: the first claimant is the owner and the components every claimant owns are protected, so
 *  nothing a store owns is ever written. When none claims it the install is a direct one.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CStoreIntegrationRegistry : public CTProviderRegistry< CIStoreIntegration >
{
    public:

    static const CORE::CString DirectStoreId;       /**< "direct" */

    CStoreIntegrationRegistry( void );

    virtual ~CStoreIntegrationRegistry();

    /**
     *  @param result       receives the detection of the owner; for a direct install managed is false
     *  @param owner        receives the integration that owns the install, may be GUCEF_NULL
     *  @param claimants    receives the number of integrations that claimed the install, may be GUCEF_NULL
     *  @return whether a store (an integration other than direct) owns the install
     */
    bool DetectOwner( const CProductDefinition& product, const CStoreInstallContext& install, CStoreDetection& result, CStoreIntegrationPtr* owner = GUCEF_NULL, UInt32* claimants = GUCEF_NULL ) const;

    /** The integration with the id, the direct one for an id that is not registered; GUCEF_NULL pointer when not even direct is registered */
    CStoreIntegrationPtr GetOrDirect( const CORE::CString& storeId ) const;

    private:

    CStoreIntegrationRegistry( const CStoreIntegrationRegistry& src );                  /**< not implemented */
    CStoreIntegrationRegistry& operator=( const CStoreIntegrationRegistry& src );       /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CSTOREINTEGRATIONREGISTRY_H ? */
