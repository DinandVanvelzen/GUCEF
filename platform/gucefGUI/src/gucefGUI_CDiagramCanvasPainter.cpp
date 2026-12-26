/*
 *  gucefGUI: draws a board with the commands of a draw surface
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

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#include "gucefVECTORGFX_CBoardConnector.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#include "gucefVECTORGFX_CBoardConnectorRoute.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTER_H
#include "gucefVECTORGFX_CBoardConnectorRouter.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDDRAWINGBUILDER_H
#include "gucefVECTORGFX_CBoardDrawingBuilder.h"
#define GUCEF_VECTORGFX_CBOARDDRAWINGBUILDER_H
#endif /* GUCEF_VECTORGFX_CBOARDDRAWINGBUILDER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H
#include "gucefVECTORGFX_CBoardDrawingOptions.h"
#define GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H
#endif /* GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#include "gucefVECTORGFX_CBoardGraphQuery.h"
#define GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#endif /* GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDSIZERULE_H
#include "gucefVECTORGFX_CBoardSizeRule.h"
#define GUCEF_VECTORGFX_CBOARDSIZERULE_H
#endif /* GUCEF_VECTORGFX_CBOARDSIZERULE_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEHITTESTER_H
#include "gucefVECTORGFX_CSceneHitTester.h"
#define GUCEF_VECTORGFX_CSCENEHITTESTER_H
#endif /* GUCEF_VECTORGFX_CSCENEHITTESTER_H ? */

#ifndef GUCEF_GUI_CDIAGRAMDRAWINGCACHE_H
#include "gucefGUI_CDiagramDrawingCache.h"
#define GUCEF_GUI_CDIAGRAMDRAWINGCACHE_H
#endif /* GUCEF_GUI_CDIAGRAMDRAWINGCACHE_H ? */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#include "gucefGUI_CDiagramCanvasPainter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

