/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#include "OgreRoot.h"
#include "OgreCamera.h"
#include "OgreSceneNode.h"
#include "OgreItem.h"
#include "OgreSubItem.h"
#include "OgreMesh2.h"
#include "OgreLight.h"
#include "OgreBillboard.h"
#include "OgreBillboardSet.h"
#include "OgreBillboardChain.h"
#include "OgreRibbonTrail.h"
#include "OgreForwardPlusBase.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbsDatablock.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestOgreNextAllocationCounter.h"
#include "TestOgreNextEffects.h"
#include "TestOgreNextEffectLayers.h"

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

typedef SFX::CEffectDefinition                    TDefinition;
typedef SFX::SEffectLayer                         TLayer;
typedef PLUGINGLUE::OGRENEXT::CEffectPlayer       TPlayer;
typedef PLUGINGLUE::OGRENEXT::CEffectTarget       TTarget;
typedef PLUGINGLUE::OGRENEXT::TEffectHandle       THandle;
typedef PLUGINGLUE::OGRENEXT::TEffectTargetId     TTargetId;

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
    def.m_category = "area";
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

/** The element positions of a chain, from its head */
GUCEF::vector< Ogre::Vector3 >
GetPositions( const Ogre::v1::BillboardChain* chain )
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
            CEffectTestRig a, b, c;
            const TDefinition def = MakeEffect( "fx/beam", MakeBeamLayer() );
            ASSERT_TRUE( a.library.Add( def ) && b.library.Add( def ) && c.library.Add( def ) );
            ASSERT_TRUE( a.player.Initialize( a.sm, &a.library ) && b.player.Initialize( b.sm, &b.library ) && c.player.Initialize( c.sm, &c.library ) );

            const Ogre::Vector3 source( 0, 1, 0 );
            const Ogre::Vector3 first( 10, 1, 0 );
            const Ogre::Vector3 second( 10, 1, 10 );

            CEffectTestRig* rigs[ 3 ] = { &a, &b, &c };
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

            Ogre::v1::BillboardChain* chain = static_cast< Ogre::v1::BillboardChain* >( FindShown( a.sm, "BillboardChain" ) );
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

            Ogre::v1::BillboardChain* chainB = static_cast< Ogre::v1::BillboardChain* >( FindShown( b.sm, "BillboardChain" ) );
            Ogre::v1::BillboardChain* chainC = static_cast< Ogre::v1::BillboardChain* >( FindShown( c.sm, "BillboardChain" ) );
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
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect layer tests: " << e.getFullDescription() );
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
            CEffectTestRig rig;
            TLayer layer = MakeBeamLayer();
            layer.beamMaxHops = 2;
            ASSERT_TRUE( rig.library.Add( MakeEffect( "fx/beam", layer ) ) );
            ASSERT_TRUE( rig.player.Initialize( rig.sm, &rig.library ) );

            const THandle h = rig.player.PlayAt( "fx/beam", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != h );
            rig.player.Update( Step );
            // without targets there is nothing to draw
            ASSERT_TRUE( 0 == CountObjects( rig.sm, "BillboardChain", true ) );

            const TTargetId t1 = rig.player.RegisterTarget( TTarget::AtWorldPosition( Ogre::Vector3( 4, 0, 0 ) ) );
            const TTargetId t2 = rig.player.RegisterTarget( TTarget::AtWorldPosition( Ogre::Vector3( 4, 0, 4 ) ) );
            const TTargetId targets[ 3 ] = { t1, t2, t1 };
            ASSERT_TRUE( rig.player.SetBeamTargets( h, targets, 2 ) );
            rig.player.Update( Step );
            Ogre::v1::BillboardChain* chain = static_cast< Ogre::v1::BillboardChain* >( FindShown( rig.sm, "BillboardChain" ) );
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
            ASSERT_TRUE( 0 == CountObjects( rig.sm, "BillboardChain", true ) );
            const THandle again = rig.player.PlayAt( "fx/beam", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != again && rig.player.SetBeamEnd( again, Ogre::Vector3( 1, 1, 1 ) ) );
            rig.player.Update( Step );
            ASSERT_TRUE( created == rig.player.GetStats().ogreObjectsCreated );
            ASSERT_TRUE( 1 == CountObjects( rig.sm, "BillboardChain", true ) && 9 == chain->getNumChainElements( 0 ) );

            // a fading stop: the beam fades out and the effect ends
            ASSERT_TRUE( rig.player.Stop( again, false ) );
            for ( UInt32 i=0; i<60; ++i )
                rig.player.Update( Step );
            ASSERT_FALSE( rig.player.IsPlaying( again ) );
            ASSERT_TRUE( 0 == CountObjects( rig.sm, "BillboardChain", true ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect layer tests: " << e.getFullDescription() );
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
            CEffectTestRig rig;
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
            Ogre::v1::RibbonTrail* trail = static_cast< Ogre::v1::RibbonTrail* >( FindShown( rig.sm, "RibbonTrail" ) );
            ASSERT_TRUE( GUCEF_NULL != trail );
            ASSERT_TRUE( trail->getNodeIterator().hasMoreElements() );      // it tracks the layer's own node
            ASSERT_TRUE( 0 == CountObjects( rig.sm, "Light", true ) );      // the anchor of the layer gives no light
            ASSERT_TRUE( 16 == trail->getMaxChainElements() && Near( 4.0, trail->getTrailLength() ) );

            // the attach point moves 6 units along x in a second: the head follows it, the trail is nearly its length
            for ( UInt32 i=1; i<=60; ++i )
            {
                ASSERT_TRUE( rig.player.SetWorldTransform( h, Ogre::Vector3( 0.1f * (Float32) i, 0, 0 ) ) );
                rig.player.Update( Step );
            }
            ASSERT_TRUE( 16 == trail->getNumChainElements( 0 ) );
            const Ogre::v1::BillboardChain::Element head = trail->getChainElement( 0, 0 );
            const Ogre::v1::BillboardChain::Element tail = trail->getChainElement( 0, 15 );
            ASSERT_TRUE( Near( 6.0, head.position.x, 1e-3 ) );
            ASSERT_TRUE( head.position.x - tail.position.x > 3.25f && head.position.x - tail.position.x <= 4.0f + 1e-3f );
            ASSERT_TRUE( Near( 0.3, head.width ) );
            // the colour falls off along the trail: the tail is clearer than the head
            ASSERT_TRUE( head.colour.a > 0.9f && tail.colour.a < head.colour.a * 0.2f );

            // stopping parks the trail and its node; playing again makes nothing new
            const UInt32 created = rig.player.GetStats().ogreObjectsCreated;
            ASSERT_TRUE( rig.player.Stop( h, true ) );
            ASSERT_TRUE( 0 == CountObjects( rig.sm, "RibbonTrail", true ) );
            ASSERT_FALSE( trail->getNodeIterator().hasMoreElements() );
            const THandle again = rig.player.PlayAt( "fx/trail", Ogre::Vector3( 50, 0, 0 ) );
            ASSERT_TRUE( 0 != again );
            rig.player.Update( Step );
            ASSERT_TRUE( created == rig.player.GetStats().ogreObjectsCreated );
            ASSERT_TRUE( trail->getNodeIterator().hasMoreElements() && 1 == CountObjects( rig.sm, "RibbonTrail", true ) );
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
            ASSERT_TRUE( 0 == CountObjects( rig.sm, "RibbonTrail", true ) );
            ASSERT_FALSE( trail->getNodeIterator().hasMoreElements() );

            // the player goes with a trail playing
            ASSERT_TRUE( 0 != rig.player.PlayAt( "fx/trail", Ogre::Vector3::ZERO ) );
            rig.player.Update( Step );
            rig.player.Shutdown();
            ASSERT_FALSE( rig.player.IsInitialized() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect layer tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The shown billboard set that uses a datablock, NULL when there is none */
Ogre::v1::BillboardSet*
FindActiveSet( Ogre::SceneManager* sm, const char* datablockName )
{GUCEF_TRACE;

    Ogre::SceneManager::MovableObjectIterator objects = sm->getMovableObjectIterator( "BillboardSet" );
    while ( objects.hasMoreElements() )
    {
        Ogre::v1::BillboardSet* set = static_cast< Ogre::v1::BillboardSet* >( objects.getNext() );
        if ( GUCEF_NULL == set->getDatablock() )
        {
            // the set takes its datablock with its buffers, which it makes when it is drawn
            set->beginBillboards( 0 );
            set->endBillboards();
        }
        const Ogre::String* name = GUCEF_NULL != set->getDatablock() ? set->getDatablock()->getNameStr() : GUCEF_NULL;
        if ( set->getVisible() && GUCEF_NULL != name && *name == datablockName )
            return set;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
TestGroundDecal( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect layers: ground decal size, height, fill quad, fallback material and pooling" )
        try
        {
            CEffectTestRig rig;
            TLayer layer;
            layer.kind = SFX::EFFECTLAYERKIND_GROUNDDECAL;
            layer.decalUsePlayRadius = true;
            layer.duration = 2.0f;
            layer.fillMaterial = EffectTestDatablock;
            layer.fillCurve.AddPoint( 0.0f, 0.0f );
            layer.fillCurve.AddPoint( 1.0f, 1.0f );
            TDefinition def = MakeEffect( "fx/decal", layer );
            def.m_duration = 2.0f;
            ASSERT_TRUE( rig.library.Add( def ) );
            ASSERT_TRUE( rig.player.Initialize( rig.sm, &rig.library ) );
            rig.player.SetGroundHeight( 2.0f );

            TPlayer::SPlayParams params;
            params.radius = 3.0f;
            THandle h = rig.player.PlayAt( "fx/decal", Ogre::Vector3( 5, 10, 7 ), Ogre::Quaternion::IDENTITY, params );
            ASSERT_TRUE( 0 != h );
            for ( UInt32 i=0; i<60; ++i )
                rig.player.Update( Step );

            // no material in the layer: the fallback material; the fill quad has its own
            Ogre::v1::BillboardSet* decal = FindActiveSet( rig.sm, "gucef/effects/decal_fallback" );
            Ogre::v1::BillboardSet* fill = FindActiveSet( rig.sm, EffectTestDatablock );
            ASSERT_TRUE( GUCEF_NULL != decal && GUCEF_NULL != fill );
            ASSERT_TRUE( 1 == decal->getNumBillboards() && 1 == fill->getNumBillboards() );
            ASSERT_TRUE( Ogre::v1::BBT_PERPENDICULAR_COMMON == decal->getBillboardType() );
            ASSERT_TRUE( decal->getCommonDirection().y == 1.0f && decal->getCommonUpVector().z == 1.0f );

            ASSERT_TRUE( Near( 6.0, decal->getDefaultWidth() ) && Near( 6.0, decal->getDefaultHeight() ) );    // 2 x the play radius
            const Ogre::Vector3 position = decal->getParentSceneNode()->_getDerivedPositionUpdated();
            ASSERT_TRUE( Near( 5.0, position.x ) && Near( 7.0, position.z ) );
            ASSERT_TRUE( Near( 2.0 + 0.06, position.y ) );      // the ground height and 0.02 x the radius
            ASSERT_TRUE( fill->getParentSceneNode()->_getDerivedPositionUpdated().y > position.y );

            // the fill follows its curve over the layer time: half way after one of two seconds
            ASSERT_TRUE( Near( 3.0, fill->getDefaultWidth(), 0.02 ) );
            for ( UInt32 i=0; i<30; ++i )
                rig.player.Update( Step );
            ASSERT_TRUE( Near( 4.5, fill->getDefaultWidth(), 0.02 ) );

            // the radius is the gameplay radius at any time
            ASSERT_TRUE( rig.player.SetRadius( h, 4.0f ) );
            rig.player.Update( Step );
            ASSERT_TRUE( Near( 8.0, decal->getDefaultWidth() ) );

            // the ground height follows the player's flat ground
            rig.player.SetGroundHeight( 5.0f );
            rig.player.Update( Step );
            ASSERT_TRUE( Near( 5.0 + 0.08, decal->getParentSceneNode()->_getDerivedPositionUpdated().y ) );

            // stopping parks the quads, and playing again makes nothing new
            const UInt32 created = rig.player.GetStats().ogreObjectsCreated;
            ASSERT_TRUE( rig.player.Stop( h, true ) );
            ASSERT_TRUE( GUCEF_NULL == FindActiveSet( rig.sm, "gucef/effects/decal_fallback" ) );
            ASSERT_TRUE( 0 == decal->getNumBillboards() );
            ASSERT_TRUE( 0 != rig.player.PlayAt( "fx/decal", Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, params ) );
            rig.player.Update( Step );
            ASSERT_TRUE( created == rig.player.GetStats().ogreObjectsCreated );
            ASSERT_TRUE( GUCEF_NULL != FindActiveSet( rig.sm, "gucef/effects/decal_fallback" ) );

            // an existing material of the layer is used as it is
            TLayer own = layer;
            own.material = EffectTestDatablock;
            own.fillMaterial = "";
            ASSERT_TRUE( rig.library.Add( MakeEffect( "fx/decal2", own ) ) );
            rig.player.StopAll( true );
            ASSERT_TRUE( 0 != rig.player.PlayAt( "fx/decal2", Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, params ) );
            rig.player.Update( Step );
            ASSERT_TRUE( 1 == CountObjects( rig.sm, "BillboardSet", true ) );
            ASSERT_TRUE( GUCEF_NULL != FindActiveSet( rig.sm, EffectTestDatablock ) && GUCEF_NULL == FindActiveSet( rig.sm, "gucef/effects/decal_fallback" ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect layer tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

TLayer
MakeIconLayer( UInt32 cell, bool showStacks )
{GUCEF_TRACE;

    TLayer layer;
    layer.kind = SFX::EFFECTLAYERKIND_ICON;
    layer.material = EffectTestDatablock;
    layer.iconCell = cell;
    layer.iconColumns = 4;
    layer.iconRows = 4;
    layer.iconShowStacks = showStacks;
    layer.iconDigitCell = 10;
    layer.size = 0.5f;
    return layer;
}

/*-------------------------------------------------------------------------*/

void
TestIcons( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect layers: the icon row of a target is ordered by priority, shows stack digits and is rebuilt on change" )
        try
        {
            CEffectTestRig rig;
            TDefinition low = MakeEffect( "fx/icon/low", MakeIconLayer( 0, true ) );
            low.m_priority = 1;
            TDefinition high = MakeEffect( "fx/icon/high", MakeIconLayer( 3, false ) );
            high.m_priority = 5;
            ASSERT_TRUE( rig.library.Add( low ) && rig.library.Add( high ) );
            ASSERT_TRUE( rig.player.Initialize( rig.sm, &rig.library ) );
            Ogre::Camera* camera = rig.sm->createCamera( "iconcamera" );       // looks down -Z: its right is +X
            Ogre::SceneNode* cameraNode = rig.sm->getRootSceneNode()->createChildSceneNode();
            camera->detachFromParent();
            cameraNode->attachObject( camera );

            Ogre::SceneNode* node = rig.sm->getRootSceneNode()->createChildSceneNode();
            node->setPosition( 10, 0, 10 );
            const PLUGINGLUE::OGRENEXT::TEffectTargetId target = rig.player.RegisterTarget( TTarget( node, 1.0f ) );
            ASSERT_TRUE( 0 != target );

            TPlayer::SPlayParams params;
            params.stacks = 3;
            const THandle hLow = rig.player.Play( "fx/icon/low", target, params );
            const THandle hHigh = rig.player.Play( "fx/icon/high", target, params );
            ASSERT_TRUE( 0 != hLow && 0 != hHigh );
            rig.player.Update( Step );

            // one set of the atlas material: the high priority icon, the low priority icon and its digit "3"
            Ogre::v1::BillboardSet* set = FindActiveSet( rig.sm, EffectTestDatablock );
            ASSERT_TRUE( GUCEF_NULL != set );
            ASSERT_TRUE( 3 == set->getNumBillboards() );
            ASSERT_TRUE( Ogre::v1::BBT_POINT == set->getBillboardType() );
            const Ogre::v1::Billboard* first = set->getBillboard( 0 );
            const Ogre::v1::Billboard* second = set->getBillboard( 1 );
            const Ogre::v1::Billboard* digit = set->getBillboard( 2 );
            ASSERT_TRUE( first->getPosition().x < second->getPosition().x && second->getPosition().x < digit->getPosition().x );
            ASSERT_TRUE( Near( 10.0, ( first->getPosition().x + digit->getPosition().x ) * 0.5, 0.3 ) );       // centred on the target
            ASSERT_TRUE( Near( first->getPosition().y, second->getPosition().y ) && Near( 10.0, first->getPosition().z ) );
            ASSERT_TRUE( Near( 0.5, first->getOwnWidth() ) && Near( 0.25, digit->getOwnWidth() ) );
            // cell 3 of 4x4: column 3, row 0; cell 0; digit 3 = cell 13: column 1, row 3
            ASSERT_TRUE( Near( 0.75, first->getTexcoordRect().left ) && Near( 0.0, first->getTexcoordRect().top ) );
            ASSERT_TRUE( Near( 0.0, second->getTexcoordRect().left ) && Near( 0.0, second->getTexcoordRect().top ) );
            ASSERT_TRUE( Near( 0.25, digit->getTexcoordRect().left ) && Near( 0.75, digit->getTexcoordRect().top ) );

            // more stacks: two digits; the stacks change through the player
            ASSERT_TRUE( rig.player.SetStacks( hLow, 12 ) );
            rig.player.Update( Step );
            ASSERT_TRUE( 4 == set->getNumBillboards() );

            // an icon that stops leaves the row
            ASSERT_TRUE( rig.player.Stop( hHigh, true ) );
            ASSERT_TRUE( 3 == set->getNumBillboards() );

            // the camera turned: the row follows its right vector
            cameraNode->setOrientation( Ogre::Quaternion( Ogre::Degree( 90 ), Ogre::Vector3::UNIT_Y ) );
            rig.player.Update( Step );
            const Ogre::Vector3 a = set->getBillboard( 0 )->getPosition();
            const Ogre::Vector3 b = set->getBillboard( 1 )->getPosition();
            ASSERT_TRUE( Near( a.x, b.x ) && !Near( a.z, b.z ) );

            // releasing the target ends its icons and empties the set
            const UInt32 created = rig.player.GetStats().ogreObjectsCreated;
            ASSERT_TRUE( rig.player.ReleaseTarget( target ) );
            ASSERT_TRUE( 0 == set->getNumBillboards() );
            ASSERT_TRUE( GUCEF_NULL == FindActiveSet( rig.sm, EffectTestDatablock ) );

            // the set comes back from the pool
            const PLUGINGLUE::OGRENEXT::TEffectTargetId again = rig.player.RegisterTarget( TTarget( node, 1.0f ) );
            ASSERT_TRUE( 0 != rig.player.Play( "fx/icon/high", again ) );
            rig.player.Update( Step );
            ASSERT_TRUE( 1 == FindActiveSet( rig.sm, EffectTestDatablock )->getNumBillboards() );
            ASSERT_TRUE( created == rig.player.GetStats().ogreObjectsCreated );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect layer tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
FindShellItem( Ogre::SceneManager* sm )
{GUCEF_TRACE;

    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( "Item" );
    while ( it.hasMoreElements() )
    {
        Ogre::Item* item = static_cast< Ogre::Item* >( it.getNext() );
        if ( item->getMesh()->getName() == "pluginglueOGRENEXT_TestApp/ShellMesh" )
            return item;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
TestMeshShell( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect layers: the mesh shell scales with its target, fades through material clones and is pooled" )
        try
        {
            CEffectTestRig rig;
            Ogre::SceneNode* sourceNode = GUCEF_NULL;
            Ogre::Item* sourceItem = MakeEffectTestItem( rig.sm, "pluginglueOGRENEXT_TestApp/ShellMesh", sourceNode );
            sourceNode->detachObject( sourceItem );
            rig.sm->destroyItem( sourceItem );
            TLayer layer;
            layer.kind = SFX::EFFECTLAYERKIND_MESHSHELL;
            layer.mesh = "pluginglueOGRENEXT_TestApp/ShellMesh";
            layer.size = 1.5f;
            layer.scaleWithTarget = true;
            TDefinition def = MakeEffect( "fx/shell", layer );
            layer.name = "half";
            layer.colour = MATH::TFloat32LinearColour( 1.0f, 1.0f, 1.0f, 0.5f );
            TDefinition half = MakeEffect( "fx/shell/half", layer );
            ASSERT_TRUE( rig.library.Add( def ) && rig.library.Add( half ) );
            ASSERT_TRUE( rig.player.Initialize( rig.sm, &rig.library ) );

            Ogre::SceneNode* node = rig.sm->getRootSceneNode()->createChildSceneNode();
            node->setPosition( 1, 2, 3 );
            const PLUGINGLUE::OGRENEXT::TEffectTargetId target = rig.player.RegisterTarget( TTarget( node, 2.0f ) );
            const THandle h = rig.player.Play( "fx/shell", target );
            ASSERT_TRUE( 0 != h );
            rig.player.Update( Step );

            Ogre::Item* item = FindShellItem( rig.sm );
            ASSERT_TRUE( GUCEF_NULL != item && item->getVisible() );
            Ogre::SceneNode* shellNode = item->getParentSceneNode();
            ASSERT_TRUE( Near( 3.0, shellNode->getScale().x ) && Near( 3.0, shellNode->getScale().y ) );        // size x the target radius
            ASSERT_TRUE( Near( 1.0, shellNode->_getDerivedPositionUpdated().x ) && Near( 3.0, shellNode->_getDerivedPositionUpdated().z ) );
            ASSERT_TRUE( GetDatablockName( item, 0 ) == EffectTestBodyDatablock );     // opaque: the mesh's own material

            // the target grows: the shell follows through the next step
            ASSERT_TRUE( rig.player.UpdateTarget( target, TTarget( node, 4.0f ) ) );
            rig.player.Update( Step );
            ASSERT_TRUE( Near( 6.0, shellNode->getScale().x ) );

            // half alpha: the clone of step 4 of 8, the same for every shell of that material
            const THandle hHalf = rig.player.Play( "fx/shell/half", target );
            ASSERT_TRUE( 0 != hHalf );
            rig.player.Update( Step );
            UInt32 clones = 0;
            Ogre::SceneManager::MovableObjectIterator it = rig.sm->getMovableObjectIterator( "Item" );
            while ( it.hasMoreElements() )
            {
                Ogre::Item* e = static_cast< Ogre::Item* >( it.getNext() );
                const Ogre::String name = GetDatablockName( e, 0 );
                if ( name.find( "gupvfxshell/" ) == 0 && name.rfind( "#a4" ) == name.size() - 3 )
                {
                    ++clones;
                    const Ogre::HlmsPbsDatablock* datablock = static_cast< const Ogre::HlmsPbsDatablock* >( e->getSubItem( 0 )->getDatablock() );
                    ASSERT_TRUE( Near( 0.5, datablock->getTransparency() ) && Ogre::HlmsPbsDatablock::Fade == datablock->getTransparencyMode() );
                    ASSERT_FALSE( datablock->getMacroblock()->mDepthWrite );
                    ASSERT_TRUE( 214 == e->getRenderQueueGroup() );
                }
            }
            ASSERT_TRUE( 1 == clones );

            // stopping hides and parks; playing again makes no new Ogre object
            const UInt32 created = rig.player.GetStats().ogreObjectsCreated;
            rig.player.StopAll( true );
            ASSERT_TRUE( 0 == CountObjects( rig.sm, "Item", true ) );
            ASSERT_TRUE( 0 != rig.player.Play( "fx/shell", target ) );
            rig.player.Update( Step );
            ASSERT_TRUE( created == rig.player.GetStats().ogreObjectsCreated );
            ASSERT_TRUE( 1 == CountObjects( rig.sm, "Item", true ) );

            // a fading stop: the alpha steps down until the shell is gone
            rig.player.StopAll( false );
            for ( UInt32 i=0; i<60; ++i )
                rig.player.Update( Step );
            ASSERT_TRUE( 0 == rig.player.GetStats().playing );
            ASSERT_TRUE( 0 == CountObjects( rig.sm, "Item", true ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect layer tests: " << e.getFullDescription() );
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
TestLight( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect layers: the light has its range and colour, flickers deterministically, counts for the budget and is pooled" )
        try
        {
            TLayer layer;
            layer.kind = SFX::EFFECTLAYERKIND_LIGHT;
            layer.lightRange = 5.0f;
            layer.lightFlicker = 0.5f;
            layer.lightFlickerRate = 7.0f;
            layer.colour = MATH::TFloat32LinearColour( 1.0f, 0.5f, 0.25f, 1.0f );
            TDefinition def = MakeEffect( "fx/light", layer );

            CEffectTestRig a, b;
            ASSERT_TRUE( a.library.Add( def ) && b.library.Add( def ) );
            ASSERT_TRUE( a.player.Initialize( a.sm, &a.library ) && b.player.Initialize( b.sm, &b.library ) );

            TPlayer::SPlayParams params;
            params.seed = 77;
            ASSERT_TRUE( 0 != a.player.PlayAt( "fx/light", Ogre::Vector3( 1, 2, 3 ), Ogre::Quaternion::IDENTITY, params ) );
            for ( UInt32 i=0; i<30; ++i )
                a.player.Update( Step );
            TPlayer::SPlayParams seeked = params;
            seeked.startAge = 30.0f * Step;
            ASSERT_TRUE( 0 != b.player.PlayAt( "fx/light", Ogre::Vector3( 1, 2, 3 ), Ogre::Quaternion::IDENTITY, seeked ) );

            Ogre::Light* light = static_cast< Ogre::Light* >( FindShown( a.sm, "Light" ) );
            Ogre::Light* seekedLight = static_cast< Ogre::Light* >( FindShown( b.sm, "Light" ) );
            ASSERT_TRUE( GUCEF_NULL != light && GUCEF_NULL != seekedLight );
            ASSERT_TRUE( Ogre::Light::LT_POINT == light->getType() );
            ASSERT_TRUE( Near( 5.0, light->getAttenuationRange() ) );
            // lights without shadows reach the materials through Forward+, which the player switches on
            ASSERT_TRUE( GUCEF_NULL != a.sm->getForwardPlus() );
            ASSERT_TRUE( Near( 1.0, light->getParentSceneNode()->_getDerivedPositionUpdated().x ) && Near( 3.0, light->getParentSceneNode()->_getDerivedPositionUpdated().z ) );
            const Ogre::ColourValue d = light->getDiffuseColour();
            ASSERT_TRUE( d.r >= 0.5f - 1e-4f && d.r <= 1.0f + 1e-4f && d.g >= 0.25f - 1e-4f && d.g <= 0.5f + 1e-4f && d.b >= 0.125f - 1e-4f && d.b <= 0.25f + 1e-4f );
            ASSERT_TRUE( Near( d.g / d.r, 0.5 ) && Near( d.b / d.r, 0.25 ) );
            // a play with a start age shows what stepping to that age shows
            const Ogre::ColourValue s = seekedLight->getDiffuseColour();
            ASSERT_TRUE( Near( d.r, s.r, 1e-4 ) && Near( d.g, s.g, 1e-4 ) && Near( d.b, s.b, 1e-4 ) );
            // and the flicker moves
            bool moved = false;
            for ( UInt32 i=0; i<30 && !moved; ++i )
            {
                a.player.Update( Step );
                moved = !Near( light->getDiffuseColour().r, d.r, 1e-4 );
            }
            ASSERT_TRUE( moved );

            // the budget counts one light per effect: with room for one, the one with the higher priority stays
            CEffectTestRig c;
            TDefinition lowDef = def; lowDef.m_id = "fx/light/low"; lowDef.m_priority = 1;
            TDefinition highDef = def; highDef.m_id = "fx/light/high"; highDef.m_priority = 9;
            ASSERT_TRUE( c.library.Add( lowDef ) && c.library.Add( highDef ) && c.player.Initialize( c.sm, &c.library ) );
            c.player.SetBudget( "area", TPlayer::SBudget( 0, 0, 1 ) );
            const THandle low = c.player.PlayAt( "fx/light/low", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != low );
            const THandle high = c.player.PlayAt( "fx/light/high", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != high && c.player.IsPlaying( high ) && !c.player.IsPlaying( low ) );
            ASSERT_TRUE( 1 == c.player.GetStats().playing && 1 == c.player.GetStats().evictions );
            c.player.Update( Step );
            ASSERT_TRUE( 1 == CountObjects( c.sm, "Light", true ) );

            // beyond the cull distance the light is off; stopping parks it and a replay makes nothing new
            Ogre::Camera* camera = c.sm->createCamera( "lightcamera" );
            Ogre::SceneNode* cameraNode = c.sm->getRootSceneNode()->createChildSceneNode();
            camera->detachFromParent();
            cameraNode->attachObject( camera );
            cameraNode->setPosition( 0, 0, 500 );
            c.player.SetCamera( camera );
            TDefinition culled = def; culled.m_id = "fx/light/culled"; culled.m_cullDistance = 100.0f;
            ASSERT_TRUE( c.library.Add( culled ) );
            c.player.ClearBudgets();
            c.player.StopAll( true );
            ASSERT_TRUE( 0 != c.player.PlayAt( "fx/light/culled", Ogre::Vector3::ZERO ) );
            c.player.Update( Step );
            ASSERT_TRUE( 0 == CountObjects( c.sm, "Light", true ) );
            const UInt32 created = c.player.GetStats().ogreObjectsCreated;
            c.player.StopAll( true );
            c.player.SetCamera( GUCEF_NULL );
            ASSERT_TRUE( 0 != c.player.PlayAt( "fx/light/high", Ogre::Vector3::ZERO ) );
            c.player.Update( Step );
            ASSERT_TRUE( created == c.player.GetStats().ogreObjectsCreated );
            ASSERT_TRUE( 1 == CountObjects( c.sm, "Light", true ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect layer tests: " << e.getFullDescription() );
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
TestDissolve( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect layers: a dissolving item blends in the queue group after the sky, and its own datablock and queue group come back" )
        try
        {
            CEffectTestRig rig;
            TLayer layer;
            layer.kind = SFX::EFFECTLAYERKIND_TINT;
            layer.colour = MATH::TFloat32LinearColour( 1.0f, 0.5f, 0.0f, 1.0f );
            layer.tintStrength = 0.5f;
            layer.duration = 2.0f;
            layer.tintDissolveCurve.AddPoint( 0.0f, 0.0f );
            layer.tintDissolveCurve.AddPoint( 1.0f, 1.0f );
            TDefinition def = MakeEffect( "fx/dissolve", layer );
            def.m_duration = 2.0f;
            def.m_fadeOutTime = 0.0f;
            ASSERT_TRUE( rig.library.Add( def ) && rig.player.Initialize( rig.sm, &rig.library ) );

            Ogre::SceneNode* node = GUCEF_NULL;
            Ogre::Item* item = MakeEffectTestItem( rig.sm, "pluginglueOGRENEXT_TestApp/DissolveMesh", node );
            const UInt8 queueGroup = item->getRenderQueueGroup();
            TTarget description( node, 1.0f );
            description.entities.push_back( item );
            const TTargetId target = rig.player.RegisterTarget( description );
            const THandle h = rig.player.Play( "fx/dissolve", target );
            ASSERT_TRUE( 0 != h );
            for ( UInt32 i=0; i<60; ++i )
                rig.player.Update( Step );

            const Ogre::HlmsPbsDatablock* tinted = static_cast< const Ogre::HlmsPbsDatablock* >( item->getSubItem( 0 )->getDatablock() );
            ASSERT_TRUE( GetDatablockName( item, 0 ) != EffectTestBodyDatablock );
            ASSERT_TRUE( Ogre::HlmsPbsDatablock::Fade == tinted->getTransparencyMode() && tinted->getTransparency() > 0.05f && tinted->getTransparency() < 0.95f );
            ASSERT_FALSE( tinted->getMacroblock()->mDepthWrite );
            ASSERT_TRUE( tinted->getDiffuse().x > 0.3f && tinted->getEmissive().x > 0.0f );
            ASSERT_TRUE( 214 == item->getRenderQueueGroup() );
            // the datablock of the item itself is as it was
            const Ogre::HlmsPbsDatablock* own = static_cast< const Ogre::HlmsPbsDatablock* >( Ogre::Root::getSingleton().getHlmsManager()->getDatablockNoDefault( EffectTestBodyDatablock ) );
            ASSERT_TRUE( Near( 0.2, own->getDiffuse().x ) && Ogre::HlmsPbsDatablock::None == own->getTransparencyMode() );

            ASSERT_TRUE( rig.player.Stop( h, true ) );
            rig.player.Update( Step );
            ASSERT_TRUE( GetDatablockName( item, 0 ) == EffectTestBodyDatablock && queueGroup == item->getRenderQueueGroup() );

            // the player lets go of its datablocks, and an item that kept one gets the default datablock
            ASSERT_TRUE( 0 != rig.player.Play( "fx/dissolve", target ) );
            rig.player.Update( 0.5f );
            const Ogre::String cloneName = GetDatablockName( item, 0 );
            ASSERT_TRUE( cloneName != EffectTestBodyDatablock );
            rig.player.Shutdown();
            ASSERT_TRUE( GetDatablockName( item, 0 ) != cloneName );
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingleton().getHlmsManager()->getDatablockNoDefault( cloneName ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect layer tests: " << e.getFullDescription() );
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
TestReleaseAndWarmth( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect layers: a warm player allocates nothing per frame, and its end releases every object it made" )
        try
        {
            CEffectTestRig rig;
            Ogre::SceneNode* node = GUCEF_NULL;
            Ogre::Item* item = MakeEffectTestItem( rig.sm, "pluginglueOGRENEXT_TestApp/ReleaseMesh", node );
            TLayer light;
            light.kind = SFX::EFFECTLAYERKIND_LIGHT;
            TLayer shell;
            shell.kind = SFX::EFFECTLAYERKIND_MESHSHELL;
            shell.mesh = "pluginglueOGRENEXT_TestApp/ReleaseMesh";
            TLayer decal;
            decal.kind = SFX::EFFECTLAYERKIND_GROUNDDECAL;
            decal.material = EffectTestDatablock;
            TLayer trail;
            trail.kind = SFX::EFFECTLAYERKIND_TRAIL;
            trail.material = EffectTestDatablock;
            TDefinition def = MakeEffect( "fx/all", light );
            shell.name = "shell";
            decal.name = "decal";
            trail.name = "trail";
            def.m_layers.push_back( shell );
            def.m_layers.push_back( decal );
            def.m_layers.push_back( trail );
            TLayer beam = MakeBeamLayer();
            beam.name = "beam";
            beam.material = EffectTestDatablock;
            def.m_layers.push_back( beam );
            TDefinition icon = MakeEffect( "fx/icon", MakeIconLayer( 1, false ) );
            ASSERT_TRUE( rig.library.Add( def ) && rig.library.Add( icon ) && rig.player.Initialize( rig.sm, &rig.library ) );

            const TTargetId target = rig.player.RegisterTarget( TTarget( node, 1.0f ) );
            const THandle h = rig.player.Play( "fx/all", target );
            ASSERT_TRUE( 0 != h && 0 != rig.player.Play( "fx/icon", target ) );
            ASSERT_TRUE( rig.player.SetBeamEnd( h, Ogre::Vector3( 4, 0, 0 ) ) );
            for ( UInt32 i=0; i<30; ++i )
            {
                node->setPosition( 0.05f * (Float32) i, 0.0f, 0.0f );
                rig.player.Update( Step );
            }
            // what is in the queue groups of v1 objects is drawn after the sky, which is in the group 212
            ASSERT_TRUE( 230 == FindShown( rig.sm, "BillboardSet" )->getRenderQueueGroup() );
            ASSERT_TRUE( 230 == FindShown( rig.sm, "BillboardChain" )->getRenderQueueGroup() );
            ASSERT_TRUE( 230 == FindShown( rig.sm, "RibbonTrail" )->getRenderQueueGroup() );
            StartCountingAllocations();
            for ( UInt32 i=0; i<30; ++i )
            {
                node->setPosition( 1.5f + 0.05f * (Float32) i, 0.0f, 0.0f );
                rig.player.Update( Step );
            }
            const UInt32 allocations = StopCountingAllocations();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Effect layer tests: " << allocations << " allocations in 30 warm frames" );
            ASSERT_TRUE( 0 == allocations );

            rig.player.Shutdown();
            ASSERT_TRUE( 0 == CountObjects( rig.sm, "BillboardSet", false ) && 0 == CountObjects( rig.sm, "BillboardChain", false ) );
            ASSERT_TRUE( 0 == CountObjects( rig.sm, "RibbonTrail", false ) && 0 == CountObjects( rig.sm, "Light", false ) );
            ASSERT_TRUE( 1 == CountObjects( rig.sm, "Item", false ) && node == item->getParentSceneNode() );
            ASSERT_TRUE( 1 == rig.sm->getRootSceneNode()->numChildren() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect layer tests: " << e.getFullDescription() );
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
TestGasWithoutShaders( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect layers: a gas layer on a render system without a shading language draws nothing and the rest of its effect plays" )
        try
        {
            CEffectTestRig rig;
            TLayer gas;
            gas.kind = SFX::EFFECTLAYERKIND_GAS;
            gas.gas.m_extents[ 0 ] = gas.gas.m_extents[ 1 ] = gas.gas.m_extents[ 2 ] = 2.0f;
            gas.gas.m_resolutionMaxAxis = 16;
            SFX::CGasDefinition::SSource sphere;
            sphere.radius = 0.4f;
            sphere.density = 8.0f;
            sphere.temperature = 1.0f;
            gas.gas.m_sources.push_back( sphere );
            TLayer light;
            light.kind = SFX::EFFECTLAYERKIND_LIGHT;
            TDefinition def = MakeEffect( "fx/gas", gas );
            light.name = "light";
            def.m_layers.push_back( light );
            ASSERT_TRUE( rig.library.Add( def ) && rig.player.Initialize( rig.sm, &rig.library ) );
            const THandle h = rig.player.PlayAt( "fx/gas", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != h );
            for ( UInt32 i=0; i<10; ++i )
                rig.player.Update( Step );
            ASSERT_TRUE( rig.player.IsPlaying( h ) && 1 == CountObjects( rig.sm, "Light", true ) );
            ASSERT_TRUE( rig.player.Stop( h, true ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect layer tests: " << e.getFullDescription() );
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
//      GLOBAL                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformEffectLayerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.EffectLayers" );

    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "Effect layers: the OgreNext systems with the NULL render system" )
        try
        {
            ready = SetUpEffectSystems();
            ASSERT_TRUE( ready );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( ready )
    {
        TestBeam();
        TestBeamTargets();
        TestTrail();
        TestGroundDecal();
        TestIcons();
        TestMeshShell();
        TestLight();
        TestDissolve();
        TestReleaseAndWarmth();
        TestGasWithoutShaders();
    }
    TearDownEffectSystems();
}

/*-------------------------------------------------------------------------*/
