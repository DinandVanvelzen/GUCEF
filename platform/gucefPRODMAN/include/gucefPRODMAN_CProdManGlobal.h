/*
 *  gucefPRODMAN: Product management module
 *  Copyright (C) 2002 - 2012.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

#ifndef GUCEF_PRODMAN_CPRODMANGLOBAL_H
#define GUCEF_PRODMAN_CPRODMANGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODMAN_MACROS_H
#endif /* GUCEF_PRODMAN_MACROS_H ? */

#ifndef GUCEF_PRODMAN_CIREPOSITORYSELECTOR_H
#include "gucefPRODMAN_CIRepositorySelector.h"
#define GUCEF_PRODMAN_CIREPOSITORYSELECTOR_H
#endif /* GUCEF_PRODMAN_CIREPOSITORYSELECTOR_H ? */

#ifndef GUCEF_PRODMAN_CIUPDATETELEMETRYSINK_H
#include "gucefPRODMAN_CIUpdateTelemetrySink.h"
#define GUCEF_PRODMAN_CIUPDATETELEMETRYSINK_H
#endif /* GUCEF_PRODMAN_CIUPDATETELEMETRYSINK_H ? */

#ifndef GUCEF_PRODMAN_CIPRODUCTCATALOGUEPROVIDER_H
#include "gucefPRODMAN_CIProductCatalogueProvider.h"
#define GUCEF_PRODMAN_CIPRODUCTCATALOGUEPROVIDER_H
#endif /* GUCEF_PRODMAN_CIPRODUCTCATALOGUEPROVIDER_H ? */

#ifndef GUCEF_PRODMAN_CINEWSTARGETINGPROVIDER_H
#include "gucefPRODMAN_CINewsTargetingProvider.h"
#define GUCEF_PRODMAN_CINEWSTARGETINGPROVIDER_H
#endif /* GUCEF_PRODMAN_CINEWSTARGETINGPROVIDER_H ? */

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

class CProductManager;
class CProductInfoListProviderRegistry;
class CStoreIntegrationRegistry;
class CEntitlementProviderRegistry;
class CContentFeedRegistry;

/*-------------------------------------------------------------------------*/

/**
 *  Singular singleton providing access to all global ProdMan systems (the module global): the product manager and the
 *  registries of the extension points of the product layer (gucefPRODMAN design section 8). A plugin, public or private,
 *  registers its providers in these registries when it loads and unregisters them when it unloads; the product manager and
 *  the applications find them here.
 *
 *  What the global registers itself, the defaults that make the layer work without any plugin:
 *  - the store integration "direct" (CDirectStoreIntegration);
 *  - the entitlement provider "null" (CNullEntitlementProvider: everything in the catalogue is available);
 *  - the content feed "pack" (CPackContentFeed: the signed pack of the art mount), not configured until the application says
 *    where the pack is, see CPackContentFeed; its news targeting is the registry below;
 *  - the repository selector "static" (CStaticRepositorySelector);
 *  - the update telemetry sink "null" (CNullUpdateTelemetrySink: nothing is reported);
 *  - the news targeting provider "null" (CNullNewsTargetingProvider);
 *  - the catalogue provider "signed" (CSignedCatalogueProvider);
 *  - the product list provider "CodecBased" of the legacy list.
 *
 *  Loading of plugins: a plugin is a module that exports GUCEFPlugin_Load() and GUCEFPlugin_Unload(); the bootstrap ini
 *  of the application lists it in a plugin group (with LoadFailAllowed="true" for the plugins of private repositories so
 *  that a public build runs without them), the plugin control loads them in the order of the ini, and in its load function
 *  a plugin gets this global (CProdManGlobal::Instance()) and registers. The application then selects among the
 *  registered providers from its settings (SetActiveProvider() of the registry) once every plugin has loaded.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProdManGlobal
{
    public:

    static CProdManGlobal* Instance( void );

    CProductManager& GetProductManager( void );

    CProductInfoListProviderRegistry& GetProductInfoListProviderRegistry( void );

    CStoreIntegrationRegistry& GetStoreIntegrationRegistry( void );

    CEntitlementProviderRegistry& GetEntitlementProviderRegistry( void );

    CContentFeedRegistry& GetContentFeedRegistry( void );

    CRepositorySelectorRegistry& GetRepositorySelectorRegistry( void );

    CUpdateTelemetrySinkRegistry& GetUpdateTelemetrySinkRegistry( void );

    CProductCatalogueProviderRegistry& GetProductCatalogueProviderRegistry( void );

    CNewsTargetingProviderRegistry& GetNewsTargetingProviderRegistry( void );

    private:
    friend class CModule;

    static void Deinstance( void );

    private:

    CProdManGlobal( void );

    ~CProdManGlobal();

    void Initialize( void );

    private:

    CProductManager* m_productManager;
    CProductInfoListProviderRegistry* m_productInfoListProviderRegistry;
    CStoreIntegrationRegistry* m_storeIntegrationRegistry;
    CEntitlementProviderRegistry* m_entitlementProviderRegistry;
    CContentFeedRegistry* m_contentFeedRegistry;
    CRepositorySelectorRegistry* m_repositorySelectorRegistry;
    CUpdateTelemetrySinkRegistry* m_updateTelemetrySinkRegistry;
    CProductCatalogueProviderRegistry* m_productCatalogueProviderRegistry;
    CNewsTargetingProviderRegistry* m_newsTargetingProviderRegistry;

    static CProdManGlobal* g_instance;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODMANGLOBAL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      Info & Changes                                                     //
//                                                                         //
//-------------------------------------------------------------------------//

- 16-02-2007 :
        - Dinand: Added this class

---------------------------------------------------------------------------*/
