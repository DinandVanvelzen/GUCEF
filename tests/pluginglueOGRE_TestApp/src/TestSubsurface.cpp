/*
 *  pluginglueOGRE_TestApp: Tests of the screen space subsurface scattering pass of the scene look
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
#include <algorithm>

#include "OgreMaterialManager.h"
#include "OgreScriptCompiler.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreShaderGenerator.h"
#include "OgreCompositorManager.h"
#include "OgreCompositorChain.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreCompositor.h"
#include "OgreCompositorInstance.h"
#include "OgreException.h"
#include "OgreSceneNode.h"
#include "OgreSceneManager.h"
#include "OgreLight.h"
#include "OgreShadowCameraSetupPSSM.h"
#include "OgreCamera.h"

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

#ifndef GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#include "gucefMATERIAL_CSubsurfaceProfile.h"
#define GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#endif /* GUCEF_MATERIAL_CSUBSURFACEPROFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#include "pluginglueOGRE_CSubsurfaceCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H
#include "pluginglueOGRE_CSubsurfaceSchemeSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACEPROFILELIBRARY_H
#include "pluginglueOGRE_CSubsurfaceProfileLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACEPROFILELIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACEPROFILELIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#include "pluginglueOGRE_COgreShaderTechniqueResolver.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H ? */

#include "TestRenderScene.h"
#include "TestSubsurface.h"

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
typedef PLUGINGLUE::OGRE::CSubsurfaceCompositor TCompositor;
typedef GUCEF::vector< Float32 > TFloatVector;

const char* const TestGroup = RenderTestGroup;
const UInt32 Size = RenderTargetSize;

/** The projection of the camera of CLookTestScene: the vertical field of view and the aspect ratio 1 */
Float64
ProjectionScale( void )
{GUCEF_TRACE;

    return 1.0 / ::tan( 0.5 * (Float64) RenderFieldOfView );
}

/** What the screen shows of a plane z = 'z': the view depth 5 - z of the camera at ( 0, 0, 5 ) */
Float64
ViewDepth( Float64 z )
{GUCEF_TRACE;

    return 5.0 - z;
}

TDefinition
FixedLook( void )
{GUCEF_TRACE;

    TDefinition definition;
    definition.lightingUnits = "physical";
    definition.look.overrides = PLUGINGLUE::OGRE::CLookSettings::OVERRIDE_EXPOSURE | PLUGINGLUE::OGRE::CLookSettings::OVERRIDE_TONEMAP;
    definition.look.exposureMode = PLUGINGLUE::OGRE::CLookSettings::EXPOSUREMODE_FIXED;
    definition.look.exposureEv100 = 1.0f;
    definition.look.tonemapper = PLUGINGLUE::OGRE::CLookSettings::TONEMAPPER_NONE;
    return definition;
}

/** A profile that scatters over 'meanFreePath' metres in red, 0.6 of it in green and 0.3 in blue */
MATERIAL::CSubsurfaceProfile
MakeProfile( Float32 meanFreePath )
{GUCEF_TRACE;

    MATERIAL::CSubsurfaceProfile profile;
    profile.meanFreePath[ 0 ] = meanFreePath;
    profile.meanFreePath[ 1 ] = meanFreePath * 0.6f;
    profile.meanFreePath[ 2 ] = meanFreePath * 0.3f;
    return profile;
}

bool
AddProfile( const CORE::CString& resource, const MATERIAL::CSubsurfaceProfile& profile )
{GUCEF_TRACE;

    CORE::CString problem;
    return PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetSubsurfaceProfileLibrary().Add( resource, profile, problem );
}

/**
 *  A lit material of the model subsurfaceProfile: the base colour 'base', the emissive colour 'emissive' (the specular output of the
 *  split variant), the ambient light of the scene as the only light; 'blend' is the blend of the graph
 */
bool
AddSubsurfaceMaterial( const CORE::CString& name, const Float32 base[ 3 ], const Float32 emissive[ 3 ], const CORE::CString& resource, bool split,
                       const char* blend = "opaque", bool receivesShadows = false, const char* model = "subsurfaceProfile", const Float32* thickness = GUCEF_NULL )
{GUCEF_TRACE;

    MATERIAL::CMaterialGraph graph;
    graph.shadingModel = model;
    if ( CORE::CString( model ) == "subsurfaceProfile" )
        graph.subsurfaceProfile = resource;
    graph.blend = blend;
    if ( CORE::CString( blend ) != "opaque" && CORE::CString( blend ) != "masked" )
        graph.translucencyLighting = "surfacePerPixel";
    const Float32 zero = 0.0f, roughness = 0.5f;
    graph.outputs[ "baseColor" ] = graph.AddConstant( base, 3 );
    graph.outputs[ "metallic" ] = graph.AddConstant( &zero, 1 );
    graph.outputs[ "roughness" ] = graph.AddConstant( &roughness, 1 );
    graph.outputs[ "emissive" ] = graph.AddConstant( emissive, 3 );
    if ( GUCEF_NULL != thickness )
        graph.outputs[ "thickness" ] = graph.AddConstant( thickness, 1 );

    CORE::CString problem;
    PLUGINGLUE::OGRE::CMaterialGraphLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary();
    library.Remove( name.C_String() );
    if ( !library.Add( name.C_String(), graph, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: the graph " << name << " is refused: " << problem );
        return false;
    }
    const Ogre::String materialName = name.C_String();
    const Ogre::String materialModel = model;
    const Ogre::String script = "material " + materialName + "\n{\n technique\n {\n  pass\n  {\n   lighting on\n   ambient 1 1 1 1\n   diffuse 1 1 1 1\n   cull_hardware none\n" +
                                ( CORE::CString( blend ) == "opaque" ? "" : "   scene_blend alpha_blend\n" ) +
                                "   rtshader_system\n   {\n    gucef_transform graph \"" + materialName + "\"\n    gucef_material_graph \"" + materialName + "\"\n"
                                "    gucef_lighting " + materialModel + ( split ? " split on" : "" ) + "\n" + ( receivesShadows ? "    shadow_mapping light_count 1\n" : "" ) + "   }\n  }\n }\n}\n";
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, TestGroup );
    return true;
}

/** Takes a material out of the shader generator and the material manager, so that the generator does not try it again for other scenes */
void
RemoveMaterial( const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( name.C_String(), TestGroup );
    if ( material )
    {
        Ogre::RTShader::ShaderGenerator::getSingleton().removeAllShaderBasedTechniques( *material );
        Ogre::MaterialManager::getSingleton().remove( material );
    }
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary().Remove( name.C_String() );
}

/** The first and the second output of the subsurface pass of the last frame: view depth and diffuse light, coverage and specular light */
bool
ReadBuffer( const TLook& look, UInt32 index, TFloatVector& values )
{GUCEF_TRACE;

    Ogre::CompositorInstance* instance = look.GetSubsurfaceCompositor().GetInstance();
    if ( GUCEF_NULL == instance )
        return false;
    Ogre::TexturePtr texture = instance->getTextureInstance( "buffer", index );
    if ( !texture )
        return false;
    values.resize( (size_t) Size * Size * 4 );
    texture->getBuffer()->blitToMemory( Ogre::PixelBox( Size, Size, 1, Ogre::PF_FLOAT32_RGBA, &values[ 0 ] ) );
    return true;
}

/** The scene value of the pixel of the last Draw() of 'scene' */
void
CopyHdr( const CLookTestScene& scene, TFloatVector& hdr )
{GUCEF_TRACE;

    hdr = scene.hdr;
}

/**
 *  The subsurface pass on the CPU: the diffuse light of every pixel (rgb, 'Size' x 'Size') blurred along x then along y with the kernel
 *  of CSubsurfaceProfile::BuildSeparableKernel. The step along an axis is the offset in metres times P / ( 2 depth ) of the width of the
 *  target ( P: the projection scale of the camera, depth: the view depth of the pixel ), the sample is the texel under that position (the
 *  edges of the target repeat their texels); a sample is replaced by the centre pixel by s = saturate( 300 P R | depth - depth' | ), R the
 *  largest offset of the kernel, and entirely when it is not covered.
 */
void
BlurOnCpu( const TFloatVector& diffuse, const GUCEF::vector< Float64 >& depth, const GUCEF::vector< bool >& covered, const MATERIAL::CSubsurfaceProfile& profile,
           TFloatVector& blurred )
{GUCEF_TRACE;

    const UInt32 samples = TCompositor::KernelSamples;
    Float32 offsets[ samples ];
    Float32 weights[ 3 * samples ];
    if ( !profile.BuildSeparableKernel( TCompositor::KernelTaps, TCompositor::KernelRange, offsets, weights ) )
    {
        blurred = diffuse;
        return;
    }
    const Float64 projection = ProjectionScale();
    const Float64 reach = offsets[ TCompositor::KernelTaps - 1 ];
    TFloatVector source = diffuse;
    for ( UInt32 axis=0; axis<2; ++axis )
    {
        TFloatVector target( source.size(), 0.0f );
        for ( UInt32 y=0; y<Size; ++y )
        {
            for ( UInt32 x=0; x<Size; ++x )
            {
                const size_t centre = (size_t) y * Size + x;
                if ( !covered[ centre ] )
                {
                    for ( UInt32 c=0; c<3; ++c )
                        target[ centre * 3 + c ] = source[ centre * 3 + c ];
                    continue;
                }
                Float64 sum[ 3 ] = { 0.0, 0.0, 0.0 };
                for ( UInt32 i=0; i<samples; ++i )
                {
                    // the position of the sample in texels
                    const Float64 step = (Float64) offsets[ i ] * projection / ( 2.0 * depth[ centre ] ) * (Float64) Size;
                    Int32 sx = (Int32) x, sy = (Int32) y;
                    if ( 0 == axis )
                        sx = (Int32) ::floor( (Float64) x + 0.5 + step );
                    else
                        sy = (Int32) ::floor( (Float64) y + 0.5 + step );
                    sx = std::min( std::max( sx, 0 ), (Int32) Size - 1 );
                    sy = std::min( std::max( sy, 0 ), (Int32) Size - 1 );
                    const size_t other = (size_t) sy * Size + sx;
                    Float64 s = 1.0;
                    if ( covered[ other ] )
                        s = std::min( 1.0, 300.0 * projection * reach * ::fabs( depth[ centre ] - depth[ other ] ) );
                    for ( UInt32 c=0; c<3; ++c )
                    {
                        const Float64 colour = (Float64) source[ other * 3 + c ] * ( 1.0 - s ) + (Float64) source[ centre * 3 + c ] * s;
                        sum[ c ] += (Float64) weights[ 3 * i + c ] * colour;
                    }
                }
                for ( UInt32 c=0; c<3; ++c )
                    target[ centre * 3 + c ] = (Float32) sum[ c ];
            }
        }
        source = target;
    }
    blurred = source;
}

Float64
Tolerance( Float64 expected )
{GUCEF_TRACE;

    return 0.004 * ::fabs( expected ) + 2.0e-4;
}

