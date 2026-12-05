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

#include <stdio.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#ifndef GUCEF_GUI_CEDITBOX_H
#include "gucefGUI_CEditbox.h"
#define GUCEF_GUI_CEDITBOX_H
#endif /* GUCEF_GUI_CEDITBOX_H ? */

#include "gucefGUI_CColourFieldForm.h"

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

const CORE::CEvent CColourFieldForm::ColourChangedEvent = "GUCEF::GUI::CColourFieldForm::ColourChangedEvent";
const CORE::CEvent CColourFieldForm::ColourCommittedEvent = "GUCEF::GUI::CColourFieldForm::ColourCommittedEvent";
const UInt32 CColourFieldForm::ChannelCount;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ChannelNames[ 4 ] = { "Red", "Green", "Blue", "Alpha" };
const char* const ChannelLetters[ 4 ] = { "R", "G", "B", "A" };

const Int32 MinRowHeight = 32;
const Int32 Gap = 8;
const Int32 MinSwatchWidth = 48;
const Int32 CheckerSize = 6;

UInt8
GetChannel( const CColour& colour, UInt32 channel )
{
    switch ( channel )
    {
        case 0: return colour.r;
        case 1: return colour.g;
        case 2: return colour.b;
        default: return colour.a;
    }
}

void
SetChannel( CColour& colour, UInt32 channel, UInt8 value )
{
    switch ( channel )
    {
        case 0: colour.r = value; break;
        case 1: colour.g = value; break;
        case 2: colour.b = value; break;
        default: colour.a = value; break;
    }
}

CString
PixelPair( Int32 x, Int32 y )
{
    return "0," + CORE::Int32ToString( x ) + " 0," + CORE::Int32ToString( y );
}

void
Place( CWidget* widget, Int32 x, Int32 y, Int32 width, Int32 height )
{
    if ( GUCEF_NULL == widget )
        return;
    widget->SetProperty( EWidgetProperty_Position, PixelPair( x, y ) );
    widget->SetProperty( EWidgetProperty_Size, PixelPair( width, height ) );
}

