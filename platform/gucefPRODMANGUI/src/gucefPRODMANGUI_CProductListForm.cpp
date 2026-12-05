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

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CSCROLLPANEL_H
#include "gucefGUI_CScrollPanel.h"
#define GUCEF_GUI_CSCROLLPANEL_H
#endif /* GUCEF_GUI_CSCROLLPANEL_H ? */

#ifndef GUCEF_GUI_CROUTEDEVENTDATA_H
#include "gucefGUI_CRoutedEventData.h"
#define GUCEF_GUI_CROUTEDEVENTDATA_H
#endif /* GUCEF_GUI_CROUTEDEVENTDATA_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#include "gucefPRODMAN_CContentProductArt.h"
#define GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#endif /* GUCEF_PRODMAN_CCONTENTPRODUCTART_H ? */

#ifndef GUCEF_PRODMANGUI_CACCENTCOLOUR_H
#include "gucefPRODMANGUI_CAccentColour.h"
#define GUCEF_PRODMANGUI_CACCENTCOLOUR_H
#endif /* GUCEF_PRODMANGUI_CACCENTCOLOUR_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CLOCALIZEDSTRINGS_H
#include "gucefGUI_CLocalizedStrings.h"
#define GUCEF_GUI_CLOCALIZEDSTRINGS_H
#endif /* GUCEF_GUI_CLOCALIZEDSTRINGS_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H
#include "gucefPRODMANGUI_CPRODMANGuiGlobal.h"
#define GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H
#endif /* GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H ? */

#include "gucefPRODMANGUI_CProductListForm.h"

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

const char* const RowsColour = "30,32,38,255";

const GUI::CColour RowNormal( 40, 44, 54, 255 );
const GUI::CColour RowHover( 56, 62, 76, 255 );
const GUI::CColour RowSelected( 52, 92, 160, 255 );
const GUI::CColour RowSelectedHover( 62, 106, 182, 255 );
const GUI::CColour IconBackground( 60, 66, 80, 255 );

/** Text equality that treats every empty text as the same */
bool
SameText( const CORE::CString& first, const CORE::CString& second )
{
    if ( first.IsNULLOrEmpty() || second.IsNULLOrEmpty() )
        return first.IsNULLOrEmpty() && second.IsNULLOrEmpty();
    return first == second;
}