/** The rgb of the scene values of an RGBA image */
void
ToRgb( const TFloatVector& rgba, TFloatVector& rgb )
{GUCEF_TRACE;

    rgb.resize( rgba.size() / 4 * 3 );
    for ( size_t i=0; i<rgba.size() / 4; ++i )
    {
        rgb[ i * 3 + 0 ] = rgba[ i * 4 + 0 ];
        rgb[ i * 3 + 1 ] = rgba[ i * 4 + 1 ];
        rgb[ i * 3 + 2 ] = rgba[ i * 4 + 2 ];
    }
}

/** The largest difference of two images (rgb, scene values) relative to the tolerance of the values: 1 is at the tolerance */
Float64
LargestDeviation( const TFloatVector& expected, const TFloatVector& actual, UInt32& worstPixel )
{GUCEF_TRACE;

    Float64 worst = 0.0;
    worstPixel = 0;
    for ( size_t i=0; i<expected.size(); ++i )
    {
        const Float64 deviation = ::fabs( (Float64) expected[ i ] - (Float64) actual[ i ] ) / Tolerance( expected[ i ] );
        if ( deviation > worst )
        {
            worst = deviation;
            worstPixel = (UInt32) ( i / 3 );
        }
    }
    return worst;
}

/** A scene with the ambient light and two big squares in the planes z = 'leftZ' and z = 'rightZ', the left one right of the middle line of the view */
struct SEdgeScene
{
    CLookTestScene scene;

    SEdgeScene( const char* name ) : scene( name )
    {
        // a directional light along the view: lights both halves evenly
        scene.AddLight( Ogre::Light::LT_DIRECTIONAL, 3.14f, Ogre::Vector3( 0.0f, 0.0f, 5.0f ) );
    }

    /** A square of 12 metres whose edge is the middle line of the view (the line x = 0 of any depth), left of it or right of it, in the plane z */
    void AddHalf( const CORE::CString& material, bool left, Float32 z )
    {
        const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
        scene.AddOrientedSquare( material, TestGroup, 12.0f, Ogre::Vector3( left ? -6.0f : 6.0f, 0.0f, z ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );
    }

    /** A square of 12 metres whose edge is the middle line y = 0 of the view, above it or below it, in the plane z */
    void AddHalfVertical( const CORE::CString& material, bool above, Float32 z )
    {
        const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
        scene.AddOrientedSquare( material, TestGroup, 12.0f, Ogre::Vector3( 0.0f, above ? 6.0f : -6.0f, z ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );
    }
};

}

namespace {

/** Counts the frames in which the scene manager renders its shadow textures, and how many textures it renders */
class CShadowCounter : public Ogre::ShadowTextureListener
{
    public:

    UInt32 updates;
    size_t textures;

    CShadowCounter( void ) : updates( 0 ), textures( 0 ) {}

