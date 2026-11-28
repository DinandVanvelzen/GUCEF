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

#ifndef GUCEF_PRODMANGUI_CPRODUCTACTIONVIEW_H
#define GUCEF_PRODMANGUI_CPRODUCTACTIONVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTSTATUS_H
#include "gucefPRODMAN_CProductStatus.h"
#define GUCEF_PRODMAN_CPRODUCTSTATUS_H
#endif /* GUCEF_PRODMAN_CPRODUCTSTATUS_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTTEXTS_H
#include "gucefPRODMANGUI_CProductTexts.h"
#define GUCEF_PRODMANGUI_CPRODUCTTEXTS_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTTEXTS_H ? */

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
 *  What the primary button of a product shows and does for one status: the decision of CProductActionForm, kept free of
 *  widgets so it can be tested for every state and reused by other forms (the update banner, a rail entry).
 *
 *  The button never offers two meanings at once and never an action that the status does not offer in its action mask:
 *  an action that the state would call for but that is not in the mask turns into the next best one (a paused product
 *  offers Resume where it would offer Install or Update) or into a disabled button that says the state and why.
 *
 *  | state                    | button                                                                      |
 *  | not installed, owned     | Install (Resume when paused); disabled when the parent has to be installed first |
 *  | not installed, for sale  | Buy, with the price when the store tells it; Locked when it cannot be bought |
 *  | not installed, locked    | Locked, disabled                                                            |
 *  | update available         | Update (Resume when paused), else Play                                      |
 *  | queued, downloading, verifying, repairing | Pause; disabled with the state when it cannot be paused   |
 *  | applying                 | Applying, disabled: the product must not be running                         |
 *  | ready                    | Play, disabled with "Ready" for a product that cannot be started            |
 *  | running                  | Playing, disabled                                                           |
 *  | launching (after Play)   | Launching, disabled                                                         |
 *  | failed                   | Retry, else Repair, else Failed disabled                                    |
 *  | unavailable              | Play for an installed product that can be started, else Retry, else Unavailable disabled |
 */
class GUCEF_PRODMANGUI_PUBLIC_CPP CProductActionView
{
    public:

    CProductActionView( void );

    CProductActionView( const CProductActionView& src );

    ~CProductActionView();

    CProductActionView& operator=( const CProductActionView& src );

    /**
     *  The view of a status
     *
     *  @param launching    Play was asked and the product has not been seen running yet
     */
    static CProductActionView FromStatus( const PRODMAN::CProductStatus& status, bool launching, const CProductTexts& texts );

    /** The view of no product: hidden, disabled, says why */
    static CProductActionView ForNoProduct( const CProductTexts& texts );

    const CORE::CString& GetProductId( void ) const;

    /** False when there is no product to act on: the button is not shown */
    bool IsVisible( void ) const;

    /** Whether a press does something: the button is enabled exactly when it has an action */
    bool HasAction( void ) const;

    bool IsEnabled( void ) const;

    PRODMAN::CProductStatus::TProductAction GetAction( void ) const;

    /** The text of the button */
    const CORE::CString& GetLabel( void ) const;

    /** Why the button is disabled, empty for an enabled one */
    const CORE::CString& GetTooltip( void ) const;

    /** Whether the progress bar is part of the button now */
    bool ShowsProgress( void ) const;

    /** 0 to 1 */
    Float32 GetProgress( void ) const;

    /** The state the view was made for */
    PRODMAN::CProductStatus::TProductState GetState( void ) const;

    bool operator==( const CProductActionView& other ) const;

    bool operator!=( const CProductActionView& other ) const;

    private:

    void SetAction( PRODMAN::CProductStatus::TProductAction action, const CORE::CString& label );

    void SetState( const CORE::CString& label, const CORE::CString& why );

    CORE::CString m_productId;
    bool m_visible;
    bool m_hasAction;
    PRODMAN::CProductStatus::TProductAction m_action;
    CORE::CString m_label;
    CORE::CString m_tooltip;
    bool m_showsProgress;
    Float32 m_progress;
    PRODMAN::CProductStatus::TProductState m_state;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_CPRODUCTACTIONVIEW_H ? */
