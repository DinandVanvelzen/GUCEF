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

#ifndef LAUNCHER_CLAUNCHERTEXTS_H
#define LAUNCHER_CLAUNCHERTEXTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Every text of the launcher shell in one place, with the English text as the default. The default table is handed to
 *  the localisation of gucefGUI (GUI::CLocalizedStrings, the language "en") under the keys of the table, so a
 *  translation file in the language folder of the settings (the files of GUI::CLocalizedStrings::LoadFolderFromVfs())
 *  replaces any text by its key and the language can be switched while the launcher runs. The texts of the product forms
 *  are those of PRODMANGUI::CProductTexts, which hands its table over the same way.
 *
 *  A text can have the places {0} and {1}. For the thread of the GUI.
 */
class CLauncherTexts
{
    public:

    enum ETextId
    {
        TEXT_TITLE = 0   /**< Launcher */,
        TEXT_LOADING   /**< Loading the products... */,
        TEXT_NO_PRODUCTS   /**< No products are available yet. */,
        TEXT_OFFLINE   /**< Offline: the last known state is shown. The launcher keeps trying. */,
        TEXT_CATALOGUE_FAILED   /**< The product list could not be loaded: {0} */,
        TEXT_CONNECTION_ONLINE   /**< Online */,
        TEXT_CONNECTION_CONNECTING   /**< Connecting */,
        TEXT_CONNECTION_OFFLINE   /**< Offline */,
        TEXT_CONTENT_SOURCE   /**< Artwork: {0} */,
        TEXT_SOURCE_PLAIN   /**< built in */,
        TEXT_SOURCE_BUNDLED   /**< shipped with the launcher */,
        TEXT_SOURCE_VERIFIED   /**< up to date */,
        TEXT_SOURCE_REMOTE   /**< from the service */,
        TEXT_STORE_BADGE   /**< Managed by {0} */,
        TEXT_STORE_NOTE   /**< The store keeps the files of this product up to date. The launcher only patches its own content. */,
        TEXT_DOWNLOADS   /**< Downloads */,
        TEXT_SETTINGS   /**< Settings */,
        TEXT_ACCOUNT   /**< Account */,
        TEXT_OPTIONS   /**< Options */,
        TEXT_VERIFY_REPAIR   /**< Verify and repair */,
        TEXT_SHOW_FOLDER   /**< Show folder */,
        TEXT_UNINSTALL   /**< Uninstall */,
        TEXT_UNINSTALL_ASK   /**< Remove {0} from this computer? The files of the installation are deleted. */,
        TEXT_UNINSTALL_REFUSED   /**< {0} cannot be uninstalled now: {1} */,
        TEXT_UNINSTALL_STORE   /**< The store installed this product, uninstall it there. */,
        TEXT_NEWS   /**< News */,
        TEXT_NO_NEWS   /**< No news right now. */,
        TEXT_NEWS_SELECT   /**< Show */,
        TEXT_NEWS_INSTALL   /**< Install */,
        TEXT_NEWS_OPEN_URL   /**< Open */,
        TEXT_NEWS_STORE_PAGE   /**< Store page */,
        TEXT_NEWS_RELEASE_NOTES   /**< Release notes */,
        TEXT_NEWS_REFUSED   /**< This news item cannot do that: {0} */,
        TEXT_SELFUPDATE_AVAILABLE   /**< A new version of the launcher is available: {0} */,
        TEXT_SELFUPDATE_PREPARING   /**< Downloading the new version of the launcher */,
        TEXT_SELFUPDATE_STAGED   /**< The new version {0} of the launcher is ready */,
        TEXT_SELFUPDATE_HANDED_OVER   /**< Updating the launcher, it restarts by itself */,
        TEXT_SELFUPDATE_FAILED   /**< The launcher could not update itself: {0} */,
        TEXT_SELFUPDATE_STORE   /**< The launcher is updated by {0} */,
        TEXT_UPDATE_LAUNCHER   /**< Restart and update */,
        TEXT_LATER   /**< Later */,
        TEXT_QUIT_ASK   /**< Downloads are running. Pause them and quit? They continue the next time the launcher starts. */,
        TEXT_QUIT_PAUSE   /**< Pause and quit */,
        TEXT_QUIT_STAY   /**< Stay */,
        TEXT_WELCOME   /**< Welcome to the launcher: choose the language and where products are installed. */,
        TEXT_PAGE_LAUNCHER   /**< Launcher */,
        TEXT_PAGE_LANGUAGE   /**< Language */,
        TEXT_PAGE_CLOSE_AFTER_LAUNCH   /**< Close the launcher after a product started */,
        TEXT_PAGE_REDUCED_MOTION   /**< Reduced motion (no rotating news, no animated art) */,
        TEXT_PAGE_REDUCED_DATA   /**< Save data (small images only) */,
        TEXT_PAGE_TEXT_SIZE   /**< Text size (percent) */,
        TEXT_PAGE_NEWS_SECONDS   /**< News rotation in seconds (0 is off) */,
        TEXT_PAGE_UPDATE_POLICY   /**< Updates of new installs */,
        TEXT_PAGE_RESTART_NOTE   /**< The language and the text size apply at once, the other changes with the next product you select. */,
        TEXT_SELECT_PRODUCT   /**< Select a product */,
        TEXT_STATUS_PRODUCTS   /**< {0} products */,
        TEXT_LAUNCH_FAILED   /**< {0} could not be started. */,
        TEXT_OPEN_STORE_PAGE_FAILED   /**< The page could not be opened. */,
        TEXT_COUNT      /**< the number of texts, not a text */
    };
    typedef enum ETextId TTextId;

    /** Hands the default (English) table to the localisation of gucefGUI; again when that table was made anew */
    static void RegisterDefaultTexts( void );

    /** The text in the current language, else the fallback language, else the English default */
    static CORE::CString Get( TTextId id );

    /** The text with {0} and {1} filled in */
    static CORE::CString Format( TTextId id, const CORE::CString& argument0 = CORE::CString::Empty, const CORE::CString& argument1 = CORE::CString::Empty );

    /** The stable key of a text ("launcher.loading"): what a translation file is keyed by; empty outside the table */
    static const char* GetKey( TTextId id );

    /** The English text of a text */
    static const char* GetDefaultText( TTextId id );

    private:

    CLauncherTexts( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CLAUNCHERTEXTS_H ? */
