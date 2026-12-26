/*
 *  gucefVECTORGFX: finds what is at a point of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDMEASURE_H
#include "gucefVECTORGFX_CBoardMeasure.h"
#define GUCEF_VECTORGFX_CBOARDMEASURE_H
#endif /* GUCEF_VECTORGFX_CBOARDMEASURE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDPLACE_H
#include "gucefVECTORGFX_CBoardPlace.h"
#define GUCEF_VECTORGFX_CBOARDPLACE_H
#endif /* GUCEF_VECTORGFX_CBOARDPLACE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDROUTECACHE_H
#include "gucefVECTORGFX_CBoardRouteCache.h"
#define GUCEF_VECTORGFX_CBOARDROUTECACHE_H
#endif /* GUCEF_VECTORGFX_CBOARDROUTECACHE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDVIEWSTATE_H
#include "gucefVECTORGFX_CBoardViewState.h"
#define GUCEF_VECTORGFX_CBOARDVIEWSTATE_H
#endif /* GUCEF_VECTORGFX_CBOARDVIEWSTATE_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEINDEX_H
#include "gucefVECTORGFX_CSceneIndex.h"
#define GUCEF_VECTORGFX_CSCENEINDEX_H
#endif /* GUCEF_VECTORGFX_CSCENEINDEX_H ? */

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

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#include <math.h>

#include "gucefVECTORGFX_CSceneHitTester.h"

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

const Float64 CSceneHitTester::MinTargetSize = 24.0;
const Float64 CSceneHitTester::SymbolSize = 20.0;

/*-------------------------------------------------------------------------*/

