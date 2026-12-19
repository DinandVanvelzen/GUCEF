/*
 *  pluginglueOGRE_TestApp: Tests of the height fog and the aerial perspective of the scene look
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

#include "OgreMaterialManager.h"
#include "OgrePass.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderSubRenderState.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreException.h"
#include "OgreSceneNode.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHeightFogSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H ? */

#include "TestRenderScene.h"
#include "TestHeightFog.h"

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
typedef PLUGINGLUE::OGRE::CSceneLookDefinition TDefinition;
typedef PLUGINGLUE::OGRE::CLookSettings TSettings;

/** The material of the surfaces: unlit black, so a pixel holds the fog alone */
const char* const BlackMaterial = "pluginglueOGRE_TestApp/HeightFog/Black";

/** ln 2 */
const Float64 Ln2 = 0.69314718055994531;

/*-------------------------------------------------------------------------*/

/** A relative scene (exposure 1) without tonemapping, with 'fog' */
TDefinition
FogLook( const TDefinition::SFog& fog )
{GUCEF_TRACE;

    TDefinition definition;
    definition.lightingUnits = "relative";
    definition.look.overrides = TSettings::OVERRIDE_TONEMAP;
    definition.look.tonemapper = TSettings::TONEMAPPER_NONE;
    definition.fog = fog;
    return definition;
}

/*-------------------------------------------------------------------------*/

/**
 *  The fog of a ray by numeric integration (independent of the closed form of the shader): the optical depth of the
 *  height fog layers is the sum of density e^( -falloff ( h - height ) ) over 4000 steps of the ray beyond the start
 *  distance; exp2 and linear by their definitions; the maximum opacity caps it. Returns the opacity 1 - T.
 */
Float64
ReferenceFog( const TDefinition::SFog& fog, const Ogre::Vector3& camera, const Ogre::Vector3& direction, Float64 rayLength )
{GUCEF_TRACE;

    if ( 0.0f < fog.cutoffDistance && rayLength > fog.cutoffDistance )
        return 0.0;
    Float64 transmittance = 1.0;
    if ( TDefinition::FOGMODE_EXP == fog.mode )
    {
        const Float64 start = std::min( (Float64) fog.start, rayLength );
        const UInt32 steps = 4000;
        const Float64 step = ( rayLength - start ) / steps;
        Float64 depth = 0.0;
        for ( UInt32 i=0; i<steps; ++i )
        {
            const Float64 h = camera.y + direction.y * ( start + ( i + 0.5 ) * step );
            depth += fog.density * ::exp( -fog.heightFalloff * ( h - fog.height ) ) * step;
            if ( 0.0f < fog.secondDensity )
                depth += fog.secondDensity * ::exp( -fog.secondHeightFalloff * ( h - fog.height - fog.secondHeightOffset ) ) * step;
        }
        transmittance = ::exp( -depth );
    }
    else if ( TDefinition::FOGMODE_EXP2 == fog.mode )
    {
        const Float64 d = fog.density * rayLength;
        transmittance = ::exp( -d * d );
    }
    else if ( TDefinition::FOGMODE_LINEAR == fog.mode )
    {
        const Float64 t = ( rayLength - fog.start ) / std::max( (Float64) fog.end - fog.start, 1.0e-4 );
        transmittance = 1.0 - std::min( std::max( t, 0.0 ), 1.0 );
    }
    transmittance = std::max( transmittance, 1.0 - std::min( std::max( (Float64) fog.maxOpacity, 0.0 ), 1.0 ) );
    return 1.0 - transmittance;
}

/*-------------------------------------------------------------------------*/

/**
 *  Draws a black square of 'size' metres at 'centre' facing the camera with 'fog' and compares the green channel of
 *  every pixel of the middle 32 x 32 with the reference fog of its ray (the fog colour is white). The comparison takes
 *  the better of the row and its mirror, so it holds whatever the row order of the read back. 'maxError' is the largest
 *  difference, 'centreValue' the mean of the four centre pixels.
 */
