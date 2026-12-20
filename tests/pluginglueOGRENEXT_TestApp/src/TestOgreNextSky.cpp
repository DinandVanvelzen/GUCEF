/*
 *  pluginglueOGRENEXT_TestApp: tests of the sky of a look: atmosphere, clouds and the light of the sky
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
#include <OgreHlmsUnlitDatablock.h>
#include <OgreImage2.h>
#include <OgreItem.h>
#include <OgreRenderSystem.h>
#include <OgreResourceTransition.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTextureGpu.h>
#include <OgreTextureGpuManager.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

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

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_MATERIAL_CATMOSPHEREMODEL_H
#include "gucefMATERIAL_CAtmosphereModel.h"
#define GUCEF_MATERIAL_CATMOSPHEREMODEL_H
#endif /* GUCEF_MATERIAL_CATMOSPHEREMODEL_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#include "gucefMATERIAL_CBakedLightingDefinition.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDLIGHTING_H
#include "pluginglueOGRENEXT_COgreNextBakedLighting.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDLIGHTING_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDLIGHTING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H
#include "pluginglueOGRENEXT_COgreNextHlmsUnlit.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#include "pluginglueOGRENEXT_COgreNextMaterialExtension.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H
#include "pluginglueOGRENEXT_COgreNextRuntimeVirtualTexture.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#include "pluginglueOGRENEXT_COgreNextSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H ? */

#include "TestOgreNextEffects.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextSky.h"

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

typedef MATERIAL::CAtmosphereModel          TModel;
typedef MATERIAL::CBakedLightingDefinition  TBakeDefinition;
typedef MATERIAL::CCloudField               TClouds;
typedef PLUGINGLUE::OGRENEXT::COgreNextBakedLighting    TBakedLighting;
typedef PLUGINGLUE::OGRENEXT::COgreNextCloudShadow      TCloudShadow;
typedef PLUGINGLUE::OGRENEXT::COgreNextSceneLook        TLook;
typedef PLUGINGLUE::OGRENEXT::COgreNextRuntimeVirtualTexture    TVirtualTexture;
typedef PLUGINGLUE::OGRENEXT::COgreNextSkyAtmosphere    TAtmosphere;
typedef PLUGINGLUE::OGRENEXT::COgreNextSkyLight         TSkyLight;
typedef MATERIAL::CSceneLookDefinition      TDefinition;
typedef Ogre::Vector3                                   TVector;

const char* const WhiteDatablock = "pluginglueOGRENEXT_TestApp/SkyWhite";
const char* const MirrorDatablock = "pluginglueOGRENEXT_TestApp/SkyMirror";
const char* const GroundDatablock = "pluginglueOGRENEXT_TestApp/SkyGround";
const char* const CoverDatablock = "pluginglueOGRENEXT_TestApp/SkyCover";

/*-------------------------------------------------------------------------*/

/** A look with a sky that shows the linear colours of the scene, and with the node "SkySun" as its sun */
TDefinition
MakeDefinition( const char* kind )
{GUCEF_TRACE;

    TDefinition definition;
    definition.sky.kind = kind;
    definition.sky.starsBrightness = 0.0f;
    definition.sunNode = "SkySun";
    return definition;
}

/*-------------------------------------------------------------------------*/

Ogre::Light*
AddSun( CLookTestScene& test, const TVector& towards, Ogre::Real power )
{GUCEF_TRACE;

    Ogre::Light* sun = test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, -towards, power );
    sun->getParentSceneNode()->setName( "SkySun" );
    return sun;
}

/*-------------------------------------------------------------------------*/

bool
CreateLook( CLookTestScene& test, const TDefinition& definition )
{GUCEF_TRACE;

    if ( !test.Create( definition, CContentGroup::GetName() ) )
        return false;
    test.look.Enable( TLook::FEATURE_TONEMAP, false );
    return true;
}

/*-------------------------------------------------------------------------*/

void
SetColour( Float32 colour[ 3 ], Float32 r, Float32 g, Float32 b )
{GUCEF_TRACE;

    colour[ 0 ] = r;
    colour[ 1 ] = g;
    colour[ 2 ] = b;
}

/*-------------------------------------------------------------------------*/

