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

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#define GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSYSTEMMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CSYSTEMMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CSYSTEMMONOTONICCLOCK_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTMANAGER_H
#include "gucefPRODMAN_CProductManager.h"
#define GUCEF_PRODMAN_CPRODUCTMANAGER_H
#endif /* GUCEF_PRODMAN_CPRODUCTMANAGER_H ? */

#ifndef GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H
#include "gucefPRODMAN_CDirectStoreIntegration.h"
#define GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H
#endif /* GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H ? */

#ifndef GUCEF_PRODMAN_CNULLENTITLEMENTPROVIDER_H
#include "gucefPRODMAN_CNullEntitlementProvider.h"
#define GUCEF_PRODMAN_CNULLENTITLEMENTPROVIDER_H
#endif /* GUCEF_PRODMAN_CNULLENTITLEMENTPROVIDER_H ? */

#ifndef GUCEF_PRODMAN_CPACKCONTENTFEED_H
#include "gucefPRODMAN_CPackContentFeed.h"
#define GUCEF_PRODMAN_CPACKCONTENTFEED_H
#endif /* GUCEF_PRODMAN_CPACKCONTENTFEED_H ? */

#ifndef GUCEF_PRODMAN_CSTATICREPOSITORYSELECTOR_H
#include "gucefPRODMAN_CStaticRepositorySelector.h"
#define GUCEF_PRODMAN_CSTATICREPOSITORYSELECTOR_H
#endif /* GUCEF_PRODMAN_CSTATICREPOSITORYSELECTOR_H ? */

#ifndef GUCEF_PRODMAN_CNULLUPDATETELEMETRYSINK_H
#include "gucefPRODMAN_CNullUpdateTelemetrySink.h"
#define GUCEF_PRODMAN_CNULLUPDATETELEMETRYSINK_H
#endif /* GUCEF_PRODMAN_CNULLUPDATETELEMETRYSINK_H ? */

#ifndef GUCEF_PRODMAN_CNULLNEWSTARGETINGPROVIDER_H
#include "gucefPRODMAN_CNullNewsTargetingProvider.h"
#define GUCEF_PRODMAN_CNULLNEWSTARGETINGPROVIDER_H
#endif /* GUCEF_PRODMAN_CNULLNEWSTARGETINGPROVIDER_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTPACK_H
#include "gucefPRODMAN_CContentPack.h"
#define GUCEF_PRODMAN_CCONTENTPACK_H
#endif /* GUCEF_PRODMAN_CCONTENTPACK_H ? */

#ifndef GUCEF_PRODMAN_CSIGNEDCATALOGUEPROVIDER_H
#include "gucefPRODMAN_CSignedCatalogueProvider.h"
#define GUCEF_PRODMAN_CSIGNEDCATALOGUEPROVIDER_H
#endif /* GUCEF_PRODMAN_CSIGNEDCATALOGUEPROVIDER_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETFIXTURE_H
#include "TestUpdateTargetFixture.h"
#define GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETFIXTURE_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETFIXTURE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the tests of the product layer share: a rig with a registry, a real update coordinator, a product manager over
 *  scratch directories mounted in the VFS (the registry, the installs, the content roots of store-managed installs) and
 *  a release source, its own registries of the extension points (so no test sees the providers of another), a running
 *  probe the test controls, and helpers that pump the manager and wait for a condition.
 */
namespace ProductTest {

using namespace GUCEF;

/** A running probe the test controls: a product runs when it was told so */
class CFakeRunningProbe : public PRODMAN::CIProductRunningProbe
{
    public:

    CFakeRunningProbe( void ) : PRODMAN::CIProductRunningProbe(), m_running(), m_lock() {}

    void SetRunning( const CORE::CString& productId, bool running )
    {
        MT::CScopeMutex lock( m_lock );
        m_running[ productId ] = running;
    }

