/*
 *  pluginglueOGRE_TestApp: Test application for the Ogre glue modules (pluginglueOGRE, OgrePlugin_GucefVFS, OgreCodec_GucefIMAGE)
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

#include "OgreSceneNode.h"
#include "OgreBillboardChain.h"
#include "OgreRibbonTrail.h"
#include "OgreException.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestSupport.h"
#include "TestEffectLayersArea.h"
#include "TestEffectLayersBeam.h"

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

typedef SFX::CEffectDefinition     TDefinition;
typedef SFX::SEffectLayer          TLayer;
typedef PLUGINGLUE::OGRE::CEffectPlayer         TPlayer;
typedef PLUGINGLUE::OGRE::CEffectTarget         TTarget;
typedef PLUGINGLUE::OGRE::TEffectHandle         THandle;
typedef PLUGINGLUE::OGRE::TEffectTargetId       TTargetId;

const Float32 Step = 1.0f / 60.0f;

bool
Near( double a, double b, double tolerance = 1e-4 )
{
    return fabs( a - b ) <= tolerance * ( 1.0 + fabs( a ) );
}

bool
NearVector( const Ogre::Vector3& a, const Ogre::Vector3& b, double tolerance = 1e-4 )
{
    return Near( a.x, b.x, tolerance ) && Near( a.y, b.y, tolerance ) && Near( a.z, b.z, tolerance );
}

/*-------------------------------------------------------------------------*/

TDefinition
MakeEffect( const char* id, TLayer layer )
{GUCEF_TRACE;

    TDefinition def;
    def.m_id = id;
    def.m_duration = 0.0f;
    def.m_fadeOutTime = 0.25f;
    def.m_category = "attack";
    layer.name = "layer";
    def.m_layers.push_back( layer );
    return def;
}

/*-------------------------------------------------------------------------*/

TLayer
MakeBeamLayer( void )
{GUCEF_TRACE;

    TLayer layer;
    layer.kind = SFX::EFFECTLAYERKIND_BEAM;
    layer.beamSegments = 8;
    layer.beamJitter = 0.5f;
    layer.beamJitterRate = 7.0f;
    layer.beamMaxHops = 3;
    layer.size = 0.2f;
    return layer;
}

/*-------------------------------------------------------------------------*/

