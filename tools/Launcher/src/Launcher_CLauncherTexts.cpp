/*
 *  Launcher: product launcher and updater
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CLOCALIZEDSTRINGS_H
#include "gucefGUI_CLocalizedStrings.h"
#define GUCEF_GUI_CLOCALIZEDSTRINGS_H
#endif /* GUCEF_GUI_CLOCALIZEDSTRINGS_H ? */

#include "Launcher_CLauncherTexts.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct STextEntry
{
    const char* key;
    const char* text;
};

const STextEntry g_entries[] =
{
    { "launcher.title", "Launcher" },
    { "launcher.loading", "Loading the products" },
    { "launcher.noProducts", "No products are available yet." },
    { "launcher.offline", "Offline: the last known state is shown. The launcher keeps trying." },
    { "launcher.catalogueFailed", "The product list could not be loaded: {0}" },
    { "launcher.connection.online", "Online" },
    { "launcher.connection.connecting", "Connecting" },
    { "launcher.connection.offline", "Offline" },
    { "launcher.contentSource", "Artwork: {0}" },
    { "launcher.contentSource.plain", "built in" },
    { "launcher.contentSource.bundled", "shipped with the launcher" },
    { "launcher.contentSource.verified", "up to date" },
    { "launcher.contentSource.remote", "from the service" },
    { "launcher.storeBadge", "Managed by {0}" },
    { "launcher.storeNote", "The store keeps the files of this product up to date. The launcher only patches its own content." },
    { "launcher.downloads", "Downloads" },
    { "launcher.settings", "Settings" },
    { "launcher.account", "Account" },
    { "launcher.options", "Options" },
    { "launcher.verifyRepair", "Verify and repair" },
    { "launcher.showFolder", "Show folder" },
    { "launcher.uninstall", "Uninstall" },
    { "launcher.uninstallAsk", "Remove {0} from this computer? The files of the installation are deleted." },
    { "launcher.uninstallRefused", "{0} cannot be uninstalled now: {1}" },
    { "launcher.uninstallStore", "The store installed this product, uninstall it there." },
    { "launcher.news", "News" },
    { "launcher.noNews", "No news right now." },
    { "launcher.news.select", "Show" },
    { "launcher.news.install", "Install" },
    { "launcher.news.openUrl", "Open" },
    { "launcher.news.storePage", "Store page" },
    { "launcher.news.releaseNotes", "Release notes" },
    { "launcher.news.refused", "This news item cannot do that: {0}" },
    { "launcher.selfUpdate.available", "A new version of the launcher is available: {0}" },
    { "launcher.selfUpdate.preparing", "Downloading the new version of the launcher" },
    { "launcher.selfUpdate.staged", "The new version {0} of the launcher is ready" },
    { "launcher.selfUpdate.handedOver", "Updating the launcher, it restarts by itself" },
    { "launcher.selfUpdate.failed", "The launcher could not update itself: {0}" },
    { "launcher.selfUpdate.store", "The launcher is updated by {0}" },
    { "launcher.selfUpdate.apply", "Restart and update" },
    { "launcher.later", "Later" },
    { "launcher.quitAsk", "Downloads are running. Pause them and quit? They continue the next time the launcher starts." },
    { "launcher.quitPause", "Pause and quit" },
    { "launcher.quitStay", "Stay" },
    { "launcher.welcome", "Welcome to the launcher: choose the language and where products are installed." },
    { "launcher.page.title", "Launcher" },
    { "launcher.page.language", "Language" },
    { "launcher.page.closeAfterLaunch", "Close the launcher after a product started" },
    { "launcher.page.reducedMotion", "Reduced motion (no rotating news, no animated art)" },
    { "launcher.page.reducedData", "Save data (small images only)" },
    { "launcher.page.textSize", "Text size (percent)" },
    { "launcher.page.newsSeconds", "News rotation in seconds (0 is off)" },
    { "launcher.page.updatePolicy", "Updates of new installs" },
    { "launcher.page.restartNote", "The language applies at once, the other changes at the next start of the launcher." },
    { "launcher.selectProduct", "Select a product" },
    { "launcher.statusProducts", "{0} products" },
    { "launcher.launchFailed", "{0} could not be started." },
    { "launcher.openFailed", "The page could not be opened." }
};

const UInt32 g_entryCount = (UInt32) ( sizeof( g_entries ) / sizeof( g_entries[ 0 ] ) );

const char* const g_defaultLanguage = "en";

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CLauncherTexts::GetKey( TTextId id )
{GUCEF_TRACE;

    if ( (UInt32) id >= g_entryCount || (UInt32) id >= (UInt32) TEXT_COUNT )
        return "";
    return g_entries[ id ].key;
}

/*-------------------------------------------------------------------------*/

const char*
CLauncherTexts::GetDefaultText( TTextId id )
{GUCEF_TRACE;

    if ( (UInt32) id >= g_entryCount || (UInt32) id >= (UInt32) TEXT_COUNT )
        return "";
    return g_entries[ id ].text;
}

/*-------------------------------------------------------------------------*/

void
CLauncherTexts::RegisterDefaultTexts( void )
{GUCEF_TRACE;

    GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
    if ( strings.HasDefaultText( g_defaultLanguage, g_entries[ g_entryCount - 1 ].key ) )
        return;

    GUI::CLocalizedStrings::TTextMap table;
    for ( UInt32 i=0; i<g_entryCount; ++i )
        table[ g_entries[ i ].key ] = g_entries[ i ].text;
    strings.RegisterDefaults( g_defaultLanguage, table );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLauncherTexts::Get( TTextId id )
{GUCEF_TRACE;

    if ( (UInt32) id >= g_entryCount || (UInt32) id >= (UInt32) TEXT_COUNT )
        return CORE::CString::Empty;

    GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
    if ( !strings.HasText( g_entries[ id ].key ) )
        RegisterDefaultTexts();
    return strings.Get( g_entries[ id ].key );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLauncherTexts::Format( TTextId id, const CORE::CString& argument0, const CORE::CString& argument1 )
{GUCEF_TRACE;

    return GUI::CLocalizedStrings::FormatPattern( Get( id ), argument0, argument1 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