namespace {

CSceneRect
MakeTarget( Float64 x, Float64 y )
{
    const Float64 size = CSceneHitTester::MinTargetSize;
    return CSceneRect::Make( x - size * 0.5, y - size * 0.5, size, size );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** At least the size of a target, with the same middle */
CSceneRect
MakeTarget( const CSceneRect& rect )
{
    const Float64 size = CSceneHitTester::MinTargetSize;
    const Float64 width = rect.GetWidth() > size ? rect.GetWidth() : size;
    const Float64 height = rect.GetHeight() > size ? rect.GetHeight() : size;
    return CSceneRect::Make( rect.GetX() + ( rect.GetWidth() - width ) * 0.5, rect.GetY() + ( rect.GetHeight() - height ) * 0.5, width, height );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CSceneRect
ToView( const CSceneViewport& viewport, const CSceneRect& rect )
{
    Float64 viewX = 0.0;
    Float64 viewY = 0.0;
    viewport.ToView( rect.GetX(), rect.GetY(), viewX, viewY );
    return CSceneRect::Make( viewX, viewY, rect.GetWidth() * viewport.GetZoom(), rect.GetHeight() * viewport.GetZoom() );
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CSceneHitTester::CSceneHitTester( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneHitTester::~CSceneHitTester()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSceneHitTester::GetSymbolRect( const CBoardController& controller, UInt64 elementId, EBoardPlaceKind kind, UInt32 index, CSceneRect& rect )
{GUCEF_TRACE;

    const CBoardContext& context = controller.GetContext();
    const CSceneElement* element = context.GetDocument()->FindElement( elementId );
    if ( GUCEF_NULL == element )
        return false;
    const CSceneViewport& viewport = controller.GetView().GetViewport();
    Float64 x = 0.0;
    Float64 y = 0.0;
    if ( CBoardContext::IsConnector( *element ) )
    {
        const CBoardConnectorRoute* route = controller.GetRoutes().FindRoute( elementId );
        if ( GUCEF_NULL == route )
            return false;
        viewport.ToView( route->GetLabelPosition().x, route->GetLabelPosition().y, x, y );
        if ( BOARDPLACEKIND_MARK == kind )
            y -= SymbolSize;
        else
            y += SymbolSize;
        x += index * SymbolSize;
    }
    else
    {
        CSceneRect bounds;
        if ( !controller.GetMeasure().GetBounds( context, elementId, bounds ) )
            return false;
        bounds = ToView( viewport, bounds );
        if ( context.IsAttachment( *element ) )
        {
            x = BOARDPLACEKIND_MARK == kind ? bounds.GetX() + index * SymbolSize : bounds.GetX() + bounds.GetWidth() - SymbolSize * 0.5;
            y = bounds.GetY() + bounds.GetHeight() * 0.5;
        }
        else
        {
            x = BOARDPLACEKIND_MARK == kind ? bounds.GetX() + index * SymbolSize : bounds.GetX() + bounds.GetWidth();
            y = BOARDPLACEKIND_FOLD_MARK == kind ? bounds.GetY() + bounds.GetHeight() : bounds.GetY();
        }
    }
    rect = CSceneRect::Make( x - SymbolSize * 0.5, y - SymbolSize * 0.5, SymbolSize, SymbolSize );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneHitTester::GetOrderLabelRect( const CBoardController& controller, UInt64 connectorId, CSceneRect& rect )
{GUCEF_TRACE;

    const CBoardConnectorRoute* route = controller.GetRoutes().FindRoute( connectorId );
    if ( GUCEF_NULL == route )
        return false;
    // the size on the screen does not follow the zoom below 1
    const Float64 zoom = controller.GetView().GetViewport().GetZoom();
    const Float64 size = zoom > 1.0 ? SymbolSize * zoom : SymbolSize;
    Float64 x = 0.0;
    Float64 y = 0.0;
    controller.GetView().GetViewport().ToView( route->GetOrderLabelPosition().x, route->GetOrderLabelPosition().y, x, y );
    rect = CSceneRect::Make( x - size * 0.5, y - size * 0.5, size, size );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneHitTester::GetResizeHandle( const CBoardController& controller, UInt32 index, UInt64& elementId, Float64& viewX, Float64& viewY )
{GUCEF_TRACE;

    const CBoardContext& context = controller.GetContext();
    const GUCEF::set< UInt64 >& ids = controller.GetView().GetSelection().GetIds();
    if ( 1 != ids.size() || index > 7 )
        return false;
    elementId = *ids.begin();
    const CSceneElement* element = context.GetDocument()->FindElement( elementId );
    CSceneRect bounds;
    if ( GUCEF_NULL == element || CBoardContext::IsConnector( *element ) || CBoardContext::IsLayer( *element ) || element->GetTypeId() == CBoardElementType::Group ||
         context.IsAttachment( *element ) || context.GetType( *element ).GetSizeRule().IsFromContent() || !context.GetRights( *element ).CanEdit() ||
         !controller.IsVisible( elementId ) || !controller.GetMeasure().GetBounds( context, elementId, bounds ) )
        return false;
    static const Float64 places[ 8 ][ 2 ] = { { 0.0, 0.0 }, { 0.5, 0.0 }, { 1.0, 0.0 }, { 1.0, 0.5 }, { 1.0, 1.0 }, { 0.5, 1.0 }, { 0.0, 1.0 }, { 0.0, 0.5 } };
    controller.GetView().GetViewport().ToView( bounds.GetX() + bounds.GetWidth() * places[ index ][ 0 ], bounds.GetY() + bounds.GetHeight() * places[ index ][ 1 ], viewX, viewY );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneHitTester::HitTest( const CBoardController& controller, Float64 viewX, Float64 viewY, CBoardPlace& place ) const
{GUCEF_TRACE;

    place = CBoardPlace();
    const CBoardContext& context = controller.GetContext();
    if ( GUCEF_NULL == context.GetDocument() )
        return false;
    const CSceneDocument& document = *context.GetDocument();
    const CBoardViewState& view = controller.GetView();
    const Float64 zoom = view.GetViewport().GetZoom();
    Float64 sceneX = 0.0;
    Float64 sceneY = 0.0;
    view.GetViewport().ToScene( viewX, viewY, sceneX, sceneY );
    place.SetX( sceneX );
    place.SetY( sceneY );
    place.SetKind( BOARDPLACEKIND_EMPTY );

    // symbols and labels reach over the element they belong to
    const Float64 reach = ( MinTargetSize + 3.0 * SymbolSize ) / zoom;
    GUCEF::vector< UInt64 > found;
    controller.GetElementsIn( CSceneRect::Make( place.GetX() - reach, place.GetY() - reach, 2.0 * reach, 2.0 * reach ), found );

    Float64 x = 0.0;
    Float64 y = 0.0;
    for ( UInt32 i=0; i<8; ++i )
    {
        UInt64 id = 0;
        if ( GetResizeHandle( controller, i, id, x, y ) && fabs( viewX - x ) <= 6.0 && fabs( viewY - y ) <= 6.0 )
        {
            place.SetKind( BOARDPLACEKIND_RESIZE_HANDLE );
            place.SetElementId( id );
            place.SetZoneIndex( i );
            return true;
        }
    }

    for ( size_t i=found.size(); i>0; --i )
    {
        const UInt64 id = found[ i-1 ];
        const CSceneElement& element = *document.FindElement( id );
        CSceneRect rect;
        if ( CBoardContext::IsConnector( element ) )
        {
            if ( controller.GetOrderNumber( id ) > 0 && GetOrderLabelRect( controller, id, rect ) && MakeTarget( rect ).Contains( viewX, viewY ) )
            {
                place.SetKind( BOARDPLACEKIND_ORDER_LABEL );
                place.SetElementId( id );
                return true;
            }
            const CBoardConnectorRoute* route = view.GetSelection().Contains( id ) ? controller.GetRoutes().FindRoute( id ) : GUCEF_NULL;
            if ( GUCEF_NULL != route )
            {
                for ( UInt32 end=0; end<2; ++end )
                {
                    const CVector2D& point = 0 == end ? route->GetPoints().front() : route->GetPoints().back();
                    view.GetViewport().ToView( point.x, point.y, x, y );
                    if ( MakeTarget( x, y ).Contains( viewX, viewY ) )
                    {
                        place.SetKind( BOARDPLACEKIND_CONNECTOR_END );
                        place.SetElementId( id );
                        place.SetIsSourceEnd( 0 == end );
                        return true;
                    }
                }
            }
        }
    }

    // from the front to the back: an element hides what is behind it
    for ( size_t i=found.size(); i>0; --i )
    {
        const UInt64 id = found[ i-1 ];
        const CSceneElement& element = *document.FindElement( id );
        if ( context.IsAttachment( element ) )
            continue;
        const bool isConnector = CBoardContext::IsConnector( element );
        CSceneRect rect;

        // the symbols of the element and of its rows
        CBoardMeasuredElement measured;
        if ( !isConnector )
            controller.GetMeasure().Measure( context, id, measured );
        for ( size_t row=0; row<=measured.GetAttachments().size(); ++row )
        {
            const UInt64 owner = 0 == row ? id : measured.GetAttachments()[ row-1 ].GetElementId();
            TBoardMarkVector marks;
            controller.GetMarks( owner, marks );
            for ( size_t mark=0; mark<marks.size(); ++mark )
            {
                if ( GetSymbolRect( controller, owner, BOARDPLACEKIND_MARK, (UInt32) mark, rect ) && MakeTarget( rect ).Contains( viewX, viewY ) )
                {
                    place.SetKind( BOARDPLACEKIND_MARK );
                    place.SetElementId( owner );
                    place.SetMarkType( marks[ mark ].GetTypeId() );
                    return true;
                }
            }
            EBoardProblemSeverity severity = BOARDPROBLEMSEVERITY_NOTE;
            if ( controller.GetProblemSeverity( owner, severity ) && GetSymbolRect( controller, owner, BOARDPLACEKIND_BADGE, 0, rect ) && MakeTarget( rect ).Contains( viewX, viewY ) )
            {
                place.SetKind( BOARDPLACEKIND_BADGE );
                place.SetElementId( owner );
                return true;
            }
        }
        if ( isConnector )
            continue;
        if ( controller.CanFold( id ) && GetSymbolRect( controller, id, BOARDPLACEKIND_FOLD_MARK, 0, rect ) && MakeTarget( rect ).Contains( viewX, viewY ) )
        {
            place.SetKind( BOARDPLACEKIND_FOLD_MARK );
            place.SetElementId( id );
            return true;
        }

        CSceneRect bounds;
        if ( !controller.GetMeasure().GetBounds( context, id, bounds ) )
            continue;
        const CSceneRect onScreen = ToView( view.GetViewport(), bounds );
        const bool inside = onScreen.Contains( viewX, viewY );

        // on a small node the ports leave its middle free
        Float64 inward = onScreen.GetWidth() * 0.25;
        if ( inward > MinTargetSize * 0.5 )
            inward = MinTargetSize * 0.5;
        Float64 nearest = 1e300;
        for ( size_t port=0; port<measured.GetPorts().size(); ++port )
        {
            const CBoardMeasuredPart& part = measured.GetPorts()[ port ];
            view.GetViewport().ToView( bounds.GetX() + part.GetRect().GetX(), bounds.GetY() + part.GetRect().GetY(), x, y );
            const Float64 distanceX = fabs( viewX - x );
            const Float64 distanceY = fabs( viewY - y );
            if ( distanceX > MinTargetSize * 0.5 || distanceY > MinTargetSize * 0.5 || ( inside && distanceX > inward ) )
                continue;
            if ( distanceX + distanceY < nearest )
            {
                nearest = distanceX + distanceY;
                place.SetKind( BOARDPLACEKIND_PORT );
                place.SetElementId( part.GetElementId() );
                place.SetPortId( part.GetPortId() );
            }
        }
        if ( nearest < 1e300 )
            return true;
        if ( !inside )
            continue;

        if ( element.GetTypeId() == CBoardElementType::Frame )
        {
            // the inside of a frame is empty space, its title and its border are the frame
            const Float64 title = ( context.GetType( element ).GetSizeRule().GetTitleSize() * 1.5 + 6.0 ) * zoom;
            const bool onBorder = viewX - onScreen.GetX() < 6.0 || onScreen.GetX() + onScreen.GetWidth() - viewX < 6.0 || onScreen.GetY() + onScreen.GetHeight() - viewY < 6.0 ||
                                  viewY - onScreen.GetY() < ( title > 6.0 ? title : 6.0 );
            if ( !onBorder )
            {
                if ( 0 == place.GetElementId() )
                    place.SetElementId( id );
                continue;
            }
        }
        place.SetElementId( id );
        place.SetKind( BOARDPLACEKIND_ELEMENT );
        for ( size_t row=0; row<measured.GetAttachments().size(); ++row )
        {
            CSceneRect rowRect = measured.GetAttachments()[ row ].GetRect();
            rowRect.SetX( rowRect.GetX() + bounds.GetX() );
            rowRect.SetY( rowRect.GetY() + bounds.GetY() );
            if ( rowRect.Contains( place.GetX(), place.GetY() ) )
            {
                place.SetElementId( measured.GetAttachments()[ row ].GetElementId() );
                place.SetZoneId( measured.GetAttachments()[ row ].GetZoneId() );
            }
        }
        return true;
    }

    const UInt64 frameId = place.GetElementId();
    Float64 nearest = MinTargetSize * 0.5 / zoom;
    for ( size_t i=found.size(); i>0; --i )
    {
        const CBoardConnectorRoute* route = controller.GetRoutes().FindRoute( found[ i-1 ] );
        if ( GUCEF_NULL == route )
            continue;
        const Float64 distance = CBoardConnectorRouter::GetDistance( *route, CVector2D( place.GetX(), place.GetY() ) );
        if ( distance < nearest )
        {
            nearest = distance;
            place.SetKind( BOARDPLACEKIND_CONNECTOR );
            place.SetElementId( found[ i-1 ] );
        }
    }
    if ( BOARDPLACEKIND_CONNECTOR != place.GetKind() )
        place.SetElementId( frameId );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneHitTester::HitTestDrop( const CBoardController& controller, const CORE::CString& typeId, Float64 viewX, Float64 viewY, CBoardPlace& place ) const
{GUCEF_TRACE;

    if ( !HitTest( controller, viewX, viewY, place ) )
        return false;
    const CBoardContext& context = controller.GetContext();
    const CBoardElementType* type = context.GetElementTypes().Find( typeId );
    if ( ( GUCEF_NULL != type && !type->IsAttachment() ) || 0 == place.GetElementId() || BOARDPLACEKIND_CONNECTOR == place.GetKind() || BOARDPLACEKIND_EMPTY == place.GetKind() )
        return true;
    const UInt64 nodeId = context.GetNodeId( *context.GetDocument(), place.GetElementId() );
    const CSceneElement* node = context.GetDocument()->FindElement( nodeId );
    const CBoardElementType* nodeType = GUCEF_NULL != node ? context.FindType( *node ) : GUCEF_NULL;
    CBoardMeasuredElement measured;
    CSceneRect bounds;
    if ( GUCEF_NULL == nodeType || nodeType->GetZones().empty() || !controller.GetMeasure().Measure( context, nodeId, measured ) || !controller.GetMeasure().GetBounds( context, nodeId, bounds ) )
        return true;

    // the zone whose rows, or whose place without rows, are nearest
    const Float64 y = place.GetY() - bounds.GetY();
    Float64 nearest = 1e300;
    for ( size_t zone=0; zone<nodeType->GetZones().size(); ++zone )
    {
        const CBoardZone& candidate = nodeType->GetZones()[ zone ];
        if ( !candidate.Accepts( typeId ) )
            continue;
        UInt32 index = 0;
        Float64 distance = 1e300;
        bool hasRows = false;
        for ( size_t row=0; row<measured.GetAttachments().size(); ++row )
        {
            const CBoardMeasuredPart& part = measured.GetAttachments()[ row ];
            if ( part.GetZoneId() != candidate.GetId() )
                continue;
            hasRows = true;
            const Float64 middle = part.GetRect().GetY() + part.GetRect().GetHeight() * 0.5;
            if ( y > middle )
                ++index;
            if ( fabs( y - middle ) < distance )
                distance = fabs( y - middle );
        }
        if ( !hasRows )
            distance = fabs( y - ( candidate.IsAboveTitle() ? 0.0 : measured.GetHeight() ) );
        if ( distance < nearest )
        {
            nearest = distance;
            place.SetKind( BOARDPLACEKIND_ZONE );
            place.SetElementId( nodeId );
            place.SetPortId( CORE::CString() );
            place.SetZoneId( candidate.GetId() );
            place.SetZoneIndex( index );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
