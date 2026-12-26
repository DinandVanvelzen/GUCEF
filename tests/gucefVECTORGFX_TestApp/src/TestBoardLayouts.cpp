/*
 *  gucefVECTORGFX_TestApp: Tests of the layered and the tree layout of a board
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

#include "TestBoardLayouts.h"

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

namespace {

/** Nodes of different size in one batch; every node but the first gets a parent before it, and some a second one */
void
MakeGraph( CTestBoard& rig, UInt32 count, UInt32 seed, bool isTree, GUCEF::vector< UInt64 >& ids )
{
    TestPixels::CRandom random( seed );
    CSceneOperation batch = CSceneOperation::MakeBatch( "graph" );
    CORE::CString order = rig.document.MakeOrderAtEnd( 0 );
    GUCEF::map< UInt64, CORE::CString > last;
    for ( UInt32 i=0; i<count; ++i )
    {
        CSceneElement node( rig.document.MakeElementId(), "box" );
        node.SetProperty( CSceneProperties::Order, CSceneValue::FromText( order ) );
        order = CSceneOrderKey::Between( order, CORE::CString() );
        // against the order: the later the further to the left
        node.SetProperty( CSceneProperties::Position, CSceneValue::FromPair( 40.0 - 7.0 * i, random.Range( 0, 500 ) ) );
        // one at a time: compilers differ in the order in which they work out the arguments of a call
        const Float64 width = 40 + random.Next() % 200;
        const Float64 height = 30 + random.Next() % 120;
        node.SetProperty( CSceneProperties::Size, CSceneValue::FromPair( width, height ) );
        batch.GetOperations().push_back( CSceneOperation::MakeCreate( node ) );
        for ( UInt32 n=0; i>0 && n < ( isTree || random.Next() % 4 ? 1u : 2u ); ++n )
        {
            if ( isTree && random.Next() % 40 == 0 )
                break;
            const UInt64 parent = ids[ random.Next() % ids.size() ];
            CORE::CString& key = last[ parent ];
            key = CSceneOrderKey::Between( key, CORE::CString() );
            batch.GetOperations().push_back( CSceneOperation::MakeCreate( CBoardConnector::MakeElement( rig.document.MakeElementId(), CBoardConnectorEnd::AtPort( parent, "out" ), CBoardConnectorEnd::AtPort( node.GetId(), "in" ), key ) ) );
        }
        ids.push_back( node.GetId() );
    }
    CORE::CString reason;
    rig.board->ApplyFromApplication( batch, reason );
}

/*-------------------------------------------------------------------------*/

UInt32
CountOverlaps( const CTestBoard& rig, const GUCEF::vector< UInt64 >& ids )
{
    CSceneIndex index;
    TSceneRectVector rects( ids.size() );
    UInt32 overlaps = 0;
    for ( size_t i=0; i<ids.size(); ++i )
    {
        rig.board->GetMeasure().GetBounds( rig.context, ids[ i ], rects[ i ] );
        GUCEF::vector< UInt64 > found;
        // a touch is none
        index.Query( CSceneRect::Make( rects[ i ].GetX() + 0.01, rects[ i ].GetY() + 0.01, rects[ i ].GetWidth() - 0.02, rects[ i ].GetHeight() - 0.02 ), found );
        overlaps += (UInt32) found.size();
        index.Update( ids[ i ], rects[ i ] );
    }
    return overlaps;
}

/*-------------------------------------------------------------------------*/

