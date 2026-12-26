/*
 *  gucefVECTORGFX_TestApp: Tests of the drawing and the picture of a board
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

#include "gucefIMAGE.h"

#include "TestBoardDrawing.h"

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

/** The rectangle of the pixels that differ from the one at the left top */
CSceneRect
GetInk( const IMAGE::CPixelMap& map )
{
    UInt32 left = map.GetWidthInPixels();
    UInt32 top = map.GetHeightInPixels();
    UInt32 right = 0;
    UInt32 bottom = 0;
    const UInt32* first = static_cast< const UInt32* >( map.GetDataAtScanLine( 0 ) );
    for ( UInt32 y=0; y<map.GetHeightInPixels(); ++y )
    {
        const UInt32* line = static_cast< const UInt32* >( map.GetDataAtScanLine( y ) );
        for ( UInt32 x=0; x<map.GetWidthInPixels(); ++x )
        {
            if ( line[ x ] == *first )
                continue;
            left = x < left ? x : left;
            right = x + 1 > right ? x + 1 : right;
            top = y < top ? y : top;
            bottom = y + 1;
        }
    }
    return right > left ? CSceneRect::Make( left, top, right - left, bottom - top ) : CSceneRect();
}

/*-------------------------------------------------------------------------*/

/** Finds the symbol with the text */
const CBoardDrawingBuilder::CSymbol*
FindSymbol( const CBoardDrawingBuilder::TSymbolVector& symbols, const CORE::CString& text )
{
    for ( size_t i=0; i<symbols.size(); ++i )
        if ( symbols[ i ].GetText() == text )
            return &symbols[ i ];
    return GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBoardDrawingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.BoardDrawing" );

    GUCEF_TESTFW_TESTCASE( "Board: the measured size is the size in the picture" )
    try
    {
        CTestBoard rig;
        CBoardElementType bare;
        bare.SetId( "bare" );
        bare.SetIsNode( true );
        bare.SetTitleProperty( CSceneProperties::Name );
        rig.context.GetElementTypes().Register( bare );
        const char* const titles[] = { "a", "a middle title", "a title that needs more than one line because it is really far too long for the node" };
        for ( UInt32 i=0; i<3; ++i )
        {
            const UInt64 id = rig.Add( "bare", 1000.0 * i, 0, titles[ i ] );
            CBoardMeasuredElement measured;
            CSceneRect bounds;
            ASSERT_TRUE( rig.board->GetMeasure().Measure( rig.context, id, measured ) && rig.board->GetMeasure().GetBounds( rig.context, id, bounds ) );
            IMAGE::CImage image;
            ASSERT_TRUE( CBoardPictureRenderer::Render( *rig.board, CSceneRect::Make( bounds.GetX() - 50, bounds.GetY() - 50, 600, 400 ), 600, 400, CBoardDrawingOptions(), image ) );
            const CSceneRect ink = GetInk( *image.GetPixelMap() );
            // the half of the line lies outside
            ASSERT_TRUE( fabs( ink.GetX() - 50.0 ) <= 1.0 && fabs( ink.GetY() - 50.0 ) <= 1.0 && fabs( ink.GetWidth() - measured.GetWidth() ) <= 2.0 && fabs( ink.GetHeight() - measured.GetHeight() ) <= 2.0 );
            // the letters stay inside the place that was measured for them
            TDrawingNoLockPtr drawing = CBoardDrawingBuilder::BuildElement( rig.context, rig.board->GetMeasure(), id, CBoardDrawingOptions() );
            ASSERT_TRUE( !drawing.IsNULL() && drawing->GetWidth() == measured.GetWidth() && drawing->GetHeight() == measured.GetHeight() && 2 == drawing->GetNodes().size() );
            STextLayoutResult layout;
            ASSERT_TRUE( CBoardMeasure::LayoutText( rig.context, titles[ i ], bare.GetSizeRule().GetTitleSize(), measured.GetTitleRect().GetWidth(), layout ) );
            ASSERT_TRUE( layout.width <= measured.GetTitleRect().GetWidth() + 1e-6 && fabs( layout.height - measured.GetTitleRect().GetHeight() ) < 1e-6 && ( 2 == i ) == ( layout.lineCount > 1 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: order numbers match the document and stay legible at the smallest step" )
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "choice", 0, 0 );
        GUCEF::vector< UInt64 > connections;
        for ( UInt32 i=0; i<3; ++i )
            connections.push_back( rig.Connect( root, rig.Add( "step", 3000, 3000.0 * ( 2 - i ) ) ) );
        const Float64 zooms[] = { CSceneViewport::MinZoom, 0.25, 1.0, 3.0 };
        for ( UInt32 z=0; z<4; ++z )
        {
            rig.board->GetView().GetViewport().SetZoom( zooms[ z ] );
            rig.board->GetView().GetViewport().SetOrigin( 0, 0 );
            GUCEF::vector< UInt64 > ids;
            CBoardDrawingBuilder::TSymbolVector symbols;
            rig.board->GetElementsIn( CSceneRect::Make( -1e5, -1e5, 2e5, 2e5 ), ids );
            CBoardDrawingOptions options;
            options.SetZoom( rig.board->GetView().GetViewport().GetZoom() );
            CBoardDrawingBuilder::GetSymbols( *rig.board, ids, options, 0, symbols );
            for ( UInt32 i=0; i<3; ++i )
            {
                CSceneRect rect;
                const CBoardDrawingBuilder::CSymbol* symbol = FindSymbol( symbols, CORE::ToString( i + 1 ) );
                ASSERT_TRUE( GUCEF_NULL != symbol && symbol->GetRect().GetHeight() >= 20.0 );
                ASSERT_TRUE( CSceneHitTester::GetOrderLabelRect( *rig.board, connections[ i ], rect ) && rect.GetX() == symbol->GetRect().GetX() && rect.GetY() == symbol->GetRect().GetY() );
            }
            ASSERT_TRUE( GUCEF_NULL == FindSymbol( symbols, "4" ) );
        }
        TDrawingNoLockPtr label = CBoardDrawingBuilder::BuildOrderLabel( rig.context, 12, CBoardDrawingOptions() );
        ASSERT_TRUE( !label.IsNULL() && 2 == label->GetNodes().size() && CBoardDrawingBuilder::BuildOrderLabel( rig.context, 0, CBoardDrawingOptions() ).IsNULL() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: small nodes show their title alone, in letters that can be read" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 0, 0, "a title" );
        rig.AddRow( "tag", a, "below", "row" );
        CBoardDrawingOptions options;
        const size_t full = CBoardDrawingBuilder::BuildElement( rig.context, rig.board->GetMeasure(), a, options )->GetNodes().size();
        ASSERT_TRUE( !CBoardDrawingBuilder::IsSimplifiedAt( rig.context, a, 1.0 ) && CBoardDrawingBuilder::IsSimplifiedAt( rig.context, a, 0.5 ) );
        options.SetIsSimplified( true );
        options.SetZoom( 0.5 );
        TDrawingNoLockPtr small = CBoardDrawingBuilder::BuildElement( rig.context, rig.board->GetMeasure(), a, options );
        CBoardMeasuredElement measured;
        rig.board->GetMeasure().Measure( rig.context, a, measured );
        ASSERT_TRUE( small->GetNodes().size() < full && small->GetNodes().size() == 2 && small->GetWidth() == measured.GetWidth() && small->GetHeight() == measured.GetHeight() );
        CShapePath letters;
        Float64 x0 = 0, y0 = 0, x1 = 0, y1 = 0;
        ASSERT_TRUE( small->GetNodes()[ 1 ]->BuildPath( CDrawingParameters(), letters ) && letters.GetBounds( x0, y0, x1, y1 ) && ( y1 - y0 ) * options.GetZoom() >= CBoardDrawingBuilder::MinLetterSize * 0.7 );
        ASSERT_TRUE( x0 >= 0.0 && y0 >= 0.0 && x1 <= small->GetWidth() && y1 <= small->GetHeight() );
        // no room for any letter
        options.SetZoom( 0.05 );
        ASSERT_TRUE( 1 == CBoardDrawingBuilder::BuildElement( rig.context, rig.board->GetMeasure(), a, options )->GetNodes().size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: a type can bring a drawing of its own" )
    try
    {
        CTestBoard rig;
        TDrawingNoLockPtr own( GUCEF_NEW CDrawing() );
        own->SetSize( 10, 10 );
        CShapePath path;
        AddRectangle( path, 0, 0, 10, 10 );
        CDrawingNode* node = GUCEF_NEW CDrawingNode();
        node->SetPath( path );
        node->style.base.fill.SetSolid( CDrawingValue( "#ff0000" ) );
        own->AddNode( node );
        rig.context.GetDrawings()[ "plate" ] = own;
        CBoardElementType type;
        type.SetId( "drawn" );
        type.SetIsNode( true );
        type.SetDrawing( "plate" );
        rig.context.GetElementTypes().Register( type );
        const UInt64 id = rig.Add( "drawn", 0, 0 );
        CSceneRect bounds;
        rig.board->GetMeasure().GetBounds( rig.context, id, bounds );
        IMAGE::CImage image;
        ASSERT_TRUE( CBoardPictureRenderer::Render( *rig.board, CSceneRect::Make( 0, 0, 100, 100 ), 100, 100, CBoardDrawingOptions(), image ) );
        const UInt8* pixel = static_cast< const UInt8* >( image.GetPixelMap()->GetDataAtScanLine( 5 ) ) + 4 * 90;
        ASSERT_TRUE( bounds.GetWidth() > 90 && 255 == pixel[ 0 ] && 0 == pixel[ 1 ] && 0 == pixel[ 2 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: connections lie below the nodes and their numbers above both" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 0, 0 );
        const UInt64 b = rig.Add( "step", 400, 0 );
        const UInt64 c = rig.Connect( a, b );
        const UInt64 frame = rig.Add( "frame", -50, -50 );
        const UInt64 between = rig.Add( "step", 200, 0 );
        GUCEF::vector< UInt64 > ids;
        rig.board->GetElementsIn( CSceneRect::Make( -1000, -1000, 3000, 3000 ), ids );
        ASSERT_TRUE( 5 == ids.size() && frame == ids[ 0 ] && c == ids[ 1 ] && a == ids[ 2 ] && b == ids[ 3 ] && between == ids[ 4 ] );
        // a picture leaves the view as it was
        rig.board->GetView().GetViewport().SetOrigin( 5, 6 );
        IMAGE::CImage image;
        ASSERT_TRUE( CBoardPictureRenderer::Render( *rig.board, CSceneRect::Make( 0, 0, 600, 100 ), 300, 50, CBoardDrawingOptions(), image ) );
        ASSERT_TRUE( 5.0 == rig.board->GetView().GetViewport().GetOriginX() && 300 == image.GetPixelMap()->GetWidthInPixels() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: order arrows go from each target to the next one" )
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "choice", 0, 0 );
        for ( UInt32 i=0; i<3; ++i )
            rig.Connect( root, rig.Add( "step", 300, 200.0 * i ) );
        GUCEF::vector< UInt64 > ids;
        GUCEF::vector< CBoardConnectorRoute > arrows;
        rig.board->GetElementsIn( CSceneRect::Make( -1000, -1000, 3000, 3000 ), ids );
        CBoardDrawingBuilder::GetOrderArrows( *rig.board, ids, arrows );
        ASSERT_TRUE( arrows.empty() );
        rig.board->SetShowOrderArrows( true );
        CBoardDrawingBuilder::GetOrderArrows( *rig.board, ids, arrows );
        ASSERT_TRUE( 2 == arrows.size() && arrows[ 0 ].GetPoints().back().y > arrows[ 0 ].GetPoints().front().y );
        TDrawingNoLockPtr drawing = CBoardDrawingBuilder::BuildOrderArrow( arrows[ 0 ], CBoardDrawingOptions() );
        ASSERT_TRUE( !drawing.IsNULL() && 2 == drawing->GetNodes().size() && drawing->GetNodes()[ 0 ]->style.base.hasDashes );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: the exported graph has the logic and no drawing detail, in a stable order" )
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "choice", 0, 0, "root" );
        const UInt64 a = rig.Add( "step", 500, 0, "a" );
        const UInt64 b = rig.Add( "step", 400, 0, "b" );
        rig.AddRow( "check", a, "above", "row" );
        rig.Connect( root, a );
        const UInt64 second = rig.Connect( root, b );
        rig.Add( "note", 0, 0, "a note" );
        CORE::CDataNode graph;
        ASSERT_TRUE( CBoardGraphExporter::Export( rig.context, false, graph ) );
        CORE::CDataNode* nodes = graph.FindChild( "nodes" );
        CORE::CDataNode* connections = graph.FindChild( "connections" );
        ASSERT_TRUE( GUCEF_NULL != nodes && GUCEF_NULL != connections && 4 == nodes->GetNrOfChildNodes() && 2 == connections->GetNrOfChildNodes() );
        const CORE::CDataNode* last = *( ++connections->ConstBegin() );
        ASSERT_TRUE( last->GetAttributeValue( "id" ).AsString() == CSceneId::ToText( second ) && last->GetAttributeValue( "number" ).AsString() == "2" );
        ASSERT_FALSE( (*nodes->ConstBegin())->IsAttribute( "position" ) );
        const CORE::CDataNode before( graph );
        ASSERT_TRUE( rig.Set( a, CSceneProperties::Position, CSceneValue::FromPair( 1, 1 ) ) && rig.Set( a, CSceneProperties::Fill, CSceneValue::FromText( "#ffffff" ) ) );
        ASSERT_TRUE( CBoardGraphExporter::Export( rig.context, false, graph ) && before == graph );
        ASSERT_TRUE( CBoardGraphExporter::Export( rig.context, true, graph ) && (*graph.FindChild( "nodes" )->ConstBegin())->IsAttribute( "position" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: The outline lists the graph in the order of its connections, with its rows, and ends in a circle" )
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "choice", 0.0, 0.0, "Root" );
        const UInt64 right = rig.Add( "step", 400.0, 0.0, "Right" );
        const UInt64 left = rig.Add( "step", 0.0, 200.0, "Left" );
        const UInt64 last = rig.Add( "step", 200.0, 400.0, "Last" );
        rig.Add( "shape.rectangle", 0.0, 900.0, "No node" );
        const UInt64 check = rig.AddRow( "check", right, "above", "Check" );
        ASSERT_TRUE( 0 != rig.Connect( root, right ) && 0 != rig.Connect( root, left ) && 0 != rig.Connect( right, last ) && 0 != rig.Connect( left, last ) );
        CORE::CString::StringVector lines;
        GUCEF::vector< UInt64 > ids;
        CBoardGraphExporter::GetOutline( rig.context, lines, ids );
        const UInt64 expected[] = { root, right, check, last, left, last };
        const char* texts[] = { "Root", "  Right", "    - Check", "    Last", "  Left", "    Last (see above)" };
        ASSERT_TRUE( 6 == lines.size() && 6 == ids.size() );
        for ( size_t i=0; i<6; ++i )
            ASSERT_TRUE( ids[ i ] == expected[ i ] && lines[ i ].HasSubstr( texts[ i ] ) == 0 );

        // no root: every node is there once, and what closes the circle is named
        ASSERT_TRUE( 0 != rig.Add( "step", 0.0, 1200.0, "One" ) );
        CTestBoard circle;
        const UInt64 one = circle.Add( "step", 0.0, 0.0, "One" );
        const UInt64 two = circle.Add( "step", 300.0, 0.0, "Two" );
        ASSERT_TRUE( 0 != circle.Connect( one, two ) && 0 != circle.Connect( two, one ) );
        CBoardGraphExporter::GetOutline( circle.context, lines, ids );
        ASSERT_TRUE( 3 == ids.size() && ids[ 0 ] == one && ids[ 1 ] == two && ids[ 2 ] == one );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: A connection keeps its drawing when its way stays the same" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "box", 0.0, 0.0, "A" );
        const UInt64 b = rig.Add( "box", 400.0, 0.0, "B" );
        const UInt64 connector = rig.Connect( a, b );
        const UInt64 before = rig.board->GetElementRevision( connector );
        const UInt64 node = rig.board->GetElementRevision( a );
        ASSERT_TRUE( rig.Set( a, CSceneProperties::Name, CSceneValue::FromText( "C" ) ) );
        ASSERT_TRUE( rig.board->GetElementRevision( connector ) == before && rig.board->GetElementRevision( a ) != node );
        ASSERT_TRUE( rig.Set( a, CSceneProperties::Position, CSceneValue::FromPair( 0.0, 160.0 ) ) );
        ASSERT_TRUE( rig.board->GetElementRevision( connector ) != before );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
