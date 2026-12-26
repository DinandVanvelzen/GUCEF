/*
 *  gucefGEOMETRY_TestApp: GUCEF test application for the Geometry module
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

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_GEOMETRY_CCELLDISTANCEFIELD_H
#include "gucefGEOMETRY_CCellDistanceField.h"
#define GUCEF_GEOMETRY_CCELLDISTANCEFIELD_H
#endif /* GUCEF_GEOMETRY_CCELLDISTANCEFIELD_H ? */

#include "TestSpatialReference.h"
#include "TestCellDistanceField.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::GEOMETRY;
using namespace QueryReference;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
CompareWithSearch( UInt64 seed, UInt32 runs )
{GUCEF_TRACE;

    CRandom random( seed );
    CCellDistanceField field;
    for ( UInt32 run=0; run<runs; ++run )
    {
        const UInt32 width = 1 + (UInt32) random.Uniform( 0.0, 30.0 );
        const UInt32 depth = 1 + (UInt32) random.Uniform( 0.0, 30.0 );
        const UInt32 stride = width + (UInt32) random.Uniform( 0.0, 4.0 );
        const UInt32 maxDistance = 1 + (UInt32) random.Uniform( 0.0, 40.0 );
        const Float64 density = random.Uniform( 0.0, 0.2 );
        GUCEF::vector< UInt8 > marks( (size_t) stride * depth, 0 );
        for ( UInt32 z=0; z<depth; ++z )
            for ( UInt32 x=0; x<width; ++x )
                marks[ (size_t) z * stride + x ] = random.Chance( density ) ? 7 : 0;
        if ( !field.Compute( &marks[ 0 ], width, depth, stride, maxDistance ) || field.GetWidth() != width || field.GetDepth() != depth )
            return false;
        for ( UInt32 z=0; z<depth; ++z )
        {
            for ( UInt32 x=0; x<width; ++x )
            {
                UInt32 expected = maxDistance * maxDistance;
                for ( UInt32 oz=0; oz<depth; ++oz )
                {
                    for ( UInt32 ox=0; ox<width; ++ox )
                    {
                        const Int32 dx = (Int32) ox - (Int32) x;
                        const Int32 dz = (Int32) oz - (Int32) z;
                        const UInt32 squared = (UInt32) ( dx * dx + dz * dz );
                        if ( 0 != marks[ (size_t) oz * stride + ox ] && squared < expected )
                            expected = squared;
                    }
                }
                if ( field.GetSquaredDistance( x, z ) != expected || fabs( field.GetDistance( x, z ) - sqrt( (Float64) expected ) ) > 1.0e-5 )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CellDistanceField: run " << run << " cell " << x << ", " << z << " has " << field.GetSquaredDistance( x, z ) << " instead of " << expected );
                    return false;
                }
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCellDistanceFieldTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "CellDistanceField" );

    GUCEF_TESTFW_TESTCASE( "CellDistanceField: every distance equals the smallest one over all marked cells" )
    try
    {
        ASSERT_TRUE( CompareWithSearch( 9201, 300 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CellDistanceField: input that is out of range is refused" )
    try
    {
        const UInt8 marks[ 4 ] = { 0, 1, 0, 0 };
        CCellDistanceField field;
        ASSERT_TRUE( field.Compute( marks, 2, 2, 2, 5 ) );
        ASSERT_TRUE( 2 == field.GetSquaredDistance( 0, 1 ) );
        ASSERT_FALSE( field.Compute( GUCEF_NULL, 2, 2, 2, 5 ) );
        ASSERT_FALSE( field.Compute( marks, 0, 2, 2, 5 ) );
        ASSERT_FALSE( field.Compute( marks, 2, 2, 1, 5 ) );
        ASSERT_FALSE( field.Compute( marks, 2, 2, 2, 0 ) );
        ASSERT_FALSE( field.Compute( marks, 2, 2, 2, CCellDistanceField::MaxDistance + 1 ) );
        ASSERT_TRUE( 0 == field.GetWidth() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
