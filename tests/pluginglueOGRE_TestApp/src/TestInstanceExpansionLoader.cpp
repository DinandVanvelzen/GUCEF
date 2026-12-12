/*
 *  pluginglueOGRE_TestApp: Tests of the instance expansion loader (placeholder of the sub work package WS22h1)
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

#include "pluginglueOGRE_CInstanceExpansionLoader.h"
#include "gucefCORE.h"
#include "TestSupport.h"

#include "TestInstanceExpansionLoader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformInstanceExpansionLoaderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.InstanceExpansionLoader" );

    GUCEF_TESTFW_TESTCASE( "InstanceExpansionLoader (WS22h1): the instance expansion loader of the scaffolding holds no groups, managers or chunks" )
    try
    {
        PLUGINGLUE::OGRE::CInstanceExpansionLoader loader;
        ASSERT_TRUE( 0 == loader.GetStaticGeometryCount() );
        ASSERT_TRUE( 0 == loader.GetInstanceManagerCount() );
        ASSERT_TRUE( 0 == loader.GetChunkCount() );
        ASSERT_FALSE( loader.Finish() );
        ASSERT_TRUE( loader.GetProblem().HasSubstr( "not implemented yet" ) >= 0 );
        loader.Clear();
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