CORE::CString
Pixels( Int32 value )
{
    return CORE::Int32ToString( value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CProductListForm::ClassTypeName = "GUCEF::PRODMANGUI::CProductListForm";
const CORE::CEvent CProductListForm::SelectionChangedEvent = "GUCEF::PRODMANGUI::CProductListForm::SelectionChangedEvent";
const CORE::CEvent CProductListForm::ProductActivatedEvent = "GUCEF::PRODMANGUI::CProductListForm::ProductActivatedEvent";

/*-------------------------------------------------------------------------*/

void
CProductListForm::RegisterEvents( void )
{GUCEF_TRACE;

    SelectionChangedEvent.Initialize();
    ProductActivatedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CProductListForm::SItem::SItem( void )
    : status()
    , iconPath()
    , feedIconPath()
    , depth( 0 )
    , expanded( true )
    , hasChildren( false )
    , visible( true )
    , badge( BADGE_NOT_INSTALLED )
    , row( GUCEF_NULL )
    , ring( GUCEF_NULL )
    , icon( GUCEF_NULL )
    , name( GUCEF_NULL )
    , badgeBox( GUCEF_NULL )
    , badgeText( GUCEF_NULL )
    , expander( GUCEF_NULL )
    , progress( GUCEF_NULL )
    , placedPosition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductListForm::CProductListForm( void )
    : GUI::CFormEx()
    , m_manager( GUCEF_NULL )
    , m_feed()
    , m_feedIconBase()
    , m_items()
    , m_style( STYLE_LIST )
    , m_treeMode( true )
    , m_selectOnFocus( true )
    , m_selectedId()
    , m_hoveredId()
    , m_focusedId()
    , m_serial( 0 )
    , m_fontLineHeight( 0 )
    , m_iconSize( 32 )
    , m_rowHeight( 44 )
    , m_lineHeight( 16 )
    , m_indentStep( 20 )
    , m_layoutLoaded( false )
    , m_rowCreateCount( 0 )
    , m_rowUpdateCount( 0 )
    , m_rowRemoveCount( 0 )
{GUCEF_TRACE;

    RegisterEvents();
    SubscribeToTexts();
}

/*-------------------------------------------------------------------------*/

CProductListForm::CProductListForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_manager( GUCEF_NULL )
    , m_feed()
    , m_feedIconBase()
    , m_items()
    , m_style( STYLE_LIST )
    , m_treeMode( true )
    , m_selectOnFocus( true )
    , m_selectedId()
    , m_hoveredId()
    , m_focusedId()
    , m_serial( 0 )
    , m_fontLineHeight( 0 )
    , m_iconSize( 32 )
    , m_rowHeight( 44 )
    , m_lineHeight( 16 )
    , m_indentStep( 20 )
    , m_layoutLoaded( false )
    , m_rowCreateCount( 0 )
    , m_rowUpdateCount( 0 )
    , m_rowRemoveCount( 0 )
{GUCEF_TRACE;

    RegisterEvents();
    SubscribeToTexts();
}

/*-------------------------------------------------------------------------*/

CProductListForm::~CProductListForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_manager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::BuildLayout( CORE::CDataNode& layout, bool asRoot )
{GUCEF_TRACE;

    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "ProductListForm", "0,0 0,0", asRoot ? "0,320 0,480" : "1,0 1,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_BorderColour, "0,0,0,0" );

    CORE::CDataNode* rows = GUI::CFormLayout::AddWidgetNode( *root, "ScrollPanel", "Rows", "0,0 0,0", "1,0 1,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *rows, GUI::EWidgetProperty_BackgroundColour, RowsColour );

    CORE::CDataNode* empty = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Empty", "0,0 0.5,-12", "1,0 0,24" );
    GUI::CFormLayout::SetWidgetNodeProperty( *empty, GUI::EWidgetProperty_HTextAlign, "Center" );
    GUI::CFormLayout::SetWidgetNodeProperty( *empty, GUI::EWidgetProperty_VTextAlign, "Center" );
    GUI::CFormLayout::SetWidgetNodeProperty( *empty, GUI::EWidgetProperty_InputTransparent, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *empty, GUI::EWidgetProperty_TextColour, "190,195,205,255" );
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::Build( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetContext() )
        return false;
    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    BuildLayout( layout, true );
    if ( !LoadLayout( layout ) )
        return false;
    return Show();
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );
    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    BuildLayout( layout, false );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();

    // the rows of an earlier layout are gone with it
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
    {
        SItem& item = m_items[ i ];
        item.row = GUCEF_NULL;
        item.ring = GUCEF_NULL;
        item.icon = GUCEF_NULL;
        item.name = GUCEF_NULL;
        item.badgeBox = GUCEF_NULL;
        item.badgeText = GUCEF_NULL;
        item.expander = GUCEF_NULL;
        item.progress = GUCEF_NULL;
        item.placedPosition.Clear();
    }
    m_layoutLoaded = true;
    m_fontLineHeight = 0;
    Arrange();
}

/*-------------------------------------------------------------------------*/

Int32
CProductListForm::TextWidth( GUI::CWidget* widget, const CORE::CString& text ) const
{GUCEF_TRACE;

    GUI::CGUIContext* context = const_cast< CProductListForm* >( this )->GetGUIContext();
    Int32 width = 0, height = 0;
    if ( GUCEF_NULL != context && GUCEF_NULL != widget && context->MeasureText( widget->GetPropertyRef( GUI::EWidgetProperty_Font ), text, 0, width, height ) )
        return width;
    return (Int32) text.Length() * 8;
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::UpdateMetrics( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    GUI::CWidget* empty = GetWidget( "Empty" );
    if ( GUCEF_NULL == context || GUCEF_NULL == empty )
        return;
    const Int32 line = context->GetLineHeight( empty->GetPropertyRef( GUI::EWidgetProperty_Font ) );
    m_lineHeight = line;
    if ( STYLE_RAIL == m_style )
    {
        m_iconSize = line * 2 + 8 > 40 ? line * 2 + 8 : 40;
        m_indentStep = 10;
    }
    else
    {
        m_iconSize = line * 2 > 32 ? line * 2 : 32;
        m_indentStep = line + 4 > 16 ? line + 4 : 16;
    }
    m_rowHeight = m_iconSize + 12;
    GUI::CWidget* rows = GetWidget( "Rows" );
    if ( GUCEF_NULL != rows )
        rows->SetProperty( GUI::EWidgetProperty_ScrollStep, Pixels( m_rowHeight ) );
    m_fontLineHeight = line;
}

/*-------------------------------------------------------------------------*/

Int32
CProductListForm::GetRowHeight( void )
{GUCEF_TRACE;

    if ( 0 == m_fontLineHeight )
        UpdateMetrics();
    return m_rowHeight;
}

/*-------------------------------------------------------------------------*/

Int32
CProductListForm::FindItem( const CORE::CString& productId ) const
{GUCEF_TRACE;

    if ( productId.IsNULLOrEmpty() )
        return -1;
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
        if ( m_items[ i ].status.GetProductId() == productId )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CProductListForm::FindItemByWidget( const CORE::CNotifier* widget ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == widget )
        return -1;
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
    {
        const SItem& item = m_items[ i ];
        if ( widget == static_cast< const CORE::CNotifier* >( item.row ) || widget == static_cast< const CORE::CNotifier* >( item.expander ) )
            return (Int32) i;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

CProductListForm::TBadge
CProductListForm::ComputeBadge( const PRODMAN::CProductStatus& status )
{GUCEF_TRACE;

    // a family shows the state of its worst member when that needs the attention of the player
    TStatus::TProductState state = status.GetState();
    if ( status.GetChildCount() > 0 )
    {
        const TStatus::TProductState aggregate = status.GetAggregateState();
        if ( TStatus::PRODUCTSTATE_FAILED == aggregate || TStatus::PRODUCTSTATE_UPDATE_AVAILABLE == aggregate || TStatus::IsBusyState( aggregate ) )
        {
            if ( TStatus::PRODUCTSTATE_READY == state || TStatus::PRODUCTSTATE_RUNNING == state || TStatus::PRODUCTSTATE_UPDATE_AVAILABLE == state )
                state = aggregate;
        }
    }

    switch ( state )
    {
        case TStatus::PRODUCTSTATE_NOT_INSTALLED:
        {
            if ( PRODMAN::CIEntitlementProvider::ENTITLEMENT_PURCHASABLE == status.GetEntitlement() )
                return BADGE_PURCHASABLE;
            if ( PRODMAN::CIEntitlementProvider::ENTITLEMENT_LOCKED == status.GetEntitlement() )
                return BADGE_LOCKED;
            return status.IsPaused() ? BADGE_PAUSED : BADGE_NOT_INSTALLED;
        }
        case TStatus::PRODUCTSTATE_UPDATE_AVAILABLE:    return status.IsPaused() ? BADGE_PAUSED : BADGE_UPDATE_AVAILABLE;
        case TStatus::PRODUCTSTATE_QUEUED:              return BADGE_QUEUED;
        case TStatus::PRODUCTSTATE_DOWNLOADING:         return BADGE_DOWNLOADING;
        case TStatus::PRODUCTSTATE_VERIFYING:           return BADGE_VERIFYING;
        case TStatus::PRODUCTSTATE_APPLYING:            return BADGE_APPLYING;
        case TStatus::PRODUCTSTATE_REPAIRING:           return BADGE_REPAIRING;
        case TStatus::PRODUCTSTATE_READY:               return BADGE_READY;
        case TStatus::PRODUCTSTATE_RUNNING:             return BADGE_RUNNING;
        case TStatus::PRODUCTSTATE_FAILED:              return BADGE_FAILED;
        default:                                        return BADGE_UNAVAILABLE;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductListForm::GetBadgeText( TBadge badge, const CProductTexts& texts )
{GUCEF_TRACE;

    switch ( badge )
    {
        case BADGE_NOT_INSTALLED:       return texts.Get( CProductTexts::TEXT_NOT_INSTALLED );
        case BADGE_UPDATE_AVAILABLE:    return texts.Get( CProductTexts::TEXT_UPDATE_AVAILABLE );
        case BADGE_QUEUED:              return texts.Get( CProductTexts::TEXT_QUEUED );
        case BADGE_DOWNLOADING:         return texts.Get( CProductTexts::TEXT_DOWNLOADING );
        case BADGE_VERIFYING:           return texts.Get( CProductTexts::TEXT_VERIFYING );
        case BADGE_APPLYING:            return texts.Get( CProductTexts::TEXT_APPLYING );
        case BADGE_REPAIRING:           return texts.Get( CProductTexts::TEXT_REPAIRING );
        case BADGE_READY:               return texts.Get( CProductTexts::TEXT_READY );
        case BADGE_RUNNING:             return texts.Get( CProductTexts::TEXT_RUNNING );
        case BADGE_FAILED:              return texts.Get( CProductTexts::TEXT_FAILED );
        case BADGE_UNAVAILABLE:         return texts.Get( CProductTexts::TEXT_UNAVAILABLE );
        case BADGE_PAUSED:              return texts.Get( CProductTexts::TEXT_MSG_PAUSED );
        case BADGE_PURCHASABLE:         return texts.Get( CProductTexts::TEXT_FOR_SALE );
        case BADGE_LOCKED:              return texts.Get( CProductTexts::TEXT_LOCKED );
        default:                        return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

const char*
CProductListForm::GetBadgeSymbol( TBadge badge )
{GUCEF_TRACE;

    switch ( badge )
    {
        case BADGE_NOT_INSTALLED:       return "+";
        case BADGE_UPDATE_AVAILABLE:    return "^";
        case BADGE_QUEUED:              return ".";
        case BADGE_DOWNLOADING:         return "v";
        case BADGE_VERIFYING:           return "?";
        case BADGE_APPLYING:            return "*";
        case BADGE_REPAIRING:           return "~";
        case BADGE_READY:               return "ok";
        case BADGE_RUNNING:             return ">";
        case BADGE_FAILED:              return "!";
        case BADGE_UNAVAILABLE:         return "-";
        case BADGE_PAUSED:              return "=";
        case BADGE_PURCHASABLE:         return "$";
        case BADGE_LOCKED:              return "x";
        default:                        return "";
    }
}

/*-------------------------------------------------------------------------*/

GUI::CColour
CProductListForm::GetBadgeColour( TBadge badge )
{GUCEF_TRACE;

    switch ( badge )
    {
        case BADGE_NOT_INSTALLED:       return GUI::CColour( 96, 102, 118, 255 );
        case BADGE_UPDATE_AVAILABLE:    return GUI::CColour( 232, 164, 40, 255 );
        case BADGE_QUEUED:              return GUI::CColour( 120, 130, 210, 255 );
        case BADGE_DOWNLOADING:         return GUI::CColour( 60, 140, 230, 255 );
        case BADGE_VERIFYING:           return GUI::CColour( 60, 170, 190, 255 );
        case BADGE_APPLYING:            return GUI::CColour( 140, 112, 224, 255 );
        case BADGE_REPAIRING:           return GUI::CColour( 214, 122, 60, 255 );
        case BADGE_READY:               return GUI::CColour( 54, 130, 84, 255 );
        case BADGE_RUNNING:             return GUI::CColour( 76, 200, 116, 255 );
        case BADGE_FAILED:              return GUI::CColour( 214, 72, 72, 255 );
        case BADGE_UNAVAILABLE:         return GUI::CColour( 168, 126, 96, 255 );
        case BADGE_PAUSED:              return GUI::CColour( 156, 156, 64, 255 );
        case BADGE_PURCHASABLE:         return GUI::CColour( 204, 92, 176, 255 );
        case BADGE_LOCKED:              return GUI::CColour( 84, 84, 96, 255 );
        default:                        return GUI::CColour( 0, 0, 0, 255 );
    }
}

/*-------------------------------------------------------------------------*/

CProductListForm::TBadge
CProductListForm::GetBadge( const CORE::CString& productId ) const
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    return index >= 0 ? m_items[ index ].badge : BADGE_NOT_INSTALLED;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductListForm::IconPathFor( const SItem& item ) const
{GUCEF_TRACE;

    return item.iconPath.IsNULLOrEmpty() ? item.feedIconPath : item.iconPath;
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::IsSelected( const SItem& item ) const
{GUCEF_TRACE;

    return !m_selectedId.IsNULLOrEmpty() && item.status.GetProductId() == m_selectedId;
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::ComputeTreeState( void )
{GUCEF_TRACE;

    // the parents come before their children in the items, so one pass has the depth and the visibility
    GUCEF::map< CORE::CString, UInt32 > indexes;
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
    {
        m_items[ i ].hasChildren = false;
        indexes[ m_items[ i ].status.GetProductId() ] = i;
    }
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
    {
        SItem& item = m_items[ i ];
        item.depth = 0;
        item.visible = true;
        const CORE::CString& parentId = item.status.GetParentId();
        if ( !parentId.IsNULLOrEmpty() )
        {
            GUCEF::map< CORE::CString, UInt32 >::const_iterator parent = indexes.find( parentId );
            if ( parent != indexes.end() && (*parent).second < i )
            {
                SItem& parentItem = m_items[ (*parent).second ];
                parentItem.hasChildren = true;
                if ( m_treeMode )
                {
                    item.depth = parentItem.depth + 1;
                    item.visible = parentItem.visible && parentItem.expanded;
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::MakeRow( SItem& item, UInt32 serial )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    GUI::CWidget* rows = GetWidget( "Rows" );
    if ( GUCEF_NULL == context || GUCEF_NULL == rows )
        return;

    const CORE::CString suffix = CORE::UInt32ToString( serial );
    item.row = context->CreateWidget( "Button", "Row_" + suffix, rows );
    if ( GUCEF_NULL == item.row )
        return;
    item.row->SetBoolProperty( GUI::EWidgetProperty_Focusable, true );
    item.row->SetBoolProperty( GUI::EWidgetProperty_Visible, false );

    item.icon = context->CreateWidget( "ImageFrame", "Icon", item.row );
    item.name = context->CreateWidget( "Label", "Name", item.row );
    item.badgeBox = context->CreateWidget( "Panel", "BadgeBox", item.row );
    item.expander = context->CreateWidget( "Button", "Expander", item.row );
    item.progress = context->CreateWidget( "ProgressBar", "Progress", item.row );
    item.ring = context->CreateWidget( "Panel", "FocusRing", item.row );
    if ( GUCEF_NULL != item.badgeBox )
        item.badgeText = context->CreateWidget( "Label", "BadgeText", item.badgeBox );

    if ( GUCEF_NULL != item.icon )
    {
        item.icon->SetBoolProperty( GUI::EWidgetProperty_InputTransparent, true );
        item.icon->SetColourProperty( GUI::EWidgetProperty_BackgroundColour, IconBackground );
        item.icon->SetProperty( GUI::EWidgetProperty_ScaleMode, "Fit" );
    }
    if ( GUCEF_NULL != item.name )
    {
        item.name->SetBoolProperty( GUI::EWidgetProperty_InputTransparent, true );
        item.name->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
        item.name->SetProperty( GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    }
    if ( GUCEF_NULL != item.badgeBox )
    {
        item.badgeBox->SetBoolProperty( GUI::EWidgetProperty_InputTransparent, true );
        item.badgeBox->SetColourProperty( GUI::EWidgetProperty_BorderColour, GUI::CColour( 0, 0, 0, 0 ) );
    }
    if ( GUCEF_NULL != item.badgeText )
    {
        item.badgeText->SetBoolProperty( GUI::EWidgetProperty_InputTransparent, true );
        item.badgeText->SetProperty( GUI::EWidgetProperty_HTextAlign, "Center" );
        item.badgeText->SetProperty( GUI::EWidgetProperty_VTextAlign, "Center" );
        item.badgeText->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
        item.badgeText->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    }
    if ( GUCEF_NULL != item.expander )
    {
        item.expander->SetBoolProperty( GUI::EWidgetProperty_Focusable, false );
        item.expander->SetBoolProperty( GUI::EWidgetProperty_Visible, false );
    }
    if ( GUCEF_NULL != item.progress )
    {
        item.progress->SetBoolProperty( GUI::EWidgetProperty_InputTransparent, true );
        item.progress->SetFloatProperty( GUI::EWidgetProperty_Min, 0.0f );
        item.progress->SetFloatProperty( GUI::EWidgetProperty_Max, 100.0f );
        item.progress->SetBoolProperty( GUI::EWidgetProperty_Visible, false );
    }
    if ( GUCEF_NULL != item.ring )
    {
        item.ring->SetBoolProperty( GUI::EWidgetProperty_InputTransparent, true );
        item.ring->SetColourProperty( GUI::EWidgetProperty_BackgroundColour, GUI::CColour( 0, 0, 0, 0 ) );
        item.ring->SetProperty( GUI::EWidgetProperty_BorderWidth, "2" );
        item.ring->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
        item.ring->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
        item.ring->SetBoolProperty( GUI::EWidgetProperty_Visible, false );
    }

    TEventCallback activated( this, &CProductListForm::OnRowActivated );
    SubscribeTo( item.row, GUI::CWidget::ActivatedEvent, activated );
    TEventCallback interaction( this, &CProductListForm::OnRowInteraction );
    SubscribeTo( item.row, GUI::CWidget::MouseFocusReceivedEvent, interaction );
    SubscribeTo( item.row, GUI::CWidget::MouseFocusLostEvent, interaction );
    SubscribeTo( item.row, GUI::CWidget::KeyboardFocusReceivedEvent, interaction );
    SubscribeTo( item.row, GUI::CWidget::KeyboardFocusLostEvent, interaction );
    TEventCallback navigation( this, &CProductListForm::OnRowNavigation );
    SubscribeTo( item.row, GUI::CWidget::NavigationEvent, navigation );
    if ( GUCEF_NULL != item.expander )
    {
        TEventCallback expanderActivated( this, &CProductListForm::OnExpanderActivated );
        SubscribeTo( item.expander, GUI::CWidget::ActivatedEvent, expanderActivated );
    }
    ++m_rowCreateCount;
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::DestroyRow( SItem& item )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != item.row && GUCEF_NULL != context )
    {
        UnsubscribeFrom( item.row );
        if ( GUCEF_NULL != item.expander )
            UnsubscribeFrom( item.expander );
        context->DestroyWidget( item.row );
        ++m_rowRemoveCount;
    }
    item.row = GUCEF_NULL;
    item.ring = GUCEF_NULL;
    item.icon = GUCEF_NULL;
    item.name = GUCEF_NULL;
    item.badgeBox = GUCEF_NULL;
    item.badgeText = GUCEF_NULL;
    item.expander = GUCEF_NULL;
    item.progress = GUCEF_NULL;
    item.placedPosition.Clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductListForm::GetRowTooltipFor( const SItem& item ) const
{GUCEF_TRACE;

    const CProductTexts& texts = CPRODMANGuiGlobal::Instance()->GetTexts();
    const CORE::CString name = item.status.GetName().IsNULLOrEmpty() ? item.status.GetProductId() : item.status.GetName();
    return name + "\n" + GetBadgeText( item.badge, texts );
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::ApplyRow( SItem& item )
{GUCEF_TRACE;

    if ( GUCEF_NULL == item.row )
        return;
    const CProductTexts& texts = CPRODMANGuiGlobal::Instance()->GetTexts();
    const bool rail = STYLE_RAIL == m_style;
    const CORE::CString name = item.status.GetName().IsNULLOrEmpty() ? item.status.GetProductId() : item.status.GetName();
    item.badge = ComputeBadge( item.status );
    const GUI::CColour badgeColour = GetBadgeColour( item.badge );
    const CORE::CString badgeWord = GetBadgeText( item.badge, texts );
    const CORE::CString badgeShown = rail ? CORE::CString( GetBadgeSymbol( item.badge ) ) : badgeWord;

    // the row: no text of its own, the name and the state are its tooltip (the rail has no room for them)
    item.row->SetProperty( GUI::EWidgetProperty_Text, CORE::CString::Empty );
    item.row->SetProperty( GUI::EWidgetProperty_Tooltip, name + "\n" + badgeWord );

    const Int32 depthShift = m_treeMode ? item.depth * m_indentStep : 0;
    const Int32 expanderSize = m_lineHeight + 2 > 18 ? m_lineHeight + 2 : 18;
    const Int32 badgeHeight = m_lineHeight + 4;
    Int32 badgeWidth = TextWidth( item.badgeText, badgeShown ) + 16;
    if ( badgeWidth < badgeHeight )
        badgeWidth = badgeHeight;
    Int32 strip = m_lineHeight / 3 > 4 ? m_lineHeight / 3 : 4;

    // the expander
    const bool showExpander = m_treeMode && item.hasChildren;
    if ( GUCEF_NULL != item.expander )
    {
        item.expander->SetBoolProperty( GUI::EWidgetProperty_Visible, showExpander );
        item.expander->SetProperty( GUI::EWidgetProperty_Text, item.expanded ? "-" : "+" );
        item.expander->SetProperty( GUI::EWidgetProperty_Tooltip, texts.Format( item.expanded ? CProductTexts::TEXT_COLLAPSE : CProductTexts::TEXT_EXPAND, name ) );
        item.expander->SetProperty( GUI::EWidgetProperty_Position, rail ? CORE::CString( "0,2 0,2" ) : "0," + Pixels( 4 + depthShift ) + " 0.5," + Pixels( -expanderSize / 2 ) );
        item.expander->SetProperty( GUI::EWidgetProperty_Size, "0," + Pixels( expanderSize ) + " 0," + Pixels( expanderSize ) );
    }

    // the icon
    if ( GUCEF_NULL != item.icon )
    {
        if ( rail )
            item.icon->SetProperty( GUI::EWidgetProperty_Position, "0.5," + Pixels( -m_iconSize / 2 + depthShift / 2 ) + " 0.5," + Pixels( -m_iconSize / 2 ) );
        else
            item.icon->SetProperty( GUI::EWidgetProperty_Position, "0," + Pixels( 8 + expanderSize + depthShift ) + " 0.5," + Pixels( -m_iconSize / 2 ) );
        item.icon->SetProperty( GUI::EWidgetProperty_Size, "0," + Pixels( m_iconSize ) + " 0," + Pixels( m_iconSize ) );
        const CORE::CString iconPath = IconPathFor( item );
        if ( !iconPath.IsNULLOrEmpty() )
            item.icon->SetProperty( GUI::EWidgetProperty_Image, iconPath );
    }

    // the name
    const Int32 nameLeft = 12 + expanderSize + m_iconSize + depthShift;
    if ( GUCEF_NULL != item.name )
    {
        item.name->SetBoolProperty( GUI::EWidgetProperty_Visible, !rail );
        item.name->SetProperty( GUI::EWidgetProperty_Text, name );
        item.name->SetProperty( GUI::EWidgetProperty_Position, "0," + Pixels( nameLeft ) + " 0,0" );
        item.name->SetProperty( GUI::EWidgetProperty_Size, "1," + Pixels( -( nameLeft + badgeWidth + 16 ) ) + " 1,0" );
    }

    // the badge: a pill at the right of the row, in the rail a small one on the corner of the icon
    if ( GUCEF_NULL != item.badgeBox && GUCEF_NULL != item.badgeText )
    {
        item.badgeBox->SetColourProperty( GUI::EWidgetProperty_BackgroundColour, badgeColour );
        item.badgeText->SetProperty( GUI::EWidgetProperty_Text, badgeShown );
        item.badgeText->SetColourProperty( GUI::EWidgetProperty_TextColour, CAccentColour::GetReadableTextColour( badgeColour ) );
        item.badgeBox->SetBoolProperty( GUI::EWidgetProperty_Visible, !badgeShown.IsNULLOrEmpty() );
        if ( rail )
        {
            item.badgeBox->SetProperty( GUI::EWidgetProperty_Position, "0.5," + Pixels( m_iconSize / 2 - badgeWidth + 6 + depthShift / 2 ) + " 0.5," + Pixels( m_iconSize / 2 - badgeHeight + 4 ) );
        }
        else
        {
            item.badgeBox->SetProperty( GUI::EWidgetProperty_Position, "1," + Pixels( -( badgeWidth + 8 ) ) + " 0.5," + Pixels( -badgeHeight / 2 ) );
        }
        item.badgeBox->SetProperty( GUI::EWidgetProperty_Size, "0," + Pixels( badgeWidth ) + " 0," + Pixels( badgeHeight ) );
    }

    // the progress of a product that transfers, along the lower edge of the row
    if ( GUCEF_NULL != item.progress )
    {
        const bool busy = item.status.IsBusy();
        item.progress->SetBoolProperty( GUI::EWidgetProperty_Visible, busy );
        item.progress->SetFloatProperty( GUI::EWidgetProperty_Value, busy ? item.status.GetProgress() * 100.0f : 0.0f );
        const Int32 progressLeft = rail ? 8 : nameLeft;
        item.progress->SetProperty( GUI::EWidgetProperty_Position, "0," + Pixels( progressLeft ) + " 1," + Pixels( -( strip + 3 ) ) );
        item.progress->SetProperty( GUI::EWidgetProperty_Size, "1," + Pixels( -( progressLeft + 8 ) ) + " 0," + Pixels( strip ) );
    }

    ApplyRowColours( item );
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::ApplyRowColours( SItem& item )
{GUCEF_TRACE;

    if ( GUCEF_NULL == item.row )
        return;
    const bool selected = IsSelected( item );
    const bool hovered = !m_hoveredId.IsNULLOrEmpty() && item.status.GetProductId() == m_hoveredId;
    const GUI::CColour background = selected ? ( hovered ? RowSelectedHover : RowSelected ) : ( hovered ? RowHover : RowNormal );
    const GUI::CColour text = CAccentColour::GetReadableTextColour( background );

    item.row->SetColourProperty( GUI::EWidgetProperty_BackgroundColour, background );
    item.row->SetColourProperty( GUI::EWidgetProperty_BorderColour, CAccentColour::Mix( background, text, 0.15f ) );
    item.row->SetColourProperty( GUI::EWidgetProperty_TextColour, text );
    if ( GUCEF_NULL != item.name )
        item.name->SetColourProperty( GUI::EWidgetProperty_TextColour, text );
    if ( GUCEF_NULL != item.expander )
    {
        item.expander->SetColourProperty( GUI::EWidgetProperty_TextColour, text );
        item.expander->SetColourProperty( GUI::EWidgetProperty_BackgroundColour, CAccentColour::Mix( background, text, 0.12f ) );
        item.expander->SetColourProperty( GUI::EWidgetProperty_BorderColour, CAccentColour::Mix( background, text, 0.3f ) );
    }
    if ( GUCEF_NULL != item.ring )
    {
        item.ring->SetColourProperty( GUI::EWidgetProperty_BorderColour, CAccentColour::GetFocusRingColour( background ) );
        item.ring->SetBoolProperty( GUI::EWidgetProperty_Visible, !m_focusedId.IsNULLOrEmpty() && item.status.GetProductId() == m_focusedId );
    }
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::PlaceRow( SItem& item, Int32 y )
{GUCEF_TRACE;

    if ( GUCEF_NULL == item.row )
        return;
    const CORE::CString position = "0,0 0," + Pixels( y ) + "|" + Pixels( m_rowHeight );
    if ( !item.placedPosition.IsNULLOrEmpty() && item.placedPosition == position )
        return;
    item.placedPosition = position;
    item.row->SetProperty( GUI::EWidgetProperty_Position, "0,0 0," + Pixels( y ) );
    item.row->SetProperty( GUI::EWidgetProperty_Size, "1,0 0," + Pixels( m_rowHeight - 2 ) );
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::Arrange( void )
{GUCEF_TRACE;

    if ( !m_layoutLoaded || GUCEF_NULL == GetRootWidget() )
        return;

    const Int32 fontBefore = m_fontLineHeight;
    const Int32 rowBefore = m_rowHeight;
    UpdateMetrics();
    const bool metricsChanged = fontBefore != m_fontLineHeight || rowBefore != m_rowHeight;

    // children that gained or lost their first child need a different expander
    GUCEF::vector< bool > hadChildren;
    GUCEF::vector< Int32 > hadDepth;
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
    {
        hadChildren.push_back( m_items[ i ].hasChildren );
        hadDepth.push_back( m_items[ i ].depth );
    }
    ComputeTreeState();

    Int32 y = 0;
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
    {
        SItem& item = m_items[ i ];
        if ( item.visible )
        {
            bool created = false;
            if ( GUCEF_NULL == item.row )
            {
                MakeRow( item, m_serial++ );
                created = true;
            }
            if ( GUCEF_NULL == item.row )
                continue;
            if ( created || metricsChanged || hadChildren[ i ] != item.hasChildren || hadDepth[ i ] != item.depth )
                ApplyRow( item );
            PlaceRow( item, y );
            item.row->SetBoolProperty( GUI::EWidgetProperty_Visible, true );
            y += m_rowHeight;
        }
        else
        if ( GUCEF_NULL != item.row )
            item.row->SetBoolProperty( GUI::EWidgetProperty_Visible, false );
    }

    GUI::CWidget* empty = GetWidget( "Empty" );
    if ( GUCEF_NULL != empty )
    {
        empty->SetProperty( GUI::EWidgetProperty_Text, CPRODMANGuiGlobal::Instance()->GetTexts().Get( CProductTexts::TEXT_LIST_EMPTY ) );
        empty->SetBoolProperty( GUI::EWidgetProperty_Visible, m_items.empty() );
    }
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::SetProducts( const PRODMAN::CProductStatus::TVector& statuses )
{GUCEF_TRACE;

    // the order: the products in the order they came, the children together below their parent
    GUCEF::map< CORE::CString, UInt32 > indexes;
    for ( UInt32 i=0; i<(UInt32) statuses.size(); ++i )
        indexes[ statuses[ i ].GetProductId() ] = i;
    GUCEF::vector< GUCEF::vector< UInt32 > > children( statuses.size() );
    GUCEF::vector< UInt32 > roots;
    for ( UInt32 i=0; i<(UInt32) statuses.size(); ++i )
    {
        const CORE::CString& parentId = statuses[ i ].GetParentId();
        GUCEF::map< CORE::CString, UInt32 >::const_iterator parent = parentId.IsNULLOrEmpty() ? indexes.end() : indexes.find( parentId );
        if ( parent != indexes.end() && (*parent).second != i )
            children[ (*parent).second ].push_back( i );
        else
            roots.push_back( i );
    }
    GUCEF::vector< UInt32 > order;
    GUCEF::vector< UInt32 > stack;
    for ( UInt32 r=0; r<(UInt32) roots.size(); ++r )
    {
        stack.push_back( roots[ r ] );
        while ( !stack.empty() )
        {
            const UInt32 current = stack.back();
            stack.pop_back();
            order.push_back( current );
            for ( Int32 c = (Int32) children[ current ].size() - 1; c >= 0; --c )
                stack.push_back( children[ current ][ c ] );
        }
    }
    // a cycle of parents leaves products out of the walk: they are shown as roots rather than lost
    if ( order.size() < statuses.size() )
    {
        GUCEF::vector< bool > seen( statuses.size(), false );
        for ( UInt32 i=0; i<(UInt32) order.size(); ++i )
            seen[ order[ i ] ] = true;
        for ( UInt32 i=0; i<(UInt32) statuses.size(); ++i )
            if ( !seen[ i ] )
                order.push_back( i );
    }

    // reconcile: the rows of products that stay are kept
    TItemVector next;
    next.reserve( order.size() );
    for ( UInt32 o=0; o<(UInt32) order.size(); ++o )
    {
        const TStatus& status = statuses[ order[ o ] ];
        const Int32 old = FindItem( status.GetProductId() );
        if ( old >= 0 )
        {
            SItem item = m_items[ old ];
            const bool changed = !( item.status == status );
            item.status = status;
            if ( changed && GUCEF_NULL != item.row )
            {
                item.badge = ComputeBadge( item.status );
                m_items[ old ] = item;
                ApplyRow( m_items[ old ] );
                ++m_rowUpdateCount;
                item = m_items[ old ];
            }
            next.push_back( item );
        }
        else
        {
            SItem item;
            item.status = status;
            item.badge = ComputeBadge( status );
            next.push_back( item );
        }
    }
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
    {
        bool kept = false;
        for ( UInt32 n=0; n<(UInt32) next.size() && !kept; ++n )
            kept = next[ n ].status.GetProductId() == m_items[ i ].status.GetProductId();
        if ( !kept )
            DestroyRow( m_items[ i ] );
    }
    m_items = next;
    RefreshFeedIcons();

    const bool selectionGone = !m_selectedId.IsNULLOrEmpty() && FindItem( m_selectedId ) < 0;
    if ( !m_hoveredId.IsNULLOrEmpty() && FindItem( m_hoveredId ) < 0 )
        m_hoveredId.Clear();
    if ( !m_focusedId.IsNULLOrEmpty() && FindItem( m_focusedId ) < 0 )
        m_focusedId.Clear();
    Arrange();
    if ( selectionGone )
    {
        m_selectedId.Clear();
        CORE::TCloneableString data;
        NotifyObservers( SelectionChangedEvent, &data );
    }
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::UpdateStatus( const PRODMAN::CProductStatus& status )
{GUCEF_TRACE;

    if ( status.GetProductId().IsNULLOrEmpty() )
        return false;
    const Int32 index = FindItem( status.GetProductId() );
    if ( index >= 0 && SameText( m_items[ index ].status.GetParentId(), status.GetParentId() ) )
    {
        SItem& item = m_items[ index ];
        if ( item.status == status )
            return false;
        item.status = status;
        item.badge = ComputeBadge( status );
        ApplyRow( item );
        ++m_rowUpdateCount;
        return true;
    }

    // a product that came, or moved below another parent: the order is made again, the other rows stay
    TStatus::TVector statuses;
    bool placed = false;
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
    {
        if ( (Int32) i == index )
            continue;
        statuses.push_back( m_items[ i ].status );
    }
    if ( !status.GetParentId().IsNULLOrEmpty() )
    {
        // after the last product of the family of the parent
        Int32 insertAt = -1;
        for ( UInt32 i=0; i<(UInt32) statuses.size(); ++i )
        {
            if ( statuses[ i ].GetProductId() == status.GetParentId() || statuses[ i ].GetParentId() == status.GetParentId() )
                insertAt = (Int32) i + 1;
        }
        if ( insertAt >= 0 )
        {
            statuses.insert( statuses.begin() + insertAt, status );
            placed = true;
        }
    }
    if ( !placed )
    {
        if ( index >= 0 && (UInt32) index <= (UInt32) statuses.size() )
            statuses.insert( statuses.begin() + index, status );
        else
            statuses.push_back( status );
    }
    SetProducts( statuses );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::RemoveProduct( const CORE::CString& productId )
{GUCEF_TRACE;

    if ( FindItem( productId ) < 0 )
        return false;

    // the product and what hangs below it
    CORE::CString::StringSet gone;
    gone.insert( productId );
    bool grew = true;
    while ( grew )
    {
        grew = false;
        for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
        {
            const CORE::CString& parentId = m_items[ i ].status.GetParentId();
            if ( !parentId.IsNULLOrEmpty() && gone.find( parentId ) != gone.end() && gone.find( m_items[ i ].status.GetProductId() ) == gone.end() )
            {
                gone.insert( m_items[ i ].status.GetProductId() );
                grew = true;
            }
        }
    }
    TStatus::TVector statuses;
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
        if ( gone.find( m_items[ i ].status.GetProductId() ) == gone.end() )
            statuses.push_back( m_items[ i ].status );
    SetProducts( statuses );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::Clear( void )
{GUCEF_TRACE;

    SetProducts( TStatus::TVector() );
}

/*-------------------------------------------------------------------------*/

UInt32
CProductListForm::GetProductCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_items.size();
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::HasProduct( const CORE::CString& productId ) const
{GUCEF_TRACE;

    return FindItem( productId ) >= 0;
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::GetProductStatus( const CORE::CString& productId, PRODMAN::CProductStatus& status ) const
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    if ( index < 0 )
        return false;
    status = m_items[ index ].status;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CProductListForm::GetVisibleProductCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
        if ( m_items[ i ].visible )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductListForm::GetVisibleProductId( UInt32 index ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
    {
        if ( m_items[ i ].visible )
        {
            if ( count == index )
                return m_items[ i ].status.GetProductId();
            ++count;
        }
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::SetIconPath( const CORE::CString& productId, const CORE::CString& imageNameOrPath )
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    if ( index < 0 )
        return;
    SItem& item = m_items[ index ];
    item.iconPath = imageNameOrPath;
    if ( GUCEF_NULL != item.icon && !IconPathFor( item ).IsNULLOrEmpty() )
        item.icon->SetProperty( GUI::EWidgetProperty_Image, IconPathFor( item ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductListForm::GetIconPath( const CORE::CString& productId ) const
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    return index >= 0 ? IconPathFor( m_items[ index ] ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::RefreshFeedIcons( void )
{GUCEF_TRACE;

    PRODMAN::CIContentFeed* feed = m_feed.GetPointerAlways();
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
    {
        SItem& item = m_items[ i ];
        CORE::CString path;
        PRODMAN::CContentProductArt art;
        if ( GUCEF_NULL != feed && feed->GetProductArt( item.status.GetProductId(), art ) && !art.GetIconPath().IsNULLOrEmpty() )
            path = m_feedIconBase.IsNULLOrEmpty() ? art.GetIconPath() : m_feedIconBase + "/" + art.GetIconPath();
        if ( !SameText( path, item.feedIconPath ) )
        {
            item.feedIconPath = path;
            if ( GUCEF_NULL != item.icon && item.iconPath.IsNULLOrEmpty() && !path.IsNULLOrEmpty() )
                item.icon->SetProperty( GUI::EWidgetProperty_Image, path );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::SetContentFeed( const PRODMAN::CContentFeedPtr& feed, const CORE::CString& iconBasePath )
{GUCEF_TRACE;

    PRODMAN::CIContentFeed* old = m_feed.GetPointerAlways();
    if ( GUCEF_NULL != old )
        UnsubscribeFrom( old );
    m_feed = feed;
    m_feedIconBase = iconBasePath;
    PRODMAN::CIContentFeed* current = m_feed.GetPointerAlways();
    if ( GUCEF_NULL != current )
    {
        TEventCallback callback( this, &CProductListForm::OnContentChanged );
        SubscribeTo( current, PRODMAN::CIContentFeed::ContentChangedEvent, callback );
    }
    RefreshFeedIcons();
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::OnContentChanged( CORE::CNotifier* notifier    ,
                                    const CORE::CEvent& eventId  ,
                                    CORE::CICloneable* eventData )
{GUCEF_TRACE;

    RefreshFeedIcons();
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::SetStyle( TStyle style )
{GUCEF_TRACE;

    if ( style == m_style )
        return;
    m_style = style;
    m_fontLineHeight = 0;
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
        m_items[ i ].placedPosition.Clear();
    UpdateMetrics();
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
    {
        ApplyRow( m_items[ i ] );
        ++m_rowUpdateCount;
    }
    Arrange();
}

/*-------------------------------------------------------------------------*/

CProductListForm::TStyle
CProductListForm::GetStyle( void ) const
{GUCEF_TRACE;

    return m_style;
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::SetTreeMode( bool tree )
{GUCEF_TRACE;

    if ( tree == m_treeMode )
        return;
    m_treeMode = tree;
    ComputeTreeState();
    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
        if ( GUCEF_NULL != m_items[ i ].row )
        {
            ApplyRow( m_items[ i ] );
            ++m_rowUpdateCount;
        }
    Arrange();
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::GetTreeMode( void ) const
{GUCEF_TRACE;

    return m_treeMode;
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::SetSelectOnFocus( bool selectOnFocus )
{GUCEF_TRACE;

    m_selectOnFocus = selectOnFocus;
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::GetSelectOnFocus( void ) const
{GUCEF_TRACE;

    return m_selectOnFocus;
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::SetExpanded( const CORE::CString& productId, bool expanded )
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    if ( index < 0 || !m_items[ index ].hasChildren )
        return false;
    SItem& item = m_items[ index ];
    if ( item.expanded == expanded )
        return true;
    item.expanded = expanded;
    if ( GUCEF_NULL != item.row )
    {
        ApplyRow( item );
        ++m_rowUpdateCount;
    }

    // a row that is hidden now cannot keep the focus or the pointer
    Arrange();
    if ( !expanded && !m_focusedId.IsNULLOrEmpty() )
    {
        const Int32 focused = FindItem( m_focusedId );
        if ( focused >= 0 && !m_items[ focused ].visible )
        {
            m_focusedId.Clear();
            if ( GUCEF_NULL != item.row )
                item.row->SetFocus();
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::IsExpanded( const CORE::CString& productId ) const
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    return index >= 0 && m_items[ index ].expanded;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductListForm::GetSelectedProductId( void ) const
{GUCEF_TRACE;

    return m_selectedId;
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::SelectItem( Int32 index, bool notify )
{GUCEF_TRACE;

    if ( index < 0 || (UInt32) index >= (UInt32) m_items.size() )
        return false;
    const CORE::CString id = m_items[ index ].status.GetProductId();
    if ( !m_selectedId.IsNULLOrEmpty() && m_selectedId == id )
        return true;
    const CORE::CString previous = m_selectedId;
    m_selectedId = id;
    const Int32 previousIndex = FindItem( previous );
    if ( previousIndex >= 0 )
        ApplyRowColours( m_items[ previousIndex ] );
    ApplyRowColours( m_items[ index ] );
    if ( notify )
    {
        CORE::TCloneableString data( id );
        NotifyObservers( SelectionChangedEvent, &data );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::SelectProduct( const CORE::CString& productId )
{GUCEF_TRACE;

    if ( productId.IsNULLOrEmpty() )
    {
        if ( m_selectedId.IsNULLOrEmpty() )
            return true;
        const Int32 previousIndex = FindItem( m_selectedId );
        m_selectedId.Clear();
        if ( previousIndex >= 0 )
            ApplyRowColours( m_items[ previousIndex ] );
        CORE::TCloneableString data;
        NotifyObservers( SelectionChangedEvent, &data );
        return true;
    }
    Int32 index = FindItem( productId );
    if ( index < 0 )
        return false;

    // the parents are opened so the product is in view
    CORE::CString parentId = m_items[ index ].status.GetParentId();
    while ( m_treeMode && !parentId.IsNULLOrEmpty() )
    {
        const Int32 parentIndex = FindItem( parentId );
        if ( parentIndex < 0 )
            break;
        if ( !m_items[ parentIndex ].expanded )
            SetExpanded( parentId, true );
        parentId = m_items[ parentIndex ].status.GetParentId();
    }
    index = FindItem( productId );
    if ( !SelectItem( index, true ) )
        return false;

    // into view
    GUI::CScrollPanel* rows = GUI::CWidget::ToScrollPanel( GetWidget( "Rows" ) );
    if ( GUCEF_NULL != rows )
    {
        Int32 y = 0;
        for ( Int32 i=0; i<index; ++i )
            if ( m_items[ i ].visible )
                y += m_rowHeight;
        const Int32 top = rows->GetScrollPosition();
        const Int32 viewport = rows->GetViewportHeight();
        if ( y < top )
            rows->SetScrollPosition( y );
        else
        if ( viewport > 0 && y + m_rowHeight > top + viewport )
            rows->SetScrollPosition( y + m_rowHeight - viewport );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::OnRowActivated( CORE::CNotifier* notifier    ,
                                  const CORE::CEvent& eventId  ,
                                  CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const Int32 index = FindItemByWidget( notifier );
    if ( index < 0 )
        return;
    const CORE::CString id = m_items[ index ].status.GetProductId();
    SelectItem( index, true );
    CORE::TCloneableString data( id );
    NotifyObservers( ProductActivatedEvent, &data );
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::OnExpanderActivated( CORE::CNotifier* notifier    ,
                                       const CORE::CEvent& eventId  ,
                                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const Int32 index = FindItemByWidget( notifier );
    if ( index < 0 )
        return;
    const CORE::CString id = m_items[ index ].status.GetProductId();
    SetExpanded( id, !m_items[ index ].expanded );
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::OnRowInteraction( CORE::CNotifier* notifier    ,
                                    const CORE::CEvent& eventId  ,
                                    CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const Int32 index = FindItemByWidget( notifier );
    if ( index < 0 )
        return;
    const CORE::CString id = m_items[ index ].status.GetProductId();

    if ( eventId == GUI::CWidget::MouseFocusReceivedEvent )
    {
        const Int32 previous = FindItem( m_hoveredId );
        m_hoveredId = id;
        if ( previous >= 0 )
            ApplyRowColours( m_items[ previous ] );
    }
    else
    if ( eventId == GUI::CWidget::MouseFocusLostEvent )
    {
        if ( !m_hoveredId.IsNULLOrEmpty() && m_hoveredId == id )
            m_hoveredId.Clear();
    }
    else
    if ( eventId == GUI::CWidget::KeyboardFocusReceivedEvent )
    {
        const Int32 previous = FindItem( m_focusedId );
        m_focusedId = id;
        if ( previous >= 0 )
            ApplyRowColours( m_items[ previous ] );
        if ( m_selectOnFocus )
            SelectItem( index, true );
    }
    else
    if ( eventId == GUI::CWidget::KeyboardFocusLostEvent )
    {
        if ( !m_focusedId.IsNULLOrEmpty() && m_focusedId == id )
            m_focusedId.Clear();
    }
    ApplyRowColours( m_items[ index ] );
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::OnRowNavigation( CORE::CNotifier* notifier    ,
                                   const CORE::CEvent& eventId  ,
                                   CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == eventData || !m_treeMode )
        return;
    GUI::CNavigationEventData* navigation = static_cast< GUI::CNavigationEventData* >( eventData );
    if ( GUI::EVENTPHASE_TUNNEL == navigation->phase || navigation->handled )
        return;
    const Int32 index = FindItemByWidget( notifier );
    if ( index < 0 )
        return;
    const CORE::CString id = m_items[ index ].status.GetProductId();

    if ( GUI::NAVIGATION_RIGHT == navigation->direction && m_items[ index ].hasChildren && !m_items[ index ].expanded )
    {
        navigation->handled = true;
        SetExpanded( id, true );
    }
    else
    if ( GUI::NAVIGATION_LEFT == navigation->direction )
    {
        if ( m_items[ index ].hasChildren && m_items[ index ].expanded )
        {
            navigation->handled = true;
            SetExpanded( id, false );
        }
        else
        if ( !m_items[ index ].status.GetParentId().IsNULLOrEmpty() )
        {
            const Int32 parentIndex = FindItem( m_items[ index ].status.GetParentId() );
            if ( parentIndex >= 0 && GUCEF_NULL != m_items[ parentIndex ].row )
            {
                navigation->handled = true;
                m_items[ parentIndex ].row->SetFocus();
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::SetProductManager( PRODMAN::CProductManager* manager )
{GUCEF_TRACE;

    if ( manager == m_manager )
        return;
    if ( GUCEF_NULL != m_manager )
        UnsubscribeFrom( m_manager );
    m_manager = manager;
    if ( GUCEF_NULL != m_manager )
    {
        TEventCallback statusCallback( this, &CProductListForm::OnProductStatusChanged );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductStatusChangedEvent, statusCallback );
        TEventCallback listCallback( this, &CProductListForm::OnProductListChanged );
        SubscribeTo( m_manager, PRODMAN::CProductManager::ProductListChangedEvent, listCallback );
    }
    PullProducts();
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductManager*
CProductListForm::GetProductManager( void ) const
{GUCEF_TRACE;

    return m_manager;
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::PullProducts( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_manager )
        return;
    TStatus::TVector statuses;
    m_manager->GetAllStatus( statuses );
    SetProducts( statuses );
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::OnProductStatusChanged( CORE::CNotifier* notifier    ,
                                          const CORE::CEvent& eventId  ,
                                          CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_manager || GUCEF_NULL == eventData )
        return;
    const CORE::CString id = static_cast< CORE::TCloneableString* >( eventData )->GetData();
    if ( id.IsNULLOrEmpty() )
        return;
    TStatus status;
    if ( m_manager->GetStatus( id, status ) )
        UpdateStatus( status );
    else
        RemoveProduct( id );
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::OnProductListChanged( CORE::CNotifier* notifier    ,
                                        const CORE::CEvent& eventId  ,
                                        CORE::CICloneable* eventData )
{GUCEF_TRACE;

    PullProducts();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductListForm::GetBadgeShownText( const CORE::CString& productId )
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    if ( index < 0 || GUCEF_NULL == m_items[ index ].badgeText )
        return CORE::CString::Empty;
    return m_items[ index ].badgeText->GetProperty( GUI::EWidgetProperty_Text );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductListForm::GetNameShownText( const CORE::CString& productId )
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    if ( index < 0 || GUCEF_NULL == m_items[ index ].name )
        return CORE::CString::Empty;
    return m_items[ index ].name->GetProperty( GUI::EWidgetProperty_Text );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductListForm::GetRowTooltip( const CORE::CString& productId )
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    if ( index < 0 || GUCEF_NULL == m_items[ index ].row )
        return CORE::CString::Empty;
    return m_items[ index ].row->GetProperty( GUI::EWidgetProperty_Tooltip );
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
CProductListForm::GetRowWidget( const CORE::CString& productId )
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    return index >= 0 && m_items[ index ].visible ? m_items[ index ].row : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::IsRowShown( const CORE::CString& productId )
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    return index >= 0 && GUCEF_NULL != m_items[ index ].row && m_items[ index ].row->GetBoolProperty( GUI::EWidgetProperty_Visible );
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::IsProgressShown( const CORE::CString& productId )
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    return index >= 0 && GUCEF_NULL != m_items[ index ].progress && m_items[ index ].progress->GetBoolProperty( GUI::EWidgetProperty_Visible );
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::IsEmptyStateShown( void )
{GUCEF_TRACE;

    GUI::CWidget* empty = GetWidget( "Empty" );
    return GUCEF_NULL != empty && empty->GetBoolProperty( GUI::EWidgetProperty_Visible );
}

/*-------------------------------------------------------------------------*/

bool
CProductListForm::IsFocusRingShown( const CORE::CString& productId )
{GUCEF_TRACE;

    const Int32 index = FindItem( productId );
    return index >= 0 && GUCEF_NULL != m_items[ index ].ring && m_items[ index ].ring->GetBoolProperty( GUI::EWidgetProperty_Visible );
}

/*-------------------------------------------------------------------------*/

UInt32
CProductListForm::GetRowCreateCount( void ) const
{GUCEF_TRACE;

    return m_rowCreateCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CProductListForm::GetRowUpdateCount( void ) const
{GUCEF_TRACE;

    return m_rowUpdateCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CProductListForm::GetRowRemoveCount( void ) const
{GUCEF_TRACE;

    return m_rowRemoveCount;
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::SubscribeToTexts( void )
{GUCEF_TRACE;

    // the forms show their texts again when the language changes or texts are loaded
    GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
    TEventCallback callback( this, &CProductListForm::OnTextsChanged );
    SubscribeTo( &strings, GUI::CLocalizedStrings::LanguageChangedEvent, callback );
    SubscribeTo( &strings, GUI::CLocalizedStrings::TextsChangedEvent, callback );
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::OnTextsChanged( CORE::CNotifier* notifier    ,
                                  const CORE::CEvent& eventId  ,
                                  CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_items.size(); ++i )
    {
        if ( GUCEF_NULL != m_items[ i ].row )
            ApplyRow( m_items[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CProductListForm::OnNotify( CORE::CNotifier* notifier    ,
                            const CORE::CEvent& eventId  ,
                            CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CORE::CNotifier::DestructionEvent == eventId && GUCEF_NULL != notifier && notifier == m_manager )
    {
        m_manager = GUCEF_NULL;
        return;
    }
    GUI::CFormEx::OnNotify( notifier, eventId, eventData );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductListForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
