/*
 *  pluginglueOGRENEXT_TestApp: tests of the look of a scene: exposure, tone mapping, bloom and volumes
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
#include <OgreCamera.h>
#include <OgreHlmsManager.h>
#include <OgreHlmsPbs.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreImage2.h>
#include <OgreItem.h>
#include <OgreRenderSystem.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTextureBox.h>
#include <OgreTextureGpuManager.h>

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

#ifndef GUCEF_MATERIAL_CEXPOSUREMATH_H
#include "gucefMATERIAL_CExposureMath.h"
#define GUCEF_MATERIAL_CEXPOSUREMATH_H
#endif /* GUCEF_MATERIAL_CEXPOSUREMATH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#include "pluginglueOGRENEXT_COgreNextSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H ? */

#include "TestOgreNextEffects.h"
#include "TestOgreNextGraphSupport.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextSceneLook.h"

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

typedef PLUGINGLUE::OGRENEXT::COgreNextSceneLook    TLook;
typedef MATERIAL::CSceneLookDefinition  TDefinition;
typedef MATERIAL::CLookSettings         TSettings;
typedef MATERIAL::CColourGradingLut     TGradingLut;
typedef MATERIAL::CExposureMath         TExposure;
typedef Ogre::Vector3                               TVector;

/*-------------------------------------------------------------------------*/

