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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_DRNUTILS_CDRNUTILSGLOBAL_H
#include "gucefDRNUTILS_CDrnUtilsGlobal.h"
#define GUCEF_DRNUTILS_CDRNUTILSGLOBAL_H
#endif /* GUCEF_DRNUTILS_CDRNUTILSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTMANAGER_H
#include "gucefPRODMAN_CProductManager.h"
#define GUCEF_PRODMAN_CPRODUCTMANAGER_H
#endif /* GUCEF_PRODMAN_CPRODUCTMANAGER_H ? */

#ifndef GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H
#include "gucefPRODMAN_CDirectStoreIntegration.h"
#define GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H
#endif /* GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H ? */

#ifndef GUCEF_PRODMAN_CNULLENTITLEMENTPROVIDER_H
#include "gucefPRODMAN_CNullEntitlementProvider.h"
#define GUCEF_PRODMAN_CNULLENTITLEMENTPROVIDER_H
#endif /* GUCEF_PRODMAN_CNULLENTITLEMENTPROVIDER_H ? */

#ifndef GUCEF_PRODMAN_CPACKCONTENTFEED_H
#include "gucefPRODMAN_CPackContentFeed.h"
#define GUCEF_PRODMAN_CPACKCONTENTFEED_H
#endif /* GUCEF_PRODMAN_CPACKCONTENTFEED_H ? */

#ifndef GUCEF_PRODMAN_CSTATICREPOSITORYSELECTOR_H
#include "gucefPRODMAN_CStaticRepositorySelector.h"
#define GUCEF_PRODMAN_CSTATICREPOSITORYSELECTOR_H
#endif /* GUCEF_PRODMAN_CSTATICREPOSITORYSELECTOR_H ? */

#ifndef GUCEF_PRODMAN_CNULLUPDATETELEMETRYSINK_H
#include "gucefPRODMAN_CNullUpdateTelemetrySink.h"
#define GUCEF_PRODMAN_CNULLUPDATETELEMETRYSINK_H
#endif /* GUCEF_PRODMAN_CNULLUPDATETELEMETRYSINK_H ? */

#ifndef GUCEF_PRODMAN_CNULLNEWSTARGETINGPROVIDER_H
#include "gucefPRODMAN_CNullNewsTargetingProvider.h"
#define GUCEF_PRODMAN_CNULLNEWSTARGETINGPROVIDER_H
#endif /* GUCEF_PRODMAN_CNULLNEWSTARGETINGPROVIDER_H ? */

#ifndef GUCEF_PRODMAN_CSIGNEDCATALOGUEPROVIDER_H
#include "gucefPRODMAN_CSignedCatalogueProvider.h"
#define GUCEF_PRODMAN_CSIGNEDCATALOGUEPROVIDER_H
#endif /* GUCEF_PRODMAN_CSIGNEDCATALOGUEPROVIDER_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTINFOLISTPROVIDERREGISTRY_H
#include "gucefPRODMAN_CProductInfoListProviderRegistry.h"
#define GUCEF_PRODMAN_CPRODUCTINFOLISTPROVIDERREGISTRY_H
#endif /* GUCEF_PRODMAN_CPRODUCTINFOLISTPROVIDERREGISTRY_H ? */

#ifndef GUCEF_PRODMAN_CCODECBASEDPRODUCTINFOLISTPROVIDER_H
#include "gucefPRODMAN_CCodecBasedProductInfoListProvider.h"
#define GUCEF_PRODMAN_CCODECBASEDPRODUCTINFOLISTPROVIDER_H
#endif /* GUCEF_PRODMAN_CCODECBASEDPRODUCTINFOLISTPROVIDER_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#include "gucefPRODMAN_CProdManGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

