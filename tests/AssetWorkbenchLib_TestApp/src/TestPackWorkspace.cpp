/*
 *  AssetWorkbenchLib_TestApp: Tests of the pack workspace and its forms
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_GUI_CTABLEEDITRESULT_H
#include "gucefGUI_CTableEditResult.h"
#define GUCEF_GUI_CTABLEEDITRESULT_H
#endif /* GUCEF_GUI_CTABLEEDITRESULT_H ? */

#ifndef GUCEF_GUI_CTABLECELLFORMATTER_H
#include "gucefGUI_CTableCellFormatter.h"
#define GUCEF_GUI_CTABLECELLFORMATTER_H
#endif /* GUCEF_GUI_CTABLECELLFORMATTER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKITEMTABLEMODEL_H
#include "AssetWorkbenchLib_CPackItemTableModel.h"
#define ASSETWORKBENCHLIB_CPACKITEMTABLEMODEL_H
#endif /* ASSETWORKBENCHLIB_CPACKITEMTABLEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKTREEMODEL_H
#include "AssetWorkbenchLib_CPackTreeModel.h"
#define ASSETWORKBENCHLIB_CPACKTREEMODEL_H
#endif /* ASSETWORKBENCHLIB_CPACKTREEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#include "AssetWorkbenchLib_CPackValueTableModel.h"
#define ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#endif /* ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "TestPackProjectSession.h"
#include "TestPackWorkspace.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE GUCEF_TESTFW_ERRORHERE

