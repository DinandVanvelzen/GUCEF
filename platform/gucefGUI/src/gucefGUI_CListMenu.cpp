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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#include "gucefGUI_CWidgetTypeRegistry.h"
#define GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#endif /* GUCEF_GUI_CWIDGETTYPEREGISTRY_H ? */

#ifndef GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H
#include "gucefGUI_CKeyboardShortcutMap.h"
#define GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H
#endif /* GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H ? */

#include "gucefGUI_CListMenu.h"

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

const Int32 CListMenu::HIT_PANEL = -1;
const Int32 CListMenu::HIT_OUTSIDE = -3;
const Int32 CListMenu::SheetMaximumWidth = 560;
const Int32 CListMenu::SheetHandleHeight = 18;
const Int32 CListMenu::SwipeCloseDistance = 40;
const Int32 CListMenu::SeparatorGap = 7;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CPropertyDescriptor PD;

/** The keys of the slot actions by key position, clockwise from north: the badges of items with a direction */
const INPUT::KeyCode SlotKeys[ 8 ] = { INPUT::KEYCODE_W, INPUT::KEYCODE_E, INPUT::KEYCODE_D, INPUT::KEYCODE_C,
                                       INPUT::KEYCODE_X, INPUT::KEYCODE_Z, INPUT::KEYCODE_A, INPUT::KEYCODE_Q };

/** The same slot actions on the numpad */
const INPUT::KeyCode NumpadSlotKeys[ 8 ] = { INPUT::KEYCODE_NUMPAD8, INPUT::KEYCODE_NUMPAD9, INPUT::KEYCODE_NUMPAD6, INPUT::KEYCODE_NUMPAD3,
                                             INPUT::KEYCODE_NUMPAD2, INPUT::KEYCODE_NUMPAD1, INPUT::KEYCODE_NUMPAD4, INPUT::KEYCODE_NUMPAD7 };

/** The control id of the press of a pointer, apart from the controls of gamepads */
const UInt32 PointerControlBase = 0x10000;

const Int32 Padding = 8;
const Int32 MinimumWidth = 160;

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CListMenu::RegisterWidgetType( CWidgetTypeRegistry& registry )
{GUCEF_TRACE;

    const UInt32 flags = PD::FLAG_DEFAULT;
    CWidgetTypeInfo info;
    info.typeName = GetRegisteredTypeName();
    info.baseTypeName = "Widget";
    info.category = "Menus";
    info.creator = &CListMenu::Create;
    info.description = "A list menu: the items of a menu model as rows, at a point, anchored to a rectangle or as a sheet; for mouse, keys, gamepad and touch";
    CMenuInteraction::RegisterSharedProperties( info );
    info.AddProperty( PD( EWidgetProperty_Font, PD::VALUETYPE_FONT, "", flags, "Text", "The font of the rows; empty for the driver's default" ) );
    info.AddProperty( PD( "ListPanelSkin", PD::VALUETYPE_STRING, "", flags, "Skin", "The skin of the panel, by name" ) );
    info.AddProperty( PD( "ListSheetSkin", PD::VALUETYPE_STRING, "", flags, "Skin", "The skin of the sheet, by name" ) );
    info.AddProperty( PD( "ListRowSkin", PD::VALUETYPE_STRING, "", flags, "Skin", "The skin of a row, by name; states normal, focus, pressed, disabled" ) );
    info.AddProperty( PD( "IconDrawing", PD::VALUETYPE_STRING, "", flags, "Skin", "The icon set: a skin or a vector drawing, given the parameters icon and state" ) );
    info.AddProperty( PD( "PanelColour", PD::VALUETYPE_COLOUR, "30,33,40,245", flags, "Look", "The panel without a skin" ) );
    info.AddProperty( PD( "FocusColour", PD::VALUETYPE_COLOUR, "60,120,160,255", flags, "Look", "The focused row without a skin" ) );
    info.AddProperty( PD( "RimColour", PD::VALUETYPE_COLOUR, "90,96,108,255", flags, "Look", "The frame of the panel without a skin" ) );
    info.AddProperty( PD( "RowHeight", PD::VALUETYPE_FLOAT, "0", flags, "Size", "The height of a row in logical pixels (theme Style with the class of the size class); 0 for the default" ) );
    info.AddProperty( PD( "LabelSize", PD::VALUETYPE_FLOAT, "0", flags, "Size", "The text size of the size class; 0 for the default" ) );
    info.AddProperty( PD( "MenuRevision", PD::VALUETYPE_INT, "0", PD::FLAG_RUNTIME, "State", "Goes up when the menu changes, so the driver paints it again" ) );
    return registry.RegisterType( info );
}

/*-------------------------------------------------------------------------*/