    virtual void shadowTexturesUpdated( size_t numberOfShadowTextures ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++updates;
        textures = numberOfShadowTextures;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
TestRegistration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubsurfaceRender: the scheme state is registered, a look makes the material scheme of the subsurface pass and the compositor, switching the feature off takes the compositor out of the chain, Destroy removes both" )
        try
        {
            Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            ASSERT_TRUE( GUCEF_NULL != generator.getSubRenderStateFactory( PLUGINGLUE::OGRE::CSubsurfaceSchemeSubRenderState::GetTypeName() ) );
            ASSERT_TRUE( TCompositor::IsSupported() );
            ASSERT_FALSE( PLUGINGLUE::OGRE::CSubsurfaceSchemeSubRenderState::IsSubsurfaceScheme( TLook::SchemeName ) );

            CLookTestScene scene( "pluginglueOGRE_TestApp/Subsurface/Registration" );
            TLook look;
            CORE::CString problem;
            ASSERT_TRUE( look.Create( scene.sceneManager, scene.viewport, FixedLook(), TestGroup, problem ) );
            ASSERT_TRUE( look.IsSubsurfaceActive() );
            const CORE::CString schemeName = look.GetSubsurfaceCompositor().GetSchemeName();
            ASSERT_TRUE( schemeName == look.GetSchemeName() + "/Subsurface" );
            ASSERT_TRUE( PLUGINGLUE::OGRE::CSubsurfaceSchemeSubRenderState::IsSubsurfaceScheme( schemeName.C_String() ) );
            ASSERT_FALSE( PLUGINGLUE::OGRE::CSubsurfaceSchemeSubRenderState::IsSubsurfaceScheme( look.GetSchemeName().C_String() ) );
            ASSERT_TRUE( generator.hasRenderState( schemeName.C_String() ) );
            // the first compositor of the chain, in front of the high dynamic range compositor, with a scene target and a target of two outputs
            Ogre::CompositorChain* chain = Ogre::CompositorManager::getSingleton().getCompositorChain( scene.viewport );
            // the bloom compositor sits between them when its data is loaded
            const size_t expectedCount = Ogre::CompositorChain::NPOS != chain->getCompositorPosition( TLook::BloomCompositorName ) ? 3 : 2;
            ASSERT_TRUE( expectedCount == chain->getNumCompositors() );
            ASSERT_TRUE( chain->getCompositor( 0 ) == look.GetSubsurfaceCompositor().GetInstance() );
            ASSERT_TRUE( chain->getCompositor( expectedCount - 1 ) == chain->getCompositor( TLook::CompositorName ) );

            // the pass runs when a material wants it
            TCompositor::ReleaseProfileSlots();
            scene.Draw( &look );
            ASSERT_FALSE( TCompositor::HasSplitMaterials() );
            ASSERT_FALSE( look.GetSubsurfaceCompositor().IsRunning() );
            TCompositor::NoteSplitMaterial();
            scene.Draw( &look );
            ASSERT_TRUE( look.GetSubsurfaceCompositor().IsRunning() && look.GetSubsurfaceCompositor().GetInstance()->getEnabled() );
            // a scene target and a target of two outputs
            ASSERT_TRUE( GUCEF_NULL != look.GetSubsurfaceCompositor().GetSceneTarget() && GUCEF_NULL != look.GetSubsurfaceCompositor().GetBufferTarget() );
            look.Enable( TLook::FEATURE_SUBSURFACE, false );
            ASSERT_FALSE( look.IsSubsurfaceActive() );
            ASSERT_FALSE( look.GetSubsurfaceCompositor().IsRunning() );
            look.Enable( TLook::FEATURE_SUBSURFACE, true );
            ASSERT_TRUE( look.IsSubsurfaceActive() );
            ASSERT_TRUE( look.GetSubsurfaceCompositor().IsRunning() );

            // a look with the feature off has no pass until it is switched on
            look.Destroy();
            ASSERT_FALSE( PLUGINGLUE::OGRE::CSubsurfaceSchemeSubRenderState::IsSubsurfaceScheme( schemeName.C_String() ) );
            ASSERT_FALSE( look.IsSubsurfaceActive() );
            TLook offLook;
            offLook.Enable( TLook::FEATURE_SUBSURFACE, false );
            ASSERT_TRUE( offLook.Create( scene.sceneManager, scene.viewport, FixedLook(), TestGroup, problem ) );
            ASSERT_FALSE( offLook.IsSubsurfaceActive() );
            ASSERT_FALSE( offLook.GetSubsurfaceCompositor().IsCreated() );
            offLook.Enable( TLook::FEATURE_SUBSURFACE, true );
            ASSERT_TRUE( offLook.IsSubsurfaceActive() );
            offLook.Destroy();
            ASSERT_FALSE( Ogre::CompositorManager::getSingleton().hasCompositorChain( scene.viewport ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SubsurfaceRender tests: " << e.getFullDescription() );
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
 *  Draws 'scene' with the pass switched on and off: the scene values of the summed variant ('off') and of the pass ('on'), and the outputs
 *  of the pass
 */
bool
DrawBoth( SEdgeScene& edge, TFloatVector& off, TFloatVector& on, TFloatVector& buffer0, TFloatVector& buffer1, Float32& exposureScale )
{GUCEF_TRACE;

    TLook look;
    CORE::CString problem;
    if ( !look.Create( edge.scene.sceneManager, edge.scene.viewport, FixedLook(), TestGroup, problem ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SubsurfaceRender tests: " << problem );
        return false;
    }
    exposureScale = look.GetCurrentExposureScale();
    look.Enable( TLook::FEATURE_SUBSURFACE, false );
    edge.scene.Draw( &look );
    edge.scene.Draw( &look );
    CopyHdr( edge.scene, off );
    look.Enable( TLook::FEATURE_SUBSURFACE, true );
    edge.scene.Draw( &look );
    edge.scene.Draw( &look );
    CopyHdr( edge.scene, on );
    const bool read = ReadBuffer( look, 0, buffer0 ) && ReadBuffer( look, 1, buffer1 );
    look.Destroy();
    return read;
}

/*-------------------------------------------------------------------------*/

void
TestBlurAgainstCpu( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubsurfaceRender: a diffuse edge on a flat surface is blurred as a CPU separable convolution with the kernel of the profile, the specular light (emissive edge) stays sharp, depth and coverage are in the alpha of the outputs" )
        try
        {
            const MATERIAL::CSubsurfaceProfile profile = MakeProfile( 0.04f );
            ASSERT_TRUE( AddProfile( "SSS/Blur.gupsss.json", profile ) );
            const Float32 red[ 3 ] = { 0.8f, 0.2f, 0.1f }, green[ 3 ] = { 0.1f, 0.7f, 0.2f };
            const Float32 glow[ 3 ] = { 0.5f, 0.0f, 0.25f }, dark[ 3 ] = { 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/Left", red, glow, "SSS/Blur.gupsss.json", true ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/Right", green, dark, "SSS/Blur.gupsss.json", true ) );

            SEdgeScene edge( "pluginglueOGRE_TestApp/Subsurface/Blur" );
            edge.AddHalf( "SSS/Left", true, 0.0f );
            edge.AddHalf( "SSS/Right", false, 0.0f );
            TFloatVector off, on, buffer0, buffer1;
            Float32 exposure = 1.0f;
            ASSERT_TRUE( DrawBoth( edge, off, on, buffer0, buffer1, exposure ) );

            // the two outputs of the surfaces: their sum is the summed (unsplit) light, the specular part has the emissive light of the left half
            TFloatVector summed, diffuse, specular, expected, actual;
            ToRgb( off, summed );
            ToRgb( buffer0, diffuse );
            ToRgb( buffer1, specular );
            {
                TFloatVector recombined( summed.size() );
                for ( size_t i=0; i<recombined.size(); ++i )
                    recombined[ i ] = diffuse[ i ] + specular[ i ];
                UInt32 worstSum = 0;
                ASSERT_TRUE( LargestDeviation( summed, recombined, worstSum ) <= 1.0 );
            }
            GUCEF::vector< Float64 > depth( (size_t) Size * Size, ViewDepth( 0.0 ) );
            GUCEF::vector< bool > covered( (size_t) Size * Size, true );
            // the diffuse edge is there and the light is not flat
            ASSERT_TRUE( ::fabs( diffuse[ ( 32 * Size + 8 ) * 3 ] - diffuse[ ( 32 * Size + 56 ) * 3 ] ) > 0.05f );
            // the specular light of the two halves differs by the emissive light only, a step of 0.25 in blue
            ASSERT_TRUE( ::fabs( ( specular[ ( 20 * Size + 8 ) * 3 + 2 ] - specular[ ( 20 * Size + 56 ) * 3 + 2 ] ) - 0.25f * exposure ) <= 2.0f * (Float32) Tolerance( 0.25f * exposure ) );
            TFloatVector blurred;
            BlurOnCpu( diffuse, depth, covered, profile, blurred );
            expected.resize( blurred.size() );
            for ( size_t i=0; i<blurred.size(); ++i )
                expected[ i ] = blurred[ i ] + specular[ i ];
            ToRgb( on, actual );
            UInt32 worst = 0;
            const Float64 deviation = LargestDeviation( expected, actual, worst );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: blur against the CPU: largest deviation " << deviation << " of the tolerance at pixel " << worst % Size << ", " << worst / Size );
            ASSERT_TRUE( deviation <= 1.0 );
            // the pass changed the picture: the blur spreads over several pixels at the edge
            UInt32 changed = 0;
            for ( UInt32 x=0; x<Size; ++x )
            {
                const size_t i = (size_t) 20 * Size + x;
                if ( ::fabs( on[ i * 4 + 1 ] - off[ i * 4 + 1 ] ) > 0.005f )
                    ++changed;
            }
            ASSERT_TRUE( changed >= 4 );
            // far from the edge nothing changes
            ASSERT_TRUE( ::fabs( on[ ( 20 * Size + 2 ) * 4 + 0 ] - off[ ( 20 * Size + 2 ) * 4 + 0 ] ) <= Tolerance( off[ ( 20 * Size + 2 ) * 4 + 0 ] ) );

            // the specular light is not blurred: the step of the specular light at the edge is the one of the specular outputs, a texel wide
            const size_t leftEdge = (size_t) 20 * Size + ( Size / 2 - 1 ), rightEdge = (size_t) 20 * Size + Size / 2;
            ASSERT_TRUE( ::fabs( ( on[ leftEdge * 4 + 2 ] - on[ rightEdge * 4 + 2 ] ) - ( ( blurred[ leftEdge * 3 + 2 ] - blurred[ rightEdge * 3 + 2 ] ) +
                                  ( specular[ leftEdge * 3 + 2 ] - specular[ rightEdge * 3 + 2 ] ) ) ) <= 2.0f * (Float32) Tolerance( 0.25f * exposure ) );
            ASSERT_TRUE( ::fabs( ( specular[ leftEdge * 3 + 2 ] - specular[ rightEdge * 3 + 2 ] ) - 0.25f * exposure ) <= 2.0f * (Float32) Tolerance( 0.25f * exposure ) );

            // the outputs of the pass: the view depth and the profile slot of the pixel
            UInt32 slot = 0;
            CORE::CString problem;
            ASSERT_TRUE( TCompositor::AcquireProfileSlot( "SSS/Blur.gupsss.json", profile, slot, problem ) );
            const size_t centre = (size_t) 32 * Size + 32;
            ASSERT_TRUE( ::fabs( buffer0[ centre * 4 + 3 ] - 5.0f ) < 1.0e-3f );
            ASSERT_TRUE( ::fabs( buffer1[ centre * 4 + 3 ] - ( 1.0f + (Float32) slot ) ) < 1.0e-6f );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SubsurfaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSS/Left" );
        RemoveMaterial( "SSS/Right" );
    GUCEF_TESTFW_TESTCASE_END
}


/*-------------------------------------------------------------------------*/

/** The largest deviation of two images (RGBA, scene values) compared on their rgb, relative to the tolerance */
Float64
ImageDeviation( const TFloatVector& expected, const TFloatVector& actual, UInt32& worstPixel )
{GUCEF_TRACE;

    TFloatVector expectedRgb, actualRgb;
    ToRgb( expected, expectedRgb );
    ToRgb( actual, actualRgb );
    return LargestDeviation( expectedRgb, actualRgb, worstPixel );
}

/*-------------------------------------------------------------------------*/

void
TestBlurVertical( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubsurfaceRender: a diffuse edge above another is blurred as the CPU separable convolution does, the vertical pass reads the depth and coverage of its own texel" )
        try
        {
            const MATERIAL::CSubsurfaceProfile profile = MakeProfile( 0.04f );
            ASSERT_TRUE( AddProfile( "SSS/BlurV.gupsss.json", profile ) );
            const Float32 red[ 3 ] = { 0.8f, 0.2f, 0.1f }, green[ 3 ] = { 0.1f, 0.7f, 0.2f }, dark[ 3 ] = { 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/Above", red, dark, "SSS/BlurV.gupsss.json", true ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/Below", green, dark, "SSS/BlurV.gupsss.json", true ) );
                    SEdgeScene edge( "pluginglueOGRE_TestApp/Subsurface/BlurVertical" );
            edge.AddHalfVertical( "SSS/Above", true, 0.0f );
            edge.AddHalfVertical( "SSS/Below", false, 0.0f );
            TFloatVector off, on, buffer0, buffer1;
            Float32 exposure = 1.0f;
            ASSERT_TRUE( DrawBoth( edge, off, on, buffer0, buffer1, exposure ) );
            TFloatVector diffuse, specular, blurred, expected, actual;
            ToRgb( buffer0, diffuse );
            ToRgb( buffer1, specular );
            const GUCEF::vector< Float64 > depth( (size_t) Size * Size, ViewDepth( 0.0 ) );
            const GUCEF::vector< bool > covered( (size_t) Size * Size, true );
            // the edge is across the rows: the two halves differ in the diffuse light
            ASSERT_TRUE( ::fabs( diffuse[ ( 8 * Size + 32 ) * 3 ] - diffuse[ ( 56 * Size + 32 ) * 3 ] ) > 0.05f );
            BlurOnCpu( diffuse, depth, covered, profile, blurred );
            expected.resize( blurred.size() );
            for ( size_t i=0; i<blurred.size(); ++i )
                expected[ i ] = blurred[ i ] + specular[ i ];
            ToRgb( on, actual );
            UInt32 worst = 0;
            const Float64 deviation = LargestDeviation( expected, actual, worst );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: vertical blur against the CPU: largest deviation " << deviation << " of the tolerance at pixel " << worst % Size << ", " << worst / Size );
            ASSERT_TRUE( deviation <= 1.0 );
            // the blur spreads over several rows at the edge
            UInt32 changed = 0;
            for ( UInt32 y=0; y<Size; ++y )
            {
                const size_t i = (size_t) y * Size + 20;
                if ( ::fabs( on[ i * 4 + 1 ] - off[ i * 4 + 1 ] ) > 0.005f )
                    ++changed;
            }
            ASSERT_TRUE( changed >= 4 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SubsurfaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSS/Above" );
        RemoveMaterial( "SSS/Below" );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestIdentityAndSplitOff( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubsurfaceRender: a profile with the radius 0 gives the unsplit render, a material without 'split on' is left alone by the pass, the specular light is not blurred" )
        try
        {
            ASSERT_TRUE( AddProfile( "SSS/Zero.gupsss.json", MakeProfile( 0.0f ) ) );
            ASSERT_TRUE( AddProfile( "SSS/Wide.gupsss.json", MakeProfile( 0.05f ) ) );
            const Float32 red[ 3 ] = { 0.8f, 0.2f, 0.1f }, green[ 3 ] = { 0.1f, 0.7f, 0.2f };
            const Float32 glow[ 3 ] = { 0.5f, 0.0f, 0.25f }, dark[ 3 ] = { 0.0f, 0.0f, 0.0f }, black[ 3 ] = { 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/ZeroLeft", red, glow, "SSS/Zero.gupsss.json", true ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/ZeroRight", green, dark, "SSS/Zero.gupsss.json", true ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/PlainLeft", red, glow, "SSS/Wide.gupsss.json", false ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/PlainRight", green, dark, "SSS/Wide.gupsss.json", false ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/GlowLeft", black, glow, "SSS/Wide.gupsss.json", true ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/GlowRight", black, dark, "SSS/Wide.gupsss.json", true ) );

            // the radius 0: the kernel is the delta, the recombined result is the unsplit render
            {
                SEdgeScene edge( "pluginglueOGRE_TestApp/Subsurface/Identity" );
                edge.AddHalf( "SSS/ZeroLeft", true, 0.0f );
                edge.AddHalf( "SSS/ZeroRight", false, 0.0f );
                TFloatVector off, on, buffer0, buffer1;
                Float32 exposure = 1.0f;
                ASSERT_TRUE( DrawBoth( edge, off, on, buffer0, buffer1, exposure ) );
                // the pass drew: both outputs hold the surface
                ASSERT_TRUE( ::fabs( buffer0[ ( 32 * Size + 32 ) * 4 + 3 ] - 5.0f ) < 1.0e-3f );
                UInt32 worst = 0;
                const Float64 deviation = ImageDeviation( off, on, worst );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: identity: largest deviation " << deviation << " of the tolerance at pixel " << worst % Size << ", " << worst / Size );
                ASSERT_TRUE( deviation <= 1.0 );
                // the edge is there
                ASSERT_TRUE( ::fabs( on[ ( 20 * Size + 8 ) * 4 ] - on[ ( 20 * Size + 56 ) * 4 ] ) > 0.05f );
            }

            // without 'split on' the material is summed in the main scheme and not drawn by the pass of the subsurface scheme
            {
                SEdgeScene edge( "pluginglueOGRE_TestApp/Subsurface/SplitOff" );
                edge.AddHalf( "SSS/PlainLeft", true, 0.0f );
                edge.AddHalf( "SSS/PlainRight", false, 0.0f );
                TFloatVector off, on, buffer0, buffer1;
                Float32 exposure = 1.0f;
                ASSERT_TRUE( DrawBoth( edge, off, on, buffer0, buffer1, exposure ) );
                UInt32 worst = 0;
                const Float64 deviation = ImageDeviation( off, on, worst );
                ASSERT_TRUE( deviation <= 1.0 );
                ASSERT_TRUE( ::fabs( on[ ( 20 * Size + 8 ) * 4 ] - on[ ( 20 * Size + 56 ) * 4 ] ) > 0.05f );
                for ( size_t i=0; i<(size_t) Size * Size; ++i )
                {
                    ASSERT_TRUE( 0.0f == buffer0[ i * 4 + 3 ] && 0.0f == buffer1[ i * 4 + 3 ] );
                }
            }

            // a surface that has no diffuse light: all of it is specular light and nothing of it is blurred
            {
                SEdgeScene edge( "pluginglueOGRE_TestApp/Subsurface/Specular" );
                edge.AddHalf( "SSS/GlowLeft", true, 0.0f );
                edge.AddHalf( "SSS/GlowRight", false, 0.0f );
                TFloatVector off, on, buffer0, buffer1;
                Float32 exposure = 1.0f;
                ASSERT_TRUE( DrawBoth( edge, off, on, buffer0, buffer1, exposure ) );
                UInt32 worst = 0;
                const Float64 deviation = ImageDeviation( off, on, worst );
                ASSERT_TRUE( deviation <= 1.0 );
                // the specular light stays sharp: the step of the emissive light at the edge is one pixel wide, in every channel
                const size_t left = (size_t) 20 * Size + Size / 2 - 1, right = (size_t) 20 * Size + Size / 2;
                ASSERT_TRUE( ::fabs( ( on[ left * 4 + 2 ] - on[ right * 4 + 2 ] ) - 0.25f * exposure ) <= 2.0 * Tolerance( 0.25f * exposure ) );
                ASSERT_TRUE( ::fabs( ( on[ left * 4 + 0 ] - on[ right * 4 + 0 ] ) - 0.5f * exposure ) <= 2.0 * Tolerance( 0.5f * exposure ) );
                ASSERT_TRUE( ::fabs( ( on[ ( 20 * Size + 4 ) * 4 + 2 ] - on[ ( 20 * Size + 60 ) * 4 + 2 ] ) - 0.25f * exposure ) <= 2.0 * Tolerance( 0.25f * exposure ) );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SubsurfaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSS/ZeroLeft" );
        RemoveMaterial( "SSS/ZeroRight" );
        RemoveMaterial( "SSS/PlainLeft" );
        RemoveMaterial( "SSS/PlainRight" );
        RemoveMaterial( "SSS/GlowLeft" );
        RemoveMaterial( "SSS/GlowRight" );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestOrientation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubsurfaceRender: the pass keeps the orientation of the picture: a scene without surfaces of the pass is the same picture with the pass on and off, top and bottom, left and right" )
        try
        {
            const Float32 top[ 3 ] = { 0.9f, 0.1f, 0.1f }, bottom[ 3 ] = { 0.1f, 0.2f, 0.8f };
            ASSERT_TRUE( MakeGraphUnlitMaterial( "SSS/Top", TestGroup, top ) );
            ASSERT_TRUE( MakeGraphUnlitMaterial( "SSS/Bottom", TestGroup, bottom ) );
            SEdgeScene edge( "pluginglueOGRE_TestApp/Subsurface/Orientation" );
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            // a square above and one below the middle line of the view, the upper one also only on the left
            edge.scene.AddOrientedSquare( "SSS/Top", TestGroup, 12.0f, Ogre::Vector3( -6.0f, 6.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );
            edge.scene.AddOrientedSquare( "SSS/Bottom", TestGroup, 12.0f, Ogre::Vector3( 0.0f, -6.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );
            TFloatVector off, on, buffer0, buffer1;
            Float32 exposure = 1.0f;
            ASSERT_TRUE( DrawBoth( edge, off, on, buffer0, buffer1, exposure ) );
            UInt32 worst = 0;
            ASSERT_TRUE( ImageDeviation( off, on, worst ) <= 1.0 );
            // the pictures are not flat: the red top left, the blue bottom
            const size_t topLeft = (size_t) 8 * Size + 8, bottomLeft = (size_t) 56 * Size + 8;
            ASSERT_TRUE( ::fabs( on[ topLeft * 4 ] - on[ bottomLeft * 4 ] ) > 0.05f || ::fabs( on[ topLeft * 4 + 2 ] - on[ bottomLeft * 4 + 2 ] ) > 0.05f );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SubsurfaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSS/Top" );
        RemoveMaterial( "SSS/Bottom" );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestDepthAndCoverage( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubsurfaceRender: the blur does not cross a depth discontinuity or the border of the covered surface, a surface in front of the pass hides it (shared depth)" )
        try
        {
            const MATERIAL::CSubsurfaceProfile profile = MakeProfile( 0.05f );
            ASSERT_TRUE( AddProfile( "SSS/Depth.gupsss.json", profile ) );
            const Float32 red[ 3 ] = { 0.8f, 0.2f, 0.1f }, green[ 3 ] = { 0.1f, 0.7f, 0.2f }, dark[ 3 ] = { 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/DepthLeft", red, dark, "SSS/Depth.gupsss.json", true ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/DepthRight", green, dark, "SSS/Depth.gupsss.json", true ) );

            // a depth discontinuity: the left half at 5 m, the right half at 6 m. Every pixel keeps the colour of its own surface
            {
                SEdgeScene edge( "pluginglueOGRE_TestApp/Subsurface/Depth" );
                edge.AddHalf( "SSS/DepthLeft", true, 0.0f );
                edge.AddHalf( "SSS/DepthRight", false, -1.0f );
                TFloatVector off, on, buffer0, buffer1;
                Float32 exposure = 1.0f;
                ASSERT_TRUE( DrawBoth( edge, off, on, buffer0, buffer1, exposure ) );
                TFloatVector summed, diffuse, specular, expected;
                ToRgb( off, summed );
                ToRgb( buffer0, diffuse );
                ToRgb( buffer1, specular );
                GUCEF::vector< Float64 > depth( (size_t) Size * Size );
                GUCEF::vector< bool > covered( (size_t) Size * Size, true );
                for ( UInt32 y=0; y<Size; ++y )
                    for ( UInt32 x=0; x<Size; ++x )
                        depth[ (size_t) y * Size + x ] = x < Size / 2 ? ViewDepth( 0.0 ) : ViewDepth( -1.0 );
                BlurOnCpu( diffuse, depth, covered, profile, expected );
                for ( size_t i=0; i<expected.size(); ++i )
                    expected[ i ] += specular[ i ];
                TFloatVector actual;
                ToRgb( on, actual );
                UInt32 worst = 0;
                const Float64 deviation = LargestDeviation( expected, actual, worst );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: depth edge: largest deviation " << deviation << " of the tolerance at pixel " << worst % Size << ", " << worst / Size );
                ASSERT_TRUE( deviation <= 1.0 );
                // the rule holds the colours apart: the pixels next to the edge have the colour of their own side
                ASSERT_TRUE( ImageDeviation( off, on, worst ) <= 1.0 );
                // both depths are in the output
                ASSERT_TRUE( ::fabs( buffer0[ ( 20 * Size + 8 ) * 4 + 3 ] - 5.0f ) < 1.0e-3f );
                ASSERT_TRUE( ::fabs( buffer0[ ( 20 * Size + 56 ) * 4 + 3 ] - 6.0f ) < 1.0e-3f );
            }

            // the border of the covered surface: the right half is background
            {
                SEdgeScene edge( "pluginglueOGRE_TestApp/Subsurface/Coverage" );
                edge.AddHalf( "SSS/DepthLeft", true, 0.0f );
                TFloatVector off, on, buffer0, buffer1;
                Float32 exposure = 1.0f;
                ASSERT_TRUE( DrawBoth( edge, off, on, buffer0, buffer1, exposure ) );
                UInt32 worst = 0;
                ASSERT_TRUE( ImageDeviation( off, on, worst ) <= 1.0 );
                for ( UInt32 x=0; x<Size; ++x )
                {
                    const size_t i = (size_t) 20 * Size + x;
                    if ( x < Size / 2 )
                    {
                        ASSERT_TRUE( buffer0[ i * 4 + 3 ] > 4.0f && buffer1[ i * 4 + 3 ] > 0.5f );
                    }
                    else
                    {
                        ASSERT_TRUE( 0.0f == buffer0[ i * 4 + 3 ] && 0.0f == buffer1[ i * 4 + 3 ] );
                    }
                }
            }

            // a surface in front of the pass hides it: the surface of the pass is at 1 m behind the plane z = 0, which is covered on the
            // right half by an unlit surface
            {
                const Float32 unlit[ 3 ] = { 0.25f, 0.5f, 0.75f };
                ASSERT_TRUE( MakeGraphUnlitMaterial( "SSS/Unlit", TestGroup, unlit ) );
                SEdgeScene edge( "pluginglueOGRE_TestApp/Subsurface/Occlusion" );
                const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
                edge.scene.AddOrientedSquare( "SSS/DepthLeft", TestGroup, 12.0f, Ogre::Vector3( 0.0f, 0.0f, -1.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );
                edge.AddHalf( "SSS/Unlit", false, 0.0f );
                TFloatVector off, on, buffer0, buffer1;
                Float32 exposure = 1.0f;
                ASSERT_TRUE( DrawBoth( edge, off, on, buffer0, buffer1, exposure ) );
                UInt32 worst = 0;
                ASSERT_TRUE( ImageDeviation( off, on, worst ) <= 1.0 );
                // the pass drew behind the covered half only
                ASSERT_TRUE( ::fabs( buffer0[ ( 20 * Size + 8 ) * 4 + 3 ] - 6.0f ) < 1.0e-3f );
                ASSERT_TRUE( 0.0f == buffer0[ ( 20 * Size + 56 ) * 4 + 3 ] && 0.0f == buffer1[ ( 20 * Size + 56 ) * 4 + 3 ] );
                // the hidden half shows the unlit surface at its own value
                ASSERT_TRUE( ::fabs( on[ ( 20 * Size + 56 ) * 4 + 1 ] - 0.5f * exposure ) <= Tolerance( 0.5f * exposure ) );
                RemoveMaterial( "SSS/Unlit" );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SubsurfaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSS/DepthLeft" );
        RemoveMaterial( "SSS/DepthRight" );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestShadowsRenderOnce( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubsurfaceRender: the shadow maps of a frame are rendered once with the subsurface pass running as without it, and the picture is that of the unsplit scene" )
        try
        {
            ASSERT_TRUE( AddProfile( "SSS/ShadowZero.gupsss.json", MakeProfile( 0.0f ) ) );
            const Float32 red[ 3 ] = { 0.8f, 0.2f, 0.1f }, green[ 3 ] = { 0.1f, 0.7f, 0.2f }, dark[ 3 ] = { 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/ShadowLeft", red, dark, "SSS/ShadowZero.gupsss.json", true ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/ShadowRight", green, dark, "SSS/ShadowZero.gupsss.json", true ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/ShadowCaster", green, dark, "SSS/ShadowZero.gupsss.json", false ) );

            SEdgeScene edge( "pluginglueOGRE_TestApp/Subsurface/ShadowOnce" );
            Ogre::SceneManager* sceneManager = edge.scene.sceneManager;
            sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_TEXTURE_ADDITIVE_INTEGRATED );
            sceneManager->setShadowTextureSettings( 1024, 1, Ogre::PF_DEPTH16 );
            sceneManager->setShadowFarDistance( 60.0f );
            // the light shines along ( 0.5, 0, -1 ): a caster of 10 metres in the plane z = 2, left of the view, shadows the plane z = 0 from x = -12 to x = -2
            Ogre::Light* light = sceneManager->getLight( "light1" );
            light->getParentSceneNode()->setDirection( Ogre::Vector3( 0.5f, 0.0f, -1.0f ).normalisedCopy(), Ogre::Node::TS_WORLD, Ogre::Vector3::NEGATIVE_UNIT_Z );
            edge.AddHalf( "SSS/ShadowLeft", true, 0.0f );
            edge.AddHalf( "SSS/ShadowRight", false, 0.0f );
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            edge.scene.AddOrientedSquare( "SSS/ShadowCaster", TestGroup, 10.0f, Ogre::Vector3( -8.0f, 0.0f, 2.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );

            TLook look;
            CORE::CString problem;
            ASSERT_TRUE( look.Create( sceneManager, edge.scene.viewport, FixedLook(), TestGroup, problem ) );
            CShadowCounter counter;
            sceneManager->addShadowTextureListener( &counter );

            const UInt32 frames = 3;
            TFloatVector off, on;
            look.Enable( TLook::FEATURE_SUBSURFACE, false );
            edge.scene.Draw( &look );
            edge.scene.Draw( &look );
            counter.updates = 0;
            for ( UInt32 f=0; f<frames; ++f )
                edge.scene.Draw( &look );
            const UInt32 offUpdates = counter.updates;
            CopyHdr( edge.scene, off );

            look.Enable( TLook::FEATURE_SUBSURFACE, true );
            edge.scene.Draw( &look );
            edge.scene.Draw( &look );
            ASSERT_TRUE( look.GetSubsurfaceCompositor().IsRunning() );
            counter.updates = 0;
            for ( UInt32 f=0; f<frames; ++f )
                edge.scene.Draw( &look );
            const UInt32 onUpdates = counter.updates;
            CopyHdr( edge.scene, on );
            TFloatVector buffer1;
            ASSERT_TRUE( ReadBuffer( look, 1, buffer1 ) );
            sceneManager->removeShadowTextureListener( &counter );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: shadow texture updates in " << frames << " frames: pass off " << offUpdates << ", pass on " << onUpdates << ", textures " << counter.textures );

            // one update a frame, textures were rendered, and the pass drew the surfaces
            ASSERT_TRUE( counter.textures > 0 );
            ASSERT_TRUE( frames == offUpdates );
            ASSERT_TRUE( frames == onUpdates );
            ASSERT_TRUE( buffer1[ ( 32 * Size + 40 ) * 4 + 3 ] > 0.5f );

            // the picture of the pass with its second draw is the picture of the summed variant
            UInt32 worst = 0;
            const Float64 deviation = ImageDeviation( off, on, worst );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: shadows: largest deviation " << deviation << " of the tolerance at pixel " << worst % Size << ", " << worst / Size );
            ASSERT_TRUE( deviation <= 1.0 );
            look.Destroy();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SubsurfaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSS/ShadowLeft" );
        RemoveMaterial( "SSS/ShadowRight" );
        RemoveMaterial( "SSS/ShadowCaster" );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/**
 *  The scene of the shadow tests: a receiver in the plane z = 0, a caster of 2 metres in the plane z = 2 centred at x = -3, a directional light that shines
 *  along ( 1, 0, -1 ): the caster shadows the receiver from x = -2 to x = 0 and from y = -1 to y = 1. The camera at ( 0, 0, 5 ) sees the receiver from
 *  x = -2.89 to x = 2.89; the caster itself is outside of its view. The shadow map is a depth texture of 1024 texels over 'range' metres.
 */
struct SShadowScene
{
    CLookTestScene scene;
    Ogre::Light* light;

    SShadowScene( const char* name, const CORE::CString& receiver, const CORE::CString& caster, Ogre::PixelFormat format = Ogre::PF_DEPTH16 ) : scene( name ), light( GUCEF_NULL )
    {
        Ogre::SceneManager* sceneManager = scene.sceneManager;
        sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_TEXTURE_ADDITIVE_INTEGRATED );
        sceneManager->setShadowTextureSettings( 1024, 1, format );
        sceneManager->setShadowFarDistance( 12.0f );
        sceneManager->setShadowDirectionalLightExtrusionDistance( 20.0f );
        // the material states of the shader generator are made for the scene manager that has the shadow textures
        Ogre::RTShader::ShaderGenerator::getSingleton()._setActiveSceneManager( sceneManager );
        light = scene.AddLight( Ogre::Light::LT_DIRECTIONAL, 3.14f, Ogre::Vector3( 0.0f, 0.0f, 5.0f ) );
        light->setShadowNearClipDistance( 1.0f );
        light->setShadowFarClipDistance( 40.0f );
        light->getParentSceneNode()->setDirection( Ogre::Vector3( 1.0f, 0.0f, -1.0f ).normalisedCopy(), Ogre::Node::TS_WORLD, Ogre::Vector3::NEGATIVE_UNIT_Z );
        const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
        scene.AddOrientedSquare( receiver, TestGroup, 12.0f, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );
        scene.AddOrientedSquare( caster, TestGroup, 2.0f, Ogre::Vector3( -3.0f, 0.0f, 2.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );
    }
};

/** What the shadow of SShadowScene covers of the receiver at the pixel ( x, y ): 1 shadowed, 0 lit, -1 within 'margin' pixels of the edge of the shadow */
Int32
ShadowExpectation( UInt32 x, UInt32 y, Float64 margin )
{GUCEF_TRACE;

    const Float64 metresPerPixel = 5.0 / ProjectionScale() / ( 0.5 * (Float64) Size ) * 1.0;
    // the camera sees the plane z = 0 at distance 5: half the target is 5 / projection scale metres
    const Float64 wx = ( (Float64) x + 0.5 - 0.5 * (Float64) Size ) * metresPerPixel;
    const Float64 wy = ( (Float64) y + 0.5 - 0.5 * (Float64) Size ) * metresPerPixel;
    const Float64 reach = margin * metresPerPixel;
    const Float64 dx = std::min( ::fabs( wx + 2.0 ), ::fabs( wx - 0.0 ) );
    const Float64 dy = std::min( ::fabs( wy + 1.0 ), ::fabs( wy - 1.0 ) );
    const bool insideX = wx > -2.0 && wx < 0.0;
    const bool insideY = wy > -1.0 && wy < 1.0;
    if ( ( insideY && dx < reach ) || ( insideX && dy < reach ) )
        return -1;
    if ( dx < reach && dy < reach )
        return -1;
    return insideX && insideY ? 1 : 0;
}

/** Draws 'frames' frames of the scene with the look, the shadow texture updates counted, and keeps the scene values and the 8 bit picture of the last */
void
DrawShadowScene( SShadowScene& shadow, TLook& look, UInt32 frames, UInt32& updates, TFloatVector& hdr, GUCEF::vector< UInt8 >& bytes )
{GUCEF_TRACE;

    CShadowCounter counter;
    shadow.scene.sceneManager->addShadowTextureListener( &counter );
    shadow.scene.Draw( &look );
    shadow.scene.Draw( &look );
    counter.updates = 0;
    for ( UInt32 f=0; f<frames; ++f )
        shadow.scene.Draw( &look );
    updates = counter.updates;
    shadow.scene.sceneManager->removeShadowTextureListener( &counter );
    hdr = shadow.scene.hdr;
    bytes = shadow.scene.pixels;
}

/**
 *  Checks the shadow of SShadowScene in the scene values: the pixels the shadow covers hold no more than the ambient light, the lit pixels
 *  hold direct light (at least half of the mean: the specular lobe makes it vary by some tens of percent over the receiver), pixels within 2 pixels of the edge are not looked at. Returns the mean of the lit and of the shadowed pixels
 */
bool
CheckShadowMask( const TFloatVector& hdr, Float64& lit, Float64& shadowed )
{GUCEF_TRACE;

    lit = shadowed = 0.0;
    UInt32 litCount = 0, shadowedCount = 0;
    for ( UInt32 y=0; y<Size; ++y )
    {
        for ( UInt32 x=0; x<Size; ++x )
        {
            const Int32 expectation = ShadowExpectation( x, y, 2.0 );
            const size_t i = ( (size_t) y * Size + x ) * 4;
            const Float64 value = ( (Float64) hdr[ i ] + hdr[ i + 1 ] + hdr[ i + 2 ] ) / 3.0;
            if ( 0 == expectation )
            {
                lit += value;
                ++litCount;
            }
            else
            if ( 1 == expectation )
            {
                shadowed += value;
                ++shadowedCount;
            }
        }
    }
    if ( 0 == litCount || 0 == shadowedCount )
        return false;
    lit /= (Float64) litCount;
    shadowed /= (Float64) shadowedCount;
    // every pixel against its own side: the lit ones are lit, the shadowed ones are dark
    for ( UInt32 y=0; y<Size; ++y )
    {
        for ( UInt32 x=0; x<Size; ++x )
        {
            const Int32 expectation = ShadowExpectation( x, y, 2.0 );
            const size_t i = ( (size_t) y * Size + x ) * 4;
            const Float64 value = ( (Float64) hdr[ i ] + hdr[ i + 1 ] + hdr[ i + 2 ] ) / 3.0;
            if ( ( 0 == expectation && value < 0.5 * lit ) || ( 1 == expectation && value > 0.02 * lit + 1.0e-3 ) )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: the pixel " << x << ", " << y << " holds " << value << ", the shadow expects " << ( 1 == expectation ? "no light" : "direct light" ) << " ( " << lit << " )" );
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestShadowReceiving( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubsurfaceRender: the PBR materials defaultLit and subsurfaceProfile receive the shadow of a caster through the shadow mapping state; the split material under the subsurface pass draws the same shadow, the shadow maps are rendered once per frame" )
        try
        {
            ASSERT_TRUE( AddProfile( "SSS/RecvZero.gupsss.json", MakeProfile( 0.0f ) ) );
            const Float32 grey[ 3 ] = { 0.6f, 0.6f, 0.6f }, dark[ 3 ] = { 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/RecvDefault", grey, dark, "SSS/RecvZero.gupsss.json", false, "opaque", true, "defaultLit" ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/RecvProfile", grey, dark, "SSS/RecvZero.gupsss.json", false, "opaque", true ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/RecvSplit", grey, dark, "SSS/RecvZero.gupsss.json", true, "opaque", true ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/RecvCaster", grey, dark, "SSS/RecvZero.gupsss.json", false ) );

            const char* const receivers[ 2 ] = { "SSS/RecvDefault", "SSS/RecvProfile" };
            Float64 litValues[ 3 ] = { 0.0, 0.0, 0.0 };
            for ( UInt32 r=0; r<2; ++r )
            {
                SShadowScene shadow( ( CORE::CString( "pluginglueOGRE_TestApp/Subsurface/Recv" ) + CORE::UInt32ToString( r ) ).C_String(), receivers[ r ], "SSS/RecvCaster" );
                TLook look;
                CORE::CString problem;
                ASSERT_TRUE( look.Create( shadow.scene.sceneManager, shadow.scene.viewport, FixedLook(), TestGroup, problem ) );
                UInt32 updates = 0;
                TFloatVector hdr;
                GUCEF::vector< UInt8 > bytes;
                DrawShadowScene( shadow, look, 3, updates, hdr, bytes );
                Float64 lit = 0.0, shadowed = 0.0;
                const bool isMask = CheckShadowMask( hdr, lit, shadowed );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: shadow receiving " << receivers[ r ] << ": lit " << lit << ", shadowed " << shadowed << ", updates " << updates );
                ASSERT_TRUE( lit > 0.01 );
                ASSERT_TRUE( isMask );
                ASSERT_TRUE( 3 == updates );
                litValues[ r ] = lit;
                look.Destroy();
            }
            // the two models light a grey diffuse surface alike
            ASSERT_TRUE( ::fabs( litValues[ 0 ] - litValues[ 1 ] ) <= 0.1 * litValues[ 0 ] );

            // the split material: the picture of the pass equals the summed picture of the unsplit shadowed material, radius 0
            SShadowScene shadow( "pluginglueOGRE_TestApp/Subsurface/RecvSplit", "SSS/RecvSplit", "SSS/RecvCaster" );
            TLook look;
            CORE::CString problem;
            ASSERT_TRUE( look.Create( shadow.scene.sceneManager, shadow.scene.viewport, FixedLook(), TestGroup, problem ) );
            UInt32 offUpdates = 0, onUpdates = 0;
            TFloatVector offHdr, onHdr;
            GUCEF::vector< UInt8 > offBytes, onBytes;
            look.Enable( TLook::FEATURE_SUBSURFACE, false );
            DrawShadowScene( shadow, look, 3, offUpdates, offHdr, offBytes );
            look.Enable( TLook::FEATURE_SUBSURFACE, true );
            DrawShadowScene( shadow, look, 3, onUpdates, onHdr, onBytes );
            ASSERT_TRUE( look.GetSubsurfaceCompositor().IsRunning() );
            Float64 lit = 0.0, shadowed = 0.0;
            ASSERT_TRUE( CheckShadowMask( onHdr, lit, shadowed ) );
            UInt32 largest = 0;
            for ( size_t i=0; i<onBytes.size(); ++i )
            {
                const UInt32 difference = (UInt32) ::abs( (Int32) onBytes[ i ] - (Int32) offBytes[ i ] );
                if ( difference > largest )
                    largest = difference;
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: shadow in the pass: lit " << lit << ", shadowed " << shadowed << ", largest 8 bit difference to the summed picture " << largest
                << ", updates " << offUpdates << " (off) " << onUpdates << " (on)" );
            ASSERT_TRUE( largest <= 2 );
            ASSERT_TRUE( 3 == offUpdates && 3 == onUpdates );
            look.Destroy();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SubsurfaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSS/RecvDefault" );
        RemoveMaterial( "SSS/RecvProfile" );
        RemoveMaterial( "SSS/RecvSplit" );
        RemoveMaterial( "SSS/RecvCaster" );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestShadowDepthTerms( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubsurfaceRender: the terms of the shadow camera give the distance along its axis from the depth of the shadow map, for a perspective and for an orthographic camera" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/Subsurface/DepthTerms" );
            Ogre::Camera* camera = scene.camera;
            camera->setNearClipDistance( 0.5f );
            camera->setFarClipDistance( 60.0f );
            // the camera looks along -z from ( 0, 0, 5 ) and is turned and moved, so the terms must come from the whole matrix
            scene.cameraNode->setPosition( 1.0f, -2.0f, 5.0f );
            scene.cameraNode->setOrientation( Ogre::Quaternion( Ogre::Radian( 0.4f ), Ogre::Vector3( 0.3f, 1.0f, 0.2f ).normalisedCopy() ) );
            const Ogre::Vector3 points[ 4 ] = { Ogre::Vector3( 0.0f, 0.0f, -3.0f ), Ogre::Vector3( 2.0f, 1.0f, -9.0f ), Ogre::Vector3( -1.5f, 0.5f, -1.0f ), Ogre::Vector3( 4.0f, -3.0f, -20.0f ) };
            for ( UInt32 projection=0; projection<2; ++projection )
            {
                camera->setProjectionType( 0 == projection ? Ogre::PT_PERSPECTIVE : Ogre::PT_ORTHOGRAPHIC );
                if ( 1 == projection )
                    camera->setOrthoWindow( 20.0f, 20.0f );
                // what Ogre binds as the texture view projection matrix of a shadow camera
                const Ogre::Matrix4 matrix = Ogre::Matrix4::CLIPSPACE2DTOIMAGESPACE * camera->getProjectionMatrixWithRSDepth() * camera->getViewMatrix( true );
                Ogre::Vector4 terms;
                ASSERT_TRUE( PLUGINGLUE::OGRE::CPbrLightingSubRenderState::MakeShadowDepthTerms( matrix, terms ) );
                ASSERT_TRUE( terms.x == ( 0 == projection ? 1.0f : 0.0f ) );
                Float64 firstDepth = 0.0, firstNative = 0.0;
                for ( UInt32 i=0; i<4; ++i )
                {
                    // the distance of the point along the axis of the camera
                    const Ogre::Vector3 viewPoint = camera->getViewMatrix( true ) * points[ i ];
                    const Float64 distance = -viewPoint.z;
                    const Ogre::Vector4 clip = matrix * Ogre::Vector4( points[ i ].x, points[ i ].y, points[ i ].z, 1.0f );
                    const Float64 native = (Float64) clip.z / (Float64) clip.w;
                    if ( 0 == projection )
                    {
                        ASSERT_TRUE( ::fabs( (Float64) terms.z / ( native + (Float64) terms.y ) - distance ) <= 1.0e-3 * distance );
                        // the distance along the axis is the w of the position in the space of the camera
                        ASSERT_TRUE( ::fabs( (Float64) clip.w - distance ) <= 1.0e-4 * distance );
                    }
                    else
                    {
                        if ( 0 == i )
                        {
                            firstDepth = distance;
                            firstNative = native;
                        }
                        ASSERT_TRUE( ::fabs( ( native - firstNative ) / (Float64) terms.y - ( distance - firstDepth ) ) <= 1.0e-3 );
                        ASSERT_TRUE( ::fabs( (Float64) clip.w - 1.0 ) <= 1.0e-6 );
                    }
                }
            }

            // a warped camera (a projection that mixes the depth with the lateral position) gives no terms
            Ogre::Matrix4 warped = Ogre::Matrix4::IDENTITY;
            warped[ 2 ][ 0 ] = 0.5f;
            warped[ 3 ][ 2 ] = -1.0f;
            warped[ 3 ][ 3 ] = 0.0f;
            warped[ 2 ][ 2 ] = -1.2f;
            Ogre::Vector4 warpedTerms;
            ASSERT_FALSE( PLUGINGLUE::OGRE::CPbrLightingSubRenderState::MakeShadowDepthTerms( warped, warpedTerms ) );
            ASSERT_TRUE( 2.0f == warpedTerms.x );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SubsurfaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The angle of the light of the slab scenes from the normal of the slab, radians */
const Float64 SlabLightAngle = 0.35;

/** The distance of the spot light of the slab scenes behind the receiver, metres */
const Float64 SlabSpotDistance = 6.0;

/**
 *  A slab: the receiver in the plane z = 0 faces the camera at ( 0, 0, 5 ), the back face is the plane z = -'back' - 'slope' x, a square of 12 metres whose
 *  normal faces the receiver. The light is behind the slab: a directional light along ( sin a, 0, cos a ) or a spot light at ( 0, 0, -6 ) that shines along +z.
 *  It reaches the back face first, passes through the slab and ends on the far side of the receiver, which it does not light directly: the receiver shows the
 *  transmission and nothing else. The receiver has the material 'receiver', the back face 'caster'; the shadow maps are textures of 1024 texels, 'splits' of
 *  them for a directional light (parallel split shadow maps).
 */
struct SSlabScene
{
    CLookTestScene scene;
    Ogre::Light* light;
    Ogre::PSSMShadowCameraSetup* pssm;

    SSlabScene( const char* name, const CORE::CString& receiver, const CORE::CString& caster, Float64 back, Float64 slope, bool isSpot,
                const Ogre::MaterialPtr& casterMaterial = Ogre::MaterialPtr(), Ogre::PixelFormat format = Ogre::PF_DEPTH16, UInt32 splits = 1 )
        : scene( name ), light( GUCEF_NULL ), pssm( GUCEF_NULL )
    {
        Ogre::SceneManager* sceneManager = scene.sceneManager;
        // the shader generator makes the techniques of the materials for its active scene manager
        Ogre::RTShader::ShaderGenerator::getSingleton()._setActiveSceneManager( sceneManager );
        if ( casterMaterial )
            sceneManager->setShadowTextureCasterMaterial( casterMaterial );
        sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_TEXTURE_ADDITIVE_INTEGRATED );
        sceneManager->setShadowTextureSettings( 1024, (Ogre::ushort) splits, format );
        sceneManager->setShadowTextureCountPerLightType( Ogre::Light::LT_DIRECTIONAL, splits );
        sceneManager->setShadowFarDistance( 12.0f );
        sceneManager->setShadowDirectionalLightExtrusionDistance( 8.0f );
        if ( isSpot )
        {
            light = scene.AddLight( Ogre::Light::LT_SPOTLIGHT, 3.14f, Ogre::Vector3( 0.0f, 0.0f, (Ogre::Real) -SlabSpotDistance ) );
            light->setSpotlightRange( Ogre::Degree( 40.0f ), Ogre::Degree( 55.0f ) );
            light->getParentSceneNode()->setDirection( Ogre::Vector3::UNIT_Z, Ogre::Node::TS_WORLD, Ogre::Vector3::NEGATIVE_UNIT_Z );
            light->setShadowNearClipDistance( 1.0f );
            light->setShadowFarClipDistance( 16.0f );
        }
        else
        {
            light = scene.AddLight( Ogre::Light::LT_DIRECTIONAL, 3.14f, Ogre::Vector3( 0.0f, 0.0f, 5.0f ) );
            light->setShadowNearClipDistance( 1.0f );
            light->setShadowFarClipDistance( 16.0f );
            light->getParentSceneNode()->setDirection( Ogre::Vector3( (Ogre::Real) ::sin( SlabLightAngle ), 0.0f, (Ogre::Real) ::cos( SlabLightAngle ) ),
                                                       Ogre::Node::TS_WORLD, Ogre::Vector3::NEGATIVE_UNIT_Z );
            if ( splits > 1 )
            {
                // parallel splits without the light space perspective warp (adjust factor 0): orthographic cameras
                pssm = OGRE_NEW Ogre::PSSMShadowCameraSetup();
                pssm->calculateSplitPoints( (Ogre::uint) splits, 0.5f, sceneManager->getShadowFarDistance(), 0.0f );
                for ( UInt32 i=0; i<splits; ++i )
                    pssm->setOptimalAdjustFactor( i, 0.0f );
                sceneManager->setShadowCameraSetup( Ogre::ShadowCameraSetupPtr( pssm ) );
            }
        }
        const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
        Ogre::SceneNode* front = scene.AddOrientedSquare( receiver, TestGroup, 12.0f, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );
        if ( caster.IsNULLOrEmpty() )
            return;
        // the receiver does not cast: the shadow map holds the back face only
        for ( unsigned short i=0; i<front->numAttachedObjects(); ++i )
            front->getAttachedObject( i )->setCastShadows( false );
        const Ogre::Vector3 right = Ogre::Vector3( 1.0f, 0.0f, (Ogre::Real) -slope ).normalisedCopy();
        scene.AddOrientedSquare( caster, TestGroup, 12.0f, Ogre::Vector3( 0.0f, 0.0f, (Ogre::Real) -back ), right, Ogre::Vector3::UNIT_Y, white );
    }

    /** The camera that renders the shadow map 'index' */
    Ogre::Camera* GetShadowCamera( size_t index = 0 )
    {
        Ogre::TexturePtr texture = scene.sceneManager->getShadowTexture( index );
        if ( !texture )
            return GUCEF_NULL;
        Ogre::Viewport* viewport = texture->getBuffer()->getRenderTarget()->getViewport( 0 );
        return GUCEF_NULL == viewport ? GUCEF_NULL : viewport->getCamera();
    }
};

/** The world coordinate along x or y ( 'y' true ) of the centre of a pixel row or column, on the plane z = 0 */
Float64
SlabCoordinate( UInt32 pixel, bool y )
{GUCEF_TRACE;

    const Float64 value = ( (Float64) pixel + 0.5 - 0.5 * (Float64) Size ) * 5.0 / ProjectionScale() / ( 0.5 * (Float64) Size );
    return y ? -value : value;
}

/**
 *  The distance that the light travels inside the slab to the point ( x, y, 0 ) of the receiver: the ray from that point towards the light meets the
 *  back face z = -back - slope x
 */
Float64
SlabThickness( Float64 x, Float64 y, Float64 back, Float64 slope, bool isSpot )
{GUCEF_TRACE;

    if ( isSpot )
    {
        // R( l ) = ( x ( 1 - l ), y ( 1 - l ), -d l ) from the point to the light at ( 0, 0, -d )
        const Float64 fraction = ( back + slope * x ) / ( SlabSpotDistance + slope * x );
        return fraction * ::sqrt( x * x + y * y + SlabSpotDistance * SlabSpotDistance );
    }
    const Float64 s = ::sin( SlabLightAngle ), c = ::cos( SlabLightAngle );
    return ( back + slope * x ) / ( c + slope * s );
}

/** The distance that the thickness of the slab at a pixel can differ from the one that the pass measures, see SlabBounds() */
struct SSlabBound
{
    Float64 lower;      /**< the measured thickness is at least the true one minus this */
    Float64 upper;      /**< the measured thickness is at most the true one plus this */
};

/**
 *  The bounds of the measured thickness at the pixel ( x, y ) in metres along the ray of the light:
 *   - the bisection and the 16 bit depth of the map each take half a step of the depth;
 *   - the map is read at the centre of the texel of the pixel, which is at most half a texel away along the back face: the depth of the face differs there
 *     by half a texel times the slope of the face along the axis of the light;
 *   - the caster of Ogre (depth_bias: constant and slope scale) pushes the stored depth away from the light by its slope scale times the depth change over
 *     a texel and its constant times the smallest depth step of the map (OpenGL polygon offset); a margin of a quarter for the implementation.
 *  'depthStep' is the metric size of a step of the 16 bit depth at the back face, 'depthSlope' the change of the depth over a metre along the face, 'texel' the
 *  metric size of a texel of the map at the face, 'rayFactor' the ratio of the length of the ray to its length along the axis of the light.
 */
SSlabBound
SlabBounds( Float64 depthStep, Float64 depthSlope, Float64 texel, Float64 rayFactor, bool hasBias, Float64 biasSlope, Float64 biasConstant )
{GUCEF_TRACE;

    SSlabBound bound;
    const Float64 quantisation = depthStep * 65535.0 * ::pow( 2.0, -17.0 ) + 0.5 * depthStep;
    bound.upper = rayFactor * ( quantisation + 0.5 * texel * depthSlope );
    bound.lower = rayFactor * ( quantisation + 0.5 * texel * depthSlope + ( hasBias ? 1.25 * ( biasSlope * texel * depthSlope + biasConstant * depthStep ) : 0.0 ) );
    return bound;
}

/** What one slab scene is: the light, the back face, the shadow textures and the caster */
struct SSlabCase
{
    const char* label;
    Float64 back;
    Float64 slope;
    bool isSpot;
    UInt32 splits;
    Ogre::PixelFormat format;
    bool hasBias;
};

/** The mean of the scene values of the pixel block of rows 24 to 39 and columns 'x' to 'x'+7 , per channel */
void
BlockValue( const TFloatVector& hdr, UInt32 x, UInt32 y, Float64 value[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        value[ c ] = hdr[ ( (size_t) y * Size + x ) * 4 + c ];
}

/**
 *  Renders the slab of 'slabCase' and the same receiver with the thickness from its material (0.3 metres, the same light) and compares every pixel of the
 *  rows 24 to 39 and the columns 4 to 59 with the transmission of the thickness of the geometry within the bounds of the thickness. The transmission of
 *  the receiver of the shadow map is the calibration times the Burley transmission at the thickness; the calibration is the pixel of the render with the
 *  thickness of the material. Returns the number of values outside of their bounds; 'maximum' and 'minimum' are the largest and the smallest ratio of the
 *  measured to the true thickness found by inverting the Burley transmission.
 */
UInt32
CheckSlab( const SSlabCase& slabCase, const Ogre::MaterialPtr& zeroBias, const MATERIAL::CSubsurfaceProfile& profile, const char* receiver, const char* receiverSplit, const char* caster, const char* thin,
           Float32 calibrationThickness, bool& isTransmitting, Float64& minimum, Float64& maximum )
{GUCEF_TRACE;

    Float32 scales[ 3 ];
    profile.GetBurleyScales( scales );
    isTransmitting = false;
    minimum = 1.0e30;
    maximum = -1.0e30;
    TFloatVector calibration;
    {
        SSlabScene reference( "pluginglueOGRE_TestApp/Subsurface/SlabThin", thin, "", 0.0, 0.0, slabCase.isSpot );
        TLook look;
        CORE::CString problem;
        if ( !look.Create( reference.scene.sceneManager, reference.scene.viewport, FixedLook(), TestGroup, problem ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: slab case " << slabCase.label << ": the look is not made: " << problem );
            return 1;
        }
        reference.scene.Draw( &look );
        reference.scene.Draw( &look );
        calibration = reference.scene.hdr;
        look.Destroy();
    }

    SSlabScene slab( "pluginglueOGRE_TestApp/Subsurface/Slab", slabCase.splits > 1 ? receiverSplit : receiver, caster, slabCase.back, slabCase.slope, slabCase.isSpot,
                     slabCase.hasBias ? Ogre::MaterialPtr() : zeroBias, slabCase.format, slabCase.splits );
    Ogre::RTShader::SubRenderState* splitState = GUCEF_NULL;
    Ogre::RTShader::RenderState* schemeState = GUCEF_NULL;
    TLook look;
    CORE::CString problem;
    if ( !look.Create( slab.scene.sceneManager, slab.scene.viewport, FixedLook(), TestGroup, problem ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: slab case " << slabCase.label << ": the look is not made: " << problem );
        return 1;
    }
    // parallel splits: the shadow mapping state of the scheme of the look has the split points of the camera setup (the script of a material has no way to give them)
    if ( slabCase.splits > 1 && GUCEF_NULL != slab.pssm )
    {
        Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
        schemeState = generator.getRenderState( look.GetSchemeName().STL_String() );
        splitState = generator.createSubRenderState( Ogre::RTShader::SRS_SHADOW_MAPPING );
        splitState->setParameter( "split_points", Ogre::Any( slab.pssm->getSplitPoints() ) );
        schemeState->addTemplateSubRenderState( splitState );
        generator.invalidateScheme( look.GetSchemeName().STL_String() );
    }
    slab.scene.Draw( &look );
    slab.scene.Draw( &look );

    // the shadow map that the pixels of the receiver read: the split that holds the distance of the receiver from the camera
    size_t mapIndex = 0;
    if ( slabCase.splits > 1 && GUCEF_NULL != slab.pssm )
    {
        const Ogre::PSSMShadowCameraSetup::SplitPointList& points = slab.pssm->getSplitPoints();
        while ( mapIndex + 1 < slabCase.splits && 5.0f > points[ mapIndex + 1 ] )
            ++mapIndex;
    }
    Ogre::Camera* shadowCamera = slab.GetShadowCamera( mapIndex );
    if ( GUCEF_NULL == shadowCamera )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: slab case " << slabCase.label << ": the shadow map " << mapIndex << " has no camera" );
        return 1;
    }
    const Float64 nearClip = (Float64) shadowCamera->getNearClipDistance(), farClip = (Float64) shadowCamera->getFarClipDistance();
    const bool isPerspective = Ogre::PT_PERSPECTIVE == shadowCamera->getProjectionType();
    const Float64 stepNative = 2.0 / 65535.0;
    const Ogre::Material& casterOfOgre = *Ogre::MaterialManager::getSingleton().getByName( "Ogre/TextureShadowCaster", Ogre::RGN_INTERNAL );
    const Ogre::Pass* biasPass = casterOfOgre.getTechnique( 0 )->getPass( 0 );
    const Float64 biasSlope = ::fabs( (Float64) biasPass->getDepthBiasSlopeScale() ), biasConstant = ::fabs( (Float64) biasPass->getDepthBiasConstant() );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: slab case " << slabCase.label << ": shadow map " << mapIndex << " of " << slabCase.splits << ", camera " << ( isPerspective ? "perspective" : "orthographic" )
        << " near " << nearClip << " far " << farClip );

    UInt32 outside = 0;
    for ( UInt32 py=24; py<40; ++py )
    {
        for ( UInt32 px=4; px<Size-4; ++px )
        {
            const Float64 x = SlabCoordinate( px, false ), y = SlabCoordinate( py, true );
            const Float64 thickness = SlabThickness( x, y, slabCase.back, slabCase.slope, slabCase.isSpot );
            SSlabBound bound;
            if ( isPerspective )
            {
                // the distance of the back face along the axis of the light is constant, the depth of the face does not change along it
                const Float64 e = SlabSpotDistance - slabCase.back;
                const Float64 p23 = 2.0 * farClip * nearClip / ( farClip - nearClip );
                const Float64 depthStep = e * e / p23 * stepNative;
                const Float64 rayLength = ::sqrt( x * x + y * y + SlabSpotDistance * SlabSpotDistance );
                bound = SlabBounds( depthStep, 0.0, 0.0, rayLength / SlabSpotDistance, slabCase.hasBias, biasSlope, biasConstant );
            }
            else
            {
                const Float64 depthStep = ( farClip - nearClip ) * 0.5 * stepNative;
                const Float64 texel = (Float64) shadowCamera->getOrthoWindowWidth() / 1024.0;
                const Float64 depthSlope = ::fabs( ( ::sin( SlabLightAngle ) - slabCase.slope * ::cos( SlabLightAngle ) ) / ( ::cos( SlabLightAngle ) + slabCase.slope * ::sin( SlabLightAngle ) ) );
                bound = SlabBounds( depthStep, depthSlope, texel, 1.0, slabCase.hasBias, biasSlope, biasConstant );
            }
            Float64 value[ 3 ], reference[ 3 ];
            BlockValue( slab.scene.hdr, px, py, value );
            BlockValue( calibration, px, py, reference );
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float64 tint = profile.transmissionTint[ c ];
                const Float64 scale = reference[ c ] / ( tint * (Float64) MATERIAL::CSubsurfaceProfile::BurleyTransmission( calibrationThickness, scales[ c ] ) );
                const Float64 high = scale * tint * (Float64) MATERIAL::CSubsurfaceProfile::BurleyTransmission( (Float32) std::max( thickness - bound.lower, 0.0 ), scales[ c ] );
                const Float64 low = scale * tint * (Float64) MATERIAL::CSubsurfaceProfile::BurleyTransmission( (Float32) ( thickness + bound.upper ), scales[ c ] );
                // the half precision of the scene texture
                const Float64 slack = 0.01 * high + 1.0e-4;
                if ( value[ c ] < low - slack || value[ c ] > high + slack )
                {
                    if ( outside < 6 )
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: slab case " << slabCase.label << " pixel " << px << ", " << py << " channel " << c << ": " << value[ c ] << " outside "
                            << low << " .. " << high << " (thickness " << thickness << " -" << bound.lower << " +" << bound.upper << ")" );
                    ++outside;
                }
                // the thickness that the value stands for, by inversion of the transmission in the channel with the widest profile
                if ( 0 == c && value[ 0 ] > 0.0 && scale > 0.0 )
                {
                    const Float64 target = value[ 0 ] / ( scale * tint );
                    Float64 lo = 0.0, hi = 4.0;
                    for ( UInt32 i=0; i<60; ++i )
                    {
                        const Float64 mid = 0.5 * ( lo + hi );
                        if ( (Float64) MATERIAL::CSubsurfaceProfile::BurleyTransmission( (Float32) mid, scales[ 0 ] ) > target )
                            lo = mid;
                        else
                            hi = mid;
                    }
                    const Float64 ratio = 0.5 * ( lo + hi ) / thickness;
                    minimum = std::min( minimum, ratio );
                    maximum = std::max( maximum, ratio );
                }
            }
        }
    }
    // a surface that transmits shows less light than the one with a thin slab and more than none: the thickness reached the shader
    isTransmitting = slab.scene.hdr[ ( 32 * Size + 32 ) * 4 ] > 0.0f && calibration[ ( 32 * Size + 32 ) * 4 ] > 0.0f;
    if ( GUCEF_NULL != splitState )
    {
        schemeState->removeSubRenderState( splitState );
        Ogre::RTShader::ShaderGenerator::getSingleton().invalidateScheme( look.GetSchemeName().STL_String() );
    }
    look.Destroy();
    return outside;
}

/*-------------------------------------------------------------------------*/

void
TestTransmissionThroughSlab( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubsurfaceRender: the transmission of the profile through a slab takes the thickness from the shadow map (bisection against the comparison sampler): flat and wedge slabs, directional light with one and three shadow maps and a spot light, give the Burley transmission of the thickness of the geometry within the stated bound" )
        try
        {
            // the profile: a thickness output of the material is in metres (the range 0 to 1), the colours of the transmission differ per channel
            MATERIAL::CSubsurfaceProfile profile = MakeProfile( 0.3f );
            profile.thicknessRemap[ 0 ] = 0.0f;
            profile.thicknessRemap[ 1 ] = 1.0f;
            profile.transmissionTint[ 0 ] = 1.0f; profile.transmissionTint[ 1 ] = 0.8f; profile.transmissionTint[ 2 ] = 0.6f;
            ASSERT_TRUE( AddProfile( "SSS/Slab.gupsss.json", profile ) );

            const Float32 grey[ 3 ] = { 0.5f, 0.5f, 0.5f }, dark[ 3 ] = { 0.0f, 0.0f, 0.0f };
            const Float32 calibrationThickness = 0.3f;
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/SlabReceiver", grey, dark, "SSS/Slab.gupsss.json", false, "opaque", true ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/SlabCaster", grey, dark, "SSS/Slab.gupsss.json", false ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/SlabReceiverSplit", grey, dark, "SSS/Slab.gupsss.json", false ) );
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/SlabThin", grey, dark, "SSS/Slab.gupsss.json", false, "opaque", false, "subsurfaceProfile", &calibrationThickness ) );

            // a caster without depth bias next to the default caster of Ogre (depth_bias -1 -1: the stored depth is pushed away from the light)
            const Ogre::String casterScript = "material SSS/SlabZeroBiasCaster\n{\n receive_shadows false\n technique\n {\n  pass\n  {\n   ambient 1 1 1\n   diffuse 0 0 0\n   specular 0 0 0 1\n"
                                              "   emissive 0 0 0\n   fog_override true none\n   depth_bias 0 0\n  }\n }\n}\n";
            Ogre::DataStreamPtr casterStream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( casterScript.c_str() ), casterScript.size(), false, true ) );
            Ogre::ScriptCompilerManager::getSingleton().parseScript( casterStream, TestGroup );
            Ogre::MaterialPtr zeroBias = Ogre::MaterialManager::getSingleton().getByName( "SSS/SlabZeroBiasCaster", TestGroup );
            ASSERT_TRUE( zeroBias );
            ASSERT_TRUE( Ogre::MaterialManager::getSingleton().getByName( "Ogre/TextureShadowCaster", Ogre::RGN_INTERNAL ) );

            const SSlabCase cases[] =
            {
                { "directional flat, caster of Ogre", 0.25, 0.0, false, 1, Ogre::PF_DEPTH16, true },
                { "directional wedge, caster of Ogre", 0.4, 0.08, false, 1, Ogre::PF_DEPTH16, true },
                { "directional flat, no bias", 0.25, 0.0, false, 1, Ogre::PF_DEPTH16, false },
                { "directional wedge, no bias", 0.4, 0.08, false, 1, Ogre::PF_DEPTH16, false },
                { "directional wedge, three shadow maps, no bias", 0.4, 0.08, false, 3, Ogre::PF_DEPTH16, false },
                { "spot light flat, caster of Ogre", 0.25, 0.0, true, 1, Ogre::PF_DEPTH16, true },
                { "spot light flat, no bias", 0.25, 0.0, true, 1, Ogre::PF_DEPTH16, false }
            };
            for ( UInt32 i=0; i<sizeof( cases ) / sizeof( cases[ 0 ] ); ++i )
            {
                bool isTransmitting = false;
                Float64 minimum = 0.0, maximum = 0.0;
                const UInt32 outside = CheckSlab( cases[ i ], zeroBias, profile, "SSS/SlabReceiver", "SSS/SlabReceiverSplit", "SSS/SlabCaster", "SSS/SlabThin", calibrationThickness, isTransmitting, minimum, maximum );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SubsurfaceRender tests: slab case " << cases[ i ].label << ": " << outside << " values outside of the bound, measured thickness is " << minimum << " to " << maximum << " times the true one" );
                ASSERT_TRUE( isTransmitting );
                ASSERT_TRUE( 0 == outside );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SubsurfaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSS/SlabReceiver" );
        RemoveMaterial( "SSS/SlabCaster" );
        RemoveMaterial( "SSS/SlabReceiverSplit" );
        RemoveMaterial( "SSS/SlabThin" );
        {
            Ogre::MaterialPtr zeroBias = Ogre::MaterialManager::getSingleton().getByName( "SSS/SlabZeroBiasCaster", TestGroup );
            if ( zeroBias )
                Ogre::MaterialManager::getSingleton().remove( zeroBias );
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestTranslucentRefused( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubsurfaceRender: a blended (opacity below 1) material with 'split on' is refused by name in the pass of the subsurface scheme and keeps the summed light of the main scheme; a ninth profile is refused by name" )
        try
        {
            ASSERT_TRUE( AddProfile( "SSS/Glass.gupsss.json", MakeProfile( 0.05f ) ) );
            const Float32 red[ 3 ] = { 0.8f, 0.2f, 0.1f }, dark[ 3 ] = { 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( AddSubsurfaceMaterial( "SSS/Glass", red, dark, "SSS/Glass.gupsss.json", true, "translucent" ) );
            SEdgeScene edge( "pluginglueOGRE_TestApp/Subsurface/Glass" );
            edge.AddHalf( "SSS/Glass", true, 0.0f );
            TLook look;
            CORE::CString problem;
            ASSERT_TRUE( look.Create( edge.scene.sceneManager, edge.scene.viewport, FixedLook(), TestGroup, problem ) );
            Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            const CORE::CString schemeName = look.GetSubsurfaceCompositor().GetSchemeName();
            bool valid = true;
            try
            {
                valid = generator.validateMaterial( schemeName.C_String(), "SSS/Glass", TestGroup );
            }
            catch ( const Ogre::Exception& )
            {
                valid = false;
            }
            ASSERT_FALSE( valid );
            // the main scheme draws it summed
            edge.scene.Draw( &look );
            edge.scene.Draw( &look );
            ASSERT_TRUE( edge.scene.Hdr( 8, 20, 0 ) > 0.05f );
            // the pass of the subsurface scheme drew nothing of it: no coverage in its outputs
            TFloatVector glassBuffer;
            ASSERT_TRUE( ReadBuffer( look, 1, glassBuffer ) );
            ASSERT_TRUE( 0.0f == glassBuffer[ ( 20 * Size + 8 ) * 4 + 3 ] );

            // the refusal is in the report of the look, by material and with the reason
            TCompositor::TRefusedMaterialVector refusedMaterials;
            look.GetSubsurfaceRefusals( refusedMaterials );
            size_t glassCount = 0;
            for ( size_t r=0; r<refusedMaterials.size(); ++r )
            {
                if ( refusedMaterials[ r ].material == "SSS/Glass" )
                {
                    ++glassCount;
                    ASSERT_TRUE( refusedMaterials[ r ].reason.HasSubstr( "blends with what is behind it" ) >= 0 && refusedMaterials[ r ].reason.HasSubstr( "translucent" ) >= 0 );
                }
            }
            ASSERT_TRUE( 1 == glassCount );
            // a material that is not refused is not in it
            ASSERT_TRUE( refusedMaterials.size() == glassCount );
            look.Destroy();

            // more profiles than the pass has slots
            CORE::CString slotProblem;
            UInt32 slot = 0;
            TCompositor::ReleaseProfileSlots();
            bool refused = false;
            for ( UInt32 p=0; p<TCompositor::ProfileCount + 1; ++p )
            {
                const CORE::CString resource = CORE::CString( "SSS/Slot" ) + CORE::UInt32ToString( p ) + ".gupsss.json";
                if ( !TCompositor::AcquireProfileSlot( resource, MakeProfile( 0.01f + 0.005f * (Float32) p ), slot, slotProblem ) )
                    refused = ( p == TCompositor::ProfileCount ) && slotProblem.HasSubstr( "SSS/Slot8" ) >= 0;
            }
            ASSERT_TRUE( refused );
            TCompositor::ReleaseProfileSlots();
            TCompositor::TRefusedMaterialVector afterRelease;
            TCompositor::GetRefusedMaterials( afterRelease );
            ASSERT_TRUE( afterRelease.empty() );
            TCompositor::NoteRefusedMaterial( "SSS/A", "first" );
            TCompositor::NoteRefusedMaterial( "SSS/B", "second" );
            TCompositor::NoteRefusedMaterial( "SSS/A", "third" );
            TCompositor::GetRefusedMaterials( afterRelease );
            ASSERT_TRUE( 2 == afterRelease.size() && "SSS/A" == afterRelease[ 0 ].material && "third" == afterRelease[ 0 ].reason && "SSS/B" == afterRelease[ 1 ].material );
            TCompositor::ClearRefusedMaterial( "SSS/A" );
            TCompositor::GetRefusedMaterials( afterRelease );
            ASSERT_TRUE( 1 == afterRelease.size() && "SSS/B" == afterRelease[ 0 ].material );
            TCompositor::ReleaseProfileSlots();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "SubsurfaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSS/Glass" );
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/

void
PerformSubsurfaceRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.SubsurfaceRender" );

    TestRegistration();
    TestBlurAgainstCpu();
    TestBlurVertical();
    TestIdentityAndSplitOff();
    TestOrientation();
    TestDepthAndCoverage();
    TestShadowsRenderOnce();
    TestShadowReceiving();
    TestShadowDepthTerms();
    TestTransmissionThroughSlab();
    TestTranslucentRefused();
}
