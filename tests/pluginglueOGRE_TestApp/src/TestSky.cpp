/*
 *  pluginglueOGRE_TestApp: Tests of the sky: the atmosphere tables, the sky renderable and the sky light capture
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

#include "OgreException.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreImage.h"
#include "OgreMaterialManager.h"
#include "OgrePass.h"
#include "OgreSceneNode.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#include "pluginglueOGRE_CAtmosphereLuts.h"
#define GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#include "pluginglueOGRE_CSkyRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H
#include "pluginglueOGRE_CSkyLightCapture.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H ? */

#ifndef GUCEF_MATERIAL_CATMOSPHEREMODEL_H
#include "gucefMATERIAL_CAtmosphereModel.h"
#define GUCEF_MATERIAL_CATMOSPHEREMODEL_H
#endif /* GUCEF_MATERIAL_CATMOSPHEREMODEL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWMAP_H
#include "pluginglueOGRE_CCloudShadowMap.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWMAP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWMAP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyAmbientSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyReflectionSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_IMAGE_CBC6HBLOCKENCODER_H
#include "gucefIMAGE_CBc6hBlockEncoder.h"
#define GUCEF_IMAGE_CBC6HBLOCKENCODER_H
#endif /* GUCEF_IMAGE_CBC6HBLOCKENCODER_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#include "TestSupport.h"
#include "TestRenderScene.h"
#include "TestSky.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSkyTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.Sky" );

    GUCEF_TESTFW_TESTCASE( "Sky: the classes before Create, the kinds that need the atmosphere tables, the world directions of the texels of the sky light cube and the capture by sun angle" )
        try
        {
            PLUGINGLUE::OGRE::CAtmosphereLuts luts;
            ASSERT_FALSE( luts.IsCreated() );

            PLUGINGLUE::OGRE::CSkyRenderable sky( "unusedSky" );
            ASSERT_FALSE( sky.IsCreated() );
            ASSERT_FALSE( sky.IsDrawn() );
            ASSERT_TRUE( GUCEF_NULL == sky.GetPass() );
            ASSERT_TRUE( sky.getMovableType() == "GucefSky" );

            MATERIAL::CSceneLookDefinition::SSky definition;
            definition.kind = "atmosphere";
            ASSERT_TRUE( PLUGINGLUE::OGRE::CSkyRenderable::NeedsAtmosphere( definition ) );
            definition.kind = "sphere";
            ASSERT_FALSE( PLUGINGLUE::OGRE::CSkyRenderable::NeedsAtmosphere( definition ) );
            definition.coloursFromSun = true;
            ASSERT_TRUE( PLUGINGLUE::OGRE::CSkyRenderable::NeedsAtmosphere( definition ) );
            definition.kind = "gradient";
            ASSERT_FALSE( PLUGINGLUE::OGRE::CSkyRenderable::NeedsAtmosphere( definition ) );

            // the OpenGL face table with the z axis mirrored into the world (the texel space of the image based lighting state)
            typedef PLUGINGLUE::OGRE::CSkyLightCapture TCapture;
            Float32 d[ 3 ];
            TCapture::GetTexelDirection( 0, 63, 63, 128, d );           // +X face, near its centre
            ASSERT_TRUE( d[ 0 ] > 0.999f );
            TCapture::GetTexelDirection( 4, 63, 63, 128, d );           // +Z face holds the world -Z
            ASSERT_TRUE( d[ 2 ] < -0.999f );
            TCapture::GetTexelDirection( 2, 0, 0, 2, d );               // +Y face, first row: texel direction ( -1, 1, -1 ) scaled
            ASSERT_TRUE( d[ 1 ] > 0.5f && d[ 0 ] < -0.1f && d[ 2 ] > 0.1f );
            TCapture::GetTexelDirection( 4, 0, 1, 2, d );               // +Z face, first column, last row: ( -, -, + ) in texel space
            ASSERT_TRUE( d[ 0 ] < -0.1f && d[ 1 ] < -0.1f && d[ 2 ] < -0.1f );

            TCapture capture;
            ASSERT_FALSE( capture.IsCreated() );
            ASSERT_FALSE( capture.HasCapture() );
            const Float32 sun[ 3 ] = { 0.0f, 1.0f, 0.0f };
            ASSERT_TRUE( capture.NeedsCapture( sun, 0 ) );
            Float32 coefficients[ 9 ][ 3 ];
            ASSERT_FALSE( capture.GetAmbientSh( coefficients ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sky light: the irradiance polynomial of the sky ambient state against CSphericalHarmonicsL2::EvaluateIrradiance, the recapture thresholds and the sky light values of the look definition" )
        try
        {
            typedef PLUGINGLUE::OGRE::CSkyAmbientSubRenderState TAmbient;
            ASSERT_TRUE( TAmbient::GetTypeName() == "GucefSkyAmbient" );
            ASSERT_TRUE( PLUGINGLUE::OGRE::CSkyReflectionSubRenderState::GetTypeName() == "GucefSkyReflection" );

            // a sky with every coefficient in use
            MATH::CSphericalHarmonicsL2 harmonics;
            for ( UInt32 c=0; c<3; ++c )
                for ( UInt32 i=0; i<9; ++i )
                    harmonics.coefficients[ c * 9 + i ] = ( 0 == i ? 3.0f + c : 0.6f * (Float32) ::sin( 1.3 * i + 0.7 * c ) );
            Float32 constants[ 7 ][ 4 ];
            TAmbient::GetIrradiancePolynomial( harmonics, constants );
            Float64 largest = 0.0;
            const UInt32 count = 400;
            for ( UInt32 k=0; k<count; ++k )
            {
                // a Fibonacci spiral over the sphere
                const Float64 y = 1.0 - 2.0 * ( k + 0.5 ) / count;
                const Float64 radius = ::sqrt( 1.0 - y * y );
                const Float64 angle = k * 2.399963229728653;
                const Float32 x = (Float32) ( radius * ::cos( angle ) ), z = (Float32) ( radius * ::sin( angle ) );
                Float32 expected[ 3 ], polynomial[ 3 ];
                harmonics.EvaluateIrradiance( x, (Float32) y, z, expected );
                TAmbient::EvaluateIrradiancePolynomial( constants, x, (Float32) y, z, polynomial );
                for ( UInt32 c=0; c<3; ++c )
                    largest = std::max( largest, ::fabs( (Float64) polynomial[ c ] - std::max( (Float64) expected[ c ], 0.0 ) ) );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: largest difference of the irradiance polynomial and the harmonics " << largest );
            ASSERT_TRUE( largest < 1e-5 );

            PLUGINGLUE::OGRE::CSkyLightCapture capture;
            ASSERT_TRUE( ::fabs( capture.GetRecaptureAngle() - 0.017453293f ) < 1e-6f );
            ASSERT_TRUE( 0.0f == capture.GetRecaptureInterval() );
            capture.SetRecaptureThresholds( 0.05f, 2.0f );
            ASSERT_TRUE( 0.05f == capture.GetRecaptureAngle() && 2.0f == capture.GetRecaptureInterval() );
            capture.SetRecaptureThresholds( -1.0f, -1.0f );
            ASSERT_TRUE( 0.0f == capture.GetRecaptureAngle() && 0.0f == capture.GetRecaptureInterval() );
            ASSERT_TRUE( 0 == capture.GetCaptureCount() );

            MATERIAL::CSceneLookDefinition definition;
            ASSERT_TRUE( 1.0f == definition.sky.skyLightIntensity && definition.sky.skyLightCubemap.IsNULLOrEmpty() );
            definition.sky.skyLightCubemap = "skyLight.dds";
            definition.sky.skyLightCubemapAngle = 0.5f;
            definition.sky.skyLightIntensity = 2.5f;
            definition.sky.skyLightRecaptureAngle = 0.1f;
            definition.sky.skyLightRecaptureInterval = 3.0f;
            CORE::CString problem;
            ASSERT_TRUE( definition.Validate( problem ) );
            CORE::CDataNode tree( "guplook", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( definition.Serialize( tree, settings ) );
            MATERIAL::CSceneLookDefinition back;
            ASSERT_TRUE( back.Deserialize( tree, settings ) );
            ASSERT_TRUE( back.sky.skyLightCubemap == "skyLight.dds" && 0.5f == back.sky.skyLightCubemapAngle && 2.5f == back.sky.skyLightIntensity &&
                         0.1f == back.sky.skyLightRecaptureAngle && 3.0f == back.sky.skyLightRecaptureInterval );
            definition.sky.skyLightIntensity = -1.0f;
            ASSERT_FALSE( definition.Validate( problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CSceneLook TLook;
typedef MATERIAL::CSceneLookDefinition TDefinition;
typedef MATERIAL::CLookSettings TSettings;
typedef MATERIAL::CAtmosphereModel TModel;

const Float64 Pi = 3.14159265358979323846;

/*-------------------------------------------------------------------------*/

/** A relative scene (exposure 1) without tonemapping with 'sky' */
TDefinition
SkyLook( const TDefinition::SSky& sky )
{GUCEF_TRACE;

    TDefinition definition;
    definition.lightingUnits = "relative";
    definition.look.overrides = TSettings::OVERRIDE_TONEMAP;
    definition.look.tonemapper = TSettings::TONEMAPPER_NONE;
    definition.sky = sky;
    return definition;
}

/*-------------------------------------------------------------------------*/

/** A camera orientation that looks along 'direction' with +Y up */
void
LookAlong( CLookTestScene& scene, const Ogre::Vector3& direction )
{GUCEF_TRACE;

    scene.cameraNode->setFixedYawAxis( true, Ogre::Vector3::UNIT_Y );
    scene.cameraNode->setDirection( direction.normalisedCopy(), Ogre::Node::TS_WORLD );
}

/*-------------------------------------------------------------------------*/

/** The mean of the four centre pixels of the scene texture, per channel */
void
CentreHdr( const CLookTestScene& scene, Float64 rgb[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        rgb[ c ] = 0.25 * ( scene.Hdr( 31, 31, c ) + scene.Hdr( 32, 31, c ) + scene.Hdr( 31, 32, c ) + scene.Hdr( 32, 32, c ) );
}

/*-------------------------------------------------------------------------*/

/** A float cube texture of 4 x 4 texels per face, face f in colour colours[ f ] */
Ogre::TexturePtr
MakeColourCube( const char* name, const Float32 colours[ 6 ][ 3 ] )
{GUCEF_TRACE;

    Ogre::TexturePtr cube = Ogre::TextureManager::getSingleton().createManual( name, RenderTestGroup, Ogre::TEX_TYPE_CUBE_MAP, 4, 4, 0, Ogre::PF_FLOAT32_RGBA );
    for ( UInt32 face=0; face<6; ++face )
    {
        Float32 texels[ 4 * 4 * 4 ];
        for ( UInt32 t=0; t<16; ++t )
        {
            texels[ t * 4 + 0 ] = colours[ face ][ 0 ];
            texels[ t * 4 + 1 ] = colours[ face ][ 1 ];
            texels[ t * 4 + 2 ] = colours[ face ][ 2 ];
            texels[ t * 4 + 3 ] = 1.0f;
        }
        cube->getBuffer( face, 0 )->blitFromMemory( Ogre::PixelBox( 4, 4, 1, Ogre::PF_FLOAT32_RGBA, texels ) );
    }
    return cube;
}

/*-------------------------------------------------------------------------*/

/** The bytes of a DDS file with a cube of 8 x 8 texels in BC6H with its mipmaps, one colour for each face, in the order +X, -X, +Y, -Y, +Z, -Z */
bool
MakeCompressedCube( const Float32 colours[ 6 ][ 3 ], CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    IMAGE::CDdsFile dds;
    if ( !dds.Create( IMAGE::CDdsFile::FORMAT_BC6H, 8, 8, 1, 0, 1, true ) )
        return false;
    const IMAGE::CBc6hBlockEncoder encoder( 0.5f );
    for ( UInt32 face=0; face<6; ++face )
    {
        Float32 texels[ 64 ];
        for ( UInt32 i=0; i<64; ++i )
            texels[ i ] = 3 == i % 4 ? 1.0f : colours[ face ][ i % 4 ];
        for ( UInt32 level=0; level<dds.GetMipCount(); ++level )
            for ( UInt32 offset=0; offset<dds.GetLevelSize( level ); offset+=16 )
                encoder.EncodeBlock( texels, dds.GetLevelData( face, level ) + offset );
    }
    CORE::CDynamicBufferAccess access( &bytes, false );
    return dds.Save( access );
}

/*-------------------------------------------------------------------------*/

/** A float equirectangular texture of 256 x 128 texels: red u, green v, blue 0.25 at the texel centres */
Ogre::TexturePtr
MakeCoordinatePanorama( const char* name )
{GUCEF_TRACE;

    const UInt32 width = 256, height = 128;
    GUCEF::vector< Float32 > texels( width * height * 4 );
    for ( UInt32 y=0; y<height; ++y )
    {
        for ( UInt32 x=0; x<width; ++x )
        {
            Float32* t = &texels[ ( y * width + x ) * 4 ];
            t[ 0 ] = ( x + 0.5f ) / width;
            t[ 1 ] = ( y + 0.5f ) / height;
            t[ 2 ] = 0.25f;
            t[ 3 ] = 1.0f;
        }
    }
    Ogre::TexturePtr panorama = Ogre::TextureManager::getSingleton().createManual( name, RenderTestGroup, Ogre::TEX_TYPE_2D, width, height, 0, Ogre::PF_FLOAT32_RGBA );
    panorama->getBuffer()->blitFromMemory( Ogre::PixelBox( width, height, 1, Ogre::PF_FLOAT32_RGBA, &texels[ 0 ] ) );
    return panorama;
}

/*-------------------------------------------------------------------------*/

/** The texture coordinate of a world direction in the panorama of the sky shader: u = 0.5 + atan2( x, -z ) / 2 pi, v = acos( y ) / pi */
void
PanoramaUv( const Ogre::Vector3& direction, Float64& u, Float64& v )
{GUCEF_TRACE;

    const Ogre::Vector3 d = direction.normalisedCopy();
    u = 0.5 + ::atan2( (Float64) d.x, (Float64) -d.z ) / ( 2.0 * Pi );
    v = ::acos( std::min( std::max( (Float64) d.y, -1.0 ), 1.0 ) ) / Pi;
}

/*-------------------------------------------------------------------------*/

void
TestTransmittanceTable( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky: the transmittance table of the atmosphere tables against MATERIAL::CAtmosphereModel::Transmittance over the table" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/Sky/Transmittance" );
            TDefinition::SSky sky;
            sky.kind = "atmosphere";
            PLUGINGLUE::OGRE::CAtmosphereLuts luts;
            CORE::CString problem;
            ASSERT_TRUE( luts.Create( scene.sceneManager, RenderTestGroup, problem ) );
            ASSERT_TRUE( luts.SetAtmosphere( sky, problem ) );
            const Float32 sun[ 3 ] = { 0.0f, 0.70710678f, -0.70710678f };
            ASSERT_TRUE( luts.Update( sun, 0.0f, 0.0f, problem ) );

            const UInt32 width = PLUGINGLUE::OGRE::CAtmosphereLuts::TransmittanceWidth;
            const UInt32 height = PLUGINGLUE::OGRE::CAtmosphereLuts::TransmittanceHeight;
            GUCEF::vector< Float32 > texels( width * height * 4 );
            luts.GetTransmittanceLut()->getBuffer()->blitToMemory( Ogre::PixelBox( width, height, 1, Ogre::PF_FLOAT32_RGBA, &texels[ 0 ] ) );

            // the texel ( i, j ) of the table: the parameterisation of Bruneton (2017) in kilometres
            const Float64 bottom = sky.groundSphereRadius / 1000.0;
            const Float64 top = ( sky.groundSphereRadius + sky.atmosphereHeight ) / 1000.0;
            const Float64 H = ::sqrt( top * top - bottom * bottom );
            Float64 largest = 0.0;
            UInt32 compared = 0;
            for ( UInt32 j=0; j<height; j += 7 )
            {
                for ( UInt32 i=0; i<width - 1; i += 15 )
                {
                    const Float64 xMu = (Float64) i / ( width - 1 );
                    const Float64 xR = (Float64) j / ( height - 1 );
                    const Float64 rho = H * xR;
                    const Float64 r = ::sqrt( rho * rho + bottom * bottom );
                    const Float64 dMin = top - r;
                    const Float64 dMax = rho + H;
                    const Float64 d = dMin + xMu * ( dMax - dMin );
                    const Float64 mu = d > 0.0 ? std::min( std::max( ( H * H - rho * rho - d * d ) / ( 2.0 * r * d ), -1.0 ), 1.0 ) : 1.0;
                    Float32 expected[ 3 ];
                    ASSERT_TRUE( TModel::Transmittance( sky, (Float32) ( ( r - bottom ) * 1000.0 ), (Float32) ::asin( mu ), expected, problem ) );
                    const Float32* texel = &texels[ ( j * width + i ) * 4 ];
                    for ( UInt32 c=0; c<3; ++c )
                    {
                        const Float64 difference = ::fabs( texel[ c ] - expected[ c ] );
                        largest = std::max( largest, difference );
                        ASSERT_TRUE( difference < 0.004 + 0.01 * expected[ c ] );
                    }
                    ++compared;
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: transmittance table: " << compared << " texels, largest difference to MATERIAL::CAtmosphereModel " << largest );

            // the multiple scattering table: texel ( i, j ) is the cosine of the sun zenith angle i / 31 * 2 - 1 at the height j / 31 of the atmosphere
            const UInt32 size = PLUGINGLUE::OGRE::CAtmosphereLuts::MultiScatteringSize;
            GUCEF::vector< Float32 > multiple( size * size * 4 );
            luts.GetMultiScatteringLut()->getBuffer()->blitToMemory( Ogre::PixelBox( size, size, 1, Ogre::PF_FLOAT32_RGBA, &multiple[ 0 ] ) );
            Float64 largestMultiple = 0.0;
            for ( UInt32 j=0; j<size; j += 5 )
            {
                for ( UInt32 i=0; i<size; i += 5 )
                {
                    Float32 expected[ 3 ];
                    const Float32 height = std::max( (Float32) j / ( size - 1 ) * sky.atmosphereHeight, 1.0f );    // the shader keeps 1 metre above the ground
                    ASSERT_TRUE( TModel::MultipleScattering( sky, height, (Float32) i / ( size - 1 ) * 2.0f - 1.0f, expected, problem ) );
                    const Float32* texel = &multiple[ ( j * size + i ) * 4 ];
                    for ( UInt32 c=0; c<3; ++c )
                    {
                        const Float64 relative = ::fabs( texel[ c ] - expected[ c ] ) / std::max( (Float64) expected[ c ], 1.0e-4 );
                        largestMultiple = std::max( largestMultiple, relative );
                    }
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: multiple scattering table: largest relative difference to MATERIAL::CAtmosphereModel::MultipleScattering " << largestMultiple );
            ASSERT_TRUE( largestMultiple < 0.02 );
            luts.Destroy();
            ASSERT_FALSE( luts.IsCreated() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky tests: " << e.getFullDescription() );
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
 *  Draws the atmosphere sky with the sun in 'sun' seen along 'view' and compares the middle 32 x 32 pixels with
 *  MATERIAL::CAtmosphereModel::SkyLuminance (the better of the row and its mirror); 'largestRelative' is the largest relative
 *  difference of the green channel, 'centre' the centre pixels
 */
bool
DrawAtmosphere( const char* name, const Ogre::Vector3& view, const Float32 sun[ 3 ], Float64& largestRelative, Float64 centre[ 3 ], bool compare = true, Float32 discAngle = 0.0f )
{GUCEF_TRACE;

    CLookTestScene scene( ( CORE::CString( "pluginglueOGRE_TestApp/Sky/" ) + name ).C_String() );
    scene.cameraNode->setPosition( 0.0f, 0.0f, 0.0f );
    LookAlong( scene, view );
    TDefinition::SSky sky;
    sky.kind = "atmosphere";
    sky.starsBrightness = 0.0f;
    if ( discAngle > 0.0f )
        sky.sunDiscAngle = discAngle;
    TLook look;
    CORE::CString problem;
    if ( !look.Create( scene.sceneManager, scene.viewport, SkyLook( sky ), RenderTestGroup, problem ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky tests: " << problem );
        return false;
    }
    look.SetSunDirection( sun );
    scene.Draw( &look );
    scene.Draw( &look );
    CentreHdr( scene, centre );

    largestRelative = 0.0;
    if ( compare )
    {
        // the rows as read back run from the top of the view down (PixelRay); rays below the horizon meet the ground at
        // the camera (altitude 0), which the sky does not draw: they are left out
        for ( UInt32 y=17; y<48; y += 10 )
        {
            for ( UInt32 x=17; x<48; x += 10 )
            {
                const Ogre::Vector3 ray = scene.PixelRay( x, y );
                if ( ray.y < 0.02f )
                    continue;
                const Float32 direction[ 3 ] = { ray.x, ray.y, ray.z };
                Float32 expected[ 3 ];
                if ( !TModel::SkyLuminance( sky, 0.0f, direction, sun, 0.0f, 64, expected, GUCEF_NULL, problem ) )
                    return false;
                for ( UInt32 c=0; c<3; ++c )
                    largestRelative = std::max( largestRelative, ::fabs( scene.Hdr( x, y, c ) - expected[ c ] ) / std::max( (Float64) expected[ c ], 1.0e-6 ) );
            }
        }
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: atmosphere " << name << ": centre " << centre[ 0 ] << " " << centre[ 1 ] << " " << centre[ 2 ]
        << ", largest relative difference to MATERIAL::CAtmosphereModel::SkyLuminance " << largestRelative );
    look.Destroy();
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestAtmosphereSky( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky: the atmosphere sky against MATERIAL::CAtmosphereModel::SkyLuminance, blue at the zenith at noon, a bright horizon, the sun disc far above the sky and a dark sky with the sun 10 degrees below the horizon" )
        try
        {
            Float64 largest = 0.0;
            Float64 centre[ 3 ];
            // the sun 20 degrees up to the right, the view 35 degrees up: sky only, the sun outside the view
            const Float32 sideSun[ 3 ] = { 0.93969262f, 0.34202014f, 0.0f };
            ASSERT_TRUE( DrawAtmosphere( "Side", Ogre::Vector3( 0.0f, 0.70020754f, -1.0f ), sideSun, largest, centre ) );
            ASSERT_TRUE( largest < 0.02 );
            ASSERT_TRUE( DrawAtmosphere( "Low", Ogre::Vector3( 0.3f, 0.2f, -1.0f ), sideSun, largest, centre ) );
            ASSERT_TRUE( largest < 0.02 );

            // noon: the zenith is blue, more than twice as much blue as red
            const Float32 noon[ 3 ] = { 0.0f, 1.0f, 0.0f };
            Float64 zenith[ 3 ];
            ASSERT_TRUE( DrawAtmosphere( "Zenith", Ogre::Vector3( 0.0f, 1.0f, -0.001f ), noon, largest, zenith, false ) );
            ASSERT_TRUE( zenith[ 2 ] > 2.0 * zenith[ 0 ] );
            // the horizon is brighter than the zenith
            Float64 horizon[ 3 ];
            ASSERT_TRUE( DrawAtmosphere( "Horizon", Ogre::Vector3( 0.0f, 0.0874887f, -1.0f ), noon, largest, horizon, false ) );
            ASSERT_TRUE( horizon[ 1 ] > zenith[ 1 ] );

            // the sun disc, 3 degrees wide so that it covers the centre pixels (0.94 degrees each): far brighter than the sky around it
            Float64 disc[ 3 ];
            ASSERT_TRUE( DrawAtmosphere( "Disc", Ogre::Vector3( sideSun[ 0 ], sideSun[ 1 ], sideSun[ 2 ] ), sideSun, largest, disc, false, 0.0523599f ) );
            ASSERT_TRUE( disc[ 1 ] > 1000.0 * horizon[ 1 ] );

            // the sun 10 degrees below the horizon: the zenith under 1 % of noon
            const Float32 night[ 3 ] = { 0.98480775f, -0.17364818f, 0.0f };
            Float64 dusk[ 3 ];
            ASSERT_TRUE( DrawAtmosphere( "Dusk", Ogre::Vector3( 0.0f, 1.0f, -0.001f ), night, largest, dusk, false ) );
            ASSERT_TRUE( dusk[ 1 ] < 0.01 * zenith[ 1 ] );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky tests: " << e.getFullDescription() );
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
TestAerialPerspective( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky: the aerial perspective over a black wall 2 km away against MATERIAL::CAtmosphereModel::SkyLuminance with the ray ended at the wall" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/Sky/Aerial" );
            scene.camera->setFarClipDistance( 5000.0f );
            // 500 metres up, so that the rays below the horizon reach the wall before the ground
            const Float32 cameraAltitude = 500.0f;
            scene.cameraNode->setPosition( 0.0f, cameraAltitude, 0.0f );
            const Float32 black[ 3 ] = { 0.0f, 0.0f, 0.0f };
            const char* material = "pluginglueOGRE_TestApp/Sky/Black";
            MakeVertexColourMaterial( material, RenderTestGroup );
            scene.AddOrientedSquare( material, RenderTestGroup, 20000.0f, Ogre::Vector3( 0.0f, cameraAltitude, -2000.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, black );
            TDefinition::SSky sky;
            sky.kind = "atmosphere";
            sky.aerialPerspectiveStart = 0.0f;
            sky.aerialPerspectiveScale = 1.0f;
            TLook look;
            CORE::CString problem;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, SkyLook( sky ), RenderTestGroup, problem ) );
            const Float32 sun[ 3 ] = { 0.5f, 0.70710678f, -0.5f };
            look.SetSunDirection( sun );
            scene.Draw( &look );
            scene.Draw( &look );

            Float64 largest = 0.0;
            for ( UInt32 y=22; y<42; y += 9 )
            {
                for ( UInt32 x=22; x<42; x += 9 )
                {
                    const Ogre::Vector3 ray = scene.PixelRay( x, y );
                    const Float32 direction[ 3 ] = { ray.x, ray.y, ray.z };
                    const Float32 distance = 2000.0f / -ray.z;
                    Float32 expected[ 3 ];
                    ASSERT_TRUE( TModel::SkyLuminance( sky, cameraAltitude, direction, sun, distance, 64, expected, GUCEF_NULL, problem ) );
                    for ( UInt32 c=0; c<3; ++c )
                        largest = std::max( largest, ::fabs( scene.Hdr( x, y, c ) - expected[ c ] ) / std::max( (Float64) expected[ c ], 1.0e-6 ) );
                }
            }
            Float64 centre[ 3 ];
            CentreHdr( scene, centre );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: aerial perspective at 2 km: centre " << centre[ 0 ] << " " << centre[ 1 ] << " " << centre[ 2 ]
                << ", largest relative difference " << largest );
            ASSERT_TRUE( centre[ 1 ] > 0.0 );
            ASSERT_TRUE( largest < 0.02 );
            look.Destroy();
            Ogre::MaterialManager::getSingleton().remove( material, RenderTestGroup );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Draws 'sky' seen along 'view' and gives the centre pixels */
bool
DrawSky( const char* name, const TDefinition::SSky& sky, const Ogre::Vector3& view, Float64 centre[ 3 ], CLookTestScene** keep = GUCEF_NULL )
{GUCEF_TRACE;

    CLookTestScene scene( ( CORE::CString( "pluginglueOGRE_TestApp/Sky/" ) + name ).C_String() );
    scene.cameraNode->setPosition( 0.0f, 0.0f, 0.0f );
    LookAlong( scene, view );
    TLook look;
    CORE::CString problem;
    if ( !look.Create( scene.sceneManager, scene.viewport, SkyLook( sky ), RenderTestGroup, problem ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky tests: " << problem );
        return false;
    }
    scene.Draw( &look );
    scene.Draw( &look );
    CentreHdr( scene, centre );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: " << name << ": centre " << centre[ 0 ] << " " << centre[ 1 ] << " " << centre[ 2 ] );
    look.Destroy();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
Near( const Float64 rgb[ 3 ], Float64 r, Float64 g, Float64 b, Float64 tolerance )
{GUCEF_TRACE;

    return ::fabs( rgb[ 0 ] - r ) < tolerance && ::fabs( rgb[ 1 ] - g ) < tolerance && ::fabs( rgb[ 2 ] - b ) < tolerance;
}

/*-------------------------------------------------------------------------*/

void
TestTextureAndGradientSkies( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky: the gradient sky by its formula, the faces of a cube sky (+X, -X, +Y, -Y, +Z, -Z) and its rotation, the texture coordinates of an equirectangular sky, the ground of the Unity procedural sky" )
        try
        {
            Float64 centre[ 3 ];
            TDefinition::SSky gradient;
            gradient.kind = "gradient";
            gradient.intensity = 2.0f;
            gradient.sunDiscLuminanceScale = 0.0f;
            gradient.starsBrightness = 0.0f;
            // 45 degrees up: |y| x falloff = 2.12 is beyond 1, the zenith colour; 45 degrees down the ground colour
            ASSERT_TRUE( DrawSky( "GradientUp", gradient, Ogre::Vector3( 0.0f, 1.0f, -1.0f ), centre ) );
            ASSERT_TRUE( Near( centre, 0.2, 0.6, 1.8, 0.004 ) );
            ASSERT_TRUE( DrawSky( "GradientDown", gradient, Ogre::Vector3( 0.0f, -1.0f, -1.0f ), centre ) );
            ASSERT_TRUE( Near( centre, 0.4, 0.4, 0.4, 0.004 ) );
            // 5.7 degrees up: a tenth of the way times 3 from the horizon colour to the zenith colour
            ASSERT_TRUE( DrawSky( "GradientLow", gradient, Ogre::Vector3( 0.0f, 0.1f, -1.0f ), centre ) );
            const Float64 t = 3.0 * 0.1 / ::sqrt( 1.01 );
            ASSERT_TRUE( Near( centre, 2.0 * ( 0.5 + t * ( 0.1 - 0.5 ) ), 2.0 * ( 0.6 + t * ( 0.3 - 0.6 ) ), 2.0 * ( 0.7 + t * ( 0.9 - 0.7 ) ), 0.01 ) );

            const Float32 colours[ 6 ][ 3 ] = { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f },
                                                { 1.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 1.0f } };
            const char* cubeName = "pluginglueOGRE_TestApp/Sky/ColourCube";
            Ogre::TexturePtr cube = MakeColourCube( cubeName, colours );
            TDefinition::SSky cubeSky;
            cubeSky.kind = "cubemap";
            cubeSky.texture = cubeName;
            cubeSky.starsBrightness = 0.0f;
            const Ogre::Vector3 views[ 6 ] = { Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_X, Ogre::Vector3( 0.0f, 1.0f, -0.01f ),
                                               Ogre::Vector3( 0.0f, -1.0f, -0.01f ), Ogre::Vector3::UNIT_Z, Ogre::Vector3::NEGATIVE_UNIT_Z };
            for ( UInt32 face=0; face<6; ++face )
            {
                ASSERT_TRUE( DrawSky( ( "Cube" + CORE::ToString( face ) ).C_String(), cubeSky, views[ face ], centre ) );
                ASSERT_TRUE( Near( centre, colours[ face ][ 0 ], colours[ face ][ 1 ], colours[ face ][ 2 ], 0.002 ) );
            }
            // turned by 90 degrees about up: looking along -Z shows the -X face
            cubeSky.textureRotation = (Float32) ( 0.5 * Pi );
            ASSERT_TRUE( DrawSky( "CubeTurned", cubeSky, Ogre::Vector3::NEGATIVE_UNIT_Z, centre ) );
            ASSERT_TRUE( Near( centre, colours[ 1 ][ 0 ], colours[ 1 ][ 1 ], colours[ 1 ][ 2 ], 0.002 ) );
            Ogre::TextureManager::getSingleton().remove( cube );

            // the same from a file with BC6H, whose values are linear and go beyond 1
            const Float32 lights[ 6 ][ 3 ] = { { 3.0f, 0.5f, 0.25f }, { 0.125f, 1.0f, 0.0f }, { 0.0f, 0.0f, 6.0f }, { 1.0f, 2.0f, 4.0f }, { 0.5f, 0.5f, 0.5f }, { 0.02f, 0.2f, 2.0f } };
            CORE::CDynamicBuffer file;
            ASSERT_TRUE( MakeCompressedCube( lights, file ) );
            Ogre::Image compressedImage;
            Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( file.GetBufferPtr(), file.GetDataSize(), false, true ) );
            compressedImage.load( stream, "dds" );
            const char* compressedName = "pluginglueOGRE_TestApp/Sky/CompressedCube";
            Ogre::TexturePtr compressed = Ogre::TextureManager::getSingleton().loadImage( compressedName, RenderTestGroup, compressedImage, Ogre::TEX_TYPE_CUBE_MAP );
            ASSERT_TRUE( Ogre::PF_BC6H_UF16 == compressed->getFormat() && 6 == compressed->getNumFaces() && 3 == compressed->getNumMipmaps() );
            cubeSky.texture = compressedName;
            cubeSky.textureRotation = 0.0f;
            for ( UInt32 face=0; face<6; ++face )
            {
                ASSERT_TRUE( DrawSky( ( "Compressed" + CORE::ToString( face ) ).C_String(), cubeSky, views[ face ], centre ) );
                ASSERT_TRUE( Near( centre, lights[ face ][ 0 ], lights[ face ][ 1 ], lights[ face ][ 2 ], 0.01 ) );
            }
            Ogre::TextureManager::getSingleton().remove( compressed );

            const char* panoramaName = "pluginglueOGRE_TestApp/Sky/Panorama";
            Ogre::TexturePtr panorama = MakeCoordinatePanorama( panoramaName );
            TDefinition::SSky equirect;
            equirect.kind = "equirect";
            equirect.texture = panoramaName;
            equirect.starsBrightness = 0.0f;
            const Ogre::Vector3 panoramaViews[ 3 ] = { Ogre::Vector3::NEGATIVE_UNIT_Z, Ogre::Vector3::UNIT_X, Ogre::Vector3( -0.4f, 0.8f, -1.0f ) };
            for ( UInt32 v=0; v<3; ++v )
            {
                ASSERT_TRUE( DrawSky( ( "Panorama" + CORE::ToString( v ) ).C_String(), equirect, panoramaViews[ v ], centre ) );
                Float64 u = 0.0, w = 0.0;
                PanoramaUv( panoramaViews[ v ], u, w );
                ASSERT_TRUE( Near( centre, u, w, 0.25, 0.01 ) );
            }
            Ogre::TextureManager::getSingleton().remove( panorama );

            TDefinition::SSky unity;
            unity.kind = "unityProcedural";
            unity.starsBrightness = 0.0f;
            ASSERT_TRUE( DrawSky( "UnityGround", unity, Ogre::Vector3( 0.0f, -1.0f, -1.0f ), centre ) );
            ASSERT_TRUE( Near( centre, 0.369 * 1.3, 0.349 * 1.3, 0.341 * 1.3, 0.003 ) );
            ASSERT_TRUE( DrawSky( "UnityZenith", unity, Ogre::Vector3( 0.0f, 1.0f, -0.01f ), centre ) );
            ASSERT_TRUE( centre[ 2 ] > centre[ 0 ] && centre[ 2 ] > 0.0 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky tests: " << e.getFullDescription() );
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
TestSkyLightCapture( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky: the sky light capture of a uniform sky gives its radiance as the mean and in every level, the lower hemisphere colour halves it, and the captured cube holds the world direction ( x, y, -z ) in texel ( x, y, z )" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/Sky/Capture" );
            PLUGINGLUE::OGRE::CExposureSubRenderState::SetSharedExposure( 1.0f );
            PLUGINGLUE::OGRE::CSkyRenderable sky( "pluginglueOGRE_TestApp/Sky/CaptureSky" );
            CORE::CString problem;
            ASSERT_TRUE( sky.Create( RenderTestGroup, problem ) );
            TDefinition::SSky uniform;
            uniform.kind = "gradient";
            uniform.starsBrightness = 0.0f;
            uniform.sunDiscLuminanceScale = 0.0f;
            for ( UInt32 c=0; c<3; ++c )
                uniform.zenithColour[ c ] = uniform.horizonColour[ c ] = uniform.groundColour[ c ] = 0.25f * ( c + 1 );
            ASSERT_TRUE( sky.SetSky( uniform, GUCEF_NULL, problem ) );

            PLUGINGLUE::OGRE::CSkyLightCapture capture;
            ASSERT_TRUE( capture.Create( scene.sceneManager, RenderTestGroup, problem ) );
            const Float32 position[ 3 ] = { 0.0f, 0.0f, 0.0f };
            const Float32 sun[ 3 ] = { 0.0f, 1.0f, 0.0f };
            ASSERT_TRUE( capture.Capture( sky, position, sun, 1, problem ) );
            ASSERT_FALSE( capture.NeedsCapture( sun, 1 ) );
            ASSERT_TRUE( capture.NeedsCapture( sun, 2 ) );
            const Float32 turned[ 3 ] = { 0.0f, 0.99939083f, 0.0348995f };   // 2 degrees
            ASSERT_TRUE( capture.NeedsCapture( turned, 1 ) );
            Float32 mean[ 3 ];
            ASSERT_TRUE( capture.GetMeanRadiance( mean ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: capture of a uniform sky: mean " << mean[ 0 ] << " " << mean[ 1 ] << " " << mean[ 2 ] );
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( ::fabs( mean[ c ] - 0.25f * ( c + 1 ) ) < 0.002f );
            // the smallest level (1 x 1, roughness 1) of every face is the uniform radiance too
            for ( UInt32 face=0; face<6; ++face )
            {
                Float32 texel[ 4 ];
                capture.GetCubeTexture()->getBuffer( face, PLUGINGLUE::OGRE::CSkyLightCapture::CubeLevels - 1 )->blitToMemory( Ogre::PixelBox( 1, 1, 1, Ogre::PF_FLOAT32_RGBA, texel ) );
                for ( UInt32 c=0; c<3; ++c )
                    ASSERT_TRUE( ::fabs( texel[ c ] - 0.25f * ( c + 1 ) ) < 0.002f );
            }

            uniform.lowerHemisphereBlack = true;
            ASSERT_TRUE( sky.SetSky( uniform, GUCEF_NULL, problem ) );
            ASSERT_TRUE( capture.Capture( sky, position, sun, 2, problem ) );
            ASSERT_TRUE( capture.GetMeanRadiance( mean ) );
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( ::fabs( mean[ c ] - 0.125f * ( c + 1 ) ) < 0.003f );

            // the orientation: capture the coordinate panorama, draw the captured cube as a cube sky and look at it
            const char* panoramaName = "pluginglueOGRE_TestApp/Sky/CapturePanorama";
            Ogre::TexturePtr panorama = MakeCoordinatePanorama( panoramaName );
            TDefinition::SSky equirect;
            equirect.kind = "equirect";
            equirect.texture = panoramaName;
            equirect.starsBrightness = 0.0f;
            ASSERT_TRUE( sky.SetSky( equirect, GUCEF_NULL, problem ) );
            ASSERT_TRUE( capture.Capture( sky, position, sun, 3, problem ) );

            TDefinition::SSky captured;
            captured.kind = "cubemap";
            captured.texture = capture.GetSourceCubeTexture()->getName();
            captured.starsBrightness = 0.0f;
            const Ogre::Vector3 views[ 3 ] = { Ogre::Vector3( 1.0f, 0.0f, 0.3f ), Ogre::Vector3( 1.0f, 0.6f, -0.3f ), Ogre::Vector3( -0.5f, -0.4f, -1.0f ) };
            for ( UInt32 v=0; v<3; ++v )
            {
                Float64 centre[ 3 ];
                ASSERT_TRUE( DrawSky( ( "Captured" + CORE::ToString( v ) ).C_String(), captured, views[ v ], centre ) );
                Float64 u = 0.0, w = 0.0;
                PanoramaUv( Ogre::Vector3( views[ v ].x, views[ v ].y, -views[ v ].z ), u, w );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: captured cube along " << views[ v ].x << " " << views[ v ].y << " " << views[ v ].z
                    << ": u " << centre[ 0 ] << " v " << centre[ 1 ] << ", expected " << u << " " << w );
                ASSERT_TRUE( Near( centre, u, w, 0.25, 0.012 ) );
            }
            capture.Destroy();
            sky.Destroy();
            Ogre::TextureManager::getSingleton().remove( panorama );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** An atmosphere sky (Earth defaults, no stars) with a volumetric cloud layer of 'coverage' */
TDefinition::SSky
CloudySky( Float32 coverage )
{GUCEF_TRACE;

    TDefinition::SSky sky;
    sky.kind = "atmosphere";
    sky.starsBrightness = 0.0f;
    sky.clouds.kind = TDefinition::CLOUDS_VOLUMETRIC;
    sky.clouds.coverage = coverage;
    return sky;
}

/*-------------------------------------------------------------------------*/

/** Draws 'sky' along 'view' with the sun at 'sun' and gives the centre pixels, or all pixels in 'pixels' (64 x 64 x 3) */
bool
DrawCloudySky( const char* name, const TDefinition::SSky& sky, const Ogre::Vector3& view, const Float32 sun[ 3 ], Float64 centre[ 3 ],
               GUCEF::vector< Float32 >* pixels = GUCEF_NULL, UInt32 frames = 2 )
{GUCEF_TRACE;

    CLookTestScene scene( ( CORE::CString( "pluginglueOGRE_TestApp/Sky/" ) + name ).C_String() );
    scene.cameraNode->setPosition( 0.0f, 0.0f, 0.0f );
    LookAlong( scene, view );
    TLook look;
    CORE::CString problem;
    if ( !look.Create( scene.sceneManager, scene.viewport, SkyLook( sky ), RenderTestGroup, problem ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky tests: " << problem );
        return false;
    }
    look.SetSunDirection( sun );
    for ( UInt32 i=0; i<frames; ++i )
        scene.Draw( &look );
    CentreHdr( scene, centre );
    if ( GUCEF_NULL != pixels )
    {
        pixels->resize( 64 * 64 * 3 );
        for ( UInt32 y=0; y<64; ++y )
            for ( UInt32 x=0; x<64; ++x )
                for ( UInt32 c=0; c<3; ++c )
                    (*pixels)[ ( y * 64 + x ) * 3 + c ] = scene.Hdr( x, y, c );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: clouds " << name << ": centre " << centre[ 0 ] << " " << centre[ 1 ] << " " << centre[ 2 ] );
    look.Destroy();
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestClouds( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky: clouds: coverage 0 leaves the sky as without clouds, a full overcast darkens the zenith to under 30 % in grey, the frames of one time are equal and the wind moves the clouds, the 2D layer against the CPU density, the CPU cloud transmittance" )
        try
        {
            const Float32 sun[ 3 ] = { 0.8660254f, 0.5f, 0.0f };     // 30 degrees up
            const Ogre::Vector3 zenith( 0.0f, 1.0f, -0.001f );
            Float64 clear[ 3 ];
            Float64 none[ 3 ];
            ASSERT_TRUE( DrawCloudySky( "Cloudless", CloudySky( 0.0f ), zenith, sun, clear ) );
            TDefinition::SSky noClouds = CloudySky( 0.0f );
            noClouds.clouds.kind = TDefinition::CLOUDS_NONE;
            ASSERT_TRUE( DrawCloudySky( "NoLayer", noClouds, zenith, sun, none ) );
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( ::fabs( clear[ c ] - none[ c ] ) <= none[ c ] / 255.0 );

            // overcast: coverage 1, density 1 over the default 10 km thick layer
            Float64 overcast[ 3 ];
            ASSERT_TRUE( DrawCloudySky( "Overcast", CloudySky( 1.0f ), zenith, sun, overcast ) );
            const Float64 clearLuminance = 0.2126 * none[ 0 ] + 0.7152 * none[ 1 ] + 0.0722 * none[ 2 ];
            const Float64 overcastLuminance = 0.2126 * overcast[ 0 ] + 0.7152 * overcast[ 1 ] + 0.0722 * overcast[ 2 ];
            const Float64 mean = ( overcast[ 0 ] + overcast[ 1 ] + overcast[ 2 ] ) / 3.0;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: clouds: overcast zenith luminance " << overcastLuminance << " of the cloudless " << clearLuminance
                << " (" << overcastLuminance / clearLuminance << ")" );
            ASSERT_TRUE( overcastLuminance > 0.0 );
            ASSERT_TRUE( overcastLuminance < 0.3 * clearLuminance );
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( ::fabs( overcast[ c ] - mean ) < 0.1 * mean );

            // broken clouds towards the horizon: the same time gives the same frame, the wind changes it
            TDefinition::SSky broken = CloudySky( 0.5f );
            broken.clouds.bottomAltitude = 1500.0f;
            broken.clouds.thickness = 3000.0f;
            broken.clouds.windSpeed = 400.0f;
            GUCEF::vector< Float32 > first;
            GUCEF::vector< Float32 > second;
            GUCEF::vector< Float32 > later;
            Float64 centre[ 3 ];
            const Ogre::Vector3 low( 0.0f, 0.4f, -1.0f );
            ASSERT_TRUE( DrawCloudySky( "Broken1", broken, low, sun, centre, &first ) );
            ASSERT_TRUE( DrawCloudySky( "Broken2", broken, low, sun, centre, &second ) );
            ASSERT_TRUE( DrawCloudySky( "Broken3", broken, low, sun, centre, &later, 20 ) );
            Float64 sameDifference = 0.0;
            Float64 windDifference = 0.0;
            for ( size_t i=0; i<first.size(); ++i )
            {
                sameDifference = std::max( sameDifference, (Float64) ::fabs( first[ i ] - second[ i ] ) );
                windDifference = std::max( windDifference, (Float64) ::fabs( first[ i ] - later[ i ] ) );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: clouds: largest difference of two frames of one time " << sameDifference << ", after the wind " << windDifference );
            ASSERT_TRUE( 0.0 == sameDifference );
            ASSERT_TRUE( windDifference > 0.1 * clearLuminance );

            // the 2D layer without light (albedo 0) over a uniform sky of 1 shows 1 - its cover; the CPU density of the
            // shape volume (CSkyRenderable::GetCloudDensity) at the point where the pixel ray meets the layer
            TDefinition::SSky layer;
            layer.kind = "gradient";
            layer.starsBrightness = 0.0f;
            layer.sunDiscLuminanceScale = 0.0f;
            for ( UInt32 c=0; c<3; ++c )
            {
                layer.zenithColour[ c ] = layer.horizonColour[ c ] = layer.groundColour[ c ] = 1.0f;
                layer.clouds.albedo[ c ] = 0.0f;
            }
            layer.clouds.kind = TDefinition::CLOUDS_LAYER2D;
            layer.clouds.coverage = 0.5f;
            layer.clouds.erosion = 0.0f;
            layer.clouds.opacity = 0.8f;
            layer.clouds.bottomAltitude = 2000.0f;
            layer.clouds.shapeScale = 4.0f;
            GUCEF::vector< Float32 > layerPixels;
            const Ogre::Vector3 up( 0.2f, 1.0f, -0.5f );
            ASSERT_TRUE( DrawCloudySky( "Layer", layer, up, sun, centre, &layerPixels ) );

            CLookTestScene rays( "pluginglueOGRE_TestApp/Sky/LayerRays" );
            rays.cameraNode->setPosition( 0.0f, 0.0f, 0.0f );
            LookAlong( rays, up );
            PLUGINGLUE::OGRE::CSkyRenderable cpu( "pluginglueOGRE_TestApp/Sky/LayerCpu" );
            CORE::CString problem;
            ASSERT_TRUE( cpu.Create( RenderTestGroup, problem ) );
            ASSERT_TRUE( cpu.SetSky( layer, GUCEF_NULL, problem ) );
            const Float32 origin[ 3 ] = { 0.0f, 0.0f, 0.0f };
            cpu.SetCameraPosition( origin );
            Float64 largest = 0.0;
            Float64 smallestCover = 1.0;
            Float64 largestCover = 0.0;
            for ( UInt32 y=2; y<64; y += 4 )
            {
                for ( UInt32 x=2; x<64; x += 4 )
                {
                    const Ogre::Vector3 ray = rays.PixelRay( x, y );
                    // the bottom sphere of the layer seen from 1 m above the ground, as the shader does
                    const Float64 groundRadius = layer.groundSphereRadius;
                    const Float64 originUp = groundRadius + 1.0;
                    const Float64 radius = groundRadius + layer.clouds.bottomAltitude;
                    const Float64 b = originUp * ray.y;
                    const Float64 t = -b + sqrt( b * b - ( originUp - radius ) * ( originUp + radius ) );
                    const Float32 point[ 3 ] = { (Float32) ( ray.x * t ), (Float32) ( ray.y * t ), (Float32) ( ray.z * t ) };
                    const Float64 cover = cpu.GetCloudDensity( point ) * layer.clouds.opacity;
                    smallestCover = std::min( smallestCover, cover );
                    largestCover = std::max( largestCover, cover );
                    largest = std::max( largest, ::fabs( layerPixels[ ( y * 64 + x ) * 3 + 1 ] - ( 1.0 - cover ) ) );
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: clouds: 2D layer cover " << smallestCover << " .. " << largestCover
                << ", largest difference of the GPU to the CPU density " << largest );
            ASSERT_TRUE( largest < 0.01 );
            ASSERT_TRUE( largestCover - smallestCover > 0.1 );

            // the sun light through the clouds on the CPU: everything through a clear sky or coverage 0, nothing through overcast
            TDefinition::SSky thick = CloudySky( 1.0f );
            thick.kind = "gradient";
            ASSERT_TRUE( cpu.SetSky( thick, GUCEF_NULL, problem ) );
            ASSERT_TRUE( cpu.GetCloudTransmittance( origin, sun ) < 1.0e-6f );
            const Float32 below[ 3 ] = { 0.8660254f, -0.5f, 0.0f };
            ASSERT_TRUE( 1.0f == cpu.GetCloudTransmittance( origin, below ) );
            thick.clouds.coverage = 0.0f;
            ASSERT_TRUE( cpu.SetSky( thick, GUCEF_NULL, problem ) );
            ASSERT_TRUE( 1.0f == cpu.GetCloudTransmittance( origin, sun ) );
            cpu.Destroy();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A lit material of the fixed function lighting with the ambient colour 1 and nothing else: it shows the ambient light */
void
MakeAmbientMaterial( const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( name, RenderTestGroup );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( true );
    pass->setAmbient( 1.0f, 1.0f, 1.0f );
    pass->setDiffuse( 0.0f, 0.0f, 0.0f, 1.0f );
    pass->setSpecular( 0.0f, 0.0f, 0.0f, 1.0f );
    pass->setSelfIllumination( 0.0f, 0.0f, 0.0f );
    pass->setCullingMode( Ogre::CULL_NONE );
    material->load();
}

/*-------------------------------------------------------------------------*/

/** A sky of the gradient kind of one colour, with the colour of the lower hemisphere of the sky light, the light taken from it */
TDefinition::SSky
UniformSky( const Float32 upper[ 3 ], const Float32 lower[ 3 ] )
{GUCEF_TRACE;

    TDefinition::SSky sky;
    sky.kind = "gradient";
    sky.starsBrightness = 0.0f;
    sky.sunDiscLuminanceScale = 0.0f;
    for ( UInt32 c=0; c<3; ++c )
    {
        sky.zenithColour[ c ] = sky.horizonColour[ c ] = sky.groundColour[ c ] = upper[ c ];
        sky.lowerHemisphereColour[ c ] = lower[ c ];
    }
    sky.lowerHemisphereBlack = true;
    sky.ambientFromSky = true;
    return sky;
}

/*-------------------------------------------------------------------------*/

/** The face of a cube sky (+X, -X, +Y, -Y, +Z, -Z) that a world direction looks at */
UInt32
CubeSkyFace( Float64 x, Float64 y, Float64 z )
{GUCEF_TRACE;

    const Float64 ax = ::fabs( x ), ay = ::fabs( y ), az = ::fabs( z );
    if ( ax >= ay && ax >= az )
        return x > 0.0 ? 0 : 1;
    if ( ay >= az )
        return y > 0.0 ? 2 : 3;
    return z > 0.0 ? 4 : 5;
}

/*-------------------------------------------------------------------------*/

/** The harmonics of a sky of one colour above the horizon and another below it (lower == NULL) or of a colour cube, by numeric integration */
MATH::CSphericalHarmonicsL2
ReferenceHarmonics( const Float32 upper[ 3 ], const Float32 lower[ 3 ], const Float32 ( *cubeColours )[ 3 ] )
{GUCEF_TRACE;

    MATH::CSphericalHarmonicsL2 harmonics;
    const UInt32 rows = 360, columns = 720;
    const Float64 pi = MATH::CTMathConstants< Float64 >::Pi();
    for ( UInt32 row=0; row<rows; ++row )
    {
        const Float64 theta = ( row + 0.5 ) * pi / rows;
        const Float64 weight = ::sin( theta ) * ( pi / rows ) * ( 2.0 * pi / columns );
        for ( UInt32 column=0; column<columns; ++column )
        {
            const Float64 phi = ( column + 0.5 ) * 2.0 * pi / columns;
            const Float64 x = ::sin( theta ) * ::cos( phi ), y = ::cos( theta ), z = ::sin( theta ) * ::sin( phi );
            const Float32* colour = upper;
            if ( GUCEF_NULL != cubeColours )
                colour = cubeColours[ CubeSkyFace( x, y, z ) ];
            else if ( y < 0.0 )
                colour = lower;
            harmonics.AddRadiance( (Float32) x, (Float32) y, (Float32) z, colour[ 0 ], colour[ 1 ], colour[ 2 ], (Float32) weight );
        }
    }
    return harmonics;
}

/*-------------------------------------------------------------------------*/

/** The largest difference of two sets of harmonics */
Float64
HarmonicsDifference( const MATH::CSphericalHarmonicsL2& a, const MATH::CSphericalHarmonicsL2& b )
{GUCEF_TRACE;

    Float64 largest = 0.0;
    for ( UInt32 i=0; i<(UInt32) MATH::CSphericalHarmonicsL2::CoefficientCount; ++i )
        largest = std::max( largest, ::fabs( (Float64) a.coefficients[ i ] - (Float64) b.coefficients[ i ] ) );
    return largest;
}

/*-------------------------------------------------------------------------*/

/** A square of 1 m at 'centre' facing 'normal' and the camera 3 m in front of it looking at it */
void
FaceSquare( CLookTestScene& scene, const CORE::CString& material, const Ogre::Vector3& centre, const Ogre::Vector3& normal )
{GUCEF_TRACE;

    const Ogre::Vector3 n = normal.normalisedCopy();
    const Ogre::Vector3 helper = ::fabs( n.y ) < 0.9f ? Ogre::Vector3::UNIT_Y : Ogre::Vector3::UNIT_X;
    const Ogre::Vector3 up = ( helper - n * helper.dotProduct( n ) ).normalisedCopy();
    const Ogre::Vector3 right = up.crossProduct( n );
    const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
    scene.AddOrientedSquare( material, RenderTestGroup, 1.0f, centre, right, up, white );
    scene.cameraNode->setPosition( centre + n * 3.0f );
    scene.cameraNode->setFixedYawAxis( true, up );
    scene.cameraNode->setDirection( -n, Ogre::Node::TS_WORLD );
}

/*-------------------------------------------------------------------------*/

void
TestSkyLightAmbient( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky light: a uniform 1 nit sky gives the harmonics of 1 nit and lights a white surface to 1 (metal roughness and fixed function, the scene ambient black); a two colour sky against the CPU harmonics and per normal against CSphericalHarmonicsL2::EvaluateIrradiance" )
        try
        {
            // the uniform sky
            {
                CLookTestScene scene( "pluginglueOGRE_TestApp/SkyLight/Uniform" );
                scene.sceneManager->setAmbientLight( Ogre::ColourValue( 0.3f, 0.3f, 0.3f ) );
                ASSERT_TRUE( MakePbrMaterial( "pluginglueOGRE_TestApp/SkyLight/White", RenderTestGroup, 1.0f, 1.0f ) );
                ASSERT_TRUE( MakePbrMaterial( "pluginglueOGRE_TestApp/SkyLight/Grey", RenderTestGroup, 0.5f, 1.0f ) );
                MakeAmbientMaterial( "pluginglueOGRE_TestApp/SkyLight/Ambient" );
                const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
                scene.AddSquare( "pluginglueOGRE_TestApp/SkyLight/White", RenderTestGroup, 1.0f, -1.2f, 0.0f, white );
                scene.AddSquare( "pluginglueOGRE_TestApp/SkyLight/Grey", RenderTestGroup, 1.0f, 0.0f, 0.0f, white );
                scene.AddSquare( "pluginglueOGRE_TestApp/SkyLight/Ambient", RenderTestGroup, 1.0f, 1.2f, 0.0f, white );
                const Float32 one[ 3 ] = { 1.0f, 1.0f, 1.0f };
                TLook look;
                CORE::CString problem;
                ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, SkyLook( UniformSky( one, one ) ), RenderTestGroup, problem ) );
                ASSERT_TRUE( look.IsSkyLightActive() );
                ASSERT_TRUE( scene.sceneManager->getAmbientLight() == Ogre::ColourValue::Black );
                scene.Draw( &look );
                scene.Draw( &look );
                MATH::CSphericalHarmonicsL2 harmonics;
                ASSERT_TRUE( look.GetSkyLightCapture().GetRadianceHarmonics( harmonics ) );
                const Float64 l0 = ::sqrt( 4.0 * MATH::CTMathConstants< Float64 >::Pi() );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: uniform 1 nit sky: L0 " << harmonics.coefficients[ 0 ] << " " << harmonics.coefficients[ 9 ]
                    << " " << harmonics.coefficients[ 18 ] << ", expected " << l0 );
                for ( UInt32 c=0; c<3; ++c )
                {
                    ASSERT_TRUE( ::fabs( harmonics.coefficients[ c * 9 ] - l0 ) < 0.01 * l0 );
                    for ( UInt32 i=1; i<9; ++i )
                        ASSERT_TRUE( ::fabs( harmonics.coefficients[ c * 9 + i ] ) < 0.01 );
                }
                // centre pixels of the three squares (11.09 pixels per metre at 5 m)
                Float64 pbrWhite[ 3 ], pbrGrey[ 3 ], ambient[ 3 ];
                for ( UInt32 c=0; c<3; ++c )
                {
                    pbrWhite[ c ] = 0.5 * ( scene.Hdr( 18, 31, c ) + scene.Hdr( 18, 32, c ) );
                    pbrGrey[ c ] = 0.5 * ( scene.Hdr( 31, 31, c ) + scene.Hdr( 32, 32, c ) );
                    ambient[ c ] = 0.5 * ( scene.Hdr( 45, 31, c ) + scene.Hdr( 45, 32, c ) );
                }
                // white: ( 1 - E ) x 1 of the diffuse layer + E x 1 of the specular layer
                CDfgTable table;
                ASSERT_TRUE( table.Load() );
                Float64 dfg[ 2 ];
                table.Sample( 1.0, 1.0, dfg );
                const Float64 e = dfg[ 0 ] * 0.96 + dfg[ 1 ] * 0.04;
                const Float64 grey = 0.5 * ( 1.0 - e ) + e;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: uniform 1 nit sky: white " << pbrWhite[ 0 ] << " " << pbrWhite[ 1 ] << " " << pbrWhite[ 2 ]
                    << ", albedo 0.5 " << pbrGrey[ 0 ] << " (expected " << grey << ", E " << e << "), fixed function " << ambient[ 0 ] << " " << ambient[ 1 ] << " " << ambient[ 2 ] );
                ASSERT_TRUE( Near( pbrWhite, 1.0, 1.0, 1.0, 0.01 ) );
                ASSERT_TRUE( Near( pbrGrey, grey, grey, grey, 0.01 ) );
                ASSERT_TRUE( Near( ambient, 1.0, 1.0, 1.0, 0.01 ) );

                // without the sky light the ambient light of the scene is back, which is linear as the sky light is
                look.Enable( TLook::FEATURE_SKY_LIGHT, false );
                ASSERT_FALSE( look.IsSkyLightActive() );
                ASSERT_TRUE( scene.sceneManager->getAmbientLight() == Ogre::ColourValue( 0.3f, 0.3f, 0.3f ) );
                scene.Draw( &look );
                for ( UInt32 c=0; c<3; ++c )
                    ambient[ c ] = 0.5 * ( scene.Hdr( 45, 31, c ) + scene.Hdr( 45, 32, c ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: without the sky light: fixed function " << ambient[ 0 ] << " " << ambient[ 1 ] << " " << ambient[ 2 ] );
                ASSERT_TRUE( Near( ambient, 0.3, 0.3, 0.3, 0.002 ) );
                look.Destroy();
            }

            // a sky of two colours: the harmonics and the light per normal
            {
                CLookTestScene scene( "pluginglueOGRE_TestApp/SkyLight/TwoColours" );
                MakeAmbientMaterial( "pluginglueOGRE_TestApp/SkyLight/Ambient2" );
                const Float32 upper[ 3 ] = { 1.0f, 0.8f, 0.6f };
                const Float32 lower[ 3 ] = { 0.1f, 0.2f, 0.3f };
                const Ogre::Vector3 normals[] = { Ogre::Vector3( 0.0f, 1.0f, 0.0f ), Ogre::Vector3( 0.0f, -1.0f, 0.0f ), Ogre::Vector3( 1.0f, 0.0f, 0.0f ),
                                                  Ogre::Vector3( 0.0f, 0.0f, 1.0f ), Ogre::Vector3( 0.6f, 0.8f, 0.0f ), Ogre::Vector3( -0.5f, 0.3f, -0.81f ),
                                                  Ogre::Vector3( 0.3f, -0.7f, 0.65f ) };
                const UInt32 normalCount = (UInt32) ( sizeof( normals ) / sizeof( normals[ 0 ] ) );
                TLook look;
                CORE::CString problem;
                FaceSquare( scene, "pluginglueOGRE_TestApp/SkyLight/Ambient2", Ogre::Vector3::ZERO, normals[ 0 ] );
                ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, SkyLook( UniformSky( upper, lower ) ), RenderTestGroup, problem ) );
                scene.Draw( &look );
                MATH::CSphericalHarmonicsL2 captured;
                ASSERT_TRUE( look.GetSkyLightCapture().GetRadianceHarmonics( captured ) );
                const MATH::CSphericalHarmonicsL2 reference = ReferenceHarmonics( upper, lower, GUCEF_NULL );
                const Float64 difference = HarmonicsDifference( captured, reference );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: two colour sky: largest difference of the captured and the CPU harmonics " << difference
                    << " (L0 red " << reference.coefficients[ 0 ] << ")" );
                ASSERT_TRUE( difference < 0.01 * reference.coefficients[ 0 ] );

                Float64 largestGpu = 0.0, largestReference = 0.0;
                for ( UInt32 n=0; n<normalCount; ++n )
                {
                    const Ogre::Vector3 centre( 100.0f * ( n + 1 ), 0.0f, 0.0f );
                    FaceSquare( scene, "pluginglueOGRE_TestApp/SkyLight/Ambient2", centre, normals[ n ] );
                    scene.Draw( &look );
                    scene.Draw( &look );
                    Float64 pixel[ 3 ];
                    CentreHdr( scene, pixel );
                    const Ogre::Vector3 unit = normals[ n ].normalisedCopy();
                    Float32 expected[ 3 ], exact[ 3 ];
                    captured.EvaluateIrradiance( unit.x, unit.y, unit.z, expected );
                    reference.EvaluateIrradiance( unit.x, unit.y, unit.z, exact );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: two colour sky, normal " << unit.x << " " << unit.y << " " << unit.z << ": GPU "
                        << pixel[ 0 ] << " " << pixel[ 1 ] << " " << pixel[ 2 ] << ", CPU " << expected[ 0 ] << " " << expected[ 1 ] << " " << expected[ 2 ] );
                    for ( UInt32 c=0; c<3; ++c )
                    {
                        largestGpu = std::max( largestGpu, ::fabs( pixel[ c ] - std::max( (Float64) expected[ c ], 0.0 ) ) );
                        largestReference = std::max( largestReference, ::fabs( pixel[ c ] - std::max( (Float64) exact[ c ], 0.0 ) ) );
                    }
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: two colour sky: largest GPU error against the captured harmonics " << largestGpu
                    << ", against the numeric harmonics " << largestReference );
                ASSERT_TRUE( largestGpu < 0.004 );
                ASSERT_TRUE( largestReference < 0.01 );
                look.Destroy();
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky light tests: " << e.getFullDescription() );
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
TestSkyLightReflection( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky light: the first level of the prefiltered cube equals the capture; a smooth metal mirror at 45 degrees shows the sky along +X times the DFG term of the CPU table" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/SkyLight/Mirror" );
            ASSERT_TRUE( MakePbrMaterial( "pluginglueOGRE_TestApp/SkyLight/Metal", RenderTestGroup, 1.0f, 0.0f ) );
            Ogre::MaterialPtr metal = Ogre::MaterialManager::getSingleton().getByName( "pluginglueOGRE_TestApp/SkyLight/Metal", RenderTestGroup );
            ASSERT_TRUE( (bool) metal );
            // roughness 0 (the shader clamps it to its minimum), metalness 1
            metal->getTechnique( 0 )->getPass( 0 )->setSpecular( 0.0f, 1.0f, 0.0f, 1.0f );
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const Ogre::Vector3 normal = Ogre::Vector3( 1.0f, 0.0f, 1.0f ).normalisedCopy();
            scene.AddOrientedSquare( "pluginglueOGRE_TestApp/SkyLight/Metal", RenderTestGroup, 2.0f, Ogre::Vector3::ZERO,
                                     Ogre::Vector3::UNIT_Y.crossProduct( normal ), Ogre::Vector3::UNIT_Y, white );

            const char* panoramaName = "pluginglueOGRE_TestApp/SkyLight/Panorama";
            Ogre::TexturePtr panorama = MakeCoordinatePanorama( panoramaName );
            TDefinition::SSky equirect;
            equirect.kind = "equirect";
            equirect.texture = panoramaName;
            equirect.starsBrightness = 0.0f;
            equirect.ambientFromSky = true;
            TLook look;
            CORE::CString problem;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, SkyLook( equirect ), RenderTestGroup, problem ) );
            scene.Draw( &look );
            scene.Draw( &look );

            // the first level is drawn with roughness 0: the capture itself
            const PLUGINGLUE::OGRE::CSkyLightCapture& capture = look.GetSkyLightCapture();
            const UInt32 size = PLUGINGLUE::OGRE::CSkyLightCapture::CubeSize;
            GUCEF::vector< Float32 > source( size * size * 4 ), level( size * size * 4 );
            Float64 largestLevel = 0.0;
            for ( UInt32 face=0; face<6; ++face )
            {
                capture.GetSourceCubeTexture()->getBuffer( face, 0 )->blitToMemory( Ogre::PixelBox( size, size, 1, Ogre::PF_FLOAT32_RGBA, &source[ 0 ] ) );
                capture.GetCubeTexture()->getBuffer( face, 0 )->blitToMemory( Ogre::PixelBox( size, size, 1, Ogre::PF_FLOAT32_RGBA, &level[ 0 ] ) );
                for ( UInt32 i=0; i<size * size; ++i )
                    for ( UInt32 c=0; c<3; ++c )
                        largestLevel = std::max( largestLevel, ::fabs( (Float64) source[ i * 4 + c ] - (Float64) level[ i * 4 + c ] ) );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: largest difference of the first prefiltered level and the capture " << largestLevel );
            ASSERT_TRUE( largestLevel < 0.002 );

            // the camera looks down -Z; the mirror sends the view to +X: u 0.75, v 0.5 of the panorama
            Float64 centre[ 3 ];
            CentreHdr( scene, centre );
            CDfgTable table;
            ASSERT_TRUE( table.Load() );
            Float64 dfg[ 2 ];
            table.Sample( ::sqrt( 0.5 ), 0.045, dfg );
            const Float64 e = dfg[ 1 ];
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: mirror: " << centre[ 0 ] << " " << centre[ 1 ] << " " << centre[ 2 ] << ", expected E "
                << e << " x ( 0.75, 0.5, 0.25 )" );
            ASSERT_TRUE( Near( centre, 0.75 * e, 0.5 * e, 0.25 * e, 0.01 ) );
            look.Destroy();
            Ogre::TextureManager::getSingleton().remove( panorama );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky light tests: " << e.getFullDescription() );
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
TestSkyLightClearCoat( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky light: a clear coat surface under a uniform sky of 1 shows diffuse x ( 1 - E ) x ( 1 - Fcc ) + E x ( 1 - Fcc ) + Fcc of the CPU DFG table, E from the coat roughness when it is the rougher layer" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/SkyLight/ClearCoat" );
            const Float32 base[ 3 ] = { 0.5f, 0.25f, 0.75f };
            const Float32 tangent[ 3 ] = { 1.0f, 0.0f, 0.0f };
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            // the base layer of perceptual roughness 0.3 under a coat of 0.5, a dielectric: the roughness of the surface is the larger
            ASSERT_TRUE( MakeGraphPbrMaterial( "pluginglueOGRE_TestApp/SkyLight/CoatMaterial", RenderTestGroup, "clearCoat", base, 0.0f, 0.3f, 1.0f, 0.5f, 0.0f, tangent ) );
            scene.AddSquare( "pluginglueOGRE_TestApp/SkyLight/CoatMaterial", RenderTestGroup, 2.0f, 0.0f, 0.0f, white );
            TLook look;
            CORE::CString problem;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, SkyLook( UniformSky( white, white ) ), RenderTestGroup, problem ) );
            ASSERT_TRUE( look.IsSkyLightActive() );
            scene.Draw( &look );
            scene.Draw( &look );
            Float64 centre[ 3 ];
            CentreHdr( scene, centre );

            // the view is along the normal: Fcc = 0.04; the reflectance of the base layer under the coat is 0 for f0 0.04
            CDfgTable table;
            ASSERT_TRUE( table.Load() );
            Float64 dfg[ 2 ];
            table.Sample( 1.0, 0.5, dfg );
            const Float64 e = dfg[ 0 ];
            const Float64 fcc = 0.04;
            Float64 expected[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
                expected[ c ] = base[ c ] * ( 1.0 - e ) * ( 1.0 - fcc ) + e * ( 1.0 - fcc ) + fcc;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: clear coat: GPU " << centre[ 0 ] << " " << centre[ 1 ] << " " << centre[ 2 ] << ", CPU " << expected[ 0 ] << " " << expected[ 1 ] << " " << expected[ 2 ] );
            ASSERT_TRUE( Near( centre, expected[ 0 ], expected[ 1 ], expected[ 2 ], 2.0 / 255.0 ) );
            look.Destroy();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky light tests: " << e.getFullDescription() );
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
 *  A white metal square of 2 m in the plane z = 0 (normal +Z, tangent +X) seen from 'eye' under the coordinate panorama as the sky light,
 *  roughness 0 (the shader clamps it to its minimum): the model clearCoat with a coat of strength 'coat' of roughness 0, or the model
 *  defaultLit with 'anisotropy' (tangent +X). The mean of the four centre pixels is returned in 'centre'.
 */
bool
DrawPanoramaMetal( const char* name, const Ogre::Vector3& eye, Float32 anisotropy, Float32 coat, Float64 centre[ 3 ] )
{GUCEF_TRACE;

    CLookTestScene scene( ( CORE::CString( "pluginglueOGRE_TestApp/SkyLight/" ) + name ).C_String() );
    const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
    const Float32 tangent[ 3 ] = { 1.0f, 0.0f, 0.0f };
    const CORE::CString material = CORE::CString( "pluginglueOGRE_TestApp/SkyLight/Metal" ) + name;
    if ( !MakeGraphPbrMaterial( material, RenderTestGroup, coat > 0.0f ? "clearCoat" : "defaultLit", white, 1.0f, 0.0f, coat, 0.0f, anisotropy, tangent ) )
        return false;
    scene.AddSquare( material, RenderTestGroup, 2.0f, 0.0f, 0.0f, white );
    scene.cameraNode->setPosition( eye );
    LookAlong( scene, -eye );

    const char* panoramaName = "pluginglueOGRE_TestApp/SkyLight/MetalPanorama";
    Ogre::TexturePtr panorama = MakeCoordinatePanorama( panoramaName );
    TDefinition::SSky equirect;
    equirect.kind = "equirect";
    equirect.texture = panoramaName;
    equirect.starsBrightness = 0.0f;
    equirect.ambientFromSky = true;
    TLook look;
    CORE::CString problem;
    bool ok = look.Create( scene.sceneManager, scene.viewport, SkyLook( equirect ), RenderTestGroup, problem );
    if ( ok )
    {
        scene.Draw( &look );
        scene.Draw( &look );
        CentreHdr( scene, centre );
        look.Destroy();
    }
    Ogre::TextureManager::getSingleton().remove( panorama );
    return ok;
}

/*-------------------------------------------------------------------------*/

void
TestSkyLightUnlit( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky light: an unlit graph material takes no sky light and does not stop the shader generator: under a uniform sky of 1 it draws its emissive colour, next to a lit square that shows the sky" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/SkyLight/Unlit" );
            const Float32 emissive[ 3 ] = { 0.2f, 0.6f, 0.4f };
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            ASSERT_TRUE( MakeGraphUnlitMaterial( "pluginglueOGRE_TestApp/SkyLight/UnlitMaterial", RenderTestGroup, emissive ) );
            ASSERT_TRUE( MakePbrMaterial( "pluginglueOGRE_TestApp/SkyLight/UnlitNeighbour", RenderTestGroup, 0.5f, 1.0f ) );
            scene.AddSquare( "pluginglueOGRE_TestApp/SkyLight/UnlitMaterial", RenderTestGroup, 1.0f, -0.6f, 0.0f, white );
            scene.AddSquare( "pluginglueOGRE_TestApp/SkyLight/UnlitNeighbour", RenderTestGroup, 1.0f, 0.6f, 0.0f, white );
            TLook look;
            CORE::CString problem;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, SkyLook( UniformSky( white, white ) ), RenderTestGroup, problem ) );
            ASSERT_TRUE( look.IsSkyLightActive() );
            scene.Draw( &look );
            scene.Draw( &look );
            // the squares are 1 m at 5 m: x of -0.6 and 0.6 are 0.6 / ( 5 tan 30 ) of the half width of the target to either side of the middle
            const UInt32 unlitX = (UInt32) ( 32.0 - 0.6 / ( 5.0 * ::tan( 0.5 * RenderFieldOfView ) ) * 32.0 );
            const UInt32 litX = (UInt32) ( 32.0 + 0.6 / ( 5.0 * ::tan( 0.5 * RenderFieldOfView ) ) * 32.0 );
            Float64 unlit[ 3 ], lit[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
            {
                unlit[ c ] = 0.25 * ( scene.Hdr( unlitX, 31, c ) + scene.Hdr( unlitX + 1, 31, c ) + scene.Hdr( unlitX, 32, c ) + scene.Hdr( unlitX + 1, 32, c ) );
                lit[ c ] = 0.25 * ( scene.Hdr( litX, 31, c ) + scene.Hdr( litX + 1, 31, c ) + scene.Hdr( litX, 32, c ) + scene.Hdr( litX + 1, 32, c ) );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: unlit: " << unlit[ 0 ] << " " << unlit[ 1 ] << " " << unlit[ 2 ] << ", lit neighbour " << lit[ 0 ] << " " << lit[ 1 ] << " " << lit[ 2 ] );
            ASSERT_TRUE( Near( unlit, emissive[ 0 ], emissive[ 1 ], emissive[ 2 ], 2.0 / 255.0 ) );
            ASSERT_TRUE( lit[ 0 ] > 0.05 );
            look.Destroy();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky light tests: " << e.getFullDescription() );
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
TestSkyLightPanoramaLayers( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky light: a clear coat metal mirror under the panorama sky shows the sky along the reflection of the view times E ( 1 - Fcc ) + Fcc; an anisotropic metal mirror shows the sky along the reflection about the bent normal of Filament, not the one about the normal" )
        try
        {
            CDfgTable table;
            ASSERT_TRUE( table.Load() );
            const Float64 minimumRoughness = 0.045;

            // the clear coat: the base layer and the coat reflect the same direction, +X from the view along -Z off a 45 degree mirror: u 0.75, v 0.5
            {
                const Ogre::Vector3 normal = Ogre::Vector3( 1.0f, 0.0f, 1.0f ).normalisedCopy();
                const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
                // a red base layer: the green and blue of the sky come from the coat and from f0 0.04 of the base layer under the coat
                const Float32 red[ 3 ] = { 1.0f, 0.0f, 0.0f };
                const Float32 tangent[ 3 ] = { 1.0f, 0.0f, 0.0f };
                CLookTestScene scene( "pluginglueOGRE_TestApp/SkyLight/PanoramaCoat" );
                ASSERT_TRUE( MakeGraphPbrMaterial( "pluginglueOGRE_TestApp/SkyLight/PanoramaCoatMetal", RenderTestGroup, "clearCoat", red, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, tangent ) );
                scene.AddOrientedSquare( "pluginglueOGRE_TestApp/SkyLight/PanoramaCoatMetal", RenderTestGroup, 2.0f, Ogre::Vector3::ZERO,
                                         Ogre::Vector3::UNIT_Y.crossProduct( normal ), Ogre::Vector3::UNIT_Y, white );
                const char* panoramaName = "pluginglueOGRE_TestApp/SkyLight/PanoramaCoatSky";
                Ogre::TexturePtr panorama = MakeCoordinatePanorama( panoramaName );
                TDefinition::SSky equirect;
                equirect.kind = "equirect";
                equirect.texture = panoramaName;
                equirect.starsBrightness = 0.0f;
                equirect.ambientFromSky = true;
                TLook look;
                CORE::CString problem;
                ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, SkyLook( equirect ), RenderTestGroup, problem ) );
                scene.Draw( &look );
                scene.Draw( &look );
                Float64 centre[ 3 ];
                CentreHdr( scene, centre );
                const Float64 noV = ::sqrt( 0.5 );
                Float64 dfg[ 2 ];
                table.Sample( noV, minimumRoughness, dfg );
                const Float64 fcc = ClearCoatFresnel( noV );
                Float64 weight[ 3 ];
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float64 f0 = F0ClearCoatToSurface( red[ c ] );
                    weight[ c ] = ( f0 * dfg[ 1 ] + ( 1.0 - f0 ) * dfg[ 0 ] ) * ( 1.0 - fcc ) + fcc;
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: clear coat mirror: GPU " << centre[ 0 ] << " " << centre[ 1 ] << " " << centre[ 2 ] << ", weights " << weight[ 0 ] << " "
                    << weight[ 1 ] << " " << weight[ 2 ] << " x ( 0.75, 0.5, 0.25 )" );
                ASSERT_TRUE( weight[ 1 ] < 0.2 && weight[ 0 ] > 0.9 );
                ASSERT_TRUE( Near( centre, 0.75 * weight[ 0 ], 0.5 * weight[ 1 ], 0.25 * weight[ 2 ], 0.01 ) );
                look.Destroy();
                Ogre::TextureManager::getSingleton().remove( panorama );
            }

            // the anisotropic: seen from ( 3, 2, 4 ) the normal +Z and the tangent +X give the bitangent +Y: the bent normal is the view without
            // its Y part, the reflection about it mirrors the X of the reflection about the normal
            {
                const Ogre::Vector3 eye( 3.0f, 2.0f, 4.0f );
                const Ogre::Vector3 v = eye.normalisedCopy();
                const Ogre::Vector3 normal = Ogre::Vector3::UNIT_Z;
                const Ogre::Vector3 bitangent = Ogre::Vector3::UNIT_Y;
                const Ogre::Vector3 bent = ( v - bitangent * bitangent.dotProduct( v ) ).normalisedCopy();
                const Float64 roughness = minimumRoughness * minimumRoughness;
                const Ogre::Vector3 reflectedBent = -v + bent * ( 2.0f * bent.dotProduct( v ) );
                const Ogre::Vector3 reflectedPlain = -v + normal * ( 2.0f * normal.dotProduct( v ) );
                const Ogre::Vector3 dominantBent = reflectedBent + ( bent - reflectedBent ) * (Float32) ( roughness * roughness );
                const Ogre::Vector3 dominantPlain = reflectedPlain + ( normal - reflectedPlain ) * (Float32) ( roughness * roughness );
                Float64 dfg[ 2 ];
                table.Sample( normal.dotProduct( v ), minimumRoughness, dfg );
                const Float64 e = dfg[ 1 ];

                Float64 uBent, vBent, uPlain, vPlain;
                PanoramaUv( dominantBent, uBent, vBent );
                PanoramaUv( dominantPlain, uPlain, vPlain );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: anisotropic mirror: bent normal sky ( " << uBent << ", " << vBent << " ), normal sky ( " << uPlain << ", " << vPlain << " ), E " << e );
                ASSERT_TRUE( ::fabs( uBent - uPlain ) > 0.3 );

                Float64 centre[ 3 ];
                ASSERT_TRUE( DrawPanoramaMetal( "Aniso", eye, 1.0f, 0.0f, centre ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: anisotropic mirror: GPU " << centre[ 0 ] << " " << centre[ 1 ] << " " << centre[ 2 ] );
                ASSERT_TRUE( Near( centre, uBent * e, vBent * e, 0.25 * e, 0.015 ) );

                // the same metal without the anisotropy reflects about the normal
                ASSERT_TRUE( DrawPanoramaMetal( "Iso", eye, 0.0f, 0.0f, centre ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: isotropic mirror: GPU " << centre[ 0 ] << " " << centre[ 1 ] << " " << centre[ 2 ] );
                ASSERT_TRUE( Near( centre, uPlain * e, vPlain * e, 0.25 * e, 0.015 ) );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky light tests: " << e.getFullDescription() );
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
TestSkyLightCubeAndRecapture( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky light: a specified cube against the CPU harmonics of its faces, its intensity and rotation; a new capture on a 2 degree sun move, not on 0.5, and by the recapture interval" )
        try
        {
            const Float32 colours[ 6 ][ 3 ] = { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f },
                                                { 1.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 1.0f } };
            const char* cubeName = "pluginglueOGRE_TestApp/SkyLight/ColourCube";
            Ogre::TexturePtr cube = MakeColourCube( cubeName, colours );
            const Float32 grey[ 3 ] = { 0.2f, 0.2f, 0.2f };
            TDefinition::SSky sky = UniformSky( grey, grey );
            sky.lowerHemisphereBlack = false;
            sky.ambientFromSky = false;
            sky.skyLightCubemap = cubeName;
            sky.skyLightIntensity = 2.0f;

            CLookTestScene scene( "pluginglueOGRE_TestApp/SkyLight/Cube" );
            MakeAmbientMaterial( "pluginglueOGRE_TestApp/SkyLight/Ambient3" );
            const Ogre::Vector3 normal = Ogre::Vector3( 0.4f, 0.5f, -0.77f ).normalisedCopy();
            FaceSquare( scene, "pluginglueOGRE_TestApp/SkyLight/Ambient3", Ogre::Vector3::ZERO, normal );
            TLook look;
            CORE::CString problem;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, SkyLook( sky ), RenderTestGroup, problem ) );
            ASSERT_TRUE( look.IsSkyLightActive() );
            scene.Draw( &look );
            scene.Draw( &look );
            MATH::CSphericalHarmonicsL2 captured;
            ASSERT_TRUE( look.GetSkyLightCapture().GetRadianceHarmonics( captured ) );
            const MATH::CSphericalHarmonicsL2 reference = ReferenceHarmonics( grey, grey, colours );
            const Float64 difference = HarmonicsDifference( captured, reference );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: colour cube: largest difference of the captured and the CPU harmonics " << difference );
            ASSERT_TRUE( difference < 0.02 * reference.coefficients[ 0 ] );
            Float64 pixel[ 3 ];
            CentreHdr( scene, pixel );
            Float32 expected[ 3 ];
            reference.EvaluateIrradiance( normal.x, normal.y, normal.z, expected );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: colour cube, intensity 2: GPU " << pixel[ 0 ] << " " << pixel[ 1 ] << " " << pixel[ 2 ]
                << ", CPU " << 2.0f * expected[ 0 ] << " " << 2.0f * expected[ 1 ] << " " << 2.0f * expected[ 2 ] );
            ASSERT_TRUE( Near( pixel, 2.0 * expected[ 0 ], 2.0 * expected[ 1 ], 2.0 * expected[ 2 ], 0.02 ) );
            // a cube that does not change is captured once
            ASSERT_TRUE( 1 == look.GetSkyLightCapture().GetCaptureCount() );
            look.Destroy();

            // turned by 90 degrees about up the cube shows its -X face along -Z: the light from -Z is that from -X unturned
            sky.skyLightCubemapAngle = (Float32) ( 0.5 * Pi );
            FaceSquare( scene, "pluginglueOGRE_TestApp/SkyLight/Ambient3", Ogre::Vector3( 50.0f, 0.0f, 0.0f ), Ogre::Vector3::NEGATIVE_UNIT_Z );
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, SkyLook( sky ), RenderTestGroup, problem ) );
            scene.Draw( &look );
            scene.Draw( &look );
            CentreHdr( scene, pixel );
            reference.EvaluateIrradiance( -1.0f, 0.0f, 0.0f, expected );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: colour cube turned: GPU along -Z " << pixel[ 0 ] << " " << pixel[ 1 ] << " " << pixel[ 2 ]
                << ", CPU along -X unturned " << 2.0f * expected[ 0 ] << " " << 2.0f * expected[ 1 ] << " " << 2.0f * expected[ 2 ] );
            ASSERT_TRUE( Near( pixel, 2.0 * expected[ 0 ], 2.0 * expected[ 1 ], 2.0 * expected[ 2 ], 0.02 ) );
            look.Destroy();
            Ogre::TextureManager::getSingleton().remove( cube );

            // the sun turns: 0.5 degrees keeps the capture, 2 degrees makes a new one; the interval makes one by time
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            TDefinition::SSky gradient = UniformSky( white, white );
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, SkyLook( gradient ), RenderTestGroup, problem ) );
            const Float64 degree = Pi / 180.0;
            Float32 sun[ 3 ] = { 0.0f, (Float32) ::sin( 0.5 ), (Float32) ::cos( 0.5 ) };
            look.SetSunDirection( sun );
            scene.Draw( &look );
            const PLUGINGLUE::OGRE::CSkyLightCapture& capture = look.GetSkyLightCapture();
            const UInt32 captures = capture.GetCaptureCount();
            ASSERT_TRUE( 1 <= captures );
            sun[ 1 ] = (Float32) ::sin( 0.5 + 0.5 * degree );
            sun[ 2 ] = (Float32) ::cos( 0.5 + 0.5 * degree );
            look.SetSunDirection( sun );
            scene.Draw( &look );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: captures before and after a sun move of 0.5 degrees: " << captures << " " << capture.GetCaptureCount() );
            ASSERT_TRUE( captures == capture.GetCaptureCount() );
            sun[ 1 ] = (Float32) ::sin( 0.5 + 2.5 * degree );
            sun[ 2 ] = (Float32) ::cos( 0.5 + 2.5 * degree );
            look.SetSunDirection( sun );
            scene.Draw( &look );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky light tests: captures after a sun move of 2 degrees: " << capture.GetCaptureCount() );
            ASSERT_TRUE( captures + 1 == capture.GetCaptureCount() );
            look.Destroy();

            // frames of 1/30 s: the first frame captures, the fourth is 0.1 s later, past the interval of 0.09 s
            gradient.skyLightRecaptureInterval = 0.09f;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, SkyLook( gradient ), RenderTestGroup, problem ) );
            for ( UInt32 frame=0; frame<3; ++frame )
                scene.Draw( &look );
            ASSERT_TRUE( 1 == look.GetSkyLightCapture().GetCaptureCount() );
            scene.Draw( &look );
            ASSERT_TRUE( 2 == look.GetSkyLightCapture().GetCaptureCount() );
            look.Destroy();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky light tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

const char* const CloudGroundMaterial = "pluginglueOGRE_TestApp/Sky/CloudGround";

/** A gradient sky with a volumetric layer of broken clouds that lets a part of the sun light through */
TDefinition::SSky
CloudShadowSky( Float32 coverage )
{GUCEF_TRACE;

    TDefinition::SSky sky;
    sky.kind = "gradient";
    sky.starsBrightness = 0.0f;
    sky.sunDiscLuminanceScale = 0.0f;
    sky.clouds.kind = TDefinition::CLOUDS_VOLUMETRIC;
    sky.clouds.coverage = coverage;
    sky.clouds.bottomAltitude = 1500.0f;
    sky.clouds.thickness = 300.0f;
    sky.clouds.density = 0.2f;
    sky.clouds.shapeScale = 16.0f;
    sky.clouds.windSpeed = 300.0f;
    return sky;
}

/*-------------------------------------------------------------------------*/

/**
 *  Draws a grey metal roughness square of 4 km at y = 0, lit only by the sun (a directional light of power 1, the scene
 *  ambient black, no sky light), under 'sky' and 'fog' from 'cameraPosition' along 'view' for 'frames' frames. Gives the
 *  scene values (64 x 64 x 4) and the bytes of the frame; optionally per pixel the distance to the ground, the CPU cloud
 *  transmittance (CSkyRenderable::GetCloudTransmittance) at the ground point, the mean of it at the 4 points of the fog
 *  along the ray, and the largest difference of every 16th texel of the cloud shadow map to the CPU at its place.
 */
bool
DrawCloudGround( const char* name, const TDefinition::SSky& sky, const TDefinition::SFog& fog, const Float32 sun[ 3 ],
                 const Ogre::Vector3& cameraPosition, const Ogre::Vector3& view, UInt32 frames,
                 GUCEF::vector< Float32 >& hdr, GUCEF::vector< UInt8 >& bytes, GUCEF::vector< Float32 >* distances = GUCEF_NULL,
                 GUCEF::vector< Float32 >* groundTransmittance = GUCEF_NULL, GUCEF::vector< Float32 >* fogShare = GUCEF_NULL,
                 Float64* mapError = GUCEF_NULL, const char* groundMaterial = CloudGroundMaterial )
{GUCEF_TRACE;

    if ( !Ogre::MaterialManager::getSingleton().resourceExists( CloudGroundMaterial, RenderTestGroup ) &&
         !MakePbrMaterial( CloudGroundMaterial, RenderTestGroup, 0.5f, 1.0f ) )
        return false;
    CLookTestScene scene( ( CORE::CString( "pluginglueOGRE_TestApp/Sky/" ) + name ).C_String() );
    scene.camera->setFarClipDistance( 10000.0f );
    scene.cameraNode->setPosition( cameraPosition );
    LookAlong( scene, view );
    const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
    scene.AddOrientedSquare( groundMaterial, RenderTestGroup, 4000.0f, Ogre::Vector3( cameraPosition.x, 0.0f, cameraPosition.z ),
                             Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, white );
    Ogre::Light* light = scene.AddLight( Ogre::Light::LT_DIRECTIONAL, 1.0f, Ogre::Vector3::ZERO );

    TDefinition definition = SkyLook( sky );
    definition.fog = fog;
    definition.sunNode = light->getParentSceneNode()->getName();
    TLook look;
    look.Enable( TLook::FEATURE_SKY_LIGHT, false );
    CORE::CString problem;
    if ( !look.Create( scene.sceneManager, scene.viewport, definition, RenderTestGroup, problem ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky tests: " << problem );
        return false;
    }
    look.SetSunDirection( sun );
    for ( UInt32 i=0; i<frames; ++i )
        scene.Draw( &look );
    hdr = scene.hdr;
    bytes = scene.pixels;

    const PLUGINGLUE::OGRE::CSkyRenderable* drawnSky = look.GetSky();
    const Ogre::Vector3 camera = scene.camera->getDerivedPosition();
    if ( GUCEF_NULL != distances )
        distances->assign( (size_t) RenderTargetSize * RenderTargetSize, 0.0f );
    if ( GUCEF_NULL != groundTransmittance )
        groundTransmittance->assign( (size_t) RenderTargetSize * RenderTargetSize, 1.0f );
    if ( GUCEF_NULL != fogShare )
        fogShare->assign( (size_t) RenderTargetSize * RenderTargetSize, 1.0f );
    for ( UInt32 y=0; y<RenderTargetSize; ++y )
    {
        for ( UInt32 x=0; x<RenderTargetSize; ++x )
        {
            const Ogre::Vector3 ray = scene.PixelRay( x, y );
            if ( ray.y >= 0.0f )
                continue;
            const Float32 length = -camera.y / ray.y;
            const size_t index = (size_t) y * RenderTargetSize + x;
            if ( GUCEF_NULL != distances )
                (*distances)[ index ] = length;
            if ( GUCEF_NULL == drawnSky )
                continue;
            if ( GUCEF_NULL != groundTransmittance )
            {
                const Ogre::Vector3 ground = camera + ray * length;
                const Float32 point[ 3 ] = { ground.x, ground.y, ground.z };
                (*groundTransmittance)[ index ] = drawnSky->GetCloudTransmittance( point, sun );
            }
            if ( GUCEF_NULL != fogShare )
            {
                Float64 sum = 0.0;
                for ( UInt32 i=0; i<4; ++i )
                {
                    const Ogre::Vector3 along = camera + ray * ( ( (Float32) i + 0.5f ) * 0.25f * length );
                    const Float32 point[ 3 ] = { along.x, along.y, along.z };
                    sum += drawnSky->GetCloudTransmittance( point, sun );
                }
                (*fogShare)[ index ] = (Float32) ( 0.25 * sum );
            }
        }
    }

    if ( GUCEF_NULL != mapError )
    {
        *mapError = -1.0;
        const PLUGINGLUE::OGRE::CCloudShadowMap& map = look.GetCloudShadowMap();
        if ( GUCEF_NULL != drawnSky && map.IsActive() )
        {
            const UInt32 size = PLUGINGLUE::OGRE::CCloudShadowMap::Size;
            GUCEF::vector< Float32 > texels( (size_t) size * size );
            map.GetTexture()->getBuffer()->blitToMemory( Ogre::PixelBox( size, size, 1, Ogre::PF_FLOAT32_R, &texels[ 0 ] ) );
            Float64 largest = 0.0;
            Float64 smallest = 1.0;
            Float64 brightest = 0.0;
            for ( UInt32 z=8; z<size; z += 16 )
            {
                for ( UInt32 x=8; x<size; x += 16 )
                {
                    Float32 place[ 3 ];
                    map.GetTexelPlace( x, z, place );
                    const Float64 cpu = drawnSky->GetCloudTransmittance( place, sun );
                    largest = std::max( largest, ::fabs( (Float64) texels[ (size_t) z * size + x ] - cpu ) );
                    smallest = std::min( smallest, cpu );
                    brightest = std::max( brightest, cpu );
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: cloud shadow " << name << ": map transmittance " << smallest << " .. " << brightest
                << ", largest difference of the map to the CPU " << largest );
            *mapError = largest;
        }
    }
    look.Destroy();
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestCloudShadow( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky: cloud shadow: the map against the CPU cloud transmittance, the sunlit ground under the clouds against the CPU transmittance, coverage 0 draws the frame without clouds, the wind moves the shadow, the fog takes the sun through the clouds from the map" )
        try
        {
            Ogre::Vector3 sunVector( 0.4f, 0.85f, 0.3f );
            sunVector.normalise();
            const Float32 sun[ 3 ] = { sunVector.x, sunVector.y, sunVector.z };
            const Ogre::Vector3 above( 0.0f, 1000.0f, 0.0f );
            const Ogre::Vector3 down( 0.0f, -1.0f, -0.001f );
            const TDefinition::SFog noFog;

            // the ground without clouds and under broken clouds; per pixel cloudy / clear is the transmittance
            TDefinition::SSky clearSky = CloudShadowSky( 0.35f );
            clearSky.clouds.kind = TDefinition::CLOUDS_NONE;
            GUCEF::vector< Float32 > clearHdr, cloudyHdr;
            GUCEF::vector< UInt8 > clearBytes, cloudyBytes;
            GUCEF::vector< Float32 > groundTransmittance;
            Float64 mapError = 0.0;
            ASSERT_TRUE( DrawCloudGround( "ShadowClear", clearSky, noFog, sun, above, down, 2, clearHdr, clearBytes ) );
            ASSERT_TRUE( DrawCloudGround( "ShadowCloudy", CloudShadowSky( 0.35f ), noFog, sun, above, down, 2, cloudyHdr, cloudyBytes,
                                          GUCEF_NULL, &groundTransmittance, GUCEF_NULL, &mapError ) );
            ASSERT_TRUE( mapError >= 0.0 );
            ASSERT_TRUE( mapError < 0.01 );

            Float64 largest = 0.0;
            Float64 smallestT = 1.0;
            Float64 largestT = 0.0;
            Float64 clearMean = 0.0;
            for ( UInt32 i=0; i<RenderTargetSize * RenderTargetSize; ++i )
            {
                const Float64 clear = clearHdr[ i * 4 + 1 ];
                clearMean += clear / ( RenderTargetSize * RenderTargetSize );
                ASSERT_TRUE( clear > 1.0e-3 );
                const Float64 ratio = cloudyHdr[ i * 4 + 1 ] / clear;
                largest = std::max( largest, ::fabs( ratio - groundTransmittance[ i ] ) );
                smallestT = std::min( smallestT, (Float64) groundTransmittance[ i ] );
                largestT = std::max( largestT, (Float64) groundTransmittance[ i ] );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: cloud shadow: ground transmittance " << smallestT << " .. " << largestT
                << ", largest difference of cloudy / clear to the CPU " << largest << ", clear ground " << clearMean );
            ASSERT_TRUE( largestT - smallestT > 0.1 );
            ASSERT_TRUE( largest < 0.02 );

            // the same ground as a graph material of the GUCEF lighting: the sun light takes the cloud shadow as well
            {
                const Float32 grey[ 3 ] = { 0.5f, 0.5f, 0.5f };
                const Float32 tangent[ 3 ] = { 1.0f, 0.0f, 0.0f };
                ASSERT_TRUE( MakeGraphPbrMaterial( "pluginglueOGRE_TestApp/Sky/CloudGroundGraph", RenderTestGroup, "defaultLit", grey, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, tangent ) );
                GUCEF::vector< Float32 > graphClearHdr, graphCloudyHdr;
                GUCEF::vector< UInt8 > graphClearBytes, graphCloudyBytes;
                GUCEF::vector< Float32 > graphTransmittance;
                ASSERT_TRUE( DrawCloudGround( "ShadowGraphClear", clearSky, noFog, sun, above, down, 2, graphClearHdr, graphClearBytes, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL,
                                              "pluginglueOGRE_TestApp/Sky/CloudGroundGraph" ) );
                ASSERT_TRUE( DrawCloudGround( "ShadowGraphCloudy", CloudShadowSky( 0.35f ), noFog, sun, above, down, 2, graphCloudyHdr, graphCloudyBytes, GUCEF_NULL, &graphTransmittance, GUCEF_NULL, GUCEF_NULL,
                                              "pluginglueOGRE_TestApp/Sky/CloudGroundGraph" ) );
                Float64 graphLargest = 0.0, graphSmallestT = 1.0, graphLargestT = 0.0;
                for ( UInt32 i=0; i<RenderTargetSize * RenderTargetSize; ++i )
                {
                    const Float64 clear = graphClearHdr[ i * 4 + 1 ];
                    ASSERT_TRUE( clear > 1.0e-3 );
                    graphLargest = std::max( graphLargest, ::fabs( graphCloudyHdr[ i * 4 + 1 ] / clear - graphTransmittance[ i ] ) );
                    graphSmallestT = std::min( graphSmallestT, (Float64) graphTransmittance[ i ] );
                    graphLargestT = std::max( graphLargestT, (Float64) graphTransmittance[ i ] );
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: cloud shadow: graph material: ground transmittance " << graphSmallestT << " .. " << graphLargestT
                    << ", largest difference of cloudy / clear to the CPU " << graphLargest );
                ASSERT_TRUE( graphLargestT - graphSmallestT > 0.1 );
                ASSERT_TRUE( graphLargest < 0.02 );
            }

            // coverage 0: the frame without clouds, to the byte
            GUCEF::vector< Float32 > noneHdr;
            GUCEF::vector< UInt8 > noneBytes;
            ASSERT_TRUE( DrawCloudGround( "ShadowNone", CloudShadowSky( 0.0f ), noFog, sun, above, down, 2, noneHdr, noneBytes ) );
            ASSERT_TRUE( noneBytes == clearBytes );
            ASSERT_TRUE( noneHdr == clearHdr );

            // the wind of 30 frames moves the shadow, which still follows the CPU
            GUCEF::vector< Float32 > windHdr;
            GUCEF::vector< UInt8 > windBytes;
            GUCEF::vector< Float32 > windTransmittance;
            ASSERT_TRUE( DrawCloudGround( "ShadowWind", CloudShadowSky( 0.35f ), noFog, sun, above, down, 32, windHdr, windBytes,
                                          GUCEF_NULL, &windTransmittance ) );
            Float64 moved = 0.0;
            Float64 windLargest = 0.0;
            for ( UInt32 i=0; i<RenderTargetSize * RenderTargetSize; ++i )
            {
                moved = std::max( moved, (Float64) ::fabs( windHdr[ i * 4 + 1 ] - cloudyHdr[ i * 4 + 1 ] ) );
                windLargest = std::max( windLargest, (Float64) ::fabs( windHdr[ i * 4 + 1 ] / clearHdr[ i * 4 + 1 ] - windTransmittance[ i ] ) );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: cloud shadow: the wind changes the ground by up to " << moved
                << ", largest difference to the CPU after the wind " << windLargest );
            ASSERT_TRUE( moved > 0.05 * clearMean );
            ASSERT_TRUE( windLargest < 0.02 );

            // the fog towards a sun 31 degrees above the horizon, seen 20 degrees down: black fog colour, white directional
            // inscattering of exponent 1, no height falloff; the inscattering takes the mean of the map at 4 points along the ray
            Ogre::Vector3 fogSunVector( 0.75f, 0.5f, 0.3f );
            fogSunVector.normalise();
            const Float32 fogSun[ 3 ] = { fogSunVector.x, fogSunVector.y, fogSunVector.z };
            TDefinition::SFog fog;
            fog.mode = TDefinition::FOGMODE_EXP;
            fog.density = 0.0008f;
            fog.heightFalloff = 0.0f;
            fog.height = 0.0f;
            fog.maxOpacity = 1.0f;
            for ( UInt32 c=0; c<3; ++c )
            {
                fog.colour[ c ] = 0.0f;
                fog.directionalInscattering[ c ] = 1.0f;
            }
            fog.directionalExponent = 1.0f;
            fog.directionalStart = 0.0f;
            const Ogre::Vector3 low( 0.0f, 300.0f, 0.0f );
            Ogre::Vector3 towardsSun( fogSun[ 0 ], 0.0f, fogSun[ 2 ] );
            towardsSun.normalise();
            towardsSun = towardsSun * ::cos( Ogre::Math::PI / 9.0f ) - Ogre::Vector3::UNIT_Y * ::sin( Ogre::Math::PI / 9.0f );
            GUCEF::vector< Float32 > litHdr, fogHdr, distances, fogShare;
            GUCEF::vector< UInt8 > litBytes, fogBytes;
            ASSERT_TRUE( DrawCloudGround( "ShadowFogLit", CloudShadowSky( 0.35f ), noFog, fogSun, low, towardsSun, 2, litHdr, litBytes ) );
            ASSERT_TRUE( DrawCloudGround( "ShadowFog", CloudShadowSky( 0.35f ), fog, fogSun, low, towardsSun, 2, fogHdr, fogBytes,
                                          &distances, GUCEF_NULL, &fogShare ) );
            CLookTestScene rays( "pluginglueOGRE_TestApp/Sky/ShadowFogRays" );
            LookAlong( rays, towardsSun );
            Float64 fogLargest = 0.0;
            Float64 smallestShare = 1.0;
            Float64 largestShare = 0.0;
            UInt32 fogPixels = 0;
            for ( UInt32 y=0; y<RenderTargetSize; ++y )
            {
                for ( UInt32 x=0; x<RenderTargetSize; ++x )
                {
                    const size_t index = (size_t) y * RenderTargetSize + x;
                    if ( distances[ index ] <= 0.0f || distances[ index ] > 1900.0f )
                        continue;
                    const Ogre::Vector3 ray = rays.PixelRay( x, y );
                    const Float64 lobe = std::max( 0.0, (Float64) ray.dotProduct( fogSunVector ) );
                    const Float64 transmittance = ::exp( -(Float64) fog.density * distances[ index ] );
                    const Float64 expected = litHdr[ index * 4 + 1 ] * transmittance + lobe * ( 1.0 - transmittance ) * fogShare[ index ];
                    const Float64 error = ::fabs( fogHdr[ index * 4 + 1 ] - expected ) / std::max( expected, 1.0e-3 );
                    if ( error > fogLargest )
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: cloud shadow: fog pixel " << x << "," << y << " distance " << distances[ index ] << " lit " << litHdr[ index * 4 + 1 ]
                            << " lobe " << lobe << " share " << fogShare[ index ] << " expected " << expected << " drawn " << fogHdr[ index * 4 + 1 ] );
                    fogLargest = std::max( fogLargest, error );
                    smallestShare = std::min( smallestShare, (Float64) fogShare[ index ] );
                    largestShare = std::max( largestShare, (Float64) fogShare[ index ] );
                    ++fogPixels;
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: cloud shadow: fog over " << fogPixels << " pixels, sun share along the rays " << smallestShare
                << " .. " << largestShare << ", largest relative difference to the CPU " << fogLargest );
            ASSERT_TRUE( fogPixels > 1000 );
            ASSERT_TRUE( fogLargest < 0.03 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Sky tests: " << e.getFullDescription() );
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

void
PerformSkyRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.SkyRender" );

    TestTransmittanceTable();
    TestAtmosphereSky();
    TestAerialPerspective();
    TestTextureAndGradientSkies();
    TestSkyLightCapture();
    TestClouds();
    TestCloudShadow();
    TestSkyLightAmbient();
    TestSkyLightReflection();
    TestSkyLightClearCoat();
    TestSkyLightPanoramaLayers();
    TestSkyLightUnlit();
    TestSkyLightCubeAndRecapture();
}

/*-------------------------------------------------------------------------*/
