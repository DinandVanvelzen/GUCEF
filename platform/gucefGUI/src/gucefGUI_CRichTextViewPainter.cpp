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

#ifndef GUCEF_GUI_CRICHTEXTVIEW_H
#include "gucefGUI_CRichTextView.h"
#define GUCEF_GUI_CRICHTEXTVIEW_H
#endif /* GUCEF_GUI_CRICHTEXTVIEW_H ? */

#include "gucefGUI_CRichTextViewPainter.h"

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

const CColour FocusColour( 200, 200, 90, 255 );
const CColour FieldColour( 20, 20, 24, 255 );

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
Stroke( TCommands& commands, const CRect& rect, const CColour& colour )
{
    if ( rect.IsEmpty() || 0 == colour.a )
        return;
    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_STROKERECT;
    command.rect = rect;
    command.colour = colour;
    command.thickness = 1;
    commands.push_back( command );
}

void
Line( TCommands& commands, Int32 x0, Int32 y0, Int32 x1, Int32 y1, const CColour& colour )
{
    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_LINE;
    command.x0 = x0;
    command.y0 = y0;
    command.x1 = x1;
    command.y1 = y1;
    command.colour = colour;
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
    command.textFlags = CDrawSurface::TEXTFLAG_SCROLLABLE_Y;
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
CRichTextViewPainter::Paint( const CRichTextView& view, CGUIContext& context, const CRect& area, TCommandVector& commands )
{GUCEF_TRACE;

    Fill( commands, area, ColourOr( view, EWidgetProperty_BackgroundColour, CColour( 0, 0, 0, 0 ) ) );

    const CRichTextLayout& layout = view.GetLayout();
    const CRect text = view.GetTextRect();
    const Int32 scroll = view.GetScrollPosition();
    const bool enabled = view.IsEffectivelyEnabled();
    const CColour textColour = enabled ? ColourOr( view, EWidgetProperty_TextColour, CColour( 255, 255, 255, 255 ) ) : ColourOr( view, EWidgetProperty_DisabledTextColour, CColour( 128, 128, 128, 255 ) );
    const CColour headingColour = enabled ? ColourOr( view, EWidgetProperty_TitleColour, CColour( 235, 238, 246, 255 ) ) : textColour;
    const CColour linkColour = enabled ? ColourOr( view, EWidgetProperty_LinkColour, CColour( 110, 170, 255, 255 ) ) : textColour;
    const CColour hoverColour = ColourOr( view, EWidgetProperty_HoverColour, CColour( 170, 205, 255, 255 ) );
    const CColour selectionColour = ColourOr( view, EWidgetProperty_SelectionColour, CColour( 60, 90, 160, 255 ) );
    const Int32 hovered = view.GetIntProperty( EWidgetProperty_HoverIndex );
    const Int32 focused = view.GetFocusedLink();

    PushClip( commands, text );
    const CRichTextLayout::TPlacedLineVector& lines = layout.GetLines();
    for ( UInt32 l=0; l<(UInt32) lines.size(); ++l )
    {
        const CRichTextLayout::CPlacedLine& line = lines[ l ];
        const CRichTextLayout::TPlacedRunVector& runs = line.GetRuns();
        const Int32 y = text.top + line.GetTop() - scroll;
        if ( y + line.GetHeight() <= text.top || y >= text.Bottom() )
            continue;

        if ( view.HasSelection() && !runs.empty() )
            Fill( commands, CRect( text.left + runs.front().GetX(), y, runs.back().GetRight() - runs.front().GetX(), line.GetHeight() ), selectionColour );

        for ( UInt32 r=0; r<(UInt32) runs.size(); ++r )
        {
            const CRichTextLayout::CPlacedRun& run = runs[ r ];
            CColour colour = textColour;
            if ( CRichTextContent::RUNSTYLE_HEADING == run.GetStyle() )
                colour = headingColour;
            else
            if ( CRichTextContent::RUNSTYLE_LINK == run.GetStyle() )
                colour = run.GetLinkIndex() == hovered ? hoverColour : linkColour;
            const Int32 x = text.left + run.GetX();
            Text( commands, run.GetFont(), run.GetText(), x, y, colour, text );
            if ( run.IsFaux() )
                Text( commands, run.GetFont(), run.GetText(), x + 1, y, colour, text );
            if ( CRichTextContent::RUNSTYLE_LINK == run.GetStyle() )
                Line( commands, x, y + line.GetHeight() - 2, x + run.GetWidth() - 1, y + line.GetHeight() - 2, colour );
            if ( run.GetLinkIndex() >= 0 && run.GetLinkIndex() == focused )
                Stroke( commands, CRect( x - 1, y, run.GetWidth() + 2, line.GetHeight() ), FocusColour );
        }
    }
    PopClip( commands );

    // the scroll bar: a track the full height and, when the text does not fit, the thumb inside it
    const CRect track = view.GetTrackRect();
    if ( !track.IsEmpty() )
    {
        Fill( commands, track, ColourOr( view, EWidgetProperty_TrackColour, FieldColour ) );
        Fill( commands, CRect( track.left, track.top, 1, track.height ), ColourOr( view, EWidgetProperty_TrackEdgeColour, CColour( 58, 64, 78, 255 ) ) );
        if ( view.IsScrollable() )
        {
            CRect thumb = view.GetThumbRect();
            thumb = CRect( thumb.left + 2, thumb.top + 2, thumb.width > 4 ? thumb.width - 4 : thumb.width, thumb.height > 4 ? thumb.height - 4 : thumb.height );
            EWidgetProperty colourName = EWidgetProperty_ThumbColour;
            if ( view.IsThumbDragged() )
                colourName = EWidgetProperty_ThumbPressedColour;
            else
            if ( view.GetBoolProperty( EWidgetProperty_ThumbHovered ) )
                colourName = EWidgetProperty_ThumbHoverColour;
            Fill( commands, thumb, ColourOr( view, colourName, CColour( 96, 106, 134, 255 ) ) );
        }
    }

    if ( view.HasFocus() )
        Stroke( commands, area, FocusColour );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