CListMenu::CListMenu( void )
    : CWidget( GetRegisteredTypeName() )
    , CIMenuInteractionHost()
    , m_interaction()
    , m_metrics()
    , m_order()
    , m_rowItems()
    , m_rowRects()
    , m_panel()
    , m_anchor()
    , m_insets()
    , m_acceptGlyph()
    , m_nowMs( 0 )
    , m_pressedRow( -1 )
    , m_pressY( 0 )
    , m_trackedPointer( 0 )
    , m_revision( 0 )
    , m_openingDevice( MENUINPUTDEVICE_NONE )
    , m_sizeClass( MENUSIZECLASS_POINTER )
    , m_requestedSizeClass( MENUSIZECLASS_AUTO )
    , m_keyHints( MENUKEYHINTS_AUTO )
    , m_placement( LISTPLACEMENT_AT_POINT )
    , m_previousFocus( GUCEF_NULL )
    , m_outsidePasses( false )
    , m_tracking( false )
    , m_pressedHandle( false )
    , m_backFocused( false )
    , m_closing( false )
    , m_inRoutedMouse( false )
{GUCEF_TRACE;

    m_interaction.SetWidget( this, this );
}

/*-------------------------------------------------------------------------*/

CListMenu::~CListMenu()
{GUCEF_TRACE;

    m_interaction.SetWidget( GUCEF_NULL, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CWidget*
CListMenu::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CListMenu();
}

/*-------------------------------------------------------------------------*/

void
CListMenu::GetCapabilities( GUCEF::set< CString >& capabilities )
{GUCEF_TRACE;

    capabilities.insert( "ListMenu" );
}

/*-------------------------------------------------------------------------*/

const CString&
CListMenu::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CListMenu";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CListMenu::SetModel( const CMenuModel& model )
{GUCEF_TRACE;

    if ( m_interaction.IsOpen() )
        m_interaction.Close( MENUCLOSE_REPLACED );
    m_interaction.SetModel( model );
    CString problem;
    if ( !model.Validate( problem ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CListMenu: the model of menu \"" << GetName() << "\": " << problem );
}

/*-------------------------------------------------------------------------*/

const CMenuModel&
CListMenu::GetModel( void ) const
{GUCEF_TRACE;

    return m_interaction.GetModel();
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::SetSubMenu( const CString& itemId, const CMenuModel* subMenu )
{GUCEF_TRACE;

    return m_interaction.SetSubMenu( itemId, subMenu );
}

/*-------------------------------------------------------------------------*/

void
CListMenu::SetOpeningInputDevice( TMenuInputDevice device )
{GUCEF_TRACE;

    m_openingDevice = device;
}

/*-------------------------------------------------------------------------*/

TMenuInputDevice
CListMenu::DeviceOfTrigger( TMenuOpenTrigger trigger ) const
{GUCEF_TRACE;

    switch ( trigger )
    {
        case MENUOPENTRIGGER_KEY: return MENUINPUTDEVICE_KEYBOARD;
        case MENUOPENTRIGGER_GAMEPAD: return MENUINPUTDEVICE_GAMEPAD;
        default: break;
    }
    if ( MENUINPUTDEVICE_TOUCH == m_openingDevice || MENUINPUTDEVICE_PEN == m_openingDevice )
        return m_openingDevice;
    return MENUINPUTDEVICE_MOUSE;
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::ShowAtPoint( Int32 x, Int32 y, TMenuOpenTrigger trigger, UInt32 pointerId )
{GUCEF_TRACE;

    return Open( LISTPLACEMENT_AT_POINT, CRect( x, y, 0, 0 ), trigger, pointerId );
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::ShowForRect( const CRect& anchor, TMenuOpenTrigger trigger )
{GUCEF_TRACE;

    return Open( LISTPLACEMENT_ANCHORED, anchor, trigger, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::ShowAsSheet( TMenuOpenTrigger trigger )
{GUCEF_TRACE;

    return Open( LISTPLACEMENT_SHEET, CRect(), trigger, 0 );
}

/*-------------------------------------------------------------------------*/

void
CListMenu::ReadSettings( void )
{GUCEF_TRACE;

    m_requestedSizeClass = CMenuMetrics::ParseSizeClass( GetPropertyRef( "SizeClass" ) );
    m_metrics.SetScale( GetFloatProperty( "MenuScale" ) );
    m_outsidePasses = GetPropertyRef( "OutsideClick" ).Equals( "CloseAndPass", false );
    const CString& keyHints = GetPropertyRef( "KeyHints" );
    m_keyHints = keyHints.Equals( "Always", false ) ? MENUKEYHINTS_ALWAYS : ( keyHints.Equals( "Never", false ) ? MENUKEYHINTS_NEVER : MENUKEYHINTS_AUTO );
    m_interaction.ReadSharedSettings();
}

/*-------------------------------------------------------------------------*/

CRect
CListMenu::GetSafeArea( void ) const
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    Int32 width = 0;
    Int32 height = 0;
    if ( GUCEF_NULL != context )
    {
        width = (Int32) context->GetLogicalWidth();
        height = (Int32) context->GetLogicalHeight();
    }
    // m_insets holds the left, top, right and bottom insets in its left, top, width and height
    return CRect( m_insets.left, m_insets.top, width - m_insets.left - m_insets.width, height - m_insets.top - m_insets.height );
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::Open( EListPlacement placement, const CRect& anchor, TMenuOpenTrigger trigger, UInt32 pointerId )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CListMenu: the menu \"" << GetName() << "\" has no context and cannot open" );
        return false;
    }
    if ( m_interaction.IsOpen() )
        m_interaction.Close( MENUCLOSE_REPLACED );

    ReadSettings();
    const TMenuInputDevice device = DeviceOfTrigger( trigger );
    m_interaction.Open( trigger, device, m_nowMs );
    m_placement = placement;
    m_anchor = anchor;
    m_sizeClass = m_metrics.ChooseSizeClass( m_requestedSizeClass, device, GetSafeArea() );
    LayOut();
    if ( 0 == m_rowItems.size() )
    {
        m_interaction.Close( MENUCLOSE_NOROOM );
        return false;
    }

    m_previousFocus = context->GetFocus();
    SetSize( CUVector( CUDim( 1.0f, 0 ), CUDim( 1.0f, 0 ) ) );
    if ( !context->ShowPopup( this, 0, 0 ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CListMenu: the context did not show menu \"" << GetName() << "\" as a popup; it must be a root widget" );
        m_interaction.Close( MENUCLOSE_HOST );
        return false;
    }
    context->SetFocus( this );
    m_tracking = false;
    m_pressedRow = -1;
    m_pressedHandle = false;
    m_backFocused = false;
    m_trackedPointer = pointerId;

    if ( MENUOPENTRIGGER_KEY == trigger || MENUOPENTRIGGER_GAMEPAD == trigger )
        m_interaction.SetFocus( m_interaction.GetModel().GetOpeningFocusIndex(), MENUFOCUSSOURCE_OPEN, device );
    m_interaction.RaiseOpened( m_sizeClass, RADIALSTYLE_TILE, false );
    Repaint();
    return m_interaction.IsOpen();
}

/*-------------------------------------------------------------------------*/

void
CListMenu::LayOut( void )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();

    CString styleClass = CMenuMetrics::GetSizeClassName( m_sizeClass );
    if ( LISTPLACEMENT_SHEET == m_placement )
        styleClass += " Sheet";
    CString current;
    if ( !GetExplicitProperty( EWidgetProperty_StyleClass, current ) || current != styleClass )
        SetProperty( EWidgetProperty_StyleClass, styleClass );

    CMenuMetrics::CSizes sizes;
    CMenuMetrics::GetClassDefaults( m_sizeClass, sizes );
    const Float32 rowHeight = GetFloatProperty( "RowHeight" );
    if ( rowHeight > 0.0f )
        sizes.Set( CMenuMetrics::CSizes::SIZE_ROWHEIGHT, rowHeight );
    const Float32 labelSize = GetFloatProperty( "LabelSize" );
    if ( labelSize > 0.0f )
        sizes.Set( CMenuMetrics::CSizes::SIZE_LABEL, labelSize );
    if ( GUCEF_NULL != context )
        m_metrics.SetWindowHeight( (Float32) context->GetLogicalHeight() * (Float32) context->GetRenderScale(), (Float32) context->GetRenderScale() );
    m_metrics.Apply( m_sizeClass, RADIALSTYLE_TILE, sizes );
    const Int32 row = (Int32) ( m_metrics.GetSizes().Get( CMenuMetrics::CSizes::SIZE_ROWHEIGHT ) + 0.5f );
    // read after the style class is set: setting a property can move the stored values
    const CString& font = GetPropertyRef( EWidgetProperty_Font );
    const Int32 lineHeight = GUCEF_NULL != context ? context->GetLineHeight( font ) : 16;

    // the rows: the title, the back row of a sub-menu, then the items in list order
    const CMenuModel& model = m_interaction.GetModel();
    model.GetListOrder( m_order );
    m_rowItems.clear();
    m_rowRects.clear();
    GUCEF::vector< Int32 > heights;
    Int32 width = MinimumWidth;
    if ( !model.GetSubject().IsNULLOrEmpty() )
    {
        m_rowItems.push_back( ROW_TITLE );
        heights.push_back( model.GetSubjectDetail().IsNULLOrEmpty() ? row : row + lineHeight );
    }
    if ( m_interaction.GetDepth() > 0 )
    {
        m_rowItems.push_back( ROW_BACK );
        heights.push_back( row );
    }
    for ( UInt32 i=0; i<(UInt32)m_order.size(); ++i )
    {
        const CMenuItem& item = model.GetItem( m_order[ i ] );
        if ( CMenuItem::ROLE_CLOSE == item.GetRole() )
            continue;
        Int32 height = row;
        if ( !item.IsEnabled() && !item.GetDisabledReason().IsNULLOrEmpty() )
            height += lineHeight;
        if ( item.HasSeparatorBefore() && !m_rowItems.empty() )
            height += SeparatorGap;
        m_rowItems.push_back( (Int32) m_order[ i ] );
        heights.push_back( height );

        Int32 textWidth = 0;
        Int32 textHeight = 0;
        Int32 keyWidth = 0;
        if ( GUCEF_NULL != context )
        {
            context->MeasureText( font, item.GetLabel(), 0, textWidth, textHeight );
            const CString keyText = GetRowKeyText( (Int32) m_order[ i ] );
            if ( !keyText.IsNULLOrEmpty() )
                context->MeasureText( font, keyText, 0, keyWidth, textHeight );
            if ( !item.IsEnabled() && !item.GetDisabledReason().IsNULLOrEmpty() )
            {
                Int32 reasonWidth = 0;
                context->MeasureText( font, item.GetDisabledReason(), 0, reasonWidth, textHeight );
                if ( reasonWidth > textWidth )
                    textWidth = reasonWidth;
            }
        }
        const Int32 needed = Padding + row + textWidth + Padding * 2 + keyWidth + row / 2 + Padding;
        if ( needed > width )
            width = needed;
    }

    const CRect safe = GetSafeArea();
    Int32 total = 2 * ( Padding / 2 );
    for ( UInt32 i=0; i<(UInt32)heights.size(); ++i )
        total += heights[ i ];
    if ( LISTPLACEMENT_SHEET == m_placement )
        total += SheetHandleHeight;
    if ( width > safe.width )
        width = safe.width;
    if ( total > safe.height )
        total = safe.height;

    Int32 left = 0;
    Int32 top = 0;
    switch ( m_placement )
    {
        case LISTPLACEMENT_SHEET:
        {
            width = safe.width < SheetMaximumWidth ? safe.width : SheetMaximumWidth;
            left = safe.left + ( safe.width - width ) / 2;
            top = safe.Bottom() - total;
            break;
        }
        case LISTPLACEMENT_ANCHORED:
        {
            if ( width < m_anchor.width )
                width = m_anchor.width < safe.width ? m_anchor.width : safe.width;
            left = m_anchor.left;
            if ( m_anchor.Bottom() + total <= safe.Bottom() )
            {
                top = m_anchor.Bottom();
            }
            else
            if ( m_anchor.top - total >= safe.top )
            {
                top = m_anchor.top - total;
            }
            else
            {
                // beside it, on the side with more room
                top = m_anchor.top;
                left = safe.Right() - m_anchor.Right() >= width ? m_anchor.Right() : m_anchor.left - width;
            }
            break;
        }
        case LISTPLACEMENT_AT_POINT:
        default:
        {
            // the top left at the point, flipped left and up at the edges
            left = m_anchor.left;
            top = m_anchor.top;
            if ( left + width > safe.Right() )
                left = m_anchor.left - width;
            if ( top + total > safe.Bottom() )
                top = m_anchor.top - total;
            break;
        }
    }
    if ( left + width > safe.Right() )
        left = safe.Right() - width;
    if ( left < safe.left )
        left = safe.left;
    if ( top + total > safe.Bottom() )
        top = safe.Bottom() - total;
    if ( top < safe.top )
        top = safe.top;
    m_panel = CRect( left, top, width, total );

    Int32 y = top + Padding / 2 + ( LISTPLACEMENT_SHEET == m_placement ? SheetHandleHeight : 0 );
    for ( UInt32 i=0; i<(UInt32)heights.size(); ++i )
    {
        Int32 height = heights[ i ];
        Int32 rowTop = y;
        if ( m_rowItems[ i ] >= 0 && model.GetItem( (UInt32) m_rowItems[ i ] ).HasSeparatorBefore() && i > 0 )
            rowTop += SeparatorGap;
        m_rowRects.push_back( CRect( left, rowTop, width, height - ( rowTop - y ) ) );
        y += height;
    }
}

/*-------------------------------------------------------------------------*/

void
CListMenu::Close( void )
{GUCEF_TRACE;

    m_interaction.Close( MENUCLOSE_HOST );
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::IsOpen( void ) const
{GUCEF_TRACE;

    return m_interaction.IsOpen();
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::SetFocusedItem( const CString& itemId )
{GUCEF_TRACE;

    const Int32 index = m_interaction.GetModel().FindItemIndex( itemId );
    if ( index < 0 || RowOfItem( index ) < 0 )
        return false;
    m_interaction.SetFocus( index, MENUFOCUSSOURCE_HOST, m_interaction.GetLastInputDevice() );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CListMenu::GetFocusedIndex( void ) const
{GUCEF_TRACE;

    return m_interaction.GetFocus();
}

/*-------------------------------------------------------------------------*/

Int32
CListMenu::HitTest( Int32 x, Int32 y ) const
{GUCEF_TRACE;

    if ( !m_panel.Contains( x, y ) )
        return HIT_OUTSIDE;
    for ( UInt32 i=0; i<(UInt32)m_rowRects.size(); ++i )
    {
        if ( m_rowRects[ i ].Contains( x, y ) )
            return ROW_TITLE == m_rowItems[ i ] ? HIT_PANEL : m_rowItems[ i ];
    }
    return HIT_PANEL;
}

/*-------------------------------------------------------------------------*/

CListMenu::EListPlacement
CListMenu::GetPlacement( void ) const
{GUCEF_TRACE;

    return m_placement;
}

/*-------------------------------------------------------------------------*/

TMenuSizeClass
CListMenu::GetSizeClass( void ) const
{GUCEF_TRACE;

    return m_sizeClass;
}

/*-------------------------------------------------------------------------*/

const CMenuMetrics&
CListMenu::GetMetrics( void ) const
{GUCEF_TRACE;

    return m_metrics;
}

/*-------------------------------------------------------------------------*/

CRect
CListMenu::GetPanelRect( void ) const
{GUCEF_TRACE;

    return m_panel;
}

/*-------------------------------------------------------------------------*/

UInt32
CListMenu::GetRowCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_rowItems.size();
}

/*-------------------------------------------------------------------------*/

CRect
CListMenu::GetRowRect( UInt32 row ) const
{GUCEF_TRACE;

    return row < (UInt32) m_rowRects.size() ? m_rowRects[ row ] : CRect();
}

/*-------------------------------------------------------------------------*/

Int32
CListMenu::GetRowItem( UInt32 row ) const
{GUCEF_TRACE;

    return row < (UInt32) m_rowItems.size() ? m_rowItems[ row ] : (Int32) ROW_TITLE;
}

/*-------------------------------------------------------------------------*/

Int32
CListMenu::GetPressedIndex( void ) const
{GUCEF_TRACE;

    return m_interaction.GetPressed();
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::IsHolding( void ) const
{GUCEF_TRACE;

    return m_interaction.IsHolding();
}

/*-------------------------------------------------------------------------*/

Float32
CListMenu::GetHoldProgress( void ) const
{GUCEF_TRACE;

    return (Float32) m_interaction.GetHoldProgressStep() / (Float32) CMenuHoldTracker::ProgressSteps;
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::AreKeyHintsShown( void ) const
{GUCEF_TRACE;

    if ( MENUKEYHINTS_ALWAYS == m_keyHints )
        return true;
    if ( MENUKEYHINTS_NEVER == m_keyHints )
        return false;
    const TMenuInputDevice device = m_interaction.GetLastInputDevice();
    return MENUINPUTDEVICE_KEYBOARD == device || MENUINPUTDEVICE_MOUSE == device;
}

/*-------------------------------------------------------------------------*/

CString
CListMenu::GetRowKeyText( Int32 index ) const
{GUCEF_TRACE;

    const CMenuModel& model = m_interaction.GetModel();
    if ( index < 0 || index >= (Int32) model.GetItemCount() )
        return CString::Empty;
    const CMenuItem& item = model.GetItem( (UInt32) index );
    if ( !item.GetShortcutText().IsNULLOrEmpty() )
        return item.GetShortcutText();
    if ( !AreKeyHintsShown() || CMenuItem::COMPASS_AUTO == item.GetDirection() )
        return CString::Empty;
    return CKeyboardShortcutMap::DescribeKey( SlotKeys[ (UInt32) item.GetDirection() - 1 ] );
}

/*-------------------------------------------------------------------------*/

void
CListMenu::GetFocusHint( CString& hint, bool& warning ) const
{GUCEF_TRACE;

    m_interaction.GetHint( hint, warning, CString::Empty, false, m_acceptGlyph );
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::IsBackFocused( void ) const
{GUCEF_TRACE;

    return m_backFocused;
}

/*-------------------------------------------------------------------------*/

const CMenuInteraction&
CListMenu::GetInteraction( void ) const
{GUCEF_TRACE;

    return m_interaction;
}

/*-------------------------------------------------------------------------*/

void
CListMenu::SetPhysicalMetrics( Float32 millimetresPerLogicalPixel, bool measured, Float32 screenDiagonalInches )
{GUCEF_TRACE;

    m_metrics.SetPhysicalMetrics( millimetresPerLogicalPixel, measured );
    m_metrics.SetScreenDiagonal( screenDiagonalInches );
}

/*-------------------------------------------------------------------------*/

void
CListMenu::SetSafeAreaInsets( Int32 left, Int32 top, Int32 right, Int32 bottom )
{GUCEF_TRACE;

    m_insets = CRect( left, top, right, bottom );
}

/*-------------------------------------------------------------------------*/

void
CListMenu::SetAcceptGlyph( const CString& glyph )
{GUCEF_TRACE;

    m_acceptGlyph = glyph;
    Repaint();
}

/*-------------------------------------------------------------------------*/

void
CListMenu::Relayout( void )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() )
        return;
    LayOut();
    Repaint();
}

/*-------------------------------------------------------------------------*/

Int32
CListMenu::RowOfItem( Int32 index ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_rowItems.size(); ++i )
        if ( m_rowItems[ i ] == index )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CListMenu::NextRow( Int32 fromRow, bool down ) const
{GUCEF_TRACE;

    const Int32 count = (Int32) m_rowItems.size();
    if ( 0 == count )
        return -1;
    Int32 row = fromRow;
    if ( row < 0 )
        row = down ? -1 : count;
    for ( Int32 step=1; step<=count; ++step )
    {
        const Int32 next = ( ( row + ( down ? step : -step ) ) % count + count ) % count;
        if ( ROW_TITLE != m_rowItems[ next ] )
            return next;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CListMenu::FocusRow( Int32 row, TMenuFocusSource source, TMenuInputDevice device )
{GUCEF_TRACE;

    if ( row < 0 || row >= (Int32) m_rowItems.size() )
        return;
    // the back row has no item: it shows the focus as the focus of no item
    m_interaction.SetFocus( m_rowItems[ row ] >= 0 ? m_rowItems[ row ] : -1, source, device );
    m_backFocused = ROW_BACK == m_rowItems[ row ];
    Repaint();
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::PressOutside( TMenuInputDevice device, TMouseButton button )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    const bool pass = m_outsidePasses;
    const bool routedMouse = m_inRoutedMouse;
    m_interaction.Close( MENUCLOSE_OUTSIDE );
    if ( !pass )
        return true;
    if ( routedMouse && GUCEF_NULL != context && MOUSEBUTTON_NONE != button )
    {
        context->InjectMouseButton( button, true );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::HandlePointer( TMenuPointerPhase phase, TMenuInputDevice device, UInt32 pointerId, Int32 x, Int32 y, TMouseButton button )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() )
        return false;
    const UInt32 control = PointerControlBase + pointerId;
    const bool otherPointer = m_tracking && pointerId != m_trackedPointer;
    const Int32 hit = HitTest( x, y );

    switch ( phase )
    {
        case MENUPOINTER_DOWN:
        {
            m_interaction.NoteInput( device );
            if ( otherPointer )
                return HIT_OUTSIDE == hit ? PressOutside( device, button ) : true;
            if ( ( MENUINPUTDEVICE_MOUSE == device || MENUINPUTDEVICE_PEN == device ) && MOUSEBUTTON_RIGHT == button )
            {
                m_interaction.Close( MENUCLOSE_SECONDARYCLICK );
                return true;
            }
            if ( HIT_OUTSIDE == hit )
                return PressOutside( device, button );
            m_tracking = true;
            m_trackedPointer = pointerId;
            m_pressY = y;
            m_pressedHandle = LISTPLACEMENT_SHEET == m_placement && y < m_panel.top + SheetHandleHeight;
            m_pressedRow = -1;
            if ( hit >= 0 )
            {
                m_pressedRow = RowOfItem( hit );
                m_interaction.SetFocus( hit, MENUFOCUSSOURCE_POINTER, device );
                if ( !m_interaction.IsOpen() )
                    return true;
                m_interaction.PressConfirm( hit, device, control );
                if ( !m_interaction.IsOpen() )
                    return true;
                m_interaction.SetPressed( hit );
            }
            else
            if ( ROW_BACK == hit )
            {
                m_pressedRow = RowOfItem( ROW_BACK );
            }
            Repaint();
            return true;
        }
        case MENUPOINTER_MOVE:
        {
            if ( otherPointer )
                return true;
            if ( m_tracking && m_pressedRow >= 0 )
            {
                // sliding off the row cancels its press
                if ( RowOfItem( hit ) != m_pressedRow )
                {
                    m_pressedRow = -1;
                    m_interaction.SetPressed( -1 );
                    if ( m_interaction.IsHolding() )
                        m_interaction.CancelConfirm();
                    Repaint();
                }
                return true;
            }
            if ( MENUINPUTDEVICE_TOUCH != device && hit >= 0 && hit != m_interaction.GetFocus() )
                m_interaction.SetFocus( hit, MENUFOCUSSOURCE_POINTER, device );
            return true;
        }
        case MENUPOINTER_UP:
        {
            if ( otherPointer || !m_tracking )
                return true;
            m_tracking = false;
            const Int32 pressedRow = m_pressedRow;
            m_pressedRow = -1;
            if ( m_pressedHandle )
            {
                // a swipe down on the handle of the sheet closes it
                m_pressedHandle = false;
                if ( y - m_pressY >= SwipeCloseDistance )
                {
                    m_interaction.Close( MENUCLOSE_CANCELKEY );
                    return true;
                }
            }
            if ( m_interaction.ReleaseConfirm( control ) )
            {
                m_interaction.SetPressed( -1 );
                return true;
            }
            m_interaction.SetPressed( -1 );
            if ( pressedRow < 0 || RowOfItem( hit ) != pressedRow )
            {
                Repaint();
                return true;
            }
            if ( ROW_BACK == m_rowItems[ pressedRow ] )
            {
                m_interaction.Back( device );
                return true;
            }
            if ( m_interaction.IsAwaitingSecondPress() )
                return true;
            m_interaction.RequestRun( m_rowItems[ pressedRow ], MENUINPUTDEVICE_TOUCH == device ? MENUACTIVATION_TAP : MENUACTIVATION_CLICK, device );
            return true;
        }
        case MENUPOINTER_CANCEL:
        default:
        {
            if ( otherPointer )
                return true;
            m_tracking = false;
            m_pressedRow = -1;
            m_pressedHandle = false;
            if ( m_interaction.IsHolding() )
                m_interaction.CancelConfirm();
            m_interaction.SetPressed( -1 );
            return true;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::HandleNavigation( TNavigation navigation, TMenuInputDevice device )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() )
        return false;
    m_interaction.NoteInput( device );
    const TMenuFocusSource source = MENUINPUTDEVICE_GAMEPAD == device ? MENUFOCUSSOURCE_DPAD : MENUFOCUSSOURCE_KEY;
    Int32 row = m_interaction.GetFocus() >= 0 ? RowOfItem( m_interaction.GetFocus() ) : -1;
    if ( row < 0 && m_backFocused )
        row = RowOfItem( ROW_BACK );
    switch ( navigation )
    {
        case NAVIGATION_UP:
        case NAVIGATION_PREVIOUS:
        {
            FocusRow( NextRow( row, false ), NAVIGATION_PREVIOUS == navigation ? MENUFOCUSSOURCE_CYCLE : source, device );
            return true;
        }
        case NAVIGATION_DOWN:
        case NAVIGATION_NEXT:
        {
            FocusRow( NextRow( row, true ), NAVIGATION_NEXT == navigation ? MENUFOCUSSOURCE_CYCLE : source, device );
            return true;
        }
        case NAVIGATION_RIGHT:
        {
            const Int32 focus = m_interaction.GetFocus();
            if ( focus >= 0 && m_interaction.GetModel().GetItem( (UInt32) focus ).HasSubMenu() )
                m_interaction.RequestRun( focus, MENUINPUTDEVICE_KEYBOARD == device ? MENUACTIVATION_KEY : MENUACTIVATION_ACCEPT, device );
            return true;
        }
        case NAVIGATION_LEFT:
        {
            if ( m_interaction.GetDepth() > 0 )
                m_interaction.Back( device );
            return true;
        }
        case NAVIGATION_ACCEPT:
        {
            if ( m_backFocused && m_interaction.GetFocus() < 0 )
            {
                m_interaction.Back( device );
                return true;
            }
            const Int32 focus = m_interaction.GetFocus();
            if ( focus >= 0 )
                m_interaction.RequestRun( focus, MENUINPUTDEVICE_KEYBOARD == device ? MENUACTIVATION_KEY : MENUACTIVATION_ACCEPT, device );
            return true;
        }
        case NAVIGATION_CANCEL:
        {
            m_interaction.Back( device );
            return true;
        }
        default:
        {
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::HandleSlotAction( CMenuItem::ECompassDirection direction, TMenuInputDevice device )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() )
        return false;
    m_interaction.NoteInput( device );
    const Int32 item = m_interaction.GetModel().FindItemByDirection( direction );
    if ( item >= 0 )
        m_interaction.RequestRun( item, MENUACTIVATION_SLOT, device );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::HandleAccept( bool down, TMenuInputDevice device, UInt32 control )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() )
        return false;
    m_interaction.NoteInput( device );
    if ( !down )
    {
        m_interaction.ReleaseConfirm( control );
        return true;
    }
    const Int32 focus = m_interaction.GetFocus();
    if ( focus < 0 )
        return HandleNavigation( NAVIGATION_ACCEPT, device );
    if ( m_interaction.PressConfirm( focus, device, control ) )
        return true;
    m_interaction.RequestRun( focus, MENUINPUTDEVICE_KEYBOARD == device ? MENUACTIVATION_KEY : MENUACTIVATION_ACCEPT, device );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CListMenu::AdvanceTime( UInt32 deltaInMs )
{GUCEF_TRACE;

    m_nowMs += deltaInMs;
    if ( m_interaction.IsOpen() && m_interaction.Update( m_nowMs ) && m_interaction.IsOpen() )
        Repaint();
}

/*-------------------------------------------------------------------------*/

void
CListMenu::Repaint( void )
{GUCEF_TRACE;

    ++m_revision;
    SetIntProperty( "MenuRevision", (Int32) m_revision );
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData )
{GUCEF_TRACE;

    if ( m_interaction.IsOpen() )
    {
        if ( MouseMoveEvent == eventId || MouseDownEvent == eventId || MouseUpEvent == eventId )
        {
            const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
            const TMenuPointerPhase phase = MouseMoveEvent == eventId ? MENUPOINTER_MOVE : ( MouseDownEvent == eventId ? MENUPOINTER_DOWN : MENUPOINTER_UP );
            m_inRoutedMouse = true;
            HandlePointer( phase, MENUINPUTDEVICE_MOUSE, 0, pointer->x, pointer->y, pointer->button );
            m_inRoutedMouse = false;
            return true;
        }
        if ( KeyDownEvent == eventId )
        {
            // the slot keys of the badges, without modifiers; the other keys become navigation
            const CKeyEventData* key = static_cast< const CKeyEventData* >( &eventData );
            if ( 0 == CKeyboardShortcutMap::NormalizeModifiers( key->modifiers ) )
            {
                for ( UInt32 i=0; i<8; ++i )
                {
                    if ( SlotKeys[ i ] == key->keyCode || NumpadSlotKeys[ i ] == key->keyCode )
                    {
                        HandleSlotAction( (CMenuItem::ECompassDirection) ( i + 1 ), MENUINPUTDEVICE_KEYBOARD );
                        return true;
                    }
                }
            }
            m_interaction.NoteInput( MENUINPUTDEVICE_KEYBOARD );
            return false;
        }
        if ( NavigationEvent == eventId )
        {
            const CNavigationEventData* navigation = static_cast< const CNavigationEventData* >( &eventData );
            return HandleNavigation( navigation->direction, MENUINPUTDEVICE_KEYBOARD );
        }
    }
    return CWidget::OnDefaultAction( eventId, eventData );
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::SetVisibility( const bool isVisible )
{GUCEF_TRACE;

    const bool result = CWidget::SetVisibility( isVisible );
    if ( !isVisible && !m_closing && m_interaction.IsOpen() )
        m_interaction.Close( MENUCLOSE_REPLACED );
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CListMenu::NeedsUpdate( void ) const
{GUCEF_TRACE;

    return m_interaction.IsOpen();
}

/*-------------------------------------------------------------------------*/

void
CListMenu::OnUpdate( UInt32 deltaInMs )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    if ( m_interaction.IsOpen() && GUCEF_NULL != context && context->GetPopup() != this )
    {
        m_interaction.Close( MENUCLOSE_REPLACED );
        return;
    }
    AdvanceTime( deltaInMs );
}

/*-------------------------------------------------------------------------*/

void
CListMenu::OnMenuInteractionClose( TMenuCloseReason reason )
{GUCEF_TRACE;

    m_closing = true;
    m_tracking = false;
    m_pressedRow = -1;
    m_pressedHandle = false;
    CGUIContext* context = GetContext();
    if ( GUCEF_NULL != context && context->GetPopup() == this )
        context->ClosePopup();
    else
    if ( IsVisible() )
        CWidget::SetVisibility( false );
    if ( GUCEF_NULL != context && GUCEF_NULL != m_previousFocus && MENUCLOSE_OUTSIDE != reason )
        context->SetFocus( m_previousFocus );
    m_previousFocus = GUCEF_NULL;
    m_closing = false;
}

/*-------------------------------------------------------------------------*/

void
CListMenu::OnMenuInteractionChanged( void )
{GUCEF_TRACE;

    if ( m_interaction.GetFocus() >= 0 )
        m_backFocused = false;
    Repaint();
}

/*-------------------------------------------------------------------------*/

void
CListMenu::OnMenuInteractionLevelChanged( TMenuInputDevice device )
{GUCEF_TRACE;

    // drill in: the rows of the sub-menu with a back row on top, in the same place
    const CRect previous = m_panel;
    if ( LISTPLACEMENT_SHEET != m_placement )
    {
        m_placement = LISTPLACEMENT_AT_POINT;
        m_anchor = CRect( previous.left, previous.top, 0, 0 );
    }
    m_pressedRow = -1;
    m_backFocused = false;
    LayOut();
    if ( MENUINPUTDEVICE_KEYBOARD == device || MENUINPUTDEVICE_GAMEPAD == device )
        m_interaction.SetFocus( m_interaction.GetModel().GetOpeningFocusIndex(), MENUFOCUSSOURCE_OPEN, device );
    Repaint();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
