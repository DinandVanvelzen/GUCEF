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

#include <stdlib.h>
#include <math.h>

#include "OgreSceneNode.h"
#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreManualObject.h"
#include "OgreMesh.h"
#include "OgreBillboardSet.h"
#include "OgreBillboard.h"
#include "OgreLight.h"
#include "OgreCamera.h"
#include "OgreException.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

#include "TestSupport.h"
#include "TestEffectLayersArea.h"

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

const char* const EffectLayerTestMaterial = "pluginglueOGRE_TestApp/LayerMaterial";

namespace {

typedef PLUGINGLUE::OGRE::CEffectDefinition     TDefinition;
typedef PLUGINGLUE::OGRE::SEffectLayer          TLayer;
typedef PLUGINGLUE::OGRE::CEffectPlayer         TPlayer;
typedef PLUGINGLUE::OGRE::CEffectTarget         TTarget;
typedef PLUGINGLUE::OGRE::TEffectHandle         THandle;

const char* const OgrePluginGroup = "ogreeffectlayertests";
const Float32 Step = 1.0f / 60.0f;

bool
Near( double a, double b, double tolerance = 1e-3 )
{
    return fabs( a - b ) <= tolerance * ( 1.0 + fabs( a ) );
}

/*-------------------------------------------------------------------------*/

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
}

/*-------------------------------------------------------------------------*/

/** A mesh of one triangle with the test material, made in the resource group of the internal resources */
void
MakeShellMesh( Ogre::SceneManager* sm, const char* meshName )
{GUCEF_TRACE;

    Ogre::ManualObject* mo = sm->createManualObject( CORE::CString( meshName ) + "_source" );
    mo->begin( EffectLayerTestMaterial, Ogre::RenderOperation::OT_TRIANGLE_LIST, Ogre::RGN_INTERNAL );
    mo->position( -1, 0, 0 ); mo->position( 1, 0, 0 ); mo->position( 0, 1, 0 );
    mo->triangle( 0, 1, 2 );
    mo->end();
    mo->convertToMesh( meshName, Ogre::RGN_INTERNAL );
    sm->destroyManualObject( mo );
}

/*-------------------------------------------------------------------------*/

TDefinition
MakeEffect( const char* id, TLayer layer )
{GUCEF_TRACE;

    TDefinition def;
    def.id = id;
    def.duration = 0.0f;
    def.fadeOutTime = 0.25f;
    def.category = "area";
    layer.name = "layer";
    def.layers.push_back( layer );
    return def;
}

/*-------------------------------------------------------------------------*/

/** The sets of a movable type that are visible: the ones that hold something */
GUCEF::vector< Ogre::BillboardSet* >
FindSets( Ogre::SceneManager* sm )
{GUCEF_TRACE;

    GUCEF::vector< Ogre::BillboardSet* > sets;
    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( "BillboardSet" );
    while ( it.hasMoreElements() )
        sets.push_back( static_cast< Ogre::BillboardSet* >( it.getNext() ) );
    return sets;
}

/*-------------------------------------------------------------------------*/

