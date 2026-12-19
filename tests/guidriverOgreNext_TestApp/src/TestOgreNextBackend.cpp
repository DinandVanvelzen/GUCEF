/*
 *  guidriverOgreNext_TestApp: Test application for the window backend OgreNext (guidriverOgreNext)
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CWINDOWMANAGER_H
#include "gucefGUI_CWindowManager.h"
#define GUCEF_GUI_CWINDOWMANAGER_H
#endif /* GUCEF_GUI_CWINDOWMANAGER_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTWINDOWMANAGERIMP_H
#include "guidriverOgreNext_COgreNextWindowManagerImp.h"
#define GUIDRIVEROGRENEXT_COGRENEXTWINDOWMANAGERIMP_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTWINDOWMANAGERIMP_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H
#include "guidriverOgreNext_COgreNextPlatformWindowSupport.h"
#define GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H ? */

#include "TestOgreNextBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const OgreNextPluginGroup = "guidriverOgreNextTestOgreNextBackend";
const char* const OgrePluginGroup = "guidriverOgreNextTestOgreBackend";

/*-------------------------------------------------------------------------*/

/** Loads a plugin module that sits beside the test application, by its release or its debug name */
bool
LoadBesideApplication( const char* moduleName, const char* group )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + moduleName, group, true ) )
        return true;
    return pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + moduleName + "_d", group, true );
}

/*-------------------------------------------------------------------------*/

GUI::TWindowManagerBackendPtr
GetBackend( const char* name )
{GUCEF_TRACE;

    return GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( name );
}

}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextBackendTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNextBackend" );

    bool loaded = false;
    GUCEF_TESTFW_TESTCASE( "Backend: loading the plugin registers the window backend OgreNext, unloading it removes the backend" )
        try
        {
            ASSERT_TRUE( GetBackend( "OgreNext" ).IsNULL() );
            loaded = LoadBesideApplication( "guidriverOgreNext", OgreNextPluginGroup );
            ASSERT_TRUE( loaded );

            GUI::TWindowManagerBackendPtr backend = GetBackend( "OgreNext" );
            ASSERT_FALSE( backend.IsNULL() );
            ASSERT_TRUE( GUIDRIVEROGRENEXT::COgreNextWindowManagerImp::BackendName == "OgreNext" );
            ASSERT_TRUE( GUIDRIVEROGRENEXT::COgreNextWindowManagerImp().GetClassTypeName() == backend->GetClassTypeName() );
            backend.Unlink();

            CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgreNextPluginGroup );
            loaded = false;
            ASSERT_TRUE( GetBackend( "OgreNext" ).IsNULL() );

            loaded = LoadBesideApplication( "guidriverOgreNext", OgreNextPluginGroup );
            ASSERT_TRUE( loaded );
            ASSERT_FALSE( GetBackend( "OgreNext" ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !loaded )
        return;

    GUCEF_TESTFW_TESTCASE( "Backend: GraphicsApi values are not taken, and requests for refused platform backends or render systems give no window" )
        try
        {
            GUI::TWindowManagerBackendPtr backend = GetBackend( "OgreNext" );
            ASSERT_FALSE( backend.IsNULL() );
            ASSERT_FALSE( backend->IsGraphicsApiSupported( GUI::CWindowManagerBackend::GraphicsApiGL ) );
            ASSERT_FALSE( backend->IsGraphicsApiSupported( GUI::CWindowManagerBackend::GraphicsApiNone ) );

            CORE::CValueList gl;
            gl.Set( GUI::CWindowManagerBackend::GraphicsApiParameterName, "GL" );
            ASSERT_TRUE( backend->CreateWindowContext( "OgreNextTest", 64, 48, false, gl ).IsNULL() );

            const char* refused[] = { "Wayland", "Emscripten", "DoesNotExist" };
            for ( UInt32 i=0; i<sizeof( refused ) / sizeof( refused[ 0 ] ); ++i )
            {
                CORE::CValueList params;
                params.Set( GUIDRIVEROGRENEXT::COgreNextPlatformWindowSupport::PlatformBackendParameterName, refused[ i ] );
                ASSERT_TRUE( backend->CreateWindowContext( "OgreNextTest", 64, 48, false, params ).IsNULL() );
            }

            // a render system that has no window on this platform backend
            GUI::CVideoSettings settings;
            settings.SetResolution( 64, 48, 32 );
            settings.SetRenderer( "Direct3D 11" );
            CORE::CValueList offscreen;
            offscreen.Set( GUIDRIVEROGRENEXT::COgreNextPlatformWindowSupport::PlatformBackendParameterName, "Offscreen" );
            ASSERT_TRUE( backend->CreateWindowContext( "OgreNextTest", settings, &offscreen ).IsNULL() );

            // no window of the backend exists, so none is changed
            GUI::TWindowContextPtr none;
            ASSERT_FALSE( backend->ApplyVideoSettings( none, settings ) );
            backend->DestroyWindowContext( none );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Backends of both lines: Ogre and OgreNext are two backends of the one window manager, and each can go without the other" )
        if ( !LoadBesideApplication( "guidriverOgre", OgrePluginGroup ) )
            GUCEF_TESTFW_SKIP( "the plugin guidriverOgre is not beside the test application" );
        try
        {
            GUI::TWindowManagerBackendPtr ogre = GetBackend( "Ogre" );
            GUI::TWindowManagerBackendPtr ogreNext = GetBackend( "OgreNext" );
            ASSERT_FALSE( ogre.IsNULL() );
            ASSERT_FALSE( ogreNext.IsNULL() );
            ASSERT_TRUE( ogre.GetPointerAlways() != ogreNext.GetPointerAlways() );
            ASSERT_TRUE( ogre->GetClassTypeName() != ogreNext->GetClassTypeName() );
            ogre.Unlink();
            ogreNext.Unlink();

            CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
            pluginControl.UnloadPluginGroup( OgrePluginGroup );
            ASSERT_TRUE( GetBackend( "Ogre" ).IsNULL() );
            ASSERT_FALSE( GetBackend( "OgreNext" ).IsNULL() );

            ASSERT_TRUE( LoadBesideApplication( "guidriverOgre", OgrePluginGroup ) );
            pluginControl.UnloadPluginGroup( OgreNextPluginGroup );
            loaded = false;
            ASSERT_FALSE( GetBackend( "Ogre" ).IsNULL() );
            ASSERT_TRUE( GetBackend( "OgreNext" ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // whatever a case left loaded goes, so that the next suites start clean
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( OgrePluginGroup );
    pluginControl.UnloadPluginGroup( OgreNextPluginGroup );
    pluginControl.ClearMetaDataFromGroup( OgrePluginGroup );
    pluginControl.ClearMetaDataFromGroup( OgreNextPluginGroup );
}

/*-------------------------------------------------------------------------*/
