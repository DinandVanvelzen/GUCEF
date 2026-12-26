/*
 *  gucefVECTORGFX: the ways of the connectors of a board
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

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#include "gucefVECTORGFX_CBoardConnector.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTER_H
#include "gucefVECTORGFX_CBoardConnectorRouter.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTER_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#include <math.h>


#include "gucefVECTORGFX_CBoardRouteCache.h"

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

const Float64 RouteMargin = 20.0;
const Float64 OrderLabelDistance = 30.0;

/*-------------------------------------------------------------------------*/

/** The end at the side that looks to the other element, for an end that names none */
void
ChooseSide( const CBoardContext& context, const CBoardMeasure& measure, const CBoardConnectorEnd& end, const CVector2D& other, CVector2D& position, EBoardSide& side )
{
    CSceneRect bounds;
    if ( ( BOARDSIDE_AUTO != side && BOARDSIDE_CENTER != side ) || 0 == end.GetElementId() || !measure.GetBounds( context, end.GetElementId(), bounds ) )
        return;
    const Float64 x = other.x - position.x;
    const Float64 y = other.y - position.y;
    if ( fabs( x ) * bounds.GetHeight() >= fabs( y ) * bounds.GetWidth() )
    {
        side = x < 0.0 ? BOARDSIDE_LEFT : BOARDSIDE_RIGHT;
        position = CVector2D( x < 0.0 ? bounds.GetX() : bounds.GetX() + bounds.GetWidth(), bounds.GetY() + bounds.GetHeight() * 0.5 );
    }
    else
    {
        side = y < 0.0 ? BOARDSIDE_TOP : BOARDSIDE_BOTTOM;
        position = CVector2D( bounds.GetX() + bounds.GetWidth() * 0.5, y < 0.0 ? bounds.GetY() : bounds.GetY() + bounds.GetHeight() );
    }
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CBoardRouteCache::CBoardRouteCache( void )
    : m_routes()
    , m_computedCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardRouteCache::~CBoardRouteCache()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBoardRouteCache::MakeRoute( const CBoardContext& context, const CBoardMeasure& measure, const CBoardConnector& connector, CBoardConnectorRoute& route )
{GUCEF_TRACE;

    CVector2D start;
    CVector2D end;
    EBoardSide startSide = BOARDSIDE_AUTO;
    EBoardSide endSide = BOARDSIDE_AUTO;
    if ( !measure.GetPortPosition( context, connector.GetSource(), start, startSide ) || !measure.GetPortPosition( context, connector.GetTarget(), end, endSide ) )
        return false;
    const CVector2D startCentre( start );
    ChooseSide( context, measure, connector.GetSource(), end, start, startSide );
    ChooseSide( context, measure, connector.GetTarget(), startCentre, end, endSide );
    if ( !CBoardConnectorRouter::Route( connector, start, startSide, end, endSide, RouteMargin, route ) )
        return false;
    CBoardPort port;
    if ( GUCEF_NULL != context.GetDocument() && context.FindPort( *context.GetDocument(), connector.GetSource().GetElementId(), connector.GetSource().GetPortId(), port ) )
    {
        const CBoardPortType* type = context.GetPortTypes().Find( port.GetTypeId() );
        if ( GUCEF_NULL != type && type->IsOrderLabelNearSource() )
            route.SetOrderLabelPosition( CBoardConnectorRouter::GetPointNearEnd( route, OrderLabelDistance, true ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CBoardConnectorRoute*
CBoardRouteCache::GetRoute( const CBoardContext& context, const CBoardMeasure& measure, UInt64 connectorId )
{GUCEF_TRACE;

    const CBoardConnectorRoute* known = FindRoute( connectorId );
    if ( GUCEF_NULL != known )
        return known;
    const CSceneElement* element = GUCEF_NULL != context.GetDocument() ? context.GetDocument()->FindElement( connectorId ) : GUCEF_NULL;
    CBoardConnector connector;
    CBoardConnectorRoute route;
    if ( GUCEF_NULL == element || !CBoardConnector::FromElement( *element, connector ) || !MakeRoute( context, measure, connector, route ) )
        return GUCEF_NULL;
    ++m_computedCount;
    return &(*m_routes.insert( std::pair< const UInt64, CBoardConnectorRoute >( connectorId, route ) ).first).second;
}

/*-------------------------------------------------------------------------*/

const CBoardConnectorRoute*
CBoardRouteCache::FindRoute( UInt64 connectorId ) const
{GUCEF_TRACE;

    TBoardConnectorRouteMap::const_iterator i = m_routes.find( connectorId );
    return i == m_routes.end() ? GUCEF_NULL : &(*i).second;
}

/*-------------------------------------------------------------------------*/

void
CBoardRouteCache::InvalidateElement( const CSceneDocument& document, UInt64 elementId )
{GUCEF_TRACE;

    const GUCEF::set< UInt64 >& referrers = document.GetReferrers( elementId );
    for ( GUCEF::set< UInt64 >::const_iterator i = referrers.begin(); i != referrers.end(); ++i )
        m_routes.erase( *i );
}

/*-------------------------------------------------------------------------*/

void
CBoardRouteCache::InvalidateConnector( UInt64 connectorId )
{GUCEF_TRACE;

    m_routes.erase( connectorId );
}

/*-------------------------------------------------------------------------*/

void
CBoardRouteCache::Clear( void )
{GUCEF_TRACE;

    m_routes.clear();
}

/*-------------------------------------------------------------------------*/

UInt64
CBoardRouteCache::GetComputedCount( void ) const
{GUCEF_TRACE;

    return m_computedCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