/** The active (visible) set with the material, NULL for none */
Ogre::BillboardSet*
FindActiveSet( Ogre::SceneManager* sm, const char* material )
{GUCEF_TRACE;

    GUCEF::vector< Ogre::BillboardSet* > sets = FindSets( sm );
    for ( size_t i=0; i<sets.size(); ++i )
        if ( sets[ i ]->isVisible() && sets[ i ]->getMaterialName() == material )
            return sets[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CountObjectsOfType( Ogre::SceneManager* sm, const char* type, bool onlyVisible )
{GUCEF_TRACE;

    UInt32 count = 0;
    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( type );
    while ( it.hasMoreElements() )
    {
        Ogre::MovableObject* object = it.getNext();
        if ( !onlyVisible || object->isVisible() )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

void
TestGroundDecal( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect layers: ground decal size, height, fill quad, fallback material and pooling" )
        try
        {
            SEffectLayerRig rig;
            TLayer layer;
            layer.kind = PLUGINGLUE::OGRE::EFFECTLAYERKIND_GROUNDDECAL;
            layer.decalUsePlayRadius = true;
            layer.duration = 2.0f;
            layer.fillMaterial = EffectLayerTestMaterial;
            layer.fillCurve.AddPoint( 0.0f, 0.0f );
            layer.fillCurve.AddPoint( 1.0f, 1.0f );
            TDefinition def = MakeEffect( "fx/decal", layer );
            def.duration = 2.0f;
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
            Ogre::BillboardSet* decal = FindActiveSet( rig.sm, "gucef/effects/decal_fallback" );
            Ogre::BillboardSet* fill = FindActiveSet( rig.sm, EffectLayerTestMaterial );
            ASSERT_TRUE( GUCEF_NULL != decal && GUCEF_NULL != fill );
            ASSERT_TRUE( 1 == decal->getNumBillboards() && 1 == fill->getNumBillboards() );
            ASSERT_TRUE( Ogre::BBT_PERPENDICULAR_COMMON == decal->getBillboardType() );
            ASSERT_TRUE( decal->getCommonDirection().y == 1.0f && decal->getCommonUpVector().z == 1.0f );

            ASSERT_TRUE( Near( 6.0, decal->getDefaultWidth() ) && Near( 6.0, decal->getDefaultHeight() ) );    // 2 x the play radius
            const Ogre::Vector3 position = decal->getParentSceneNode()->_getDerivedPosition();
            ASSERT_TRUE( Near( 5.0, position.x ) && Near( 7.0, position.z ) );
            ASSERT_TRUE( Near( 2.0 + 0.06, position.y ) );      // the ground height and 0.02 x the radius
            ASSERT_TRUE( fill->getParentSceneNode()->_getDerivedPosition().y > position.y );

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
            ASSERT_TRUE( Near( 5.0 + 0.08, decal->getParentSceneNode()->_getDerivedPosition().y ) );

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
            own.material = EffectLayerTestMaterial;
            own.fillMaterial = "";
            ASSERT_TRUE( rig.library.Add( MakeEffect( "fx/decal2", own ) ) );
            rig.player.StopAll( true );
            ASSERT_TRUE( 0 != rig.player.PlayAt( "fx/decal2", Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, params ) );
            rig.player.Update( Step );
            ASSERT_TRUE( 1 == CountObjectsOfType( rig.sm, "BillboardSet", true ) );
            ASSERT_TRUE( GUCEF_NULL != FindActiveSet( rig.sm, EffectLayerTestMaterial ) && GUCEF_NULL == FindActiveSet( rig.sm, "gucef/effects/decal_fallback" ) );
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

TLayer
MakeIconLayer( UInt32 cell, bool showStacks )
{GUCEF_TRACE;

    TLayer layer;
    layer.kind = PLUGINGLUE::OGRE::EFFECTLAYERKIND_ICON;
    layer.material = EffectLayerTestMaterial;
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
            SEffectLayerRig rig;
            TDefinition low = MakeEffect( "fx/icon/low", MakeIconLayer( 0, true ) );
            low.priority = 1;
            TDefinition high = MakeEffect( "fx/icon/high", MakeIconLayer( 3, false ) );
            high.priority = 5;
            ASSERT_TRUE( rig.library.Add( low ) && rig.library.Add( high ) );
            ASSERT_TRUE( rig.player.Initialize( rig.sm, &rig.library ) );
            Ogre::Camera* camera = rig.sm->createCamera( "iconcamera" );       // looks down -Z: its right is +X
            Ogre::SceneNode* cameraNode = rig.sm->getRootSceneNode()->createChildSceneNode();
            cameraNode->attachObject( camera );

            Ogre::SceneNode* node = rig.sm->getRootSceneNode()->createChildSceneNode();
            node->setPosition( 10, 0, 10 );
            const PLUGINGLUE::OGRE::TEffectTargetId target = rig.player.RegisterTarget( TTarget( node, 1.0f ) );
            ASSERT_TRUE( 0 != target );

            TPlayer::SPlayParams params;
            params.stacks = 3;
            const THandle hLow = rig.player.Play( "fx/icon/low", target, params );
            const THandle hHigh = rig.player.Play( "fx/icon/high", target, params );
            ASSERT_TRUE( 0 != hLow && 0 != hHigh );
            rig.player.Update( Step );

            // one set of the atlas material: the high priority icon, the low priority icon and its digit "3"
            Ogre::BillboardSet* set = FindActiveSet( rig.sm, EffectLayerTestMaterial );
            ASSERT_TRUE( GUCEF_NULL != set );
            ASSERT_TRUE( 3 == set->getNumBillboards() );
            ASSERT_TRUE( Ogre::BBT_POINT == set->getBillboardType() );
            const Ogre::Billboard* first = set->getBillboard( 0 );
            const Ogre::Billboard* second = set->getBillboard( 1 );
            const Ogre::Billboard* digit = set->getBillboard( 2 );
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
            ASSERT_TRUE( GUCEF_NULL == FindActiveSet( rig.sm, EffectLayerTestMaterial ) );

            // the set comes back from the pool
            const PLUGINGLUE::OGRE::TEffectTargetId again = rig.player.RegisterTarget( TTarget( node, 1.0f ) );
            ASSERT_TRUE( 0 != rig.player.Play( "fx/icon/high", again ) );
            rig.player.Update( Step );
            ASSERT_TRUE( 1 == FindActiveSet( rig.sm, EffectLayerTestMaterial )->getNumBillboards() );
            ASSERT_TRUE( created == rig.player.GetStats().ogreObjectsCreated );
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

Ogre::Entity*
FindShellEntity( Ogre::SceneManager* sm )
{GUCEF_TRACE;

    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( "Entity" );
    while ( it.hasMoreElements() )
    {
        Ogre::Entity* entity = static_cast< Ogre::Entity* >( it.getNext() );
        if ( entity->getMesh()->getName() == "pluginglueOGRE_TestApp/ShellMesh" )
            return entity;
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
            SEffectLayerRig rig;
            MakeShellMesh( rig.sm, "pluginglueOGRE_TestApp/ShellMesh" );
            TLayer layer;
            layer.kind = PLUGINGLUE::OGRE::EFFECTLAYERKIND_MESHSHELL;
            layer.mesh = "pluginglueOGRE_TestApp/ShellMesh";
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
            const PLUGINGLUE::OGRE::TEffectTargetId target = rig.player.RegisterTarget( TTarget( node, 2.0f ) );
            const THandle h = rig.player.Play( "fx/shell", target );
            ASSERT_TRUE( 0 != h );
            rig.player.Update( Step );

            Ogre::Entity* entity = FindShellEntity( rig.sm );
            ASSERT_TRUE( GUCEF_NULL != entity && entity->isVisible() );
            Ogre::SceneNode* shellNode = entity->getParentSceneNode();
            ASSERT_TRUE( Near( 3.0, shellNode->getScale().x ) && Near( 3.0, shellNode->getScale().y ) );        // size x the target radius
            ASSERT_TRUE( Near( 1.0, shellNode->_getDerivedPosition().x ) && Near( 3.0, shellNode->_getDerivedPosition().z ) );
            ASSERT_TRUE( entity->getSubEntity( 0 )->getMaterialName() == EffectLayerTestMaterial );     // opaque: the mesh's own material

            // the target grows: the shell follows through the next step
            ASSERT_TRUE( rig.player.UpdateTarget( target, TTarget( node, 4.0f ) ) );
            rig.player.Update( Step );
            ASSERT_TRUE( Near( 6.0, shellNode->getScale().x ) );

            // half alpha: the clone of step 4 of 8, the same for every shell of that material
            const THandle hHalf = rig.player.Play( "fx/shell/half", target );
            ASSERT_TRUE( 0 != hHalf );
            rig.player.Update( Step );
            UInt32 clones = 0;
            Ogre::SceneManager::MovableObjectIterator it = rig.sm->getMovableObjectIterator( "Entity" );
            while ( it.hasMoreElements() )
            {
                Ogre::Entity* e = static_cast< Ogre::Entity* >( it.getNext() );
                const Ogre::String name = e->getSubEntity( 0 )->getMaterialName();
                if ( name.find( "gupvfxshell/" ) == 0 && name.rfind( "#a4" ) == name.size() - 3 )
                {
                    ++clones;
                    Ogre::MaterialPtr material = e->getSubEntity( 0 )->getMaterial();
                    ASSERT_TRUE( Near( 0.5, material->getTechnique( 0 )->getPass( 0 )->getDiffuse().a ) );
                }
            }
            ASSERT_TRUE( 1 == clones );

            // stopping hides and parks; playing again makes no new Ogre object
            const UInt32 created = rig.player.GetStats().ogreObjectsCreated;
            rig.player.StopAll( true );
            ASSERT_TRUE( 0 == CountObjectsOfType( rig.sm, "Entity", true ) );
            ASSERT_TRUE( 0 != rig.player.Play( "fx/shell", target ) );
            rig.player.Update( Step );
            ASSERT_TRUE( created == rig.player.GetStats().ogreObjectsCreated );
            ASSERT_TRUE( 1 == CountObjectsOfType( rig.sm, "Entity", true ) );

            // a fading stop: the alpha steps down until the shell is gone
            rig.player.StopAll( false );
            for ( UInt32 i=0; i<60; ++i )
                rig.player.Update( Step );
            ASSERT_TRUE( 0 == rig.player.GetStats().playing );
            ASSERT_TRUE( 0 == CountObjectsOfType( rig.sm, "Entity", true ) );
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

Ogre::Light*
FindLight( Ogre::SceneManager* sm, bool onlyVisible )
{GUCEF_TRACE;

    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( "Light" );
    while ( it.hasMoreElements() )
    {
        Ogre::Light* light = static_cast< Ogre::Light* >( it.getNext() );
        if ( !onlyVisible || light->isVisible() )
            return light;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
TestLight( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect layers: the light has its range and colour, flickers deterministically, counts for the budget and is pooled" )
        try
        {
            TLayer layer;
            layer.kind = PLUGINGLUE::OGRE::EFFECTLAYERKIND_LIGHT;
            layer.lightRange = 5.0f;
            layer.lightFlicker = 0.5f;
            layer.lightFlickerRate = 7.0f;
            layer.colour = MATH::TFloat32LinearColour( 1.0f, 0.5f, 0.25f, 1.0f );
            TDefinition def = MakeEffect( "fx/light", layer );

            SEffectLayerRig a, b;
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

            Ogre::Light* light = FindLight( a.sm, true );
            Ogre::Light* seekedLight = FindLight( b.sm, true );
            ASSERT_TRUE( GUCEF_NULL != light && GUCEF_NULL != seekedLight );
            ASSERT_TRUE( Ogre::Light::LT_POINT == light->getType() );
            ASSERT_TRUE( Near( 5.0, light->getAttenuationRange() ) );
            ASSERT_TRUE( Near( 1.0, light->getParentSceneNode()->_getDerivedPosition().x ) && Near( 3.0, light->getParentSceneNode()->_getDerivedPosition().z ) );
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
            SEffectLayerRig c;
            TDefinition lowDef = def; lowDef.id = "fx/light/low"; lowDef.priority = 1;
            TDefinition highDef = def; highDef.id = "fx/light/high"; highDef.priority = 9;
            ASSERT_TRUE( c.library.Add( lowDef ) && c.library.Add( highDef ) && c.player.Initialize( c.sm, &c.library ) );
            c.player.SetBudget( "area", TPlayer::SBudget( 0, 0, 1 ) );
            const THandle low = c.player.PlayAt( "fx/light/low", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != low );
            const THandle high = c.player.PlayAt( "fx/light/high", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != high && c.player.IsPlaying( high ) && !c.player.IsPlaying( low ) );
            ASSERT_TRUE( 1 == c.player.GetStats().playing && 1 == c.player.GetStats().evictions );
            c.player.Update( Step );
            ASSERT_TRUE( 1 == CountObjectsOfType( c.sm, "Light", true ) );

            // beyond the cull distance the light is off; stopping parks it and a replay makes nothing new
            Ogre::Camera* camera = c.sm->createCamera( "lightcamera" );
            Ogre::SceneNode* cameraNode = c.sm->getRootSceneNode()->createChildSceneNode();
            cameraNode->attachObject( camera );
            cameraNode->setPosition( 0, 0, 500 );
            c.player.SetCamera( camera );
            TDefinition culled = def; culled.id = "fx/light/culled"; culled.cullDistance = 100.0f;
            ASSERT_TRUE( c.library.Add( culled ) );
            c.player.ClearBudgets();
            c.player.StopAll( true );
            ASSERT_TRUE( 0 != c.player.PlayAt( "fx/light/culled", Ogre::Vector3::ZERO ) );
            c.player.Update( Step );
            ASSERT_TRUE( 0 == CountObjectsOfType( c.sm, "Light", true ) );
            const UInt32 created = c.player.GetStats().ogreObjectsCreated;
            c.player.StopAll( true );
            c.player.SetCamera( GUCEF_NULL );
            ASSERT_TRUE( 0 != c.player.PlayAt( "fx/light/high", Ogre::Vector3::ZERO ) );
            c.player.Update( Step );
            ASSERT_TRUE( created == c.player.GetStats().ogreObjectsCreated );
            ASSERT_TRUE( 1 == CountObjectsOfType( c.sm, "Light", true ) );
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

CORE::CString
GetEffectLayerSkipReason( void )
{GUCEF_TRACE;

    const char* gpu = ::getenv( "GUCEF_TEST_RENDER_GPU" );
    if ( GUCEF_NULL != gpu && '0' == gpu[ 0 ] )
        return "GUCEF_TEST_RENDER_GPU=0 skips the effect layer tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    const char* wayland = ::getenv( "WAYLAND_DISPLAY" );
    if ( ( GUCEF_NULL != display && '\0' != display[ 0 ] ) || ( GUCEF_NULL != wayland && '\0' != wayland[ 0 ] ) )
        return "the tests run without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

bool
SetUpEffectLayerOgre( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, "OgreRenderSystem_GL3Plus" );
    AddPluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddPluginEntry( *group, "OgreCodec_GucefIMAGE" );
    AddPluginEntry( *group, "OgrePlugin_ParticleFX" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_EffectLayers", 64, 64, false, &params ) )
        return false;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( EffectLayerTestMaterial, Ogre::RGN_INTERNAL );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( false );
    pass->setDepthWriteEnabled( false );
    return true;
}

/*-------------------------------------------------------------------------*/

void
TearDownEffectLayerOgre( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

void
PerformEffectLayersAreaTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.EffectLayersArea" );

    const CORE::CString reason = GetEffectLayerSkipReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "Effect layers (area): the Ogre systems with the OpenGL 3+ render system and a headless window" )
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
        TestGroundDecal();
        TestIcons();
        TestMeshShell();
        TestLight();
    }
    TearDownEffectLayerOgre();
}

/*-------------------------------------------------------------------------*/
