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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestStateSnapshotBodies.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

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
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CSnapshotTestHelpers
{
    public:

    template < typename T, typename TPosition >
    static bool VerifyExactContinuation( const T& dt )
    {
        PHYSICS::CTPhysicsWorldSettings< T > settings;
        settings.SetSubStepCount( 4 );
        PHYSICS::CTPhysicsWorld< T, TPosition > world( settings );

        PHYSICS::CTPhysicsBody< T, TPosition > bodies[ 3 ];
        for ( int i = 0; i < 3; ++i )
        {
            PHYSICS::CTPhysicsBodyDesc< T, TPosition > desc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC );
            desc.m_linearVelocity = MATH::CTVector3D< T >(
                MATH::CTNumericTraits< T >::FromInt32( i + 1 ),
                MATH::CTNumericTraits< T >::FromInt32( 2 ),
                MATH::CTNumericTraits< T >::Zero() );
            desc.m_angularVelocity = MATH::CTVector3D< T >(
                MATH::CTNumericTraits< T >::Zero(),
                MATH::CTNumericTraits< T >::FromInt32( 1 ),
                MATH::CTNumericTraits< T >::Zero() );
            if ( PHYSICS::PHYSICSRESULT_SUCCESS != world.AddBody( bodies[ i ], desc ) )
                return false;
        }

        /* Step N */
        for ( int s = 0; s < 5; ++s )
        {
            if ( PHYSICS::PHYSICSRESULT_SUCCESS != world.Step( dt ) )
                return false;
        }

        CORE::CDynamicBuffer snapshot;
        if ( PHYSICS::PHYSICSRESULT_SUCCESS != world.WriteState( snapshot ) )
            return false;
        const UInt64 hashAtN = world.ComputeStateHash();

        /* Step M forward to get reference hash */
        for ( int s = 0; s < 10; ++s )
        {
            if ( PHYSICS::PHYSICSRESULT_SUCCESS != world.Step( dt ) )
                return false;
        }
        const UInt64 hashAtNPlusM = world.ComputeStateHash();
        if ( hashAtNPlusM == hashAtN )
            return false;

        /* Restore snapshot at N and verify bit-identical hash at N and at N+M */
        if ( PHYSICS::PHYSICSRESULT_SUCCESS != world.ReadState( snapshot ) )
            return false;
        if ( world.ComputeStateHash() != hashAtN )
            return false;

        for ( int s = 0; s < 10; ++s )
        {
            if ( PHYSICS::PHYSICSRESULT_SUCCESS != world.Step( dt ) )
                return false;
        }
        return world.ComputeStateHash() == hashAtNPlusM;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformStateSnapshotBodiesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - StateSnapshotBodies" );

    GUCEF_TESTFW_TESTCASE( "Binary WriteState/ReadState exact continuation across all four world kinds" )
        try
        {
            ASSERT_TRUE( ( CSnapshotTestHelpers::VerifyExactContinuation< Float32, Float32 >( 1.0f / 60.0f ) ) );
            ASSERT_TRUE( ( CSnapshotTestHelpers::VerifyExactContinuation< Float32, Float64 >( 1.0f / 60.0f ) ) );
            ASSERT_TRUE( ( CSnapshotTestHelpers::VerifyExactContinuation< Float64, Float64 >( 1.0 / 60.0 ) ) );
            ASSERT_TRUE( ( CSnapshotTestHelpers::VerifyExactContinuation< MATH::TFixed32_32, MATH::TFixed32_32 >(
                PHYSICS::TPhysicsKindTraitsFixed::FromFloat64( 1.0 / 60.0 ) ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Corrupt buffer, mismatched kind and mismatched body count are rejected cleanly" )
        try
        {
            PHYSICS::CPhysicsWorld world;
            PHYSICS::CPhysicsBody b0;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( b0, PHYSICS::CPhysicsBodyDesc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC ) ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.Step( 1.0f / 60.0f ) );

            CORE::CDynamicBuffer snapshot;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.WriteState( snapshot ) );
            const UInt64 origHash = world.ComputeStateHash();

            /* Corrupt magic */
            CORE::CDynamicBuffer badMagic( snapshot );
            UInt8 byte = 0xFFU;
            badMagic.CopyFrom( 0, 1, &byte );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SERIALIZATION_ERROR == world.ReadState( badMagic ) );
            ASSERT_TRUE( world.ComputeStateHash() == origHash );

            /* Corrupt payload byte (hash mismatch) */
            CORE::CDynamicBuffer badPayload( snapshot );
            const UInt32 flipPos = PHYSICS::SPhysicsStateHeader::SerializedByteSize + 20;
            UInt8 origByte = 0;
            badPayload.CopyTo( flipPos, 1, &origByte );
            origByte ^= 0x5AU;
            badPayload.CopyFrom( flipPos, 1, &origByte );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SERIALIZATION_ERROR == world.ReadState( badPayload ) );
            ASSERT_TRUE( world.ComputeStateHash() == origHash );

            /* Mismatched world kind */
            PHYSICS::CPhysicsWorld64 world64;
            PHYSICS::CPhysicsBody64 b64;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world64.AddBody( b64, PHYSICS::CPhysicsBodyDesc64( PHYSICS::PHYSICSBODYTYPE_DYNAMIC ) ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SERIALIZATION_ERROR == world64.ReadState( snapshot ) );

            /* Mismatched body count */
            PHYSICS::CPhysicsBody b1;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( b1, PHYSICS::CPhysicsBodyDesc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC ) ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SERIALIZATION_ERROR == world.ReadState( snapshot ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
