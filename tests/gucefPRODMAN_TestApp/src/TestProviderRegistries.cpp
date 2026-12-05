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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTINFOLISTPROVIDERREGISTRY_H
#include "gucefPRODMAN_CProductInfoListProviderRegistry.h"
#define GUCEF_PRODMAN_CPRODUCTINFOLISTPROVIDERREGISTRY_H
#endif /* GUCEF_PRODMAN_CPRODUCTINFOLISTPROVIDERREGISTRY_H ? */

#ifndef GUCEF_PRODMAN_CPRODMANGLOBAL_H
#include "gucefPRODMAN_CProdManGlobal.h"
#define GUCEF_PRODMAN_CPRODMANGLOBAL_H
#endif /* GUCEF_PRODMAN_CPRODMANGLOBAL_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#include "TestProductRig.h"
#define GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H ? */

#include "TestProviderRegistries.h"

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

/** A repository selector that answers as it is told */
class CFakeSelector : public CIRepositorySelector
{
    public:

    CORE::CString::StringVector answer;
    bool hasOpinion;
    UInt32 asked;
    CORE::CString lastChannel;

    CFakeSelector( void ) : CIRepositorySelector(), answer(), hasOpinion( true ), asked( 0 ), lastChannel() {}

    virtual const CORE::CString& GetSelectorId( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString selectorId = "fakeselector";
        return selectorId;
    }

    virtual bool SelectSources( const CProductDefinition& product, const CORE::CString& channel, CORE::CString::StringVector& sources ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++asked;
        lastChannel = channel;
        sources = answer;
        return hasOpinion;
    }
};

/*-------------------------------------------------------------------------*/

/** A telemetry sink that keeps what it is given */
class CCollectingSink : public CIUpdateTelemetrySink
{
    public:

    GUCEF::vector< CUpdateOutcomeReport > reports;

    virtual const CORE::CString& GetSinkId( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString sinkId = "collecting";
        return sinkId;
    }

    virtual void ReportOutcome( const CUpdateOutcomeReport& report ) GUCEF_VIRTUAL_OVERRIDE
    {
        reports.push_back( report );
    }

    bool Has( const char* jobKind, bool success ) const
    {
        for ( size_t i=0; i<reports.size(); ++i )
            if ( reports[ i ].GetJobKind() == jobKind && reports[ i ].GetSuccess() == success )
                return true;
        return false;
    }
};

/*-------------------------------------------------------------------------*/

/** A catalogue provider of a cloud service: it hands over what it was given */
class CFakeCatalogueProvider : public CIProductCatalogueProvider
{
    public:

    CProductCatalogue catalogue;
    CProductDocumentLoader::TLoadStatus status;
    CORE::CString lastLocation;
    UInt32 asked;

    CFakeCatalogueProvider( void ) : CIProductCatalogueProvider(), catalogue(), status( CProductDocumentLoader::LOAD_OK ), lastLocation(), asked( 0 ) {}

    virtual const CORE::CString& GetProviderId( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString providerId = "cloud";
        return providerId;
    }

    virtual CProductDocumentLoader::TLoadStatus RetrieveCatalogue( const CORE::CString& location, const PATCHER::CTrustedKeySet& keys, UInt64 atUtc, CProductCatalogue& result, CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++asked;
        lastLocation = location;
        if ( CProductDocumentLoader::LOAD_OK != status )
            detail = "the fake service refuses";
        else
            result = catalogue;
        return status;
    }
};

/*-------------------------------------------------------------------------*/

/** A content feed of a cloud service */
class CFakeFeed : public CIContentFeed
{
    public:

    UInt32 updates;
    UInt32 refreshes;

    explicit CFakeFeed( CORE::PulseGeneratorPtr pulse ) : CIContentFeed( pulse ), updates( 0 ), refreshes( 0 ) {}