/** The first object of a movable type that is visible, NULL for none */
Ogre::MovableObject*
FindVisible( Ogre::SceneManager* sm, const char* type )
{GUCEF_TRACE;

    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( type );
    while ( it.hasMoreElements() )
    {
        Ogre::MovableObject* object = it.getNext();
        if ( object->isVisible() )
            return object;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CountVisible( Ogre::SceneManager* sm, const char* type )
{GUCEF_TRACE;

    UInt32 count = 0;
    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( type );
    while ( it.hasMoreElements() )
        if ( it.getNext()->isVisible() )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

/** The element positions of a chain, from its head */
GUCEF::vector< Ogre::Vector3 >
GetPositions( const Ogre::BillboardChain* chain )
{GUCEF_TRACE;

    GUCEF::vector< Ogre::Vector3 > positions;
    const size_t count = chain->getNumChainElements( 0 );
    for ( size_t i=0; i<count; ++i )
        positions.push_back( chain->getChainElement( 0, i ).position );
    return positions;
}

/*-------------------------------------------------------------------------*/

bool
SamePositions( const GUCEF::vector< Ogre::Vector3 >& a, const GUCEF::vector< Ogre::Vector3 >& b )
{GUCEF_TRACE;

    if ( a.size() != b.size() )
        return false;
    for ( size_t i=0; i<a.size(); ++i )
        if ( !NearVector( a[ i ], b[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestBeam( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect layers: the beam has (segments + 1) elements per hop, exact end points, and is deterministic" )
        try
        {
            SEffectLayerRig a, b, c;
            const TDefinition def = MakeEffect( "fx/beam", MakeBeamLayer() );
            ASSERT_TRUE( a.library.Add( def ) && b.library.Add( def ) && c.library.Add( def ) );
            ASSERT_TRUE( a.player.Initialize( a.sm, &a.library ) && b.player.Initialize( b.sm, &b.library ) && c.player.Initialize( c.sm, &c.library ) );

            const Ogre::Vector3 source( 0, 1, 0 );
            const Ogre::Vector3 first( 10, 1, 0 );
            const Ogre::Vector3 second( 10, 1, 10 );

            SEffectLayerRig* rigs[ 3 ] = { &a, &b, &c };
            THandle handles[ 3 ] = { 0, 0, 0 };
            for ( int i=0; i<3; ++i )
            {
                TPlayer::SPlayParams params;
                params.seed = 31337;
                if ( 2 == i )
                    params.startAge = 30.0f * Step;
                handles[ i ] = rigs[ i ]->player.PlayAt( "fx/beam", source, Ogre::Quaternion::IDENTITY, params );
                ASSERT_TRUE( 0 != handles[ i ] );
                const TTargetId targets[ 2 ] = { rigs[ i ]->player.RegisterTarget( TTarget::AtWorldPosition( first ) ),
                                                 rigs[ i ]->player.RegisterTarget( TTarget::AtWorldPosition( second ) ) };
                ASSERT_TRUE( rigs[ i ]->player.SetBeamTargets( handles[ i ], targets, 2 ) );
            }
            // a: stepped to the age; b: stepped to the same age with other steps; c: started with the age
            for ( UInt32 i=0; i<30; ++i )
                a.player.Update( Step );
            for ( UInt32 i=0; i<6; ++i )
                b.player.Update( 5.0f * Step );
            c.player.Update( 0.0f );

            Ogre::BillboardChain* chain = static_cast< Ogre::BillboardChain* >( FindVisible( a.sm, "BillboardChain" ) );
            ASSERT_TRUE( GUCEF_NULL != chain );
            ASSERT_TRUE( 2 * 9 == chain->getNumChainElements( 0 ) );
            ASSERT_TRUE( 3 * 9 == chain->getMaxChainElements() );   // set to (segments + 1) x the maximum hops on acquire
            const GUCEF::vector< Ogre::Vector3 > pa = GetPositions( chain );
            // the chain runs from its head, the last point, to the attach point
            ASSERT_TRUE( NearVector( pa[ 0 ], second ) && NearVector( pa[ 8 ], first ) && NearVector( pa[ 9 ], first ) && NearVector( pa[ 17 ], source ) );
            // the elements between are off the straight line, but not further than the jitter
            bool jittered = false;
            for ( size_t i=10; i<17; ++i )
            {
                const Ogre::Vector3 onLine = source + ( first - source ) * ( (Float32) ( 17 - i ) / 8.0f );
                const Ogre::Vector3 off = pa[ i ] - onLine;
                if ( off.length() > 1e-3f )
                    jittered = true;
                ASSERT_TRUE( off.length() <= 0.5f * 1.4143f + 1e-3f );
            }
            ASSERT_TRUE( jittered );
            ASSERT_TRUE( Near( 0.2, chain->getChainElement( 0, 5 ).width ) );

            Ogre::BillboardChain* chainB = static_cast< Ogre::BillboardChain* >( FindVisible( b.sm, "BillboardChain" ) );
            Ogre::BillboardChain* chainC = static_cast< Ogre::BillboardChain* >( FindVisible( c.sm, "BillboardChain" ) );
            ASSERT_TRUE( GUCEF_NULL != chainB && GUCEF_NULL != chainC );
            ASSERT_TRUE( SamePositions( pa, GetPositions( chainB ) ) );
            ASSERT_TRUE( SamePositions( pa, GetPositions( chainC ) ) );

            // the noise moves with the age (a cell of the jitter rate later), not by itself
            const GUCEF::vector< Ogre::Vector3 > before = GetPositions( chain );
            for ( UInt32 i=0; i<30; ++i )
                a.player.Update( Step );
            ASSERT_FALSE( SamePositions( before, GetPositions( chain ) ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Effect layer tests: " << e.getFullDescription() );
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
TestBeamTargets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect layers: a beam follows its targets, keeps the hop where a released target was, ends without hops and is pooled" )
        try
        {
            SEffectLayerRig rig;
            TLayer layer = MakeBeamLayer();
            layer.beamMaxHops = 2;
            ASSERT_TRUE( rig.library.Add( MakeEffect( "fx/beam", layer ) ) );
            ASSERT_TRUE( rig.player.Initialize( rig.sm, &rig.library ) );

            const THandle h = rig.player.PlayAt( "fx/beam", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != h );
            rig.player.Update( Step );
            // without targets there is nothing to draw
            ASSERT_TRUE( 0 == CountVisible( rig.sm, "BillboardChain" ) );

            const TTargetId t1 = rig.player.RegisterTarget( TTarget::AtWorldPosition( Ogre::Vector3( 4, 0, 0 ) ) );
            const TTargetId t2 = rig.player.RegisterTarget( TTarget::AtWorldPosition( Ogre::Vector3( 4, 0, 4 ) ) );
            const TTargetId targets[ 3 ] = { t1, t2, t1 };
            ASSERT_TRUE( rig.player.SetBeamTargets( h, targets, 2 ) );
            rig.player.Update( Step );
            Ogre::BillboardChain* chain = static_cast< Ogre::BillboardChain* >( FindVisible( rig.sm, "BillboardChain" ) );
            ASSERT_TRUE( GUCEF_NULL != chain && 18 == chain->getNumChainElements( 0 ) );
            ASSERT_TRUE( NearVector( chain->getChainElement( 0, 0 ).position, Ogre::Vector3( 4, 0, 4 ) ) );

            // a target that moves moves the end of the beam
            ASSERT_TRUE( rig.player.UpdateTarget( t2, TTarget::AtWorldPosition( Ogre::Vector3( -3, 2, 4 ) ) ) );
            rig.player.Update( Step );
            ASSERT_TRUE( NearVector( chain->getChainElement( 0, 0 ).position, Ogre::Vector3( -3, 2, 4 ) ) );

            // a released target leaves its hop where it was
            ASSERT_TRUE( rig.player.ReleaseTarget( t2 ) );
            ASSERT_TRUE( rig.player.IsPlaying( h ) );
            rig.player.Update( Step );
            ASSERT_TRUE( 18 == chain->getNumChainElements( 0 ) );
            ASSERT_TRUE( NearVector( chain->getChainElement( 0, 0 ).position, Ogre::Vector3( -3, 2, 4 ) ) );
            ASSERT_TRUE( NearVector( chain->getChainElement( 0, 8 ).position, Ogre::Vector3( 4, 0, 0 ) ) );

            // a fixed end point
            ASSERT_TRUE( rig.player.SetBeamEnd( h, Ogre::Vector3( 0, 0, 9 ) ) );
            rig.player.Update( Step );
            ASSERT_TRUE( 9 == chain->getNumChainElements( 0 ) );
            ASSERT_TRUE( NearVector( chain->getChainElement( 0, 0 ).position, Ogre::Vector3( 0, 0, 9 ) ) );

            // stopping parks the chain, and playing again makes nothing new
            const UInt32 created = rig.player.GetStats().ogreObjectsCreated;
            ASSERT_TRUE( rig.player.Stop( h, true ) );
            ASSERT_TRUE( 0 == CountVisible( rig.sm, "BillboardChain" ) && 0 == chain->getNumChainElements( 0 ) );
            const THandle again = rig.player.PlayAt( "fx/beam", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != again && rig.player.SetBeamEnd( again, Ogre::Vector3( 1, 1, 1 ) ) );
            rig.player.Update( Step );
            ASSERT_TRUE( created == rig.player.GetStats().ogreObjectsCreated );
            ASSERT_TRUE( 1 == CountVisible( rig.sm, "BillboardChain" ) && 9 == chain->getNumChainElements( 0 ) );

            // a fading stop: the beam fades out and the effect ends
            ASSERT_TRUE( rig.player.Stop( again, false ) );
            for ( UInt32 i=0; i<60; ++i )
                rig.player.Update( Step );
            ASSERT_FALSE( rig.player.IsPlaying( again ) );
            ASSERT_TRUE( 0 == CountVisible( rig.sm, "BillboardChain" ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Effect layer tests: " << e.getFullDescription() );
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
TestTrail( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect layers: the trail follows the attach point on its own node, fades out and is pooled" )
        try
        {
            SEffectLayerRig rig;
            TLayer layer;
            layer.kind = SFX::EFFECTLAYERKIND_TRAIL;
            layer.trailLength = 4.0f;
            layer.trailElements = 16;
            layer.size = 0.3f;
            ASSERT_TRUE( rig.library.Add( MakeEffect( "fx/trail", layer ) ) );
            ASSERT_TRUE( rig.player.Initialize( rig.sm, &rig.library ) );

            const THandle h = rig.player.PlayAt( "fx/trail", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != h );
            rig.player.Update( Step );
            Ogre::RibbonTrail* trail = static_cast< Ogre::RibbonTrail* >( FindVisible( rig.sm, "RibbonTrail" ) );
            ASSERT_TRUE( GUCEF_NULL != trail );
            ASSERT_TRUE( trail->getNodeIterator().hasMoreElements() );      // it tracks the layer's own node
            ASSERT_TRUE( 0 == CountVisible( rig.sm, "Light" ) );            // the anchor of the layer gives no light
            ASSERT_TRUE( 16 == trail->getMaxChainElements() && Near( 4.0, trail->getTrailLength() ) );

            // the attach point moves 6 units along x in a second: the head follows it, the trail is nearly its length
            for ( UInt32 i=1; i<=60; ++i )
            {
                ASSERT_TRUE( rig.player.SetWorldTransform( h, Ogre::Vector3( 0.1f * (Float32) i, 0, 0 ) ) );
                rig.player.Update( Step );
            }
            ASSERT_TRUE( 16 == trail->getNumChainElements( 0 ) );
            const Ogre::BillboardChain::Element head = trail->getChainElement( 0, 0 );
            const Ogre::BillboardChain::Element tail = trail->getChainElement( 0, 15 );
            ASSERT_TRUE( Near( 6.0, head.position.x, 1e-3 ) );
            ASSERT_TRUE( head.position.x - tail.position.x > 3.25f && head.position.x - tail.position.x <= 4.0f + 1e-3f );
            ASSERT_TRUE( Near( 0.3, head.width ) );
            // the colour falls off along the trail: the tail is clearer than the head
            ASSERT_TRUE( head.colour.a > 0.9f && tail.colour.a < head.colour.a * 0.2f );

            // stopping parks the trail and its node; playing again makes nothing new
            const UInt32 created = rig.player.GetStats().ogreObjectsCreated;
            ASSERT_TRUE( rig.player.Stop( h, true ) );
            ASSERT_TRUE( 0 == CountVisible( rig.sm, "RibbonTrail" ) );
            ASSERT_FALSE( trail->getNodeIterator().hasMoreElements() );
            const THandle again = rig.player.PlayAt( "fx/trail", Ogre::Vector3( 50, 0, 0 ) );
            ASSERT_TRUE( 0 != again );
            rig.player.Update( Step );
            ASSERT_TRUE( created == rig.player.GetStats().ogreObjectsCreated );
            ASSERT_TRUE( trail->getNodeIterator().hasMoreElements() && 1 == CountVisible( rig.sm, "RibbonTrail" ) );
            ASSERT_TRUE( Near( 50.0, trail->getChainElement( 0, 0 ).position.x ) );     // the old history is gone

            // a fading stop keeps the trail where it was while it fades
            ASSERT_TRUE( rig.player.SetWorldTransform( again, Ogre::Vector3( 51, 0, 0 ) ) );
            rig.player.Update( Step );
            ASSERT_TRUE( rig.player.Stop( again, false ) );
            ASSERT_TRUE( rig.player.SetWorldTransform( again, Ogre::Vector3( 80, 0, 0 ) ) );
            rig.player.Update( Step );
            ASSERT_TRUE( Near( 51.0, trail->getChainElement( 0, 0 ).position.x, 1e-3 ) );
            for ( UInt32 i=0; i<60; ++i )
                rig.player.Update( Step );
            ASSERT_FALSE( rig.player.IsPlaying( again ) );
            ASSERT_TRUE( 0 == CountVisible( rig.sm, "RibbonTrail" ) );
            ASSERT_FALSE( trail->getNodeIterator().hasMoreElements() );

            // the player goes with a trail playing
            ASSERT_TRUE( 0 != rig.player.PlayAt( "fx/trail", Ogre::Vector3::ZERO ) );
            rig.player.Update( Step );
            rig.player.Shutdown();
            ASSERT_FALSE( rig.player.IsInitialized() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Effect layer tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformEffectLayersBeamTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.EffectLayersBeam" );

    const CORE::CString reason = GetEffectLayerSkipReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "Effect layers (beam): the Ogre systems with the OpenGL 3+ render system and a headless window" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpEffectLayerOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Effect layer tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !reason.IsNULLOrEmpty() )
        return;

    if ( ready )
    {
        TestBeam();
        TestBeamTargets();
        TestTrail();
    }
    TearDownEffectLayerOgre();
}

/*-------------------------------------------------------------------------*/
