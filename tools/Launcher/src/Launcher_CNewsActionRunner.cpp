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

#ifndef GUCEF_CORE_BROWSERLAUNCHER_H
#include "gucefCORE_BrowserLauncher.h"
#define GUCEF_CORE_BROWSERLAUNCHER_H
#endif /* GUCEF_CORE_BROWSERLAUNCHER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PRODMAN_CNEWSACTION_H
#include "gucefPRODMAN_CNewsAction.h"
#define GUCEF_PRODMAN_CNEWSACTION_H
#endif /* GUCEF_PRODMAN_CNEWSACTION_H ? */

#include "Launcher_CNewsActionRunner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CINewsActionHandler::CINewsActionHandler( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CINewsActionHandler::~CINewsActionHandler()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CINewsActionHandler::OpenUrl( const CORE::CString& url, CORE::CString& reason )
{GUCEF_TRACE;

    if ( !CORE::OpenUrlInSystemBrowser( url ) )
    {
        reason = "the link could not be handed to the browser of the system";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CNewsActionRunner::CNewsActionRunner( void )
    : m_handler( GUCEF_NULL )
    , m_activeStore( "direct" )
    , m_accepted( 0 )
    , m_refused( 0 )
    , m_lastReason()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CNewsActionRunner::CNewsActionRunner( CINewsActionHandler* handler )
    : m_handler( handler )
    , m_activeStore( "direct" )
    , m_accepted( 0 )
    , m_refused( 0 )
    , m_lastReason()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CNewsActionRunner::~CNewsActionRunner()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CNewsActionRunner::SetHandler( CINewsActionHandler* handler )
{GUCEF_TRACE;

    m_handler = handler;
}

/*-------------------------------------------------------------------------*/

CINewsActionHandler*
CNewsActionRunner::GetHandler( void ) const
{GUCEF_TRACE;

    return m_handler;
}

/*-------------------------------------------------------------------------*/

void
CNewsActionRunner::SetActiveStore( const CORE::CString& storeId )
{GUCEF_TRACE;

    m_activeStore = storeId.IsNULLOrEmpty() ? CORE::CString( "direct" ) : storeId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNewsActionRunner::GetActiveStore( void ) const
{GUCEF_TRACE;

    return m_activeStore;
}

/*-------------------------------------------------------------------------*/

bool
CNewsActionRunner::IsPlainProductId( const CORE::CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() || text.ByteSize() < 2 || text.ByteSize() - 1 > MaxProductIdLength )
        return false;
    const char* p = text.C_String();
    for ( UInt32 i=0; i<text.ByteSize()-1; ++i )
    {
        const char c = p[ i ];
        const bool plain = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '.' == c || '_' == c || '-' == c;
        if ( !plain )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CNewsActionRunner::IsKnownKind( const CORE::CString& kind )
{GUCEF_TRACE;

    PRODMAN::CNewsAction::TActionKind parsed = PRODMAN::CNewsAction::ACTION_NONE;
    return PRODMAN::CNewsAction::TryParseActionKind( kind, parsed ) && PRODMAN::CNewsAction::ACTION_NONE != parsed;
}

/*-------------------------------------------------------------------------*/

bool
CNewsActionRunner::IsAllowed( const PRODMAN::CResolvedNewsItem& item, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    const CORE::CString& kindText = item.GetActionKind();
    const CORE::CString& target = item.GetActionTarget();
    if ( kindText.IsNULLOrEmpty() )
    {
        reason = "no action";
        return false;
    }
    PRODMAN::CNewsAction::TActionKind kind = PRODMAN::CNewsAction::ACTION_NONE;
    if ( !PRODMAN::CNewsAction::TryParseActionKind( kindText, kind ) || PRODMAN::CNewsAction::ACTION_NONE == kind )
    {
        reason = "the action is not one of the actions a news item may have";
        return false;
    }
    if ( target.IsNULLOrEmpty() )
    {
        reason = "the action has no target";
        return false;
    }

    switch ( kind )
    {
        case PRODMAN::CNewsAction::ACTION_SELECT_PRODUCT:
        case PRODMAN::CNewsAction::ACTION_INSTALL_PRODUCT:
        {
            if ( !IsPlainProductId( target ) )
            {
                reason = "the target of the action is not a product id";
                return false;
            }
            return true;
        }
        case PRODMAN::CNewsAction::ACTION_OPEN_URL:
        {
            if ( !CORE::IsOpenableBrowserUrl( target ) )
            {
                reason = "the link of the action is not a plain http or https link";
                return false;
            }
            return true;
        }
        case PRODMAN::CNewsAction::ACTION_OPEN_STORE_PAGE:
        {
            if ( !CORE::IsOpenableBrowserUrl( target ) )
            {
                reason = "the store page of the action is not a plain http or https link";
                return false;
            }
            const CORE::CString& store = item.GetActionStore();
            if ( store.IsNULLOrEmpty() )
            {
                reason = "the store page names no store";
                return false;
            }
            if ( m_activeStore != "direct" && store != m_activeStore )
            {
                reason = "the store page belongs to another store than the one this program runs under";
                return false;
            }
            return true;
        }
        case PRODMAN::CNewsAction::ACTION_OPEN_RELEASE_NOTES:
        {
            if ( !IsPlainProductId( target ) && !CORE::IsOpenableBrowserUrl( target ) )
            {
                reason = "the target of the release notes is neither a product id nor a plain http or https link";
                return false;
            }
            return true;
        }
        default:
        {
            reason = "the action is not one of the actions a news item may have";
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CNewsActionRunner::Run( const PRODMAN::CResolvedNewsItem& item, CORE::CString& reason )
{GUCEF_TRACE;

    if ( !IsAllowed( item, reason ) )
    {
        ++m_refused;
        m_lastReason = reason;
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "NewsActionRunner: The action of the news item \"" << item.GetId() << "\" is refused: " << reason );
        return false;
    }
    if ( GUCEF_NULL == m_handler )
    {
        reason = "there is no handler for the actions";
        ++m_refused;
        m_lastReason = reason;
        return false;
    }

    PRODMAN::CNewsAction::TActionKind kind = PRODMAN::CNewsAction::ACTION_NONE;
    PRODMAN::CNewsAction::TryParseActionKind( item.GetActionKind(), kind );
    const CORE::CString& target = item.GetActionTarget();
    bool done = false;
    switch ( kind )
    {
        case PRODMAN::CNewsAction::ACTION_SELECT_PRODUCT:
            done = m_handler->SelectProduct( target, reason );
            break;
        case PRODMAN::CNewsAction::ACTION_INSTALL_PRODUCT:
            done = m_handler->InstallProduct( target, reason );
            break;
        case PRODMAN::CNewsAction::ACTION_OPEN_URL:
        case PRODMAN::CNewsAction::ACTION_OPEN_STORE_PAGE:
            done = m_handler->OpenUrl( target, reason );
            break;
        case PRODMAN::CNewsAction::ACTION_OPEN_RELEASE_NOTES:
            done = m_handler->ShowReleaseNotes( target, !IsPlainProductId( target ), reason );
            break;
        default:
            reason = "the action is not one of the actions a news item may have";
            break;
    }
    if ( !done )
    {
        if ( reason.IsNULLOrEmpty() )
            reason = "the action was not carried out";
        ++m_refused;
        m_lastReason = reason;
        return false;
    }
    reason.Clear();
    m_lastReason.Clear();
    ++m_accepted;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CNewsActionRunner::GetAcceptedCount( void ) const
{GUCEF_TRACE;

    return m_accepted;
}

/*-------------------------------------------------------------------------*/

UInt32
CNewsActionRunner::GetRefusedCount( void ) const
{GUCEF_TRACE;

    return m_refused;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNewsActionRunner::GetLastReason( void ) const
{GUCEF_TRACE;

    return m_lastReason;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
