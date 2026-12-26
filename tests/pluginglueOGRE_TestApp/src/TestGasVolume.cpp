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
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreParticleSystemManager.h"
#include "OgreParticleSystem.h"
#include "OgreParticleEmitter.h"
#include "OgreException.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_SFX_CEFFECTDEFINITION_H
#include "gucefSFX_CEffectDefinition.h"
#define GUCEF_SFX_CEFFECTDEFINITION_H
#endif /* GUCEF_SFX_CEFFECTDEFINITION_H ? */

#ifndef GUCEF_SFX_CEFFECTLIBRARY_H
#include "gucefSFX_CEffectLibrary.h"
#define GUCEF_SFX_CEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CEFFECTLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#include "pluginglueOGRE_CEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASGRIDSOLVER_H
#include "pluginglueOGRE_CGasGridSolver.h"
#define GUCEF_PLUGINGLUE_OGRE_CGASGRIDSOLVER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGASGRIDSOLVER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASVOLUMERENDERABLE_H
#include "pluginglueOGRE_CGasVolumeRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CGASVOLUMERENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGASVOLUMERENDERABLE_H ? */

#include "TestRenderScene.h"
#include "TestGasVolume.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PLUGINGLUE::OGRE;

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

const char* const ParticlePluginGroup = "ogregasparticletests";
const char* const GasParticleTemplate = "pluginglueOGRE_TestApp/GasFountain";
const char* const GasParticleMaterial = "pluginglueOGRE_TestApp/GasGlow";

/** Tolerance of an 8 bit channel against the model: the byte rounding, the 8 bit ramp and the blend */
const Int32 ByteTolerance = 3;

/*-------------------------------------------------------------------------*/

/** A box of 2 m with a flat grey ramp (0.5), no emission from temperature opacity, no lights: density 1 gives sigma 1 per metre */
SFX::CGasDefinition
MakeBoxGas( void )
{GUCEF_TRACE;

    SFX::CGasDefinition gas;
    gas.m_extents[ 0 ] = gas.m_extents[ 1 ] = gas.m_extents[ 2 ] = 2.0f;
    gas.m_pivot[ 0 ] = gas.m_pivot[ 1 ] = gas.m_pivot[ 2 ] = 0.0f;
    gas.m_resolutionMaxAxis = 8;
    gas.m_densityRange[ 0 ] = 0.0f; gas.m_densityRange[ 1 ] = 1.0f;
    gas.m_temperatureRange[ 0 ] = 0.0f; gas.m_temperatureRange[ 1 ] = 1.0f;
    gas.m_densityGain = 1.0f;
    gas.m_temperatureOpacityGain = 0.0f;
    gas.m_densityAlbedo = 0.0f;
    gas.m_temperatureColourGain = 1.0f;
    gas.m_stepSizeMult = 1.0f;
    gas.m_temperatureRamp.clear();
    gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 0.0f, 0.5f, 0.5f, 0.5f ) );
    gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 1.0f, 0.5f, 0.5f, 0.5f ) );
    for ( UInt32 i=0; i<4; ++i )
        gas.m_colourTint[ i ] = 1.0f;
    for ( UInt32 i=0; i<SFX::CGasDefinition::LightCount; ++i )
        gas.m_lights[ i ].enabled = false;
    return gas;
}

/*-------------------------------------------------------------------------*/

/** Where the ray from 'origin' along 'direction' is inside the box [ -h, h ]^3: false when it misses */
bool
RayThroughBox( const Ogre::Vector3& origin, const Ogre::Vector3& direction, Float64 half, Float64& tNear, Float64& tFar )
{GUCEF_TRACE;

    tNear = 0.0;
    tFar = 1.0e30;
    for ( UInt32 axis=0; axis<3; ++axis )
    {
        const Float64 o = origin[ axis ];
        const Float64 d = direction[ axis ];
        if ( fabs( d ) < 1.0e-12 )
        {
            if ( fabs( o ) > half )
                return false;
            continue;
        }
        Float64 t0 = ( -half - o ) / d;
        Float64 t1 = ( half - o ) / d;
        if ( t0 > t1 )
        {
            const Float64 swap = t0;
            t0 = t1;
            t1 = swap;
        }
        if ( t0 > tNear )
            tNear = t0;
        if ( t1 < tFar )
            tFar = t1;
    }
    return tFar > tNear;
}