    virtual const CORE::CString& GetFeedId( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString feedId = "cloudfeed";
        return feedId;
    }
    virtual TContentSource GetContentSource( void ) const GUCEF_VIRTUAL_OVERRIDE { return CONTENTSOURCE_REMOTE; }
    virtual UInt64 GetRevision( void ) const GUCEF_VIRTUAL_OVERRIDE { return 1; }
    virtual void GetProducts( CContentProductArt::TVector& products ) const GUCEF_VIRTUAL_OVERRIDE { products.clear(); }
    virtual bool GetProductArt( const CORE::CString& productId, CContentProductArt& art ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool GetHeroImage( const CORE::CString& productId, UInt32 w, UInt32 h, CContentHeroImage& hero ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual void GetNews( const CContentSelectionRequest& request, CResolvedNewsItem::TVector& items ) const GUCEF_VIRTUAL_OVERRIDE { items.clear(); }
    virtual void RequestRefresh( void ) GUCEF_VIRTUAL_OVERRIDE { ++refreshes; }
    virtual void Update( UInt64 nowMonotonicMs, UInt64 nowUtcMs ) GUCEF_VIRTUAL_OVERRIDE { ++updates; }
};

/*-------------------------------------------------------------------------*/

/** Counts the refreshes of the catalogue that failed and keeps the reason of the latest */
class CManagerFailureCounter : public CORE::CObservingNotifier
{
    public:

    UInt32 failures;
    CORE::CString lastReason;

    explicit CManagerFailureCounter( CProductManager& manager ) : CORE::CObservingNotifier(), failures( 0 ), lastReason()
    {
        typedef CORE::CTEventHandlerFunctor< CManagerFailureCounter > TCallback;
        TCallback onFailed( this, &CManagerFailureCounter::OnFailed );
        SubscribeTo( &manager, CProductManager::CatalogueRefreshFailedEvent, onFailed );
    }

    virtual ~CManagerFailureCounter()
    {
        UnsubscribeAllFromObserver();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "ManagerFailureCounter";
        return name;
    }

    void OnFailed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        ++failures;
        const CORE::TCloneableString* reason = static_cast< const CORE::TCloneableString* >( eventData );
        if ( GUCEF_NULL != reason )
            lastReason = reason->GetData();
    }
};

/*-------------------------------------------------------------------------*/

/** What a plugin does when it loads and when it unloads: registers its providers in the registries of the module global */
class CFakePlugin
{
    public:

    CFakePlugin( void ) : m_loaded( false ) {}

    bool Load( CORE::PulseGeneratorPtr pulse )
    {
        CProdManGlobal* global = CProdManGlobal::Instance();
        bool ok = global->GetStoreIntegrationRegistry().RegisterProvider( "pluginstore", CStoreIntegrationPtr( new CFakeStoreIntegration( "pluginstore", ".pluginstore" ) ) );
        ok = global->GetEntitlementProviderRegistry().RegisterProvider( "fakerights", CEntitlementProviderPtr( new CFakeEntitlementProvider() ) ) && ok;
        ok = global->GetContentFeedRegistry().RegisterProvider( "cloudfeed", CContentFeedPtr( new CFakeFeed( pulse ) ) ) && ok;
        ok = global->GetRepositorySelectorRegistry().RegisterProvider( "fakeselector", CRepositorySelectorPtr( new CFakeSelector() ) ) && ok;
        ok = global->GetUpdateTelemetrySinkRegistry().RegisterProvider( "collecting", CUpdateTelemetrySinkPtr( new CCollectingSink() ) ) && ok;
        ok = global->GetProductCatalogueProviderRegistry().RegisterProvider( "cloud", CProductCatalogueProviderPtr( new CFakeCatalogueProvider() ) ) && ok;
        m_loaded = ok;
        return ok;
    }

    void Unload( void )
    {
        CProdManGlobal* global = CProdManGlobal::Instance();
        global->GetStoreIntegrationRegistry().UnregisterProvider( "pluginstore" );
        global->GetEntitlementProviderRegistry().UnregisterProvider( "fakerights" );
        global->GetContentFeedRegistry().UnregisterProvider( "cloudfeed" );
        global->GetRepositorySelectorRegistry().UnregisterProvider( "fakeselector" );
        global->GetUpdateTelemetrySinkRegistry().UnregisterProvider( "collecting" );
        global->GetProductCatalogueProviderRegistry().UnregisterProvider( "cloud" );
        m_loaded = false;
    }

    private:

