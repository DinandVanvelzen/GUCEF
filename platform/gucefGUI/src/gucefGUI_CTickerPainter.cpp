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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CTICKER_H
#include "gucefGUI_CTicker.h"
#define GUCEF_GUI_CTICKER_H
#endif /* GUCEF_GUI_CTICKER_H ? */

#include "gucefGUI_CTickerPainter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CWidgetPainter::TCommandVector TCommands;

CColour
ColourOr( const CWidget& widget, EWidgetProperty property, const CColour& fallback )
{
    CColour colour;
    if ( !widget.TryGetColourProperty( property, colour ) )
        return fallback;
    return colour;
}

void
Fill( TCommands& commands, const CRect& rect, const CColour& colour )
{
    if ( rect.IsEmpty() || 0 == colour.a )
        return;
    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_FILLRECT;
    command.rect = rect;
    command.colour = colour;
    commands.push_back( command );
}

void
Image( TCommands& commands, const CString& image, const CRect& target )
{
    if ( image.IsNULLOrEmpty() || target.IsEmpty() )
        return;
    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_IMAGE;
    command.image = image;
    command.rect = target;
    command.colour = CColour( 255, 255, 255, 255 );
    commands.push_back( command );
}

void
Text( TCommands& commands, const CString& font, const CString& text, Int32 x, Int32 y, const CColour& colour, const CRect& textArea )
{
    if ( text.IsNULLOrEmpty() || 0 == colour.a )
        return;
    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_TEXT;
    command.font = font;
    command.text = text;
    command.x0 = x;
    command.y0 = y;
    command.colour = colour;
    command.textFlags = CDrawSurface::TEXTFLAG_SCROLLABLE;
    command.textArea = textArea;
    commands.push_back( command );
}

void
PushClip( TCommands& commands, const CRect& rect )
{
    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_PUSHCLIP;
    command.rect = rect;
    commands.push_back( command );
}

void
PopClip( TCommands& commands )
{
    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_POPCLIP;
    commands.push_back( command );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CTickerPainter::Paint( const CTicker& ticker, CGUIContext& context, const CRect& area, TCommandVector& commands )
{GUCEF_TRACE;

    Fill( commands, area, ColourOr( ticker, EWidgetProperty_BackgroundColour, CColour( 0, 0, 0, 0 ) ) );

    const bool enabled = ticker.IsEffectivelyEnabled();
    const CColour textColour = enabled ? ColourOr( ticker, EWidgetProperty_TextColour, CColour( 255, 255, 255, 255 ) ) : ColourOr( ticker, EWidgetProperty_DisabledTextColour, CColour( 128, 128, 128, 255 ) );
    const CColour linkColour = ColourOr( ticker, EWidgetProperty_LinkColour, CColour( 110, 170, 255, 255 ) );
    const CColour hoverColour = ColourOr( ticker, EWidgetProperty_HoverColour, CColour( 170, 205, 255, 255 ) );
    const Int32 hovered = ticker.GetIntProperty( EWidgetProperty_HoverIndex );
    const CString& font = ticker.GetPropertyRef( EWidgetProperty_Font );
    const CString& boldFont = ticker.GetPropertyRef( EWidgetProperty_BoldFont );

    const CRect viewport = ticker.GetViewportRect();
    PushClip( commands, viewport );
    const CTicker::TPlacedItemVector& placed = ticker.PlaceItems();
    for ( UInt32 i=0; i<(UInt32) placed.size(); ++i )
    {
        const CTickerItem* itemPtr = ticker.GetItemPtr( placed[ i ].GetIndex() );
        if ( GUCEF_NULL == itemPtr )
            continue;
        const CTickerItem& item = *itemPtr;

        CColour colour = textColour;
        if ( item.HasColour() )
            colour = item.GetColour();
        else
        if ( item.HasLink() )
            colour = linkColour;
        if ( item.HasLink() && (Int32) placed[ i ].GetIndex() == hovered )
            colour = hoverColour;

        Image( commands, item.GetIcon(), placed[ i ].GetIconRect() );
        const CRect& text = placed[ i ].GetTextRect();
        const bool bold = item.IsBold();
        const CString& itemFont = bold && !boldFont.IsNULLOrEmpty() ? boldFont : font;
        Text( commands, itemFont, item.GetText(), text.left, text.top, colour, viewport );
        if ( bold && boldFont.IsNULLOrEmpty() )
            Text( commands, itemFont, item.GetText(), text.left + 1, text.top, colour, viewport );
    }
    PopClip( commands );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
