/*
 *  animpluginOGRENEXT_TestApp: GUCEF test application for the animpluginOGRENEXT plugin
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

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGRELINE_H
#include "animpluginOGRE_ogreline.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGRELINE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGRELINE_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H
#include "animpluginOGRE_COgreSkeletonCodec.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H ? */

#include "TestOgreNextAnimNames.h"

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

/** Whether two types are the same type: a test of the aliases at run time, the check itself is made by the compiler */
template < typename A, typename B >
class SSameType { public: static bool Value( void ) { return false; } };

template < typename A >
class SSameType< A, A > { public: static bool Value( void ) { return true; } };

typedef PLUGINGLUE::OGRENEXTCOMMON::TOgreV1Skeleton    TSkeletonAlias;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreV1NamesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "animpluginOGRENEXT.Names" );

    GUCEF_TESTFW_TESTCASE( "Names: the line selector chooses Ogre-Next and the line macros carry its namespaces and names" )
        try
        {
            ASSERT_TRUE( 1 == GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT );
            ASSERT_TRUE( 0 == strcmp( "OgreNext", GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAME ) );
            ASSERT_TRUE( 0 == strcmp( "ogrenext-skeleton", GUCEF_ANIMPLUGINOGRE_SKELETON_CODEC_TYPE_NAME ) );
            ASSERT_TRUE( 0 == strcmp( "animpluginOGRENEXT", GUCEF_ANIMPLUGINOGRE_LINE_PLUGIN_NAME ) );
            ASSERT_TRUE( 0 == strcmp( "ogrenext-skeleton", ANIMPLUGINOGRENEXT::COgreSkeletonCodec::TypeName ) );
            ASSERT_TRUE( 0 == strcmp( "skeleton", ANIMPLUGINOGRENEXT::COgreSkeletonCodec::FileExtension ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Names: the names of the Ogre 1.x skeleton classes are the v1 classes of Ogre-Next, with the Old names for bones, nodes and the skeleton manager" )
        try
        {
            typedef PLUGINGLUE::OGRENEXTCOMMON::TOgreV1Bone             TBone;
            typedef PLUGINGLUE::OGRENEXTCOMMON::TOgreV1Node             TNode;
            typedef PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonManager  TManager;
            typedef PLUGINGLUE::OGRENEXTCOMMON::TOgreV1NodeAnimationTrack TTrack;
            typedef PLUGINGLUE::OGRENEXTCOMMON::TOgreV1NodeTrackList    TTrackList;

            ASSERT_TRUE( ( SSameType< TSkeletonAlias, Ogre::v1::Skeleton >::Value() ) );
            ASSERT_TRUE( ( SSameType< PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonSerializer, Ogre::v1::SkeletonSerializer >::Value() ) );
            ASSERT_TRUE( ( SSameType< PLUGINGLUE::OGRENEXTCOMMON::TOgreV1Animation, Ogre::v1::Animation >::Value() ) );
            ASSERT_TRUE( ( SSameType< PLUGINGLUE::OGRENEXTCOMMON::TOgreV1TransformKeyFrame, Ogre::v1::TransformKeyFrame >::Value() ) );
            ASSERT_TRUE( ( SSameType< TBone, Ogre::v1::OldBone >::Value() ) );
            ASSERT_TRUE( ( SSameType< TNode, Ogre::v1::OldNode >::Value() ) );
            ASSERT_TRUE( ( SSameType< TManager, Ogre::v1::OldSkeletonManager >::Value() ) );
            ASSERT_TRUE( ( SSameType< TTrack, Ogre::v1::OldNodeAnimationTrack >::Value() ) );
            ASSERT_TRUE( ( SSameType< TTrackList, Ogre::v1::Animation::OldNodeTrackList >::Value() ) );

            // the classes of the v2 skeleton are other types
            ASSERT_FALSE( ( SSameType< TSkeletonAlias, Ogre::SkeletonDef >::Value() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Names: the plugin namespace of the line reaches the same names, and the internal resource group is the one of Ogre-Next" )
        try
        {
            ASSERT_TRUE( ( SSameType< ANIMPLUGINOGRENEXT::OgreV1Names::TOgreV1Skeleton, Ogre::v1::Skeleton >::Value() ) );
            ASSERT_TRUE( ( SSameType< ANIMPLUGINOGRENEXT::OgreV1Names::TOgreV1Bone, Ogre::v1::OldBone >::Value() ) );
            ASSERT_TRUE( PLUGINGLUE::OGRENEXTCOMMON::GetOgreV1InternalResourceGroupName() == Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
            ASSERT_FALSE( PLUGINGLUE::OGRENEXTCOMMON::GetOgreV1InternalResourceGroupName().empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
