/*
 *  gucefPRODMANGUI_TestApp: GUCEF test application for the gucefPRODMANGUI module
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

#include "TestPmGuiFixtures.h"
#include "TestProductListForm.h"

using namespace GUCEF;
using namespace PmGuiTest;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef PRODMAN::CProductStatus TStatus;
typedef PRODMANGUI::CProductListForm TList;

namespace {

/** A game with two add-ons, another game that downloads, and one that is locked; the add-ons come far from their parent */
void
MakeCatalogueStatuses( TStatus::TVector& statuses )
{
    TStatus game = MakeStatus( "mygame", "My Game", TStatus::PRODUCTSTATE_READY, Mask( TStatus::PRODUCTACTION_PLAY ) );
    game.SetChildCount( 2 );
    game.SetChildrenWithUpdate( 1 );
    game.SetAggregateState( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );

    TStatus other = MakeTransfer( "other", "Other Game", TStatus::PRODUCTSTATE_DOWNLOADING, 250, 1000, 100.0, 5000 );

    TStatus addOn = MakeStatus( "mygame-dlc1", "Expansion One", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, Mask( TStatus::PRODUCTACTION_UPDATE ) );
    addOn.SetParentId( "mygame" );

    TStatus locked = MakeStatus( "locked", "Locked Game", TStatus::PRODUCTSTATE_NOT_INSTALLED );
    locked.SetEntitlement( PRODMAN::CIEntitlementProvider::ENTITLEMENT_LOCKED );

    TStatus sale = MakeStatus( "mygame-dlc2", "Expansion Two", TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( TStatus::PRODUCTACTION_BUY ) );
    sale.SetParentId( "mygame" );
    sale.SetEntitlement( PRODMAN::CIEntitlementProvider::ENTITLEMENT_PURCHASABLE );
    sale.SetPriceText( "$4.99" );

    statuses.clear();
    statuses.push_back( game );
    statuses.push_back( other );
    statuses.push_back( addOn );
    statuses.push_back( locked );
    statuses.push_back( sale );
}

CORE::CString
Order( TList& list )
{
    CORE::CString order;
    for ( UInt32 i=0; i<list.GetVisibleProductCount(); ++i )
        order += ( i > 0 ? "," : "" ) + list.GetVisibleProductId( i );
    return order;
}

Int32
NameLeft( TList& list, const char* productId )
{
    GUI::CWidget* row = list.GetRowWidget( productId );
    GUI::CWidget* name = GUCEF_NULL != row ? row->GetChildWidget( "Name" ) : GUCEF_NULL;
    return GUCEF_NULL != name ? name->GetRect().left : -1;
}

