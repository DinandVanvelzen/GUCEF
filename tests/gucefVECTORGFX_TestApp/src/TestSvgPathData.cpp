/*
 *  gucefVECTORGFX_TestApp: GUCEF test application for the VectorGfx module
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
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFVECTORGFX_H
#include "gucefVECTORGFX.h"
#define GUCEFVECTORGFX_H
#endif /* GUCEFVECTORGFX_H ? */

#include "TestSvgPathData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::VECTORGFX;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) < 1e-9;
}

bool
Parses( const char* text, CShapePath& path )
{
    path.Clear();
    return CSvgPathData::Parse( text, (UInt32) strlen( text ), path );
}

}

void
PerformSvgPathDataTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.SvgPathData" );

    GUCEF_TESTFW_TESTCASE( "SvgPathData: absolute and relative commands, and the short forms" )
    try
    {
        CShapePath path;
        ASSERT_TRUE( Parses( "M10 10 L20 10 L20 20 Z", path ) );
        ASSERT_TRUE( 4 == path.GetCommandCount() && PATHCOMMAND_MOVE_TO == path.GetCommand( 0 ) && PATHCOMMAND_CLOSE == path.GetCommand( 3 ) );
        Float64 x0, y0, x1, y1;
        ASSERT_TRUE( path.GetBounds( x0, y0, x1, y1 ) && Near( x0, 10.0 ) && Near( y0, 10.0 ) && Near( x1, 20.0 ) && Near( y1, 20.0 ) );
        // relative, with the horizontal and vertical lines
        ASSERT_TRUE( Parses( "m10 10 h10 v10 h-10 z", path ) );
        ASSERT_TRUE( path.GetBounds( x0, y0, x1, y1 ) && Near( x0, 10.0 ) && Near( y0, 10.0 ) && Near( x1, 20.0 ) && Near( y1, 20.0 ) );
        // the numbers after a move are lines, and a command repeats while numbers follow
        ASSERT_TRUE( Parses( "M0 0 10 0 10 10", path ) && 3 == path.GetCommandCount() && PATHCOMMAND_LINE_TO == path.GetCommand( 2 ) );
        ASSERT_TRUE( Parses( "m1 1 10 0 0 10", path ) && 3 == path.GetCommandCount() );
        ASSERT_TRUE( path.GetBounds( x0, y0, x1, y1 ) && Near( x1, 11.0 ) && Near( y1, 11.0 ) );
        // a relative command after Z starts from the start of the contour
        ASSERT_TRUE( Parses( "M5 5 L10 5 L10 10 Z l3 0", path ) );
        ASSERT_TRUE( path.GetBounds( x0, y0, x1, y1 ) && Near( x1, 10.0 ) );
        // numbers that run together, exponents, plus signs, commas and line breaks
        ASSERT_TRUE( Parses( "M0-1L1.5.5", path ) && 2 == path.GetCommandCount() );
        ASSERT_TRUE( Near( path.GetPointData()[ 0 ], 0.0 ) && Near( path.GetPointData()[ 1 ], -1.0 ) && Near( path.GetPointData()[ 2 ], 1.5 ) && Near( path.GetPointData()[ 3 ], 0.5 ) );
        ASSERT_TRUE( Parses( "M1e1 2E-1,\n+3 .5", path ) && 2 == path.GetCommandCount() );
        ASSERT_TRUE( Near( path.GetPointData()[ 0 ], 10.0 ) && Near( path.GetPointData()[ 1 ], 0.2 ) && Near( path.GetPointData()[ 2 ], 3.0 ) && Near( path.GetPointData()[ 3 ], 0.5 ) );
        // numbers come out as the double nearest to the text
        Float64 n = 0.0;
        ASSERT_TRUE( CSvgPathData::ParseNumber( "0.75", n ) && 0.75 == n );
        ASSERT_TRUE( CSvgPathData::ParseNumber( "0.1", n ) && 0.1 == n );
        ASSERT_TRUE( CSvgPathData::ParseNumber( "123.456", n ) && 123.456 == n );
        ASSERT_TRUE( CSvgPathData::ParseNumber( "-2.5E2", n ) && -250.0 == n );
        ASSERT_TRUE( CSvgPathData::ParseNumber( "1e-3", n ) && 0.001 == n );
        ASSERT_TRUE( CSvgPathData::ParseNumber( "  42 ", n ) && 42.0 == n );
        ASSERT_FALSE( CSvgPathData::ParseNumber( "4 2", n ) );
        ASSERT_FALSE( CSvgPathData::ParseNumber( "", n ) );
        GUCEF::vector< Float64 > list;
        ASSERT_TRUE( CSvgPathData::ParseNumberList( "1, 2.5  -3,4e1", list ) && 4 == list.size() && 2.5 == list[ 1 ] && -3.0 == list[ 2 ] && 40.0 == list[ 3 ] );
        ASSERT_FALSE( CSvgPathData::ParseNumberList( "1 x", list ) );
        // empty is fine and empty
        ASSERT_TRUE( Parses( "", path ) && path.IsEmpty() );
        ASSERT_TRUE( Parses( "  \n ", path ) && path.IsEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SvgPathData: curves, the smooth forms and arcs" )
    try
    {
        CShapePath path;
        // the smooth cubic reflects the last control point about the current point
        ASSERT_TRUE( Parses( "M0 0 C0 10 10 10 10 0 S20 -10 20 0", path ) && 3 == path.GetCommandCount() && PATHCOMMAND_CUBIC_TO == path.GetCommand( 2 ) );
        const Float64* p = path.GetPointData();
        // points: move, c1, c2, end, then the second cubic: ( 10, -10 ) is the reflection of ( 10, 10 )
        ASSERT_TRUE( Near( p[ 8 ], 10.0 ) && Near( p[ 9 ], -10.0 ) && Near( p[ 10 ], 20.0 ) && Near( p[ 11 ], -10.0 ) );
        // a smooth cubic without a cubic before it has its control point at the current point
        ASSERT_TRUE( Parses( "M5 5 S10 10 20 5", path ) );
        ASSERT_TRUE( Near( path.GetPointData()[ 2 ], 5.0 ) && Near( path.GetPointData()[ 3 ], 5.0 ) );
        // the same for the quadratic
        ASSERT_TRUE( Parses( "M0 0 Q5 10 10 0 T20 0", path ) && 3 == path.GetCommandCount() && PATHCOMMAND_QUAD_TO == path.GetCommand( 2 ) );
        ASSERT_TRUE( Near( path.GetPointData()[ 6 ], 15.0 ) && Near( path.GetPointData()[ 7 ], -10.0 ) );
        // relative curves
        ASSERT_TRUE( Parses( "M10 10 c0 5 5 5 5 0", path ) );
        ASSERT_TRUE( Near( path.GetPointData()[ 6 ], 15.0 ) && Near( path.GetPointData()[ 7 ], 10.0 ) );
        // an arc of a half circle: its bounds are those of the circle's half
        ASSERT_TRUE( Parses( "M0 0 A10 10 0 0 1 20 0", path ) );
        Float64 x0, y0, x1, y1;
        ASSERT_TRUE( path.GetBounds( x0, y0, x1, y1 ) && fabs( x0 ) < 1e-6 && fabs( x1 - 20.0 ) < 1e-6 && fabs( fabs( y0 ) + fabs( y1 ) - 10.0 ) < 1e-3 );
        // flags can touch the number behind them
        ASSERT_TRUE( Parses( "M0 0 a10 10 0 0120 0", path ) );
        Float64 y2, x2, x3, y3;
        ASSERT_TRUE( path.GetBounds( x2, y2, x3, y3 ) && fabs( x3 - 20.0 ) < 1e-6 );
        ASSERT_TRUE( Near( y0, y2 ) && Near( y1, y3 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SvgPathData: an error keeps what came before it" )
    try
    {
        CShapePath path;
        ASSERT_FALSE( Parses( "L 1 2", path ) );
        ASSERT_TRUE( path.IsEmpty() );
        ASSERT_FALSE( Parses( "M 1", path ) );
        ASSERT_FALSE( Parses( "M0 0 L 5 5 X 1 1", path ) );
        ASSERT_TRUE( 2 == path.GetCommandCount() );
        ASSERT_FALSE( Parses( "M0 0 L 5 5 L 7", path ) );
        ASSERT_TRUE( 2 == path.GetCommandCount() );
        ASSERT_FALSE( Parses( "M0 0 A5 5 0 2 0 10 0", path ) );
        // without a text
        ASSERT_TRUE( CSvgPathData::Parse( GUCEF_NULL, 0, path ) );
        ASSERT_FALSE( CSvgPathData::Parse( GUCEF_NULL, 5, path ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SvgPathData: writing, and reading it back" )
    try
    {
        ASSERT_TRUE( CORE::CString( "1.5" ) == CSvgPathData::FormatNumber( 1.5 ) );
        ASSERT_TRUE( CORE::CString( "2" ) == CSvgPathData::FormatNumber( 2.0 ) );
        ASSERT_TRUE( CORE::CString( "0" ) == CSvgPathData::FormatNumber( -0.0004 ) );
        ASSERT_TRUE( CORE::CString( "0.125" ) == CSvgPathData::FormatNumber( 0.125 ) );
        ASSERT_TRUE( CORE::CString( "1234.568" ) == CSvgPathData::FormatNumber( 1234.5678 ) );
        ASSERT_TRUE( CORE::CString( "-3.25" ) == CSvgPathData::FormatNumber( -3.25 ) );
        ASSERT_TRUE( CORE::CString( "-0.05" ) == CSvgPathData::FormatNumber( -0.05 ) );
        ASSERT_TRUE( CORE::CString( "3" ) == CSvgPathData::FormatNumber( 2.96, 1 ) );
        ASSERT_TRUE( CORE::CString( "10" ) == CSvgPathData::FormatNumber( 9.9999, 3 ) );
        CShapePath path;
        ASSERT_TRUE( Parses( "M10 10 L20 10 Q25 15 20 20 C15 25 10 25 10 20 Z", path ) );
        ASSERT_TRUE( CORE::CString( "M 10 10 L 20 10 Q 25 15 20 20 C 15 25 10 25 10 20 Z" ) == CSvgPathData::Write( path ) );
        // a path with arcs (cut to cubics) comes back with the same points, to the decimals written
        CShapePath rounded;
        AddRoundedRectangle( rounded, 3.3, 4.4, 50.5, 20.25, 6.125, 6.125 );
        const CORE::CString text = CSvgPathData::Write( rounded, 4 );
        CShapePath back;
        ASSERT_TRUE( CSvgPathData::Parse( text, back ) );
        ASSERT_TRUE( back.GetCommandCount() == rounded.GetCommandCount() && back.GetPointCount() == rounded.GetPointCount() );
        for ( UInt32 i=0; i<rounded.GetPointCount() * 2; ++i )
            ASSERT_TRUE( fabs( back.GetPointData()[ i ] - rounded.GetPointData()[ i ] ) < 1e-4 );
        ASSERT_TRUE( 0 == CSvgPathData::Write( CShapePath() ).Length() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