    virtual bool IsRunning( const PRODMAN::CProductDefinition& product, const PRODMAN::CInstalledProduct& install ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( m_lock );
        GUCEF::map< CORE::CString, bool >::const_iterator i = m_running.find( product.GetId() );
        return i != m_running.end() && (*i).second;
    }

    private:

    GUCEF::map< CORE::CString, bool > m_running;
    mutable MT::CMutex m_lock;
};

/**
 *  A store integration of the tests: it owns an install when a marker file is in the install root (through the VFS, as a
 *  provider reading the install of a store would), says which components its store owns, and plans the launch and the
 *  purchase as it is told
 */
class CFakeStoreIntegration : public PRODMAN::CIStoreIntegration
{
    public:

    CORE::CString id;
    CORE::CString marker;
    CORE::CString applicationId;
    CORE::CString::StringVector owned;
    CORE::CString launchKind;
    CORE::CString launchUri;
    CORE::CString::StringVector launchArguments;
    CORE::CString::StringMap launchEnvironment;
    CORE::CString priceText;
    bool purchasable;
    CORE::CString purchaseUri;
    UInt32 detects;
    UInt32 purchases;
    CORE::CString lastPurchaseProduct;
    CORE::CString lastInstallRoot;

    CFakeStoreIntegration( const CORE::CString& storeId, const CORE::CString& markerFile )
        : PRODMAN::CIStoreIntegration(), id( storeId ), marker( markerFile ), applicationId(), owned(), launchKind( PRODMAN::CStoreLaunchPlan::KindDirect )
        , launchUri(), launchArguments(), launchEnvironment(), priceText(), purchasable( false ), purchaseUri(), detects( 0 ), purchases( 0 ), lastPurchaseProduct(), lastInstallRoot()
    {
    }

    virtual const CORE::CString& GetStoreId( void ) const GUCEF_VIRTUAL_OVERRIDE { return id; }

    virtual bool Detect( const PRODMAN::CProductDefinition& product, const PRODMAN::CStoreInstallContext& install, PRODMAN::CStoreDetection& result ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++detects;
        lastInstallRoot = install.GetInstallRoot();
        result = PRODMAN::CStoreDetection();
        result.SetStoreId( id );
        CORE::CString fromEnvironment;
        const bool startedByStore = install.HasArgument( "-" + id ) || install.GetEnvironmentValue( "FAKE_STORE_" + id, fromEnvironment );
        const bool marked = VFS::CVfsGlobal::Instance()->GetVfs().FileExists( install.GetInstallRoot() + "/" + marker );
        result.SetStartedByStore( startedByStore );
        result.SetManaged( marked );
        result.SetApplicationId( applicationId );
        result.SetOwnedComponents( owned );
        result.SetDetail( marked ? "the marker of the store is in the install" : "no marker of the store" );
        return marked;
    }

    virtual void GetOwnedComponents( const PRODMAN::CProductDefinition& product, CORE::CString::StringVector& components ) const GUCEF_VIRTUAL_OVERRIDE { components = owned; }

    virtual bool GetLaunchPlan( const PRODMAN::CProductDefinition& product, const PRODMAN::CStoreInstallContext& install, const PRODMAN::CStoreDetection& detection, PRODMAN::CStoreLaunchPlan& plan ) GUCEF_VIRTUAL_OVERRIDE
    {
        plan = PRODMAN::CStoreLaunchPlan();
        plan.SetKind( launchKind );
        plan.SetUri( launchUri );
        plan.SetArguments( launchArguments );
        plan.SetEnvironment( launchEnvironment );
        plan.SetDetail( "the plan of the fake store" );
        return true;
    }

    virtual bool GetStoreInfo( PRODMAN::CStoreInfo& info ) GUCEF_VIRTUAL_OVERRIDE
    {
        info = PRODMAN::CStoreInfo();
        info.SetStoreId( id );
        info.SetDisplayName( "Fake Store" );
        info.SetUserName( "tester" );
        info.SetRunning( true );
        return true;
    }

