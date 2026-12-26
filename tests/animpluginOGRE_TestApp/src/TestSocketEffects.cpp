/*
 *  animpluginOGRE_TestApp: GUCEF test application for the animpluginOGRE plugin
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

#include "Ogre.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#include "pluginglueOGRECOMMON_SfxConversion.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H ? */

#ifndef GUCEF_SFX_CEFFECTLIBRARY_H
#include "gucefSFX_CEffectLibrary.h"
#define GUCEF_SFX_CEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CEFFECTLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#include "pluginglueOGRE_CEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#include "animpluginOGRE_COgreAnimatedEntity.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESOCKETATTACHER_H
#include "animpluginOGRE_COgreSocketAttacher.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESOCKETATTACHER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESOCKETATTACHER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H
#include "animpluginOGRE_CAnimationEffectBridge.h"
#define GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#include "TestAllocationCounter.h"
#include "TestOgreAnimSupport.h"
#include "TestSocketEffects.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;
using namespace GUCEF::ANIMPLUGINOGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef SFX::CEffectDefinition     TDefinition;
typedef SFX::SEffectLayer          TLayer;
typedef SFX::CEffectLibrary        TLibrary;
typedef PLUGINGLUE::OGRE::CEffectPlayer         TPlayer;
typedef PLUGINGLUE::OGRE::CEffectTarget         TTarget;
typedef SFX::CIEffectSocketSource  TSocketSource;

const char* const ParticlePluginGroup = "animpluginOGRE_TestApp_Particles";
const char* const SparkMaterial = "animpluginOGRE_TestApp/SparkGlow";
const char* const SparkTemplate = "animpluginOGRE_TestApp/Spark";
const char* const SparkEffect = "fx/spark";
const char* const AuraEffect = "fx/aura";
const char* const ClipName = "swing";
const Float32 Step = 1.0f / 60.0f;
const Float32 Tolerance = 1.0e-4f;
const Float32 Sin45 = 0.70710678f;

bool g_particles = false;

/*-------------------------------------------------------------------------*/

/**
 *  ParticleFX in the running Root, and a fountain of points as the template of the test effects. The particles live
 *  0.2 to 0.3 s: an effect plays on until its last particle is gone, which the bridge does not replay
 */
