/*
 *  gucefPHYSICS_TestApp: GUCEF test application for the Physics module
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

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestPhysicsEvents.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      LOCAL TEST HELPERS                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

class CTestEventObserver : public CORE::CObserver
{
    public:

    CTestEventObserver( void )
        : m_contactEventBatches( 0 )
        , m_sensorEventBatches( 0 )
        , m_bodyEventBatches( 0 )
        , m_stepCompletedCount( 0 )
        , m_beginCount( 0 )
        , m_endCount( 0 )
        , m_hitCount( 0 )
        , m_sleepCount( 0 )
        , m_wakeCount( 0 )
        , m_moveCount( 0 )
    {
    }

    virtual void OnNotify( CORE::CNotifier*,
                           const CORE::CEvent& eventId,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( eventId == CPhysicsEvents::StepCompletedEvent )
        {
            ++m_stepCompletedCount;
            return;
        }
        const CPhysicsStepEvents* ev = static_cast< const CPhysicsStepEvents* >( eventData );
        if ( GUCEF_NULL == ev )
            return;
        if ( eventId == CPhysicsEvents::ContactEventsEvent )
        {
            ++m_contactEventBatches;
            m_beginCount += static_cast< UInt32 >( ev->m_contactBegins.size() );
            m_endCount += static_cast< UInt32 >( ev->m_contactEnds.size() );
            m_hitCount += static_cast< UInt32 >( ev->m_hits.size() );
        }
        else if ( eventId == CPhysicsEvents::SensorEventsEvent )
        {
            ++m_sensorEventBatches;
        }
        else if ( eventId == CPhysicsEvents::BodyEventsEvent )
        {
            ++m_bodyEventBatches;
            for ( size_t i = 0; i < ev->m_bodySleepEvents.size(); ++i )
            {
                if ( ev->m_bodySleepEvents[ i ].asleep )
                    ++m_sleepCount;
                else
                    ++m_wakeCount;
            }
            m_moveCount += static_cast< UInt32 >( ev->m_bodyMoveEvents.size() );
        }
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name( "CTestEventObserver" );
        return name;
    }

    UInt32 m_contactEventBatches;
    UInt32 m_sensorEventBatches;
    UInt32 m_bodyEventBatches;
    UInt32 m_stepCompletedCount;
    UInt32 m_beginCount;
    UInt32 m_endCount;
    UInt32 m_hitCount;
    UInt32 m_sleepCount;
    UInt32 m_wakeCount;
    UInt32 m_moveCount;
};

class CTestObjectListener : public IPhysicsObjectEventListener
{
    public:

    CTestObjectListener( void )
        : m_begins( 0 )
        , m_ends( 0 )
        , m_hits( 0 )
        , m_sleeps( 0 )
        , m_moves( 0 )
    {
    }

    virtual void OnContactBegin( const SPhysicsContactBeginRecord< Float32, Float32 >& ) GUCEF_VIRTUAL_OVERRIDE { ++m_begins; }
    virtual void OnContactEnd( const SPhysicsContactEndRecord& ) GUCEF_VIRTUAL_OVERRIDE { ++m_ends; }
    virtual void OnHit( const SPhysicsHitRecord< Float32, Float32 >& ) GUCEF_VIRTUAL_OVERRIDE { ++m_hits; }
    virtual void OnBodySleep( const SPhysicsBodySleepRecord& ) GUCEF_VIRTUAL_OVERRIDE { ++m_sleeps; }
    virtual void OnBodyMove( const SPhysicsBodyMoveRecord< Float32, Float32 >& ) GUCEF_VIRTUAL_OVERRIDE { ++m_moves; }

    UInt32 m_begins;
    UInt32 m_ends;
    UInt32 m_hits;
    UInt32 m_sleeps;
    UInt32 m_moves;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPhysicsEventsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - PhysicsEvents" );

    GUCEF_TESTFW_TESTCASE( "Contact begin/end, hit, sleep, wake and move events route via observer and dispatcher" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetTimeToSleep( 0.4f );
            settings.SetHitEventThreshold( 1.0f );
            CPhysicsWorld world( settings );

            CTestEventObserver obs;
            obs.SubscribeTo( &world, CPhysicsEvents::ContactEventsEvent );
            obs.SubscribeTo( &world, CPhysicsEvents::BodyEventsEvent );
            obs.SubscribeTo( &world, CPhysicsEvents::StepCompletedEvent );

            CPhysicsEventDispatcher dispatcher;
            dispatcher.AttachToNotifier( &world );
            CTestObjectListener listener;
            dispatcher.RegisterListener( 42ULL, &listener );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsBody floorBody;
            CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
            floorDesc.AddCollider( CPhysicsColliderDesc( plane ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

            CPhysicsColliderDesc boxCol( box );
            boxCol.m_flags |= PHYSICSCOLLIDER_CONTACT_EVENTS | PHYSICSCOLLIDER_HIT_EVENTS;

            CPhysicsBody dynBody;
            CPhysicsBodyDesc dynDesc( PHYSICSBODYTYPE_DYNAMIC );
            dynDesc.m_userId = 42ULL;
            dynDesc.m_flags |= PHYSICSBODY_SLEEP_EVENTS | PHYSICSBODY_MOVE_EVENTS;
            dynDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 2.5f, 0.0f );
            dynDesc.AddCollider( boxCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( dynBody, dynDesc ) );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0; s < 180U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            GUCEF_TESTFW_ASSERT_TRUE( obs.m_stepCompletedCount == 180U );
            GUCEF_TESTFW_ASSERT_TRUE( obs.m_beginCount == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( obs.m_hitCount >= 1U );
            GUCEF_TESTFW_ASSERT_TRUE( obs.m_sleepCount >= 1U );
            GUCEF_TESTFW_ASSERT_TRUE( obs.m_moveCount >= 1U );
            GUCEF_TESTFW_ASSERT_TRUE( listener.m_begins == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( listener.m_hits >= 1U );
            GUCEF_TESTFW_ASSERT_TRUE( listener.m_sleeps >= 1U );
            GUCEF_TESTFW_ASSERT_TRUE( listener.m_moves >= 1U );

            /* Lift box away to trigger contact end and wake event */
            dynBody.SetTransform( MATH::CTTransform3D< Float32 >(
                MATH::CTVector3D< Float32 >( 0.0f, 5.0f, 0.0f ),
                MATH::CTQuaternion< Float32 >::Identity(),
                MATH::CTVector3D< Float32 >::One() ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
            GUCEF_TESTFW_ASSERT_TRUE( obs.m_endCount == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( obs.m_wakeCount >= 1U );
            GUCEF_TESTFW_ASSERT_TRUE( listener.m_ends == 1U );

            dispatcher.DetachFromNotifier();
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Zero event records emitted when opt-in flags are absent" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetTimeToSleep( 0.2f );
            CPhysicsWorld world( settings );

            CTestEventObserver obs;
            obs.SubscribeTo( &world, CPhysicsEvents::ContactEventsEvent );
            obs.SubscribeTo( &world, CPhysicsEvents::BodyEventsEvent );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsBody floorBody;
            CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
            floorDesc.AddCollider( CPhysicsColliderDesc( plane ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

            CPhysicsBody dynBody;
            CPhysicsBodyDesc dynDesc( PHYSICSBODYTYPE_DYNAMIC );
            dynDesc.m_flags = PHYSICSBODY_ENABLE_SLEEP; /* no sleep/move event flags */
            dynDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 2.0f, 0.0f );
            dynDesc.AddCollider( CPhysicsColliderDesc( box ) ); /* no contact/hit/force flags */
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( dynBody, dynDesc ) );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0; s < 120U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            GUCEF_TESTFW_ASSERT_TRUE( obs.m_contactEventBatches == 0U );
            GUCEF_TESTFW_ASSERT_TRUE( obs.m_bodyEventBatches == 0U );
            GUCEF_TESTFW_ASSERT_TRUE( obs.m_beginCount == 0U );
            GUCEF_TESTFW_ASSERT_TRUE( obs.m_hitCount == 0U );
            GUCEF_TESTFW_ASSERT_TRUE( obs.m_sleepCount == 0U );
            GUCEF_TESTFW_ASSERT_TRUE( obs.m_moveCount == 0U );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Event order is identical across 0, 1, 2 and 4 workers" )
        try
        {
            const UInt32 workerCounts[ 4 ] = { 0U, 1U, 2U, 4U };
            UInt64 orderHashes[ 4 ] = { 0ULL, 0ULL, 0ULL, 0ULL };

            for ( UInt32 w = 0; w < 4U; ++w )
            {
                CPhysicsTaskPoolExecutor exec( workerCounts[ w ] );
                CPhysicsWorldSettings settings;
                settings.SetExecutor( &exec );
                settings.SetMinimumParallelBatchBodies( 1U );
                settings.SetMinimumParallelBatchContacts( 1U );
                settings.SetEnableSleep( false );
                CPhysicsWorld world( settings );

                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.4f, 0.4f, 0.4f ) ) );

                CPhysicsBody floorBody;
                CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
                floorDesc.AddCollider( CPhysicsColliderDesc( plane ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

                CPhysicsColliderDesc boxCol( box );
                boxCol.m_flags |= PHYSICSCOLLIDER_CONTACT_EVENTS;

                CPhysicsBody bodies[ 8 ];
                for ( UInt32 i = 0; i < 8U; ++i )
                {
                    CPhysicsBodyDesc d( PHYSICSBODYTYPE_DYNAMIC );
                    d.m_userId = 100ULL + i;
                    d.m_initialTransform.position = MATH::CTVector3D< Float32 >( static_cast< Float32 >( i ) * 1.2f, 1.5f + static_cast< Float32 >( i & 1U ) * 0.2f, 0.0f );
                    d.AddCollider( boxCol );
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bodies[ i ], d ) );
                }

                CPhysicsStateHasher hasher;
                const Float32 dt = 1.0f / 60.0f;
                for ( UInt32 s = 0; s < 50U; ++s )
                {
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                    const CPhysicsStepEvents& ev = world.GetStepEvents();
                    for ( size_t k = 0; k < ev.m_contactBegins.size(); ++k )
                        hasher.UpdateUInt64( ev.m_contactBegins[ k ].pairKey );
                }
                orderHashes[ w ] = hasher.GetHash();
                exec.Shutdown();
            }

            GUCEF_TESTFW_ASSERT_TRUE( orderHashes[ 0 ] == orderHashes[ 1 ] );
            GUCEF_TESTFW_ASSERT_TRUE( orderHashes[ 0 ] == orderHashes[ 2 ] );
            GUCEF_TESTFW_ASSERT_TRUE( orderHashes[ 0 ] == orderHashes[ 3 ] );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