    virtual bool GetPurchaseAction( const PRODMAN::CProductDefinition& product, PRODMAN::CStorePurchaseAction& action ) GUCEF_VIRTUAL_OVERRIDE
    {
        action = PRODMAN::CStorePurchaseAction();
        action.SetStoreId( id );
        action.SetPurchasable( purchasable );
        action.SetPriceText( priceText );
        return true;
    }

    virtual bool BeginPurchase( const PRODMAN::CProductDefinition& product, CORE::CString& openUri, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++purchases;
        lastPurchaseProduct = product.GetId();
        openUri = purchaseUri;
        if ( !purchasable )
        {
            error = "the fake store sells nothing";
            return false;
        }
        return true;
    }
};

/** An entitlement provider that answers as it is told and counts the questions */
class CFakeEntitlementProvider : public PRODMAN::CIEntitlementProvider
{
    public:

    GUCEF::map< CORE::CString, PRODMAN::CIEntitlementProvider::TEntitlementState > answers;
    UInt64 revision;
    UInt32 asked;

    CFakeEntitlementProvider( void ) : PRODMAN::CIEntitlementProvider(), answers(), revision( 1 ), asked( 0 ) {}

    virtual const CORE::CString& GetProviderId( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString providerId = "fakerights";
        return providerId;
    }

    virtual TEntitlementState GetEntitlement( const PRODMAN::CProductDefinition& product ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++asked;
        GUCEF::map< CORE::CString, TEntitlementState >::const_iterator i = answers.find( product.GetEntitlementKey() );
        return i == answers.end() ? ENTITLEMENT_LOCKED : (*i).second;
    }

