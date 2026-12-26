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

#include <math.h>
#include <string.h>

#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreItem.h"
#include "OgreLight.h"
#include "OgreMesh2.h"
#include "Animation/OgreSkeletonInstance.h"
#include "Animation/OgreBone.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_SFX_CEFFECTLIBRARY_H
#include "gucefSFX_CEffectLibrary.h"
#define GUCEF_SFX_CEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CEFFECTLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#include "pluginglueOGRE_CEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H
#include "animpluginOGRE_CAnimationEffectBridge.h"
#define GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H
#include "animpluginOGRENEXT_COgreNextAnimatedItem.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTSOCKETATTACHER_H
#include "animpluginOGRENEXT_COgreNextSocketAttacher.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTSOCKETATTACHER_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTSOCKETATTACHER_H ? */

#include "TestOgreNextAllocationCounter.h"
#include "TestOgreNextAnimSceneEnvironment.h"
#include "TestOgreNextAnimRigFixture.h"
#include "TestOgreNextSocketEffects.h"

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

typedef SFX::CEffectDefinition                TDefinition;
typedef SFX::SEffectLayer                     TLayer;
typedef SFX::CEffectLibrary                   TLibrary;
typedef PLUGINGLUE::OGRENEXT::CEffectPlayer   TPlayer;
typedef PLUGINGLUE::OGRENEXT::CEffectTarget   TTarget;
typedef SFX::CIEffectSocketSource             TSocketSource;

const char* const SparkEffect = "fx/spark";
const char* const AuraEffect = "fx/aura";
const char* const ClipName = "swing";
const Float32 Step = 1.0f / 60.0f;
const Float32 Tolerance = 1.0e-4f;
const Float32 Sin45 = 0.70710678f;

/*-------------------------------------------------------------------------*/

/** An effect of one light at a socket. The light flickers with its age, so its colour tells the age of the effect */
TDefinition
MakeEffect( const char* id, Float32 duration, Float32 fadeOutTime, const char* socket, const MATH::TFloat32Vector3D& offset )
{GUCEF_TRACE;

    TDefinition def;
    def.m_id = id;
    def.m_duration = duration;
    def.m_fadeOutTime = fadeOutTime;
    TLayer layer;
    layer.name = "glow";
    layer.kind = SFX::EFFECTLAYERKIND_LIGHT;
    layer.attach = SFX::EFFECTATTACH_SOCKET;
    layer.socket = socket;
    layer.offset = offset;
    layer.lightRange = 5.0f;
    layer.lightFlicker = 0.5f;
    layer.lightFlickerRate = 7.0f;
    def.m_layers.push_back( layer );
    return def;
}

/*-------------------------------------------------------------------------*/

/** The lights of a scene that are shown: their count and a checksum of their places and colours */
void
Observe( Ogre::SceneManager* sm, UInt32& count, double& checksum )
{GUCEF_TRACE;

    count = 0;
    checksum = 0.0;
    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( "Light" );
    while ( it.hasMoreElements() )
    {
        const Ogre::Light* light = static_cast< const Ogre::Light* >( it.getNext() );
        if ( !light->getVisible() || GUCEF_NULL == light->getParentSceneNode() )
            continue;
        ++count;
        const Ogre::Vector3 position = light->getParentSceneNode()->_getDerivedPositionUpdated();
        checksum += position.x * 1.0 + position.y * 3.0 + position.z * 7.0 + light->getDiffuseColour().r * 5.0;
    }
}

/*-------------------------------------------------------------------------*/

