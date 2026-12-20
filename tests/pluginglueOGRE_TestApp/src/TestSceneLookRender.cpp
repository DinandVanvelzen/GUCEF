/*
 *  pluginglueOGRE_TestApp: Tests of the drawing of the scene look: exposure, height fog and tonemapping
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

#include "OgreRoot.h"
#include "OgreRenderWindow.h"
#include "OgreRenderTexture.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreLight.h"
#include "OgreViewport.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreCompositorManager.h"
#include "OgreCompositorChain.h"
#include "OgreCompositorInstance.h"
#include "OgreException.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"
#include "OgreShaderSubRenderState.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHeightFogSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H ? */

#ifndef GUCEF_MATERIAL_CEXPOSUREMATH_H
#include "gucefMATERIAL_CExposureMath.h"
#define GUCEF_MATERIAL_CEXPOSUREMATH_H
#endif /* GUCEF_MATERIAL_CEXPOSUREMATH_H ? */

#ifndef GUCEF_MATERIAL_CCOLOURGRADINGLUT_H
#include "gucefMATERIAL_CColourGradingLut.h"
#define GUCEF_MATERIAL_CCOLOURGRADINGLUT_H
#endif /* GUCEF_MATERIAL_CCOLOURGRADINGLUT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#include "pluginglueOGRE_COgreShaderTechniqueResolver.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H ? */

#include "TestSupport.h"
#include "TestRenderScene.h"
#include "TestHeightFog.h"
#include "TestTerrainSurface.h"
#include "TestSky.h"
#include "TestBakedLightingRender.h"
#include "TestDecals.h"
#include "TestSubsurface.h"
#include "TestScreenSpace.h"
#include "TestSceneTexture.h"
#include "TestParticleColour.h"
#include "TestSceneWarmUp.h"
#include "TestSceneLookBloom.h"
#include "TestSceneLookRender.h"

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

typedef PLUGINGLUE::OGRE::CSceneLook TLook;
typedef MATERIAL::CSceneLookDefinition TDefinition;
typedef MATERIAL::CLookSettings TSettings;

const char* const TestGroup = RenderTestGroup;
const UInt32 TargetSize = RenderTargetSize;
const Float32 CameraDistance = 5.0f;
const Float32 FieldOfView = RenderFieldOfView;

/** The albedo of the grey card, linear */
const Float32 GreyCardAlbedo = 0.18f;

/**
 *  The powerScale of an Ogre rect light (LT_RECTLIGHT, RTSS Cook Torrance with its LTC area lights) per cd/m2 of luminance of the
 *  source: the light then gives a Lambert surface the radiance albedo x F x L of the form factor F
 */
const Float32 RectLightPowerScalePerLuminance = 0.25f;

/*-------------------------------------------------------------------------*/

/**
 *  The radiance factor of Ogre's Cook Torrance lighting for a dielectric of roughness 1 lit and seen along its normal:
 *  ( Fd + Fr x energy compensation ) per unit of illuminance. Fd = albedo / pi; with the light, the view and the normal
 *  in one line NoH = NoV = NoL = LoH = 1, so D_GGX = 1 / pi, V_SmithGGXCorrelated = 0.5 / ( 1 + 1 ) = 0.25 and the
 *  Fresnel term is f0 = 0.04; the energy compensation is 1 + f0 ( 1 / 0.5 - 1 ) = 1.04. The specular part adds 0.0104 / pi.
 */
Float64
CookTorranceNormalIncidence( Float64 albedo )
{GUCEF_TRACE;

    const Float64 pi = MATH::CTMathConstants< Float64 >::Pi();
    const Float64 f0 = 0.04;
    const Float64 specular = ( 1.0 / pi ) * 0.25 * f0 * ( 1.0 + f0 * ( 1.0 / 0.5 - 1.0 ) );
    return albedo / pi + specular;
}

/*-------------------------------------------------------------------------*/