    virtual UInt64 GetRevision( void ) const GUCEF_VIRTUAL_OVERRIDE { return revision; }
};

/** The monotonic clock in milliseconds */
inline UInt64
MonotonicMs( void )
{
    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/** The rig: see the namespace description */
class CProductRig
{
    public:

    CORE::PulseGeneratorPtr pulse;
    UpdateTest::CScratchDir app;                    /**< the appdata mount: the registry */
    UpdateTest::CScratchDir installs;               /**< the install base: "<mount>/<product id>" is an install */
    UpdateTest::CScratchDir content;                /**< the content base of store-managed installs */
    UpdateTest::CReleaseSourceDir source;           /**< the release of the products, one release at a time */
    UpdateTest::CScriptedProbeFactory probes;
    CFakeRunningProbe running;
    PRODMAN::CStoreIntegrationRegistry stores;
    PRODMAN::CEntitlementProviderRegistry entitlements;
    PRODMAN::CContentFeedRegistry feeds;
    PRODMAN::CRepositorySelectorRegistry selectors;
    PRODMAN::CUpdateTelemetrySinkRegistry telemetry;
    PRODMAN::CProductCatalogueProviderRegistry catalogueProviders;
    PRODMAN::CNewsTargetingProviderRegistry targeting;
    PRODMAN::CInstalledProducts* installed;
    PRODMAN::CUpdateCoordinator* coordinator;
    PRODMAN::CProductManager* manager;
    CORE::CString registryPath;

    explicit CProductRig( const CORE::CString& name )
        : pulse( CORE::CPulseGenerator::CreateSharedObj() )
        , app( "PrApp" + name )
        , installs( "PrInst" + name )
        , content( "PrCont" + name )
        , source( "PrSrc" + name )
        , probes()
        , running()
        , stores()
        , entitlements()
        , feeds()
        , selectors( "static" )
        , telemetry( "null" )
        , catalogueProviders( "signed" )
        , targeting( "null" )
        , installed( GUCEF_NULL )
        , coordinator( GUCEF_NULL )
        , manager( GUCEF_NULL )
        , registryPath( app.GetRoot() + "/installed.json" )
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        stores.RegisterProvider( PRODMAN::CStoreIntegrationRegistry::DirectStoreId, PRODMAN::CStoreIntegrationPtr( new PRODMAN::CDirectStoreIntegration() ) );
        entitlements.RegisterProvider( "null", PRODMAN::CEntitlementProviderPtr( new PRODMAN::CNullEntitlementProvider() ) );
        selectors.RegisterProvider( "static", PRODMAN::CRepositorySelectorPtr( new PRODMAN::CStaticRepositorySelector() ) );
        telemetry.RegisterProvider( "null", PRODMAN::CUpdateTelemetrySinkPtr( new PRODMAN::CNullUpdateTelemetrySink() ) );
        targeting.RegisterProvider( "null", PRODMAN::CNewsTargetingProviderPtr( new PRODMAN::CNullNewsTargetingProvider() ) );
        catalogueProviders.RegisterProvider( "signed", PRODMAN::CProductCatalogueProviderPtr( new PRODMAN::CSignedCatalogueProvider( vfs ) ) );
        Build();
    }

    ~CProductRig()
    {
        Teardown();
    }

    /** The settings every target of the rig starts from: test pools, short retries, in place installs */
    static PRODMAN::CUpdateTargetSettings MakeDefaults( void )
    {
        PRODMAN::CUpdateTargetSettings settings;
        settings.kind = PRODMAN::CUpdateTargetSettings::TARGETKIND_NONE;
        settings.applyMode = PATCHER::CApplyJournal::MODE_IN_PLACE;
        settings.engine.cpuThreadPoolName = "prodman.test.cpu";
        settings.engine.ioThreadPoolName = "prodman.test.io";
        settings.engine.jobThreadPoolName = "prodman.test.job";
        settings.engine.freeSpaceMarginBytes = 0;
        settings.engine.retryPolicy.SetMaxAttempts( 2 );
        settings.engine.retryPolicy.SetBackoffInitialMs( 2 );
        settings.engine.retryPolicy.SetBackoffMaxMs( 5 );
        settings.engine.healthPollIntervalMs = 1;
        settings.engine.documentCodec = UpdateTest::JsonCodec;
        return settings;
    }

    /** Makes the registry, the coordinator and the manager anew, over the same directories and files: what a restart of the program does */
    void Restart( void )
    {
        Teardown();
        Build();
    }

    /** Takes the manager, the coordinator and the registry down; the files stay */
    void Teardown( void )
    {
        if ( GUCEF_NULL != coordinator )
            coordinator->Shutdown( 5000 );
        GUCEF_DELETE manager;
        manager = GUCEF_NULL;
        GUCEF_DELETE coordinator;
        coordinator = GUCEF_NULL;
        GUCEF_DELETE installed;
        installed = GUCEF_NULL;
        pulse->ForceDirectPulse();
    }

    /** Initializes the manager and gives it the catalogue; false with the reason */
    bool Start( const PRODMAN::CProductCatalogue& catalogue, CORE::CString& reason )
    {
        if ( !manager->Initialize( reason ) )
            return false;
        return manager->SetCatalogue( catalogue, reason );
    }

    CORE::CString InstallDir( const CORE::CString& productId ) const
    {
        return installs.DiskPath( productId );
    }

    /** Runs the pulse and the manager once */
    void Pump( void )
    {
        pulse->ForceDirectPulse();
        manager->Update( MonotonicMs(), UpdateTest::NowUtcMs() );
    }

    /** Pumps until the condition holds; false on the time out */
    bool PumpUntil( UpdateTest::CCondition& condition, UInt32 timeoutMs = 30000 )
    {
        const UInt64 end = MonotonicMs() + timeoutMs;
        for ( ;; )
        {
            Pump();
            if ( condition.IsMet() )
                return true;
            if ( MonotonicMs() >= end )
                return false;
            MT::ThreadDelay( 1 );
        }
    }

    /** Pumps for a while */
    void PumpFor( UInt32 milliseconds )
    {
        const UInt64 end = MonotonicMs() + milliseconds;
        while ( MonotonicMs() < end )
        {
            Pump();
            MT::ThreadDelay( 1 );
        }
    }

    PRODMAN::CProductStatus StatusOf( const CORE::CString& productId ) const
    {
        PRODMAN::CProductStatus status;
        manager->GetStatus( productId, status );
        return status;
    }

    private:

    void Build( void )
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        installed = GUCEF_NEW PRODMAN::CInstalledProducts( vfs, registryPath, pulse );
        coordinator = GUCEF_NEW PRODMAN::CUpdateCoordinator( pulse, GUCEF_NULL, &probes );
        manager = GUCEF_NEW PRODMAN::CProductManager( vfs, pulse );
        manager->SetInstalledProducts( installed );
        manager->SetCoordinator( coordinator );
        manager->SetInstallBase( installs.GetRoot() );
        manager->SetContentBase( content.GetRoot() );
        manager->SetRunningProbe( &running );
        manager->SetStoreIntegrations( &stores );
        manager->SetEntitlementProviders( &entitlements );
        manager->SetContentFeeds( &feeds );
        manager->SetRepositorySelectors( &selectors );
        manager->SetTelemetrySinks( &telemetry );
        manager->SetCatalogueProviders( &catalogueProviders );
        manager->SetTargetDefaults( MakeDefaults() );
        manager->SetRetryBackoff( 20, 100 );
        manager->SetSweepIntervalMs( 2 );
        manager->SetCheckIntervalMs( 100000 );
        manager->SetRunningCheckIntervalMs( 5 );
    }