/** Whether a value of the GPU is that of the CPU; the log says what it is when not */
bool
IsNear( const char* what, Float32 gpu, Float32 cpu, Float32 relative, Float32 absolute )
{GUCEF_TRACE;

    if ( fabsf( gpu - cpu ) <= absolute + relative * fabsf( cpu ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests: " << what << " is " << gpu << ", expected " << cpu );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
IsNear( const char* what, const Ogre::ColourValue& gpu, const Float32 cpu[ 3 ], Float32 relative, Float32 absolute )
{GUCEF_TRACE;

    return IsNear( what, gpu.r, cpu[ 0 ], relative, absolute ) && IsNear( what, gpu.g, cpu[ 1 ], relative, absolute ) && IsNear( what, gpu.b, cpu[ 2 ], relative, absolute );
}

/*-------------------------------------------------------------------------*/

/** The levels of a render texture that materials read. Vulkan leaves it as a render target, so it is made readable again */
void
ReadTexture( Ogre::TextureGpu* texture, Ogre::uint8 lastLevel, Ogre::Image2& image )
{GUCEF_TRACE;

    image.convertFromTexture( texture, 0, lastLevel );
    Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
    Ogre::ResourceTransitionArray transitions;
    renderSystem->getBarrierSolver().resolveTransition( transitions, texture, Ogre::ResourceLayout::Texture, Ogre::ResourceAccess::Read, 1u << Ogre::PixelShader );
    renderSystem->executeResourceTransition( transitions );
}

/*-------------------------------------------------------------------------*/

/** The linear value of a channel of a pixel */
Float32
Linear( const CLookTestScene& test, Ogre::Real x, Ogre::Real y, UInt32 channel )
{GUCEF_TRACE;

    return MATH::SrgbToLinear< Float32 >( (Float32) test.Byte( x, y, channel ) / 255.0f );
}

/*-------------------------------------------------------------------------*/

/** The gradient sky without a sun disc */
void
Gradient( const TDefinition::SSky& sky, const TVector& direction, Float32 colour[ 3 ] )
{GUCEF_TRACE;

    Float32 part = fabsf( direction.y ) * sky.horizonFalloff;
    part = part > 1.0f ? 1.0f : part;
    const Float32* end = direction.y >= 0.0f ? sky.zenithColour : sky.groundColour;
    for ( UInt32 c=0; c<3; ++c )
        colour[ c ] = ( sky.horizonColour[ c ] * ( 1.0f - part ) + end[ c ] * part ) * sky.intensity;
}

/*-------------------------------------------------------------------------*/

#define END_OF_RENDERER_TESTCASE    \
        catch ( const Ogre::Exception& e )      \
        {                                       \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Sky tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
            ERRORHERE;                          \
        }                                       \
        catch ( ... )                           \
        {                                       \
            ERRORHERE;                          \
        }                                       \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------*/

void
TestAtmosphere( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky: the tables of the atmosphere against MATERIAL::CAtmosphereModel, when they are drawn again, and the light and the ambient light are as before after the look" )
        try
        {
            CContentGroup group;
            CLookTestScene test;
            const TVector towards = TVector( 0.93969262f, 0.34202014f, 0.0f );
            Ogre::Light* sun = AddSun( test, towards, 2.0f );
            sun->setDiffuseColour( 1.0f, 0.9f, 0.8f );
            test.scene.GetSceneManager()->setAmbientLight( Ogre::ColourValue( 0.1f, 0.2f, 0.3f ), Ogre::ColourValue( 0.3f, 0.2f, 0.1f ), TVector::UNIT_Y );
            TDefinition definition = MakeDefinition( "atmosphere" );
            definition.sky.ambientFromSky = true;
            const TDefinition::SSky& sky = definition.sky;
            ASSERT_TRUE( CreateLook( test, definition ) );
            test.Draw();
            const TAtmosphere& atmosphere = test.look.GetSkyAtmosphere();
            ASSERT_TRUE( atmosphere.IsCreated() && test.look.GetSky().IsCreated() && test.look.GetSkyLight().IsCreated() );
            CORE::CString problem;
            Ogre::Image2 table;
            Float32 expected[ 3 ];

            ReadTexture( atmosphere.GetTable( TAtmosphere::TABLE_TRANSMITTANCE ), 0, table );
            ASSERT_TRUE( 256 == table.getWidth() && 64 == table.getHeight() );
            const Float64 bottom = sky.groundSphereRadius / 1000.0, top = ( sky.groundSphereRadius + sky.atmosphereHeight ) / 1000.0, reach = sqrt( top * top - bottom * bottom );
            for ( UInt32 j=0; j<64; j+=9 )
            {
                for ( UInt32 i=0; i<255; i+=17 )
                {
                    const Float64 rho = reach * j / 63.0, r = sqrt( rho * rho + bottom * bottom ), dMin = top - r;
                    const Float64 d = dMin + ( rho + reach - dMin ) * i / 255.0;
                    Float64 mu = d > 0.0 ? ( reach * reach - rho * rho - d * d ) / ( 2.0 * r * d ) : 1.0;
                    mu = mu < -1.0 ? -1.0 : ( mu > 1.0 ? 1.0 : mu );
                    ASSERT_TRUE( TModel::Transmittance( sky, (Float32) ( ( r - bottom ) * 1000.0 ), (Float32) asin( mu ), expected, problem ) );
                    ASSERT_TRUE( IsNear( "the transmittance", table.getColourAt( i, j, 0 ), expected, 0.01f, 0.004f ) );
                }
            }

            ReadTexture( atmosphere.GetTable( TAtmosphere::TABLE_MULTI_SCATTERING ), 0, table );
            ASSERT_TRUE( 32 == table.getWidth() && 32 == table.getHeight() );
            for ( UInt32 j=0; j<32; j+=5 )
            {
                for ( UInt32 i=0; i<32; i+=5 )
                {
                    const Float32 height = 0 == j ? 1.0f : (Float32) j / 31.0f * sky.atmosphereHeight;      // the shader keeps 1 metre above the ground
                    ASSERT_TRUE( TModel::MultipleScattering( sky, height, (Float32) i / 31.0f * 2.0f - 1.0f, expected, problem ) );
                    ASSERT_TRUE( IsNear( "the multiple scattering", table.getColourAt( i, j, 0 ), expected, 0.02f, 2.0e-6f ) );
                }
            }

            // the light of the sun behind the atmosphere
            const Float32 above[ 3 ] = { 1.0f, 0.9f, 0.8f };
            ASSERT_TRUE( TModel::SunColour( sky, 0.0f, asinf( towards.y ), above, expected, problem ) );
            ASSERT_TRUE( IsNear( "the light of the sun", sun->getDiffuseColour(), expected, 0.001f, 0.0f ) && sun->getDiffuseColour().b < 0.8f );

            const UInt32 drawn = atmosphere.GetDrawCount();
            test.Draw( 0.1f );
            test.scene.GetCamera()->setPosition( 5.0f, 0.3f, 6.0f );
            test.Draw( 0.1f );
            ASSERT_TRUE( drawn == atmosphere.GetDrawCount() );
            test.scene.GetCamera()->setPosition( 5.0f, 3.0f, 6.0f );
            test.Draw( 0.1f );
            ASSERT_TRUE( drawn + 1 == atmosphere.GetDrawCount() );
            sun->setDirection( TVector( 0.0f, -1.0f, 0.1f ).normalisedCopy() );
            test.Draw( 0.1f );
            ASSERT_TRUE( drawn + 2 == atmosphere.GetDrawCount() );

            test.look.Destroy();
            ASSERT_TRUE( Ogre::ColourValue( 1.0f, 0.9f, 0.8f ) == sun->getDiffuseColour() );
            ASSERT_TRUE( Ogre::ColourValue( 0.1f, 0.2f, 0.3f ) == test.scene.GetSceneManager()->getAmbientLightUpperHemisphere() );
            ASSERT_TRUE( Ogre::ColourValue( 0.3f, 0.2f, 0.1f ) == test.scene.GetSceneManager()->getAmbientLightLowerHemisphere() );
            ASSERT_TRUE( !test.look.GetSkyAtmosphere().IsCreated() && !test.look.GetSky().IsCreated() && !test.look.GetSkyLight().IsCreated() );
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Sky: the atmosphere in the picture against MATERIAL::CAtmosphereModel::SkyLuminance, with the sun disc, behind opaque and transparent objects, and the scene without it" )
        try
        {
            CContentGroup group;
            CLookTestScene test;
            TVector towards( 0.93969262f, 0.34202014f, 0.0f );
            Ogre::Light* sun = AddSun( test, towards, 4.0f );
            TDefinition definition = MakeDefinition( "atmosphere" );
            test.scene.GetCamera()->setPosition( 0.0f, 0.0f, 6.0f );
            ASSERT_TRUE( CreateLook( test, definition ) );
            CORE::CString problem;
            const Ogre::Radian pitches[ 2 ] = { Ogre::Radian( 0.6f ), Ogre::Radian( 0.25f ) };
            for ( UInt32 view=0; view<2; ++view )
            {
                test.scene.GetCamera()->setOrientation( Ogre::Quaternion( Ogre::Radian( 0 == view ? 0.0f : -0.5f ), TVector::UNIT_Y ) * Ogre::Quaternion( pitches[ view ], TVector::UNIT_X ) );
                test.Draw();
                for ( UInt32 point=0; point<9; ++point )
                {
                    const Ogre::Real x = -2.0f + 2.0f * (Ogre::Real) ( point % 3 ), y = -2.0f + 2.0f * (Ogre::Real) ( point / 3 );
                    const TVector ray = test.GetRay( x, y );
                    if ( ray.y < 0.02f )
                        continue;       // the ground
                    const Float32 direction[ 3 ] = { ray.x, ray.y, ray.z }, toSun[ 3 ] = { towards.x, towards.y, towards.z };
                    Float32 expected[ 3 ];
                    ASSERT_TRUE( TModel::SkyLuminance( definition.sky, 0.0f, direction, toSun, 0.0f, 64, expected, GUCEF_NULL, problem ) );
                    for ( UInt32 c=0; c<3; ++c )
                        expected[ c ] *= 4.0f;
                    ASSERT_TRUE( test.Is( x, y, expected, 2 ) );
                }
            }

            // the disc of the sun in the middle of the picture
            const TVector middle = test.GetRay( 0.0f, 0.0f );
            const Int32 before = test.Byte( 0.0f, 0.0f, 0 );
            sun->setDirection( -middle );
            sun->setPowerScale( 0.01f );
            test.Draw();
            ASSERT_TRUE( before < 255 && 255 == test.Byte( 0.0f, 0.0f, 0 ) && test.Byte( 0.5f, 0.5f, 0 ) < 60 );
            sun->setDirection( -towards );
            sun->setPowerScale( 4.0f );

            // in front of it: an opaque square, and one that lets half of the sky through
            Ogre::Camera* camera = test.scene.GetCamera();
            camera->setOrientation( Ogre::Quaternion( pitches[ 0 ], TVector::UNIT_X ) );
            test.Draw();
            Float32 behind[ 3 ], half[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
                behind[ c ] = Linear( test, 1.0f, 0.0f, c );
            Ogre::Item* items[ 2 ] = { test.AddLamp( TVector( 0.5f, 0.1f, 0.0f ), 0.0f, 0.0f, 0.8f ), test.AddLamp( TVector( 0.5f, 0.1f, 0.0f ), 0.0f, 0.0f, 0.8f ) };
            static_cast< Ogre::HlmsPbsDatablock* >( items[ 1 ]->getSubItem( 0 )->getDatablock() )->setTransparency( 0.5f, Ogre::HlmsPbsDatablock::Fade );
            for ( UInt32 i=0; i<2; ++i )
            {
                Ogre::SceneNode* node = items[ i ]->getParentSceneNode();
                node->setOrientation( camera->getDerivedOrientation() );
                node->setPosition( camera->getDerivedPosition() + camera->getDerivedOrientation() * TVector( -1.0f + 2.0f * (Ogre::Real) i, 0.0f, -6.0f ) );
            }
            const Float32 lamp[ 3 ] = { 0.5f, 0.1f, 0.0f };
            for ( UInt32 c=0; c<3; ++c )
                half[ c ] = 0.5f * ( lamp[ c ] + behind[ c ] );
            test.look.Enable( TLook::FEATURE_AERIAL_PERSPECTIVE, false );
            test.Draw();
            ASSERT_TRUE( test.Is( -1.0f, 0.0f, lamp, 1 ) && test.Is( 1.0f, 0.0f, half, 2 ) );
            // the workspace of the scene itself has the materials without the look; the sky is an object of the scene
            test.look.Enable( TLook::FEATURE_SKY, false );
            test.Draw();
            const Float32 black[ 3 ] = { 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( test.Is( 0.0f, 2.0f, black, 0 ) && test.Is( -1.0f, 0.0f, lamp, 1 ) );
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Sky: the aerial perspective on a wall far away is what MATERIAL::CAtmosphereModel has along the ray, with its start and its scale, and is off with its switch" )
        try
        {
            CContentGroup group;
            CLookTestScene test;
            const TVector towards = TVector( 0.6f, 0.5f, -0.4f ).normalisedCopy();
            AddSun( test, towards, 12.0f );
            const TVector colour( 0.3f, 0.2f, 0.1f );
            Ogre::Item* wall = test.AddLamp( colour, 0.0f, 0.0f, 1.0f );
            test.scene.GetCamera()->setPosition( 0.0f, 500.0f, 0.0f );
            test.scene.GetCamera()->setFarClipDistance( 60000.0f );
            CORE::CString problem;
            for ( UInt32 variant=0; variant<4; ++variant )
            {
                const Ogre::Real distance = 0 == variant ? 500.0f : ( 1 == variant ? 2600.0f : 9000.0f );
                TDefinition definition = MakeDefinition( "atmosphere" );
                definition.sky.aerialPerspectiveStart = 2 == variant ? 3000.0f : 0.0f;
                definition.sky.aerialPerspectiveScale = 2 == variant ? 1.5f : 1.0f;
                wall->getParentSceneNode()->setPosition( 0.0f, 500.0f, -distance );
                wall->getParentSceneNode()->setScale( distance, distance, 1.0f );
                ASSERT_TRUE( CreateLook( test, definition ) );
                test.look.Enable( TLook::FEATURE_AERIAL_PERSPECTIVE, 3 != variant );
                test.Draw();
                for ( UInt32 point=0; point<5; ++point )
                {
                    const Ogre::Real x = 0 == point ? 0.0f : ( point & 1 ? -1.8f : 1.8f ), y = 0 == point ? 0.0f : ( point & 2 ? -1.8f : 1.8f );
                    const TVector ray = test.GetRay( x, y );
                    const Float32 direction[ 3 ] = { ray.x, ray.y, ray.z }, toSun[ 3 ] = { towards.x, towards.y, towards.z };
                    const Float32 length = ( distance / -ray.z - definition.sky.aerialPerspectiveStart ) * definition.sky.aerialPerspectiveScale;
                    Float32 expected[ 3 ], transmittance[ 3 ];
                    ASSERT_TRUE( TModel::SkyLuminance( definition.sky, 500.0f, direction, toSun, length, 64, expected, transmittance, problem ) );
                    // the table has the mean of the transmittance over the colours
                    const Float32 mean = ( transmittance[ 0 ] + transmittance[ 1 ] + transmittance[ 2 ] ) / 3.0f;
                    for ( UInt32 c=0; c<3; ++c )
                        expected[ c ] = 3 == variant ? colour[ c ] : expected[ c ] * 12.0f + colour[ c ] * mean;
                    if ( !test.Is( x, y, expected, 3 ) )
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests on " << renderer << ": aerial perspective variant " << variant );
                        ERRORHERE;
                    }
                }
            }
        }
        END_OF_RENDERER_TESTCASE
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

void
TestKinds( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky: the gradient by its formula, the faces of a cube and its rotation, the places of a panorama, the ground of the Unity sky, and a texture that is not there" )
        try
        {
            CContentGroup group;
            const Ogre::ColourValue faces[ 6 ] = { Ogre::ColourValue( 0.8f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.8f, 0.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.8f ),
                                                   Ogre::ColourValue( 0.8f, 0.8f, 0.0f ), Ogre::ColourValue( 0.0f, 0.8f, 0.8f ), Ogre::ColourValue( 0.8f, 0.0f, 0.8f ) };
            group.AddCube( "faces.oitd", faces );
            group.AddPage( "panorama.oitd", 64, Ogre::ColourValue( 0.0f, 0.0f, 0.2f, 1.0f ), Ogre::ColourValue( 0.01f, 0.0f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.01f, 0.0f, 0.0f ) );
            CLookTestScene test;
            Ogre::Camera* camera = test.scene.GetCamera();

            TDefinition definition = MakeDefinition( "gradient" );
            definition.sky.horizonFalloff = 2.0f;
            definition.sky.intensity = 0.8f;
            definition.sky.clouds.kind = TDefinition::CLOUDS_NONE;
            SetColour( definition.sky.groundColour, 0.4f, 0.3f, 0.05f );
            ASSERT_TRUE( CreateLook( test, definition ) );
            for ( UInt32 view=0; view<3; ++view )
            {
                camera->setOrientation( Ogre::Quaternion( Ogre::Radian( (Ogre::Real) view ), TVector::UNIT_Y ) * Ogre::Quaternion( Ogre::Radian( -0.5f + 0.5f * (Ogre::Real) view ), TVector::UNIT_X ) );
                test.Draw();
                for ( UInt32 point=0; point<9; ++point )
                {
                    const Ogre::Real x = -2.0f + 2.0f * (Ogre::Real) ( point % 3 ), y = -2.0f + 2.0f * (Ogre::Real) ( point / 3 );
                    Float32 expected[ 3 ];
                    Gradient( definition.sky, test.GetRay( x, y ), expected );
                    ASSERT_TRUE( test.Is( x, y, expected, 1 ) );
                }
            }

            // the camera looks along +X, -X, +Y, -Y, +Z and -Z
            const Ogre::Quaternion turns[ 6 ] = { Ogre::Quaternion( Ogre::Degree( -90.0f ), TVector::UNIT_Y ), Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_Y ), Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_X ),
                                                  Ogre::Quaternion( Ogre::Degree( -90.0f ), TVector::UNIT_X ), Ogre::Quaternion( Ogre::Degree( 180.0f ), TVector::UNIT_Y ), Ogre::Quaternion::IDENTITY };
            definition = MakeDefinition( "cubemap" );
            definition.sky.texture = "faces.oitd";
            definition.sky.intensity = 0.5f;
            for ( UInt32 rotated=0; rotated<2; ++rotated )
            {
                definition.sky.textureRotation = 0 == rotated ? 0.0f : 1.57079633f;
                ASSERT_TRUE( CreateLook( test, definition ) );
                ASSERT_TRUE( test.look.GetSky().IsCreated() );
                for ( UInt32 f=0; f<6; ++f )
                {
                    camera->setOrientation( turns[ f ] );
                    test.Draw();
                    // the texture turns from -Z to -X, so +X shows the face of -Z
                    const UInt32 turned[ 6 ] = { 5, 4, 2, 3, 0, 1 };
                    const Ogre::ColourValue& face = faces[ 0 == rotated ? f : turned[ f ] ];
                    const Float32 expected[ 3 ] = { 0.5f * face.r, 0.5f * face.g, 0.5f * face.b };
                    if ( !test.Is( 0.0f, 0.0f, expected, 1 ) )
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests on " << renderer << ": face " << f << ", turned " << rotated );
                        ERRORHERE;
                    }
                }
            }

            // the same from a file with BC6H, whose values are linear and go beyond 1
            const Float32 lights[ 6 ][ 3 ] = { { 8.0f, 0.5f, 0.25f }, { 0.125f, 1.0f, 0.0f }, { 0.0f, 0.0f, 6.0f }, { 1.0f, 2.0f, 4.0f }, { 0.5f, 0.5f, 0.5f }, { 0.02f, 0.2f, 2.0f } };
            CORE::CDynamicBuffer file;
            ASSERT_TRUE( MakeCompressedCube( lights, file ) );
            group.AddFile( "faces.cube.dds", file );
            definition = MakeDefinition( "cubemap" );
            definition.sky.texture = "faces.cube.dds";
            definition.sky.intensity = 0.1f;
            ASSERT_TRUE( CreateLook( test, definition ) );
            for ( UInt32 f=0; f<6; ++f )
            {
                camera->setOrientation( turns[ f ] );
                test.Draw();
                const Float32 expected[ 3 ] = { 0.1f * lights[ f ][ 0 ], 0.1f * lights[ f ][ 1 ], 0.1f * lights[ f ][ 2 ] };
                ASSERT_TRUE( test.Is( 0.0f, 0.0f, expected, 1 ) );
            }

            definition = MakeDefinition( "equirect" );
            definition.sky.texture = "panorama.oitd";
            ASSERT_TRUE( CreateLook( test, definition ) );
            for ( UInt32 view=0; view<4; ++view )
            {
                camera->setOrientation( Ogre::Quaternion( Ogre::Radian( -1.2f + 0.8f * (Ogre::Real) view ), TVector::UNIT_Y ) * Ogre::Quaternion( Ogre::Radian( -0.6f + 0.4f * (Ogre::Real) view ), TVector::UNIT_X ) );
                test.Draw();
                const TVector ray = test.GetRay( 1.0f, 1.0f );
                const Float32 u = 0.5f + atan2f( ray.x, -ray.z ) / 6.28318531f, v = acosf( ray.y ) / 3.14159265f;
                const Float32 expected[ 3 ] = { 0.01f * ( u * 64.0f - 0.5f ), 0.01f * ( v * 64.0f - 0.5f ), 0.2f };
                ASSERT_TRUE( test.Is( 1.0f, 1.0f, expected, 1 ) );
            }

            definition = MakeDefinition( "unityProcedural" );
            ASSERT_TRUE( CreateLook( test, definition ) );
            camera->setOrientation( turns[ 3 ] );
            test.Draw();
            Float32 ground[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
                ground[ c ] = definition.sky.unityGroundColour[ c ] * definition.sky.unityProcedural[ 3 ];
            ASSERT_TRUE( test.Is( 0.0f, 0.0f, ground, 1 ) );
            camera->setOrientation( turns[ 2 ] );
            test.Draw();
            ASSERT_TRUE( test.Byte( 0.0f, 0.0f, 2 ) > test.Byte( 0.0f, 0.0f, 0 ) + 20 );

            // the look stays without the sky
            definition = MakeDefinition( "cubemap" );
            definition.sky.texture = "missing.oitd";
            definition.sky.ambientFromSky = true;
            ASSERT_TRUE( CreateLook( test, definition ) );
            test.Draw();
            ASSERT_TRUE( !test.look.GetSky().IsCreated() && !test.look.GetSkyLight().IsCreated() && 0 == test.Byte( 0.0f, 0.0f, 2 ) );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** Clouds that let a part of the sun through */
void
SetClouds( TDefinition::SCloudLayer& clouds, Float32 coverage )
{GUCEF_TRACE;

    clouds.kind = TDefinition::CLOUDS_VOLUMETRIC;
    clouds.coverage = coverage;
    clouds.bottomAltitude = 1500.0f;
    clouds.thickness = 300.0f;
    clouds.density = 0.2f;
    clouds.shapeScale = 16.0f;
    clouds.windSpeed = 300.0f;
}

/*-------------------------------------------------------------------------*/

void
TestClouds( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky: the map of the cloud shadow and the ground below it against MATERIAL::CCloudField, other lights without it, the wind, no clouds, and the clouds in the sky and on the glow of the fog" )
        try
        {
            CContentGroup group;
            CLookTestScene test;
            const TVector towards = TVector( 0.5f, 0.8f, 0.3f ).normalisedCopy();
            Ogre::Light* sun = AddSun( test, towards, 3.0f );
            MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
            Ogre::Item* ground = test.scene.AddItem( WhiteDatablock, TVector::ZERO, 8000.0f );
            ground->getParentSceneNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), TVector::UNIT_X ) );
            Ogre::Camera* camera = test.scene.GetCamera();
            camera->setPosition( 0.0f, 1200.0f, 0.0f );
            camera->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), TVector::UNIT_X ) );
            camera->setNearClipDistance( 1.0f );
            camera->setFarClipDistance( 20000.0f );
            TDefinition definition = MakeDefinition( "gradient" );
            SetClouds( definition.sky.clouds, 0.35f );

            ASSERT_TRUE( CreateLook( test, definition ) );
            test.look.Enable( TLook::FEATURE_CLOUDS, false );
            test.Draw();
            Float32 clear[ 81 ];
            for ( UInt32 i=0; i<81; ++i )
                clear[ i ] = Linear( test, -2.2f + 0.55f * (Ogre::Real) ( i % 9 ), -2.2f + 0.55f * (Ogre::Real) ( i / 9 ), 1 );
            // the diffuse term of the HLMS for the roughness 1 takes about two thirds of the light
            const Float32 rough = clear[ 40 ] * 3.14159265f / ( 3.0f * towards.y );
            ASSERT_TRUE( rough > 0.6f && rough < 0.75f );

            test.look.Enable( TLook::FEATURE_CLOUDS, true );
            const TCloudShadow& shadow = test.look.GetCloudShadow();
            ASSERT_TRUE( shadow.IsCreated() );
            const Float32 toSun[ 3 ] = { towards.x, towards.y, towards.z };
            for ( UInt32 time=0; time<2; ++time )
            {
                test.Draw( 0 == time ? 0.0f : 4.0f );
                TClouds clouds;
                CORE::CString problem;
                ASSERT_TRUE( clouds.SetClouds( definition.sky.clouds, definition.sky.groundSphereRadius, problem ) );
                clouds.SetTime( 0 == time ? 0.0f : 4.0f );
                const Float32 eye[ 3 ] = { 0.0f, 1200.0f, 0.0f };
                clouds.SetCameraPosition( eye );
                Float32 darkest = 1.0f, brightest = 0.0f, largest = 0.0f;
                for ( UInt32 i=0; i<81; ++i )
                {
                    const Ogre::Real x = -2.2f + 0.55f * (Ogre::Real) ( i % 9 ), y = -2.2f + 0.55f * (Ogre::Real) ( i / 9 );
                    const TVector ray = test.GetRay( x, y );
                    const Float32 place[ 3 ] = { ray.x * 1200.0f / -ray.y, 0.0f, ray.z * 1200.0f / -ray.y };
                    const Float32 expected = clouds.GetTransmittance( place, toSun ), shown = Linear( test, x, y, 1 ) / clear[ i ];
                    darkest = expected < darkest ? expected : darkest;
                    brightest = expected > brightest ? expected : brightest;
                    largest = fabsf( expected - shown ) > largest ? fabsf( expected - shown ) : largest;
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests on " << renderer << ": the clouds let " << darkest << " to " << brightest << " through, the largest difference of the ground is " << largest );
                ASSERT_TRUE( brightest - darkest > 0.05f && largest < 0.03f );

                Ogre::Image2 map;
                ReadTexture( shadow.GetMap(), 0, map );
                Float32 centre[ 2 ];
                shadow.GetCentre( centre );
                for ( UInt32 i=0; i<64; ++i )
                {
                    const UInt32 column = 8 + 64 * ( i % 8 ), row = 8 + 64 * ( i / 8 );
                    const Float32 texel = TCloudShadow::DefaultExtent / (Float32) TCloudShadow::Size;
                    const Float32 place[ 3 ] = { centre[ 0 ] + ( (Float32) column + 0.5f ) * texel - 0.5f * TCloudShadow::DefaultExtent, 1500.0f, centre[ 1 ] + ( (Float32) row + 0.5f ) * texel - 0.5f * TCloudShadow::DefaultExtent };
                    ASSERT_TRUE( IsNear( "the map of the clouds", map.getColourAt( column, row, 0 ).r, clouds.GetTransmittance( place, toSun ), 0.0f, 0.02f ) );
                }
            }

            // a second light is not that sun: its part stays
            const Float32 shaded = Linear( test, 0.0f, 0.0f, 1 );
            Ogre::Light* other = test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 0.0f, -1.0f, 0.0f ), 0.5f );
            test.Draw();
            ASSERT_TRUE( IsNear( "the ground below two lights", Linear( test, 0.0f, 0.0f, 1 ), shaded + rough * 0.5f / 3.14159265f, 0.05f, 0.01f ) );
            other->setVisible( false );

            // clouds that cover all and let nothing through
            definition.sky.clouds.coverage = 1.0f;
            definition.sky.clouds.thickness = 3000.0f;
            definition.sky.clouds.density = 2.0f;
            ASSERT_TRUE( CreateLook( test, definition ) );
            test.Draw();
            ASSERT_TRUE( Linear( test, 0.0f, 0.0f, 1 ) < 0.02f );
            camera->setOrientation( Ogre::Quaternion( Ogre::Degree( 80.0f ), TVector::UNIT_X ) );
            test.Draw();
            const Int32 grey = abs( test.Byte( 0.0f, 0.0f, 0 ) - test.Byte( 0.0f, 0.0f, 2 ) );
            test.look.Enable( TLook::FEATURE_CLOUDS, false );
            test.Draw();
            const Int32 blue = abs( test.Byte( 0.0f, 0.0f, 0 ) - test.Byte( 0.0f, 0.0f, 2 ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests on " << renderer << ": red and blue of the zenith differ by " << grey << " below the clouds and by " << blue << " without them" );
            ASSERT_TRUE( grey * 4 < blue );

            // the glow of the fog around the sun goes behind them
            sun->setPowerScale( 0.0f );
            const TVector low = TVector( 0.1f, 0.4f, -1.0f ).normalisedCopy();
            sun->setDirection( -low );
            camera->setPosition( 0.0f, 100.0f, 0.0f );
            camera->setOrientation( Ogre::Quaternion( Ogre::Degree( -10.0f ), TVector::UNIT_X ) );
            definition.fog.mode = TDefinition::FOGMODE_EXP;
            definition.fog.density = 0.001f;
            definition.fog.directionalExponent = 2.0f;
            definition.fog.directionalStart = 0.0f;
            SetColour( definition.fog.colour, 0.0f, 0.2f, 0.0f );
            SetColour( definition.fog.directionalInscattering, 0.6f, 0.0f, 0.0f );
            ASSERT_TRUE( CreateLook( test, definition ) );
            test.look.Enable( TLook::FEATURE_CLOUDS, false );
            test.Draw();
            const Float32 glow = Linear( test, 0.0f, -1.0f, 0 ), fog = Linear( test, 0.0f, -1.0f, 1 );
            test.look.Enable( TLook::FEATURE_CLOUDS, true );
            test.Draw();
            ASSERT_TRUE( glow > 0.02f && Linear( test, 0.0f, -1.0f, 0 ) < 0.05f * glow && IsNear( "the fog", Linear( test, 0.0f, -1.0f, 1 ), fog, 0.02f, 0.0f ) );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestSkyLight( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky light: an even sky gives its radiance in all levels and the light of an even ambient, two colours light each normal by the harmonics, a mirror shows the cube, and when a new picture is made" )
        try
        {
            CContentGroup group;
            const Ogre::ColourValue faces[ 6 ] = { Ogre::ColourValue( 0.8f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.8f, 0.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.8f ),
                                                   Ogre::ColourValue( 0.8f, 0.8f, 0.0f ), Ogre::ColourValue( 0.0f, 0.8f, 0.8f ), Ogre::ColourValue( 0.8f, 0.0f, 0.8f ) };
            group.AddCube( "faces.oitd", faces );
            CLookTestScene test;
            Ogre::Light* sun = AddSun( test, TVector::UNIT_Y, 0.0f );
            Ogre::HlmsPbsDatablock* white = MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) );
            white->setSpecular( TVector::ZERO );
            Ogre::HlmsPbsDatablock* mirror = MakeMaterialTestDatablock( MirrorDatablock, TVector::ZERO );
            mirror->setSpecular( TVector( 1.0f, 1.0f, 1.0f ) );
            mirror->setFresnel( TVector( 1.0f, 1.0f, 1.0f ), true );
            mirror->setRoughness( 0.05f );
            Ogre::Item* items[ 2 ] = { test.scene.AddItem( WhiteDatablock, TVector( -1.0f, 0.0f, 0.0f ), 1.0f ), test.scene.AddItem( MirrorDatablock, TVector( 1.0f, 0.0f, 0.0f ), 1.0f ) };

            TDefinition definition = MakeDefinition( "gradient" );
            definition.sky.ambientFromSky = true;
            definition.sky.sunDiscLuminanceScale = 0.0f;
            SetColour( definition.sky.zenithColour, 0.5f, 0.25f, 0.75f );
            SetColour( definition.sky.horizonColour, 0.5f, 0.25f, 0.75f );
            SetColour( definition.sky.groundColour, 0.5f, 0.25f, 0.75f );
            ASSERT_TRUE( CreateLook( test, definition ) );
            test.Draw();
            const TSkyLight& light = test.look.GetSkyLight();
            ASSERT_TRUE( light.IsCreated() && 1 == light.GetCaptureCount() );
            Ogre::Image2 cube;
            ReadTexture( light.GetPrefilteredCube(), (Ogre::uint8) ( TSkyLight::CubeLevels - 1 ), cube );
            for ( UInt32 level=0; level<TSkyLight::CubeLevels; ++level )
            {
                for ( UInt32 f=0; f<6; ++f )
                    ASSERT_TRUE( IsNear( "a level of an even sky", cube.getColourAt( 0, 0, f, (Ogre::uint8) level ), definition.sky.zenithColour, 0.005f, 0.0f ) );
            }
            Float32 even[ 3 ];
            light.GetHarmonics().EvaluateIrradiance( 0.3f, 0.5f, 0.8124f, even );
            ASSERT_TRUE( IsNear( "the harmonics of an even sky", Ogre::ColourValue( even[ 0 ], even[ 1 ], even[ 2 ] ), definition.sky.zenithColour, 0.005f, 0.0f ) );
            // the diffuse term of the HLMS for the roughness 1 takes 0.68 of an ambient light
            const Float32 rough = Linear( test, -1.0f, 0.0f, 0 ) / 0.5f;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests on " << renderer << ": a white surface has " << rough << " of the light of the sky" );
            ASSERT_TRUE( fabsf( rough - 0.68f ) < 0.02f );
            ASSERT_TRUE( IsNear( "the mirror", Linear( test, 1.0f, 0.0f, 0 ), 0.5f, 0.02f, 0.0f ) );

            // only the switch and the sun bring a change
            test.look.Enable( TLook::FEATURE_SKY_LIGHT, false );
            test.Draw();
            ASSERT_TRUE( 0 == test.Byte( -1.0f, 0.0f, 0 ) && 0 == test.Byte( 1.0f, 0.0f, 0 ) );
            test.look.Enable( TLook::FEATURE_SKY_LIGHT, true );
            sun->setDirection( TVector( 0.005f, -1.0f, 0.0f ).normalisedCopy() );
            test.Draw( 0.1f );
            ASSERT_TRUE( 1 == light.GetCaptureCount() && test.Byte( -1.0f, 0.0f, 0 ) > 100 );
            sun->setDirection( TVector( 0.04f, -1.0f, 0.0f ).normalisedCopy() );
            test.Draw( 0.1f );
            ASSERT_TRUE( 2 == light.GetCaptureCount() );

            // the sky, a cube of its own for the light, and that cube turned and stronger
            Ogre::Camera* camera = test.scene.GetCamera();
            for ( UInt32 variant=0; variant<3; ++variant )
            {
                definition = MakeDefinition( 0 == variant ? "cubemap" : "gradient" );
                definition.sky.ambientFromSky = true;
                definition.sky.skyLightRecaptureInterval = 5.0f;
                definition.sky.skyLightIntensity = 2 == variant ? 1.2f : 1.0f;
                if ( 0 == variant )
                    definition.sky.texture = "faces.oitd";
                else
                    definition.sky.skyLightCubemap = "faces.oitd";
                definition.sky.skyLightCubemapAngle = 2 == variant ? 1.57079633f : 0.0f;
                ASSERT_TRUE( CreateLook( test, definition ) );
                MATH::CSphericalHarmonicsL2 harmonics;
                for ( UInt32 f=0; f<6; ++f )
                {
                    const UInt32 turned[ 6 ] = { 5, 4, 2, 3, 0, 1 };
                    const Ogre::ColourValue& face = faces[ 2 == variant ? turned[ f ] : f ];
                    Float32 total = 0.0f;
                    for ( UInt32 texel=0; texel<1024; ++texel )
                    {
                        Float32 d[ 3 ];
                        TSkyLight::GetTexelDirection( f, texel % 32, texel / 32, 32, d );
                        const Float32 a = fabsf( d[ 0 ] ), b = fabsf( d[ 1 ] ), e = fabsf( d[ 2 ] ), largest = a > b ? ( a > e ? a : e ) : ( b > e ? b : e );
                        total += largest * largest * largest / 256.0f;
                        harmonics.AddRadiance( d[ 0 ], d[ 1 ], d[ 2 ], face.r, face.g, face.b, largest * largest * largest / 256.0f );
                    }
                    ASSERT_TRUE( IsNear( "the solid angle of a face", total, 4.0f * 3.14159265f / 6.0f, 0.002f, 0.0f ) );
                }
                for ( UInt32 view=0; view<6; ++view )
                {
                    // the camera and the squares turn together
                    const Ogre::Quaternion turn = Ogre::Quaternion( Ogre::Radian( 1.1f * (Ogre::Real) view ), TVector::UNIT_Y ) * Ogre::Quaternion( Ogre::Radian( -1.0f + 0.5f * (Ogre::Real) view ), TVector::UNIT_X );
                    camera->setPosition( turn * TVector( 0.0f, 0.0f, 6.0f ) );
                    camera->setOrientation( turn );
                    for ( UInt32 i=0; i<2; ++i )
                    {
                        items[ i ]->getParentSceneNode()->setPosition( turn * TVector( -1.0f + 2.0f * (Ogre::Real) i, 0.0f, 0.0f ) );
                        items[ i ]->getParentSceneNode()->setOrientation( turn );
                    }
                    test.Draw();
                    const TVector normal = turn * TVector::UNIT_Z;
                    Float32 expected[ 3 ];
                    harmonics.EvaluateIrradiance( normal.x, normal.y, normal.z, expected );
                    for ( UInt32 c=0; c<3; ++c )
                        expected[ c ] = ( expected[ c ] > 0.0f ? expected[ c ] : 0.0f ) * rough * definition.sky.skyLightIntensity;
                    ASSERT_TRUE( test.Is( -1.0f, 0.0f, expected, 3 ) );
                }
                // the mirror at 45 degrees shows what is beside it
                camera->setPosition( 0.0f, 0.0f, 6.0f );
                camera->setOrientation( Ogre::Quaternion::IDENTITY );
                items[ 1 ]->getParentSceneNode()->setPosition( 0.0f, 0.0f, 0.0f );
                items[ 0 ]->getParentSceneNode()->setPosition( 0.0f, 0.0f, 50.0f );
                for ( UInt32 side=0; side<2; ++side )
                {
                    items[ 1 ]->getParentSceneNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( 0 == side ? 45.0f : -45.0f ), TVector::UNIT_Y ) );
                    test.Draw();
                    const Ogre::ColourValue& face = faces[ 2 == variant ? 5 - side : side ];
                    const Float32 expected[ 3 ] = { face.r * definition.sky.skyLightIntensity, face.g * definition.sky.skyLightIntensity, face.b * definition.sky.skyLightIntensity };
                    ASSERT_TRUE( test.Is( 0.0f, 0.0f, expected, 4 ) );
                }
                // by the clock, but a cube of its own stays the same
                const UInt32 count = light.GetCaptureCount();
                test.Draw( 3.0f );
                ASSERT_TRUE( count == light.GetCaptureCount() );
                test.Draw( 3.0f );
                ASSERT_TRUE( count + ( 0 == variant ? 1 : 0 ) == light.GetCaptureCount() );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestSkyOcclusion( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky light: a lightmap has the light of the sky along the bent normal of its map times the visibility, and its mask lowers the reflection of the sky" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CContentGroup group;
                const Ogre::ColourValue faces[ 6 ] = { Ogre::ColourValue( 0.8f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.8f, 0.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.8f ),
                                                       Ogre::ColourValue( 0.8f, 0.8f, 0.0f ), Ogre::ColourValue( 0.0f, 0.8f, 0.8f ), Ogre::ColourValue( 0.8f, 0.0f, 0.8f ) };
                group.AddCube( "faces.oitd", faces );
                group.AddPage( "light.oitd", 4, Ogre::ColourValue( 0.1f, 0.05f, 0.0f, 1.0f ) );
                // the bent normal of the bake is ( 0.6, 0.8, 0 ), at 1 / 4 of its length, and that is ( 0, 0.6, 0.8 ) in the scene
                group.AddPage( "bent.oitd", 4, Ogre::ColourValue( 0.5f + 0.075f, 0.5f + 0.1f, 0.5f, 0.75f ) );
                group.AddPage( "mask.oitd", 4, Ogre::ColourValue( 0.5f, 1.0f, 1.0f, 1.0f ) );
                CLookTestScene test;
                AddSun( test, TVector::UNIT_Y, 0.0f );
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
                Ogre::HlmsPbsDatablock* mirror = MakeMaterialTestDatablock( MirrorDatablock, TVector::ZERO );
                mirror->setSpecular( TVector( 1.0f, 1.0f, 1.0f ) );
                mirror->setFresnel( TVector( 1.0f, 1.0f, 1.0f ), true );
                mirror->setRoughness( 0.05f );
                Ogre::Item* items[ 2 ] = { test.scene.AddItem( WhiteDatablock, TVector( -1.0f, 0.0f, 0.0f ), 1.0f ), test.scene.AddItem( MirrorDatablock, TVector( 1.0f, 0.0f, 0.0f ), 1.0f ) };
                TDefinition definition = MakeDefinition( "gradient" );
                definition.sky.ambientFromSky = true;
                definition.sky.skyLightCubemap = "faces.oitd";
                ASSERT_TRUE( CreateLook( test, definition ) );
                test.Draw();
                Float32 sky[ 3 ], plain[ 3 ];
                test.look.GetSkyLight().GetHarmonics().EvaluateIrradiance( 0.0f, 0.6f, 0.8f, sky );
                for ( UInt32 c=0; c<3; ++c )
                    plain[ c ] = Linear( test, 1.0f, 0.0f, c );
                ASSERT_TRUE( plain[ 1 ] > 0.7f && plain[ 2 ] > 0.7f );

                TBakeDefinition bake;
                TBakeDefinition::CPage page;
                page.encoding = TBakeDefinition::LIGHTMAPENCODING_LINEAR;
                page.texture = "light.oitd";
                page.skyOcclusion = "bent.oitd";
                page.aoMask = "mask.oitd";
                page.width = page.height = 4;
                bake.pages.push_back( page );
                const Float32 basis[ 9 ] = { 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
                for ( UInt32 i=0; i<9; ++i )
                    bake.sourceBasis[ i ] = basis[ i ];
                const char* const names[ 2 ] = { "SkyBent", "SkyMirror" };
                for ( UInt32 i=0; i<2; ++i )
                {
                    TBakeDefinition::CBinding binding;
                    items[ i ]->getParentSceneNode()->setName( names[ i ] );
                    binding.node = names[ i ];
                    binding.page = 0;
                    binding.uvSet = 0;
                    bake.bindings.push_back( binding );
                }
                TBakedLighting baked( *hlms );
                CORE::CString problem;
                ASSERT_TRUE( baked.Apply( *test.scene.GetSceneManager(), bake, CContentGroup::GetName(), problem ) );
                test.Draw();
                const Float32 expected[ 3 ] = { 0.1f + 0.75f * sky[ 0 ], 0.05f + 0.75f * sky[ 1 ], 0.75f * sky[ 2 ] };
                ASSERT_TRUE( sky[ 1 ] > 0.2f && test.Is( -1.0f, 0.0f, expected, 2 ) );
                // the part of the cone of the reflection that the mask leaves, seen from the side by 9.46 degrees
                const Float32 open = powf( 0.98639f + 0.5f, powf( 2.0f, -16.0f * 0.0025f - 1.0f ) ) - 0.5f;
                const Float32 masked[ 3 ] = { plain[ 0 ] * open, plain[ 1 ] * open, plain[ 2 ] * open };
                ASSERT_TRUE( test.Is( 1.0f, 0.0f, masked, 2 ) );

                // without a sky light the map adds nothing
                test.look.Enable( TLook::FEATURE_SKY_LIGHT, false );
                test.Draw();
                const Float32 dark[ 3 ] = { 0.1f, 0.05f, 0.0f };
                ASSERT_TRUE( test.Is( -1.0f, 0.0f, dark, 2 ) );
                test.look.Enable( TLook::FEATURE_SKY_LIGHT, true );
                test.Draw();
                baked.Remove();
                test.look.Destroy();
            }
            ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefBakedSkyOcclusion" ) );
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestTogether( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky: a lightmap keeps its light below the sky, the light of the sky, the clouds, the aerial perspective and the fog, with shadow maps, a virtual texture and a reflection probe, and the shaders in the other languages" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CContentGroup group;
                group.AddPage( "even.oitd", 4, Ogre::ColourValue( 0.4f, 0.2f, 0.6f, 1.0f ) );
                MakeMaterialTestShadowNode( "SkyShadowNode" );
                CLookTestScene test;
                Ogre::Light* sun = AddSun( test, TVector( 0.2f, 0.5f, 1.0f ).normalisedCopy(), 2.0f );
                sun->setCastShadows( true );
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
                Ogre::Item* items[ 2 ] = { test.scene.AddItem( WhiteDatablock, TVector( -1.0f, 0.0f, 0.0f ), 1.0f ), test.scene.AddItem( WhiteDatablock, TVector( 1.0f, 0.0f, 0.0f ), 1.0f ) };
                TBakeDefinition bake;
                TBakeDefinition::CPage page;
                page.encoding = TBakeDefinition::LIGHTMAPENCODING_LINEAR;
                page.texture = "even.oitd";
                page.width = page.height = 4;
                bake.pages.push_back( page );
                TBakeDefinition::CBinding binding;
                items[ 0 ]->getParentSceneNode()->setName( "SkyBaked" );
                binding.node = "SkyBaked";
                binding.page = 0;
                binding.uvSet = 0;
                bake.bindings.push_back( binding );
                TBakeDefinition::CLight light;
                light.node = "SkySun";
                light.bakeMode = TBakeDefinition::BAKEMODE_BAKED;
                bake.lights.push_back( light );
                TBakedLighting baked( *hlms );
                CORE::CString problem;

                TDefinition definition = MakeDefinition( "atmosphere" );
                definition.sky.ambientFromSky = true;
                SetClouds( definition.sky.clouds, 0.5f );
                definition.fog.mode = TDefinition::FOGMODE_LINEAR;
                definition.fog.start = 0.0f;
                definition.fog.end = 1.0f;
                definition.fog.maxOpacity = 0.5f;
                SetColour( definition.fog.colour, 0.2f, 0.4f, 0.0f );
                test.look.SetShadowNode( "SkyShadowNode" );
                ASSERT_TRUE( CreateLook( test, definition ) );
                test.Draw();
                const Float32 lit = Linear( test, -1.0f, 0.0f, 0 );
                ASSERT_TRUE( test.look.GetCloudShadow().IsCreated() && test.look.GetSkyLight().IsCreated() && fabsf( lit - Linear( test, 1.0f, 0.0f, 0 ) ) < 0.02f && lit > 0.15f );

                ASSERT_TRUE( baked.Apply( *test.scene.GetSceneManager(), bake, CContentGroup::GetName(), problem ) );
                test.Draw();
                // the lightmap below the fog, and beside it an object that has only the light of the sky as the sun is baked
                const Float32 fogged[ 3 ] = { 0.3f, 0.3f, 0.3f };
                ASSERT_TRUE( test.Is( -1.0f, 0.0f, fogged, 2 ) );
                ASSERT_TRUE( Linear( test, 1.0f, 0.0f, 0 ) > 0.1f && Linear( test, 1.0f, 0.0f, 0 ) < lit );

                // all of it with a surface that has its colour from a virtual texture and a mirror in the range of a reflection probe
                Ogre::ColourValue even[ 6 ];
                for ( UInt32 f=0; f<6; ++f )
                    even[ f ] = Ogre::ColourValue( 0.6f, 0.4f, 0.2f, 1.0f );
                group.AddCube( "skyprobe.oitd", even );
                Ogre::HlmsPbsDatablock* mirror = MakeMaterialTestDatablock( MirrorDatablock, TVector::ZERO );
                mirror->setFresnel( TVector( 1.0f, 1.0f, 1.0f ), false );
                mirror->setRoughness( 0.05f );
                Ogre::Item* mirrorItem = test.scene.AddItem( MirrorDatablock, TVector( -1.0f, -1.3f, 0.0f ), 1.0f );
                mirrorItem->getParentSceneNode()->setName( "SkyProbe" );
                const Float32 ground[ 3 ] = { 0.8f, 0.2f, 0.1f };
                MakeMaterialTestDatablock( GroundDatablock, TVector( ground[ 0 ], ground[ 1 ], ground[ 2 ] ) )->setSpecular( TVector::ZERO );
                test.scene.AddItem( GroundDatablock, TVector( 1.0f, -1.3f, -0.5f ), 1.2f );
                Ogre::HlmsPbsDatablock* cover = MakeMaterialTestDatablock( CoverDatablock, TVector( 1.0f, 1.0f, 1.0f ) );
                cover->setSpecular( TVector::ZERO );
                PLUGINGLUE::OGRENEXT::COgreNextMaterialExtension extension;
                TVirtualTexture::SetSampling( extension, 0, TVirtualTexture::SAMPLE_BASE_COLOUR );
                hlms->SetMaterialExtension( *cover, extension );
                test.scene.AddItem( CoverDatablock, TVector( 1.0f, -1.3f, 0.0f ), 1.0f );
                TBakeDefinition::CReflectionProbe probe;
                probe.node = "SkyProbe";
                probe.cube = "skyprobe.oitd";
                probe.shape = TBakeDefinition::REFLECTIONSHAPE_SPHERE;
                probe.radius = 2.0f;
                bake.reflectionProbes.push_back( probe );
                ASSERT_TRUE( baked.Apply( *test.scene.GetSceneManager(), bake, CContentGroup::GetName(), problem ) && 1 == baked.GetProbes().GetReflectionProbeCount() );
                PLUGINGLUE::OGRENEXT::COgreNextVirtualTextureVolume box;
                box.SetBox( TVector( -4.0f, 4.0f, -2.0f ), Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_X ), TVector( 8.0f, 4.0f, 8.0f ) );
                box.SetLevels( 3, 128, 0.0f );
                TVirtualTexture textures;
                ASSERT_TRUE( textures.Create( *hlms, test.scene.GetSceneManager(), problem ) && textures.AddVolume( "ground", box, true, true, problem ) );
                textures.Update( TVector( 0.0f, 0.0f, 6.0f ) );
                test.Draw();
                ASSERT_TRUE( textures.GetProblem().IsNULLOrEmpty() && test.Is( -1.0f, 0.0f, fogged, 2 ) );
                Float32 reflected[ 3 ], covered[ 3 ];
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float32 fog = 0.5f * definition.fog.colour[ c ];
                    reflected[ c ] = 0.5f * ( 0 == c ? even[ 0 ].r : ( 1 == c ? even[ 0 ].g : even[ 0 ].b ) ) + fog;
                    covered[ c ] = ground[ c ] * ( Linear( test, 1.0f, 0.0f, c ) - fog ) + fog;
                }
                ASSERT_TRUE( test.Is( -1.0f, -1.3f, reflected, 6 ) );
                ASSERT_TRUE( test.Is( 1.0f, -1.3f, covered, 6 ) );
                textures.Destroy();
                baked.Remove();
                test.Draw();
                ASSERT_TRUE( fabsf( lit - Linear( test, -1.0f, 0.0f, 0 ) ) < 0.01f );
                test.look.Destroy();
            }
            // the last test on the renderer, the materials do not draw after it
            ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefSkyDiffuse" ) );
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** An unlit datablock of one colour with a blending */
Ogre::HlmsUnlitDatablock*
MakeUnlit( const char* name, const Ogre::ColourValue& colour, Ogre::SceneBlendFactor source, Ogre::SceneBlendFactor behind )
{GUCEF_TRACE;

    Ogre::Hlms* unlit = Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_UNLIT );
    Ogre::HlmsBlendblock blend;
    blend.mSourceBlendFactor = source;
    blend.mDestBlendFactor = behind;
    Ogre::HlmsUnlitDatablock* datablock = static_cast< Ogre::HlmsUnlitDatablock* >( unlit->createDatablock( name, name, Ogre::HlmsMacroblock(), blend, Ogre::HlmsParamVec() ) );
    datablock->setUseColour( true );
    datablock->setColour( colour );
    return datablock;
}

/*-------------------------------------------------------------------------*/

void
TestUnlitInAir( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sky: the fog, the volumetric fog and the aerial perspective with clouds on unlit materials are those on a material of the PBS that shines, by their blending, and not with the switch of the datablock" )
        try
        {
            typedef PLUGINGLUE::OGRENEXT::COgreNextHlmsUnlit THlmsUnlit;
            THlmsUnlit* unlit = THlmsUnlit::Get( Ogre::Root::getSingleton().getHlmsManager() );
            ASSERT_TRUE( GUCEF_NULL != unlit );
            CContentGroup group;
            group.AddPage( "unlit.oitd", 4, Ogre::ColourValue( 0.5f, 0.5f, 0.5f, 1.0f ) );
            const TVector colour( 0.3f, 0.2f, 0.1f );
            static const char* const names[ 7 ] = { "SkyTest/UnlitPlain", "SkyTest/UnlitTexture", "SkyTest/UnlitAlpha", "SkyTest/UnlitPremultiplied", "SkyTest/UnlitAdd", "SkyTest/UnlitMultiply", "SkyTest/UnlitTwice" };
            Ogre::HlmsUnlitDatablock* datablocks[ 7 ];
            datablocks[ 0 ] = MakeUnlit( names[ 0 ], Ogre::ColourValue( 0.3f, 0.2f, 0.1f ), Ogre::SBF_ONE, Ogre::SBF_ZERO );
            datablocks[ 1 ] = MakeUnlit( names[ 1 ], Ogre::ColourValue( 0.6f, 0.4f, 0.2f ), Ogre::SBF_ONE, Ogre::SBF_ZERO );
            datablocks[ 2 ] = MakeUnlit( names[ 2 ], Ogre::ColourValue( 0.3f, 0.2f, 0.1f, 0.5f ), Ogre::SBF_SOURCE_ALPHA, Ogre::SBF_ONE_MINUS_SOURCE_ALPHA );
            datablocks[ 3 ] = MakeUnlit( names[ 3 ], Ogre::ColourValue( 0.15f, 0.1f, 0.05f, 0.5f ), Ogre::SBF_ONE, Ogre::SBF_ONE_MINUS_SOURCE_ALPHA );
            datablocks[ 4 ] = MakeUnlit( names[ 4 ], Ogre::ColourValue( 0.2f, 0.2f, 0.2f, 0.5f ), Ogre::SBF_SOURCE_ALPHA, Ogre::SBF_ONE );
            datablocks[ 5 ] = MakeUnlit( names[ 5 ], Ogre::ColourValue( 0.4f, 0.4f, 0.4f ), Ogre::SBF_DEST_COLOUR, Ogre::SBF_ZERO );
            datablocks[ 6 ] = MakeUnlit( names[ 6 ], Ogre::ColourValue( 0.2f, 0.2f, 0.2f ), Ogre::SBF_DEST_COLOUR, Ogre::SBF_SOURCE_COLOUR );
            Ogre::TextureGpu* texture = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->createOrRetrieveTexture( "unlit.oitd", Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::AutomaticBatching,
                                                                                                                                         Ogre::TextureTypes::Type2D, CContentGroup::GetName() );
            datablocks[ 1 ]->setTexture( 0, texture );
            texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
            Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->waitForStreamingCompletion();
            {
                CLookTestScene test;
                AddSun( test, TVector( 0.6f, 0.5f, -0.4f ).normalisedCopy(), 12.0f );
                const Ogre::Real distance = 1800.0f;
                Ogre::Item* wall = test.AddLamp( colour, 0.0f, 0.0f, 1.0f );
                Ogre::HlmsDatablock* lamp = wall->getSubItem( 0 )->getDatablock();
                Ogre::HlmsPbsDatablock* dark = MakeMaterialTestDatablock( CoverDatablock, TVector::ZERO );
                dark->setSpecular( TVector::ZERO );
                Ogre::Item* cover = test.scene.AddItem( CoverDatablock, TVector::ZERO, 1.0f );
                wall->getParentSceneNode()->setScale( distance, distance, 1.0f );
                cover->getParentSceneNode()->setScale( distance, distance, 1.0f );
                cover->setRenderQueueGroup( TLook::AfterOpaqueQueue );
                // turned about two axes, so the view matrix has all its parts
                const Ogre::Quaternion turn = Ogre::Quaternion( Ogre::Degree( 25.0f ), TVector::UNIT_Y ) * Ogre::Quaternion( Ogre::Degree( 8.0f ), TVector::UNIT_X );
                Ogre::Camera* camera = test.scene.GetCamera();
                camera->setPosition( 0.0f, 500.0f, 0.0f );
                camera->setOrientation( turn );
                camera->setFarClipDistance( 60000.0f );
                const TVector place = camera->getPosition() + turn * TVector( 0.0f, 0.0f, -distance );
                wall->getParentSceneNode()->setPosition( place );
                wall->getParentSceneNode()->setOrientation( turn );
                cover->getParentSceneNode()->setPosition( place + turn * TVector( 0.0f, 0.0f, 1.0f ) );
                cover->getParentSceneNode()->setOrientation( turn );
                for ( UInt32 variant=0; variant<4; ++variant )
                {
                    TDefinition definition = MakeDefinition( 0 == variant || 3 == variant ? "" : "atmosphere" );
                    definition.sky.aerialPerspectiveScale = 8.0f;
                    if ( 0 == variant || 2 == variant )
                    {
                        definition.fog.mode = TDefinition::FOGMODE_EXP;
                        definition.fog.density = 0.0006f;
                        definition.fog.heightFalloff = 0.002f;
                        definition.fog.height = 400.0f;
                        definition.fog.maxOpacity = 1.0f;
                        SetColour( definition.fog.colour, 0.1f, 0.2f, 0.3f );
                        SetColour( definition.fog.directionalInscattering, 0.4f, 0.3f, 0.1f );
                        definition.fog.directionalExponent = 2.0f;
                    }
                    if ( 2 == variant )
                        SetClouds( definition.sky.clouds, 0.6f );
                    if ( 3 == variant )
                    {
                        for ( UInt32 c=0; c<3; ++c )
                        {
                            definition.volumetricFog.scattering[ c ] = 0.0002f;
                            definition.volumetricFog.absorption[ c ] = 0.0001f * (Float32) c;
                            definition.volumetricFog.ambient[ c ] = 0.3f;
                        }
                        definition.volumetricFog.start = 5.0f;
                        definition.volumetricFog.range = 4000.0f;
                    }
                    cover->setVisible( false );
                    wall->setDatablock( lamp );
                    ASSERT_TRUE( CreateLook( test, definition ) );
                    Float32 shown[ 9 ][ 5 ][ 3 ], black[ 5 ][ 3 ];
                    // the two materials of the PBS, those of the Unlit, and the plain one without air
                    for ( UInt32 i=0; i<10; ++i )
                    {
                        if ( i < 2 )
                            wall->setDatablock( 0 == i ? static_cast< Ogre::HlmsDatablock* >( dark ) : lamp );
                        else
                        {
                            cover->setVisible( true );
                            cover->setDatablock( datablocks[ 9 == i ? 0 : i - 2 ] );
                            unlit->SetIsInAir( *datablocks[ 0 ], 9 != i );
                        }
                        test.Draw();
                        for ( UInt32 point=0; point<5; ++point )
                        {
                            const Ogre::Real x = 0 == point ? 0.0f : ( point & 1 ? -1.8f : 1.8f ), y = 0 == point ? 0.0f : ( point & 2 ? -1.8f : 1.8f );
                            for ( UInt32 c=0; c<3; ++c )
                                ( 0 == i ? black[ point ][ c ] : shown[ i - 1 ][ point ][ c ] ) = Linear( test, x, y, c );
                        }
                    }
                    unlit->SetIsInAir( *datablocks[ 0 ], true );
                    for ( UInt32 point=0; point<5; ++point )
                    {
                        for ( UInt32 c=0; c<3; ++c )
                        {
                            const Float32 opaque = shown[ 0 ][ point ][ c ];
                            const Float32 through = ( opaque - black[ point ][ c ] ) / colour[ c ];
                            if ( through > 0.95f || through < 0.02f || black[ point ][ c ] < 0.01f || opaque > 0.95f )
                            {
                                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests on " << renderer << ": unlit variant " << variant << " shows no air: " << through << " of the wall, and " << black[ point ][ c ] );
                                ERRORHERE;
                            }
                            const Float32 expected[ 8 ] = { opaque, opaque, opaque, opaque, opaque + 0.1f * through, opaque * ( 1.0f - 0.6f * through ), opaque * ( 1.0f - 0.6f * through ), colour[ c ] };
                            for ( UInt32 i=0; i<8; ++i )
                            {
                                if ( !IsNear( i < 7 ? names[ i ] : "the unlit material without air", shown[ 1 + i ][ point ][ c ], expected[ i ], 0.0f, 0.012f ) )
                                {
                                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Sky tests on " << renderer << ": unlit variant " << variant << ", place " << point << ", colour " << c );
                                    ERRORHERE;
                                }
                            }
                        }
                    }
                }
                test.look.Destroy();
            }
            for ( UInt32 i=0; i<7; ++i )
                unlit->destroyDatablock( names[ i ] );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestSkyOnRenderer( const char* renderer )
{GUCEF_TRACE;

    TestAtmosphere( renderer );
    TestUnlitInAir( renderer );
    TestKinds( renderer );
    TestClouds( renderer );
    TestSkyLight( renderer );
    TestSkyOcclusion( renderer );
    TestTogether( renderer );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextSkyTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.Sky" );
    RunOnMaterialTestRenderers( "Sky tests", TestSkyOnRenderer );
}

/*-------------------------------------------------------------------------*/
