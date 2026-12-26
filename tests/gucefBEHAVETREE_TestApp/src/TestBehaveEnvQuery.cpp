/*
 *  gucefBEHAVETREE_TestApp: tests of the gucefBEHAVETREE module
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

#ifndef GUCEF_MATH_H
#include "gucefMATH.h"
#define GUCEF_MATH_H
#endif /* GUCEF_MATH_H ? */

#ifndef GUCEFBEHAVETREE_H
#include "gucefBEHAVETREE.h"
#define GUCEFBEHAVETREE_H
#endif /* GUCEFBEHAVETREE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */


#include "TestBehaveEnvQuery.h"
#include "TestBehaveSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF
{

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** True when an item is at the location, within a small tolerance */
static bool
HasItemAt( const BEHAVETREE::TEnvQueryItemVector& items, const Float32 x, const Float32 y, const Float32 z )
{GUCEF_TRACE;

    for ( size_t i=0; i<items.size(); ++i )
    {
        const MATH::TFloat32Vector3D& location = items[ i ].GetLocation();
        if ( IsNear( x, location.x, 0.05f ) && IsNear( y, location.y, 0.05f ) && IsNear( z, location.z, 0.05f ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** A grid of 3 by 3 points with 100 between them, around the querier */
static BEHAVETREE::CEnvQueryGeneratorDefinition
MakeGridGenerator( void )
{GUCEF_TRACE;

    BEHAVETREE::CEnvQueryGeneratorDefinition generator;
    generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_SIMPLE_GRID );
    generator.SetGridSize( BEHAVETREE::CEnvQueryFloatValue( 100.0f ) );
    generator.SetSpaceBetween( BEHAVETREE::CEnvQueryFloatValue( 100.0f ) );
    return generator;
}

/*-------------------------------------------------------------------------*/

static BEHAVETREE::CEnvQueryTestDefinition
MakeTest( const BEHAVETREE::TEnvQueryTestType testType, const BEHAVETREE::TEnvQueryTestPurpose purpose )
{GUCEF_TRACE;

    BEHAVETREE::CEnvQueryTestDefinition test;
    test.SetTestType( testType );
    test.SetPurpose( purpose );
    return test;
}

/*-------------------------------------------------------------------------*/

/** A query with one option: the generator and the tests */
static BEHAVETREE::CEnvQueryDefinition
MakeQuery( const BEHAVETREE::CEnvQueryGeneratorDefinition& generator )
{GUCEF_TRACE;

    BEHAVETREE::CEnvQueryDefinition query( "test" );
    query.AddOption( BEHAVETREE::CEnvQueryOptionDefinition( generator ) );
    return query;
}

static BEHAVETREE::CEnvQueryDefinition
MakeQuery( const BEHAVETREE::CEnvQueryGeneratorDefinition& generator, const BEHAVETREE::CEnvQueryTestDefinition& test )
{GUCEF_TRACE;

    BEHAVETREE::CEnvQueryOptionDefinition option( generator );
    option.AddTest( test );
    BEHAVETREE::CEnvQueryDefinition query( "test" );
    query.AddOption( option );
    return query;
}

/*-------------------------------------------------------------------------*/

/** A query that uses members of every kind */
static BEHAVETREE::CEnvQueryDefinition
BuildQuery( void )
{GUCEF_TRACE;

    BEHAVETREE::CEnvQueryGeneratorDefinition donut;
    donut.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_DONUT );
    donut.SetCenterContext( BEHAVETREE::ENVQUERYCONTEXT_LOCATION );
    donut.SetCenterLocation( MATH::TFloat32Vector3D( 1.0f, 2.0f, 3.0f ) );
    donut.SetInnerRadius( BEHAVETREE::CEnvQueryFloatValue( 120.0f ) );
    donut.SetOuterRadius( BEHAVETREE::CEnvQueryFloatValue( 600.0f, "reach" ) );
    donut.SetRingCount( 4 );
    donut.SetPointsPerRing( 12 );
    donut.SetSpiralPatternUsed( true );
    donut.SetArcDirection( 15.0f );
    donut.SetArcAngle( 180.0f );

    BEHAVETREE::CEnvQueryTestDefinition distance = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_FILTER_AND_SCORE );
    distance.SetName( "near" );
    distance.SetFilterType( BEHAVETREE::ENVQUERYFILTER_RANGE );
    distance.SetMinValue( BEHAVETREE::CEnvQueryFloatValue( 10.0f ) );
    distance.SetMaxValue( BEHAVETREE::CEnvQueryFloatValue( 400.0f, "reach" ) );
    distance.SetScoringEquation( BEHAVETREE::ENVQUERYSCORING_SQUARE );
    distance.SetScoringFactor( 2.5f );
    distance.SetClampMinType( BEHAVETREE::ENVQUERYCLAMP_SPECIFIED );
    distance.SetClampMin( 5.0f );
    distance.SetClampMaxType( BEHAVETREE::ENVQUERYCLAMP_FILTER_THRESHOLD );
    distance.SetContextType( BEHAVETREE::ENVQUERYCONTEXT_LOCATION );
    distance.SetContextLocation( MATH::TFloat32Vector3D( 9.0f, 8.0f, 7.0f ) );
    distance.SetDistanceMode( BEHAVETREE::ENVQUERYDISTANCE_2D );

    BEHAVETREE::CEnvQueryTestDefinition dot = MakeTest( BEHAVETREE::ENVQUERYTEST_DOT, BEHAVETREE::ENVQUERYPURPOSE_SCORE );
    dot.SetDirection( MATH::TFloat32Vector3D( 0.0f, 1.0f, 0.0f ) );
    dot.SetDotAbsolute( true );
    dot.SetHeightOffset( 12.0f );
    dot.SetMatchValue( false );
    dot.SetPathMode( BEHAVETREE::ENVQUERYPATH_LENGTH );

    BEHAVETREE::CEnvQueryOptionDefinition first( donut );
    first.AddTest( distance );
    first.AddTest( dot );

    BEHAVETREE::CEnvQueryGeneratorDefinition actors;
    actors.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_ACTORS_OF_CLASS );
    actors.SetClassName( "Enemy" );
    BEHAVETREE::CEnvQueryOptionDefinition second( actors );
    second.AddTest( MakeTest( BEHAVETREE::ENVQUERYTEST_TRACE, BEHAVETREE::ENVQUERYPURPOSE_FILTER ) );

    BEHAVETREE::CEnvQueryDefinition query( "flank" );
    query.SetRunMode( BEHAVETREE::ENVQUERYRUN_RANDOM_BEST_25_PERCENT );
    query.SetParameter( "reach", 450.0f );
    query.AddOption( first );
    query.AddOption( second );
    return query;
}

/*-------------------------------------------------------------------------*/

/** Writes the query to a file with the codec of the extension and reads it back into another query */
static bool
RoundTripThroughFile( const BEHAVETREE::CEnvQueryDefinition& query, const CORE::CString& path, BEHAVETREE::CEnvQueryDefinition& result )
{GUCEF_TRACE;

    CORE::DeleteFile( path );
    if ( !query.SaveToFile( path ) || !CORE::FileExists( path ) )
        return false;
    const bool isLoaded = result.LoadFromFile( path );
    CORE::DeleteFile( path );
    return isLoaded;
}

/*-------------------------------------------------------------------------*/

void
PerformBehaveEnvQueryTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefBEHAVETREE.EnvQuery" );

    GUCEF_TESTFW_TESTCASE( "Generator simple grid: points at the space between them around the querier" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryGeneratorDefinition generator = MakeGridGenerator();
        BEHAVETREE::CEnvQueryDefinition query = MakeQuery( generator );
        BEHAVETREE::CEnvQueryInstance instance( query, world, 1 );
        instance.SetQuerierLocation( MATH::TFloat32Vector3D( 10.0f, 20.0f, 5.0f ) );
        ASSERT_TRUE( instance.Run() );
        ASSERT_TRUE( 9 == instance.GetGeneratedItemCount() );
        ASSERT_TRUE( 9 == instance.GetResults().size() );
        ASSERT_TRUE( 0 == instance.GetSelectedOption() );
        ASSERT_TRUE( HasItemAt( instance.GetResults(), 10.0f, 20.0f, 5.0f ) );
        ASSERT_TRUE( HasItemAt( instance.GetResults(), -90.0f, -80.0f, 5.0f ) );
        ASSERT_TRUE( HasItemAt( instance.GetResults(), 110.0f, 120.0f, 5.0f ) );
        ASSERT_FALSE( HasItemAt( instance.GetResults(), 110.0f, 20.0f, 105.0f ) );

        generator.SetSpaceBetween( BEHAVETREE::CEnvQueryFloatValue( 0.0f ) );
        BEHAVETREE::CEnvQueryDefinition invalidSpace = MakeQuery( generator );
        BEHAVETREE::CEnvQueryInstance invalidInstance( invalidSpace, world, 1 );
        ASSERT_FALSE( invalidInstance.Run() );
        ASSERT_TRUE( -1 == invalidInstance.GetSelectedOption() );
        ASSERT_TRUE( invalidInstance.GetResults().empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Generator donut: rings with the points on them, the center is the context" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryGeneratorDefinition generator;
        generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_DONUT );
        generator.SetInnerRadius( BEHAVETREE::CEnvQueryFloatValue( 100.0f ) );
        generator.SetOuterRadius( BEHAVETREE::CEnvQueryFloatValue( 300.0f ) );
        generator.SetRingCount( 3 );
        generator.SetPointsPerRing( 4 );
        BEHAVETREE::CEnvQueryDefinition query = MakeQuery( generator );
        BEHAVETREE::CEnvQueryInstance instance( query, world, 1 );
        instance.SetQuerierLocation( MATH::TFloat32Vector3D( 10.0f, 20.0f, 0.0f ) );
        ASSERT_TRUE( instance.Run() );
        ASSERT_TRUE( 12 == instance.GetResults().size() );
        UInt32 onRing[ 3 ] = { 0, 0, 0 };
        for ( size_t i=0; i<instance.GetResults().size(); ++i )
        {
            const MATH::TFloat32Vector3D delta = instance.GetResults()[ i ].GetLocation() - MATH::TFloat32Vector3D( 10.0f, 20.0f, 0.0f );
            const Float32 distance = delta.GetLength();
            for ( int r=0; r<3; ++r )
                if ( IsNear( 100.0f * (Float32) ( r + 1 ), distance, 0.05f ) )
                    ++onRing[ r ];
        }
        ASSERT_TRUE( 4 == onRing[ 0 ] && 4 == onRing[ 1 ] && 4 == onRing[ 2 ] );
        ASSERT_TRUE( HasItemAt( instance.GetResults(), 110.0f, 20.0f, 0.0f ) );

        // a context location replaces the location of the querier as the center
        generator.SetCenterContext( BEHAVETREE::ENVQUERYCONTEXT_LOCATION );
        generator.SetCenterLocation( MATH::TFloat32Vector3D( 1000.0f, 0.0f, 0.0f ) );
        generator.SetRingCount( 1 );
        BEHAVETREE::CEnvQueryDefinition located = MakeQuery( generator );
        BEHAVETREE::CEnvQueryInstance locatedInstance( located, world, 1 );
        ASSERT_TRUE( locatedInstance.Run() );
        ASSERT_TRUE( 4 == locatedInstance.GetResults().size() );
        ASSERT_TRUE( HasItemAt( locatedInstance.GetResults(), 1100.0f, 0.0f, 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Generator donut: the spiral pattern turns every ring and an arc limits the points to a sector" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryGeneratorDefinition generator;
        generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_DONUT );
        generator.SetInnerRadius( BEHAVETREE::CEnvQueryFloatValue( 100.0f ) );
        generator.SetOuterRadius( BEHAVETREE::CEnvQueryFloatValue( 200.0f ) );
        generator.SetRingCount( 2 );
        generator.SetPointsPerRing( 4 );
        generator.SetSpiralPatternUsed( true );
        BEHAVETREE::CEnvQueryDefinition query = MakeQuery( generator );
        BEHAVETREE::CEnvQueryInstance instance( query, world, 1 );
        ASSERT_TRUE( instance.Run() );
        ASSERT_TRUE( 8 == instance.GetResults().size() );
        ASSERT_TRUE( HasItemAt( instance.GetResults(), 100.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( HasItemAt( instance.GetResults(), 141.421f, 141.421f, 0.0f ) );

        BEHAVETREE::CEnvQueryGeneratorDefinition arc;
        arc.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_DONUT );
        arc.SetInnerRadius( BEHAVETREE::CEnvQueryFloatValue( 100.0f ) );
        arc.SetRingCount( 1 );
        arc.SetPointsPerRing( 3 );
        arc.SetArcAngle( 90.0f );
        arc.SetArcDirection( 0.0f );
        BEHAVETREE::CEnvQueryDefinition arcQuery = MakeQuery( arc );
        BEHAVETREE::CEnvQueryInstance arcInstance( arcQuery, world, 1 );
        ASSERT_TRUE( arcInstance.Run() );
        ASSERT_TRUE( 3 == arcInstance.GetResults().size() );
        ASSERT_TRUE( HasItemAt( arcInstance.GetResults(), 100.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( HasItemAt( arcInstance.GetResults(), 70.711f, 70.711f, 0.0f ) );
        ASSERT_TRUE( HasItemAt( arcInstance.GetResults(), 70.711f, -70.711f, 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Generator on circle: a number of points, or the points that fit with the space between them" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryGeneratorDefinition generator;
        generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_ON_CIRCLE );
        generator.SetCircleRadius( BEHAVETREE::CEnvQueryFloatValue( 100.0f ) );
        generator.SetNumberOfPoints( 8 );
        BEHAVETREE::CEnvQueryDefinition query = MakeQuery( generator );
        BEHAVETREE::CEnvQueryInstance instance( query, world, 1 );
        ASSERT_TRUE( instance.Run() );
        ASSERT_TRUE( 8 == instance.GetResults().size() );
        for ( size_t i=0; i<instance.GetResults().size(); ++i )
            ASSERT_TRUE( IsNear( 100.0f, instance.GetResults()[ i ].GetLocation().GetLength(), 0.05f ) );

        generator.SetNumberOfPoints( 0 );
        generator.SetSpaceBetween( BEHAVETREE::CEnvQueryFloatValue( 50.0f ) );
        BEHAVETREE::CEnvQueryDefinition spaced = MakeQuery( generator );
        BEHAVETREE::CEnvQueryInstance spacedInstance( spaced, world, 1 );
        ASSERT_TRUE( spacedInstance.Run() );
        ASSERT_TRUE( 12 == spacedInstance.GetResults().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Generator pathing grid: keeps the points that can be reached within the path distance" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryGeneratorDefinition generator = MakeGridGenerator();
        generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_PATHING_GRID );
        BEHAVETREE::CEnvQueryDefinition query = MakeQuery( generator );
        BEHAVETREE::CEnvQueryInstance everything( query, world, 1 );
        ASSERT_TRUE( everything.Run() );
        ASSERT_TRUE( 9 == everything.GetResults().size() );

        world.noPathFromY = 50.0f;
        BEHAVETREE::CEnvQueryInstance blocked( query, world, 1 );
        ASSERT_TRUE( blocked.Run() );
        ASSERT_TRUE( 6 == blocked.GetResults().size() );
        for ( size_t i=0; i<blocked.GetResults().size(); ++i )
            ASSERT_TRUE( blocked.GetResults()[ i ].GetLocation().y < 50.0f );

        world.noPathFromY = 1.0e30f;
        generator.SetPathDistance( BEHAVETREE::CEnvQueryFloatValue( 250.0f ) );
        BEHAVETREE::CEnvQueryDefinition limited = MakeQuery( generator );
        BEHAVETREE::CEnvQueryInstance limitedInstance( limited, world, 1 );
        ASSERT_TRUE( limitedInstance.Run() );
        ASSERT_TRUE( 5 == limitedInstance.GetResults().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Generator actors of class and current location" )
    try
    {
        CTestEnvQueryWorld world;
        world.objectClassName = "Enemy";
        world.objects.push_back( BEHAVETREE::CEnvQueryItem( MATH::TFloat32Vector3D( 5.0f, 0.0f, 0.0f ), 11 ) );
        world.objects.push_back( BEHAVETREE::CEnvQueryItem( MATH::TFloat32Vector3D( 0.0f, 7.0f, 0.0f ), 12 ) );
        BEHAVETREE::CEnvQueryGeneratorDefinition generator;
        generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_ACTORS_OF_CLASS );
        generator.SetClassName( "Enemy" );
        BEHAVETREE::CEnvQueryDefinition query = MakeQuery( generator );
        BEHAVETREE::CEnvQueryInstance instance( query, world, 1 );
        ASSERT_TRUE( instance.Run() );
        ASSERT_TRUE( 2 == instance.GetResults().size() );
        ASSERT_TRUE( 11 == instance.GetResults()[ 0 ].GetObjectId() );
        ASSERT_TRUE( 12 == instance.GetResults()[ 1 ].GetObjectId() );

        generator.SetClassName( "Friend" );
        BEHAVETREE::CEnvQueryDefinition other = MakeQuery( generator );
        BEHAVETREE::CEnvQueryInstance otherInstance( other, world, 1 );
        ASSERT_FALSE( otherInstance.Run() );

        BEHAVETREE::CEnvQueryGeneratorDefinition here;
        here.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_CURRENT_LOCATION );
        BEHAVETREE::CEnvQueryDefinition hereQuery = MakeQuery( here );
        BEHAVETREE::CEnvQueryInstance hereInstance( hereQuery, world, 1 );
        hereInstance.SetQuerierLocation( MATH::TFloat32Vector3D( 3.0f, 4.0f, 5.0f ) );
        ASSERT_TRUE( hereInstance.Run() );
        ASSERT_TRUE( 1 == hereInstance.GetResults().size() );
        ASSERT_TRUE( HasItemAt( hereInstance.GetResults(), 3.0f, 4.0f, 5.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test distance as filter: minimum, maximum and range keep the items that satisfy them" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryTestDefinition test = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_FILTER );
        test.SetDistanceMode( BEHAVETREE::ENVQUERYDISTANCE_2D );

        test.SetFilterType( BEHAVETREE::ENVQUERYFILTER_MAXIMUM );
        test.SetMaxValue( BEHAVETREE::CEnvQueryFloatValue( 100.0f ) );
        BEHAVETREE::CEnvQueryDefinition maximum = MakeQuery( MakeGridGenerator(), test );
        BEHAVETREE::CEnvQueryInstance maximumInstance( maximum, world, 1 );
        ASSERT_TRUE( maximumInstance.Run() );
        ASSERT_TRUE( 5 == maximumInstance.GetResults().size() );
        ASSERT_TRUE( 9 == maximumInstance.GetGeneratedItemCount() );

        test.SetFilterType( BEHAVETREE::ENVQUERYFILTER_MINIMUM );
        test.SetMinValue( BEHAVETREE::CEnvQueryFloatValue( 100.0f ) );
        BEHAVETREE::CEnvQueryDefinition minimum = MakeQuery( MakeGridGenerator(), test );
        BEHAVETREE::CEnvQueryInstance minimumInstance( minimum, world, 1 );
        ASSERT_TRUE( minimumInstance.Run() );
        ASSERT_TRUE( 8 == minimumInstance.GetResults().size() );

        test.SetFilterType( BEHAVETREE::ENVQUERYFILTER_RANGE );
        test.SetMinValue( BEHAVETREE::CEnvQueryFloatValue( 50.0f ) );
        test.SetMaxValue( BEHAVETREE::CEnvQueryFloatValue( 120.0f ) );
        BEHAVETREE::CEnvQueryDefinition range = MakeQuery( MakeGridGenerator(), test );
        BEHAVETREE::CEnvQueryInstance rangeInstance( range, world, 1 );
        ASSERT_TRUE( rangeInstance.Run() );
        ASSERT_TRUE( 4 == rangeInstance.GetResults().size() );

        test.SetMinValue( BEHAVETREE::CEnvQueryFloatValue( 1000.0f ) );
        test.SetMaxValue( BEHAVETREE::CEnvQueryFloatValue( 2000.0f ) );
        BEHAVETREE::CEnvQueryDefinition none = MakeQuery( MakeGridGenerator(), test );
        BEHAVETREE::CEnvQueryInstance noneInstance( none, world, 1 );
        ASSERT_FALSE( noneInstance.Run() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test distance modes: three dimensional, planar, height and absolute height" )
    try
    {
        CTestEnvQueryWorld world;
        world.objectClassName = "Marker";
        world.objects.push_back( BEHAVETREE::CEnvQueryItem( MATH::TFloat32Vector3D( 30.0f, 40.0f, 120.0f ), 1 ) );
        world.objects.push_back( BEHAVETREE::CEnvQueryItem( MATH::TFloat32Vector3D( 30.0f, 40.0f, -120.0f ), 2 ) );
        BEHAVETREE::CEnvQueryGeneratorDefinition generator;
        generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_ACTORS_OF_CLASS );
        generator.SetClassName( "Marker" );

        const BEHAVETREE::TEnvQueryDistanceMode modes[ 4 ] = { BEHAVETREE::ENVQUERYDISTANCE_3D, BEHAVETREE::ENVQUERYDISTANCE_2D, BEHAVETREE::ENVQUERYDISTANCE_Z, BEHAVETREE::ENVQUERYDISTANCE_ABSOLUTE_Z };
        const Float32 expectedFirst[ 4 ] = { 130.0f, 50.0f, 120.0f, 120.0f };
        const Float32 expectedSecond[ 4 ] = { 130.0f, 50.0f, -120.0f, 120.0f };
        for ( int m=0; m<4; ++m )
        {
            // a score only test with a clamp that keeps the raw value readable as the score
            BEHAVETREE::CEnvQueryTestDefinition test = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_SCORE );
            test.SetDistanceMode( modes[ m ] );
            test.SetClampMinType( BEHAVETREE::ENVQUERYCLAMP_SPECIFIED );
            test.SetClampMin( -1000.0f );
            test.SetClampMaxType( BEHAVETREE::ENVQUERYCLAMP_SPECIFIED );
            test.SetClampMax( 1000.0f );
            test.SetScoringFactor( 2000.0f );
            BEHAVETREE::CEnvQueryDefinition query = MakeQuery( generator, test );
            BEHAVETREE::CEnvQueryInstance instance( query, world, 1 );
            ASSERT_TRUE( instance.Run() );
            ASSERT_TRUE( 2 == instance.GetResults().size() );
            for ( size_t i=0; i<2; ++i )
            {
                const Float32 expected = 1 == instance.GetResults()[ i ].GetObjectId() ? expectedFirst[ m ] : expectedSecond[ m ];
                // score = ( value + 1000 ) / 2000 * 2000
                ASSERT_TRUE( IsNear( expected + 1000.0f, instance.GetResults()[ i ].GetScore(), 0.05f ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scoring: the value is normalized over the items, linear gives far items the most" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryTestDefinition test = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_SCORE );
        BEHAVETREE::CEnvQueryDefinition query = MakeQuery( MakeGridGenerator(), test );
        BEHAVETREE::CEnvQueryInstance instance( query, world, 1 );
        ASSERT_TRUE( instance.Run() );
        ASSERT_TRUE( 9 == instance.GetResults().size() );
        // the results are sorted from the best score: the corners, then the edges, then the center
        ASSERT_TRUE( IsNear( 1.0f, instance.GetResults()[ 0 ].GetScore() ) );
        ASSERT_TRUE( IsNear( 1.0f, instance.GetResults()[ 3 ].GetScore() ) );
        ASSERT_TRUE( IsNear( 0.7071f, instance.GetResults()[ 4 ].GetScore() ) );
        ASSERT_TRUE( IsNear( 0.7071f, instance.GetResults()[ 7 ].GetScore() ) );
        ASSERT_TRUE( IsNear( 0.0f, instance.GetResults()[ 8 ].GetScore() ) );
        const BEHAVETREE::CEnvQueryItem* best = instance.GetBestItem();
        ASSERT_TRUE( GUCEF_NULL != best );
        ASSERT_TRUE( IsNear( 1.0f, best->GetScore() ) );
        for ( size_t i=1; i<instance.GetResults().size(); ++i )
            ASSERT_TRUE( instance.GetResults()[ i - 1 ].GetScore() >= instance.GetResults()[ i ].GetScore() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scoring: inverse linear, square, constant and the factor" )
    try
    {
        CTestEnvQueryWorld world;
        const BEHAVETREE::TEnvQueryScoringEquation equations[ 4 ] = { BEHAVETREE::ENVQUERYSCORING_INVERSE_LINEAR, BEHAVETREE::ENVQUERYSCORING_SQUARE, BEHAVETREE::ENVQUERYSCORING_CONSTANT, BEHAVETREE::ENVQUERYSCORING_LINEAR };
        const Float32 expectedCenter[ 4 ] = { 1.0f, 0.0f, 1.0f, 0.0f };
        const Float32 expectedEdge[ 4 ] = { 0.2929f, 0.5f, 1.0f, 0.7071f };
        for ( int e=0; e<4; ++e )
        {
            BEHAVETREE::CEnvQueryTestDefinition test = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_SCORE );
            test.SetScoringEquation( equations[ e ] );
            BEHAVETREE::CEnvQueryDefinition query = MakeQuery( MakeGridGenerator(), test );
            BEHAVETREE::CEnvQueryInstance instance( query, world, 1 );
            ASSERT_TRUE( instance.Run() );
            for ( size_t i=0; i<instance.GetResults().size(); ++i )
            {
                const BEHAVETREE::CEnvQueryItem& item = instance.GetResults()[ i ];
                if ( HasItemAt( instance.GetResults(), 0.0f, 0.0f, 0.0f ) && IsNear( 0.0f, item.GetLocation().GetLength() ) )
                    ASSERT_TRUE( IsNear( expectedCenter[ e ], item.GetScore() ) );
                if ( IsNear( 100.0f, item.GetLocation().GetLength(), 0.05f ) )
                    ASSERT_TRUE( IsNear( expectedEdge[ e ], item.GetScore() ) );
            }
        }

        BEHAVETREE::CEnvQueryTestDefinition doubled = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_SCORE );
        doubled.SetScoringFactor( 2.0f );
        BEHAVETREE::CEnvQueryDefinition doubledQuery = MakeQuery( MakeGridGenerator(), doubled );
        BEHAVETREE::CEnvQueryInstance doubledInstance( doubledQuery, world, 1 );
        ASSERT_TRUE( doubledInstance.Run() );
        ASSERT_TRUE( IsNear( 2.0f, doubledInstance.GetBestItem()->GetScore() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scoring: the scores of several tests are added" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryTestDefinition farTest = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_SCORE );
        BEHAVETREE::CEnvQueryTestDefinition nearTest = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_SCORE );
        nearTest.SetScoringEquation( BEHAVETREE::ENVQUERYSCORING_INVERSE_LINEAR );
        nearTest.SetScoringFactor( 3.0f );
        BEHAVETREE::CEnvQueryOptionDefinition option( MakeGridGenerator() );
        option.AddTest( farTest );
        option.AddTest( nearTest );
        BEHAVETREE::CEnvQueryDefinition query( "two tests" );
        query.AddOption( option );
        BEHAVETREE::CEnvQueryInstance instance( query, world, 1 );
        ASSERT_TRUE( instance.Run() );
        // the center scores 0 + 3, a corner scores 1 + 0
        ASSERT_TRUE( IsNear( 3.0f, instance.GetBestItem()->GetScore() ) );
        ASSERT_TRUE( IsNear( 0.0f, instance.GetBestItem()->GetLocation().GetLength() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scoring: clamps limit the value before it is normalized" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryTestDefinition specified = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_SCORE );
        specified.SetClampMinType( BEHAVETREE::ENVQUERYCLAMP_SPECIFIED );
        specified.SetClampMin( 0.0f );
        specified.SetClampMaxType( BEHAVETREE::ENVQUERYCLAMP_SPECIFIED );
        specified.SetClampMax( 100.0f );
        BEHAVETREE::CEnvQueryDefinition query = MakeQuery( MakeGridGenerator(), specified );
        BEHAVETREE::CEnvQueryInstance instance( query, world, 1 );
        ASSERT_TRUE( instance.Run() );
        UInt32 fullScores = 0;
        for ( size_t i=0; i<instance.GetResults().size(); ++i )
            if ( IsNear( 1.0f, instance.GetResults()[ i ].GetScore() ) )
                ++fullScores;
        ASSERT_TRUE( 8 == fullScores );

        BEHAVETREE::CEnvQueryTestDefinition threshold = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_FILTER_AND_SCORE );
        threshold.SetFilterType( BEHAVETREE::ENVQUERYFILTER_RANGE );
        threshold.SetMinValue( BEHAVETREE::CEnvQueryFloatValue( 50.0f ) );
        threshold.SetMaxValue( BEHAVETREE::CEnvQueryFloatValue( 150.0f ) );
        threshold.SetClampMinType( BEHAVETREE::ENVQUERYCLAMP_FILTER_THRESHOLD );
        threshold.SetClampMaxType( BEHAVETREE::ENVQUERYCLAMP_FILTER_THRESHOLD );
        BEHAVETREE::CEnvQueryDefinition thresholdQuery = MakeQuery( MakeGridGenerator(), threshold );
        BEHAVETREE::CEnvQueryInstance thresholdInstance( thresholdQuery, world, 1 );
        ASSERT_TRUE( thresholdInstance.Run() );
        ASSERT_TRUE( 8 == thresholdInstance.GetResults().size() );
        ASSERT_TRUE( IsNear( 0.9142f, thresholdInstance.GetResults()[ 0 ].GetScore() ) );
        ASSERT_TRUE( IsNear( 0.5f, thresholdInstance.GetResults()[ 7 ].GetScore() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test dot: the angle between the direction and the line from the context to the item" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryTestDefinition test = MakeTest( BEHAVETREE::ENVQUERYTEST_DOT, BEHAVETREE::ENVQUERYPURPOSE_FILTER );
        test.SetFilterType( BEHAVETREE::ENVQUERYFILTER_MINIMUM );
        test.SetMinValue( BEHAVETREE::CEnvQueryFloatValue( 0.5f ) );
        test.SetDirection( MATH::TFloat32Vector3D( 1.0f, 0.0f, 0.0f ) );
        BEHAVETREE::CEnvQueryDefinition query = MakeQuery( MakeGridGenerator(), test );
        BEHAVETREE::CEnvQueryInstance instance( query, world, 1 );
        ASSERT_TRUE( instance.Run() );
        ASSERT_TRUE( 3 == instance.GetResults().size() );
        for ( size_t i=0; i<instance.GetResults().size(); ++i )
            ASSERT_TRUE( instance.GetResults()[ i ].GetLocation().x > 50.0f );

        test.SetDotAbsolute( true );
        BEHAVETREE::CEnvQueryDefinition absolute = MakeQuery( MakeGridGenerator(), test );
        BEHAVETREE::CEnvQueryInstance absoluteInstance( absolute, world, 1 );
        ASSERT_TRUE( absoluteInstance.Run() );
        ASSERT_TRUE( 6 == absoluteInstance.GetResults().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test trace: filters on the world reporting a clear or a blocked line, or scores it" )
    try
    {
        CTestEnvQueryWorld world;
        world.traceBlockedFromX = 50.0f;
        BEHAVETREE::CEnvQueryTestDefinition test = MakeTest( BEHAVETREE::ENVQUERYTEST_TRACE, BEHAVETREE::ENVQUERYPURPOSE_FILTER );
        test.SetMatchValue( true );
        BEHAVETREE::CEnvQueryDefinition clear = MakeQuery( MakeGridGenerator(), test );
        BEHAVETREE::CEnvQueryInstance clearInstance( clear, world, 1 );
        ASSERT_TRUE( clearInstance.Run() );
        ASSERT_TRUE( 6 == clearInstance.GetResults().size() );
        for ( size_t i=0; i<clearInstance.GetResults().size(); ++i )
            ASSERT_TRUE( clearInstance.GetResults()[ i ].GetLocation().x < 50.0f );

        test.SetMatchValue( false );
        BEHAVETREE::CEnvQueryDefinition blocked = MakeQuery( MakeGridGenerator(), test );
        BEHAVETREE::CEnvQueryInstance blockedInstance( blocked, world, 1 );
        ASSERT_TRUE( blockedInstance.Run() );
        ASSERT_TRUE( 3 == blockedInstance.GetResults().size() );

        BEHAVETREE::CEnvQueryTestDefinition scored = MakeTest( BEHAVETREE::ENVQUERYTEST_TRACE, BEHAVETREE::ENVQUERYPURPOSE_SCORE );
        scored.SetScoringFactor( 4.0f );
        BEHAVETREE::CEnvQueryDefinition scoredQuery = MakeQuery( MakeGridGenerator(), scored );
        BEHAVETREE::CEnvQueryInstance scoredInstance( scoredQuery, world, 1 );
        ASSERT_TRUE( scoredInstance.Run() );
        ASSERT_TRUE( 9 == scoredInstance.GetResults().size() );
        ASSERT_TRUE( IsNear( 4.0f, scoredInstance.GetResults()[ 0 ].GetScore() ) );
        ASSERT_TRUE( IsNear( 0.0f, scoredInstance.GetResults()[ 8 ].GetScore() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test pathfinding: a path that exists, or its length with the world giving the length" )
    try
    {
        CTestEnvQueryWorld world;
        world.noPathFromY = 50.0f;
        BEHAVETREE::CEnvQueryTestDefinition exists = MakeTest( BEHAVETREE::ENVQUERYTEST_PATHFINDING, BEHAVETREE::ENVQUERYPURPOSE_FILTER );
        exists.SetPathMode( BEHAVETREE::ENVQUERYPATH_EXISTS );
        BEHAVETREE::CEnvQueryDefinition existsQuery = MakeQuery( MakeGridGenerator(), exists );
        BEHAVETREE::CEnvQueryInstance existsInstance( existsQuery, world, 1 );
        ASSERT_TRUE( existsInstance.Run() );
        ASSERT_TRUE( 6 == existsInstance.GetResults().size() );

        world.noPathFromY = 1.0e30f;
        BEHAVETREE::CEnvQueryTestDefinition length = MakeTest( BEHAVETREE::ENVQUERYTEST_PATHFINDING, BEHAVETREE::ENVQUERYPURPOSE_FILTER );
        length.SetPathMode( BEHAVETREE::ENVQUERYPATH_LENGTH );
        length.SetFilterType( BEHAVETREE::ENVQUERYFILTER_MAXIMUM );
        length.SetMaxValue( BEHAVETREE::CEnvQueryFloatValue( 200.0f ) );
        BEHAVETREE::CEnvQueryDefinition lengthQuery = MakeQuery( MakeGridGenerator(), length );
        BEHAVETREE::CEnvQueryInstance lengthInstance( lengthQuery, world, 1 );
        ASSERT_TRUE( lengthInstance.Run() );
        ASSERT_TRUE( 5 == lengthInstance.GetResults().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parameters: a named value comes from the definition and the instance can override it" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryGeneratorDefinition generator;
        generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_ON_CIRCLE );
        generator.SetCircleRadius( BEHAVETREE::CEnvQueryFloatValue( 100.0f, "radius" ) );
        generator.SetNumberOfPoints( 4 );
        BEHAVETREE::CEnvQueryDefinition query = MakeQuery( generator );

        BEHAVETREE::CEnvQueryInstance plain( query, world, 1 );
        ASSERT_TRUE( plain.Run() );
        ASSERT_TRUE( IsNear( 100.0f, plain.GetResults()[ 0 ].GetLocation().GetLength(), 0.05f ) );

        query.SetParameter( "radius", 200.0f );
        BEHAVETREE::CEnvQueryInstance fromDefinition( query, world, 1 );
        ASSERT_TRUE( fromDefinition.Run() );
        ASSERT_TRUE( IsNear( 200.0f, fromDefinition.GetResults()[ 0 ].GetLocation().GetLength(), 0.05f ) );

        BEHAVETREE::CEnvQueryInstance overridden( query, world, 1 );
        overridden.SetParameter( "radius", 500.0f );
        ASSERT_TRUE( overridden.Run() );
        ASSERT_TRUE( IsNear( 500.0f, overridden.GetResults()[ 0 ].GetLocation().GetLength(), 0.05f ) );
        ASSERT_TRUE( IsNear( 200.0f, query.GetParameters().find( "radius" )->second ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Options: the first option that gives items wins and the later options are not used" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryTestDefinition nothing = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_FILTER );
        nothing.SetFilterType( BEHAVETREE::ENVQUERYFILTER_MAXIMUM );
        nothing.SetMaxValue( BEHAVETREE::CEnvQueryFloatValue( -1.0f ) );
        BEHAVETREE::CEnvQueryOptionDefinition first( MakeGridGenerator() );
        first.AddTest( nothing );
        BEHAVETREE::CEnvQueryGeneratorDefinition here;
        here.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_CURRENT_LOCATION );
        BEHAVETREE::CEnvQueryOptionDefinition second( here );
        BEHAVETREE::CEnvQueryOptionDefinition third( MakeGridGenerator() );

        BEHAVETREE::CEnvQueryDefinition query( "options" );
        query.AddOption( first );
        query.AddOption( second );
        query.AddOption( third );
        BEHAVETREE::CEnvQueryInstance instance( query, world, 1 );
        ASSERT_TRUE( instance.Run() );
        ASSERT_TRUE( 1 == instance.GetSelectedOption() );
        ASSERT_TRUE( 1 == instance.GetResults().size() );
        ASSERT_TRUE( 1 == instance.GetGeneratedItemCount() );

        BEHAVETREE::CEnvQueryDefinition failing( "failing" );
        failing.AddOption( first );
        BEHAVETREE::CEnvQueryInstance failingInstance( failing, world, 1 );
        ASSERT_FALSE( failingInstance.Run() );
        ASSERT_TRUE( -1 == failingInstance.GetSelectedOption() );
        ASSERT_TRUE( GUCEF_NULL == failingInstance.GetBestItem() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Run mode: single best, single random and random best of a share of the items" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryTestDefinition test = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_SCORE );

        BEHAVETREE::CEnvQueryDefinition best = MakeQuery( MakeGridGenerator(), test );
        best.SetRunMode( BEHAVETREE::ENVQUERYRUN_SINGLE_BEST_ITEM );
        BEHAVETREE::CEnvQueryInstance bestInstance( best, world, 1 );
        ASSERT_TRUE( bestInstance.Run() );
        ASSERT_TRUE( 1 == bestInstance.GetResults().size() );
        ASSERT_TRUE( IsNear( 1.0f, bestInstance.GetResults()[ 0 ].GetScore() ) );

        const BEHAVETREE::TEnvQueryRunMode shares[ 2 ] = { BEHAVETREE::ENVQUERYRUN_RANDOM_BEST_5_PERCENT, BEHAVETREE::ENVQUERYRUN_RANDOM_BEST_25_PERCENT };
        for ( int s=0; s<2; ++s )
        {
            BEHAVETREE::CEnvQueryDefinition share = MakeQuery( MakeGridGenerator(), test );
            share.SetRunMode( shares[ s ] );
            for ( UInt64 seed=1; seed<=10; ++seed )
            {
                BEHAVETREE::CEnvQueryInstance shareInstance( share, world, seed );
                ASSERT_TRUE( shareInstance.Run() );
                ASSERT_TRUE( 1 == shareInstance.GetResults().size() );
                ASSERT_TRUE( IsNear( 1.0f, shareInstance.GetResults()[ 0 ].GetScore() ) );
            }
        }

        BEHAVETREE::CEnvQueryDefinition random = MakeQuery( MakeGridGenerator(), test );
        random.SetRunMode( BEHAVETREE::ENVQUERYRUN_SINGLE_RANDOM_ITEM );
        GUCEF::vector< Float32 > scores;
        for ( UInt64 seed=1; seed<=20; ++seed )
        {
            BEHAVETREE::CEnvQueryInstance first( random, world, seed );
            BEHAVETREE::CEnvQueryInstance second( random, world, seed );
            ASSERT_TRUE( first.Run() && second.Run() );
            ASSERT_TRUE( 1 == first.GetResults().size() );
            ASSERT_TRUE( IsNear( first.GetResults()[ 0 ].GetScore(), second.GetResults()[ 0 ].GetScore() ) );
            ASSERT_TRUE( first.GetResults()[ 0 ].GetLocation() == second.GetResults()[ 0 ].GetLocation() );
            scores.push_back( first.GetResults()[ 0 ].GetScore() );
        }
        bool isDifferent = false;
        for ( size_t i=1; i<scores.size(); ++i )
            if ( !IsNear( scores[ 0 ], scores[ i ] ) )
                isDifferent = true;
        ASSERT_TRUE( isDifferent );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Value: a float value that is named uses the parameter and falls back on its own value" )
    try
    {
        BEHAVETREE::CEnvQueryFloatValue plain( 3.0f );
        BEHAVETREE::CEnvQueryFloatValue::TParameterMap parameters;
        ASSERT_TRUE( IsNear( 3.0f, plain.Resolve( parameters ) ) );
        parameters[ "other" ] = 9.0f;
        ASSERT_TRUE( IsNear( 3.0f, plain.Resolve( parameters ) ) );

        BEHAVETREE::CEnvQueryFloatValue named( 3.0f, "size" );
        ASSERT_TRUE( IsNear( 3.0f, named.Resolve( parameters ) ) );
        parameters[ "size" ] = 7.0f;
        ASSERT_TRUE( IsNear( 7.0f, named.Resolve( parameters ) ) );

        CORE::CDataNode node( "holder" );
        ASSERT_TRUE( named.Write( node, "size", 0.0f ) );
        BEHAVETREE::CEnvQueryFloatValue read;
        read.Read( node, "size", 0.0f );
        ASSERT_TRUE( named == read );

        CORE::CDataNode empty( "holder" );
        ASSERT_TRUE( plain.Write( empty, "size", 3.0f ) );
        BEHAVETREE::CEnvQueryFloatValue defaulted;
        defaulted.Read( empty, "size", 3.0f );
        ASSERT_TRUE( plain == defaulted );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: a query without options or an actors of class generator without a class is invalid" )
    try
    {
        BEHAVETREE::CEnvQueryDefinition query( "empty" );
        CORE::CString problem;
        ASSERT_FALSE( query.Validate( problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        CORE::CDataNode node;
        ASSERT_FALSE( query.SaveConfig( node ) );

        BEHAVETREE::CEnvQueryGeneratorDefinition generator;
        generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_ACTORS_OF_CLASS );
        query.AddOption( BEHAVETREE::CEnvQueryOptionDefinition( generator ) );
        ASSERT_FALSE( query.Validate( problem ) );

        ASSERT_TRUE( BuildQuery().Validate( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: every member of a query survives a data node round trip" )
    try
    {
        const BEHAVETREE::CEnvQueryDefinition query = BuildQuery();
        CORE::CDataNode document;
        ASSERT_TRUE( query.SaveConfig( document ) );
        BEHAVETREE::CEnvQueryDefinition loaded;
        ASSERT_TRUE( loaded.LoadConfig( document ) );
        ASSERT_TRUE( query == loaded );
        ASSERT_TRUE( 2 == loaded.GetOptions().size() );
        ASSERT_TRUE( 2 == loaded.GetOptions()[ 0 ].GetTests().size() );
        ASSERT_TRUE( BEHAVETREE::ENVQUERYRUN_RANDOM_BEST_25_PERCENT == loaded.GetRunMode() );
        ASSERT_TRUE( loaded.GetOptions()[ 0 ].GetGenerator().GetOuterRadius().GetParameterName() == "reach" );
        ASSERT_TRUE( loaded.GetOptions()[ 0 ].GetTests()[ 1 ].GetDirection() == MATH::TFloat32Vector3D( 0.0f, 1.0f, 0.0f ) );
        ASSERT_TRUE( loaded.GetOptions()[ 1 ].GetGenerator().GetClassName() == "Enemy" );
        ASSERT_TRUE( IsNear( 450.0f, loaded.GetParameters().find( "reach" )->second ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: a document that cannot be read leaves the query as it was, a newer version is read" )
    try
    {
        const BEHAVETREE::CEnvQueryDefinition original = BuildQuery();
        BEHAVETREE::CEnvQueryDefinition query = original;

        CORE::CDataNode wrongFormat;
        wrongFormat.SetAttribute( "format", "gupbt" );
        ASSERT_FALSE( query.LoadConfig( wrongFormat ) );
        ASSERT_TRUE( original == query );

        CORE::CDataNode unknownGenerator( "document" );
        unknownGenerator.SetAttribute( "format", "gupeqs" );
        CORE::CDataNode* options = unknownGenerator.AddChild( "options", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* option = options->AddChild( "option", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* generator = option->AddChild( "generator", GUCEF_DATATYPE_OBJECT );
        generator->SetAttribute( "type", "hexagons" );
        ASSERT_FALSE( query.LoadConfig( unknownGenerator ) );
        ASSERT_TRUE( original == query );

        CORE::CDataNode future( "document" );
        future.SetAttribute( "format", "gupeqs" );
        future.SetAttribute( "version", (UInt32) 6 );
        future.SetAttribute( "somethingNew", "value" );
        options = future.AddChild( "options", GUCEF_DATATYPE_ARRAY );
        option = options->AddChild( "option", GUCEF_DATATYPE_OBJECT );
        generator = option->AddChild( "generator", GUCEF_DATATYPE_OBJECT );
        generator->SetAttribute( "type", "currentLocation" );
        generator->SetAttribute( "somethingElse", "value" );
        BEHAVETREE::CEnvQueryDefinition loaded;
        ASSERT_TRUE( loaded.LoadConfig( future ) );
        ASSERT_TRUE( 1 == loaded.GetOptions().size() );
        ASSERT_TRUE( BEHAVETREE::ENVQUERYGENERATOR_CURRENT_LOCATION == loaded.GetOptions()[ 0 ].GetGenerator().GetGeneratorType() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition file: named <name>.gupeqs.<codec>, round trip through the binary codec and the json text form" )
    try
    {
        ASSERT_TRUE( "flank.gupeqs.json" == BEHAVETREE::CEnvQueryDefinition::MakeFileName( "flank" ) );
        ASSERT_TRUE( "flank.gupeqs.dnc" == BEHAVETREE::CEnvQueryDefinition::MakeFileName( "flank", "dnc" ) );
        BEHAVETREE::CEnvQueryDefinition missing;
        ASSERT_FALSE( missing.LoadFromFile( TempFileName( "gucefBEHAVETREE_test_missing.gupeqs.dnc" ) ) );
        ASSERT_FALSE( missing.LoadFromFile( TempFileName( "gucefBEHAVETREE_test_missing.gupeqs.nosuchcodec" ) ) );

        ASSERT_TRUE( EnsureJsonCodec() );
        const BEHAVETREE::CEnvQueryDefinition query = BuildQuery();
        const char* const codecs[ 2 ] = { "dnc", "json" };
        for ( int c=0; c<2; ++c )
        {
            BEHAVETREE::CEnvQueryDefinition loaded;
            ASSERT_TRUE( RoundTripThroughFile( query, TempFileName( BEHAVETREE::CEnvQueryDefinition::MakeFileName( "gucefBEHAVETREE_test_eqs", codecs[ c ] ) ), loaded ) );
            ASSERT_TRUE( query == loaded );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Query: a query loaded from a document gives the same result as the one that was built" )
    try
    {
        ASSERT_TRUE( EnsureJsonCodec() );
        CTestEnvQueryWorld world;
        BEHAVETREE::CEnvQueryTestDefinition test = MakeTest( BEHAVETREE::ENVQUERYTEST_DISTANCE, BEHAVETREE::ENVQUERYPURPOSE_FILTER_AND_SCORE );
        test.SetMinValue( BEHAVETREE::CEnvQueryFloatValue( 50.0f ) );
        test.SetMaxValue( BEHAVETREE::CEnvQueryFloatValue( 150.0f ) );
        BEHAVETREE::CEnvQueryDefinition built = MakeQuery( MakeGridGenerator(), test );
        BEHAVETREE::CEnvQueryDefinition loaded;
        ASSERT_TRUE( RoundTripThroughFile( built, TempFileName( BEHAVETREE::CEnvQueryDefinition::MakeFileName( "gucefBEHAVETREE_test_eqs_run" ) ), loaded ) );
        BEHAVETREE::CEnvQueryInstance first( built, world, 1 );
        BEHAVETREE::CEnvQueryInstance second( loaded, world, 1 );
        ASSERT_TRUE( first.Run() && second.Run() );
        ASSERT_TRUE( 8 == first.GetResults().size() );
        ASSERT_TRUE( first.GetResults().size() == second.GetResults().size() );
        for ( size_t i=0; i<first.GetResults().size() && i<second.GetResults().size(); ++i )
        {
            ASSERT_TRUE( first.GetResults()[ i ].GetLocation() == second.GetResults()[ i ].GetLocation() );
            ASSERT_TRUE( IsNear( first.GetResults()[ i ].GetScore(), second.GetResults()[ i ].GetScore() ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Environment query task and service: a tree stores the best item in its key, a query that finds nothing fails and clears the key" )
    try
    {
        CTestEnvQueryWorld world;
        BEHAVETREE::CBehaveEnvQueryTask queries( world, 1 );
        BEHAVETREE::CBehaveEnvQueryService service( queries );
        BEHAVETREE::CEnvQueryDefinition ring = BuildQuery();
        ASSERT_TRUE( queries.RegisterQuery( ring ) );
        ASSERT_FALSE( queries.RegisterQuery( BEHAVETREE::CEnvQueryDefinition() ) );

        BEHAVETREE::CBlackboardDefinition keys( "keys" );
        keys.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Goal", BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR ) );
        keys.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Reach", BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT ) );
        CTestTreeRig rig( keys );
        ASSERT_TRUE( rig.tasks.RegisterTask( BEHAVETREE::CBehaveEnvQueryTask::QueryClass, &queries ) );
        ASSERT_TRUE( rig.tasks.RegisterService( BEHAVETREE::CBehaveEnvQueryTask::QueryClass, &service ) );

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr task = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_EXTERNAL, "query" );
        task->SetClassName( BEHAVETREE::CBehaveEnvQueryTask::QueryClass );
        CORE::CDataNode parameters( "parameters" );
        parameters.SetAttribute( "query", CORE::CString( "flank" ) );
        parameters.SetAttribute( "key", CORE::CString( "Goal" ) );
        parameters.SetAttribute( "clearOnFailure", true );
        parameters.AddChild( "queryParameters" )->SetAttribute( "reach", 300.0f );
        parameters.AddChild( "queryParameterKeys" )->SetAttribute( "reach", CORE::CString( "Reach" ) );
        task->SetParameters( parameters );
        BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition( "query" ) );
        tree->SetRoot( task );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( rig.blackboard.GetValue( "Goal" )->IsSet() );
        const Float32 distance = rig.blackboard.GetValue( "Goal" )->GetVector().GetLength();
        ASSERT_TRUE( distance <= 301.0f );

        // the value of the key replaces the number: no item lies within the reach
        ASSERT_TRUE( rig.blackboard.SetFloat( "Reach", 1.0f ) );
        BEHAVETREE::CBehaviorTreeInstance second( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == second.Update( 0.1f ) );
        ASSERT_FALSE( rig.blackboard.GetValue( "Goal" )->IsSet() );

        // the service runs the query when its node starts
        ASSERT_TRUE( rig.blackboard.SetFloat( "Reach", 300.0f ) );
        BEHAVETREE::CBehaviorTreeServiceDefinition definition;
        definition.SetClassName( BEHAVETREE::CBehaveEnvQueryTask::QueryClass );
        definition.SetInterval( 1.0f );
        definition.SetParameters( parameters );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr wait = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_WAIT, "wait" );
        wait->SetParameter( "waitTime", 5.0f );
        wait->AddService( definition );
        BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr serviceTree( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition( "service" ) );
        serviceTree->SetRoot( wait );
        BEHAVETREE::CBehaviorTreeInstance third( serviceTree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == third.Update( 0.1f ) );
        ASSERT_TRUE( rig.blackboard.GetValue( "Goal" )->IsSet() );
        ASSERT_TRUE( queries.UnregisterQuery( "flank" ) );
        ASSERT_FALSE( queries.UnregisterQuery( "flank" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/


void
PerformBehaveEnvQueryTests( void )
{
    GUCEF::PerformBehaveEnvQueryTests();
}
