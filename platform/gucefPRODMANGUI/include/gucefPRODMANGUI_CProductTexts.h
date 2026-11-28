/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_PRODMANGUI_CPRODUCTTEXTS_H
#define GUCEF_PRODMANGUI_CPRODUCTTEXTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_GUI_CLOCALIZEDSTRINGS_H
#include "gucefGUI_CLocalizedStrings.h"
#define GUCEF_GUI_CLOCALIZEDSTRINGS_H
#endif /* GUCEF_GUI_CLOCALIZEDSTRINGS_H ? */

#ifndef GUCEF_PRODMANGUI_MACROS_H
#include "gucefPRODMANGUI_macros.h"
#define GUCEF_PRODMANGUI_MACROS_H
#endif /* GUCEF_PRODMANGUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Every text the product forms show, in one place. The forms do not hold strings of their own: they ask this table. It
 *  is the default string source of the module: it has the English text of every id and hands that table to the
 *  localisation mechanism of gucefGUI (GUI::CLocalizedStrings of the GUI::CGuiGlobal) as the default texts of the language
 *  "en", under the keys of GetKey(). A lookup then resolves through that mechanism: the current language, then the
 *  fallback language, then the English default. A translation file of an application (GUI::CLocalizedStrings::LoadFromVfs())
 *  therefore localises every form of the module by key, whichever came first, and the forms show the new texts when the
 *  language changes.
 *
 *  Set() and SetByKey() replace a text for this instance whatever the language is (an override of the application,
 *  for example from a table it made itself); Reset() takes the overrides away. An instance is copyable and carries its
 *  overrides; without overrides it reads the shared table.
 *
 *  A text can have the places {0} and {1} that Format() fills in (a version, a size, a number of seconds). The instance
 *  of the forms lives in the module global (CPRODMANGuiGlobal::GetTexts()) and is for the thread of the GUI.
 */
class GUCEF_PRODMANGUI_PUBLIC_CPP CProductTexts
{
    public:

    /** The texts, grouped by the form that shows them */
    enum ETextId
    {
        // the labels of the actions and of the states a button can show instead of an action
        TEXT_INSTALL = 0        ,   /**< Install */
        TEXT_UPDATE             ,   /**< Update */
        TEXT_UPDATE_NOW         ,   /**< Update now */
        TEXT_PLAY               ,   /**< Play */
        TEXT_PLAYING            ,   /**< Playing: the product runs */
        TEXT_LAUNCHING          ,   /**< Launching: the product is starting */
        TEXT_PAUSE              ,   /**< Pause */
        TEXT_RESUME             ,   /**< Resume */
        TEXT_RETRY              ,   /**< Retry */
        TEXT_REPAIR             ,   /**< Repair */
        TEXT_BUY                ,   /**< Buy */
        TEXT_BUY_FOR            ,   /**< Buy for {0}: the price as the store shows it */
        TEXT_LOCKED             ,   /**< Locked */
        TEXT_QUEUED             ,   /**< Queued */
        TEXT_APPLYING           ,   /**< Applying */
        TEXT_REPAIRING          ,   /**< Repairing */
        TEXT_VERIFYING          ,   /**< Verifying */
        TEXT_DOWNLOADING        ,   /**< Downloading */
        TEXT_FAILED             ,   /**< Failed */
        TEXT_UNAVAILABLE        ,   /**< Unavailable */
        TEXT_READY              ,   /**< Ready */
        TEXT_NOT_INSTALLED      ,   /**< Not installed */
        TEXT_UPDATE_AVAILABLE   ,   /**< Update available */
        TEXT_RUNNING            ,   /**< Running */
        TEXT_FOR_SALE           ,   /**< For sale */
        TEXT_NOTHING_TO_DO      ,   /**< Ready: nothing to do */

        // why a button is disabled (its tooltip)
        TEXT_WHY_RUNNING        ,   /**< The product is running */
        TEXT_WHY_LAUNCHING      ,   /**< The product is starting */
        TEXT_WHY_APPLYING       ,   /**< The update is being applied; the product must not be running */
        TEXT_WHY_QUEUED         ,   /**< Waiting for its turn */
        TEXT_WHY_BUSY           ,   /**< The product is busy */
        TEXT_WHY_LOCKED         ,   /**< The product is not yours */
        TEXT_WHY_FAILED         ,   /**< The product failed and offers no way on from here */
        TEXT_WHY_UNAVAILABLE    ,   /**< No source can be reached */
        TEXT_WHY_NOTHING        ,   /**< Nothing can be done with this product now */
        TEXT_WHY_NO_PRODUCT     ,   /**< No product is shown */

