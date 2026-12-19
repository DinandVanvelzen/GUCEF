/*
 *  pluginglueOGRE_TestApp: Tests of the LOD hysteresis listener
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

#include "OgreEntity.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLODHYSTERESISLISTENER_H
#include "pluginglueOGRE_CLodHysteresisListener.h"
#define GUCEF_PLUGINGLUE_OGRE_CLODHYSTERESISLISTENER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLODHYSTERESISLISTENER_H ? */

#include "TestLodHysteresis.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PLUGINGLUE::OGRE;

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

namespace {

bool
Near0( Float32 value )
{
    return fabsf( value ) < 1.0e-5f;
}

/** The LOD value of an object at a distance: the part of the screen that it covers falls with the square of the distance */
Ogre::Real
ValueAtDistance( Ogre::Real distance )
{
    return 4.0f / ( distance * distance );
}

/** What Ogre selects for a value when the values fall from level to level (the pixel count strategies): the level 'i' is shown while the value is above the start of the level 'i + 1' */
Ogre::ushort
SelectDescending( const Ogre::Real* values, Ogre::ushort count, Ogre::Real value )
{
    for ( Ogre::ushort i=0; i<count; ++i )
        if ( values[ i ] < value )
            return i > 0 ? (Ogre::ushort) ( i - 1 ) : (Ogre::ushort) 0;
    return (Ogre::ushort) ( count - 1 );
}

/** The same when the values grow from level to level (the distance strategy) */
Ogre::ushort
SelectAscending( const Ogre::Real* values, Ogre::ushort count, Ogre::Real value )
{
    for ( Ogre::ushort i=0; i<count; ++i )
        if ( values[ i ] > value )
            return i > 0 ? (Ogre::ushort) ( i - 1 ) : (Ogre::ushort) 0;
    return (Ogre::ushort) ( count - 1 );
}

/** Runs a sequence of distances through the listener, as an entity that is rendered every frame sees them; the levels shown */
GUCEF::vector< Ogre::ushort >
RunDistances( const CLodHysteresisListener& listener, const CORE::CString& mesh, const Ogre::Real* values, Ogre::ushort count, const Ogre::Real* distances, size_t distanceCount )
{
    GUCEF::vector< Ogre::ushort > shown;
    Ogre::ushort level = 0;
    for ( size_t d=0; d<distanceCount; ++d )
    {
        const Ogre::Real value = ValueAtDistance( distances[ d ] );
        level = listener.ResolveLevel( mesh, values, count, level, SelectDescending( values, count, value ), value );
        shown.push_back( level );
    }
    return shown;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformLodHysteresisTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.LodHysteresis" );

    // level 1 starts at the value 1 (a distance of 2), level 2 at the value 0.25 (a distance of 4)
    const Ogre::Real values[ 3 ] = { Ogre::Math::POS_INFINITY, 1.0f, 0.25f };

    GUCEF_TESTFW_TESTCASE( "LOD hysteresis: a mesh without hysteresis changes level where Ogre selects it" )
        try
        {
            CLodHysteresisListener listener;
            const Ogre::Real distances[ 6 ] = { 1.5f, 2.1f, 1.9f, 4.5f, 3.9f, 6.0f };
            const GUCEF::vector< Ogre::ushort > shown = RunDistances( listener, "Plain.mesh", values, 3, distances, 6 );
            const Ogre::ushort expected[ 6 ] = { 0, 1, 0, 2, 1, 2 };
            ASSERT_TRUE( 6 == shown.size() );
            for ( size_t i=0; i<shown.size() && i<6; ++i )
                ASSERT_TRUE( expected[ i ] == shown[ i ] );
            ASSERT_TRUE( Near0( listener.GetMeshHysteresis( "Plain.mesh" ) ) );
            ASSERT_TRUE( 0 == listener.GetMeshMinLod( "Plain.mesh" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LOD hysteresis: a switch to a simpler level waits for the hysteresis, a switch to a more detailed level does not" )
        try
        {
            CLodHysteresisListener listener;
            listener.SetMeshHysteresis( "Body.mesh", 0.2f );
            ASSERT_TRUE( Near0( listener.GetMeshHysteresis( "Body.mesh" ) - 0.2f ) );
            // the value falls below 1 at a distance of 2; with 0.2 the switch waits for the value 1 / 1.2, a distance of 2.19
            const Ogre::Real distances[ 9 ] = { 1.5f, 2.05f, 2.15f, 2.2f, 2.05f, 1.95f, 2.1f, 2.15f, 2.25f };
            const GUCEF::vector< Ogre::ushort > shown = RunDistances( listener, "Body.mesh", values, 3, distances, 9 );
            // 1.95: the value is above 1 and Ogre selects the level 0, at once; 2.1 and 2.15 wait again
            const Ogre::ushort expected[ 9 ] = { 0, 0, 0, 1, 1, 0, 0, 0, 1 };
            ASSERT_TRUE( 9 == shown.size() );
            for ( size_t i=0; i<shown.size() && i<9; ++i )
                ASSERT_TRUE( expected[ i ] == shown[ i ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LOD hysteresis: every level has its own hysteresis, and a jump over a level takes both boundaries into account" )
        try
        {
            CLodHysteresisListener listener;
            CLodHysteresisListener::TFloat32Vector perLevel;
            perLevel.push_back( 0.0f );
            perLevel.push_back( 0.2f );
            perLevel.push_back( 0.5f );
            listener.SetMeshLevelHysteresis( "Body.mesh", perLevel );
            ASSERT_TRUE( Near0( listener.GetLevelHysteresis( "Body.mesh", 2 ) - 0.5f ) );
            ASSERT_TRUE( Near0( listener.GetLevelHysteresis( "Body.mesh", 7 ) ) );

            // a distance of 4.5 (the value 0.1975) is past the start of level 2 (0.25) but not by a half: the level 1 stays
            const Ogre::Real near[ 3 ] = { 1.0f, 2.3f, 4.5f };
            GUCEF::vector< Ogre::ushort > shown = RunDistances( listener, "Body.mesh", values, 3, near, 3 );
            ASSERT_TRUE( 3 == shown.size() && 0 == shown[ 0 ] && 1 == shown[ 1 ] && 1 == shown[ 2 ] );
            // a distance of 5 (the value 0.16 is below 0.25 / 1.5) makes the level 2
            const Ogre::Real far[ 3 ] = { 1.0f, 2.3f, 5.0f };
            shown = RunDistances( listener, "Body.mesh", values, 3, far, 3 );
            ASSERT_TRUE( 3 == shown.size() && 2 == shown[ 2 ] );
            // from the level 0 at once to a distance of 20: both boundaries are passed by more than their hysteresis
            const Ogre::Real jump[ 2 ] = { 1.0f, 20.0f };
            shown = RunDistances( listener, "Body.mesh", values, 3, jump, 2 );
            ASSERT_TRUE( 2 == shown.size() && 2 == shown[ 1 ] );
            // another mesh has no hysteresis
            const Ogre::Real other[ 2 ] = { 1.0f, 4.5f };
            shown = RunDistances( listener, "Other.mesh", values, 3, other, 2 );
            ASSERT_TRUE( 2 == shown.size() && 2 == shown[ 1 ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LOD hysteresis: a strategy where larger values are simpler (distance) holds the level until the value is past the start by the hysteresis" )
        try
        {
            CLodHysteresisListener listener;
            listener.SetMeshHysteresis( "Far.mesh", 0.1f );
            const Ogre::Real distanceValues[ 3 ] = { 0.0f, 10.0f, 20.0f };
            Ogre::ushort level = 0;
            const Ogre::Real sequence[ 6 ] = { 5.0f, 10.5f, 10.9f, 11.2f, 9.0f, 21.5f };
            const Ogre::ushort expected[ 6 ] = { 0, 0, 0, 1, 0, 1 };
            for ( size_t i=0; i<6; ++i )
            {
                level = listener.ResolveLevel( "Far.mesh", distanceValues, 3, level, SelectAscending( distanceValues, 3, sequence[ i ] ), sequence[ i ] );
                ASSERT_TRUE( expected[ i ] == level );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LOD hysteresis: the document of a cooked mesh gives the hysteresis per level and the MinLod, another format is refused" )
        try
        {
            CLodHysteresisListener listener;
            CORE::CDataNode document( "meshlod", GUCEF_DATATYPE_OBJECT );
            document.SetAttribute( "format", "meshlod" );
            document.SetAttribute( "version", (UInt32) 1 );
            document.SetAttribute( "minLod", (UInt32) 2 );
            CORE::CDataNode* levels = document.AddChild( "levels", GUCEF_DATATYPE_ARRAY );
            CORE::CDataNode* first = levels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            first->SetAttribute( "lod", (UInt32) 1 );
            first->SetAttribute( "hysteresis", 0.2f );
            CORE::CDataNode* second = levels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            second->SetAttribute( "lod", (UInt32) 2 );
            second->SetAttribute( "hysteresis", 0.5f );
            ASSERT_TRUE( listener.SetMeshLodDocument( "Body.mesh", document ) );
            ASSERT_TRUE( 2 == listener.GetMeshMinLod( "Body.mesh" ) );
            ASSERT_TRUE( Near0( listener.GetLevelHysteresis( "Body.mesh", 1 ) - 0.2f ) && Near0( listener.GetLevelHysteresis( "Body.mesh", 2 ) - 0.5f ) );
            // the levels beyond the document have none
            ASSERT_TRUE( Near0( listener.GetLevelHysteresis( "Body.mesh", 3 ) ) );

            const Ogre::Real near[ 3 ] = { 1.0f, 2.3f, 4.5f };
            const GUCEF::vector< Ogre::ushort > shown = RunDistances( listener, "Body.mesh", values, 3, near, 3 );
            ASSERT_TRUE( 3 == shown.size() && 1 == shown[ 2 ] );

            document.SetAttribute( "version", (UInt32) 2 );
            ASSERT_FALSE( listener.SetMeshLodDocument( "Next.mesh", document ) );
            document.SetAttribute( "version", (UInt32) 1 );
            document.SetAttribute( "format", "other" );
            ASSERT_FALSE( listener.SetMeshLodDocument( "Next.mesh", document ) );
            ASSERT_TRUE( 0 == listener.GetMeshMinLod( "Next.mesh" ) );

            ASSERT_TRUE( listener.RemoveMeshHysteresis( "Body.mesh" ) );
            ASSERT_FALSE( listener.RemoveMeshHysteresis( "Body.mesh" ) );
            ASSERT_TRUE( 0 == listener.GetMeshMinLod( "Body.mesh" ) && Near0( listener.GetLevelHysteresis( "Body.mesh", 1 ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LOD hysteresis: events the listener cannot judge are left as they are and never queued" )
        try
        {
            CLodHysteresisListener listener;
            listener.SetMeshHysteresis( "Body.mesh", 0.2f );
            Ogre::EntityMeshLodChangedEvent evt;
            evt.entity = GUCEF_NULL;
            evt.camera = GUCEF_NULL;
            evt.lodValue = 0.5f;
            evt.previousLodIndex = 0;
            evt.newLodIndex = 2;
            ASSERT_FALSE( listener.prequeueEntityMeshLodChanged( evt ) );
            ASSERT_TRUE( 2 == evt.newLodIndex );

            // a level count that does not make sense, or a proposal that is not simpler, passes unchanged
            ASSERT_TRUE( 2 == listener.ResolveLevel( "Body.mesh", values, 1, 0, 2, 0.5f ) );
            ASSERT_TRUE( 2 == listener.ResolveLevel( "Body.mesh", GUCEF_NULL, 3, 0, 2, 0.5f ) );
            ASSERT_TRUE( 1 == listener.ResolveLevel( "Body.mesh", values, 3, 2, 1, 5.0f ) );
            ASSERT_TRUE( 3 == listener.ResolveLevel( "Body.mesh", values, 3, 0, 3, 5.0f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
