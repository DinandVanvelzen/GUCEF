/*
 *  animpluginOGRENEXT_TestApp: tests of the GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#include "OgreCamera.h"
#include "OgreItem.h"
#include "OgreMesh2.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "Animation/OgreSkeletonAnimation.h"
#include "Animation/OgreSkeletonInstance.h"


#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H
#include "animpluginOGRENEXT_COgreNextCrowd.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H ? */

#include "TestOgreNextCrowdArticle.h"
#include "TestOgreNextCrowdStage.h"
#include "TestOgreNextCrowdPictures.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ANIMPLUGINOGRENEXT;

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

const char* CurrentRenderer = "";

/*-------------------------------------------------------------------------*/

CORE::CString
GetPictureName( const char* name )
{GUCEF_TRACE;

    return CORE::CString( "crowd_" ) + CurrentRenderer + "_" + name;
}

/*-------------------------------------------------------------------------*/

UInt32
AddSet( COgreNextCrowd& crowd, const CCrowdArticle& article )
{GUCEF_TRACE;

    CCrowdClipBaker baker( article.GetDefinition() );
    if ( !article.AddClips( baker ) )
        return COgreNextCrowd::None;
    CORE::CString problem;
    const UInt32 set = crowd.AddMeshSet( "article", COgreNextCrowd::TLevelVector( 1, COgreNextCrowdMesh::CLevel( article.GetMesh(), 0.0f ) ), COgreNextCrowd::TDatablockVector(), baker, problem );
    if ( COgreNextCrowd::None == set )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Crowd picture tests: " << problem );
    return set;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestSameAsSkeleton( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Crowd pictures: a character looks like an item with a skeleton, with its shadow" )
        try
        {
            const UInt32 size = 512;
            CCrowdArticle article;
            CCrowdStage stage( size, size );
            stage.Look( Ogre::Vector3( 0.0f, 0.9f, 0.0f ), 5.0f, 30.0f );
            ASSERT_TRUE( article.Create( 0, 0, 0 ) );
            stage.Draw();
            const Ogre::Image2 empty = stage.GetPicture();

            Ogre::Item* item = stage.GetSceneManager().createItem( article.GetMesh() );
            Ogre::SceneNode* node = stage.GetSceneManager().getRootSceneNode()->createChildSceneNode();
            node->attachObject( item );
            Ogre::SkeletonAnimation* animation = item->getSkeletonInstance()->getAnimation( "Stride" );
            animation->setEnabled( true );
            animation->setTime( 0.3f );
            stage.Draw();
            stage.Draw();
            stage.Save( GetPictureName( "skeleton" ) );
            const Ogre::Image2 expected = stage.GetPicture();
            const UInt32 drawn = stage.CountDifferent( empty, 8 );
            item->setVisible( false );

            COgreNextCrowd crowd( stage.GetSceneManager() );
            const UInt32 one = crowd.AddCharacter( AddSet( crowd, article ) );
            ASSERT_TRUE( crowd.Play( one, 1, 0.0f, 0.0f ) );
            crowd.SetClipTime( one, 0.3f );
            crowd.Update( 0.0f );
            stage.Draw();
            stage.Draw();
            stage.Save( GetPictureName( "character" ) );
            const UInt32 different = stage.CountDifferent( expected, 24 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Crowd picture tests: " << CurrentRenderer << ": " << different << " of " << drawn << " pixels of the character and its shadow differ from the skeleton" );
            ASSERT_TRUE( drawn > 10000 );
            ASSERT_TRUE( different * 100 < drawn );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Crowd picture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLooks( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Crowd pictures: tint, glow, dissolving, outline and shadow" )
        try
        {
            const UInt32 width = 1280, height = 512;
            CCrowdArticle article;
            CCrowdStage stage( width, height );
            stage.Look( Ogre::Vector3( 0.0f, 0.9f, 0.0f ), 7.0f, 25.0f );
            ASSERT_TRUE( article.Create( 0 ) );
            COgreNextCrowd crowd( stage.GetSceneManager() );
            const UInt32 set = AddSet( crowd, article );
            stage.Draw();
            const Ogre::Image2 empty = stage.GetPicture();

            UInt32 characters[ 6 ];
            for ( UInt32 c=0; c<6; ++c )
            {
                characters[ c ] = crowd.AddCharacter( set );
                crowd.SetTransform( characters[ c ], Ogre::Vector3( ( (Float32) c - 2.5f ) * 1.7f, 0.0f, 0.0f ), Ogre::Quaternion::IDENTITY );
                crowd.Play( characters[ c ], 1, 0.0f, 0.0f );
                crowd.SetClipTime( characters[ c ], 0.3f );
            }
            crowd.Update( 0.0f );
            stage.Draw();
            stage.Draw();
            const Ogre::Image2 plain = stage.GetPicture();
            const UInt32 drawn = stage.CountDifferent( empty, 8 );

            crowd.SetTint( characters[ 1 ], Ogre::ColourValue( 1.0f, 0.1f, 0.1f ), 1.0f );
            crowd.SetGlow( characters[ 2 ], Ogre::ColourValue( 0.1f, 1.0f, 0.2f ), 1.0f );
            crowd.SetDissolve( characters[ 3 ], 0.5f );
            crowd.SetOutline( characters[ 4 ], Ogre::ColourValue( 1.0f, 0.8f, 0.0f ), 0.004f );
            crowd.SetDissolve( characters[ 5 ], 1.0f );
            crowd.Update( 0.0f );
            stage.Draw();
            stage.Draw();
            stage.Save( GetPictureName( "looks" ) );

            // a sixth of the picture for each
            Float32 changes[ 6 ];
            for ( UInt32 c=0; c<6; ++c )
            {
                const UInt32 x0 = width / 2 + (UInt32) (Int32) ( ( (Float32) c - 2.5f ) * 170.0f ) - 60;
                changes[ c ] = stage.GetDifference( plain, x0, 60, x0 + 120, height - 60 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Crowd picture tests: " << CurrentRenderer << ": the picture of look " << c << " changed by " << changes[ c ] );
            }
            ASSERT_TRUE( changes[ 0 ] < 0.5f );
            for ( UInt32 c=1; c<6; ++c )
                ASSERT_TRUE( changes[ c ] > 1.0f );

            // back to what it was
            crowd.SetTint( characters[ 1 ], Ogre::ColourValue::White, 0.0f );
            crowd.SetGlow( characters[ 2 ], Ogre::ColourValue::Black, 0.0f );
            crowd.SetDissolve( characters[ 3 ], 0.0f );
            crowd.SetOutline( characters[ 4 ], Ogre::ColourValue::Black, 0.0f );
            crowd.SetDissolve( characters[ 5 ], 0.0f );
            crowd.Update( 0.0f );
            stage.Draw();
            stage.Draw();
            ASSERT_TRUE( stage.CountDifferent( plain, 2 ) * 1000 < drawn );

            // without shadows less of the ground is dark
            for ( UInt32 c=0; c<6; ++c )
                crowd.GetItem( characters[ c ] )->setCastShadows( false );
            stage.Draw();
            stage.Draw();
            const UInt32 shadow = stage.CountDifferent( plain, 8 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Crowd picture tests: " << CurrentRenderer << ": " << shadow << " pixels are in the shadows of " << drawn << " that are drawn" );
            ASSERT_TRUE( shadow * 10 > drawn );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Crowd picture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLevelChanges( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Crowd pictures: the levels of detail change without a visible jump" )
        try
        {
            const UInt32 width = 2560, height = 1440;
            CCrowdArticle article;
            CCrowdStage stage( width, height );
            ASSERT_TRUE( article.Create( 0 ) );
            COgreNextCrowd crowd( stage.GetSceneManager() );
            const UInt32 set = AddSet( crowd, article );
            const UInt32 one = crowd.AddCharacter( set );
            crowd.Play( one, 1, 0.0f, 0.0f );
            crowd.SetClipTime( one, 0.3f );
            crowd.Update( 0.0f );
            const Ogre::Item* item = crowd.GetItem( one );
            const Ogre::Vector3 at( 0.0f, 0.9f, 0.0f );
            for ( UInt32 l=1; l<CCrowdArticle::LevelCount; ++l )
            {
                // the distance of the change, to a millimetre
                Float32 nearDist = 2.0f, farDist = 400.0f;
                while ( farDist - nearDist > 0.001f )
                {
                    const Float32 middle = 0.5f * ( nearDist + farDist );
                    stage.Look( at, middle, 55.0f );
                    stage.Draw( false );
                    if ( item->getCurrentMeshLod() >= l )
                        farDist = middle;
                    else
                        nearDist = middle;
                }
                stage.Look( at, nearDist, 55.0f );
                stage.Draw();
                ASSERT_TRUE( item->getCurrentMeshLod() == l - 1 );
                stage.Save( GetPictureName( ( "level" + CORE::ToString( l ) + "_before" ).C_String() ) );
                const Ogre::Image2 before = stage.GetPicture();
                stage.Look( at, farDist, 55.0f );
                stage.Draw();
                ASSERT_TRUE( item->getCurrentMeshLod() == l );
                stage.Save( GetPictureName( ( "level" + CORE::ToString( l ) + "_after" ).C_String() ) );
                // the rectangle of the character
                const UInt32 half = (UInt32) ( 1.0f * (Float32) height / ( 2.0f * farDist * 0.364f ) );
                const UInt32 x0 = width / 2 - half, x1 = width / 2 + half, y0 = half > height / 2 ? 0 : height / 2 - half, y1 = half > height / 2 ? height : height / 2 + half;
                const Float32 change = stage.GetDifference( before, x0, y0, x1, y1 );
                // a fifteenth of a second of its walk for comparison
                const Ogre::Image2 after = stage.GetPicture();
                crowd.SetClipTime( one, 0.3f + 1.0f / 15.0f );
                crowd.Update( 0.0f );
                stage.Draw();
                const Float32 walk = stage.GetDifference( after, x0, y0, x1, y1 );
                crowd.SetClipTime( one, 0.3f );
                crowd.Update( 0.0f );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Crowd picture tests: " << CurrentRenderer << ": level " << l << " of " << CCrowdArticle::GetTriangleCount( article.GetMesh(), l ) << " triangles starts at " << farDist
                    << ", the character is " << ( 0.9f * (Float32) half ) << " pixels high; the change is " << change << " of 255, that of a fifteenth of a second of the walk is " << walk );
                ASSERT_TRUE( change < walk );
            }

            // near, middle and far in one picture
            for ( UInt32 c=0; c<400; ++c )
            {
                const UInt32 character = crowd.AddCharacter( set );
                crowd.SetTransform( character, Ogre::Vector3( ( (Float32) ( c % 20 ) - 9.5f ) * 2.0f, 0.0f, 10.0f - (Float32) ( c / 20 ) * 5.0f ), Ogre::Quaternion::IDENTITY );
                crowd.Play( character, c % 3, 1.0f, 0.0f );
            }
            crowd.SetVisible( one, false );
            crowd.Update( 0.3f );
            stage.GetCamera().setPosition( 0.0f, 6.0f, 20.0f );
            stage.GetCamera().lookAt( 0.0f, 0.0f, 0.0f );
            stage.Draw();
            stage.Save( GetPictureName( "ranges" ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Crowd picture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
RunCrowdPictureTests( const char* renderer )
{GUCEF_TRACE;

    CurrentRenderer = renderer;
    TestSameAsSkeleton();
    TestLooks();
    TestLevelChanges();
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextCrowdPictureTests( void )
{GUCEF_TRACE;

    RunOnCrowdRenderers( "Crowd pictures", &RunCrowdPictureTests );
}

/*-------------------------------------------------------------------------*/