        // the status bar
        TEXT_VERSION            ,   /**< Version {0} */
        TEXT_VERSION_CHANNEL    ,   /**< Version {0}, channel {1} */
        TEXT_CHANNEL            ,   /**< Channel {0} */
        TEXT_NEW_VERSION        ,   /**< Version {0} is available */
        TEXT_DOWNLOAD_SIZE      ,   /**< Download size {0} */
        TEXT_PROGRESS_OF        ,   /**< {0} of {1} */
        TEXT_TIME_LEFT          ,   /**< {0} left */
        TEXT_MSG_CHECKING       ,   /**< Checking for updates */
        TEXT_MSG_QUEUED         ,   /**< Waiting for its turn */
        TEXT_MSG_DOWNLOADING    ,   /**< Downloading */
        TEXT_MSG_VERIFYING      ,   /**< Verifying the files */
        TEXT_MSG_APPLYING       ,   /**< Applying the update */
        TEXT_MSG_REPAIRING      ,   /**< Repairing the installation */
        TEXT_MSG_WORKING        ,   /**< Working */
        TEXT_MSG_PAUSED         ,   /**< Paused */
        TEXT_MSG_WAITING_SOURCE ,   /**< Waiting for a source */
        TEXT_MSG_WAITING_RETRY  ,   /**< Waiting for a source, retry in {0} */
        TEXT_MSG_FAILED         ,   /**< Failed: {0} */
        TEXT_MSG_FAILED_RETRY   ,   /**< Failed: {0}. Retry in {1} */
        TEXT_MSG_FAILED_PLAIN   ,   /**< Failed */
        TEXT_MSG_UP_TO_DATE     ,   /**< Up to date */
        TEXT_MSG_NOT_INSTALLED  ,   /**< Not installed */
        TEXT_MSG_UPDATE_WAITS   ,   /**< The update is ready and is applied when the product has stopped */
        TEXT_MSG_RUNNING        ,   /**< Running */
        TEXT_MSG_LAUNCHING      ,   /**< Starting the product */
        TEXT_MSG_FOR_SALE       ,   /**< Not owned. Price: {0} */
        TEXT_MSG_LOCKED         ,   /**< Not available to you */
        TEXT_MSG_NO_PRODUCT     ,   /**< No product selected */

        // the update banner
        TEXT_BANNER_AVAILABLE   ,   /**< A new version is available */
        TEXT_BANNER_AVAILABLE_V ,   /**< Version {0} is available */
        TEXT_BANNER_DOWNLOADING ,   /**< Downloading the update */
        TEXT_BANNER_PAUSED      ,   /**< The update is paused */
        TEXT_BANNER_READY       ,   /**< The update is ready: restart to finish it */
        TEXT_BANNER_FAILED      ,   /**< The update failed: {0} */
        TEXT_BANNER_FAILED_PLAIN,   /**< The update failed */
        TEXT_LATER              ,   /**< Later */
        TEXT_WHATS_NEW          ,   /**< What's new */
        TEXT_RESTART_NOW        ,   /**< Restart now */

        // the list of products
        TEXT_LIST_EMPTY         ,   /**< No products */
        TEXT_EXPAND             ,   /**< Show the add-ons of {0} */
        TEXT_COLLAPSE           ,   /**< Hide the add-ons of {0} */

        // the queue of updates
        TEXT_QUEUE_INSTALLING   ,   /**< Install */
        TEXT_QUEUE_UPDATING     ,   /**< Update */
        TEXT_QUEUE_REPAIRING    ,   /**< Repair */
        TEXT_QUEUE_WAITING      ,   /**< waiting for a source */
        TEXT_QUEUE_CANCELLED    ,   /**< stopped by the player */
        TEXT_QUEUE_FINISHED     ,   /**< finished */

        TEXT_COUNT                  /**< the number of texts, not a text */
    };
    typedef enum ETextId TTextId;

    CProductTexts( void );

    CProductTexts( const CProductTexts& src );

    ~CProductTexts();

    CProductTexts& operator=( const CProductTexts& src );

    /**
     *  The text of the id: the override of this instance, else the text of the shared table in the current language (see
     *  GUI::CLocalizedStrings), else the English text; empty for an id outside the table.
     *  The reference is valid until the shared table or the overrides change.
     */
    const CORE::CString& Get( TTextId id ) const;

    /** Replaces the text of the id for this instance (a translation); false for an id outside the table */
    bool Set( TTextId id, const CORE::CString& text );

    /** Replaces the text with the key (see GetKey()) for this instance; false for a key that is not one */
    bool SetByKey( const CORE::CString& key, const CORE::CString& text );

    /** Takes the overrides of this instance away: the texts are those of the shared table again */
    void Reset( void );

    /**
     *  Hands the English texts to the shared table of gucefGUI as the default texts of the language "en", unless that
     *  was done. Every lookup does it when it needs to, so a caller only needs it to read the table without an instance.
     */
    static void RegisterDefaultTexts( void );

    /** The keys and the English texts as a table, for the shared table */
    static void GetDefaultTable( GUCEF::GUI::CLocalizedStrings::TTextMap& table );

    /** The text with {0} and {1} replaced by the arguments */
    CORE::CString Format( TTextId id, const CORE::CString& argument0 = CORE::CString::Empty, const CORE::CString& argument1 = CORE::CString::Empty ) const;

    /** A pattern with {0} and {1} filled in */
    static CORE::CString FormatPattern( const CORE::CString& pattern, const CORE::CString& argument0, const CORE::CString& argument1 = CORE::CString::Empty );

    /** The stable name of the id ("action.install"): what a table of translations is keyed by; empty for an id outside the table */
    static const char* GetKey( TTextId id );

    /** The English text of the id */
    static const char* GetDefaultText( TTextId id );

    private:

    CORE::CString m_overrides[ TEXT_COUNT ];
    bool m_overridden[ TEXT_COUNT ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_CPRODUCTTEXTS_H ? */
