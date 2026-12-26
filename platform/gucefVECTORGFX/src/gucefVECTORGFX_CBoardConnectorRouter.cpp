/*
 *  gucefVECTORGFX: finds the way of a connector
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#include "gucefVECTORGFX_CBoardConnector.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#include "gucefVECTORGFX_CBoardConnectorRoute.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H ? */

#ifndef GUCEF_VECTORGFX_CSHAPEPATH_H
#include "gucefVECTORGFX_CShapePath.h"
#define GUCEF_VECTORGFX_CSHAPEPATH_H
#endif /* GUCEF_VECTORGFX_CSHAPEPATH_H ? */

#include <math.h>


#include "gucefVECTORGFX_CBoardConnectorRouter.h"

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

const UInt32 CurveSegments = 24;
const Float64 OrderLabelDistance = 30.0;

/** Room around the route for the arrow head and the width of the line */
const Float64 BoundsMargin = 14.0;

/*-------------------------------------------------------------------------*/

CVector2D
GetDirection( EBoardSide side )
{
    switch ( side )
    {
        case BOARDSIDE_LEFT:    return CVector2D( -1.0, 0.0 );
        case BOARDSIDE_RIGHT:   return CVector2D( 1.0, 0.0 );
        case BOARDSIDE_TOP:     return CVector2D( 0.0, -1.0 );
        case BOARDSIDE_BOTTOM:  return CVector2D( 0.0, 1.0 );
        default:                return CVector2D( 0.0, 0.0 );
    }
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** The side that looks to the other end, for one that has none of its own */
EBoardSide
GetSideToward( const CVector2D& from, const CVector2D& to )
{
    const Float64 x = to.x - from.x;
    const Float64 y = to.y - from.y;
    if ( fabs( x ) >= fabs( y ) )
        return x < 0.0 ? BOARDSIDE_LEFT : BOARDSIDE_RIGHT;
    return y < 0.0 ? BOARDSIDE_TOP : BOARDSIDE_BOTTOM;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CVector2D
Swapped( const CVector2D& v )
{
    return CVector2D( v.y, v.x );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** Right angles for a way that starts along the x axis */
void
MakeElbows( const CVector2D& start, const CVector2D& startDirection, const CVector2D& end, const CVector2D& endDirection, Float64 margin, GUCEF::vector< CVector2D >& points )
{
    const CVector2D out( start.x + startDirection.x * margin, start.y );
    const CVector2D in( end.x + endDirection.x * margin, end.y + endDirection.y * margin );
    points.push_back( start );
    if ( 0.0 != endDirection.x )
    {
        if ( startDirection.x == endDirection.x )
        {
            // both on the same side: around the one that is further out
            const Float64 x = startDirection.x > 0.0 ? ( out.x > in.x ? out.x : in.x ) : ( out.x < in.x ? out.x : in.x );
            points.push_back( CVector2D( x, start.y ) );
            points.push_back( CVector2D( x, end.y ) );
        }
        else
        if ( ( in.x - out.x ) * startDirection.x >= 0.0 )
        {
            const Float64 x = ( start.x + end.x ) * 0.5;
            points.push_back( CVector2D( x, start.y ) );
            points.push_back( CVector2D( x, end.y ) );
        }
        else
        {
            const Float64 y = ( start.y + end.y ) * 0.5;
            points.push_back( out );
            points.push_back( CVector2D( out.x, y ) );
            points.push_back( CVector2D( in.x, y ) );
            points.push_back( in );
        }
    }
    else
    {
        if ( ( end.x - start.x ) * startDirection.x >= margin && ( start.y - end.y ) * endDirection.y >= margin )
        {
            points.push_back( CVector2D( end.x, start.y ) );
        }
        else
        {
            points.push_back( out );
            points.push_back( CVector2D( out.x, in.y ) );
            points.push_back( in );
        }
    }
    points.push_back( end );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** Takes out points that are there twice or lie between two others on a line */
void
Simplify( GUCEF::vector< CVector2D >& points )
{
    GUCEF::vector< CVector2D > kept;
    for ( size_t i=0; i<points.size(); ++i )
    {
        if ( !kept.empty() && kept.back().x == points[ i ].x && kept.back().y == points[ i ].y )
            continue;
        if ( kept.size() > 1 )
        {
            const CVector2D& a = kept[ kept.size() - 2 ];
            const CVector2D& b = kept.back();
            const CVector2D& c = points[ i ];
            const bool vertical = a.x == b.x && b.x == c.x && ( b.y - a.y ) * ( c.y - b.y ) >= 0.0;
            const bool horizontal = a.y == b.y && b.y == c.y && ( b.x - a.x ) * ( c.x - b.x ) >= 0.0;
            if ( vertical || horizontal )
                kept.pop_back();
        }
        kept.push_back( points[ i ] );
    }
    // a way of no length still has its two ends
    if ( 1 == kept.size() )
        kept.push_back( kept.back() );
    points.swap( kept );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

Float64
Distance( const CVector2D& a, const CVector2D& b )
{
    return sqrt( ( a.x - b.x ) * ( a.x - b.x ) + ( a.y - b.y ) * ( a.y - b.y ) );
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
CBoardConnectorRouter::Route( const CBoardConnector& connector, const CVector2D& start, EBoardSide startSide, const CVector2D& end, EBoardSide endSide, Float64 margin, CBoardConnectorRoute& route )
{GUCEF_TRACE;

    if ( BOARDSIDE_AUTO == startSide || BOARDSIDE_CENTER == startSide )
        startSide = GetSideToward( start, end );
    if ( BOARDSIDE_AUTO == endSide || BOARDSIDE_CENTER == endSide )
        endSide = GetSideToward( end, start );
    const CVector2D startDirection = GetDirection( startSide );
    const CVector2D endDirection = GetDirection( endSide );

    route.GetPoints().clear();
    route.SetStyle( connector.GetRouteStyle() );
    switch ( connector.GetRouteStyle() )
    {
        case BOARDROUTESTYLE_STRAIGHT:
        {
            route.GetPoints().push_back( start );
            route.GetPoints().push_back( end );
            break;
        }
        case BOARDROUTESTYLE_CURVE:
        {
            Float64 reach = Distance( start, end ) * 0.5;
            if ( reach < margin * 2.0 )
                reach = margin * 2.0;
            route.GetPoints().push_back( start );
            route.GetPoints().push_back( CVector2D( start.x + startDirection.x * reach, start.y + startDirection.y * reach ) );
            route.GetPoints().push_back( CVector2D( end.x + endDirection.x * reach, end.y + endDirection.y * reach ) );
            route.GetPoints().push_back( end );
            break;
        }
        default:
        {
            if ( 0.0 != startDirection.x )
            {
                MakeElbows( start, startDirection, end, endDirection, margin, route.GetPoints() );
            }
            else
            {
                MakeElbows( Swapped( start ), Swapped( startDirection ), Swapped( end ), Swapped( endDirection ), margin, route.GetPoints() );
                for ( size_t i=0; i<route.GetPoints().size(); ++i )
                    route.GetPoints()[ i ] = Swapped( route.GetPoints()[ i ] );
            }
            Simplify( route.GetPoints() );
            break;
        }
    }

    GUCEF::vector< CVector2D > points;
    Flatten( route, points );
    route.SetBounds( CSceneRect::Make( points[ 0 ].x, points[ 0 ].y, 0.0, 0.0 ) );
    Float64 length = 0.0;
    for ( size_t i=1; i<points.size(); ++i )
    {
        route.GetBounds().Include( CSceneRect::Make( points[ i ].x, points[ i ].y, 0.0, 0.0 ) );
        length += Distance( points[ i-1 ], points[ i ] );
    }
    route.SetBounds( CSceneRect::Make( route.GetBounds().GetX() - BoundsMargin, route.GetBounds().GetY() - BoundsMargin, route.GetBounds().GetWidth() + 2.0 * BoundsMargin, route.GetBounds().GetHeight() + 2.0 * BoundsMargin ) );
    route.SetLabelPosition( GetPointNearEnd( route, length, true ) );
    route.SetOrderLabelPosition( GetPointNearEnd( route, OrderLabelDistance, false ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBoardConnectorRouter::Flatten( const CBoardConnectorRoute& route, GUCEF::vector< CVector2D >& points )
{GUCEF_TRACE;

    if ( BOARDROUTESTYLE_CURVE != route.GetStyle() || 4 != route.GetPoints().size() )
    {
        points = route.GetPoints();
        return;
    }
    points.clear();
    points.reserve( CurveSegments + 1 );
    const GUCEF::vector< CVector2D >& p = route.GetPoints();
    for ( UInt32 i=0; i<=CurveSegments; ++i )
    {
        const Float64 t = (Float64) i / CurveSegments;
        const Float64 u = 1.0 - t;
        const Float64 a = u * u * u;
        const Float64 b = 3.0 * u * u * t;
        const Float64 c = 3.0 * u * t * t;
        const Float64 d = t * t * t;
        points.push_back( CVector2D( a * p[ 0 ].x + b * p[ 1 ].x + c * p[ 2 ].x + d * p[ 3 ].x, a * p[ 0 ].y + b * p[ 1 ].y + c * p[ 2 ].y + d * p[ 3 ].y ) );
    }
}

/*-------------------------------------------------------------------------*/

CVector2D
CBoardConnectorRouter::GetPointNearEnd( const CBoardConnectorRoute& route, Float64 distance, bool fromStart )
{GUCEF_TRACE;

    GUCEF::vector< CVector2D > points;
    Flatten( route, points );
    if ( points.empty() )
        return CVector2D( 0.0, 0.0 );
    if ( !fromStart )
        std::reverse( points.begin(), points.end() );
    Float64 length = 0.0;
    for ( size_t i=1; i<points.size(); ++i )
        length += Distance( points[ i-1 ], points[ i ] );
    if ( distance > length * 0.5 )
        distance = length * 0.5;
    for ( size_t i=1; i<points.size(); ++i )
    {
        const Float64 part = Distance( points[ i-1 ], points[ i ] );
        if ( distance <= part && part > 0.0 )
        {
            const Float64 t = distance / part;
            return CVector2D( points[ i-1 ].x + ( points[ i ].x - points[ i-1 ].x ) * t, points[ i-1 ].y + ( points[ i ].y - points[ i-1 ].y ) * t );
        }
        distance -= part;
    }
    return points.back();
}

/*-------------------------------------------------------------------------*/

Float64
CBoardConnectorRouter::GetDistance( const CBoardConnectorRoute& route, const CVector2D& point )
{GUCEF_TRACE;

    GUCEF::vector< CVector2D > points;
    Flatten( route, points );
    Float64 nearest = points.empty() ? 1e300 : Distance( points[ 0 ], point );
    for ( size_t i=1; i<points.size(); ++i )
    {
        const CVector2D& a = points[ i-1 ];
        const CVector2D& b = points[ i ];
        const Float64 x = b.x - a.x;
        const Float64 y = b.y - a.y;
        const Float64 square = x * x + y * y;
        Float64 t = square > 0.0 ? ( ( point.x - a.x ) * x + ( point.y - a.y ) * y ) / square : 0.0;
        t = t < 0.0 ? 0.0 : ( t > 1.0 ? 1.0 : t );
        const Float64 distance = Distance( CVector2D( a.x + x * t, a.y + y * t ), point );
        if ( distance < nearest )
            nearest = distance;
    }
    return nearest;
}

/*-------------------------------------------------------------------------*/

bool
CBoardConnectorRouter::MakePath( const CBoardConnectorRoute& route, CShapePath& path )
{GUCEF_TRACE;

    path.Clear();
    if ( route.GetPoints().size() < 2 )
        return false;
    path.MoveTo( route.GetPoints()[ 0 ].x, route.GetPoints()[ 0 ].y );
    if ( BOARDROUTESTYLE_CURVE == route.GetStyle() && 4 == route.GetPoints().size() )
    {
        path.CubicTo( route.GetPoints()[ 1 ].x, route.GetPoints()[ 1 ].y, route.GetPoints()[ 2 ].x, route.GetPoints()[ 2 ].y, route.GetPoints()[ 3 ].x, route.GetPoints()[ 3 ].y );
        return true;
    }
    for ( size_t i=1; i<route.GetPoints().size(); ++i )
        path.LineTo( route.GetPoints()[ i ].x, route.GetPoints()[ i ].y );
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