const Ogre::Light*
FindShownLight( Ogre::SceneManager* sm )
{GUCEF_TRACE;

    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( "Light" );
    while ( it.hasMoreElements() )
    {
        const Ogre::Light* light = static_cast< const Ogre::Light* >( it.getNext() );
        if ( light->getVisible() && GUCEF_NULL != light->getParentSceneNode() )
            return light;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
Near( double a, double b )
{GUCEF_TRACE;

    return fabs( a - b ) <= 1e-3 * ( 1.0 + fabs( a ) );
}

/*-------------------------------------------------------------------------*/

bool
NearOgre( const Ogre::Vector3& a, const Ogre::Vector3& b, Float32 tolerance )
{GUCEF_TRACE;

    return a.positionEquals( b, tolerance );
}

/*-------------------------------------------------------------------------*/

/** The world transform of a socket of a socket source, as Ogre types */
bool
GetSocketTransform( const SFX::CIEffectSocketSource& sockets, UInt32 socketIndex, Ogre::Vector3& position, Ogre::Quaternion& orientation )
{GUCEF_TRACE;

    MATH::TFloat32Vector3D mathPosition;
    MATH::TFloat32Quaternion mathOrientation;
    if ( !sockets.GetSocketWorldTransform( socketIndex, mathPosition, mathOrientation ) )
        return false;
    position = ToOgreVector( mathPosition );
    orientation = ToOgreQuaternion( mathOrientation );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The item of the test rig on a moved, turned and scaled node, bound with its skeleton */
class CCreature
{
    public:

    CCreature( void )
        : m_rig()
        , m_animated()
    {GUCEF_TRACE;
    }

    ~CCreature()
    {GUCEF_TRACE;

        m_animated.Unbind( false );
    }

    bool Create( Ogre::SceneManager* sceneManager )
    {GUCEF_TRACE;

        if ( !m_rig.Create( sceneManager, "creature", true ) )
            return false;
        m_rig.GetNode()->setPosition( 3.0f, 0.0f, -2.0f );
        m_rig.GetNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( 90.0f ), Ogre::Vector3::UNIT_Y ) );
        m_rig.GetNode()->setScale( 2.0f, 2.0f, 2.0f );
        return m_animated.Bind( m_rig.GetItem(), m_rig.GetDefinition() );
    }

    /** A point of the model space in the world, through the node */
    Ogre::Vector3 ToWorld( const Ogre::Vector3& model ) const
    {GUCEF_TRACE;

        Ogre::SceneNode* node = m_rig.GetNode();
        return node->_getDerivedPositionUpdated() + node->_getDerivedOrientationUpdated() * ( node->_getDerivedScaleUpdated() * model );
    }

    Ogre::Item* GetItem( void ) const {GUCEF_TRACE; return m_rig.GetItem();}
    Ogre::SceneNode* GetNode( void ) const {GUCEF_TRACE; return m_rig.GetNode();}
    const TSkeletonDefinitionPtr& GetDefinition( void ) const {GUCEF_TRACE; return m_rig.GetDefinition();}
    COgreNextAnimatedItem& GetAnimated( void ) {GUCEF_TRACE; return m_animated;}

    private:

    CCreature( const CCreature& src );              /**< not implemented */
    CCreature& operator=( const CCreature& src );   /**< not implemented */

    CRigFixture m_rig;
    COgreNextAnimatedItem m_animated;
};

/*-------------------------------------------------------------------------*/

/** The roles of the humanoid profile that the test rig has bones for */
void
MakeMapping( CRigMapping& mapping )
{GUCEF_TRACE;

    CRigMapping::SBinding binding;
    binding.profileId = "humanoid";
    binding.partial = true;
    binding.roles[ "RightHand" ] = "Tail2";
    binding.roles[ "Head" ] = "Head";
    binding.roles[ "Chest" ] = "Spine";
    binding.roles[ "Hips" ] = "Hip";
    mapping.bindings.push_back( binding );
}

/*-------------------------------------------------------------------------*/

/** The creature with the humanoid sockets, a player with the test effects and the creature as its target */
class CEffectRig
{
    public:

    CCreature creature;
    CRigMapping mapping;
    COgreNextSocketAttacher attacher;
    TLibrary library;
    TPlayer player;
    PLUGINGLUE::OGRENEXT::TEffectTargetId target;

    CEffectRig( void )
        : creature()
        , mapping()
        , attacher()
        , library()
        , player()
        , target( 0 )
    {GUCEF_TRACE;
    }

    ~CEffectRig()
    {GUCEF_TRACE;

        player.Shutdown();
        attacher.Unbind();
    }

    bool Create( Ogre::SceneManager* sceneManager )
    {GUCEF_TRACE;

        // the spark lives 1 s and ends without a fade, the aura plays until stopped
        if ( !creature.Create( sceneManager ) ||
             !library.Add( MakeEffect( SparkEffect, 1.0f, 0.0f, "hand_r", MATH::TFloat32Vector3D() ) ) ||
             !library.Add( MakeEffect( AuraEffect, 0.0f, 0.3f, "chest", MATH::TFloat32Vector3D() ) ) )
            return false;
        CSocketSet sockets;
        CSocketSet::CreateHumanoidDefaults( sockets );
        MakeMapping( mapping );
        if ( !attacher.Bind( creature.GetAnimated(), sockets, &mapping ) || !player.Initialize( sceneManager, &library ) )
            return false;
        target = player.RegisterTarget( attacher.MakeTarget() );
        return 0 != target;
    }

    UInt32 Playing( void ) const {GUCEF_TRACE; return player.GetStats().playing;}

    private:

    CEffectRig( const CEffectRig& src );              /**< not implemented */
    CEffectRig& operator=( const CEffectRig& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

/** What a time of the clip shows */
class CObserved
{
    public:

    UInt32 frame;
    UInt32 playing;
    UInt32 lights;
    double checksum;

    CObserved( void )
        : frame( 0 )
        , playing( 0 )
        , lights( 0 )
        , checksum( 0.0 )
    {GUCEF_TRACE;
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  The test clip: a spark from the right hand, an aura in slot 1 stopped at once, an aura on the head in slot 1 again
 *  and a spark in slot 2. Event times sit between frames of 1/60 s
 */
void
MakeTestClip( CAnimationClip& clip )
{GUCEF_TRACE;

    clip.GetInfo().name = ClipName;
    clip.GetInfo().duration = 4.0f;
    clip.GetInfo().loop = false;
    CAnimationEventTrack& events = clip.GetEvents();
    events.AddEvent( 0.505f, CAnimationEffectBridge::PlayEventName, 0, 0.0f, CORE::CString( SparkEffect ) + "@hand_r" );   // 0: 0.505 .. 1.505
    events.AddEvent( 1.005f, CAnimationEffectBridge::PlayEventName, 1, 0.0f, AuraEffect );                                // 1: 1.005 .. 2.005
    events.AddEvent( 2.005f, CAnimationEffectBridge::StopEventName, 1, 1.0f );                                            // 2: immediate
    events.AddEvent( 2.505f, CAnimationEffectBridge::PlayEventName, 1, 0.0f, CORE::CString( AuraEffect ) + "@head" );     // 3: 2.505 ..
    events.AddEvent( 3.005f, CAnimationEffectBridge::PlayEventName, 2, 0.0f, SparkEffect );                               // 4: 3.005 .. 4.005
}

/*-------------------------------------------------------------------------*/

/** The events of the clip in ( from, to ], as a player reports them for a frame */
void
CollectEvents( const CAnimationClip& clip, Float32 from, Float32 to, Float32 weight, UInt32 source, CAnimationEventBuffer& buffer )
{GUCEF_TRACE;

    buffer.Clear();
    const CAnimationEventTrack& track = clip.GetEvents();
    for ( UInt32 i=0; i<track.GetEventCount(); ++i )
    {
        const Float32 time = track.GetEvent( i ).time;
        if ( time > from && time <= to )
            buffer.AddEvent( clip, i, weight, source );
    }
}

/*-------------------------------------------------------------------------*/

void
TestPayloadAndSeed( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "AnimationEffectBridge: payloads split into effect and socket, seeds are stable per clip and event" )
        try
        {
            CORE::CString effect, socket;
            ASSERT_TRUE( CAnimationEffectBridge::ParsePayload( "status.burn", effect, socket ) );
            ASSERT_TRUE( effect == "status.burn" && socket.IsNULLOrEmpty() );
            ASSERT_TRUE( CAnimationEffectBridge::ParsePayload( "hit.spark@hand_r", effect, socket ) );
            ASSERT_TRUE( effect == "hit.spark" && socket == "hand_r" );
            ASSERT_TRUE( CAnimationEffectBridge::ParsePayload( "hit.spark@", effect, socket ) );
            ASSERT_TRUE( effect == "hit.spark" && socket.IsNULLOrEmpty() );
            ASSERT_FALSE( CAnimationEffectBridge::ParsePayload( "", effect, socket ) );
            ASSERT_FALSE( CAnimationEffectBridge::ParsePayload( "@hand_r", effect, socket ) );
            ASSERT_FALSE( CAnimationEffectBridge::ParsePayload( "@", effect, socket ) );

            const UInt32 a = CAnimationEffectBridge::MakeSeed( "swing", 3 );
            ASSERT_TRUE( 0 != a );
            ASSERT_TRUE( a == CAnimationEffectBridge::MakeSeed( "swing", 3 ) );
            ASSERT_TRUE( a == CAnimationEffectBridge::MakeSeed( CORE::CString( "swi" ) + "ng", 3 ) );
            ASSERT_TRUE( a != CAnimationEffectBridge::MakeSeed( "swing", 4 ) );
            ASSERT_TRUE( a != CAnimationEffectBridge::MakeSeed( "swung", 3 ) );
            ASSERT_TRUE( 0 != CAnimationEffectBridge::MakeSeed( CORE::CString::Empty, 0 ) );
            ASSERT_TRUE( 0 == ::strcmp( CAnimationEffectBridge::PlayEventName, "fx.play" ) );
            ASSERT_TRUE( 0 == ::strcmp( CAnimationEffectBridge::StopEventName, "fx.stop" ) );

            // without a player nothing happens
            CAnimationEffectBridge bridge;
            CAnimationClip clip;
            MakeTestClip( clip );
            CAnimationEventBuffer buffer;
            ASSERT_TRUE( buffer.AddEvent( clip, 0, 1.0f, 0 ) );
            ASSERT_TRUE( 0 == bridge.Consume( buffer, 1.0f ) );
            ASSERT_TRUE( 0 == bridge.SeekTo( clip, 3.5f ) );
            bridge.OnClipEnded();
            bridge.Reset();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestAttacherFollowsBone( CSceneEnvironment& environment )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SocketAttacher: an effect on hand_r follows the bone through the GUCEF pose, as parent node x model x offset" )
        try
        {
            CCreature creature;
            ASSERT_TRUE( creature.Create( environment.GetSceneManager() ) );
            const Int32 spine = creature.GetDefinition()->FindBone( "Spine" );
            const Int32 head = creature.GetDefinition()->FindBone( "Head" );
            ASSERT_TRUE( spine >= 0 && head >= 0 );

            CSocketSet sockets;
            sockets.id = "creature";
            CSocketSet::SSocket hand;
            hand.name = "hand_r";
            hand.bone = "Head";
            hand.offset.position.y = 0.1f;
            sockets.SetSocket( hand );
            CSocketSet::SSocket missing;
            missing.name = "wing";
            missing.bone = "NoSuchBone";
            sockets.SetSocket( missing );

            COgreNextSocketAttacher attacher;
            ASSERT_FALSE( attacher.IsBound() );
            ASSERT_TRUE( attacher.Bind( creature.GetAnimated(), sockets, GUCEF_NULL ) );
            ASSERT_TRUE( attacher.IsBound() );
            ASSERT_TRUE( 1 == attacher.GetSocketCount() );
            ASSERT_TRUE( 0 == attacher.FindSocket( "hand_r" ) );
            ASSERT_TRUE( TSocketSource::InvalidSocket == attacher.FindSocket( "wing" ) );
            ASSERT_TRUE( attacher.GetBoundingRadius() > 0.0f );

            const TTarget target = attacher.MakeTarget();
            ASSERT_TRUE( target.baseNode == creature.GetNode() );
            ASSERT_TRUE( 1 == target.entities.size() && target.entities[ 0 ] == creature.GetItem() );
            ASSERT_TRUE( target.sockets == &attacher );
            ASSERT_TRUE( fabsf( target.boundingRadius - attacher.GetBoundingRadius() ) < Tolerance );

            // before any pose: the bind pose, Head at ( 0, 2, 0 ) in the model
            Ogre::Vector3 position;
            Ogre::Quaternion orientation;
            ASSERT_TRUE( GetSocketTransform( attacher, 0, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.ToWorld( Ogre::Vector3( 0.0f, 2.1f, 0.0f ) ), Tolerance ) );
            ASSERT_FALSE( GetSocketTransform( attacher, 1, position, orientation ) );

            // an effect on the socket with a layer offset
            TLibrary library;
            ASSERT_TRUE( library.Add( MakeEffect( SparkEffect, 0.0f, 0.0f, "hand_r", MATH::TFloat32Vector3D( 0.2f, 0.0f, 0.0f ) ) ) );
            TPlayer player;
            ASSERT_TRUE( player.Initialize( environment.GetSceneManager(), &library ) );
            const PLUGINGLUE::OGRENEXT::TEffectTargetId targetId = player.RegisterTarget( target );
            ASSERT_TRUE( 0 != targetId );
            const PLUGINGLUE::OGRENEXT::TEffectHandle effect = player.Play( SparkEffect, targetId );
            ASSERT_TRUE( 0 != effect );

            // the spine turned 90 degrees about +Z: Head goes to ( -0.5, 1.5, 0 ), the offset turns to -X
            CPose pose;
            creature.GetDefinition()->GetBindPose( pose );
            pose.SetRotation( (UInt32) spine, MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, Sin45, Sin45 ) );
            ASSERT_TRUE( creature.GetAnimated().ApplyPose( pose ) );
            attacher.UpdatePose( pose );
            player.Update( Step );

            ASSERT_TRUE( GetSocketTransform( attacher, 0, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.ToWorld( Ogre::Vector3( -0.6f, 1.5f, 0.0f ) ), Tolerance ) );

            // the same as the bone of OgreNext as it is after a frame, which the attacher does not read
            environment.GetSceneManager()->updateSceneGraph();
            environment.GetSceneManager()->clearFrameData();
            const Ogre::Bone* bone = creature.GetItem()->getSkeletonInstance()->getBone( "Head" );
            const Ogre::Vector3 fromOgre = bone->_getDerivedTransform().transformAffine( Ogre::Vector3( 0.0f, 0.1f, 0.0f ) );
            ASSERT_TRUE( NearOgre( position, fromOgre, 1.0e-3f ) );

            // the layer is at the socket times its offset
            const Ogre::Vector3 expectedLayer = position + orientation * Ogre::Vector3( 0.2f, 0.0f, 0.0f );
            const Ogre::Light* light = FindShownLight( environment.GetSceneManager() );
            ASSERT_TRUE( GUCEF_NULL != light );
            const Ogre::Vector3 layerPosition = light->getParentSceneNode()->_getDerivedPositionUpdated();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Socket effect tests: layer at " << layerPosition.x << " " << layerPosition.y << " " << layerPosition.z
                << ", expected " << expectedLayer.x << " " << expectedLayer.y << " " << expectedLayer.z );
            ASSERT_TRUE( NearOgre( layerPosition, expectedLayer, 1.0e-3f ) );

            // the node moves: the socket moves with it
            creature.GetNode()->setPosition( -4.0f, 1.0f, 0.5f );
            ASSERT_TRUE( GetSocketTransform( attacher, 0, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.ToWorld( Ogre::Vector3( -0.6f, 1.5f, 0.0f ) ), Tolerance ) );

            // once warm, a pose and the socket transforms allocate nothing
            StartCountingAllocations();
            for ( UInt32 i=0; i<8; ++i )
            {
                attacher.UpdatePose( pose );
                GetSocketTransform( attacher, 0, position, orientation );
            }
            const UInt32 allocations = StopCountingAllocations();
            ASSERT_TRUE( 0 == allocations );

            // a pose of another skeleton is ignored
            CPose other( 2 );
            attacher.UpdatePose( other );
            ASSERT_TRUE( GetSocketTransform( attacher, 0, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.ToWorld( Ogre::Vector3( -0.6f, 1.5f, 0.0f ) ), Tolerance ) );

            ASSERT_TRUE( player.ReleaseTarget( targetId ) );
            attacher.Unbind();
            ASSERT_FALSE( attacher.IsBound() );
            ASSERT_TRUE( 0 == attacher.GetSocketCount() );
            ASSERT_TRUE( GUCEF_NULL == attacher.MakeTarget().sockets );
            player.Shutdown();

            // an unbound animated entity binds nothing
            COgreNextAnimatedItem unbound;
            ASSERT_FALSE( attacher.Bind( unbound, sockets, GUCEF_NULL ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Socket effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestAttacherRolesAndOrigin( CSceneEnvironment& environment )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SocketAttacher: role sockets resolve through a rig mapping, origin sockets on a static entity" )
        try
        {
            CCreature creature;
            ASSERT_TRUE( creature.Create( environment.GetSceneManager() ) );

            CSocketSet humanoid;
            CSocketSet::CreateHumanoidDefaults( humanoid );
            CRigMapping mapping;
            MakeMapping( mapping );

            // without a mapping only the origin socket resolves
            COgreNextSocketAttacher attacher;
            ASSERT_TRUE( attacher.Bind( creature.GetAnimated(), humanoid, GUCEF_NULL ) );
            ASSERT_TRUE( 1 == attacher.GetSocketCount() );
            ASSERT_TRUE( 0 == attacher.FindSocket( CSocketSet::Feet ) );

            // with it every socket but the left hand (no LeftHand role)
            ASSERT_TRUE( attacher.Bind( creature.GetAnimated(), humanoid, &mapping, 1.5f ) );
            ASSERT_TRUE( 6 == attacher.GetSocketCount() );
            ASSERT_TRUE( fabsf( attacher.GetBoundingRadius() - 1.5f ) < Tolerance );
            ASSERT_TRUE( TSocketSource::InvalidSocket == attacher.FindSocket( CSocketSet::HandLeft ) );
            const UInt32 hand = attacher.FindSocket( CSocketSet::HandRight );
            const UInt32 overhead = attacher.FindSocket( CSocketSet::Overhead );
            const UInt32 feet = attacher.FindSocket( CSocketSet::Feet );
            ASSERT_TRUE( TSocketSource::InvalidSocket != hand && TSocketSource::InvalidSocket != overhead && TSocketSource::InvalidSocket != feet );
            ASSERT_TRUE( attacher.GetResolvedSockets()[ hand ].boneIndex == creature.GetDefinition()->FindBone( "Tail2" ) );

            // bind pose: Tail2 at ( 0, 1, -0.7 ), the hand 0.08 above it; overhead 0.35 above Head ( 0, 2, 0 ); feet at the origin
            Ogre::Vector3 position;
            Ogre::Quaternion orientation;
            ASSERT_TRUE( GetSocketTransform( attacher, hand, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.ToWorld( Ogre::Vector3( 0.0f, 1.08f, -0.7f ) ), Tolerance ) );
            ASSERT_TRUE( GetSocketTransform( attacher, overhead, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.ToWorld( Ogre::Vector3( 0.0f, 2.35f, 0.0f ) ), Tolerance ) );
            ASSERT_TRUE( GetSocketTransform( attacher, feet, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.GetNode()->_getDerivedPosition(), Tolerance ) );
            ASSERT_TRUE( orientation.equals( creature.GetNode()->_getDerivedOrientation(), Ogre::Radian( 1.0e-4f ) ) );

            // a static entity: only the origin sockets, scaled by the bounds where asked
            CSocketSet tower;
            CSocketSet::CreateHumanoidDefaults( tower );
            CSocketSet::SSocket top;
            top.name = "top";
            top.offset.position.y = 1.0f;
            top.scaleByBounds = true;
            tower.SetSocket( top );
            Ogre::Item* cube = environment.GetSceneManager()->createItem( creature.GetItem()->getMesh() );
            COgreNextSocketAttacher towerSockets;
            ASSERT_FALSE( towerSockets.BindStatic( *cube, tower, 2.0f ) );
            Ogre::SceneNode* towerNode = environment.GetSceneManager()->getRootSceneNode()->createChildSceneNode( Ogre::SCENE_DYNAMIC, Ogre::Vector3( 10.0f, 0.0f, 5.0f ) );
            towerNode->attachObject( cube );
            ASSERT_TRUE( towerSockets.BindStatic( *cube, tower, 2.0f ) );
            ASSERT_TRUE( 2 == towerSockets.GetSocketCount() );
            ASSERT_TRUE( TSocketSource::InvalidSocket == towerSockets.FindSocket( CSocketSet::Head ) );
            ASSERT_TRUE( GetSocketTransform( towerSockets, towerSockets.FindSocket( "top" ), position, orientation ) );
            ASSERT_TRUE( NearOgre( position, Ogre::Vector3( 10.0f, 2.0f, 5.0f ), Tolerance ) );
            ASSERT_TRUE( GetSocketTransform( towerSockets, towerSockets.FindSocket( CSocketSet::Feet ), position, orientation ) );
            ASSERT_TRUE( NearOgre( position, Ogre::Vector3( 10.0f, 0.0f, 5.0f ), Tolerance ) );
            const TTarget towerTarget = towerSockets.MakeTarget();
            ASSERT_TRUE( towerTarget.baseNode == towerNode && towerTarget.sockets == &towerSockets && 1 == towerTarget.entities.size() );
            // a pose changes nothing on a static entity
            CPose pose;
            creature.GetDefinition()->GetBindPose( pose );
            towerSockets.UpdatePose( pose );
            ASSERT_TRUE( GetSocketTransform( towerSockets, towerSockets.FindSocket( "top" ), position, orientation ) );
            ASSERT_TRUE( NearOgre( position, Ogre::Vector3( 10.0f, 2.0f, 5.0f ), Tolerance ) );
            towerSockets.Unbind();
            environment.GetSceneManager()->destroyItem( cube );
            environment.GetSceneManager()->destroySceneNode( towerNode );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Socket effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestBridgeLiveAndScrub( CSceneEnvironment& environment )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "AnimationEffectBridge: events start and stop effects in time, and scrubbing shows what continuous play shows without double spawns" )
        try
        {
            CEffectRig rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager() ) );
            CAnimationClip clip;
            MakeTestClip( clip );

            CAnimationEffectBridge bridge;
            bridge.SetPlayer( &rig.player );
            bridge.SetTarget( rig.target );
            ASSERT_TRUE( bridge.GetPlayer() == &rig.player && bridge.GetTarget() == rig.target );

            // continuous play: the player advances to the frame time, then the events of the frame start at their age
            static const UInt32 CheckFrames[] = { 45, 85, 115, 135, 165, 200 };
            static const UInt32 CheckPlaying[] = { 1, 2, 1, 0, 1, 2 };
            const UInt32 checkCount = sizeof( CheckFrames ) / sizeof( CheckFrames[ 0 ] );
            CObserved observed[ checkCount ];
            UInt32 check = 0;
            CAnimationEventBuffer buffer;
            for ( UInt32 frame=1; frame<=200; ++frame )
            {
                const Float32 previous = (Float32) ( frame - 1 ) / 60.0f;
                const Float32 time = (Float32) frame / 60.0f;
                rig.player.Update( Step );
                CollectEvents( clip, previous, time, 1.0f, 0, buffer );
                const UInt32 started = bridge.Consume( buffer, time );

                // the spark starts in the frame of 0.505 s, the stop of slot 1 ends the aura in the frame of 2.005 s
                if ( 30 == frame )
                    ASSERT_TRUE( 0 == started && 0 == rig.Playing() );
                if ( 31 == frame )
                    ASSERT_TRUE( 1 == started && 1 == rig.Playing() );
                if ( 120 == frame )
                    ASSERT_TRUE( 1 == rig.Playing() );
                if ( 121 == frame )
                    ASSERT_TRUE( 0 == rig.Playing() );

                if ( check < checkCount && CheckFrames[ check ] == frame )
                {
                    observed[ check ].frame = frame;
                    observed[ check ].playing = rig.Playing();
                    Observe( environment.GetSceneManager(), observed[ check ].lights, observed[ check ].checksum );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Socket effect tests: continuous frame " << frame << ": " << observed[ check ].playing
                        << " playing, " << observed[ check ].lights << " lights, " << observed[ check ].checksum );
                    ASSERT_TRUE( CheckPlaying[ check ] == observed[ check ].playing );
                    ++check;
                }
            }
            ASSERT_TRUE( checkCount == check );
            ASSERT_TRUE( 2 == observed[ 1 ].lights );

            // scrubs forward, backward and repeated give the state of continuous play at each time
            static const UInt32 ScrubOrder[] = { 5, 0, 4, 1, 1, 3, 2, 5, 5, 0 };
            for ( UInt32 s=0; s<sizeof( ScrubOrder ) / sizeof( ScrubOrder[ 0 ] ); ++s )
            {
                const CObserved& expected = observed[ ScrubOrder[ s ] ];
                bridge.SeekTo( clip, (Float32) expected.frame / 60.0f );
                CObserved got;
                got.playing = rig.Playing();
                Observe( environment.GetSceneManager(), got.lights, got.checksum );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Socket effect tests: scrub to frame " << expected.frame << ": " << got.playing
                    << " playing, " << got.lights << " lights, " << got.checksum );
                ASSERT_TRUE( expected.playing == got.playing );
                ASSERT_TRUE( expected.lights == got.lights && Near( expected.checksum, got.checksum ) );
            }

            // play on from a scrub: the same as continuous play from the start
            bridge.SeekTo( clip, (Float32) observed[ 4 ].frame / 60.0f );
            for ( UInt32 frame=observed[ 4 ].frame + 1; frame<=200; ++frame )
            {
                rig.player.Update( Step );
                CollectEvents( clip, (Float32) ( frame - 1 ) / 60.0f, (Float32) frame / 60.0f, 1.0f, 0, buffer );
                bridge.Consume( buffer, (Float32) frame / 60.0f );
            }
            CObserved resumed;
            resumed.playing = rig.Playing();
            Observe( environment.GetSceneManager(), resumed.lights, resumed.checksum );
            ASSERT_TRUE( observed[ 5 ].playing == resumed.playing );
            ASSERT_TRUE( observed[ 5 ].lights == resumed.lights && Near( observed[ 5 ].checksum, resumed.checksum ) );

            // a late event starts in phase: the frame of 3.1 s finds the spark of 3.005 s
            bridge.Reset();
            ASSERT_TRUE( 0 == rig.Playing() );
            CollectEvents( clip, 3.0f, 3.1f, 1.0f, 0, buffer );
            ASSERT_TRUE( 1 == bridge.Consume( buffer, 3.1f ) );
            // an event whose effect would have ended starts nothing
            CollectEvents( clip, 0.5f, 0.51f, 1.0f, 0, buffer );
            ASSERT_TRUE( 0 == bridge.Consume( buffer, 3.5f ) );
            ASSERT_TRUE( 1 == rig.Playing() );
            bridge.Reset();
            ASSERT_TRUE( 0 == rig.Playing() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Socket effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestBridgeWeightAndClipEnd( CSceneEnvironment& environment )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "AnimationEffectBridge: plays below the minimum weight start nothing, stops always apply, slots end with their clip" )
        try
        {
            CEffectRig rig;
            ASSERT_TRUE( rig.Create( environment.GetSceneManager() ) );
            CAnimationClip clip;
            MakeTestClip( clip );
            CAnimationEffectBridge bridge;
            bridge.SetPlayer( &rig.player );
            bridge.SetTarget( rig.target );

            // weight
            CAnimationEventBuffer buffer;
            ASSERT_TRUE( buffer.AddEvent( clip, 1, 0.2f, 7 ) );
            ASSERT_TRUE( 0 == bridge.Consume( buffer, 1.01f ) );
            ASSERT_TRUE( 0 == rig.Playing() );
            bridge.SetMinimumWeight( 0.1f );
            ASSERT_TRUE( 1 == bridge.Consume( buffer, 1.01f ) );
            ASSERT_TRUE( 1 == rig.Playing() );
            bridge.SetMinimumWeight( 0.5f );
            buffer.Clear();
            ASSERT_TRUE( buffer.AddEvent( clip, 2, 0.05f, 7 ) );
            ASSERT_TRUE( 0 == bridge.Consume( buffer, 2.01f ) );
            ASSERT_TRUE( 0 == rig.Playing() );

            // a play into a busy slot replaces the effect there (the old one fades)
            buffer.Clear();
            ASSERT_TRUE( buffer.AddEvent( clip, 1, 1.0f, 3 ) );
            ASSERT_TRUE( 1 == bridge.Consume( buffer, 1.01f ) );
            buffer.Clear();
            ASSERT_TRUE( buffer.AddEvent( clip, 3, 1.0f, 3 ) );
            ASSERT_TRUE( 1 == bridge.Consume( buffer, 2.51f ) );
            ASSERT_TRUE( 2 == rig.Playing() && 1 == rig.player.GetStats().fading );
            rig.player.Update( 0.5f );
            ASSERT_TRUE( 1 == rig.Playing() );

            // the same slot of another source does not collide
            buffer.Clear();
            ASSERT_TRUE( buffer.AddEvent( clip, 1, 1.0f, 4 ) );
            ASSERT_TRUE( buffer.AddEvent( clip, 0, 1.0f, 4 ) );
            ASSERT_TRUE( 2 == bridge.Consume( buffer, 0.6f ) );
            ASSERT_TRUE( 3 == rig.Playing() );

            // the clip of source 4 ends: its slot effect fades, its effect without a slot plays on
            bridge.OnClipEnded( 5 );
            ASSERT_TRUE( 3 == rig.Playing() && 0 == rig.player.GetStats().fading );
            bridge.OnClipEnded( 4 );
            ASSERT_TRUE( 3 == rig.Playing() && 1 == rig.player.GetStats().fading );
            rig.player.Update( 0.5f );
            ASSERT_TRUE( 2 == rig.Playing() );

            // every source, at once
            bridge.OnClipEnded( -1, true );
            ASSERT_TRUE( 1 == rig.Playing() );
            bridge.Reset();
            ASSERT_TRUE( 0 == rig.Playing() );

            // the effects stay with the target they were started on when the bridge moves on
            buffer.Clear();
            ASSERT_TRUE( buffer.AddEvent( clip, 1, 1.0f, 0 ) );
            ASSERT_TRUE( 1 == bridge.Consume( buffer, 1.01f ) );
            bridge.SetTarget( 0 );
            ASSERT_TRUE( 1 == rig.Playing() );
            bridge.Reset();
            ASSERT_TRUE( 1 == rig.Playing() );
            rig.player.StopAll( true );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Socket effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextSocketEffectTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "animpluginOGRENEXT.SocketEffects" );

    TestPayloadAndSeed();

    CSceneEnvironment environment;
    bool environmentMade = false;
    GUCEF_TESTFW_TESTCASE( "Setup: a Root with the NULL render system for the socket effects" )
        try
        {
            environmentMade = environment.Create();
            ASSERT_TRUE( environmentMade );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Socket effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( environmentMade )
    {
        TestAttacherFollowsBone( environment );
        TestAttacherRolesAndOrigin( environment );
        TestBridgeLiveAndScrub( environment );
        TestBridgeWeightAndClipEnd( environment );
    }
    environment.Destroy();
}

/*-------------------------------------------------------------------------*/
