/*
 *  pluginglueOGRENEXT_TestApp: tests of the light between the surfaces of a scene without baked light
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
#include <OgreHlmsPbs.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreItem.h>
#include <OgreLight.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#include "pluginglueOGRENEXT_COgreNextSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H ? */

#include "TestOgreNextEffects.h"
#include "TestOgreNextIndirectLight.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextSupport.h"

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

#define END_OF_RENDERER_TESTCASE    \
        catch ( const Ogre::Exception& e )      \
        {                                       \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Indirect light tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
            ERRORHERE;                          \
        }                                       \
        catch ( ... )                           \
        {                                       \
            ERRORHERE;                          \
        }                                       \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRENEXT::COgreNextSceneLook        TLook;
typedef PLUGINGLUE::OGRENEXT::COgreNextIndirectLight    TIndirect;
typedef MATERIAL::CSceneLookDefinition                  TDefinition;
typedef Ogre::Vector3                                   TVector;

const Float32 WallAlbedo = 0.8f;
const Float32 FloorAlbedo = 0.5f;
/** the part of the light from all sides that the diffuse BRDF of the PBS returns at a roughness of 1 */
const Float32 DiffuseOfRough = 0.686f;

/*-------------------------------------------------------------------------*/

Float32
Linear( const CLookTestScene& test, Ogre::Real x, Ogre::Real y )
{GUCEF_TRACE;

    return MATH::SrgbToLinear< Float32 >( (Float32) test.Byte( x, y, 0 ) / 255.0f );
}

/*-------------------------------------------------------------------------*/

/** A square of 4 x 4 at z = 0 that faces the camera and a wall of the same size on its left edge, at x = -2 with z from 0 to 4 */
void
AddRoom( CLookTestScene& test )
{GUCEF_TRACE;

    MakeMaterialTestDatablock( "pluginglueOGRENEXT_TestApp/IndirectFloor", TVector( FloorAlbedo ) )->setSpecular( TVector::ZERO );
    MakeMaterialTestDatablock( "pluginglueOGRENEXT_TestApp/IndirectWall", TVector( WallAlbedo ) )->setSpecular( TVector::ZERO );
    test.scene.AddItem( "pluginglueOGRENEXT_TestApp/IndirectFloor", TVector::ZERO, 4.0f );
    test.scene.AddItem( "pluginglueOGRENEXT_TestApp/IndirectWall", TVector( -2.0f, 0.0f, 2.0f ), 4.0f )->getParentNode()->yaw( Ogre::Degree( 90.0f ) );
}

/*-------------------------------------------------------------------------*/

/** What the square shows at ( x, 0 ) of the light that the wall throws back, once: of a directional light along -x with the power pi, or of a point light at
 *  ( 0, 0, 2 ) with the power pi and the quadratic attenuation 'quadratic' when that is above 0 */
Float32
GetBounce( Float32 x, Float32 quadratic )
{GUCEF_TRACE;

    const UInt32 count = 64;
    const Float32 step = 4.0f / count, distance = x + 2.0f;
    Float32 sum = 0.0f;
    for ( UInt32 i=0; i<count; ++i )
    {
        for ( UInt32 j=0; j<count; ++j )
        {
            const Float32 y = ( i + 0.5f ) * step - 2.0f, z = ( j + 0.5f ) * step;
            Float32 light = 1.0f;
            if ( quadratic > 0.0f )
            {
                const Float32 squared = 4.0f + y * y + ( z - 2.0f ) * ( z - 2.0f );
                light = 2.0f / sqrtf( squared ) / ( 0.5f + quadratic * squared );
            }
            const Float32 squared = distance * distance + y * y + z * z;
            sum += light * WallAlbedo * distance * z / ( squared * squared * Ogre::Math::PI ) * step * step;
        }
    }
    return sum * FloorAlbedo * DiffuseOfRough;
}

/*-------------------------------------------------------------------------*/

bool
IsNear( const char* what, Float32 value, Float32 expected, Float32 tolerance )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Indirect light tests: " << what << " is " << value << ", expected " << expected << " within " << tolerance );
    return fabsf( value - expected ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

void
Prepare( CLookTestScene& test )
{GUCEF_TRACE;

    test.look.Enable( TLook::FEATURE_TONEMAP, false );
    test.look.Enable( TLook::FEATURE_INDIRECT_LIGHT, true );
    test.look.GetIndirectLight().SetResolution( 64, 8 );
}

/*-------------------------------------------------------------------------*/

/** Draws until the tables of the BRDF that stream in are there */
void
DrawFirst( CLookTestScene& test )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        test.Draw();
}

