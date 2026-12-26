/*
 *  gucefVECTORGFX_TestApp: Tests of the viewport, the spatial index and the hit tests of a scene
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

#include "TestPixelHelpers.h"

#include "gucefVECTORGFX.h"

#include "TestSceneIndex.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::VECTORGFX;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSceneIndexTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.SceneIndex" );

    GUCEF_TESTFW_TESTCASE( "Scene: the index finds what a search through all finds" )
    try
    {
        TestPixels::CRandom random( 5 );
        CSceneIndex index;
        GUCEF::map< UInt64, CSceneRect > rects;
        for ( UInt32 i=0; i<3000; ++i )
        {
            const UInt64 id = 1 + random.Next() % 800;
            if ( random.Next() % 5 == 0 )
            {
                index.Remove( id );
                rects.erase( id );
                continue;
            }
            const CSceneRect rect = CSceneRect::Make( random.Range( -5000, 5000 ), random.Range( -5000, 5000 ), random.Range( 0, 300 ), random.Range( 0, 300 ) );
            index.Update( id, rect );
            rects[ id ] = rect;
        }
        ASSERT_TRUE( index.GetCount() == rects.size() );
        for ( UInt32 i=0; i<200; ++i )
        {
            const CSceneRect area = CSceneRect::Make( random.Range( -5000, 5000 ), random.Range( -5000, 5000 ), random.Range( 0, 2000 ), random.Range( 0, 2000 ) );
            GUCEF::vector< UInt64 > found;
            GUCEF::vector< UInt64 > expected;
            index.Query( area, found );
            for ( GUCEF::map< UInt64, CSceneRect >::const_iterator n = rects.begin(); n != rects.end(); ++n )
                if ( area.Intersects( (*n).second ) )
                    expected.push_back( (*n).first );
            ASSERT_TRUE( found == expected );
        }
        index.Clear();
        ASSERT_TRUE( 0 == index.GetCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
