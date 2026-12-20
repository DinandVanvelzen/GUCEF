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

#include "OgreMaterialManager.h"
#include "OgreScriptCompiler.h"
#include "OgreCompositorManager.h"
#include "OgreCompositorChain.h"
#include "OgreCompositorInstance.h"
#include "OgreException.h"
#include "OgreSceneNode.h"
#include "OgreSceneManager.h"
#include "OgreCamera.h"
#include "OgreDataStream.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#include "pluginglueOGRE_CSceneTextureCompositor.h"
#include "pluginglueOGRE_CSceneLook.h"
#include "pluginglueOGRE_COgreGlobal.h"
#include "TestRenderScene.h"
#include "TestSceneTexture.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATERIAL::CMaterialGraph                    TGraph;
typedef MATERIAL::CMaterialGraphEvaluator           TEvaluator;
typedef PLUGINGLUE::OGRE::CMaterialGraphCompiler    TCompiler;
typedef PLUGINGLUE::OGRE::CSceneTextureCompositor   TCompositor;
typedef GUCEF::vector< Int32 >                      TIds;

const char* const TestGroup = RenderTestGroup;
const UInt32 Size = RenderTargetSize;
const Float64 CameraZ = 5.0;
Float64 BackgroundZ = -1.0;      /* the tests set it: near the pane for the depth fade, far for the refraction */
const Float64 PaneZ = 1.0;
const Float64 PaneSize = 4.0;
const Float64 PaneAngle = 0.61;     /* radians, about 35 degrees */

/** The colours of the four quadrants of the background: x < 0 / x > 0 with y > 0, then with y < 0 */
const Float32 Quadrant[ 4 ][ 3 ] = { { 0.9f, 0.1f, 0.1f }, { 0.1f, 0.9f, 0.1f }, { 0.1f, 0.1f, 0.9f }, { 0.9f, 0.9f, 0.1f } };

struct SNoCpuSampler : public TEvaluator::CITextureSampler
{
    virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE { return false; }
};

Int32 K1( TGraph& graph, Float32 a ) { return graph.AddConstant( &a, 1 ); }
Int32 K3( TGraph& graph, Float32 a, Float32 b, Float32 c ) { const Float32 v[ 3 ] = { a, b, c }; return graph.AddConstant( v, 3 ); }
TIds Ids( Int32 a ) { return TIds( 1, a ); }
TIds Ids( Int32 a, Int32 b ) { TIds ids( 1, a ); ids.push_back( b ); return ids; }
Int32 Op( TGraph& graph, const char* op, const TIds& in, UInt32 width ) { return graph.AddNode( op, in, width ); }

Int32
Swizzle( TGraph& graph, Int32 value, const char* mask )
{
    CORE::CDataNode attributes;
    attributes.SetAttribute( "mask", mask );
    return graph.AddNode( "swizzle", Ids( value ), (UInt32) CORE::CString( mask ).Length(), &attributes );
}

/** Puts 'graph' in the library and makes a translucent (alpha blended, no depth write) unlit material that draws it */
bool
AddTranslucentMaterial( const CORE::CString& name, const TGraph& graph )
{GUCEF_TRACE;

    CORE::CString problem;
    PLUGINGLUE::OGRE::CMaterialGraphLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary();
    library.Remove( name );
    if ( !library.Add( name, graph, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SceneTexture tests: the graph " << name << " is refused: " << problem );
        return false;
    }
    const Ogre::String materialName = name.C_String();
    const Ogre::String script = "material " + materialName + "\n{\n technique\n {\n  pass\n  {\n   lighting on\n   ambient 0 0 0 1\n   diffuse 1 1 1 1\n   cull_hardware none\n"
                                "   scene_blend alpha_blend\n   depth_write off\n"
                                "   rtshader_system\n   {\n    gucef_transform graph \"" + materialName + "\"\n    gucef_material_graph \"" + materialName + "\"\n    gucef_lighting unlit\n   }\n  }\n }\n}\n";
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, TestGroup );
    return true;
}