/** The 8 bit value the tonemap pass writes for an exposed linear grey value: the CPU chain of MATERIAL::CColourGradingLut, sRGB encoded */
Int32
ExpectedByte( const TSettings& settings, Float32 exposedLinear )
{GUCEF_TRACE;

    MATERIAL::CColourGradingLut lut;
    const Float32 in[ 3 ] = { exposedLinear, exposedLinear, exposedLinear };
    Float32 out[ 3 ] = { 0.0f, 0.0f, 0.0f };
    CORE::CString problem;
    if ( !lut.Evaluate( settings, in, out, problem ) )
        return -1000;
    return (Int32) ::floor( MATH::LinearToSrgb< Float64 >( out[ 1 ] ) * 255.0 + 0.5 );
}

/*-------------------------------------------------------------------------*/

/** A definition of a physical scene with a fixed exposure and a tonemapper */
TDefinition
FixedLook( Float32 ev100, TSettings::ETonemapper tonemapper )
{GUCEF_TRACE;

    TDefinition definition;
    definition.lightingUnits = "physical";
    definition.look.overrides = TSettings::OVERRIDE_EXPOSURE | TSettings::OVERRIDE_TONEMAP;
    definition.look.exposureMode = TSettings::EXPOSUREMODE_FIXED;
    definition.look.exposureEv100 = ev100;
    definition.look.tonemapper = tonemapper;
    return definition;
}

/*-------------------------------------------------------------------------*/

const Float32 Grey[ 3 ] = { 1.0f, 1.0f, 1.0f };

/*-------------------------------------------------------------------------*/

