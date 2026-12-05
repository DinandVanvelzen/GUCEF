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

#ifndef GUCEF_PRODMAN_CIPRODUCTCATALOGUEPROVIDER_H
#define GUCEF_PRODMAN_CIPRODUCTCATALOGUEPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#include "gucefPRODMAN_CTProviderRegistry.h"
#define GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#endif /* GUCEF_PRODMAN_CTPROVIDERREGISTRY_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#include "gucefPRODMAN_CProductCatalogue.h"
#define GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#endif /* GUCEF_PRODMAN_CPRODUCTCATALOGUE_H ? */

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
 *  Where the catalogue comes from (the product service): a provider fetches the signed
 *  catalogue and hands it over as a CProductCatalogue that passed the verification of the trusted keys. The public default is
 *  CSignedCatalogueProvider, which reads the signed catalogue.json of a VFS path or a URI; a plugin of the owner of the cloud
 *  infrastructure may get it from a product service instead and registers itself in the CProductCatalogueProviderRegistry.
 *
 *  A provider has to verify what it returns: through CProductCatalogue::LoadFromBytes(), LoadFromVfs() or LoadFromUri(), which
 *  check the signature, the expiry and the rules of the document. The product manager additionally refuses a catalogue whose
 *  sequence is lower than the highest one accepted before, so a provider cannot roll the catalogue back.
 *
 *  RetrieveCatalogue() blocks for the time the transport takes: the manager calls it from a task of a pool.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CIProductCatalogueProvider
{
    public:

    CIProductCatalogueProvider( void );

    virtual ~CIProductCatalogueProvider();

    /** The name the provider is registered under: an identifier, "signed" for the built in one */
    virtual const CORE::CString& GetProviderId( void ) const = 0;

    /**
     *  @param location     what the provider understands: a VFS path or URI for the default one, a service address for another
     *  @param keys         the keys the signature has to verify with
     *  @param atUtc        the time the document is judged at, milliseconds since 1970 UTC
     *  @param catalogue    receives the catalogue, only meaningful for LOAD_OK
     *  @param detail       receives what a refusal is about
     */
    virtual CProductDocumentLoader::TLoadStatus RetrieveCatalogue( const CORE::CString& location, const PATCHER::CTrustedKeySet& keys, UInt64 atUtc, CProductCatalogue& catalogue, CORE::CString& detail ) = 0;

    private:

    CIProductCatalogueProvider( const CIProductCatalogueProvider& src );                /**< not implemented */
    CIProductCatalogueProvider& operator=( const CIProductCatalogueProvider& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIProductCatalogueProvider, MT::CMutex > CProductCatalogueProviderPtr;

/** The providers by id and the one in use (default "signed"), see CTProviderRegistry */
typedef CTProviderRegistry< CIProductCatalogueProvider > CProductCatalogueProviderRegistry;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CIPRODUCTCATALOGUEPROVIDER_H ? */