void
SetText( CWidget* widget, const CString& text )
{
    if ( GUCEF_NULL != widget && widget->GetProperty( EWidgetProperty_Text ) != text )
        widget->SetProperty( EWidgetProperty_Text, text );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CColourFieldForm::RegisterEvents( void )
{GUCEF_TRACE;

    ColourChangedEvent.Initialize();
    ColourCommittedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

Int32
CColourFieldForm::ComputeRowHeight( Int32 fontLineHeight )
{GUCEF_TRACE;

    const Int32 height = fontLineHeight + 10;
    return height > MinRowHeight ? height : MinRowHeight;
}

/*-------------------------------------------------------------------------*/

CColourFieldForm::CColourFieldForm( void )
    : CFormEx()
    , m_colour( 255, 255, 255, 255 )
    , m_popup( GUCEF_NULL )
    , m_paintedSwatch()
    , m_fieldLineHeight( 0 )
    , m_alphaEnabled( false )
    , m_popupOpen( false )
    , m_uncommitted( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CColourFieldForm::CColourFieldForm( CIGUIContext* context )
    : CFormEx( context )
    , m_colour( 255, 255, 255, 255 )
    , m_popup( GUCEF_NULL )
    , m_paintedSwatch()
    , m_fieldLineHeight( 0 )
    , m_alphaEnabled( false )
    , m_popupOpen( false )
    , m_uncommitted( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CColourFieldForm::~CColourFieldForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    DestroyPopup();
}

/*-------------------------------------------------------------------------*/

bool
CColourFieldForm::Build( CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    CFormLayout::InitLayout( layout );
    CORE::CDataNode* field = CFormLayout::AddWidgetNode( layout, "Panel", "ColourField", "0,0 0,0", "1,0 1,0" );
    CORE::CDataNode* swatch = CFormLayout::AddWidgetNode( *field, "Button", "Swatch", "0,0 0,0", "0,48 1,0" );
    CFormLayout::SetWidgetNodeProperty( *swatch, EWidgetProperty_Tooltip, "Pick the colour" );
    CORE::CDataNode* art = CFormLayout::AddWidgetNode( *swatch, "DrawSurface", "SwatchArt", "0,4 0,4", "1,-8 1,-8" );
    CFormLayout::SetWidgetNodeProperty( *art, EWidgetProperty_InputTransparent, "true" );
    CFormLayout::AddWidgetNode( *field, "Editbox", "Value", "0,56 0,0", "1,-56 1,0" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::OnPreLayoutLoad( void )
{GUCEF_TRACE;

    DestroyPopup();
    m_paintedSwatch = CRect();
    m_fieldLineHeight = 0;
    CFormEx::OnPreLayoutLoad();
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    CFormEx::OnPostLayoutLoad();

    CWidget* swatch = GetWidget( "Swatch" );
    if ( GUCEF_NULL != swatch )
    {
        TEventCallback callback( this, &CColourFieldForm::OnSwatchActivated );
        SubscribeTo( swatch, CWidget::ActivatedEvent, callback );
    }
    CWidget* line = GetWidget( "Value" );
    if ( GUCEF_NULL != line )
    {
        TEventCallback callback( this, &CColourFieldForm::OnTextConfirmed );
        SubscribeTo( line, CEditbox::TextEnteredEvent, callback );
        SubscribeTo( line, CWidget::KeyboardFocusLostEvent, callback );
    }
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context )
    {
        TEventCallback hiddenCallback( this, &CColourFieldForm::OnFormHidden );
        SubscribeTo( context, CGUIContext::FormHiddenEvent, hiddenCallback );
        TEventCallback frameCallback( this, &CColourFieldForm::OnFrameStarted );
        SubscribeTo( context, CGUIContext::FrameStartedEvent, frameCallback );
    }
    LayoutField();
    ShowColour( true );
}

/*-------------------------------------------------------------------------*/

Int32
CColourFieldForm::GetFontLineHeight( void )
{GUCEF_TRACE;

    CGUIContext* context = GetGUIContext();
    CWidget* line = GetWidget( "Value" );
    if ( GUCEF_NULL == context || GUCEF_NULL == line )
        return 0;
    return context->GetLineHeight( line->GetPropertyRef( EWidgetProperty_Font ) );
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::LayoutField( void )
{GUCEF_TRACE;

    const Int32 lineHeight = GetFontLineHeight();
    if ( lineHeight == m_fieldLineHeight )
        return;
    m_fieldLineHeight = lineHeight;

    // the swatch is one and a half row wide, the text has the rest
    Int32 swatchWidth = ComputeRowHeight( lineHeight ) * 3 / 2;
    if ( swatchWidth < MinSwatchWidth )
        swatchWidth = MinSwatchWidth;
    CWidget* swatch = GetWidget( "Swatch" );
    if ( GUCEF_NULL != swatch )
        swatch->SetProperty( EWidgetProperty_Size, "0," + CORE::Int32ToString( swatchWidth ) + " 1,0" );
    CWidget* line = GetWidget( "Value" );
    if ( GUCEF_NULL != line )
    {
        line->SetProperty( EWidgetProperty_Position, "0," + CORE::Int32ToString( swatchWidth + Gap ) + " 0,0" );
        line->SetProperty( EWidgetProperty_Size, "1,-" + CORE::Int32ToString( swatchWidth + Gap ) + " 1,0" );
    }
}

/*-------------------------------------------------------------------------*/

CString
CColourFieldForm::GetColourText( void ) const
{GUCEF_TRACE;

    CString text = CORE::UInt32ToString( m_colour.r ) + "," + CORE::UInt32ToString( m_colour.g ) + "," + CORE::UInt32ToString( m_colour.b );
    if ( m_alphaEnabled )
        text += "," + CORE::UInt32ToString( m_colour.a );
    return text;
}

/*-------------------------------------------------------------------------*/

CString
CColourFieldForm::GetColourHexText( void ) const
{GUCEF_TRACE;

    char buffer[ 16 ];
    if ( m_alphaEnabled )
        snprintf( buffer, sizeof( buffer ), "#%02x%02x%02x%02x", (unsigned int) m_colour.r, (unsigned int) m_colour.g, (unsigned int) m_colour.b, (unsigned int) m_colour.a );
    else
        snprintf( buffer, sizeof( buffer ), "#%02x%02x%02x", (unsigned int) m_colour.r, (unsigned int) m_colour.g, (unsigned int) m_colour.b );
    return buffer;
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::SetColour( const CColour& colour )
{GUCEF_TRACE;

    m_colour = colour;
    if ( !m_alphaEnabled )
        m_colour.a = 255;
    m_uncommitted = false;
    ShowColour( true );
}

/*-------------------------------------------------------------------------*/

const CColour&
CColourFieldForm::GetColour( void ) const
{GUCEF_TRACE;

    return m_colour;
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::SetAlphaEnabled( bool alphaEnabled )
{GUCEF_TRACE;

    if ( alphaEnabled == m_alphaEnabled )
        return;
    m_alphaEnabled = alphaEnabled;
    if ( !m_alphaEnabled )
        m_colour.a = 255;
    // the popup has a row for alpha or not: it is made again when it is opened next
    DestroyPopup();
    ShowColour( true );
}

/*-------------------------------------------------------------------------*/

bool
CColourFieldForm::IsAlphaEnabled( void ) const
{GUCEF_TRACE;

    return m_alphaEnabled;
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::ShowColour( bool includeText )
{GUCEF_TRACE;

    CWidget* line = GetWidget( "Value" );
    if ( includeText && GUCEF_NULL != line )
    {
        SetText( line, GetColourText() );
        line->SetProperty( EWidgetProperty_Tooltip, m_alphaEnabled ? "r,g,b,a (0 to 255) or #rrggbbaa" : "r,g,b (0 to 255) or #rrggbb" );
    }
    PaintSwatch();
    ShowPopupColour();
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::PaintSwatch( void )
{GUCEF_TRACE;

    CWidget* widget = GetWidget( "SwatchArt" );
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL == widget || GUCEF_NULL == context || !widget->IsRegisteredAs( "DrawSurface" ) )
        return;
    CDrawSurface* art = static_cast< CDrawSurface* >( widget );
    // as laid out now; OnFrameStarted() paints it again when that changes
    m_paintedSwatch = art->GetRect();
    const Int32 width = m_paintedSwatch.width;
    const Int32 height = m_paintedSwatch.height;

    art->Clear();
    if ( width > 0 && height > 0 )
    {
        if ( m_colour.a < 255 )
        {
            art->FillRect( CRect( 0, 0, width, height ), CColour( 200, 200, 200, 255 ) );
            for ( Int32 y=0; y<height; y+=CheckerSize )
            {
                for ( Int32 x=( ( y / CheckerSize ) % 2 ) * CheckerSize; x<width; x+=2*CheckerSize )
                {
                    const Int32 w = x + CheckerSize > width ? width - x : CheckerSize;
                    const Int32 h = y + CheckerSize > height ? height - y : CheckerSize;
                    art->FillRect( CRect( x, y, w, h ), CColour( 120, 120, 120, 255 ) );
                }
            }
        }
        art->FillRect( CRect( 0, 0, width, height ), m_colour );
    }
    art->Commit();
}

/*-------------------------------------------------------------------------*/

bool
CColourFieldForm::ParseText( const CString& text, CColour& colour, CString& problem ) const
{GUCEF_TRACE;

    CColour parsed;
    if ( !CColour::FromString( text, parsed ) )
    {
        problem = m_alphaEnabled ? "A colour is r,g,b,a with channels of 0 to 255, or #rrggbbaa" : "A colour is r,g,b with channels of 0 to 255, or #rrggbb";
        return false;
    }
    if ( !m_alphaEnabled )
        parsed.a = 255;
    colour = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::ChangeByUser( const CColour& colour )
{GUCEF_TRACE;

    if ( colour == m_colour )
        return;
    m_colour = colour;
    m_uncommitted = true;
    ShowColour( true );
    TColourEventData eventData( m_colour );
    NotifyObservers( ColourChangedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::Commit( void )
{GUCEF_TRACE;

    if ( !m_uncommitted )
        return;
    m_uncommitted = false;
    TColourEventData eventData( m_colour );
    NotifyObservers( ColourCommittedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

bool
CColourFieldForm::EnterColourText( const CString& text, CString* problem )
{GUCEF_TRACE;

    CColour colour;
    CString reason;
    if ( !ParseText( text, colour, reason ) )
    {
        if ( GUCEF_NULL != problem )
            *problem = reason;
        return false;
    }
    if ( colour == m_colour )
    {
        ShowColour( true );
        return true;
    }
    ChangeByUser( colour );
    Commit();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::OnTextConfirmed( CORE::CNotifier* notifier    ,
                                   const CORE::CEvent& eventId  ,
                                   CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CWidget* line = GetWidget( "Value" );
    if ( GUCEF_NULL == line )
        return;
    const CString text = line->GetProperty( EWidgetProperty_Text );
    if ( text == GetColourText() )
        return;
    CString problem;
    if ( !EnterColourText( text, &problem ) )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "ColourFieldForm: \"" << text << "\" is not taken: " << problem );
        ShowColour( true );
        line->SetProperty( EWidgetProperty_Tooltip, problem );
    }
}

/*-------------------------------------------------------------------------*/

bool
CColourFieldForm::MakePopup( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_popup )
        return true;
    CGUIContext* context = GetGUIContext();
    CWidget* line = GetWidget( "Value" );
    if ( GUCEF_NULL == context || GUCEF_NULL == line )
        return false;

    CORE::CDataNode layout;
    CFormLayout::InitLayout( layout );
    CORE::CDataNode* window = CFormLayout::AddWidgetNode( layout, "Window", "ColourPopup", "0,0 0,0", "0,340 0,240" );
    CFormLayout::SetWidgetNodeProperty( *window, EWidgetProperty_Title, "Colour" );
    CFormLayout::SetWidgetNodeProperty( *window, EWidgetProperty_Movable, "false" );
    CFormLayout::SetWidgetNodeProperty( *window, EWidgetProperty_Collapsible, "false" );
    CFormLayout::SetWidgetNodeProperty( *window, EWidgetProperty_BackgroundColour, "28,31,38,255" );
    CFormLayout::SetWidgetNodeProperty( *window, EWidgetProperty_TitleBarColour, "46,50,62,255" );

    const UInt32 channels = m_alphaEnabled ? ChannelCount : ChannelCount - 1;
    for ( UInt32 i=0; i<channels; ++i )
    {
        const CString name = ChannelNames[ i ];
        CORE::CDataNode* label = CFormLayout::AddWidgetNode( *window, "Label", name + "Label" );
        CFormLayout::SetWidgetNodeProperty( *label, EWidgetProperty_Text, ChannelLetters[ i ] );
        CFormLayout::SetWidgetNodeProperty( *label, EWidgetProperty_Tooltip, name );
        CORE::CDataNode* slider = CFormLayout::AddWidgetNode( *window, "Slider", name + "Slider" );
        CFormLayout::SetWidgetNodeProperty( *slider, EWidgetProperty_Min, "0" );
        CFormLayout::SetWidgetNodeProperty( *slider, EWidgetProperty_Max, "255" );
        CFormLayout::SetWidgetNodeProperty( *slider, EWidgetProperty_Step, "1" );
        CFormLayout::SetWidgetNodeProperty( *slider, EWidgetProperty_Tooltip, name );
        CORE::CDataNode* spinner = CFormLayout::AddWidgetNode( *window, "Spinner", name + "Spinner" );
        CFormLayout::SetWidgetNodeProperty( *spinner, EWidgetProperty_Min, "0" );
        CFormLayout::SetWidgetNodeProperty( *spinner, EWidgetProperty_Max, "255" );
        CFormLayout::SetWidgetNodeProperty( *spinner, EWidgetProperty_Step, "1" );
        CFormLayout::SetWidgetNodeProperty( *spinner, EWidgetProperty_Decimals, "0" );
        CFormLayout::SetWidgetNodeProperty( *spinner, EWidgetProperty_Tooltip, name );
    }
    CORE::CDataNode* hexLabel = CFormLayout::AddWidgetNode( *window, "Label", "HexLabel" );
    CFormLayout::SetWidgetNodeProperty( *hexLabel, EWidgetProperty_Text, "Hex" );
    CFormLayout::AddWidgetNode( *window, "Editbox", "Hex" );
    CORE::CDataNode* done = CFormLayout::AddWidgetNode( *window, "Button", "Done" );
    CFormLayout::SetWidgetNodeProperty( *done, EWidgetProperty_Text, "Done" );
    CFormLayout::SetWidgetNodeProperty( *done, EWidgetProperty_StyleClass, "Primary" );

    m_popup = GUCEF_NEW CFormEx( context );
    if ( !m_popup->LoadLayout( layout ) )
    {
        GUCEF_DELETE m_popup;
        m_popup = GUCEF_NULL;
        return false;
    }
    // the popup has the font of the field, which may be one a theme of the application gave it
    const CString font = line->GetProperty( EWidgetProperty_Font );

    TEventCallback channelCallback( this, &CColourFieldForm::OnChannelChanged );
    for ( UInt32 i=0; i<channels; ++i )
    {
        const CString name = ChannelNames[ i ];
        CWidget* slider = m_popup->GetWidget( name + "Slider" );
        if ( GUCEF_NULL != slider )
            SubscribeTo( slider, CWidget::ValueChangedEvent, channelCallback );
        CWidget* spinner = m_popup->GetWidget( name + "Spinner" );
        if ( GUCEF_NULL != spinner )
            SubscribeTo( spinner, CWidget::ValueChangedEvent, channelCallback );
    }
    CWidget* hex = m_popup->GetWidget( "Hex" );
    if ( GUCEF_NULL != hex )
    {
        TEventCallback hexCallback( this, &CColourFieldForm::OnHexConfirmed );
        SubscribeTo( hex, CEditbox::TextEnteredEvent, hexCallback );
        SubscribeTo( hex, CWidget::KeyboardFocusLostEvent, hexCallback );
    }
    CWidget* doneButton = m_popup->GetWidget( "Done" );
    if ( GUCEF_NULL != doneButton )
    {
        TEventCallback doneCallback( this, &CColourFieldForm::OnDoneActivated );
        SubscribeTo( doneButton, CWidget::ActivatedEvent, doneCallback );
    }
    CWidget* root = m_popup->GetRootWidget();
    if ( GUCEF_NULL != root && !font.IsNULLOrEmpty() && root->GetProperty( EWidgetProperty_Font ) != font )
    {
        root->SetProperty( EWidgetProperty_Font, font );
        const CWidget::TWidgetVector& children = root->GetChildren();
        for ( UInt32 i=0; i<(UInt32)children.size(); ++i )
            children[ i ]->SetProperty( EWidgetProperty_Font, font );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::DestroyPopup( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_popup )
        return;
    ClosePopup();
    CFormEx* popup = m_popup;
    m_popup = GUCEF_NULL;
    GUCEF_DELETE popup;
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::LayoutPopup( Int32& width, Int32& height )
{GUCEF_TRACE;

    width = height = 0;
    if ( GUCEF_NULL == m_popup )
        return;
    const Int32 lineHeight = GetFontLineHeight();
    const Int32 rowHeight = ComputeRowHeight( lineHeight );
    const Int32 labelTop = ( rowHeight - lineHeight ) / 2;     // a label draws its text at its top
    const Int32 labelWidth = lineHeight * 2 > 36 ? lineHeight * 2 : 36;
    const Int32 spinnerWidth = lineHeight * 4 > 96 ? lineHeight * 4 : 96;
    const Int32 sliderWidth = lineHeight * 8 > 176 ? lineHeight * 8 : 176;
    const Int32 doneWidth = lineHeight * 5 > 112 ? lineHeight * 5 : 112;
    const UInt32 channels = m_alphaEnabled ? ChannelCount : ChannelCount - 1;

    width = Gap + labelWidth + Gap + sliderWidth + Gap + spinnerWidth + Gap;
    Int32 y = rowHeight + Gap;                  // below the title bar
    for ( UInt32 i=0; i<channels; ++i )
    {
        const CString name = ChannelNames[ i ];
        Place( m_popup->GetWidget( name + "Label" ), Gap, y + labelTop, labelWidth, lineHeight );
        Place( m_popup->GetWidget( name + "Slider" ), Gap + labelWidth + Gap, y, sliderWidth, rowHeight );
        Place( m_popup->GetWidget( name + "Spinner" ), width - Gap - spinnerWidth, y, spinnerWidth, rowHeight );
        y += rowHeight + Gap;
    }
    const Int32 hexLabelWidth = lineHeight * 3 > 56 ? lineHeight * 3 : 56;
    Place( m_popup->GetWidget( "HexLabel" ), Gap, y + labelTop, hexLabelWidth, lineHeight );
    Place( m_popup->GetWidget( "Hex" ), Gap + hexLabelWidth + Gap, y, width - 3 * Gap - hexLabelWidth, rowHeight );
    y += rowHeight + Gap;
    Place( m_popup->GetWidget( "Done" ), width - Gap - doneWidth, y, doneWidth, rowHeight );
    height = y + rowHeight + Gap;

    CWidget* root = m_popup->GetRootWidget();
    if ( GUCEF_NULL != root )
    {
        root->SetProperty( EWidgetProperty_TitleHeight, CORE::Int32ToString( rowHeight ) );
        root->SetProperty( EWidgetProperty_Size, PixelPair( width, height ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::PlacePopup( Int32 width, Int32 height, Int32& x, Int32& y )
{GUCEF_TRACE;

    x = y = 0;
    CGUIContext* context = GetGUIContext();
    CWidget* root = GetRootWidget();
    if ( GUCEF_NULL == context || GUCEF_NULL == root )
        return;
    // the field as laid out now; OnFrameStarted() places the popup again when that changes
    const CRect field = root->GetRect();
    const Int32 screenWidth = (Int32) context->GetLogicalWidth();
    const Int32 screenHeight = (Int32) context->GetLogicalHeight();

    // below the field, above it when there is no room below, and always on the screen
    x = field.left;
    y = field.Bottom();
    if ( y + height > screenHeight )
        y = field.top - height >= 0 ? field.top - height : screenHeight - height;
    if ( x + width > screenWidth )
        x = screenWidth - width;
    if ( x < 0 )
        x = 0;
    if ( y < 0 )
        y = 0;
}

/*-------------------------------------------------------------------------*/

bool
CColourFieldForm::OpenPopup( void )
{GUCEF_TRACE;

    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL == context || !MakePopup() )
        return false;
    Int32 width = 0, height = 0, x = 0, y = 0;
    LayoutPopup( width, height );
    ShowPopupColour();
    PlacePopup( width, height, x, y );
    if ( !context->ShowPopup( m_popup->GetRootWidget(), x, y ) )
        return false;
    m_popupOpen = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CColourFieldForm::ClosePopup( void )
{GUCEF_TRACE;

    CGUIContext* context = GetGUIContext();
    if ( !m_popupOpen || GUCEF_NULL == context || GUCEF_NULL == m_popup )
        return false;
    if ( context->GetPopup() == m_popup->GetRootWidget() )
        context->ClosePopup();                  // OnFormHidden() does the rest
    else
    {
        m_popupOpen = false;
        Commit();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CColourFieldForm::IsPopupOpen( void )
{GUCEF_TRACE;

    return m_popupOpen;
}

/*-------------------------------------------------------------------------*/

CWidget*
CColourFieldForm::GetPopupWidget( const CString& widgetName )
{GUCEF_TRACE;

    return GUCEF_NULL != m_popup ? m_popup->GetWidget( widgetName ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::ShowPopupColour( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_popup )
        return;
    const UInt32 channels = m_alphaEnabled ? ChannelCount : ChannelCount - 1;
    for ( UInt32 i=0; i<channels; ++i )
    {
        const CString name = ChannelNames[ i ];
        const CString value = CORE::UInt32ToString( GetChannel( m_colour, i ) );
        CWidget* slider = m_popup->GetWidget( name + "Slider" );
        if ( GUCEF_NULL != slider && (UInt32)( slider->GetFloatProperty( EWidgetProperty_Value ) + 0.5f ) != GetChannel( m_colour, i ) )
            slider->SetProperty( EWidgetProperty_Value, value );
        CWidget* spinner = m_popup->GetWidget( name + "Spinner" );
        if ( GUCEF_NULL != spinner )
            spinner->SetProperty( EWidgetProperty_Value, value );
    }
    SetText( m_popup->GetWidget( "Hex" ), GetColourHexText() );
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::OnSwatchActivated( CORE::CNotifier* notifier    ,
                                     const CORE::CEvent& eventId  ,
                                     CORE::CICloneable* eventData )
{GUCEF_TRACE;

    OpenPopup();
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::OnChannelChanged( CORE::CNotifier* notifier    ,
                                    const CORE::CEvent& eventId  ,
                                    CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_popup )
        return;
    const UInt32 channels = m_alphaEnabled ? ChannelCount : ChannelCount - 1;
    for ( UInt32 i=0; i<channels; ++i )
    {
        const CString name = ChannelNames[ i ];
        CWidget* slider = m_popup->GetWidget( name + "Slider" );
        CWidget* spinner = m_popup->GetWidget( name + "Spinner" );
        CWidget* changed = GUCEF_NULL;
        if ( notifier == slider )
            changed = slider;
        else
        if ( notifier == spinner )
            changed = spinner;
        if ( GUCEF_NULL == changed )
            continue;
        Float32 value = changed->GetFloatProperty( EWidgetProperty_Value );
        value = value < 0.0f ? 0.0f : ( value > 255.0f ? 255.0f : value );
        CColour colour = m_colour;
        SetChannel( colour, i, (UInt8)( value + 0.5f ) );
        ChangeByUser( colour );
        return;
    }
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::OnHexConfirmed( CORE::CNotifier* notifier    ,
                                  const CORE::CEvent& eventId  ,
                                  CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CWidget* hex = GetPopupWidget( "Hex" );
    if ( GUCEF_NULL == hex )
        return;
    const CString text = hex->GetProperty( EWidgetProperty_Text );
    if ( text == GetColourHexText() )
        return;
    CColour colour;
    CString problem;
    if ( ParseText( text, colour, problem ) )
    {
        ChangeByUser( colour );                 // done when the popup closes
        ShowPopupColour();
    }
    else
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "ColourFieldForm: \"" << text << "\" is not taken: " << problem );
        SetText( hex, GetColourHexText() );
        hex->SetProperty( EWidgetProperty_Tooltip, problem );
    }
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::OnDoneActivated( CORE::CNotifier* notifier    ,
                                   const CORE::CEvent& eventId  ,
                                   CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ClosePopup();
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::OnFormHidden( CORE::CNotifier* notifier    ,
                                const CORE::CEvent& eventId  ,
                                CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the popup can go in several ways: its button, a click outside of it, Escape, another popup
    CGUIContext* context = GetGUIContext();
    if ( !m_popupOpen || GUCEF_NULL == context || GUCEF_NULL == m_popup )
        return;
    CWidget* root = m_popup->GetRootWidget();
    if ( context->GetPopup() == root || context->IsRootShown( root ) )
        return;
    m_popupOpen = false;
    Commit();
}

/*-------------------------------------------------------------------------*/

void
CColourFieldForm::OnFrameStarted( CORE::CNotifier* notifier    ,
                                  const CORE::CEvent& eventId  ,
                                  CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // another font, or another size of the field or the screen
    LayoutField();
    CWidget* art = GetWidget( "SwatchArt" );
    if ( GUCEF_NULL != art && !( art->GetRect() == m_paintedSwatch ) )
        PaintSwatch();
    if ( m_popupOpen && GUCEF_NULL != m_popup )
    {
        Int32 width = 0, height = 0, x = 0, y = 0;
        LayoutPopup( width, height );
        PlacePopup( width, height, x, y );
        CWidget* root = m_popup->GetRootWidget();
        if ( GUCEF_NULL != root )
            root->SetProperty( EWidgetProperty_Position, PixelPair( x, y ) );
    }
}

/*-------------------------------------------------------------------------*/

const CString&
CColourFieldForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CColourFieldForm";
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