bool
SetUpParticles( void )
{GUCEF_TRACE;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", ParticlePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    CORE::CDataNode* entry = group->AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", "OgrePlugin_ParticleFX" );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", "OgrePlugin_ParticleFX" );
    entry->SetAttribute( "AltFilename", "OgrePlugin_ParticleFX_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    try
    {
        Ogre::MaterialPtr glow = Ogre::MaterialManager::getSingleton().create( SparkMaterial, Ogre::RGN_INTERNAL );
        Ogre::Pass* pass = glow->getTechnique( 0 )->getPass( 0 );
        pass->setLightingEnabled( false );
        pass->setDepthWriteEnabled( false );

        Ogre::ParticleSystemManager& psm = Ogre::ParticleSystemManager::getSingleton();
        Ogre::ParticleSystem* tmpl = psm.createTemplate( SparkTemplate, Ogre::RGN_INTERNAL );
        tmpl->setMaterialName( SparkMaterial, Ogre::RGN_INTERNAL );
        tmpl->setParticleQuota( 200 );
        tmpl->setDefaultDimensions( 0.1f, 0.1f );
        tmpl->setRenderer( "billboard" );
        Ogre::ParticleEmitter* emitter = tmpl->addEmitter( "Point" );
        emitter->setParameter( "direction", "0 1 0" );
        emitter->setParameter( "angle", "30" );
        emitter->setParameter( "emission_rate", "60" );
        emitter->setParameter( "velocity_min", "1" );
        emitter->setParameter( "velocity_max", "2" );
        emitter->setParameter( "time_to_live_min", "0.2" );
        emitter->setParameter( "time_to_live_max", "0.3" );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Socket effect tests: no particles, the particle comparisons are left out: " << e.getDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
TearDownParticles( void )
{GUCEF_TRACE;

    // the template holds emitters of the plugin's factories: it goes before the plugin
    try
    {
        Ogre::ParticleSystemManager& psm = Ogre::ParticleSystemManager::getSingleton();
        if ( GUCEF_NULL != psm.getTemplate( SparkTemplate ) )
            psm.removeTemplate( SparkTemplate );
    }
    catch ( const Ogre::Exception& )
    {
    }
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( ParticlePluginGroup );
}

/*-------------------------------------------------------------------------*/

TDefinition
MakeEffect( const char* id, Float32 duration, Float32 fadeOutTime, const char* socket, const MATH::TFloat32Vector3D& offset )
{GUCEF_TRACE;

    TDefinition def;
    def.m_id = id;
    def.m_duration = duration;
    def.m_fadeOutTime = fadeOutTime;
    TLayer layer;
    layer.name = "sparks";
    layer.kind = SFX::EFFECTLAYERKIND_PARTICLE;
    layer.attach = SFX::EFFECTATTACH_SOCKET;
    layer.socket = socket;
    layer.offset = offset;
    layer.particleTemplate = SparkTemplate;
    layer.worldSpace = false;
    def.m_layers.push_back( layer );
    return def;
}

/*-------------------------------------------------------------------------*/

/** The particles of the visible particle systems of a scene: their count and a position checksum */
void
Observe( Ogre::SceneManager* sm, UInt32& count, double& checksum )
{GUCEF_TRACE;

    count = 0;
    checksum = 0.0;
    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( "ParticleSystem" );
    while ( it.hasMoreElements() )
    {
        Ogre::ParticleSystem* ps = static_cast< Ogre::ParticleSystem* >( it.getNext() );
        if ( !ps->isVisible() )
            continue;
        for ( size_t i=0; i<ps->getNumParticles(); ++i )
        {
            const Ogre::Particle* p = ps->getParticle( i );
            ++count;
            checksum += p->mPosition.x * 1.0 + p->mPosition.y * 3.0 + p->mPosition.z * 7.0 + p->mTimeToLive * 0.5;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
Near( double a, double b )
{
    return fabs( a - b ) <= 1e-3 * ( 1.0 + fabs( a ) );
}

/*-------------------------------------------------------------------------*/

bool
NearOgre( const Ogre::Vector3& a, const Ogre::Vector3& b, Float32 tolerance )
{
    return a.positionEquals( b, tolerance );
}

/*-------------------------------------------------------------------------*/

/** The cooked creature in a scene of its own, on a moved, turned and scaled node, bound with its skeleton */
struct SCreature
{
    Ogre::SceneManager* sm;
    Ogre::Entity* entity;
    Ogre::SceneNode* node;
    TSkeletonDefinitionPtr definition;
    COgreAnimatedEntity animated;

    SCreature( void )
        : sm( GUCEF_NULL ), entity( GUCEF_NULL ), node( GUCEF_NULL ), definition(), animated()
    {
    }

    bool Create( void )
    {
        if ( !UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) )
            return false;
        sm = Ogre::Root::getSingleton().createSceneManager();
        entity = sm->createEntity( "creature", CreatureMeshName, CreatureGroup );
        node = sm->getRootSceneNode()->createChildSceneNode();
        node->setPosition( 3.0f, 0.0f, -2.0f );
        node->setOrientation( Ogre::Quaternion( Ogre::Degree( 90.0f ), Ogre::Vector3::UNIT_Y ) );
        node->setScale( 2.0f, 2.0f, 2.0f );
        node->attachObject( entity );
        if ( !entity->hasSkeleton() )
            return false;
        CSkeletonDefinition* imported = GUCEF_NEW CSkeletonDefinition();
        definition = ShareConst( imported );
        if ( !COgreSkeletonImporter::Import( *entity->getMesh()->getSkeleton(), *imported ) )
            return false;
        return animated.Bind( entity, definition );
    }

    /** A point of the model space in the world, through the node */
    Ogre::Vector3 ToWorld( const Ogre::Vector3& model ) const
    {
        return node->_getDerivedPosition() + node->_getDerivedOrientation() * ( node->_getDerivedScale() * model );
    }

    ~SCreature()
    {
        animated.Unbind( false );
        if ( GUCEF_NULL != sm )
            Ogre::Root::getSingleton().destroySceneManager( sm );
        DropOgreGroup( CreatureGroup );
    }
};

/*-------------------------------------------------------------------------*/

/** The world transform of a socket of a socket source, as Ogre types */
bool
GetOgreSocketTransform( const SFX::CIEffectSocketSource& sockets, UInt32 socketIndex, Ogre::Vector3& position, Ogre::Quaternion& orientation )
{GUCEF_TRACE;

    MATH::TFloat32Vector3D mathPosition;
    MATH::TFloat32Quaternion mathOrientation;
    if ( !sockets.GetSocketWorldTransform( socketIndex, mathPosition, mathOrientation ) )
        return false;
    position = PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::ToOgre( mathPosition );
    orientation = PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::ToOgre( mathOrientation );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The position of the visible particle system's node of the effect: the attach point of its layer */
bool
FindParticleNodePosition( Ogre::SceneManager* sm, Ogre::Vector3& position )
{GUCEF_TRACE;

    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( "ParticleSystem" );
    while ( it.hasMoreElements() )
    {
        Ogre::ParticleSystem* ps = static_cast< Ogre::ParticleSystem* >( it.getNext() );
        if ( !ps->isVisible() || GUCEF_NULL == ps->getParentSceneNode() )
            continue;
        position = ps->getParentSceneNode()->_getDerivedPosition();
        return true;
    }
    return false;
}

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

/** The library of the bridge tests: the spark lives 1 s and ends without a fade, the aura plays until stopped */
bool
FillLibrary( TLibrary& library )
{GUCEF_TRACE;

    return library.Add( MakeEffect( SparkEffect, 1.0f, 0.0f, "hand_r", MATH::TFloat32Vector3D() ) ) &&
           library.Add( MakeEffect( AuraEffect, 0.0f, 0.3f, "chest", MATH::TFloat32Vector3D() ) );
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
TestAttacherFollowsBone( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SocketAttacher: an effect on hand_r follows the bone through the GUCEF pose, as parent node x model x offset" )
        try
        {
            SCreature creature;
            ASSERT_TRUE( creature.Create() );
            const Int32 spine = creature.definition->FindBone( "Spine" );
            const Int32 head = creature.definition->FindBone( "Head" );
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

            COgreSocketAttacher attacher;
            ASSERT_FALSE( attacher.IsBound() );
            ASSERT_TRUE( attacher.Bind( creature.animated, sockets, GUCEF_NULL ) );
            ASSERT_TRUE( attacher.IsBound() );
            ASSERT_TRUE( 1 == attacher.GetSocketCount() );
            ASSERT_TRUE( 0 == attacher.FindSocket( "hand_r" ) );
            ASSERT_TRUE( TSocketSource::InvalidSocket == attacher.FindSocket( "wing" ) );
            ASSERT_TRUE( attacher.GetBoundingRadius() > 0.0f );

            const TTarget target = attacher.MakeTarget();
            ASSERT_TRUE( target.baseNode == creature.node );
            ASSERT_TRUE( 1 == target.entities.size() && target.entities[ 0 ] == creature.entity );
            ASSERT_TRUE( target.sockets == &attacher );
            ASSERT_TRUE( fabsf( target.boundingRadius - attacher.GetBoundingRadius() ) < Tolerance );

            // before any pose: the bind pose, Head at ( 0, 2, 0 ) in the model
            Ogre::Vector3 position;
            Ogre::Quaternion orientation;
            ASSERT_TRUE( GetOgreSocketTransform( attacher, 0, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.ToWorld( Ogre::Vector3( 0.0f, 2.1f, 0.0f ) ), Tolerance ) );
            ASSERT_FALSE( GetOgreSocketTransform( attacher, 1, position, orientation ) );

            // an effect on the socket with a layer offset
            TLibrary library;
            ASSERT_TRUE( library.Add( MakeEffect( SparkEffect, 0.0f, 0.0f, "hand_r", MATH::TFloat32Vector3D( 0.2f, 0.0f, 0.0f ) ) ) );
            TPlayer player;
            ASSERT_TRUE( player.Initialize( creature.sm, &library ) );
            const PLUGINGLUE::OGRE::TEffectTargetId targetId = player.RegisterTarget( target );
            ASSERT_TRUE( 0 != targetId );
            const PLUGINGLUE::OGRE::TEffectHandle effect = player.Play( SparkEffect, targetId );
            ASSERT_TRUE( 0 != effect );

            // the spine turned 90 degrees about +Z: Head goes to ( -0.5, 1.5, 0 ), the offset turns to -X
            CPose pose;
            creature.definition->GetBindPose( pose );
            pose.SetRotation( (UInt32) spine, MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, Sin45, Sin45 ) );
            ASSERT_TRUE( creature.animated.ApplyPose( pose ) );
            attacher.UpdatePose( pose );
            player.Update( Step );

            ASSERT_TRUE( GetOgreSocketTransform( attacher, 0, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.ToWorld( Ogre::Vector3( -0.6f, 1.5f, 0.0f ) ), Tolerance ) );

            // the same as Ogre's own bone, which the attacher does not read
            Ogre::SkeletonInstance* skeleton = creature.entity->getSkeleton();
            skeleton->_updateTransforms();
            const Ogre::Bone* bone = skeleton->getBone( "Head" );
            const Ogre::Vector3 fromOgre = creature.ToWorld( bone->_getDerivedPosition() + bone->_getDerivedOrientation() * Ogre::Vector3( 0.0f, 0.1f, 0.0f ) );
            ASSERT_TRUE( NearOgre( position, fromOgre, 1.0e-3f ) );
            const Ogre::Quaternion ogreOrientation = creature.node->_getDerivedOrientation() * bone->_getDerivedOrientation();
            ASSERT_TRUE( orientation.equals( ogreOrientation, Ogre::Radian( 1.0e-3f ) ) );

            // the layer is at the socket times its offset
            const Ogre::Vector3 expectedLayer = position + orientation * Ogre::Vector3( 0.2f, 0.0f, 0.0f );
            if ( g_particles )
            {
                Ogre::Vector3 layerPosition;
                ASSERT_TRUE( FindParticleNodePosition( creature.sm, layerPosition ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Socket effect tests: layer at " << layerPosition.x << " " << layerPosition.y << " " << layerPosition.z
                    << ", expected " << expectedLayer.x << " " << expectedLayer.y << " " << expectedLayer.z );
                ASSERT_TRUE( NearOgre( layerPosition, expectedLayer, 1.0e-3f ) );
            }

            // the node moves: the socket moves with it
            creature.node->setPosition( -4.0f, 1.0f, 0.5f );
            ASSERT_TRUE( GetOgreSocketTransform( attacher, 0, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.ToWorld( Ogre::Vector3( -0.6f, 1.5f, 0.0f ) ), Tolerance ) );

            // once warm, a pose and the socket transforms allocate nothing
            StartCountingAllocations();
            for ( UInt32 i=0; i<8; ++i )
            {
                attacher.UpdatePose( pose );
                GetOgreSocketTransform( attacher, 0, position, orientation );
            }
            const UInt32 allocations = StopCountingAllocations();
            ASSERT_TRUE( 0 == allocations );

            // a pose of another skeleton is ignored
            CPose other( 2 );
            attacher.UpdatePose( other );
            ASSERT_TRUE( GetOgreSocketTransform( attacher, 0, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.ToWorld( Ogre::Vector3( -0.6f, 1.5f, 0.0f ) ), Tolerance ) );

            ASSERT_TRUE( player.ReleaseTarget( targetId ) );
            attacher.Unbind();
            ASSERT_FALSE( attacher.IsBound() );
            ASSERT_TRUE( 0 == attacher.GetSocketCount() );
            ASSERT_TRUE( GUCEF_NULL == attacher.MakeTarget().sockets );
            player.Shutdown();

            // an unbound animated entity binds nothing
            COgreAnimatedEntity unbound;
            ASSERT_FALSE( attacher.Bind( unbound, sockets, GUCEF_NULL ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Socket effect tests: " << e.getFullDescription() );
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
TestAttacherRolesAndOrigin( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SocketAttacher: role sockets resolve through a rig mapping, origin sockets on a static entity" )
        try
        {
            SCreature creature;
            ASSERT_TRUE( creature.Create() );

            CSocketSet humanoid;
            CSocketSet::CreateHumanoidDefaults( humanoid );
            CRigMapping mapping;
            CRigMapping::SBinding binding;
            binding.profileId = "humanoid";
            binding.partial = true;
            binding.roles[ "RightHand" ] = "Tail2";
            binding.roles[ "Head" ] = "Head";
            binding.roles[ "Chest" ] = "Spine";
            binding.roles[ "Hips" ] = "Hip";
            mapping.bindings.push_back( binding );

            // without a mapping only the origin socket resolves
            COgreSocketAttacher attacher;
            ASSERT_TRUE( attacher.Bind( creature.animated, humanoid, GUCEF_NULL ) );
            ASSERT_TRUE( 1 == attacher.GetSocketCount() );
            ASSERT_TRUE( 0 == attacher.FindSocket( CSocketSet::Feet ) );

            // with it every socket but the left hand (no LeftHand role)
            ASSERT_TRUE( attacher.Bind( creature.animated, humanoid, &mapping, 1.5f ) );
            ASSERT_TRUE( 6 == attacher.GetSocketCount() );
            ASSERT_TRUE( fabsf( attacher.GetBoundingRadius() - 1.5f ) < Tolerance );
            ASSERT_TRUE( TSocketSource::InvalidSocket == attacher.FindSocket( CSocketSet::HandLeft ) );
            const UInt32 hand = attacher.FindSocket( CSocketSet::HandRight );
            const UInt32 overhead = attacher.FindSocket( CSocketSet::Overhead );
            const UInt32 feet = attacher.FindSocket( CSocketSet::Feet );
            ASSERT_TRUE( TSocketSource::InvalidSocket != hand && TSocketSource::InvalidSocket != overhead && TSocketSource::InvalidSocket != feet );
            ASSERT_TRUE( attacher.GetResolvedSockets()[ hand ].boneIndex == creature.definition->FindBone( "Tail2" ) );

            // bind pose: Tail2 at ( 0, 1, -0.7 ), the hand 0.08 above it; overhead 0.35 above Head ( 0, 2, 0 ); feet at the origin
            Ogre::Vector3 position;
            Ogre::Quaternion orientation;
            ASSERT_TRUE( GetOgreSocketTransform( attacher, hand, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.ToWorld( Ogre::Vector3( 0.0f, 1.08f, -0.7f ) ), Tolerance ) );
            ASSERT_TRUE( GetOgreSocketTransform( attacher, overhead, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.ToWorld( Ogre::Vector3( 0.0f, 2.35f, 0.0f ) ), Tolerance ) );
            ASSERT_TRUE( GetOgreSocketTransform( attacher, feet, position, orientation ) );
            ASSERT_TRUE( NearOgre( position, creature.node->_getDerivedPosition(), Tolerance ) );
            ASSERT_TRUE( orientation.equals( creature.node->_getDerivedOrientation(), Ogre::Radian( 1.0e-4f ) ) );

            // a static entity: only the origin sockets, scaled by the bounds where asked
            CSocketSet tower;
            CSocketSet::CreateHumanoidDefaults( tower );
            CSocketSet::SSocket top;
            top.name = "top";
            top.offset.position.y = 1.0f;
            top.scaleByBounds = true;
            tower.SetSocket( top );
            Ogre::Entity* cube = creature.sm->createEntity( Ogre::SceneManager::PT_CUBE );
            COgreSocketAttacher towerSockets;
            ASSERT_FALSE( towerSockets.BindStatic( *cube, tower, 2.0f ) );
            Ogre::SceneNode* towerNode = creature.sm->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 10.0f, 0.0f, 5.0f ) );
            towerNode->attachObject( cube );
            ASSERT_TRUE( towerSockets.BindStatic( *cube, tower, 2.0f ) );
            ASSERT_TRUE( 2 == towerSockets.GetSocketCount() );
            ASSERT_TRUE( TSocketSource::InvalidSocket == towerSockets.FindSocket( CSocketSet::Head ) );
            ASSERT_TRUE( GetOgreSocketTransform( towerSockets, towerSockets.FindSocket( "top" ), position, orientation ) );
            ASSERT_TRUE( NearOgre( position, Ogre::Vector3( 10.0f, 2.0f, 5.0f ), Tolerance ) );
            ASSERT_TRUE( GetOgreSocketTransform( towerSockets, towerSockets.FindSocket( CSocketSet::Feet ), position, orientation ) );
            ASSERT_TRUE( NearOgre( position, Ogre::Vector3( 10.0f, 0.0f, 5.0f ), Tolerance ) );
            const TTarget towerTarget = towerSockets.MakeTarget();
            ASSERT_TRUE( towerTarget.baseNode == towerNode && towerTarget.sockets == &towerSockets && 1 == towerTarget.entities.size() );
            // a pose changes nothing on a static entity
            CPose pose;
            creature.definition->GetBindPose( pose );
            towerSockets.UpdatePose( pose );
            ASSERT_TRUE( GetOgreSocketTransform( towerSockets, towerSockets.FindSocket( "top" ), position, orientation ) );
            ASSERT_TRUE( NearOgre( position, Ogre::Vector3( 10.0f, 2.0f, 5.0f ), Tolerance ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Socket effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The creature with the humanoid sockets, a player with the test effects and the creature as its target */
struct SEffectRig
{
    SCreature creature;
    CRigMapping mapping;
    COgreSocketAttacher attacher;
    TLibrary library;
    TPlayer player;
    PLUGINGLUE::OGRE::TEffectTargetId target;

    SEffectRig( void ) : creature(), mapping(), attacher(), library(), player(), target( 0 ) {}

    bool Create( void )
    {
        if ( !creature.Create() || !FillLibrary( library ) )
            return false;
        CSocketSet sockets;
        CSocketSet::CreateHumanoidDefaults( sockets );
        CRigMapping::SBinding binding;
        binding.profileId = "humanoid";
        binding.partial = true;
        binding.roles[ "RightHand" ] = "Tail2";
        binding.roles[ "Head" ] = "Head";
        binding.roles[ "Chest" ] = "Spine";
        binding.roles[ "Hips" ] = "Hip";
        mapping.bindings.push_back( binding );
        if ( !attacher.Bind( creature.animated, sockets, &mapping ) || !player.Initialize( creature.sm, &library ) )
            return false;
        target = player.RegisterTarget( attacher.MakeTarget() );
        return 0 != target;
    }

    UInt32 Playing( void )
    {
        return player.GetStats().playing;
    }

    ~SEffectRig()
    {
        player.Shutdown();
    }
};

/*-------------------------------------------------------------------------*/

/** What a time of the clip shows */
struct SObserved
{
    UInt32 frame;
    UInt32 playing;
    UInt32 particles;
    double checksum;

    SObserved( void ) : frame( 0 ), playing( 0 ), particles( 0 ), checksum( 0.0 ) {}
};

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
TestBridgeLiveAndScrub( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "AnimationEffectBridge: events start and stop effects in time, and scrubbing shows what continuous play shows without double spawns" )
        try
        {
            SEffectRig rig;
            ASSERT_TRUE( rig.Create() );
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
            SObserved observed[ checkCount ];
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
                    Observe( rig.creature.sm, observed[ check ].particles, observed[ check ].checksum );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Socket effect tests: continuous frame " << frame << ": " << observed[ check ].playing
                        << " playing, " << observed[ check ].particles << " particles, " << observed[ check ].checksum );
                    ASSERT_TRUE( CheckPlaying[ check ] == observed[ check ].playing );
                    ++check;
                }
            }
            ASSERT_TRUE( checkCount == check );
            if ( g_particles )
                ASSERT_TRUE( observed[ 1 ].particles > 10 );

            // scrubs forward, backward and repeated give the state of continuous play at each time
            static const UInt32 ScrubOrder[] = { 5, 0, 4, 1, 1, 3, 2, 5, 5, 0 };
            for ( UInt32 s=0; s<sizeof( ScrubOrder ) / sizeof( ScrubOrder[ 0 ] ); ++s )
            {
                const SObserved& expected = observed[ ScrubOrder[ s ] ];
                bridge.SeekTo( clip, (Float32) expected.frame / 60.0f );
                SObserved got;
                got.playing = rig.Playing();
                Observe( rig.creature.sm, got.particles, got.checksum );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Socket effect tests: scrub to frame " << expected.frame << ": " << got.playing
                    << " playing, " << got.particles << " particles, " << got.checksum );
                ASSERT_TRUE( expected.playing == got.playing );
                if ( g_particles )
                    ASSERT_TRUE( expected.particles == got.particles && Near( expected.checksum, got.checksum ) );
            }

            // play on from a scrub: the same as continuous play from the start
            bridge.SeekTo( clip, (Float32) observed[ 4 ].frame / 60.0f );
            for ( UInt32 frame=observed[ 4 ].frame + 1; frame<=200; ++frame )
            {
                rig.player.Update( Step );
                CollectEvents( clip, (Float32) ( frame - 1 ) / 60.0f, (Float32) frame / 60.0f, 1.0f, 0, buffer );
                bridge.Consume( buffer, (Float32) frame / 60.0f );
            }
            SObserved resumed;
            resumed.playing = rig.Playing();
            Observe( rig.creature.sm, resumed.particles, resumed.checksum );
            ASSERT_TRUE( observed[ 5 ].playing == resumed.playing );
            if ( g_particles )
                ASSERT_TRUE( observed[ 5 ].particles == resumed.particles && Near( observed[ 5 ].checksum, resumed.checksum ) );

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
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Socket effect tests: " << e.getFullDescription() );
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
TestBridgeWeightAndClipEnd( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "AnimationEffectBridge: plays below the minimum weight start nothing, stops always apply, slots end with their clip" )
        try
        {
            SEffectRig rig;
            ASSERT_TRUE( rig.Create() );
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
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Socket effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}   /* namespace */

/*-------------------------------------------------------------------------*/

void
PerformAnimationEffectBridgeDataTests( void )
{GUCEF_TRACE;

    TestPayloadAndSeed();
}

/*-------------------------------------------------------------------------*/

void
PerformSocketEffectTests( void )
{GUCEF_TRACE;

    g_particles = SetUpParticles();
    TestAttacherFollowsBone();
    TestAttacherRolesAndOrigin();
    TestBridgeLiveAndScrub();
    TestBridgeWeightAndClipEnd();
    TearDownParticles();
    g_particles = false;
}

/*-------------------------------------------------------------------------*/
