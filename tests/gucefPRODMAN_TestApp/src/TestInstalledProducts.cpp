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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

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

#ifndef GUCEF_PATCHER_CINSTALLSTATESTORE_H
#include "gucefPATCHER_CInstallStateStore.h"
#define GUCEF_PATCHER_CINSTALLSTATESTORE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATESTORE_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#include "TestProductRig.h"
#define GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H ? */

#include "TestInstalledProducts.h"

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

namespace {

CORE::CString
Repeat( UInt32 count, char fill )
{
    CORE::CString text;
    for ( UInt32 i=0; i<count; ++i )
        text += fill;
    return text;
}

/*-------------------------------------------------------------------------*/

CInstalledProduct
Record( const char* id, UInt64 sequence = 1 )
{
    CInstalledProduct record;
    record.SetProductId( id );
    record.SetInstallRoot( CORE::CString( "installs/" ) + id );
    record.SetChannel( "live" );
    record.SetInstalledSequence( sequence );
    record.SetInstalledVersion( "1.0." + CORE::ToString( sequence ) );
    record.SetState( "ready" );
    return record;
}

/*-------------------------------------------------------------------------*/

/** Makes the install state of gucefPATCHER at an install root, as the engine leaves it after an install */
bool
MakeInstallState( const CORE::CString& installRoot, const CORE::CString& product, UInt64 sequence, bool external = false )
{
    PATCHER::CInstallStateStore store( installRoot, "json" );
    PATCHER::CInstallState state;
    if ( external )
        state.SetExternal( "directory", Repeat( 64, 'b' ) );
    else
    {
        state.product = product;
        state.channel = "live";
        state.sequence = sequence;
        state.version = "2.0." + CORE::ToString( sequence );
        state.manifestSha256 = Repeat( 64, 'a' );
    }
    return store.Save( state );
}

/*-------------------------------------------------------------------------*/

/** Counts the changes the registry reports, on its pulse */
class CChangeCounter : public CORE::CObservingNotifier
{
    public:

    CChangeCounter( CInstalledProducts& products ) : CORE::CObservingNotifier(), m_count( 0 ), m_last()
    {
        typedef CORE::CTEventHandlerFunctor< CChangeCounter > TCallback;
        TCallback onChanged( this, &CChangeCounter::OnChanged );
        SubscribeTo( &products, CInstalledProducts::ChangedEvent, onChanged );
    }

    virtual ~CChangeCounter()
    {
        UnsubscribeAllFromObserver();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "ChangeCounter";
        return name;
    }

    UInt32 m_count;
    CORE::CString m_last;

    void OnChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        ++m_count;
        const CORE::TCloneableString* id = static_cast< const CORE::TCloneableString* >( eventData );
        if ( GUCEF_NULL != id )
            m_last = id->GetData();
    }
};

/*-------------------------------------------------------------------------*/

/** Hammers a registry from a pool thread */
class CRegistryHammer
{
    public:

    CRegistryHammer( CInstalledProducts& products, const CORE::CString& name, UInt32 rounds ) : m_products( &products ), m_name( name ), m_rounds( rounds ), m_failures( 0 ) {}

    bool Run( void )
    {
        for ( UInt32 i=0; i<m_rounds; ++i )
        {
            CInstalledProduct record;
            record.SetProductId( m_name + CORE::ToString( i % 5 ) );
            record.SetInstallRoot( "installs/" + record.GetProductId() );
            record.SetInstalledSequence( i + 1 );
            if ( !m_products->Set( record ) )
                ++m_failures;
            m_products->SetState( record.GetProductId(), "ready", CORE::CString::Empty );
            CInstalledProduct read;
            m_products->Find( record.GetProductId(), read );
            m_products->RecordCheck( record.GetProductId(), i );
        }
        return true;
    }

    UInt32 GetFailures( void ) const { return m_failures; }

    private:

