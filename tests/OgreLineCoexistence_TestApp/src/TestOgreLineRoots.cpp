/*
 *  OgreLineCoexistence_TestApp: Test application for Ogre 1.x and OgreNext in one process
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

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "OgreLineCoexistenceTestSupport.h"
#include "OgreLineProbe.h"
#include "TestOgreLineRoots.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Makes both Roots in the given order, checks them, and destroys them in the given order, checking what is left after the first goes */
void
RunRootOrder( bool makeOgre1xFirst, bool destroyOgre1xFirst )
{GUCEF_TRACE;

    const EOgreLine makeFirst = makeOgre1xFirst ? OGRELINE_OGRE1X : OGRELINE_OGRENEXT;
    const EOgreLine makeSecond = makeOgre1xFirst ? OGRELINE_OGRENEXT : OGRELINE_OGRE1X;
    const EOgreLine destroyFirst = destroyOgre1xFirst ? OGRELINE_OGRE1X : OGRELINE_OGRENEXT;
    const EOgreLine destroyLast = destroyOgre1xFirst ? OGRELINE_OGRENEXT : OGRELINE_OGRE1X;

    ASSERT_TRUE( LoadOgreLine( makeFirst ) );
    ASSERT_TRUE( LoadOgreLine( makeSecond ) );

    COgreLineProbe ogre1x( OGRELINE_OGRE1X );
    COgreLineProbe ogreNext( OGRELINE_OGRENEXT );
    ASSERT_TRUE( ogre1x.Attach() );
    ASSERT_TRUE( ogreNext.Attach() );
    COgreLineProbe& firstGone = OGRELINE_OGRE1X == destroyFirst ? ogre1x : ogreNext;
    COgreLineProbe& lastGone = OGRELINE_OGRE1X == destroyLast ? ogre1x : ogreNext;

    // both Roots are there and they are two objects
    ASSERT_TRUE( GUCEF_NULL != ogre1x.GetRoot() );
    ASSERT_TRUE( GUCEF_NULL != ogreNext.GetRoot() );
    ASSERT_TRUE( ogre1x.GetRoot() != ogreNext.GetRoot() );

    // the singletons of a line are the ones of the namespace of the line: the library of the other line has no entry with that name
    ASSERT_TRUE( ogre1x.HasSymbol( ogre1x.MangleName( "Root", "getSingletonPtr", "v" ) ) );
    ASSERT_TRUE( ogreNext.HasSymbol( ogreNext.MangleName( "Root", "getSingletonPtr", "v" ) ) );
    ASSERT_FALSE( ogre1x.HasSymbol( ogreNext.MangleName( "Root", "getSingletonPtr", "v" ) ) );
    ASSERT_FALSE( ogreNext.HasSymbol( ogre1x.MangleName( "Root", "getSingletonPtr", "v" ) ) );

    // the first Root to go does not take the other one along
    void* lastRoot = lastGone.GetRoot();
    firstGone.Detach();
    ASSERT_TRUE( UnloadOgreLine( destroyFirst ) );
    ASSERT_TRUE( lastRoot == lastGone.GetRoot() );
    ASSERT_TRUE( firstGone.Attach() );
    ASSERT_TRUE( GUCEF_NULL == firstGone.GetRoot() );
    ASSERT_TRUE( GUCEF_NULL != lastGone.GetMeshManager() );

    firstGone.Detach();
    lastGone.Detach();
    ASSERT_TRUE( UnloadOgreLine( destroyLast ) );
    ASSERT_TRUE( lastGone.Attach() );
    ASSERT_TRUE( GUCEF_NULL == lastGone.GetRoot() );
}

}

/*-------------------------------------------------------------------------*/

void
PerformRootTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreLineCoexistence.Roots" );

    GUCEF_TESTFW_TESTCASE( "T1 Roots: the Roots of Ogre 1.x and OgreNext are made and destroyed in all four orders, and the singletons answer for their own line only" )
        try
        {
            RunRootOrder( true, true );
            RunRootOrder( true, false );
            RunRootOrder( false, true );
            RunRootOrder( false, false );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