void
FocusRow( CFormFixture& fixture, TList& list, const char* productId )
{
    fixture.context->SetFocus( list.GetRowWidget( productId ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformProductListFormTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "PmGui.ProductListForm" );

    GUCEF_TESTFW_TESTCASE( "Tree: the children come below their parent whatever the order they were given in, open and close, flat mode" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            TList list( fixture.context );
            ASSERT_TRUE( list.Build() );
            ASSERT_TRUE( list.IsEmptyStateShown() );
            fixture.Settle();
            ASSERT_TRUE( list.IsEmptyStateShown() && "No products" == TextOfWidget( list, "Empty" ) );

            TStatus::TVector statuses;
            MakeCatalogueStatuses( statuses );
            list.SetProducts( statuses );
            fixture.Settle();
            ASSERT_FALSE( list.IsEmptyStateShown() );
            ASSERT_TRUE( 5 == list.GetProductCount() && 5 == list.GetVisibleProductCount() );
            ASSERT_TRUE( "mygame,mygame-dlc1,mygame-dlc2,other,locked" == Order( list ) );
            ASSERT_TRUE( 5 == list.GetRowCreateCount() );

            // the children are indented and the parent has the button that opens and closes them
            ASSERT_TRUE( NameLeft( list, "mygame-dlc1" ) > NameLeft( list, "mygame" ) && NameLeft( list, "mygame-dlc2" ) == NameLeft( list, "mygame-dlc1" ) );
            ASSERT_TRUE( NameLeft( list, "other" ) == NameLeft( list, "mygame" ) );
            ASSERT_TRUE( list.GetRowWidget( "mygame" )->GetChildWidget( "Expander" )->GetBoolProperty( GUI::EWidgetProperty_Visible ) );
            ASSERT_FALSE( list.GetRowWidget( "other" )->GetChildWidget( "Expander" )->GetBoolProperty( GUI::EWidgetProperty_Visible ) );
            ASSERT_TRUE( "-" == list.GetRowWidget( "mygame" )->GetChildWidget( "Expander" )->GetProperty( GUI::EWidgetProperty_Text ) );

            // the rows are one below the other
            ASSERT_TRUE( list.GetRowWidget( "mygame" )->GetRect().top < list.GetRowWidget( "mygame-dlc1" )->GetRect().top );
            ASSERT_TRUE( list.GetRowWidget( "mygame-dlc2" )->GetRect().top < list.GetRowWidget( "other" )->GetRect().top );

            // closed: the children are out of view and the others move up
            const Int32 otherTop = list.GetRowWidget( "other" )->GetRect().top;
            ASSERT_TRUE( list.SetExpanded( "mygame", false ) && !list.IsExpanded( "mygame" ) );
            fixture.Settle();
            ASSERT_TRUE( 3 == list.GetVisibleProductCount() && "mygame,other,locked" == Order( list ) );
            ASSERT_FALSE( list.IsRowShown( "mygame-dlc1" ) );
            ASSERT_TRUE( GUCEF_NULL == list.GetRowWidget( "mygame-dlc1" ) );
            ASSERT_TRUE( list.GetRowWidget( "other" )->GetRect().top < otherTop );
            ASSERT_TRUE( "+" == list.GetRowWidget( "mygame" )->GetChildWidget( "Expander" )->GetProperty( GUI::EWidgetProperty_Text ) );
            ASSERT_TRUE( list.SetExpanded( "mygame", true ) );
            fixture.Settle();
            ASSERT_TRUE( 5 == list.GetVisibleProductCount() && list.IsRowShown( "mygame-dlc1" ) && 5 == list.GetRowCreateCount() );
            ASSERT_FALSE( list.SetExpanded( "other", false ) );

            // the mouse opens and closes with the button
            GUI::CWidget* expander = list.GetRowWidget( "mygame" )->GetChildWidget( "Expander" );
            ClickWidget( fixture.context, expander );
            ASSERT_TRUE( !list.IsExpanded( "mygame" ) && 3 == list.GetVisibleProductCount() );
            ClickWidget( fixture.context, expander );
            ASSERT_TRUE( list.IsExpanded( "mygame" ) && 5 == list.GetVisibleProductCount() );

            // flat: every product a row of one level, no buttons
            list.SetTreeMode( false );
            fixture.Settle();
            ASSERT_TRUE( 5 == list.GetVisibleProductCount() && NameLeft( list, "mygame-dlc1" ) == NameLeft( list, "mygame" ) );
            ASSERT_FALSE( list.GetRowWidget( "mygame" )->GetChildWidget( "Expander" )->GetBoolProperty( GUI::EWidgetProperty_Visible ) );
            list.SetTreeMode( true );
            fixture.Settle();
            ASSERT_TRUE( NameLeft( list, "mygame-dlc1" ) > NameLeft( list, "mygame" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Badges: every state has its own word, symbol and colour, readable text on it, and a family shows what needs attention" )
    try
    {
        typedef PRODMANGUI::CProductListForm TForm;
        const TStatus::TProductState states[] = { TStatus::PRODUCTSTATE_NOT_INSTALLED, TStatus::PRODUCTSTATE_UPDATE_AVAILABLE, TStatus::PRODUCTSTATE_QUEUED, TStatus::PRODUCTSTATE_DOWNLOADING,
                                                  TStatus::PRODUCTSTATE_VERIFYING, TStatus::PRODUCTSTATE_APPLYING, TStatus::PRODUCTSTATE_REPAIRING, TStatus::PRODUCTSTATE_READY,
                                                  TStatus::PRODUCTSTATE_RUNNING, TStatus::PRODUCTSTATE_FAILED, TStatus::PRODUCTSTATE_UNAVAILABLE };
        GUCEF::vector< TForm::TBadge > badges;
        for ( UInt32 i=0; i<11; ++i )
            badges.push_back( TForm::ComputeBadge( MakeStatus( "p", "P", states[ i ] ) ) );
        TStatus paused = MakeStatus( "p", "P", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
        paused.SetPaused( true );
        badges.push_back( TForm::ComputeBadge( paused ) );
        TStatus sale = MakeStatus( "p", "P", TStatus::PRODUCTSTATE_NOT_INSTALLED );
        sale.SetEntitlement( PRODMAN::CIEntitlementProvider::ENTITLEMENT_PURCHASABLE );
        badges.push_back( TForm::ComputeBadge( sale ) );
        TStatus locked = MakeStatus( "p", "P", TStatus::PRODUCTSTATE_NOT_INSTALLED );
        locked.SetEntitlement( PRODMAN::CIEntitlementProvider::ENTITLEMENT_LOCKED );
        badges.push_back( TForm::ComputeBadge( locked ) );
        ASSERT_TRUE( 14 == badges.size() && (UInt32) TForm::BADGE_COUNT == badges.size() );
        ASSERT_TRUE( TForm::BADGE_UPDATE_AVAILABLE == badges[ 1 ] && TForm::BADGE_RUNNING == badges[ 8 ] && TForm::BADGE_FAILED == badges[ 9 ] );
        ASSERT_TRUE( TForm::BADGE_PURCHASABLE == badges[ 12 ] && TForm::BADGE_LOCKED == badges[ 13 ] && TForm::BADGE_PAUSED == badges[ 11 ] );

        const PRODMANGUI::CProductTexts& texts = PRODMANGUI::CPRODMANGuiGlobal::Instance()->GetTexts();
        for ( UInt32 a=0; a<(UInt32) badges.size(); ++a )
        {
            ASSERT_TRUE( (UInt32) badges[ a ] == a );
            ASSERT_FALSE( TForm::GetBadgeText( badges[ a ], texts ).IsNULLOrEmpty() );
            ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( TForm::GetBadgeColour( badges[ a ] ), PRODMANGUI::CAccentColour::GetReadableTextColour( TForm::GetBadgeColour( badges[ a ] ) ) ) >= 4.5f );
            for ( UInt32 b=a+1; b<(UInt32) badges.size(); ++b )
            {
                ASSERT_FALSE( TForm::GetBadgeText( badges[ a ], texts ) == TForm::GetBadgeText( badges[ b ], texts ) );
                ASSERT_FALSE( CORE::CString( TForm::GetBadgeSymbol( badges[ a ] ) ) == CORE::CString( TForm::GetBadgeSymbol( badges[ b ] ) ) );
                ASSERT_FALSE( TForm::GetBadgeColour( badges[ a ] ) == TForm::GetBadgeColour( badges[ b ] ) );
            }
        }

        // a family with an add-on that has an update shows the update; one that is only ready stays ready
        TStatus family = MakeStatus( "game", "Game", TStatus::PRODUCTSTATE_READY );
        family.SetChildCount( 2 );
        family.SetAggregateState( TStatus::PRODUCTSTATE_READY );
        ASSERT_TRUE( TForm::BADGE_READY == TForm::ComputeBadge( family ) );
        family.SetAggregateState( TStatus::PRODUCTSTATE_FAILED );
        ASSERT_TRUE( TForm::BADGE_FAILED == TForm::ComputeBadge( family ) );
        family.SetAggregateState( TStatus::PRODUCTSTATE_DOWNLOADING );
        ASSERT_TRUE( TForm::BADGE_DOWNLOADING == TForm::ComputeBadge( family ) );

        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            TList list( fixture.context );
            ASSERT_TRUE( list.Build() );
            TStatus::TVector statuses;
            MakeCatalogueStatuses( statuses );
            list.SetProducts( statuses );
            fixture.Settle();
            ASSERT_TRUE( TForm::BADGE_UPDATE_AVAILABLE == list.GetBadge( "mygame" ) );        // the family of My Game has an update
            ASSERT_TRUE( TForm::BADGE_UPDATE_AVAILABLE == list.GetBadge( "mygame-dlc1" ) );
            ASSERT_TRUE( TForm::BADGE_PURCHASABLE == list.GetBadge( "mygame-dlc2" ) );
            ASSERT_TRUE( TForm::BADGE_DOWNLOADING == list.GetBadge( "other" ) );
            ASSERT_TRUE( TForm::BADGE_LOCKED == list.GetBadge( "locked" ) );
            ASSERT_TRUE( "Update available" == list.GetBadgeShownText( "mygame-dlc1" ) && "For sale" == list.GetBadgeShownText( "mygame-dlc2" ) && "Locked" == list.GetBadgeShownText( "locked" ) );
            ASSERT_TRUE( "Expansion One\nUpdate available" == list.GetRowTooltip( "mygame-dlc1" ) );

            // the progress of the product that transfers
            ASSERT_TRUE( list.IsProgressShown( "other" ) && !list.IsProgressShown( "locked" ) && !list.IsProgressShown( "mygame" ) );
            ASSERT_TRUE( "Other Game" == list.GetNameShownText( "other" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Updates are incremental: the row of the product that changed changes, rows come and go for the products that came and went, the others stay" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            TList list( fixture.context );
            ASSERT_TRUE( list.Build() );
            TStatus::TVector statuses;
            MakeCatalogueStatuses( statuses );
            list.SetProducts( statuses );
            fixture.Settle();
            GUI::CWidget* gameRow = list.GetRowWidget( "mygame" );
            GUI::CWidget* otherRow = list.GetRowWidget( "other" );
            const UInt32 created = list.GetRowCreateCount();
            const UInt32 updated = list.GetRowUpdateCount();
            const UInt32 removed = list.GetRowRemoveCount();
            ASSERT_TRUE( 5 == created && 0 == removed );

            // the same status: nothing
            TStatus same = statuses[ 1 ];
            ASSERT_FALSE( list.UpdateStatus( same ) );
            ASSERT_TRUE( updated == list.GetRowUpdateCount() );

            // progress of the one product
            TStatus moved = statuses[ 1 ];
            moved.SetBytesDone( 600 );
            ASSERT_TRUE( list.UpdateStatus( moved ) );
            ASSERT_TRUE( updated + 1 == list.GetRowUpdateCount() && created == list.GetRowCreateCount() && removed == list.GetRowRemoveCount() );
            ASSERT_TRUE( list.GetRowWidget( "other" ) == otherRow && list.GetRowWidget( "mygame" ) == gameRow );
            GUI::CWidget* bar = otherRow->GetChildWidget( "Progress" );
            ASSERT_TRUE( bar->GetFloatProperty( GUI::EWidgetProperty_Value ) > 59.9f && bar->GetFloatProperty( GUI::EWidgetProperty_Value ) < 60.1f );

            // the state changes: the badge, and the progress goes
            TStatus done = MakeStatus( "other", "Other Game", TStatus::PRODUCTSTATE_READY, Mask( TStatus::PRODUCTACTION_PLAY ) );
            ASSERT_TRUE( list.UpdateStatus( done ) );
            ASSERT_TRUE( PRODMANGUI::CProductListForm::BADGE_READY == list.GetBadge( "other" ) && !list.IsProgressShown( "other" ) && "Ready" == list.GetBadgeShownText( "other" ) );
            ASSERT_TRUE( updated + 2 == list.GetRowUpdateCount() );

            // a new add-on: one row more, the others stay where they are
            TStatus addOn = MakeStatus( "mygame-dlc3", "Expansion Three", TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( TStatus::PRODUCTACTION_INSTALL ) );
            addOn.SetParentId( "mygame" );
            ASSERT_TRUE( list.UpdateStatus( addOn ) );
            fixture.Settle();
            ASSERT_TRUE( created + 1 == list.GetRowCreateCount() && 6 == list.GetProductCount() );
            ASSERT_TRUE( "mygame,mygame-dlc1,mygame-dlc2,mygame-dlc3,other,locked" == Order( list ) );
            ASSERT_TRUE( list.GetRowWidget( "other" ) == otherRow && list.GetRowWidget( "mygame" ) == gameRow );

            // the catalogue again with an add-on less and a product more: the rows of what stays are the same widgets
            statuses.pop_back();
            TStatus fresh = MakeStatus( "fresh", "Fresh Game", TStatus::PRODUCTSTATE_NOT_INSTALLED, Mask( TStatus::PRODUCTACTION_INSTALL ) );
            statuses.push_back( fresh );
            const UInt32 createdBefore = list.GetRowCreateCount();
            const UInt32 removedBefore = list.GetRowRemoveCount();
            list.SetProducts( statuses );
            fixture.Settle();
            ASSERT_TRUE( createdBefore + 1 == list.GetRowCreateCount() && removedBefore + 2 == list.GetRowRemoveCount() );
            ASSERT_TRUE( list.GetRowWidget( "other" ) == otherRow && list.GetRowWidget( "mygame" ) == gameRow );
            ASSERT_TRUE( "mygame,mygame-dlc1,other,locked,fresh" == Order( list ) );
            ASSERT_FALSE( list.HasProduct( "mygame-dlc2" ) || list.HasProduct( "mygame-dlc3" ) );

            // a parent takes its children with it
            const UInt32 removedNow = list.GetRowRemoveCount();
            ASSERT_TRUE( list.RemoveProduct( "mygame" ) );
            fixture.Settle();
            ASSERT_TRUE( removedNow + 2 == list.GetRowRemoveCount() && "other,locked,fresh" == Order( list ) );
            ASSERT_FALSE( list.RemoveProduct( "mygame" ) );
            list.Clear();
            fixture.Settle();
            ASSERT_TRUE( 0 == list.GetProductCount() && list.IsEmptyStateShown() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Selection and input: a click selects and activates, the keys and the controller move from product to product, Right and Left open and close" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            TList list( fixture.context );
            ASSERT_TRUE( list.Build() );
            TStatus::TVector statuses;
            MakeCatalogueStatuses( statuses );
            list.SetProducts( statuses );
            fixture.Settle();
            CStringLog selected( &list, TList::SelectionChangedEvent );
            CStringLog activated( &list, TList::ProductActivatedEvent );

            ASSERT_TRUE( list.GetSelectedProductId().IsNULLOrEmpty() );
            ClickWidget( fixture.context, list.GetRowWidget( "other" ) );
            ASSERT_TRUE( "other" == list.GetSelectedProductId() && 1 == activated.GetCount() && "other" == activated.GetLast() );
            ASSERT_TRUE( "other" == selected.GetLast() );
            const GUI::CColour selectedColour = list.GetRowWidget( "other" )->GetColourProperty( GUI::EWidgetProperty_BackgroundColour );
            const GUI::CColour plainColour = list.GetRowWidget( "locked" )->GetColourProperty( GUI::EWidgetProperty_BackgroundColour );
            ASSERT_FALSE( selectedColour == plainColour );
            ASSERT_TRUE( PRODMANGUI::CAccentColour::GetContrastRatio( selectedColour, list.GetRowWidget( "other" )->GetChildWidget( "Name" )->GetColourProperty( GUI::EWidgetProperty_TextColour ) ) >= 4.5f );

            // programmatic: a hidden child opens its parent
            ASSERT_TRUE( list.SetExpanded( "mygame", false ) );
            fixture.Settle();
            ASSERT_TRUE( list.SelectProduct( "mygame-dlc2" ) );
            ASSERT_TRUE( list.IsExpanded( "mygame" ) && "mygame-dlc2" == list.GetSelectedProductId() && list.IsRowShown( "mygame-dlc2" ) );
            ASSERT_FALSE( list.SelectProduct( "nothing" ) );
            ASSERT_TRUE( "mygame-dlc2" == list.GetSelectedProductId() );
            ASSERT_TRUE( list.SelectProduct( CORE::CString::Empty ) && list.GetSelectedProductId().IsNULLOrEmpty() && selected.GetLast().IsNULLOrEmpty() );
            const UInt32 selections = selected.GetCount();
            ASSERT_TRUE( list.SelectProduct( CORE::CString::Empty ) && selections == selected.GetCount() );

            // the keyboard and the controller: down through the rows, one after the other
            fixture.Settle();
            FocusRow( fixture, list, "mygame" );
            ASSERT_TRUE( "mygame" == list.GetSelectedProductId() && list.IsFocusRingShown( "mygame" ) );
            fixture.context->InjectNavigation( GUI::NAVIGATION_DOWN );
            ASSERT_TRUE( "mygame-dlc1" == list.GetSelectedProductId() && list.IsFocusRingShown( "mygame-dlc1" ) && !list.IsFocusRingShown( "mygame" ) );
            fixture.context->InjectNavigation( GUI::NAVIGATION_DOWN );
            ASSERT_TRUE( "mygame-dlc2" == list.GetSelectedProductId() );
            fixture.context->InjectNavigation( GUI::NAVIGATION_DOWN );
            ASSERT_TRUE( "other" == list.GetSelectedProductId() );
            fixture.context->InjectNavigation( GUI::NAVIGATION_UP );
            fixture.context->InjectNavigation( GUI::NAVIGATION_UP );
            fixture.context->InjectNavigation( GUI::NAVIGATION_UP );
            ASSERT_TRUE( "mygame" == list.GetSelectedProductId() );

            // Enter and Accept activate the focused product
            const UInt32 activations = activated.GetCount();
            fixture.context->InjectKey( INPUT::KEYCODE_RETURN, true, 0 );
            fixture.context->InjectKey( INPUT::KEYCODE_RETURN, false, 0 );
            ASSERT_TRUE( activations + 1 == activated.GetCount() && "mygame" == activated.GetLast() );
            fixture.context->InjectNavigation( GUI::NAVIGATION_ACCEPT );
            ASSERT_TRUE( activations + 2 == activated.GetCount() );

            // Left closes the family, Right opens it, Left on a child goes to the parent
            fixture.context->InjectNavigation( GUI::NAVIGATION_LEFT );
            fixture.Settle();
            ASSERT_TRUE( !list.IsExpanded( "mygame" ) && 3 == list.GetVisibleProductCount() );
            fixture.context->InjectNavigation( GUI::NAVIGATION_RIGHT );
            fixture.Settle();
            ASSERT_TRUE( list.IsExpanded( "mygame" ) && 5 == list.GetVisibleProductCount() );
            fixture.context->InjectNavigation( GUI::NAVIGATION_DOWN );
            ASSERT_TRUE( "mygame-dlc1" == list.GetSelectedProductId() );
            fixture.context->InjectNavigation( GUI::NAVIGATION_LEFT );
            ASSERT_TRUE( "mygame" == list.GetSelectedProductId() && list.IsExpanded( "mygame" ) );

            // selection follows the focus only when asked to
            list.SetSelectOnFocus( false );
            ASSERT_FALSE( list.GetSelectOnFocus() );
            fixture.context->InjectNavigation( GUI::NAVIGATION_DOWN );
            ASSERT_TRUE( "mygame" == list.GetSelectedProductId() && list.IsFocusRingShown( "mygame-dlc1" ) );
            list.SetSelectOnFocus( true );

            // the selected product goes: the selection goes with it, and says so
            ASSERT_TRUE( list.SelectProduct( "locked" ) );
            const UInt32 before = selected.GetCount();
            ASSERT_TRUE( list.RemoveProduct( "locked" ) );
            ASSERT_TRUE( list.GetSelectedProductId().IsNULLOrEmpty() && before + 1 == selected.GetCount() && selected.GetLast().IsNULLOrEmpty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The rail: the icon and a symbol badge, the name as tooltip, the same navigation; icons by path and from the content feed" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            TList list( fixture.context );
            ASSERT_TRUE( list.Build() );
            TStatus::TVector statuses;
            MakeCatalogueStatuses( statuses );
            list.SetProducts( statuses );
            fixture.Settle();
            const Int32 listRowHeight = list.GetRowHeight();
            ASSERT_TRUE( "Update available" == list.GetBadgeShownText( "mygame-dlc1" ) );

            list.SetStyle( TList::STYLE_RAIL );
            fixture.Settle();
            ASSERT_TRUE( TList::STYLE_RAIL == list.GetStyle() && list.GetRowHeight() >= 52 );
            ASSERT_TRUE( "^" == list.GetBadgeShownText( "mygame-dlc1" ) && "$" == list.GetBadgeShownText( "mygame-dlc2" ) && "x" == list.GetBadgeShownText( "locked" ) && "v" == list.GetBadgeShownText( "other" ) );
            ASSERT_FALSE( list.GetRowWidget( "other" )->GetChildWidget( "Name" )->GetBoolProperty( GUI::EWidgetProperty_Visible ) );
            ASSERT_TRUE( "Other Game\nDownloading" == list.GetRowTooltip( "other" ) );
            ASSERT_TRUE( list.GetRowWidget( "other" )->GetRect().height > 0 && 5 == list.GetVisibleProductCount() );
            const GUI::CRect gameRect = list.GetRowWidget( "mygame" )->GetRect();
            const GUI::CRect addOnRect = list.GetRowWidget( "mygame-dlc1" )->GetRect();
            ASSERT_TRUE( addOnRect.top >= gameRect.top + gameRect.height && addOnRect.height == gameRect.height );

            // the rail is reached by the keys as well
            FocusRow( fixture, list, "mygame" );
            fixture.context->InjectNavigation( GUI::NAVIGATION_DOWN );
            ASSERT_TRUE( "mygame-dlc1" == list.GetSelectedProductId() );
            list.SetStyle( TList::STYLE_LIST );
            fixture.Settle();
            ASSERT_TRUE( listRowHeight == list.GetRowHeight() && "Update available" == list.GetBadgeShownText( "mygame-dlc1" ) );

            // the icons
            list.SetIconPath( "mygame", "mygame-icon" );
            ASSERT_TRUE( "mygame-icon" == list.GetIconPath( "mygame" ) && "mygame-icon" == list.GetRowWidget( "mygame" )->GetChildWidget( "Icon" )->GetProperty( GUI::EWidgetProperty_Image ) );
            CORE::CString noIcon = list.GetIconPath( "other" );
            ASSERT_TRUE( noIcon.IsNULLOrEmpty() );

            CFakeContentFeed* feed = GUCEF_NEW CFakeContentFeed();
            PRODMAN::CContentFeedPtr feedPtr( feed );
            feed->SetIcon( "mygame", "mygame/icon.png" );
            feed->SetIcon( "other", "other/icon.png" );
            list.SetContentFeed( feedPtr, "art/launcher" );
            ASSERT_TRUE( "art/launcher/other/icon.png" == list.GetIconPath( "other" ) );
            ASSERT_TRUE( "mygame-icon" == list.GetIconPath( "mygame" ) );        // the icon that was set wins
            ASSERT_TRUE( list.GetIconPath( "locked" ).IsNULLOrEmpty() );
            feed->SetIcon( "locked", "locked/icon.png" );
            PumpFor( 20 );
            ASSERT_TRUE( "art/launcher/locked/icon.png" == list.GetIconPath( "locked" ) );
            list.SetContentFeed( PRODMAN::CContentFeedPtr(), CORE::CString::Empty );
            ASSERT_TRUE( list.GetIconPath( "other" ).IsNULLOrEmpty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Nothing is left behind when the form goes" )
    try
    {
        CFormFixture fixture;
        ASSERT_TRUE( GUCEF_NULL != fixture.context );
        if ( GUCEF_NULL != fixture.context )
        {
            {
                TList list( fixture.context );
                ASSERT_TRUE( list.Build() );
                TStatus::TVector statuses;
                MakeCatalogueStatuses( statuses );
                list.SetProducts( statuses );
                fixture.Settle();
                ASSERT_TRUE( fixture.WidgetCount() > fixture.widgetsBefore + 20 );
            }
            for ( UInt32 i=0; i<3; ++i )
                fixture.Settle();
            ASSERT_TRUE( fixture.widgetsBefore == fixture.WidgetCount() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
