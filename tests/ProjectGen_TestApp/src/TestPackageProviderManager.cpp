/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTGROUP_H
#include "gucefCORE_CFutureResultGroup.h"
#define GUCEF_CORE_CFUTURERESULTGROUP_H
#endif /* GUCEF_CORE_CFUTURERESULTGROUP_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H
#include "gucefProjectGen_CPackageProviderManager.h"
#define GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestPackageProviderManager.h"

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

namespace {

/*-------------------------------------------------------------------------*/

UInt64
NowInMs( void )
{GUCEF_TRACE;

    return (UInt64) ( MT::PrecisionTickCount() / ( MT::PrecisionTimerResolution() / 1000.0 ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  A provider that knows whether it is usable: 'unloaded' stands for the plugin it is in being gone, which is what
 *  follows its unregistering. A use of it while unloaded is what a lease must prevent
 */
class CTestProvider : public PROJECTGEN::CIPackageProvider
{
    public:

    MT::CTAtomic< UInt32 > unloaded;
    MT::CTAtomic< UInt32 > usesWhileUnloaded;
    MT::CTAtomic< UInt32 > uses;

    CTestProvider( void )
        : PROJECTGEN::CIPackageProvider()
        , unloaded( 0 )
        , usesWhileUnloaded( 0 )
        , uses( 0 )
        , m_feedType( "leasetest" )
    {GUCEF_TRACE;
    }

    virtual ~CTestProvider()
    {GUCEF_TRACE;
    }

    virtual const CORE::CString& GetFeedType( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return m_feedType;
    }

    /** What a use of the provider is: it takes a while, and the provider must stay there all of it */
    void Use( void )
    {GUCEF_TRACE;

        uses.FetchAdd( 1 );
        for ( int i=0; i<3; ++i )
        {
            if ( 0 != unloaded.Load() )
                usesWhileUnloaded.FetchAdd( 1 );
            MT::PrecisionDelay( 0 );
        }
    }

    virtual bool Resolve( const PROJECTGEN::CPackageFeed& feed, const CORE::CString& snapshotId, const CORE::CString& workDir, PROJECTGEN::CPackageSnapshot& snapshot ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return false;
    }

    virtual bool Fetch( const PROJECTGEN::CPackageFeed& feed, const PROJECTGEN::CPackageRecord& package, const CORE::CString& destFilePath ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return false;
    }

    virtual bool Unpack( const PROJECTGEN::CPackageFeed& feed, const PROJECTGEN::CPackageRecord& package, const CORE::CString& filePath, const CORE::CString& destDir ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return false;
    }

    virtual bool Describe( const PROJECTGEN::CPackageFeed& feed, const CORE::CString& destDir, PROJECTGEN::CPackageContent& content ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return false;
    }

    private:

    CORE::CString m_feedType;
};

/*-------------------------------------------------------------------------*/

class CStressState
{
    public:

    PROJECTGEN::CPackageProviderManager* manager;
    CTestProvider* provider;
    MT::CTAtomic< UInt32 > stop;
    MT::CTAtomic< UInt32 > leases;
    MT::CTAtomic< UInt32 > misses;
    MT::CTAtomic< UInt32 > cycles;

    CStressState( void ) : manager( GUCEF_NULL ), provider( GUCEF_NULL ), stop( 0 ), leases( 0 ), misses( 0 ), cycles( 0 ) {}
};

/*-------------------------------------------------------------------------*/

/** Loads and unloads the 'plugin' of the provider over and over */
bool
RegistrarTask( CStressState* state )
{GUCEF_TRACE;

    while ( 0 == state->stop.Load() )
    {
        state->provider->unloaded.Store( 0 );
        state->manager->RegisterPackageProvider( state->provider );
        MT::PrecisionDelay( 1 );
        state->manager->UnregisterPackageProvider( state->provider );

        // the plugin is gone from here on: no lease may be out
        state->provider->unloaded.Store( 1 );
        state->cycles.FetchAdd( 1 );
        MT::PrecisionDelay( 0 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Unloads the 'plugin' of the provider once */
bool
UnregisterTask( CStressState* state )
{GUCEF_TRACE;

    state->manager->UnregisterPackageProvider( state->provider );
    state->provider->unloaded.Store( 1 );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Looks the provider up and uses it, copies of the lease included */
bool
ReaderTask( CStressState* state )
{GUCEF_TRACE;

    while ( 0 == state->stop.Load() )
    {
        PROJECTGEN::CPackageProviderLease lease = state->manager->GetPackageProvider( "LeaseTest" );
        if ( lease.IsNULL() )
        {
            state->misses.FetchAdd( 1 );
            continue;
        }
        state->leases.FetchAdd( 1 );
        static_cast< CTestProvider* >( lease.GetPointer() )->Use();

        PROJECTGEN::CPackageProviderLease copy( lease );
        lease.Release();
        static_cast< CTestProvider* >( copy.GetPointer() )->Use();

        PROJECTGEN::CPackageProviderLease assigned;
        assigned = copy;
        copy = PROJECTGEN::CPackageProviderLease();
        static_cast< CTestProvider* >( assigned.GetPointer() )->Use();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
AwaitAll( const CORE::CFutureResultGroup& group, Int32 timeoutInMs )
{GUCEF_TRACE;

    return group.AwaitAll( timeoutInMs );
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackageProviderManagerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "PackageProviderManager" );

    GUCEF_TESTFW_TESTCASE( "PackageProviderManager: a provider is handed out as a lease, by feed type in any case" )
    try
    {
        PROJECTGEN::CPackageProviderManager manager;
        CTestProvider provider;
        ASSERT_TRUE( manager.GetPackageProvider( "leasetest" ).IsNULL() );
        ASSERT_TRUE( GUCEF_NULL == manager.GetPackageProvider( "leasetest" ) );

        manager.RegisterPackageProvider( &provider );
        {
            PROJECTGEN::CPackageProviderLease lease = manager.GetPackageProvider( "LEASETEST" );
            ASSERT_TRUE( GUCEF_NULL != lease );
            if ( GUCEF_NULL != lease )
            {
                ASSERT_TRUE( &provider == lease.GetPointer() );
                ASSERT_TRUE( lease->GetFeedType() == "leasetest" );
                ASSERT_TRUE( 1 == manager.GetLeaseCount( &provider ) );

                PROJECTGEN::CPackageProviderLease copy( lease );
                ASSERT_TRUE( 2 == manager.GetLeaseCount( &provider ) );
                PROJECTGEN::CPackageProviderLease assigned;
                assigned = copy;
                ASSERT_TRUE( 3 == manager.GetLeaseCount( &provider ) );
                const PROJECTGEN::CPackageProviderLease& same = assigned;
                assigned = same;
                ASSERT_TRUE( 3 == manager.GetLeaseCount( &provider ) );
                copy.Release();
                ASSERT_TRUE( copy.IsNULL() );
                ASSERT_TRUE( 2 == manager.GetLeaseCount( &provider ) );
            }
        }
        ASSERT_TRUE( 0 == manager.GetLeaseCount( &provider ) );

        manager.UnregisterPackageProvider( &provider );
        ASSERT_TRUE( manager.GetPackageProvider( "leasetest" ).IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PackageProviderManager: unregistering waits until the leases of the provider ended" )
    try
    {
        PROJECTGEN::CPackageProviderManager manager;
        CTestProvider provider;
        manager.RegisterPackageProvider( &provider );

        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "ProjectGen_TestApp.Leases", true );
        ASSERT_TRUE( !pool.IsNULL() );
        if ( !pool.IsNULL() )
        {
            pool->SetDesiredMaxTotalNrOfThreads( 2 );
            pool->SetDesiredMinNrOfWorkerThreads( 2 );

            CStressState state;
            state.manager = &manager;
            state.provider = &provider;
            PROJECTGEN::CPackageProviderLease lease = manager.GetPackageProvider( "leasetest" );
            ASSERT_TRUE( !lease.IsNULL() );

            // the unregistering runs on another thread and has to wait for the lease held here
            CORE::CASync async( pool );
            CORE::CFutureResult future = async.QueueCallback( &UnregisterTask, &state );
            ASSERT_FALSE( future.HasNoFuture() );
            CORE::CFutureResultGroup group;
            group.Add( future );

            // once the unregistering started the provider is not handed out any more, yet it is not unloaded
            const UInt64 end = NowInMs() + 30000;
            while ( !manager.GetPackageProvider( "leasetest" ).IsNULL() && NowInMs() < end )
                MT::PrecisionDelay( 5 );
            ASSERT_TRUE( manager.GetPackageProvider( "leasetest" ).IsNULL() );
            ASSERT_FALSE( group.AwaitAll( 300 ) );
            ASSERT_TRUE( 0 == provider.unloaded.Load() );
            ASSERT_TRUE( 1 == manager.GetLeaseCount( &provider ) );

            lease.Release();
            ASSERT_TRUE( AwaitAll( group, 30000 ) );
            ASSERT_TRUE( 1 == provider.unloaded.Load() );
            ASSERT_TRUE( 0 == manager.GetLeaseCount( &provider ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PackageProviderManager: registering and unregistering while other threads look up and use the provider" )
    try
    {
        PROJECTGEN::CPackageProviderManager manager;
        CTestProvider provider;

        const UInt32 readers = 4;
        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "ProjectGen_TestApp.LeaseStress", true );
        ASSERT_TRUE( !pool.IsNULL() );
        pool->SetDesiredMaxTotalNrOfThreads( (Int32) readers + 1 );
        pool->SetDesiredMinNrOfWorkerThreads( readers + 1 );

        CStressState state;
        state.manager = &manager;
        state.provider = &provider;

        CORE::CFutureResultGroup group;
        CORE::CASync async( pool );
        group.Add( async.QueueCallback( &RegistrarTask, &state ) );
        for ( UInt32 r=0; r<readers; ++r )
        {
            async.ClearChain();
            group.Add( async.QueueCallback( &ReaderTask, &state ) );
        }
        ASSERT_TRUE( 0 == group.GetFailedCount() );

        const UInt64 end = NowInMs() + 3000;
        while ( NowInMs() < end )
            MT::PrecisionDelay( 50 );
        state.stop.Store( 1 );
        ASSERT_TRUE( AwaitAll( group, 60000 ) );

        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageProviderManager stress: " + CORE::ToString( state.cycles.Load() ) + " register cycles, " +
                   CORE::ToString( state.leases.Load() ) + " leases, " + CORE::ToString( state.misses.Load() ) + " misses, " +
                   CORE::ToString( provider.uses.Load() ) + " uses, " + CORE::ToString( provider.usesWhileUnloaded.Load() ) + " uses while unloaded" );
        ASSERT_TRUE( state.cycles.Load() > 10 );
        ASSERT_TRUE( state.leases.Load() > 10 );
        ASSERT_TRUE( 0 == provider.usesWhileUnloaded.Load() );
        ASSERT_TRUE( 0 == manager.GetLeaseCount( &provider ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