void
RemoveMaterial( const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::MaterialManager::getSingleton().remove( name.C_String(), TestGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary().Remove( name );
}

/** The background of four quadrants in the plane z = BackgroundZ */
void
AddBackground( CLookTestScene& scene )
{GUCEF_TRACE;

    static const char* const names[ 4 ] = { "SceneTexture/Q0", "SceneTexture/Q1", "SceneTexture/Q2", "SceneTexture/Q3" };
    static const Float32 centres[ 4 ][ 2 ] = { { -10.0f, 10.0f }, { 10.0f, 10.0f }, { -10.0f, -10.0f }, { 10.0f, -10.0f } };
    const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
    for ( UInt32 q=0; q<4; ++q )
    {
        MakeGraphUnlitMaterial( names[ q ], TestGroup, Quadrant[ q ] );
        scene.AddOrientedSquare( names[ q ], TestGroup, 20.0f, Ogre::Vector3( centres[ q ][ 0 ], centres[ q ][ 1 ], (Float32) BackgroundZ ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );
    }
}

void
RemoveBackground( void )
{GUCEF_TRACE;

    static const char* const names[ 4 ] = { "SceneTexture/Q0", "SceneTexture/Q1", "SceneTexture/Q2", "SceneTexture/Q3" };
    for ( UInt32 q=0; q<4; ++q )
        RemoveMaterial( names[ q ] );
}

/** The pane: a square of PaneSize at PaneZ turned about the y axis by PaneAngle, facing the camera */
void
AddPane( CLookTestScene& scene, const CORE::CString& material )
{GUCEF_TRACE;

    const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
    scene.AddOrientedSquare( material, TestGroup, (Float32) PaneSize, Ogre::Vector3( 0.0f, 0.0f, (Float32) PaneZ ),
                             Ogre::Vector3( (Float32) cos( PaneAngle ), 0.0f, (Float32) -sin( PaneAngle ) ), Ogre::Vector3::UNIT_Y, white );
}

/** The point of the pane that the centre of a pixel sees; false outside the pane (a margin of a pixel is left out) */
bool
PanePoint( const CLookTestScene& scene, UInt32 x, UInt32 y, Ogre::Vector3& point, Float64& depth )
{GUCEF_TRACE;

    const Ogre::Vector3 right( (Float32) cos( PaneAngle ), 0.0f, (Float32) -sin( PaneAngle ) );
    const Ogre::Vector3 normal( (Float32) sin( PaneAngle ), 0.0f, (Float32) cos( PaneAngle ) );
    const Ogre::Vector3 origin( 0.0f, 0.0f, (Float32) CameraZ );
    const Ogre::Vector3 direction = scene.PixelRay( x, y );
    const Float64 denominator = normal.dotProduct( direction );
    if ( ::fabs( denominator ) < 1e-6 )
        return false;
    const Float64 t = normal.dotProduct( Ogre::Vector3( 0.0f, 0.0f, (Float32) PaneZ ) - origin ) / denominator;
    point = origin + direction * (Float32) t;
    const Ogre::Vector3 local = point - Ogre::Vector3( 0.0f, 0.0f, (Float32) PaneZ );
    const Float64 limit = 0.5 * PaneSize - 0.25;
    if ( ::fabs( local.dotProduct( right ) ) > limit || ::fabs( local.y ) > limit )
        return false;
    depth = CameraZ - point.z;
    return true;
}

/** The compositor on the viewport of the scene and the frames that make the programs and run it */
bool
Render( CLookTestScene& scene, TCompositor& compositor )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !compositor.Create( scene.viewport, TestGroup, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SceneTexture tests: " << problem );
        return false;
    }
    for ( UInt32 frame=0; frame<3; ++frame )
    {
        compositor.Update();
        scene.Draw( GUCEF_NULL );
    }
    return compositor.IsRunning();
}

Float64
ByteValue( Float64 value )
{
    return value < 0.0 ? 0.0 : ( value > 1.0 ? 255.0 : value * 255.0 );
}

/** The transfer of the post process stage of the shader generator for a program that shades linearly and draws into a target of encoded colours: gamma 2.2 */
Float64
Encode( Float64 linear )
{
    return linear <= 0.0 ? 0.0 : ::pow( linear, 1.0 / 2.2 );
}

/*-------------------------------------------------------------------------*/

void
TestCompilerWithoutGpu( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SceneTexture: the pixel stage compiles pixelDepth, sceneDepth, sceneColor, sceneTexture 0 to 3 and depthFade and names the scene textures they read; the custom depth (sceneTexture 4), pixelNormalOffset and a refraction without the blend translucent are refused by name" )
        try
        {
            UInt32 needs = 0, sceneTextures = 0;
            CORE::CString::StringSet textures;
            CORE::CString problem, text;

            TGraph depthFade;
            depthFade.shadingModel = "unlit";
            depthFade.blend = "translucent";
            depthFade.outputs[ "emissive" ] = K3( depthFade, 1.0f, 1.0f, 1.0f );
            depthFade.outputs[ "opacity" ] = Op( depthFade, "depthFade", Ids( K1( depthFade, 1.0f ), K1( depthFade, 2.0f ) ), 1 );
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( depthFade, needs, textures, problem, &sceneTextures ) );
            ASSERT_TRUE( TCompiler::SCENE_TEXTURE_DEPTH == sceneTextures );
            ASSERT_TRUE( TCompiler::CompileToText( depthFade, TGraph::STAGE_PIXEL, text, problem ) );
            ASSERT_TRUE( text.HasSubstr( "GUCEF_MG_DepthFade" ) >= 0 && text.HasSubstr( "GUCEF_MG_PixelDepth" ) >= 0 && text.HasSubstr( "GUCEF_MG_SceneDepth" ) >= 0 );

            TGraph colour;
            colour.shadingModel = "unlit";
            colour.blend = "translucent";
            const Int32 sceneColour = Op( colour, "sceneColor", TIds(), 3 );
            colour.outputs[ "emissive" ] = sceneColour;
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( colour, needs, textures, problem, &sceneTextures ) );
            ASSERT_TRUE( TCompiler::SCENE_TEXTURE_COLOUR == sceneTextures );

            for ( Int32 id=0; id<5; ++id )
            {
                TGraph texture;
                texture.shadingModel = "unlit";
                texture.blend = "translucent";
                CORE::CDataNode attributes;
                attributes.SetAttribute( "id", id );
                const Int32 value = texture.AddNode( "sceneTexture", TIds(), 4, &attributes );
                texture.outputs[ "emissive" ] = Swizzle( texture, value, "xyz" );
                problem.Clear();
                if ( id < 4 )
                {
                    ASSERT_TRUE( TCompiler::GetPixelStageNeeds( texture, needs, textures, problem, &sceneTextures ) );
                    ASSERT_TRUE( ( 0 == id ? TCompiler::SCENE_TEXTURE_COLOUR : TCompiler::SCENE_TEXTURE_DEPTH ) == sceneTextures );
                }
                else
                {
                    ASSERT_FALSE( TCompiler::GetPixelStageNeeds( texture, needs, textures, problem ) );
                    ASSERT_TRUE( problem.HasSubstr( "scene texture 4" ) >= 0 );
                }
            }

            // a surface of the opaque scene would read the texture it draws into
            for ( UInt32 b=0; b<3; ++b )
            {
                TGraph blended = colour;
                blended.blend = 0 == b ? "opaque" : ( 1 == b ? "masked" : "" );
                problem.Clear();
                ASSERT_FALSE( TCompiler::GetPixelStageNeeds( blended, needs, textures, problem ) );
                ASSERT_TRUE( problem.HasSubstr( "drawn after the opaque scene" ) >= 0 );
            }

            TGraph refraction;
            refraction.shadingModel = "unlit";
            refraction.blend = "translucent";
            refraction.refractionMode = "indexOfRefraction";
            refraction.outputs[ "emissive" ] = K3( refraction, 0.0f, 0.0f, 0.0f );
            refraction.outputs[ "opacity" ] = K1( refraction, 0.0f );
            refraction.outputs[ "refraction" ] = K1( refraction, 1.5f );
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( refraction, needs, textures, problem, &sceneTextures ) );
            ASSERT_TRUE( ( TCompiler::SCENE_TEXTURE_COLOUR | TCompiler::SCENE_TEXTURE_DEPTH ) == sceneTextures );
            ASSERT_TRUE( TCompiler::HasSurfaceRefraction( refraction ) );

            TGraph offset = refraction;
            offset.refractionMode = "pixelNormalOffset";
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetPixelStageNeeds( offset, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "pixelNormalOffset" ) >= 0 );

            TGraph opaque = refraction;
            opaque.blend = "opaque";
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetPixelStageNeeds( opaque, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "refraction" ) >= 0 && problem.HasSubstr( "translucent" ) >= 0 );

            // no scene texture in the vertex stage (Validate) and none for a terrain layer
            TGraph terrain = depthFade;
            terrain.shadingModel = "defaultLit";
            terrain.blend = "opaque";
            terrain.outputs.clear();
            terrain.outputs[ "baseColor" ] = Op( terrain, "sceneColor", TIds(), 3 );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetTerrainLayerNeeds( terrain, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "scene texture" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestDepthFadeAndSceneInputs( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SceneTexture: depthFade, pixelDepth, sceneDepth and sceneColor of a pane in front of an opaque background equal the analytic values of the plane and the CPU evaluator" )
        try
        {
            BackgroundZ = -1.0;
            const Float32 fade = 2.5f;
            // the opacity of the fade over the white emissive colour, and the three scene inputs as colours
            TGraph fadeGraph;
            fadeGraph.shadingModel = "unlit";
            fadeGraph.blend = "translucent";
            fadeGraph.outputs[ "emissive" ] = K3( fadeGraph, 1.0f, 1.0f, 1.0f );
            fadeGraph.outputs[ "opacity" ] = Op( fadeGraph, "depthFade", Ids( K1( fadeGraph, 1.0f ), K1( fadeGraph, fade ) ), 1 );

            TGraph inputGraph;
            inputGraph.shadingModel = "unlit";
            inputGraph.blend = "translucent";
            const Int32 tenth = K1( inputGraph, 0.1f );
            const Int32 pixelDepth = Op( inputGraph, "mul", Ids( Op( inputGraph, "pixelDepth", TIds(), 1 ), tenth ), 1 );
            const Int32 sceneDepth = Op( inputGraph, "mul", Ids( Op( inputGraph, "sceneDepth", TIds(), 1 ), tenth ), 1 );
            const Int32 sceneColour = Swizzle( inputGraph, Op( inputGraph, "sceneColor", TIds(), 3 ), "r" );
            inputGraph.outputs[ "emissive" ] = Op( inputGraph, "append", Ids( Op( inputGraph, "append", Ids( pixelDepth, sceneDepth ), 2 ), sceneColour ), 3 );
            inputGraph.outputs[ "opacity" ] = K1( inputGraph, 1.0f );

            const CORE::CString names[ 2 ] = { "SceneTexture/Fade", "SceneTexture/Inputs" };
            const TGraph* graphs[ 2 ] = { &fadeGraph, &inputGraph };
            for ( UInt32 variant=0; variant<2; ++variant )
            {
                CLookTestScene scene( variant ? "pluginglueOGRE_TestApp/SceneTexture/Inputs" : "pluginglueOGRE_TestApp/SceneTexture/Fade" );
                AddBackground( scene );
                ASSERT_TRUE( AddTranslucentMaterial( names[ variant ], *graphs[ variant ] ) );
                AddPane( scene, names[ variant ] );
                TCompositor compositor;
                ASSERT_TRUE( Render( scene, compositor ) );

                SNoCpuSampler sampler;
                TEvaluator evaluator( *graphs[ variant ], sampler );
                UInt32 compared = 0;
                Float64 worst = 0.0;
                for ( UInt32 y=0; y<Size; ++y )
                    for ( UInt32 x=0; x<Size; ++x )
                    {
                        Ogre::Vector3 point;
                        Float64 depth = 0.0;
                        if ( !PanePoint( scene, x, y, point, depth ) )
                            continue;
                        // the background plane is seen at the depth of the plane along the view axis
                        const Float64 behindDepth = CameraZ - BackgroundZ;
                        const UInt32 quadrant = ( point.y < 0.0f ? 2 : 0 ) + ( point.x > 0.0f ? 1 : 0 );
                        // the quadrant of the background behind the pixel: the ray of the pixel through the background plane
                        const Ogre::Vector3 ray = scene.PixelRay( x, y );
                        const Float64 tBack = ( CameraZ - BackgroundZ ) / -ray.z;
                        const Float64 backX = ray.x * tBack, backY = ray.y * tBack;
                        if ( ::fabs( backX ) < 0.3 || ::fabs( backY ) < 0.3 )
                            continue;
                        const UInt32 behindQuadrant = ( backY < 0.0 ? 2 : 0 ) + ( backX > 0.0 ? 1 : 0 );
                        (void) quadrant;
                        TEvaluator::SContext context;
                        context.pixelDepth = (Float32) depth;
                        context.sceneDepth = (Float32) behindDepth;
                        for ( UInt32 c=0; c<3; ++c )
                            context.sceneColour[ c ] = Quadrant[ behindQuadrant ][ c ];
                        Float32 out[ 4 ] = { 0, 0, 0, 0 };
                        UInt32 width = 0;
                        Float64 expected[ 3 ];
                        if ( 0 == variant )
                        {
                            ASSERT_TRUE( evaluator.Evaluate( "opacity", context, out, width ) );
                            const Float64 analytic = depth > behindDepth ? 0.0 : ( ( behindDepth - depth ) / fade > 1.0 ? 1.0 : ( behindDepth - depth ) / fade );
                            ASSERT_TRUE( ::fabs( out[ 0 ] - analytic ) < 1e-4 );
                            for ( UInt32 c=0; c<3; ++c )
                                expected[ c ] = analytic * 1.0 + ( 1.0 - analytic ) * Encode( Quadrant[ behindQuadrant ][ c ] ); // the blend of the hardware happens on encoded colours
                        }
                        else
                        {
                            ASSERT_TRUE( evaluator.Evaluate( "emissive", context, out, width ) );
                            for ( UInt32 c=0; c<3; ++c )
                                expected[ c ] = Encode( out[ c ] );
                            ASSERT_TRUE( ::fabs( out[ 0 ] - depth * 0.1 ) < 1e-4 && ::fabs( out[ 1 ] - behindDepth * 0.1 ) < 1e-4 );
                        }
                        for ( UInt32 c=0; c<3; ++c )
                        {
                            const Float64 deviation = ::fabs( (Float64) scene.Byte( x, y, c ) - ByteValue( expected[ c ] ) );
                            if ( deviation > worst )
                                worst = deviation;
                        }
                        ++compared;
                    }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneTexture tests: variant " << variant << ": " << compared << " pixels, the largest deviation " << worst << " / 255" );
                ASSERT_TRUE( compared > 200 );
                // the 16 bit float colour of the scene and the 8 bit target: 1.5/255 on the rounding of the depth and the colour
                ASSERT_TRUE( worst <= 2.5 );
                compositor.Destroy();
                RemoveMaterial( names[ variant ] );
                RemoveBackground();
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneTexture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The quadrant of the background that the refracted ray of the pixel of the pane ends at (Snell's law at the pane, followed to the background plane); false when no ray */
bool
RefractedQuadrant( const CLookTestScene& scene, UInt32 x, UInt32 y, Float64 ior, UInt32& quadrant, Float64& hitX, Float64& hitY, bool& isRefracted )
{GUCEF_TRACE;

    Ogre::Vector3 point;
    Float64 depth = 0.0;
    if ( !PanePoint( scene, x, y, point, depth ) )
        return false;
    const Float64 position[ 3 ] = { point.x, point.y, point.z - CameraZ };
    const Float64 length = sqrt( position[ 0 ] * position[ 0 ] + position[ 1 ] * position[ 1 ] + position[ 2 ] * position[ 2 ] );
    const Float64 incident[ 3 ] = { position[ 0 ] / length, position[ 1 ] / length, position[ 2 ] / length };
    Float64 normal[ 3 ] = { sin( PaneAngle ), 0.0, cos( PaneAngle ) };
    Float64 cosine = normal[ 0 ] * incident[ 0 ] + normal[ 1 ] * incident[ 1 ] + normal[ 2 ] * incident[ 2 ];
    if ( cosine >= 0.0 )
    {
        for ( UInt32 c=0; c<3; ++c )
            normal[ c ] = -normal[ c ];
        cosine = -cosine;
    }
    const Float64 behindDepth = CameraZ - BackgroundZ;
    Float64 direction[ 3 ] = { incident[ 0 ], incident[ 1 ], incident[ 2 ] };
    isRefracted = false;
    if ( ior > 1.0 )
    {
        const Float64 eta = 1.0 / ior;
        const Float64 k = 1.0 - eta * eta * ( 1.0 - cosine * cosine );
        if ( k > 0.0 )
        {
            Float64 refracted[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
                refracted[ c ] = eta * incident[ c ] - ( eta * cosine + sqrt( k ) ) * normal[ c ];
            if ( -refracted[ 2 ] > 1e-4 )
            {
                for ( UInt32 c=0; c<3; ++c )
                    direction[ c ] = refracted[ c ];
                isRefracted = true;
            }
        }
    }
    // the point where the ray reaches the depth of the scene behind the pixel
    const Float64 t = ( behindDepth + position[ 2 ] ) / -direction[ 2 ];
    hitX = position[ 0 ] + direction[ 0 ] * t;
    hitY = position[ 1 ] + direction[ 1 ] * t;
    quadrant = ( hitY < 0.0 ? 2 : 0 ) + ( hitX > 0.0 ? 1 : 0 );
    return true;
}

void
TestRefraction( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SceneTexture: a refraction pane (indexOfRefraction 1.5 and 1.0) over a background of four quadrants shows the colour that Snell's law at the pane and the depth of the background give, away from the quadrant edges" )
        try
        {
            BackgroundZ = -4.0;
            const Float64 iors[ 2 ] = { 1.5, 1.0 };
            UInt32 differing[ 2 ] = { 0, 0 };
            for ( UInt32 variant=0; variant<2; ++variant )
            {
                TGraph refraction;
                refraction.shadingModel = "unlit";
                refraction.blend = "translucent";
                refraction.refractionMode = "indexOfRefraction";
                refraction.outputs[ "emissive" ] = K3( refraction, 0.0f, 0.0f, 0.0f );
                refraction.outputs[ "opacity" ] = K1( refraction, 0.0f );
                refraction.outputs[ "refraction" ] = K1( refraction, (Float32) iors[ variant ] );
                CLookTestScene scene( variant ? "pluginglueOGRE_TestApp/SceneTexture/RefractionNone" : "pluginglueOGRE_TestApp/SceneTexture/Refraction" );
                AddBackground( scene );
                ASSERT_TRUE( AddTranslucentMaterial( "SceneTexture/Refraction", refraction ) );
                AddPane( scene, "SceneTexture/Refraction" );
                TCompositor compositor;
                ASSERT_TRUE( Render( scene, compositor ) );

                UInt32 compared = 0, wrong = 0;
                for ( UInt32 y=0; y<Size; ++y )
                    for ( UInt32 x=0; x<Size; ++x )
                    {
                        UInt32 quadrant = 0;
                        Float64 hitX = 0.0, hitY = 0.0;
                        bool isRefracted = false;
                        if ( !RefractedQuadrant( scene, x, y, iors[ variant ], quadrant, hitX, hitY, isRefracted ) )
                            continue;
                        // the pixels near an edge of the quadrants take a mix of two colours
                        if ( ::fabs( hitX ) < 0.35 || ::fabs( hitY ) < 0.35 )
                            continue;
                        UInt32 unrefracted = 0;
                        Float64 ux = 0.0, uy = 0.0;
                        bool unused = false;
                        RefractedQuadrant( scene, x, y, 1.0, unrefracted, ux, uy, unused );
                        if ( ::fabs( ux ) < 0.35 || ::fabs( uy ) < 0.35 )
                            continue;
                        if ( quadrant != unrefracted )
                            ++differing[ variant ];
                        bool fits = true;
                        for ( UInt32 c=0; c<3; ++c )
                            fits = fits && ::fabs( (Float64) scene.Byte( x, y, c ) - ByteValue( Encode( Quadrant[ quadrant ][ c ] ) ) ) <= 3.0;
                        if ( !fits )
                            ++wrong;
                        ++compared;
                    }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneTexture tests: refraction " << iors[ variant ] << ": " << compared << " pixels, " << wrong << " wrong, " << differing[ variant ] << " seen through another quadrant than without refraction" );
                ASSERT_TRUE( compared > 150 );
                ASSERT_TRUE( 0 == wrong );
                compositor.Destroy();
                RemoveMaterial( "SceneTexture/Refraction" );
                RemoveBackground();
            }
            // the refraction moves the picture: pixels see another quadrant than they do without it, and the index 1 does not move it
            ASSERT_TRUE( differing[ 0 ] >= 20 );
            ASSERT_TRUE( 0 == differing[ 1 ] );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneTexture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The high dynamic range colour of every quadrant of the background in the picture of the look: a pixel of that quadrant that no pane covers */
bool
QuadrantReference( const CLookTestScene& scene, Float32 reference[ 4 ][ 3 ] )
{GUCEF_TRACE;

    static const UInt32 corners[ 4 ][ 2 ] = { { 3, 3 }, { Size - 4, 3 }, { 3, Size - 4 }, { Size - 4, Size - 4 } };
    for ( UInt32 q=0; q<4; ++q )
    {
        Ogre::Vector3 point;
        Float64 depth = 0.0;
        if ( PanePoint( scene, corners[ q ][ 0 ], corners[ q ][ 1 ], point, depth ) )
            return false;
        const Ogre::Vector3 ray = scene.PixelRay( corners[ q ][ 0 ], corners[ q ][ 1 ] );
        const Float64 tBack = ( CameraZ - BackgroundZ ) / -ray.z;
        if ( ( ( ray.y * tBack < 0.0 ? 2 : 0 ) + ( ray.x * tBack > 0.0 ? 1 : 0 ) ) != q )
            return false;
        for ( UInt32 c=0; c<3; ++c )
            reference[ q ][ c ] = scene.Hdr( corners[ q ][ 0 ], corners[ q ][ 1 ], c );
        if ( reference[ q ][ 0 ] + reference[ q ][ 1 ] + reference[ q ][ 2 ] <= 0.0f )
            return false;
    }
    return true;
}

/** The normal and the ambient occlusion of the opaque scene, which are made from its depth: a pane in front of two walls that meet in a corner of 90 degrees */
void
TestSceneNormalAndOcclusion( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SceneTexture: a pane over a corner of two walls shows the normals of the walls (sceneTexture 2) and their ambient occlusion (sceneTexture 3), dark in the corner, bright away from it and 1 without ambient occlusion" )
        try
        {
            const Float32 slope = 0.70710678f;
            const Float32 cornerZ = -2.0f, length = 6.0f;
            const char* const wallNames[ 2 ] = { "SceneTexture/WallLeft", "SceneTexture/WallRight" };
            Float64 inCorner[ 4 ] = { 0.0, 0.0, 0.0, 0.0 }, away[ 4 ] = { 0.0, 0.0, 0.0, 0.0 };
            for ( UInt32 variant=0; variant<4; ++variant )
            {
                TGraph graph;
                graph.shadingModel = "unlit";
                graph.blend = "translucent";
                CORE::CDataNode attributes;
                attributes.SetAttribute( "id", 0 == variant ? 2 : 3 );
                const Int32 value = graph.AddNode( "sceneTexture", TIds(), 4, &attributes );
                graph.outputs[ "opacity" ] = K1( graph, 1.0f );
                graph.outputs[ "emissive" ] = 0 == variant ? Op( graph, "add", Ids( Op( graph, "mul", Ids( Swizzle( graph, value, "xyz" ), K1( graph, 0.5f ) ), 3 ), K1( graph, 0.5f ) ), 3 ) : Swizzle( graph, value, "xxx" );

                CLookTestScene scene( "pluginglueOGRE_TestApp/SceneTexture/Corner" );
                const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
                for ( UInt32 w=0; w<2; ++w )
                {
                    const Float32 side = 0 == w ? -1.0f : 1.0f;
                    MakeGraphUnlitMaterial( wallNames[ w ], TestGroup, Quadrant[ w ] );
                    scene.AddOrientedSquare( wallNames[ w ], TestGroup, length, Ogre::Vector3( side * 0.5f * length * slope, 0.0f, cornerZ + 0.5f * length * slope ),
                                             Ogre::Vector3( slope, 0.0f, side * slope ), Ogre::Vector3::UNIT_Y, white );
                }
                ASSERT_TRUE( AddTranslucentMaterial( "SceneTexture/Corner", graph ) );
                scene.AddOrientedSquare( "SceneTexture/Corner", TestGroup, 2.0f, Ogre::Vector3( 0.0f, 0.0f, 2.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );
                TCompositor compositor;
                TCompositor::SetSharedOcclusion( 3 == variant ? 3.0f : 1.0f, 0.3f, 1.0f, 2 == variant ? 0.0f : 1.0f );
                const bool isDrawn = Render( scene, compositor );
                TCompositor::SetSharedOcclusion( 0.0f, 0.0f, 1.0f, 0.0f );
                ASSERT_TRUE( isDrawn );

                UInt32 compared = 0, corner = 0, open = 0;
                Float64 worst = 0.0;
                for ( UInt32 y=0; y<Size; ++y )
                    for ( UInt32 x=0; x<Size; ++x )
                    {
                        const Ogre::Vector3 ray = scene.PixelRay( x, y );
                        const Float64 paneT = ( CameraZ - 2.0 ) / -ray.z;
                        if ( ::fabs( ray.x * paneT ) > 0.9 || ::fabs( ray.y * paneT ) > 0.9 )
                            continue;
                        // the walls are z = cornerZ + |x|
                        const Float64 t = ( CameraZ - cornerZ ) / ( ::fabs( ray.x ) - ray.z );
                        const Float64 hitX = ray.x * t;
                        if ( 0 == variant )
                        {
                            // the pixels next to the corner see both walls
                            if ( ::fabs( hitX ) < 0.2 )
                                continue;
                            const Float64 normal[ 3 ] = { hitX < 0.0 ? slope : -slope, 0.0, slope };
                            for ( UInt32 c=0; c<3; ++c )
                            {
                                const Float64 deviation = ::fabs( (Float64) scene.Byte( x, y, c ) - ByteValue( Encode( normal[ c ] * 0.5 + 0.5 ) ) );
                                worst = deviation > worst ? deviation : worst;
                            }
                            ++compared;
                            continue;
                        }
                        const Float64 visibility = ::pow( scene.Byte( x, y, 0 ) / 255.0, 2.2 );
                        if ( ::fabs( hitX ) < 0.2 )
                        {
                            inCorner[ variant ] += visibility;
                            ++corner;
                        }
                        else
                        if ( ::fabs( hitX ) > 1.0 )
                        {
                            away[ variant ] += visibility;
                            ++open;
                        }
                    }
                if ( 0 == variant )
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneTexture tests: scene normals: " << compared << " pixels, the largest deviation " << worst << " / 255" );
                    ASSERT_TRUE( compared > 200 );
                    ASSERT_TRUE( worst <= 3.0 );
                }
                else
                {
                    ASSERT_TRUE( corner > 20 && open > 20 );
                    inCorner[ variant ] /= corner;
                    away[ variant ] /= open;
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneTexture tests: scene occlusion: " << inCorner[ variant ] << " in the corner, " << away[ variant ] << " away from it" );
                }
                compositor.Destroy();
                RemoveMaterial( "SceneTexture/Corner" );
                for ( UInt32 w=0; w<2; ++w )
                    RemoveMaterial( wallNames[ w ] );
            }
            ASSERT_TRUE( inCorner[ 1 ] < away[ 1 ] - 0.1 );
            ASSERT_TRUE( away[ 1 ] > 0.95 );
            // half of the light reaches a point of a wall next to a wall that stands on it; the four samples of a direction find a part of that wall
            ASSERT_TRUE( inCorner[ 3 ] > 0.45 && inCorner[ 3 ] < 0.75 && inCorner[ 3 ] < inCorner[ 1 ] );
            ASSERT_TRUE( inCorner[ 2 ] > 0.99 && away[ 2 ] > 0.99 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneTexture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A scene look with a fixed exposure and no tonemapper */
MATERIAL::CSceneLookDefinition
LinearLook( void )
{GUCEF_TRACE;

    MATERIAL::CSceneLookDefinition definition;
    definition.lightingUnits = "physical";
    definition.look.overrides = MATERIAL::CLookSettings::OVERRIDE_EXPOSURE | MATERIAL::CLookSettings::OVERRIDE_TONEMAP;
    definition.look.exposureMode = MATERIAL::CLookSettings::EXPOSUREMODE_FIXED;
    definition.look.exposureEv100 = 15.0f;
    definition.look.tonemapper = MATERIAL::CLookSettings::TONEMAPPER_NONE;
    return definition;
}

void
TestRefractionWithSceneLook( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SceneTexture: with a scene look on the viewport (the compositor of the scene textures first in the chain) a refraction pane shows the high dynamic range colour of the background that Snell's law gives, in the linear colours of the look" )
        try
        {
            BackgroundZ = -4.0;
            TGraph refraction;
            refraction.shadingModel = "unlit";
            refraction.blend = "translucent";
            refraction.refractionMode = "indexOfRefraction";
            refraction.outputs[ "emissive" ] = K3( refraction, 0.0f, 0.0f, 0.0f );
            refraction.outputs[ "opacity" ] = K1( refraction, 0.0f );
            refraction.outputs[ "refraction" ] = K1( refraction, 1.5f );

            CLookTestScene scene( "pluginglueOGRE_TestApp/SceneTexture/WithLook" );
            AddBackground( scene );
            ASSERT_TRUE( AddTranslucentMaterial( "SceneTexture/RefractionLook", refraction ) );
            AddPane( scene, "SceneTexture/RefractionLook" );

            PLUGINGLUE::OGRE::CSceneLook look;
            const MATERIAL::CSceneLookDefinition definition = LinearLook();
            CORE::CString problem;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, definition, TestGroup, problem ) );

            TCompositor compositor;
            ASSERT_TRUE( compositor.Create( scene.viewport, TestGroup, problem ) );
            for ( UInt32 frame=0; frame<4; ++frame )
            {
                compositor.Update();
                scene.Draw( &look );
            }
            ASSERT_TRUE( compositor.IsRunning() );

            Float32 reference[ 4 ][ 3 ];
            ASSERT_TRUE( QuadrantReference( scene, reference ) );

            UInt32 compared = 0, wrong = 0, differing = 0;
            for ( UInt32 y=0; y<Size; ++y )
                for ( UInt32 x=0; x<Size; ++x )
                {
                    UInt32 quadrant = 0, unrefracted = 0;
                    Float64 hitX = 0.0, hitY = 0.0, ux = 0.0, uy = 0.0;
                    bool isRefracted = false, unused = false;
                    if ( !RefractedQuadrant( scene, x, y, 1.5, quadrant, hitX, hitY, isRefracted ) )
                        continue;
                    RefractedQuadrant( scene, x, y, 1.0, unrefracted, ux, uy, unused );
                    if ( ::fabs( hitX ) < 0.35 || ::fabs( hitY ) < 0.35 || ::fabs( ux ) < 0.35 || ::fabs( uy ) < 0.35 )
                        continue;
                    if ( quadrant != unrefracted )
                        ++differing;
                    bool fits = true;
                    for ( UInt32 c=0; c<3; ++c )
                        fits = fits && ::fabs( scene.Hdr( x, y, c ) - reference[ quadrant ][ c ] ) <= 0.02f * reference[ quadrant ][ c ] + 1.0e-4f;
                    if ( !fits )
                        ++wrong;
                    ++compared;
                }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneTexture tests: with a scene look: " << compared << " pixels, " << wrong << " wrong, " << differing << " seen through another quadrant than without refraction" );
            ASSERT_TRUE( compared > 150 );
            ASSERT_TRUE( 0 == wrong );
            ASSERT_TRUE( differing >= 20 );
            compositor.Destroy();
            look.Destroy();
            RemoveMaterial( "SceneTexture/RefractionLook" );
            RemoveBackground();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneTexture tests: " << e.getFullDescription() );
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
TestSceneColourValueWithSceneLook( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SceneTexture: with a scene look a graph that draws the sceneColor as its emissive colour shows the colour of the scene behind it, not that colour exposed twice" )
        try
        {
            BackgroundZ = -4.0;
            TGraph copy;
            copy.shadingModel = "unlit";
            copy.blend = "translucent";
            copy.outputs[ "emissive" ] = Op( copy, "sceneColor", TIds(), 3 );
            copy.outputs[ "opacity" ] = K1( copy, 1.0f );

            CLookTestScene scene( "pluginglueOGRE_TestApp/SceneTexture/ColourWithLook" );
            AddBackground( scene );
            ASSERT_TRUE( AddTranslucentMaterial( "SceneTexture/ColourLook", copy ) );
            AddPane( scene, "SceneTexture/ColourLook" );
            PLUGINGLUE::OGRE::CSceneLook look;
            CORE::CString problem;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, LinearLook(), TestGroup, problem ) );
            TCompositor compositor;
            ASSERT_TRUE( compositor.Create( scene.viewport, TestGroup, problem ) );
            for ( UInt32 frame=0; frame<4; ++frame )
            {
                compositor.Update();
                scene.Draw( &look );
            }
            ASSERT_TRUE( compositor.IsRunning() );
            Float32 reference[ 4 ][ 3 ];
            ASSERT_TRUE( QuadrantReference( scene, reference ) );

            UInt32 compared = 0, wrong = 0;
            for ( UInt32 y=0; y<Size; ++y )
                for ( UInt32 x=0; x<Size; ++x )
                {
                    UInt32 quadrant = 0;
                    Float64 hitX = 0.0, hitY = 0.0;
                    bool isRefracted = false;
                    if ( !RefractedQuadrant( scene, x, y, 1.0, quadrant, hitX, hitY, isRefracted ) || ::fabs( hitX ) < 0.35 || ::fabs( hitY ) < 0.35 )
                        continue;
                    bool fits = true;
                    for ( UInt32 c=0; c<3; ++c )
                        fits = fits && ::fabs( scene.Hdr( x, y, c ) - reference[ quadrant ][ c ] ) <= 0.02f * reference[ quadrant ][ c ] + 1.0e-4f;
                    if ( !fits )
                        ++wrong;
                    ++compared;
                }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneTexture tests: scene colour as a value with a scene look: " << compared << " pixels, " << wrong << " wrong" );
            ASSERT_TRUE( compared > 150 );
            ASSERT_TRUE( 0 == wrong );
            compositor.Destroy();
            look.Destroy();
            RemoveMaterial( "SceneTexture/ColourLook" );
            RemoveBackground();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SceneTexture tests: " << e.getFullDescription() );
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
PerformSceneTextureTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.SceneTexture" );

    TestCompilerWithoutGpu();
    TestDepthFadeAndSceneInputs();
    TestSceneNormalAndOcclusion();
    TestRefraction();
    TestRefractionWithSceneLook();
    TestSceneColourValueWithSceneLook();
}

/*-------------------------------------------------------------------------*/
