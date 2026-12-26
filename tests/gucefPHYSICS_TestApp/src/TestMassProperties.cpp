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

#include "TestMassProperties.h"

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CMassPropTestHelper
{
    public:

    static bool Near64( Float64 a, Float64 b, Float64 relTol = 1e-12, Float64 absTol = 1e-12 )
    {
        return MATH::CTNumericTraits< Float64 >::EqualsWithin( a, b, absTol, relTol );
    }

    static bool NearMatrix64( const MATH::CTMatrix3D< Float64 >& a,
                              const MATH::CTMatrix3D< Float64 >& b,
                              Float64 relTol = 1e-10,
                              Float64 absTol = 1e-10 )
    {
        for ( UInt32 r = 0; r < 3; ++r )
        {
            for ( UInt32 c = 0; c < 3; ++c )
            {
                if ( !Near64( a( r, c ), b( r, c ), relTol, absTol ) )
                    return false;
            }
        }
        return true;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMassPropertiesTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING MassProperties TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - MassProperties" );

    const Float64 pi = MATH::CTNumericTraits< Float64 >::Pi();

    GUCEF_TESTFW_TESTCASE( "Analytic sphere, capsule, box, cylinder and cone closed forms" )
        try
        {
            /* Sphere: r = 2, density = 3 */
            const Float64 sr = 2.0;
            const Float64 sRho = 3.0;
            const PHYSICS::CMassProperties64 sphere = PHYSICS::CMassPropertiesFunctions::ComputeSphere< Float64 >( sr, sRho );
            const Float64 expectedSphereMass = sRho * ( 4.0 / 3.0 ) * pi * sr * sr * sr;
            const Float64 expectedSphereI = 0.4 * expectedSphereMass * sr * sr;
            ASSERT_TRUE( sphere.IsValid() );
            ASSERT_TRUE( CMassPropTestHelper::Near64( sphere.m_mass, expectedSphereMass ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( sphere.m_centreOfMass.GetLength(), 0.0 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( sphere.m_inertia( 0, 0 ), expectedSphereI ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( sphere.m_inertia( 1, 1 ), expectedSphereI ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( sphere.m_inertia( 2, 2 ), expectedSphereI ) );

            /* Capsule with halfHeight = 0 reduces exactly to sphere */
            const PHYSICS::CMassProperties64 capZero = PHYSICS::CMassPropertiesFunctions::ComputeCapsule< Float64 >( sr, 0.0, sRho );
            ASSERT_TRUE( capZero.IsValid() );
            ASSERT_TRUE( CMassPropTestHelper::Near64( capZero.m_mass, sphere.m_mass ) );
            ASSERT_TRUE( CMassPropTestHelper::NearMatrix64( capZero.m_inertia, sphere.m_inertia ) );

            /* Capsule: r = 0.5, halfHeight = 1.0 (cylinder length = 2.0), density = 2.0 */
            const Float64 cr = 0.5;
            const Float64 chh = 1.0;
            const Float64 cRho = 2.0;
            const PHYSICS::CMassProperties64 cap = PHYSICS::CMassPropertiesFunctions::ComputeCapsule< Float64 >( cr, chh, cRho );
            const Float64 mc = cRho * pi * cr * cr * ( 2.0 * chh );
            const Float64 ms = cRho * ( 4.0 / 3.0 ) * pi * cr * cr * cr;
            const Float64 expectedCapY = 0.5 * mc * cr * cr + 0.4 * ms * cr * cr;
            const Float64 expectedCapXZ = mc * ( ( 4.0 / 12.0 ) + 0.25 * cr * cr ) +
                                          ms * ( 0.4 * cr * cr + chh * chh + 0.75 * chh * cr );
            ASSERT_TRUE( cap.IsValid() );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cap.m_mass, mc + ms ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cap.m_inertia( 1, 1 ), expectedCapY ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cap.m_inertia( 0, 0 ), expectedCapXZ ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cap.m_inertia( 2, 2 ), expectedCapXZ ) );

            /* Box: halfExtents = (1, 2, 3), full extents = (2, 4, 6), density = 5 */
            const MATH::CTVector3D< Float64 > he( 1.0, 2.0, 3.0 );
            const Float64 bRho = 5.0;
            const PHYSICS::CMassProperties64 box = PHYSICS::CMassPropertiesFunctions::ComputeBox< Float64 >( he, bRho );
            const Float64 bm = bRho * 2.0 * 4.0 * 6.0;
            ASSERT_TRUE( box.IsValid() );
            ASSERT_TRUE( CMassPropTestHelper::Near64( box.m_mass, bm ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( box.m_inertia( 0, 0 ), bm * ( 16.0 + 36.0 ) / 12.0 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( box.m_inertia( 1, 1 ), bm * ( 4.0 + 36.0 ) / 12.0 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( box.m_inertia( 2, 2 ), bm * ( 4.0 + 16.0 ) / 12.0 ) );

            /* Cylinder: r = 1.5, halfHeight = 2.0 (h = 4.0), density = 7 */
            const Float64 cylR = 1.5;
            const Float64 cylHH = 2.0;
            const Float64 cylRho = 7.0;
            const PHYSICS::CMassProperties64 cyl = PHYSICS::CMassPropertiesFunctions::ComputeCylinder< Float64 >( cylR, cylHH, cylRho );
            const Float64 cylM = cylRho * pi * cylR * cylR * ( 2.0 * cylHH );
            const Float64 cylIY = 0.5 * cylM * cylR * cylR;
            const Float64 cylIXZ = cylM * ( 3.0 * cylR * cylR + 16.0 ) / 12.0;
            ASSERT_TRUE( cyl.IsValid() );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cyl.m_mass, cylM ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cyl.m_inertia( 1, 1 ), cylIY ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cyl.m_inertia( 0, 0 ), cylIXZ ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cyl.m_inertia( 2, 2 ), cylIXZ ) );

            /* Cone: r = 1.5, height = 4.0, density = 3.5; base at y = -2, apex at y = +2 -> COM y = -1 */
            const Float64 coneR = 1.5;
            const Float64 coneH = 4.0;
            const Float64 coneRho = 3.5;
            const PHYSICS::CMassProperties64 cone = PHYSICS::CMassPropertiesFunctions::ComputeCone< Float64 >( coneR, coneH, coneRho );
            const Float64 coneM = coneRho * ( pi * coneR * coneR * coneH ) / 3.0;
            const Float64 coneIY = 0.3 * coneM * coneR * coneR;
            const Float64 coneIXZ = ( 3.0 / 80.0 ) * coneM * ( 4.0 * coneR * coneR + coneH * coneH );
            ASSERT_TRUE( cone.IsValid() );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cone.m_mass, coneM ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cone.m_centreOfMass.x, 0.0 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cone.m_centreOfMass.y, -coneH * 0.25 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cone.m_centreOfMass.z, 0.0 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cone.m_inertia( 1, 1 ), coneIY ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cone.m_inertia( 0, 0 ), coneIXZ ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( cone.m_inertia( 2, 2 ), coneIXZ ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Polyhedral integration of a shifted box equals analytic box" )
        try
        {
            const MATH::CTVector3D< Float64 > he( 1.2, 0.8, 2.5 );
            const MATH::CTVector3D< Float64 > shift( 10.0, -4.0, 7.5 );
            const Float64 density = 4.0;

            MATH::CTPoint3D< Float64 > verts[ 8 ];
            for ( UInt32 i = 0; i < 8; ++i )
            {
                verts[ i ] = MATH::CTPoint3D< Float64 >(
                    shift.x + ( 0 != ( i & 1 ) ? he.x : -he.x ),
                    shift.y + ( 0 != ( i & 2 ) ? he.y : -he.y ),
                    shift.z + ( 0 != ( i & 4 ) ? he.z : -he.z ) );
            }
            static const UInt32 faceIndices[ 24 ] =
            {
                0, 4, 6, 2,
                1, 3, 7, 5,
                0, 1, 5, 4,
                2, 6, 7, 3,
                0, 2, 3, 1,
                4, 5, 7, 6
            };
            static const UInt32 faceSizes[ 6 ] = { 4, 4, 4, 4, 4, 4 };

            const PHYSICS::CMassProperties64 analytic = PHYSICS::CMassPropertiesFunctions::ComputeBox< Float64 >( he, density );
            const PHYSICS::CMassProperties64 poly = PHYSICS::CMassPropertiesFunctions::ComputePolyhedron< Float64 >( verts, 8, faceIndices, faceSizes, 6, density );

            ASSERT_TRUE( poly.IsValid() );
            ASSERT_TRUE( CMassPropTestHelper::Near64( poly.m_mass, analytic.m_mass, 1e-11, 1e-11 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( poly.m_centreOfMass.x, shift.x, 1e-11, 1e-11 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( poly.m_centreOfMass.y, shift.y, 1e-11, 1e-11 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( poly.m_centreOfMass.z, shift.z, 1e-11, 1e-11 ) );
            ASSERT_TRUE( CMassPropTestHelper::NearMatrix64( poly.m_inertia, analytic.m_inertia, 1e-10, 1e-10 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Compound parallel-axis shift matches manual dumbbell" )
        try
        {
            const Float64 r = 1.0;
            const Float64 d = 3.0;
            const PHYSICS::CMassProperties64 sphere = PHYSICS::CMassPropertiesFunctions::ComputeSphere< Float64 >( r, 2.0 );
            PHYSICS::CMassProperties64 children[ 2 ] = { sphere, sphere };
            MATH::CTTransform3D< Float64 > xforms[ 2 ];
            xforms[ 0 ].position = MATH::CTVector3D< Float64 >( -d, 0.0, 0.0 );
            xforms[ 1 ].position = MATH::CTVector3D< Float64 >( d, 0.0, 0.0 );

            const PHYSICS::CMassProperties64 combined = PHYSICS::CMassPropertiesFunctions::CombineCompound< Float64 >( children, xforms, 2 );
            ASSERT_TRUE( combined.IsValid() );
            ASSERT_TRUE( CMassPropTestHelper::Near64( combined.m_mass, 2.0 * sphere.m_mass ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( combined.m_centreOfMass.GetLength(), 0.0 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( combined.m_inertia( 0, 0 ), 2.0 * sphere.m_inertia( 0, 0 ) ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( combined.m_inertia( 1, 1 ), 2.0 * ( sphere.m_inertia( 1, 1 ) + sphere.m_mass * d * d ) ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( combined.m_inertia( 2, 2 ), 2.0 * ( sphere.m_inertia( 2, 2 ) + sphere.m_mass * d * d ) ) );

            /* Direct ShiftInertia sanity check */
            const MATH::CTMatrix3D< Float64 > shifted = PHYSICS::CMassPropertiesFunctions::ShiftInertia< Float64 >( sphere.m_inertia, sphere.m_mass, MATH::CTVector3D< Float64 >( d, 0.0, 0.0 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( shifted( 0, 0 ), sphere.m_inertia( 0, 0 ) ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( shifted( 1, 1 ), sphere.m_inertia( 1, 1 ) + sphere.m_mass * d * d ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( shifted( 2, 2 ), sphere.m_inertia( 2, 2 ) + sphere.m_mass * d * d ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rotated box principal axes recovery" )
        try
        {
            const PHYSICS::CMassProperties64 box = PHYSICS::CMassPropertiesFunctions::ComputeBox< Float64 >( MATH::CTVector3D< Float64 >( 1.0, 2.0, 4.0 ), 1.0 );
            const MATH::CTDirectionVector3D< Float64 > axis = MATH::CTDirectionVector3D< Float64 >( MATH::CTVector3D< Float64 >( 1.0, 2.0, -1.0 ) );
            const MATH::CTQuaternion< Float64 > rotQ = MATH::CTQuaternion< Float64 >::FromAxisAngle( axis, MATH::CTRadian< Float64 >( 0.73 ) );
            const MATH::CTMatrix3D< Float64 > rotM = rotQ.ToRotationMatrix3D();

            PHYSICS::CMassProperties64 rotated( box );
            rotated.m_inertia = PHYSICS::CMassPropertiesFunctions::RotateInertiaFloat64( box.m_inertia, rotM );
            ASSERT_TRUE( rotated.UpdatePrincipalFrame() );

            /* Reconstruct inertia from recovered principal frame: V * diag(principal) * V^T == rotated.m_inertia */
            const MATH::CTMatrix3D< Float64 > recoveredV = rotated.m_principalRotation.ToRotationMatrix3D();
            const MATH::CTMatrix3D< Float64 > diag = MATH::CTMatrix3D< Float64 >::Scale( rotated.m_principalInertia );
            const MATH::CTMatrix3D< Float64 > reconstructed = recoveredV * diag * recoveredV.Transposed();
            ASSERT_TRUE( CMassPropTestHelper::NearMatrix64( reconstructed, rotated.m_inertia, 1e-10, 1e-10 ) );

            /* Descending eigenvalues match original box principal inertias */
            ASSERT_TRUE( CMassPropTestHelper::Near64( rotated.m_principalInertia.x, box.m_principalInertia.x, 1e-10, 1e-10 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( rotated.m_principalInertia.y, box.m_principalInertia.y, 1e-10, 1e-10 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( rotated.m_principalInertia.z, box.m_principalInertia.z, 1e-10, 1e-10 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fixed-point Q32.32 raw determinism and DataNode round-trip" )
        try
        {
            typedef MATH::TFixed32_32 TFixed;
            const TFixed r = PHYSICS::CTPhysicsKindTraits< TFixed >::FromFloat64( 1.25 );
            const TFixed h = PHYSICS::CTPhysicsKindTraits< TFixed >::FromFloat64( 3.0 );
            const TFixed rho = TFixed( 2 );

            const PHYSICS::CMassPropertiesFixed coneA = PHYSICS::CMassPropertiesFunctions::ComputeCone< TFixed >( r, h, rho );
            const PHYSICS::CMassPropertiesFixed coneB = PHYSICS::CMassPropertiesFunctions::ComputeCone< TFixed >( r, h, rho );
            ASSERT_TRUE( coneA.IsValid() );
            ASSERT_TRUE( coneA.m_mass.GetRaw() == coneB.m_mass.GetRaw() );
            ASSERT_TRUE( coneA.m_centreOfMass.y.GetRaw() == coneB.m_centreOfMass.y.GetRaw() );
            ASSERT_TRUE( coneA.m_inertia == coneB.m_inertia );
            ASSERT_TRUE( coneA.m_principalRotation == coneB.m_principalRotation );

            /* Verify exact match with Float64 HALF_EVEN conversion */
            const PHYSICS::CMassProperties64 cone64 = PHYSICS::CMassPropertiesFunctions::ComputeCone< Float64 >( r.ToFloat64(), h.ToFloat64(), rho.ToFloat64() );
            TFixed expectedMass;
            TFixed::FromFloat64( cone64.m_mass, CORE::ROUNDINGMODE_HALF_EVEN, expectedMass );
            ASSERT_TRUE( coneA.m_mass.GetRaw() == expectedMass.GetRaw() );

            /* DataNode round-trip preserves exact Q32.32 raw bits */
            CORE::CDataNode node;
            ASSERT_TRUE( coneA.Serialize( node ) );
            PHYSICS::CMassPropertiesFixed loaded;
            ASSERT_TRUE( loaded.Deserialize( node ) );
            ASSERT_TRUE( loaded.m_mass.GetRaw() == coneA.m_mass.GetRaw() );
            ASSERT_TRUE( loaded.m_centreOfMass == coneA.m_centreOfMass );
            ASSERT_TRUE( loaded.m_inertia == coneA.m_inertia );
            ASSERT_TRUE( loaded.m_principalInertia == coneA.m_principalInertia );
            ASSERT_TRUE( loaded.m_principalRotation == coneA.m_principalRotation );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Degenerate inputs produce unit-sphere fallback" )
        try
        {
            bool degen = false;
            const PHYSICS::CMassProperties64 badSphere = PHYSICS::CMassPropertiesFunctions::ComputeSphere< Float64 >( 0.0, 1.0, &degen );
            ASSERT_TRUE( degen );
            ASSERT_TRUE( badSphere.IsValid() );
            ASSERT_TRUE( CMassPropTestHelper::Near64( badSphere.m_mass, 1.0 ) );
            ASSERT_TRUE( CMassPropTestHelper::Near64( badSphere.m_inertia( 0, 0 ), 0.4 ) );

            degen = false;
            const PHYSICS::CMassProperties64 badDensity = PHYSICS::CMassPropertiesFunctions::ComputeBox< Float64 >( MATH::CTVector3D< Float64 >( 1.0, 1.0, 1.0 ), 0.0, &degen );
            ASSERT_TRUE( degen );
            ASSERT_TRUE( badDensity.IsValid() );
            ASSERT_TRUE( CMassPropTestHelper::Near64( badDensity.m_mass, 1.0 ) );

            degen = false;
            const PHYSICS::CMassProperties64 emptyHull = PHYSICS::CMassPropertiesFunctions::ComputePolyhedron< Float64 >( GUCEF_NULL, 0, GUCEF_NULL, GUCEF_NULL, 0, 1.0, &degen );
            ASSERT_TRUE( degen );
            ASSERT_TRUE( emptyHull.IsValid() );
            ASSERT_TRUE( CMassPropTestHelper::Near64( emptyHull.m_mass, 1.0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