CProdManGlobal* CProdManGlobal::g_instance = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CProdManGlobal*
CProdManGlobal::Instance()
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
    {
        g_instance = new CProdManGlobal();
        g_instance->Initialize();
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
CProdManGlobal::Deinstance( void )
{GUCEF_TRACE;

    delete g_instance;
    g_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CProdManGlobal::Initialize( void )
{GUCEF_TRACE;

    // Ensure the systems we depend on are initialzed first
    CORE::CCoreGlobal::Instance();
    COMCORE::CComCoreGlobal::Instance();
    DRNUTILS::CDrnUtilsGlobal::Instance();     // the remote service kit of the fleet hub link

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Initializing gucefPRODMAN Global systems" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    m_productInfoListProviderRegistry = new CProductInfoListProviderRegistry();
    m_storeIntegrationRegistry = new CStoreIntegrationRegistry();
    m_entitlementProviderRegistry = new CEntitlementProviderRegistry();
    m_contentFeedRegistry = new CContentFeedRegistry();
    m_repositorySelectorRegistry = new CRepositorySelectorRegistry( "static" );
    m_updateTelemetrySinkRegistry = new CUpdateTelemetrySinkRegistry( "null" );
    m_productCatalogueProviderRegistry = new CProductCatalogueProviderRegistry( "signed" );
    m_newsTargetingProviderRegistry = new CNewsTargetingProviderRegistry( "null" );
    m_productManager = new CProductManager( vfs );

    CProductManager::RegisterEvents();
    CProductInfoListProvider::RegisterEvents();

    m_productInfoListProviderRegistry->RegisterProvider( "CodecBased", CProductInfoListProviderPtr( new CCodecBasedProductInfoListProvider() ) );

    // the providers that make the layer work with no plugin loaded
    m_storeIntegrationRegistry->RegisterProvider( CStoreIntegrationRegistry::DirectStoreId, CStoreIntegrationPtr( new CDirectStoreIntegration() ) );
    m_entitlementProviderRegistry->RegisterProvider( CEntitlementProviderRegistry::NullProviderId, CEntitlementProviderPtr( new CNullEntitlementProvider() ) );
    CPackContentFeed* packFeed = new CPackContentFeed( vfs );
    packFeed->SetNewsTargeting( m_newsTargetingProviderRegistry );
    m_contentFeedRegistry->RegisterProvider( CContentFeedRegistry::PackFeedId, CContentFeedPtr( packFeed ) );
    m_repositorySelectorRegistry->RegisterProvider( "static", CRepositorySelectorPtr( new CStaticRepositorySelector() ) );
    m_updateTelemetrySinkRegistry->RegisterProvider( "null", CUpdateTelemetrySinkPtr( new CNullUpdateTelemetrySink() ) );
    m_newsTargetingProviderRegistry->RegisterProvider( "null", CNewsTargetingProviderPtr( new CNullNewsTargetingProvider() ) );
    m_productCatalogueProviderRegistry->RegisterProvider( "signed", CProductCatalogueProviderPtr( new CSignedCatalogueProvider( vfs ) ) );

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefPRODMAN Global systems initialized" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ListModuleForLinkBack( "gucefPRODMAN" );
}

/*-------------------------------------------------------------------------*/

CProdManGlobal::CProdManGlobal( void )
    : m_productManager( GUCEF_NULL )
    , m_productInfoListProviderRegistry( GUCEF_NULL )
    , m_storeIntegrationRegistry( GUCEF_NULL )
    , m_entitlementProviderRegistry( GUCEF_NULL )
    , m_contentFeedRegistry( GUCEF_NULL )
    , m_repositorySelectorRegistry( GUCEF_NULL )
    , m_updateTelemetrySinkRegistry( GUCEF_NULL )
    , m_productCatalogueProviderRegistry( GUCEF_NULL )
    , m_newsTargetingProviderRegistry( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProdManGlobal::~CProdManGlobal()
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Shutting down gucefPRODMAN global systems" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnlistModuleForLinkBack( "gucefPRODMAN" );

    // the manager first: it reads the registries
    delete m_productManager;
    m_productManager = GUCEF_NULL;
    delete m_contentFeedRegistry;
    m_contentFeedRegistry = GUCEF_NULL;
    delete m_newsTargetingProviderRegistry;
    m_newsTargetingProviderRegistry = GUCEF_NULL;
    delete m_productCatalogueProviderRegistry;
    m_productCatalogueProviderRegistry = GUCEF_NULL;
    delete m_updateTelemetrySinkRegistry;
    m_updateTelemetrySinkRegistry = GUCEF_NULL;
    delete m_repositorySelectorRegistry;
    m_repositorySelectorRegistry = GUCEF_NULL;
    delete m_entitlementProviderRegistry;
    m_entitlementProviderRegistry = GUCEF_NULL;
    delete m_storeIntegrationRegistry;
    m_storeIntegrationRegistry = GUCEF_NULL;
    delete m_productInfoListProviderRegistry;
    m_productInfoListProviderRegistry = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CProductManager&
CProdManGlobal::GetProductManager( void )
{GUCEF_TRACE;

    return *m_productManager;
}

/*-------------------------------------------------------------------------*/

CProductInfoListProviderRegistry&
CProdManGlobal::GetProductInfoListProviderRegistry( void )
{GUCEF_TRACE;

    return *m_productInfoListProviderRegistry;
}

/*-------------------------------------------------------------------------*/

CStoreIntegrationRegistry&
CProdManGlobal::GetStoreIntegrationRegistry( void )
{GUCEF_TRACE;

    return *m_storeIntegrationRegistry;
}

/*-------------------------------------------------------------------------*/

CEntitlementProviderRegistry&
CProdManGlobal::GetEntitlementProviderRegistry( void )
{GUCEF_TRACE;

    return *m_entitlementProviderRegistry;
}

/*-------------------------------------------------------------------------*/

CContentFeedRegistry&
CProdManGlobal::GetContentFeedRegistry( void )
{GUCEF_TRACE;

    return *m_contentFeedRegistry;
}

/*-------------------------------------------------------------------------*/

CRepositorySelectorRegistry&
CProdManGlobal::GetRepositorySelectorRegistry( void )
{GUCEF_TRACE;

    return *m_repositorySelectorRegistry;
}

/*-------------------------------------------------------------------------*/

CUpdateTelemetrySinkRegistry&
CProdManGlobal::GetUpdateTelemetrySinkRegistry( void )
{GUCEF_TRACE;

    return *m_updateTelemetrySinkRegistry;
}

/*-------------------------------------------------------------------------*/

CProductCatalogueProviderRegistry&
CProdManGlobal::GetProductCatalogueProviderRegistry( void )
{GUCEF_TRACE;

    return *m_productCatalogueProviderRegistry;
}

/*-------------------------------------------------------------------------*/

CNewsTargetingProviderRegistry&
CProdManGlobal::GetNewsTargetingProviderRegistry( void )
{GUCEF_TRACE;

    return *m_newsTargetingProviderRegistry;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
