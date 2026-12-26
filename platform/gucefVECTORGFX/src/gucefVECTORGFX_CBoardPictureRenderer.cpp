/*
 *  gucefVECTORGFX: draws a board into a picture without a window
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

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H
#include "gucefVECTORGFX_CBoardDrawingOptions.h"
#define GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H
#endif /* GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H ? */

#ifndef GUCEF_VECTORGFX_CSCENERECT_H
#include "gucefVECTORGFX_CSceneRect.h"
#define GUCEF_VECTORGFX_CSCENERECT_H
#endif /* GUCEF_VECTORGFX_CSCENERECT_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#include "gucefVECTORGFX_CBoardConnectorRoute.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDDRAWINGBUILDER_H
#include "gucefVECTORGFX_CBoardDrawingBuilder.h"
#define GUCEF_VECTORGFX_CBOARDDRAWINGBUILDER_H
#endif /* GUCEF_VECTORGFX_CBOARDDRAWINGBUILDER_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGRENDERER_H
#include "gucefVECTORGFX_CDrawingRenderer.h"
#define GUCEF_VECTORGFX_CDRAWINGRENDERER_H
#endif /* GUCEF_VECTORGFX_CDRAWINGRENDERER_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#include "gucefVECTORGFX_CBoardPictureRenderer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Draws a drawing into a rectangle of the target */
bool
DrawInto( CDrawingRenderer& renderer, const TDrawingNoLockPtr& drawing, const CSceneRect& rect, IMAGE::CPixelMap& target )
{
    if ( drawing.IsNULL() || drawing->GetWidth() <= 0.0 || drawing->GetHeight() <= 0.0 )
        return true;
    const CAffine2D place = CAffine2D( rect.GetWidth() / drawing->GetWidth(), 0.0, 0.0, rect.GetHeight() / drawing->GetHeight(), rect.GetX(), rect.GetY() );
    return renderer.Render( *drawing, CDrawingParameters(), target, place );
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
CBoardPictureRenderer::Render( CBoardController& controller, const CSceneRect& area, UInt32 width, UInt32 height, const CBoardDrawingOptions& options, IMAGE::CImage& image )
{GUCEF_TRACE;

    const CBoardContext& context = controller.GetContext();
    if ( GUCEF_NULL == context.GetDocument() || 0 == width || 0 == height || area.GetWidth() <= 0.0 || area.GetHeight() <= 0.0 )
        return false;
    IMAGE::TPixelMapPtr target( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) );
    const SRgba8 board = options.GetColour( "board" );
    UInt8* pixels = static_cast< UInt8* >( target->GetDataPtr() );
    for ( UInt32 i=0; i<width * height; ++i )
    {
        pixels[ i * 4 ] = board.r;
        pixels[ i * 4 + 1 ] = board.g;
        pixels[ i * 4 + 2 ] = board.b;
        pixels[ i * 4 + 3 ] = 255;
    }

    // the view of the picture instead of that of the window
    const CSceneViewport shown = controller.GetView().GetViewport();
    CSceneViewport viewport;
    viewport.SetViewSize( width, height );
    const Float64 zoomX = width / area.GetWidth();
    const Float64 zoomY = height / area.GetHeight();
    viewport.SetZoom( zoomX < zoomY ? zoomX : zoomY );
    const Float64 zoom = viewport.GetZoom();
    viewport.SetOrigin( area.GetX() - ( width / zoom - area.GetWidth() ) * 0.5, area.GetY() - ( height / zoom - area.GetHeight() ) * 0.5 );
    controller.GetView().SetViewport( viewport );

    CDrawingRenderer renderer;
    GUCEF::vector< UInt64 > ids;
    controller.GetElementsIn( viewport.GetVisibleRect(), ids );
    bool good = true;
    CBoardDrawingOptions own( options );
    own.SetZoom( zoom );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const CBoardConnectorRoute* route = controller.GetRoutes().FindRoute( ids[ i ] );
        CSceneRect rect;
        TDrawingNoLockPtr drawing;
        own.SetIsSelected( options.IsSelected() && controller.GetView().GetSelection().Contains( ids[ i ] ) );
        if ( GUCEF_NULL != route )
        {
            rect = route->GetBounds();
            drawing = CBoardDrawingBuilder::BuildConnector( context, ids[ i ], *route, own );
        }
        else
        if ( controller.GetMeasure().GetBounds( context, ids[ i ], rect ) )
        {
            own.SetIsSimplified( options.IsSimplified() || CBoardDrawingBuilder::IsSimplifiedAt( context, ids[ i ], zoom ) );
            drawing = CBoardDrawingBuilder::BuildElement( context, controller.GetMeasure(), ids[ i ], own );
        }
        Float64 x = 0.0;
        Float64 y = 0.0;
        viewport.ToView( rect.GetX(), rect.GetY(), x, y );
        good = DrawInto( renderer, drawing, CSceneRect::Make( x, y, rect.GetWidth() * zoom, rect.GetHeight() * zoom ), *target ) && good;
    }
    GUCEF::vector< CBoardConnectorRoute > arrows;
    CBoardDrawingBuilder::GetOrderArrows( controller, ids, arrows );
    for ( size_t i=0; i<arrows.size(); ++i )
    {
        Float64 x = 0.0;
        Float64 y = 0.0;
        viewport.ToView( arrows[ i ].GetBounds().GetX(), arrows[ i ].GetBounds().GetY(), x, y );
        good = DrawInto( renderer, CBoardDrawingBuilder::BuildOrderArrow( arrows[ i ], own ), CSceneRect::Make( x, y, arrows[ i ].GetBounds().GetWidth() * zoom, arrows[ i ].GetBounds().GetHeight() * zoom ), *target ) && good;
    }
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const CBoardConnectorRoute* route = controller.GetRoutes().FindRoute( ids[ i ] );
        const TDrawingNoLockPtr label = GUCEF_NULL != route ? CBoardDrawingBuilder::BuildConnectorLabel( context, ids[ i ], own ) : TDrawingNoLockPtr();
        if ( label.IsNULL() || CBoardSizeRule().GetTextSize() * zoom < CBoardDrawingBuilder::MinLetterSize * 0.7 )
            continue;
        Float64 x = 0.0;
        Float64 y = 0.0;
        viewport.ToView( route->GetLabelPosition().x, route->GetLabelPosition().y, x, y );
        const Float64 labelWidth = label->GetWidth() * zoom;
        const Float64 labelHeight = label->GetHeight() * zoom;
        good = DrawInto( renderer, label, CSceneRect::Make( x - labelWidth * 0.5, y - labelHeight * 0.5, labelWidth, labelHeight ), *target ) && good;
    }
    CBoardDrawingBuilder::TSymbolVector symbols;
    CBoardDrawingBuilder::GetSymbols( controller, ids, options, 0, symbols );
    for ( size_t i=0; i<symbols.size(); ++i )
        good = DrawInto( renderer, CBoardDrawingBuilder::BuildSymbol( context, symbols[ i ].GetText(), symbols[ i ].GetPlate(), symbols[ i ].GetLetters() ), symbols[ i ].GetRect(), *target ) && good;

    controller.GetView().SetViewport( shown );
    image.Assign( target );
    return good;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
