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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#include "gucefPRODMANGUI_CProductTexts.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct STextEntry
{
    const char* key;
    const char* text;
};

/** In the order of CProductTexts::ETextId */
const STextEntry g_entries[] =
{
    { "action.install"          , "Install" },
    { "action.update"           , "Update" },
    { "action.updateNow"        , "Update now" },
    { "action.play"             , "Play" },
    { "action.playing"          , "Playing" },
    { "action.launching"        , "Launching" },
    { "action.pause"            , "Pause" },
    { "action.resume"           , "Resume" },
    { "action.retry"            , "Retry" },
    { "action.repair"           , "Repair" },
    { "action.buy"              , "Buy" },
    { "action.buyFor"           , "Buy for {0}" },
    { "action.locked"           , "Locked" },
    { "action.queued"           , "Queued" },
    { "action.applying"         , "Applying" },
    { "action.repairing"        , "Repairing" },
    { "action.verifying"        , "Verifying" },
    { "action.downloading"      , "Downloading" },
    { "action.failed"           , "Failed" },
    { "action.unavailable"      , "Unavailable" },
    { "action.ready"            , "Ready" },
    { "badge.notInstalled"      , "Not installed" },
    { "badge.updateAvailable"   , "Update available" },
    { "badge.running"           , "Running" },
    { "badge.forSale"           , "For sale" },
    { "action.nothingToDo"      , "Ready" },

    { "why.running"             , "The product is running" },
    { "why.launching"           , "The product is starting" },
    { "why.applying"            , "The update is being applied and the product must not be running" },
    { "why.queued"              , "Waiting for its turn" },
    { "why.busy"                , "The product is busy" },
    { "why.locked"              , "This product is not yours" },
    { "why.failed"              , "The product failed and offers no way on from here" },
    { "why.unavailable"         , "No source can be reached" },
    { "why.nothing"             , "Nothing can be done with this product now" },
    { "why.noProduct"           , "No product is shown" },

    { "status.version"          , "Version {0}" },
    { "status.versionChannel"   , "Version {0}, channel {1}" },
    { "status.channel"          , "Channel {0}" },
    { "status.newVersion"       , "Version {0} is available" },
    { "status.downloadSize"     , "Download size {0}" },
    { "status.progressOf"       , "{0} of {1}" },
    { "status.timeLeft"         , "{0} left" },
    { "status.msg.checking"     , "Checking for updates" },
    { "status.msg.queued"       , "Waiting for its turn" },
    { "status.msg.downloading"  , "Downloading" },
    { "status.msg.verifying"    , "Verifying the files" },
    { "status.msg.applying"     , "Applying the update" },
    { "status.msg.repairing"    , "Repairing the installation" },
    { "status.msg.working"      , "Working" },
    { "status.msg.paused"       , "Paused" },
    { "status.msg.waitingSource", "Waiting for a source" },
    { "status.msg.waitingRetry" , "Waiting for a source, retry in {0}" },
    { "status.msg.failed"       , "Failed: {0}" },
    { "status.msg.failedRetry"  , "Failed: {0}. Retry in {1}" },
    { "status.msg.failedPlain"  , "Failed" },
    { "status.msg.upToDate"     , "Up to date" },
    { "status.msg.notInstalled" , "Not installed" },
    { "status.msg.updateWaits"  , "The update is ready and is applied when the product has stopped" },
    { "status.msg.running"      , "Running" },
    { "status.msg.launching"    , "Starting the product" },
    { "status.msg.forSale"      , "Not owned. Price: {0}" },
    { "status.msg.locked"       , "Not available to you" },
    { "status.msg.noProduct"    , "No product selected" },

    { "banner.available"        , "A new version is available" },
    { "banner.availableVersion" , "Version {0} is available" },
    { "banner.downloading"      , "Downloading the update" },
    { "banner.paused"           , "The update is paused" },
    { "banner.ready"            , "The update is ready: restart to finish it" },
    { "banner.failed"           , "The update failed: {0}" },
    { "banner.failedPlain"      , "The update failed" },
    { "banner.later"            , "Later" },
    { "banner.whatsNew"         , "What's new" },
    { "banner.restartNow"       , "Restart now" },

    { "list.empty"              , "No products" },
    { "list.expand"             , "Show the add-ons of {0}" },
    { "list.collapse"           , "Hide the add-ons of {0}" },

    { "queue.installing"        , "Install" },
    { "queue.updating"          , "Update" },
    { "queue.repairing"         , "Repair" },
    { "queue.waiting"           , "waiting for a source" },
    { "queue.cancelled"         , "stopped by the player" },
    { "queue.finished"          , "finished" }
};

