/*
 *  pluginglueEPIC: Library that detects the Epic Games launcher, the games installed through it and how it started a game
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

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H
#include "pluginglueEPIC_CSystemEpicHostView.h"
#define GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHARGUMENTS_H
#include "pluginglueEPIC_CEpicLaunchArguments.h"
#define GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHARGUMENTS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHARGUMENTS_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERINSTALLED_H
#include "pluginglueEPIC_CEpicLauncherInstalled.h"
#define GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERINSTALLED_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERINSTALLED_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICMANIFESTSCANNER_H
#include "pluginglueEPIC_CEpicManifestScanner.h"
#define GUCEF_PLUGINGLUE_EPIC_CEPICMANIFESTSCANNER_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICMANIFESTSCANNER_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICSTOREFOLDER_H
#include "pluginglueEPIC_CEpicStoreFolder.h"
#define GUCEF_PLUGINGLUE_EPIC_CEPICSTOREFOLDER_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICSTOREFOLDER_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

#include "pluginglueEPIC_CEpicAppDetector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEpicAppDetector::CEpicAppDetector( const IEpicHostView* view )
    : m_view( view )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_view )
        m_view = &CSystemEpicHostView::Instance();
}

/*-------------------------------------------------------------------------*/

CEpicAppDetector::~CEpicAppDetector()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CEpicAppDetector::SetHostView( const IEpicHostView* view )
{GUCEF_TRACE;

    m_view = GUCEF_NULL != view ? view : &CSystemEpicHostView::Instance();
}

/*-------------------------------------------------------------------------*/

bool
CEpicAppDetector::Detect( const CORE::CString& installRoot, const CORE::CString& appName, CEpicAppStatus& status ) const
{GUCEF_TRACE;

    status.Clear();
    const bool foldCase = EPICHOST_WINDOWS == m_view->GetPlatform() || EPICHOST_MACOS == m_view->GetPlatform();

    // what the launcher said when it started this process
    CEpicLaunchArguments arguments;
    {
        CORE::CString commandLine = m_view->GetCommandLineText();
        arguments.Parse( commandLine );
        CORE::SecureWipeString( commandLine );
    }
    status.launchedByLauncher = arguments.IsLaunchedByEpic();

    CORE::CString wanted = appName;
    if ( wanted.IsNULLOrEmpty() )
        wanted = arguments.appName;

    // the files of the launcher
    CEpicInstalledApp app;
    bool known = false;
    CEpicLauncherInstalled installed;
    installed.Load( *m_view );
    if ( !wanted.IsNULLOrEmpty() )
        known = installed.FindByAppName( wanted, app );
    if ( !known && !installRoot.IsNULLOrEmpty() )
        known = installed.FindByInstallLocation( installRoot, foldCase, app );

    CEpicManifestScanner scanner( m_view );
    CEpicInstalledApp item;
    bool hasItem = false;
    if ( known )
        hasItem = scanner.FindByAppName( app.appName, item );
    else
    {
        if ( !wanted.IsNULLOrEmpty() )
            hasItem = scanner.FindByAppName( wanted, item );
        if ( !hasItem && !installRoot.IsNULLOrEmpty() )
            hasItem = scanner.FindByInstallLocation( installRoot, item );
        if ( hasItem )
        {
            app = item;
            known = true;
        }
    }

    // the folder of the install
    CORE::CString root = installRoot;
    if ( root.IsNULLOrEmpty() && known )
        root = app.installLocation;
    CEpicStoreFolder store;
    store.Examine( *m_view, root );
    if ( store.present && store.hasIdentity && !wanted.IsNULLOrEmpty() && !EqualsNoCase( store.identity.appName, wanted ) )
    {
        // the folder is the install of another app
        store.Clear();
    }
    if ( !known && store.present )
    {
        if ( store.hasIdentity )
            app = store.identity;
        app.installLocation = root;
        known = true;
    }

    if ( known )
    {
        status.appId = app.appName;
        status.namespaceId = app.namespaceId;
        status.itemId = app.itemId;
        status.version = app.version;
        status.name = hasItem ? item.displayName : app.displayName;
        status.installPath = app.installLocation.IsNULLOrEmpty() ? root : app.installLocation;

        if ( !m_view->DirectoryExists( status.installPath ) )
            status.state = EPICAPPSTATE_NOT_INSTALLED;
        else
        if ( hasItem && item.incompleteInstall )
            status.state = EPICAPPSTATE_INCOMPLETE;
        else
        if ( store.present && store.hasStagedFiles )
            status.state = EPICAPPSTATE_STAGED;
        else
            status.state = EPICAPPSTATE_INSTALLED;
        status.installed = EPICAPPSTATE_INSTALLED == status.state || EPICAPPSTATE_STAGED == status.state;
    }
    else
    if ( status.launchedByLauncher )
    {
        // the launcher started this process: the app is installed where this process is, whatever the files of the launcher say
        status.appId = arguments.appName;
        status.installPath = installRoot;
        status.installed = !installRoot.IsNULLOrEmpty();
        status.state = status.installed ? EPICAPPSTATE_INSTALLED : EPICAPPSTATE_NOT_INSTALLED;
    }

    status.running = status.launchedByLauncher && !status.appId.IsNULLOrEmpty() && EqualsNoCase( arguments.appName, status.appId );
    return known || status.launchedByLauncher;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
