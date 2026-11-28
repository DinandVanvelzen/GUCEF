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

#ifndef GUCEF_GUI_CCAROUSEL_H
#include "gucefGUI_CCarousel.h"
#define GUCEF_GUI_CCAROUSEL_H
#endif /* GUCEF_GUI_CCAROUSEL_H ? */

#include "gucefGUI_CCarouselPainter.h"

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

/** A chevron two pixels thick in the middle of the box, pointing left or right */
void
Chevron( TCommands& commands, const CRect& box, bool pointsLeft, const CColour& colour )
{
    const Int32 cx = box.left + box.width / 2;
    const Int32 cy = box.top + box.height / 2;
    const Int32 direction = pointsLeft ? -1 : 1;
    for ( Int32 thick=0; thick<2; ++thick )
    {
        Line( commands, cx - direction * 3 + thick, cy - 8, cx + direction * 3 + thick, cy, colour );
        Line( commands, cx + direction * 3 + thick, cy, cx - direction * 3 + thick, cy + 8, colour );
    }
}

/** A dot: a rounded square of the size of the rectangle */
void
Dot( TCommands& commands, const CRect& rect, const CColour& colour )
{
    if ( rect.width < 4 || rect.height < 4 )
    {
        Fill( commands, rect, colour );
        return;
    }
    Fill( commands, CRect( rect.left + 2, rect.top, rect.width - 4, rect.height ), colour );
    Fill( commands, CRect( rect.left, rect.top + 2, rect.width, rect.height - 4 ), colour );
    Fill( commands, CRect( rect.left + 1, rect.top + 1, rect.width - 2, rect.height - 2 ), colour );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CCarouselPainter::Paint( const CCarousel& carousel, CGUIContext& context, const CRect& area, TCommandVector& commands )
{GUCEF_TRACE;

    Fill( commands, area, ColourOr( carousel, EWidgetProperty_BackgroundColour, CColour( 0, 0, 0, 0 ) ) );

    if ( carousel.AreArrowsShown() )
    {
        const CColour arrowColour = ColourOr( carousel, EWidgetProperty_ArrowColour, CColour( 220, 224, 234, 255 ) );
        CColour dimmed = arrowColour;
        dimmed.a = (UInt8)( arrowColour.a / 4 );
        Chevron( commands, carousel.GetPreviousArrowRect(), true, carousel.CanGoPrevious() ? arrowColour : dimmed );
        Chevron( commands, carousel.GetNextArrowRect(), false, carousel.CanGoNext() ? arrowColour : dimmed );
    }

    if ( carousel.AreDotsShown() )
    {
        const CColour dotColour = ColourOr( carousel, EWidgetProperty_DotColour, CColour( 120, 126, 142, 255 ) );
        const CColour activeColour = ColourOr( carousel, EWidgetProperty_ActiveDotColour, CColour( 255, 255, 255, 255 ) );
        for ( UInt32 i=0; i<carousel.GetSlideCount(); ++i )
            Dot( commands, carousel.GetDotRect( i ), (Int32) i == carousel.GetActiveSlide() ? activeColour : dotColour );
    }

    if ( carousel.HasFocus() )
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
