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

#include "OgreItem.h"
#include "OgreMesh2.h"
#include "OgreMeshManager2.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubItem.h"
#include "OgreSubMesh2.h"
#include "Animation/OgreBone.h"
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H
#include "animpluginOGRENEXT_COgreNextCrowd.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWD_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDSOCKETSOURCE_H
#include "animpluginOGRENEXT_COgreNextCrowdSocketSource.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDSOCKETSOURCE_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDSOCKETSOURCE_H ? */

#include "TestOgreNextAllocationCounter.h"
#include "TestOgreNextCrowdArticle.h"
#include "TestOgreNextCrowdStage.h"
#include "TestOgreNextCrowd.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ANIMATION;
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

typedef COgreNextCrowdMesh::CLevel  TLevel;

const Float32 Step = 1.0f / 60.0f;

/*-------------------------------------------------------------------------*/

bool
IsNear( Float32 a, Float32 b, Float32 tolerance )
{GUCEF_TRACE;

    if ( fabsf( a - b ) <= tolerance )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Crowd tests: " << a << " is not near " << b );
    return false;
}

/*-------------------------------------------------------------------------*/

/** A stage with a crowd of one mesh set of a test article */
class CCrowdRig
{
    public:

    explicit CCrowdRig( UInt32 size = 64, bool withShadows = true )
        : article()
        , stage( size, size, withShadows )
        , crowd( stage.GetSceneManager() )
        , set( COgreNextCrowd::None )
        , problem()
    {GUCEF_TRACE;

        if ( !article.Create( 0 ) )
            return;
        CCrowdClipBaker baker( article.GetDefinition() );
        if ( !article.AddClips( baker ) )
            return;
        COgreNextCrowd::TLevelVector levels( 1, TLevel( article.GetMesh(), 0.0f ) );
        set = crowd.AddMeshSet( "article", levels, COgreNextCrowd::TDatablockVector(), baker, problem );
        if ( COgreNextCrowd::None == set )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Crowd tests: " << problem );
    }

    CCrowdArticle article;
    CCrowdStage stage;
    COgreNextCrowd crowd;
    UInt32 set;
    CORE::CString problem;

    private:

