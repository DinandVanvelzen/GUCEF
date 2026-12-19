/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#include "gucefGUI_CStatusStripForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CStatusStripForm::CellClickedEvent = "GUCEF::GUI::CStatusStripForm::CellClickedEvent";
const CORE::CEvent CStatusStripForm::CellActionEvent = "GUCEF::GUI::CStatusStripForm::CellActionEvent";

namespace {

CString
CellWidgetName( const CString& name )
{
    return "Cell_" + name;
}

CString
ActionWidgetName( const CString& name )
{
    return "CellAction_" + name;
}

/** The pill of a badge: light text on a dark red, readable (contrast above 4.5) on every theme */
const char* const BadgeColour = "170,40,40,255";
const char* const BadgeTextColour = "255,255,255,255";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CStatusStripForm::RegisterEvents( void )
{GUCEF_TRACE;

    CellClickedEvent.Initialize();
    CellActionEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CStatusStripForm::CStatusStripForm( void )
    : CFormEx()
    , m_cells()
    , m_activity()
    , m_laidOutWidth( 0 )
    , m_laidOutHeight( 0 )
    , m_laidOutLineHeight( 0 )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CStatusStripForm::CStatusStripForm( CIGUIContext* context )
    : CFormEx( context )
    , m_cells()
    , m_activity( context )
    , m_laidOutWidth( 0 )
    , m_laidOutHeight( 0 )
    , m_laidOutLineHeight( 0 )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CStatusStripForm::~CStatusStripForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::Build( CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = CFormLayout::AddWidgetNode( layout, "Panel", "StatusStripForm", "0,0 0,0", "1,0 1,0" );
    CFormLayout::AddWidgetNode( *root, "Panel", "Activity", "0,0 0,0", "1,0 1,0" );
    if ( !LoadLayout( layout ) )
        return false;

    CWidget* activityHost = GetWidget( "Activity" );
    if ( GUCEF_NULL == activityHost || !m_activity.Build( activityHost ) )
        return false;
    for ( UInt32 i=0; i<(UInt32) m_cells.size(); ++i )
        MakeCellWidgets( m_cells[ i ] );
    Relayout();

    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context )
    {
        TEventCallback frameCallback( this, &CStatusStripForm::OnFrameStarted );
        SubscribeTo( context, CGUIContext::FrameStartedEvent, frameCallback );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CStatusStripForm::OnFrameStarted( CORE::CNotifier* notifier    ,
                                  const CORE::CEvent& eventId  ,
                                  CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CWidget* root = GetRootWidget();
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL == root || GUCEF_NULL == context )
        return;
    const CRect rect = root->GetRect();
    if ( rect.width != m_laidOutWidth || rect.height != m_laidOutHeight ||
         context->GetLineHeight( root->GetPropertyRef( EWidgetProperty_Font ) ) != m_laidOutLineHeight )
        Relayout();
}

/*-------------------------------------------------------------------------*/

void
CStatusStripForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    CFormEx::OnPostLayoutLoad();
}

/*-------------------------------------------------------------------------*/

void
CStatusStripForm::SetActivityService( CActivityService* service )
{GUCEF_TRACE;

    m_activity.SetService( service );
}

/*-------------------------------------------------------------------------*/

CActivityIndicatorForm&
CStatusStripForm::GetActivityIndicator( void )
{GUCEF_TRACE;

    return m_activity;
}

/*-------------------------------------------------------------------------*/

Int32
CStatusStripForm::FindCell( const CString& name ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_cells.size(); ++i )
        if ( m_cells[ i ].name == name )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::IsShown( const TCell& cell )
{GUCEF_TRACE;

    return cell.visible && ( !cell.text.IsNULLOrEmpty() || !cell.badge.IsNULLOrEmpty() );
}

/*-------------------------------------------------------------------------*/

void
CStatusStripForm::MakeCellWidgets( const TCell& cell )
{GUCEF_TRACE;

    CWidget* root = GetRootWidget();
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL == root || GUCEF_NULL == context || GUCEF_NULL != GetWidget( CellWidgetName( cell.name ) ) )
        return;

