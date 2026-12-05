/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#define GUCEF_TESTFW_IMPL

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CALLBACK_H
#include "gucef_test_log_callback.h"
#define GUCEF_TEST_LOG_CALLBACK_H
#endif /* GUCEF_TEST_LOG_CALLBACK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#define GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#endif /* GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_PRODMAN_CPRODMANGLOBAL_H
#include "gucefPRODMAN_CProdManGlobal.h"
#define GUCEF_PRODMAN_CPRODMANGLOBAL_H
#endif /* GUCEF_PRODMAN_CPRODMANGLOBAL_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPRODUCTLISTRETRIEVAL_H
#include "TestProductListRetrieval.h"
#define GUCEF_PRODMAN_TESTAPP_TESTPRODUCTLISTRETRIEVAL_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTPRODUCTLISTRETRIEVAL_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTFLEETMODEL_H
#include "TestFleetModel.h"
#define GUCEF_PRODMAN_TESTAPP_TESTFLEETMODEL_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTFLEETMODEL_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTFLEETCOORDINATOR_H
#include "TestFleetCoordinator.h"
#define GUCEF_PRODMAN_TESTAPP_TESTFLEETCOORDINATOR_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTFLEETCOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTFLEETCONTRACT_H
#include "TestFleetContract.h"
#define GUCEF_PRODMAN_TESTAPP_TESTFLEETCONTRACT_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTFLEETCONTRACT_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTFLEETRPC_H
#include "TestFleetRpc.h"
#define GUCEF_PRODMAN_TESTAPP_TESTFLEETRPC_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTFLEETRPC_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGET_H
#include "TestUpdateTarget.h"
#define GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGET_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGET_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETPACKDELTAS_H
#include "TestUpdateTargetPackDeltas.h"
#define GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETPACKDELTAS_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETPACKDELTAS_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTUPDATECOORDINATOR_H
#include "TestUpdateCoordinator.h"
#define GUCEF_PRODMAN_TESTAPP_TESTUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTFLEETNODEHANDLER_H
#include "TestFleetNodeHandler.h"
#define GUCEF_PRODMAN_TESTAPP_TESTFLEETNODEHANDLER_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTFLEETNODEHANDLER_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTFLEETNODEHANDLERENDTOEND_H
#include "TestFleetNodeHandlerEndToEnd.h"
#define GUCEF_PRODMAN_TESTAPP_TESTFLEETNODEHANDLERENDTOEND_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTFLEETNODEHANDLERENDTOEND_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTEXTERNALINSTALL_H
#include "TestExternalInstall.h"
#define GUCEF_PRODMAN_TESTAPP_TESTEXTERNALINSTALL_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTEXTERNALINSTALL_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTUPDATESERVICESETTINGS_H
#include "TestUpdateServiceSettings.h"
#define GUCEF_PRODMAN_TESTAPP_TESTUPDATESERVICESETTINGS_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTUPDATESERVICESETTINGS_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTUPDATESERVICEMOUNTS_H
#include "TestUpdateServiceMounts.h"
#define GUCEF_PRODMAN_TESTAPP_TESTUPDATESERVICEMOUNTS_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTUPDATESERVICEMOUNTS_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTFLEETHUBLINK_H
#include "TestFleetHubLink.h"
#define GUCEF_PRODMAN_TESTAPP_TESTFLEETHUBLINK_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTFLEETHUBLINK_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPRODUCTLAUNCHER_H
#include "TestProductLauncher.h"
#define GUCEF_PRODMAN_TESTAPP_TESTPRODUCTLAUNCHER_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTPRODUCTLAUNCHER_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTCATALOGUE_H
#include "TestCatalogue.h"
#define GUCEF_PRODMAN_TESTAPP_TESTCATALOGUE_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTCATALOGUE_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTCATALOGUESIGNING_H
#include "TestCatalogueSigning.h"
#define GUCEF_PRODMAN_TESTAPP_TESTCATALOGUESIGNING_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTCATALOGUESIGNING_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTINSTALLEDPRODUCTS_H
#include "TestInstalledProducts.h"
#define GUCEF_PRODMAN_TESTAPP_TESTINSTALLEDPRODUCTS_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTINSTALLEDPRODUCTS_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPRODUCTSTATE_H
#include "TestProductState.h"
#define GUCEF_PRODMAN_TESTAPP_TESTPRODUCTSTATE_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTPRODUCTSTATE_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTSTOREINTEGRATION_H
#include "TestStoreIntegration.h"
#define GUCEF_PRODMAN_TESTAPP_TESTSTOREINTEGRATION_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTSTOREINTEGRATION_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTCONTENTFEED_H
#include "TestContentFeed.h"
#define GUCEF_PRODMAN_TESTAPP_TESTCONTENTFEED_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTCONTENTFEED_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTENTITLEMENT_H
#include "TestEntitlement.h"
#define GUCEF_PRODMAN_TESTAPP_TESTENTITLEMENT_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTENTITLEMENT_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPROVIDERREGISTRIES_H
#include "TestProviderRegistries.h"
#define GUCEF_PRODMAN_TESTAPP_TESTPROVIDERREGISTRIES_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTPROVIDERREGISTRIES_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTSTEAMSTOREPLUGIN_H
#include "TestSteamStorePlugin.h"
#define GUCEF_PRODMAN_TESTAPP_TESTSTEAMSTOREPLUGIN_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTSTEAMSTOREPLUGIN_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTEPICSTOREPLUGIN_H
#include "TestEpicStorePlugin.h"
#define GUCEF_PRODMAN_TESTAPP_TESTEPICSTOREPLUGIN_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTEPICSTOREPLUGIN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    using namespace GUCEF;

    try
    {
        // Initialize systems
        CORE::CCoreGlobal::Instance();
        COMCORE::CComCoreGlobal::Instance();
        PRODMAN::CProdManGlobal::Instance();

        CORE::CString logFilename = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( logFilename, "gucefPRODMAN_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );

        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF_TESTFW_INIT( "gucefPRODMAN_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        PerformProductListRetrievalTests();
        PerformFleetModelTests();
        PerformFleetCoordinatorTests();
        PerformFleetContractTests();
        PerformFleetRpcTests();
        PerformUpdateTargetTests();
        PerformUpdateTargetPackDeltaTests();
        PerformUpdateCoordinatorTests();
        PerformFleetNodeHandlerTests();
        PerformFleetNodeHandlerEndToEndTests();
        PerformUpdateServiceSettingsTests();
        PerformExternalInstallTests();
        PerformUpdateServiceMountsTests();
        PerformFleetHubLinkTests();
        PerformProductLauncherTests();
        PerformCatalogueTests();
        PerformCatalogueSigningTests();
        PerformInstalledProductsTests();
        PerformProductStateTests();
        PerformStoreIntegrationTests();
        PerformContentFeedTests();
        PerformEntitlementTests();
        PerformProviderRegistryTests();
        PerformSteamStorePluginTests();
        PerformEpicStorePluginTests();

        CORE::CLogStreamScope::FlushLogs();

        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "gucefPRODMAN_TestApp_Results.xml" );
        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );
        int exitCode = GUCEF_TESTFW_EXITCODE;

        // the factories of the plugins the tests loaded go away with them, before the global systems do
        CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "test" );
        return exitCode;
    }
    catch ( ... )
    {
        CORE::ShowErrorMessage( "Unknown exception"                                                                 ,
                                "Unhandled exception during program execution, the application will now terminate"  );
    }
    return 1;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------//
//                                                                         //
//      Info & Changes                                                     //
//                                                                         //
//-------------------------------------------------------------------------//

- 10-12-2006
        - Dinand: Added this comment section
- 2026
        - Ported to the reporting test framework, with product list retrieval tests

---------------------------------------------------------------------------*/
