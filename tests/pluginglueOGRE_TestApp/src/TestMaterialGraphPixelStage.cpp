/*
 *  pluginglueOGRE_TestApp: Tests of the pixel stage of material graphs: the pixel stage compiler, the material graph state
 *  GucefMaterialGraph and the lighting state GucefPbrLighting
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
#include <exception>

#include "OgreShaderExHardwareSkinning.h"
#include "OgreRoot.h"
#include "OgreMaterialSerializer.h"
#include "OgreRenderTexture.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreViewport.h"
#include "OgreLight.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgreMeshManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreDataStream.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreImage.h"
#include "OgreException.h"
#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreSubMesh.h"
#include "OgreMesh.h"
#include "OgreMatrix3.h"
#include "OgrePlane.h"
#include "OgreRay.h"
#include "OgreScriptCompiler.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"
#include "OgreGpuProgram.h"
#include "OgreArchiveManager.h"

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
#include "gucefMATERIAL_CLtcAreaLight.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CGucefSkinningSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H
#include "pluginglueOGRE_CSubMeshMaterials.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#include "pluginglueOGRE_CSubsurfaceProfileLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#include "pluginglueOGRE_CMaterialGraphUniforms.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#include "pluginglueOGRE_CLevelSequencePlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#include "pluginglueOGRE_CMaterialGraphSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATE_H
#include "pluginglueOGRE_CTwoSidedSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHeightFogSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CPbrLightingSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#include "pluginglueOGRE_CInstanceBatchBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H ? */

#ifndef GUCEF_MATERIAL_CLIGHTPROFILE_H
#include "gucefMATERIAL_CLightProfile.h"
#define GUCEF_MATERIAL_CLIGHTPROFILE_H
#endif /* GUCEF_MATERIAL_CLIGHTPROFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H
#include "pluginglueOGRE_CLightProfileLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#include "pluginglueOGRE_CLightProfileBinder.h"
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_COGREIOACCESSARCHIVE_H
#include "pluginglueOGRECOMMON_COgreIOAccessArchive.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_COGREIOACCESSARCHIVE_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_COGREIOACCESSARCHIVE_H ? */

#include "TestSupport.h"
#include "TestMaterialGraphPixelStage.h"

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

typedef MATERIAL::CMaterialGraph                        TGraph;
typedef MATERIAL::CMaterialGraphEvaluator               TEvaluator;
typedef PLUGINGLUE::OGRE::CMaterialGraphCompiler        TCompiler;
typedef PLUGINGLUE::OGRE::CMaterialGraphLibrary         TLibrary;
typedef PLUGINGLUE::OGRE::CMaterialParameterCollectionRegistry TRegistry;
typedef PLUGINGLUE::OGRE::CMaterialGraphSubRenderState  TGraphState;
typedef PLUGINGLUE::OGRE::CPbrLightingSubRenderState    TLighting;
typedef PLUGINGLUE::OGRE::CPbrLightingSubRenderStateFactory TLightingFactory;
typedef PLUGINGLUE::OGRE::CInstanceBatchBuilder         TBuilder;
typedef SFX::CInstanceBatchFile            TBatchFile;
typedef GUCEF::vector< Int32 >                          TIds;
typedef MATERIAL::CLightProfile                 TProfile;
typedef PLUGINGLUE::OGRE::CLightProfileLibrary          TProfileLibrary;
typedef PLUGINGLUE::OGRE::CLightProfileBinder           TProfileBinder;

const char* const OgrePluginGroup = "ogrematerialgraphpixeltests";
const char* const TestGroup = "pluginglueOGRE_TestApp.MaterialGraphPixelTests";
const char* const BaseMaterial = "pluginglueOGRE_TestApp/PixelStageQuad";
const char* const QuadMesh = "pluginglueOGRE_TestApp/PixelStageQuad.mesh";
const char* const AlbedoTexture = "pluginglueOGRE_TestApp/PixelStageAlbedo";
const char* const NormalTexture = "pluginglueOGRE_TestApp/PixelStageNormal";
const char* const HeightTexture = "pluginglueOGRE_TestApp/PixelStageHeight";
const char* const LayerTexture = "pluginglueOGRE_TestApp/PixelStageLayers";
const UInt32 AlbedoSize = 4;
const UInt32 HeightSize = 64;
const UInt32 LayerCount = 3;
/** What the scene gives the graphs, which the context of the CPU gets as well */
const Float32 SunDirection[ 3 ] = { 0.36f, 0.48f, 0.8f };
const Float32 SunIlluminance[ 3 ] = { 0.75f, 0.5f, 0.25f };
/** The texel of the normal map: (0.6, 0, 0.8) after * 2 - 1, to a byte */
const UInt8 NormalTexel[ 4 ] = { 204, 128, 230, 255 };
const Float32 VertexColour[ 4 ] = { 0.2f, 0.6f, 0.9f, 1.0f };
const Float32 CameraDistance = 20.0f;
const Float32 FieldOfView = 0.78539816339f;     /* 45 degrees, vertical */
const UInt32 ViewWidth = 320;
const UInt32 ViewHeight = 240;
/** How far, in 1/255, a colour drawn by the GPU may be from the colour of the CPU */
const Float32 ColourTolerance = 2.0f;

/**
 *  The tolerance of the rect light tests: the measured largest difference between the GPU and the CPU reference is 0.56 / 255 (the
 *  rounding of the 8 bit target is 0.5, the rational approximation of the edge integral of the shader adds the rest), and 1.31 / 255
 *  with the software rasteriser of Mesa 23.2, whose power function is less precise
 */
const Float32 RectTolerance = 1.5f;

/*-------------------------------------------------------------------------*/

CORE::CString
GetNoRenderReason( void )
{GUCEF_TRACE;

    const char* gpu = ::getenv( "GUCEF_TEST_RENDER_GPU" );
    if ( GUCEF_NULL != gpu && '0' == gpu[ 0 ] )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    const char* wayland = ::getenv( "WAYLAND_DISPLAY" );
    if ( ( GUCEF_NULL != display && '\0' != display[ 0 ] ) || ( GUCEF_NULL != wayland && '\0' != wayland[ 0 ] ) )
        return "the tests render without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

/** A node of an op, its width from the widths of the operands; -1 when the op does not take them */
Int32
Op( TGraph& graph, const char* op, const TIds& in, const CORE::CDataNode* attributes = GUCEF_NULL )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > widths;
    for ( size_t i=0; i<in.size(); ++i )
        widths.push_back( graph.nodes[ in[ i ] ].width );
    CORE::CDataNode none;
    const UInt32 width = TGraph::WidthOf( op, widths, GUCEF_NULL != attributes ? *attributes : none );
    return 0 == width ? -1 : graph.AddNode( op, in, width, attributes );
}

TIds Ids( void ) { return TIds(); }
TIds Ids( Int32 a ) { return TIds( 1, a ); }
TIds Ids( Int32 a, Int32 b ) { TIds ids( 1, a ); ids.push_back( b ); return ids; }
TIds Ids( Int32 a, Int32 b, Int32 c ) { TIds ids = Ids( a, b ); ids.push_back( c ); return ids; }

Int32 K1( TGraph& graph, Float32 a ) { return graph.AddConstant( &a, 1 ); }
Int32 K3( TGraph& graph, Float32 a, Float32 b, Float32 c ) { const Float32 v[ 3 ] = { a, b, c }; return graph.AddConstant( v, 3 ); }

/** A node of an op with one attribute */
Int32
OpWith( TGraph& graph, const char* op, const TIds& in, const char* attribute, const CORE::CVariant& value )
{GUCEF_TRACE;

    CORE::CDataNode attributes;
    attributes.SetAttribute( attribute, value );
    return Op( graph, op, in, &attributes );
}

/** The rgb of a texture sampled at texCoord 0 */
Int32
SampleRgb( TGraph& graph, const char* texture )
{GUCEF_TRACE;

    const Int32 uv = OpWith( graph, "texCoord", Ids(), "set", 0 );
    const Int32 sampled = Op( graph, "sample2d", Ids( graph.AddTextureNode( texture ), uv ) );
    return OpWith( graph, "swizzle", Ids( sampled ), "mask", "xyz" );
}

/*-------------------------------------------------------------------------*/

/** The byte of a channel of a texel of the synthetic albedo texture: every texel has its own colour */
UInt8
AlbedoByte( UInt32 x, UInt32 y, UInt32 channel )
{
    switch ( channel )
    {
        case 0 : return (UInt8) ( x * 64 + 32 );
        case 1 : return (UInt8) ( y * 64 + 32 );
        case 2 : return (UInt8) ( 0 != ( ( x + y ) & 1 ) ? 200 : 40 );
        default : return 255;
    }
}

/** The byte of a texel of the height texture: hills that repeat */
UInt8
HeightByte( UInt32 x, UInt32 y )
{
    const Float32 turn = 6.2831853f / HeightSize;
    return (UInt8) ( 255.0f * ( 0.5f + 0.25f * sinf( ( x + 0.5f ) * turn ) + 0.25f * cosf( ( y + 0.5f ) * turn ) ) + 0.5f );
}

/** The byte of a channel of a slice of the array texture, the same in the whole slice */
UInt8
LayerByte( UInt32 slice, UInt32 channel )
{
    return (UInt8) ( 40 + slice * 70 + channel * 20 );
}

/** The textures of the tests on the CPU: the albedo texture sampled at the nearest texel (as its unit filters) and the normal map */
class CTestTextures : public TEvaluator::CITextureSampler
{
    public:

    virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( "normalMap" == texture )
        {
            for ( UInt32 c=0; c<4; ++c )
                rgba[ c ] = NormalTexel[ c ] / 255.0f;
            return true;
        }
        if ( "layers" == texture && 3 == dims )
        {
            for ( UInt32 c=0; c<4; ++c )
                rgba[ c ] = LayerByte( uvw[ 2 ] >= (Float32) LayerCount ? LayerCount - 1 : (UInt32) uvw[ 2 ], c ) / 255.0f;
            return true;
        }
        if ( "height" == texture )
        {
            // linear filtered and repeated, as its unit has it
            const Float32 px = uvw[ 0 ] * HeightSize - 0.5f, py = uvw[ 1 ] * HeightSize - 0.5f;
            const Float32 fx = px - floorf( px ), fy = py - floorf( py );
            const UInt32 x0 = (UInt32) ( (Int32) floorf( px ) & (Int32) ( HeightSize - 1 ) ), y0 = (UInt32) ( (Int32) floorf( py ) & (Int32) ( HeightSize - 1 ) );
            const UInt32 x1 = ( x0 + 1 ) % HeightSize, y1 = ( y0 + 1 ) % HeightSize;
            const Float32 value = ( ( HeightByte( x0, y0 ) * ( 1.0f - fx ) + HeightByte( x1, y0 ) * fx ) * ( 1.0f - fy ) + ( HeightByte( x0, y1 ) * ( 1.0f - fx ) + HeightByte( x1, y1 ) * fx ) * fy ) / 255.0f;
            rgba[ 0 ] = rgba[ 1 ] = rgba[ 2 ] = value;
            rgba[ 3 ] = 1.0f;
            return true;
        }
        if ( "albedo" != texture || 2 != dims )
            return false;
        const Int32 x = (Int32) floorf( uvw[ 0 ] * AlbedoSize ), y = (Int32) floorf( uvw[ 1 ] * AlbedoSize );
        const UInt32 cx = (UInt32) ( x < 0 ? 0 : ( x >= (Int32) AlbedoSize ? (Int32) AlbedoSize - 1 : x ) );
        const UInt32 cy = (UInt32) ( y < 0 ? 0 : ( y >= (Int32) AlbedoSize ? (Int32) AlbedoSize - 1 : y ) );
        for ( UInt32 c=0; c<4; ++c )
            rgba[ c ] = AlbedoByte( cx, cy, c ) / 255.0f;
        return true;
    }

    virtual bool GetSize( const CORE::CString& texture, UInt32 size[ 3 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        size[ 0 ] = size[ 1 ] = "height" == texture ? HeightSize : ( "normalMap" == texture ? 2 : AlbedoSize );
        size[ 2 ] = "layers" == texture ? LayerCount : 1;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
}

/*-------------------------------------------------------------------------*/

/** A texture of the test group from RGBA bytes, without mip maps */
void
MakeTexture( const char* name, UInt32 width, UInt32 height, GUCEF::vector< UInt8 >& bytes )
{GUCEF_TRACE;

    Ogre::Image image;
    image.loadDynamicImage( &bytes[ 0 ], width, height, 1, Ogre::PF_BYTE_RGBA );
    Ogre::TextureManager::getSingleton().loadImage( name, TestGroup, image, Ogre::TEX_TYPE_2D, 0 );
}

/*-------------------------------------------------------------------------*/

/**
 *  The Ogre systems with the OpenGL 3+ render system, a headless window and the shader generator, a quad mesh of 2 by 2
 *  metres in the plane z = 0 facing +Z (uv (0, 0) at the top left, tangent +X, the vertex colour VertexColour), the
 *  albedo texture and the normal map
 */
bool
SetUpOgre( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, "OgreRenderSystem_GL3Plus" );
    AddPluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddPluginEntry( *group, "OgreCodec_GucefIMAGE" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_PixelStage", 64, 64, false, &params ) )
        return false;
    if ( !setup.StartShaderGenerator() )
        return false;

    Ogre::ResourceGroupManager::getSingleton().createResourceGroup( TestGroup );
    Ogre::MaterialManager::getSingleton().create( BaseMaterial, TestGroup );
    Ogre::ManualObject quad( "quad" );
    quad.begin( BaseMaterial, Ogre::RenderOperation::OT_TRIANGLE_LIST, TestGroup );
    const float corners[ 4 ][ 2 ] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad.position( corners[ i ][ 0 ], corners[ i ][ 1 ], 0.0f );
        quad.normal( 0.0f, 0.0f, 1.0f );
        quad.tangent( Ogre::Vector3( 1.0f, 0.0f, 0.0f ) );
        quad.colour( VertexColour[ 0 ], VertexColour[ 1 ], VertexColour[ 2 ], VertexColour[ 3 ] );
        quad.textureCoord( 0.5f * ( corners[ i ][ 0 ] + 1.0f ), 0.5f * ( 1.0f - corners[ i ][ 1 ] ) );
    }
    quad.triangle( 0, 1, 2 );
    quad.triangle( 0, 2, 3 );
    quad.end();
    quad.convertToMesh( QuadMesh, TestGroup );

    GUCEF::vector< UInt8 > albedo( AlbedoSize * AlbedoSize * 4 );
    for ( UInt32 y=0; y<AlbedoSize; ++y )
        for ( UInt32 x=0; x<AlbedoSize; ++x )
            for ( UInt32 c=0; c<4; ++c )
                albedo[ ( y * AlbedoSize + x ) * 4 + c ] = AlbedoByte( x, y, c );
    MakeTexture( AlbedoTexture, AlbedoSize, AlbedoSize, albedo );
    GUCEF::vector< UInt8 > normal( 2 * 2 * 4 );
    for ( size_t i=0; i<normal.size(); ++i )
        normal[ i ] = NormalTexel[ i % 4 ];
    MakeTexture( NormalTexture, 2, 2, normal );
    GUCEF::vector< UInt8 > height( HeightSize * HeightSize * 4, 255 );
    for ( UInt32 y=0; y<HeightSize; ++y )
        for ( UInt32 x=0; x<HeightSize; ++x )
            for ( UInt32 c=0; c<3; ++c )
                height[ ( y * HeightSize + x ) * 4 + c ] = HeightByte( x, y );
    MakeTexture( HeightTexture, HeightSize, HeightSize, height );
    GUCEF::vector< UInt8 > layers( AlbedoSize * AlbedoSize * LayerCount * 4 );
    for ( size_t i=0; i<layers.size(); ++i )
        layers[ i ] = LayerByte( (UInt32) ( i / ( AlbedoSize * AlbedoSize * 4 ) ), (UInt32) ( i % 4 ) );
    Ogre::Image slices;
    slices.loadDynamicImage( &layers[ 0 ], AlbedoSize, AlbedoSize, LayerCount, Ogre::PF_BYTE_RGBA );
    Ogre::TextureManager::getSingleton().loadImage( LayerTexture, TestGroup, slices, Ogre::TEX_TYPE_2D_ARRAY, 0 );

    // the json codec of the graph library
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    if ( registry.TryLookup( "json", codec, false ) && !codec.IsNULL() )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true );
    return registry.TryLookup( "json", codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

void
TearDownOgre( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr() && Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( TestGroup ) )
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( TestGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

/** Parses a material script into the test group */
void
ParseMaterialScript( const Ogre::String& script )
{GUCEF_TRACE;

    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, TestGroup );
}

/*-------------------------------------------------------------------------*/

/** The texture units of the materials: the albedo texture and the normal map, nearest filtered */
Ogre::String
TextureUnits( void )
{GUCEF_TRACE;

    return Ogre::String( "   texture_unit albedo\n   {\n    texture " ) + AlbedoTexture + "\n    filtering none\n    tex_address_mode clamp\n   }\n"
           "   texture_unit normalMap\n   {\n    texture " + NormalTexture + "\n    filtering none\n   }\n"
           "   texture_unit height\n   {\n    texture " + HeightTexture + "\n    filtering bilinear\n   }\n"
           "   texture_unit layers\n   {\n    texture " + LayerTexture + " 2darray\n    filtering none\n   }\n";
}

/**
 *  Adds a graph to the library of the runtime and makes a material that draws it: GUCEF_Transform and GucefMaterialGraph
 *  with the graph, the shader generator states 'states', lit or not, without ambient light, both faces drawn
 */
bool
AddGraphMaterial( const Ogre::String& name, const TGraph& graph, const Ogre::String& states, bool isLit )
{GUCEF_TRACE;

    CORE::CString problem;
    TLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary();
    library.Remove( name );
    if ( !library.Add( name, graph, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the graph " << name << " is refused: " << problem );
        return false;
    }
    ParseMaterialScript( "material " + name + "\n{\n technique\n {\n  pass\n  {\n   lighting " + ( isLit ? "on" : "off" ) +
                         "\n   ambient 0 0 0 1\n   diffuse 1 1 1 1\n   cull_hardware none\n" + TextureUnits() +
                         "   rtshader_system\n   {\n    gucef_transform graph \"" + name + "\"\n    gucef_material_graph \"" + name + "\"\n" + states + "\n   }\n  }\n }\n}\n" );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The sub render state of a type of the generated technique of a material (its target render state); NULL when it has none */
const Ogre::RTShader::SubRenderState*
FindState( const Ogre::String& material, const Ogre::String& type )
{GUCEF_TRACE;

    Ogre::MaterialPtr found = Ogre::MaterialManager::getSingleton().getByName( material, TestGroup );
    if ( !found )
        return GUCEF_NULL;
    for ( unsigned short t=0; t<found->getNumTechniques(); ++t )
    {
        Ogre::Technique* technique = found->getTechnique( t );
        if ( technique->getSchemeName() != Ogre::MSN_SHADERGEN || 0 == technique->getNumPasses() )
            continue;
        const Ogre::Any& data = technique->getPass( 0 )->getUserObjectBindings().getUserAny( Ogre::RTShader::TargetRenderState::UserKey );
        if ( !data.has_value() )
            continue;
        const Ogre::RTShader::TargetRenderStatePtr state = Ogre::any_cast< Ogre::RTShader::TargetRenderStatePtr >( data );
        return state ? state->getSubRenderState( type ) : GUCEF_NULL;
    }
    return GUCEF_NULL;
}

/** The source of the pixel program of the generated technique of a material, for the log when a check fails */
Ogre::String
GeneratedPixelProgram( const Ogre::String& material )
{GUCEF_TRACE;

    Ogre::MaterialPtr found = Ogre::MaterialManager::getSingleton().getByName( material, TestGroup );
    if ( !found )
        return Ogre::String();
    for ( unsigned short t=0; t<found->getNumTechniques(); ++t )
    {
        Ogre::Technique* technique = found->getTechnique( t );
        if ( technique->getSchemeName() == Ogre::MSN_SHADERGEN && technique->getNumPasses() > 0 && technique->getPass( 0 )->getFragmentProgram() )
            return technique->getPass( 0 )->getFragmentProgram()->getSource();
    }
    return Ogre::String();
}

/*-------------------------------------------------------------------------*/

/** A scene seen from (0, 0, 20) down the negative z axis into a texture */
class CPixelScene
{
    public:

    explicit CPixelScene( const char* textureName )
        : m_sceneManager( GUCEF_NULL ), m_camera( GUCEF_NULL ), m_pixels( (size_t) ViewWidth * ViewHeight * 4 ), m_texture(), m_target( GUCEF_NULL ), m_entityCount( 0 )
    {
        m_sceneManager = Ogre::Root::getSingleton().createSceneManager();
        m_sceneManager->setAmbientLight( Ogre::ColourValue( 0, 0, 0, 1 ) );
        m_camera = m_sceneManager->createCamera( "camera" );
        m_camera->setNearClipDistance( 0.5f );
        m_camera->setFarClipDistance( 200.0f );
        m_camera->setFOVy( Ogre::Radian( FieldOfView ) );
        m_camera->setAspectRatio( (Ogre::Real) ViewWidth / (Ogre::Real) ViewHeight );
        Ogre::SceneNode* cameraNode = m_sceneManager->getRootSceneNode()->createChildSceneNode();
        cameraNode->setPosition( 0, 0, CameraDistance );
        cameraNode->attachObject( m_camera );

        m_texture = Ogre::TextureManager::getSingleton().createManual( textureName, Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, ViewWidth, ViewHeight, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
        m_target = m_texture->getBuffer()->getRenderTarget();
        m_target->setAutoUpdated( false );
        Ogre::Viewport* viewport = m_target->addViewport( m_camera );
        viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
        viewport->setOverlaysEnabled( false );
        viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    }

    ~CPixelScene()
    {
        m_target->removeAllViewports();
        Ogre::TextureManager::getSingleton().remove( m_texture );
        m_texture.reset();
        Ogre::Root::getSingleton().destroySceneManager( m_sceneManager );
    }

    Ogre::SceneManager& GetSceneManager( void ) { return *m_sceneManager; }

    /** An entity of the quad with a material at a position and orientation */
    Ogre::Entity* AddEntity( const Ogre::String& material, const Ogre::Vector3& position, const Ogre::Quaternion& orientation = Ogre::Quaternion::IDENTITY )
    {
        Ogre::Entity* entity = m_sceneManager->createEntity( "entity" + Ogre::StringConverter::toString( ++m_entityCount ), QuadMesh, TestGroup );
        entity->setMaterialName( material, TestGroup );
        m_sceneManager->getRootSceneNode()->createChildSceneNode( position, orientation )->attachObject( entity );
        return entity;
    }

    /** A directional light of colour 1 */
    void AddLight( const Ogre::Vector3& direction )
    {
        Ogre::Light* light = m_sceneManager->createLight( Ogre::Light::LT_DIRECTIONAL );
        light->setDiffuseColour( Ogre::ColourValue::White );
        light->setSpecularColour( Ogre::ColourValue::White );
        Ogre::SceneNode* node = m_sceneManager->getRootSceneNode()->createChildSceneNode();
        node->attachObject( light );
        node->setDirection( direction.normalisedCopy(), Ogre::Node::TS_WORLD );
    }

    /** A rect (area) light of colour 1 (its radiance) of 'width' x 'height' metres at 'position' that shines towards 'target' */
    Ogre::Light* AddRectLight( const Ogre::Vector3& position, const Ogre::Vector3& target, Float32 width, Float32 height )
    {
        Ogre::Light* light = m_sceneManager->createLight( Ogre::Light::LT_RECTLIGHT );
        light->setDiffuseColour( Ogre::ColourValue::White );
        light->setSpecularColour( Ogre::ColourValue::White );
        light->setSourceSize( width, height );
        Ogre::SceneNode* node = m_sceneManager->getRootSceneNode()->createChildSceneNode( position );
        node->attachObject( light );
        node->setDirection( ( target - position ).normalisedCopy(), Ogre::Node::TS_WORLD );
        return light;
    }

    /** Draws twice: the first frame makes the programs */
    void Draw( void )
    {
        for ( UInt32 i=0; i<2; ++i )
        {
            Ogre::Root::getSingleton()._fireFrameStarted();
            m_target->update();
        }
        m_target->copyContentsToMemory( Ogre::Box( 0, 0, ViewWidth, ViewHeight ), Ogre::PixelBox( ViewWidth, ViewHeight, 1, Ogre::PF_BYTE_RGBA, &m_pixels[ 0 ] ) );
    }

    const UInt8* GetPixel( Int32 x, Int32 y ) const
    {
        return &m_pixels[ ( (size_t) y * ViewWidth + x ) * 4 ];
    }

    /** The pixel (x right, y down) where a world point is seen */
    void Project( const Ogre::Vector3& world, Int32& x, Int32& y ) const
    {
        const Ogre::Vector4 clip = m_camera->getProjectionMatrix() * ( m_camera->getViewMatrix() * Ogre::Vector4( world.x, world.y, world.z, 1.0f ) );
        x = (Int32) floorf( ( clip.x / clip.w + 1.0f ) * 0.5f * (Float32) ViewWidth );
        y = (Int32) floorf( ( 1.0f - clip.y / clip.w ) * 0.5f * (Float32) ViewHeight );
    }

    /**
     *  The context of the CPU evaluator for the point of the quad of an entity that the centre of a pixel sees, and the
     *  position of that point on the quad (-1 .. 1); false when the pixel does not see the plane of the quad
     */
    bool GetPixelContext( const Ogre::Entity& entity, Int32 x, Int32 y, TEvaluator::SContext& context, Ogre::Vector2& local ) const
    {
        const Ogre::SceneNode* node = entity.getParentSceneNode();
        const Ogre::Vector3 position = node->_getDerivedPosition();
        const Ogre::Quaternion orientation = node->_getDerivedOrientation();
        const Ogre::Vector3 normal = orientation * Ogre::Vector3::UNIT_Z;
        const Ogre::Ray ray = m_camera->getCameraToViewportRay( ( x + 0.5f ) / ViewWidth, ( y + 0.5f ) / ViewHeight );
        const std::pair< bool, Ogre::Real > hit = ray.intersects( Ogre::Plane( normal, position ) );
        if ( !hit.first )
            return false;
        const Ogre::Vector3 world = ray.getPoint( hit.second );
        const Ogre::Vector3 onQuad = orientation.Inverse() * ( world - position );
        local = Ogre::Vector2( onQuad.x, onQuad.y );

        Ogre::Matrix3 rotation;
        orientation.ToRotationMatrix( rotation );
        const Ogre::Vector3 tangent = orientation * Ogre::Vector3::UNIT_X;
        context = TEvaluator::SContext();
        for ( UInt32 c=0; c<3; ++c )
        {
            context.worldPosition[ c ] = world[ c ];
            context.objectPosition[ c ] = position[ c ];
            context.cameraPosition[ c ] = 2 == c ? CameraDistance : 0.0f;
            context.normal[ c ] = normal[ c ];
            context.tangent[ c ] = tangent[ c ];
            context.sunDirection[ c ] = context.lightVector[ c ] = SunDirection[ c ];
            context.sunIlluminance[ c ] = SunIlluminance[ c ];
            for ( UInt32 k=0; k<3; ++k )
                context.objectToWorld[ c ][ k ] = rotation[ c ][ k ];
            context.objectToWorld[ c ][ 3 ] = position[ c ];
        }
        for ( UInt32 c=0; c<4; ++c )
        {
            context.vertexColour[ c ] = context.particleColour[ c ] = VertexColour[ c ];
            for ( UInt32 group=0; group<4; ++group )
                if ( entity.getSubEntity( 0 )->hasCustomParameter( PLUGINGLUE::OGRE::CTransformSubRenderState::DynamicParameterIndex + group ) )
                    context.dynamicParameters[ group ][ c ] = entity.getSubEntity( 0 )->getCustomParameter( PLUGINGLUE::OGRE::CTransformSubRenderState::DynamicParameterIndex + group )[ c ];
        }
        context.uv[ 0 ][ 0 ] = 0.5f * ( local.x + 1.0f );
        context.uv[ 0 ][ 1 ] = 0.5f * ( 1.0f - local.y );
        context.twoSidedSign = ray.getDirection().dotProduct( normal ) < 0.0f ? 1.0f : -1.0f;
        // the pixel of the target: the centre of the pixel, the origin at the lower left corner of the picture, y up
        context.viewSize[ 0 ] = (Float32) ViewWidth; context.viewSize[ 1 ] = (Float32) ViewHeight;
        context.pixelPosition[ 0 ] = (Float32) x + 0.5f; context.pixelPosition[ 1 ] = (Float32) ViewHeight - ( (Float32) y + 0.5f );
        context.screenPosition[ 0 ] = context.pixelPosition[ 0 ] / context.viewSize[ 0 ]; context.screenPosition[ 1 ] = context.pixelPosition[ 1 ] / context.viewSize[ 1 ];
        const TRegistry& registry = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry();
        context.time = (Float32) registry.GetTime(); context.gameTime = (Float32) registry.GetGameTime(); context.gameDelta = (Float32) registry.GetGameDelta();
        return true;
    }

    private:

    CPixelScene( const CPixelScene& src );
    CPixelScene& operator=( const CPixelScene& src );

    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    GUCEF::vector< UInt8 > m_pixels;
    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_target;
    UInt32 m_entityCount;
};

/*-------------------------------------------------------------------------*/

/** The colour of the buffer view of an output (or worldNormal) of a graph on the CPU at a point */
bool
EvaluateView( const TGraph& graph, const Ogre::String& view, const TEvaluator::SContext& given, const char* parameter, const Float32* values, UInt32 count, Float32 rgb[ 3 ] )
{GUCEF_TRACE;

    TEvaluator::SContext context = given;

    CTestTextures textures;
    TEvaluator evaluator( graph, textures );
    if ( GUCEF_NULL != parameter )
        evaluator.SetParameter( parameter, values, count );
    UInt32 index = 0;
    TRegistry& registry = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry();
    for ( const CORE::CDataNode* c = graph.collections.GetFirstChild(); GUCEF_NULL != c; c = c->GetNext(), ++index )
    {
        Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        if ( registry.GetValue( c->GetAttributeValueOrChildValueByName( "collection" ).AsString(), c->GetAttributeValueOrChildValueByName( "parameter" ).AsString(), value ) )
            evaluator.SetCollectionValue( index, value, graph.GetCollectionWidth( index ) );
    }
    const bool isWorldNormal = "worldNormal" == view;
    Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    UInt32 width = 0;
    if ( !isWorldNormal && graph.outputs.end() != graph.outputs.find( "normal" ) && graph.tangentSpaceNormal )
    {
        // the normal of the pixel for the other outputs
        if ( !evaluator.Evaluate( "normal", context, out, width ) )
            return false;
        const Ogre::Vector3 n( context.normal[ 0 ], context.normal[ 1 ], context.normal[ 2 ] ), t( context.tangent[ 0 ], context.tangent[ 1 ], context.tangent[ 2 ] );
        const Ogre::Vector3 world = ( t * out[ 0 ] + n.crossProduct( t ) * out[ 1 ] + n * out[ 2 ] ).normalisedCopy();
        for ( UInt32 c=0; c<3; ++c )
            context.pixelNormal[ c ] = world[ c ];
    }
    if ( !evaluator.Evaluate( isWorldNormal ? "normal" : view.c_str(), context, out, width ) || !evaluator.GetProblems().empty() )
        return false;
    if ( isWorldNormal )
    {
        // the tangent space normal through the frame of the vertex (the bitangent is cross( normal, tangent ))
        const Ogre::Vector3 n( context.normal[ 0 ], context.normal[ 1 ], context.normal[ 2 ] );
        const Ogre::Vector3 t( context.tangent[ 0 ], context.tangent[ 1 ], context.tangent[ 2 ] );
        const Ogre::Vector3 world = ( t * out[ 0 ] + n.crossProduct( t ) * out[ 1 ] + n * out[ 2 ] ).normalisedCopy();
        for ( UInt32 c=0; c<3; ++c )
            rgb[ c ] = world[ c ] * 0.5f + 0.5f;
        return true;
    }
    for ( UInt32 c=0; c<3; ++c )
        rgb[ c ] = out[ 1 == width ? 0 : c ];
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  The largest difference, in 1/255, between the pixels the GPU drew of the quad of an entity and the buffer view on the
 *  CPU, over a grid of pixels inside the quad; 'avoidTexelEdges' leaves out the pixels near the edge of an albedo texel.
 *  Negative when no pixel could be compared.
 */
Float32
MeasureView( const CPixelScene& scene, const Ogre::Entity& entity, const TGraph& graph, const Ogre::String& view, bool avoidTexelEdges,
             const char* parameter = GUCEF_NULL, const Float32* values = GUCEF_NULL, UInt32 count = 0 )
{GUCEF_TRACE;

    Int32 cx = 0, cy = 0;
    scene.Project( entity.getParentSceneNode()->_getDerivedPosition(), cx, cy );
    Float32 largest = -1.0f;
    for ( Int32 dy=-12; dy<=12; dy+=3 )
    {
        for ( Int32 dx=-12; dx<=12; dx+=3 )
        {
            const Int32 x = cx + dx, y = cy + dy;
            TEvaluator::SContext context;
            Ogre::Vector2 local;
            if ( x < 0 || y < 0 || x >= (Int32) ViewWidth || y >= (Int32) ViewHeight || !scene.GetPixelContext( entity, x, y, context, local ) )
                continue;
            if ( fabsf( local.x ) > 0.85f || fabsf( local.y ) > 0.85f )
                continue;
            if ( avoidTexelEdges )
            {
                const Float32 fu = context.uv[ 0 ][ 0 ] * AlbedoSize - floorf( context.uv[ 0 ][ 0 ] * AlbedoSize );
                const Float32 fv = context.uv[ 0 ][ 1 ] * AlbedoSize - floorf( context.uv[ 0 ][ 1 ] * AlbedoSize );
                if ( fu < 0.15f || fu > 0.85f || fv < 0.15f || fv > 0.85f )
                    continue;
            }
            Float32 rgb[ 3 ];
            if ( !EvaluateView( graph, view, context, parameter, values, count, rgb ) )
                return -1.0f;
            const UInt8* pixel = scene.GetPixel( x, y );
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 expected = 255.0f * ( rgb[ c ] < 0.0f ? 0.0f : ( rgb[ c ] > 1.0f ? 1.0f : rgb[ c ] ) );
                const Float32 error = fabsf( (Float32) pixel[ c ] - expected );
                largest = error > largest ? error : largest;
            }
        }
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: buffer view " << view << " of " << entity.getSubEntity( 0 )->getMaterialName()
        << ": largest GPU - CPU difference " << largest << " / 255" );
    return largest;
}

/** Whether the view of a material is drawn within the tolerance; logs the pixel program when not */
bool
IsViewRight( const CPixelScene& scene, const Ogre::Entity& entity, const TGraph& graph, const Ogre::String& view, bool avoidTexelEdges,
             const char* parameter = GUCEF_NULL, const Float32* values = GUCEF_NULL, UInt32 count = 0 )
{GUCEF_TRACE;

    const Float32 error = MeasureView( scene, entity, graph, view, avoidTexelEdges, parameter, values, count );
    const bool isRight = error >= 0.0f && error <= ColourTolerance;
    if ( !isRight )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the pixel program of " << entity.getSubEntity( 0 )->getMaterialName()
            << ":\n" << GeneratedPixelProgram( entity.getSubEntity( 0 )->getMaterialName() ) );
    return isRight;
}

/*-------------------------------------------------------------------------*/

void
TestPixelCompilerWithoutGpu( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "MaterialGraphCompiler: the calls of the pixel stage as text, its inputs and textures, and what the pixel stage refuses by name" )
        try
        {
            TGraph graph;
            ASSERT_TRUE( graph.AddTexture( "albedo", "2d", false ) );
            const Int32 tinted = Op( graph, "mul", Ids( SampleRgb( graph, "albedo" ), OpWith( graph, "swizzle", Ids( Op( graph, "vertexColor", Ids() ) ), "mask", "xyz" ) ) );
            graph.outputs[ "baseColor" ] = tinted;
            graph.outputs[ "roughness" ] = Op( graph, "twoSidedSign", Ids() );
            graph.outputs[ "emissive" ] = OpWith( graph, "swizzle", Ids( OpWith( graph, "texCoord", Ids(), "set", 1 ) ), "mask", "xy0" );
            CORE::CString problem, text;
            ASSERT_TRUE( graph.Validate( problem ) );
            ASSERT_TRUE( TCompiler::CompileToText( graph, TGraph::STAGE_PIXEL, text, problem ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the pixel stage:\n" << text );
            ASSERT_TRUE( text.HasSubstr( "# pixel" ) >= 0 );
            ASSERT_TRUE( text.HasSubstr( "GUCEF_MG_Sample2d" ) >= 0 );
            ASSERT_TRUE( text.HasSubstr( "input:twoSidedSign" ) >= 0 && text.HasSubstr( "input:vertexColour" ) >= 0 && text.HasSubstr( "input:texCoord1" ) >= 0 );
            UInt32 needs = 0;
            CORE::CString::StringSet textures;
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( graph, needs, textures, problem ) );
            ASSERT_TRUE( 0 != ( needs & ( 1u << TCompiler::PIXEL_INPUT_TWO_SIDED_SIGN ) ) && 0 != ( needs & ( 1u << TCompiler::PIXEL_INPUT_VERTEX_COLOUR ) ) );
            ASSERT_TRUE( 0 != ( needs & ( 1u << TCompiler::PIXEL_INPUT_TEXCOORD0 ) ) && 0 != ( needs & ( 1u << ( TCompiler::PIXEL_INPUT_TEXCOORD0 + 1 ) ) ) );
            ASSERT_TRUE( 0 == ( needs & ( 1u << ( TCompiler::PIXEL_INPUT_TEXCOORD0 + 2 ) ) ) );
            ASSERT_TRUE( 1 == textures.size() && textures.end() != textures.find( "albedo" ) );
            ASSERT_TRUE( TCompiler::HasPixelOutput( graph, TCompiler::PIXEL_OUTPUT_BASE_COLOR ) && !TCompiler::HasPixelOutput( graph, TCompiler::PIXEL_OUTPUT_METALLIC ) );
            ASSERT_FALSE( TCompiler::HasPixelOutput( graph, TCompiler::PIXEL_OUTPUT_NORMAL ) );

            // the shading models and outputs of later work, the inputs it does not have yet: refused with their name
            TGraph clearCoat = graph;
            clearCoat.shadingModel = "clearCoat";
            clearCoat.outputs[ "clearCoat" ] = K1( clearCoat, 0.8f );
            clearCoat.outputs[ "clearCoatRoughness" ] = K1( clearCoat, 0.1f );
            problem.Clear();
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( clearCoat, needs, textures, problem ) );
            ASSERT_TRUE( TCompiler::HasPixelOutput( clearCoat, TCompiler::PIXEL_OUTPUT_CLEAR_COAT ) && TCompiler::HasPixelOutput( clearCoat, TCompiler::PIXEL_OUTPUT_CLEAR_COAT_ROUGHNESS ) );
            ASSERT_TRUE( 1 == TCompiler::GetPixelOutputWidth( TCompiler::PIXEL_OUTPUT_CLEAR_COAT ) && 1 == TCompiler::GetPixelOutputWidth( TCompiler::PIXEL_OUTPUT_THICKNESS ) );
            Float32 coatDefault[ 4 ], roughnessDefault[ 4 ], thicknessDefault[ 4 ];
            TCompiler::GetPixelOutputDefault( TCompiler::PIXEL_OUTPUT_CLEAR_COAT, coatDefault );
            TCompiler::GetPixelOutputDefault( TCompiler::PIXEL_OUTPUT_CLEAR_COAT_ROUGHNESS, roughnessDefault );
            TCompiler::GetPixelOutputDefault( TCompiler::PIXEL_OUTPUT_THICKNESS, thicknessDefault );
            ASSERT_TRUE( 1.0f == coatDefault[ 0 ] && 0.0f == roughnessDefault[ 0 ] && 1.0f == thicknessDefault[ 0 ] );
            // the separate coat normal and the diffusion profile output are refused by name
            TGraph coatNormal = clearCoat;
            coatNormal.outputs[ "clearCoatNormal" ] = K3( coatNormal, 0.0f, 0.0f, 1.0f );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetPixelStageNeeds( coatNormal, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "clearCoatNormal" ) >= 0 );
            TGraph diffusion = graph;
            diffusion.outputs[ "diffusionProfile" ] = K1( diffusion, 1.0f );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetPixelStageNeeds( diffusion, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "diffusionProfile" ) >= 0 );
            // the thickness belongs to subsurfaceProfile
            TGraph thick = graph;
            thick.outputs[ "thickness" ] = K1( thick, 0.5f );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetPixelStageNeeds( thick, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "thickness" ) >= 0 );
            TGraph profiled = thick;
            profiled.shadingModel = "subsurfaceProfile";
            problem.Clear();
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( profiled, needs, textures, problem ) );
            TGraph coated = graph;
            coated.outputs[ "clearCoatRoughness" ] = K1( coated, 0.2f );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetPixelStageNeeds( coated, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "clearCoatRoughness" ) >= 0 );
            // hair: the surface outputs of the hair lighting are accepted, the normal and the tangent (the normal of a strand is its tangent) are refused by name
            TGraph hair = graph;
            hair.shadingModel = "hair";
            hair.outputs[ "customData0" ] = K1( hair, 0.5f );
            problem.Clear();
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( hair, needs, textures, problem ) );
            ASSERT_TRUE( TCompiler::HasPixelOutput( hair, TCompiler::PIXEL_OUTPUT_CUSTOM_DATA0 ) );
            TGraph hairNormal = hair;
            hairNormal.outputs[ "normal" ] = K3( hairNormal, 0.0f, 0.0f, 1.0f );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetPixelStageNeeds( hairNormal, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "normal" ) >= 0 && problem.HasSubstr( "hair" ) >= 0 );
            TGraph hairTangent = hair;
            hairTangent.outputs[ "tangent" ] = K3( hairTangent, 1.0f, 0.0f, 0.0f );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetPixelStageNeeds( hairTangent, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "tangent" ) >= 0 && problem.HasSubstr( "hair" ) >= 0 );
            TGraph hairAnisotropy = hair;
            hairAnisotropy.outputs[ "anisotropy" ] = K1( hairAnisotropy, 0.5f );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetPixelStageNeeds( hairAnisotropy, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "anisotropy" ) >= 0 );
            TGraph subsurface = graph;
            subsurface.shadingModel = "subsurface";
            subsurface.outputs[ "subsurfaceColor" ] = K3( subsurface, 1.0f, 0.0f, 0.0f );
            subsurface.outputs[ "customData0" ] = K1( subsurface, 0.5f );
            problem.Clear();
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( subsurface, needs, textures, problem ) );
            ASSERT_TRUE( TCompiler::HasPixelOutput( subsurface, TCompiler::PIXEL_OUTPUT_SUBSURFACE_COLOR ) && TCompiler::HasPixelOutput( subsurface, TCompiler::PIXEL_OUTPUT_CUSTOM_DATA0 ) );
            // the inputs of the scene, the particle and the pixel
            const char* inputs[ 10 ][ 2 ] = { { "pixelNormalWS", "input:normalWS" }, { "reflectionVectorWS", "GUCEF_MG_ReflectionVector" }, { "particleColor", "input:vertexColour" },
                                              { "particleRandom", "input:instanceRandom" }, { "exposure", "gucefMgExposure" }, { "sunDirection", "gucefMgSun.xyz" },
                                              { "sunIlluminance", "gucefMgSunIlluminance.xyz" }, { "lightVector", "gucefMgSun.xyz" }, { "dynamicParameter", "gucefMgDynamic0" },
                                              { "viewSize", "auto:" } };
            for ( UInt32 i=0; i<10; ++i )
            {
                TGraph input;
                const Int32 value = Op( input, inputs[ i ][ 0 ], Ids() );
                input.outputs[ "emissive" ] = Op( input, "mul", Ids( K3( input, 1.0f, 1.0f, 1.0f ), OpWith( input, "swizzle", Ids( value ), "mask", "x" ) ) );
                problem.Clear();
                ASSERT_TRUE( TCompiler::CompileToText( input, TGraph::STAGE_PIXEL, text, problem ) );
                ASSERT_TRUE( text.HasSubstr( inputs[ i ][ 1 ] ) >= 0 );
            }
            // the normal of the pixel is that of the output 'normal', for the nodes of that output the normal of the vertex
            TGraph ownNormal;
            const Int32 pixelNormal = Op( ownNormal, "pixelNormalWS", Ids() );
            ownNormal.outputs[ "emissive" ] = pixelNormal;
            ownNormal.outputs[ "normal" ] = K3( ownNormal, 0.0f, 0.6f, 0.8f );
            ASSERT_TRUE( TCompiler::CompileToText( ownNormal, TGraph::STAGE_PIXEL, text, problem ) && text.HasSubstr( "GUCEF_MG_SurfaceNormal" ) >= 0 && text.HasSubstr( "input:tangentFrame" ) >= 0 );
            ownNormal.outputs[ "normal" ] = pixelNormal;
            ASSERT_TRUE( TCompiler::CompileToText( ownNormal, TGraph::STAGE_PIXEL, text, problem ) && text.HasSubstr( "GUCEF_MG_SurfaceNormal" ) >= 0 );
            // the groups of the values of an object
            for ( Int32 group=-1; group<5; ++group )
            {
                TGraph dynamic;
                dynamic.outputs[ "emissive" ] = OpWith( dynamic, "swizzle", Ids( OpWith( dynamic, "dynamicParameter", Ids(), "group", group ) ), "mask", "xyz" );
                ASSERT_TRUE( TCompiler::CompileToText( dynamic, TGraph::STAGE_PIXEL, text, problem ) == ( group >= 0 && group < 4 ) );
            }
            // a decal: its opacity times that of its vertices, over the surface under it
            TGraph decal;
            decal.domain = "decal";
            decal.shadingModel = "unlit";
            decal.blend = "translucent";
            decal.outputs[ "emissive" ] = K3( decal, 1.0f, 1.0f, 1.0f );
            const bool isDecalCompiled = TCompiler::CompileToText( decal, TGraph::STAGE_PIXEL, text, problem );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the decal: " << text << problem );
            ASSERT_TRUE( isDecalCompiled );
            ASSERT_TRUE( text.HasSubstr( "input:vertexColour" ) >= 0 );
            decal.outputs[ "opacity" ] = K1( decal, 0.5f );
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( decal, needs, textures, problem ) && 0 != ( needs & ( 1u << TCompiler::PIXEL_INPUT_VERTEX_COLOUR ) ) );
            decal.blend = "opaque";
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetPixelStageNeeds( decal, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "decal" ) >= 0 );
            TGraph dithered = graph;
            dithered.blend = "masked";
            dithered.ditherOpacityMask = true;
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetPixelStageNeeds( dithered, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "ditherOpacityMask" ) >= 0 );

            // the shading models of the lighting state
            TLighting::EShadingModel model = TLighting::SHADING_MODEL_DEFAULT_LIT;
            ASSERT_TRUE( TLighting::ParseShadingModel( "unlit", model ) && TLighting::SHADING_MODEL_UNLIT == model );
            ASSERT_TRUE( TLighting::ParseShadingModel( "defaultLit", model ) && TLighting::SHADING_MODEL_DEFAULT_LIT == model );
            ASSERT_TRUE( TLighting::ParseShadingModel( "subsurface", model ) && TLighting::SHADING_MODEL_SUBSURFACE == model );
            ASSERT_TRUE( TLighting::ParseShadingModel( "twoSidedFoliage", model ) && TLighting::SHADING_MODEL_TWO_SIDED_FOLIAGE == model );
            ASSERT_TRUE( TLighting::ParseShadingModel( "cloth", model ) && TLighting::SHADING_MODEL_CLOTH == model );
            ASSERT_TRUE( Ogre::String( "twoSidedFoliage" ) == TLighting::GetShadingModelName( TLighting::SHADING_MODEL_TWO_SIDED_FOLIAGE ) );
            ASSERT_TRUE( TLighting::ParseShadingModel( "clearCoat", model ) && TLighting::SHADING_MODEL_CLEAR_COAT == model );
            ASSERT_TRUE( TLighting::ParseShadingModel( "subsurfaceProfile", model ) && TLighting::SHADING_MODEL_SUBSURFACE_PROFILE == model );
            ASSERT_TRUE( TLighting::ParseShadingModel( "hair", model ) && TLighting::SHADING_MODEL_HAIR == model && Ogre::String( "hair" ) == TLighting::GetShadingModelName( model ) );
            ASSERT_FALSE( TLighting::ParseShadingModel( "nonsense", model ) );
            // the models of the format without an exact implementation: refused by name with the reason
            const char* unavailable[ 5 ] = { "preintegratedSkin", "thinTranslucent", "singleLayerWater", "eye", "perPixel" };
            for ( UInt32 i=0; i<5; ++i )
            {
                Ogre::String why;
                ASSERT_TRUE( TLighting::IsUnavailableShadingModel( unavailable[ i ], why ) && !why.empty() );
                ASSERT_FALSE( TLighting::ParseShadingModel( unavailable[ i ], model ) );
            }
            Ogre::String noReason;
            ASSERT_FALSE( TLighting::IsUnavailableShadingModel( "cloth", noReason ) );
            ASSERT_FALSE( TLighting::IsUnavailableShadingModel( "hair", noReason ) );
            ASSERT_TRUE( (Int32) TCompiler::PIXEL_OUTPUT_COUNT == TGraphState::GetViewIndex( "worldNormal" ) && 0 == TGraphState::GetViewIndex( "baseColor" ) && -1 == TGraphState::GetViewIndex( "nothing" ) );
            ASSERT_TRUE( (Int32) TCompiler::PIXEL_OUTPUT_SUBSURFACE_COLOR == TGraphState::GetViewIndex( "subsurfaceColor" ) );

            // anisotropy and tangent: outputs of defaultLit (and unlit, which ignores them); with another model refused by name
            TGraph anisotropic = graph;
            anisotropic.outputs[ "anisotropy" ] = K1( anisotropic, 0.5f );
            anisotropic.outputs[ "tangent" ] = K3( anisotropic, 0.0f, 1.0f, 0.0f );
            problem.Clear();
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( anisotropic, needs, textures, problem ) );
            ASSERT_TRUE( TCompiler::HasPixelOutput( anisotropic, TCompiler::PIXEL_OUTPUT_ANISOTROPY ) && TCompiler::HasPixelOutput( anisotropic, TCompiler::PIXEL_OUTPUT_TANGENT ) );
            ASSERT_TRUE( TCompiler::CompileToText( anisotropic, TGraph::STAGE_PIXEL, text, problem ) && text.HasSubstr( "out:anisotropy" ) >= 0 );
            TGraph anisotropicCloth = anisotropic;
            anisotropicCloth.shadingModel = "cloth";
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetPixelStageNeeds( anisotropicCloth, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "anisotropy" ) >= 0 && problem.HasSubstr( "cloth" ) >= 0 );
            TGraph worldTangent = anisotropic;
            worldTangent.tangentSpaceNormal = false;
            worldTangent.outputs.erase( "tangent" );
            problem.Clear();
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( worldTangent, needs, textures, problem ) );
            ASSERT_TRUE( 0 != ( needs & ( 1u << TCompiler::PIXEL_INPUT_TANGENT_WS ) ) );
            ASSERT_TRUE( (Int32) TCompiler::PIXEL_OUTPUT_TANGENT == TGraphState::GetViewIndex( "tangent" ) );

            // the translucency lighting of a lit translucent graph: surfacePerPixel only, the others refused by name
            const char* translucencyModes[ 5 ] = { "volumetricNonDirectional", "volumetricDirectional", "volumetricPerVertexNonDirectional",
                                                   "volumetricPerVertexDirectional", "surface" };
            for ( UInt32 i=0; i<5; ++i )
            {
                TGraph translucent = graph;
                translucent.blend = "translucent";
                translucent.translucencyLighting = translucencyModes[ i ];
                problem.Clear();
                ASSERT_FALSE( TCompiler::GetPixelStageNeeds( translucent, needs, textures, problem ) );
                ASSERT_TRUE( problem.HasSubstr( translucencyModes[ i ] ) >= 0 );
                translucent.shadingModel = "unlit";
                ASSERT_TRUE( TCompiler::GetPixelStageNeeds( translucent, needs, textures, problem ) );
            }
            TGraph perPixel = graph;
            perPixel.blend = "additive";
            perPixel.translucencyLighting = "surfacePerPixel";
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( perPixel, needs, textures, problem ) );
            TGraph opaque = graph;
            opaque.translucencyLighting = "volumetricDirectional";
            ASSERT_TRUE( TCompiler::GetPixelStageNeeds( opaque, needs, textures, problem ) );

        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestBufferViews( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefMaterialGraph buffer views: constant, parameter, collection, texCoord, vertexColor, a nearest filtered texture, twoSidedSign front and back and a normal map in the world draw the colours of the CPU evaluator" )
        try
        {
            TGraph constant;
            constant.outputs[ "baseColor" ] = K3( constant, 0.25f, 0.5f, 0.75f );
            ASSERT_TRUE( AddGraphMaterial( "PS/Constant", constant, "    gucef_material_view baseColor", false ) );

            TGraph parameter;
            const Float32 defaults[ 3 ] = { 1.0f, 0.0f, 0.0f };
            ASSERT_TRUE( parameter.AddParameter( "tint", "float3", defaults, 3 ) );
            parameter.outputs[ "baseColor" ] = parameter.AddParameterNode( "tint" );
            ASSERT_TRUE( AddGraphMaterial( "PS/Parameter", parameter, "    gucef_material_param tint 0.2 0.4 0.6\n    gucef_material_view baseColor", false ) );

            TGraph collection;
            const UInt32 entry = collection.AddCollection( "PS/TestCollection", "roughness", "float" );
            collection.outputs[ "roughness" ] = collection.AddCollectionNode( entry );
            ASSERT_TRUE( AddGraphMaterial( "PS/Collection", collection, "    gucef_material_view roughness", false ) );
            PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry().SetScalar( "PS/TestCollection", "roughness", 0.65f );

            TGraph texCoord;
            texCoord.outputs[ "baseColor" ] = OpWith( texCoord, "swizzle", Ids( OpWith( texCoord, "texCoord", Ids(), "set", 0 ) ), "mask", "xy1" );
            ASSERT_TRUE( AddGraphMaterial( "PS/TexCoord", texCoord, "    gucef_material_view baseColor", false ) );

            TGraph vertexColour;
            vertexColour.outputs[ "emissive" ] = OpWith( vertexColour, "swizzle", Ids( Op( vertexColour, "vertexColor", Ids() ) ), "mask", "xyz" );
            ASSERT_TRUE( AddGraphMaterial( "PS/VertexColor", vertexColour, "    gucef_material_view emissive", false ) );

            TGraph texture;
            ASSERT_TRUE( texture.AddTexture( "albedo", "2d", false ) );
            texture.outputs[ "baseColor" ] = SampleRgb( texture, "albedo" );
            ASSERT_TRUE( AddGraphMaterial( "PS/Texture", texture, "    gucef_material_view baseColor", false ) );

            // 1 for a front face, 0 for a back face
            TGraph twoSided;
            CORE::CDataNode code;
            code.SetAttribute( "code", "float s = side * 0.5;\nreturn s + 0.5;" );
            code.SetAttribute( "outputWidth", 1 );
            code.SetValuesOfChildByName( "inputNames", CORE::CDataNode::TVariantVector( 1, CORE::CVariant( CORE::CString( "side" ) ) ) );
            twoSided.outputs[ "metallic" ] = twoSided.AddNode( "custom", Ids( Op( twoSided, "twoSidedSign", Ids() ) ), 1, &code );
            ASSERT_TRUE( AddGraphMaterial( "PS/TwoSided", twoSided, "    gucef_material_view metallic", false ) );

            // the normal map in tangent space: texel * 2 - 1
            TGraph normalMap;
            ASSERT_TRUE( normalMap.AddTexture( "normalMap", "2d", false ) );
            normalMap.outputs[ "normal" ] = Op( normalMap, "sub", Ids( Op( normalMap, "mul", Ids( SampleRgb( normalMap, "normalMap" ), K1( normalMap, 2.0f ) ) ), K1( normalMap, 1.0f ) ) );
            ASSERT_TRUE( AddGraphMaterial( "PS/NormalMap", normalMap, "    gucef_material_view worldNormal", false ) );

            CPixelScene scene( "pluginglueOGRE_TestApp/PixelStageViews" );
            const Ogre::Quaternion turned( Ogre::Radian( 0.4f ), Ogre::Vector3::UNIT_Z );
            const Ogre::Quaternion backwards( Ogre::Radian( 3.14159265f ), Ogre::Vector3::UNIT_Y );
            Ogre::Entity* constantQuad = scene.AddEntity( "PS/Constant", Ogre::Vector3( -6.0f, 5.0f, 0.0f ) );
            Ogre::Entity* parameterQuad = scene.AddEntity( "PS/Parameter", Ogre::Vector3( 0.0f, 5.0f, 0.0f ) );
            Ogre::Entity* collectionQuad = scene.AddEntity( "PS/Collection", Ogre::Vector3( 6.0f, 5.0f, 0.0f ) );
            Ogre::Entity* texCoordQuad = scene.AddEntity( "PS/TexCoord", Ogre::Vector3( -6.0f, 0.0f, 0.0f ) );
            Ogre::Entity* colourQuad = scene.AddEntity( "PS/VertexColor", Ogre::Vector3( 0.0f, 0.0f, 0.0f ) );
            Ogre::Entity* textureQuad = scene.AddEntity( "PS/Texture", Ogre::Vector3( 6.0f, 0.0f, 0.0f ) );
            Ogre::Entity* frontQuad = scene.AddEntity( "PS/TwoSided", Ogre::Vector3( -6.0f, -5.0f, 0.0f ) );
            Ogre::Entity* backQuad = scene.AddEntity( "PS/TwoSided", Ogre::Vector3( 0.0f, -5.0f, 0.0f ), backwards );
            Ogre::Entity* normalQuad = scene.AddEntity( "PS/NormalMap", Ogre::Vector3( 6.0f, -5.0f, 0.0f ), turned );
            scene.Draw();

            const Float32 given[ 3 ] = { 0.2f, 0.4f, 0.6f };
            ASSERT_TRUE( IsViewRight( scene, *constantQuad, constant, "baseColor", false ) );
            ASSERT_TRUE( IsViewRight( scene, *parameterQuad, parameter, "baseColor", false, "tint", given, 3 ) );
            ASSERT_TRUE( IsViewRight( scene, *collectionQuad, collection, "roughness", false ) );
            ASSERT_TRUE( IsViewRight( scene, *texCoordQuad, texCoord, "baseColor", false ) );
            ASSERT_TRUE( IsViewRight( scene, *colourQuad, vertexColour, "emissive", false ) );
            ASSERT_TRUE( IsViewRight( scene, *textureQuad, texture, "baseColor", true ) );
            ASSERT_TRUE( IsViewRight( scene, *frontQuad, twoSided, "metallic", false ) );
            ASSERT_TRUE( IsViewRight( scene, *backQuad, twoSided, "metallic", false ) );
            ASSERT_TRUE( IsViewRight( scene, *normalQuad, normalMap, "worldNormal", false ) );
            const TGraphState* state = static_cast< const TGraphState* >( FindState( "PS/Texture", TGraphState::GetTypeName() ) );
            ASSERT_TRUE( GUCEF_NULL != state && state->IsGraphApplied() && "baseColor" == state->GetView() );

            // a level sequence moves the green of the tint, and puts it back
            SFX::CLevelSequenceDefinition sequence;
            sequence.m_end = 2.0f;
            sequence.m_restoreState = true;
            SFX::CLevelSequenceDefinition::SMaterialTrack track;
            track.material = "PS/Parameter";
            track.parameter = "tint";
            track.component = 1;
            track.keys.resize( 2 );
            track.keys[ 1 ].time = 2.0f;
            track.keys[ 1 ].value = 1.0f;
            sequence.m_materials.push_back( track );
            track.parameter = "none";
            sequence.m_materials.push_back( track );
            PLUGINGLUE::OGRE::CLevelSequencePlayer player;
            ASSERT_TRUE( player.Bind( scene.GetSceneManager(), sequence, "" ) && 1 == player.GetResolvedCount() && 1 == player.GetUnresolvedNames().size() );
            ASSERT_TRUE( player.Play() && player.Update( 1.6f ) );
            scene.Draw();
            const Float32 moved[ 3 ] = { 0.2f, 0.8f, 0.6f };
            ASSERT_TRUE( IsViewRight( scene, *parameterQuad, parameter, "baseColor", false, "tint", moved, 3 ) );
            ASSERT_TRUE( IsViewRight( scene, *constantQuad, constant, "baseColor", false ) );
            player.Stop();
            scene.Draw();
            ASSERT_TRUE( IsViewRight( scene, *parameterQuad, parameter, "baseColor", false, "tint", given, 3 ) );
            ASSERT_FALSE( PLUGINGLUE::OGRE::CMaterialGraphUniforms::SetMaterialParameter( "PS/Texture", "tint", moved ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Adds a linear track over 2 seconds of a component of a factor of a material */
void
AddFactorTrack( SFX::CLevelSequenceDefinition& sequence, const char* material, const char* factor, UInt32 component, Float32 from, Float32 to )
{GUCEF_TRACE;

    SFX::CLevelSequenceDefinition::SMaterialTrack track;
    track.material = material;
    track.parameter = factor;
    track.component = component;
    track.keys.resize( 2 );
    track.keys[ 0 ].value = from;
    track.keys[ 1 ].time = 2.0f;
    track.keys[ 1 ].value = to;
    sequence.m_materials.push_back( track );
}

/*-------------------------------------------------------------------------*/

/** Whether the middles of two quads have the same colour */
bool
IsSameColour( const CPixelScene& scene, const Ogre::Vector3& a, const Ogre::Vector3& b, Int32 tolerance )
{GUCEF_TRACE;

    Int32 x[ 2 ], y[ 2 ];
    scene.Project( a, x[ 0 ], y[ 0 ] );
    scene.Project( b, x[ 1 ], y[ 1 ] );
    const UInt8* first = scene.GetPixel( x[ 0 ], y[ 0 ] );
    const UInt8* second = scene.GetPixel( x[ 1 ], y[ 1 ] );
    for ( UInt32 c=0; c<3; ++c )
        if ( abs( (Int32) first[ c ] - (Int32) second[ c ] ) > tolerance )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the colours " << (UInt32) first[ 0 ] << " " << (UInt32) first[ 1 ] << " " << (UInt32) first[ 2 ] << " and " <<
                       (UInt32) second[ 0 ] << " " << (UInt32) second[ 1 ] << " " << (UInt32) second[ 2 ] << " differ" );
            return false;
        }
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestReplacedMaterials( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Replaced materials: a material in the place of that of a mesh keeps the colours of the vertices as a factor and the skinning, from the user data of the entity too" )
        try
        {
            typedef PLUGINGLUE::OGRE::CSubMeshMaterials TMaterials;
            const char* const names[ 6 ] = { "Own", "Plain", "PlainTinted", "OwnSkin", "OwnPalette", "Read" };
            const char* const states[ 6 ] = { "gucef_vertex_colour on", "", "gucef_vertex_colour on", "hardware_skinning 32 2", "gucef_skinning influences 4 normals true", "gucef_vertex_colour on" };
            Ogre::MaterialPtr made[ 6 ];
            for ( UInt32 m=0; m<6; ++m )
            {
                const Ogre::String name = Ogre::String( "PS/Replaced" ) + names[ m ];
                ParseMaterialScript( "material " + name + "\n{\n technique\n {\n  pass\n  {\n   diffuse 0.9 0.8 0.7 1\n   specular 0.8 0 0 1 0\n   cull_hardware none\n   rtshader_system\n   {\n    lighting_stage metal_roughness\n    " +
                                     Ogre::String( states[ m ] ) + "\n   }\n  }\n }\n}\n" );
                made[ m ] = Ogre::MaterialManager::getSingleton().getByName( name, TestGroup );
                ASSERT_TRUE( (bool) made[ m ] );
            }
            CPixelScene scene( "pluginglueOGRE_TestApp/Replaced" );
            scene.AddLight( Ogre::Vector3( 0.0f, 0.0f, -1.0f ) );
            const Ogre::Vector3 places[ 3 ] = { Ogre::Vector3( 0.0f, 4.0f, 0.0f ), Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3( 0.0f, -4.0f, 0.0f ) };
            Ogre::Entity* listed = scene.AddEntity( "PS/ReplacedOwn", places[ 0 ] );
            Ogre::SubMesh* subMesh = listed->getMesh()->getSubMesh( 0 );
            const Ogre::MaterialPtr before = subMesh->getMaterial();
            subMesh->setMaterial( made[ 0 ] );
            scene.AddEntity( "PS/ReplacedPlainTinted", places[ 1 ] );
            Ogre::Entity* plain = scene.AddEntity( "PS/ReplacedPlain", places[ 2 ] );
            listed->getUserObjectBindings().setUserAny( TMaterials::MaterialListKey, Ogre::Any( Ogre::String( "PS/ReplacedPlain;PS/Nothing" ) ) );
            CORE::CString::StringVector problems;
            ASSERT_TRUE( 1 == TMaterials::Apply( *listed, TestGroup, problems ) && problems.empty() );
            const Ogre::MaterialPtr adapted = listed->getSubEntity( 0 )->getMaterial();
            ASSERT_TRUE( adapted != made[ 1 ] && adapted == TMaterials::Adapt( made[ 1 ], *made[ 0 ] ) && 0 == TMaterials::Apply( *listed, TestGroup, problems ) );
            scene.Draw();
            ASSERT_TRUE( IsSameColour( scene, places[ 0 ], places[ 1 ], 2 ) );
            ASSERT_FALSE( IsSameColour( scene, places[ 2 ], places[ 1 ], 10 ) );
            // a replacement that has the state, and the one of the mesh itself, stay
            ASSERT_TRUE( made[ 5 ] == TMaterials::Adapt( made[ 5 ], *made[ 0 ] ) && made[ 0 ] == TMaterials::Adapt( made[ 0 ], *made[ 0 ] ) );
            listed->getUserObjectBindings().setUserAny( TMaterials::MaterialListKey, Ogre::Any( Ogre::String( "PS/Nothing" ) ) );
            ASSERT_TRUE( 0 == TMaterials::Apply( *listed, TestGroup, problems ) && 1 == problems.size() );
            ASSERT_TRUE( 1 == TMaterials::ApplyScene( *scene.GetSceneManager().getRootSceneNode(), TestGroup, problems ) && adapted == plain->getSubEntity( 0 )->getMaterial() );

            Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            const Ogre::String types[ 2 ] = { Ogre::RTShader::SRS_HARDWARE_SKINNING, PLUGINGLUE::OGRE::CGucefSkinningSubRenderState::GetTypeName() };
            for ( UInt32 s=0; s<2; ++s )
            {
                const Ogre::MaterialPtr skinned = TMaterials::Adapt( made[ 1 ], *made[ 3 + s ] );
                ASSERT_TRUE( skinned != made[ 1 ] );
                const Ogre::RTShader::RenderState* state = generator.getRenderState( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, *skinned, 0 );
                ASSERT_TRUE( GUCEF_NULL != state && GUCEF_NULL != state->getSubRenderState( types[ s ] ) );
                ASSERT_TRUE( skinned->getTechnique( 0 )->getPass( 0 )->getDiffuse() == made[ 1 ]->getTechnique( 0 )->getPass( 0 )->getDiffuse() );
            }
            subMesh->setMaterial( before );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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
TestTwoSidedLighting( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefTwoSided: the line gucef_two_sided on is read and written, and lights a back face from its own side, with a normal map too; without it a back face has the light of the front" )
        try
        {
            typedef PLUGINGLUE::OGRE::CTwoSidedSubRenderState TTwoSided;
            const Ogre::String normalMap = Ogre::String( "   texture_unit NormalMap\n   {\n    texture " ) + NormalTexture + "\n    filtering none\n    rtshader_system\n    {\n     normal_map tangent_space\n    }\n   }\n";
            // plain and with a normal map; without the state and with it
            for ( UInt32 m=0; m<2; ++m )
                for ( UInt32 t=0; t<2; ++t )
                    ParseMaterialScript( Ogre::String( "material PS/Sides" ) + ( 0 == m ? "Plain" : "Bumpy" ) + ( 0 == t ? "One" : "Both" ) +
                                         "\n{\n technique\n {\n  pass\n  {\n   ambient 0 0 0 1\n   diffuse 0.9 0.8 0.7 1\n   specular 1 0 0 1 0\n   cull_hardware none\n" + ( 0 == m ? Ogre::String() : normalMap ) +
                                         "   rtshader_system\n   {\n    lighting_stage metal_roughness\n" + ( 0 == t ? "" : "    gucef_two_sided on\n" ) + "   }\n  }\n }\n}\n" );
            ParseMaterialScript( "material PS/SidesRefused\n{\n technique\n {\n  pass\n  {\n   rtshader_system\n   {\n    lighting_stage metal_roughness\n    gucef_two_sided off\n   }\n  }\n }\n}\n" );
            ParseMaterialScript( "material PS/SidesUnlit\n{\n technique\n {\n  pass\n  {\n   lighting off\n   rtshader_system\n   {\n    lighting_stage metal_roughness\n    gucef_two_sided on\n   }\n  }\n }\n}\n" );

            Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            // the generator makes passes for a scene that was drawn
            CPixelScene drawn( "pluginglueOGRE_TestApp/SidesWritten" );
            drawn.Draw();
            const char* const names[ 4 ] = { "PS/SidesPlainOne", "PS/SidesPlainBoth", "PS/SidesRefused", "PS/SidesUnlit" };
            for ( UInt32 n=0; n<4; ++n )
            {
                const Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( names[ n ], TestGroup );
                ASSERT_TRUE( (bool) material );
                const Ogre::RTShader::RenderState* state = generator.getRenderState( Ogre::MSN_SHADERGEN, *material, 0 );
                ASSERT_TRUE( GUCEF_NULL != state && ( 1 == n || 3 == n ) == ( GUCEF_NULL != state->getSubRenderState( TTwoSided::GetTypeName() ) ) );
                // the serializer writes the passes the generator made, which validation makes
                generator.validateMaterial( Ogre::MSN_SHADERGEN, *material );
                ASSERT_TRUE( ( 1 == n ) == ( GUCEF_NULL != FindState( names[ n ], TTwoSided::GetTypeName() ) ) );
                if ( n < 2 )
                {
                    Ogre::MaterialSerializer serializer;
                    serializer.addListener( generator.getMaterialSerializerListener() );
                    serializer.queueForExport( material );
                    const Ogre::String written = serializer.getQueuedAsString();
                    ASSERT_TRUE( Ogre::String::npos != written.find( "lighting_stage metal_roughness" ) );
                    ASSERT_TRUE( ( 1 == n ) == ( Ogre::String::npos != written.find( "gucef_two_sided on" ) ) );
                }
            }

            const Ogre::Quaternion turned( Ogre::Radian( Ogre::Math::PI ), Ogre::Vector3::UNIT_Y );
            for ( UInt32 l=0; l<2; ++l )
            {
                // the light comes from the side of the camera, then from behind the quads
                const bool isFromCamera = 0 == l;
                CPixelScene scene( isFromCamera ? "pluginglueOGRE_TestApp/SidesFront" : "pluginglueOGRE_TestApp/SidesBehind" );
                scene.AddLight( Ogre::Vector3( 0.0f, 0.0f, isFromCamera ? -1.0f : 1.0f ) );
                Ogre::Vector3 places[ 2 ][ 2 ][ 2 ];
                for ( UInt32 m=0; m<2; ++m )
                    for ( UInt32 t=0; t<2; ++t )
                        for ( UInt32 side=0; side<2; ++side )
                        {
                            places[ m ][ t ][ side ] = Ogre::Vector3( ( 0 == t ? -1.5f : 1.5f ) + ( 0 == m ? -3.5f : 3.5f ), 0 == side ? 1.5f : -1.5f, 0.0f );
                            scene.AddEntity( Ogre::String( "PS/Sides" ) + ( 0 == m ? "Plain" : "Bumpy" ) + ( 0 == t ? "One" : "Both" ), places[ m ][ t ][ side ],
                                             0 == side ? Ogre::Quaternion::IDENTITY : turned );
                        }
                scene.Draw();
                for ( UInt32 m=0; m<2; ++m )
                {
                    Int32 red[ 2 ][ 2 ];
                    for ( UInt32 t=0; t<2; ++t )
                        for ( UInt32 side=0; side<2; ++side )
                        {
                            Int32 x = 0, y = 0;
                            scene.Project( places[ m ][ t ][ side ], x, y );
                            red[ t ][ side ] = scene.GetPixel( x, y )[ 0 ];
                        }
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: " << ( 0 == m ? "plain" : "normal mapped" ) << ( isFromCamera ? ", lit from the camera" : ", lit from behind" )
                        << ": without gucef_two_sided front " << red[ 0 ][ 0 ] << " back " << red[ 0 ][ 1 ] << ", with it front " << red[ 1 ][ 0 ] << " back " << red[ 1 ][ 1 ] );
                    // the front does not change, the back has the light of the front, which it lacks without the state
                    ASSERT_TRUE( abs( red[ 0 ][ 0 ] - red[ 1 ][ 0 ] ) <= 2 && abs( red[ 1 ][ 1 ] - red[ 1 ][ 0 ] ) <= 4 );
                    if ( isFromCamera )
                    {
                        ASSERT_TRUE( red[ 1 ][ 1 ] > 80 && red[ 0 ][ 1 ] < 10 );
                    }
                    else
                    {
                        ASSERT_TRUE( red[ 1 ][ 1 ] < 10 && red[ 0 ][ 1 ] > 80 );
                    }
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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
TestPlainValueTracks( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material tracks: a sequence moves the factors of materials without a graph to the picture of materials that have them, and puts them back" )
        try
        {
            // halfway the tracks: base colour 0.6 0.3 0.1, emission 0 0.1 0.2, metallic 0.5, roughness 0.4
            const char* const heads[ 3 ] = { "Lit", "Vertex", "Unlit" };
            const char* const states[ 3 ] = { "lighting_stage metal_roughness", "lighting_stage ffp\n    colour_stage ffp linear", "colour_stage ffp linear\n    gucef_surface_factor on" };
            const char* const before[ 3 ] = { "diffuse 1 1 1 1\n   specular 1 0 0 1 0", "ambient 1 1 1\n   diffuse 0.318309886 0.318309886 0.318309886 1\n   specular 0 0 0 0 0", "lighting off\n   diffuse 1 1 1 1" };
            const char* const after[ 3 ] = { "diffuse 0.79279 0.57855 0.35112 1\n   emissive 0 0.35112 0.48117\n   specular 0.65936 0.72974 0 1 0",
                                             "ambient 0.6 0.3 0.1\n   diffuse 0.190985932 0.0954929659 0.0318309886 1\n   emissive 0 0.1 0.2\n   specular 0 0 0 0 0", "lighting off\n   diffuse 0.79279 0.57855 0.35112 1" };
            CPixelScene scene( "pluginglueOGRE_TestApp/PlainValueTracks" );
            scene.AddLight( Ogre::Vector3( 0.3f, -0.4f, -1.0f ) );
            SFX::CLevelSequenceDefinition sequence;
            sequence.m_end = 2.0f;
            sequence.m_restoreState = true;
            Ogre::Vector3 places[ 3 ][ 3 ];
            for ( UInt32 m=0; m<3; ++m )
            {
                const Ogre::String name = Ogre::String( "PS/Track" ) + heads[ m ];
                const char* const suffixes[ 3 ] = { "", "Before", "After" };
                for ( UInt32 k=0; k<3; ++k )
                {
                    ParseMaterialScript( "material " + name + suffixes[ k ] + "\n{\n technique\n {\n  pass\n  {\n   " + ( 2 == k ? after[ m ] : before[ m ] ) +
                                         "\n   cull_hardware none\n   rtshader_system\n   {\n    " + states[ m ] + "\n   }\n  }\n }\n}\n" );
                    // the light and the eye reach the quads of a row from nearly the same side
                    places[ m ][ k ] = Ogre::Vector3( -2.5f + 2.5f * (Float32) k, 5.0f - 5.0f * (Float32) m, 0.0f );
                    scene.AddEntity( name + suffixes[ k ], places[ m ][ k ] );
                }
                AddFactorTrack( sequence, name.c_str(), "baseColorFactor", 0, 1.0f, 0.2f );
                AddFactorTrack( sequence, name.c_str(), "baseColorFactor", 1, 0.6f, 0.0f );
                AddFactorTrack( sequence, name.c_str(), "baseColorFactor", 2, 0.2f, 0.0f );
                AddFactorTrack( sequence, name.c_str(), "emissiveFactor", 1, 0.0f, 0.2f );
                AddFactorTrack( sequence, name.c_str(), "emissiveFactor", 2, 0.0f, 0.4f );
                AddFactorTrack( sequence, name.c_str(), "metallicFactor", 0, 0.0f, 1.0f );
                AddFactorTrack( sequence, name.c_str(), "roughnessFactor", 0, 0.0f, 0.8f );
            }
            scene.Draw();
            for ( UInt32 m=0; m<3; ++m )
                ASSERT_FALSE( IsSameColour( scene, places[ m ][ 0 ], places[ m ][ 2 ], 10 ) );
            PLUGINGLUE::OGRE::CLevelSequencePlayer player;
            // the vertex lit one has no metallic and roughness, the unlit one no emission either
            ASSERT_TRUE( player.Bind( scene.GetSceneManager(), sequence, "" ) && 7 + 5 + 3 == player.GetResolvedCount() && 2 + 4 == player.GetUnresolvedNames().size() );
            ASSERT_TRUE( player.Play() && player.Update( 1.0f ) );
            scene.Draw();
            // the row of the metal has highlights that change over the picture
            ASSERT_TRUE( IsSameColour( scene, places[ 1 ][ 0 ], places[ 1 ][ 2 ], 1 ) );
            ASSERT_TRUE( IsSameColour( scene, places[ 2 ][ 0 ], places[ 2 ][ 2 ], 1 ) );
            // an unlit surface shows its factor, encoded for the display
            Int32 unlitX = 0, unlitY = 0;
            scene.Project( places[ 2 ][ 0 ], unlitX, unlitY );
            const UInt8* unlitPixel = scene.GetPixel( unlitX, unlitY );
            ASSERT_TRUE( abs( (Int32) unlitPixel[ 0 ] - 202 ) <= 2 && abs( (Int32) unlitPixel[ 1 ] - 148 ) <= 2 && abs( (Int32) unlitPixel[ 2 ] - 90 ) <= 2 );
            const Ogre::MaterialPtr moved = Ogre::MaterialManager::getSingleton().getByName( "PS/TrackLit", TestGroup );
            const Ogre::MaterialPtr wanted = Ogre::MaterialManager::getSingleton().getByName( "PS/TrackLitAfter", TestGroup );
            ASSERT_TRUE( moved->getNumTechniques() == wanted->getNumTechniques() && moved->getNumTechniques() > 1 );
            for ( unsigned short t=0; t<moved->getNumTechniques(); ++t )
            {
                const Ogre::Pass* a = moved->getTechnique( t )->getPass( 0 );
                const Ogre::Pass* b = wanted->getTechnique( t )->getPass( 0 );
                for ( UInt32 c=0; c<3; ++c )
                {
                    ASSERT_TRUE( fabsf( a->getDiffuse()[ c ] - b->getDiffuse()[ c ] ) < 0.0005f && fabsf( a->getSelfIllumination()[ c ] - b->getSelfIllumination()[ c ] ) < 0.0005f );
                    ASSERT_TRUE( fabsf( a->getSpecular()[ c ] - b->getSpecular()[ c ] ) < 0.0005f );
                }
            }
            // on the same place the two have the same picture
            Int32 x = 0, y = 0;
            scene.Project( places[ 0 ][ 0 ], x, y );
            UInt8 seen[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
                seen[ c ] = scene.GetPixel( x, y )[ c ];
            Ogre::Entity* swapped = scene.AddEntity( "PS/TrackLitAfter", places[ 0 ][ 0 ] + Ogre::Vector3( 0.0f, 0.0f, 0.001f ) );
            scene.Draw();
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( abs( (Int32) seen[ c ] - (Int32) scene.GetPixel( x, y )[ c ] ) <= 1 );
            swapped->setVisible( false );
            player.Stop();
            scene.Draw();
            for ( UInt32 m=1; m<3; ++m )
                ASSERT_TRUE( IsSameColour( scene, places[ m ][ 0 ], places[ m ][ 1 ], 1 ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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
TestPixelInputsAndNoise( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefMaterialGraph pixel inputs: the screen position (fraction and pixel), the view size, the Dither thresholds, the frame delta of the registry clock and the deterministic hash Gradient and Simple Noise draw the colours of the CPU evaluator" )
        try
        {
            TRegistry& registry = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry();
            registry.SetIsAdvancingWithFrames( false );
            registry.SetGameDelta( 0.125 );

            // ( x / width, y / height, 0 ) of the pixel centre, y up
            TGraph fraction;
            fraction.outputs[ "emissive" ] = OpWith( fraction, "swizzle", Ids( Op( fraction, "screenPosition", Ids() ) ), "mask", "xy0" );
            ASSERT_TRUE( AddGraphMaterial( "PS/ScreenFraction", fraction, "    gucef_material_view emissive", false ) );

            // the pixel position / 400: a pixel number of the pixel centre
            TGraph pixel;
            pixel.outputs[ "emissive" ] = Op( pixel, "div", Ids( OpWith( pixel, "swizzle", Ids( OpWith( pixel, "screenPosition", Ids(), "kind", "pixel" ) ), "mask", "xy0" ), K1( pixel, 400.0f ) ) );
            ASSERT_TRUE( AddGraphMaterial( "PS/ScreenPixel", pixel, "    gucef_material_view emissive", false ) );

            // the size of the viewport / 1000
            TGraph size;
            size.outputs[ "emissive" ] = Op( size, "div", Ids( OpWith( size, "swizzle", Ids( Op( size, "viewSize", Ids() ) ), "mask", "xy0" ), K1( size, 1000.0f ) ) );
            ASSERT_TRUE( AddGraphMaterial( "PS/ViewSize", size, "    gucef_material_view emissive", false ) );

            // 1 - threshold of the 4 x 4 table at the pixel
            TGraph dither;
            dither.outputs[ "metallic" ] = Op( dither, "dither", Ids( K1( dither, 1.0f ), OpWith( dither, "screenPosition", Ids(), "kind", "pixel" ) ) );
            ASSERT_TRUE( AddGraphMaterial( "PS/Dither", dither, "    gucef_material_view metallic", false ) );

            // the frame delta of the registry: 0.125 * 4
            TGraph delta;
            delta.outputs[ "metallic" ] = Op( delta, "mul", Ids( OpWith( delta, "time", Ids(), "kind", "delta" ), K1( delta, 4.0f ) ) );
            ASSERT_TRUE( AddGraphMaterial( "PS/DeltaTime", delta, "    gucef_material_view metallic", false ) );

            // the Unity noise nodes with the integer hash of the nodes, on the texture coordinates times the scale
            TGraph gradient;
            gradient.outputs[ "metallic" ] = OpWith( gradient, "unityGradientNoise", Ids( OpWith( gradient, "swizzle", Ids( OpWith( gradient, "texCoord", Ids(), "set", 0 ) ), "mask", "xy" ), K1( gradient, 24.0f ) ), "hash", "deterministic" );
            ASSERT_TRUE( AddGraphMaterial( "PS/GradientNoise", gradient, "    gucef_material_view metallic", false ) );
            TGraph simple;
            simple.outputs[ "metallic" ] = OpWith( simple, "unitySimpleNoise", Ids( OpWith( simple, "swizzle", Ids( OpWith( simple, "texCoord", Ids(), "set", 0 ) ), "mask", "xy" ), K1( simple, 40.0f ) ), "hash", "deterministic" );
            ASSERT_TRUE( AddGraphMaterial( "PS/SimpleNoise", simple, "    gucef_material_view metallic", false ) );

            CPixelScene scene( "pluginglueOGRE_TestApp/PixelStageInputs" );
            Ogre::Entity* fractionQuad = scene.AddEntity( "PS/ScreenFraction", Ogre::Vector3( -6.0f, 5.0f, 0.0f ) );
            Ogre::Entity* pixelQuad = scene.AddEntity( "PS/ScreenPixel", Ogre::Vector3( 0.0f, 5.0f, 0.0f ) );
            Ogre::Entity* sizeQuad = scene.AddEntity( "PS/ViewSize", Ogre::Vector3( 6.0f, 5.0f, 0.0f ) );
            Ogre::Entity* ditherQuad = scene.AddEntity( "PS/Dither", Ogre::Vector3( -6.0f, 0.0f, 0.0f ) );
            Ogre::Entity* deltaQuad = scene.AddEntity( "PS/DeltaTime", Ogre::Vector3( 0.0f, 0.0f, 0.0f ) );
            Ogre::Entity* gradientQuad = scene.AddEntity( "PS/GradientNoise", Ogre::Vector3( 6.0f, 0.0f, 0.0f ) );
            Ogre::Entity* simpleQuad = scene.AddEntity( "PS/SimpleNoise", Ogre::Vector3( -6.0f, -5.0f, 0.0f ) );
            scene.Draw();

            ASSERT_TRUE( IsViewRight( scene, *fractionQuad, fraction, "emissive", false ) );
            ASSERT_TRUE( IsViewRight( scene, *pixelQuad, pixel, "emissive", false ) );
            ASSERT_TRUE( IsViewRight( scene, *sizeQuad, size, "emissive", false ) );
            ASSERT_TRUE( IsViewRight( scene, *ditherQuad, dither, "metallic", false ) );
            ASSERT_TRUE( IsViewRight( scene, *deltaQuad, delta, "metallic", false ) );
            ASSERT_TRUE( IsViewRight( scene, *gradientQuad, gradient, "metallic", false ) );
            ASSERT_TRUE( IsViewRight( scene, *simpleQuad, simple, "metallic", false ) );

            // the values are not flat: the dither takes more than the thresholds of one row of the table and the noises more than one level
            Float32 lowest[ 3 ] = { 1.0f, 1.0f, 1.0f }, highest[ 3 ] = { 0.0f, 0.0f, 0.0f };
            Ogre::Entity* varied[ 3 ] = { ditherQuad, gradientQuad, simpleQuad };
            const TGraph* graphs[ 3 ] = { &dither, &gradient, &simple };
            for ( UInt32 q=0; q<3; ++q )
            {
                Int32 cx = 0, cy = 0;
                scene.Project( varied[ q ]->getParentSceneNode()->_getDerivedPosition(), cx, cy );
                for ( Int32 dy=-12; dy<=12; dy+=3 )
                    for ( Int32 dx=-12; dx<=12; dx+=3 )
                    {
                        TEvaluator::SContext context;
                        Ogre::Vector2 local;
                        Float32 rgb[ 3 ];
                        if ( scene.GetPixelContext( *varied[ q ], cx + dx, cy + dy, context, local ) && EvaluateView( *graphs[ q ], "metallic", context, GUCEF_NULL, GUCEF_NULL, 0, rgb ) )
                        {
                            lowest[ q ] = rgb[ 0 ] < lowest[ q ] ? rgb[ 0 ] : lowest[ q ];
                            highest[ q ] = rgb[ 0 ] > highest[ q ] ? rgb[ 0 ] : highest[ q ];
                        }
                    }
                ASSERT_TRUE( highest[ q ] - lowest[ q ] > 0.2f );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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
 *  The inputs of the scene, of the object and of the pixel, array textures, the size of a texture and parallax occlusion mapping, on quads that
 *  are turned so that the view and the sun come at an angle, against the evaluator
 */
void
TestSceneInputs( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefMaterialGraph scene inputs: the sun, the exposure, the values of an object, the pixel normal with its reflection and fresnel, array textures, textureSize and pom draw the colours of the CPU evaluator" )
        try
        {
            ASSERT_TRUE( PLUGINGLUE::OGRE::CHeightFogSubRenderState::SetSharedSun( SunDirection, SunIlluminance, 1.0f ) );
            enum { GRAPH_COUNT = 16 };
            TGraph graphs[ GRAPH_COUNT ];
            const char* const names[ GRAPH_COUNT ] = { "sunDirection", "sunIlluminance", "lightVector", "dynamicParameter", "dynamicParameter3", "particleColor", "pixelNormalWS", "reflectionVectorWS",
                                                       "fresnel", "array", "arrayLevel", "textureSize", "pom", "pomDepth", "pomShadow", "arrayGrad" };
            for ( UInt32 g=0; g<GRAPH_COUNT; ++g )
            {
                TGraph& graph = graphs[ g ];
                Int32 value = -1;
                if ( g < 3 || ( g > 5 && g < 8 ) )
                {
                    if ( g > 5 )
                        graph.outputs[ "normal" ] = K3( graph, 0.36f, 0.48f, 0.8f );
                    value = Op( graph, names[ g ], Ids() );
                    if ( 1 != g )
                        value = Op( graph, "add", Ids( Op( graph, "mul", Ids( value, K1( graph, 0.5f ) ) ), K1( graph, 0.5f ) ) );
                }
                else
                if ( g < 5 )
                    value = OpWith( graph, "swizzle", Ids( OpWith( graph, "dynamicParameter", Ids(), "group", 3 == g ? 0 : 3 ) ), "mask", "wyx" );
                else
                if ( 5 == g )
                    value = OpWith( graph, "swizzle", Ids( Op( graph, names[ g ], Ids() ) ), "mask", "xyz" );
                else
                if ( 8 == g )
                {
                    graph.outputs[ "normal" ] = K3( graph, 0.0f, 0.6f, 0.8f );
                    value = Op( graph, "mul", Ids( K3( graph, 1.0f, 0.5f, 0.25f ), Op( graph, "fresnel", Ids( K1( graph, 2.0f ), K1( graph, 0.1f ) ) ) ) );
                }
                else
                if ( 9 == g || 10 == g || 15 == g )
                {
                    ASSERT_TRUE( graph.AddTexture( "layers", "2dArray", false ) );
                    const Int32 uv = OpWith( graph, "texCoord", Ids(), "set", 0 );
                    // the slices 0 to 2 from the left to the right, or the slice 1.4, which is 1
                    TIds place = Ids( uv, 9 == g ? Op( graph, "mul", Ids( OpWith( graph, "swizzle", Ids( uv ), "mask", "x" ), K1( graph, 2.0f ) ) ) : K1( graph, 1.4f ) );
                    TIds in = Ids( graph.AddTextureNode( "layers" ), Op( graph, "append", place ) );
                    CORE::CDataNode attributes;
                    attributes.SetAttribute( "mip", 9 == g ? "default" : ( 10 == g ? "level" : "grad" ) );
                    if ( 9 != g )
                        in.push_back( 10 == g ? K1( graph, 0.0f ) : uv );
                    if ( 15 == g )
                        in.push_back( uv );
                    value = OpWith( graph, "swizzle", Ids( Op( graph, "sample2d", in, &attributes ) ), "mask", "xyz" );
                }
                else
                if ( 11 == g )
                {
                    ASSERT_TRUE( graph.AddTexture( "height", "2d", false ) && graph.AddTexture( "albedo", "2d", false ) );
                    value = Op( graph, "div", Ids( Op( graph, "append", Ids( Op( graph, "textureSize", Ids( graph.AddTextureNode( "height" ) ) ),
                                                                             OpWith( graph, "swizzle", Ids( Op( graph, "textureSize", Ids( graph.AddTextureNode( "albedo" ) ) ) ), "mask", "y" ) ) ), K1( graph, 80.0f ) ) );
                }
                else
                {
                    ASSERT_TRUE( graph.AddTexture( "height", "2d", false ) );
                    TIds in = Ids( graph.AddTextureNode( "height" ), OpWith( graph, "texCoord", Ids(), "set", 0 ), K1( graph, 0.2f ) );
                    in.push_back( K1( graph, 24.0f ) );
                    in.push_back( K1( graph, 48.0f ) );
                    in.push_back( K1( graph, 1.0f ) );
                    CORE::CDataNode attributes;
                    attributes.SetAttribute( "channel", 1 );
                    if ( g > 12 )
                        attributes.SetAttribute( "outputs", 13 == g ? "pixelDepthOffset" : "shadow" );
                    value = Op( graph, "pom", in, &attributes );
                    if ( 12 == g )
                        value = OpWith( graph, "swizzle", Ids( value ), "mask", "xy0" );
                    else
                        value = Op( graph, "mul", Ids( K3( graph, 1.0f, 0.5f, 0.25f ), 13 == g ? Op( graph, "mul", Ids( value, K1( graph, 3.0f ) ) ) : value ) );
                }
                graph.outputs[ "emissive" ] = value;
                CORE::CString problem;
                if ( !graph.Validate( problem ) )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the graph " << names[ g ] << ": " << problem );
                ASSERT_TRUE( AddGraphMaterial( Ogre::String( "PS/In/" ) + names[ g ], graph, "    gucef_material_view emissive", false ) );
            }

            CPixelScene scene( "pluginglueOGRE_TestApp/PixelStageSceneInputs" );
            Ogre::Entity* quads[ GRAPH_COUNT ];
            const Ogre::Quaternion turned = Ogre::Quaternion( Ogre::Radian( 0.5f ), Ogre::Vector3( 0.6f, 0.8f, 0.0f ) ) * Ogre::Quaternion( Ogre::Radian( 0.4f ), Ogre::Vector3::UNIT_Z );
            for ( UInt32 g=0; g<GRAPH_COUNT; ++g )
            {
                quads[ g ] = scene.AddEntity( Ogre::String( "PS/In/" ) + names[ g ], Ogre::Vector3( -7.5f + 5.0f * ( g % 4 ), 6.0f - 4.0f * ( g / 4 ), 0.0f ), turned );
                quads[ g ]->getSubEntity( 0 )->setCustomParameter( PLUGINGLUE::OGRE::CTransformSubRenderState::DynamicParameterIndex, Ogre::Vector4( 0.1f, 0.3f, 0.5f, 0.7f ) );
                quads[ g ]->getSubEntity( 0 )->setCustomParameter( PLUGINGLUE::OGRE::CTransformSubRenderState::DynamicParameterIndex + 3, Ogre::Vector4( 0.8f, 0.6f, 0.4f, 0.2f ) );
            }
            scene.Draw();
            for ( UInt32 g=0; g<GRAPH_COUNT; ++g )
            {
                // the slices change in the middle of a texel of the texture, where the test does not look
                const bool isRight = IsViewRight( scene, *quads[ g ], graphs[ g ], "emissive", false );
                if ( !isRight )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the input " << names[ g ] << " is not drawn as the evaluator has it" );
                ASSERT_TRUE( isRight );
            }

            // the exposure of the scene: the program multiplies its colour by it, a program without the exposure state has 1
            const Float32 before = (Float32) PLUGINGLUE::OGRE::CExposureSubRenderState::GetSharedExposure();
            ASSERT_TRUE( PLUGINGLUE::OGRE::CExposureSubRenderState::SetSharedExposure( 0.5f ) );
            TGraph exposure;
            exposure.shadingModel = "unlit";
            exposure.outputs[ "emissive" ] = Op( exposure, "div", Ids( K3( exposure, 0.8f, 0.4f, 0.2f ), Op( exposure, "exposure", Ids() ) ) );
            ASSERT_TRUE( AddGraphMaterial( "PS/In/Exposed", exposure, "    gucef_lighting unlit\n    gucef_exposure on", false ) );
            ASSERT_TRUE( AddGraphMaterial( "PS/In/NotExposed", exposure, "    gucef_material_view emissive", false ) );
            CPixelScene exposed( "pluginglueOGRE_TestApp/PixelStageExposure" );
            exposed.AddEntity( "PS/In/Exposed", Ogre::Vector3( -3.0f, 0.0f, 0.0f ) );
            exposed.AddEntity( "PS/In/NotExposed", Ogre::Vector3( 3.0f, 0.0f, 0.0f ) );
            exposed.Draw();
            PLUGINGLUE::OGRE::CExposureSubRenderState::SetSharedExposure( before );
            for ( UInt32 side=0; side<2; ++side )
            {
                Int32 x = 0, y = 0;
                exposed.Project( Ogre::Vector3( 0 == side ? -3.0f : 3.0f, 0.0f, 0.0f ), x, y );
                const UInt8* pixel = exposed.GetPixel( x, y );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: a colour divided by the exposure, " << ( 0 == side ? "with" : "without" ) << " the exposure state: " << (UInt32) pixel[ 0 ] << " " << (UInt32) pixel[ 1 ] << " " << (UInt32) pixel[ 2 ] );
                // the lit picture is encoded for the display, a view is not
                const Int32 expected[ 2 ][ 3 ] = { { 230, 168, 123 }, { 204, 102, 51 } };
                for ( UInt32 c=0; c<3; ++c )
                    ASSERT_TRUE( abs( (Int32) pixel[ c ] - expected[ side ][ c ] ) <= 2 );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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
TestMaskedDiscard( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefMaterialGraph masked: the pixels whose opacityMask (u) is below the clip value 0.5 are not drawn" )
        try
        {
            TGraph masked;
            masked.blend = "masked";
            masked.opacityMaskClip = 0.5f;
            masked.outputs[ "baseColor" ] = K3( masked, 1.0f, 1.0f, 1.0f );
            masked.outputs[ "opacityMask" ] = OpWith( masked, "swizzle", Ids( OpWith( masked, "texCoord", Ids(), "set", 0 ) ), "mask", "x" );
            ASSERT_TRUE( AddGraphMaterial( "PS/Masked", masked, "    gucef_material_view baseColor", false ) );
            CPixelScene scene( "pluginglueOGRE_TestApp/PixelStageMasked" );
            Ogre::Entity* quad = scene.AddEntity( "PS/Masked", Ogre::Vector3::ZERO );
            scene.Draw();
            UInt32 drawn = 0, discarded = 0, wrong = 0;
            for ( Int32 y=100; y<140; ++y )
            {
                for ( Int32 x=140; x<180; ++x )
                {
                    TEvaluator::SContext context;
                    Ogre::Vector2 local;
                    if ( !scene.GetPixelContext( *quad, x, y, context, local ) || fabsf( local.x ) > 0.9f || fabsf( local.y ) > 0.9f || fabsf( local.x ) < 0.1f )
                        continue;
                    const bool isDrawn = scene.GetPixel( x, y )[ 0 ] > 128;
                    if ( isDrawn != ( context.uv[ 0 ][ 0 ] >= 0.5f ) )
                        ++wrong;
                    else
                        ++( isDrawn ? drawn : discarded );
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: masked: " << drawn << " drawn, " << discarded << " discarded, " << wrong << " wrong" );
            ASSERT_TRUE( 0 == wrong && drawn > 50 && discarded > 50 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The largest difference, in 1/255, between two drawings in a window around a pixel, and how many pixels in it are not black */
Float32
CompareWindow( const GUCEF::vector< UInt8 >& a, const GUCEF::vector< UInt8 >& b, Int32 cx, Int32 cy, Int32 radius, UInt32& lit )
{GUCEF_TRACE;

    Float32 largest = 0.0f;
    lit = 0;
    for ( Int32 y=cy-radius; y<=cy+radius; ++y )
    {
        for ( Int32 x=cx-radius; x<=cx+radius; ++x )
        {
            const size_t at = ( (size_t) y * ViewWidth + x ) * 4;
            if ( a[ at ] + a[ at + 1 ] + a[ at + 2 ] > 0 )
                ++lit;
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 error = fabsf( (Float32) a[ at + c ] - (Float32) b[ at + c ] );
                largest = error > largest ? error : largest;
            }
        }
    }
    return largest;
}

/** The colour of the pixels around a point: the largest difference, in 1/255, from 'rgb' */
Float32
DifferenceFrom( const CPixelScene& scene, Int32 cx, Int32 cy, const Float32 rgb[ 3 ] )
{GUCEF_TRACE;

    Float32 largest = 0.0f;
    for ( Int32 y=cy-5; y<=cy+5; ++y )
        for ( Int32 x=cx-5; x<=cx+5; ++x )
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 error = fabsf( (Float32) scene.GetPixel( x, y )[ c ] - 255.0f * rgb[ c ] );
                largest = error > largest ? error : largest;
            }
    return largest;
}

void
TestLighting( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefPbrLighting: defaultLit of a graph (base colour texture, metallic, roughness) draws the pixels of Ogre's CookTorrance lighting of the same material within 2/255; the emissive of defaultLit and of unlit is the colour" )
        try
        {
            const Float32 metallic = 0.3f, roughness = 0.4f;
            ParseMaterialScript( Ogre::String( "material PS/CookTorrance\n{\n technique\n {\n  pass\n  {\n   lighting on\n   ambient 0 0 0 1\n   diffuse 1 1 1 1\n" )
                                 + "   specular " + Ogre::StringConverter::toString( roughness ) + " " + Ogre::StringConverter::toString( metallic ) + " 0 0\n"
                                 + "   cull_hardware none\n   texture_unit albedo\n   {\n    texture " + AlbedoTexture + "\n    filtering none\n    tex_address_mode clamp\n   }\n"
                                 + "   rtshader_system\n   {\n    lighting_stage metal_roughness\n   }\n  }\n }\n}\n" );
            // the texture holds sRGB colours: CookTorrance takes its texels to linear colour as the graph does
            TGraph lit;
            ASSERT_TRUE( lit.AddTexture( "albedo", "2d", true ) );
            lit.outputs[ "baseColor" ] = SampleRgb( lit, "albedo" );
            lit.outputs[ "metallic" ] = K1( lit, metallic );
            lit.outputs[ "roughness" ] = K1( lit, roughness );
            ASSERT_TRUE( AddGraphMaterial( "PS/DefaultLit", lit, "    gucef_lighting defaultLit", true ) );

            // specular 0: no reflectance, a black base colour: the colour is the emissive
            const Float32 emissive[ 3 ] = { 0.2f, 0.4f, 0.8f };
            TGraph glowing;
            glowing.outputs[ "baseColor" ] = K3( glowing, 0.0f, 0.0f, 0.0f );
            glowing.outputs[ "specular" ] = K1( glowing, 0.0f );
            glowing.outputs[ "emissive" ] = K3( glowing, emissive[ 0 ], emissive[ 1 ], emissive[ 2 ] );
            ASSERT_TRUE( AddGraphMaterial( "PS/Emissive", glowing, "    gucef_lighting defaultLit", true ) );
            const Float32 unlitColour[ 3 ] = { 0.3f, 0.6f, 0.1f };
            TGraph unlit;
            unlit.shadingModel = "unlit";
            unlit.outputs[ "emissive" ] = K3( unlit, unlitColour[ 0 ], unlitColour[ 1 ], unlitColour[ 2 ] );
            ASSERT_TRUE( AddGraphMaterial( "PS/Unlit", unlit, "    gucef_lighting unlit", true ) );

            CPixelScene scene( "pluginglueOGRE_TestApp/PixelStageLighting" );
            scene.AddLight( Ogre::Vector3( -0.3f, -0.4f, -1.0f ) );
            Ogre::Entity* quad = scene.AddEntity( "PS/CookTorrance", Ogre::Vector3( -1.5f, 0.0f, 0.0f ) );
            Ogre::Entity* glowQuad = scene.AddEntity( "PS/Emissive", Ogre::Vector3( 5.0f, 3.0f, 0.0f ) );
            Ogre::Entity* unlitQuad = scene.AddEntity( "PS/Unlit", Ogre::Vector3( 5.0f, -3.0f, 0.0f ) );
            scene.Draw();
            Int32 cx = 0, cy = 0;
            scene.Project( Ogre::Vector3( -1.5f, 0.0f, 0.0f ), cx, cy );
            GUCEF::vector< UInt8 > reference( (size_t) ViewWidth * ViewHeight * 4 );
            for ( Int32 y=cy-12; y<=cy+12; ++y )
                for ( Int32 x=cx-12; x<=cx+12; ++x )
                    for ( UInt32 c=0; c<4; ++c )
                        reference[ ( (size_t) y * ViewWidth + x ) * 4 + c ] = scene.GetPixel( x, y )[ c ];
            quad->setMaterialName( "PS/DefaultLit", TestGroup );
            scene.Draw();
            GUCEF::vector< UInt8 > graphed( reference.size() );
            for ( Int32 y=cy-12; y<=cy+12; ++y )
                for ( Int32 x=cx-12; x<=cx+12; ++x )
                    for ( UInt32 c=0; c<4; ++c )
                        graphed[ ( (size_t) y * ViewWidth + x ) * 4 + c ] = scene.GetPixel( x, y )[ c ];
            UInt32 litPixels = 0;
            const Float32 difference = CompareWindow( graphed, reference, cx, cy, 12, litPixels );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: defaultLit - CookTorrance: largest difference " << difference << " / 255 over "
                << litPixels << " lit pixels" );
            ASSERT_TRUE( difference <= ColourTolerance && litPixels > 400 );
            const TLighting* lighting = static_cast< const TLighting* >( FindState( "PS/DefaultLit", TLighting::GetTypeName() ) );
            ASSERT_TRUE( GUCEF_NULL != lighting && lighting->IsSurfaceFromGraph() && TLighting::SHADING_MODEL_DEFAULT_LIT == lighting->GetShadingModel() );
            if ( difference > ColourTolerance )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the pixel program of PS/DefaultLit:\n" << GeneratedPixelProgram( "PS/DefaultLit" ) );

            // the colours are linear: the target gets them with gamma 1 / 2.2, as the lit colour of the shader generator
            Float32 glowTarget[ 3 ], unlitTarget[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
            {
                glowTarget[ c ] = powf( emissive[ c ], 1.0f / 2.2f );
                unlitTarget[ c ] = powf( unlitColour[ c ], 1.0f / 2.2f );
            }
            scene.Project( Ogre::Vector3( 5.0f, 3.0f, 0.0f ), cx, cy );
            const Float32 glowDifference = DifferenceFrom( scene, cx, cy, glowTarget );
            scene.Project( Ogre::Vector3( 5.0f, -3.0f, 0.0f ), cx, cy );
            const Float32 unlitDifference = DifferenceFrom( scene, cx, cy, unlitTarget );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: emissive of defaultLit: difference " << glowDifference << " / 255, unlit: " << unlitDifference << " / 255" );
            ASSERT_TRUE( glowDifference <= ColourTolerance );
            ASSERT_TRUE( unlitDifference <= ColourTolerance );
            const TLighting* unlitState = static_cast< const TLighting* >( FindState( "PS/Unlit", TLighting::GetTypeName() ) );
            ASSERT_TRUE( GUCEF_NULL != unlitState && unlitState->IsSurfaceFromGraph() && TLighting::SHADING_MODEL_UNLIT == unlitState->GetShadingModel() );
            if ( glowDifference > ColourTolerance || unlitDifference > ColourTolerance )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the pixel program of PS/Emissive:\n" << GeneratedPixelProgram( "PS/Emissive" ) );
            (void) glowQuad;
            (void) unlitQuad;
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The surface of a shading model test: constant outputs of a graph */
class CModelSurface
{
    public:

    CModelSurface( const char* model, const Float32 base[ 3 ], Float32 metallic, Float32 roughness, const Float32 subsurface[ 3 ], Float32 opacity, Float32 cloth )
        : m_model( model ), m_metallic( metallic ), m_roughness( roughness ), m_opacity( opacity ), m_cloth( cloth ),
          m_hasAnisotropy( false ), m_anisotropy( 0.0f ), m_hasTangent( false ), m_hasNormal( false ), m_normalScale( 1.0f ),
          m_hasCoat( false ), m_coat( 1.0f ), m_coatRoughness( 0.0f ), m_hasProfile( false ), m_thickness( 1.0f ), m_hasThickness( false )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            m_base[ c ] = base[ c ];
            m_subsurface[ c ] = subsurface[ c ];
            m_tangent[ c ] = 0 == c ? 1.0f : 0.0f;
            m_normal[ c ] = 2 == c ? 1.0f : 0.0f;
        }
    }

    /** The output anisotropy and, when given, the output tangent (tangent space) */
    void SetAnisotropy( Float32 anisotropy, const Float32* tangent )
    {
        m_hasAnisotropy = true;
        m_anisotropy = anisotropy;
        m_hasTangent = GUCEF_NULL != tangent;
        for ( UInt32 c=0; GUCEF_NULL != tangent && c<3; ++c )
            m_tangent[ c ] = tangent[ c ];
    }

    /** The outputs clearCoat and clearCoatRoughness (perceptual) of the model clearCoat */
    void SetClearCoat( Float32 coat, Float32 coatRoughness )
    {
        m_hasCoat = true;
        m_coat = coat;
        m_coatRoughness = coatRoughness;
    }

    /** The subsurface profile (the resource name of the graph) of the model subsurfaceProfile and the output thickness (when 'hasThickness') */
    void SetProfile( const CORE::CString& resource, const MATERIAL::CSubsurfaceProfile& profile, bool hasThickness, Float32 thickness )
    {
        m_hasProfile = true;
        m_profileResource = resource;
        m_profile = profile;
        m_hasThickness = hasThickness;
        m_thickness = thickness;
    }

    /** The output normal (tangent space) and the normal_scale of the lighting state */
    void SetNormal( const Float32 normal[ 3 ], Float32 scale )
    {
        m_hasNormal = true;
        m_normalScale = scale;
        for ( UInt32 c=0; c<3; ++c )
            m_normal[ c ] = normal[ c ];
    }

    /** The same surface without the anisotropy */
    CModelSurface WithoutAnisotropy( void ) const
    {
        CModelSurface surface( *this );
        surface.m_hasAnisotropy = surface.m_hasTangent = false;
        return surface;
    }

    /** The script line of the lighting state */
    Ogre::String GetLightingScript( void ) const
    {
        Ogre::String line = "    gucef_lighting " + m_model;
        if ( 1.0f != m_normalScale )
            line += " normal_scale " + Ogre::StringConverter::toString( m_normalScale );
        return line;
    }

    /** The graph with the outputs as constants */
    TGraph MakeGraph( void ) const
    {
        TGraph graph;
        graph.shadingModel = m_model;
        graph.outputs[ "baseColor" ] = K3( graph, m_base[ 0 ], m_base[ 1 ], m_base[ 2 ] );
        graph.outputs[ "metallic" ] = K1( graph, m_metallic );
        graph.outputs[ "roughness" ] = K1( graph, m_roughness );
        graph.outputs[ "subsurfaceColor" ] = K3( graph, m_subsurface[ 0 ], m_subsurface[ 1 ], m_subsurface[ 2 ] );
        graph.outputs[ "opacity" ] = K1( graph, m_opacity );
        graph.outputs[ "customData0" ] = K1( graph, m_cloth );
        if ( m_hasAnisotropy )
            graph.outputs[ "anisotropy" ] = K1( graph, m_anisotropy );
        if ( m_hasTangent )
            graph.outputs[ "tangent" ] = K3( graph, m_tangent[ 0 ], m_tangent[ 1 ], m_tangent[ 2 ] );
        if ( m_hasNormal )
            graph.outputs[ "normal" ] = K3( graph, m_normal[ 0 ], m_normal[ 1 ], m_normal[ 2 ] );
        if ( m_hasCoat )
        {
            graph.outputs[ "clearCoat" ] = K1( graph, m_coat );
            graph.outputs[ "clearCoatRoughness" ] = K1( graph, m_coatRoughness );
        }
        if ( m_hasProfile )
        {
            graph.subsurfaceProfile = m_profileResource;
            if ( m_hasThickness )
                graph.outputs[ "thickness" ] = K1( graph, m_thickness );
        }
        return graph;
    }

    /**
     *  Shade() on a quad with the vertex normal 'geometric' and the vertex tangent 'tangent' (the bitangent is
     *  cross( geometric, tangent )): the normal output scaled as glTF's normalTexture.scale (normalize( n * ( s, s, 1 ) ))
     *  through that frame, and for the anisotropy Filament's frame: anisotropicT = the tangent output through the frame,
     *  anisotropicB = normalize( cross( geometric, anisotropicT ) )
     */
    void ShadeOnQuad( const Ogre::Vector3& geometric, const Ogre::Vector3& tangent, const Ogre::Vector3& v, const Ogre::Vector3& l, Float32 out[ 3 ] ) const
    {
        const Ogre::Vector3 bitangent = geometric.crossProduct( tangent );
        Ogre::Vector3 n = geometric;
        if ( m_hasNormal )
        {
            const Ogre::Vector3 scaled = Ogre::Vector3( m_normal[ 0 ] * m_normalScale, m_normal[ 1 ] * m_normalScale, m_normal[ 2 ] ).normalisedCopy();
            n = ( tangent * scaled.x + bitangent * scaled.y + geometric * scaled.z ).normalisedCopy();
        }
        const Ogre::Vector3 at = ( tangent * m_tangent[ 0 ] + bitangent * m_tangent[ 1 ] + geometric * m_tangent[ 2 ] ).normalisedCopy();
        const Ogre::Vector3 ab = geometric.crossProduct( at ).normalisedCopy();
        ShadeWithFrame( n, at, ab, v, l, out );
    }

    /**
     *  The linear colour of one directional light of colour 1 on the surface, on the CPU from the published formulas:
     *  n the surface normal, v towards the eye, l towards the light (unit vectors). The default lit part is Filament's
     *  standard model as Ogre's SGXLib_CookTorrance writes it (https://google.github.io/filament/Filament.md.html,
     *  "Standard model summary": D_GGX, V_SmithGGXCorrelated, F_Schlick with f90 = saturate(dot(f0, 50 x 0.33)), Lambert,
     *  energy compensation 1 + f0 (1 / dfg.y - 1) with dfg.y = 0.5). The model terms are those of Unreal Engine 4.26 / 5
     *  Engine/Shaders/Private/ShadingModels.ush: SubsurfaceBxDF (InScatter = pow(saturate(dot(L, -V)), 12) x
     *  lerp(3, 0.1, Opacity); NormalContribution = saturate(dot(N, H) x Opacity + 1 - Opacity); BackScatter = AO x
     *  NormalContribution / (2 pi); Transmission = lerp(BackScatter, 1, InScatter) x SubsurfaceColor), TwoSidedBxDF (Wrap
     *  0.5; WrapNoL = saturate((-dot(N, L) + Wrap) / (1 + Wrap)^2); Scatter = D_GGX(0.6^2, saturate(-dot(V, L)));
     *  Transmission = WrapNoL x Scatter x SubsurfaceColor) and ClothBxDF (Spec2 = D_InvGGX(a2, NoH) x Vis_Cloth(NoV, NoL) x
     *  F_Schlick(FuzzColor, VoH), specular = lerp(Spec1, Spec2, Cloth)) with D_GGX, D_InvGGX, Vis_Cloth and F_Schlick of
     *  Engine/Shaders/Private/BRDF.ush.
     */
    void Shade( const Ogre::Vector3& n, const Ogre::Vector3& v, const Ogre::Vector3& l, Float32 out[ 3 ] ) const
    {
        ShadeWithFrame( n, Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, v, l, out );
    }

    /**
     *  Shade() with the frame of the anisotropy 't', 'b'. With the anisotropy the specular lobe is Filament's anisotropicLobe
     *  (shading_model_standard.fs; Filament.md "Anisotropic model"): at = max( a ( 1 + anisotropy ), MIN_ROUGHNESS ), ab =
     *  max( a ( 1 - anisotropy ), MIN_ROUGHNESS ) with MIN_ROUGHNESS = 0.045^2, D = D_GGX_Anisotropic (Burley 2012: a2 = at ab,
     *  d = ( ab ToH, at BoH, a2 NoH ), D = a2 ( a2 / dot( d, d ) )^2 / pi), V = V_SmithGGXCorrelated_Anisotropic (Heitz 2014:
     *  0.5 / ( NoL | ( at ToV, ab BoV, NoV ) | + NoV | ( at ToL, ab BoL, NoL ) | ))
     */
    void ShadeWithFrame( const Ogre::Vector3& n, const Ogre::Vector3& t, const Ogre::Vector3& b, const Ogre::Vector3& v, const Ogre::Vector3& l, Float32 out[ 3 ] ) const
    {
        const Float32 pi = Ogre::Math::PI;
        Float32 perceptual = Ogre::Math::Clamp( m_roughness, 0.045f, 1.0f );
        Float32 f0[ 3 ], diffuse[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            f0[ c ] = m_base[ c ] * m_metallic + 0.04f * ( 1.0f - m_metallic );
            diffuse[ c ] = m_base[ c ] * ( 1.0f - m_metallic );
        }
        // Filament's clear coat: the base layer seen through the coat (f0 at the index of refraction 1.5, roughness at least that of the coat)
        const Float32 coat = m_hasCoat && m_model == "clearCoat" ? Ogre::Math::saturate( m_coat ) : 0.0f;
        const Float32 coatPerceptual = Ogre::Math::Clamp( m_coatRoughness, 0.045f, 1.0f );
        if ( coat > 0.0f )
        {
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 s = sqrtf( Ogre::Math::saturate( f0[ c ] ) );
                const Float32 r = ( 1.0f - 5.0f * s ) / ( 5.0f - s );
                f0[ c ] = f0[ c ] + ( Ogre::Math::saturate( r * r ) - f0[ c ] ) * coat;
            }
            perceptual = perceptual + ( std::max( perceptual, coatPerceptual ) - perceptual ) * coat;
        }
        // the subsurface profile: a dielectric of the reflectance of its index of refraction
        const bool isProfile = m_model == "subsurfaceProfile";
        if ( isProfile )
            f0[ 0 ] = f0[ 1 ] = f0[ 2 ] = m_profile.GetSpecularF0();
        const Float32 a = perceptual * perceptual;
        const Float32 f90 = Ogre::Math::saturate( ( f0[ 0 ] + f0[ 1 ] + f0[ 2 ] ) * 50.0f * 0.33f );
        const Ogre::Vector3 h = ( v + l ).normalisedCopy();
        const Float32 NoL = Ogre::Math::saturate( n.dotProduct( l ) );
        out[ 0 ] = out[ 1 ] = out[ 2 ] = 0.0f;
        if ( NoL > 0.0f )
        {
            const Float32 NoH = Ogre::Math::saturate( n.dotProduct( h ) );
            const Float32 NoV = std::max( fabsf( n.dotProduct( v ) ), 1e-4f );
            const Float32 LoH = Ogre::Math::saturate( l.dotProduct( h ) );
            const Float32 a2 = a * a;
            const Float32 lambdaV = NoL * sqrtf( ( NoV - a2 * NoV ) * NoV + a2 );
            const Float32 lambdaL = NoV * sqrtf( ( NoL - a2 * NoL ) * NoL + a2 );
            Float32 visibility = 0.5f / ( lambdaV + lambdaL );
            const Float32 k = a / ( 1.0f - NoH * NoH + NoH * a * NoH * a );
            Float32 distribution = k * k / pi;
            if ( m_hasAnisotropy )
            {
                const Float32 aniso = Ogre::Math::Clamp( m_anisotropy, -1.0f, 1.0f );
                const Float32 minRoughness = 0.045f * 0.045f;
                const Float32 at = std::max( a * ( 1.0f + aniso ), minRoughness );
                const Float32 ab = std::max( a * ( 1.0f - aniso ), minRoughness );
                const Float32 ah = at * ab;
                const Ogre::Vector3 d( ab * t.dotProduct( h ), at * b.dotProduct( h ), ah * NoH );
                const Float32 b2 = ah / d.dotProduct( d );
                distribution = ah * b2 * b2 / pi;
                const Float32 anisoV = NoL * Ogre::Vector3( at * t.dotProduct( v ), ab * b.dotProduct( v ), NoV ).length();
                const Float32 anisoL = NoV * Ogre::Vector3( at * t.dotProduct( l ), ab * b.dotProduct( l ), NoL ).length();
                visibility = 0.5f / ( anisoV + anisoL );
            }
            const Float32 fc = powf( 1.0f - LoH, 5.0f );
            if ( isProfile )
            {
                // the dual lobes: lerp( S( r factor0 ), S( r factor1 ), lobeMix ) of the perceptual roughness of the surface
                Float32 dv[ 2 ];
                const Float32 factors[ 2 ] = { m_profile.roughness0, m_profile.roughness1 };
                for ( UInt32 k=0; k<2; ++k )
                {
                    const Float32 pk = Ogre::Math::Clamp( perceptual * factors[ k ], 0.045f, 1.0f );
                    const Float32 ak = pk * pk;
                    const Float32 ak2 = ak * ak;
                    const Float32 lv = NoL * sqrtf( ( NoV - ak2 * NoV ) * NoV + ak2 );
                    const Float32 ll = NoV * sqrtf( ( NoL - ak2 * NoL ) * NoL + ak2 );
                    const Float32 kk = ak / ( 1.0f - NoH * NoH + NoH * ak * NoH * ak );
                    dv[ k ] = ( kk * kk / pi ) * ( 0.5f / ( lv + ll ) );
                }
                distribution = 1.0f;
                visibility = dv[ 0 ] + ( dv[ 1 ] - dv[ 0 ] ) * Ogre::Math::saturate( m_profile.lobeMix );
            }
            // ClothBxDF: a2 = Pow4(Roughness) with the perceptual roughness
            const Float32 d = ( NoH - a2 * NoH ) * NoH + a2;
            const Float32 invGgx = 1.0f / ( pi * ( 1.0f + 4.0f * a2 ) ) * ( 1.0f + 4.0f * a2 * a2 / ( d * d ) );
            const Float32 clothNoV = Ogre::Math::saturate( fabsf( n.dotProduct( v ) ) + 1e-5f );
            const Float32 visCloth = 1.0f / ( 4.0f * ( NoL + clothNoV - NoL * clothNoV ) );
            for ( UInt32 c=0; c<3; ++c )
            {
                Float32 specular = distribution * visibility * ( f0[ c ] + ( f90 - f0[ c ] ) * fc ) * ( 1.0f + f0[ c ] );
                if ( m_model == "cloth" )
                {
                    const Float32 fuzz = Ogre::Math::saturate( 50.0f * m_subsurface[ 1 ] ) * fc + ( 1.0f - fc ) * m_subsurface[ c ];
                    specular += ( invGgx * visCloth * fuzz - specular ) * m_cloth;
                }
                if ( coat > 0.0f )
                {
                    // clearCoatLobe: D_GGX of the coat, V_Kelemen, F_Schlick( 0.04 ) x strength; the base layer is attenuated by 1 - Fcc
                    const Float32 ca = coatPerceptual * coatPerceptual;
                    const Float32 ck = ca / ( 1.0f - NoH * NoH + NoH * ca * NoH * ca );
                    const Float32 coatLobe = ( ck * ck / pi ) * ( 0.25f / ( LoH * LoH ) );
                    const Float32 fcc = ( 0.04f + 0.96f * fc ) * coat;
                    out[ c ] = NoL * ( ( specular + diffuse[ c ] / pi ) * ( 1.0f - fcc ) + coatLobe * fcc );
                    continue;
                }
                out[ c ] = NoL * ( specular + diffuse[ c ] / pi );
            }
        }
        if ( isProfile && ( m_hasThickness || "thin" == m_profile.transmissionMode ) )
        {
            // the thin transmission of the Burley profile of the back side: ( 1 / 4 exp( -t / d ) + 3 / 4 exp( -t / 3 d ) ) x tint x diffuse colour / pi x saturate( -N.L )
            Float32 scales[ 3 ];
            m_profile.GetBurleyScales( scales );
            const Float32 t = m_profile.thicknessRemap[ 0 ] + ( m_profile.thicknessRemap[ 1 ] - m_profile.thicknessRemap[ 0 ] ) * Ogre::Math::saturate( m_thickness );
            const Float32 backside = Ogre::Math::saturate( -n.dotProduct( l ) );
            for ( UInt32 c=0; c<3; ++c )
                out[ c ] += ( 0.25f * expf( -t / scales[ c ] ) + 0.75f * expf( -t / ( 3.0f * scales[ c ] ) ) ) * m_profile.transmissionTint[ c ] * ( diffuse[ c ] / pi ) * backside;
        }
        if ( m_model == "subsurface" )
        {
            const Float32 inScatter = powf( Ogre::Math::saturate( -l.dotProduct( v ) ), 12.0f ) * ( 3.0f + ( 0.1f - 3.0f ) * m_opacity );
            const Float32 normalContribution = Ogre::Math::saturate( n.dotProduct( h ) * m_opacity + 1.0f - m_opacity );
            const Float32 backScatter = normalContribution / ( 2.0f * pi );
            for ( UInt32 c=0; c<3; ++c )
                out[ c ] += ( backScatter + ( 1.0f - backScatter ) * inScatter ) * m_subsurface[ c ];
        }
        else if ( m_model == "twoSidedFoliage" )
        {
            const Float32 wrapNoL = Ogre::Math::saturate( ( -n.dotProduct( l ) + 0.5f ) / 2.25f );
            const Float32 x = Ogre::Math::saturate( -v.dotProduct( l ) );
            const Float32 d = ( x * 0.36f - x ) * x + 1.0f;
            const Float32 scatter = 0.36f / ( pi * d * d );
            for ( UInt32 c=0; c<3; ++c )
                out[ c ] += wrapNoL * scatter * m_subsurface[ c ];
        }
    }

    const Ogre::String& GetModel( void ) const { return m_model; }

    private:

    Ogre::String m_model;
    Float32 m_base[ 3 ];
    Float32 m_metallic;
    Float32 m_roughness;
    Float32 m_subsurface[ 3 ];
    Float32 m_opacity;
    Float32 m_cloth;
    bool m_hasAnisotropy;
    Float32 m_anisotropy;
    bool m_hasTangent;
    Float32 m_tangent[ 3 ];
    bool m_hasNormal;
    Float32 m_normal[ 3 ];
    Float32 m_normalScale;
    bool m_hasCoat;
    Float32 m_coat;
    Float32 m_coatRoughness;
    bool m_hasProfile;
    CORE::CString m_profileResource;
    MATERIAL::CSubsurfaceProfile m_profile;
    Float32 m_thickness;
    bool m_hasThickness;
};

/** The largest difference, in 1/255, between the pixels around the centre of a quad and the CPU reference of its surface */
Float32
DifferenceFromModel( const CPixelScene& scene, const Ogre::Entity& quad, const CModelSurface& surface, const Ogre::Vector3& toLight, UInt32& checked )
{GUCEF_TRACE;

    Int32 cx = 0, cy = 0;
    scene.Project( quad.getParentSceneNode()->_getDerivedPosition(), cx, cy );
    const Ogre::Vector3 n = quad.getParentSceneNode()->_getDerivedOrientation() * Ogre::Vector3::UNIT_Z;
    const Ogre::Vector3 t = quad.getParentSceneNode()->_getDerivedOrientation() * Ogre::Vector3::UNIT_X;
    Float32 largest = 0.0f;
    checked = 0;
    for ( Int32 y=cy-8; y<=cy+8; ++y )
    {
        for ( Int32 x=cx-8; x<=cx+8; ++x )
        {
            TEvaluator::SContext context;
            Ogre::Vector2 local;
            if ( !scene.GetPixelContext( quad, x, y, context, local ) || fabsf( local.x ) > 0.9f || fabsf( local.y ) > 0.9f )
                continue;
            const Ogre::Vector3 world( context.worldPosition[ 0 ], context.worldPosition[ 1 ], context.worldPosition[ 2 ] );
            const Ogre::Vector3 v = ( Ogre::Vector3( 0.0f, 0.0f, CameraDistance ) - world ).normalisedCopy();
            Float32 linear[ 3 ];
            surface.ShadeOnQuad( n, t, v, toLight, linear );
            for ( UInt32 c=0; c<3; ++c )
            {
                // the target gets the linear colour with gamma 1 / 2.2
                const Float32 expected = 255.0f * powf( Ogre::Math::saturate( linear[ c ] ), 1.0f / 2.2f );
                const Float32 error = fabsf( (Float32) scene.GetPixel( x, y )[ c ] - expected );
                largest = error > largest ? error : largest;
            }
            ++checked;
        }
    }
    return largest;
}

void
TestShadingModels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefPbrLighting: subsurface, twoSidedFoliage and cloth lit from the front and from behind draw the CPU reference of the formulas of Unreal Engine's ShadingModels.ush on Filament's default lit within 2/255" )
        try
        {
            const Float32 base[ 3 ] = { 0.5f, 0.4f, 0.3f };
            const Float32 skin[ 3 ] = { 0.9f, 0.3f, 0.2f };
            const Float32 leaf[ 3 ] = { 0.3f, 0.8f, 0.1f };
            const Float32 fuzz[ 3 ] = { 0.8f, 0.2f, 0.4f };
            const CModelSurface surfaces[ 4 ] = { CModelSurface( "subsurface", base, 0.0f, 0.6f, skin, 0.7f, 1.0f ),
                                                  CModelSurface( "twoSidedFoliage", base, 0.0f, 0.5f, leaf, 1.0f, 1.0f ),
                                                  CModelSurface( "cloth", base, 0.0f, 0.5f, fuzz, 1.0f, 0.7f ),
                                                  CModelSurface( "cloth", base, 0.2f, 0.35f, fuzz, 1.0f, 0.0f ) };
            for ( UInt32 i=0; i<4; ++i )
            {
                const Ogre::String name = "PS/Model" + Ogre::StringConverter::toString( i );
                ASSERT_TRUE( AddGraphMaterial( name, surfaces[ i ].MakeGraph(), "    gucef_lighting " + surfaces[ i ].GetModel(), true ) );
            }

            // from the front (the defaultLit part and the back scatter) and from behind through the quads (the transmission)
            const Ogre::Vector3 lightDirections[ 2 ] = { Ogre::Vector3( -0.3f, -0.4f, -1.0f ), Ogre::Vector3( 0.3f, -0.2f, 1.0f ) };
            const Ogre::Vector3 positions[ 4 ] = { Ogre::Vector3( -6.0f, 3.0f, 0.0f ), Ogre::Vector3( 0.0f, 3.0f, 0.0f ),
                                                   Ogre::Vector3( 6.0f, 3.0f, 0.0f ), Ogre::Vector3( 0.0f, -3.0f, 0.0f ) };
            for ( UInt32 d=0; d<2; ++d )
            {
                CPixelScene scene( ( "pluginglueOGRE_TestApp/PixelStageModels" + Ogre::StringConverter::toString( d ) ).c_str() );
                scene.AddLight( lightDirections[ d ] );
                Ogre::Entity* quads[ 4 ];
                for ( UInt32 i=0; i<4; ++i )
                    quads[ i ] = scene.AddEntity( "PS/Model" + Ogre::StringConverter::toString( i ), positions[ i ] );
                scene.Draw();
                const Ogre::Vector3 toLight = -lightDirections[ d ].normalisedCopy();
                for ( UInt32 i=0; i<4; ++i )
                {
                    UInt32 checked = 0;
                    const Float32 difference = DifferenceFromModel( scene, *quads[ i ], surfaces[ i ], toLight, checked );
                    Int32 cx = 0, cy = 0;
                    scene.Project( positions[ i ], cx, cy );
                    const UInt8* centre = scene.GetPixel( cx, cy );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: " << surfaces[ i ].GetModel() << " (quad " << i << ") lit from "
                        << ( 0 == d ? "the front" : "behind" ) << ": largest difference from the CPU reference " << difference << " / 255 over "
                        << checked << " pixels, centre " << (UInt32) centre[ 0 ] << " " << (UInt32) centre[ 1 ] << " " << (UInt32) centre[ 2 ] );
                    const TLighting* lighting = static_cast< const TLighting* >( FindState( "PS/Model" + Ogre::StringConverter::toString( i ), TLighting::GetTypeName() ) );
                    ASSERT_TRUE( GUCEF_NULL != lighting && lighting->IsSurfaceFromGraph() );
                    if ( difference > ColourTolerance )
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the pixel program of PS/Model" << i << ":\n"
                            << GeneratedPixelProgram( "PS/Model" + Ogre::StringConverter::toString( i ) ) );
                    ASSERT_TRUE( difference <= ColourTolerance && checked > 150 );
                    // lit from behind, the transmission models are not black; defaultLit cloth is
                    if ( 1 == d )
                        ASSERT_TRUE( ( centre[ 0 ] + centre[ 1 ] + centre[ 2 ] > 30 ) == ( surfaces[ i ].GetModel() != "cloth" ) );
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Draws the surfaces on quads lit from the front and from behind and checks every quad against its CPU reference */
void
CheckSurfaces( const char* sceneName, const char* materialPrefix, const CModelSurface* surfaces, UInt32 count, const Ogre::Vector3* lightDirections, UInt32 lightCount, bool& ok )
{GUCEF_TRACE;

    ok = false;
    const Ogre::Vector3 positions[ 4 ] = { Ogre::Vector3( -6.0f, 3.0f, 0.0f ), Ogre::Vector3( 0.0f, 3.0f, 0.0f ),
                                           Ogre::Vector3( 6.0f, 3.0f, 0.0f ), Ogre::Vector3( 0.0f, -3.0f, 0.0f ) };
    for ( UInt32 d=0; d<lightCount; ++d )
    {
        CPixelScene scene( ( Ogre::String( sceneName ) + Ogre::StringConverter::toString( d ) ).c_str() );
        scene.AddLight( lightDirections[ d ] );
        Ogre::Entity* quads[ 4 ];
        for ( UInt32 i=0; i<count; ++i )
            quads[ i ] = scene.AddEntity( Ogre::String( materialPrefix ) + Ogre::StringConverter::toString( i ), positions[ i ] );
        scene.Draw();
        const Ogre::Vector3 toLight = -lightDirections[ d ].normalisedCopy();
        for ( UInt32 i=0; i<count; ++i )
        {
            UInt32 checked = 0;
            const Float32 difference = DifferenceFromModel( scene, *quads[ i ], surfaces[ i ], toLight, checked );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: " << materialPrefix << i << " (" << surfaces[ i ].GetModel() << ") light " << d
                << ": largest difference from the CPU reference " << difference << " / 255 over " << checked << " pixels" );
            if ( difference > ColourTolerance || checked <= 150 )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the pixel program of " << materialPrefix << i << ":\n"
                    << GeneratedPixelProgram( Ogre::String( materialPrefix ) + Ogre::StringConverter::toString( i ) ) );
                return;
            }
        }
    }
    ok = true;
}

void
TestClearCoatAndProfile( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefPbrLighting: clearCoat (Filament's coat lobe, base layer attenuation, f0 and roughness through the coat) and subsurfaceProfile (dual specular lobes, reflectance from the index of refraction, thin transmission) draw the CPU reference within 2/255; the options profile and split are refused with another model" )
        try
        {
            const Float32 base[ 3 ] = { 0.5f, 0.2f, 0.15f };
            const Float32 none[ 3 ] = { 0.0f, 0.0f, 0.0f };
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const Ogre::Vector3 lightDirections[ 2 ] = { Ogre::Vector3( -0.3f, -0.4f, -1.0f ), Ogre::Vector3( 0.3f, -0.2f, 1.0f ) };

            // the clear coat: strong smooth coat on a rough metal, a weak rough coat on a dielectric, no coat strength
            CModelSurface coats[ 3 ] = { CModelSurface( "clearCoat", base, 0.8f, 0.6f, none, 1.0f, 1.0f ),
                                         CModelSurface( "clearCoat", base, 0.0f, 0.3f, none, 1.0f, 1.0f ),
                                         CModelSurface( "clearCoat", base, 0.0f, 0.5f, none, 1.0f, 1.0f ) };
            coats[ 0 ].SetClearCoat( 1.0f, 0.1f );
            coats[ 1 ].SetClearCoat( 0.5f, 0.45f );
            coats[ 2 ].SetClearCoat( 0.0f, 0.2f );
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( AddGraphMaterial( "PS/Coat" + Ogre::StringConverter::toString( i ), coats[ i ].MakeGraph(), "    gucef_lighting clearCoat", true ) );
            bool ok = false;
            CheckSurfaces( "pluginglueOGRE_TestApp/PixelStageCoat", "PS/Coat", coats, 3, lightDirections, 1, ok );
            ASSERT_TRUE( ok );
            // the coat changes the pixels: the same surface without the coat is far from what was drawn
            {
                CModelSurface bare( "defaultLit", base, 0.8f, 0.6f, none, 1.0f, 1.0f );
                CPixelScene scene( "pluginglueOGRE_TestApp/PixelStageCoatBare" );
                scene.AddLight( lightDirections[ 0 ] );
                Ogre::Entity* quad = scene.AddEntity( "PS/Coat0", Ogre::Vector3( 0.0f, 3.0f, 0.0f ) );
                scene.Draw();
                UInt32 checked = 0;
                ASSERT_TRUE( DifferenceFromModel( scene, *quad, bare, -lightDirections[ 0 ].normalisedCopy(), checked ) > 2.0f * ColourTolerance );
            }

            // the subsurface profile: the dual lobes from the roughness of the surface, f0 from the index of refraction, the thin transmission
            MATERIAL::CSubsurfaceProfile profile;
            profile.ior = 1.4f;
            profile.roughness0 = 0.6f;
            profile.roughness1 = 1.6f;
            profile.lobeMix = 0.35f;
            profile.meanFreePath[ 0 ] = 0.004f; profile.meanFreePath[ 1 ] = 0.0015f; profile.meanFreePath[ 2 ] = 0.0008f;
            profile.transmissionTint[ 0 ] = 1.0f; profile.transmissionTint[ 1 ] = 0.5f; profile.transmissionTint[ 2 ] = 0.3f;
            profile.thicknessRemap[ 0 ] = 0.0005f;
            profile.thicknessRemap[ 1 ] = 0.008f;
            profile.transmissionMode = "thin";
            const CORE::CString resource = "PS/TestSkin.gupsss.json";
            CORE::CString problem;
            ASSERT_TRUE( PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetSubsurfaceProfileLibrary().Add( resource, profile, problem ) );
            MATERIAL::CSubsurfaceProfile refused = profile;
            refused.scatteringDistribution = 0.5f;
            ASSERT_FALSE( PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetSubsurfaceProfileLibrary().Add( "PS/Refused.gupsss.json", refused, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "scatteringDistribution" ) >= 0 );

            CModelSurface skins[ 3 ] = { CModelSurface( "subsurfaceProfile", base, 0.0f, 0.5f, white, 1.0f, 1.0f ),
                                         CModelSurface( "subsurfaceProfile", base, 0.0f, 0.3f, white, 1.0f, 1.0f ),
                                         CModelSurface( "subsurfaceProfile", base, 0.0f, 0.7f, white, 1.0f, 1.0f ) };
            skins[ 0 ].SetProfile( resource, profile, true, 0.2f );
            skins[ 1 ].SetProfile( resource, profile, true, 1.0f );
            skins[ 2 ].SetProfile( resource, profile, false, 1.0f );
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( AddGraphMaterial( "PS/Skin" + Ogre::StringConverter::toString( i ), skins[ i ].MakeGraph(), "    gucef_lighting subsurfaceProfile", true ) );
            CheckSurfaces( "pluginglueOGRE_TestApp/PixelStageSkin", "PS/Skin", skins, 3, lightDirections, 2, ok );
            ASSERT_TRUE( ok );
            // lit from behind the thin transmission is not black
            {
                CPixelScene scene( "pluginglueOGRE_TestApp/PixelStageSkinBack" );
                scene.AddLight( lightDirections[ 1 ] );
                scene.AddEntity( "PS/Skin0", Ogre::Vector3( 0.0f, 3.0f, 0.0f ) );
                scene.Draw();
                Int32 cx = 0, cy = 0;
                scene.Project( Ogre::Vector3( 0.0f, 3.0f, 0.0f ), cx, cy );
                const UInt8* centre = scene.GetPixel( cx, cy );
                ASSERT_TRUE( centre[ 0 ] + centre[ 1 ] + centre[ 2 ] > 30 );
            }

            // the options of the model subsurfaceProfile with another model, a profile that is not loaded: no state, refused by name
            ASSERT_TRUE( AddGraphMaterial( "PS/CoatProfileOption", coats[ 0 ].MakeGraph(), "    gucef_lighting clearCoat profile \"PS/TestSkin.gupsss.json\"", true ) );
            ASSERT_TRUE( AddGraphMaterial( "PS/CoatSplitOption", coats[ 0 ].MakeGraph(), "    gucef_lighting clearCoat split on", true ) );
            ASSERT_TRUE( GUCEF_NULL == FindState( "PS/CoatProfileOption", TLighting::GetTypeName() ) );
            ASSERT_TRUE( GUCEF_NULL == FindState( "PS/CoatSplitOption", TLighting::GetTypeName() ) );
            CModelSurface missing( "subsurfaceProfile", base, 0.0f, 0.5f, white, 1.0f, 1.0f );
            missing.SetProfile( "PS/Missing.gupsss.json", profile, false, 1.0f );
            ASSERT_TRUE( AddGraphMaterial( "PS/SkinMissing", missing.MakeGraph(), "    gucef_lighting subsurfaceProfile", true ) );
            // the pass of a surface whose profile is not there gets no programs; the material is taken out again so that the shader generator
            // does not try it again for the scenes of the other tests
            bool refusedAtDraw = false;
            try
            {
                CPixelScene scene( "pluginglueOGRE_TestApp/PixelStageSkinMissing" );
                scene.AddEntity( "PS/SkinMissing", Ogre::Vector3( 0.0f, 3.0f, 0.0f ) );
                scene.Draw();
            }
            catch ( const Ogre::Exception& )
            {
                refusedAtDraw = true;
            }
            Ogre::MaterialPtr missingMaterial = Ogre::MaterialManager::getSingleton().getByName( "PS/SkinMissing", TestGroup );
            if ( missingMaterial )
            {
                Ogre::RTShader::ShaderGenerator::getSingleton().removeAllShaderBasedTechniques( *missingMaterial );
                Ogre::MaterialManager::getSingleton().remove( missingMaterial );
            }
            ASSERT_TRUE( refusedAtDraw );
            problem.Clear();
            ASSERT_FALSE( PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetSubsurfaceProfileLibrary().Load( "PS/Missing.gupsss.json", problem ) );
            ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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
TestAnisotropyAndNormalScale( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefPbrLighting: defaultLit with the output anisotropy (Filament's anisotropic GGX along the output tangent) and with normal_scale (glTF) draws the CPU reference within 2/255 and differs from the isotropic and unscaled surfaces; the profile option with a model other than subsurfaceProfile is refused" )
        try
        {
            const Float32 base[ 3 ] = { 0.6f, 0.5f, 0.4f };
            const Float32 none[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const Float32 tangent[ 3 ] = { 0.8f, 0.6f, 0.0f };
            const Float32 normal[ 3 ] = { 0.6f, 0.0f, 0.8f };
            CModelSurface surfaces[ 4 ] = { CModelSurface( "defaultLit", base, 0.0f, 0.35f, none, 1.0f, 1.0f ),
                                            CModelSurface( "defaultLit", base, 0.7f, 0.3f, none, 1.0f, 1.0f ),
                                            CModelSurface( "defaultLit", base, 0.0f, 0.4f, none, 1.0f, 1.0f ),
                                            CModelSurface( "defaultLit", base, 0.0f, 0.4f, none, 1.0f, 1.0f ) };
            // 0: anisotropy 0.8 along a tangent output; 1: anisotropy -0.6 along the vertex tangent (no tangent output);
            // 2: a normal output with normal_scale 0.5; 3: the same normal unscaled
            surfaces[ 0 ].SetAnisotropy( 0.8f, tangent );
            surfaces[ 1 ].SetAnisotropy( -0.6f, GUCEF_NULL );
            surfaces[ 2 ].SetNormal( normal, 0.5f );
            surfaces[ 3 ].SetNormal( normal, 1.0f );
            for ( UInt32 i=0; i<4; ++i )
            {
                const Ogre::String name = "PS/Aniso" + Ogre::StringConverter::toString( i );
                ASSERT_TRUE( AddGraphMaterial( name, surfaces[ i ].MakeGraph(), surfaces[ i ].GetLightingScript(), true ) );
            }
            // the option profile (a subsurface profile with dual specular lobes) is refused: the pass has no lighting state
            ASSERT_TRUE( AddGraphMaterial( "PS/AnisoProfile", surfaces[ 3 ].MakeGraph(), "    gucef_lighting defaultLit profile \"skin.gupsss.json\"", true ) );

            const Ogre::Vector3 lightDirection( -0.25f, -0.35f, -1.0f );
            const Ogre::Quaternion turned( Ogre::Radian( 0.5f ), Ogre::Vector3::UNIT_Z );
            const Ogre::Vector3 positions[ 4 ] = { Ogre::Vector3( -3.0f, 2.5f, 0.0f ), Ogre::Vector3( 3.0f, 2.5f, 0.0f ),
                                                   Ogre::Vector3( -3.0f, -2.5f, 0.0f ), Ogre::Vector3( 3.0f, -2.5f, 0.0f ) };
            CPixelScene scene( "pluginglueOGRE_TestApp/PixelStageAnisotropy" );
            scene.AddLight( lightDirection );
            Ogre::Entity* quads[ 4 ];
            for ( UInt32 i=0; i<4; ++i )
                quads[ i ] = scene.AddEntity( "PS/Aniso" + Ogre::StringConverter::toString( i ), positions[ i ], turned );
            scene.AddEntity( "PS/AnisoProfile", Ogre::Vector3( 0.0f, 6.0f, 0.0f ) );
            scene.Draw();

            const Ogre::Vector3 toLight = -lightDirection.normalisedCopy();
            for ( UInt32 i=0; i<4; ++i )
            {
                const Ogre::String name = "PS/Aniso" + Ogre::StringConverter::toString( i );
                UInt32 checked = 0;
                const Float32 difference = DifferenceFromModel( scene, *quads[ i ], surfaces[ i ], toLight, checked );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: " << name << ": largest difference from the CPU reference "
                    << difference << " / 255 over " << checked << " pixels" );
                if ( difference > ColourTolerance )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the pixel program of " << name << ":\n" << GeneratedPixelProgram( name ) );
                ASSERT_TRUE( difference <= ColourTolerance && checked > 150 );
                const TLighting* lighting = static_cast< const TLighting* >( FindState( name, TLighting::GetTypeName() ) );
                ASSERT_TRUE( GUCEF_NULL != lighting && lighting->IsSurfaceFromGraph() && ( i < 2 ) == lighting->IsAnisotropic() );
                ASSERT_TRUE( ( 2 == i ? 0.5f : 1.0f ) == lighting->GetNormalScale() );
            }
            // the anisotropy and the scale change the pixels: the references without them are far from what was drawn
            for ( UInt32 i=0; i<2; ++i )
            {
                UInt32 checked = 0;
                const Float32 isotropic = DifferenceFromModel( scene, *quads[ i ], surfaces[ i ].WithoutAnisotropy(), toLight, checked );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: PS/Aniso" << i << " against the isotropic reference: " << isotropic << " / 255" );
                ASSERT_TRUE( isotropic > 2.0f * ColourTolerance );
            }
            UInt32 checked = 0;
            const Float32 unscaled = DifferenceFromModel( scene, *quads[ 2 ], surfaces[ 3 ], toLight, checked );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: PS/Aniso2 (normal_scale 0.5) against the unscaled reference: " << unscaled << " / 255" );
            ASSERT_TRUE( unscaled > 2.0f * ColourTolerance );
            ASSERT_TRUE( GUCEF_NULL == FindState( "PS/AnisoProfile", TLighting::GetTypeName() ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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
 *  The synthetic profiles of the light profile tests. The cone: 1 up to 30 degrees from the forward axis, 0 from 31
 *  degrees on (linear between). The asymmetric profile: columns at 0, 90, 180 and 270 degrees with the intensities a, a / 2
 *  and 0 at the vertical angles 0, 90 and 180, a = 1, 0.6, 0.2, 0.6.
 */
const char* const ConeProfileJson = "{\"format\":\"gupies\",\"version\":1,\"name\":\"cone\",\"source\":\"ies\",\"maxCandela\":1000,\"lumens\":0,\"multiplier\":1,"
                                    "\"verticalAngles\":[0,30,31,180],\"candela\":[1,1,0,0]}";
const char* const AsymmetricProfileJson = "{\"format\":\"gupies\",\"version\":1,\"name\":\"asymmetric\",\"source\":\"ies\",\"maxCandela\":500,\"lumens\":0,\"multiplier\":1,"
                                          "\"verticalAngles\":[0,90,180],\"horizontalAngles\":[0,90,180,270],"
                                          "\"candela\":[1,0.5,0, 0.6,0.3,0, 0.2,0.1,0, 0.6,0.3,0]}";

/** The cone profile, analytically */
Float32
ConeIntensity( Float32 vertical )
{GUCEF_TRACE;

    return vertical <= 30.0f ? 1.0f : ( vertical >= 31.0f ? 0.0f : 31.0f - vertical );
}

/** The asymmetric profile, analytically: linear in both angles between the columns, around the circle */
Float32
AsymmetricIntensity( Float32 vertical, Float32 horizontal )
{GUCEF_TRACE;

    const Float32 columns[ 5 ] = { 1.0f, 0.6f, 0.2f, 0.6f, 1.0f };
    Float32 h = fmodf( horizontal, 360.0f );
    h = h < 0.0f ? h + 360.0f : h;
    const UInt32 c = (UInt32) ( h / 90.0f ) < 3 ? (UInt32) ( h / 90.0f ) : 3;
    const Float32 f = ( h - 90.0f * c ) / 90.0f;
    const Float32 a = columns[ c ] + ( columns[ c + 1 ] - columns[ c ] ) * f;
    const Float32 shape = vertical <= 90.0f ? 1.0f - 0.5f * vertical / 90.0f : 0.5f * ( 180.0f - vertical ) / 90.0f;
    return a * shape;
}

/** A profile of a json text through the json codec */
bool
ProfileFromJson( const char* json, TProfile& profile )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) || codec.IsNULL() )
        return false;
    CORE::CDynamicBuffer buffer( json, (UInt32) strlen( json ), true );
    CORE::CDynamicBufferAccess access( buffer );
    CORE::CDataNode document;
    if ( !codec->BuildDataTree( &document, &access ) )
        return false;
    const CORE::CDataNode* root = &document;
    if ( root->GetName().IsNULLOrEmpty() && 1 == root->GetNrOfChildNodes() && root->GetFirstChild()->HasChildren() )
        root = root->GetFirstChild();
    return profile.Deserialize( *root );
}

void
TestLightProfileLibrary( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "LightProfileLibrary: the .gupies documents (json) lay out in the atlas so that the sampled profile is the analytic profile (1D cone, 2D asymmetric); invalid profiles are refused with the reason" )
        try
        {
            TProfile cone, asymmetric;
            ASSERT_TRUE( ProfileFromJson( ConeProfileJson, cone ) );
            ASSERT_TRUE( ProfileFromJson( AsymmetricProfileJson, asymmetric ) );
            ASSERT_TRUE( cone.IsSymmetric() && !asymmetric.IsSymmetric() && 4 == asymmetric.GetColumnCount() );
            ASSERT_TRUE( 1000.0f == cone.GetMaxCandela() && 500.0f == asymmetric.GetMaxCandela() );

            TProfileLibrary library;
            CORE::CString problem;
            ASSERT_TRUE( library.Add( "a.gupies.json", cone, problem ) );
            ASSERT_TRUE( library.Add( "b.gupies.json", asymmetric, problem ) );
            Float32 coneParameters[ 4 ], asymmetricParameters[ 4 ], none[ 4 ];
            ASSERT_TRUE( library.GetShaderParameters( "a.gupies.json", coneParameters ) );
            ASSERT_TRUE( library.GetShaderParameters( "b.gupies.json", asymmetricParameters ) );
            ASSERT_FALSE( library.GetShaderParameters( "c.gupies.json", none ) );
            // the cone: one row of 181 samples (1 degree); the asymmetric profile: 4 + 1 rows of 3 samples
            ASSERT_TRUE( 0.0f == coneParameters[ 0 ] && 0.0f == coneParameters[ 1 ] && 181.0f == coneParameters[ 2 ] && 1.0f == coneParameters[ 3 ] );
            ASSERT_TRUE( 1.0f == asymmetricParameters[ 0 ] && 4.0f == asymmetricParameters[ 1 ] && 3.0f == asymmetricParameters[ 2 ] );
            ASSERT_TRUE( 0.0f == none[ 0 ] && 0.0f == none[ 2 ] );
            UInt32 width = 0, height = 0;
            library.GetAtlasSize( width, height );
            ASSERT_TRUE( 181 == width && 6 == height );

            Float32 largest = 0.0f;
            for ( Float32 v=0.0f; v<=180.0f; v+=0.25f )
            {
                largest = std::max( largest, fabsf( library.Sample( "a.gupies.json", v, 0.0f ) - ConeIntensity( v ) ) );
                largest = std::max( largest, fabsf( cone.Evaluate( v, 0.0f ) - ConeIntensity( v ) ) );
                for ( Float32 h=-30.0f; h<=390.0f; h+=7.5f )
                {
                    largest = std::max( largest, fabsf( library.Sample( "b.gupies.json", v, h ) - AsymmetricIntensity( v, h ) ) );
                    largest = std::max( largest, fabsf( asymmetric.Evaluate( v, h ) - AsymmetricIntensity( v, h ) ) );
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LightProfileLibrary tests: largest difference of the atlas samples from the analytic profiles " << largest );
            ASSERT_TRUE( largest < 1e-5f );

            TProfile broken = cone;
            TProfile::TFloatVector descending;
            descending.push_back( 10.0f );
            descending.push_back( 5.0f );
            descending.push_back( 20.0f );
            descending.push_back( 30.0f );
            broken.SetVerticalAngles( descending );
            ASSERT_FALSE( library.Add( "broken.gupies.json", broken, problem ) );
            ASSERT_TRUE( 0 <= problem.HasSubstr( "ascend" ) );
            ASSERT_FALSE( library.IsLoaded( "broken.gupies.json" ) );
            TProfile notAProfile;
            CORE::CDataNode other;
            other.SetAttribute( "format", "gupmatgraph" );
            ASSERT_FALSE( notAProfile.Deserialize( other ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A point light at a position pointing down the negative z axis (horizontal angle 0 along +x, 90 along +y), colour 1, no distance falloff within the scene */
Ogre::Light*
AddPointLight( CPixelScene& scene, const Ogre::Vector3& position, const Ogre::String& profile )
{GUCEF_TRACE;

    Ogre::Light* light = scene.GetSceneManager().createLight( Ogre::Light::LT_POINT );
    light->setDiffuseColour( Ogre::ColourValue::White );
    light->setSpecularColour( Ogre::ColourValue::White );
    light->setAttenuation( 1000.0f, 1.0f, 0.0f, 0.0f );
    if ( !profile.empty() )
        light->getUserObjectBindings().setUserAny( TProfileBinder::GetUserDataKey(), Ogre::Any( profile ) );
    scene.GetSceneManager().getRootSceneNode()->createChildSceneNode( position )->attachObject( light );
    return light;
}

/**
 *  The largest difference, in 1/255, between the pixels of a quad of 10 by 10 metres and the CPU reference: the default lit
 *  surface (CModelSurface) lit by the point lights, each scaled by its analytic profile (0: none, 1: cone, 2: asymmetric)
 */
Float32
DifferenceFromProfiles( const CPixelScene& scene, const Ogre::Entity& quad, const CModelSurface& surface, const Ogre::Vector3* lights, const UInt32* profiles,
                        UInt32 lightCount, UInt32& checked, UInt32& dark, UInt32& lit )
{GUCEF_TRACE;

    Int32 cx = 0, cy = 0;
    scene.Project( quad.getParentSceneNode()->_getDerivedPosition(), cx, cy );
    const Ogre::Vector3 n = Ogre::Vector3::UNIT_Z;
    Float32 largest = 0.0f;
    checked = dark = lit = 0;
    for ( Int32 y=cy-66; y<=cy+66; y+=2 )
    {
        for ( Int32 x=cx-66; x<=cx+66; x+=2 )
        {
            TEvaluator::SContext context;
            Ogre::Vector2 local;
            // the position on the plane of the quad in metres: the quad is scaled to 10 by 10 metres
            if ( !scene.GetPixelContext( quad, x, y, context, local ) || fabsf( local.x ) > 4.75f || fabsf( local.y ) > 4.75f )
                continue;
            const Ogre::Vector3 world( context.worldPosition[ 0 ], context.worldPosition[ 1 ], context.worldPosition[ 2 ] );
            const Ogre::Vector3 v = ( Ogre::Vector3( 0.0f, 0.0f, CameraDistance ) - world ).normalisedCopy();
            Float32 total[ 3 ] = { 0.0f, 0.0f, 0.0f };
            for ( UInt32 i=0; i<lightCount; ++i )
            {
                const Ogre::Vector3 l = ( lights[ i ] - world ).normalisedCopy();
                // from the light: the vertical angle from its forward axis -z, the horizontal angle from +x towards +y
                const Ogre::Vector3 w = -l;
                const Float32 vertical = Ogre::Math::RadiansToDegrees( acosf( std::min( 1.0f, std::max( -1.0f, -w.z ) ) ) );
                Float32 horizontal = Ogre::Math::RadiansToDegrees( atan2f( w.y, w.x ) );
                horizontal = horizontal < 0.0f ? horizontal + 360.0f : horizontal;
                const Float32 scale = 0 == profiles[ i ] ? 1.0f : ( 1 == profiles[ i ] ? ConeIntensity( vertical ) : AsymmetricIntensity( vertical, horizontal ) );
                const Float32 distance = ( lights[ i ] - world ).length() / 1000.0f;
                const Float32 smooth = Ogre::Math::saturate( 1.0f - powf( distance, 8.0f ) );
                Float32 linear[ 3 ];
                surface.Shade( n, v, l, linear );
                for ( UInt32 c=0; c<3; ++c )
                    total[ c ] += linear[ c ] * scale * smooth;
            }
            const UInt8* pixel = scene.GetPixel( x, y );
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 expected = 255.0f * powf( Ogre::Math::saturate( total[ c ] ), 1.0f / 2.2f );
                largest = std::max( largest, fabsf( (Float32) pixel[ c ] - expected ) );
            }
            if ( 0 == pixel[ 0 ] + pixel[ 1 ] + pixel[ 2 ] )
                ++dark;
            else
                ++lit;
            ++checked;
        }
    }
    return largest;
}

void
TestLightProfiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefPbrLighting light profiles: the binder loads .gupies.json resources named by the lights' user data; a 1D cone and a 2D asymmetric profile scale their point lights as the analytic profiles within 2/255, and a light without a profile next to one with a profile is not scaled" )
        try
        {
            // the cooked documents as text in a memory archive of the test group
            Ogre::Archive* ogreArchive = Ogre::ArchiveManager::getSingleton().load( "lightprofiles", "GucefIOAccess", true );
            PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive* archive = PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive::FromArchive( ogreArchive, "GucefIOAccess" );
            ASSERT_TRUE( GUCEF_NULL != archive );
            if ( GUCEF_NULL == archive )
                throw std::exception();
            const char* const documents[ 3 ][ 2 ] = { { "Cone.gupies.json", ConeProfileJson }, { "Asymmetric.gupies.json", AsymmetricProfileJson },
                                                      { "Cone.gupies.nosuchcodec", ConeProfileJson } };
            for ( UInt32 i=0; i<3; ++i )
            {
                CORE::CDynamicBuffer* content = GUCEF_NEW CORE::CDynamicBuffer( documents[ i ][ 1 ], (UInt32) strlen( documents[ i ][ 1 ] ), true );
                CORE::IOAccessPtr resource( GUCEF_NEW CORE::CDynamicBufferAccess( content, true ) );
                ASSERT_TRUE( archive->AddResource( documents[ i ][ 0 ], resource ) );
            }
            Ogre::ResourceGroupManager::getSingleton().addResourceLocation( "lightprofiles", "GucefIOAccess", TestGroup, true );

            const Float32 base[ 3 ] = { 0.8f, 0.8f, 0.8f };
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const CModelSurface surface( "defaultLit", base, 0.0f, 0.8f, white, 1.0f, 0.0f );
            ASSERT_TRUE( AddGraphMaterial( "PS/Profiled", surface.MakeGraph(), "    gucef_lighting defaultLit", true ) );

            TProfileLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetLightProfileLibrary();
            library.Clear();
            TProfileBinder binder( library );
            for ( UInt32 test=0; test<2; ++test )
            {
                CPixelScene scene( ( "pluginglueOGRE_TestApp/PixelStageProfiles" + Ogre::StringConverter::toString( test ) ).c_str() );
                Ogre::Entity* quad = scene.AddEntity( "PS/Profiled", Ogre::Vector3::ZERO );
                quad->getParentSceneNode()->setScale( 5.0f, 5.0f, 1.0f );
                // 0: the cone light and a light without a profile; 1: the asymmetric light
                Ogre::Vector3 positions[ 2 ];
                UInt32 profiles[ 2 ];
                UInt32 lightCount = 0;
                Ogre::Light* unprofiled = GUCEF_NULL;
                if ( 0 == test )
                {
                    positions[ 0 ] = Ogre::Vector3( -2.5f, 0.0f, 4.0f );
                    profiles[ 0 ] = 1;
                    positions[ 1 ] = Ogre::Vector3( 2.5f, 1.0f, 4.0f );
                    profiles[ 1 ] = 0;
                    lightCount = 2;
                    AddPointLight( scene, positions[ 0 ], "Cone.gupies.json" );
                    unprofiled = AddPointLight( scene, positions[ 1 ], Ogre::String() );
                }
                else
                {
                    positions[ 0 ] = Ogre::Vector3( 0.0f, 0.0f, 3.0f );
                    profiles[ 0 ] = 2;
                    lightCount = 1;
                    AddPointLight( scene, positions[ 0 ], "Asymmetric.gupies.json" );
                    // a profile of a codec that does not exist is refused by name, the light has none
                    Ogre::Light* refused = AddPointLight( scene, Ogre::Vector3( 0.0f, 0.0f, -50.0f ), "Cone.gupies.nosuchcodec" );
                    refused->setVisible( false );
                }
                CORE::CString::StringVector problems;
                const UInt32 bound = binder.BindScene( *scene.GetSceneManager().getRootSceneNode(), problems, TestGroup );
                ASSERT_TRUE( 1 == bound );
                ASSERT_TRUE( ( 0 == test ? 0 : 1 ) == problems.size() );
                if ( GUCEF_NULL != unprofiled )
                {
                    // the light without a profile has the 'no profile' custom parameter
                    CORE::CString name;
                    ASSERT_FALSE( TProfileBinder::GetBoundProfile( *unprofiled, name ) );
                    ASSERT_TRUE( Ogre::Vector4f( 0.0f ) == unprofiled->getCustomParameter( TProfileBinder::GetCustomParameterIndex() ) );
                }
                scene.Draw();

                UInt32 checked = 0, dark = 0, lit = 0;
                const Float32 difference = DifferenceFromProfiles( scene, *quad, surface, positions, profiles, lightCount, checked, dark, lit );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: light profiles " << ( 0 == test ? "cone + no profile" : "asymmetric" )
                    << ": largest difference from the analytic reference " << difference << " / 255 over " << checked << " pixels (" << dark << " black, " << lit << " lit)" );
                const TLighting* lighting = static_cast< const TLighting* >( FindState( "PS/Profiled", TLighting::GetTypeName() ) );
                ASSERT_TRUE( GUCEF_NULL != lighting && lighting->IsUsingLightProfiles() );
                if ( difference > ColourTolerance )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the pixel program of PS/Profiled:\n" << GeneratedPixelProgram( "PS/Profiled" ) );
                ASSERT_TRUE( difference <= ColourTolerance && checked > 3000 );

                // the dark cone and the horizontal asymmetry
                Int32 x = 0, y = 0;
                if ( 0 == test )
                {
                    // inside the cone (26.6 degrees) against just outside it (35 degrees), about as far from the other light
                    Int32 x2 = 0, y2 = 0;
                    scene.Project( Ogre::Vector3( -2.5f, -2.0f, 0.0f ), x, y );
                    scene.Project( Ogre::Vector3( -2.5f, -2.8f, 0.0f ), x2, y2 );
                    ASSERT_TRUE( scene.GetPixel( x, y )[ 0 ] > scene.GetPixel( x2, y2 )[ 0 ] + 40 );
                }
                else
                {
                    // the horizontal asymmetry: +x (a = 1) is brighter than -x (a = 0.2) at the same distance
                    Int32 x2 = 0, y2 = 0;
                    scene.Project( Ogre::Vector3( 2.0f, 0.0f, 0.0f ), x, y );
                    scene.Project( Ogre::Vector3( -2.0f, 0.0f, 0.0f ), x2, y2 );
                    ASSERT_TRUE( scene.GetPixel( x, y )[ 0 ] > scene.GetPixel( x2, y2 )[ 0 ] + 40 );
                }
            }
            library.Clear();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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
TestInstancedColourAndOffset( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefMaterialGraph instanced: a graph with baseColor and worldPositionOffset moves the instances of a batch 2 metres up and colours them" )
        try
        {
            TGraph graph;
            graph.outputs[ "baseColor" ] = K3( graph, 0.0f, 1.0f, 0.0f );
            graph.outputs[ "worldPositionOffset" ] = K3( graph, 0.0f, 2.0f, 0.0f );
            ASSERT_TRUE( AddGraphMaterial( "PS/Instanced", graph, "    gucef_material_view baseColor", false ) );
            Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( QuadMesh, TestGroup )->clone( "pluginglueOGRE_TestApp/PixelStageInstanced.mesh", TestGroup );
            mesh->getSubMesh( 0 )->setMaterialName( "PS/Instanced", TestGroup );

            CPixelScene scene( "pluginglueOGRE_TestApp/PixelStageInstanced" );
            Ogre::SceneNode* batchNode = scene.GetSceneManager().getRootSceneNode()->createChildSceneNode();
            TBuilder builder;
            builder.SetCellSize( 256.0f );
            TBatchFile::SBatch batch;
            batch.name = "coloured";
            batch.mesh = mesh->getName();
            const Ogre::Vector3 pivots[ 2 ] = { Ogre::Vector3( -4.0f, -2.0f, 0.0f ), Ogre::Vector3( 4.0f, -2.0f, 0.0f ) };
            for ( UInt32 i=0; i<2; ++i )
            {
                const Float32 p[ 3 ] = { pivots[ i ].x, pivots[ i ].y, pivots[ i ].z };
                const Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
                const Float32 scales[ 3 ] = { 1.0f, 1.0f, 1.0f };
                batch.AddInstance( p, rotation, scales );
            }
            TBatchFile::ComputeOriginAndBounds( batch );
            CORE::CString problem;
            ASSERT_TRUE( builder.Build( scene.GetSceneManager(), *batchNode, batch, TestGroup, problem ) );
            scene.Draw();
            for ( UInt32 i=0; i<2; ++i )
            {
                Int32 x = 0, y = 0;
                scene.Project( pivots[ i ] + Ogre::Vector3( 0.0f, 2.0f, 0.0f ), x, y );
                const Float32 green[ 3 ] = { 0.0f, 1.0f, 0.0f };
                const Float32 moved = DifferenceFrom( scene, x, y, green );
                scene.Project( pivots[ i ], x, y );
                const Float32 black[ 3 ] = { 0.0f, 0.0f, 0.0f };
                const Float32 left = DifferenceFrom( scene, x, y, black );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: instance " << i << ": moved quad differs " << moved << " / 255 from green, its old place "
                    << left << " / 255 from black" );
                ASSERT_TRUE( moved <= ColourTolerance && left <= ColourTolerance );
            }
            const Ogre::String instanced = "PS/Instanced/instanced1";
            const TGraphState* state = static_cast< const TGraphState* >( FindState( instanced, TGraphState::GetTypeName() ) );
            ASSERT_TRUE( GUCEF_NULL != state && state->IsGraphApplied() );
            if ( GUCEF_NULL == state || !state->IsGraphApplied() )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the pixel program of " << instanced << ":\n" << GeneratedPixelProgram( instanced ) );
            builder.Clear();
            Ogre::MeshManager::getSingleton().remove( mesh );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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

/** The largest difference, in 1/255, between the pixels around the centre of a quad of the model defaultLit and the LTC reference of one rect light of radiance 1 */
Float32
DifferenceFromRectLight( const CPixelScene& scene, const Ogre::Entity& quad, const Float32 diffuseColour[ 3 ], const Float32 f0[ 3 ], Float32 perceptualRoughness, const Ogre::Light& light, UInt32& checked, Float32& brightest )
{GUCEF_TRACE;

    Int32 cx = 0, cy = 0;
    scene.Project( quad.getParentSceneNode()->_getDerivedPosition(), cx, cy );
    const Ogre::Vector3 n = quad.getParentSceneNode()->_getDerivedOrientation() * Ogre::Vector3::UNIT_Z;
    const Ogre::Vector3 halfWidth( light.getDerivedSourceHalfWidth().x, light.getDerivedSourceHalfWidth().y, light.getDerivedSourceHalfWidth().z );
    const Ogre::Vector3 halfHeight( light.getDerivedSourceHalfHeight().x, light.getDerivedSourceHalfHeight().y, light.getDerivedSourceHalfHeight().z );
    const Ogre::Vector3 centre = light.getParentNode()->_getDerivedPosition();
    const Float64 normal[ 3 ] = { n.x, n.y, n.z };
    const Float64 centre64[ 3 ] = { centre.x, centre.y, centre.z };
    const Float64 hw[ 3 ] = { halfWidth.x, halfWidth.y, halfWidth.z };
    const Float64 hh[ 3 ] = { halfHeight.x, halfHeight.y, halfHeight.z };
    Float32 largest = 0.0f;
    brightest = 0.0f;
    checked = 0;
    for ( Int32 y=cy-8; y<=cy+8; ++y )
    {
        for ( Int32 x=cx-8; x<=cx+8; ++x )
        {
            TEvaluator::SContext context;
            Ogre::Vector2 local;
            if ( !scene.GetPixelContext( quad, x, y, context, local ) || fabsf( local.x ) > 0.9f || fabsf( local.y ) > 0.9f )
                continue;
            const Ogre::Vector3 world( context.worldPosition[ 0 ], context.worldPosition[ 1 ], context.worldPosition[ 2 ] );
            const Ogre::Vector3 v = ( Ogre::Vector3( 0.0f, 0.0f, CameraDistance ) - world ).normalisedCopy();
            const Float64 view[ 3 ] = { v.x, v.y, v.z };
            const Float64 position[ 3 ] = { world.x, world.y, world.z };
            Float64 diffuse[ 3 ], specular[ 3 ];
            MATERIAL::CLtcAreaLight::ShadeRect( MATERIAL::CLtcTable::GetShared(), perceptualRoughness, normal, view, position, centre64, hw, hh, f0, diffuseColour, diffuse, specular );
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 linear = (Float32) ( diffuse[ c ] + specular[ c ] );
                const Float32 expected = 255.0f * powf( Ogre::Math::saturate( linear ), 1.0f / 2.2f );
                const Float32 error = fabsf( (Float32) scene.GetPixel( x, y )[ c ] - expected );
                largest = error > largest ? error : largest;
                brightest = expected > brightest ? expected : brightest;
            }
            if ( x == cx && y == cy )
            {
                const Float32 gpu = (Float32) scene.GetPixel( x, y )[ 0 ];
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: rect probe at the centre: GPU " << gpu << " ( linear " << powf( gpu / 255.0f, 2.2f ) << " ), CPU diffuse " << diffuse[ 0 ]
                    << " specular " << specular[ 0 ] << ", CPU 255 x gamma " << 255.0f * powf( Ogre::Math::saturate( (Float32) ( diffuse[ 0 ] + specular[ 0 ] ) ), 1.0f / 2.2f ) );
            }
            ++checked;
        }
    }
    return largest;
}

/*-------------------------------------------------------------------------*/

void
TestRectAreaLights( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefPbrLighting rect lights: defaultLit surfaces of three roughnesses lit by a rect light draw the CPU reference of the linearly transformed cosines integral within 1/255, a light seen from behind lights nothing, the models without a rect light term are not lit by it as a point light" )
        try
        {
            const Float32 base[ 3 ] = { 0.6f, 0.5f, 0.4f };
            const Float32 none[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const Float32 roughnesses[ 3 ] = { 0.9f, 0.5f, 0.25f };
            const Float32 f0[ 3 ] = { 0.04f, 0.04f, 0.04f };
            CModelSurface surfaces[ 3 ] = { CModelSurface( "defaultLit", base, 0.0f, roughnesses[ 0 ], none, 1.0f, 1.0f ),
                                            CModelSurface( "defaultLit", base, 0.0f, roughnesses[ 1 ], none, 1.0f, 1.0f ),
                                            CModelSurface( "defaultLit", base, 0.0f, roughnesses[ 2 ], none, 1.0f, 1.0f ) };
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( AddGraphMaterial( "PS/Rect" + Ogre::StringConverter::toString( i ), surfaces[ i ].MakeGraph(), surfaces[ i ].GetLightingScript(), true ) );
            const Float32 none3[ 3 ] = { 0.0f, 0.0f, 0.0f };
            CModelSurface coat( "clearCoat", base, 0.0f, 0.5f, none3, 1.0f, 1.0f );
            coat.SetClearCoat( 1.0f, 0.2f );
            ASSERT_TRUE( AddGraphMaterial( "PS/RectCoat", coat.MakeGraph(), "    gucef_lighting clearCoat", true ) );

            const Ogre::Vector3 positions[ 4 ] = { Ogre::Vector3( -6.0f, 3.0f, 0.0f ), Ogre::Vector3( 0.0f, 3.0f, 0.0f ),
                                                   Ogre::Vector3( 6.0f, 3.0f, 0.0f ), Ogre::Vector3( 0.0f, -3.0f, 0.0f ) };
            for ( UInt32 pass=0; pass<2; ++pass )
            {
                // pass 0: the light in front of the quads; pass 1: the same light behind them, facing away
                CPixelScene scene( ( Ogre::String( "pluginglueOGRE_TestApp/PixelStageRect" ) + Ogre::StringConverter::toString( pass ) ).c_str() );
                const Ogre::Vector3 lightPosition = 0 == pass ? Ogre::Vector3( 1.0f, 0.5f, 5.0f ) : Ogre::Vector3( 1.0f, 0.5f, -5.0f );
                const Ogre::Vector3 target = 0 == pass ? Ogre::Vector3( 0.0f, 0.0f, 0.0f ) : Ogre::Vector3( 0.0f, 0.0f, -10.0f );
                Ogre::Light* light = scene.AddRectLight( lightPosition, target, 5.0f, 3.0f );
                Ogre::Entity* quads[ 4 ];
                for ( UInt32 i=0; i<3; ++i )
                    quads[ i ] = scene.AddEntity( "PS/Rect" + Ogre::StringConverter::toString( i ), positions[ i ] );
                quads[ 3 ] = scene.AddEntity( "PS/RectCoat", positions[ 3 ] );
                scene.Draw();
                for ( UInt32 i=0; i<3; ++i )
                {
                    UInt32 checked = 0;
                    Float32 brightest = 0.0f;
                    const Float32 difference = DifferenceFromRectLight( scene, *quads[ i ], base, f0, roughnesses[ i ], *light, checked, brightest );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: PS/Rect" << i << " light " << ( 0 == pass ? "in front" : "behind" )
                        << ": largest difference from the CPU reference " << difference << " / 255 over " << checked << " pixels, brightest reference " << brightest );
                    if ( difference > RectTolerance )
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: the pixel program of PS/Rect" << i << ":\n" << GeneratedPixelProgram( "PS/Rect" + Ogre::StringConverter::toString( i ) ) );
                    ASSERT_TRUE( difference <= RectTolerance && checked > 150 );
                    ASSERT_TRUE( 0 != pass || brightest > 40.0f );
                    ASSERT_TRUE( 0 == pass || brightest < 1.0f );
                }
                // the coat has no rect light term: black, not lit as a point light
                Int32 cx = 0, cy = 0;
                scene.Project( positions[ 3 ], cx, cy );
                for ( UInt32 c=0; c<3; ++c )
                    ASSERT_TRUE( 0 == scene.GetPixel( cx, cy )[ c ] );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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
TestRectAreaLightOverhead( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefPbrLighting rect lights: a 40 x 40 rect light 3 above a quad gives the diffuse radiance albedo x 0.983 of the analytic form factor and the CPU reference of every roughness" )
        try
        {
            const Float32 base[ 3 ] = { 0.6f, 0.5f, 0.4f };
            const Float32 none[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const Float32 roughnesses[ 3 ] = { 0.9f, 0.5f, 0.25f };
            const Float32 f0[ 3 ] = { 0.04f, 0.04f, 0.04f };
            for ( UInt32 i=0; i<3; ++i )
            {
                CModelSurface surface( "defaultLit", base, 0.0f, roughnesses[ i ], none, 1.0f, 1.0f );
                ASSERT_TRUE( AddGraphMaterial( "PS/RectOverhead" + Ogre::StringConverter::toString( i ), surface.MakeGraph(), surface.GetLightingScript(), true ) );
            }
            const Ogre::Vector3 positions[ 3 ] = { Ogre::Vector3( -6.0f, 0.0f, 0.0f ), Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3( 6.0f, 0.0f, 0.0f ) };
            CPixelScene scene( "pluginglueOGRE_TestApp/PixelStageRectOverhead" );
            Ogre::Light* light = scene.AddRectLight( Ogre::Vector3( 0.0f, 0.0f, 3.0f ), Ogre::Vector3( 0.0f, 0.0f, 0.0f ), 40.0f, 40.0f );
            Ogre::Entity* quads[ 3 ];
            for ( UInt32 i=0; i<3; ++i )
                quads[ i ] = scene.AddEntity( "PS/RectOverhead" + Ogre::StringConverter::toString( i ), positions[ i ] );
            scene.Draw();
            for ( UInt32 i=0; i<3; ++i )
            {
                UInt32 checked = 0;
                Float32 brightest = 0.0f;
                const Float32 difference = DifferenceFromRectLight( scene, *quads[ i ], base, f0, roughnesses[ i ], *light, checked, brightest );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: PS/RectOverhead" << i << ": largest difference from the CPU reference " << difference
                    << " / 255 over " << checked << " pixels, brightest reference " << brightest );
                ASSERT_TRUE( difference <= RectTolerance && checked > 150 );
            }
            // the quad under the centre of the light: the form factor of a rect seen from the point on its axis
            //   F = 2 / pi ( A / sqrt( 1 + A^2 ) atan( B / sqrt( 1 + A^2 ) ) + B / sqrt( 1 + B^2 ) atan( A / sqrt( 1 + B^2 ) ) ), A = B = 20 / 3
            const Float32 a = 20.0f / 3.0f;
            const Float32 root = sqrtf( 1.0f + a * a );
            const Float32 form = 2.0f / 3.14159265f * 2.0f * ( a / root ) * atanf( a / root );
            Int32 cx = 0, cy = 0;
            scene.Project( positions[ 1 ], cx, cy );
            for ( UInt32 c=0; c<3; ++c )
            {
                // the specular term (f0 0.04 and a radiance of 1) adds at most 0.05 to the linear value
                const Float32 linear = base[ c ] * form;
                const Float32 low = 255.0f * powf( linear, 1.0f / 2.2f ) - 2.0f;
                const Float32 high = 255.0f * powf( linear + 0.06f, 1.0f / 2.2f ) + 2.0f;
                const Float32 gpu = (Float32) scene.GetPixel( cx, cy )[ c ];
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: PS/RectOverhead1 centre channel " << c << ": GPU " << gpu << ", analytic diffuse " << low + 2.0f << " .. with the specular " << high - 2.0f );
                ASSERT_TRUE( gpu >= low && gpu <= high );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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
TestRectAreaLightGlossy( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefPbrLighting rect lights: metal quads of three roughnesses, seen in the mirror direction of a rect light, draw the specular term of the CPU reference, which is the larger part of the pixel" )
        try
        {
            const Float32 base[ 3 ] = { 0.9f, 0.8f, 0.5f };
            const Float32 none[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const Float32 noDiffuse[ 3 ] = { 0.0f, 0.0f, 0.0f };
            const Float32 roughnesses[ 3 ] = { 0.3f, 0.5f, 0.8f };
            for ( UInt32 i=0; i<3; ++i )
            {
                CModelSurface surface( "defaultLit", base, 1.0f, roughnesses[ i ], none, 1.0f, 1.0f );
                ASSERT_TRUE( AddGraphMaterial( "PS/RectGlossy" + Ogre::StringConverter::toString( i ), surface.MakeGraph(), surface.GetLightingScript(), true ) );
            }
            const Ogre::Vector3 positions[ 3 ] = { Ogre::Vector3( -3.0f, 0.0f, 0.0f ), Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3( 3.0f, 0.0f, 0.0f ) };
            CPixelScene scene( "pluginglueOGRE_TestApp/PixelStageRectGlossy" );
            Ogre::Light* light = scene.AddRectLight( Ogre::Vector3( 0.0f, 0.0f, 3.0f ), Ogre::Vector3( 0.0f, 0.0f, 0.0f ), 8.0f, 8.0f );
            Ogre::Entity* quads[ 3 ];
            for ( UInt32 i=0; i<3; ++i )
                quads[ i ] = scene.AddEntity( "PS/RectGlossy" + Ogre::StringConverter::toString( i ), positions[ i ] );
            scene.Draw();
            for ( UInt32 i=0; i<3; ++i )
            {
                UInt32 checked = 0;
                Float32 brightest = 0.0f;
                const Float32 difference = DifferenceFromRectLight( scene, *quads[ i ], noDiffuse, base, roughnesses[ i ], *light, checked, brightest );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphPixelStage tests: PS/RectGlossy" << i << ": largest difference from the CPU reference " << difference
                    << " / 255 over " << checked << " pixels, brightest reference " << brightest );
                ASSERT_TRUE( difference <= RectTolerance && checked > 150 && brightest > 100.0f );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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
PerformMaterialGraphPixelStageTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.MaterialGraphPixelStage" );

    TestPixelCompilerWithoutGpu();
    TestLightProfileLibrary();

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "MaterialGraphPixelStage: the Ogre systems with the OpenGL 3+ render system, a headless window, the shader generator, the test textures and the json codec" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphPixelStage tests: " << e.getFullDescription() );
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
        TestBufferViews();
        TestPlainValueTracks();
        TestReplacedMaterials();
        TestTwoSidedLighting();
        TestPixelInputsAndNoise();
        TestSceneInputs();
        TestMaskedDiscard();
        TestLighting();
        TestShadingModels();
        TestClearCoatAndProfile();
        TestAnisotropyAndNormalScale();
        TestLightProfiles();
        TestInstancedColourAndOffset();
        TestRectAreaLights();
        TestRectAreaLightOverhead();
        TestRectAreaLightGlossy();
    }
    TearDownOgre();
}

/*-------------------------------------------------------------------------*/