/*-------------------------------------------------------------------------*/

/** The grid of 'gas' (Reset at 'cells' maximum) with a constant density and temperature, in 'solver' */
void
FillSolver( CGasGridSolver& solver, const SFX::CGasDefinition& gas, Float32 density, Float32 temperature )
{GUCEF_TRACE;

    solver.Reset( gas, gas.m_resolutionMaxAxis );
    CGasGrid& grid = solver.GetGrid();
    for ( size_t i=0; i<grid.density.size(); ++i )
    {
        grid.density[ i ] = density;
        grid.temperature[ i ] = temperature;
    }
}

/*-------------------------------------------------------------------------*/

/** The volume of a box in a scene: made, attached to a node at the origin; destroyed in the right order */
struct SVolumeRig
{
    CLookTestScene scene;
    CGasVolumeRenderable volume;
    Ogre::SceneNode* node;
    bool attached;

    SVolumeRig( const char* name )
        : scene( name ), volume( CORE::CString( name ) + "/volume" ), node( GUCEF_NULL ), attached( false )
    {GUCEF_TRACE;
    }

    bool Attach( const SFX::CGasDefinition& gas, const CGasGrid& grid, CORE::CString& problem )
    {GUCEF_TRACE;

        if ( !volume.Create( RenderTestGroup, gas, grid.nx, grid.ny, grid.nz, problem ) || !volume.UploadGrid( grid, problem ) )
            return false;
        node = scene.sceneManager->getRootSceneNode()->createChildSceneNode();
        node->attachObject( &volume );
        attached = true;
        return true;
    }

    ~SVolumeRig()
    {GUCEF_TRACE;

        if ( attached )
            node->detachObject( &volume );
        volume.Destroy();
    }
};

/*-------------------------------------------------------------------------*/

