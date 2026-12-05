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

#ifndef LAUNCHER_NEWSACTIONRUNNER_H
#define LAUNCHER_NEWSACTIONRUNNER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H
#include "gucefPRODMAN_CResolvedNewsItem.h"
#define GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H
#endif /* GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H ? */

#ifndef LAUNCHER_INEWSACTIONHANDLER_H
#include "Launcher_CINewsActionHandler.h"
#define LAUNCHER_INEWSACTIONHANDLER_H
#endif /* LAUNCHER_INEWSACTIONHANDLER_H ? */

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
 *  Runs the action of a news item (PatcherLauncher design section 6.3). The actions are the fixed set of
 *  PRODMAN::CNewsAction: select-product, install-product, open-url, open-store-page and open-release-notes. Anything
 *  else is refused with a reason and calls nothing: a news item can never run anything. Also refused: an item without
 *  an action ("no action"), an empty target, a product id that is not a plain id (letters, digits, '.', '_' and '-'), a link
 *  that CORE::IsOpenableBrowserUrl() refuses, and a store page of another store than the one of the program when the
 *  program runs under a store (the active store is not "direct"): the Steam build shows Steam links only.
 *
 *  The handler is not owned and has to outlive the runner. For the thread of the GUI.
 */
class CNewsActionRunner
{
    public:

    /** The longest product id */
    static const UInt32 MaxProductIdLength = 128;

    CNewsActionRunner( void );

    explicit CNewsActionRunner( CINewsActionHandler* handler );

    ~CNewsActionRunner();

    void SetHandler( CINewsActionHandler* handler );

    CINewsActionHandler* GetHandler( void ) const;

    /** The store the program runs under: "direct", or the id of a store integration */
    void SetActiveStore( const CORE::CString& storeId );

    const CORE::CString& GetActiveStore( void ) const;

    /** Whether the text is a plain product id */
    static bool IsPlainProductId( const CORE::CString& text );

    /** Whether the kind is one of the fixed set */
    static bool IsKnownKind( const CORE::CString& kind );

    /**
     *  Checks the action of the item and calls the handler. False with the reason when the action is refused or the
     *  handler says no
     */
    bool Run( const PRODMAN::CResolvedNewsItem& item, CORE::CString& reason );

    /** Whether the action would pass the checks, nothing is called (for a button that is shown disabled) */
    bool IsAllowed( const PRODMAN::CResolvedNewsItem& item, CORE::CString& reason ) const;

    /** Actions that were passed on to the handler and accepted */
    UInt32 GetAcceptedCount( void ) const;

    /** Actions that were refused by the checks or by the handler */
    UInt32 GetRefusedCount( void ) const;

    /** Why the latest action was refused, empty after one that was accepted */
    const CORE::CString& GetLastReason( void ) const;

    private:

    CNewsActionRunner( const CNewsActionRunner& src );
    CNewsActionRunner& operator=( const CNewsActionRunner& src );

    CINewsActionHandler* m_handler;
    CORE::CString m_activeStore;
    UInt32 m_accepted;
    UInt32 m_refused;
    CORE::CString m_lastReason;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_NEWSACTIONRUNNER_H ? */
