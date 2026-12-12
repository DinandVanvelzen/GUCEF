/*
 *  assetcookerOGRE_TestApp: Test application for the Ogre 1.x cooker plugin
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

#include "Ogre.h"
#include "OgreParticleSystemManager.h"
#include "OgreParticleEmitter.h"
#include "OgreParticleAffector.h"
#include "OgreParticleSystemRenderer.h"
#include "OgreCodec.h"

#include "AssetConverterLib_CCanonicalJson.h"
#include "pluginglueOGRE_CEffectDefinition.h"
#include "OgrePlugin_GucefParticleFX_CTrailRenderer.h"
#include "OgrePlugin_GucefParticleFX_CParticleAffectors.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCookerSupport.h"
#include "TestCookerParticles.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const Ogre::String ParticleGroup = "CookerParticles";
const CORE::CString CampfireFolder = "pack/Fx/Campfire/";

/** A campfire: flames on a disc with a sprite sheet and a fading colour, sparks in bursts, ash that a sub-emitter starts */
void
BuildCampfireScene( CAssetScene& scene, const CORE::CString& textureFolder )
{
    const UInt32 root = scene.AddNode( "Campfire" );
    const UInt32 flames = scene.AddNode( "Flames", (Int32) root );
    const UInt32 sparks = scene.AddNode( "Sparks", (Int32) root );
    const UInt32 ash = scene.AddNode( "Ash", (Int32) root );
    scene.nodes[ sparks ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.5f, 0.0f );
    scene.nodes[ sparks ].transform.rotation.y = sqrtf( 0.5f );     // a quarter turn about up
    scene.nodes[ sparks ].transform.rotation.w = sqrtf( 0.5f );

    CAssetTexture sheet;
    sheet.name = "fire.png";
    sheet.sources.push_back( textureFolder + "/fire.png" );
    scene.textures.push_back( sheet );
    CAssetMaterial flameMaterial;
    flameMaterial.name = "FlameSheet";
    flameMaterial.baseColorTexture = CAssetTextureReference( 0 );
    scene.materials.push_back( flameMaterial );

    CAssetParticleSystem fire;
    fire.name = "Flames";
    fire.duration = 2.0f;
    fire.prewarm = 2.0f;
    fire.simulationSpeed = 2.0f;
    fire.maxParticles = 30;
    fire.rateOverTime = CAssetParticleCurve( 10.0f );
    fire.startLifetime = CAssetParticleCurve::RandomBetween( 1.0f, 2.0f );
    fire.startSpeed = CAssetParticleCurve( 0.5f );
    fire.startSize = CAssetParticleCurve::RandomBetween( 0.5f, 1.5f );
    fire.shape.type = PARTICLESHAPE_CIRCLE;
    fire.shape.radius = 0.5f;
    fire.shape.directionMode = PARTICLEDIRECTION_FIXED;
    fire.shape.spreadAngle = 10.0f;
    fire.gravity[ 1 ] = 1.0f;
    CAssetParticleCurve::TKeyVector shrink;
    shrink.push_back( CAssetParticleCurve::SKey( 0.0f, 1.0f, -1.0f, -1.0f ) );
    shrink.push_back( CAssetParticleCurve::SKey( 1.0f, 0.0f, -1.0f, -1.0f ) );
    fire.sizeOverLifetimeEnabled = true;
    fire.sizeOverLifetime = CAssetParticleCurve::Curve( shrink );
    CAssetParticleGradient::SGradient fade;
    const Float32 yellow[ 4 ] = { 1.0f, 1.0f, 0.0f, 1.0f };
    const Float32 red[ 4 ] = { 1.0f, 0.0f, 0.0f, 0.5f };
    const Float32 gone[ 4 ] = { 0.2f, 0.0f, 0.0f, 0.0f };
    fade.AddKey( 0.0f, yellow );
    fade.AddKey( 0.5f, red );
    fade.AddKey( 1.0f, gone );
    fire.colourOverLifetimeEnabled = true;
    fire.colourOverLifetime = CAssetParticleGradient::Gradient( fade );
    fire.textureSheet.enabled = true;
    fire.textureSheet.tilesX = 4;
    fire.textureSheet.tilesY = 4;
    fire.renderer.material = 0;
    fire.renderer.blendMode = PARTICLEBLEND_ADDITIVE;
    fire.renderer.pivot[ 1 ] = 0.5f;
    fire.subEmitters.push_back( CAssetParticleSystem::SSubEmitter() );
    fire.subEmitters.back().system = 2;
    fire.subEmitters.back().trigger = PARTICLETRIGGER_DEATH;
    scene.particleSystems.push_back( fire );
    scene.nodes[ flames ].particleSystem = 0;

    CAssetParticleSystem burst;
    burst.name = "Sparks";
    burst.rateOverTime = CAssetParticleCurve( 0.0f );
    CAssetParticleSystem::SBurst puff;
    puff.count = CAssetParticleCurve( 8.0f );
    puff.cycles = 0;
    puff.interval = 1.5f;
    burst.bursts.push_back( puff );
    burst.shape.type = PARTICLESHAPE_SPHERE;
    burst.shape.radius = 0.1f;
    burst.shape.directionMode = PARTICLEDIRECTION_OUTWARD;
    burst.startRotation = CAssetParticleCurve::RandomBetween( 0.0f, 90.0f );
    burst.angularVelocity = CAssetParticleCurve( 45.0f );
    burst.damping = CAssetParticleCurve( 0.5f );
    burst.renderer.mode = PARTICLERENDER_STRETCHED;
    burst.renderer.lengthScale = 2.0f;
    burst.renderer.material = 0;
    scene.particleSystems.push_back( burst );
    scene.nodes[ sparks ].particleSystem = 1;

    CAssetParticleSystem embers;
    embers.name = "Ash";
    embers.renderer.material = 0;
    scene.particleSystems.push_back( embers );
    scene.nodes[ ash ].particleSystem = 2;

    CAssetPrefab prefab;
    prefab.name = "Campfire";
    prefab.rootNode = root;
    scene.prefabs.push_back( prefab );
}

/**
 *  A particle system that holds given particles, for an affector without a render system: Ogre fills the pool of a
 *  system only with a configured renderer, whose material needs a render system. The active list is private to
 *  Ogre's system, so the particles go in through the list an affector reads.
 */
class CParticleList : public Ogre::ParticleSystem
{
    public:

    void Add( Ogre::Particle* particle ) { const_cast< std::vector< Ogre::Particle* >& >( _getActiveParticles() ).push_back( particle ); }
};

/*-------------------------------------------------------------------------*/

