/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#include "OgreResourceGroupManager.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsCompute.h"
#include "Compositor/OgreCompositorManager2.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "TestOgreNextMedia.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const MediaGroupName = "OgreNextTestMedia";

/*-------------------------------------------------------------------------*/

void
PerformMediaTests( CEnvironment& env )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNext.Media" );

    GUCEF_TESTFW_TESTCASE( "T5: Materials/Common, Compositors and Compute of OgreNextMain parse from the VFS" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        GUCEF_TESTFW_SKIP_IF( !env.GetVfs().DirExists( "OgreNextMain/Compositors" ), "the data of OgreNextMain is not mounted" );
        try
        {

            Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
            groups.createResourceGroup( MediaGroupName );
            groups.addResourceLocation( "OgreNextMain/Materials/Common", env.GetArchiveType(), MediaGroupName, true );
            groups.addResourceLocation( "OgreNextMain/Compositors", env.GetArchiveType(), MediaGroupName, true );
            groups.addResourceLocation( "OgreNextMain/Compute", env.GetArchiveType(), MediaGroupName, true );
            groups.initialiseResourceGroup( MediaGroupName, false );

            Ogre::HlmsCompute* compute = env.GetRoot()->getHlmsManager()->getComputeHlms();
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != compute );
            if ( GUCEF_NULL != compute )
            {
                GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != compute->findComputeJobNoThrow( "Mipmap/GaussianBlurH" ) );
                GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != compute->findComputeJobNoThrow( "Compute/Tools/ClearUav" ) );
            }

            Ogre::CompositorManager2* compositors = env.GetRoot()->getCompositorManager2();
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != compositors );
            if ( GUCEF_NULL != compositors )
            {
                GUCEF_TESTFW_ASSERT_TRUE( compositors->hasNodeDefinition( "PbsMaterialsRenderingNode" ) );
                GUCEF_TESTFW_ASSERT_TRUE( compositors->hasWorkspaceDefinition( "PbsMaterialsWorkspace" ) );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T5: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/