/** The expected byte of a pixel for a uniform sigma and colour: premultiplied over black */
Float64
ExpectedByte( const CLookTestScene& scene, UInt32 x, UInt32 y, const Ogre::Vector3& camera, Float64 sigma, Float64 colour )
{GUCEF_TRACE;

    Float64 tNear = 0.0, tFar = 0.0;
    if ( !RayThroughBox( camera, scene.PixelRay( x, y ), 1.0, tNear, tFar ) )
        return 0.0;
    return 255.0 * colour * ( 1.0 - exp( -sigma * ( tFar - tNear ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CheckPixels( const CLookTestScene& scene, const Ogre::Vector3& camera, Float64 sigma, const Float64 colour[ 3 ], UInt32& compared )
{GUCEF_TRACE;

    const UInt32 pixels[ 6 ][ 2 ] = { { 32, 32 }, { 24, 36 }, { 40, 20 }, { 28, 28 }, { 36, 40 }, { 2, 2 } };
    bool ok = true;
    for ( UInt32 p=0; p<6; ++p )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float64 expected = ExpectedByte( scene, pixels[ p ][ 0 ], pixels[ p ][ 1 ], camera, sigma, colour[ c ] );
            const Int32 actual = scene.Byte( pixels[ p ][ 0 ], pixels[ p ][ 1 ], c );
            if ( fabs( expected - (Float64) actual ) > (Float64) ByteTolerance )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GasVolume: pixel " << pixels[ p ][ 0 ] << "," << pixels[ p ][ 1 ] << " channel " << c
                           << " is " << actual << ", the model gives " << expected );
                ok = false;
            }
            ++compared;
        }
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

/** The material of the particle layer of the gas tests */
bool
MakeGasParticleTemplate( void )
{GUCEF_TRACE;

    Ogre::ParticleSystemManager& psm = Ogre::ParticleSystemManager::getSingleton();
    if ( psm.getTemplate( GasParticleTemplate ) != GUCEF_NULL )
        return true;
    try
    {
        Ogre::MaterialPtr glow = Ogre::MaterialManager::getSingleton().create( GasParticleMaterial, Ogre::RGN_INTERNAL );
        glow->getTechnique( 0 )->getPass( 0 )->setLightingEnabled( false );
        Ogre::ParticleSystem* tmpl = psm.createTemplate( GasParticleTemplate, Ogre::RGN_INTERNAL );
        tmpl->setMaterialName( GasParticleMaterial, Ogre::RGN_INTERNAL );
        tmpl->setParticleQuota( 200 );
        tmpl->setDefaultDimensions( 0.1f, 0.1f );
        tmpl->setRenderer( "billboard" );
        Ogre::ParticleEmitter* emitter = tmpl->addEmitter( "Point" );
        emitter->setParameter( "direction", "0 1 0" );
        emitter->setParameter( "angle", "10" );
        emitter->setParameter( "emission_rate", "60" );
        emitter->setParameter( "velocity_min", "1" );
        emitter->setParameter( "velocity_max", "1" );
        emitter->setParameter( "time_to_live_min", "1" );
        emitter->setParameter( "time_to_live_max", "1" );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GasVolume tests: no particle template: " << e.getFullDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

/** An effect with one gas layer: a sphere source at the centre of a box of 2 m */
SFX::CEffectDefinition
MakeGasEffect( const char* id, UInt32 resolution )
{GUCEF_TRACE;

    SFX::CEffectDefinition def;
    def.m_id = id;
    def.m_duration = 0.0f;
    def.m_fadeOutTime = 0.25f;
    def.m_category = "area";
    SFX::SEffectLayer layer;
    layer.name = "gas";
    layer.kind = SFX::EFFECTLAYERKIND_GAS;
    layer.attach = SFX::EFFECTATTACH_WORLD;
    layer.gas = MakeBoxGas();
    layer.gas.m_resolutionMaxAxis = resolution;
    layer.gas.m_temperatureBuoyancy = 2.0f;
    SFX::CGasDefinition::SSource sphere;
    sphere.position[ 0 ] = sphere.position[ 1 ] = sphere.position[ 2 ] = 0.0f;
    sphere.radius = 0.4f;
    sphere.density = 8.0f;
    sphere.temperature = 1.0f;
    layer.gas.m_sources.push_back( sphere );
    def.m_layers.push_back( layer );
    return def;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGasVolumeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.GasVolume" );

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "Gas volume: the Ogre systems with the OpenGL 3+ render system, a headless window and the shader generator" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpRenderOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "GasVolume tests: " << e.getFullDescription() );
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
        GUCEF_TESTFW_TESTCASE( "Gas volume: a uniform box against the model: pixel = tint x ramp x ( 1 - exp( -sigma x length ) ) from outside, the same from inside, nothing outside the box" )
            try
            {
                SFX::CGasDefinition gas = MakeBoxGas();
                CGasGridSolver solver;
                FillSolver( solver, gas, 1.0f, 0.0f );
                SVolumeRig rig( "GasVolumeUniform" );
                CORE::CString problem;
                ASSERT_TRUE( rig.Attach( gas, solver.GetGrid(), problem ) );
                ASSERT_TRUE( rig.volume.IsCreated() && rig.volume.getMovableType() == "GucefGasVolume" );

                const Float64 grey[ 3 ] = { 0.5, 0.5, 0.5 };
                UInt32 compared = 0;
                rig.scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( CheckPixels( rig.scene, Ogre::Vector3( 0, 0, 5 ), 1.0, grey, compared ) );
                // the centre is 1 - exp( -2 ) of the ramp: 0.5 x 0.8647 = 110
                ASSERT_TRUE( abs( rig.scene.Byte( 32, 32, 0 ) - 110 ) <= ByteTolerance );

                // a half density: sigma 0.5
                FillSolver( solver, gas, 0.5f, 0.0f );
                ASSERT_TRUE( rig.volume.UploadGrid( solver.GetGrid(), problem ) );
                rig.scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( CheckPixels( rig.scene, Ogre::Vector3( 0, 0, 5 ), 0.5, grey, compared ) );

                // the camera inside the box: the ray starts at the camera
                FillSolver( solver, gas, 1.0f, 0.0f );
                ASSERT_TRUE( rig.volume.UploadGrid( solver.GetGrid(), problem ) );
                rig.scene.cameraNode->setPosition( 0.0f, 0.0f, 0.5f );
                rig.scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( abs( rig.scene.Byte( 32, 32, 1 ) - (Int32) ( 0.5 * 255.0 * ( 1.0 - exp( -1.5 ) ) + 0.5 ) ) <= ByteTolerance );
                ASSERT_TRUE( compared >= 36 );

                // the opacity factor of the volume scales the result
                rig.scene.cameraNode->setPosition( 0.0f, 0.0f, 5.0f );
                rig.volume.SetOpacity( 0.5f );
                rig.scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( abs( rig.scene.Byte( 32, 32, 0 ) - 55 ) <= ByteTolerance );
                rig.volume.SetOpacity( 0.0f );
                rig.scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( 0 == rig.scene.Byte( 32, 32, 0 ) );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GasVolume: " << e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "Gas volume: the temperature drives the colour through the ramp and the opacity through temperatureOpacityGain; a baked light grid scales the scattered light" )
            try
            {
                SFX::CGasDefinition gas = MakeBoxGas();
                // emission only: no density, temperature 0.5 on the ramp key ( 0.5: 1, 0.35, 0.05 ), sigma = 1 x 0.5
                gas.m_densityGain = 0.0f;
                gas.m_temperatureOpacityGain = 1.0f;
                gas.m_temperatureRamp.clear();
                gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 0.0f, 0.0f, 0.0f, 0.0f ) );
                gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 0.5f, 1.0f, 0.35f, 0.05f ) );
                gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 1.0f, 1.0f, 1.0f, 1.0f ) );
                CGasGridSolver solver;
                FillSolver( solver, gas, 0.0f, 0.5f );
                {
                    SVolumeRig rig( "GasVolumeFire" );
                    CORE::CString problem;
                    ASSERT_TRUE( rig.Attach( gas, solver.GetGrid(), problem ) );
                    rig.scene.Draw( GUCEF_NULL );
                    const Float64 fire[ 3 ] = { 1.0, 89.0 / 255.0, 13.0 / 255.0 };    // the 8 bit ramp texels of 0.35 and 0.05
                    UInt32 compared = 0;
                    ASSERT_TRUE( CheckPixels( rig.scene, Ogre::Vector3( 0, 0, 5 ), 0.5, fire, compared ) );
                    ASSERT_TRUE( rig.scene.Byte( 32, 32, 0 ) > rig.scene.Byte( 32, 32, 1 ) && rig.scene.Byte( 32, 32, 1 ) > rig.scene.Byte( 32, 32, 2 ) );
                }

                // lit smoke: no emission, albedo 0.5, one light of colour ( 1, 0.5, 0 ); the light grid of 128 halves it
                SFX::CGasDefinition smoke = MakeBoxGas();
                smoke.m_densityAlbedo = 0.5f;
                smoke.m_temperatureRamp.clear();
                smoke.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 0.0f, 0.0f, 0.0f, 0.0f ) );
                smoke.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 1.0f, 0.0f, 0.0f, 0.0f ) );
                smoke.m_lights[ 0 ].enabled = true;
                FillSolver( solver, smoke, 1.0f, 0.0f );
                SVolumeRig rig( "GasVolumeLit" );
                CORE::CString problem;
                ASSERT_TRUE( rig.Attach( smoke, solver.GetGrid(), problem ) );
                rig.volume.SetLightColour( 0, 1.0f, 0.5f, 0.0f );
                const GUCEF::vector< UInt8 > white( 4 * 4 * 4, 255 );
                ASSERT_TRUE( rig.volume.UploadLighting( 0, white, 4, 4, 4, problem ) );
                rig.scene.Draw( GUCEF_NULL );
                const Float64 lit[ 3 ] = { 0.5, 0.25, 0.0 };
                UInt32 compared = 0;
                ASSERT_TRUE( CheckPixels( rig.scene, Ogre::Vector3( 0, 0, 5 ), 1.0, lit, compared ) );
                const GUCEF::vector< UInt8 > half( 4 * 4 * 4, 128 );
                ASSERT_TRUE( rig.volume.UploadLighting( 0, half, 4, 4, 4, problem ) );
                rig.scene.Draw( GUCEF_NULL );
                const Float64 halfLit[ 3 ] = { 0.5 * 128.0 / 255.0, 0.25 * 128.0 / 255.0, 0.0 };
                ASSERT_TRUE( CheckPixels( rig.scene, Ogre::Vector3( 0, 0, 5 ), 1.0, halfLit, compared ) );
                // the light grid of another size replaces the first; a size of 0 clears the light to transmittance 1
                const GUCEF::vector< UInt8 > bigger( 8 * 2 * 2, 255 );
                ASSERT_TRUE( rig.volume.UploadLighting( 0, bigger, 8, 2, 2, problem ) );
                rig.scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( CheckPixels( rig.scene, Ogre::Vector3( 0, 0, 5 ), 1.0, lit, compared ) );
                ASSERT_TRUE( rig.volume.UploadLighting( 0, GUCEF::vector< UInt8 >(), 0, 0, 0, problem ) );
                rig.scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( CheckPixels( rig.scene, Ogre::Vector3( 0, 0, 5 ), 1.0, lit, compared ) );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GasVolume: " << e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "Gas layer: the player plays a gas layer that simulates and draws, caps the grid, fades out and releases the volume" )
            try
            {
                CLookTestScene scene( "GasLayerPlayer" );
                SFX::CEffectLibrary library;
                ASSERT_TRUE( library.Add( MakeGasEffect( "fx/gas", 16 ) ) );
                CEffectPlayer player;
                ASSERT_TRUE( player.Initialize( scene.sceneManager, &library ) );
                ASSERT_TRUE( SFX::CGasDefinition::DefaultMaxCellsPerAxis == player.GetGasMaxCellsPerAxis() && 64 == SFX::CGasDefinition::DefaultMaxCellsPerAxis );

                CEffectPlayer::SPlayParams params;
                const TEffectHandle handle = player.PlayAt( "fx/gas", Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, params );
                ASSERT_TRUE( 0 != handle );
                CEffectPlayer::SGasInfo info;
                ASSERT_TRUE( player.GetGasInfo( handle, "gas", info ) );
                ASSERT_TRUE( 16 == info.cells[ 0 ] && 16 == info.cells[ 1 ] && 16 == info.cells[ 2 ] );
                for ( UInt32 i=0; i<30; ++i )
                    player.Update( 1.0f / 30.0f );
                ASSERT_TRUE( player.GetGasInfo( handle, "gas", info ) );
                ASSERT_TRUE( info.stepsTaken >= 30 && info.totalDensity > 0.0 && info.maxTemperature > 0.0f && info.drawn );
                ASSERT_FALSE( player.GetGasInfo( handle, "nothing", info ) );

                // the volume is in the frame: the middle of the picture is no longer black
                scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( scene.Byte( 32, 32, 0 ) > 0 || scene.Byte( 32, 32, 1 ) > 0 || scene.Byte( 32, 32, 2 ) > 0 );
                ASSERT_TRUE( 0 == scene.Byte( 2, 2, 0 ) );

                // a longer frame is divided in at most four steps of 1/30 s
                const UInt32 before = info.stepsTaken;
                player.Update( 0.25f );
                ASSERT_TRUE( player.GetGasInfo( handle, "gas", info ) );
                ASSERT_TRUE( info.stepsTaken == before + 4 );

                // the cap of the cells
                player.SetGasMaxCellsPerAxis( 8 );
                const TEffectHandle capped = player.PlayAt( "fx/gas", Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, params );
                ASSERT_TRUE( 0 != capped );
                ASSERT_TRUE( player.GetGasInfo( capped, "gas", info ) && 8 == info.cells[ 0 ] && 8 == info.cells[ 1 ] && 8 == info.cells[ 2 ] );
                ASSERT_TRUE( player.GetGasInfo( handle, "gas", info ) && 16 == info.cells[ 0 ] );

                // a fading stop: the volume fades over the layer fade time and the effect ends
                ASSERT_TRUE( player.Stop( capped, true ) );
                for ( UInt32 i=0; i<30; ++i )
                    player.Update( 1.0f / 30.0f );
                ASSERT_FALSE( player.GetGasInfo( capped, "gas", info ) );
                ASSERT_TRUE( player.GetGasInfo( handle, "gas", info ) );
                ASSERT_TRUE( player.Stop( handle, false ) );
                player.Shutdown();
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GasVolume: " << e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "Gas layer: the particles of a PARTICLE layer feed the gas through their splats; without density in the source nothing is added" )
            try
            {
                // the ParticleFX plugin makes the Point emitter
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
                ASSERT_TRUE( MakeGasParticleTemplate() );

                Float64 totals[ 2 ] = { 0.0, 0.0 };
                for ( UInt32 pass=0; pass<2; ++pass )
                {
                    CLookTestScene scene( pass ? "GasLayerParticlesNone" : "GasLayerParticles" );
                    SFX::CEffectLibrary library;
                    SFX::CEffectDefinition def;
                    def.m_id = "fx/gasparticles";
                    def.m_fadeOutTime = 0.25f;
                    def.m_category = "area";
                    SFX::SEffectLayer particles;
                    particles.name = "sparks";
                    particles.kind = SFX::EFFECTLAYERKIND_PARTICLE;
                    particles.attach = SFX::EFFECTATTACH_WORLD;
                    particles.particleTemplate = GasParticleTemplate;
                    particles.worldSpace = false;
                    def.m_layers.push_back( particles );
                    SFX::SEffectLayer gasLayer;
                    gasLayer.name = "gas";
                    gasLayer.kind = SFX::EFFECTLAYERKIND_GAS;
                    gasLayer.attach = SFX::EFFECTATTACH_WORLD;
                    gasLayer.gas = MakeBoxGas();
                    gasLayer.gas.m_extents[ 0 ] = gasLayer.gas.m_extents[ 1 ] = gasLayer.gas.m_extents[ 2 ] = 6.0f;
                    gasLayer.gas.m_pivot[ 1 ] = 2.5f;
                    gasLayer.gas.m_resolutionMaxAxis = 16;
                    SFX::CGasDefinition::SSource source;
                    source.particleLayer = "sparks";
                    source.density = pass ? 0.0f : 5.0f;
                    source.temperature = pass ? 0.0f : 1.0f;
                    source.velocityMult = 0.5f;
                    source.splatCellsDensity = 1;
                    source.splatCellsTemperature = 1;
                    source.splatCellsVelocity = 1;
                    gasLayer.gas.m_sources.push_back( source );
                    def.m_layers.push_back( gasLayer );
                    ASSERT_TRUE( library.Add( def ) );

                    CEffectPlayer player;
                    ASSERT_TRUE( player.Initialize( scene.sceneManager, &library ) );
                    CEffectPlayer::SPlayParams params;
                    const TEffectHandle handle = player.PlayAt( "fx/gasparticles", Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, params );
                    ASSERT_TRUE( 0 != handle );
                    for ( UInt32 i=0; i<45; ++i )
                        player.Update( 1.0f / 30.0f );
                    CEffectPlayer::SGasInfo info;
                    ASSERT_TRUE( player.GetGasInfo( handle, "gas", info ) );
                    totals[ pass ] = info.totalDensity;
                    player.Shutdown();
                }
                ASSERT_TRUE( totals[ 0 ] > 0.0 );
                ASSERT_TRUE( totals[ 1 ] == 0.0 );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GasVolume: " << e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END
    }
    TearDownRenderOgre();
    // the plugin of the particle test, if it was loaded: the Ogre systems it was installed in are gone
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( ParticlePluginGroup );
}

/*-------------------------------------------------------------------------*/