    CCrowdRig( const CCrowdRig& src );              /**< not implemented */
    CCrowdRig& operator=( const CCrowdRig& src );   /**< not implemented */
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestBaker( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Crowd: clips are baked to frames that end where they start when looped" )
        try
        {
            CCrowdArticle article;
            ASSERT_TRUE( article.Create( 0 ) );
            CCrowdClipBaker baker( article.GetDefinition() );
            ASSERT_TRUE( article.AddClips( baker ) );
            ASSERT_TRUE( 3 == baker.GetClipCount() );
            ASSERT_TRUE( CCrowdArticle::BoneCount == baker.GetBoneCount() );
            ASSERT_TRUE( 1 == baker.FindClip( "Stride" ) );
            ASSERT_TRUE( -1 == baker.FindClip( "none" ) );
            UInt32 frames = 0;
            for ( UInt32 c=0; c<3; ++c )
            {
                const CCrowdClip& clip = baker.GetClip( c );
                ASSERT_TRUE( clip.GetFirstFrame() == frames );
                ASSERT_TRUE( IsNear( clip.GetDuration(), CCrowdArticle::GetClipDuration( c ), 1.0e-4f ) );
                ASSERT_TRUE( (Float32) clip.GetIntervalCount() >= clip.GetDuration() * 30.0f - 1.0e-3f );
                frames += clip.GetIntervalCount() + 1;
            }
            ASSERT_TRUE( frames == baker.GetFrameCount() );
            const CCrowdClip& stride = baker.GetClip( 1 );
            for ( UInt32 b=0; b<baker.GetBoneCount(); ++b )
            {
                Float32 first[ 12 ], last[ 12 ];
                baker.GetMatrix( (Float32) stride.GetFirstFrame(), b, first );
                baker.GetMatrix( (Float32) ( stride.GetFirstFrame() + stride.GetIntervalCount() ), b, last );
                for ( UInt32 v=0; v<12; ++v )
                    ASSERT_TRUE( IsNear( first[ v ], last[ v ], 1.0e-3f ) );
            }
            // a time past the end is one of the next cycle, or the end
            ASSERT_TRUE( IsNear( stride.GetClipTime( 2.25f ), 0.25f, 1.0e-4f ) );
            ASSERT_TRUE( IsNear( stride.GetClipTime( -0.25f ), 0.75f, 1.0e-4f ) );
            ASSERT_TRUE( IsNear( baker.GetClip( 2 ).GetClipTime( 5.0f ), 0.8f, 1.0e-4f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMesh( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Crowd: a mesh of several level meshes has their levels and the bounds of all poses" )
        try
        {
            CCrowdArticle nearArticle, farArticle, other;
            ASSERT_TRUE( nearArticle.Create( 0, 0, 0 ) && farArticle.Create( 0, 2, 2 ) && other.Create( 5, 2, 2 ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Crowd tests: the levels of the article have " << CCrowdArticle::GetTriangleCount( nearArticle.GetMesh(), 0 ) << " and " << CCrowdArticle::GetTriangleCount( farArticle.GetMesh(), 0 ) << " triangles" );
            CCrowdClipBaker baker( nearArticle.GetDefinition() );
            ASSERT_TRUE( nearArticle.AddClips( baker ) );
            COgreNextCrowdMesh::TLevelVector levels;
            levels.push_back( TLevel( nearArticle.GetMesh(), 1.0f ) );
            levels.push_back( TLevel( farArticle.GetMesh(), 0.01f ) );
            COgreNextCrowdMesh::TBoxVector boxes;
            CORE::CString problem;
            const Ogre::MeshPtr mesh = COgreNextCrowdMesh::Create( "crowdtest/levels", "General", levels, baker, boxes, problem );
            ASSERT_TRUE( !!mesh );
            ASSERT_TRUE( 2 == mesh->getSubMesh( 0 )->mVao[ Ogre::VpNormal ].size() );
            ASSERT_FALSE( mesh->hasSkeleton() );
            ASSERT_TRUE( boxes.size() == baker.GetBoneCount() );
            // the arms go forward and up in one clip
            const Ogre::Aabb bounds = mesh->getAabb();
            ASSERT_TRUE( bounds.getMaximum().z > 0.5f && bounds.getMaximum().z < 1.2f );
            ASSERT_TRUE( bounds.getMinimum().y > -0.3f && bounds.getMaximum().y < 2.2f );
            Ogre::MeshManager::getSingleton().remove( mesh );

            // another bind pose is refused
            levels[ 1 ] = TLevel( other.GetMesh(), 0.01f );
            ASSERT_FALSE( !!COgreNextCrowdMesh::Create( "crowdtest/refused", "General", levels, baker, boxes, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCharacters( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Crowd: characters come, go and come back in the place of others" )
        try
        {
            CCrowdRig rig;
            ASSERT_TRUE( COgreNextCrowd::None != rig.set );
            ASSERT_TRUE( COgreNextCrowd::None == rig.crowd.AddCharacter( 7 ) );
            ASSERT_TRUE( COgreNextCrowd::None == rig.crowd.AddCharacter( COgreNextCrowd::None ) );
            const UInt32 a = rig.crowd.AddCharacter( rig.set ), b = rig.crowd.AddCharacter( rig.set );
            ASSERT_TRUE( COgreNextCrowd::None != a && COgreNextCrowd::None != b && a != b );
            ASSERT_TRUE( 2 == rig.crowd.GetCharacterCount() );
            ASSERT_TRUE( rig.set == rig.crowd.GetMeshSet( a ) );
            const Ogre::Item* item = rig.crowd.GetItem( a );
            rig.crowd.SetDissolve( a, 0.5f );
            rig.crowd.SetVisible( a, false );
            rig.crowd.RemoveCharacter( a );
            ASSERT_FALSE( rig.crowd.IsCharacter( a ) );
            ASSERT_TRUE( rig.crowd.IsCharacter( b ) );
            ASSERT_FALSE( item->getVisible() );
            rig.crowd.RemoveCharacter( a );
            ASSERT_TRUE( 1 == rig.crowd.GetCharacterCount() );
            ASSERT_FALSE( rig.crowd.Play( a, 0 ) );
            ASSERT_TRUE( GUCEF_NULL == rig.crowd.GetSceneNode( a ) );
            const UInt32 c = rig.crowd.AddCharacter( rig.set );
            ASSERT_TRUE( c != a );
            ASSERT_TRUE( item == rig.crowd.GetItem( c ) );
            ASSERT_TRUE( item->getVisible() );
            ASSERT_TRUE( rig.crowd.GetItem( c )->getSubItem( 0 )->getDatablock() == rig.crowd.GetItem( b )->getSubItem( 0 )->getDatablock() );
            rig.crowd.Clear();
            ASSERT_FALSE( rig.crowd.IsCharacter( c ) );
            ASSERT_TRUE( 0 == rig.crowd.GetCharacterCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestClips( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Crowd: characters start at other parts of the cycle and go on in it when the clip changes" )
        try
        {
            CCrowdRig rig;
            UInt32 characters[ 16 ];
            for ( UInt32 c=0; c<16; ++c )
            {
                characters[ c ] = rig.crowd.AddCharacter( rig.set );
                ASSERT_TRUE( rig.crowd.Play( characters[ c ], 1, 1.0f, 0.2f ) );
            }
            for ( UInt32 a=0; a<16; ++a )
                for ( UInt32 b=0; b<a; ++b )
                    ASSERT_TRUE( fabsf( rig.crowd.GetClipTime( characters[ a ] ) - rig.crowd.GetClipTime( characters[ b ] ) ) > 0.02f );

            const UInt32 one = characters[ 0 ];
            for ( UInt32 f=0; f<30; ++f )
                rig.crowd.Update( Step );
            ASSERT_FALSE( rig.crowd.IsBlending( one ) );
            const Float32 part = rig.crowd.GetClipTime( one );      // of a clip of one second
            ASSERT_TRUE( rig.crowd.Play( one, 0, 1.0f, 0.2f ) );
            ASSERT_TRUE( IsNear( rig.crowd.GetClipTime( one ), part * 2.0f, 1.0e-3f ) );
            // the same clip again changes the speed only
            ASSERT_TRUE( rig.crowd.Play( one, 0, 0.0f, 0.2f ) );
            const Float32 time = rig.crowd.GetClipTime( one );
            rig.crowd.Update( Step );
            ASSERT_TRUE( IsNear( rig.crowd.GetClipTime( one ), time, 1.0e-5f ) );
            ASSERT_FALSE( rig.crowd.Play( one, 3 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Crowd: a clip that is not looped ends and stays at its end" )
        try
        {
            CCrowdRig rig;
            const UInt32 one = rig.crowd.AddCharacter( rig.set );
            ASSERT_TRUE( rig.crowd.Play( one, 2, 2.0f, 0.1f ) );
            ASSERT_TRUE( IsNear( rig.crowd.GetClipTime( one ), 0.0f, 1.0e-5f ) );
            for ( UInt32 f=0; f<20; ++f )
                rig.crowd.Update( Step );
            ASSERT_FALSE( rig.crowd.IsClipFinished( one ) );
            for ( UInt32 f=0; f<10; ++f )
                rig.crowd.Update( Step );
            ASSERT_TRUE( rig.crowd.IsClipFinished( one ) );
            ASSERT_TRUE( IsNear( rig.crowd.GetClipTime( one ), 0.8f, 1.0e-4f ) );
            // it can be played again
            ASSERT_TRUE( rig.crowd.Play( one, 2, 1.0f, 0.1f ) );
            ASSERT_FALSE( rig.crowd.IsClipFinished( one ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Crowd: no bone jumps when clips change, also during a blend" )
        try
        {
            CCrowdRig rig;
            const UInt32 one = rig.crowd.AddCharacter( rig.set );
            const UInt32 hand = 12;
            MATH::TFloat32Transform3D before, now;
            rig.crowd.Update( Step );
            ASSERT_TRUE( rig.crowd.GetBoneTransform( one, hand, before ) );
            Float32 longest = 0.0f, travelled = 0.0f;
            for ( UInt32 f=0; f<240; ++f )
            {
                if ( 20 == f )
                    ASSERT_TRUE( rig.crowd.Play( one, 1, 1.0f, 0.25f ) );
                if ( 25 == f )
                {
                    // waits for the end of the blend
                    ASSERT_TRUE( rig.crowd.Play( one, 2, 1.0f, 0.25f ) );
                    ASSERT_TRUE( 1 == rig.crowd.GetClip( one ) );
                }
                if ( 45 == f )
                    ASSERT_TRUE( 2 == rig.crowd.GetClip( one ) );
                if ( 120 == f )
                    ASSERT_TRUE( rig.crowd.Play( one, 0, 1.0f, 0.25f ) );
                rig.crowd.Update( Step );
                ASSERT_TRUE( rig.crowd.GetBoneTransform( one, hand, now ) );
                const Float32 x = now.position.x - before.position.x, y = now.position.y - before.position.y, z = now.position.z - before.position.z;
                const Float32 moved = sqrtf( x * x + y * y + z * z );
                longest = moved > longest ? moved : longest;
                travelled += moved;
                before = now;
            }
            // the clips themselves move the hand by up to 5 cm in a step
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Crowd tests: the hand moved by up to " << longest << " in a step and by " << travelled << " in all" );
            ASSERT_TRUE( longest < 0.07f );
            ASSERT_TRUE( travelled > 1.0f );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSockets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Crowd: bones and sockets are where the skeleton of OgreNext has them" )
        try
        {
            CCrowdRig rig;
            const UInt32 one = rig.crowd.AddCharacter( rig.set );
            Ogre::Item* item = rig.stage.GetSceneManager().createItem( rig.article.GetMesh() );
            Ogre::SceneNode* node = rig.stage.GetSceneManager().getRootSceneNode()->createChildSceneNode();
            node->attachObject( item );
            Ogre::SkeletonInstance* skeleton = item->getSkeletonInstance();
            ASSERT_TRUE( GUCEF_NULL != skeleton );
            Ogre::SkeletonAnimation* animation = skeleton->getAnimation( "Stride" );
            animation->setEnabled( true );

            ASSERT_TRUE( rig.crowd.Play( one, 1, 0.0f, 0.0f ) );
            for ( UInt32 t=0; t<10; ++t )
            {
                const Float32 time = (Float32) ( t * 3 ) / 30.0f;
                rig.crowd.SetClipTime( one, time );
                rig.crowd.Update( 0.0f );
                animation->setTime( time );
                rig.stage.Draw( false );
                for ( UInt32 b=0; b<CCrowdArticle::BoneCount; ++b )
                {
                    MATH::TFloat32Transform3D bone;
                    ASSERT_TRUE( rig.crowd.GetBoneTransform( one, b, bone ) );
                    Ogre::Matrix4 expected;
                    skeleton->getBone( b )->_getLocalSpaceTransform().store( &expected );
                    ASSERT_TRUE( IsNear( bone.position.x, expected[ 0 ][ 3 ], 4.0e-3f ) );
                    ASSERT_TRUE( IsNear( bone.position.y, expected[ 1 ][ 3 ], 4.0e-3f ) );
                    ASSERT_TRUE( IsNear( bone.position.z, expected[ 2 ][ 3 ], 4.0e-3f ) );
                }
            }

            CSocketSet sockets;
            CSocketSet::SSocket palm;
            palm.name = "palm";
            palm.bone = "bone12";
            sockets.SetSocket( palm );
            CSocketSet::SSocket ground;
            ground.name = "ground";
            sockets.SetSocket( ground );
            COgreNextCrowdSocketSource source;
            ASSERT_FALSE( source.Bind( rig.crowd, COgreNextCrowd::None, sockets ) );
            ASSERT_TRUE( source.Bind( rig.crowd, one, sockets ) );
            ASSERT_TRUE( 2 == source.GetSocketCount() );
            const Ogre::Quaternion turn( Ogre::Degree( 90.0f ), Ogre::Vector3::UNIT_Y );
            rig.crowd.SetTransform( one, Ogre::Vector3( 3.0f, 1.0f, -2.0f ), turn, 2.0f );
            MATH::TFloat32Transform3D bone;
            ASSERT_TRUE( rig.crowd.GetBoneTransform( one, 12, bone ) );
            const Ogre::Vector3 expected = Ogre::Vector3( 3.0f, 1.0f, -2.0f ) + turn * ( Ogre::Vector3( bone.position.x, bone.position.y, bone.position.z ) * 2.0f );
            MATH::TFloat32Vector3D position;
            MATH::TFloat32Quaternion orientation;
            ASSERT_TRUE( source.GetSocketWorldTransform( source.FindSocket( "palm" ), position, orientation ) );
            ASSERT_TRUE( IsNear( position.x, expected.x, 1.0e-4f ) && IsNear( position.y, expected.y, 1.0e-4f ) && IsNear( position.z, expected.z, 1.0e-4f ) );
            ASSERT_TRUE( source.GetSocketWorldTransform( source.FindSocket( "ground" ), position, orientation ) );
            ASSERT_TRUE( IsNear( position.x, 3.0f, 1.0e-4f ) && IsNear( position.y, 1.0f, 1.0e-4f ) && IsNear( position.z, -2.0f, 1.0e-4f ) );
            ASSERT_TRUE( source.MakeTarget().baseNode == rig.crowd.GetSceneNode( one ) );
            rig.crowd.RemoveCharacter( one );
            ASSERT_FALSE( source.IsBound() );
            ASSERT_FALSE( source.GetSocketWorldTransform( 0, position, orientation ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPick( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Crowd: a ray picks the nearest character by its posed limbs" )
        try
        {
            CCrowdRig rig;
            const UInt32 front = rig.crowd.AddCharacter( rig.set ), back = rig.crowd.AddCharacter( rig.set );
            rig.crowd.SetTransform( front, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Quaternion::IDENTITY );
            rig.crowd.SetTransform( back, Ogre::Vector3( 0.0f, 0.0f, -5.0f ), Ogre::Quaternion::IDENTITY, 2.0f );
            rig.crowd.Update( 0.0f );
            Float32 distance = 0.0f;
            const Ogre::Ray chest( Ogre::Vector3( 0.0f, 1.2f, 10.0f ), Ogre::Vector3::NEGATIVE_UNIT_Z );
            ASSERT_TRUE( front == rig.crowd.Pick( chest, distance ) );
            ASSERT_TRUE( IsNear( distance, 9.85f, 0.1f ) );
            // a direction twice as long halves the distance
            ASSERT_TRUE( front == rig.crowd.Pick( Ogre::Ray( chest.getOrigin(), chest.getDirection() * 2.0f ), distance ) );
            ASSERT_TRUE( IsNear( distance, 4.92f, 0.05f ) );
            rig.crowd.SetVisible( front, false );
            ASSERT_TRUE( back == rig.crowd.Pick( chest, distance ) );
            ASSERT_TRUE( distance > 14.0f && distance < 15.0f );
            rig.crowd.SetVisible( front, true );
            // above the first one is the second one, between the legs is nobody
            ASSERT_TRUE( back == rig.crowd.Pick( Ogre::Ray( Ogre::Vector3( 0.0f, 2.8f, 10.0f ), Ogre::Vector3::NEGATIVE_UNIT_Z ), distance ) );
            rig.crowd.SetVisible( back, false );
            ASSERT_TRUE( COgreNextCrowd::None == rig.crowd.Pick( Ogre::Ray( Ogre::Vector3( 0.0f, 0.2f, 10.0f ), Ogre::Vector3::NEGATIVE_UNIT_Z ), distance ) );
            ASSERT_TRUE( COgreNextCrowd::None == rig.crowd.Pick( Ogre::Ray( chest.getOrigin(), Ogre::Vector3::UNIT_Z ), distance ) );
            // where the hands reach in the middle of the clip is nothing at rest
            const Ogre::Ray reach( Ogre::Vector3( 0.0f, 1.55f, 0.55f ), Ogre::Vector3::UNIT_X );
            ASSERT_TRUE( COgreNextCrowd::None == rig.crowd.Pick( reach, distance ) );
            ASSERT_TRUE( rig.crowd.Play( front, 2, 0.0f, 0.0f ) );
            rig.crowd.SetClipTime( front, 0.4f );
            rig.crowd.Update( 0.0f );
            MATH::TFloat32Transform3D hand;
            ASSERT_TRUE( rig.crowd.GetBoneTransform( front, 12, hand ) );
            ASSERT_TRUE( front == rig.crowd.Pick( Ogre::Ray( Ogre::Vector3( 5.0f, hand.position.y, hand.position.z ), Ogre::Vector3::NEGATIVE_UNIT_X ), distance ) );
            ASSERT_TRUE( hand.position.z > 0.4f );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAllocations( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Crowd: a frame allocates nothing once the characters are there" )
        try
        {
            CCrowdRig rig( 128, false );     // OgreNext allocates for the cameras of the shadow maps
            ASSERT_TRUE( rig.crowd.Reserve( rig.set, 64 ) );
            UInt32 characters[ 64 ];
            for ( UInt32 c=0; c<64; ++c )
                characters[ c ] = rig.crowd.AddCharacter( rig.set );
            const UInt32 outlined = characters[ 3 ];
            rig.crowd.SetOutline( outlined, Ogre::ColourValue::Red, 0.002f );
            rig.crowd.SetDissolve( characters[ 2 ], 0.01f );     // the change of the material allocates in OgreNext
            for ( UInt32 f=0; f<10; ++f )
            {
                rig.crowd.Update( Step );
                rig.stage.Draw( false );
            }
            Float32 distance = 0.0f;
            StartCountingAllocations();
            for ( UInt32 f=0; f<120; ++f )
            {
                for ( UInt32 c=0; c<64; ++c )
                {
                    rig.crowd.SetTransform( characters[ c ], Ogre::Vector3( (Float32) ( c % 8 ) + 0.01f * (Float32) f, 0.0f, (Float32) ( c / 8 ) ), Ogre::Quaternion::IDENTITY );
                    if ( 0 == ( f + c ) % 40 )
                        rig.crowd.Play( characters[ c ], ( f + c ) / 40 % 3, 1.0f, 0.2f );
                }
                rig.crowd.SetTint( characters[ 0 ], Ogre::ColourValue::Blue, 0.5f );
                rig.crowd.SetGlow( characters[ 1 ], Ogre::ColourValue::Green, (Float32) f );
                rig.crowd.SetDissolve( characters[ 2 ], (Float32) ( f + 1 ) / 121.0f );
                rig.crowd.SetOutline( outlined, Ogre::ColourValue::Red, 0.002f * (Float32) ( f % 2 ) );
                rig.crowd.Update( Step );
                rig.crowd.Pick( Ogre::Ray( Ogre::Vector3( 0.0f, 1.2f, 20.0f ), Ogre::Vector3::NEGATIVE_UNIT_Z ), distance );
                rig.crowd.RemoveCharacter( characters[ 5 ] );
                characters[ 5 ] = rig.crowd.AddCharacter( rig.set );
            }
            const UInt32 allocations = StopCountingAllocations();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Crowd tests: " << allocations << " allocations in 120 frames" );
            ASSERT_TRUE( 0 == allocations );

            // the frame of OgreNext itself, with the characters drawn
            for ( UInt32 f=0; f<10; ++f )
            {
                rig.crowd.Update( Step );
                rig.stage.Draw( false );
            }
            StartCountingAllocations();
            for ( UInt32 f=0; f<30; ++f )
            {
                rig.crowd.Update( Step );
                rig.stage.Draw( false );
            }
            const UInt32 drawn = StopCountingAllocations();
            rig.crowd.Clear();
            for ( UInt32 f=0; f<10; ++f )
                rig.stage.Draw( false );
            StartCountingAllocations();
            for ( UInt32 f=0; f<30; ++f )
                rig.stage.Draw( false );
            const UInt32 empty = StopCountingAllocations();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Crowd tests: 30 drawn frames allocate " << drawn << " times with 64 characters and " << empty << " times without" );
            // the waiting of OpenGL for the graphics card allocates now and then; characters that allocate would do it 1920 times
            ASSERT_TRUE( drawn <= empty + 150 );
        }
        catch ( ... )
        {
            StopCountingAllocations();
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
RunCrowdTests( const char* )
{GUCEF_TRACE;

    TestBaker();
    TestMesh();
    TestCharacters();
    TestClips();
    TestSockets();
    TestPick();
    TestAllocations();
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextCrowdTests( void )
{GUCEF_TRACE;

    RunOnCrowdRenderers( "Crowd tests", &RunCrowdTests );
}

/*-------------------------------------------------------------------------*/