    CProductRig( const CProductRig& src );
    CProductRig& operator=( const CProductRig& src );
};

/** The state of the product is the given one */
class CStateIs : public UpdateTest::CCondition
{
    public:
    CStateIs( CProductRig& rig, const CORE::CString& productId, PRODMAN::CProductStatus::TProductState state ) : m_rig( rig ), m_productId( productId ), m_state( state ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return m_state == m_rig.StatusOf( m_productId ).GetState(); }
    private:
    CProductRig& m_rig;
    CORE::CString m_productId;
    PRODMAN::CProductStatus::TProductState m_state;
};

/** The product has the action */
class CHasAction : public UpdateTest::CCondition
{
    public:
    CHasAction( CProductRig& rig, const CORE::CString& productId, PRODMAN::CProductStatus::TProductAction action ) : m_rig( rig ), m_productId( productId ), m_action( action ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return m_rig.StatusOf( m_productId ).HasAction( m_action ); }
    private:
    CProductRig& m_rig;
    CORE::CString m_productId;
    PRODMAN::CProductStatus::TProductAction m_action;
};

/** The installed sequence of the product in the registry */
class CInstalledSequenceIs : public UpdateTest::CCondition
{
    public:
    CInstalledSequenceIs( CProductRig& rig, const CORE::CString& productId, UInt64 sequence ) : m_rig( rig ), m_productId( productId ), m_sequence( sequence ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        PRODMAN::CInstalledProduct record;
        return m_rig.installed->Find( m_productId, record ) && m_sequence == record.GetInstalledSequence() && PRODMAN::CProductStatus::PRODUCTSTATE_READY == m_rig.StatusOf( m_productId ).GetState();
    }
    private:
    CProductRig& m_rig;
    CORE::CString m_productId;
    UInt64 m_sequence;
};

/** The product has had the number of tries after failures */
class CRetryCountAtLeast : public UpdateTest::CCondition
{
    public:
    CRetryCountAtLeast( CProductRig& rig, const CORE::CString& productId, UInt32 count ) : m_rig( rig ), m_productId( productId ), m_count( count ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return m_rig.StatusOf( m_productId ).GetRetryCount() >= m_count; }
    private:
    CProductRig& m_rig;
    CORE::CString m_productId;
    UInt32 m_count;
};