namespace {

Int32
Round( Float64 value )
{
    return (Int32) floor( value + 0.5 );
}

/*-------------------------------------------------------------------------*/

CColour
ToColour( const VECTORGFX::SRgba8& colour, Float64 opacity = 1.0 )
{
    return CColour( colour.r, colour.g, colour.b, (UInt8) ( colour.a * opacity + 0.5 ) );
}

/*-------------------------------------------------------------------------*/

/** A rectangle of the scene in pixels of the surface. The size does not depend on the place, so that a moved view needs no other meshes */
CRect
ToPixels( const VECTORGFX::CSceneViewport& viewport, const CRect& area, const VECTORGFX::CSceneRect& rect )
{
    Float64 x = 0.0;
    Float64 y = 0.0;
    viewport.ToView( rect.GetX(), rect.GetY(), x, y );
    const Int32 width = Round( rect.GetWidth() * viewport.GetZoom() );
    const Int32 height = Round( rect.GetHeight() * viewport.GetZoom() );
    return CRect( area.left + Round( x ), area.top + Round( y ), width > 1 ? width : 1, height > 1 ? height : 1 );
}

/*-------------------------------------------------------------------------*/

/** The same for one that is in pixels of the view */
CRect
ToSurface( const CRect& area, const VECTORGFX::CSceneRect& rect )
{
    return CRect( area.left + Round( rect.GetX() ), area.top + Round( rect.GetY() ), Round( rect.GetWidth() ), Round( rect.GetHeight() ) );
}

/*-------------------------------------------------------------------------*/

void
PaintGrid( const VECTORGFX::CBoardController& board, const CRect& area, const CColour& colour, CDrawSurface& surface )
{
    Float64 step = board.GetContext().GetGridSize() * board.GetView().GetViewport().GetZoom();
    if ( step <= 0.0 )
        return;
    while ( step < 24.0 )
        step *= 2.0;
    Float64 x = 0.0;
    Float64 y = 0.0;
    board.GetView().GetViewport().ToView( 0.0, 0.0, x, y );
    for ( x -= floor( x / step ) * step; x < area.width; x += step )
        surface.FillRect( CRect( area.left + (Int32) x, area.top, 1, area.height ), colour );
    for ( y -= floor( y / step ) * step; y < area.height; y += step )
        surface.FillRect( CRect( area.left, area.top + (Int32) y, area.width, 1 ), colour );
}

/*-------------------------------------------------------------------------*/

/** The connections from the selected node back to its roots */
void
GetHighlighted( const VECTORGFX::CBoardController& board, GUCEF::set< UInt64 >& connectorIds )
{
    const VECTORGFX::CBoardContext& context = board.GetContext();
    const UInt64 primary = board.GetView().GetSelection().GetPrimary();
    const VECTORGFX::CSceneElement* element = context.GetDocument()->FindElement( primary );
    if ( GUCEF_NULL == element || VECTORGFX::CBoardContext::IsConnector( *element ) )
        return;
    GUCEF::set< UInt64 > nodeIds;
    VECTORGFX::CBoardGraphQuery( *context.GetDocument() ).GetPathToRoots( context.GetNodeId( *context.GetDocument(), primary ), nodeIds, connectorIds );
}

/*-------------------------------------------------------------------------*/

/** Where an element or a row is in pixels of the surface */
bool
GetOutline( const VECTORGFX::CBoardController& board, const CRect& area, UInt64 elementId, CRect& rect )
{
    const VECTORGFX::CBoardContext& context = board.GetContext();
    VECTORGFX::CSceneRect bounds;
    if ( GUCEF_NULL == context.GetDocument()->FindElement( elementId ) || !board.IsVisible( elementId ) || !board.GetMeasure().GetBounds( context, elementId, bounds ) )
        return false;
    rect = ToPixels( board.GetView().GetViewport(), area, bounds );
    return rect.Right() > area.left && rect.left < area.Right() && rect.Bottom() > area.top && rect.top < area.Bottom();
}

/*-------------------------------------------------------------------------*/

void
PaintHandle( const CRect& area, Float64 x, Float64 y, const CColour& fill, const CColour& line, CDrawSurface& surface )
{
    const CRect rect( area.left + Round( x ) - 4, area.top + Round( y ) - 4, 9, 9 );
    surface.FillRect( rect, fill );
    surface.StrokeRect( rect, line, 1 );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** The way of a connection as a thick line, with two arrows for its direction */
void
PaintActiveRoute( const VECTORGFX::CSceneViewport& viewport, const CRect& area, const VECTORGFX::CBoardConnectorRoute& route, bool isReversed, const CColour& colour, CDrawSurface& surface )
{GUCEF_TRACE;

    GUCEF::vector< VECTORGFX::CVector2D > points;
    VECTORGFX::CBoardConnectorRouter::Flatten( route, points );
    Float64 length = 0.0;
    for ( size_t i=0; i<points.size(); ++i )
    {
        Float64 x = 0.0;
        Float64 y = 0.0;
        viewport.ToView( points[ i ].x, points[ i ].y, x, y );
        points[ i ] = VECTORGFX::CVector2D( x, y );
        if ( i > 0 )
            length += sqrt( ( x - points[ i-1 ].x ) * ( x - points[ i-1 ].x ) + ( y - points[ i-1 ].y ) * ( y - points[ i-1 ].y ) );
    }
    const Float64 size = 7.0;
    Float64 done = 0.0;
    Float64 next = length * 0.3;
    for ( size_t i=1; i<points.size(); ++i )
    {
        const VECTORGFX::CVector2D& a = points[ i-1 ];
        const VECTORGFX::CVector2D& b = points[ i ];
        surface.DrawLine( Round( area.left + a.x ), Round( area.top + a.y ), Round( area.left + b.x ), Round( area.top + b.y ), colour, 3 );
        const Float64 part = sqrt( ( b.x - a.x ) * ( b.x - a.x ) + ( b.y - a.y ) * ( b.y - a.y ) );
        while ( part > 0.0 && length > size * 4.0 && next <= done + part && next < length * 0.9 )
        {
            const Float64 forward = isReversed ? -1.0 : 1.0;
            const Float64 alongX = ( b.x - a.x ) / part * forward;
            const Float64 alongY = ( b.y - a.y ) / part * forward;
            const Float64 tipX = area.left + a.x + ( b.x - a.x ) * ( next - done ) / part;
            const Float64 tipY = area.top + a.y + ( b.y - a.y ) * ( next - done ) / part;
            for ( int side=-1; side<=1; side+=2 )
                surface.DrawLine( Round( tipX ), Round( tipY ), Round( tipX - ( alongX + alongY * side ) * size ), Round( tipY - ( alongY - alongX * side ) * size ), colour, 3 );
            next += length * 0.4;
        }
        done += part;
    }
}

}

/*-------------------------------------------------------------------------*/

UInt32
CDiagramCanvasPainter::Paint( VECTORGFX::CBoardController& board, CDiagramDrawingCache& drawings, const CRect& area, const VECTORGFX::CBoardDrawingOptions& options, bool showGrid, CDrawSurface& surface )
{GUCEF_TRACE;

    surface.FillRect( area, ToColour( options.GetColour( "board" ) ) );
    const VECTORGFX::CBoardContext& context = board.GetContext();
    if ( showGrid )
        PaintGrid( board, area, ToColour( options.GetColour( "grid" ) ), surface );
    if ( GUCEF_NULL == context.GetDocument() )
        return 0;

    const VECTORGFX::CSceneViewport& viewport = board.GetView().GetViewport();
    const Float64 zoom = viewport.GetZoom();
    VECTORGFX::CBoardDrawingOptions own( options );
    own.SetZoom( zoom );
    GUCEF::set< UInt64 > highlighted;
    GetHighlighted( board, highlighted );
    GUCEF::vector< UInt64 > ids;
    board.GetElementsIn( viewport.GetVisibleRect(), ids );

    CString name;
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const VECTORGFX::CBoardConnectorRoute* route = board.GetRoutes().FindRoute( ids[ i ] );
        VECTORGFX::CSceneRect bounds;
        if ( GUCEF_NULL != route )
            bounds = route->GetBounds();
        else
        if ( !board.GetMeasure().GetBounds( context, ids[ i ], bounds ) )
            continue;
        // the selection of other elements is an outline in the overlay, which needs no other drawing
        own.SetIsSelected( GUCEF_NULL != route && board.GetView().GetSelection().Contains( ids[ i ] ) );
        own.SetIsHighlighted( GUCEF_NULL != route && highlighted.end() != highlighted.find( ids[ i ] ) );
        own.SetIsSimplified( GUCEF_NULL == route && ( options.IsSimplified() || VECTORGFX::CBoardDrawingBuilder::IsSimplifiedAt( context, ids[ i ], zoom ) ) );
        const CRect rect = ToPixels( viewport, area, bounds );
        if ( drawings.GetDrawing( board, ids[ i ], own, rect.width, rect.height, name ) )
            surface.DrawVector( name, rect, CString::Empty, CDrawSurface::VECTORFIT_STRETCH );
        else
        if ( !name.IsNULLOrEmpty() && GUCEF_NULL == route )
            surface.FillRect( rect, ToColour( options.GetColour( "node" ) ) );
    }

