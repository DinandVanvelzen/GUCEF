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

#include "OgreFontManager.h"
#include "OgreOverlay.h"
#include "OgreOverlayManager.h"
#include "OgreOverlaySystem.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "TestOgreNextOverlay.h"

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

void
PerformOverlayTests( CEnvironment& env )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNext.Overlay" );

    GUCEF_TESTFW_TESTCASE( "T10: the overlay system constructs with the NULL render system, makes its managers and an overlay, and takes them away again" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        try
        {
            // The Root and the NULL render system of the start-up cases exist. No font is loaded: the FreeType path is
            // covered by the coexistence and GUI tests.
            Ogre::v1::OverlaySystem* overlaySystem = new Ogre::v1::OverlaySystem();
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != Ogre::v1::OverlayManager::getSingletonPtr() );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != Ogre::FontManager::getSingletonPtr() );

            Ogre::v1::Overlay* overlay = Ogre::v1::OverlayManager::getSingleton().create( "T10" );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != overlay );
            if ( GUCEF_NULL != overlay )
            {
                GUCEF_TESTFW_ASSERT_TRUE( "T10" == overlay->getName() );
            }

            // the overlay system goes before the Root, which a later case deletes
            delete overlaySystem;
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL == Ogre::v1::OverlayManager::getSingletonPtr() );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL == Ogre::FontManager::getSingletonPtr() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T10: " << e.getFullDescription().c_str() );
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
