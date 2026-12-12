/*
 *  pluginglueOGRE_TestApp: Tests of the drawing of the scene look: exposure, height fog and tonemapping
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHeightFogSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#include "TestSupport.h"
#include "TestSceneLookRender.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSceneLookRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.SceneLookRender" );

    GUCEF_TESTFW_TESTCASE( "WS21c and WS21d placeholder: the scene look and its sub render states exist; the render tests of those sub work packages replace this case" )
        try
        {
            PLUGINGLUE::OGRE::CExposureSubRenderState exposure;
            PLUGINGLUE::OGRE::CHeightFogSubRenderState heightFog;
            ASSERT_TRUE( exposure.getType() == "GucefExposure" );
            ASSERT_TRUE( heightFog.getType() == "GucefHeightFog" );
            ASSERT_TRUE( exposure.getExecutionOrder() > heightFog.getExecutionOrder() );

            PLUGINGLUE::OGRE::CSceneLook look;
            ASSERT_FALSE( look.IsCreated() );
            ASSERT_TRUE( look.IsEnabled( PLUGINGLUE::OGRE::CSceneLook::FEATURE_EXPOSURE ) );
            PLUGINGLUE::OGRE::CSceneLookDefinition definition;
            CORE::CString problem;
            ASSERT_FALSE( look.Create( GUCEF_NULL, GUCEF_NULL, definition, "General", problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
