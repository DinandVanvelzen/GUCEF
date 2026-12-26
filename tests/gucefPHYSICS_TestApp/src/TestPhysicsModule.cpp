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

#include <stddef.h>
#include <string.h>
#include <math.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestPhysicsModule.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPhysicsModuleTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "PhysicsModule: Global singleton lifecycle, events and default executor" )
    try
    {
        PHYSICS::CPhysicsGlobal* global = PHYSICS::CPhysicsGlobal::Instance();
        ASSERT_TRUE( GUCEF_NULL != global );
        ASSERT_TRUE( global == PHYSICS::CPhysicsGlobal::Instance() );
        ASSERT_TRUE( global->AreEventsRegistered() );
        ASSERT_TRUE( PHYSICS::PhysicsModulePublicSpecProbe() );

        PHYSICS::CIPhysicsParallelExecutor& serialDefault = global->GetDefaultExecutor();
        ASSERT_TRUE( 1 == serialDefault.GetMaxParticipantCount() );

        PHYSICS::CPhysicsSerialExecutor custom;
        PHYSICS::CIPhysicsParallelExecutor* previous = global->SetDefaultExecutor( &custom );
        ASSERT_TRUE( previous == &serialDefault );
        ASSERT_TRUE( &global->GetDefaultExecutor() == &custom );

        PHYSICS::CIPhysicsParallelExecutor* replaced = global->SetDefaultExecutor( GUCEF_NULL );
        ASSERT_TRUE( replaced == &custom );
        ASSERT_TRUE( &global->GetDefaultExecutor() == &serialDefault );

        ASSERT_TRUE( PHYSICS::CPhysicsEvents::ContactEventsEvent.IsInitialized() );
        ASSERT_TRUE( PHYSICS::CPhysicsEvents::SensorEventsEvent.IsInitialized() );
        ASSERT_TRUE( PHYSICS::CPhysicsEvents::BodyEventsEvent.IsInitialized() );
        ASSERT_TRUE( PHYSICS::CPhysicsEvents::JointBreakEventsEvent.IsInitialized() );
        ASSERT_TRUE( PHYSICS::CPhysicsEvents::StepCompletedEvent.IsInitialized() );
        ASSERT_TRUE( PHYSICS::CPhysicsEvents::CharacterContactsEvent.IsInitialized() );

        ASSERT_TRUE( PHYSICS::CPhysicsEvents::ContactEventsEvent != PHYSICS::CPhysicsEvents::SensorEventsEvent );
        ASSERT_TRUE( PHYSICS::CPhysicsEvents::ContactEventsEvent != PHYSICS::CPhysicsEvents::BodyEventsEvent );
        ASSERT_TRUE( PHYSICS::CPhysicsEvents::BodyEventsEvent != PHYSICS::CPhysicsEvents::JointBreakEventsEvent );
        ASSERT_TRUE( PHYSICS::CPhysicsEvents::JointBreakEventsEvent != PHYSICS::CPhysicsEvents::StepCompletedEvent );
        ASSERT_TRUE( PHYSICS::CPhysicsEvents::StepCompletedEvent != PHYSICS::CPhysicsEvents::CharacterContactsEvent );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PhysicsModule: Enum tables and kind traits" )
    try
    {
        ASSERT_TRUE( PHYSICS::PHYSICSSHAPE_COUNT > PHYSICS::PHYSICSSHAPE_UNKNOWN );
        ASSERT_TRUE( PHYSICS::PHYSICSJOINT_COUNT > PHYSICS::PHYSICSJOINT_UNKNOWN );
        ASSERT_TRUE( PHYSICS::PHYSICSDETERMINISM_BITEXACT > PHYSICS::PHYSICSDETERMINISM_SAME_BINARY );
        ASSERT_TRUE( PHYSICS::PHYSICSCOMBINE_MAXIMUM > PHYSICS::PHYSICSCOMBINE_GEOMETRIC_MEAN );

        ASSERT_TRUE( PHYSICS::TPhysicsKindTraits32::GetDeterminismClass() == PHYSICS::PHYSICSDETERMINISM_SAME_BINARY );
        ASSERT_TRUE( PHYSICS::TPhysicsKindTraits64::GetDeterminismClass() == PHYSICS::PHYSICSDETERMINISM_SAME_BINARY );
        ASSERT_TRUE( PHYSICS::TPhysicsKindTraitsFixed::GetDeterminismClass() == PHYSICS::PHYSICSDETERMINISM_BITEXACT );

        ASSERT_TRUE( fabs( PHYSICS::TPhysicsKindTraits32::ToFloat64( PHYSICS::TPhysicsKindTraits32::DefaultGravityY() ) - ( -9.81 ) ) < 1e-5 );
        ASSERT_TRUE( fabs( PHYSICS::TPhysicsKindTraits64::DefaultGravityY() - ( -9.81 ) ) < 1e-12 );
        ASSERT_TRUE( fabs( PHYSICS::TPhysicsKindTraitsFixed::ToFloat64( PHYSICS::TPhysicsKindTraitsFixed::DefaultGravityY() ) - ( -9.81 ) ) < 1e-9 );

        ASSERT_TRUE( PHYSICS::TPhysicsKindTraitsFixed::DefaultGravityY().GetRaw() == PHYSICS::TPhysicsKindTraitsFixed::FromFloat64( -9.81 ).GetRaw() );
        ASSERT_TRUE( PHYSICS::TPhysicsKindTraitsFixed::DefaultLinearSlop().GetRaw() == PHYSICS::TPhysicsKindTraitsFixed::FromFloat64( 0.005 ).GetRaw() );
        ASSERT_TRUE( PHYSICS::TPhysicsKindTraitsFixed::DefaultSpeculativeDistance().GetRaw() == PHYSICS::TPhysicsKindTraitsFixed::DefaultLinearSlop().GetRaw() * 4 );
        ASSERT_TRUE( PHYSICS::TPhysicsKindTraitsFixed::DefaultSleepLinearThreshold().GetRaw() == PHYSICS::TPhysicsKindTraitsFixed::FromFloat64( 0.05 ).GetRaw() );
        ASSERT_TRUE( PHYSICS::TPhysicsKindTraitsFixed::DefaultTimeToSleep().GetRaw() == PHYSICS::TPhysicsKindTraitsFixed::FromFloat64( 0.5 ).GetRaw() );
        ASSERT_TRUE( PHYSICS::TPhysicsKindTraitsFixed::DefaultJointDampingRatio().GetRaw() == ( 5LL << 32 ) );
        ASSERT_TRUE( PHYSICS::TPhysicsKindTraits32::DefaultJointDampingRatio() == 2.0f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PhysicsModule: Object IDs and collision filter" )
    try
    {
        PHYSICS::SPhysicsObjectId invalid = PHYSICS::SPhysicsObjectId::Invalid();
        ASSERT_FALSE( invalid.IsValid() );

        PHYSICS::SPhysicsObjectId a;
        a.index = 3;
        a.generation = 1;
        PHYSICS::SPhysicsObjectId b;
        b.index = 3;
        b.generation = 2;
        PHYSICS::SPhysicsObjectId c;
        c.index = 3;
        c.generation = 1;

        ASSERT_TRUE( a.IsValid() );
        ASSERT_TRUE( a == c );
        ASSERT_TRUE( a != b );
        ASSERT_TRUE( a != invalid );
        ASSERT_TRUE( a < b );

        PHYSICS::SPhysicsCollisionFilter defFilter = PHYSICS::SPhysicsCollisionFilter::Default();
        ASSERT_TRUE( 0 == defFilter.layer );
        ASSERT_TRUE( 0 == defFilter.group );
        ASSERT_TRUE( PHYSICS::PHYSICSCOLLIDER_NONE == defFilter.flags );

        PHYSICS::SPhysicsCollisionFilter other = defFilter;
        other.layer = 7;
        other.group = 42;
        other.flags = PHYSICS::PHYSICSCOLLIDER_SENSOR | PHYSICS::PHYSICSCOLLIDER_CONTACT_EVENTS;
        ASSERT_TRUE( defFilter != other );
        ASSERT_TRUE( other == other );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PhysicsModule: Layer matrix symmetry, naming and serialization" )
    try
    {
        PHYSICS::CPhysicsLayerMatrix matrix;
        ASSERT_TRUE( matrix.Collides( 0, 0 ) );
        ASSERT_TRUE( matrix.Collides( 0, 63 ) );
        ASSERT_TRUE( matrix.Collides( 63, 0 ) );
        ASSERT_FALSE( matrix.Collides( 64, 0 ) );
        ASSERT_FALSE( matrix.Collides( 0, 64 ) );

        ASSERT_TRUE( matrix.SetCollides( 2, 61, false ) );
        ASSERT_FALSE( matrix.Collides( 2, 61 ) );
        ASSERT_FALSE( matrix.Collides( 61, 2 ) );
        ASSERT_FALSE( matrix.SetCollides( 64, 0, false ) );

        ASSERT_TRUE( matrix.SetLayerMask( 5, (UInt64) 1 | ( (UInt64) 1 << 63 ) ) );
        ASSERT_TRUE( matrix.Collides( 5, 0 ) );
        ASSERT_TRUE( matrix.Collides( 0, 5 ) );
        ASSERT_TRUE( matrix.Collides( 5, 63 ) );
        ASSERT_TRUE( matrix.Collides( 63, 5 ) );
        ASSERT_FALSE( matrix.Collides( 5, 1 ) );
        ASSERT_FALSE( matrix.Collides( 1, 5 ) );

        ASSERT_TRUE( matrix.SetLayerName( 0, "Static" ) );
        ASSERT_TRUE( matrix.SetLayerName( 5, "Projectiles" ) );
        ASSERT_TRUE( matrix.SetLayerName( 63, "Triggers" ) );
        UInt32 found = 999;
        ASSERT_TRUE( matrix.FindLayerByName( "Projectiles", found ) );
        ASSERT_TRUE( 5 == found );
        ASSERT_FALSE( matrix.FindLayerByName( "DoesNotExist", found ) );
        ASSERT_TRUE( matrix.GetLayerName( 63 ) == "Triggers" );

        UInt64 hexValue = 0;
        const UInt64 pattern = 0xF0E1D2C3B4A59687ULL;
        const CORE::CString hexText = PHYSICS::CPhysicsLayerMatrix::FormatMaskHex( pattern );
        ASSERT_TRUE( PHYSICS::CPhysicsLayerMatrix::ParseMaskHex( hexText, hexValue ) );
        ASSERT_TRUE( hexValue == pattern );

        CORE::CDataNode node;
        ASSERT_TRUE( matrix.Serialize( node ) );

        PHYSICS::CPhysicsLayerMatrix loaded;
        loaded.SetAll( false );
        ASSERT_TRUE( loaded.Deserialize( node ) );
        ASSERT_TRUE( loaded == matrix );

        /* Asymmetric row must be rejected without modifying the target */
        CORE::CDataNode* rowsNode = node.FindChild( "rows" );
        ASSERT_TRUE( GUCEF_NULL != rowsNode );
        if ( GUCEF_NULL != rowsNode )
        {
            ASSERT_TRUE( rowsNode->Begin() != rowsNode->End() );
            if ( rowsNode->Begin() != rowsNode->End() )
            {
                CORE::CDataNode* firstRow = *rowsNode->Begin();
                ASSERT_TRUE( GUCEF_NULL != firstRow );
                if ( GUCEF_NULL != firstRow )
                {
                    firstRow->SetValue( CORE::CVariant( PHYSICS::CPhysicsLayerMatrix::FormatMaskHex( 0x0000000000000002ULL ) ) );
                    PHYSICS::CPhysicsLayerMatrix unchanged( matrix );
                    ASSERT_FALSE( unchanged.Deserialize( node ) );
                    ASSERT_TRUE( unchanged == matrix );
                }
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PhysicsModule: Step arena alignment, high-water mark and reset reuse" )
    try
    {
        PHYSICS::CPhysicsStepArena arena;
        ASSERT_TRUE( 0 == arena.GetCapacity() );
        ASSERT_TRUE( GUCEF_NULL == arena.Allocate( 128, 64 ) );
        ASSERT_TRUE( 1 == arena.GetOverflowCount() );
        ASSERT_TRUE( arena.GetRequestedPeak() >= 128 );

        ASSERT_TRUE( arena.GrowToHighWaterMark() );
        ASSERT_TRUE( arena.GetCapacity() >= 128 );

        ASSERT_TRUE( arena.EnsureCapacity( 4096 ) );
        const UInt32 capacity = arena.GetCapacity();
        ASSERT_TRUE( capacity >= 4096 );

        void* invalidAlign0 = arena.Allocate( 16, 0 );
        void* invalidAlign3 = arena.Allocate( 16, 3 );
        void* invalidSize0 = arena.Allocate( 0, 16 );
        ASSERT_TRUE( GUCEF_NULL == invalidAlign0 );
        ASSERT_TRUE( GUCEF_NULL == invalidAlign3 );
        ASSERT_TRUE( GUCEF_NULL == invalidSize0 );

        const UInt32 alignments[ 5 ] = { 1, 4, 16, 64, 128 };
        for ( UInt32 i = 0; i < 5; ++i )
        {
            const UInt32 align = alignments[ i ];
            void* ptr = arena.Allocate( 17, align );
            ASSERT_TRUE( GUCEF_NULL != ptr );
            const size_t addr = reinterpret_cast< size_t >( ptr );
            ASSERT_TRUE( 0 == ( addr % static_cast< size_t >( align ) ) );
            memset( ptr, static_cast< int >( i + 1 ), 17 );
        }

        const UInt32 usedAfterFirst = arena.GetUsed();
        ASSERT_TRUE( usedAfterFirst > 0 );
        ASSERT_TRUE( arena.GetHighWaterMark() >= usedAfterFirst );

        const UInt32 overflowsBeforeReset = arena.GetOverflowCount();
        arena.Reset();
        ASSERT_TRUE( 0 == arena.GetUsed() );
        ASSERT_TRUE( arena.GetCapacity() == capacity );

        void* reusedA = arena.Allocate( 256, 64 );
        void* reusedB = arena.Allocate( 512, 64 );
        ASSERT_TRUE( GUCEF_NULL != reusedA );
        ASSERT_TRUE( GUCEF_NULL != reusedB );
        ASSERT_TRUE( arena.GetOverflowCount() == overflowsBeforeReset );
        ASSERT_TRUE( arena.GetCapacity() == capacity );

        arena.Clear();
        ASSERT_TRUE( 0 == arena.GetCapacity() );
        ASSERT_TRUE( 0 == arena.GetUsed() );
        ASSERT_TRUE( 0 == arena.GetHighWaterMark() );
        ASSERT_TRUE( 0 == arena.GetOverflowCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
