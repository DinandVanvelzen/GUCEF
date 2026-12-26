/*
 *  gucefVECTORGFX_TestApp: Tests of the routes of the connectors of a board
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestBoardModel.h"

#include "TestPixelHelpers.h"

#include "TestBoardRouting.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::VECTORGFX;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBoardRoutingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.BoardRouting" );

    GUCEF_TESTFW_TESTCASE( "Board: right-angled routes leave and enter along the sides" )
    try
    {
        const EBoardSide sides[ 4 ] = { BOARDSIDE_LEFT, BOARDSIDE_RIGHT, BOARDSIDE_TOP, BOARDSIDE_BOTTOM };
        const Float64 directions[ 4 ][ 2 ] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
        TestPixels::CRandom random( 3 );
        CBoardConnector connector;
        connector.SetRouteStyle( BOARDROUTESTYLE_ELBOW );
        for ( UInt32 i=0; i<2000; ++i )
        {
            const UInt32 a = random.Next() % 4;
            const UInt32 b = random.Next() % 4;
            const CVector2D start( (Float64) ( random.Next() % 1000 ), (Float64) ( random.Next() % 1000 ) );
            const CVector2D end( (Float64) ( random.Next() % 1000 ), (Float64) ( random.Next() % 1000 ) );
            CBoardConnectorRoute route;
            ASSERT_TRUE( CBoardConnectorRouter::Route( connector, start, sides[ a ], end, sides[ b ], 16.0, route ) );
            const GUCEF::vector< CVector2D >& p = route.GetPoints();
            ASSERT_TRUE( p.size() >= 2 && p.front().x == start.x && p.front().y == start.y && p.back().x == end.x && p.back().y == end.y );
            for ( size_t n=1; n<p.size(); ++n )
                ASSERT_TRUE( p[ n ].x == p[ n-1 ].x || p[ n ].y == p[ n-1 ].y );
            ASSERT_TRUE( ( p[ 1 ].x - p[ 0 ].x ) * directions[ a ][ 0 ] + ( p[ 1 ].y - p[ 0 ].y ) * directions[ a ][ 1 ] >= 0.0 );
            const size_t last = p.size() - 1;
            ASSERT_TRUE( ( p[ last-1 ].x - p[ last ].x ) * directions[ b ][ 0 ] + ( p[ last-1 ].y - p[ last ].y ) * directions[ b ][ 1 ] >= 0.0 );
            for ( size_t n=0; n<p.size(); ++n )
                ASSERT_TRUE( route.GetBounds().Contains( p[ n ].x, p[ n ].y ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: straight and curved routes, distances and labels" )
    try
    {
        CBoardConnector connector;
        connector.SetRouteStyle( BOARDROUTESTYLE_STRAIGHT );
        CBoardConnectorRoute route;
        ASSERT_TRUE( CBoardConnectorRouter::Route( connector, CVector2D( 0, 0 ), BOARDSIDE_RIGHT, CVector2D( 100, 0 ), BOARDSIDE_LEFT, 16.0, route ) );
        ASSERT_TRUE( 2 == route.GetPoints().size() && 50.0 == route.GetLabelPosition().x && 70.0 == route.GetOrderLabelPosition().x );
        ASSERT_TRUE( 5.0 == CBoardConnectorRouter::GetDistance( route, CVector2D( 40, 5 ) ) && 10.0 == CBoardConnectorRouter::GetDistance( route, CVector2D( 110, 0 ) ) );
        connector.SetRouteStyle( BOARDROUTESTYLE_CURVE );
        ASSERT_TRUE( CBoardConnectorRouter::Route( connector, CVector2D( 0, 0 ), BOARDSIDE_RIGHT, CVector2D( 100, 80 ), BOARDSIDE_LEFT, 16.0, route ) && 4 == route.GetPoints().size() );
        ASSERT_TRUE( CBoardConnectorRouter::GetDistance( route, CVector2D( 50, 40 ) ) < 1.0 );
        CShapePath path;
        ASSERT_TRUE( CBoardConnectorRouter::MakePath( route, path ) && !path.IsEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: only connected routes are computed again" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 0, 0 );
        const UInt64 b = rig.Add( "step", 300, 0 );
        const UInt64 c = rig.Add( "step", 600, 0 );
        const UInt64 d = rig.Add( "step", 900, 0 );
        rig.Connect( a, b );
        rig.Connect( b, c );
        const UInt64 cd = rig.Connect( c, d );
        const UInt64 count = rig.board->GetRoutes().GetComputedCount();
        ASSERT_TRUE( rig.Set( a, CSceneProperties::Position, CSceneValue::FromPair( 0, 100 ) ) && count + 1 == rig.board->GetRoutes().GetComputedCount() );
        ASSERT_TRUE( rig.Set( b, CSceneProperties::Position, CSceneValue::FromPair( 300, 100 ) ) && count + 3 == rig.board->GetRoutes().GetComputedCount() );
        const CBoardConnectorRoute* route = rig.board->GetRoutes().FindRoute( cd );
        CVector2D position;
        EBoardSide side = BOARDSIDE_AUTO;
        ASSERT_TRUE( GUCEF_NULL != route && rig.board->GetMeasure().GetPortPosition( rig.context, CBoardConnectorEnd::AtPort( d, "in" ), position, side ) );
        ASSERT_TRUE( route->GetPoints().back().x == position.x && route->GetPoints().back().y == position.y && BOARDSIDE_LEFT == side );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