/** Whether the first targets of each node stand in the order of their connections */
bool
IsInOrder( const CTestBoard& rig, const GUCEF::vector< UInt64 >& ids, bool isDown )
{
    const CBoardGraphQuery graph( rig.document );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        GUCEF::vector< UInt64 > targets;
        graph.GetTargets( ids[ i ], targets );
        CSceneRect before;
        for ( size_t n=0; n<targets.size(); ++n )
        {
            CSceneRect rect;
            rig.board->GetMeasure().GetBounds( rig.context, targets[ n ], rect );
            if ( n > 0 && ( isDown ? rect.GetX() < before.GetX() + before.GetWidth() : rect.GetY() < before.GetY() + before.GetHeight() ) )
                return false;
            before = rect;
        }
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBoardLayoutTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.BoardLayouts" );

    GUCEF_TESTFW_TESTCASE( "Layout: layered, 1 to 200 nodes, no overlap, repeats, changes no order" )
    try
    {
        for ( UInt32 count=1; count<=200; count += count < 20 ? 1 : 15 )
        {
            CTestBoard rig;
            GUCEF::vector< UInt64 > ids;
            MakeGraph( rig, count, count, false, ids );
            const CORE::CString orders = rig.GetOrders();
            const CORE::CString placesBefore = rig.GetPlaces();
            CBoardLayoutRequest request;
            request.SetDirection( count % 2 ? BOARDLAYOUTDIRECTION_DOWN : BOARDLAYOUTDIRECTION_RIGHT );
            const bool changed = rig.board->Layout( request, rig.outcome );
            ASSERT_TRUE( ( changed || 1 == count ) && 0 == CountOverlaps( rig, ids ) && orders == rig.GetOrders() );
            const CORE::CString places = rig.GetPlaces();
            ASSERT_TRUE( !rig.board->Layout( request, rig.outcome ) && places == rig.GetPlaces() );
            ASSERT_TRUE( !changed || ( rig.board->Undo() && placesBefore == rig.GetPlaces() && rig.board->Layout( request, rig.outcome ) && places == rig.GetPlaces() ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Layout: tree, 1 to 1000 nodes of different size, in the order of the connections" )
    try
    {
        const UInt32 counts[] = { 1, 2, 3, 5, 10, 33, 100, 333, 1000 };
        for ( UInt32 i=0; i<sizeof( counts ) / sizeof( counts[ 0 ] ); ++i )
        {
            for ( UInt32 down=0; down<2; ++down )
            {
                CTestBoard rig;
                GUCEF::vector< UInt64 > ids;
                MakeGraph( rig, counts[ i ], 1000 + i, true, ids );
                const CORE::CString orders = rig.GetOrders();
                CBoardLayoutRequest request;
                request.SetKind( BOARDLAYOUTKIND_TREE );
                request.SetDirection( 1 == down ? BOARDLAYOUTDIRECTION_DOWN : BOARDLAYOUTDIRECTION_RIGHT );
                const UInt64 start = MT::PrecisionTickCount();
                const bool changed = rig.board->Layout( request, rig.outcome );
                const Float64 ms = ( MT::PrecisionTickCount() - start ) * 1000.0 / MT::PrecisionTimerResolution();
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Layout: a tree of " << counts[ i ] << " nodes was arranged and applied in " << ms << " ms" );
                ASSERT_TRUE( ( changed || counts[ i ] == 1 ) && 0 == CountOverlaps( rig, ids ) && IsInOrder( rig, ids, 1 == down ) && orders == rig.GetOrders() );
                const CORE::CString places = rig.GetPlaces();
                ASSERT_TRUE( !rig.board->Layout( request, rig.outcome ) && places == rig.GetPlaces() );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Layout: the anchor stays on its pixel, notes follow, folded nodes take no room" )
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "choice", 500, 500 );
        const UInt64 a = rig.Add( "step", 0, 0 );
        const UInt64 b = rig.Add( "step", 90, 10 );
        const UInt64 deep = rig.Add( "step", 5, 5 );
        rig.Connect( root, a );
        rig.Connect( root, b );
        rig.Connect( a, deep );
        const UInt64 note = rig.Add( "note", 100, 110 );
        ASSERT_TRUE( rig.Set( note, CSceneProperties::TiedTo, CSceneValue::FromText( CSceneId::ToText( b ) ) ) );
        rig.board->GetView().GetViewport().SetOrigin( 13.0, 7.0 );
        rig.board->GetView().GetViewport().SetZoom( 0.5 );
        Float64 beforeX = 0.0;
        Float64 beforeY = 0.0;
        rig.GetPixel( b, 0.0, 0.0, beforeX, beforeY );
        CBoardLayoutRequest request;
        request.SetKind( BOARDLAYOUTKIND_TREE );
        request.SetDirection( BOARDLAYOUTDIRECTION_DOWN );
        request.SetAnchorElementId( b );
        rig.board->SetFolded( a, true );
        request.SetHidesFolded( true );
        ASSERT_TRUE( rig.board->Layout( request, rig.outcome ) && rig.outcome.IsApplied() );
        Float64 x = 0.0;
        Float64 y = 0.0;
        rig.GetPixel( b, 0.0, 0.0, x, y );
        ASSERT_TRUE( fabs( x - beforeX ) < 1e-6 && fabs( y - beforeY ) < 1e-6 );
        ASSERT_TRUE( rig.HasPosition( deep, 5, 5 ) && !rig.HasPosition( b, 90, 10 ) );
        Float64 noteX = 0.0;
        Float64 noteY = 0.0;
        rig.document.GetAbsolutePosition( b, x, y );
        rig.document.GetAbsolutePosition( note, noteX, noteY );
        ASSERT_TRUE( 10.0 == noteX - x && 100.0 == noteY - y );
        // for a selection only
        request = CBoardLayoutRequest();
        request.GetElementIds().insert( root );
        request.GetElementIds().insert( a );
        const CORE::CString places = rig.GetPlaces();
        rig.board->Layout( request, rig.outcome );
        Float64 afterX = 0.0;
        Float64 afterY = 0.0;
        rig.document.GetAbsolutePosition( b, afterX, afterY );
        ASSERT_TRUE( afterX == x && afterY == y && places != rig.GetPlaces() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Layout: circles and several roots are arranged too" )
    try
    {
        CTestBoard rig;
        GUCEF::vector< UInt64 > ids;
        for ( UInt32 i=0; i<6; ++i )
            ids.push_back( rig.Add( "step", 0, 0 ) );
        rig.Connect( ids[ 0 ], ids[ 1 ] );
        rig.Connect( ids[ 1 ], ids[ 2 ] );
        rig.Connect( ids[ 2 ], ids[ 0 ] );
        rig.Connect( ids[ 3 ], ids[ 4 ] );
        for ( UInt32 kind=0; kind<BOARDLAYOUTKIND_COUNT; ++kind )
        {
            CBoardLayoutRequest request;
            request.SetKind( (EBoardLayoutKind) kind );
            // both kinds can come to the same places
            rig.board->Layout( request, rig.outcome );
            ASSERT_TRUE( 0 == CountOverlaps( rig, ids ) && !rig.HasPosition( ids[ 5 ], 0, 0 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