/** A catalogue of one product on the channel "stable" whose release is in the source of the rig */
inline PRODMAN::CProductDefinition
MakeProduct( const CProductRig& rig, const CORE::CString& id, const CORE::CString& name, const CORE::CString& parent = CORE::CString::Empty )
{
    PRODMAN::CProductDefinition product;
    product.SetId( id );
    product.SetName( name );
    product.SetDescription( "The product " + name );
    if ( !parent.IsNULLOrEmpty() )
    {
        product.SetType( PRODMAN::CProductDefinition::PRODUCTTYPE_EXPANSION );
        product.SetParent( parent );
    }
    product.AddChannel( PRODMAN::CProductCatalogueChannel( "stable", "Stable", true ) );
    PRODMAN::CProductRepositoryRef repository;
    repository.SetId( "main" );
    repository.SetSource( rig.source.GetPrefix() );
    product.AddRepository( repository );
    return product;
}

/** A valid catalogue of the products given */
inline PRODMAN::CProductCatalogue
MakeCatalogue( const PRODMAN::TProductDefinitionVector& products, UInt64 sequence = 1 )
{
    PRODMAN::CProductCatalogue catalogue;
    catalogue.SetName( "Test Publisher" );
    catalogue.SetSequence( sequence );
    catalogue.SetCreatedUtc( 1764000000000ULL );
    for ( size_t i=0; i<products.size(); ++i )
        catalogue.AddProduct( products[ i ] );
    return catalogue;
}

/** A news item with a window of time, a priority and a title (the default language) */
inline PRODMAN::CNewsItem
MakeNews( const CORE::CString& id, UInt32 priority, UInt64 startUtc, UInt64 endUtc, const CORE::CString& title )
{
    PRODMAN::CNewsItem item;
    item.SetId( id );
    item.SetPriority( priority );
    item.SetStartUtc( startUtc );
    item.SetEndUtc( endUtc );
    item.SetTitle( PRODMAN::CLocalizedText( title ) );
    item.SetBody( PRODMAN::CLocalizedText( "Body of " + title ) );
    item.SetImagePath( "news/" + id + ".png" );
    item.SetThumbnailPath( "news/" + id + "-small.png" );
    return item;
}

/** A pack with the art of the product "mygame" (three hero images) and a few news items; valid */
inline PRODMAN::CContentPack
MakeSamplePack( UInt64 sequence = 1 )
{
    PRODMAN::CContentPack pack;
    pack.SetSequence( sequence );
    pack.SetCreatedUtc( 1764000000000ULL );
    PRODMAN::CContentProductArt art;
    art.SetProductId( "mygame" );
    art.SetAccentColour( "#3366CC" );
    art.SetLogoPath( "mygame/logo.png" );
    art.SetIconPath( "mygame/icon.png" );
    const UInt32 widths[] = { 16, 21, 32 };
    const UInt32 heights[] = { 9, 9, 9 };
    for ( UInt32 i=0; i<3; ++i )
    {
        PRODMAN::CContentHeroImage hero;
        hero.SetPath( "mygame/hero-" + CORE::ToString( widths[ i ] ) + "x9.png" );
        hero.SetAspectWidth( widths[ i ] );
        hero.SetAspectHeight( heights[ i ] );
        hero.SetFocalX( 400 + i * 100 );
        hero.SetFocalY( 500 );
        hero.SetSafeX( 50 );
        hero.SetSafeY( 600 );
        hero.SetSafeWidth( 400 );
        hero.SetSafeHeight( 300 );
        art.AddHero( hero );
    }
    pack.AddProductArt( art );
    pack.AddNewsItem( MakeNews( "launch", 10, 1764000000000ULL, 0, "Launch" ) );
    pack.AddNewsItem( MakeNews( "patch", 5, 1764000000000ULL, 1764100000000ULL, "Patch notes" ) );
    return pack;
}

} /* namespace ProductTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H ? */