void
TestTypesAndLifecycle( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SceneLook: the sub render states are registered, Create sets the scheme and the compositor, a second look takes the next scheme name, Destroy restores the viewport" )
        try
        {
            PLUGINGLUE::OGRE::CExposureSubRenderState exposure;
            PLUGINGLUE::OGRE::CHeightFogSubRenderState heightFog;
            ASSERT_TRUE( exposure.getType() == "GucefExposure" );
            ASSERT_TRUE( heightFog.getType() == "GucefHeightFog" );
            ASSERT_TRUE( exposure.getExecutionOrder() > heightFog.getExecutionOrder() );
            Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            ASSERT_TRUE( GUCEF_NULL != generator.getSubRenderStateFactory( "GucefExposure" ) );
            ASSERT_TRUE( GUCEF_NULL != generator.getSubRenderStateFactory( "GucefHeightFog" ) );

            TLook look;
            TDefinition definition = FixedLook( 15.0f, TSettings::TONEMAPPER_NONE );
            CORE::CString problem;
            ASSERT_FALSE( look.Create( GUCEF_NULL, GUCEF_NULL, definition, TestGroup, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );

            CLookTestScene scene( "pluginglueOGRE_TestApp/SceneLook/Lifecycle" );
            problem.Clear();
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, definition, TestGroup, problem ) );
            ASSERT_TRUE( look.IsCreated() );
            ASSERT_TRUE( look.GetSchemeName() == TLook::SchemeName );
            ASSERT_TRUE( scene.viewport->getMaterialScheme() == TLook::SchemeName );
            ASSERT_TRUE( Ogre::CompositorManager::getSingleton().hasCompositorChain( scene.viewport ) );
            ASSERT_TRUE( ::fabs( look.GetCurrentEv100() - 15.0f ) < 1.0e-6f );
            ASSERT_TRUE( ::fabs( look.GetCurrentExposureScale() - MATERIAL::CExposureMath::ExposureScale( 15.0f, 0.0f ) ) < 1.0e-9f );

            CLookTestScene second( "pluginglueOGRE_TestApp/SceneLook/Lifecycle2" );
            TLook secondLook;
            ASSERT_TRUE( secondLook.Create( second.sceneManager, second.viewport, definition, TestGroup, problem ) );
            ASSERT_TRUE( secondLook.GetSchemeName() == CORE::CString( TLook::SchemeName ) + "2" );
            ASSERT_TRUE( secondLook.AttachToScheme( "pluginglueOGRE_TestApp/ShadowVariant", problem ) );
            secondLook.Destroy();
            ASSERT_TRUE( second.viewport->getMaterialScheme() == Ogre::MSN_SHADERGEN );

            look.Destroy();
            ASSERT_FALSE( look.IsCreated() );
            ASSERT_TRUE( scene.viewport->getMaterialScheme() == Ogre::MSN_SHADERGEN );
            ASSERT_FALSE( Ogre::CompositorManager::getSingleton().hasCompositorChain( scene.viewport ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneLookRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/**
 *  A card of 'albedo' filling the view, lit along its normal by 'type' at 'position' with 'power', drawn with 'definition'.
 *  A rect light gets a square source of 'sourceSize' metres facing the card.
 */
bool
DrawGreyCard( const char* name, const TDefinition& definition, Ogre::Light::LightTypes type, Float32 power, const Ogre::Vector3& position,
              Int32& centreByte, Float32& centreHdr, Float32 albedo = GreyCardAlbedo, Float32 sourceSize = 0.0f )
{GUCEF_TRACE;

    const CORE::CString material = CORE::CString( "pluginglueOGRE_TestApp/GreyCard/" ) + name;
    if ( !MakePbrMaterial( material, TestGroup, albedo, 1.0f ) )
        return false;
    CLookTestScene scene( ( CORE::CString( "pluginglueOGRE_TestApp/SceneLook/" ) + name ).C_String() );
    scene.AddSquare( material, TestGroup, 40.0f, 0.0f, 0.0f, Grey );
    Ogre::Light* light = scene.AddLight( type, power, position );
    if ( 0.0f < sourceSize )
        light->setSourceSize( sourceSize, sourceSize );

    TLook look;
    CORE::CString problem;
    if ( !look.Create( scene.sceneManager, scene.viewport, definition, TestGroup, problem ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneLookRender tests: " << problem );
        return false;
    }
    scene.Draw( &look );
    scene.Draw( &look );
    centreByte = scene.Byte( TargetSize / 2, TargetSize / 2, 1 );
    centreHdr = scene.Hdr( TargetSize / 2, TargetSize / 2, 1 );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookRender tests: " << name << ": centre pixel " << centreByte << ", scene value " << centreHdr
        << " (red " << scene.Byte( TargetSize / 2, TargetSize / 2, 0 ) << ", blue " << scene.Byte( TargetSize / 2, TargetSize / 2, 2 ) << ")" );
    look.Destroy();
    Ogre::MaterialManager::getSingleton().remove( material, TestGroup );
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestGreyCard( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SceneLook: a grey card under 100,000 lux at EV100 15 and under a 1000 cd point light 2 m away at EV100 6.356, tonemapper none: the pixels of the CPU chain" )
        try
        {
            // the Lambert part alone gives 0.18 / pi x 100,000 x 1 / ( 1.2 x 2^15 ) = 0.14571, sRGB 107; Ogre's Cook Torrance
            // adds its specular lobe at normal incidence, 0.0104 / pi
            const Float64 exposed = CookTorranceNormalIncidence( GreyCardAlbedo ) * 100000.0 * MATERIAL::CExposureMath::ExposureScale( 15.0f, 0.0f );
            const TDefinition sunLook = FixedLook( 15.0f, TSettings::TONEMAPPER_NONE );
            const Int32 expected = ExpectedByte( sunLook.look, (Float32) exposed );
            ASSERT_TRUE( 107 == ExpectedByte( sunLook.look, MATERIAL::CExposureMath::ExposedLambert( GreyCardAlbedo, 100000.0f, 15.0f, 0.0f ) ) );

            Int32 byte = 0;
            Float32 value = 0.0f;
            ASSERT_TRUE( DrawGreyCard( "Sun", sunLook, Ogre::Light::LT_DIRECTIONAL, 100000.0f, Ogre::Vector3( 0, 0, 10 ), byte, value ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookRender tests: grey card in the sun: expected " << expected << " (scene value " << exposed << ")" );
            ASSERT_TRUE( ::abs( byte - expected ) <= 1 );
            ASSERT_TRUE( ::fabs( value - exposed ) <= 0.002 * exposed );

            // 1000 cd at 2 m: 250 lux, EV100 15 - log2( 400 ); the attenuation constant 0.0001 keeps it 1 / ( 0.0001 + d^2 ).
            // The centre pixel (32.5, 32.5 of 64) sees the card 'offset' metres from the axis along x and y: the light
            // arrives over d^2 = 4 + 2 offset^2 at the cosine 2 / d (the lobes of a roughness of 1 hardly change over that)
            const Float32 ev100 = 15.0f - (Float32) ( ::log( 400.0 ) / ::log( 2.0 ) );
            const TDefinition pointLook = FixedLook( ev100, TSettings::TONEMAPPER_NONE );
            const Float64 offset = CameraDistance * ::tan( FieldOfView * 0.5 ) * ( 0.5 / ( TargetSize * 0.5 ) );
            const Float64 distanceSquared = 4.0 + 2.0 * offset * offset;
            const Float64 cosine = 2.0 / ::sqrt( distanceSquared );
            const Float64 pointExposed = CookTorranceNormalIncidence( GreyCardAlbedo ) * 1000.0 * cosine / ( 0.0001 + distanceSquared )
                                         * MATERIAL::CExposureMath::ExposureScale( ev100, 0.0f );
            const Int32 pointExpected = ExpectedByte( pointLook.look, (Float32) pointExposed );
            ASSERT_TRUE( DrawGreyCard( "Point", pointLook, Ogre::Light::LT_POINT, 1000.0f, Ogre::Vector3( 0, 0, 2 ), byte, value ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookRender tests: grey card under the point light: expected " << pointExpected << " (scene value " << pointExposed << ")" );
            ASSERT_TRUE( ::abs( byte - pointExpected ) <= 1 );
            ASSERT_TRUE( ::fabs( value - pointExposed ) <= 0.002 * pointExposed );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneLookRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The form factor from a point to a rectangle of a x b parallel to it at the height c, with a corner above the point */
Float64
CornerFormFactor( Float64 a, Float64 b, Float64 c )
{GUCEF_TRACE;

    const Float64 x = a / c;
    const Float64 y = b / c;
    const Float64 sx = ::sqrt( 1.0 + x * x );
    const Float64 sy = ::sqrt( 1.0 + y * y );
    return ( x / sx * ::atan( y / sx ) + y / sy * ::atan( x / sy ) ) / ( 2.0 * MATH::CTMathConstants< Float64 >::Pi() );
}

/*-------------------------------------------------------------------------*/

void
TestRectLightCalibration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SceneLook: a rect light of luminance L over a Lambert card gives the radiance albedo x F x L of the form factor F with the powerScale of RectLightPowerScalePerLuminance" )
        try
        {
            // a 1 x 1 m source 1 m above the card; the centre pixel sees the card 'offset' metres off the axis along x and y
            const Float64 offset = CameraDistance * ::tan( FieldOfView * 0.5 ) * ( 0.5 / ( TargetSize * 0.5 ) );
            const Float64 formFactor = CornerFormFactor( 0.5 - offset, 0.5 - offset, 1.0 ) + CornerFormFactor( 0.5 + offset, 0.5 - offset, 1.0 )
                                     + CornerFormFactor( 0.5 - offset, 0.5 + offset, 1.0 ) + CornerFormFactor( 0.5 + offset, 0.5 + offset, 1.0 );
            const Float32 luminance = 1000.0f;
            const Float32 power = luminance * RectLightPowerScalePerLuminance;
            const TDefinition look = FixedLook( 0.0f, TSettings::TONEMAPPER_NONE );
            const Float64 scale = MATERIAL::CExposureMath::ExposureScale( 0.0f, 0.0f );

            // the specular lobe is the same for both albedos: the difference is the diffuse part alone
            Int32 byte = 0;
            Float32 dark = 0.0f;
            Float32 light = 0.0f;
            ASSERT_TRUE( DrawGreyCard( "RectDark", look, Ogre::Light::LT_RECTLIGHT, power, Ogre::Vector3( 0, 0, 1 ), byte, dark, 0.18f, 1.0f ) );
            ASSERT_TRUE( DrawGreyCard( "RectLight", look, Ogre::Light::LT_RECTLIGHT, power, Ogre::Vector3( 0, 0, 1 ), byte, light, 0.5f, 1.0f ) );
            const Float64 measured = ( (Float64) light - (Float64) dark ) / ( 0.5 - 0.18 ) / scale;
            const Float64 expected = formFactor * luminance;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookRender tests: rect light: radiance per albedo " << measured << ", form factor x luminance "
                << expected << " (form factor " << formFactor << "), powerScale per luminance "
                << RectLightPowerScalePerLuminance << ", measured factor " << measured / expected );
            ASSERT_TRUE( ::fabs( measured / expected - 1.0 ) < 0.02 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneLookRender tests: " << e.getFullDescription() );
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
TestTonemappers( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SceneLook: the tonemap pass with the grading table of each tonemapper over 8 exposures gives the pixels of MATERIAL::CColourGradingLut::Evaluate within 1/255" )
        try
        {
            const TSettings::ETonemapper tonemappers[] = { TSettings::TONEMAPPER_NONE, TSettings::TONEMAPPER_ACES, TSettings::TONEMAPPER_UNREAL_FILMIC,
                                                           TSettings::TONEMAPPER_NEUTRAL, TSettings::TONEMAPPER_CUSTOM };
            const char* names[] = { "None", "Aces", "UnrealFilmic", "Neutral", "Custom" };
            const CORE::CString material = "pluginglueOGRE_TestApp/GreyCard/Tonemap";
            ASSERT_TRUE( MakePbrMaterial( material, TestGroup, GreyCardAlbedo, 1.0f ) );
            CLookTestScene scene( "pluginglueOGRE_TestApp/SceneLook/Tonemap" );
            scene.AddSquare( material, TestGroup, 40.0f, 0.0f, 0.0f, Grey );
            scene.AddLight( Ogre::Light::LT_DIRECTIONAL, 100000.0f, Ogre::Vector3( 0, 0, 10 ) );
            const Float64 radiance = CookTorranceNormalIncidence( GreyCardAlbedo ) * 100000.0;

            Int32 worst = 0;
            for ( UInt32 t=0; t<sizeof( tonemappers ) / sizeof( tonemappers[ 0 ] ); ++t )
            {
                TDefinition definition = FixedLook( 15.0f, tonemappers[ t ] );
                if ( TSettings::TONEMAPPER_CUSTOM == tonemappers[ t ] )
                {
                    // a curve with a toe and a shoulder (Unity custom tonemapper values)
                    definition.look.filmToe = 0.3f;
                    definition.look.filmSlope = 0.4f;
                    definition.look.filmShoulder = 0.5f;
                    definition.look.filmBlackClip = 2.0f;
                    definition.look.filmWhiteClip = 0.5f;
                }
                TLook look;
                CORE::CString problem;
                ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, definition, TestGroup, problem ) );
                for ( Int32 ev=10; ev<=17; ++ev )
                {
                    look.SetExposureOverride( (Float32) ev );
                    scene.Draw( &look );
                    const Float64 exposed = radiance * MATERIAL::CExposureMath::ExposureScale( (Float32) ev, 0.0f );
                    const Int32 expected = ExpectedByte( definition.look, (Float32) exposed );
                    const Int32 byte = scene.Byte( TargetSize / 2, TargetSize / 2, 1 );
                    const Int32 difference = ::abs( byte - expected );
                    if ( difference > worst )
                        worst = difference;
                    if ( difference > 1 )
                    {
                        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneLookRender tests: tonemapper " << names[ t ] << " at EV100 " << ev
                            << ": pixel " << byte << ", CPU chain " << expected << " (scene value " << exposed << ")" );
                    }
                    ASSERT_TRUE( difference <= 1 );
                }
                look.Destroy();
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookRender tests: tonemappers: largest difference to the CPU chain " << worst << "/255" );
            Ogre::MaterialManager::getSingleton().remove( material, TestGroup );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneLookRender tests: " << e.getFullDescription() );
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
TestUnexposedHelper( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SceneLook: a helper material of Ogre's internal group is drawn without the exposure, the same material in a scene group is exposed and made linear" )
        try
        {
            const CORE::CString helper = "pluginglueOGRE_TestApp/SceneLook/Helper";
            const CORE::CString exposedName = "pluginglueOGRE_TestApp/SceneLook/Exposed";
            MakeVertexColourMaterial( helper, Ogre::RGN_INTERNAL );
            MakeVertexColourMaterial( exposedName, TestGroup );
            CLookTestScene scene( "pluginglueOGRE_TestApp/SceneLook/Helper" );
            // values of 8 bit vertex colours
            const Float32 colour[ 3 ] = { 64.0f / 255.0f, 128.0f / 255.0f, 192.0f / 255.0f };
            scene.AddSquare( helper, Ogre::RGN_INTERNAL, 2.0f, -1.5f, 0.0f, colour );
            scene.AddSquare( exposedName, TestGroup, 2.0f, 1.5f, 0.0f, colour );

            PLUGINGLUE::OGRE::COgreShaderTechniqueResolver* resolver = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().GetShaderTechniqueResolver();
            ASSERT_TRUE( GUCEF_NULL != resolver && resolver->IsUnexposedResourceGroup( Ogre::RGN_INTERNAL ) );

            TLook look;
            CORE::CString problem;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, FixedLook( 2.0f, TSettings::TONEMAPPER_NONE ), TestGroup, problem ) );
            scene.Draw( &look );
            scene.Draw( &look );
            const Float32 scale = MATERIAL::CExposureMath::ExposureScale( 2.0f, 0.0f );
            const UInt32 left = 16, right = 48, row = TargetSize / 2;
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 helperValue = scene.Hdr( left, row, c );
                const Float32 exposedValue = scene.Hdr( right, row, c );
                const Float32 expected = (Float32) ::pow( (Float64) colour[ c ], 2.2 ) * scale;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookRender tests: helper channel " << c << ": " << helperValue << " (colour " << colour[ c ]
                    << "), exposed " << exposedValue << " (expected " << expected << ")" );
                ASSERT_TRUE( ::fabs( helperValue - colour[ c ] ) < 0.002f );
                ASSERT_TRUE( ::fabs( exposedValue - expected ) < 0.002f * expected + 1.0e-4f );
            }

            // a group made unexposed later takes the look out of materials that have it already
            resolver->AddUnexposedResourceGroup( TestGroup );
            scene.Draw( &look );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookRender tests: the scene group made unexposed: " << scene.Hdr( right, row, 1 ) );
            ASSERT_TRUE( ::fabs( scene.Hdr( right, row, 1 ) - colour[ 1 ] ) < 0.002f );
            resolver->RemoveUnexposedResourceGroup( TestGroup );
            scene.Draw( &look );
            ASSERT_TRUE( ::fabs( scene.Hdr( right, row, 1 ) - (Float32) ::pow( (Float64) colour[ 1 ], 2.2 ) * scale ) < 0.002f );
            look.Destroy();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneLookRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Auto exposure of a grey card in the sun from EV100 20 (too dark) for 2 simulated seconds at 30 frames a second */
void
RunAutoExposure( TSettings::EExposureMode mode, bool centreWeighted )
{GUCEF_TRACE;

    const CORE::CString material = "pluginglueOGRE_TestApp/GreyCard/Auto";
    if ( !Ogre::MaterialManager::getSingleton().resourceExists( material, TestGroup ) )
        ASSERT_TRUE( MakePbrMaterial( material, TestGroup, GreyCardAlbedo, 1.0f ) );
    CLookTestScene scene( ( "pluginglueOGRE_TestApp/SceneLook/Auto" + CORE::ToString( (UInt32) mode ) ).C_String() );
    scene.AddSquare( material, TestGroup, 40.0f, 0.0f, 0.0f, Grey );
    scene.AddLight( Ogre::Light::LT_DIRECTIONAL, 100000.0f, Ogre::Vector3( 0, 0, 10 ) );

    TDefinition definition = FixedLook( 20.0f, TSettings::TONEMAPPER_NONE );
    definition.look.exposureMode = mode;
    definition.look.exposureMinEv100 = -10.0f;
    definition.look.exposureMaxEv100 = 20.0f;
    definition.look.adaptationSpeedUp = 3.0f;
    definition.look.adaptationSpeedDown = 1.0f;
    definition.look.centreWeighted = centreWeighted;
    TLook look;
    CORE::CString problem;
    ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, definition, TestGroup, problem ) );
    ASSERT_TRUE( ::fabs( look.GetCurrentEv100() - 20.0f ) < 1.0e-6f );

    const Float64 luminance = CookTorranceNormalIncidence( GreyCardAlbedo ) * 100000.0;
    const Float32 target = MATERIAL::CExposureMath::TargetEv100( (Float32) luminance, -10.0f, 20.0f );
    for ( UInt32 frame=0; frame<60; ++frame )
        scene.Draw( &look );
    Float32 metered = 0.0f;
    ASSERT_TRUE( look.GetMeteredSceneLuminance( metered ) );
    const Float64 exposed = luminance * look.GetCurrentExposureScale();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneLookRender tests: auto exposure mode " << (UInt32) mode << ": EV100 " << look.GetCurrentEv100()
        << " target " << target << ", metered " << metered << " cd/m2 of " << luminance << ", exposed " << exposed
        << ", pixel " << scene.Byte( TargetSize / 2, TargetSize / 2, 1 ) );
    ASSERT_TRUE( ::fabs( metered - luminance ) < 0.005 * luminance );
    ASSERT_TRUE( ::fabs( look.GetCurrentEv100() - target ) < 0.05f );
    // the metering puts the average at 12.5 / ( 100 x 1.2 ) = 0.1042 of the scene luminance before compensation
    ASSERT_TRUE( ::fabs( exposed - 12.5 / 120.0 ) < 0.004 );
    ASSERT_TRUE( ::abs( scene.Byte( TargetSize / 2, TargetSize / 2, 1 ) - ExpectedByte( definition.look, (Float32) exposed ) ) <= 1 );
    look.Destroy();
}

/*-------------------------------------------------------------------------*/

void
TestAutoExposure( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SceneLook: automatic exposure (average, centre weighted, histogram) meters the scene luminance and converges from EV100 20 within 2 simulated seconds" )
        try
        {
            RunAutoExposure( TSettings::EXPOSUREMODE_AUTO_AVERAGE, false );
            RunAutoExposure( TSettings::EXPOSUREMODE_AUTO_AVERAGE, true );
            RunAutoExposure( TSettings::EXPOSUREMODE_AUTO_HISTOGRAM, false );
            Ogre::MaterialManager::getSingleton().remove( "pluginglueOGRE_TestApp/GreyCard/Auto", TestGroup );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneLookRender tests: " << e.getFullDescription() );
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
PerformSceneLookRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.SceneLookRender" );

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "SceneLookRender: the Ogre systems with the OpenGL 3+ render system, a headless window and the shader generator" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpRenderOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneLookRender tests: " << e.getFullDescription() );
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
        TestTypesAndLifecycle();
        TestGreyCard();
        TestRectLightCalibration();
        TestTonemappers();
        TestUnexposedHelper();
        TestAutoExposure();
        PerformHeightFogRenderTests();
        PerformSkyRenderTests();
        PerformBakedLightingRenderTests();
        PerformDecalRenderTests();
        PerformTerrainSurfaceRenderTests();
        PerformSubsurfaceRenderTests();
        PerformScreenSpaceRenderTests();
        PerformSceneTextureTests();
        PerformParticleColourRenderTests();
        PerformSceneWarmUpRenderTests();
        PerformBloomRenderTests();
    }
    TearDownRenderOgre();
}

/*-------------------------------------------------------------------------*/