/** Ends the test case at the first failure: what follows uses the result */
#define REQUIRE( expr ) \
    do { \
        if ( !( expr ) ) \
        { \
            ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #expr, __FILE__, __LINE__ ); \
            throw 1; \
        } \
    } while ( 0 )

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackWorkspaceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.PackWorkspace" );

    GUCEF_TESTFW_TESTCASE( "The table shows the items of the filter, and an edit of a cell or of several is one operation that can be undone" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "table" ) && bench.session.WaitUntilIdle( 60000 ) );
            CPackItemTableModel table( bench.session );
            REQUIRE( 8 == table.GetRowCount() && CPackItemTableModel::COLUMN_COUNT == table.GetColumnCount() );
            const char* const first[] = { "Type", "Format", "Path in the pack", "Source" };
            for ( UInt32 c=0; c<4; ++c )
                REQUIRE( first[ c ] == table.GetColumn( c ).title && table.GetColumn( c ).required );
            const Int32 frame = table.FindRow( "frame" );
            const Int32 intro = table.FindRow( "intro" );
            REQUIRE( frame >= 0 && intro >= 0 );
            REQUIRE( "pictures/frame.png" == table.GetCellText( (UInt32) frame, CPackItemTableModel::COLUMN_PATH ) );
            REQUIRE( "(find a source)" == table.GetCellText( (UInt32) intro, CPackItemTableModel::COLUMN_SOURCE ) );
            REQUIRE( "open" == table.GetCellText( (UInt32) intro, CPackItemTableModel::COLUMN_STATUS ) );

            // one cell
            const CORE::CString original = bench.GetText();
            REQUIRE( table.SetCellValue( (UInt32) frame, CPackItemTableModel::COLUMN_PATH, CORE::CVariant( CORE::CString( "ui/frame.png" ) ) ).IsAccepted() );
            REQUIRE( "ui/frame.png" == bench.session.GetProject().FindItem( "frame" )->GetPlacements()[ 0 ].GetPath() );
            REQUIRE( bench.session.Undo() && original == bench.GetText() );
            REQUIRE( !table.SetCellValue( (UInt32) frame, CPackItemTableModel::COLUMN_PATH, CORE::CVariant( CORE::CString( "../frame.png" ) ) ).IsAccepted() );
            REQUIRE( !table.SetCellValue( (UInt32) frame, CPackItemTableModel::COLUMN_TYPE, CORE::CVariant( CORE::CString( "nothing" ) ) ).IsAccepted() );
            REQUIRE( !table.SetCellValue( (UInt32) frame, CPackItemTableModel::COLUMN_STATUS, CORE::CVariant( CORE::CString( "ready" ) ) ).IsAccepted() );
            REQUIRE( original == bench.GetText() );

            // several at once are one step of the history
            table.BeginEditGroup();
            for ( UInt32 r=0; r<table.GetRowCount(); ++r )
                REQUIRE( table.SetCellValue( r, CPackItemTableModel::COLUMN_NOTES, CORE::CVariant( CORE::CString( "checked" ) ) ).IsAccepted() );
            REQUIRE( original == bench.GetText() );
            table.EndEditGroup();
            for ( size_t i=0; i<bench.session.GetProject().GetItems().size(); ++i )
                REQUIRE( "checked" == bench.session.GetProject().GetItems()[ i ].GetNotes() );
            REQUIRE( bench.session.Undo() && original == bench.GetText() && !bench.session.CanUndo() );

            // an empty text takes the member away
            const Int32 tone = table.FindRow( "tone" );
            REQUIRE( table.SetCellValue( (UInt32) tone, CPackItemTableModel::COLUMN_USAGE, CORE::CVariant( CORE::CString() ) ).IsAccepted() );
            REQUIRE( bench.session.GetProject().FindItem( "tone" )->GetUsage().IsNULLOrEmpty() );

            table.SetFilter( CORE::CString(), CORE::CString(), "SOUNDS tone", CORE::CString() );
            REQUIRE( 1 == table.GetRowCount() && "tone" == table.GetItemId( 0 ) );
            table.SetFilter( CORE::CString(), CORE::CString(), CORE::CString(), "open" );
            REQUIRE( 1 == table.GetRowCount() && "intro" == table.GetItemId( 0 ) );
            table.SetFilter( "base", "desktop/legacy", CORE::CString(), CORE::CString() );
            REQUIRE( 7 == table.GetRowCount() && table.FindRow( "intro" ) < 0 );
            REQUIRE( table.SortByColumn( CPackItemTableModel::COLUMN_PATH, false ) );
            REQUIRE( "readme" == table.GetItemId( 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An edit for one variant gives it a placement of its own, and all variants together say that they differ" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "variants" ) );
            CPackItemTableModel table( bench.session );
            table.SetFilter( "base", "desktop/legacy", CORE::CString(), CORE::CString() );
            const Int32 row = table.FindRow( "checker" );
            REQUIRE( table.SetCellValue( (UInt32) row, CPackItemTableModel::COLUMN_FORMAT, CORE::CVariant( CORE::CString( "dds:bc1" ) ) ).IsAccepted() );
            const CPackProjectItem* checker = bench.session.GetProject().FindItem( "checker" );
            REQUIRE( 2 == checker->GetPlacements().size() );
            REQUIRE( "dds:bc1" == checker->FindPlacement( "base", "desktop", "legacy" )->GetFormat() );
            REQUIRE( "auto" == checker->FindPlacement( "base", "desktop", "modern" )->GetFormat() );
            // again for the same variant changes that placement
            REQUIRE( table.SetCellValue( (UInt32) table.FindRow( "checker" ), CPackItemTableModel::COLUMN_FORMAT, CORE::CVariant( CORE::CString( "dds:bc3" ) ) ).IsAccepted() );
            REQUIRE( 2 == bench.session.GetProject().FindItem( "checker" )->GetPlacements().size() );
            table.SetFilter( "base", CORE::CString(), CORE::CString(), CORE::CString() );
            REQUIRE( "2 different" == table.GetCellText( (UInt32) table.FindRow( "checker" ), CPackItemTableModel::COLUMN_FORMAT ) );
            REQUIRE( table.SetCellValue( (UInt32) table.FindRow( "checker" ), CPackItemTableModel::COLUMN_FORMAT, CORE::CVariant( CORE::CString( "png" ) ) ).IsAccepted() );
            REQUIRE( "png" == table.GetCellText( (UInt32) table.FindRow( "checker" ), CPackItemTableModel::COLUMN_FORMAT ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The tree has folders with sizes, gaps and conflicts, and moving a folder changes the paths of its items" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "tree" ) && bench.session.WaitUntilIdle( 60000 ) );
            CPackTreeModel tree( bench.session );
            REQUIRE( tree.Show( "base", "desktop/modern" ) );
            REQUIRE( tree.GetCellText( 0, CPackTreeModel::COLUMN_NAME ) == "base / desktop/modern" );
            const Int32 intro = tree.RevealItem( "intro" );
            REQUIRE( intro > 0 && tree.GetEntry( (UInt32) intro )->IsGap() );
            const Int32 click = tree.RevealItem( "click" );
            REQUIRE( click > 0 && 2 == tree.GetRowLevel( (UInt32) click ) );
            UInt32 sounds = 0;
            for ( UInt32 r=1; r<tree.GetRowCount(); ++r )
                if ( "sounds" == tree.GetEntry( r )->GetPath() )
                    sounds = r;
            REQUIRE( sounds > 0 && 2 == tree.GetEntry( sounds )->GetFileCount() );
            const UInt32 rows = tree.GetRowCount();
            REQUIRE( tree.SetRowExpanded( sounds, false ) && rows - 2 == tree.GetRowCount() );
            REQUIRE( tree.RevealItem( "click" ) == click && rows == tree.GetRowCount() );

            const CORE::CString original = bench.GetText();
            REQUIRE( tree.SetCellValue( sounds, CPackTreeModel::COLUMN_NAME, CORE::CVariant( CORE::CString( "audio/short" ) ) ).IsAccepted() );
            REQUIRE( "audio/short/click.ogg" == bench.session.GetProject().FindItem( "click" )->GetPlacements()[ 0 ].GetPath() );
            REQUIRE( "audio/short/tone.ogg" == bench.session.GetProject().FindItem( "tone" )->GetPlacements()[ 0 ].GetPath() );
            REQUIRE( bench.session.WaitUntilIdle( 60000 ) && tree.Show( "base", "desktop/modern" ) );
            REQUIRE( 3 == tree.GetRowLevel( (UInt32) tree.RevealItem( "click" ) ) );
            REQUIRE( bench.session.Undo() && original == bench.GetText() && !bench.session.CanUndo() );

            // two items at one path
            REQUIRE( bench.EditItem( "{\"action\":\"add\",\"id\":\"second\",\"item\":{\"type\":\"document\",\"placements\":[{\"pack\":\"base\",\"path\":\"texts/readme.txt\",\"variants\":[\"desktop/modern\"]}]}}" ) );
            REQUIRE( bench.session.WaitUntilIdle( 60000 ) && tree.Show( "base", "desktop/modern" ) );
            REQUIRE( !tree.GetEntry( (UInt32) tree.RevealItem( "readme" ) )->GetConflictItemId().IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A table and a tree of 10,000 items are made quickly" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "largetable", 10000 ) && bench.session.WaitUntilIdle( 120000 ) );
            const UInt64 start = MT::PrecisionTickCount();
            CPackItemTableModel table( bench.session );
            const UInt64 made = MT::PrecisionTickCount();
            REQUIRE( 10008 == table.GetRowCount() );
            table.SetFilter( CORE::CString(), CORE::CString(), "picture-99", CORE::CString() );
            const UInt64 filtered = MT::PrecisionTickCount();
            REQUIRE( 111 == table.GetRowCount() );
            // what a page of a table asks for
            table.SetFilter( CORE::CString(), CORE::CString(), CORE::CString(), CORE::CString() );
            const UInt64 page = MT::PrecisionTickCount();
            GUI::SCellContent content;
            for ( UInt32 r=5000; r<5060; ++r )
                for ( UInt32 c=0; c<table.GetColumnCount(); ++c )
                    REQUIRE( table.GetCellContent( r, c, content ) );
            const UInt64 read = MT::PrecisionTickCount();
            CPackTreeModel tree( bench.session );
            REQUIRE( tree.Show( "base", CORE::CString() ) && tree.GetRowCount() > 10000 );
            const UInt64 shown = MT::PrecisionTickCount();
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "PackWorkspaceTests: of 10,000 items the rows take " << MT::PrecisionTimerTicksToMs( made - start ) << " ms, a filter " << MT::PrecisionTimerTicksToMs( filtered - made ) << " ms, a page of 60 rows " << MT::PrecisionTimerTicksToMs( read - page ) << " ms, the tree " << MT::PrecisionTimerTicksToMs( shown - read ) << " ms" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
