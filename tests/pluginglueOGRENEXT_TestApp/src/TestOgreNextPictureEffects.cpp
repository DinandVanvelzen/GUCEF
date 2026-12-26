/*
 *  pluginglueOGRENEXT_TestApp: tests of what the look does with the depth and the picture of the scene, and of the materials that read them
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
#include <Animation/OgreBone.h>
#include <Animation/OgreSkeletonInstance.h>
#include <OgreCamera.h>
#include <OgreHardwareVertexBuffer.h>
#include <OgreHlmsManager.h>
#include <OgreHlmsPbs.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreItem.h>
#include <OgreLight.h>
#include <OgreMesh.h>
#include <OgreMesh2.h>
#include <OgreMeshManager.h>
#include <OgreMeshManager2.h>
#include <OgrePose.h>
#include <OgreRenderSystem.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreOldBone.h>
#include <OgreOldSkeletonManager.h>
#include <OgreSkeleton.h>
#include <OgreSubItem.h>
#include <OgreSubMesh.h>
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

#ifndef GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#include "gucefMATERIAL_CSubsurfaceProfile.h"
#define GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#endif /* GUCEF_MATERIAL_CSUBSURFACEPROFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#include "pluginglueOGRENEXT_COgreNextSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVOLUMETRICFOG_H
#include "pluginglueOGRENEXT_COgreNextVolumetricFog.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVOLUMETRICFOG_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVOLUMETRICFOG_H ? */

#include "TestOgreNextEffects.h"
#include "TestOgreNextSupport.h"
#include "TestOgreNextGraphSupport.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextPictureEffects.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GRAPHTEST;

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
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Picture effect tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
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

typedef PLUGINGLUE::OGRENEXT::COgreNextSceneLook    TLook;
typedef MATERIAL::CSceneLookDefinition              TDefinition;
typedef Ogre::Vector3                               TVector;

/** The size of a pixel of the pictures at z = 0 */
const Float32 PixelSize = 12.0f * 0.414213562f / 128.0f;

/*-------------------------------------------------------------------------*/

/** The linear light of a place of the picture */
Float32
Linear( const CLookTestScene& test, Ogre::Real x, Ogre::Real y, UInt32 channel = 0 )
{GUCEF_TRACE;

    return MATH::SrgbToLinear< Float32 >( (Float32) test.Byte( x, y, channel ) / 255.0f );
}

/*-------------------------------------------------------------------------*/