    // a button that is the cell (focus, hover, activation), with its text and badge as labels the pointer goes through
    CWidget* button = context->CreateWidget( "Button", CellWidgetName( cell.name ), root );
    if ( GUCEF_NULL == button )
        return;
    CWidget* text = context->CreateWidget( "Label", "Text", button );
    if ( GUCEF_NULL != text )
    {
        text->SetBoolProperty( EWidgetProperty_InputTransparent, true );
        text->SetProperty( EWidgetProperty_VTextAlign, "Center" );
        text->SetProperty( EWidgetProperty_HTextAlign, "Center" );
        text->SetProperty( EWidgetProperty_TextOverflow, "Ellipsis" );
    }
    CWidget* badge = context->CreateWidget( "Label", "Badge", button );
    if ( GUCEF_NULL != badge )
    {
        badge->SetBoolProperty( EWidgetProperty_InputTransparent, true );
        badge->SetProperty( EWidgetProperty_VTextAlign, "Center" );
        badge->SetProperty( EWidgetProperty_HTextAlign, "Center" );
        badge->SetProperty( EWidgetProperty_BackgroundColour, BadgeColour );
        badge->SetProperty( EWidgetProperty_TextColour, BadgeTextColour );
    }
    TEventCallback callback( this, &CStatusStripForm::OnCellActivated );
    SubscribeTo( button, CWidget::ActivatedEvent, callback );
    UpdateCellWidgets( cell );
}

/*-------------------------------------------------------------------------*/

void
CStatusStripForm::UpdateCellWidgets( const TCell& cell )
{GUCEF_TRACE;

    CWidget* button = GetWidget( CellWidgetName( cell.name ) );
    if ( GUCEF_NULL == button )
        return;
    button->SetProperty( EWidgetProperty_Tooltip, cell.tooltip );
    CWidget* action = GetWidget( ActionWidgetName( cell.name ) );
    if ( GUCEF_NULL == action && !cell.action.IsNULLOrEmpty() )
    {
        // only a cell that is given an action has a button for it
        CWidget* root = GetRootWidget();
        CGUIContext* context = GetGUIContext();
        if ( GUCEF_NULL != root && GUCEF_NULL != context )
            action = context->CreateWidget( "Button", ActionWidgetName( cell.name ), root );
        if ( GUCEF_NULL != action )
        {
            action->SetVisibility( false );
            TEventCallback actionCallback( this, &CStatusStripForm::OnActionActivated );
            SubscribeTo( action, CWidget::ActivatedEvent, actionCallback );
        }
    }
    if ( GUCEF_NULL != action )
    {
        action->SetProperty( EWidgetProperty_Text, cell.action );
        action->SetProperty( EWidgetProperty_Tooltip, cell.actionTooltip );
    }
    CWidget* text = button->FindWidget( "Text" );
    if ( GUCEF_NULL != text )
        text->SetProperty( EWidgetProperty_Text, cell.text );
    CWidget* badge = button->FindWidget( "Badge" );
    if ( GUCEF_NULL != badge )
    {
        badge->SetProperty( EWidgetProperty_Text, cell.badge );
        badge->SetVisibility( !cell.badge.IsNULLOrEmpty() );
    }
}

/*-------------------------------------------------------------------------*/