/** What the filter of the GPU gives of the baked table for a linear colour, encoded in sRGB */
void
LookUp( const TGradingLut& grading, const Float32 colour[ 3 ], Float32 display[ 3 ] )
{GUCEF_TRACE;

    const UInt32 size = TGradingLut::LutSize;
    UInt32 low[ 3 ];
    Float32 part[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float32 place = TGradingLut::ShaperEncode( colour[ c ] ) * (Float32) ( size - 1 );
        low[ c ] = place >= (Float32) ( size - 1 ) ? size - 2 : (UInt32) place;
        part[ c ] = place - (Float32) low[ c ];
        display[ c ] = 0.0f;
    }
    for ( UInt32 corner=0; corner<8; ++corner )
    {
        Float32 weight = 1.0f;
        UInt32 at[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 upper = ( corner >> c ) & 1;
            at[ c ] = low[ c ] + upper;
            weight *= 1 == upper ? part[ c ] : 1.0f - part[ c ];
        }
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32 texel = grading.GetTexels()[ ( ( (size_t) at[ 2 ] * size + at[ 1 ] ) * size + at[ 0 ] ) * 3 + c ];
            display[ c ] += weight * MATH::LinearToSrgb< Float32 >( texel < 0.0f ? 0.0f : ( texel > 1.0f ? 1.0f : texel ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** What the fog leaves of a colour at the end of a ray, from the sum over the density at 20000 places of the ray */
void
FogByIntegration( const TDefinition::SFog& fog, const TVector& sun, const TVector& from, const TVector& to, const TVector& colour, Float32 out[ 3 ] )
{GUCEF_TRACE;

    const TVector ray = to - from;
    const Float64 length = ray.length();
    const TVector direction = ray / (Ogre::Real) length;
    Float64 depth = 0.0;
    if ( TDefinition::FOGMODE_EXP == fog.mode )
    {
        const UInt32 steps = 20000;
        const Float64 step = ( length - fog.start ) / steps;
        for ( UInt32 i=0; i<steps && step>0.0; ++i )
        {
            const Float64 height = from.y + direction.y * ( fog.start + ( i + 0.5 ) * step ) - fog.height;
            depth += step * fog.density * exp( -fog.heightFalloff * height );
            depth += step * fog.secondDensity * exp( -fog.secondHeightFalloff * ( height - fog.secondHeightOffset ) );
        }
    }
    const Float64 lowest = 1.0 - fog.maxOpacity;
    Float64 transmittance = exp( -depth ), lobe = 0.0, sunTransmittance = 1.0;
    if ( TDefinition::FOGMODE_EXP2 == fog.mode )
        transmittance = exp( -( fog.density * length ) * ( fog.density * length ) );
    if ( TDefinition::FOGMODE_LINEAR == fog.mode )
        transmittance = length <= fog.start ? 1.0 : ( length >= fog.end ? 0.0 : ( fog.end - length ) / ( fog.end - fog.start ) );
    transmittance = transmittance > lowest ? transmittance : lowest;
    if ( depth > 0.0 && direction.dotProduct( sun ) > 0.0f )
    {
        const Float64 beyond = length > fog.directionalStart ? length - fog.directionalStart : 0.0;
        lobe = pow( (Float64) direction.dotProduct( sun ), (Float64) fog.directionalExponent );
        sunTransmittance = exp( -depth / ( length - fog.start ) * beyond );
        sunTransmittance = sunTransmittance > lowest ? sunTransmittance : lowest;
    }
    if ( fog.cutoffDistance > 0.0f && length > fog.cutoffDistance )
        transmittance = sunTransmittance = 1.0;
    for ( UInt32 c=0; c<3; ++c )
        out[ c ] = (Float32) ( colour[ c ] * transmittance + fog.colour[ c ] * ( 1.0 - transmittance ) + fog.directionalInscattering[ c ] * lobe * ( 1.0 - sunTransmittance ) );
}

/*-------------------------------------------------------------------------*/

#define END_OF_RENDERER_TESTCASE    \
        catch ( const Ogre::Exception& e )      \
        {                                       \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Look tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
            ERRORHERE;                          \
        }                                       \
        catch ( ... )                           \
        {                                       \
            ERRORHERE;                          \
        }                                       \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------*/

void
TestLookOnRenderer( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Look: light of a wide range has the colours of the exposure and the grading of the CPU, on a linear and on an sRGB target" )
        try
        {
            const TVector lights[ 6 ] = { TVector( 900.0f, 400.0f, 50.0f ), TVector( 20.0f, 60.0f, 200.0f ), TVector( 5000.0f, 5000.0f, 5000.0f ), TVector( 3.0f, 8.0f, 2.0f ), TVector( 300.0f, 300.0f, 300.0f ), TVector( 1.0f, 30.0f, 3000.0f ) };
            for ( UInt32 i=0; i<6; ++i )
            {
                // three tone mappers with some grading, then the picture without the table
                TDefinition definition;
                definition.lightingUnits = "physical";
                definition.look.m_overrides = TSettings::OVERRIDE_EXPOSURE | TSettings::OVERRIDE_TONEMAP | TSettings::OVERRIDE_GRADING;
                definition.look.m_exposureEv100 = 8.0f;
                definition.look.m_exposureCompensation = 0.5f;
                definition.look.m_tonemapper = 1 == i % 3 ? TSettings::TONEMAPPER_UNREAL_FILMIC : ( 0 == i % 3 ? TSettings::TONEMAPPER_ACES : TSettings::TONEMAPPER_NEUTRAL );
                definition.look.m_saturation[ 3 ] = 1.2f;
                definition.look.m_contrast[ 3 ] = 1.1f;
                CLookTestScene test( i >= 3 );
                for ( UInt32 l=0; l<6; ++l )
                    test.AddLamp( lights[ l ], -1.5f + 1.5f * (Ogre::Real) ( l % 3 ), -0.8f + 1.6f * (Ogre::Real) ( l / 3 ), 1.0f );
                ASSERT_TRUE( test.Create( definition ) );
                test.look.Enable( TLook::FEATURE_TONEMAP, i != 5 );
                test.Draw();
                ASSERT_TRUE( 1 == test.look.GetBuildCount() );
                const Float32 scale = TExposure::ExposureScale( 8.0f, 0.5f );
                ASSERT_TRUE( fabsf( test.look.GetCurrentExposureScale() / scale - 1.0f ) < 0.001f && 8.0f == test.look.GetCurrentEv100() );
                TGradingLut grading;
                CORE::CString problem;
                ASSERT_TRUE( grading.Bake( definition.look, problem ) );
                for ( UInt32 l=0; l<6; ++l )
                {
                    const Float32 in[ 3 ] = { lights[ l ].x * scale, lights[ l ].y * scale, lights[ l ].z * scale };
                    const Ogre::Real x = -1.5f + 1.5f * (Ogre::Real) ( l % 3 ), y = -0.8f + 1.6f * (Ogre::Real) ( l / 3 );
                    if ( 5 == i )
                    {
                        ASSERT_TRUE( test.Is( x, y, in, 1 ) );
                        continue;
                    }
                    Float32 display[ 3 ];
                    LookUp( grading, in, display );
                    ASSERT_TRUE( test.Shows( x, y, display, 2 ) );
                }
            }
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Look: the metered exposure starts at that of the settings, adapts as on the CPU with both speeds and between the limits, and by the percentiles" )
        try
        {
            TDefinition definition;
            definition.lightingUnits = "physical";
            definition.look.m_overrides = TSettings::OVERRIDE_EXPOSURE;
            definition.look.m_exposureMode = TSettings::EXPOSUREMODE_AUTO_AVERAGE;
            definition.look.m_exposureEv100 = 6.0f;
            definition.look.m_exposureMinEv100 = -2.0f;
            definition.look.m_exposureMaxEv100 = 12.0f;
            definition.look.m_exposureCompensation = -1.0f;
            definition.look.m_adaptationSpeedUp = 3.0f;
            definition.look.m_adaptationSpeedDown = 1.0f;
            for ( UInt32 i=0; i<4; ++i )
            {
                // a bright and a dark scene, one beyond the limit, and one that is weighted at the centre
                const Float32 luminance = 1 == i ? 2.0f : ( 2 == i ? 60000.0f : 400.0f );
                definition.look.m_centreWeighted = 3 == i;
                CLookTestScene test;
                test.look.SetBackground( Ogre::ColourValue( luminance, luminance, luminance, 1.0f ) );
                ASSERT_TRUE( test.Create( definition ) );
                test.Draw( 0.1f );
                const Float32 target = TExposure::TargetEv100( luminance, -2.0f, 12.0f );
                Float32 expected = 6.0f;
                for ( UInt32 f=0; f<5; ++f )
                {
                    test.Draw( 0.2f );
                    expected = TExposure::AdaptEv100( expected, target, 3.0f, 1.0f, 0.2f );
                }
                // the frame that is on the screen has the exposure of that moment
                const Float32 grey[ 3 ] = { luminance * TExposure::ExposureScale( expected, -1.0f ), luminance * TExposure::ExposureScale( expected, -1.0f ), luminance * TExposure::ExposureScale( expected, -1.0f ) };
                Float32 out[ 3 ];
                CORE::CString problem;
                TGradingLut grading;
                ASSERT_TRUE( grading.Evaluate( definition.look, grey, out, problem ) );
                ASSERT_TRUE( test.Is( 0.0f, 0.0f, out, 6 ) );
                // the CPU knows it when it asks after the GPU is done
                Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->waitForStreamingCompletion();
                Float32 known = 0.0f;
                for ( UInt32 f=0; f<8; ++f )
                {
                    test.Draw( 0.0f );
                    known = test.look.GetCurrentEv100();
                }
                Float32 metered = 0.0f;
                ASSERT_TRUE( fabsf( known - expected ) < 0.01f );
                ASSERT_TRUE( test.look.GetMeteredSceneLuminance( metered ) && fabsf( metered / luminance - 1.0f ) < 0.01f );
            }

            // a quarter of the picture is bright: the percentiles leave it out or take it alone
            definition.look.m_exposureMode = TSettings::EXPOSUREMODE_AUTO_HISTOGRAM;
            definition.look.m_adaptationSpeedUp = definition.look.m_adaptationSpeedDown = 0.0f;
            for ( UInt32 i=0; i<2; ++i )
            {
                definition.look.m_histogramLowPercent = 0 == i ? 5.0f : 80.0f;
                definition.look.m_histogramHighPercent = 0 == i ? 70.0f : 95.0f;
                CLookTestScene test;
                test.look.SetBackground( Ogre::ColourValue( 16.0f, 16.0f, 16.0f, 1.0f ) );
                test.AddLamp( TVector( 512.0f, 512.0f, 512.0f ), 0.0f, 0.0f, 6.0f * 0.414213562f );
                ASSERT_TRUE( test.Create( definition ) );
                for ( UInt32 f=0; f<8; ++f )
                    test.Draw( 0.1f );
                Float32 metered = 0.0f;
                ASSERT_TRUE( test.look.GetMeteredSceneLuminance( metered ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Look tests on " << renderer << ": the percentiles meter " << metered );
                ASSERT_TRUE( fabsf( metered / ( 0 == i ? 16.0f : 512.0f ) - 1.0f ) < 0.02f );
                ASSERT_TRUE( fabsf( test.look.GetCurrentEv100() - TExposure::Ev100FromLuminance( metered ) ) < 0.01f );
            }
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Look: only the bloom and the metering make the workspace again, the adapted exposure outlives that, and an exposure from the texture gives the same bloom" )
        try
        {
            TDefinition definition;
            definition.lightingUnits = "physical";
            definition.look.m_overrides = TSettings::OVERRIDE_EXPOSURE | TSettings::OVERRIDE_BLOOM | TSettings::OVERRIDE_VIGNETTE;
            definition.look.m_exposureMode = TSettings::EXPOSUREMODE_AUTO_AVERAGE;
            definition.look.m_adaptationSpeedUp = definition.look.m_adaptationSpeedDown = 0.0f;
            definition.look.m_bloomIntensity = 0.5f;
            definition.look.m_bloomThreshold = -1.0f;
            CLookTestScene test;
            test.look.SetBackground( Ogre::ColourValue( 10.0f, 10.0f, 10.0f, 1.0f ) );
            test.AddLamp( TVector( 2000.0f, 500.0f, 100.0f ), 0.0f, 0.0f, 0.6f );
            ASSERT_TRUE( test.Create( definition ) );
            for ( UInt32 f=0; f<8; ++f )
                test.Draw( 0.1f );
            const Float32 adapted = test.look.GetCurrentEv100();
            const Int32 beside = test.Byte( 0.6f, 0.0f, 0 ), away = test.Byte( 2.0f, 2.0f, 0 );
            ASSERT_TRUE( 1 == test.look.GetBuildCount() && beside > away + 10 );

            // held at the same exposure the passes have it as a constant
            test.look.SetExposureOverride( adapted );
            test.Draw( 0.1f );
            ASSERT_TRUE( 2 == test.look.GetBuildCount() && adapted == test.look.GetCurrentEv100() );
            ASSERT_TRUE( abs( test.Byte( 0.6f, 0.0f, 0 ) - beside ) <= 2 && abs( test.Byte( 2.0f, 2.0f, 0 ) - away ) <= 2 );
            test.look.SetExposureOverride( adapted + 1.0f );
            test.look.Enable( TLook::FEATURE_VIGNETTE, false );
            test.Draw( 0.1f );
            ASSERT_TRUE( 2 == test.look.GetBuildCount() && test.Byte( 0.6f, 0.0f, 0 ) < beside );

            // without the bloom, back to the metering; the bloom comes and goes without a new start of the exposure
            test.look.Enable( TLook::FEATURE_BLOOM, false );
            test.Draw( 0.1f );
            ASSERT_TRUE( 3 == test.look.GetBuildCount() && abs( test.Byte( 0.6f, 0.0f, 0 ) - test.Byte( 2.0f, 2.0f, 0 ) ) <= 1 );
            test.look.ClearExposureOverride();
            for ( UInt32 f=0; f<8; ++f )
                test.Draw( 0.1f );
            ASSERT_TRUE( 4 == test.look.GetBuildCount() && fabsf( test.look.GetCurrentEv100() - adapted ) < 0.01f );
            const Int32 before = test.Byte( 2.0f, 2.0f, 0 );
            test.look.Enable( TLook::FEATURE_BLOOM, true );
            test.Draw( 0.0f );
            ASSERT_TRUE( 5 == test.look.GetBuildCount() && fabsf( test.look.GetCurrentEv100() - adapted ) < 0.01f );
            test.look.Enable( TLook::FEATURE_BLOOM, false );
            test.Draw( 0.0f );
            ASSERT_TRUE( abs( test.Byte( 2.0f, 2.0f, 0 ) - before ) <= 1 );
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Look: a volume at the camera changes the exposure, the vignette darkens the corners, the ambient light is that of the definition, and the last queues are not exposed" )
        try
        {
            TDefinition definition;                 // relative units: the compensation is the exposure
            definition.look.m_overrides = TSettings::OVERRIDE_VIGNETTE;
            definition.look.m_vignetteIntensity = 0.3f;
            definition.ambient.hasAmbient = true;
            definition.ambient.colour[ 0 ] = definition.ambient.colour[ 1 ] = definition.ambient.colour[ 2 ] = 0.25f;
            TDefinition::SVolume volume;
            volume.node = "lookvolume";
            volume.extents[ 0 ] = volume.extents[ 1 ] = volume.extents[ 2 ] = 2.0f;
            volume.weight = 1.0f;
            volume.look.m_overrides = TSettings::OVERRIDE_EXPOSURE;
            volume.look.m_exposureCompensation = 1.0f;
            definition.volumes.push_back( volume );

            CLookTestScene test;
            Ogre::SceneNode* node = test.scene.GetSceneManager()->getRootSceneNode()->createChildSceneNode();
            node->setName( "lookvolume" );
            node->setPosition( 0.0f, 0.0f, 50.0f );
            test.look.SetUnexposedQueue( 210 );
            test.look.SetBackground( Ogre::ColourValue( 0.2f, 0.2f, 0.2f, 1.0f ) );
            MakeMaterialTestDatablock( "pluginglueOGRENEXT_TestApp/LookWhite", TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
            test.scene.AddItem( "pluginglueOGRENEXT_TestApp/LookWhite", TVector( 0.0f, 0.0f, 0.0f ), 0.8f );
            Ogre::Item* gizmo = test.AddLamp( TVector( 0.5f, 0.25f, 1.0f ), 1.0f, 0.0f, 0.5f );
            gizmo->setRenderQueueGroup( 215 );
            const Ogre::ColourValue previous = test.scene.GetSceneManager()->getAmbientLightUpperHemisphere();
            ASSERT_TRUE( test.Create( definition ) );
            test.look.Enable( TLook::FEATURE_TONEMAP, false );
            test.look.Enable( TLook::FEATURE_VIGNETTE, false );
            test.Draw();
            const Float32 white[ 3 ] = { 0.25f, 0.25f, 0.25f }, brighter[ 3 ] = { 0.5f, 0.5f, 0.5f }, background[ 3 ] = { 0.2f, 0.2f, 0.2f };
            ASSERT_TRUE( test.Is( 0.0f, 0.0f, white, 2 ) && test.Is( 2.0f, 2.0f, background, 2 ) );
            ASSERT_TRUE( abs( test.Byte( 1.0f, 0.0f, 0 ) - 128 ) <= 1 && abs( test.Byte( 1.0f, 0.0f, 1 ) - 64 ) <= 1 && test.Byte( 1.0f, 0.0f, 2 ) == 255 );

            node->setPosition( 0.0f, 0.0f, 6.0f );
            test.Draw();
            ASSERT_TRUE( fabsf( test.look.GetCurrentExposureScale() - 2.0f ) < 0.001f && 1 == test.look.GetBuildCount() );
            ASSERT_TRUE( test.Is( 0.0f, 0.0f, brighter, 2 ) && abs( test.Byte( 1.0f, 0.0f, 0 ) - 128 ) <= 1 );

            test.look.Enable( TLook::FEATURE_VIGNETTE, true );
            const Int32 corner = test.Byte( 2.4f, 2.4f, 0 ), middle = test.Byte( 0.0f, 0.0f, 0 );
            test.Draw();
            ASSERT_TRUE( test.Byte( 2.4f, 2.4f, 0 ) < corner - 5 && abs( test.Byte( 0.0f, 0.0f, 0 ) - middle ) <= 1 );
            test.look.Destroy();
            // an ambient light of a hemisphere goes through the diffuse term for the roughness, which takes 0.68 of it at a roughness of 1
            Ogre::HlmsPbs* hlms = static_cast< Ogre::HlmsPbs* >( Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS ) );
            hlms->setAmbientLightMode( Ogre::HlmsPbs::AmbientHemisphereNormal );
            ASSERT_TRUE( test.Create( definition ) );
            test.look.Enable( TLook::FEATURE_VIGNETTE, false );
            test.Draw();
            const Float32 rough[ 3 ] = { 0.34f, 0.34f, 0.34f };
            const bool same = test.Is( 0.0f, 0.0f, rough, 3 );
            hlms->setAmbientLightMode( Ogre::HlmsPbs::AmbientAutoNormal );
            ASSERT_TRUE( same );
            test.look.Destroy();
            ASSERT_TRUE( previous == test.scene.GetSceneManager()->getAmbientLightUpperHemisphere() && GUCEF_NULL == test.look.GetWorkspace() );

            definition.look.m_exposureCompensation = -1.0f;
            definition.volumes[ 0 ].weight = 2.0f;
            CORE::CString problem;
            ASSERT_TRUE( !test.look.Create( test.scene.GetSceneManager(), GUCEF_NULL, test.scene.GetCamera(), definition, "General", problem ) && !problem.IsNULLOrEmpty() );
            ASSERT_FALSE( test.Create( definition ) );
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Look: the fog on a wall is the integral of its density along the view, with two layers, a start, the sun, the highest opacity and the cutoff, and the other modes" )
        try
        {
            CLookTestScene test;
            TDefinition definition;
            const TVector wall( 0.4f, 0.1f, 0.05f );
            Ogre::Item* item = test.AddLamp( wall, 0.0f, 0.0f, 4.6f );
            Ogre::Light* sun = test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 0.2f, -0.3f, 0.9f ).normalisedCopy(), 0.0f );
            sun->getParentSceneNode()->setName( "FogSun" );
            definition.sunNode = "FogSun";
            const TVector toSun = -TVector( 0.2f, -0.3f, 0.9f ).normalisedCopy();
            for ( UInt32 variant=0; variant<8; ++variant )
            {
                TDefinition::SFog fog;
                fog.mode = TDefinition::FOGMODE_EXP;
                fog.density = 0.12f;
                fog.heightFalloff = 0.8f;
                fog.height = -0.7f;
                fog.maxOpacity = 1.0f;
                fog.colour[ 0 ] = 0.1f; fog.colour[ 1 ] = 0.3f; fog.colour[ 2 ] = 0.6f;
                if ( 1 == variant )
                {
                    fog.secondDensity = 0.05f;
                    fog.secondHeightFalloff = 1.5f;
                    fog.secondHeightOffset = 1.2f;
                    fog.start = 2.0f;
                }
                if ( 2 == variant || 3 == variant )
                {
                    fog.directionalInscattering[ 0 ] = 0.7f; fog.directionalInscattering[ 1 ] = 0.4f; fog.directionalInscattering[ 2 ] = 0.1f;
                    fog.directionalExponent = 6.0f;
                    fog.directionalStart = 2.5f;
                }
                if ( 3 == variant )
                    fog.maxOpacity = 0.25f;
                if ( 4 == variant )
                    fog.cutoffDistance = 6.2f;
                if ( 5 == variant )
                    fog.heightFalloff = 0.0f;
                if ( 6 == variant )
                    fog.mode = TDefinition::FOGMODE_EXP2;
                if ( 7 == variant )
                {
                    fog.mode = TDefinition::FOGMODE_LINEAR;
                    fog.start = 5.0f;
                    fog.end = 7.5f;
                }
                definition.fog = fog;
                test.look.Destroy();
                ASSERT_TRUE( test.Create( definition ) );
                test.look.Enable( TLook::FEATURE_TONEMAP, false );
                // the second place of the camera and the wall is turned about two axes, so the view matrix has all its parts
                for ( UInt32 place=0; place<2; ++place )
                {
                    const Ogre::Quaternion turn = 0 == place ? Ogre::Quaternion::IDENTITY : Ogre::Quaternion( Ogre::Radian( 0.7f ), TVector::UNIT_Y ) * Ogre::Quaternion( Ogre::Radian( -0.4f ), TVector::UNIT_X );
                    Ogre::Camera* camera = test.scene.GetCamera();
                    camera->setPosition( turn * TVector( 0.0f, 0.0f, 6.0f ) );
                    camera->setOrientation( turn );
                    item->getParentSceneNode()->setOrientation( turn );
                    test.Draw();
                    for ( UInt32 point=0; point<5; ++point )
                    {
                        const Ogre::Real x = 0 == point ? 0.0f : ( point & 1 ? -1.8f : 1.8f ), y = 0 == point ? 0.0f : ( point & 2 ? -1.8f : 1.8f );
                        // the middle of the pixel
                        const Ogre::Real width = 12.0f * 0.414213562f / 128.0f;
                        const TVector onWall( ( Ogre::Math::Floor( x / width ) + 0.5f ) * width, ( Ogre::Math::Ceil( y / width ) - 0.5f ) * width, 0.0f );
                        Float32 expected[ 3 ];
                        FogByIntegration( fog, toSun, camera->getDerivedPosition(), turn * onWall, wall, expected );
                        if ( !test.Is( x, y, expected, 2 ) )
                        {
                            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Look tests: fog variant " << variant << ", place " << place );
                            ERRORHERE;
                        }
                    }
                }
                Ogre::Camera* camera = test.scene.GetCamera();
                camera->setPosition( 0.0f, 0.0f, 6.0f );
                camera->setOrientation( Ogre::Quaternion::IDENTITY );
                item->getParentSceneNode()->setOrientation( Ogre::Quaternion::IDENTITY );
            }
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Look: the fog is on materials with a graph and on transparent ones, not on the last queues, not in other workspaces and not when it is off" )
        try
        {
            CLookTestScene test;
            TDefinition definition;
            definition.fog.mode = TDefinition::FOGMODE_LINEAR;
            definition.fog.start = 0.0f;
            definition.fog.maxOpacity = 0.5f;
            definition.fog.end = 1.0f;
            definition.fog.colour[ 0 ] = 0.0f; definition.fog.colour[ 1 ] = 0.4f; definition.fog.colour[ 2 ] = 0.0f;
            const TVector red( 0.5f, 0.0f, 0.0f );
            test.AddLamp( red, -1.0f, 1.0f, 0.8f );
            Ogre::Item* last = test.AddLamp( red, 1.0f, 1.0f, 0.8f );
            last->setRenderQueueGroup( 215 );
            Ogre::Item* fades = test.AddLamp( red, -1.0f, -1.0f, 0.8f );
            static_cast< Ogre::HlmsPbsDatablock* >( fades->getSubItem( 0 )->getDatablock() )->setTransparency( 0.5f, Ogre::HlmsPbsDatablock::Fade );
            Ogre::Item* covers = test.AddLamp( red, 1.0f, -1.0f, 0.8f );
            static_cast< Ogre::HlmsPbsDatablock* >( covers->getSubItem( 0 )->getDatablock() )->setTransparency( 0.5f, Ogre::HlmsPbsDatablock::Transparent );

            Ogre::HlmsPbs* hlms = static_cast< Ogre::HlmsPbs* >( Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS ) );
            GRAPHTEST::CGraphTestMaterials materials( *static_cast< CMaterialTestPbs* >( hlms ) );
            GRAPHTEST::TGraph graph;
            graph.shadingModel = "unlit";
            graph.outputs[ "emissive" ] = GRAPHTEST::Constant( graph, 0.5f, 0.0f, 0.0f );
            ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
            Ogre::Item* withGraph = test.scene.AddItem( materials.GetName(), TVector( 0.0f, 0.0f, 0.0f ), 0.8f );

            test.look.SetUnexposedQueue( 210 );
            ASSERT_TRUE( test.Create( definition ) );
            test.look.Enable( TLook::FEATURE_TONEMAP, false );
            test.Draw();
            const Float32 fogged[ 3 ] = { 0.25f, 0.2f, 0.0f }, clear[ 3 ] = { 0.5f, 0.0f, 0.0f }, half[ 3 ] = { 0.125f, 0.1f, 0.0f };
            const Float32 covered[ 3 ] = { 0.25f, 0.1f, 0.0f };
            ASSERT_TRUE( test.Is( -1.0f, 1.0f, fogged, 1 ) );
            ASSERT_TRUE( test.Is( 0.0f, 0.0f, fogged, 1 ) );
            ASSERT_TRUE( abs( test.Byte( 1.0f, 1.0f, 0 ) - 128 ) <= 1 && 0 == test.Byte( 1.0f, 1.0f, 1 ) );
            ASSERT_TRUE( test.Is( -1.0f, -1.0f, half, 1 ) );
            // the emission of a transparent material is not covered by its opacity
            ASSERT_TRUE( test.Is( 1.0f, -1.0f, covered, 1 ) );

            // the workspace of the scene itself draws the same materials without the look
            test.scene.Draw();
            ASSERT_TRUE( 0 == test.scene.Byte( -1.0f, 1.0f, 1 ) && 0 == test.scene.Byte( 0.0f, 0.0f, 1 ) && test.scene.Byte( 0.0f, 0.0f, 0 ) > 100 );

            test.look.Enable( TLook::FEATURE_FOG, false );
            test.Draw();
            ASSERT_TRUE( test.Is( -1.0f, 1.0f, clear, 1 ) && test.Is( 0.0f, 0.0f, clear, 1 ) );
            test.look.Destroy();
            Ogre::SceneNode* node = withGraph->getParentSceneNode();
            node->detachObject( withGraph );
            test.scene.GetSceneManager()->destroyItem( withGraph );
            // the last test on the renderer, the materials do not draw after it
            ASSERT_TRUE( static_cast< CMaterialTestPbs* >( hlms )->IsInOtherLanguages( "gucefFogLayerDepth" ) );
        }
        END_OF_RENDERER_TESTCASE
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextSceneLookTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.SceneLook" );
    RunOnMaterialTestRenderers( "Look tests", TestLookOnRenderer );
}

/*-------------------------------------------------------------------------*/