bool
DrawFog( const char* name, const TDefinition::SFog& fog, const Ogre::Vector3& cameraPosition, bool lookDown,
         Float64& maxError, Float64& centreValue, Float64& centreExpected, const Float32* sunDirection = GUCEF_NULL,
         const Float32* directional = GUCEF_NULL )
{GUCEF_TRACE;

    CLookTestScene scene( ( CORE::CString( "pluginglueOGRE_TestApp/HeightFog/" ) + name ).C_String() );
    scene.camera->setFarClipDistance( 1000.0f );
    scene.cameraNode->setPosition( cameraPosition );
    const Float32 black[ 3 ] = { 0.0f, 0.0f, 0.0f };
    Ogre::Vector3 planePoint, planeNormal;
    if ( lookDown )
    {
        scene.cameraNode->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), Ogre::Vector3::UNIT_X ) );
        planePoint = Ogre::Vector3( cameraPosition.x, 0.0f, cameraPosition.z );
        planeNormal = Ogre::Vector3::UNIT_Y;
        scene.AddOrientedSquare( BlackMaterial, RenderTestGroup, 2000.0f, planePoint, Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, black );
    }
    else
    {
        planePoint = Ogre::Vector3( cameraPosition.x, cameraPosition.y, cameraPosition.z - 100.0f );
        planeNormal = Ogre::Vector3::UNIT_Z;
        scene.AddOrientedSquare( BlackMaterial, RenderTestGroup, 2000.0f, planePoint, Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, black );
    }

    TDefinition definition = FogLook( fog );
    if ( GUCEF_NULL != directional )
    {
        for ( UInt32 i=0; i<3; ++i )
            definition.fog.directionalInscattering[ i ] = directional[ i ];
    }
    TLook look;
    CORE::CString problem;
    if ( !look.Create( scene.sceneManager, scene.viewport, definition, RenderTestGroup, problem ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "HeightFog tests: " << problem );
        return false;
    }
    if ( GUCEF_NULL != sunDirection )
        look.SetSunDirection( sunDirection );
    scene.Draw( &look );
    scene.Draw( &look );

    const Ogre::Vector3 camera = scene.camera->getDerivedPosition();
    maxError = 0.0;
    centreValue = 0.0;
    centreExpected = 0.0;
    for ( UInt32 y=16; y<48; ++y )
    {
        for ( UInt32 x=16; x<48; ++x )
        {
            Float64 best = 1.0e9;
            for ( UInt32 mirror=0; mirror<2; ++mirror )
            {
                const UInt32 rayRow = 0 == mirror ? y : RenderTargetSize - 1 - y;
                const Ogre::Vector3 direction = scene.PixelRay( x, rayRow );
                const Float64 along = direction.dotProduct( planeNormal );
                const Float64 rayLength = ( planePoint - camera ).dotProduct( planeNormal ) / along;
                Float64 expected = ReferenceFog( fog, camera, direction, rayLength );
                if ( GUCEF_NULL != directional && GUCEF_NULL != sunDirection )
                {
                    // the inscattering towards the sun with its own start distance, through the depth per metre of the fog
                    const Float64 opacity = expected;
                    const Float64 depthPerMetre = opacity < 1.0 ? -::log( 1.0 - opacity ) / std::max( rayLength - fog.start, 1.0e-6 ) : 0.0;
                    const Float64 cosine = direction.x * sunDirection[ 0 ] + direction.y * sunDirection[ 1 ] + direction.z * sunDirection[ 2 ];
                    const Float64 lobe = ::pow( std::max( cosine, 0.0 ), (Float64) fog.directionalExponent );
                    const Float64 directionalOpacity = 1.0 - ::exp( -depthPerMetre * std::max( rayLength - fog.directionalStart, 0.0 ) );
                    expected = expected * fog.colour[ 1 ] + directional[ 1 ] * lobe * directionalOpacity;
                }
                else
                {
                    expected *= fog.colour[ 1 ];
                }
                best = std::min( best, ::fabs( scene.Hdr( x, y, 1 ) - expected ) );
                if ( 0 == mirror && ( 31 == x || 32 == x ) && ( 31 == y || 32 == y ) )
                    centreExpected += 0.25 * expected;
            }
            maxError = std::max( maxError, best );
            if ( ( 31 == x || 32 == x ) && ( 31 == y || 32 == y ) )
                centreValue += 0.25 * scene.Hdr( x, y, 1 );
        }
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HeightFog tests: " << name << ": centre " << centreValue << " (reference " << centreExpected
        << "), largest difference over the middle 32 x 32 pixels " << maxError );
    look.Destroy();
    return true;
}

/*-------------------------------------------------------------------------*/

TDefinition::SFog
WhiteFog( TDefinition::EFogMode mode, Float32 density )
{GUCEF_TRACE;

    TDefinition::SFog fog;
    fog.mode = mode;
    fog.density = density;
    fog.colour[ 0 ] = fog.colour[ 1 ] = fog.colour[ 2 ] = 1.0f;
    fog.maxOpacity = 1.0f;
    fog.height = 0.0f;
    fog.heightFalloff = 0.0f;
    return fog;
}