/*-------------------------------------------------------------------------*/

void
TestBounce( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Indirect light: a lit wall lights the surface beside it as calculated with probes, roughly so with cones, and not without the setting" )
        try
        {
            CMaterialTestPbs::Register( true );
            for ( UInt32 pass=0; pass<2; ++pass )
            {
                CLookTestScene test;
                AddRoom( test );
                test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( -1.0f, 0.0f, 0.0f ), Ogre::Math::PI );
                Prepare( test );
                TDefinition definition;
                definition.indirectLighting = 0 == pass ? TDefinition::INDIRECTLIGHTING_AUTOMATIC : TDefinition::INDIRECTLIGHTING_VOXEL;
                ASSERT_TRUE( test.Create( definition ) );
                DrawFirst( test );
                TIndirect& indirect = test.look.GetIndirectLight();
                ASSERT_TRUE( ( 0 == pass ? TIndirect::KIND_FIELD : TIndirect::KIND_VOXEL ) == indirect.GetKind() );
                ASSERT_TRUE( indirect.IsReady() && 2 == indirect.GetItemCount() && indirect.GetSize() >= 4.0f && indirect.GetSize() < 4.6f );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Indirect light tests on " << renderer << " with " << ( 0 == pass ? "probes" : "cones" ) );
                // the cones are wide: they keep the light of the wall over a longer distance than the integral has it, and drivers
                // filter the voxels differently (0.074 to 0.082 at the far side)
                bool isNear = true;
                Float32 previous = 1.0f;
                for ( Float32 x=-1.2f; x<1.5f; x+=0.8f )
                {
                    const Float32 value = Linear( test, x, 0.0f ), expected = GetBounce( x, 0.0f );
                    isNear = IsNear( "the light of the wall", value, expected, 0 == pass ? 0.35f * expected + 0.01f : 0.35f * expected + 0.055f ) && value < previous && isNear;
                    previous = value;
                }
                ASSERT_TRUE( isNear );
                for ( UInt32 i=0; i<3; ++i )
                    test.Draw( 2.0f );
                ASSERT_TRUE( 1 == indirect.GetVoxelizeCount() && 1 == indirect.GetLightCount() );

                // the scene has baked light, then the switch is off
                if ( 0 == pass )
                {
                    test.look.SetBakedLight( true );
                    test.Draw();
                    ASSERT_TRUE( TIndirect::KIND_NONE == indirect.GetKind() && 0 == test.Byte( 0.0f, 0.0f, 0 ) );
                    test.look.SetBakedLight( false );
                    test.Draw();
                    ASSERT_TRUE( TIndirect::KIND_FIELD == indirect.GetKind() && 0 < test.Byte( 0.0f, 0.0f, 0 ) );
                }
                test.look.Enable( TLook::FEATURE_INDIRECT_LIGHT, false );
                test.Draw();
                ASSERT_TRUE( TIndirect::KIND_NONE == indirect.GetKind() && 0 == test.Byte( 0.0f, 0.0f, 0 ) );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestFollows( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Indirect light: it follows the lights and the objects, and a scene beyond the range has its light round the camera" )
        try
        {
            CMaterialTestPbs::Register( true );
            {
                CLookTestScene test;
                AddRoom( test );
                Ogre::Light* light = test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( -1.0f, 0.0f, 0.0f ), Ogre::Math::PI );
                Prepare( test );
                ASSERT_TRUE( test.Create( TDefinition() ) );
                DrawFirst( test );
                TIndirect& indirect = test.look.GetIndirectLight();
                const Float32 bright = Linear( test, 0.0f, 0.0f );
                // half the light, then none
                light->setPowerScale( 0.5f * Ogre::Math::PI );
                test.Draw();
                test.Draw();
                ASSERT_TRUE( 2 == indirect.GetLightCount() && 1 == indirect.GetVoxelizeCount() && bright > 0.01f );
                ASSERT_TRUE( IsNear( "half the light", Linear( test, 0.0f, 0.0f ), 0.5f * bright, 0.1f * bright ) );
                light->setVisible( false );
                test.Draw();
                test.Draw();
                ASSERT_TRUE( 3 == indirect.GetLightCount() && 0 == test.Byte( 0.0f, 0.0f, 0 ) );
                // a lamp in the room is an Item more, whose light is that of its material
                test.AddLamp( TVector( 4.0f ), 0.0f, 0.0f, 0.3f )->getParentNode()->setPosition( 1.5f, 1.8f, 1.0f );
                test.Draw( 2.0f );
                ASSERT_TRUE( 2 == indirect.GetVoxelizeCount() && 3 == indirect.GetItemCount() );
                test.look.InvalidateIndirectLight();
                test.Draw();
                ASSERT_TRUE( 3 == indirect.GetVoxelizeCount() );
            }
            {
                CLookTestScene test;
                AddRoom( test );
                test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( -1.0f, 0.0f, 0.0f ), Ogre::Math::PI );
                Prepare( test );
                test.look.GetIndirectLight().SetRange( 1.0f );
                ASSERT_TRUE( test.Create( TDefinition() ) );
                test.Draw();
                // the camera is at z = 6: nothing is within 1 of it
                ASSERT_TRUE( !test.look.GetIndirectLight().IsReady() && 0 == test.Byte( 0.0f, 0.0f, 0 ) );
                test.scene.GetCamera()->setPosition( 0.0f, 0.0f, 0.9f );
                test.Draw( 2.0f );
                ASSERT_TRUE( 2 == test.look.GetIndirectLight().GetVoxelizeCount() + 1 && fabsf( test.look.GetIndirectLight().GetSize() - 2.0f ) < 0.001f );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestAttenuation( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Indirect light: the light of a point light in the voxels fades with the distance as on the surfaces" )
        try
        {
            CMaterialTestPbs::Register( true );
            const Float32 quadratics[ 2 ] = { 0.25f, 1.0f };
            for ( UInt32 i=0; i<2; ++i )
            {
                CLookTestScene test;
                AddRoom( test );
                Ogre::Light* light = test.scene.AddLight( Ogre::Light::LT_POINT, TVector( 0.0f, 0.0f, 2.0f ), TVector( 0.0f, 0.0f, -1.0f ), 2.0f * Ogre::Math::PI );
                light->setAttenuation( 100.0f, 1.0f, 0.0f, quadratics[ i ] );
                Prepare( test );
                ASSERT_TRUE( test.Create( TDefinition() ) );
                DrawFirst( test );
                const Float32 with = Linear( test, -1.0f, 0.0f );
                test.look.Enable( TLook::FEATURE_INDIRECT_LIGHT, false );
                test.Draw();
                const Float32 bounce = 2.0f * GetBounce( -1.0f, quadratics[ i ] );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Indirect light tests on " << renderer << " with the attenuation " << quadratics[ i ] );
                ASSERT_TRUE( IsNear( "the light of the wall", with - Linear( test, -1.0f, 0.0f ), bounce, 0.4f * bounce + 0.01f ) );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestSetting( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Indirect light: the setting of the definition is written and read, and an unknown kind is refused" )
        try
        {
            for ( UInt32 i=0; i<=(UInt32) TDefinition::INDIRECTLIGHTING_NONE; ++i )
            {
                TDefinition definition, read;
                definition.indirectLighting = (TDefinition::EIndirectLighting) i;
                ASSERT_TRUE( ( 0 == i ) == definition.IsEmpty() );
                CORE::CDataNode document;
                ASSERT_TRUE( definition.Serialize( document, CORE::CDataNodeSerializableSettings() ) );
                ASSERT_TRUE( read.Deserialize( document, CORE::CDataNodeSerializableSettings() ) && definition.indirectLighting == read.indirectLighting );
                const TDefinition copy( read );
                TDefinition assigned;
                assigned = copy;
                ASSERT_TRUE( assigned.indirectLighting == definition.indirectLighting );
            }
            TDefinition definition;
            CORE::CString problem;
            definition.indirectLighting = (TDefinition::EIndirectLighting) 77;
            ASSERT_TRUE( !definition.Validate( problem ) && !problem.IsNULLOrEmpty() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestIndirectLightOnRenderer( const char* renderer )
{GUCEF_TRACE;

    TestBounce( renderer );
    TestFollows( renderer );
    TestAttenuation( renderer );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextIndirectLightTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.IndirectLight" );
    TestSetting();
    RunOnMaterialTestRenderers( "Indirect light tests", TestIndirectLightOnRenderer );
}

/*-------------------------------------------------------------------------*/