/** 'value' is within 'tolerance' of 'expected'; the log says what it is when not */
bool
IsNear( const char* what, Float32 value, Float32 expected, Float32 tolerance )
{GUCEF_TRACE;

    if ( fabsf( value - expected ) <= tolerance )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Picture effect tests: " << what << " is " << value << ", expected " << expected << " within " << tolerance );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
StoreAsText( CORE::CDStoreCodec& codec, const CORE::CDataNode& document, CORE::CDynamicBuffer& text )
{GUCEF_TRACE;

    CORE::CDynamicBufferAccess access( text );
    return codec.StoreDataTree( &document, &access );
}

/*-------------------------------------------------------------------------*/

/** A white wall behind everything, and one that stands on it at x = -1 and faces +x */
void
AddCorner( CLookTestScene& test )
{GUCEF_TRACE;

    const char* const name = "pluginglueOGRENEXT_TestApp/CornerWall";
    MakeMaterialTestDatablock( name, TVector( 0.8f, 0.8f, 0.8f ) )->setSpecular( TVector::ZERO );
    test.scene.AddItem( name, TVector::ZERO, 8.0f );
    Ogre::Node* side = test.scene.AddItem( name, TVector( -1.0f, 0.0f, 1.0f ), 1.0f )->getParentNode();
    side->setScale( 2.0f, 8.0f, 1.0f );
    side->yaw( Ogre::Degree( 90.0f ) );
}

/*-------------------------------------------------------------------------*/

void
TestAmbientOcclusion( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Picture effects: ambient occlusion darkens the ambient light in a corner alone, and not with the switch off" )
        try
        {
            CMaterialTestPbs::Register( true );
            for ( UInt32 pass=0; pass<2; ++pass )
            {
                // ambient light, then the light of a lamp
                CLookTestScene test;
                AddCorner( test );
                TDefinition definition;
                definition.screenSpace.m_aoIntensity = 1.0f;
                definition.screenSpace.m_aoRadius = 1.5f;
                definition.ambient.hasAmbient = true;
                for ( UInt32 c=0; c<3; ++c )
                    definition.ambient.colour[ c ] = 0 == pass ? 0.8f : 0.0f;
                if ( 1 == pass )
                    test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 0.0f, 0.0f, -1.0f ), 1.0f );
                ASSERT_TRUE( test.Create( definition ) );
                test.look.Enable( TLook::FEATURE_TONEMAP, false );
                test.Draw();
                test.Draw();
                const Float32 corner = Linear( test, -0.95f, 0.3f ), nearWall = Linear( test, -0.7f, 0.3f ), open = Linear( test, 1.0f, 0.3f );
                test.look.Enable( TLook::FEATURE_AMBIENT_OCCLUSION, false );
                test.Draw();
                test.Draw();
                const Float32 cornerWithout = Linear( test, -0.95f, 0.3f ), openWithout = Linear( test, 1.0f, 0.3f );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Picture effect tests on " << renderer << ": the corner has " << corner << ", beside it " << nearWall << ", the open wall " << open << ", without the occlusion " << cornerWithout << " and " << openWithout );
                ASSERT_TRUE( openWithout > 0.1f && fabsf( cornerWithout - openWithout ) < 0.02f && fabsf( open - openWithout ) < 0.02f * openWithout + 0.005f );
                if ( 0 == pass )
                    ASSERT_TRUE( corner > 0.4f * open && corner < 0.75f * open && nearWall > corner * 1.05f && nearWall < open );
                if ( 1 == pass )
                    ASSERT_TRUE( fabsf( corner - open ) < 0.01f );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestReflection( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Picture effects: a mirror shows what the last picture has at the place where the ray meets the depth" )
        try
        {
            CMaterialTestPbs::Register( true );
            CLookTestScene test;
            // the floor y = -1 and a lamp above its far end
            Ogre::HlmsPbsDatablock* mirror = MakeMaterialTestDatablock( "pluginglueOGRENEXT_TestApp/Mirror", TVector::ZERO );
            mirror->setSpecular( TVector::UNIT_SCALE );
            mirror->setFresnel( TVector::UNIT_SCALE, false );
            mirror->setRoughness( 0.02f );
            Ogre::Node* floor = test.scene.AddItem( "pluginglueOGRENEXT_TestApp/Mirror", TVector( 0.0f, -1.0f, 0.0f ), 6.0f )->getParentNode();
            floor->pitch( Ogre::Degree( -90.0f ) );
            Ogre::Node* lamp = test.AddLamp( TVector( 0.6f, 0.3f, 0.1f ), 0.0f, 0.0f, 1.5f )->getParentNode();
            lamp->setPosition( 0.0f, 0.0f, -2.0f );
            TDefinition definition;
            definition.screenSpace.m_ssrIntensity = 1.0f;
            definition.screenSpace.m_ssrMaxDistance = 12.0f;
            definition.screenSpace.m_ssrThickness = 0.5f;
            definition.screenSpace.m_ssrStepCount = 48;
            ASSERT_TRUE( test.Create( definition ) );
            test.look.Enable( TLook::FEATURE_TONEMAP, false );
            for ( UInt32 i=0; i<3; ++i )
                test.Draw();
            // the image of the lamp is as far below the floor as the lamp is above it: its centre is at ( 0, -2, -2 )
            const Float32 seen[ 3 ] = { Linear( test, 0.0f, -1.5f, 0 ), Linear( test, 0.0f, -1.5f, 1 ), Linear( test, 0.0f, -1.5f, 2 ) }, beside = Linear( test, 1.3f, -1.5f );
            test.look.Enable( TLook::FEATURE_REFLECTIONS, false );
            test.Draw();
            const Float32 without = Linear( test, 0.0f, -1.5f );
            ASSERT_TRUE( IsNear( "the red of the reflection", seen[ 0 ], 0.6f, 0.06f ) && IsNear( "the green of the reflection", seen[ 1 ], 0.3f, 0.03f ) && IsNear( "the blue of the reflection", seen[ 2 ], 0.1f, 0.02f ) );
            ASSERT_TRUE( IsNear( "the mirror beside the reflection", beside, 0.0f, 0.02f ) && IsNear( "the mirror without the reflection", without, 0.0f, 0.005f ) );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestLens( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Picture effects: the depth of field blurs an edge by the circle of the thin lens and leaves what is in focus sharp" )
        try
        {
            CMaterialTestPbs::Register( true );
            CLookTestScene test;
            // light right of x = 0, dark left of it
            test.AddLamp( TVector( 0.8f, 0.8f, 0.8f ), 4.0f, 0.0f, 8.0f );
            test.AddLamp( TVector( 0.0f, 0.0f, 0.0f ), -4.0f, 0.0f, 8.0f );
            TDefinition definition;
            definition.screenSpace.m_dofFocalLength = 200.0f;
            definition.screenSpace.m_dofFStop = 1.0f;
            definition.screenSpace.m_dofSensorWidth = 50.0f;
            definition.screenSpace.m_dofMaxBlurRadius = 14.0f;
            definition.screenSpace.m_dofTapCount = 128;
            for ( UInt32 i=0; i<2; ++i )
            {
                definition.screenSpace.m_dofFocusDistance = 0 == i ? 6.0f : 3.0f;
                ASSERT_TRUE( test.Create( definition ) );
                test.look.Enable( TLook::FEATURE_TONEMAP, false );
                test.Draw();
                const Float32 radius = (Float32) ( 0.5 * MATERIAL::CScreenSpaceSettings::CircleOfConfusionDiameter( 200.0, 1.0, 1000.0 * definition.screenSpace.m_dofFocusDistance, 6000.0 ) / 50.0 * 128.0 );
                if ( 0 == i )
                    ASSERT_TRUE( radius < 0.01f );
                for ( Int32 d=-12; d<12; d+=3 )
                {
                    // the share of the disk on the light side of the edge
                    const Float32 place = ( (Float32) d + 0.5f ), part = radius < 1.0f ? ( place > 0.0f ? 1.0f : -1.0f ) : ( place >= radius ? 1.0f : ( place <= -radius ? -1.0f : place / radius ) );
                    const Float32 share = 0.5f + ( asinf( part ) + part * sqrtf( 1.0f - part * part ) ) / 3.14159265f;
                    ASSERT_TRUE( IsNear( 0 == i ? "the edge in focus" : "the blurred edge", Linear( test, place * PixelSize, 0.0f ), 0.8f * share, 0 == i ? 0.005f : 0.05f ) );
                }
                test.look.Destroy();
            }
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Picture effects: the motion blur averages the picture over the way of the open shutter, and a camera that rests has none" )
        try
        {
            CMaterialTestPbs::Register( true );
            CLookTestScene test;
            test.AddLamp( TVector( 0.8f, 0.8f, 0.8f ), 4.0f, 0.0f, 8.0f );
            test.AddLamp( TVector( 0.0f, 0.0f, 0.0f ), -4.0f, 0.0f, 8.0f );
            TDefinition definition;
            definition.screenSpace.m_motionBlurShutter = 0.5f;
            definition.screenSpace.m_motionBlurSampleCount = 40;
            ASSERT_TRUE( test.Create( definition ) );
            test.look.Enable( TLook::FEATURE_TONEMAP, false );
            test.Draw( 0.1f );
            test.Draw( 0.1f );
            ASSERT_TRUE( IsNear( "the light side at rest", Linear( test, 0.5f * PixelSize, 0.0f ), 0.8f, 0.005f ) && IsNear( "the dark side at rest", Linear( test, -0.5f * PixelSize, 0.0f ), 0.0f, 0.005f ) );
            // the picture moves 20 pixels to the left, 10 while the shutter is open
            Ogre::Camera* camera = test.scene.GetCamera();
            camera->setPosition( camera->getPosition() + TVector( 20.0f * PixelSize, 0.0f, 0.0f ) );
            test.Draw( 0.1f );
            for ( Int32 d=-14; d<6; d+=2 )
            {
                const Float32 place = (Float32) d + 0.5f, share = place > 0.0f ? 1.0f : ( place < -10.0f ? 0.0f : ( 10.0f + place ) / 10.0f );
                ASSERT_TRUE( IsNear( "the moved edge", Linear( test, ( place - 20.0f ) * PixelSize, 0.0f ), 0.8f * share, 0.06f ) );
            }
            test.Draw( 0.1f );
            ASSERT_TRUE( IsNear( "the edge that stopped", Linear( test, -20.5f * PixelSize, 0.0f ), 0.0f, 0.005f ) );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestVolumetricFog( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Picture effects: a homogeneous volumetric fog has the transmittance and the light of the integral, on the opaque scene and on what is drawn after it" )
        try
        {
            CMaterialTestPbs::Register( true );
            CLookTestScene test;
            const TVector light( 0.9f, 0.5f, 0.2f );
            test.AddLamp( light, 0.0f, 0.0f, 8.0f );
            // nearer, and in the part of the scene that is drawn after the fog
            Ogre::Item* late = test.AddLamp( light, 0.0f, 0.0f, 1.0f );
            late->getParentNode()->setPosition( 0.0f, 0.0f, 3.0f );
            late->setRenderQueueGroup( TLook::AfterOpaqueQueue + 1 );
            TDefinition definition;
            const Float32 scattering[ 3 ] = { 0.05f, 0.1f, 0.15f }, absorption[ 3 ] = { 0.05f, 0.0f, 0.02f }, ambient[ 3 ] = { 0.4f, 0.5f, 0.6f };
            for ( UInt32 c=0; c<3; ++c )
            {
                definition.volumetricFog.scattering[ c ] = scattering[ c ];
                definition.volumetricFog.absorption[ c ] = absorption[ c ];
                definition.volumetricFog.ambient[ c ] = ambient[ c ];
            }
            definition.volumetricFog.start = 0.5f;
            definition.volumetricFog.range = 30.0f;
            ASSERT_TRUE( test.Create( definition ) );
            test.look.Enable( TLook::FEATURE_TONEMAP, false );
            test.Draw();
            ASSERT_TRUE( test.look.IsSceneSplit() && GUCEF_NULL != test.look.GetVolumetricFog() );
            const Float32 places[ 3 ][ 2 ] = { { 0.0f, 0.0f }, { 2.0f, 1.5f }, { -1.8f, -2.0f } };
            for ( UInt32 p=0; p<3; ++p )
            {
                const TVector ray = test.GetRay( places[ p ][ 0 ], places[ p ][ 1 ] );
                const Float32 length = ( 0 == p ? 3.0f : 6.0f ) / -ray.z;
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float32 extinction = scattering[ c ] + absorption[ c ], transmittance = expf( -extinction * length );
                    const Float32 expected = light[ c ] * transmittance + ambient[ c ] * scattering[ c ] / extinction * ( 1.0f - transmittance );
                    ASSERT_TRUE( IsNear( 0 == p ? "the late object in the fog" : "the opaque object in the fog", Linear( test, places[ p ][ 0 ], places[ p ][ 1 ], c ), expected, 0.01f ) );
                }
            }
            test.look.Enable( TLook::FEATURE_VOLUMETRIC_FOG, false );
            test.Draw();
            ASSERT_TRUE( IsNear( "the lamp without the fog", Linear( test, 2.0f, 1.5f ), 0.9f, 0.01f ) && GUCEF_NULL == test.look.GetVolumetricFog() );
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Picture effects: the volumetric fog scatters the light of a directional light, and not where its shadow map has a shadow" )
        try
        {
            CMaterialTestPbs::Register( true );
            const char* const shadowNode = "pluginglueOGRENEXT_TestApp/FogShadows";
            MakeMaterialTestShadowNode( shadowNode );
            CLookTestScene test;
            test.AddLamp( TVector::ZERO, 0.0f, 0.0f, 8.0f );
            // the light falls down, a roof keeps it from x < 0
            Ogre::Node* roof = test.AddLamp( TVector::ZERO, 0.0f, 0.0f, 1.0f )->getParentNode();
            roof->setPosition( -5.0f, 2.7f, 3.0f );
            roof->setScale( 10.0f, 7.0f, 1.0f );
            roof->pitch( Ogre::Degree( -90.0f ) );
            Ogre::Light* sun = test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 0.0f, -1.0f, 0.0f ), 6.0f );
            sun->setCastShadows( true );
            TDefinition definition;
            for ( UInt32 c=0; c<3; ++c )
                definition.volumetricFog.scattering[ c ] = 0.2f;
            definition.volumetricFog.start = 0.5f;
            definition.volumetricFog.range = 20.0f;
            // radiance / pi of the light, and the phase of all directions
            const Float32 length = 6.0f / -test.GetRay( 1.5f, 0.0f ).z, expected = 6.0f / ( 4.0f * 3.14159265f ) * ( 1.0f - expf( -0.2f * length ) );
            for ( UInt32 i=0; i<2; ++i )
            {
                test.look.SetShadowNode( 0 == i ? CORE::CString( shadowNode ) : CORE::CString() );
                ASSERT_TRUE( test.Create( definition ) );
                test.look.Enable( TLook::FEATURE_TONEMAP, false );
                test.Draw();
                test.Draw();
                ASSERT_TRUE( 1 == test.look.GetVolumetricFog()->GetLightCount() && ( 0 == i ? 1u : 0u ) == test.look.GetVolumetricFog()->GetShadowMapCount() );
                ASSERT_TRUE( IsNear( "the fog in the light", Linear( test, 1.5f, 0.0f ), expected, 0.05f * expected ) );
                ASSERT_TRUE( IsNear( 0 == i ? "the fog in the shadow" : "the fog without the shadow map", Linear( test, -1.5f, 0.0f ), 0 == i ? 0.0f : expected, 0.06f * expected ) );
                test.look.Destroy();
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestSubsurface( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Picture effects: the light below the surface of a material with a profile is blurred with the kernel of the profile, that of others is not" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            MATERIAL::CSubsurfaceProfile profile;
            profile.ior = 1.0001f;
            profile.meanFreePath[ 0 ] = 0.4f; profile.meanFreePath[ 1 ] = 0.2f; profile.meanFreePath[ 2 ] = 0.1f;
            CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
            CORE::CDataNode document;
            CORE::CDynamicBuffer text;
            ASSERT_TRUE( LoadJsonCodec() && CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) );
            ASSERT_TRUE( profile.Serialize( document ) && StoreAsText( *codec, document, text ) );
            CContentGroup group;
            group.AddText( "wide.gupsss.json", CORE::CString( text.AsConstTypePtr< char >(), text.GetDataSize() ) );
            Float32 offsets[ 13 ], weights[ 39 ];
            ASSERT_TRUE( profile.BuildSeparableKernel( 7, 0.99f, offsets, weights ) );

            CGraphTestMaterials materials( *hlms );
            CLookTestScene test;
            for ( UInt32 i=0; i<2; ++i )
            {
                // a colour that is white right of x = 0 and dark left of it; the upper plane has the profile
                TGraph graph;
                const Int32 right = Op( graph, "step", Constant( graph, 0.0f ), Swizzle( graph, Input( graph, "worldPosition" ), "x" ) );
                graph.outputs[ "baseColor" ] = Op( graph, "mul", Constant( graph, 0.8f, 0.8f, 0.8f ), right );
                graph.outputs[ "specular" ] = Constant( graph, 0.0f );
                graph.outputs[ "roughness" ] = Constant( graph, 1.0f );
                graph.outputs[ "thickness" ] = Constant( graph, 1.0f );
                if ( 0 == i )
                {
                    graph.shadingModel = "subsurfaceProfile";
                    graph.subsurfaceProfile = "wide.gupsss.json";
                }
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph, GUCEF_NULL, CContentGroup::GetName() ) );
                Ogre::Node* node = test.scene.AddItem( materials.GetName(), TVector( 0.0f, 0 == i ? 2.0f : -2.0f, 0.0f ), 1.0f )->getParentNode();
                node->setScale( 8.0f, 4.0f, 1.0f );
            }
            test.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 0.0f, 0.0f, -1.0f ), 3.0f );
            ASSERT_TRUE( test.Create( TDefinition(), CContentGroup::GetName() ) );
            test.look.Enable( TLook::FEATURE_TONEMAP, false );
            test.look.Enable( TLook::FEATURE_SUBSURFACE, false );
            test.Draw();
            const Float32 level[ 2 ] = { Linear( test, 1.8f, 1.2f ), Linear( test, 1.8f, -1.2f ) };
            ASSERT_TRUE( level[ 0 ] > 0.5f && level[ 0 ] < 1.0f && level[ 1 ] > 0.5f && level[ 1 ] < 1.0f && IsNear( "the dark side without the blur", Linear( test, -0.5f * PixelSize, 1.2f ), 0.0f, 0.005f ) );
            test.look.Enable( TLook::FEATURE_SUBSURFACE, true );
            test.Draw();
            for ( Int32 d=-20; d<20; d+=4 )
            {
                const Float32 place = ( (Float32) d + 0.5f ) * PixelSize;
                for ( UInt32 c=0; c<3; ++c )
                {
                    Float32 expected = 0.0f;
                    for ( UInt32 k=0; k<13; ++k )
                    {
                        // the filter of the texture makes the step a slope of one pixel
                        const Float32 at = ( place + offsets[ k ] ) / PixelSize + 0.5f;
                        expected += level[ 0 ] * weights[ 3 * k + c ] * ( at <= 0.0f ? 0.0f : ( at >= 1.0f ? 1.0f : at ) );
                    }
                    ASSERT_TRUE( IsNear( "the blurred light", Linear( test, place, 1.2f, c ), expected, 0.03f ) );
                }
                ASSERT_TRUE( IsNear( "the plain material", Linear( test, place, -1.2f ), d < 0 ? 0.0f : level[ 1 ], 0.01f ) );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestSceneReaders( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Picture effects: translucent material graphs read the depth and the colour of the opaque scene behind them" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CGraphTestMaterials materials( *hlms );
            CLookTestScene test;
            test.AddLamp( TVector( 0.8f, 0.4f, 0.2f ), 0.0f, 0.0f, 16.0f );
            for ( UInt32 i=0; i<6; ++i )
            {
                TGraph graph;
                graph.shadingModel = "unlit";
                graph.blend = "translucent";
                Int32 value = -1;
                CORE::CDataNode attributes;
                switch ( i )
                {
                    case 0: value = Op( graph, "div", Input( graph, "sceneDepth" ), Constant( graph, 10.0f ) ); break;
                    case 1: value = Swizzle( graph, Input( graph, "sceneColor" ), "zyx" ); break;
                    case 2: attributes.SetAttribute( "id", "0" ); value = Swizzle( graph, Op( graph, "sceneTexture", -1, -1, -1, -1, &attributes ), "zyx" ); break;
                    case 3: value = Op( graph, "depthFade", Constant( graph, 1.0f ), Constant( graph, 4.0f ) ); break;
                    case 4: value = Op( graph, "div", Input( graph, "pixelDepth" ), Constant( graph, 10.0f ) ); break;
                    default: value = Op( graph, "depthFade", Constant( graph, 0.5f ), Constant( graph, 1.0f ) ); break;
                }
                graph.outputs[ "emissive" ] = Swizzle( graph, value, 1 == i || 2 == i ? "xyz" : "xxx" );
                graph.outputs[ "opacity" ] = Constant( graph, 1.0f );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
                test.scene.AddItem( materials.GetName(), TVector( ( -1.0f + (Ogre::Real) ( i % 3 ) ) * 2.0f / 3.0f, ( i < 3 ? 0.5f : -0.5f ) * 2.0f / 3.0f, 2.0f ), 0.5f )->setRenderQueueGroup( TLook::AfterOpaqueQueue );
            }
            ASSERT_TRUE( test.Create( TDefinition() ) );
            test.look.Enable( TLook::FEATURE_TONEMAP, false );
            test.Draw();
            ASSERT_TRUE( test.look.IsSceneSplit() );
            const Float32 expected[ 6 ][ 3 ] = { { 0.6f, 0.6f, 0.6f }, { 0.2f, 0.4f, 0.8f }, { 0.2f, 0.4f, 0.8f }, { 0.5f, 0.5f, 0.5f }, { 0.4f, 0.4f, 0.4f }, { 0.5f, 0.5f, 0.5f } };
            for ( UInt32 i=0; i<6; ++i )
                ASSERT_TRUE( test.Is( -1.0f + (Ogre::Real) ( i % 3 ), i < 3 ? 0.5f : -0.5f, expected[ i ], 2 ) );
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Picture effects: translucent material graphs read the normal and the ambient occlusion of the opaque scene behind them" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            for ( UInt32 source=0; source<2; ++source )
            {
                CGraphTestMaterials materials( *hlms );
                CLookTestScene test;
                // turned by 30 degrees about y and by 30 degrees about x
                Ogre::Item* walls[ 2 ] = { test.AddLamp( TVector( 0.8f, 0.4f, 0.2f ), -1.2f, 0.0f, 2.2f ), test.AddLamp( TVector( 0.8f, 0.4f, 0.2f ), 1.2f, 0.0f, 2.2f ) };
                walls[ 0 ]->getParentNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( 30.0f ), TVector::UNIT_Y ) );
                walls[ 1 ]->getParentNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( 30.0f ), TVector::UNIT_X ) );
                for ( UInt32 i=0; i<3; ++i )
                {
                    TGraph graph;
                    static const Float32 sourceAxes[ 9 ] = { 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
                    if ( 1 == source )
                        graph.SetSourceAxes( sourceAxes );
                    graph.shadingModel = "unlit";
                    graph.blend = "translucent";
                    CORE::CDataNode attributes;
                    attributes.SetAttribute( "id", 2 == i ? "3" : "2" );
                    const Int32 value = Swizzle( graph, Op( graph, "sceneTexture", -1, -1, -1, -1, &attributes ), 2 == i ? "xxx" : "xyz" );
                    graph.outputs[ "emissive" ] = 2 == i ? value : Op( graph, "add", Op( graph, "mul", value, Constant( graph, 0.5f ) ), Constant( graph, 0.5f ) );
                    graph.outputs[ "opacity" ] = Constant( graph, 1.0f );
                    ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
                    test.scene.AddItem( materials.GetName(), TVector( ( 0 == i ? -1.2f : 1.2f ) * 2.0f / 3.0f, 2 == i ? -0.4f : 0.0f, 2.0f ), 0.3f )->setRenderQueueGroup( TLook::AfterOpaqueQueue );
                }
                ASSERT_TRUE( test.Create( TDefinition() ) );
                test.look.Enable( TLook::FEATURE_TONEMAP, false );
                test.Draw();
                // the axes of the source are -z, x and y of the engine
                const Float32 expected[ 2 ][ 3 ][ 3 ] = { { { 0.75f, 0.5f, 0.933f }, { 0.5f, 0.25f, 0.933f }, { 1.0f, 1.0f, 1.0f } }, { { 0.067f, 0.75f, 0.5f }, { 0.067f, 0.5f, 0.25f }, { 1.0f, 1.0f, 1.0f } } };
                for ( UInt32 i=0; i<3; ++i )
                    ASSERT_TRUE( test.Is( 0 == i ? -1.2f : 1.2f, 2 == i ? -0.6f : 0.0f, expected[ source ][ i ], 3 ) );
            }
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Picture effects: translucent material graphs read the base colour, the metalness, the roughness, the reflectance and the normal of the opaque materials behind them" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            for ( UInt32 source=0; source<2; ++source )
            {
                CGraphTestMaterials materials( *hlms );
                CLookTestScene test;
                // a graph on the left, a material without one on the right
                TGraph wall;
                wall.outputs[ "baseColor" ] = Constant( wall, 0.7f, 0.4f, 0.1f );
                wall.outputs[ "metallic" ] = Constant( wall, 0.6f );
                wall.outputs[ "roughness" ] = Constant( wall, 0.3f );
                wall.outputs[ "specular" ] = Constant( wall, 0.8f );
                wall.outputs[ "normal" ] = Constant( wall, 0.6f, 0.0f, 0.8f );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( wall ) );
                test.scene.AddItem( materials.GetName(), TVector( -1.2f, 0.0f, 0.0f ), 2.2f );
                Ogre::HlmsPbsDatablock* plain = static_cast< Ogre::HlmsPbsDatablock* >( hlms->createDatablock( "PictureEffects/Plain", "PictureEffects/Plain", Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() ) );
                plain->setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
                plain->setDiffuse( TVector( 0.2f, 0.5f, 0.9f ) );
                plain->setMetalness( 0.25f );
                plain->setRoughness( 0.8f );
                Ogre::Item* item = test.scene.AddItem( "PictureEffects/Plain", TVector( 1.2f, 0.0f, 0.0f ), 2.2f );
                item->getParentNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( 30.0f ), TVector::UNIT_X ) );
                for ( UInt32 i=0; i<6; ++i )
                {
                    TGraph graph;
                    static const Float32 sourceAxes[ 9 ] = { 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
                    if ( 1 == source )
                        graph.SetSourceAxes( sourceAxes );
                    graph.shadingModel = "unlit";
                    graph.blend = "translucent";
                    CORE::CDataNode attributes;
                    attributes.SetAttribute( "id", CORE::ToString( 4 + i % 3 ) );
                    const Int32 value = Swizzle( graph, Op( graph, "sceneTexture", -1, -1, -1, -1, &attributes ), "xyz" );
                    graph.outputs[ "emissive" ] = 2 != i % 3 ? value : Op( graph, "add", Op( graph, "mul", value, Constant( graph, 0.5f ) ), Constant( graph, 0.5f ) );
                    graph.outputs[ "opacity" ] = Constant( graph, 1.0f );
                    ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
                    test.scene.AddItem( materials.GetName(), TVector( ( i < 3 ? -1.2f : 1.2f ) * 2.0f / 3.0f, 0.4f * ( 1.0f - (Ogre::Real) ( i % 3 ) ), 2.0f ), 0.3f )->setRenderQueueGroup( TLook::AfterOpaqueQueue );
                }
                ASSERT_TRUE( test.Create( TDefinition() ) );
                test.look.Enable( TLook::FEATURE_TONEMAP, false );
                test.Draw();
                const Float32 expected[ 6 ][ 3 ] = { { 0.7f, 0.4f, 0.1f }, { 0.6f, 0.3f, 0.8f }, { 0.8f, 0.5f, 0.9f }, { 0.2f, 0.5f, 0.9f }, { 0.25f, 0.8f, 0.5f }, { 0.5f, 0.25f, 0.933f } };
                for ( UInt32 i=0; i<6; ++i )
                {
                    // the axes of the source are -z, x and y of the engine
                    const Float32 turned[ 3 ] = { 1.0f - expected[ i ][ 2 ], expected[ i ][ 0 ], expected[ i ][ 1 ] };
                    ASSERT_TRUE( test.Is( i < 3 ? -1.2f : 1.2f, 0.6f * ( 1.0f - (Ogre::Real) ( i % 3 ) ), 1 == source && 2 == i % 3 ? turned : expected[ i ], 3 ) );
                }
                item->setDatablock( Ogre::Root::getSingleton().getHlmsManager()->getDefaultDatablock() );
                hlms->destroyDatablock( "PictureEffects/Plain" );
            }
        }
        END_OF_RENDERER_TESTCASE

    GUCEF_TESTFW_TESTCASE( "Picture effects: a translucent material graph with a refraction shows the scene behind it at a moved place" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CGraphTestMaterials materials( *hlms );
            CLookTestScene test;
            // light right of x = 0, and a pane before the edge whose surface leans to the right
            test.AddLamp( TVector( 0.8f, 0.8f, 0.8f ), 8.0f, 0.0f, 16.0f );
            test.AddLamp( TVector( 0.1f, 0.1f, 0.1f ), -8.0f, 0.0f, 16.0f );
            for ( UInt32 i=0; i<2; ++i )
            {
                TGraph graph;
                graph.shadingModel = "unlit";
                graph.blend = "translucent";
                graph.outputs[ "emissive" ] = Constant( graph, 0.0f, 0.0f, 0.0f );
                graph.outputs[ "opacity" ] = Constant( graph, 0.0f );
                graph.outputs[ "refraction" ] = Constant( graph, 0 == i ? 1.5f : 1.0f );
                graph.outputs[ "normal" ] = Constant( graph, 0.6f, 0.0f, 0.8f );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
                test.scene.AddItem( materials.GetName(), TVector( 0.0f, 0 == i ? 0.5f : -0.5f, 2.0f ), 0.9f )->setRenderQueueGroup( TLook::AfterOpaqueQueue );
            }
            ASSERT_TRUE( test.Create( TDefinition() ) );
            test.look.Enable( TLook::FEATURE_TONEMAP, false );
            test.Draw();
            // the edge moves in the upper pane and stays in the lower one
            UInt32 light[ 2 ] = { 0, 0 };
            for ( Int32 d=-15; d<15; ++d )
                for ( UInt32 i=0; i<2; ++i )
                    light[ i ] += Linear( test, ( (Float32) d + 0.5f ) * PixelSize, 0 == i ? 0.75f : -0.75f ) > 0.45f ? 1 : 0;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Picture effect tests on " << renderer << ": of 30 pixels " << light[ 0 ] << " are light with the refraction and " << light[ 1 ] << " without" );
            ASSERT_TRUE( 15 == light[ 1 ] && light[ 0 ] != 15 );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestObjectInputs( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Picture effects: material graphs know the bounds of their object, and sample a cube texture" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CContentGroup group;
            const Ogre::ColourValue faces[ 6 ] = { Ogre::ColourValue( 0.9f, 0.1f, 0.2f ), Ogre::ColourValue( 0.2f, 0.8f, 0.1f ), Ogre::ColourValue( 0.3f, 0.2f, 0.7f ),
                                                   Ogre::ColourValue( 0.6f, 0.5f, 0.1f ), Ogre::ColourValue( 0.1f, 0.6f, 0.5f ), Ogre::ColourValue( 0.5f, 0.1f, 0.6f ) };
            group.AddCube( "faces.oitd", faces );
            CGraphTestMaterials materials( *hlms );
            CMaterialTestScene scene( false );
            // the size of the box, the radius of the sphere, the centre
            for ( UInt32 i=0; i<3; ++i )
            {
                TGraph graph;
                graph.shadingModel = "unlit";
                const Int32 value = 2 == i ? Input( graph, "objectPosition", "kind", "boundsCenter" ) : Input( graph, 0 == i ? "objectBounds" : "objectRadius" );
                graph.outputs[ "emissive" ] = Swizzle( graph, value, 1 == i ? "xxx" : "xyz" );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
                Ogre::Node* node = scene.AddItem( materials.GetName(), TVector( 0 == i ? -2.0f : ( 1 == i ? -1.0f : 0.5f ), 1.0f, 0.0f ), 1.0f )->getParentNode();
                node->setScale( 0.8f, 0.6f, 1.0f );
            }
            const TVector directions[ 6 ] = { TVector::UNIT_X, TVector::NEGATIVE_UNIT_X, TVector::UNIT_Y, TVector::NEGATIVE_UNIT_Y, TVector::UNIT_Z, TVector::NEGATIVE_UNIT_Z };
            for ( UInt32 i=0; i<6; ++i )
            {
                TGraph graph;
                graph.shadingModel = "unlit";
                ASSERT_TRUE( graph.AddTexture( "Faces", "cube", false ) );
                graph.textures.GetFirstChild()->SetAttribute( "default", "faces.oitd" );
                const Int32 direction = Constant( graph, directions[ i ].x, directions[ i ].y, directions[ i ].z );
                graph.outputs[ "emissive" ] = Swizzle( graph, Op( graph, "sampleCube", graph.AddTextureNode( "Faces" ), direction ), "xyz" );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph, GUCEF_NULL, CContentGroup::GetName() ) );
                scene.AddItem( materials.GetName(), TVector( -2.0f + 0.8f * (Ogre::Real) i, -1.0f, 0.0f ), 0.6f );
            }
            scene.Draw();
            Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->waitForStreamingCompletion();
            scene.Draw();
            ASSERT_TRUE( scene.Is( -2.0f, 1.0f, 204, 153, 0, 4 ) );
            ASSERT_TRUE( scene.Is( -1.0f, 1.0f, 180, 180, 180, 4 ) );
            ASSERT_TRUE( scene.Is( 0.5f, 1.0f, 128, 255, 0 ) );
            for ( UInt32 i=0; i<6; ++i )
                ASSERT_TRUE( scene.Is( -2.0f + 0.8f * (Ogre::Real) i, -1.0f, (Int32) ( faces[ i ].r * 255.0f + 0.5f ), (Int32) ( faces[ i ].g * 255.0f + 0.5f ), (Int32) ( faces[ i ].b * 255.0f + 0.5f ) ) );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** Makes a plane whose vertices hang on the second of two bones, or that has a pose which moves them by 1 to the right */