void
CStatusStripForm::Relayout( void )
{GUCEF_TRACE;

    CGUIContext* context = GetGUIContext();
    CWidget* activityHost = GetWidget( "Activity" );
    if ( GUCEF_NULL == context || GUCEF_NULL == activityHost )
        return;

    // the widths of the cells shown, measured in their fonts
    GUCEF::vector< Int32 > widths( m_cells.size(), 0 );
    GUCEF::vector< Int32 > textWidths( m_cells.size(), 0 );
    GUCEF::vector< Int32 > badgeWidths( m_cells.size(), 0 );
    GUCEF::vector< Int32 > badgeHeights( m_cells.size(), 0 );
    GUCEF::vector< Int32 > actionWidths( m_cells.size(), 0 );
    Int32 total = 0;
    for ( UInt32 i=0; i<(UInt32) m_cells.size(); ++i )
    {
        const TCell& cell = m_cells[ i ];
        CWidget* button = GetWidget( CellWidgetName( cell.name ) );
        if ( GUCEF_NULL == button )
            continue;
        CWidget* action = GetWidget( ActionWidgetName( cell.name ) );
        if ( !IsShown( cell ) )
        {
            button->SetVisibility( false );
            if ( GUCEF_NULL != action )
                action->SetVisibility( false );
            continue;
        }
        CWidget* text = button->FindWidget( "Text" );
        CWidget* badge = button->FindWidget( "Badge" );
        Int32 width = 0, height = 0;
        if ( !cell.text.IsNULLOrEmpty() && GUCEF_NULL != text )
            context->MeasureText( text->GetPropertyRef( EWidgetProperty_Font ), cell.text, 0, width, height );
        textWidths[ i ] = width;
        Int32 badgeWidth = 0;
        if ( !cell.badge.IsNULLOrEmpty() && GUCEF_NULL != badge )
        {
            context->MeasureText( badge->GetPropertyRef( EWidgetProperty_Font ), cell.badge, 0, badgeWidth, height );
            badgeWidth += 2 * (Int32) BadgePadding;
            badgeHeights[ i ] = context->GetLineHeight( badge->GetPropertyRef( EWidgetProperty_Font ) );     // a line as tall as it is drawn
        }
        badgeWidths[ i ] = badgeWidth;
        Int32 cellWidth = 2 * (Int32) CellPadding + width + ( badgeWidth > 0 ? badgeWidth + ( width > 0 ? (Int32) BadgeGap : 0 ) : 0 );
        if ( cellWidth < (Int32) cell.minWidth )
            cellWidth = (Int32) cell.minWidth;
        widths[ i ] = cellWidth;
        total += cellWidth + (Int32) CellSpacing;
        if ( GUCEF_NULL != action )
        {
            if ( cell.action.IsNULLOrEmpty() )
            {
                action->SetVisibility( false );
            }
            else
            {
                Int32 actionWidth = 0;
                context->MeasureText( action->GetPropertyRef( EWidgetProperty_Font ), cell.action, 0, actionWidth, height );
                actionWidths[ i ] = actionWidth + 2 * (Int32) CellPadding;
                total += actionWidths[ i ];
            }
        }
    }

    // too wide for the strip: the widest cells give way until all of them are on screen
    CWidget* root = GetRootWidget();
    m_laidOutWidth = GUCEF_NULL != root ? root->GetRect().width : 0;
    m_laidOutHeight = GUCEF_NULL != root ? root->GetRect().height : 0;
    m_laidOutLineHeight = GUCEF_NULL != root ? context->GetLineHeight( root->GetPropertyRef( EWidgetProperty_Font ) ) : 0;
    const Int32 room = GUCEF_NULL != root ? m_laidOutWidth - (Int32) ActivityMinWidth - (Int32) CellSpacing : 0;
    while ( room > 0 && total > room )
    {
        Int32 widest = -1, next = (Int32) NarrowCellWidth;
        for ( UInt32 i=0; i<(UInt32) m_cells.size(); ++i )
            if ( widths[ i ] > (Int32) NarrowCellWidth && ( widest < 0 || widths[ i ] > widths[ widest ] ) )
                widest = (Int32) i;
        if ( widest < 0 )
            break;
        for ( UInt32 i=0; i<(UInt32) m_cells.size(); ++i )
            if ( widths[ i ] < widths[ widest ] && widths[ i ] > next )
                next = widths[ i ];
        // down to the next widest, or as far as is needed
        Int32 taken = widths[ widest ] - next;
        if ( taken <= 0 )
            taken = 8;
        if ( taken > total - room )
            taken = total - room;
        if ( taken > widths[ widest ] - (Int32) NarrowCellWidth )
            taken = widths[ widest ] - (Int32) NarrowCellWidth;
        widths[ widest ] -= taken;
        total -= taken;
    }

    // from the right end: the cells in the order they were added; the activity takes the rest
    Int32 offset = total;
    for ( UInt32 i=0; i<(UInt32) m_cells.size(); ++i )
    {
        if ( 0 == widths[ i ] )
            continue;
        CWidget* button = GetWidget( CellWidgetName( m_cells[ i ].name ) );
        if ( GUCEF_NULL == button )
            continue;
        button->SetProperty( EWidgetProperty_Position, "1,-" + CORE::Int32ToString( offset ) + " 0,0" );
        button->SetProperty( EWidgetProperty_Size, "0," + CORE::Int32ToString( widths[ i ] ) + " 1,0" );
        button->SetVisibility( true );
        const Int32 inner = widths[ i ] - 2 * (Int32) CellPadding;
        const Int32 textRoom = badgeWidths[ i ] > 0 ? inner - badgeWidths[ i ] - ( textWidths[ i ] > 0 ? (Int32) BadgeGap : 0 ) : inner;
        CWidget* text = button->FindWidget( "Text" );
        if ( GUCEF_NULL != text )
        {
            text->SetProperty( EWidgetProperty_Position, "0," + CORE::Int32ToString( (Int32) CellPadding ) + " 0,0" );
            text->SetProperty( EWidgetProperty_Size, "0," + CORE::Int32ToString( textRoom > 0 ? textRoom : 0 ) + " 1,0" );
            text->SetVisibility( textWidths[ i ] > 0 );
        }
        CWidget* badge = button->FindWidget( "Badge" );
        if ( GUCEF_NULL != badge && badgeWidths[ i ] > 0 )
        {
            Int32 margin = (Int32) BadgeMargin;
            if ( m_laidOutHeight > 0 && ( m_laidOutHeight - badgeHeights[ i ] ) / 2 < margin )
                margin = m_laidOutHeight > badgeHeights[ i ] ? ( m_laidOutHeight - badgeHeights[ i ] ) / 2 : 0;
            badge->SetProperty( EWidgetProperty_Position, "1,-" + CORE::Int32ToString( (Int32) CellPadding + badgeWidths[ i ] ) + " 0," + CORE::Int32ToString( margin ) );
            badge->SetProperty( EWidgetProperty_Size, "0," + CORE::Int32ToString( badgeWidths[ i ] ) + " 1,-" + CORE::Int32ToString( 2 * margin ) );
        }
        if ( actionWidths[ i ] > 0 )
        {
            CWidget* action = GetWidget( ActionWidgetName( m_cells[ i ].name ) );
            offset -= widths[ i ];
            action->SetProperty( EWidgetProperty_Position, "1,-" + CORE::Int32ToString( offset ) + " 0,0" );
            action->SetProperty( EWidgetProperty_Size, "0," + CORE::Int32ToString( actionWidths[ i ] ) + " 1,0" );
            action->SetVisibility( true );
            offset -= actionWidths[ i ] + (Int32) CellSpacing;
        }
        else
        {
            offset -= widths[ i ] + (Int32) CellSpacing;
        }
    }
    activityHost->SetProperty( EWidgetProperty_Size, "1,-" + CORE::Int32ToString( total + (Int32) CellSpacing ) + " 1,0" );
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::AddCell( const CString& name, const CString& tooltip, UInt32 minWidth )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || name.HasChar( '/' ) >= 0 || FindCell( name ) >= 0 )
        return false;
    TCell cell;
    cell.name = name;
    cell.tooltip = tooltip;
    cell.minWidth = minWidth;
    cell.visible = true;
    m_cells.push_back( cell );
    MakeCellWidgets( cell );
    Relayout();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::RemoveCell( const CString& name )
{GUCEF_TRACE;

    const Int32 index = FindCell( name );
    if ( index < 0 )
        return false;
    CWidget* button = GetWidget( CellWidgetName( name ) );
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != button && GUCEF_NULL != context )
    {
        UnsubscribeFrom( button );
        context->DestroyWidget( button );
    }
    CWidget* action = GetWidget( ActionWidgetName( name ) );
    if ( GUCEF_NULL != action && GUCEF_NULL != context )
    {
        UnsubscribeFrom( action );
        context->DestroyWidget( action );
    }
    m_cells.erase( m_cells.begin() + index );
    Relayout();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::HasCell( const CString& name ) const
{GUCEF_TRACE;

    return FindCell( name ) >= 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CStatusStripForm::GetCellCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_cells.size();
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::SetCellText( const CString& name, const CString& text )
{GUCEF_TRACE;

    const Int32 index = FindCell( name );
    if ( index < 0 )
        return false;
    if ( m_cells[ index ].text == text )
        return true;
    m_cells[ index ].text = text;
    UpdateCellWidgets( m_cells[ index ] );
    Relayout();
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CStatusStripForm::GetCellText( const CString& name ) const
{GUCEF_TRACE;

    const Int32 index = FindCell( name );
    return index >= 0 ? m_cells[ index ].text : CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::SetCellBadge( const CString& name, const CString& badge )
{GUCEF_TRACE;

    const Int32 index = FindCell( name );
    if ( index < 0 )
        return false;
    if ( m_cells[ index ].badge == badge )
        return true;
    m_cells[ index ].badge = badge;
    UpdateCellWidgets( m_cells[ index ] );
    Relayout();
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CStatusStripForm::GetCellBadge( const CString& name ) const
{GUCEF_TRACE;

    const Int32 index = FindCell( name );
    return index >= 0 ? m_cells[ index ].badge : CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::SetCellTooltip( const CString& name, const CString& tooltip )
{GUCEF_TRACE;

    const Int32 index = FindCell( name );
    if ( index < 0 )
        return false;
    m_cells[ index ].tooltip = tooltip;
    UpdateCellWidgets( m_cells[ index ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::SetCellVisible( const CString& name, bool visible )
{GUCEF_TRACE;

    const Int32 index = FindCell( name );
    if ( index < 0 )
        return false;
    if ( m_cells[ index ].visible == visible )
        return true;
    m_cells[ index ].visible = visible;
    Relayout();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::IsCellVisible( const CString& name ) const
{GUCEF_TRACE;

    const Int32 index = FindCell( name );
    return index >= 0 && m_cells[ index ].visible;
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::IsCellShown( const CString& name ) const
{GUCEF_TRACE;

    const Int32 index = FindCell( name );
    return index >= 0 && IsShown( m_cells[ index ] );
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::SetCellAction( const CString& name, const CString& text, const CString& tooltip )
{GUCEF_TRACE;

    const Int32 index = FindCell( name );
    if ( index < 0 )
        return false;
    if ( m_cells[ index ].action == text && m_cells[ index ].actionTooltip == tooltip )
        return true;
    m_cells[ index ].action = text;
    m_cells[ index ].actionTooltip = tooltip;
    UpdateCellWidgets( m_cells[ index ] );
    Relayout();
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CStatusStripForm::GetCellActionText( const CString& name ) const
{GUCEF_TRACE;

    const Int32 index = FindCell( name );
    return index >= 0 ? m_cells[ index ].action : CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::ClickCellAction( const CString& name )
{GUCEF_TRACE;

    if ( !IsCellShown( name ) || GetCellActionText( name ).IsNULLOrEmpty() )
        return false;
    CORE::TCloneableString eventData( name );
    NotifyObservers( CellActionEvent, &eventData );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CStatusStripForm::OnActionActivated( CORE::CNotifier* notifier    ,
                                     const CORE::CEvent& eventId  ,
                                     CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_cells.size(); ++i )
    {
        if ( notifier == static_cast< CORE::CNotifier* >( GetWidget( ActionWidgetName( m_cells[ i ].name ) ) ) )
        {
            ClickCellAction( m_cells[ i ].name );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

CRect
CStatusStripForm::GetCellRect( const CString& name )
{GUCEF_TRACE;

    CWidget* button = GetWidget( CellWidgetName( name ) );
    if ( GUCEF_NULL == button || !IsCellShown( name ) )
        return CRect();
    return button->GetRect();
}

/*-------------------------------------------------------------------------*/

bool
CStatusStripForm::ClickCell( const CString& name )
{GUCEF_TRACE;

    if ( !IsCellShown( name ) )
        return false;
    CORE::TCloneableString eventData( name );
    NotifyObservers( CellClickedEvent, &eventData );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CStatusStripForm::OnCellActivated( CORE::CNotifier* notifier    ,
                                   const CORE::CEvent& eventId  ,
                                   CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_cells.size(); ++i )
    {
        if ( notifier == GetWidget( CellWidgetName( m_cells[ i ].name ) ) )
        {
            ClickCell( m_cells[ i ].name );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

const CString&
CStatusStripForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CStatusStripForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