/*-------------------------------------------------------------------------*/

/** The tolerance of a pixel: the 16 bit float scene texture and the interpolated world position */
const Float64 PixelTolerance = 2.0e-3;

/*-------------------------------------------------------------------------*/

void
TestExponentialHeightFog( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HeightFog: exponential height fog of Unreal density 0.02 at the fog height, 50 m above it and looking down 100 m: the closed form per pixel" )
        try
        {
            // the Unreal FogDensity 0.02 is 0.02 x ln2 / 10 per metre; 100 m at the fog height: 1 - e^( -0.1386 ) = 0.1294
            TDefinition::SFog fog = WhiteFog( TDefinition::FOGMODE_EXP, (Float32) ( 0.02 * Ln2 / 10.0 ) );
            fog.heightFalloff = (Float32) ( Ln2 / 50.0 );
            Float64 maxError = 0.0, centre = 0.0, expected = 0.0;
            ASSERT_TRUE( DrawFog( "AtHeight", fog, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), false, maxError, centre, expected ) );
            ASSERT_TRUE( ::fabs( expected - 0.1294 ) < 0.0005 );
            ASSERT_TRUE( maxError < PixelTolerance );

            // 50 m above the fog height the density is halved: 1 - e^( -0.0693 ) = 0.067
            fog.height = -50.0f;
            ASSERT_TRUE( DrawFog( "Above", fog, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), false, maxError, centre, expected ) );
            ASSERT_TRUE( ::fabs( expected - 0.0670 ) < 0.0005 );
            ASSERT_TRUE( maxError < PixelTolerance );

            // straight down from 100 m through a layer at the ground: the rays fall by 100 m and more
            fog.height = 0.0f;
            fog.density = 0.01f;
            fog.heightFalloff = 0.02f;
            ASSERT_TRUE( DrawFog( "Down", fog, Ogre::Vector3( 0.0f, 100.0f, 0.0f ), true, maxError, centre, expected ) );
            ASSERT_TRUE( maxError < PixelTolerance );

            // a second layer and a start distance
            fog.secondDensity = 0.005f;
            fog.secondHeightFalloff = 0.05f;
            fog.secondHeightOffset = 20.0f;
            fog.start = 30.0f;
            ASSERT_TRUE( DrawFog( "SecondLayer", fog, Ogre::Vector3( 0.0f, 100.0f, 0.0f ), true, maxError, centre, expected ) );
            ASSERT_TRUE( maxError < PixelTolerance );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "HeightFog tests: " << e.getFullDescription() );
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
TestFogLimitsAndModes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HeightFog: the maximum opacity caps the fog, exp2 and linear fog by their definitions, the cutoff distance leaves far surfaces unfogged" )
        try
        {
            Float64 maxError = 0.0, centre = 0.0, expected = 0.0;
            TDefinition::SFog fog = WhiteFog( TDefinition::FOGMODE_EXP, 0.05f );
            fog.maxOpacity = 0.5f;
            ASSERT_TRUE( DrawFog( "MaxOpacity", fog, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), false, maxError, centre, expected ) );
            ASSERT_TRUE( ::fabs( centre - 0.5 ) < PixelTolerance );
            ASSERT_TRUE( maxError < PixelTolerance );

            // exp2: 1 - e^( -( 0.01 x 100 )^2 ) = 0.632
            fog = WhiteFog( TDefinition::FOGMODE_EXP2, 0.01f );
            ASSERT_TRUE( DrawFog( "Exp2", fog, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), false, maxError, centre, expected ) );
            ASSERT_TRUE( ::fabs( expected - 0.632 ) < 0.001 );
            ASSERT_TRUE( maxError < PixelTolerance );

            // linear from 20 to 220 m: 0.4 at 100 m
            fog = WhiteFog( TDefinition::FOGMODE_LINEAR, 0.0f );
            fog.start = 20.0f;
            fog.end = 220.0f;
            ASSERT_TRUE( DrawFog( "Linear", fog, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), false, maxError, centre, expected ) );
            ASSERT_TRUE( ::fabs( expected - 0.4 ) < 0.001 );
            ASSERT_TRUE( maxError < PixelTolerance );

            // the cutoff at 50 m leaves the wall at 100 m without fog
            fog = WhiteFog( TDefinition::FOGMODE_EXP, 0.05f );
            fog.cutoffDistance = 50.0f;
            ASSERT_TRUE( DrawFog( "Cutoff", fog, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), false, maxError, centre, expected ) );
            ASSERT_TRUE( ::fabs( centre ) < PixelTolerance );
            ASSERT_TRUE( maxError < PixelTolerance );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "HeightFog tests: " << e.getFullDescription() );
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
TestDirectionalInscattering( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HeightFog: the inscattering towards the sun follows the lobe pow( cos, exponent ) and its own start distance" )
        try
        {
            TDefinition::SFog fog = WhiteFog( TDefinition::FOGMODE_EXP, 0.004f );
            fog.colour[ 0 ] = fog.colour[ 1 ] = fog.colour[ 2 ] = 0.25f;
            fog.directionalExponent = 8.0f;
            fog.directionalStart = 40.0f;
            const Float32 directional[ 3 ] = { 2.0f, 2.0f, 2.0f };
            // the sun ahead of the camera and a little up
            const Float32 sun[ 3 ] = { 0.0f, 0.2425356f, -0.9701425f };
            Float64 maxError = 0.0, centre = 0.0, expected = 0.0;
            ASSERT_TRUE( DrawFog( "Directional", fog, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), false, maxError, centre, expected, sun, directional ) );
            ASSERT_TRUE( maxError < PixelTolerance );
            // the lobe adds to the fog colour: more than the plain fog at the centre
            ASSERT_TRUE( centre > 0.25 * ( 1.0 - ::exp( -0.4 ) ) + 0.1 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "HeightFog tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/

/**
 *  Draws a square of 2000 m 100 m in front of the camera with 'material' under 'fog' ( none: the mode FOGMODE_NONE ) and returns the mean of the
 *  four centre pixels per channel and the mean transmittance of their rays
 */
bool
DrawFoggedMaterial( const char* name, const char* material, const TDefinition::SFog& fog, Float64 centre[ 3 ], Float64& transmittance )
{GUCEF_TRACE;

    CLookTestScene scene( ( CORE::CString( "pluginglueOGRE_TestApp/HeightFog/" ) + name ).C_String() );
    scene.camera->setFarClipDistance( 1000.0f );
    const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
    scene.AddOrientedSquare( material, RenderTestGroup, 2000.0f, Ogre::Vector3( 0.0f, 0.0f, 5.0f - 100.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );
    TLook look;
    CORE::CString problem;
    if ( !look.Create( scene.sceneManager, scene.viewport, FogLook( fog ), RenderTestGroup, problem ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "HeightFog tests: " << problem );
        return false;
    }
    scene.Draw( &look );
    scene.Draw( &look );
    const Ogre::Vector3 camera = scene.camera->getDerivedPosition();
    for ( UInt32 c=0; c<3; ++c )
        centre[ c ] = 0.0;
    transmittance = 0.0;
    for ( UInt32 y=31; y<33; ++y )
    {
        for ( UInt32 x=31; x<33; ++x )
        {
            const Ogre::Vector3 direction = scene.PixelRay( x, y );
            const Float64 rayLength = ( 100.0 / -direction.z );
            transmittance += 0.25 * ( 1.0 - ReferenceFog( fog, camera, direction, rayLength ) );
            for ( UInt32 c=0; c<3; ++c )
                centre[ c ] += 0.25 * scene.Hdr( x, y, c );
        }
    }
    look.Destroy();
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestFogKeepsTexturingAndGraph( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HeightFog: the fog state has the order of the fixed function fog, so a fog look keeps the texturing of an Ogre material and the material graph of a GUCEF material: both draw their colour times the transmittance plus the fog" )
        try
        {
            // the shader generator lets a state replace the linked state of the same order of FFP_TRANSFORM, FFP_COLOUR, FFP_LIGHTING, FFP_TEXTURING and FFP_FOG
            Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            Ogre::RTShader::SubRenderState* state = generator.createSubRenderState( PLUGINGLUE::OGRE::CHeightFogSubRenderState::GetTypeName() );
            ASSERT_TRUE( GUCEF_NULL != state );
            const int order = state->getExecutionOrder();
            generator.destroySubRenderState( state );
            ASSERT_TRUE( Ogre::RTShader::FFP_FOG == order );

            TDefinition::SFog fog = WhiteFog( TDefinition::FOGMODE_EXP, 0.004f );
            TDefinition::SFog none;
            none.mode = TDefinition::FOGMODE_NONE;

            // a graph material: the unlit emissive colour
            const Float32 emissive[ 3 ] = { 0.2f, 0.6f, 0.4f };
            ASSERT_TRUE( MakeGraphUnlitMaterial( "pluginglueOGRE_TestApp/HeightFog/GraphEmissive", RenderTestGroup, emissive ) );
            Float64 fogged[ 3 ], clear[ 3 ], transmittance = 0.0, ignored = 0.0;
            ASSERT_TRUE( DrawFoggedMaterial( "GraphFog", "pluginglueOGRE_TestApp/HeightFog/GraphEmissive", fog, fogged, transmittance ) );
            ASSERT_TRUE( DrawFoggedMaterial( "GraphClear", "pluginglueOGRE_TestApp/HeightFog/GraphEmissive", none, clear, ignored ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HeightFog tests: graph material: clear " << clear[ 0 ] << " " << clear[ 1 ] << " " << clear[ 2 ] << ", fogged " << fogged[ 0 ] << " "
                << fogged[ 1 ] << " " << fogged[ 2 ] << ", transmittance " << transmittance );
            ASSERT_TRUE( transmittance > 0.5 && transmittance < 0.8 );
            for ( UInt32 c=0; c<3; ++c )
            {
                ASSERT_TRUE( ::fabs( clear[ c ] - emissive[ c ] ) < PixelTolerance );
                ASSERT_TRUE( ::fabs( fogged[ c ] - ( emissive[ c ] * transmittance + ( 1.0 - transmittance ) ) ) < PixelTolerance );
            }

            // an Ogre material with a texture unit: the unlit texture colour
            const UInt8 texels[ 4 * 4 * 4 ] = {
                51, 153, 102, 255, 51, 153, 102, 255, 51, 153, 102, 255, 51, 153, 102, 255,
                51, 153, 102, 255, 51, 153, 102, 255, 51, 153, 102, 255, 51, 153, 102, 255,
                51, 153, 102, 255, 51, 153, 102, 255, 51, 153, 102, 255, 51, 153, 102, 255,
                51, 153, 102, 255, 51, 153, 102, 255, 51, 153, 102, 255, 51, 153, 102, 255 };
            Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( "pluginglueOGRE_TestApp/HeightFog/Texels", RenderTestGroup, Ogre::TEX_TYPE_2D, 4, 4, 0, Ogre::PF_BYTE_RGBA );
            texture->getBuffer()->blitFromMemory( Ogre::PixelBox( 4, 4, 1, Ogre::PF_BYTE_RGBA, const_cast< UInt8* >( texels ) ) );
            Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( "pluginglueOGRE_TestApp/HeightFog/Textured", RenderTestGroup );
            Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
            pass->setLightingEnabled( false );
            pass->setCullingMode( Ogre::CULL_NONE );
            pass->createTextureUnitState( "pluginglueOGRE_TestApp/HeightFog/Texels" );
            Float64 texturedFog[ 3 ], texturedClear[ 3 ];
            ASSERT_TRUE( DrawFoggedMaterial( "TexturedFog", "pluginglueOGRE_TestApp/HeightFog/Textured", fog, texturedFog, transmittance ) );
            ASSERT_TRUE( DrawFoggedMaterial( "TexturedClear", "pluginglueOGRE_TestApp/HeightFog/Textured", none, texturedClear, ignored ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HeightFog tests: textured material: clear " << texturedClear[ 0 ] << " " << texturedClear[ 1 ] << " " << texturedClear[ 2 ] << ", fogged "
                << texturedFog[ 0 ] << " " << texturedFog[ 1 ] << " " << texturedFog[ 2 ] << ", transmittance " << transmittance );
            // the texture colour is not the white of a pass without texturing
            ASSERT_TRUE( texturedClear[ 0 ] < 0.5 && texturedClear[ 1 ] > texturedClear[ 0 ] + 0.05 );
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( ::fabs( texturedFog[ c ] - ( texturedClear[ c ] * transmittance + ( 1.0 - transmittance ) ) ) < PixelTolerance );
            Ogre::MaterialManager::getSingleton().remove( material );
            Ogre::TextureManager::getSingleton().remove( texture );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "HeightFog tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHeightFogRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.HeightFogRender" );

    MakeVertexColourMaterial( BlackMaterial, RenderTestGroup );
    TestExponentialHeightFog();
    TestFogLimitsAndModes();
    TestDirectionalInscattering();
    TestFogKeepsTexturingAndGraph();
    Ogre::MaterialManager::getSingleton().remove( BlackMaterial, RenderTestGroup );
}

/*-------------------------------------------------------------------------*/