    CInstalledProducts* m_products;
    CORE::CString m_name;
    UInt32 m_rounds;
    UInt32 m_failures;
};

/*-------------------------------------------------------------------------*/

void
TestRegistryBasics( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "Test: The registry holds records by product, refuses records that do not validate and reports every change" )
        try
        {
            CScratchDir dir( "InstProdBasic" );
            ASSERT_TRUE( dir.IsMounted() );
            CORE::PulseGeneratorPtr pulse = CORE::CPulseGenerator::CreateSharedObj();
            CInstalledProducts products( vfs, dir.GetRoot() + "/installed.json", pulse );
            CChangeCounter counter( products );

            ASSERT_TRUE( 0 == products.GetCount() );
            ASSERT_TRUE( products.Set( Record( "b" ) ) && products.Set( Record( "a", 3 ) ) );
            ASSERT_TRUE( 2 == products.GetCount() && products.Contains( "a" ) && !products.Contains( "c" ) );
            pulse->ForceDirectPulse();
            ASSERT_TRUE( 2 == counter.m_count && "a" == counter.m_last );

            CORE::CString::StringVector ids;
            products.GetProductIds( ids );
            ASSERT_TRUE( 2 == ids.size() && "a" == ids[ 0 ] && "b" == ids[ 1 ] );      // in the order of the ids
            CInstalledProduct read;
            ASSERT_TRUE( products.Find( "a", read ) && 3 == read.GetInstalledSequence() && read.IsInstalled() );
            ASSERT_FALSE( products.Find( "c", read ) );

            // the same record again changes nothing and says nothing
            ASSERT_TRUE( products.Set( Record( "a", 3 ) ) );
            pulse->ForceDirectPulse();
            ASSERT_TRUE( 2 == counter.m_count );

            // states, checks and pauses
            ASSERT_TRUE( products.SetState( "a", "failed", "the source is gone" ) );
            ASSERT_TRUE( products.SetState( "a", "failed", "the source is gone" ) );
            ASSERT_TRUE( products.RecordCheck( "a", 123456 ) && products.SetPaused( "a", true ) );
            ASSERT_FALSE( products.SetState( "nothing", "ready", "" ) || products.RecordCheck( "nothing", 1 ) || products.SetPaused( "nothing", true ) );
            pulse->ForceDirectPulse();
            ASSERT_TRUE( 5 == counter.m_count );        // the repeated state is no change
            ASSERT_TRUE( products.Find( "a", read ) && "failed" == read.GetState() && "the source is gone" == read.GetLastError() && 123456 == read.GetLastCheckUtc() && read.GetPaused() );

            // records that break the rules
            CInstalledProduct bad = Record( "has space" );
            ASSERT_FALSE( products.Set( bad ) );
            bad = Record( "c" );
            bad.SetInstallRoot( "/absolute" );
            ASSERT_FALSE( products.Set( bad ) );
            bad = Record( "c" );
            bad.SetStoreManaged( true );                     // a store-managed install needs a content root
            ASSERT_FALSE( products.Set( bad ) );
            bad.SetContentRoot( "content/c" );
            ASSERT_TRUE( products.Set( bad ) );
            bad = Record( "d" );
            bad.SetUpdatePolicy( "sometimes" );
            ASSERT_FALSE( products.Set( bad ) );
            bad = Record( "d" );
            bad.SetLastError( Repeat( 5000, 'x' ) );
            ASSERT_FALSE( products.Set( bad ) );
            ASSERT_TRUE( 3 == products.GetCount() );
            ASSERT_TRUE( Record( "x" ).GetEffectiveRoot() == "installs/x" );
            ASSERT_TRUE( products.Find( "c", read ) && "content/c" == read.GetEffectiveRoot() );

            ASSERT_TRUE( products.Remove( "b" ) );
            ASSERT_FALSE( products.Remove( "b" ) );
            ASSERT_TRUE( 2 == products.GetCount() );
            products.Clear();
            ASSERT_TRUE( 0 == products.GetCount() );

            // the highest catalogue sequence only rises
            ASSERT_TRUE( 0 == products.GetCatalogueSequence() );
            ASSERT_TRUE( products.RecordCatalogueSequence( 5 ) && products.RecordCatalogueSequence( 5 ) );
            ASSERT_FALSE( products.RecordCatalogueSequence( 4 ) );
            ASSERT_TRUE( 5 == products.GetCatalogueSequence() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestStoring( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "Test: Every change is stored atomically as JSON with the sound registry kept as the previous copy, and loads back" )
        try
        {
            CScratchDir dir( "InstProdStore" );
            ASSERT_TRUE( dir.IsMounted() );
            const CORE::CString path = dir.GetRoot() + "/data/installed.json";
            {
                CInstalledProducts products( vfs, path );
                ASSERT_TRUE( products.IsAutoSave() );
                ASSERT_TRUE( products.Set( Record( "a", 1 ) ) );
                ASSERT_TRUE( dir.FileExists( "data/installed.json" ) );
                ASSERT_FALSE( dir.FileExists( "data/installed.json.bak" ) );       // nothing to keep yet
                ASSERT_TRUE( products.Set( Record( "b", 2 ) ) );
                ASSERT_TRUE( dir.FileExists( "data/installed.json.bak" ) );
                ASSERT_TRUE( products.RecordCatalogueSequence( 9 ) );
                ASSERT_FALSE( products.IsDirty() );
                ASSERT_TRUE( products.GetLastStoreError().IsNULLOrEmpty() );
                // no temporary file is left beside the registry
                ASSERT_FALSE( dir.HasFileWithSuffix( "data", CInstalledProducts::BackupSuffix + "x" ) );
                ASSERT_FALSE( dir.HasFileWithSuffix( "data", PATCHER::CVfsDocumentFile::TempSuffix ) );
            }

            CORE::CString text;
            ASSERT_TRUE( dir.ReadFile( "data/installed.json", text ) );
            ASSERT_TRUE( text.HasSubstr( "gucef-prodman-installed-v1", true ) >= 0 && text.HasSubstr( "\"installedSequence\"", true ) >= 0 );
            // numbers are written as text, which no codec rounds
            ASSERT_TRUE( text.HasSubstr( "\"installedSequence\": \"2\"", true ) >= 0 || text.HasSubstr( "\"installedSequence\":\"2\"", true ) >= 0 );

            CInstalledProducts reloaded( vfs, path );
            CInstalledProducts::TLoadSource source = CInstalledProducts::LOADED_NONE;
            ASSERT_TRUE( reloaded.Load( source ) && CInstalledProducts::LOADED_MAIN == source );
            ASSERT_TRUE( 2 == reloaded.GetCount() && 9 == reloaded.GetCatalogueSequence() );
            CInstalledProduct read;
            ASSERT_TRUE( reloaded.Find( "b", read ) && 2 == read.GetInstalledSequence() && "installs/b" == read.GetInstallRoot() );

            // with auto save off the memory is ahead of the file until it is saved
            reloaded.SetAutoSave( false );
            ASSERT_TRUE( reloaded.Set( Record( "c", 3 ) ) && reloaded.IsDirty() );
            CInstalledProducts other( vfs, path );
            ASSERT_TRUE( other.Load( source ) && 2 == other.GetCount() );
            ASSERT_TRUE( reloaded.Save() && !reloaded.IsDirty() );
            ASSERT_TRUE( other.Load( source ) && 3 == other.GetCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A first run is fresh, a corrupt registry falls back to the previous copy, and two corrupt files are reported" )
        try
        {
            CScratchDir dir( "InstProdHeal" );
            ASSERT_TRUE( dir.IsMounted() );
            const CORE::CString path = dir.GetRoot() + "/installed.json";
            CInstalledProducts::TLoadSource source = CInstalledProducts::LOADED_NONE;
            {
                CInstalledProducts first( vfs, path );
                ASSERT_TRUE( first.Load( source ) && CInstalledProducts::LOADED_FRESH == source && 0 == first.GetCount() );
                ASSERT_TRUE( first.Set( Record( "a", 1 ) ) );
                ASSERT_TRUE( first.Set( Record( "b", 2 ) ) );
            }
            // the registry is damaged: the previous copy has the first record only
            ASSERT_TRUE( dir.WriteFile( "installed.json", "{ this is cut off" ) );
            {
                CInstalledProducts damaged( vfs, path );
                ASSERT_TRUE( damaged.Load( source ) && CInstalledProducts::LOADED_BACKUP == source );
                ASSERT_TRUE( 1 == damaged.GetCount() && damaged.Contains( "a" ) );
                ASSERT_TRUE( damaged.IsDirty() );
                // a store makes the file sound again and does not replace the good copy with the damaged file
                ASSERT_TRUE( damaged.Save() );
                ASSERT_TRUE( damaged.Load( source ) && CInstalledProducts::LOADED_MAIN == source );
            }
            // both are damaged
            ASSERT_TRUE( dir.WriteFile( "installed.json", "garbage" ) );
            ASSERT_TRUE( dir.WriteFile( "installed.json.bak", "more garbage" ) );
            {
                CInstalledProducts broken( vfs, path );
                ASSERT_FALSE( broken.Load( source ) );
                ASSERT_TRUE( CInstalledProducts::LOADED_NONE == source && 0 == broken.GetCount() );
                ASSERT_FALSE( broken.GetLastStoreError().IsNULLOrEmpty() );
            }
            // a registry of another format, and records that do not validate, are not taken
            ASSERT_TRUE( dir.WriteFile( "installed.json", "{ \"format\": \"other\" }" ) );
            ASSERT_TRUE( dir.WriteFile( "installed.json.bak", "{ \"format\": \"gucef-prodman-installed-v1\", \"catalogueSequence\": \"4\", \"products\": [ { \"productId\": \"good\", \"installRoot\": \"installs/good\" }, { \"productId\": \"bad id\", \"installRoot\": \"x\" }, { \"productId\": \"worse\", \"installRoot\": \"/abs\" } ] }" ) );
            {
                CInstalledProducts mixed( vfs, path );
                ASSERT_TRUE( mixed.Load( source ) && CInstalledProducts::LOADED_BACKUP == source );
                ASSERT_TRUE( 1 == mixed.GetCount() && mixed.Contains( "good" ) && 4 == mixed.GetCatalogueSequence() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A store that cannot be made leaves the memory as the truth and is tried again with the next change" )
        try
        {
            CScratchDir dir( "InstProdFail" );
            ASSERT_TRUE( dir.IsMounted() );
            // a file where the directory of the registry would go
            ASSERT_TRUE( dir.WriteFile( "blocked", "a file" ) );
            CInstalledProducts products( vfs, dir.GetRoot() + "/blocked/installed.json" );
            ASSERT_TRUE( products.Set( Record( "a" ) ) );        // kept in memory
            ASSERT_TRUE( products.IsDirty() && !products.GetLastStoreError().IsNULLOrEmpty() );
            ASSERT_TRUE( products.Contains( "a" ) );
            ASSERT_FALSE( products.Save() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestSelfHealing( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "Test: A registry that is gone is rebuilt from the install state of the install roots, and the rebuilt registry is stored" )
        try
        {
            CScratchDir dir( "InstProdScan" );
            ASSERT_TRUE( dir.IsMounted() );
            const CORE::CString base = dir.GetRoot() + "/installs";
            ASSERT_TRUE( MakeInstallState( base + "/alpha", "alpha", 4 ) );
            ASSERT_TRUE( MakeInstallState( base + "/beta", "beta", 7 ) );
            ASSERT_TRUE( MakeInstallState( base + "/stranger", "unlisted", 2 ) );     // a product the catalogue does not know
            ASSERT_TRUE( MakeInstallState( base + "/pkg", "", 0, true ) );             // an install of a package, not of the engine
            ASSERT_TRUE( vfs.CreateDir( base + "/empty" ) );
            ASSERT_TRUE( dir.WriteFile( "installs/broken/.patch/state.json", "not json" ) );

            CProductCatalogue catalogue;
            catalogue.SetSequence( 1 );
            catalogue.SetCreatedUtc( 1764000000000ULL );
            CProductDefinition alpha;
            alpha.SetId( "alpha" );
            alpha.SetName( "Alpha" );
            alpha.AddChannel( CProductCatalogueChannel( "live", "Live", true ) );
            catalogue.AddProduct( alpha );
            alpha.SetId( "beta" );
            alpha.SetName( "Beta" );
            catalogue.AddProduct( alpha );

            const CORE::CString registryPath = dir.GetRoot() + "/appdata/installed.json";
            CORE::CString::StringVector bases;
            bases.push_back( base );
            {
                CInstalledProducts products( vfs, registryPath );
                CORE::CString::StringVector roots;
                ASSERT_TRUE( 5 == products.ScanInstallRoots( base, roots ) );      // alpha, beta, stranger, pkg and broken (a file is there, it is read later and skipped)
                CInstalledProducts::TLoadSource source = CInstalledProducts::LOADED_NONE;
                UInt32 recovered = 0;
                ASSERT_TRUE( products.LoadOrReconstruct( bases, &catalogue, source, recovered ) );
                ASSERT_TRUE( CInstalledProducts::LOADED_FRESH == source && 2 == recovered );
                CInstalledProduct read;
                ASSERT_TRUE( products.Find( "alpha", read ) && 4 == read.GetInstalledSequence() && "live" == read.GetChannel() && "2.0.4" == read.GetInstalledVersion() );
                ASSERT_TRUE( base + "/alpha" == read.GetInstallRoot() && "ready" == read.GetState() && "manual" == read.GetUpdatePolicy() );
                ASSERT_TRUE( products.Find( "beta", read ) && 7 == read.GetInstalledSequence() );
                ASSERT_FALSE( products.Contains( "unlisted" ) );
            }

            // the rebuilt registry was stored: the next start loads it
            {
                CInstalledProducts products( vfs, registryPath );
                CInstalledProducts::TLoadSource source = CInstalledProducts::LOADED_NONE;
                UInt32 recovered = 0;
                ASSERT_TRUE( products.LoadOrReconstruct( bases, &catalogue, source, recovered ) );
                ASSERT_TRUE( CInstalledProducts::LOADED_MAIN == source && 0 == recovered && 2 == products.GetCount() );
                // what the registry kept that the install does not know survives a later reconstruction
                ASSERT_TRUE( products.SetPaused( "alpha", true ) );
                CORE::CString::StringVector found;
                products.ScanInstallRoots( base, found );
                ASSERT_TRUE( 2 == products.ReconstructFromRoots( found, &catalogue ) );
                CInstalledProduct read;
                ASSERT_TRUE( products.Find( "alpha", read ) && read.GetPaused() );
            }

            // without a catalogue every engine install counts
            {
                CScratchDir other( "InstProdScan2" );
                ASSERT_TRUE( MakeInstallState( other.GetRoot() + "/installs/x", "unlisted", 2 ) );
                CInstalledProducts products( vfs, other.GetRoot() + "/installed.json" );
                CORE::CString::StringVector found;
                products.ScanInstallRoots( other.GetRoot() + "/installs", found );
                ASSERT_TRUE( 1 == products.ReconstructFromRoots( found, GUCEF_NULL ) && products.Contains( "unlisted" ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A registry that came from the previous copy gets the installs it lacks from the install roots" )
        try
        {
            CScratchDir dir( "InstProdScan3" );
            ASSERT_TRUE( dir.IsMounted() );
            const CORE::CString base = dir.GetRoot() + "/installs";
            const CORE::CString registryPath = dir.GetRoot() + "/installed.json";
            ASSERT_TRUE( MakeInstallState( base + "/alpha", "alpha", 4 ) );
            {
                CInstalledProducts products( vfs, registryPath );
                ASSERT_TRUE( products.Set( Record( "alpha", 4 ) ) );
                ASSERT_TRUE( products.Set( Record( "beta", 1 ) ) );      // makes the previous copy hold alpha only
            }
            // the newest install is made after the previous copy was kept, then the registry is damaged
            ASSERT_TRUE( MakeInstallState( base + "/gamma", "gamma", 3 ) );
            ASSERT_TRUE( dir.WriteFile( "installed.json", "damaged" ) );

            CInstalledProducts products( vfs, registryPath );
            CORE::CString::StringVector bases;
            bases.push_back( base );
            CInstalledProducts::TLoadSource source = CInstalledProducts::LOADED_NONE;
            UInt32 recovered = 0;
            ASSERT_TRUE( products.LoadOrReconstruct( bases, GUCEF_NULL, source, recovered ) );
            ASSERT_TRUE( CInstalledProducts::LOADED_BACKUP == source && recovered >= 1 );
            ASSERT_TRUE( products.Contains( "alpha" ) && products.Contains( "gamma" ) );
            ASSERT_FALSE( products.IsDirty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestConcurrentAccess( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "Test: Several pool tasks change and read the registry at once and the file stays sound" )
        try
        {
            CScratchDir dir( "InstProdThreads" );
            ASSERT_TRUE( dir.IsMounted() );
            const CORE::CString path = dir.GetRoot() + "/installed.json";
            CInstalledProducts products( vfs, path );

            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "prodman.test.registry", true );
            ASSERT_TRUE( !pool.IsNULL() );
            if ( pool->GetDesiredMinNrOfWorkerThreads() < 4 )
                pool->SetDesiredMinNrOfWorkerThreads( 4 );

            const char* names[] = { "w0p", "w1p", "w2p", "w3p" };
            CRegistryHammer* hammers[ 4 ];
            CORE::CFutureResult futures[ 4 ] = { CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ), CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ), CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ), CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ) };
            for ( UInt32 i=0; i<4; ++i )
            {
                hammers[ i ] = new CRegistryHammer( products, names[ i ], 40 );
                CORE::CASync async( pool );
                futures[ i ] = async.QueueMemberCallback( hammers[ i ], &CRegistryHammer::Run );
                ASSERT_TRUE( futures[ i ].HasAFuture() );
            }
            const UInt64 end = MonotonicMs() + 60000;
            bool done = false;
            while ( !done && MonotonicMs() < end )
            {
                done = true;
                for ( UInt32 i=0; i<4; ++i )
                    done = done && futures[ i ].IsReady();
                MT::PrecisionDelay( 2 );
            }
            ASSERT_TRUE( done );
            for ( UInt32 i=0; i<4; ++i )
            {
                ASSERT_TRUE( 0 == hammers[ i ]->GetFailures() );
                delete hammers[ i ];
            }
            ASSERT_TRUE( 20 == products.GetCount() );

            CInstalledProducts reloaded( vfs, path );
            CInstalledProducts::TLoadSource source = CInstalledProducts::LOADED_NONE;
            ASSERT_TRUE( reloaded.Load( source ) && CInstalledProducts::LOADED_MAIN == source && 20 == reloaded.GetCount() );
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
PerformInstalledProductsTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Installed Products TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "InstalledProducts" );

    if ( !PrepareProductCodecs() )
        return;
    TestRegistryBasics();
    TestStoring();
    TestSelfHealing();
    TestConcurrentAccess();
}

/*-------------------------------------------------------------------------*/
