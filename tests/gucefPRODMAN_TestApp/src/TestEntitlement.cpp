/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#include "TestProductRig.h"
#define GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H ? */

#include "TestEntitlement.h"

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

using namespace GUCEF;
using namespace GUCEF::PRODMAN;
using namespace UpdateTest;
using namespace ProductTest;

typedef CProductStatus TStatus;

namespace {

/** A product that needs a right, with the key "rights-key" for the entitlement provider */
CProductDefinition
PaidProduct( const CProductRig& rig, bool purchasable )
{
    CProductDefinition product = MakeProduct( rig, "paid", "Paid Game" );
    CProductEntitlementHint hint;
    hint.SetKey( "paid-key" );
    hint.SetRequired( true );
    hint.SetPurchasable( purchasable );
    product.SetEntitlement( hint );
    CProductStoreEntry direct;
    direct.SetStoreId( "direct" );
    direct.SetPageUrl( "https://shop.example/paid" );
    product.AddStore( direct );
    return product;
}

/*-------------------------------------------------------------------------*/

bool
HasExactly( const TStatus& status, const char* actions )
{
    GUCEF::vector< TStatus::TProductAction > found;
    status.GetActions( found );
    CORE::CString text;
    for ( size_t i=0; i<found.size(); ++i )
        text += ( 0 == i ? "" : "," ) + CORE::CString( TStatus::ActionToString( found[ i ] ) );
    return CORE::CString( actions ).IsNULLOrEmpty() ? text.IsNULLOrEmpty() : text == actions;
}

/*-------------------------------------------------------------------------*/

void
TestProviders( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The null provider makes everything available and the registry asks the provider in use only for a product that needs a right" )
        try
        {
            CProductRig rig( "RightsNull" );
            CProductDefinition free = MakeProduct( rig, "free", "Free" );
            CProductDefinition paid = PaidProduct( rig, true );
            CNullEntitlementProvider null;
            ASSERT_TRUE( CIEntitlementProvider::ENTITLEMENT_OWNED == null.GetEntitlement( free ) && CIEntitlementProvider::ENTITLEMENT_OWNED == null.GetEntitlement( paid ) );
            ASSERT_TRUE( CORE::CString( "null" ) == null.GetProviderId() && 0 == null.GetRevision() );
            ASSERT_TRUE( CORE::CString( "owned" ) == CIEntitlementProvider::EntitlementStateToString( CIEntitlementProvider::ENTITLEMENT_OWNED ) );
            ASSERT_TRUE( CORE::CString( "purchasable" ) == CIEntitlementProvider::EntitlementStateToString( CIEntitlementProvider::ENTITLEMENT_PURCHASABLE ) );
            ASSERT_TRUE( CORE::CString( "locked" ) == CIEntitlementProvider::EntitlementStateToString( CIEntitlementProvider::ENTITLEMENT_LOCKED ) );

            ASSERT_TRUE( "null" == rig.entitlements.GetActiveProviderId() );
            ASSERT_TRUE( CIEntitlementProvider::ENTITLEMENT_OWNED == rig.entitlements.Evaluate( paid ) );

            CFakeEntitlementProvider* fake = new CFakeEntitlementProvider();
            ASSERT_TRUE( rig.entitlements.RegisterProvider( "fakerights", CEntitlementProviderPtr( fake ) ) );
            ASSERT_FALSE( rig.entitlements.SetActiveProvider( "nothing" ) );
            ASSERT_TRUE( rig.entitlements.SetActiveProvider( "fakerights" ) && "fakerights" == rig.entitlements.GetActiveProviderId() );
            const UInt64 revisionBefore = rig.entitlements.GetRevision();

            // a product that needs no right is never asked about
            ASSERT_TRUE( CIEntitlementProvider::ENTITLEMENT_OWNED == rig.entitlements.Evaluate( free ) && 0 == fake->asked );
            // the provider knows nothing of the key: locked, and a purchasable product shows as such
            ASSERT_TRUE( CIEntitlementProvider::ENTITLEMENT_PURCHASABLE == rig.entitlements.Evaluate( paid ) && 1 == fake->asked );
            CProductDefinition unpurchasable = PaidProduct( rig, false );
            ASSERT_TRUE( CIEntitlementProvider::ENTITLEMENT_LOCKED == rig.entitlements.Evaluate( unpurchasable ) );
            fake->answers[ "paid-key" ] = CIEntitlementProvider::ENTITLEMENT_OWNED;
            ASSERT_TRUE( CIEntitlementProvider::ENTITLEMENT_OWNED == rig.entitlements.Evaluate( paid ) );
            ++fake->revision;
            ASSERT_TRUE( rig.entitlements.GetRevision() != revisionBefore );

            // the plugin leaves: back to the null provider
            ASSERT_TRUE( rig.entitlements.UnregisterProvider( "fakerights" ) );
            ASSERT_TRUE( "null" == rig.entitlements.GetActiveProviderId() && CIEntitlementProvider::ENTITLEMENT_OWNED == rig.entitlements.Evaluate( unpurchasable ) );
            ASSERT_FALSE( rig.entitlements.SetActiveProvider( "fakerights" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestModel( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: A product is owned, purchasable or locked in the model, the actions follow, and a change of the rights shows without a restart" )
        try
        {
            CProductRig rig( "RightsModel" );
            ASSERT_TRUE( rig.source.Publish( "paid", "stable", 1, MakeReleaseFiles( 1 ) ) );
            CFakeEntitlementProvider* fake = new CFakeEntitlementProvider();
            ASSERT_TRUE( rig.entitlements.RegisterProvider( "fakerights", CEntitlementProviderPtr( fake ) ) );
            ASSERT_TRUE( rig.entitlements.SetActiveProvider( "fakerights" ) );
            CFakeStoreIntegration* store = new CFakeStoreIntegration( "fakestore", ".fakestore" );
            store->purchasable = true;
            store->priceText = "9.99 FAKE";
            store->purchaseUri = "https://fakestore.example/buy/paid";
            ASSERT_TRUE( rig.stores.RegisterProvider( "fakestore", CStoreIntegrationPtr( store ) ) );
            rig.manager->SetActiveStore( "fakestore" );

            PRODMAN::TProductDefinitionVector products;
            products.push_back( PaidProduct( rig, true ) );
            CProductDefinition locked = PaidProduct( rig, false );
            locked.SetId( "locked" );
            locked.SetName( "Locked Game" );
            CProductEntitlementHint hint = locked.GetEntitlement();
            hint.SetKey( "locked-key" );
            locked.SetEntitlement( hint );
            products.push_back( locked );
            products.push_back( MakeProduct( rig, "free", "Free" ) );
            CORE::CString reason;
            ASSERT_TRUE( rig.Start( MakeCatalogue( products ), reason ) );

            // owned: install; purchasable: buy with the price of the store; locked: nothing; free: install
            CHasAction freeInstall( rig, "free", TStatus::PRODUCTACTION_INSTALL );
            ASSERT_TRUE( rig.PumpUntil( freeInstall ) );
            TStatus paid = rig.StatusOf( "paid" );
            ASSERT_TRUE( CIEntitlementProvider::ENTITLEMENT_PURCHASABLE == paid.GetEntitlement() && HasExactly( paid, "buy" ) && "9.99 FAKE" == paid.GetPriceText() );
            TStatus lockedStatus = rig.StatusOf( "locked" );
            ASSERT_TRUE( CIEntitlementProvider::ENTITLEMENT_LOCKED == lockedStatus.GetEntitlement() );
            ASSERT_TRUE( HasExactly( lockedStatus, "" ) );
            ASSERT_TRUE( HasExactly( rig.StatusOf( "free" ), "install" ) && CIEntitlementProvider::ENTITLEMENT_OWNED == rig.StatusOf( "free" ).GetEntitlement() );

            // refusals: no right means no install
            ASSERT_FALSE( rig.manager->Install( "paid", "", "", reason ) );
            ASSERT_TRUE( reason.HasSubstr( "no right", true ) >= 0 );
            ASSERT_FALSE( rig.manager->Install( "locked", "", "", reason ) );
            CORE::CString openUri;
            ASSERT_FALSE( rig.manager->Buy( "locked", openUri, reason ) );

            // buy: handed to the store of the program
            ASSERT_TRUE( rig.manager->Buy( "paid", openUri, reason ) );
            ASSERT_TRUE( 1 == store->purchases && "paid" == store->lastPurchaseProduct && "https://fakestore.example/buy/paid" == openUri );
            ASSERT_FALSE( rig.manager->Buy( "free", openUri, reason ) );       // nothing to buy
            ASSERT_FALSE( rig.manager->Buy( "nothing", openUri, reason ) );
            ASSERT_TRUE( 1 == store->purchases );
            store->purchasable = false;
            ASSERT_FALSE( rig.manager->Buy( "paid", openUri, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "sells nothing", true ) >= 0 );

            // the player bought it: the provider says so and raises its revision
            const UInt32 askedBefore = fake->asked;
            rig.PumpFor( 100 );
            ASSERT_TRUE( askedBefore == fake->asked );                           // nobody asks again while nothing changed
            fake->answers[ "paid-key" ] = CIEntitlementProvider::ENTITLEMENT_OWNED;
            ++fake->revision;
            CHasAction canInstall( rig, "paid", TStatus::PRODUCTACTION_INSTALL );
            ASSERT_TRUE( rig.PumpUntil( canInstall ) );
            paid = rig.StatusOf( "paid" );
            ASSERT_TRUE( CIEntitlementProvider::ENTITLEMENT_OWNED == paid.GetEntitlement() && HasExactly( paid, "install" ) );
            ASSERT_TRUE( rig.manager->Install( "paid", "", "", reason ) );
            CInstalledSequenceIs installed( rig, "paid", 1 );
            ASSERT_TRUE( rig.PumpUntil( installed ) );

            // the provider is switched back: everything is owned
            ASSERT_TRUE( rig.entitlements.SetActiveProvider( "null" ) );
            CHasAction unlocked( rig, "locked", TStatus::PRODUCTACTION_INSTALL );
            ASSERT_TRUE( rig.PumpUntil( unlocked ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The direct purchase hands the page of the publisher to the caller, and only for a product the publisher sells there" )
        try
        {
            CProductRig rig( "RightsDirect" );
            CFakeEntitlementProvider* fake = new CFakeEntitlementProvider();
            ASSERT_TRUE( rig.entitlements.RegisterProvider( "fakerights", CEntitlementProviderPtr( fake ) ) );
            ASSERT_TRUE( rig.entitlements.SetActiveProvider( "fakerights" ) );
            PRODMAN::TProductDefinitionVector products;
            products.push_back( PaidProduct( rig, true ) );
            CProductDefinition noPage = PaidProduct( rig, true );
            noPage.SetId( "nopage" );
            noPage.SetName( "No Page" );
            noPage.SetStores( CProductDefinition::TStoreEntryVector() );
            CProductEntitlementHint hint = noPage.GetEntitlement();
            hint.SetKey( "nopage-key" );
            noPage.SetEntitlement( hint );
            products.push_back( noPage );
            CORE::CString reason;
            ASSERT_TRUE( rig.Start( MakeCatalogue( products ), reason ) );
            CHasAction canBuy( rig, "paid", TStatus::PRODUCTACTION_BUY );
            ASSERT_TRUE( rig.PumpUntil( canBuy ) );
            ASSERT_TRUE( rig.StatusOf( "paid" ).GetPriceText().IsNULLOrEmpty() );     // the publisher's page shows the price, not the launcher
            ASSERT_FALSE( rig.StatusOf( "nopage" ).HasAction( TStatus::PRODUCTACTION_BUY ) );     // the publisher sells it nowhere here
            CORE::CString openUri;
            ASSERT_TRUE( rig.manager->Buy( "paid", openUri, reason ) && "https://shop.example/paid" == openUri );
            ASSERT_FALSE( rig.manager->Buy( "nopage", openUri, reason ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformEntitlementTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Entitlement TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "Entitlement" );

    if ( !PrepareProductCodecs() )
        return;
    TestProviders();
    TestModel();
}

/*-------------------------------------------------------------------------*/