void
MakeDeformedMesh( const char* name, bool hasPose )
{GUCEF_TRACE;

    const Ogre::String& group = Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME;
    if ( Ogre::MeshManager::getSingleton().getByName( name ) )
        return;
    const Ogre::String oldName = Ogre::String( name ) + "_v1", skeletonName = Ogre::String( name ) + ".skeleton";
    Ogre::v1::MeshPtr old = Ogre::v1::MeshManager::getSingleton().createPlane( oldName, group, Ogre::Plane( Ogre::Vector3::UNIT_Z, 0.0f ), 1.0f, 1.0f );
    if ( hasPose )
    {
        Ogre::v1::Pose* pose = old->createPose( old->getSubMesh( 0 )->useSharedVertices ? 0 : 1, "right" );
        for ( UInt32 v=0; v<4; ++v )
            pose->addVertex( v, Ogre::Vector3( 1.0f, 0.0f, 0.0f ) );
    }
    else
    {
        Ogre::v1::SkeletonPtr skeleton = Ogre::v1::OldSkeletonManager::getSingleton().create( skeletonName, group, true );
        Ogre::v1::OldBone* root = skeleton->createBone( "root", 0 );
        root->addChild( skeleton->createBone( "arm", 1 ) );
        skeleton->setBindingPose();
        old->_notifySkeleton( skeleton );
        for ( UInt32 v=0; v<4; ++v )
        {
            Ogre::v1::VertexBoneAssignment assignment;
            assignment.vertexIndex = v;
            assignment.boneIndex = 1;
            assignment.weight = 1.0f;
            if ( old->getSubMesh( 0 )->useSharedVertices )
                old->addBoneAssignment( assignment );
            else
                old->getSubMesh( 0 )->addBoneAssignment( assignment );
        }
        old->_updateCompiledBoneAssignments();
    }
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createByImportingV1( name, group, old.get(), true, true, true );
    mesh->load();
    mesh->_setBounds( Ogre::Aabb( Ogre::Vector3::ZERO, Ogre::Vector3( 4.0f, 4.0f, 1.0f ) ), false );
}

