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

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PRODMAN_CUPDATETARGETBUILDER_H
#include "gucefPRODMAN_CUpdateTargetBuilder.h"
#define GUCEF_PRODMAN_CUPDATETARGETBUILDER_H
#endif /* GUCEF_PRODMAN_CUPDATETARGETBUILDER_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#include "TestProductRig.h"
#define GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H ? */

#include "TestStoreIntegration.h"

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

CORE::CString::StringVector
List( const char* a, const char* b = GUCEF_NULL )
{
    CORE::CString::StringVector values;
    values.push_back( a );
    if ( GUCEF_NULL != b )
        values.push_back( b );
    return values;
}

/*-------------------------------------------------------------------------*/

/** Every file below a VFS directory with its content, so a directory can be compared with itself later */
bool
Snapshot( const CORE::CString& vfsDirectory, GUCEF::map< CORE::CString, CORE::CString >& files )
{
    files.clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringVector listed;
    if ( !vfs.GetFileList( listed, vfsDirectory, true, true, CORE::CString::Empty ) )
        return true;        // a directory that is not there holds nothing
    CORE::CString::StringVector names;
    PATCHER::CReleaseRepository::MakeRelativeList( listed, vfsDirectory, names );
    for ( size_t i=0; i<names.size(); ++i )
    {
        CORE::CDynamicBuffer bytes;
        if ( !vfs.LoadFile( bytes, vfsDirectory + "/" + names[ i ], "rb" ) )
            return false;
        files[ names[ i ] ] = PATCHER::CVfsDocumentFile::Sha256Hex( bytes );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CProductDefinition
StoreProduct( const CProductRig& rig, const char* storeId, const char* applicationId )
{
    CProductDefinition product = MakeProduct( rig, "mygame", "My Game" );
    CProductStoreEntry store;
    store.SetStoreId( storeId );
    store.SetApplicationId( applicationId );
    store.SetPageUrl( CORE::CString( "https://shop.example/" ) + applicationId );
    product.AddStore( store );
    CProductCatalogueComponent base;
    base.SetName( "base" );
    base.SetOwnership( "store" );
    product.AddComponent( base );
    CProductCatalogueComponent content;
    content.SetName( "launcher-content" );
    content.SetOwnership( "launcher" );
    product.AddComponent( content );
    CLaunchDescriptor launch;
    launch.executable = "run.sh";
    product.SetLaunch( launch );
    return product;
}

/*-------------------------------------------------------------------------*/

/** The release of the product: the game files belong to the store, the art of the launcher to the launcher */
TReleaseComponentVector
Release( UInt32 version, const CORE::CString& scriptBody = CORE::CString() )
{
    const CORE::CString v = CORE::ToString( version );
    TReleaseFileVector base;
    base.push_back( SReleaseFile( "run.sh", scriptBody.IsNULLOrEmpty() ? "#!/bin/sh\nexit 0\n# version " + v + "\n" : scriptBody + "# version " + v + "\n", true ) );
    base.push_back( SReleaseFile( "store/game.bin", "the game binary of release " + v ) );
    base.push_back( SReleaseFile( ".fakestore", "marker " + v ) );
    TReleaseFileVector content;
    content.push_back( SReleaseFile( "art/pack.json", "the art pack of release " + v ) );
    content.push_back( SReleaseFile( "launcher/news.txt", "the news of release " + v ) );
    TReleaseComponentVector components;
    components.push_back( SReleaseComponent( "base", PATCHER::CReleaseComponent::OwnershipStore, base ) );
    components.push_back( SReleaseComponent( "launcher-content", PATCHER::CReleaseComponent::OwnershipLauncher, content ) );
    return components;
}

/*-------------------------------------------------------------------------*/

void
TestDetection( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "Test: The built in direct integration owns nothing, plans a process, and a registry asks only the stores that sell the product" )
        try
        {
            CDirectStoreIntegration direct;
            CProductDefinition product = StoreProduct( CProductRig( "StoreDetectBase" ), "fakeone", "111" );
            CStoreInstallContext context;
            context.SetInstallRoot( "installs/mygame" );
            CStoreDetection detection;
            ASSERT_FALSE( direct.Detect( product, context, detection ) );
            ASSERT_TRUE( !detection.GetManaged() && "direct" == detection.GetStoreId() );
            CORE::CString::StringVector owned;
            owned.push_back( "stale" );
            direct.GetOwnedComponents( product, owned );
            ASSERT_TRUE( owned.empty() );
            CStoreLaunchPlan plan;
            ASSERT_TRUE( direct.GetLaunchPlan( product, context, detection, plan ) && plan.IsDirect() && !plan.IsStoreUri() && !plan.IsChildProcess() );
            CStoreInfo info;
            ASSERT_TRUE( direct.GetStoreInfo( info ) && info.GetAvailable() && "direct" == info.GetStoreId() );
            CStorePurchaseAction action;
            ASSERT_TRUE( direct.GetPurchaseAction( product, action ) && !action.GetPurchasable() );

            CScratchDir dir( "StoreDetect" );
            ASSERT_TRUE( dir.IsMounted() );
            CStoreIntegrationRegistry registry;
            registry.RegisterProvider( "direct", CStoreIntegrationPtr( new CDirectStoreIntegration() ) );
            CFakeStoreIntegration* one = new CFakeStoreIntegration( "fakeone", ".fakeone" );
            one->applicationId = "111";
            CFakeStoreIntegration* two = new CFakeStoreIntegration( "faketwo", ".faketwo" );
            two->owned = List( "extra" );
            ASSERT_TRUE( registry.RegisterProvider( "fakeone", CStoreIntegrationPtr( one ) ) && registry.RegisterProvider( "faketwo", CStoreIntegrationPtr( two ) ) );
            ASSERT_FALSE( registry.RegisterProvider( "fakeone", CStoreIntegrationPtr( new CFakeStoreIntegration( "fakeone", ".x" ) ) ) );     // a name is taken once
            ASSERT_FALSE( registry.RegisterProvider( "", CStoreIntegrationPtr( new CFakeStoreIntegration( "x", ".x" ) ) ) );
            ASSERT_FALSE( registry.RegisterProvider( "nothing", CStoreIntegrationPtr() ) );
            CORE::CString::StringVector names;
            registry.GetProviderNames( names );
            ASSERT_TRUE( 3 == names.size() && "direct" == names[ 0 ] && "fakeone" == names[ 1 ] && "faketwo" == names[ 2 ] );

            context.SetInstallRoot( dir.GetRoot() + "/game" );
            ASSERT_TRUE( dir.WriteFile( "game/readme.txt", "no marker" ) );
            CStoreIntegrationPtr owner;
            UInt32 claimants = 99;
            ASSERT_FALSE( registry.DetectOwner( product, context, detection, &owner, &claimants ) );
            ASSERT_TRUE( 0 == claimants && "direct" == detection.GetStoreId() && !detection.GetManaged() && !owner.IsNULL() && "direct" == owner->GetStoreId() );

            // the marker of the first store: it owns the install, with the application id of its provider, the components the provider names
            ASSERT_TRUE( dir.WriteFile( "game/.fakeone", "marker" ) );
            ASSERT_TRUE( registry.DetectOwner( product, context, detection, &owner, &claimants ) );
            ASSERT_TRUE( 1 == claimants && detection.GetManaged() && "fakeone" == detection.GetStoreId() && "fakeone" == owner->GetStoreId() && "111" == detection.GetApplicationId() );
            // the provider said no components: what the catalogue marks as owned by a store is the store's
            ASSERT_TRUE( 1 == detection.GetOwnedComponents().size() && "base" == detection.GetOwnedComponents()[ 0 ] );

            // the store of the marker does not sell the product: it is not asked
            CProductDefinition unlisted = MakeProduct( CProductRig( "StoreDetectB" ), "mygame", "My Game" );
            const UInt32 asked = one->detects;
            ASSERT_FALSE( registry.DetectOwner( unlisted, context, detection, &owner, &claimants ) );
            ASSERT_TRUE( asked == one->detects && 0 == claimants && "direct" == detection.GetStoreId() );

            // an ambiguous install: both claim it, the first owns it and the components of both are protected
            ASSERT_TRUE( dir.WriteFile( "game/.faketwo", "marker" ) );
            CProductDefinition both = StoreProduct( CProductRig( "StoreDetectC" ), "fakeone", "111" );
            CProductStoreEntry second;
            second.SetStoreId( "faketwo" );
            second.SetApplicationId( "222" );
            both.AddStore( second );
            ASSERT_TRUE( registry.DetectOwner( both, context, detection, &owner, &claimants ) );
            ASSERT_TRUE( 2 == claimants && "fakeone" == detection.GetStoreId() && "fakeone" == owner->GetStoreId() );
            ASSERT_TRUE( detection.GetDetail().HasSubstr( "claimed by more than one store", true ) >= 0 );
            const CORE::CString::StringVector& protectedComponents = detection.GetOwnedComponents();
            ASSERT_TRUE( 2 == protectedComponents.size() );
            ASSERT_TRUE( ( "base" == protectedComponents[ 0 ] && "extra" == protectedComponents[ 1 ] ) || ( "extra" == protectedComponents[ 0 ] && "base" == protectedComponents[ 1 ] ) );

            // the arguments and the environment of the program are seen through the context
            CStoreInstallContext started;
            started.SetInstallRoot( dir.GetRoot() + "/game" );
            CORE::CString::StringVector arguments;
            arguments.push_back( "-fakeone" );
            arguments.push_back( "-appname=Game" );
            started.SetArguments( arguments );
            CORE::CString::StringMap environment;
            environment[ "FAKE_STORE_faketwo" ] = "1";
            started.SetEnvironment( environment );
            ASSERT_TRUE( registry.DetectOwner( both, started, detection, GUCEF_NULL, &claimants ) );
            ASSERT_TRUE( detection.GetStartedByStore() );
            CORE::CString value;
            ASSERT_TRUE( started.FindArgumentValue( "-appname=", value ) && "Game" == value );
            ASSERT_FALSE( started.FindArgumentValue( "-nothing=", value ) );
            ASSERT_TRUE( started.GetEnvironmentValue( "FAKE_STORE_faketwo", value ) && "1" == value && !started.GetEnvironmentValue( "NOTHING", value ) );
            ASSERT_TRUE( started.HasArgument( "-fakeone" ) && !started.HasArgument( "-fake" ) );

            // a store that leaves with its plugin: the install is direct again
            ASSERT_TRUE( registry.UnregisterProvider( "fakeone" ) && registry.UnregisterProvider( "faketwo" ) );
            ASSERT_FALSE( registry.UnregisterProvider( "fakeone" ) );
            ASSERT_FALSE( registry.DetectOwner( both, context, detection, &owner, &claimants ) );
            ASSERT_TRUE( 1 == registry.GetProviderCount() && !registry.GetOrDirect( "fakeone" ).IsNULL() && "direct" == registry.GetOrDirect( "fakeone" )->GetStoreId() );
            registry.UnregisterAll();
            ASSERT_TRUE( registry.GetOrDirect( "direct" ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestBuilder( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The update target of a store-managed install is made in the content root with the components of the store left out, and never updates the launcher itself" )
        try
        {
            CProductRig rig( "Builder" );
            CProductDefinition product = StoreProduct( rig, "fakestore", "777" );
            CInstalledProduct record;
            record.SetProductId( "mygame" );
            record.SetInstallRoot( "installs/mygame" );
            record.SetChannel( "stable" );
            CORE::CString::StringVector sources;
            sources.push_back( "repos/a" );
            CUpdateTargetSettings defaults = CProductRig::MakeDefaults();
            defaults.dependsOn.push_back( "something" );
            defaults.scheduleCron = "0 3 * * *";
            defaults.policy = CUpdateTargetSettings::UPDATEPOLICY_AUTOMATIC;
            CUpdateTargetSettings target;
            CORE::CString error;

            // a direct install: the install root, nothing left out, no schedule, no dependency, the policy of the manager
            CStoreDetection direct;
            ASSERT_TRUE( CUpdateTargetBuilder::BUILD_OK == CUpdateTargetBuilder::Build( product, record, direct, sources, defaults, target, error ) );
            ASSERT_TRUE( "mygame" == target.id && "mygame" == target.product && "stable" == target.channel && "installs/mygame" == target.installRoot );
            ASSERT_TRUE( 1 == target.sources.size() && target.dependsOn.empty() && target.scheduleCron.IsNULLOrEmpty() && CUpdateTargetSettings::UPDATEPOLICY_MANUAL == target.policy );
            ASSERT_TRUE( !target.engine.excludeStoreOwnedComponents && target.engine.excludedComponents.empty() && !target.engine.protectStoreOwnedComponents );
            ASSERT_TRUE( "run.sh" == target.launch.executable );

            // the channel is the default one when the record has none
            record.SetChannel( "" );
            ASSERT_TRUE( CUpdateTargetBuilder::BUILD_OK == CUpdateTargetBuilder::Build( product, record, direct, sources, defaults, target, error ) && "stable" == target.channel );
            record.SetChannel( "stable" );

            // a store-managed install: the content root, the components of the store and of the detection left out
            CStoreDetection managed;
            managed.SetManaged( true );
            managed.SetStoreId( "fakestore" );
            managed.SetOwnedComponents( List( "engine-files" ) );
            ASSERT_TRUE( CUpdateTargetBuilder::BUILD_INVALID == CUpdateTargetBuilder::Build( product, record, managed, sources, defaults, target, error ) );
            ASSERT_TRUE( error.HasSubstr( "no content root", true ) >= 0 );
            record.SetStoreManaged( true );
            record.SetContentRoot( "installs/mygame" );
            ASSERT_TRUE( CUpdateTargetBuilder::BUILD_INVALID == CUpdateTargetBuilder::Build( product, record, managed, sources, defaults, target, error ) );
            ASSERT_TRUE( error.HasSubstr( "never writes there", true ) >= 0 );
            record.SetContentRoot( "content/mygame" );
            ASSERT_TRUE( CUpdateTargetBuilder::BUILD_OK == CUpdateTargetBuilder::Build( product, record, managed, sources, defaults, target, error ) );
            ASSERT_TRUE( "content/mygame" == target.installRoot );
            ASSERT_TRUE( target.engine.excludeStoreOwnedComponents && !target.engine.protectStoreOwnedComponents );
            ASSERT_TRUE( 2 == target.engine.excludedComponents.size() && target.engine.excludedComponents.find( "engine-files" ) != target.engine.excludedComponents.end() && target.engine.excludedComponents.find( "base" ) != target.engine.excludedComponents.end() );

            // the launcher itself is updated by the store there
            CUpdateTargetSettings selfUpdating = defaults;
            selfUpdating.selfUpdate = true;
            ASSERT_TRUE( CUpdateTargetBuilder::BUILD_SELF_UPDATE_REFUSED == CUpdateTargetBuilder::Build( product, record, managed, sources, selfUpdating, target, error ) );
            ASSERT_TRUE( error.HasSubstr( "the store updates it", true ) >= 0 );
            record.SetStoreManaged( false );
            record.SetContentRoot( "" );
            ASSERT_TRUE( CUpdateTargetBuilder::BUILD_SELF_UPDATE_REFUSED != CUpdateTargetBuilder::Build( product, record, direct, sources, selfUpdating, target, error ) );

            // what makes no valid target
            CORE::CString::StringVector none;
            ASSERT_TRUE( CUpdateTargetBuilder::BUILD_INVALID == CUpdateTargetBuilder::Build( product, record, direct, none, defaults, target, error ) );
            ASSERT_TRUE( error.HasSubstr( "no repository", true ) >= 0 );
            record.SetInstallRoot( "" );
            ASSERT_TRUE( CUpdateTargetBuilder::BUILD_INVALID == CUpdateTargetBuilder::Build( product, record, direct, sources, defaults, target, error ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestStoreManaged( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: An install that a store now owns is patched in the content root only: what the store owns is never written, on disk" )
        try
        {
            CProductRig rig( "Managed" );
            CORE::CString reason;
            PRODMAN::TProductDefinitionVector products;
            products.push_back( StoreProduct( rig, "fakestore", "777" ) );
            const CProductCatalogue catalogue = MakeCatalogue( products );

            // 1: the player installed it with the launcher, no store owns it yet: everything is installed, the store's components too
            ASSERT_TRUE( rig.source.PublishComponents( "mygame", "stable", 1, Release( 1 ) ) );
            ASSERT_TRUE( rig.Start( catalogue, reason ) );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );
            CORE::CString text;
            ASSERT_TRUE( rig.installs.ReadFile( "mygame/store/game.bin", text ) && "the game binary of release 1" == text );
            ASSERT_TRUE( rig.installs.FileExists( "mygame/art/pack.json" ) && rig.installs.FileExists( "mygame/.fakestore" ) );
            CInstalledProduct record;
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) && !record.GetStoreManaged() && "direct" == record.GetStoreId() && record.GetContentRoot().IsNULLOrEmpty() );
            ASSERT_FALSE( rig.content.FileExists( "mygame/art/pack.json" ) );

            // 2: a store takes over the directory (its marker is there): from the next start the install is the store's
            CFakeStoreIntegration* fake = new CFakeStoreIntegration( "fakestore", ".fakestore" );
            fake->applicationId = "777";
            ASSERT_TRUE( rig.stores.RegisterProvider( "fakestore", CStoreIntegrationPtr( fake ) ) );
            rig.Restart();
            ASSERT_TRUE( rig.Start( catalogue, reason ) );
            CStateIs ready( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( rig.PumpUntil( ready ) );
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) );
            ASSERT_TRUE( record.GetStoreManaged() && "fakestore" == record.GetStoreId() && "777" == record.GetStoreApplicationId() );
            ASSERT_TRUE( rig.content.GetRoot() + "/mygame" == record.GetContentRoot() && rig.installs.GetRoot() + "/mygame" == record.GetInstallRoot() && rig.content.GetRoot() + "/mygame" == record.GetEffectiveRoot() );
            TStatus status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( status.IsStoreManaged() && "fakestore" == status.GetStoreId() );
            CUpdateTarget* target = rig.coordinator->FindTarget( "mygame" );
            ASSERT_TRUE( GUCEF_NULL != target && rig.content.GetRoot() + "/mygame" == target->GetSettings().installRoot );
            ASSERT_TRUE( target->GetSettings().engine.excludeStoreOwnedComponents );

            // 3: a new release changes what the store owns and what the launcher owns
            GUCEF::map< CORE::CString, CORE::CString > storeBefore;
            ASSERT_TRUE( Snapshot( rig.installs.GetRoot() + "/mygame", storeBefore ) );
            ASSERT_TRUE( storeBefore.size() >= 4 );
            ASSERT_TRUE( rig.source.PublishComponents( "mygame", "stable", 2, Release( 2 ) ) );
            rig.manager->SetCheckIntervalMs( 100 );
            CStateIs available( rig, "mygame", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
            ASSERT_TRUE( rig.PumpUntil( available ) );
            ASSERT_TRUE( rig.manager->UpdateProduct( "mygame", reason ) );
            CInstalledSequenceIs seq2( rig, "mygame", 2 );
            ASSERT_TRUE( rig.PumpUntil( seq2 ) );

            // the store's directory is exactly as it was: not a byte written, nothing added, nothing deleted, not even a state directory of the engine
            GUCEF::map< CORE::CString, CORE::CString > storeAfter;
            ASSERT_TRUE( Snapshot( rig.installs.GetRoot() + "/mygame", storeAfter ) );
            ASSERT_TRUE( storeBefore == storeAfter );
            ASSERT_TRUE( rig.installs.ReadFile( "mygame/store/game.bin", text ) && "the game binary of release 1" == text );
            ASSERT_TRUE( rig.installs.ReadFile( "mygame/run.sh", text ) && text.HasSubstr( "version 1", true ) >= 0 );

            // the content root has what the launcher owns, of the new release, and nothing of the store's
            ASSERT_TRUE( rig.content.ReadFile( "mygame/art/pack.json", text ) && "the art pack of release 2" == text );
            ASSERT_TRUE( rig.content.ReadFile( "mygame/launcher/news.txt", text ) && "the news of release 2" == text );
            ASSERT_FALSE( rig.content.FileExists( "mygame/store/game.bin" ) || rig.content.FileExists( "mygame/run.sh" ) || rig.content.FileExists( "mygame/.fakestore" ) );
            ASSERT_TRUE( rig.content.FileExists( "mygame/.patch/state.json" ) );
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) && 2 == record.GetInstalledSequence() && record.GetStoreManaged() );

            // a repair does not touch the store either
            CStateIs readyAgain( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( rig.manager->Repair( "mygame", reason ) );
            rig.PumpFor( 300 );
            ASSERT_TRUE( rig.PumpUntil( readyAgain ) );
            ASSERT_TRUE( Snapshot( rig.installs.GetRoot() + "/mygame", storeAfter ) && storeBefore == storeAfter );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: What the provider says the store owns is left out although the catalogue lists no owner, and a store install of the store is adopted with its content root" )
        try
        {
            CProductRig rig( "Adopt" );
            CORE::CString reason;
            // the catalogue marks nothing as owned by a store: only the provider says what the store owns
            CProductDefinition product = MakeProduct( rig, "mygame", "My Game" );
            CProductStoreEntry entry;
            entry.SetStoreId( "fakestore" );
            entry.SetApplicationId( "5" );
            product.AddStore( entry );
            PRODMAN::TProductDefinitionVector products;
            products.push_back( product );
            CFakeStoreIntegration* fake = new CFakeStoreIntegration( "fakestore", ".fakestore" );
            fake->owned = List( "base" );
            ASSERT_TRUE( rig.stores.RegisterProvider( "fakestore", CStoreIntegrationPtr( fake ) ) );

            // the store made the install
            ASSERT_TRUE( rig.installs.WriteFile( "storegame/.fakestore", "marker" ) );
            ASSERT_TRUE( rig.installs.WriteFile( "storegame/store/game.bin", "the stores bytes" ) );
            ASSERT_TRUE( rig.source.PublishComponents( "mygame", "stable", 1, Release( 1 ) ) );
            ASSERT_TRUE( rig.Start( MakeCatalogue( products ), reason ) );
            GUCEF::map< CORE::CString, CORE::CString > before;
            ASSERT_TRUE( Snapshot( rig.installs.GetRoot() + "/storegame", before ) );

            ASSERT_FALSE( rig.manager->RegisterExistingInstall( "nothing", rig.installs.GetRoot() + "/storegame", "", reason ) );
            ASSERT_TRUE( rig.manager->RegisterExistingInstall( "mygame", rig.installs.GetRoot() + "/storegame", rig.installs.DiskPath( "storegame" ), reason ) );
            CInstalledProduct record;
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) );
            ASSERT_TRUE( record.GetStoreManaged() && "fakestore" == record.GetStoreId() && "5" == record.GetStoreApplicationId() && rig.installs.DiskPath( "storegame" ) == record.GetNativePath() );
            ASSERT_TRUE( rig.content.GetRoot() + "/mygame" == record.GetContentRoot() );

            // a product the store installed counts as installed: it can be played, it waits for the content release
            CStateIs available( rig, "mygame", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
            ASSERT_TRUE( rig.PumpUntil( available ) );
            ASSERT_TRUE( rig.manager->UpdateProduct( "mygame", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );
            GUCEF::map< CORE::CString, CORE::CString > after;
            ASSERT_TRUE( Snapshot( rig.installs.GetRoot() + "/storegame", after ) );
            ASSERT_TRUE( before == after );
            ASSERT_TRUE( rig.content.FileExists( "mygame/art/pack.json" ) && rig.content.FileExists( "mygame/launcher/news.txt" ) );
            ASSERT_FALSE( rig.content.FileExists( "mygame/store/game.bin" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The launcher does not update itself on an install that a store owns, and does on a direct install" )
        try
        {
            CORE::CString reason;
            // a store-managed install of the product that is the launcher itself: no target, the store updates it
            {
                CProductRig rig( "SelfStore" );
                CProductDefinition product = StoreProduct( rig, "fakestore", "9" );
                PRODMAN::TProductDefinitionVector products;
                products.push_back( product );
                CUpdateTargetSettings defaults = CProductRig::MakeDefaults();
                defaults.selfUpdate = true;
                rig.manager->SetTargetDefaults( defaults );
                rig.stores.RegisterProvider( "fakestore", CStoreIntegrationPtr( new CFakeStoreIntegration( "fakestore", ".fakestore" ) ) );
                ASSERT_TRUE( rig.installs.WriteFile( "storegame/.fakestore", "marker" ) );
                ASSERT_TRUE( rig.Start( MakeCatalogue( products ), reason ) );
                ASSERT_TRUE( rig.manager->RegisterExistingInstall( "mygame", rig.installs.GetRoot() + "/storegame", "", reason ) );
                ASSERT_TRUE( GUCEF_NULL == rig.coordinator->FindTarget( "mygame" ) );
                rig.PumpFor( 100 );
                ASSERT_TRUE( TStatus::PRODUCTSTATE_READY == rig.StatusOf( "mygame" ).GetState() );
                ASSERT_FALSE( rig.manager->UpdateProduct( "mygame", reason ) );
                ASSERT_FALSE( rig.content.FileExists( "mygame/.patch/state.json" ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The product ran (a process was seen) and is gone: it is ready again, so it can be started again */
bool
FinishRun( CProductRig& rig )
{
    rig.running.SetRunning( "mygame", true );
    rig.PumpFor( 60 );
    rig.running.SetRunning( "mygame", false );
    CStateIs ready( rig, "mygame", TStatus::PRODUCTSTATE_READY );
    if ( rig.PumpUntil( ready ) )
        return true;
    const TStatus status = rig.StatusOf( "mygame" );
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FinishRun: the product is " << TStatus::StateToString( status.GetState() ) << ", phase \"" << status.GetPhaseText() << "\", error \"" << status.GetLastError() << "\"" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
WaitForFile( CProductRig& rig, CScratchDir& dir, const CORE::CString& path, CORE::CString& content )
{
    const UInt64 end = MonotonicMs() + 20000;
    while ( MonotonicMs() < end )
    {
        rig.Pump();
        if ( dir.ReadFile( path, content ) && !content.IsNULLOrEmpty() )
            return true;
        MT::ThreadDelay( 1 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
TestLaunchPlans( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    GUCEF_TESTFW_TESTCASE( "Test: The launch plan of the store decides how the product starts: a process, a store address for the caller, a child that gets the arguments of the store" )
        try
        {
            CProductRig rig( "Plans" );
            CScratchDir out( "PlansOut" );
            ASSERT_TRUE( out.IsMounted() );
            CORE::CString reason;
            PRODMAN::TProductDefinitionVector products;
            products.push_back( StoreProduct( rig, "fakestore", "7" ) );
            const CProductCatalogue catalogue = MakeCatalogue( products );
            // the game writes what it was started with where the test can read it
            const CORE::CString script = "#!/bin/sh\necho \"args:$@ env:$FAKE_ENV\" > \"" + out.DiskPath( "started.txt" ) + "\"\n";
            ASSERT_TRUE( rig.source.PublishComponents( "mygame", "stable", 1, Release( 1, script ) ) );

            // a direct install first, then the store takes it over
            ASSERT_TRUE( rig.Start( catalogue, reason ) );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );
            CFakeStoreIntegration* fake = new CFakeStoreIntegration( "fakestore", ".fakestore" );
            ASSERT_TRUE( rig.stores.RegisterProvider( "fakestore", CStoreIntegrationPtr( fake ) ) );
            rig.Restart();
            ASSERT_TRUE( rig.Start( catalogue, reason ) );
            CStateIs ready( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( rig.PumpUntil( ready ) );
            // the content root of the launcher is empty: the check at the start finds it and the player takes it
            rig.PumpFor( 300 );
            if ( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE == rig.StatusOf( "mygame" ).GetState() )
            {
                ASSERT_TRUE( rig.manager->UpdateProduct( "mygame", reason ) );
                ASSERT_TRUE( rig.PumpUntil( ready ) );
            }
            CInstalledProduct record;
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) && record.GetStoreManaged() );

            // a process of the launcher, from the install of the store
            CStoreLaunchPlan plan;
            ASSERT_TRUE( rig.manager->Play( "mygame", plan, reason ) );
            ASSERT_TRUE( plan.IsDirect() );
            CORE::CString started;
            ASSERT_TRUE( WaitForFile( rig, out, "started.txt", started ) );
            ASSERT_TRUE( started.HasSubstr( "args: env:", true ) >= 0 );
            ASSERT_TRUE( FinishRun( rig ) );
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( out.GetRoot() + "/started.txt", true ) );

            // a child process of the program the store started, with what the store passed
            fake->launchKind = CStoreLaunchPlan::KindChildProcess;
            fake->launchArguments = List( "--store-arg=abc", "second" );
            fake->launchEnvironment[ "FAKE_ENV" ] = "from-store";
            ASSERT_TRUE( rig.manager->Play( "mygame", plan, reason ) );
            ASSERT_TRUE( plan.IsChildProcess() );
            ASSERT_TRUE( WaitForFile( rig, out, "started.txt", started ) );
            ASSERT_TRUE( started.HasSubstr( "--store-arg=abc second", true ) >= 0 && started.HasSubstr( "env:from-store", true ) >= 0 );
            ASSERT_TRUE( FinishRun( rig ) );
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( out.GetRoot() + "/started.txt", true ) );

            // through the store: nothing is started here, the plan goes to the caller
            fake->launchKind = CStoreLaunchPlan::KindStoreUri;
            fake->launchUri = "fakestore://run/7";
            ASSERT_TRUE( rig.manager->Play( "mygame", plan, reason ) );
            ASSERT_TRUE( plan.IsStoreUri() && "fakestore://run/7" == plan.GetUri() );
            rig.PumpFor( 300 );
            ASSERT_FALSE( out.FileExists( "started.txt" ) );
            ASSERT_TRUE( TStatus::PRODUCTSTATE_READY == rig.StatusOf( "mygame" ).GetState() );

            // a plan that is not one
            fake->launchKind = "teleport";
            ASSERT_FALSE( rig.manager->Play( "mygame", plan, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "not valid", true ) >= 0 );
            fake->launchKind = CStoreLaunchPlan::KindStoreUri;
            fake->launchUri = "";
            ASSERT_FALSE( rig.manager->Play( "mygame", plan, reason ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    #endif
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformStoreIntegrationTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Store Integration TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "StoreIntegration" );

    if ( !PrepareProductCodecs() )
        return;
    TestDetection();
    TestBuilder();
    TestStoreManaged();
    TestLaunchPlans();
}

/*-------------------------------------------------------------------------*/