/** A swirl: a size curve that rises and falls, a random start colour that fades, drag that rises over the age and by the square of the speed, a speed limit, a vortex and wind */
void
BuildSwirlScene( CAssetScene& scene, const CORE::CString& textureFolder )
{
    const UInt32 root = scene.AddNode( "Swirl" );
    CAssetTexture dot;
    dot.name = "dot.png";
    dot.sources.push_back( textureFolder + "/dot.png" );
    scene.textures.push_back( dot );
    CAssetMaterial material;
    material.name = "SwirlDot";
    material.baseColorTexture = CAssetTextureReference( 0 );
    scene.materials.push_back( material );

    CAssetParticleSystem swirl;
    swirl.name = "Swirl";
    swirl.maxParticles = 40;
    swirl.rateOverTime = CAssetParticleCurve( 20.0f );
    swirl.startLifetime = CAssetParticleCurve( 2.0f );
    swirl.startSpeed = CAssetParticleCurve( 2.0f );
    swirl.startSize = CAssetParticleCurve( 1.0f );
    const Float32 blue[ 4 ] = { 0.0f, 0.5f, 1.0f, 1.0f };
    const Float32 white[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    swirl.startColour = CAssetParticleGradient::RandomBetweenColours( blue, white );
    CAssetParticleCurve::TKeyVector pulse;
    pulse.push_back( CAssetParticleCurve::SKey( 0.0f, 0.0f, -1.0f, -1.0f ) );
    pulse.push_back( CAssetParticleCurve::SKey( 0.25f, 2.0f, -1.0f, -1.0f ) );
    pulse.push_back( CAssetParticleCurve::SKey( 1.0f, 0.0f, -1.0f, -1.0f ) );
    swirl.sizeOverLifetimeEnabled = true;
    swirl.sizeOverLifetime = CAssetParticleCurve::Curve( pulse );
    CAssetParticleCurve::TKeyVector fade;
    fade.push_back( CAssetParticleCurve::SKey( 0.0f, 1.0f, -1.0f, -1.0f ) );
    fade.push_back( CAssetParticleCurve::SKey( 1.0f, 0.0f, -1.0f, -1.0f ) );
    swirl.alphaOverLifetimeEnabled = true;
    swirl.alphaOverLifetime = CAssetParticleCurve::Curve( fade );
    CAssetParticleCurve::TKeyVector rising;
    rising.push_back( CAssetParticleCurve::SKey( 0.0f, 0.0f, 1.0f, 1.0f ) );
    rising.push_back( CAssetParticleCurve::SKey( 1.0f, 1.0f, 1.0f, 1.0f ) );
    swirl.drag = CAssetParticleCurve::Curve( rising );
    swirl.quadraticDrag = 0.5f;
    swirl.windVelocity[ 0 ] = 1.0f;
    swirl.windResponse = 2.0f;
    swirl.limitSpeed = true;
    swirl.speedLimit = CAssetParticleCurve( 3.0f );
    swirl.tangentialAcceleration = CAssetParticleCurve( 4.0f );
    swirl.radialAcceleration = CAssetParticleCurve( -1.0f );
    swirl.orbitalVelocity.enabled = true;
    swirl.orbitalVelocity.y = CAssetParticleCurve( 2.0f );
    swirl.radialVelocity = CAssetParticleCurve::RandomBetween( 0.5f, 1.5f );
    swirl.orbitalOffset[ 1 ] = 1.0f;
    swirl.renderer.material = 0;
    swirl.renderer.blendMode = PARTICLEBLEND_ADDITIVE;
    scene.particleSystems.push_back( swirl );
    scene.nodes[ root ].particleSystem = 0;

    // a ribbon through the particles of a second system
    const UInt32 ray = scene.AddNode( "Ray", (Int32) root );
    CAssetParticleSystem ribbon;
    ribbon.name = "Ray";
    ribbon.maxParticles = 30;
    ribbon.rateOverTime = CAssetParticleCurve( 20.0f );
    ribbon.startLifetime = CAssetParticleCurve( 1.0f );
    ribbon.startSpeed = CAssetParticleCurve( 3.0f );
    ribbon.startSize = CAssetParticleCurve( 0.2f );
    ribbon.renderer.mode = PARTICLERENDER_RIBBON;
    ribbon.renderer.material = 0;
    ribbon.renderer.blendMode = PARTICLEBLEND_ADDITIVE;
    scene.particleSystems.push_back( ribbon );
    scene.nodes[ ray ].particleSystem = 1;

    // a third system that draws only the trails of its particles
    const UInt32 streak = scene.AddNode( "Streak", (Int32) root );
    CAssetParticleSystem trails;
    trails.name = "Streak";
    trails.maxParticles = 10;
    trails.rateOverTime = CAssetParticleCurve( 5.0f );
    trails.startLifetime = CAssetParticleCurve( 2.0f );
    trails.startSpeed = CAssetParticleCurve( 2.0f );
    trails.startSize = CAssetParticleCurve( 0.3f );
    trails.renderer.mode = PARTICLERENDER_NONE;
    trails.renderer.material = 0;
    trails.renderer.blendMode = PARTICLEBLEND_ADDITIVE;
    trails.trails.enabled = true;
    trails.trails.lifetime = CAssetParticleCurve( 0.5f );
    trails.trails.widthOverTrail = CAssetParticleCurve( 0.5f );
    trails.trails.minVertexDistance = 0.1f;
    scene.particleSystems.push_back( trails );
    scene.nodes[ streak ].particleSystem = 2;
}

/** One particle system without a material: constant-size particles with the given start colour */
void
BuildPlainScene( CAssetScene& scene, const Float32 colour[ 4 ] )
{
    const UInt32 root = scene.AddNode( "Plain" );
    CAssetParticleSystem plain;
    plain.name = "Plain";
    plain.maxParticles = 20;
    plain.rateOverTime = CAssetParticleCurve( 10.0f );
    plain.startLifetime = CAssetParticleCurve( 1.0f );
    plain.startSpeed = CAssetParticleCurve( 1.0f );
    plain.startSize = CAssetParticleCurve( 0.5f );
    plain.startColour = CAssetParticleGradient::Colour( colour );
    plain.renderer.material = -1;
    plain.renderer.blendMode = PARTICLEBLEND_ADDITIVE;
    scene.particleSystems.push_back( plain );
    scene.nodes[ root ].particleSystem = 0;
}

/** The texel of a cooked picture */
bool
ReadTexel( const CORE::CString& vfsPath, UInt32 x, UInt32 y, UInt32& width, UInt32& height, UInt8 texel[ 4 ] )
{
    IMAGE::TPixelMapPtr picture;
    if ( !CTextureBaker::LoadPicture( vfsPath, picture ) || picture.IsNULL() )
        return false;
    width = picture->GetWidthInPixels();
    height = picture->GetHeightInPixels();
    if ( x >= width || y >= height )
        return false;
    const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
    const UInt8* texels = static_cast< const UInt8* >( picture->GetDataPtr() ) + ( y * width + x ) * channels;
    for ( UInt32 c=0; c<4; ++c )
        texel[ c ] = c < channels ? texels[ c ] : 255;
    return true;
}

/** The name of the n-th template of a particle script */
Ogre::String
TemplateName( const CORE::CString& script, UInt32 index )
{
    const CORE::CString::StringVector lines = script.ParseElements( '\n', false );
    UInt32 found = 0;
    for ( size_t l=0; l<lines.size(); ++l )
    {
        if ( !lines[ l ].StartsWith( "particle_system \"" ) )
            continue;
        if ( found++ == index )
            return lines[ l ].SubstrFromRange( 17, lines[ l ].Length() - 1 ).STL_String();
    }
    return Ogre::BLANKSTRING;
}

bool
HasAffector( Ogre::ParticleSystem* system, const Ogre::String& type )
{
    for ( unsigned short a=0; a<system->getNumAffectors(); ++a )
        if ( type == system->getAffector( a )->getType() )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookerParticlesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Particles" );

    CConversionReport report;
    CORE::CString script;
    bool cooked = false;

    GUCEF_TESTFW_TESTCASE( "Particles: a particle script and particle materials are cooked; the colour is reduced to the six stages of Ogre" )
    try
    {
        MakeWorkFolder( "particles" );
        ASSERT_TRUE( WriteTestPng( "work/particles/src/tex/fire.png", 16, 16, 255, 200, 100, 255 ) );
        CAssetScene scene;
        BuildCampfireScene( scene, "work/particles/src/tex" );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "particles", "Fx/Campfire.tscn", asset ) );
        settings.assets.push_back( asset );
        cooked = CookIntermediate( "particles", settings, report );
        ASSERT_TRUE( cooked );
        ASSERT_FALSE( report.HasFailures() );

        const CORE::CString scriptPath = GetProfileDir( "particles" ) + "/" + CampfireFolder + "Campfire.particle";
        ASSERT_TRUE( VfsFileExists( scriptPath ) && ReportHasFile( report, scriptPath ) );
        script = ReadVfsText( scriptPath );
        ASSERT_TRUE( script.HasSubstr( "emitter Ellipsoid" ) >= 0 && script.HasSubstr( "texture_sheet_size 4 4" ) >= 0 && script.HasSubstr( "billboard_origin bottom_center" ) >= 0 );
        ASSERT_TRUE( script.HasSubstr( "affector ColourInterpolator" ) >= 0 && script.HasSubstr( "affector TextureAnimator" ) >= 0 && script.HasSubstr( "affector Scaler" ) >= 0 );
        // the simulation speed 2 halves the lifetimes and doubles the rate; the burst is a single shot every 1.5 s
        ASSERT_TRUE( script.HasSubstr( "time_to_live_max 1" ) >= 0 && script.HasSubstr( "emission_rate 20" ) >= 0 );
        ASSERT_TRUE( script.HasSubstr( "duration -1" ) >= 0 && script.HasSubstr( "repeat_delay 1.5" ) >= 0 && script.HasSubstr( "billboard_type oriented_self" ) >= 0 );

        const CORE::CString materials = ReadVfsText( GetProfileDir( "particles" ) + "/" + CampfireFolder + "Campfire.material" );
        ASSERT_TRUE( materials.HasSubstr( "scene_blend src_alpha one" ) >= 0 && materials.HasSubstr( "diffuse vertexcolour" ) >= 0 && materials.HasSubstr( "depth_write off" ) >= 0 );
        ASSERT_TRUE( materials.HasSubstr( "tex_address_mode clamp" ) >= 0 );

        // what Ogre cannot hold is reported
        ASSERT_TRUE( ReportHas( report, REPORTITEM_SKIPPED, "sub-emitters have no counterpart" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "damping" ) && script.HasSubstr( "affector GucefDrag" ) >= 0 );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_SKIPPED, "not attached to its node" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "prewarm" ) );

        // the colour of the flames has its stages; the sparks keep the start colour of their emitter
        ASSERT_TRUE( script.HasSubstr( "time1 0.5" ) >= 0 && script.HasSubstr( "colour_range_start" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Particles: soft additive blending is cooked as a source alpha, one minus source colour blend and reported" )
    try
    {
        MakeWorkFolder( "particlessoft" );
        ASSERT_TRUE( WriteTestPng( "work/particlessoft/src/tex/fire.png", 16, 16, 255, 200, 100, 255 ) );
        CAssetScene scene;
        BuildCampfireScene( scene, "work/particlessoft/src/tex" );
        scene.particleSystems[ 0 ].renderer.blendMode = PARTICLEBLEND_SOFTADDITIVE;
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "particlessoft", "Fx/Campfire.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport softReport;
        ASSERT_TRUE( CookIntermediate( "particlessoft", settings, softReport ) );
        ASSERT_FALSE( softReport.HasFailures() );
        const CORE::CString materials = ReadVfsText( GetProfileDir( "particlessoft" ) + "/" + CampfireFolder + "Campfire.material" );
        ASSERT_TRUE( materials.HasSubstr( "scene_blend src_alpha one_minus_src_colour" ) >= 0 && materials.HasSubstr( "depth_write off" ) >= 0 );
        ASSERT_TRUE( ReportHas( softReport, REPORTITEM_APPROXIMATION, "soft additive" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Particles: the cooked script loads with the ParticleFX plugin and the systems are made from its templates; the DotScene attaches them" )
    try
    {
        ASSERT_TRUE( cooked );
        ASSERT_TRUE( UseOgreGroup( ParticleGroup, GetProfileDir( "particles" ) ) );
        const Ogre::String flames = TemplateName( script, 0 );
        const Ogre::String sparks = TemplateName( script, 1 );
        ASSERT_TRUE( !flames.empty() && GUCEF_NULL != Ogre::ParticleSystemManager::getSingleton().getTemplate( flames ) );
        ASSERT_TRUE( !sparks.empty() && GUCEF_NULL != Ogre::ParticleSystemManager::getSingleton().getTemplate( sparks ) );

        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::ParticleSystem* system = sceneManager->createParticleSystem( "FlamesTest", flames );
        ASSERT_TRUE( GUCEF_NULL != system && 1 == system->getNumEmitters() && 30 == system->getParticleQuota() );
        if ( GUCEF_NULL != system && 1 == system->getNumEmitters() )
        {
            const Ogre::ParticleEmitter* emitter = system->getEmitter( 0 );
            ASSERT_TRUE( "Ellipsoid" == emitter->getType() && Near( (float) emitter->getEmissionRate(), 20.0f ) );
            ASSERT_TRUE( Near( (float) emitter->getMinTimeToLive(), 0.5f ) && Near( (float) emitter->getMaxTimeToLive(), 1.0f ) && Near( (float) emitter->getParticleVelocity(), 1.0f ) );
            ASSERT_TRUE( HasAffector( system, "ColourInterpolator" ) && HasAffector( system, "Scaler" ) && HasAffector( system, "TextureAnimator" ) && HasAffector( system, "LinearForce" ) );
            ASSERT_TRUE( "billboard" == system->getRendererName() && system->getMaterialName().find( "flames" ) != Ogre::String::npos );
            // the stages of the colour: the ends and the middle key of the gradient (red at half alpha), the rest at the end
            for ( unsigned short a=0; a<system->getNumAffectors(); ++a )
            {
                Ogre::ParticleAffector* affector = system->getAffector( a );
                if ( "ColourInterpolator" != affector->getType() )
                    continue;
                ASSERT_TRUE( Near( Ogre::StringConverter::parseReal( affector->getParameter( "time1" ) ), 0.5f ) );
                const Ogre::ColourValue middle = Ogre::StringConverter::parseColourValue( affector->getParameter( "colour1" ) );
                ASSERT_TRUE( Near( middle.r, 1.0f ) && Near( middle.g, 0.0f ) && Near( middle.a, 0.5f ) );
                ASSERT_TRUE( Near( Ogre::StringConverter::parseReal( affector->getParameter( "time5" ) ), 1.0f ) );
            }
        }
        Ogre::ParticleSystem* burst = sceneManager->createParticleSystem( "SparksTest", sparks );
        ASSERT_TRUE( GUCEF_NULL != burst && 1 == burst->getNumEmitters() && HasAffector( burst, "Rotator" ) && HasAffector( burst, "GucefDrag" ) );
        if ( GUCEF_NULL != burst && 1 == burst->getNumEmitters() )
            ASSERT_TRUE( Near( (float) burst->getEmitter( 0 )->getEmissionRate(), 8.0f ) && Near( (float) burst->getEmitter( 0 )->getMaxRepeatDelay(), 1.5f ) );

        // the scene of the asset: the two attached systems on their nodes, the prewarm in the user data, the sub-emitter left out
        const CORE::CString sceneText = ReadVfsText( GetProfileDir( "particles" ) + "/" + CampfireFolder + "Campfire.scene" );
        ASSERT_TRUE( sceneText.HasSubstr( "<particleSystem name=\"Flames\"" ) >= 0 && sceneText.HasSubstr( "particlePrewarm" ) >= 0 );
        ASSERT_TRUE( sceneText.HasSubstr( "<particleSystem name=\"Ash\"" ) < 0 );
        Ogre::ResourceGroupManager::getSingleton().setWorldResourceGroupName( ParticleGroup );
        Ogre::SceneManager* loaded = Ogre::Root::getSingleton().createSceneManager();
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( ( CampfireFolder + "Campfire.scene" ).STL_String(), ParticleGroup );
        Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( loaded->getRootSceneNode() ) );
        ASSERT_TRUE( loaded->hasParticleSystem( "Flames" ) && loaded->hasParticleSystem( "Sparks" ) && !loaded->hasParticleSystem( "Ash" ) );
        if ( loaded->hasParticleSystem( "Flames" ) && loaded->hasSceneNode( "Flames" ) )
        {
            ASSERT_TRUE( loaded->getParticleSystem( "Flames" )->getParentSceneNode() == loaded->getSceneNode( "Flames" ) );
            const Ogre::Any prewarm = loaded->getSceneNode( "Flames" )->getUserObjectBindings().getUserAny( "particlePrewarm" );
            ASSERT_TRUE( prewarm.has_value() && Near( (float) Ogre::any_cast< Ogre::Real >( prewarm ), 1.0f ) );
        }
        Ogre::Root::getSingleton().destroySceneManager( loaded );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        DropOgreGroup( ParticleGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Particles: the effect of the asset (.gupvfx) has a particle layer per attached system, placed as its node, with its delay, prewarm and template" )
    try
    {
        ASSERT_TRUE( cooked );
        const CORE::CString effectPath = GetProfileDir( "particles" ) + "/" + CampfireFolder + "Campfire.gupvfx";
        ASSERT_TRUE( VfsFileExists( effectPath ) && ReportHasFile( report, effectPath ) );
        CORE::CDataNode document;
        ASSERT_TRUE( CCanonicalJson::Load( effectPath, document ) );
        PLUGINGLUE::OGRE::CEffectDefinition effect;
        ASSERT_TRUE( effect.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
        CORE::CString problem;
        ASSERT_TRUE( effect.Validate( problem ) );
        ASSERT_TRUE( !effect.id.IsNULLOrEmpty() && effect.id.HasSubstr( "campfire" ) >= 0 );
        // the flames loop: the effect plays until stopped; the ash is a sub-emitter and no layer
        ASSERT_TRUE( effect.duration <= 0.0f && 2 == effect.layers.size() );
        const PLUGINGLUE::OGRE::SEffectLayer* flames = effect.FindLayer( "Flames" );
        const PLUGINGLUE::OGRE::SEffectLayer* sparks = effect.FindLayer( "Sparks" );
        ASSERT_TRUE( GUCEF_NULL != flames && GUCEF_NULL != sparks && GUCEF_NULL == effect.FindLayer( "Ash" ) );
        if ( GUCEF_NULL != flames && GUCEF_NULL != sparks )
        {
            ASSERT_TRUE( PLUGINGLUE::OGRE::EFFECTLAYERKIND_PARTICLE == flames->kind && PLUGINGLUE::OGRE::EFFECTATTACH_SOCKET == flames->attach && flames->socket.IsNULLOrEmpty() );
            ASSERT_TRUE( PLUGINGLUE::OGRE::EFFECTORIENT_ATTACH == flames->orient );
            ASSERT_TRUE( flames->particleTemplate == CORE::CString( TemplateName( script, 0 ) ) && sparks->particleTemplate == CORE::CString( TemplateName( script, 1 ) ) );
            // the prewarm of 2 s at simulation speed 2 is 1 s of play; looping systems play for as long as the effect
            ASSERT_TRUE( Near( flames->particlePrewarm, 1.0f ) && flames->duration <= 0.0f && Near( flames->startTime, 0.0f ) );
            ASSERT_TRUE( Near( sparks->offset.y, 0.5f ) && Near( sparks->offset.x, 0.0f ) && Near( sparks->rotation.y, 90.0f ) && Near( sparks->rotation.x, 0.0f ) );
            ASSERT_TRUE( Near( flames->offset.y, 0.0f ) && Near( flames->rotation.y, 0.0f ) && Near( flames->size, 1.0f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Particles: what ParticleFX lacks is written with the GUCEF affectors, which load with their plugin" )
    try
    {
        CConversionReport swirlReport;
        MakeWorkFolder( "swirl" );
        ASSERT_TRUE( WriteTestPng( "work/swirl/src/tex/dot.png", 16, 16, 255, 255, 255, 255 ) );
        CAssetScene scene;
        BuildSwirlScene( scene, "work/swirl/src/tex" );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "swirl", "Fx/Swirl.tscn", asset ) );
        settings.assets.push_back( asset );
        ASSERT_TRUE( CookIntermediate( "swirl", settings, swirlReport ) );
        ASSERT_FALSE( swirlReport.HasFailures() );
        const CORE::CString swirlScript = ReadVfsText( GetProfileDir( "swirl" ) + "/pack/Fx/Swirl/Swirl.particle" );
        ASSERT_TRUE( swirlScript.HasSubstr( "affector GucefColourCurve" ) >= 0 && swirlScript.HasSubstr( "affector GucefSizeCurve" ) >= 0 );
        ASSERT_TRUE( swirlScript.HasSubstr( "affector GucefDrag" ) >= 0 && swirlScript.HasSubstr( "affector GucefVortex" ) >= 0 );
        ASSERT_TRUE( swirlScript.HasSubstr( "affector GucefOrbit" ) >= 0 && swirlScript.HasSubstr( "keys_max" ) >= 0 );
        ASSERT_FALSE( ReportHas( swirlReport, REPORTITEM_APPROXIMATION, "orbit" ) );
        ASSERT_TRUE( swirlScript.HasSubstr( "affector ColourInterpolator" ) < 0 && swirlScript.HasSubstr( "affector Scaler" ) < 0 );
        ASSERT_FALSE( ReportHas( swirlReport, REPORTITEM_SKIPPED, "drag" ) || ReportHas( swirlReport, REPORTITEM_SKIPPED, "tangential" ) );
        ASSERT_FALSE( ReportHas( swirlReport, REPORTITEM_APPROXIMATION, "drag" ) );

        ASSERT_TRUE( UseOgreGroup( ParticleGroup, GetProfileDir( "swirl" ) ) );
        const Ogre::String name = TemplateName( swirlScript, 0 );
        ASSERT_TRUE( !name.empty() && GUCEF_NULL != Ogre::ParticleSystemManager::getSingleton().getTemplate( name ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::ParticleSystem* system = sceneManager->createParticleSystem( "SwirlTest", name );
        ASSERT_TRUE( GUCEF_NULL != system );
        if ( GUCEF_NULL != system )
        {
            for ( unsigned short a=0; a<system->getNumAffectors(); ++a )
            {
                Ogre::ParticleAffector* affector = system->getAffector( a );
                if ( "GucefSizeCurve" == affector->getType() )
                {
                    // the peak of the pulse is a key: t 0.25, factor 2 on both axes
                    ASSERT_TRUE( affector->getParameter( "keys" ).find( "0.25 2 2" ) != Ogre::String::npos );
                }
                else
                if ( "GucefDrag" == affector->getType() )
                {
                    // the mean as the drag, the rising curve as its keys: 0 at birth, 1 at the end of the life
                    ASSERT_TRUE( Near( Ogre::StringConverter::parseReal( affector->getParameter( "drag" ) ), 0.5f ) );
                    ASSERT_TRUE( "0 0 1 1" == affector->getParameter( "keys" ) );
                    ASSERT_TRUE( Near( Ogre::StringConverter::parseReal( affector->getParameter( "quadratic" ) ), 0.5f ) );
                    ASSERT_TRUE( Near( Ogre::StringConverter::parseReal( affector->getParameter( "speed_limit" ) ), 3.0f ) );

                    // the drag of a particle is the key at its age: none for a new one, 1 per second at the end; then the
                    // quadratic drag divides the speed by 1 + 0.5 * speed * dt
                    Ogre::Particle young;
                    Ogre::Particle old;
                    young.mTotalTimeToLive = young.mTimeToLive = 2.0f;
                    old.mTotalTimeToLive = 2.0f;
                    old.mTimeToLive = 1e-6f;
                    young.mDirection = old.mDirection = Ogre::Vector3( 1.0f, 0.0f, 0.0f );
                    CParticleList particles;
                    particles.Add( &young );
                    particles.Add( &old );
                    affector->_affectParticles( &particles, 1.0f );
                    ASSERT_TRUE( Near( young.mDirection.x, 1.0f / 1.5f ) );
                    const Float32 slowed = (Float32) Ogre::Math::Exp( -1.0f );
                    ASSERT_TRUE( Near( old.mDirection.x, slowed / ( 1.0f + 0.5f * slowed ) ) );
                }
                else
                if ( "GucefWind" == affector->getType() )
                {
                    // a particle at rest takes the wind's velocity by 1 - exp( -2 ) in a second
                    ASSERT_TRUE( Near( Ogre::StringConverter::parseReal( affector->getParameter( "response" ) ), 2.0f ) );
                    ASSERT_TRUE( Ogre::StringConverter::parseVector3( affector->getParameter( "velocity" ) ).positionEquals( Ogre::Vector3( 1.0f, 0.0f, 0.0f ), 1e-4f ) );
                    Ogre::Particle still;
                    still.mDirection = Ogre::Vector3::ZERO;
                    CParticleList particles;
                    particles.Add( &still );
                    affector->_affectParticles( &particles, 1.0f );
                    ASSERT_TRUE( Near( still.mDirection.x, 1.0f - (Float32) Ogre::Math::Exp( -2.0f ) ) && Near( still.mDirection.y, 0.0f ) );
                }
                else
                if ( "GucefVortex" == affector->getType() )
                {
                    ASSERT_TRUE( Near( Ogre::StringConverter::parseReal( affector->getParameter( "tangential" ) ), 4.0f ) );
                    ASSERT_TRUE( Near( Ogre::StringConverter::parseReal( affector->getParameter( "radial" ) ), -1.0f ) );
                }
                else
                if ( "GucefOrbit" == affector->getType() )
                {
                    // the centre 1 above the origin of the system; half a second turns a particle 1 radian about +Y and
                    // moves it out by its random radial speed (0.5 to 1.5) times half a second
                    ASSERT_TRUE( Ogre::StringConverter::parseVector3( affector->getParameter( "offset" ) ).positionEquals( Ogre::Vector3( 0.0f, 1.0f, 0.0f ), 1e-4f ) );
                    ASSERT_TRUE( "false" == affector->getParameter( "world_axes" ) );
                    Ogre::Particle orbiting;
                    orbiting.mTotalTimeToLive = orbiting.mTimeToLive = 2.0f;
                    orbiting.mPosition = Ogre::Vector3( 2.0f, 1.0f, 0.0f );
                    CParticleList particles;
                    particles.Add( &orbiting );
                    affector->_affectParticles( &particles, 0.5f );
                    const Ogre::Vector3 relative = orbiting.mPosition - Ogre::Vector3( 0.0f, 1.0f, 0.0f );
                    const Float32 distance = (Float32) relative.length();
                    ASSERT_TRUE( Near( relative.y, 0.0f ) && distance >= 2.25f - 1e-4f && distance <= 2.75f + 1e-4f );
                    ASSERT_TRUE( Near( relative.x / distance, (Float32) Ogre::Math::Cos( 1.0f ) ) && Near( relative.z / distance, -(Float32) Ogre::Math::Sin( 1.0f ) ) );
                }
            }
            ASSERT_TRUE( HasAffector( system, "GucefColourCurve" ) && HasAffector( system, "GucefSizeCurve" ) && HasAffector( system, "GucefDrag" ) && HasAffector( system, "GucefVortex" ) && HasAffector( system, "GucefWind" ) && HasAffector( system, "GucefOrbit" ) );

            // a quarter turn about +Z per second, and towards the centre a particle stops at it
            const Ogre::Vector3 turned = PLUGINGLUE::OGRE::COrbitAffector::Move( Ogre::Vector3( 1.0f, 0.0f, 0.0f ), Ogre::Vector3::ZERO, Ogre::Vector3( 0.0f, 0.0f, Ogre::Math::HALF_PI ), 0.0f, 1.0f );
            ASSERT_TRUE( turned.positionEquals( Ogre::Vector3( 0.0f, 1.0f, 0.0f ), 1e-4f ) );
            const Ogre::Vector3 pulled = PLUGINGLUE::OGRE::COrbitAffector::Move( Ogre::Vector3( 1.0f, 0.0f, 0.0f ), Ogre::Vector3::ZERO, Ogre::Vector3::ZERO, -3.0f, 1.0f );
            ASSERT_TRUE( pulled.positionEquals( Ogre::Vector3::ZERO, 1e-4f ) );
        }

        // the ribbon: drawn by the renderer of the plugin
        ASSERT_TRUE( swirlScript.HasSubstr( "renderer gucef_ribbon" ) >= 0 );
        const Ogre::String rayName = TemplateName( swirlScript, 1 );
        ASSERT_TRUE( !rayName.empty() && GUCEF_NULL != Ogre::ParticleSystemManager::getSingleton().getTemplate( rayName ) );
        Ogre::ParticleSystem* ray = sceneManager->createParticleSystem( "RayTest", rayName );
        ASSERT_TRUE( GUCEF_NULL != ray && "gucef_ribbon" == ray->getRendererName() );
        if ( GUCEF_NULL != ray && "gucef_ribbon" == ray->getRendererName() )
        {
            // (drawing it needs a render system, which this test runs without: the workbench capture draws it)
            ASSERT_TRUE( "age" == ray->getRenderer()->getParameter( "uv_mode" ) );
        }

        // the trails: drawn by the trail renderer of the plugin, which keeps the positions of each particle
        ASSERT_TRUE( swirlScript.HasSubstr( "renderer gucef_trail" ) >= 0 && swirlScript.HasSubstr( "trail_lifetime 0.5" ) >= 0 );
        ASSERT_FALSE( ReportHas( swirlReport, REPORTITEM_SKIPPED, "draws nothing" ) || ReportHas( swirlReport, REPORTITEM_SKIPPED, "trails" ) );
        const Ogre::String streakName = TemplateName( swirlScript, 2 );
        Ogre::ParticleSystem* streak = streakName.empty() ? GUCEF_NULL : sceneManager->createParticleSystem( "StreakTest", streakName );
        ASSERT_TRUE( GUCEF_NULL != streak && PLUGINGLUE::OGRE::CTrailRenderer::TypeName == streak->getRendererName() );
        if ( GUCEF_NULL != streak && PLUGINGLUE::OGRE::CTrailRenderer::TypeName == streak->getRendererName() )
        {
            PLUGINGLUE::OGRE::CTrailRenderer* renderer = static_cast< PLUGINGLUE::OGRE::CTrailRenderer* >( streak->getRenderer() );
            ASSERT_TRUE( Near( renderer->trailLifetime, 0.5f ) && Near( renderer->minVertexDistance, 0.1f ) && 16 == renderer->widthKeys.size() );
            // a particle of 2 s: a position per move of at least 0.1, kept for 0.5 * 2 s of its age
            Ogre::Particle particle;
            particle.mTotalTimeToLive = particle.mTimeToLive = 2.0f;
            particle.mPosition = Ogre::Vector3::ZERO;
            std::vector< Ogre::Particle* > particles( 1, &particle );
            renderer->UpdateTrails( particles );
            ASSERT_TRUE( 1 == renderer->GetTrailCount() && 1 == renderer->GetTrailPointCount( &particle ) );
            particle.mTimeToLive = 1.9f;
            particle.mPosition = Ogre::Vector3( 1.0f, 0.0f, 0.0f );
            renderer->UpdateTrails( particles );
            particle.mTimeToLive = 1.8f;
            particle.mPosition = Ogre::Vector3( 1.05f, 0.0f, 0.0f );
            renderer->UpdateTrails( particles );
            ASSERT_TRUE( 2 == renderer->GetTrailPointCount( &particle ) );
            particle.mTimeToLive = 0.5f;
            particle.mPosition = Ogre::Vector3( 3.0f, 0.0f, 0.0f );
            renderer->UpdateTrails( particles );
            ASSERT_TRUE( 1 == renderer->GetTrailPointCount( &particle ) );
            // the pooled particle starts again: a new trail; a particle that is gone takes its trail with it
            particle.mTimeToLive = 2.0f;
            renderer->UpdateTrails( particles );
            ASSERT_TRUE( 1 == renderer->GetTrailPointCount( &particle ) );
            renderer->UpdateTrails( std::vector< Ogre::Particle* >() );
            ASSERT_TRUE( 0 == renderer->GetTrailCount() );
            // the keys between their values
            const float keys[] = { 0.0f, 1.0f, 1.0f, 0.0f };
            float value = 0.0f;
            PLUGINGLUE::OGRE::CTrailRenderer::EvaluateKeys( std::vector< float >( keys, keys + 4 ), 1, 0.25f, &value );
            ASSERT_TRUE( Near( value, 0.75f ) );
        }
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        DropOgreGroup( ParticleGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Particles: the generated soft dot is white with the shape in its opacity only" )
    try
    {
        CConversionReport dotReport;
        MakeWorkFolder( "softdot" );
        CAssetScene scene;
        const Float32 colour[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
        BuildPlainScene( scene, colour );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "softdot", "Fx/Plain.tscn", asset ) );
        settings.assets.push_back( asset );
        ASSERT_TRUE( CookIntermediate( "softdot", settings, dotReport ) );
        ASSERT_FALSE( dotReport.HasFailures() );
        ASSERT_TRUE( ReportHas( dotReport, REPORTITEM_APPROXIMATION, "soft round dots" ) );

        const CORE::CString dotPath = GetProfileDir( "softdot" ) + "/pack/textures/gucef_soft_dot.png";
        ASSERT_TRUE( VfsFileExists( dotPath ) );
        UInt32 width = 0, height = 0;
        UInt8 texel[ 4 ] = { 0, 0, 0, 0 };

        // centre: full opacity
        ASSERT_TRUE( ReadTexel( dotPath, 32, 32, width, height, texel ) );
        ASSERT_TRUE( 64 == width && 64 == height );
        ASSERT_TRUE( texel[ 0 ] >= 254 && texel[ 1 ] >= 254 && texel[ 2 ] >= 254 && texel[ 3 ] >= 254 );

        // half way to the edge: (1 - 0.2659)^2 = 0.539 of the opacity, the colour untouched
        ASSERT_TRUE( ReadTexel( dotPath, 48, 32, width, height, texel ) );
        ASSERT_TRUE( 255 == texel[ 0 ] && 255 == texel[ 1 ] && 255 == texel[ 2 ] );
        ASSERT_TRUE( texel[ 3 ] >= 135 && texel[ 3 ] <= 139 );

        // corner: transparent, still white
        ASSERT_TRUE( ReadTexel( dotPath, 0, 0, width, height, texel ) );
        ASSERT_TRUE( 255 == texel[ 0 ] && 255 == texel[ 1 ] && 255 == texel[ 2 ] && 0 == texel[ 3 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Particles: colours are cooked as authored (particles blend in gamma space) and the particle material does not decode its texture" )
    try
    {
        // a start colour is written as it is: no linearisation
        CConversionReport colourReport;
        MakeWorkFolder( "colourplain" );
        CAssetScene plain;
        const Float32 start[ 4 ] = { 0.5f, 0.25f, 1.0f, 0.5f };
        BuildPlainScene( plain, start );
        CCookSettings plainSettings;
        CCookSettings::SAsset plainAsset;
        ASSERT_TRUE( MakeIntermediate( plain, "colourplain", "Fx/Plain.tscn", plainAsset ) );
        plainSettings.assets.push_back( plainAsset );
        ASSERT_TRUE( CookIntermediate( "colourplain", plainSettings, colourReport ) );
        const CORE::CString plainScript = ReadVfsText( GetProfileDir( "colourplain" ) + "/pack/Fx/Plain/Plain.particle" );
        ASSERT_TRUE( plainScript.HasSubstr( "colour_range_start 0.5 0.25 1 0.5" ) >= 0 && plainScript.HasSubstr( "colour_range_end 0.5 0.25 1 0.5" ) >= 0 );

        // a colour curve key is written as it is, a colour in range needs no fold
        CConversionReport curveReport;
        MakeWorkFolder( "colourcurve" );
        CAssetScene curved;
        const Float32 white[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
        BuildPlainScene( curved, white );
        const Float32 black[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        const Float32 grey[ 4 ] = { 0.5f, 0.5f, 0.5f, 1.0f };
        const Float32 greyGone[ 4 ] = { 0.5f, 0.5f, 0.5f, 0.0f };
        curved.particleSystems[ 0 ].startColour = CAssetParticleGradient::RandomBetweenColours( black, white );
        curved.particleSystems[ 0 ].colourOverLifetimeEnabled = true;
        CAssetParticleGradient::SGradient greyFade;
        greyFade.AddKey( 0.0f, grey );
        greyFade.AddKey( 1.0f, greyGone );
        curved.particleSystems[ 0 ].colourOverLifetime = CAssetParticleGradient::Gradient( greyFade );
        CCookSettings curveSettings;
        CCookSettings::SAsset curveAsset;
        ASSERT_TRUE( MakeIntermediate( curved, "colourcurve", "Fx/Plain.tscn", curveAsset ) );
        curveSettings.assets.push_back( curveAsset );
        ASSERT_TRUE( CookIntermediate( "colourcurve", curveSettings, curveReport ) );
        const CORE::CString curveScript = ReadVfsText( GetProfileDir( "colourcurve" ) + "/pack/Fx/Plain/Plain.particle" );
        ASSERT_TRUE( curveScript.HasSubstr( "affector GucefColourCurve" ) >= 0 && curveScript.HasSubstr( "keys 0 0.5 0.5 0.5 1 1 0.5 0.5 0.5 0" ) >= 0 );
        ASSERT_TRUE( curveScript.HasSubstr( "hdr_fold" ) < 0 );

        // the material of a textured particle has no gamma on its texture
        CConversionReport swirlReport;
        MakeWorkFolder( "colourtex" );
        ASSERT_TRUE( WriteTestPng( "work/colourtex/src/tex/dot.png", 16, 16, 255, 255, 255, 255 ) );
        CAssetScene textured;
        BuildSwirlScene( textured, "work/colourtex/src/tex" );
        CCookSettings texSettings;
        CCookSettings::SAsset texAsset;
        ASSERT_TRUE( MakeIntermediate( textured, "colourtex", "Fx/Swirl.tscn", texAsset ) );
        texSettings.assets.push_back( texAsset );
        ASSERT_TRUE( CookIntermediate( "colourtex", texSettings, swirlReport ) );
        const CORE::CString texMaterials = ReadVfsText( GetProfileDir( "colourtex" ) + "/pack/Fx/Swirl/Swirl.material" );
        const Int32 particleMaterial = texMaterials.HasSubstr( "swirl_particles_material" );
        ASSERT_TRUE( particleMaterial > 0 );
        const CORE::CString meshPart = texMaterials.SubstrFromRange( 0, (UInt32) particleMaterial );
        const CORE::CString particlePart = texMaterials.SubstrFromRange( (UInt32) particleMaterial, texMaterials.Length() );
        ASSERT_TRUE( particlePart.HasSubstr( "texture \"pack/tex/dot.png\"" ) >= 0 && particlePart.HasSubstr( " gamma" ) < 0 );
        ASSERT_TRUE( meshPart.HasSubstr( "texture \"pack/tex/dot.png\" gamma" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Particles: colours above 1 keep their energy in the alpha: folded when cooked, folded by the colour curve affector when enabled" )
    try
    {
        // a constant HDR start colour (2, 1, 0.5, 0.25): the brightest channel becomes 1, the alpha is multiplied by 2
        CConversionReport hdrReport;
        MakeWorkFolder( "hdrplain" );
        CAssetScene plain;
        const Float32 start[ 4 ] = { 2.0f, 1.0f, 0.5f, 0.25f };
        BuildPlainScene( plain, start );
        CCookSettings plainSettings;
        CCookSettings::SAsset plainAsset;
        ASSERT_TRUE( MakeIntermediate( plain, "hdrplain", "Fx/Plain.tscn", plainAsset ) );
        plainSettings.assets.push_back( plainAsset );
        ASSERT_TRUE( CookIntermediate( "hdrplain", plainSettings, hdrReport ) );
        const CORE::CString plainScript = ReadVfsText( GetProfileDir( "hdrplain" ) + "/pack/Fx/Plain/Plain.particle" );
        ASSERT_TRUE( plainScript.HasSubstr( "colour_range_start 1 0.5 0.25 0.5" ) >= 0 );

        // a curve with keys at 20: the curve is written unclamped with the fold enabled
        CConversionReport curveReport;
        MakeWorkFolder( "hdrcurve" );
        CAssetScene curved;
        const Float32 white[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
        BuildPlainScene( curved, white );
        const Float32 hot[ 4 ] = { 20.0f, 20.0f, 20.0f, 1.0f };
        curved.particleSystems[ 0 ].colourOverLifetimeEnabled = true;
        const Float32 hotGone[ 4 ] = { 20.0f, 20.0f, 20.0f, 0.0f };
        CAssetParticleGradient::SGradient hotFade;
        hotFade.AddKey( 0.0f, hot );
        hotFade.AddKey( 1.0f, hotGone );
        curved.particleSystems[ 0 ].colourOverLifetime = CAssetParticleGradient::Gradient( hotFade );
        CCookSettings curveSettings;
        CCookSettings::SAsset curveAsset;
        ASSERT_TRUE( MakeIntermediate( curved, "hdrcurve", "Fx/Plain.tscn", curveAsset ) );
        curveSettings.assets.push_back( curveAsset );
        ASSERT_TRUE( CookIntermediate( "hdrcurve", curveSettings, curveReport ) );
        const CORE::CString curveScript = ReadVfsText( GetProfileDir( "hdrcurve" ) + "/pack/Fx/Plain/Plain.particle" );
        ASSERT_TRUE( curveScript.HasSubstr( "affector GucefColourCurve" ) >= 0 && curveScript.HasSubstr( "keys 0 20 20 20 1 1 20 20 20 0" ) >= 0 );
        ASSERT_TRUE( curveScript.HasSubstr( "hdr_fold true" ) >= 0 );

        // the affector: keys of (4, 2, 1, 0.2) at age 0.5 give (1, 0.5, 0.25, 0.8) with the fold and a clamp without it
        PLUGINGLUE::OGRE::CColourCurveAffector folding( GUCEF_NULL );
        ASSERT_TRUE( "false" == folding.getParameter( "hdr_fold" ) );
        folding.setParameter( "keys", "0 4 2 1 0.2 1 4 2 1 0.2" );
        folding.setParameter( "hdr_fold", "true" );
        ASSERT_TRUE( "true" == folding.getParameter( "hdr_fold" ) );
        Ogre::Particle folded;
        folded.mTotalTimeToLive = 1.0f;
        folded.mTimeToLive = 0.5f;
        folding._initParticle( &folded );
        const UInt32 foldedBytes = folded.mColour;
        ASSERT_TRUE( 255 == ( foldedBytes & 0xFF ) && 127 == ( ( foldedBytes >> 8 ) & 0xFF ) && 63 == ( ( foldedBytes >> 16 ) & 0xFF ) && 204 == ( ( foldedBytes >> 24 ) & 0xFF ) );

        folding.setParameter( "hdr_fold", "false" );
        Ogre::Particle clamped;
        clamped.mTotalTimeToLive = 1.0f;
        clamped.mTimeToLive = 0.5f;
        folding._initParticle( &clamped );
        const UInt32 clampedBytes = clamped.mColour;
        ASSERT_TRUE( 255 == ( clampedBytes & 0xFF ) && 255 == ( ( clampedBytes >> 8 ) & 0xFF ) && 255 == ( ( clampedBytes >> 16 ) & 0xFF ) && 51 == ( ( clampedBytes >> 24 ) & 0xFF ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Particles: systems that draw lights or decals become a light layer and a ground decal layer of the effect, not templates" )
    try
    {
        CConversionReport glowReport;
        MakeWorkFolder( "glow" );
        ASSERT_TRUE( WriteTestPng( "work/glow/src/tex/ring.png", 16, 16, 255, 255, 255, 128 ) );
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Glow" );
        const UInt32 lightNode = scene.AddNode( "Lamp", (Int32) root );
        const UInt32 decalNode = scene.AddNode( "Ring", (Int32) root );
        scene.nodes[ lightNode ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 1.0f, 0.0f );
        CAssetTexture ring;
        ring.name = "ring.png";
        ring.sources.push_back( "work/glow/src/tex/ring.png" );
        scene.textures.push_back( ring );
        CAssetMaterial ringMaterial;
        ringMaterial.name = "Ring";
        ringMaterial.baseColorTexture = CAssetTextureReference( 0 );
        scene.materials.push_back( ringMaterial );

        // a light of 3 units, orange; on for the 1 s of emission and the 0.5 s life of its particle
        CAssetParticleSystem lamp;
        lamp.name = "Lamp";
        lamp.duration = 1.0f;
        lamp.looping = false;
        lamp.startLifetime = CAssetParticleCurve( 0.5f );
        const Float32 orange[ 4 ] = { 1.0f, 0.5f, 0.0f, 1.0f };
        lamp.startColour = CAssetParticleGradient::Colour( orange );
        lamp.renderer.mode = PARTICLERENDER_LIGHT;
        lamp.renderer.lightRadius = 3.0f;
        scene.particleSystems.push_back( lamp );
        scene.nodes[ lightNode ].particleSystem = 0;

        // a decal of particles 4 units across: a ground decal of radius 2 with the material of the system
        CAssetParticleSystem decal;
        decal.name = "Ring";
        decal.looping = true;
        decal.startSize = CAssetParticleCurve( 4.0f );
        decal.renderer.mode = PARTICLERENDER_DECAL;
        decal.renderer.material = 0;
        scene.particleSystems.push_back( decal );
        scene.nodes[ decalNode ].particleSystem = 1;

        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "glow", "Fx/Glow.tscn", asset ) );
        settings.assets.push_back( asset );
        ASSERT_TRUE( CookIntermediate( "glow", settings, glowReport ) );
        ASSERT_FALSE( glowReport.HasFailures() );

        // no particle template: nothing draws particles
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "glow" ) + "/pack/Fx/Glow/Glow.particle" ) );
        const CORE::CString materials = ReadVfsText( GetProfileDir( "glow" ) + "/pack/Fx/Glow/Glow.material" );

        CORE::CDataNode document;
        ASSERT_TRUE( CCanonicalJson::Load( GetProfileDir( "glow" ) + "/pack/Fx/Glow/Glow.gupvfx", document ) );
        PLUGINGLUE::OGRE::CEffectDefinition effect;
        ASSERT_TRUE( effect.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
        CORE::CString problem;
        ASSERT_TRUE( effect.Validate( problem ) );
        ASSERT_TRUE( 2 == effect.layers.size() );
        const PLUGINGLUE::OGRE::SEffectLayer* light = effect.FindLayer( "Lamp" );
        const PLUGINGLUE::OGRE::SEffectLayer* ground = effect.FindLayer( "Ring" );
        ASSERT_TRUE( GUCEF_NULL != light && GUCEF_NULL != ground );
        if ( GUCEF_NULL != light && GUCEF_NULL != ground )
        {
            ASSERT_TRUE( PLUGINGLUE::OGRE::EFFECTLAYERKIND_LIGHT == light->kind && light->particleTemplate.IsNULLOrEmpty() );
            ASSERT_TRUE( Near( light->lightRange, 3.0f ) && Near( light->duration, 1.5f ) && Near( light->offset.y, 1.0f ) );
            ASSERT_TRUE( Near( light->colour.r, 1.0f ) && Near( light->colour.g, 0.5f ) && Near( light->colour.b, 0.0f ) );
            ASSERT_TRUE( PLUGINGLUE::OGRE::EFFECTLAYERKIND_GROUNDDECAL == ground->kind && PLUGINGLUE::OGRE::EFFECTATTACH_GROUND == ground->attach );
            ASSERT_TRUE( Near( ground->size, 2.0f ) && ground->duration <= 0.0f );
            ASSERT_TRUE( !ground->material.IsNULLOrEmpty() && materials.HasSubstr( "material \"" + ground->material + "\"" ) >= 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