/*-------------------------------------------------------------------------*/

void
TestDeformedObjects( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Picture effects: the offset of a material graph in the world is added to what the bones and the poses of a mesh make of its vertices" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            for ( UInt32 i=0; i<2; ++i )
            {
                const char* const meshName = 0 == i ? "pluginglueOGRENEXT_TestApp/SkinnedPlane" : "pluginglueOGRENEXT_TestApp/PosedPlane";
                MakeDeformedMesh( meshName, 1 == i );
                CGraphTestMaterials materials( *hlms );
                CMaterialTestScene scene( false );
                TGraph graph;
                graph.shadingModel = "unlit";
                graph.outputs[ "emissive" ] = Constant( graph, 0.0f, 0.6f, 0.0f );
                graph.outputs[ "worldPositionOffset" ] = Constant( graph, 0.0f, 1.5f, 0.0f );
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
                Ogre::Item* item = scene.GetSceneManager()->createItem( meshName, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
                scene.GetSceneManager()->getRootSceneNode()->createChildSceneNode()->attachObject( item );
                item->getSubItem( 0 )->setDatablock( materials.GetName() );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.0f, 1.5f, 0, 153, 0 ) && scene.Is( 0.0f, 0.0f, 0, 0, 0 ) && scene.Is( 1.0f, 1.5f, 0, 0, 0 ) );
                if ( 0 == i )
                {
                    ASSERT_TRUE( item->hasSkeleton() );
                    item->getSkeletonInstance()->getBone( "arm" )->setPosition( Ogre::Vector3( 1.0f, 0.0f, 0.0f ) );
                    item->getSkeletonInstance()->setManualBone( item->getSkeletonInstance()->getBone( "arm" ), true );
                }
                else
                {
                    ASSERT_TRUE( 1 == item->getSubItem( 0 )->getNumPoses() );
                    item->getSubItem( 0 )->setPoseWeight( 0, 1.0f );
                }
                scene.Draw();
                ASSERT_TRUE( scene.Is( 1.0f, 1.5f, 0, 153, 0 ) && scene.Is( 0.0f, 1.5f, 0, 0, 0 ) && scene.Is( 1.0f, 0.0f, 0, 0, 0 ) );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestPictureEffectsOnRenderer( const char* renderer )
{GUCEF_TRACE;

    TestAmbientOcclusion( renderer );
    TestReflection( renderer );
    TestLens( renderer );
    TestVolumetricFog( renderer );
    TestSubsurface( renderer );
    TestSceneReaders( renderer );
    TestObjectInputs( renderer );
    TestDeformedObjects( renderer );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextPictureEffectTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.PictureEffects" );
    RunOnMaterialTestRenderers( "Picture effect tests", TestPictureEffectsOnRenderer );
}

/*-------------------------------------------------------------------------*/