    own.SetIsSelected( false );
    own.SetIsHighlighted( false );
    own.SetIsSimplified( false );
    GUCEF::vector< VECTORGFX::CBoardConnectorRoute > arrows;
    VECTORGFX::CBoardDrawingBuilder::GetOrderArrows( board, ids, arrows );
    for ( size_t i=0; i<arrows.size(); ++i )
    {
        name = drawings.GetOrderArrow( arrows[ i ], own );
        if ( !name.IsNULLOrEmpty() )
            surface.DrawVector( name, ToPixels( viewport, area, arrows[ i ].GetBounds() ), CString::Empty, CDrawSurface::VECTORFIT_STRETCH );
    }
    // a text that nobody can read is left out
    if ( VECTORGFX::CBoardSizeRule().GetTextSize() * zoom < VECTORGFX::CBoardDrawingBuilder::MinLetterSize * 0.7 )
        return drawings.GetRefusedCount();
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const VECTORGFX::CBoardConnectorRoute* route = board.GetRoutes().FindRoute( ids[ i ] );
        Float64 width = 0.0;
        Float64 height = 0.0;
        if ( GUCEF_NULL != route && drawings.GetConnectorLabel( board, ids[ i ], own, name, width, height ) )
            surface.DrawVector( name, ToPixels( viewport, area, VECTORGFX::CSceneRect::Make( route->GetLabelPosition().x - width * 0.5, route->GetLabelPosition().y - height * 0.5, width, height ) ), CString::Empty, CDrawSurface::VECTORFIT_STRETCH );
    }
    return drawings.GetRefusedCount();
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvasPainter::PaintOverlay( VECTORGFX::CBoardController& board, CDiagramDrawingCache& drawings, const CRect& area, const VECTORGFX::CBoardDrawingOptions& options, UInt64 timeInMs, CDrawSurface& surface )
{GUCEF_TRACE;

    const VECTORGFX::CBoardContext& context = board.GetContext();
    if ( GUCEF_NULL == context.GetDocument() )
        return;
    const VECTORGFX::CSceneViewport& viewport = board.GetView().GetViewport();
    const CColour accent = ToColour( options.GetColour( "accent" ) );
    const CColour plain = ToColour( options.GetColour( "board" ) );
    const GUCEF::set< UInt64 >& selected = board.GetView().GetSelection().GetIds();
    CRect rect;

    GUCEF::vector< UInt64 > ids;
    board.GetElementsIn( viewport.GetVisibleRect(), ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const VECTORGFX::CBoardElementState* state = board.GetOverlay().FindState( ids[ i ] );
        if ( GUCEF_NULL == state || !state->IsActiveConnection() )
            continue;
        const VECTORGFX::CBoardConnectorRoute* route = board.GetRoutes().FindRoute( ids[ i ] );
        const VECTORGFX::CBoardStateType* type = context.GetStateTypes().Find( state->GetStateId() );
        if ( GUCEF_NULL != route )
            PaintActiveRoute( viewport, area, *route, state->IsReversed(), ToColour( options.GetColour( GUCEF_NULL != type && !type->GetColour().IsNULLOrEmpty() ? type->GetColour() : CString( "state" ) ) ), surface );
    }
    VECTORGFX::CBoardDrawingBuilder::TSymbolVector symbols;
    VECTORGFX::CBoardDrawingBuilder::GetSymbols( board, ids, options, timeInMs, symbols );
    for ( size_t i=0; i<symbols.size(); ++i )
        if ( symbols[ i ].HasOutline() )
            surface.StrokeRect( ToSurface( area, symbols[ i ].GetOutline() ), ToColour( symbols[ i ].GetPlate(), 0.55 + 0.45 * symbols[ i ].GetActivity() ), symbols[ i ].GetActivity() > 0.0f ? 3 : 2 );

    for ( GUCEF::set< UInt64 >::const_iterator i = selected.begin(); i != selected.end(); ++i )
    {
        const VECTORGFX::CSceneElement* element = context.GetDocument()->FindElement( *i );
        if ( GUCEF_NULL == element || VECTORGFX::CBoardContext::IsConnector( *element ) || !GetOutline( board, area, *i, rect ) )
            continue;
        const Int32 margin = context.IsAttachment( *element ) ? 0 : 2;
        surface.StrokeRect( CRect( rect.left - margin, rect.top - margin, rect.width + margin * 2, rect.height + margin * 2 ), accent, *i == board.GetView().GetSelection().GetPrimary() ? 2 : 1 );
    }

    for ( size_t i=0; i<symbols.size(); ++i )
    {
        const CRect place = ToSurface( area, symbols[ i ].GetRect() );
        const CString name = symbols[ i ].GetText().IsNULLOrEmpty() ? CString() : drawings.GetSymbol( context, symbols[ i ].GetText(), symbols[ i ].GetPlate(), symbols[ i ].GetLetters() );
        if ( !name.IsNULLOrEmpty() )
            surface.DrawVector( name, place, CString::Empty, CDrawSurface::VECTORFIT_STRETCH );
    }

    // the handles of the only selected element, and the ends of a selected connection
    for ( UInt32 i=0; i<8; ++i )
    {
        UInt64 id = 0;
        Float64 x = 0.0;
        Float64 y = 0.0;
        if ( VECTORGFX::CSceneHitTester::GetResizeHandle( board, i, id, x, y ) )
            PaintHandle( area, x, y, plain, accent, surface );
    }
    if ( 1 == selected.size() && context.GetRights().CanConnect() )
    {
        const VECTORGFX::CBoardConnectorRoute* route = board.GetRoutes().FindRoute( *selected.begin() );
        if ( GUCEF_NULL != route && route->GetPoints().size() > 1 && board.IsVisible( *selected.begin() ) )
        {
            const VECTORGFX::CVector2D ends[] = { route->GetPoints().front(), route->GetPoints().back() };
            for ( UInt32 i=0; i<2; ++i )
            {
                Float64 x = 0.0;
                Float64 y = 0.0;
                viewport.ToView( ends[ i ].x, ends[ i ].y, x, y );
                PaintHandle( area, x, y, plain, accent, surface );
            }
        }
    }

    // the running gesture
    const GUCEF::vector< VECTORGFX::CBoardConnectorEnd >& allowed = board.GetAllowedPreviewEnds();
    const CColour allowedColour = ToColour( options.GetColour( "allowed" ) );
    for ( size_t i=0; i<allowed.size(); ++i )
    {
        VECTORGFX::CVector2D position;
        VECTORGFX::TBoardSide side = VECTORGFX::BOARDSIDE_AUTO;
        if ( !allowed[ i ].GetPortId().IsNULLOrEmpty() && board.GetMeasure().GetPortPosition( context, allowed[ i ], position, side ) )
        {
            Float64 x = 0.0;
            Float64 y = 0.0;
            viewport.ToView( position.x, position.y, x, y );
            PaintHandle( area, x, y, allowedColour, plain, surface );
        }
        else
        if ( GetOutline( board, area, allowed[ i ].GetElementId(), rect ) )
        {
            surface.StrokeRect( rect, allowedColour, 1 );
        }
    }
    const VECTORGFX::CBoardConnectorRoute* preview = board.GetPreviewRoute();
    if ( GUCEF_NULL != preview )
    {
        VECTORGFX::CBoardDrawingOptions own( options );
        own.SetZoom( viewport.GetZoom() );
        own.SetIsSelected( true );
        const CString name = drawings.GetPreviewRoute( board, *preview, own );
        if ( !name.IsNULLOrEmpty() )
            surface.DrawVector( name, ToPixels( viewport, area, preview->GetBounds() ), CString::Empty, CDrawSurface::VECTORFIT_STRETCH );
    }
    VECTORGFX::CSceneRect previewRect;
    if ( board.GetPreviewRect( previewRect ) )
    {
        rect = ToPixels( viewport, area, previewRect );
        surface.FillRect( rect, ToColour( options.GetColour( "accent" ), 0.18 ) );
        surface.StrokeRect( rect, accent, 1 );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
