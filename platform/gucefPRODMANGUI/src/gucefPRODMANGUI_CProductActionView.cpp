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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefPRODMANGUI_CProductActionView.h"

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

typedef PRODMAN::CProductStatus TStatus;

/** Text equality that treats every empty text as the same */
bool
SameText( const CORE::CString& first, const CORE::CString& second )
{
    if ( first.IsNULLOrEmpty() || second.IsNULLOrEmpty() )
        return first.IsNULLOrEmpty() && second.IsNULLOrEmpty();
    return first == second;
}

/** The text of the button of an action */
CProductTexts::TTextId
TextOfAction( TStatus::TProductAction action )
{
    switch ( action )
    {
        case TStatus::PRODUCTACTION_INSTALL:    return CProductTexts::TEXT_INSTALL;
        case TStatus::PRODUCTACTION_UPDATE:     return CProductTexts::TEXT_UPDATE;
        case TStatus::PRODUCTACTION_PLAY:       return CProductTexts::TEXT_PLAY;
        case TStatus::PRODUCTACTION_PAUSE:      return CProductTexts::TEXT_PAUSE;
        case TStatus::PRODUCTACTION_RESUME:     return CProductTexts::TEXT_RESUME;
        case TStatus::PRODUCTACTION_RETRY:      return CProductTexts::TEXT_RETRY;
        case TStatus::PRODUCTACTION_REPAIR:     return CProductTexts::TEXT_REPAIR;
        default:                                return CProductTexts::TEXT_BUY;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductActionView::CProductActionView( void )
    : m_productId()
    , m_visible( false )
    , m_hasAction( false )
    , m_action( TStatus::PRODUCTACTION_INSTALL )
    , m_label()
    , m_tooltip()
    , m_showsProgress( false )
    , m_progress( 0.0f )
    , m_state( TStatus::PRODUCTSTATE_NOT_INSTALLED )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductActionView::CProductActionView( const CProductActionView& src )
    : m_productId( src.m_productId )
    , m_visible( src.m_visible )
    , m_hasAction( src.m_hasAction )
    , m_action( src.m_action )
    , m_label( src.m_label )
    , m_tooltip( src.m_tooltip )
    , m_showsProgress( src.m_showsProgress )
    , m_progress( src.m_progress )
    , m_state( src.m_state )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductActionView::~CProductActionView()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductActionView&
CProductActionView::operator=( const CProductActionView& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_productId = src.m_productId;
        m_visible = src.m_visible;
        m_hasAction = src.m_hasAction;
        m_action = src.m_action;
        m_label = src.m_label;
        m_tooltip = src.m_tooltip;
        m_showsProgress = src.m_showsProgress;
        m_progress = src.m_progress;
        m_state = src.m_state;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CProductActionView::SetAction( TStatus::TProductAction action, const CORE::CString& label )
{GUCEF_TRACE;

    m_hasAction = true;
    m_action = action;
    m_label = label;
    m_tooltip.Clear();
}

/*-------------------------------------------------------------------------*/

void
CProductActionView::SetState( const CORE::CString& label, const CORE::CString& why )
{GUCEF_TRACE;

    m_hasAction = false;
    m_label = label;
    m_tooltip = why;
}

/*-------------------------------------------------------------------------*/

CProductActionView
CProductActionView::ForNoProduct( const CProductTexts& texts )
{GUCEF_TRACE;

    CProductActionView view;
    view.m_visible = false;
    view.SetState( texts.Get( CProductTexts::TEXT_NOTHING_TO_DO ), texts.Get( CProductTexts::TEXT_WHY_NO_PRODUCT ) );
    return view;
}

/*-------------------------------------------------------------------------*/

CProductActionView
CProductActionView::FromStatus( const PRODMAN::CProductStatus& status, bool launching, const CProductTexts& texts )
{GUCEF_TRACE;

    if ( status.GetProductId().IsNULLOrEmpty() )
        return ForNoProduct( texts );

    CProductActionView view;
    view.m_productId = status.GetProductId();
    view.m_visible = true;
    view.m_state = status.GetState();
    view.m_showsProgress = TStatus::IsBusyState( status.GetState() );
    view.m_progress = view.m_showsProgress ? status.GetProgress() : 0.0f;
    if ( view.m_progress < 0.0f )
        view.m_progress = 0.0f;
    if ( view.m_progress > 1.0f )
        view.m_progress = 1.0f;

    const bool canPlay = status.HasAction( TStatus::PRODUCTACTION_PLAY );

    // the actions in the order of preference for a state: the first one the status offers is the button
    TStatus::TProductAction preferred[ 3 ];
    UInt32 preferredCount = 0;
    CProductTexts::TTextId fallbackLabel = CProductTexts::TEXT_NOTHING_TO_DO;
    CProductTexts::TTextId fallbackWhy = CProductTexts::TEXT_WHY_NOTHING;

    switch ( status.GetState() )
    {
        case TStatus::PRODUCTSTATE_RUNNING:
        {
            view.SetState( texts.Get( CProductTexts::TEXT_PLAYING ), texts.Get( CProductTexts::TEXT_WHY_RUNNING ) );
            return view;
        }
        case TStatus::PRODUCTSTATE_NOT_INSTALLED:
        {
            switch ( status.GetEntitlement() )
            {
                case PRODMAN::CIEntitlementProvider::ENTITLEMENT_OWNED:
                {
                    preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_INSTALL;
                    preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_RESUME;
                    fallbackLabel = CProductTexts::TEXT_INSTALL;
                    fallbackWhy = CProductTexts::TEXT_WHY_NOTHING;
                    break;
                }
                case PRODMAN::CIEntitlementProvider::ENTITLEMENT_PURCHASABLE:
                {
                    preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_BUY;
                    fallbackLabel = CProductTexts::TEXT_LOCKED;
                    fallbackWhy = CProductTexts::TEXT_WHY_LOCKED;
                    break;
                }
                default:
                {
                    fallbackLabel = CProductTexts::TEXT_LOCKED;
                    fallbackWhy = CProductTexts::TEXT_WHY_LOCKED;
                    break;
                }
            }
            break;
        }
        case TStatus::PRODUCTSTATE_UPDATE_AVAILABLE:
        {
            preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_UPDATE;
            preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_RESUME;
            preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_PLAY;
            fallbackLabel = CProductTexts::TEXT_UPDATE;
            break;
        }
        case TStatus::PRODUCTSTATE_QUEUED:
        {
            preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_PAUSE;
            fallbackLabel = CProductTexts::TEXT_QUEUED;
            fallbackWhy = CProductTexts::TEXT_WHY_QUEUED;
            break;
        }
        case TStatus::PRODUCTSTATE_DOWNLOADING:
        {
            preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_PAUSE;
            fallbackLabel = CProductTexts::TEXT_DOWNLOADING;
            fallbackWhy = CProductTexts::TEXT_WHY_BUSY;
            break;
        }
        case TStatus::PRODUCTSTATE_VERIFYING:
        {
            preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_PAUSE;
            fallbackLabel = CProductTexts::TEXT_VERIFYING;
            fallbackWhy = CProductTexts::TEXT_WHY_BUSY;
            break;
        }
        case TStatus::PRODUCTSTATE_REPAIRING:
        {
            preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_PAUSE;
            fallbackLabel = CProductTexts::TEXT_REPAIRING;
            fallbackWhy = CProductTexts::TEXT_WHY_BUSY;
            break;
        }
        case TStatus::PRODUCTSTATE_APPLYING:
        {
            view.SetState( texts.Get( CProductTexts::TEXT_APPLYING ), texts.Get( CProductTexts::TEXT_WHY_APPLYING ) );
            return view;
        }
        case TStatus::PRODUCTSTATE_READY:
        {
            preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_PLAY;
            preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_RESUME;
            fallbackLabel = CProductTexts::TEXT_READY;
            break;
        }
        case TStatus::PRODUCTSTATE_FAILED:
        {
            preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_RETRY;
            preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_REPAIR;
            fallbackLabel = CProductTexts::TEXT_FAILED;
            fallbackWhy = CProductTexts::TEXT_WHY_FAILED;
            break;
        }
        case TStatus::PRODUCTSTATE_UNAVAILABLE:
        default:
        {
            // an installed product that can be started is started while the source is away; the rest tries again
            const TStatus::TProductState last = status.GetLastKnownState();
            const bool installed = TStatus::PRODUCTSTATE_NOT_INSTALLED != last && !TStatus::IsBusyState( last );
            if ( installed && canPlay )
                preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_PLAY;
            preferred[ preferredCount++ ] = TStatus::PRODUCTACTION_RETRY;
            fallbackLabel = CProductTexts::TEXT_UNAVAILABLE;
            fallbackWhy = CProductTexts::TEXT_WHY_UNAVAILABLE;
            break;
        }
    }

    // a product that was asked to start shows that until it runs
    if ( launching && ( TStatus::PRODUCTSTATE_READY == status.GetState() || TStatus::PRODUCTSTATE_UPDATE_AVAILABLE == status.GetState() || TStatus::PRODUCTSTATE_UNAVAILABLE == status.GetState() ) )
    {
        view.SetState( texts.Get( CProductTexts::TEXT_LAUNCHING ), texts.Get( CProductTexts::TEXT_WHY_LAUNCHING ) );
        return view;
    }

    for ( UInt32 i=0; i<preferredCount; ++i )
    {
        if ( status.HasAction( preferred[ i ] ) )
        {
            if ( TStatus::PRODUCTACTION_BUY == preferred[ i ] )
            {
                view.SetAction( preferred[ i ], status.GetPriceText().IsNULLOrEmpty() ? texts.Get( CProductTexts::TEXT_BUY ) : texts.Format( CProductTexts::TEXT_BUY_FOR, status.GetPriceText() ) );
            }
            else
                view.SetAction( preferred[ i ], texts.Get( TextOfAction( preferred[ i ] ) ) );
            return view;
        }
    }

    view.SetState( texts.Get( fallbackLabel ), texts.Get( fallbackWhy ) );
    return view;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductActionView::GetProductId( void ) const
{GUCEF_TRACE;

    return m_productId;
}

/*-------------------------------------------------------------------------*/

bool
CProductActionView::IsVisible( void ) const
{GUCEF_TRACE;

    return m_visible;
}

/*-------------------------------------------------------------------------*/

bool
CProductActionView::HasAction( void ) const
{GUCEF_TRACE;

    return m_hasAction;
}

/*-------------------------------------------------------------------------*/

bool
CProductActionView::IsEnabled( void ) const
{GUCEF_TRACE;

    return m_hasAction;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductStatus::TProductAction
CProductActionView::GetAction( void ) const
{GUCEF_TRACE;

    return m_action;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductActionView::GetLabel( void ) const
{GUCEF_TRACE;

    return m_label;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductActionView::GetTooltip( void ) const
{GUCEF_TRACE;

    return m_tooltip;
}

/*-------------------------------------------------------------------------*/

bool
CProductActionView::ShowsProgress( void ) const
{GUCEF_TRACE;

    return m_showsProgress;
}

/*-------------------------------------------------------------------------*/

Float32
CProductActionView::GetProgress( void ) const
{GUCEF_TRACE;

    return m_progress;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductStatus::TProductState
CProductActionView::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

bool
CProductActionView::operator==( const CProductActionView& other ) const
{GUCEF_TRACE;

    return SameText( m_productId, other.m_productId ) && m_visible == other.m_visible && m_hasAction == other.m_hasAction &&
           ( !m_hasAction || m_action == other.m_action ) && SameText( m_label, other.m_label ) && SameText( m_tooltip, other.m_tooltip ) &&
           m_showsProgress == other.m_showsProgress && m_progress == other.m_progress && m_state == other.m_state;
}

/*-------------------------------------------------------------------------*/

bool
CProductActionView::operator!=( const CProductActionView& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