    bool m_loaded;
};

/*-------------------------------------------------------------------------*/

CProductCatalogue
OneProduct( const CProductRig& rig, UInt64 sequence = 1 )
{
    PRODMAN::TProductDefinitionVector products;
    products.push_back( MakeProduct( rig, "mygame", "My Game" ) );
    return MakeCatalogue( products, sequence );
}

/*-------------------------------------------------------------------------*/

void
TestRegistryBehaviour( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: A registry keeps providers by name in the order they came, refuses a name twice, has one in use and falls back to its default" )
        try
        {
            CRepositorySelectorRegistry registry( "base" );
            ASSERT_TRUE( 0 == registry.GetProviderCount() );
            ASSERT_TRUE( registry.GetActiveProvider().IsNULL() );       // not even the default is there
            ASSERT_TRUE( "base" == registry.GetActiveProviderId() );

            CFakeSelector* base = new CFakeSelector();
            CFakeSelector* plugin = new CFakeSelector();
            ASSERT_TRUE( registry.RegisterProvider( "base", CRepositorySelectorPtr( base ) ) );
            ASSERT_TRUE( registry.RegisterProvider( "plugin", CRepositorySelectorPtr( plugin ) ) );
            ASSERT_FALSE( registry.RegisterProvider( "plugin", CRepositorySelectorPtr( new CFakeSelector() ) ) );
            ASSERT_FALSE( registry.RegisterProvider( "", CRepositorySelectorPtr( new CFakeSelector() ) ) );
            ASSERT_FALSE( registry.RegisterProvider( "none", CRepositorySelectorPtr() ) );
            ASSERT_TRUE( registry.IsRegistered( "plugin" ) && !registry.IsRegistered( "other" ) && 2 == registry.GetProviderCount() );
            CORE::CString::StringVector names;
            registry.GetProviderNames( names );
            ASSERT_TRUE( 2 == names.size() && "base" == names[ 0 ] && "plugin" == names[ 1 ] );

            CRepositorySelectorPtr found;
            ASSERT_TRUE( registry.TryGetProvider( "plugin", found ) && found.GetPointer() == plugin );
            ASSERT_FALSE( registry.TryGetProvider( "other", found ) );
            ASSERT_TRUE( registry.GetActiveProvider().GetPointer() == base );

            ASSERT_TRUE( 0 == registry.GetSelectionCount() );
            ASSERT_TRUE( registry.SetActiveProvider( "plugin" ) && registry.GetActiveProvider().GetPointer() == plugin && 1 == registry.GetSelectionCount() );
            ASSERT_TRUE( registry.SetActiveProvider( "plugin" ) && 1 == registry.GetSelectionCount() );     // the same again is no change
            ASSERT_FALSE( registry.SetActiveProvider( "other" ) );
            ASSERT_TRUE( "plugin" == registry.GetActiveProviderId() );

            // a provider that a caller still holds stays alive when it is unregistered
            CRepositorySelectorPtr held = registry.GetActiveProvider();
            ASSERT_TRUE( registry.UnregisterProvider( "plugin" ) && !registry.UnregisterProvider( "plugin" ) );
            ASSERT_TRUE( held.GetPointer() == plugin );
            ASSERT_TRUE( "base" == registry.GetActiveProviderId() && registry.GetActiveProvider().GetPointer() == base );
            ASSERT_TRUE( 1 == registry.GetProviderCount() );
            registry.UnregisterAll();
            ASSERT_TRUE( 0 == registry.GetProviderCount() && registry.GetActiveProvider().IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestGlobalAndPlugin( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The module global holds the built in providers, a plugin registers and unregisters its own, and the application runs with none loaded" )
        try
        {
            CProdManGlobal* global = CProdManGlobal::Instance();
            ASSERT_TRUE( GUCEF_NULL != global );
            ASSERT_TRUE( global->GetStoreIntegrationRegistry().IsRegistered( "direct" ) );
            ASSERT_TRUE( global->GetEntitlementProviderRegistry().IsRegistered( "null" ) && "null" == global->GetEntitlementProviderRegistry().GetActiveProviderId() );
            ASSERT_TRUE( global->GetContentFeedRegistry().IsRegistered( "pack" ) && "pack" == global->GetContentFeedRegistry().GetActiveFeedId() );
            ASSERT_TRUE( global->GetRepositorySelectorRegistry().IsRegistered( "static" ) && "static" == global->GetRepositorySelectorRegistry().GetActiveProviderId() );
            ASSERT_TRUE( global->GetUpdateTelemetrySinkRegistry().IsRegistered( "null" ) && "null" == global->GetUpdateTelemetrySinkRegistry().GetActiveProviderId() );
            ASSERT_TRUE( global->GetNewsTargetingProviderRegistry().IsRegistered( "null" ) );
            ASSERT_TRUE( global->GetProductCatalogueProviderRegistry().IsRegistered( "signed" ) && "signed" == global->GetProductCatalogueProviderRegistry().GetActiveProviderId() );
            CProductInfoListProviderPtr legacy;
            ASSERT_TRUE( global->GetProductInfoListProviderRegistry().TryGetProvider( "CodecBased", legacy ) );
            CORE::CString::StringVector storeNames;
            global->GetStoreIntegrationRegistry().GetProviderNames( storeNames );
            ASSERT_TRUE( 1 == storeNames.size() );        // no store: the layer names none

            // the plugin loads
            CORE::PulseGeneratorPtr pulse = CORE::CPulseGenerator::CreateSharedObj();
            CFakePlugin plugin;
            ASSERT_TRUE( plugin.Load( pulse ) );
            ASSERT_TRUE( global->GetStoreIntegrationRegistry().IsRegistered( "pluginstore" ) && global->GetEntitlementProviderRegistry().IsRegistered( "fakerights" ) );
            ASSERT_TRUE( global->GetContentFeedRegistry().SetActiveFeed( "cloudfeed" ) && "cloudfeed" == global->GetContentFeedRegistry().GetActiveFeedId() );
            ASSERT_TRUE( global->GetEntitlementProviderRegistry().SetActiveProvider( "fakerights" ) );
            ASSERT_TRUE( global->GetUpdateTelemetrySinkRegistry().SetActiveProvider( "collecting" ) && global->GetRepositorySelectorRegistry().SetActiveProvider( "fakeselector" ) );
            ASSERT_TRUE( global->GetProductCatalogueProviderRegistry().SetActiveProvider( "cloud" ) );
            ASSERT_FALSE( plugin.Load( pulse ) );          // loaded twice: refused, not a crash
            ASSERT_TRUE( global->GetStoreIntegrationRegistry().IsRegistered( "pluginstore" ) );

            // the plugin unloads while its providers are in use: the built in ones take over again
            plugin.Unload();
            ASSERT_TRUE( !global->GetStoreIntegrationRegistry().IsRegistered( "pluginstore" ) );
            ASSERT_TRUE( "pack" == global->GetContentFeedRegistry().GetActiveFeedId() && "null" == global->GetEntitlementProviderRegistry().GetActiveProviderId() );
            ASSERT_TRUE( "null" == global->GetUpdateTelemetrySinkRegistry().GetActiveProviderId() && "static" == global->GetRepositorySelectorRegistry().GetActiveProviderId() );
            ASSERT_TRUE( "signed" == global->GetProductCatalogueProviderRegistry().GetActiveProviderId() );
            ASSERT_FALSE( global->GetContentFeedRegistry().GetActiveFeed().IsNULL() );

            // the manager of the global is there and has what it needs to ask
            CProductManager& manager = global->GetProductManager();
            ASSERT_FALSE( manager.IsInitialized() );
            CORE::CString reason;
            ASSERT_FALSE( manager.Initialize( reason ) );
            ASSERT_TRUE( reason.HasSubstr( "registry of installed products", true ) >= 0 );
            ASSERT_FALSE( manager.GetContentFeed().IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestSelectorAndTelemetry( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The repository selector of the player decides the sources, and the catalogue's own list is the fallback" )
        try
        {
            CProductRig rig( "Selector" );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            CFakeSelector* selector = new CFakeSelector();
            ASSERT_TRUE( rig.selectors.RegisterProvider( "fakeselector", CRepositorySelectorPtr( selector ) ) );
            ASSERT_TRUE( rig.selectors.SetActiveProvider( "fakeselector" ) );

            // the catalogue's repository is not there; the selector knows the real one
            PRODMAN::TProductDefinitionVector products;
            CProductDefinition product = MakeProduct( rig, "mygame", "My Game" );
            product.SetRepositories( CProductDefinition::TRepositoryRefVector() );
            CProductRepositoryRef lost;
            lost.SetId( "lost" );
            lost.SetSource( "repos/nowhere/mygame" );
            product.AddRepository( lost );
            products.push_back( product );
            CORE::CString reason;
            ASSERT_TRUE( rig.Start( MakeCatalogue( products ), reason ) );
            selector->answer.push_back( rig.source.GetPrefix() );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            ASSERT_TRUE( selector->asked >= 1 && "stable" == selector->lastChannel );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );
            CUpdateTarget* target = rig.coordinator->FindTarget( "mygame" );
            ASSERT_TRUE( GUCEF_NULL != target && 1 == target->GetSettings().sources.size() && rig.source.GetPrefix() == target->GetSettings().sources[ 0 ] );

            // a selector with no opinion: the catalogue's list is used
            CProductRig other( "SelectorNoOpinion" );
            ASSERT_TRUE( other.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            CFakeSelector* silent = new CFakeSelector();
            silent->hasOpinion = false;
            ASSERT_TRUE( other.selectors.RegisterProvider( "fakeselector", CRepositorySelectorPtr( silent ) ) && other.selectors.SetActiveProvider( "fakeselector" ) );
            ASSERT_TRUE( other.Start( OneProduct( other ), reason ) );
            ASSERT_TRUE( other.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs otherSeq( other, "mygame", 1 );
            ASSERT_TRUE( other.PumpUntil( otherSeq ) );

            // the static selector: sources the application set win over the catalogue
            CProductRig stat( "SelectorStatic" );
            ASSERT_TRUE( stat.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            CStaticRepositorySelector* staticSelector = new CStaticRepositorySelector();
            CORE::CString::StringVector sources;
            sources.push_back( stat.source.GetPrefix() );
            staticSelector->SetSources( "mygame", sources );
            ASSERT_TRUE( stat.selectors.UnregisterProvider( "static" ) && stat.selectors.RegisterProvider( "static", CRepositorySelectorPtr( staticSelector ) ) );
            ASSERT_TRUE( stat.Start( MakeCatalogue( products ), reason ) );        // the catalogue points nowhere
            ASSERT_TRUE( stat.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs statSeq( stat, "mygame", 1 );
            ASSERT_TRUE( stat.PumpUntil( statSeq ) );
            staticSelector->SetSources( "mygame", CORE::CString::StringVector() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The telemetry sink in use gets every job end, with nothing of the player in it, and the null sink gets nothing anywhere" )
        try
        {
            CProductRig rig( "Telemetry" );
            CCollectingSink* sink = new CCollectingSink();
            ASSERT_TRUE( rig.telemetry.RegisterProvider( "collecting", CUpdateTelemetrySinkPtr( sink ) ) );
            ASSERT_TRUE( rig.telemetry.SetActiveProvider( "collecting" ) );
            CORE::CString reason;
            ASSERT_TRUE( rig.Start( OneProduct( rig ), reason ) );

            // a source that is not there: a failed prepare is reported
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CRetryCountAtLeast failed( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( failed ) );
            ASSERT_TRUE( sink->Has( "prepare", false ) );
            ASSERT_TRUE( !sink->reports.empty() && !sink->reports[ 0 ].GetError().IsNULLOrEmpty() && "mygame" == sink->reports[ 0 ].GetProductId() && "stable" == sink->reports[ 0 ].GetChannel() );

            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );
            rig.PumpFor( 50 );
            ASSERT_TRUE( sink->Has( "prepare", true ) && sink->Has( "apply", true ) );
            bool sawApply = false;
            for ( size_t i=0; i<sink->reports.size(); ++i )
            {
                if ( sink->reports[ i ].GetJobKind() == "apply" && sink->reports[ i ].GetSuccess() )
                {
                    sawApply = true;
                    ASSERT_TRUE( 1 == sink->reports[ i ].GetFromSequence() && 1 == sink->reports[ i ].GetToSequence() && "mygame" == sink->reports[ i ].GetProductId() );
                }
            }
            ASSERT_TRUE( sawApply );
            const size_t count = sink->reports.size();
            rig.PumpFor( 100 );
            ASSERT_TRUE( count == sink->reports.size() );      // nothing is reported twice

            // with the null sink in use nothing is collected
            ASSERT_TRUE( rig.telemetry.SetActiveProvider( "null" ) );
            rig.manager->SetCheckIntervalMs( 50 );
            rig.PumpFor( 400 );
            ASSERT_TRUE( count == sink->reports.size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestCatalogueProviderAndFeed( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: A catalogue provider of a plugin feeds the manager, which still refuses a catalogue that is older than one accepted, and the active feed is pumped" )
        try
        {
            CProductRig rig( "Cloud" );
            CFakeCatalogueProvider* cloud = new CFakeCatalogueProvider();
            ASSERT_TRUE( rig.catalogueProviders.RegisterProvider( "cloud", CProductCatalogueProviderPtr( cloud ) ) );
            CFakeFeed* feed = new CFakeFeed( rig.pulse );
            ASSERT_TRUE( rig.feeds.RegisterProvider( "cloudfeed", CContentFeedPtr( feed ) ) );
            ASSERT_TRUE( rig.feeds.SetActiveFeed( "cloudfeed" ) );
            ASSERT_TRUE( rig.manager->GetContentFeed().GetPointer() == feed );

            CORE::CString reason;
            ASSERT_TRUE( rig.manager->Initialize( reason ) );
            rig.manager->SetCatalogueSource( "cloud", "https://service.example/catalogue" );
            cloud->catalogue = OneProduct( rig, 4 );
            ASSERT_TRUE( rig.manager->RefreshCatalogueAsync( NowUtcMs(), &reason ) );
            const UInt64 end = MonotonicMs() + 20000;
            while ( !rig.manager->HasCatalogue() && MonotonicMs() < end )
                rig.Pump();
            ASSERT_TRUE( rig.manager->HasCatalogue() && 4 == rig.installed->GetCatalogueSequence() );
            ASSERT_TRUE( "https://service.example/catalogue" == cloud->lastLocation );
            ASSERT_TRUE( feed->updates > 0 );

            // the service goes back to an older catalogue: refused although the provider is a plugin
            cloud->catalogue = OneProduct( rig, 2 );
            CManagerFailureCounter counter( *rig.manager );
            const UInt32 asked = cloud->asked;
            ASSERT_TRUE( rig.manager->RefreshCatalogueAsync( NowUtcMs(), &reason ) );
            while ( cloud->asked == asked && MonotonicMs() < end )
                rig.Pump();
            rig.PumpFor( 100 );
            CProductCatalogue current;
            ASSERT_TRUE( rig.manager->GetCatalogue( current ) && 4 == current.GetSequence() );
            ASSERT_TRUE( counter.failures >= 1 && counter.lastReason.HasSubstr( "below the 4", true ) >= 0 );

            // a service that refuses
            cloud->status = CProductDocumentLoader::LOAD_NOT_VERIFIED;
            const UInt32 failuresBefore = counter.failures;
            const UInt32 askedAgain = cloud->asked;
            ASSERT_TRUE( rig.manager->RefreshCatalogueAsync( NowUtcMs(), &reason ) );
            while ( cloud->asked == askedAgain && MonotonicMs() < end )
                rig.Pump();
            rig.PumpFor( 100 );
            ASSERT_TRUE( counter.failures > failuresBefore && counter.lastReason.HasSubstr( "refuses", true ) >= 0 );

            // the plugin leaves: no provider of that name, and the feed in use is the pack again
            ASSERT_TRUE( rig.catalogueProviders.UnregisterProvider( "cloud" ) );
            ASSERT_TRUE( rig.feeds.UnregisterProvider( "cloudfeed" ) );
            ASSERT_TRUE( rig.manager->GetContentFeed().IsNULL() );          // the rig has no pack feed: the manager copes with none
            const UInt32 failuresMid = counter.failures;
            ASSERT_TRUE( rig.manager->RefreshCatalogueAsync( NowUtcMs(), &reason ) );
            while ( counter.failures == failuresMid && MonotonicMs() < end )
                rig.Pump();
            rig.PumpFor( 50 );
            ASSERT_TRUE( counter.failures > failuresMid && counter.lastReason.HasSubstr( "no catalogue provider", true ) >= 0 );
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
PerformProviderRegistryTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Provider Registry TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "ProviderRegistries" );

    if ( !PrepareProductCodecs() )
        return;
    TestRegistryBehaviour();
    TestGlobalAndPlugin();
    TestSelectorAndTelemetry();
    TestCatalogueProviderAndFeed();
}

/*-------------------------------------------------------------------------*/