const UInt32 g_entryCount = (UInt32) ( sizeof( g_entries ) / sizeof( g_entries[ 0 ] ) );

/** Fails to compile when the table and the enumeration differ in size */
typedef char g_textTableSizeCheck[ ( sizeof( g_entries ) / sizeof( g_entries[ 0 ] ) == (size_t) CProductTexts::TEXT_COUNT ) ? 1 : -1 ];

/** The language of the default texts */
const char* const g_defaultLanguage = "en";

/** The keys as strings, made once: a lookup does not make a string of the key every time */
class CKeyCache
{
    public:

    CORE::CString keys[ CProductTexts::TEXT_COUNT ];

    CKeyCache( void )
    {
        for ( UInt32 i=0; i<g_entryCount; ++i )
            keys[ i ] = g_entries[ i ].key;
    }
};

const CORE::CString&
KeyOf( UInt32 id )
{
    static CKeyCache cache;
    return cache.keys[ id ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductTexts::CProductTexts( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) TEXT_COUNT; ++i )
        m_overridden[ i ] = false;
}

/*-------------------------------------------------------------------------*/

CProductTexts::CProductTexts( const CProductTexts& src )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) TEXT_COUNT; ++i )
    {
        m_overrides[ i ] = src.m_overrides[ i ];
        m_overridden[ i ] = src.m_overridden[ i ];
    }
}

/*-------------------------------------------------------------------------*/

CProductTexts::~CProductTexts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductTexts&
CProductTexts::operator=( const CProductTexts& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        for ( UInt32 i=0; i<(UInt32) TEXT_COUNT; ++i )
        {
            m_overrides[ i ] = src.m_overrides[ i ];
            m_overridden[ i ] = src.m_overridden[ i ];
        }
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CProductTexts::Reset( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) TEXT_COUNT; ++i )
    {
        m_overrides[ i ].Clear();
        m_overridden[ i ] = false;
    }
}

/*-------------------------------------------------------------------------*/

void
CProductTexts::GetDefaultTable( GUCEF::GUI::CLocalizedStrings::TTextMap& table )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<g_entryCount; ++i )
        table[ KeyOf( i ) ] = g_entries[ i ].text;
}

/*-------------------------------------------------------------------------*/

void
CProductTexts::RegisterDefaultTexts( void )
{GUCEF_TRACE;

    GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
    if ( strings.HasDefaultText( g_defaultLanguage, KeyOf( (UInt32) TEXT_COUNT - 1 ) ) )
        return;

    GUI::CLocalizedStrings::TTextMap table;
    GetDefaultTable( table );
    strings.RegisterDefaults( g_defaultLanguage, table );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductTexts::Get( TTextId id ) const
{GUCEF_TRACE;

    if ( (UInt32) id >= (UInt32) TEXT_COUNT )
        return CORE::CString::Empty;
    if ( m_overridden[ id ] )
        return m_overrides[ id ];

    const GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
    const CORE::CString* text = strings.Find( KeyOf( id ) );
    if ( GUCEF_NULL == text )
    {
        // the defaults are handed over on the first lookup, and again when the table of gucefGUI was made anew
        RegisterDefaultTexts();
        text = strings.Find( KeyOf( id ) );
    }
    return GUCEF_NULL != text ? *text : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CProductTexts::Set( TTextId id, const CORE::CString& text )
{GUCEF_TRACE;

    if ( (UInt32) id >= (UInt32) TEXT_COUNT )
        return false;
    m_overrides[ id ] = text;
    m_overridden[ id ] = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductTexts::SetByKey( const CORE::CString& key, const CORE::CString& text )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<g_entryCount; ++i )
    {
        if ( key == KeyOf( i ) )
            return Set( (TTextId) i, text );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductTexts::FormatPattern( const CORE::CString& pattern, const CORE::CString& argument0, const CORE::CString& argument1 )
{GUCEF_TRACE;

    return GUI::CLocalizedStrings::FormatPattern( pattern, argument0, argument1 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductTexts::Format( TTextId id, const CORE::CString& argument0, const CORE::CString& argument1 ) const
{GUCEF_TRACE;

    return FormatPattern( Get( id ), argument0, argument1 );
}

/*-------------------------------------------------------------------------*/

const char*
CProductTexts::GetKey( TTextId id )
{GUCEF_TRACE;

    if ( (UInt32) id >= (UInt32) TEXT_COUNT )
        return "";
    return g_entries[ id ].key;
}

/*-------------------------------------------------------------------------*/

const char*
CProductTexts::GetDefaultText( TTextId id )
{GUCEF_TRACE;

    if ( (UInt32) id >= (UInt32) TEXT_COUNT )
        return "";
    return g_entries[ id ].text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
