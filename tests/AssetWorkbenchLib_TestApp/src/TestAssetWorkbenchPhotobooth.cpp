/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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
#include <stdlib.h>
#include <string.h>

#include <Ogre.h>
#include <OgreShaderGenerator.h>

#ifndef GUCEF_TESTFW_H
#include "gucef_test_framework.h"
#define GUCEF_TESTFW_H
#endif /* GUCEF_TESTFW_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CCHANNELOPERATIONS_H
#include "gucefIMAGE_CChannelOperations.h"
#define GUCEF_IMAGE_CCHANNELOPERATIONS_H
#endif /* GUCEF_IMAGE_CCHANNELOPERATIONS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#include "gucefIMAGE_CPixelMapChannelAccess.h"
#define GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#endif /* GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#include "gucefIMAGE_CMipChainGenerator.h"
#define GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#endif /* GUCEF_IMAGE_CMIPCHAINGENERATOR_H ? */

#ifndef GUCEF_IMAGE_CMIPLEVELFILESET_H
#include "gucefIMAGE_CMipLevelFileSet.h"
#define GUCEF_IMAGE_CMIPLEVELFILESET_H
#endif /* GUCEF_IMAGE_CMIPLEVELFILESET_H ? */

#ifndef GUCEF_IMAGE_CIMIPLEVELFILEPROVIDER_H
#include "gucefIMAGE_CIMipLevelFileProvider.h"
#define GUCEF_IMAGE_CIMIPLEVELFILEPROVIDER_H
#endif /* GUCEF_IMAGE_CIMIPLEVELFILEPROVIDER_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#ifndef GUCEF_IMAGE_CDDSIMAGECODEC_H
#include "gucefIMAGE_CDdsImageCodec.h"
#define GUCEF_IMAGE_CDDSIMAGECODEC_H
#endif /* GUCEF_IMAGE_CDDSIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CKTX2IMAGECODEC_H
#include "gucefIMAGE_CKtx2ImageCodec.h"
#define GUCEF_IMAGE_CKTX2IMAGECODEC_H
#endif /* GUCEF_IMAGE_CKTX2IMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CGUPIMGIMAGECODEC_H
#include "gucefIMAGE_CGupImgImageCodec.h"
#define GUCEF_IMAGE_CGUPIMGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CGUPIMGIMAGECODEC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "AssetWorkbenchLib.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchPhotobooth.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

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

const char* const PhotoGroup = "AssetWorkbenchPhotobooth";
const UInt32 AlphaStageSize = 64;
const UInt32 GoldenStageSize = 128;

/** The colour of the vertices of the particle quads: straight colour (0.8, 0.4, 0.2) with alpha 0.5 */
const Float32 ParticleColour[ 4 ] = { 0.8f, 0.4f, 0.2f, 0.5f };
/** The same colour premultiplied, for the premultiplied blend whose contract is premultiplied source colour */
const Float32 PremultipliedColour[ 4 ] = { 0.4f, 0.2f, 0.1f, 0.5f };

/** What the coverage of a kind is expected to be, beside a number from 0 to 255 */
const Int32 CoveragePerChannel = -1;        /**< modulate: per channel 255 - colour, F = 0 */
const Int32 CoverageClipsOverWhite = -2;    /**< additive: 8 bit over white saturates, the 8 bit matte cannot give a = 0 */

/** A kind of pass the cooker writes, as a material script in the form the cooker gives it */
struct SAlphaKind
{
    const char* name;               /**< the name of the kind */
    const char* material;           /**< the name of the material */
    const char* passLines;          /**< the lines of the pass */
    Int32 quad;                     /**< 0: lit quad, 1: quad with the particle colour, 2: quad with the premultiplied colour */
    Int32 expectedRtAlpha;          /**< the expected render texture alpha over a clear of (0,0,0,0) */
    Int32 expectedCoverage;         /**< the coverage an 8 bit difference matte gives, or CoveragePerChannel / CoverageClipsOverWhite */
    Int32 exactCoverage;            /**< the coverage of the kind, which a float matte must give; CoveragePerChannel for modulate */
};

const SAlphaKind AlphaKinds[] =
{
    // a mesh material without alpha mode: lit, diffuse alpha 1
    { "opaque", "PB0/Opaque",
      "diffuse 0.8 0.6 0.4 1\n specular 0.5 0 0 1 0\n rtshader_system\n {\n lighting_stage metal_roughness\n }\n",
      0, 255, 255, 255 },
    // the same with a base colour texture whose alpha is 0.3 (data in alpha, the material is opaque)
    { "opaque, texture alpha 0.3", "PB0/OpaqueTextureAlpha",
      "diffuse 1 1 1 1\n specular 0.5 0 0 1 0\n texture_unit BaseColour\n {\n texture PB0Alpha30 gamma\n }\n rtshader_system\n {\n lighting_stage metal_roughness\n }\n",
      0, 77, 255, 255 },
    // ALPHAMODE_MASK, cutoff 0.5, texel alpha 0.8
    { "alpha_rejection greater_equal 128, texel alpha 0.8", "PB0/AlphaRejection",
      "diffuse 1 1 1 1\n specular 0.5 0 0 1 0\n alpha_rejection greater_equal 128\n texture_unit BaseColour\n {\n texture PB0Alpha80 gamma\n }\n rtshader_system\n {\n lighting_stage metal_roughness\n }\n",
      0, 204, 255, 255 },
    // ALPHAMODE_BLEND, diffuse alpha 0.5: alpha 0.5 * 0.5 over a clear of 0
    { "scene_blend alpha_blend, alpha 0.5", "PB0/AlphaBlend",
      "diffuse 0.8 0.6 0.4 0.5\n specular 0.5 0 0 1 0\n scene_blend alpha_blend\n depth_write off\n rtshader_system\n {\n lighting_stage metal_roughness\n }\n",
      0, 64, 128, 128 },
    // the particle materials: unlit, the colour of the vertices
    { "particles src_alpha one, alpha 0.5", "PB0/ParticleAdditive",
      "lighting off\n diffuse vertexcolour\n scene_blend src_alpha one\n depth_write off\n cull_hardware none\n",
      1, 64, CoverageClipsOverWhite, 0 },
    { "particles one one_minus_src_alpha, alpha 0.5", "PB0/ParticlePremultiplied",
      "lighting off\n diffuse vertexcolour\n scene_blend one one_minus_src_alpha\n depth_write off\n cull_hardware none\n",
      2, 128, 128, 128 },
    { "particles modulate, alpha 0.5", "PB0/ParticleModulate",
      "lighting off\n diffuse vertexcolour\n scene_blend modulate\n depth_write off\n cull_hardware none\n",
      1, 0, CoveragePerChannel, CoveragePerChannel }
};
const UInt32 AlphaKindCount = sizeof( AlphaKinds ) / sizeof( AlphaKinds[ 0 ] );

bool
HaveWindow( void )
{
    return !GetMainTestWindow().IsNULL();
}

Int32
AbsDiff( Int32 a, Int32 b )
{
    return a > b ? a - b : b - a;
}

Int32
ToByte( Float32 value )
{
    return (Int32) ( value * 255.0f + 0.5f );
}

CORE::CString
RendererKey( void )
{
    CORE::CString mode = "none";
    switch ( GetTestWindowMode() )
    {
        case TESTWINDOWMODE_OFFSCREEN:  mode = "offscreen"; break;
        case TESTWINDOWMODE_X11:        mode = "x11"; break;
        case TESTWINDOWMODE_WIN32:      mode = "win32"; break;
        default:                        break;
    }
    return GetTestRenderer() + "_" + mode;
}

/** The name of the render system Ogre draws with, for the table in the log */
CORE::CString
RenderSystemName( void )
{
    Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
    return GUCEF_NULL != renderSystem ? CORE::CString( renderSystem->getName().c_str() ) : CORE::CString( "none" );
}

void
EnsureGroup( void )
{
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    if ( !groups.resourceGroupExists( PhotoGroup ) )
        groups.createResourceGroup( PhotoGroup );
}

void
DestroyGroup( void )
{
    if ( GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr() && Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( PhotoGroup ) )
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( PhotoGroup );
}

/** A 4x4 texture of one colour (sRGB colour, linear alpha), as the cooker's base colour textures are */
void
MakeUniformTexture( const char* name, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
{
    Ogre::TextureManager& textures = Ogre::TextureManager::getSingleton();
    if ( textures.resourceExists( name, PhotoGroup ) )
        return;
    Ogre::Image image;
    image.create( Ogre::PF_BYTE_RGBA, 4, 4 );
    UInt8* data = image.getData();
    for ( UInt32 i=0; i<16; ++i )
    {
        data[ i*4 ] = r;
        data[ i*4+1 ] = g;
        data[ i*4+2 ] = b;
        data[ i*4+3 ] = a;
    }
    textures.loadImage( name, PhotoGroup, image, Ogre::TEX_TYPE_2D, 0, 1.0f, false, Ogre::PF_UNKNOWN, true );
}

/** Parses the material scripts of the kinds, in the form the cooker writes them */
void
MakeAlphaMaterials( void )
{
    MakeUniformTexture( "PB0Alpha30", 200, 150, 100, 77 );
    MakeUniformTexture( "PB0Alpha80", 200, 150, 100, 204 );
    CORE::CString script;
    for ( UInt32 i=0; i<AlphaKindCount; ++i )
    {
        if ( Ogre::MaterialManager::getSingleton().resourceExists( AlphaKinds[ i ].material, PhotoGroup ) )
            continue;
        script += CORE::CString( "material \"" ) + AlphaKinds[ i ].material + "\"\n{\n technique\n {\n pass\n {\n " + AlphaKinds[ i ].passLines + " }\n }\n}\n";
    }
    if ( script.IsNULLOrEmpty() )
        return;
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( "PB0.material", const_cast< char* >( script.C_String() ), script.ByteSize() - 1, false, true ) );
    Ogre::MaterialManager::getSingleton().parseScript( stream, PhotoGroup );
}

/** A quad from -1 to 1 in the plane z = 0 facing +z, with normals and texture coordinates, and with vertex colours when asked */
Ogre::MeshPtr
MakeQuad( CWorkbenchStage& stage, const char* name, const Float32* vertexColour )
{
    Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
    if ( meshes.resourceExists( name, PhotoGroup ) )
        return meshes.getByName( name, PhotoGroup );
    Ogre::SceneManager* sceneManager = stage.GetSceneManager();
    Ogre::ManualObject* quad = sceneManager->createManualObject( "PB0QuadMaker" );
    quad->begin( "BaseWhiteNoLighting", Ogre::RenderOperation::OT_TRIANGLE_LIST, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
    const float xs[ 4 ] = { -1.0f, 1.0f, 1.0f, -1.0f };
    const float ys[ 4 ] = { -1.0f, -1.0f, 1.0f, 1.0f };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad->position( xs[ i ], ys[ i ], 0.0f );
        quad->normal( 0.0f, 0.0f, 1.0f );
        quad->textureCoord( 0.5f * ( xs[ i ] + 1.0f ), 0.5f * ( 1.0f - ys[ i ] ) );
        if ( GUCEF_NULL != vertexColour )
            quad->colour( vertexColour[ 0 ], vertexColour[ 1 ], vertexColour[ 2 ], vertexColour[ 3 ] );
    }
    quad->quad( 0, 1, 2, 3 );
    quad->end();
    Ogre::MeshPtr mesh = quad->convertToMesh( name, PhotoGroup );
    sceneManager->destroyManualObject( quad );
    return mesh;
}

/** A sphere of radius 1 with normals, for the pictures of the light presets; with vertex colours when asked */
Ogre::MeshPtr
MakeSphere( CWorkbenchStage& stage, const char* name, const char* materialName, const Float32* vertexColour = GUCEF_NULL )
{
    Ogre::SceneManager* sceneManager = stage.GetSceneManager();
    Ogre::ManualObject* sphere = sceneManager->createManualObject( "PB0SphereMaker" );
    sphere->begin( materialName, Ogre::RenderOperation::OT_TRIANGLE_LIST, PhotoGroup );
    const UInt32 rings = 24;
    const UInt32 segments = 48;
    const Float32 pi = 3.14159265358979f;
    for ( UInt32 r=0; r<=rings; ++r )
    {
        const Float32 theta = pi * (Float32) r / (Float32) rings;
        for ( UInt32 s=0; s<=segments; ++s )
        {
            const Float32 phi = 2.0f * pi * (Float32) s / (Float32) segments;
            const Float32 x = sinf( theta ) * cosf( phi );
            const Float32 y = cosf( theta );
            const Float32 z = sinf( theta ) * sinf( phi );
            sphere->position( x, y, z );
            sphere->normal( x, y, z );
            if ( GUCEF_NULL != vertexColour )
                sphere->colour( vertexColour[ 0 ], vertexColour[ 1 ], vertexColour[ 2 ], vertexColour[ 3 ] );
        }
    }
    for ( UInt32 r=0; r<rings; ++r )
    {
        for ( UInt32 s=0; s<segments; ++s )
        {
            const UInt32 a = r * ( segments + 1 ) + s;
            const UInt32 b = a + segments + 1;
            sphere->triangle( a, a + 1, b );
            sphere->triangle( a + 1, b + 1, b );
        }
    }
    sphere->end();
    Ogre::MeshPtr mesh = sphere->convertToMesh( name, PhotoGroup );
    sceneManager->destroyManualObject( sphere );
    return mesh;
}

/** The clear colour of every viewport of the stage, alpha included (the stage itself always clears with alpha 1) */
void
SetClearColour( CWorkbenchStage& stage, Float32 r, Float32 g, Float32 b, Float32 a )
{
    Ogre::RenderTarget* target = stage.GetRenderTexture()->getBuffer()->getRenderTarget();
    for ( unsigned short i=0; i<target->getNumViewports(); ++i )
        target->getViewport( i )->setBackgroundColour( Ogre::ColourValue( r, g, b, a ) );
}

/** Renders the stage with the clear colour and reads the pixel at the centre and in the corner */
bool
RenderWithClear( CAssetCapture& capture, Float32 r, Float32 g, Float32 b, Float32 a, UInt8 centre[ 4 ], UInt8 corner[ 4 ] )
{
    SetClearColour( capture.GetStage(), r, g, b, a );
    IMAGE::TPixelMapPtr pixels;
    if ( !capture.RenderStage( pixels ) || pixels.IsNULL() )
        return false;
    GetPixel( pixels, (Int32) AlphaStageSize / 2, (Int32) AlphaStageSize / 2, centre );
    GetPixel( pixels, 1, 1, corner );
    return true;
}

/** Puts the stage in front of the quad: the quad covers the centre, the corners are the clear colour */
void
FrameQuad( CWorkbenchStage& stage )
{
    stage.SetGridVisible( false );
    stage.SetAxesVisible( false );
    COrbitController controller;
    controller.SetAspectRatio( 1.0f );
    controller.SetBounds( COrbitController::SVector3(), 1.0f );
    controller.ApplyPreset( COrbitController::VIEWPRESET_FRONT );
    stage.ApplyController( controller );
}

/** The quad of the kind with its material on the content node of the stage */
Ogre::Entity*
AttachKind( CWorkbenchStage& stage, const SAlphaKind& kind )
{
    Ogre::MeshPtr mesh;
    if ( 1 == kind.quad )
        mesh = MakeQuad( stage, "PB0QuadColoured", ParticleColour );
    else
    if ( 2 == kind.quad )
        mesh = MakeQuad( stage, "PB0QuadPremultiplied", PremultipliedColour );
    else
        mesh = MakeQuad( stage, "PB0QuadLit", GUCEF_NULL );
    Ogre::Entity* entity = stage.GetSceneManager()->createEntity( mesh );
    entity->setMaterialName( kind.material, PhotoGroup );
    stage.GetContentNode()->attachObject( entity );
    return entity;
}

void
DetachKind( CWorkbenchStage& stage, Ogre::Entity* entity )
{
    stage.GetContentNode()->detachObject( entity );
    stage.GetSceneManager()->destroyEntity( entity );
}

/**
 *  The difference matte of the centre pixel of a kind, in units where 'one' is white: per channel coverage 1 - ( C1 - C0 ),
 *  averaged, and the check of the coverage against the expectation, of F against the colour of the quad and of
 *  F + (1 - a) * B against the render over grey (per channel coverage, within 2 LSB). 'lsb' is one 8 bit step in those units.
 */
bool
CheckMatte( const SAlphaKind& kind, Int32 expected, Float32 one, const Float32* c0, const Float32* c1, const Float32* cg, const Float32* bg, Float32 lsb,
            Int32& coverage, Int32& largestComposite )
{
    Float32 channelCoverage[ 3 ];
    Float32 sum = 0.0f, lowest = 1.0f, highest = 0.0f;
    for ( UInt32 c=0; c<3; ++c )
    {
        channelCoverage[ c ] = 1.0f - ( c1[ c ] - c0[ c ] ) / one;
        sum += channelCoverage[ c ];
        lowest = channelCoverage[ c ] < lowest ? channelCoverage[ c ] : lowest;
        highest = channelCoverage[ c ] > highest ? channelCoverage[ c ] : highest;
    }
    Float32 average = sum / 3.0f;
    average = average < 0.0f ? 0.0f : ( average > 1.0f ? 1.0f : average );
    coverage = ToByte( average );

    // the composite over the grey that was cleared with
    largestComposite = 0;
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float32 composite = c0[ c ] + ( 1.0f - channelCoverage[ c ] ) * bg[ c ];
        const Int32 d = (Int32) ( fabsf( composite - cg[ c ] ) / ( one / 255.0f ) + 0.5f );
        largestComposite = d > largestComposite ? d : largestComposite;
    }

    const Float32 tolerance = 1.0f / 255.0f + 0.5f * lsb;
    const Float32* colour = 1 == kind.quad ? ParticleColour : ( 2 == kind.quad ? PremultipliedColour : GUCEF_NULL );
    bool ok = true;
    if ( CoveragePerChannel == expected )
    {
        // modulate transmits colour: per channel 1 - colour, F = 0
        for ( UInt32 c=0; c<3; ++c )
            ok = ok && fabsf( channelCoverage[ c ] - ( 1.0f - colour[ c ] ) ) <= tolerance && c0[ c ] / one <= tolerance;
        return ok && largestComposite <= 2;
    }
    if ( CoverageClipsOverWhite == expected )
    {
        // additive over white saturates: C1 is white, the matte holds F where a = 0 is right, and the composite is wrong
        for ( UInt32 c=0; c<3; ++c )
            ok = ok && c1[ c ] / one >= 1.0f - tolerance && fabsf( c0[ c ] / one - colour[ 3 ] * colour[ c ] ) <= tolerance;
        return ok && largestComposite > 2;
    }
    // a grey coverage: the channels agree, the average is the coverage of the kind and the composite is right
    ok = highest - lowest <= 2.0f * tolerance && fabsf( average - (Float32) expected / 255.0f ) <= tolerance && largestComposite <= 2;
    if ( GUCEF_NULL != colour )
    {
        // F is the premultiplied colour: as * Cs for additive, Cs for the premultiplied blend
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32 f = 0 == expected ? colour[ 3 ] * colour[ c ] : colour[ c ];
            ok = ok && fabsf( c0[ c ] / one - f ) <= tolerance;
        }
    }
    return ok;
}

/** Draws in the frames of the main window: the stage (whose listener turns the lights) and the target of the test, after it */
class CTargetFrameListener : public Ogre::FrameListener
{
    public:

    CTargetFrameListener( CWorkbenchStage& stage, Ogre::RenderTarget* target ) : m_stage( stage ), m_target( target ), m_rendered( false ) {}

    virtual bool frameStarted( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_rendered = m_stage.Render();
        if ( m_rendered )
            m_target->update();
        return true;
    }

    bool WasRendered( void ) const { return m_rendered; }

    private:

    CWorkbenchStage& m_stage;
    Ogre::RenderTarget* m_target;
    bool m_rendered;
};

/** A half float render texture of the size of the stage, seen through the camera of the stage */
class CFloatTarget
{
    public:

    explicit CFloatTarget( CWorkbenchStage& stage )
        : m_stage( stage )
        , m_target( GUCEF_NULL )
        , m_viewport( GUCEF_NULL )
    {
        m_texture = Ogre::TextureManager::getSingleton().createManual( "PB0FloatTarget", PhotoGroup, Ogre::TEX_TYPE_2D, stage.GetWidth(), stage.GetHeight(),
                                                                       0, Ogre::PF_FLOAT16_RGBA, Ogre::TU_RENDERTARGET );
        m_target = m_texture->getBuffer()->getRenderTarget();
        m_target->setAutoUpdated( false );
        m_viewport = m_target->addViewport( stage.GetCamera() );
        m_viewport->setClearEveryFrame( true );
        m_viewport->setOverlaysEnabled( false );
        Ogre::Viewport* stageViewport = stage.GetRenderTexture()->getBuffer()->getRenderTarget()->getViewport( 0 );
        m_viewport->setMaterialScheme( stageViewport->getMaterialScheme() );
        m_viewport->setVisibilityMask( stageViewport->getVisibilityMask() );
    }

    ~CFloatTarget()
    {
        if ( GUCEF_NULL != m_target )
            m_target->removeAllViewports();
        if ( m_texture )
            Ogre::TextureManager::getSingleton().remove( m_texture );
    }

    bool IsValid( void ) const { return GUCEF_NULL != m_viewport && m_texture->getFormat() == Ogre::PF_FLOAT16_RGBA; }

    /** Draws over a grey clear of the value (alpha 1) and reads the centre and the corner as floats */
    bool Render( CAssetCapture& capture, Float32 grey, Float32 centre[ 4 ], Float32 corner[ 4 ] )
    {
        m_viewport->setBackgroundColour( Ogre::ColourValue( grey, grey, grey, 1.0f ) );
        SetClearColour( m_stage, grey, grey, grey, 1.0f );
        CTargetFrameListener listener( m_stage, m_target );
        Ogre::Root::getSingleton().addFrameListener( &listener );
        bool framed = false;
        try
        {
            framed = AsOgreWindow( GetMainTestWindow() )->RenderFrame();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        }
        Ogre::Root::getSingleton().removeFrameListener( &listener );
        if ( !framed || !listener.WasRendered() )
            return false;

        const UInt32 width = m_stage.GetWidth();
        const UInt32 height = m_stage.GetHeight();
        CORE::CDynamicBuffer halfs( width * height * 8, true );
        CORE::CDynamicBuffer floats( width * height * 16, true );
        Ogre::PixelBox halfBox( width, height, 1, Ogre::PF_FLOAT16_RGBA, halfs.GetBufferPtr() );
        Ogre::PixelBox floatBox( width, height, 1, Ogre::PF_FLOAT32_RGBA, floats.GetBufferPtr() );
        m_target->copyContentsToMemory( Ogre::Box( 0, 0, width, height ), halfBox );
        Ogre::PixelUtil::bulkPixelConversion( halfBox, floatBox );
        const Float32* data = static_cast< const Float32* >( floats.GetConstBufferPtr() );
        const UInt32 middle = ( ( height / 2 ) * width + width / 2 ) * 4;
        const UInt32 edge = ( 1 * width + 1 ) * 4;
        for ( UInt32 c=0; c<4; ++c )
        {
            centre[ c ] = data[ middle + c ];
            corner[ c ] = data[ edge + c ];
        }
        return true;
    }

    private:

    CWorkbenchStage& m_stage;
    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_target;
    Ogre::Viewport* m_viewport;
};

CORE::CString
GoldenDir( void )
{
    const char* dir = ::getenv( "GUCEF_TEST_GOLDEN_DIR" );
    if ( GUCEF_NULL != dir && '\0' != dir[ 0 ] )
        return dir;
    const char* home = ::getenv( "HOME" );
    CORE::CString path = GUCEF_NULL != home ? CORE::CString( home ) : CORE::CString( "." );
    return CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( path, "AssetTests" ), "workbench" ), "golden" ), "lightpresets" );
}

/**
 *  Compares the picture with the golden raw RGBA file of the name; a golden file that is not there is made from the picture
 *  (with a PNG beside it for the eyes), when 'makeMissing' says so. Gives false on a difference and logs how many pixels differ
 *  and by how much, and for a missing golden file that is not made.
 */
bool
CheckGoldenPicture( const IMAGE::TPixelMapPtr& pixels, const CORE::CString& name, bool& created, bool makeMissing = true )
{
    created = false;
    const CORE::CString dir = GoldenDir();
    const CORE::CString rawPath = CORE::CombinePath( dir, name + ".rgba" );
    const UInt32 byteCount = pixels->GetPixelCount() * pixels->GetSizeOfPixelInBytes();
    if ( !CORE::FileExists( rawPath ) )
    {
        if ( !makeMissing )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: There is no golden picture " << rawPath );
            return false;
        }
        CORE::CreateDirs( dir );
        CORE::CDynamicBuffer data;
        data.CopyFrom( byteCount, pixels->GetDataPtr() );
        if ( !data.WriteContentToFile( rawPath, 0, true ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: The golden picture " << rawPath << " cannot be written" );
            return false;
        }
        CORE::CString problem;
        IMAGE::CPngImageCodec::WritePixelMapToFile( *pixels, CORE::CombinePath( dir, name + ".png" ), problem );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth: Golden picture created: " << rawPath );
        created = true;
        return true;
    }
    CORE::CDynamicBuffer golden;
    if ( !golden.LoadContentFromFile( rawPath ) || golden.GetDataSize() != byteCount )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: The golden picture " << rawPath << " cannot be read or has another size" );
        return false;
    }
    const UInt8* expected = static_cast< const UInt8* >( golden.GetConstBufferPtr() );
    const UInt8* actual = static_cast< const UInt8* >( pixels->GetDataPtr() );
    UInt32 differing = 0;
    Int32 largest = 0;
    for ( UInt32 i=0; i<byteCount; ++i )
    {
        const Int32 d = AbsDiff( expected[ i ], actual[ i ] );
        if ( d > 0 )
            ++differing;
        if ( d > largest )
            largest = d;
    }
    if ( differing > 0 )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << name << " differs from the golden picture " << rawPath << " in " << differing << " channel values, at most " << largest );
    return 0 == differing;
}

const char* const PresetFileNames[ CWorkbenchStage::LIGHTPRESET_COUNT ] = { "studio", "three_point", "flat", "dim" };

/** The scene of the golden pictures: a lit grey sphere seen from the three quarter view, without grid and axes; NULL when it cannot be made */
Ogre::Entity*
SetUpLitSphere( CWorkbenchStage& stage, COrbitController& controller )
{
    stage.SetGridVisible( false );
    stage.SetAxesVisible( false );

    // ambient, diffuse and specular: every light parameter of a preset shows in the picture
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    if ( !materials.resourceExists( "PB0/LitGrey", PhotoGroup ) )
    {
        Ogre::MaterialPtr grey = materials.create( "PB0/LitGrey", PhotoGroup );
        Ogre::Pass* pass = grey->getTechnique( 0 )->getPass( 0 );
        pass->setLightingEnabled( true );
        pass->setAmbient( 0.8f, 0.8f, 0.8f );
        pass->setDiffuse( 0.8f, 0.8f, 0.8f, 1.0f );
        pass->setSpecular( 0.6f, 0.6f, 0.6f, 1.0f );
        pass->setShininess( 24.0f );
        pass->setCullingMode( Ogre::CULL_NONE );
    }
    Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
    Ogre::MeshPtr sphere = meshes.resourceExists( "PB0Sphere", PhotoGroup ) ? meshes.getByName( "PB0Sphere", PhotoGroup ) : MakeSphere( stage, "PB0Sphere", "PB0/LitGrey" );
    if ( !sphere )
        return GUCEF_NULL;
    Ogre::Entity* entity = stage.GetSceneManager()->createEntity( sphere );
    stage.GetContentNode()->attachObject( entity );

    controller.SetAspectRatio( 1.0f );
    controller.SetBounds( COrbitController::SVector3(), 1.0f );
    controller.ApplyPreset( COrbitController::VIEWPRESET_THREE_QUARTER );
    stage.ApplyController( controller );
    return entity;
}

void
RemoveEntity( CWorkbenchStage& stage, Ogre::Entity* entity )
{
    stage.GetContentNode()->detachObject( entity );
    stage.GetSceneManager()->destroyEntity( entity );
}

/** The mean difference per channel value of two pictures of the same size */
Float64
MeanDifference( const IMAGE::TPixelMapPtr& a, const IMAGE::TPixelMapPtr& b )
{
    const UInt32 byteCount = a->GetPixelCount() * a->GetSizeOfPixelInBytes();
    const UInt8* left = static_cast< const UInt8* >( a->GetDataPtr() );
    const UInt8* right = static_cast< const UInt8* >( b->GetDataPtr() );
    Float64 sum = 0.0;
    for ( UInt32 i=0; i<byteCount; ++i )
        sum += (Float64) AbsDiff( left[ i ], right[ i ] );
    return byteCount > 0 ? sum / (Float64) byteCount : 0.0;
}

/** A rig with lights of every type in both spaces, to disturb a stage and to be written and read back */
CStageLightRig
MakeBusyRig( void )
{
    CStageLightRig rig;
    rig.name = "Busy \xC3\xA9t\xC3\xA9";
    rig.ambient[ 0 ] = 0.1f;
    rig.ambient[ 1 ] = 0.123456789f;
    rig.ambient[ 2 ] = 1.0f / 3.0f;
    rig.shadows = true;
    rig.shadowMapSize = 4096;
    for ( UInt32 i=0; i<CStageLightRig::MaxLights; ++i )
    {
        SStageLight light;
        light.name = "Light " + CORE::UInt32ToString( i );
        light.type = static_cast< SStageLight::ELightType >( i % (UInt32) SStageLight::LIGHTTYPE_COUNT );
        light.space = 0 == ( i % 2 ) ? SStageLight::LIGHTSPACE_CAMERA : SStageLight::LIGHTSPACE_WORLD;
        light.enabled = 7 != i;
        light.azimuthDegrees = -170.0f + 47.3f * (Float32) i;
        light.elevationDegrees = -60.0f + 17.7f * (Float32) i;
        light.distance = 1.5f + 0.37f * (Float32) i;
        light.colour[ 0 ] = 1.0f / (Float32) ( i + 1 );
        light.colour[ 1 ] = 0.97f;
        light.colour[ 2 ] = 0.1f * (Float32) i;
        light.intensity = 0.1f + 0.2f * (Float32) i;
        light.specularFactor = 0.35f;
        light.range = 0 == ( i % 4 ) ? 0.0f : 7.5f;
        light.spotInnerDegrees = 20.0f + (Float32) i;
        light.spotOuterDegrees = 50.0f + (Float32) i;
        light.castShadows = 1 == ( i % 2 );
        rig.AddLight( light );
    }
    return rig;
}

/** Writes the tree as a JSON file of the work folder of the tests and reads it back */
bool
JsonRoundTrip( const CORE::CDataNode& written, CORE::CDataNode& read )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) || codec.IsNULL() )
        return false;
    const CORE::CString path = MakeCleanTestDir( "photobooth_json" ) + "/tree.json";
    return codec->StoreDataTree( &written, path ) && codec->BuildDataTree( &read, path );
}

bool
NearlyEqual( const Ogre::Vector3& a, const Ogre::Vector3& b, Float32 tolerance )
{
    return ( a - b ).length() <= tolerance;
}

}

/*-------------------------------------------------------------------------*/

static void
TestRenderTextureAlpha( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: over a clear of (0,0,0,0) the render texture alpha of each kind of cooked material matches the expected alpha of the kind within 1 LSB" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( AlphaStageSize ) );
        CWorkbenchStage& stage = capture.GetStage();
        FrameQuad( stage );
        MakeAlphaMaterials();

        const CORE::CString renderer = RenderSystemName();
        UInt32 mismatches = 0;
        for ( UInt32 i=0; i<AlphaKindCount; ++i )
        {
            const SAlphaKind& kind = AlphaKinds[ i ];
            Ogre::Entity* entity = AttachKind( stage, kind );
            UInt8 centre[ 4 ], corner[ 4 ];
            const bool rendered = RenderWithClear( capture, 0.0f, 0.0f, 0.0f, 0.0f, centre, corner );
            DetachKind( stage, entity );
            ASSERT_TRUE( rendered );

            const bool match = AbsDiff( centre[ 3 ], kind.expectedRtAlpha ) <= 1;
            const bool clearMatch = 0 == corner[ 3 ];
            if ( !match || !clearMatch )
                ++mismatches;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth RT alpha | " << renderer << " | " << RendererKey() << " | " << kind.name << " | rgba "
                       << (UInt32) centre[ 0 ] << " " << (UInt32) centre[ 1 ] << " " << (UInt32) centre[ 2 ] << " " << (UInt32) centre[ 3 ]
                       << " | expected alpha " << kind.expectedRtAlpha << " | clear alpha " << (UInt32) corner[ 3 ] << ( match && clearMatch ? " | ok" : " | MISMATCH" ) );
        }
        ASSERT_TRUE( 0 == mismatches );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDifferenceMatting( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the 8 bit difference matte (clear black and clear white, alpha 1) gives the coverage and the premultiplied colour of each kind and F + (1 - a) * B reproduces a render over grey, except additive light, which saturates over white" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( AlphaStageSize ) );
        CWorkbenchStage& stage = capture.GetStage();
        FrameQuad( stage );
        MakeAlphaMaterials();

        const CORE::CString renderer = RenderSystemName();
        UInt32 failures = 0;
        for ( UInt32 i=0; i<AlphaKindCount; ++i )
        {
            const SAlphaKind& kind = AlphaKinds[ i ];
            Ogre::Entity* entity = AttachKind( stage, kind );
            UInt8 c0[ 4 ], c1[ 4 ], cg[ 4 ], b0[ 4 ], b1[ 4 ], bg[ 4 ];
            const bool rendered = RenderWithClear( capture, 0.0f, 0.0f, 0.0f, 1.0f, c0, b0 ) &&
                                  RenderWithClear( capture, 1.0f, 1.0f, 1.0f, 1.0f, c1, b1 ) &&
                                  RenderWithClear( capture, 0.5f, 0.5f, 0.5f, 1.0f, cg, bg );
            DetachKind( stage, entity );
            ASSERT_TRUE( rendered );

            Float32 f0[ 3 ], f1[ 3 ], fg[ 3 ], bgf[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
            {
                f0[ c ] = (Float32) c0[ c ];
                f1[ c ] = (Float32) c1[ c ];
                fg[ c ] = (Float32) cg[ c ];
                bgf[ c ] = (Float32) bg[ c ];
            }
            Int32 coverage = 0;
            Int32 largestComposite = 0;
            const bool ok = CheckMatte( kind, kind.expectedCoverage, 255.0f, f0, f1, fg, bgf, 1.0f, coverage, largestComposite ) &&
                            b0[ 0 ] <= 1 && b0[ 1 ] <= 1 && b0[ 2 ] <= 1 && b1[ 0 ] >= 254 && b1[ 1 ] >= 254 && b1[ 2 ] >= 254;
            if ( !ok )
                ++failures;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth matte 8 bit | " << renderer << " | " << RendererKey() << " | " << kind.name
                       << " | C0 " << (UInt32) c0[ 0 ] << " " << (UInt32) c0[ 1 ] << " " << (UInt32) c0[ 2 ]
                       << " | C1 " << (UInt32) c1[ 0 ] << " " << (UInt32) c1[ 1 ] << " " << (UInt32) c1[ 2 ]
                       << " | coverage " << coverage << " | expected " << kind.expectedCoverage << " | composite over grey off by " << largestComposite << ( ok ? " | ok" : " | FAIL" ) );
        }
        ASSERT_TRUE( 0 == failures );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestFloatDifferenceMatting( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: into a half float render texture the difference matte is exact for every kind, additive light included (a = 0, F = as * Cs)" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( AlphaStageSize ) );
        CWorkbenchStage& stage = capture.GetStage();
        FrameQuad( stage );
        MakeAlphaMaterials();

        // a target of the test beside the one of the stage, drawn with the camera of the stage in the same frames
        CFloatTarget target( stage );
        ASSERT_TRUE( target.IsValid() );

        const CORE::CString renderer = RenderSystemName();
        UInt32 failures = 0;
        for ( UInt32 i=0; i<AlphaKindCount; ++i )
        {
            const SAlphaKind& kind = AlphaKinds[ i ];
            Ogre::Entity* entity = AttachKind( stage, kind );
            Float32 c0[ 4 ], c1[ 4 ], cg[ 4 ], b0[ 4 ], b1[ 4 ], bg[ 4 ];
            const bool rendered = target.Render( capture, 0.0f, c0, b0 ) && target.Render( capture, 1.0f, c1, b1 ) && target.Render( capture, 0.5f, cg, bg );
            DetachKind( stage, entity );
            ASSERT_TRUE( rendered );

            Int32 coverage = 0;
            Int32 largestComposite = 0;
            const bool ok = CheckMatte( kind, kind.exactCoverage, 1.0f, c0, c1, cg, bg, 1.0f / 255.0f, coverage, largestComposite ) &&
                            b0[ 0 ] < 0.002f && b1[ 0 ] > 0.998f && fabsf( bg[ 0 ] - 0.5f ) < 0.002f;
            if ( !ok )
                ++failures;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth matte float | " << renderer << " | " << RendererKey() << " | " << kind.name
                       << " | C0 " << c0[ 0 ] << " " << c0[ 1 ] << " " << c0[ 2 ] << " | C1 " << c1[ 0 ] << " " << c1[ 1 ] << " " << c1[ 2 ]
                       << " | coverage " << coverage << " | expected " << kind.exactCoverage << " | composite over grey off by " << largestComposite << " LSB" << ( ok ? " | ok" : " | FAIL" ) );
        }
        ASSERT_TRUE( 0 == failures );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLightPresetGoldens( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the four light presets draw a lit sphere deterministically and equal their golden pictures (made on the first run)" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( GoldenStageSize ) );
        CWorkbenchStage& stage = capture.GetStage();
        COrbitController controller;
        Ogre::Entity* entity = SetUpLitSphere( stage, controller );
        ASSERT_TRUE( GUCEF_NULL != entity );

        IMAGE::TPixelMapPtr pictures[ CWorkbenchStage::LIGHTPRESET_COUNT ];
        UInt32 failures = 0;
        UInt32 created = 0;
        for ( UInt32 p=0; p<(UInt32) CWorkbenchStage::LIGHTPRESET_COUNT; ++p )
        {
            stage.SetLightPreset( (CWorkbenchStage::ELightPreset) p );
            IMAGE::TPixelMapPtr again;
            ASSERT_TRUE( capture.RenderStage( pictures[ p ] ) && capture.RenderStage( again ) );
            const UInt32 byteCount = pictures[ p ]->GetPixelCount() * pictures[ p ]->GetSizeOfPixelInBytes();
            // the same state draws the same picture
            if ( 0 != memcmp( pictures[ p ]->GetDataPtr(), again->GetDataPtr(), byteCount ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: Two renders of the preset " << PresetFileNames[ p ] << " differ" );
                ++failures;
            }
            bool made = false;
            if ( !CheckGoldenPicture( pictures[ p ], RendererKey() + "_" + PresetFileNames[ p ], made ) )
                ++failures;
            if ( made )
                ++created;
            DumpPicture( pictures[ p ], "photobooth_preset_" + RendererKey() + "_" + PresetFileNames[ p ] );
        }
        stage.SetLightPreset( CWorkbenchStage::LIGHTPRESET_STUDIO );
        RemoveEntity( stage, entity );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth: Light preset goldens in " << GoldenDir() << ": " << created << " created, " << failures << " failures" );

        // the presets are told apart: no two pictures are the same
        for ( UInt32 a=0; a<(UInt32) CWorkbenchStage::LIGHTPRESET_COUNT; ++a )
            for ( UInt32 b=a+1; b<(UInt32) CWorkbenchStage::LIGHTPRESET_COUNT; ++b )
                ASSERT_TRUE( 0 != memcmp( pictures[ a ]->GetDataPtr(), pictures[ b ]->GetDataPtr(), pictures[ a ]->GetPixelCount() * pictures[ a ]->GetSizeOfPixelInBytes() ) );
        ASSERT_TRUE( 0 == failures );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSeededRigPictures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: every seeded light rig, as built in and as read back from the settings, draws the lit sphere pixel identical to the golden picture of the preset, also after a rig with eight lights" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        if ( !CORE::FileExists( CORE::CombinePath( GoldenDir(), RendererKey() + "_studio.rgba" ) ) )
            GUCEF_TESTFW_SKIP( "there are no golden pictures for this renderer and window mode" );
        EnsureGroup();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( GoldenStageSize ) );
        CWorkbenchStage& stage = capture.GetStage();
        COrbitController controller;
        Ogre::Entity* entity = SetUpLitSphere( stage, controller );
        ASSERT_TRUE( GUCEF_NULL != entity );

        // the rigs of the preferences after a trip through the settings file
        CORE::CDataNode written( "Settings" );
        CWorkbenchPreferences preferences;
        preferences.Save( *written.AddChild( "AssetWorkbench" ) );
        CORE::CDataNode read;
        ASSERT_TRUE( JsonRoundTrip( written, read ) );
        const CORE::CDataNode* section = read.FindChild( "AssetWorkbench" );
        ASSERT_TRUE( GUCEF_NULL != section );
        CWorkbenchPreferences loaded;
        loaded.lightRigs.clear();
        loaded.Load( *section );
        ASSERT_TRUE( (size_t) CStageLightRig::SeededRigCount == loaded.lightRigs.size() );

        UInt32 failures = 0;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            for ( UInt32 i=0; i<CStageLightRig::SeededRigCount; ++i )
            {
                // lights of every type in both spaces before: nothing of them is left behind
                stage.SetLightRig( MakeBusyRig() );
                IMAGE::TPixelMapPtr busy;
                ASSERT_TRUE( CStageLightRig::MaxLights == stage.GetLightCount() && capture.RenderStage( busy ) );

                CStageLightRig rig;
                if ( 0 == pass )
                    ASSERT_TRUE( CStageLightRig::MakeSeeded( i, rig ) );
                else
                    rig = loaded.lightRigs[ i ];
                stage.SetLightRig( rig );
                IMAGE::TPixelMapPtr picture;
                ASSERT_TRUE( 3 == stage.GetLightCount() && capture.RenderStage( picture ) );
                bool made = false;
                if ( !CheckGoldenPicture( picture, RendererKey() + "_" + PresetFileNames[ i ], made, false ) )
                    ++failures;
                DumpPicture( picture, "photobooth_rig_" + RendererKey() + "_" + PresetFileNames[ i ] );
            }
        }
        RemoveEntity( stage, entity );
        ASSERT_TRUE( 0 == failures );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLightRigData( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the seeded rigs are the exact conversion of the presets, a ninth light is refused, and a rig reads back the same from a data tree and from JSON" )
    try
    {
        const char* const names[ 4 ] = { "Studio", "Three point", "Flat", "Dim" };
        // the values of the seeded rigs, in the order of their lights: fill, key, rim
        const char* const lightNames[ 3 ] = { "Fill", "Key", "Rim" };
        const Float32 strengths[ 4 ][ 4 ] = { { 0.30f, 0.95f, 0.0f, 0.22f }, { 0.35f, 0.85f, 0.60f, 0.12f }, { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.35f, 0.0f, 0.08f } };
        const Float32 angles[ 3 ][ 2 ] = { { 30.96f, -14.43f }, { -26.57f, 32.05f }, { -168.69f, 11.10f } };
        const Float32 directions[ 3 ][ 3 ] = { { -0.6f, 0.3f, -1.0f }, { 0.5f, -0.7f, -1.0f }, { 0.2f, -0.2f, 1.0f } };
        for ( UInt32 r=0; r<4; ++r )
        {
            CStageLightRig rig;
            ASSERT_TRUE( CStageLightRig::MakeSeeded( r, rig ) && rig.name == names[ r ] && (Int32) r == CStageLightRig::FindSeededRig( names[ r ] ) );
            ASSERT_TRUE( 3 == rig.lights.size() && !rig.shadows && strengths[ r ][ 3 ] == rig.ambient[ 0 ] && strengths[ r ][ 3 ] == rig.ambient[ 2 ] );
            for ( UInt32 i=0; i<3; ++i )
            {
                const SStageLight& light = rig.lights[ i ];
                ASSERT_TRUE( lightNames[ i ] == light.name && SStageLight::LIGHTTYPE_DIRECTIONAL == light.type && SStageLight::LIGHTSPACE_CAMERA == light.space );
                ASSERT_TRUE( strengths[ r ][ i ] == light.intensity && ( strengths[ r ][ i ] > 0.0f ) == light.enabled && 0.35f == light.specularFactor );
                ASSERT_TRUE( fabsf( light.azimuthDegrees - angles[ i ][ 0 ] ) < 0.006f && fabsf( light.elevationDegrees - angles[ i ][ 1 ] ) < 0.006f );
                // the direction of the preset again, to the bit
                Ogre::Vector3 from;
                light.GetFromVector( from.x, from.y, from.z );
                ASSERT_TRUE( -from == Ogre::Vector3( directions[ i ][ 0 ], directions[ i ][ 1 ], directions[ i ][ 2 ] ) );
                light.GetFromDirection( from.x, from.y, from.z );
                ASSERT_TRUE( NearlyEqual( -from, Ogre::Vector3( directions[ i ][ 0 ], directions[ i ][ 1 ], directions[ i ][ 2 ] ).normalisedCopy(), 1e-6f ) );
            }
        }
        CStageLightRig none;
        ASSERT_TRUE( !CStageLightRig::MakeSeeded( 4, none ) && -1 == CStageLightRig::FindSeededRig( "studio" ) );

        CStageLightRig busy = MakeBusyRig();
        ASSERT_TRUE( (size_t) CStageLightRig::MaxLights == busy.lights.size() && !busy.AddLight( SStageLight() ) && (size_t) CStageLightRig::MaxLights == busy.lights.size() );

        CORE::CDataNode node;
        ASSERT_TRUE( busy.SaveConfig( node ) && "LightRig" == node.GetName() );
        CStageLightRig fromNode;
        ASSERT_TRUE( fromNode.LoadConfig( node ) && fromNode == busy );
        CORE::CDataNode holder( "Holder" );
        ASSERT_TRUE( busy.SaveConfig( *holder.AddChild( "LightRig" ) ) );
        CStageLightRig fromHolder;
        ASSERT_TRUE( fromHolder.LoadConfig( holder ) && fromHolder == busy );

        CORE::CDataNode read;
        ASSERT_TRUE( JsonRoundTrip( holder, read ) );
        CStageLightRig fromJson;
        ASSERT_TRUE( fromJson.LoadConfig( read ) );
        ASSERT_TRUE( fromJson == busy );

        // the schema is that of the light rig form of gucefGUI: a rig that went through the form reads back the same
        GUI::CLightRigForm form;
        CORE::CDataNode throughForm;
        ASSERT_TRUE( form.SetRig( node ) && form.GetRig( throughForm ) && CStageLightRig::MaxLights == form.GetLightCount() );
        CStageLightRig fromForm;
        ASSERT_TRUE( fromForm.LoadConfig( throughForm ) && fromForm == busy );

        // "Light" children of the rig node itself, values out of range, a colour in hexadecimal and what is left out
        CORE::CDataNode plain( "LightRig" );
        plain.SetAttribute( "name", CORE::CString( "Plain" ) );
        plain.SetAttribute( "ambient", CORE::CString( "#ff0000" ) );
        plain.SetAttribute( "shadowMapSize", (UInt32) 1000 );
        CORE::CDataNode* light = plain.AddChild( "Light" );
        light->SetAttribute( "type", CORE::CString( "spot" ) );
        light->SetAttribute( "space", CORE::CString( "world" ) );
        light->SetAttribute( "azimuthDegrees", CORE::CString( "500" ) );
        light->SetAttribute( "elevationDegrees", CORE::CString( "-91" ) );
        light->SetAttribute( "distance", CORE::CString( "0" ) );
        light->SetAttribute( "spotInnerDegrees", CORE::CString( "120" ) );
        light->SetAttribute( "spotOuterDegrees", CORE::CString( "60" ) );
        CStageLightRig fromPlain;
        ASSERT_TRUE( fromPlain.LoadConfig( plain ) && 1 == fromPlain.lights.size() && CStageLightRig::DefaultShadowMapSize == fromPlain.shadowMapSize );
        ASSERT_TRUE( 1.0f == fromPlain.ambient[ 0 ] && 0.0f == fromPlain.ambient[ 1 ] );
        const SStageLight& clamped = fromPlain.lights[ 0 ];
        ASSERT_TRUE( SStageLight::LIGHTTYPE_SPOT == clamped.type && SStageLight::LIGHTSPACE_WORLD == clamped.space && clamped.enabled );
        ASSERT_TRUE( 180.0f == clamped.azimuthDegrees && -90.0f == clamped.elevationDegrees && 0.1f == clamped.distance );
        ASSERT_TRUE( 60.0f == clamped.spotInnerDegrees && 60.0f == clamped.spotOuterDegrees );

        // nine lights: the first eight are read and the load says so
        for ( UInt32 i=0; i<8; ++i )
            plain.AddChild( "Light" );
        CStageLightRig nine;
        ASSERT_TRUE( !nine.LoadConfig( plain ) && (size_t) CStageLightRig::MaxLights == nine.lights.size() );

        CORE::CDataNode nameless( "LightRig" );
        CStageLightRig untouched = busy;
        ASSERT_TRUE( !untouched.LoadConfig( nameless ) && !untouched.LoadConfig( CORE::CDataNode( "Other" ) ) && untouched == busy );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLightRigPreferences( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: settings of version 2 get the four seeded rigs added once, from version 3 on the rigs are the user's, and the rigs and the active one are kept in the settings" )
    try
    {
        CWorkbenchPreferences fresh;
        ASSERT_TRUE( 4 == fresh.lightRigs.size() && "Studio" == fresh.activeLightRig && 3 == CWorkbenchPreferences::CurrentSettingsVersion );

        CORE::CDataNode old( "AssetWorkbench" );
        old.SetAttribute( "SettingsVersion", (UInt32) 2 );
        CWorkbenchPreferences upgraded;
        upgraded.lightRigs.clear();
        upgraded.Load( old );
        ASSERT_TRUE( 4 == upgraded.lightRigs.size() && "Studio" == upgraded.lightRigs[ 0 ].name && "Dim" == upgraded.lightRigs[ 3 ].name );

        // the user renames, edits and deletes: nothing comes back
        CWorkbenchPreferences owner;
        owner.settingsVersion = CWorkbenchPreferences::CurrentSettingsVersion;
        owner.lightRigs.clear();
        CStageLightRig mine = MakeBusyRig();
        ASSERT_TRUE( owner.SetLightRig( mine ) );
        CStageLightRig flat;
        ASSERT_TRUE( CStageLightRig::MakeSeeded( 2, flat ) );
        flat.ambient[ 0 ] = 0.5f;
        ASSERT_TRUE( owner.SetLightRig( flat ) && owner.SetLightRig( flat ) && 2 == owner.lightRigs.size() && !owner.SetLightRig( CStageLightRig() ) );
        owner.activeLightRig = mine.name;
        CORE::CDataNode written( "Settings" );
        owner.Save( *written.AddChild( "AssetWorkbench" ) );
        CORE::CDataNode read;
        ASSERT_TRUE( JsonRoundTrip( written, read ) && GUCEF_NULL != read.FindChild( "AssetWorkbench" ) );
        CWorkbenchPreferences back;
        back.Load( *read.FindChild( "AssetWorkbench" ) );
        ASSERT_TRUE( 2 == back.lightRigs.size() && mine.name == back.activeLightRig );
        ASSERT_TRUE( GUCEF_NULL != back.FindLightRig( mine.name ) && *back.FindLightRig( mine.name ) == mine );
        ASSERT_TRUE( GUCEF_NULL != back.FindLightRig( "Flat" ) && *back.FindLightRig( "Flat" ) == flat && GUCEF_NULL == back.FindLightRig( "Studio" ) );
        CORE::CString::StringVector rigNames;
        back.GetLightRigNames( rigNames );
        ASSERT_TRUE( 2 == rigNames.size() && mine.name == rigNames[ 0 ] && "Flat" == rigNames[ 1 ] );

        // an older file that has a rig of a seeded name keeps it as it is
        CORE::CDataNode partial( "AssetWorkbench" );
        partial.SetAttribute( "SettingsVersion", (UInt32) 2 );
        flat.SaveConfig( *partial.AddChild( "LightRigs", GUCEF_DATATYPE_ARRAY )->AddChild( "LightRig" ) );
        CWorkbenchPreferences merged;
        merged.Load( partial );
        ASSERT_TRUE( 4 == merged.lightRigs.size() && *merged.FindLightRig( "Flat" ) == flat );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLightRigOnStage( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: a light in camera space keeps its direction on the screen when the camera orbits and one in world space does not; point and spot lights are placed and fade in units of the bounds radius; at most eight lights" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( GoldenStageSize ) );
        CWorkbenchStage& stage = capture.GetStage();
        ASSERT_TRUE( CWorkbenchStage::LIGHTPRESET_STUDIO == stage.GetLightPreset() && 3 == stage.GetLightCount() );

        CStageLightRig rig;
        rig.name = "Spaces";
        rig.ambient[ 0 ] = rig.ambient[ 1 ] = rig.ambient[ 2 ] = 0.0f;
        SStageLight light;
        light.azimuthDegrees = 40.0f;
        light.elevationDegrees = 25.0f;
        light.space = SStageLight::LIGHTSPACE_CAMERA;
        rig.AddLight( light );                                      // 0: directional, camera
        light.space = SStageLight::LIGHTSPACE_WORLD;
        rig.AddLight( light );                                      // 1: directional, world
        light.type = SStageLight::LIGHTTYPE_POINT;
        light.distance = 2.0f;
        light.range = 5.0f;
        light.space = SStageLight::LIGHTSPACE_CAMERA;
        rig.AddLight( light );                                      // 2: point, camera
        light.type = SStageLight::LIGHTTYPE_SPOT;
        light.space = SStageLight::LIGHTSPACE_WORLD;
        light.range = 0.0f;
        light.spotInnerDegrees = 20.0f;
        light.spotOuterDegrees = 35.0f;
        rig.AddLight( light );                                      // 3: spot, world
        stage.SetLightRig( rig );
        ASSERT_TRUE( 4 == stage.GetLightCount() && CWorkbenchStage::LIGHTPRESET_COUNT == stage.GetLightPreset() && stage.GetLightRig() == rig );
        ASSERT_TRUE( Ogre::Light::LT_DIRECTIONAL == stage.GetLight( 0 )->getType() && Ogre::Light::LT_POINT == stage.GetLight( 2 )->getType() && Ogre::Light::LT_SPOTLIGHT == stage.GetLight( 3 )->getType() );
        ASSERT_TRUE( GUCEF_NULL == stage.GetLight( 4 ) );
        Ogre::Vector3 from;
        light.GetFromDirection( from.x, from.y, from.z );

        COrbitController controller;
        controller.SetAspectRatio( 1.0f );
        const COrbitController::SVector3 centre( 3.0f, -1.0f, 2.0f );
        const Float32 radii[ 2 ] = { 1.0f, 10.0f };
        for ( UInt32 r=0; r<2; ++r )
        {
            const Float32 radius = radii[ r ];
            controller.SetBounds( centre, radius );
            // the point looked at is not the centre of the content: the two rigs sit apart
            const COrbitController::SVector3 target( centre.x + radius, centre.y, centre.z );
            controller.SetTarget( target );
            for ( UInt32 turn=0; turn<3; ++turn )
            {
                controller.SetAngles( 0.2f + 1.3f * (Float32) turn, 0.1f + 0.3f * (Float32) turn );
                stage.ApplyController( controller );
                // the nodes below the turned rig learn of it with the update of the scene graph, which a drawing runs first
                stage.GetSceneManager()->getRootSceneNode()->_update( true, false );
                const Ogre::Quaternion view = stage.GetCamera()->getParentSceneNode()->_getDerivedOrientation().Inverse();

                // directional lights travel away from where they come from: in the space of the screen or of the world
                ASSERT_TRUE( NearlyEqual( view * stage.GetLight( 0 )->getDerivedDirection(), -from, 1e-4f ) );
                ASSERT_TRUE( NearlyEqual( stage.GetLight( 1 )->getDerivedDirection(), -from, 1e-4f ) );
                ASSERT_TRUE( !NearlyEqual( view * stage.GetLight( 1 )->getDerivedDirection(), -from, 0.05f ) );

                const Ogre::Vector3 pointAt = stage.GetLight( 2 )->getParentSceneNode()->_getDerivedPosition() - Ogre::Vector3( target.x, target.y, target.z );
                ASSERT_TRUE( NearlyEqual( view * pointAt, from * ( 2.0f * radius ), 1e-3f * radius ) );
                const Ogre::Vector3 spotAt = stage.GetLight( 3 )->getParentSceneNode()->_getDerivedPosition() - Ogre::Vector3( centre.x, centre.y, centre.z );
                ASSERT_TRUE( NearlyEqual( spotAt, from * ( 2.0f * radius ), 1e-3f * radius ) );
                ASSERT_TRUE( NearlyEqual( stage.GetLight( 3 )->getDerivedDirection(), -from, 1e-4f ) );      // aimed at the origin of its rig
                ASSERT_TRUE( fabsf( stage.GetLight( 2 )->getAttenuationRange() - 5.0f * radius ) < 1e-4f && stage.GetLight( 3 )->getAttenuationRange() >= 100000.0f );
            }
        }
        ASSERT_TRUE( fabsf( stage.GetLight( 3 )->getSpotlightOuterAngle().valueDegrees() - 35.0f ) < 1e-3f && fabsf( stage.GetLight( 3 )->getSpotlightInnerAngle().valueDegrees() - 20.0f ) < 1e-3f );

        // the pictures: a point light in camera space turns with the view, the same one in world space does not
        stage.SetLightRig( CStageLightRig() );
        COrbitController around;
        Ogre::Entity* entity = SetUpLitSphere( stage, around );
        ASSERT_TRUE( GUCEF_NULL != entity && 0 == stage.GetLightCount() );
        const SStageLight::ELightType types[ 3 ] = { SStageLight::LIGHTTYPE_DIRECTIONAL, SStageLight::LIGHTTYPE_POINT, SStageLight::LIGHTTYPE_SPOT };
        for ( UInt32 t=0; t<3; ++t )
        {
            Float64 moved[ 2 ] = { 0.0, 0.0 };
            for ( UInt32 space=0; space<2; ++space )
            {
                CStageLightRig one;
                one.name = "One";
                one.ambient[ 0 ] = one.ambient[ 1 ] = one.ambient[ 2 ] = 0.05f;
                SStageLight single;
                single.type = types[ t ];
                single.space = static_cast< SStageLight::ELightSpace >( space );
                single.azimuthDegrees = 30.0f;
                single.distance = 3.0f;
                one.AddLight( single );
                stage.SetLightRig( one );
                around.SetAngles( 0.0f, 0.0f );
                stage.ApplyController( around );
                IMAGE::TPixelMapPtr before, after, dark;
                ASSERT_TRUE( capture.RenderStage( before ) );
                around.SetAngles( 1.5f, 0.0f );
                stage.ApplyController( around );
                ASSERT_TRUE( capture.RenderStage( after ) );
                moved[ space ] = MeanDifference( before, after );

                // the light is seen at all
                around.SetAngles( 0.0f, 0.0f );
                stage.ApplyController( around );
                one.lights[ 0 ].enabled = false;
                stage.SetLightRig( one );
                ASSERT_TRUE( capture.RenderStage( dark ) );
                ASSERT_TRUE( MeanDifference( before, dark ) > 1.0 );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth: light type " << (UInt32) types[ t ] << ": an orbit changes the picture by " << moved[ 0 ] << " in camera space and by " << moved[ 1 ] << " in world space" );
            ASSERT_TRUE( moved[ 0 ] < 0.5 && moved[ 1 ] > 1.0 );
        }
        RemoveEntity( stage, entity );

        // more than eight lights are not shown; fewer lights take the others away
        CStageLightRig many = MakeBusyRig();
        many.lights.push_back( SStageLight() );
        stage.SetLightRig( many );
        ASSERT_TRUE( CStageLightRig::MaxLights == stage.GetLightCount() && (size_t) CStageLightRig::MaxLights == stage.GetLightRig().lights.size() );
        stage.SetLightPreset( CWorkbenchStage::LIGHTPRESET_DIM );
        ASSERT_TRUE( 3 == stage.GetLightCount() && CWorkbenchStage::LIGHTPRESET_DIM == stage.GetLightPreset() && CORE::CString( "Dim" ) == CWorkbenchStage::GetLightPresetName( CWorkbenchStage::LIGHTPRESET_DIM ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

const Float32 BlendColour[ 4 ] = { 200.0f / 255.0f, 100.0f / 255.0f, 50.0f / 255.0f, 0.5f };
const Float32 FlatColour[ 4 ] = { 0.6f, 0.4f, 0.2f, 1.0f };

/** The unlit materials of the photo tests: a vertex coloured blend and a vertex coloured opaque surface */
void
MakePhotoMaterials( void )
{
    if ( Ogre::MaterialManager::getSingleton().resourceExists( "PB7/VertexBlend", PhotoGroup ) )
        return;
    const CORE::CString script =
        "material \"PB7/VertexBlend\"\n{\n technique\n {\n pass\n {\n lighting off\n diffuse vertexcolour\n scene_blend alpha_blend\n depth_write off\n cull_hardware none\n }\n }\n}\n"
        "material \"PB7/VertexOpaque\"\n{\n technique\n {\n pass\n {\n lighting off\n diffuse vertexcolour\n }\n }\n}\n";
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( "PB7.material", const_cast< char* >( script.C_String() ), script.ByteSize() - 1, false, true ) );
    Ogre::MaterialManager::getSingleton().parseScript( stream, PhotoGroup );
}

/** An entity of a mesh with a material on the content node, moved and scaled */
Ogre::Entity*
AttachMesh( CWorkbenchStage& stage, const Ogre::MeshPtr& mesh, const char* material, const Ogre::Vector3& position, Float32 scale )
{
    Ogre::Entity* entity = stage.GetSceneManager()->createEntity( mesh );
    entity->setMaterialName( material, PhotoGroup );
    Ogre::SceneNode* node = stage.GetContentNode()->createChildSceneNode( position );
    node->setScale( scale, scale, scale );
    node->attachObject( entity );
    return entity;
}

void
DetachMesh( CWorkbenchStage& stage, Ogre::Entity* entity )
{
    Ogre::SceneNode* node = entity->getParentSceneNode();
    node->detachObject( entity );
    stage.GetSceneManager()->destroyEntity( entity );
    stage.GetSceneManager()->destroySceneNode( node );
}

/** The opaque, unlit sphere in vertex colour */
Ogre::MeshPtr
FlatSphere( CWorkbenchStage& stage )
{
    Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
    return meshes.resourceExists( "PB7FlatSphere", PhotoGroup ) ? meshes.getByName( "PB7FlatSphere", PhotoGroup ) : MakeSphere( stage, "PB7FlatSphere", "PB7/VertexOpaque", FlatColour );
}

/** The lit grey sphere of the golden pictures */
Ogre::MeshPtr
LitSphere( CWorkbenchStage& stage )
{
    COrbitController ignored;
    Ogre::Entity* entity = SetUpLitSphere( stage, ignored );
    if ( GUCEF_NULL != entity )
        RemoveEntity( stage, entity );
    return Ogre::MeshManager::getSingleton().getByName( "PB0Sphere", PhotoGroup );
}

/** A small photo of what the stage shows */
CPhotoboothSettings
SmallPhoto( UInt32 width, UInt32 height, UInt32 supersample )
{
    CPhotoboothSettings settings;
    settings.width = width;
    settings.height = height;
    settings.supersample = supersample;
    settings.dilateColour = false;
    return settings;
}

/** The front view of the stage with the bounds of a radius, for a picture of this aspect */
void
FrameFront( CWorkbenchStage& stage, Float32 radius, Float32 aspect, COrbitController& controller )
{
    controller.SetAspectRatio( aspect );
    controller.SetBounds( COrbitController::SVector3(), radius );
    controller.ApplyPreset( COrbitController::VIEWPRESET_FRONT );
    stage.ApplyController( controller );
}

void
ReadRgba( const IMAGE::TPixelMapPtr& picture, UInt32 x, UInt32 y, Int32 rgba[ 4 ] )
{
    const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
    const UInt8* p = static_cast< const UInt8* >( picture->GetDataPtr() ) + ( (size_t) y * picture->GetWidthInPixels() + x ) * channels;
    for ( UInt32 c=0; c<4; ++c )
        rgba[ c ] = c < channels ? (Int32) p[ c ] : 255;
}

Float32
Luminance( const Int32 rgba[ 4 ] )
{
    return 0.2126f * (Float32) rgba[ 0 ] + 0.7152f * (Float32) rgba[ 1 ] + 0.0722f * (Float32) rgba[ 2 ];
}

UInt32
CountAlphaAbove( const IMAGE::TPixelMapPtr& picture, Int32 threshold )
{
    UInt32 count = 0;
    for ( UInt32 y=0; y<picture->GetHeightInPixels(); ++y )
    {
        for ( UInt32 x=0; x<picture->GetWidthInPixels(); ++x )
        {
            Int32 p[ 4 ];
            ReadRgba( picture, x, y, p );
            if ( p[ 3 ] > threshold )
                ++count;
        }
    }
    return count;
}

/** The mean and the largest difference per channel value of two UInt8 pictures of the same size and format */
void
CompareBytes( const IMAGE::TPixelMapPtr& a, const IMAGE::TPixelMapPtr& b, Float64& mean, Int32& largest )
{
    const UInt32 byteCount = a->GetPixelCount() * a->GetSizeOfPixelInBytes();
    const UInt8* left = static_cast< const UInt8* >( a->GetDataPtr() );
    const UInt8* right = static_cast< const UInt8* >( b->GetDataPtr() );
    Float64 sum = 0.0;
    largest = 0;
    for ( UInt32 i=0; i<byteCount; ++i )
    {
        const Int32 d = AbsDiff( left[ i ], right[ i ] );
        sum += (Float64) d;
        largest = d > largest ? d : largest;
    }
    mean = byteCount > 0 ? sum / (Float64) byteCount : 0.0;
}

}

/*-------------------------------------------------------------------------*/

static void
TestPhotoTilePlan( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the tile plan covers the picture once, keeps render rectangles within the tile size on multiples of the supersample factor with the guard band on interior sides only, and its extents divide the full frustum" )
    try
    {
        CORE::CString reason;
        const UInt32 sizes[][ 4 ] = { { 320, 200, 1, 64 }, { 320, 200, 2, 64 }, { 320, 200, 1, 100 }, { 320, 200, 2, 100 }, { 333, 77, 4, 256 }, { 100, 50, 2, 256 } };
        for ( UInt32 k=0; k<sizeof( sizes ) / sizeof( sizes[ 0 ] ); ++k )
        {
            const UInt32 width = sizes[ k ][ 0 ], height = sizes[ k ][ 1 ], s = sizes[ k ][ 2 ], t = sizes[ k ][ 3 ];
            CPhotoTilePlan plan;
            ASSERT_TRUE( plan.Plan( width, height, s, t, reason ) && reason.IsNULLOrEmpty() );
            GUCEF::vector< UInt8 > covered( (size_t) width * height, 0 );
            const bool single = width <= t / s && height <= t / s;
            ASSERT_TRUE( single == ( 1 == plan.GetTileCount() ) );
            for ( UInt32 i=0; i<plan.GetTileCount(); ++i )
            {
                const CPhotoTilePlan::STile& tile = plan.GetTile( i );
                ASSERT_TRUE( tile.GetRenderWidth() <= t && tile.GetRenderHeight() <= t );
                ASSERT_TRUE( 0 == tile.renderLeft % s && 0 == tile.renderTop % s && 0 == tile.renderRight % s && 0 == tile.renderBottom % s );
                // the guard band: g on the interior sides, none at the edges of the picture
                ASSERT_TRUE( tile.renderLeft / s + tile.cropLeft == tile.outputLeft && tile.renderTop / s + tile.cropTop == tile.outputTop );
                ASSERT_TRUE( ( 0 == tile.outputLeft ? 0 : CPhotoTilePlan::DefaultGuard ) == tile.cropLeft );
                ASSERT_TRUE( ( 0 == tile.outputTop ? 0 : CPhotoTilePlan::DefaultGuard ) == tile.cropTop );
                const UInt32 rightGuard = tile.renderRight / s - tile.outputRight;
                const UInt32 bottomGuard = tile.renderBottom / s - tile.outputBottom;
                ASSERT_TRUE( ( width == tile.outputRight ? 0 : CPhotoTilePlan::DefaultGuard ) == rightGuard );
                ASSERT_TRUE( ( height == tile.outputBottom ? 0 : CPhotoTilePlan::DefaultGuard ) == bottomGuard );
                for ( UInt32 y=tile.outputTop; y<tile.outputBottom; ++y )
                    for ( UInt32 x=tile.outputLeft; x<tile.outputRight; ++x )
                        ++covered[ (size_t) y * width + x ];
            }
            for ( size_t i=0; i<covered.size(); ++i )
                ASSERT_TRUE( 1 == covered[ i ] );

            // the extents: the full frustum for a tile that covers the picture, the matching part for the others
            Float32 fullRight = 0.0f, fullTop = 0.0f;
            plan.GetFullExtents( false, 45.0f, 0.5f, 0.0f, fullRight, fullTop );
            ASSERT_TRUE( fabsf( fullTop - 0.5f * tanf( 22.5f * 3.14159265f / 180.0f ) ) < 1e-6f && fabsf( fullRight - fullTop * (Float32) width / (Float32) height ) < 1e-6f );
            for ( UInt32 i=0; i<plan.GetTileCount(); ++i )
            {
                const CPhotoTilePlan::STile& tile = plan.GetTile( i );
                Float32 l, r, tp, b;
                plan.GetTileExtents( tile, fullRight, fullTop, l, r, tp, b );
                const Float32 expectedLeft = -fullRight + 2.0f * fullRight * (Float32) tile.renderLeft / (Float32) ( width * s );
                const Float32 expectedBottom = fullTop - 2.0f * fullTop * (Float32) tile.renderBottom / (Float32) ( height * s );
                ASSERT_TRUE( fabsf( l - expectedLeft ) < 1e-5f && fabsf( b - expectedBottom ) < 1e-5f && l < r && b < tp );
                if ( single )
                    ASSERT_TRUE( fabsf( l + fullRight ) < 1e-6f && fabsf( r - fullRight ) < 1e-6f && fabsf( tp - fullTop ) < 1e-6f && fabsf( b + fullTop ) < 1e-6f );
            }
            plan.GetFullExtents( true, 45.0f, 0.5f, 3.0f, fullRight, fullTop );
            ASSERT_TRUE( fabsf( fullTop - 1.5f ) < 1e-6f );
        }

        // sizes that do not allow a plan
        CPhotoTilePlan plan;
        ASSERT_FALSE( plan.Plan( 100, 100, 1, 8, reason ) );
        ASSERT_TRUE( !reason.IsNULLOrEmpty() );
        ASSERT_FALSE( plan.Plan( 0, 100, 1, 256, reason ) );
        ASSERT_FALSE( plan.Plan( 100, 100, 0, 256, reason ) );

        // the settings refuse what they cannot do, with the reason
        CPhotoboothSettings settings;
        ASSERT_TRUE( settings.IsValid( reason ) && 2048 == settings.width && 2 == settings.supersample && settings.transparent && settings.NeedsMatte() );
        settings.supersample = 3;
        ASSERT_FALSE( settings.IsValid( reason ) );
        ASSERT_TRUE( !reason.IsNULLOrEmpty() );
        settings.supersample = 4;
        settings.width = 16385;
        ASSERT_FALSE( settings.IsValid( reason ) );
        settings.width = 16384;
        settings.transparent = false;
        ASSERT_TRUE( settings.IsValid( reason ) && !settings.NeedsMatte() && !settings.HasAlpha() );
        settings.separateMask = true;
        ASSERT_TRUE( settings.NeedsMatte() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoMatteMath( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the difference matte solves coverage and premultiplied colour per blend kind, drops or keeps glow, the fused premultiplied linear conversion equals the composed gucefIMAGE calls, and the output conversion composites in the stored space" )
    try
    {
        // pixel 0: alpha blend 0.5 of (0.8, 0.4, 0.2); 1: additive 0.5 * (0.8, 0.4, 0.2); 2: opaque (0.3, 0.6, 0.9); 3: nothing; 4: modulate (0.8, 0.4, 0.2)
        const Float32 black[ 5 * 4 ] = { 0.4f, 0.2f, 0.1f, 1.0f,   0.4f, 0.2f, 0.1f, 1.0f,   0.3f, 0.6f, 0.9f, 1.0f,   0.0f, 0.0f, 0.0f, 1.0f,   0.0f, 0.0f, 0.0f, 1.0f };
        const Float32 white[ 5 * 4 ] = { 0.9f, 0.7f, 0.6f, 1.0f,   1.4f, 1.2f, 1.1f, 1.0f,   0.3f, 0.6f, 0.9f, 1.0f,   1.0f, 1.0f, 1.0f, 1.0f,   0.8f, 0.4f, 0.2f, 1.0f };
        for ( UInt32 keep=0; keep<2; ++keep )
        {
            Float32 matte[ 5 * 4 ];
            memcpy( matte, black, sizeof( matte ) );
            UInt32 glow = 0;
            CDifferenceMatte::Solve( matte, white, 5, 1 == keep, glow );
            ASSERT_TRUE( 1 == glow );
            ASSERT_TRUE( fabsf( matte[ 3 ] - 0.5f ) < 1e-6f && fabsf( matte[ 0 ] - 0.4f ) < 1e-6f && fabsf( matte[ 2 ] - 0.1f ) < 1e-6f );
            if ( 0 == keep )
                ASSERT_TRUE( 0.0f == matte[ 7 ] && 0.0f == matte[ 4 ] && 0.0f == matte[ 5 ] && 0.0f == matte[ 6 ] );
            else
                ASSERT_TRUE( fabsf( matte[ 7 ] - 0.4f ) < 1e-6f && fabsf( matte[ 4 ] - 0.4f ) < 1e-6f );
            ASSERT_TRUE( 1.0f == matte[ 11 ] && fabsf( matte[ 9 ] - 0.6f ) < 1e-6f );
            ASSERT_TRUE( 0.0f == matte[ 15 ] );
            // modulate: the average of the per channel coverage 0.2, 0.6, 0.8
            ASSERT_TRUE( fabsf( matte[ 19 ] - ( 0.2f + 0.6f + 0.8f ) / 3.0f ) < 1e-6f );
        }

        // the fused conversion against UnpremultiplyAlpha, ConvertColourSpace and PremultiplyAlpha of gucefIMAGE
        const UInt32 count = 64;
        IMAGE::TPixelMapPtr composed( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, count, 1, IMAGE::PSF_RGBA, static_cast< TBuildinDataType >( GUCEF_DATATYPE_FLOAT32 ) ) );
        Float32* values = static_cast< Float32* >( composed->GetDataPtr() );
        Float32 fused[ count * 4 ];
        for ( UInt32 i=0; i<count; ++i )
        {
            const Float32 a = (Float32) ( i % 9 ) / 8.0f;
            values[ i*4 ] = a * (Float32) ( ( i * 7 ) % 11 ) / 10.0f;
            values[ i*4+1 ] = a * (Float32) ( ( i * 3 ) % 5 ) / 4.0f;
            values[ i*4+2 ] = a * (Float32) ( i % 13 ) / 12.0f;
            values[ i*4+3 ] = a;
        }
        memcpy( fused, values, sizeof( fused ) );
        CPhotoTileProcessor::ToPremultipliedLinear( fused, count );
        ASSERT_TRUE( IMAGE::CChannelOperations::UnpremultiplyAlpha( *composed, IMAGE::COLOURSPACE_LINEAR ) &&
                     IMAGE::CChannelOperations::ConvertColourSpace( *composed, IMAGE::COLOURSPACE_SRGB, IMAGE::COLOURSPACE_LINEAR ) &&
                     IMAGE::CChannelOperations::PremultiplyAlpha( *composed, IMAGE::COLOURSPACE_LINEAR ) );
        Float32 largest = 0.0f;
        for ( UInt32 i=0; i<count * 4; ++i )
        {
            const Float32 d = fabsf( fused[ i ] - values[ i ] );
            largest = d > largest ? d : largest;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth: fused premultiplied linear conversion differs from the composed calls by at most " << largest );
        ASSERT_TRUE( largest < 1e-5f );

        // the output: straight sRGB with alpha, colour 0 where alpha is 0, or the composite over a colour in the stored space
        IMAGE::TPixelMapPtr tile( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 2, 1, IMAGE::PSF_RGBA, static_cast< TBuildinDataType >( GUCEF_DATATYPE_FLOAT32 ) ) );
        Float32* t = static_cast< Float32* >( tile->GetDataPtr() );
        const Float32 straight[ 3 ] = { 0.8f, 0.4f, 0.2f };
        for ( UInt32 c=0; c<3; ++c )
            t[ c ] = IMAGE::CPixelMapChannelAccess::SrgbToLinear( straight[ c ] ) * 0.5f;
        t[ 3 ] = 0.5f;
        t[ 4 ] = t[ 5 ] = t[ 6 ] = t[ 7 ] = 0.0f;
        const Float32 background[ 3 ] = { 0.2f, 0.6f, 0.9f };
        IMAGE::TPixelMapPtr rgba( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 2, 1, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) );
        IMAGE::TPixelMapPtr rgb( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 2, 1, IMAGE::PSF_RGB, DATATYPE_UINT8 ) );
        ASSERT_TRUE( CPhotoTileProcessor::WriteOutput( *tile, background, *rgba, 0, 0 ) && CPhotoTileProcessor::WriteOutput( *tile, background, *rgb, 0, 0 ) );
        ASSERT_FALSE( CPhotoTileProcessor::WriteOutput( *tile, background, *rgb, 1, 0 ) );
        Int32 p[ 4 ], q[ 4 ], e[ 4 ];
        ReadRgba( rgba, 0, 0, p );
        ReadRgba( rgb, 0, 0, q );
        ReadRgba( rgb, 1, 0, e );
        ASSERT_TRUE( 204 == p[ 0 ] && 102 == p[ 1 ] && 51 == p[ 2 ] && 128 == p[ 3 ] );
        ASSERT_TRUE( ToByte( 0.4f + 0.1f ) == q[ 0 ] && ToByte( 0.2f + 0.3f ) == q[ 1 ] && ToByte( 0.1f + 0.45f ) == q[ 2 ] );
        ASSERT_TRUE( ToByte( 0.2f ) == e[ 0 ] && ToByte( 0.6f ) == e[ 1 ] && ToByte( 0.9f ) == e[ 2 ] );
        ReadRgba( rgba, 1, 0, p );
        ASSERT_TRUE( 0 == p[ 0 ] && 0 == p[ 1 ] && 0 == p[ 2 ] && 0 == p[ 3 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestStagePhotoState( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: background colour with alpha, main projection that follows the controller, photo frame aspect, capture mask and the capture target with its probed tile size" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 120 ) );
        CWorkbenchStage& stage = capture.GetStage();

        // alpha below 1 is kept for the photo, the views clear with alpha 1
        stage.SetBackgroundColour( 0.1f, 0.2f, 0.3f, 0.25f );
        Float32 r, g, b, a;
        stage.GetBackgroundColour( r, g, b, a );
        ASSERT_TRUE( 0.1f == r && 0.2f == g && 0.3f == b && 0.25f == a );
        ASSERT_TRUE( 1.0f == stage.GetRenderTexture()->getBuffer()->getRenderTarget()->getViewport( 0 )->getBackgroundColour().a );
        stage.SetBackgroundColour( 0.4f, 0.5f, 0.6f );
        stage.GetBackgroundColour( r, g, b, a );
        ASSERT_TRUE( 1.0f == a );

        // orthographic follows the controller: the window at the point looked at is that of the perspective view
        COrbitController controller;
        FrameFront( stage, 1.0f, 1.0f, controller );
        stage.SetMainProjection( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC );
        const Float32 expected = 2.0f * controller.GetDistance() * tanf( 0.5f * controller.GetFieldOfView() * 3.14159265f / 180.0f );
        ASSERT_TRUE( Ogre::PT_ORTHOGRAPHIC == stage.GetCamera()->getProjectionType() && fabsf( stage.GetMainOrthoHeight() - expected ) < 1e-4f );
        ASSERT_TRUE( fabsf( stage.GetCamera()->getOrthoWindowHeight() - expected ) < 1e-4f );
        controller.SetDistance( 2.0f * controller.GetDistance() );
        stage.ApplyController( controller );
        ASSERT_TRUE( fabsf( stage.GetCamera()->getOrthoWindowHeight() - 2.0f * expected ) < 1e-3f );
        stage.SetMainProjection( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC, 3.0f );
        ASSERT_TRUE( 3.0f == stage.GetMainOrthoHeight() && 3.0f == stage.GetCamera()->getOrthoWindowHeight() );
        stage.SetMainProjection( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE );
        ASSERT_TRUE( Ogre::PT_PERSPECTIVE == stage.GetCamera()->getProjectionType() );

        // the photo frame: the largest rectangle of the aspect in the middle
        UInt32 left, top, width, height;
        stage.SetViewFrameAspect( 2.0f );
        ASSERT_TRUE( stage.GetViewRect( 0, left, top, width, height ) && 0 == left && 30 == top && 120 == width && 60 == height );
        ASSERT_TRUE( fabsf( stage.GetCamera()->getAspectRatio() - 2.0f ) < 1e-5f );
        stage.SetViewFrameAspect( 0.5f );
        ASSERT_TRUE( stage.GetViewRect( 0, left, top, width, height ) && 30 == left && 0 == top && 60 == width && 120 == height );
        IMAGE::TPixelMapPtr framed;
        ASSERT_TRUE( capture.RenderStage( framed ) );
        ASSERT_TRUE( PixelsDiffer( framed, 5, 60, 60, 60, 4 ) );     // the backdrop beside the frame, the background in it
        stage.SetViewFrameAspect( 0.0f );
        ASSERT_TRUE( stage.GetViewRect( 0, left, top, width, height ) && 0 == left && 0 == top && 120 == width && 120 == height );

        // the capture mask leaves out the displays of the views and the overlays unless asked
        const UInt32 mask = CWorkbenchStage::GetCaptureMask( false );
        ASSERT_TRUE( 0 == ( mask & ( CWorkbenchStage::VISIBILITY_GRID | CWorkbenchStage::VISIBILITY_AXES | CWorkbenchStage::VISIBILITY_BOUNDS |
                                     CWorkbenchStage::VISIBILITY_OVERLAY | CWorkbenchStage::VISIBILITY_BACKGROUNDIMAGE ) ) );
        ASSERT_TRUE( 0 != ( CWorkbenchStage::GetCaptureMask( true ) & CWorkbenchStage::VISIBILITY_OVERLAY ) && 0 != ( mask & 0x1 ) );
        ASSERT_TRUE( CWorkbenchStage::VISIBILITY_OVERLAY == stage.GetLineObject( "Normals" )->getVisibilityFlags() );
        ASSERT_TRUE( CWorkbenchStage::VISIBILITY_BOUNDS == stage.GetLineObject( "Bounds" )->getVisibilityFlags() );

        // the probe gives a size the render system makes, kept for the session; the target is half float and kept while it is large enough
        const UInt32 probed = CStageCaptureTarget::ProbeMaxTileSize( CStageCaptureTarget::DefaultMaxRenderTile );
        ASSERT_TRUE( probed >= CStageCaptureTarget::MinRenderTile && probed <= CStageCaptureTarget::DefaultMaxRenderTile );
        ASSERT_TRUE( probed == CStageCaptureTarget::ProbeMaxTileSize( CStageCaptureTarget::DefaultMaxRenderTile ) );
        ASSERT_TRUE( 64 == CStageCaptureTarget::ProbeMaxTileSize( 64 ) );
        CStageCaptureTarget* target = stage.GetCaptureTarget( 200, 100 );
        ASSERT_TRUE( GUCEF_NULL != target && target->IsValid() && Ogre::PF_FLOAT16_RGBA == target->GetTexture()->getFormat() );
        ASSERT_TRUE( 200 == target->GetTextureWidth() && 100 == target->GetTextureHeight() && mask == target->GetViewport()->getVisibilityMask() );
        const Ogre::TexturePtr first = target->GetTexture();
        ASSERT_TRUE( target == stage.GetCaptureTarget( 150, 100 ) && first == target->GetTexture() );
        ASSERT_TRUE( target->SetTileRect( 37, 51 ) && 37 == target->GetTileWidth() && 51 == target->GetTileHeight() );
        ASSERT_FALSE( target->SetTileRect( 201, 10 ) );
        ASSERT_TRUE( target == stage.GetCaptureTarget( 300, 100 ) && 300 == target->GetTextureWidth() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCaptureScopeRestores( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth (restore): the capture scope stops controller time, particles and level of detail changes and gives back the time factor, the particle speeds and the level of detail bias, also when scopes nest" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        MakePhotoMaterials();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        CWorkbenchStage& stage = capture.GetStage();

        Ogre::Entity* entity = AttachMesh( stage, FlatSphere( stage ), "PB7/VertexOpaque", Ogre::Vector3::ZERO, 1.0f );
        CStageCaptureScope::SMeshLodBias forced;
        forced.factor = 0.5f;
        forced.maxDetailIndex = 2;
        forced.minDetailIndex = 3;
        CStageCaptureScope::SetMeshLodBias( *entity, forced );
        Ogre::ParticleSystem* particles = stage.GetSceneManager()->createParticleSystem( "PB6Particles", 10 );
        Ogre::SceneNode* particleNode = stage.GetContentNode()->createChildSceneNode();
        particleNode->attachObject( particles );
        particles->setSpeedFactor( 0.7f );
        Ogre::ControllerManager& controllers = Ogre::ControllerManager::getSingleton();
        const Float32 timeFactor = controllers.getTimeFactor();
        controllers.setTimeFactor( 0.5f );

        ASSERT_FALSE( stage.IsCaptureFrozen() );
        {
            CStageCaptureScope scope( stage );
            ASSERT_TRUE( stage.IsCaptureFrozen() && 0.0f == controllers.getTimeFactor() && 0.0f == particles->getSpeedFactor() );
            {
                CStageCaptureScope inner( stage );
                ASSERT_TRUE( stage.IsCaptureFrozen() && 0.0f == controllers.getTimeFactor() );
            }
            ASSERT_TRUE( stage.IsCaptureFrozen() && 0.0f == controllers.getTimeFactor() && 0.0f == particles->getSpeedFactor() );
            // the bias that was set before stays remembered; Ogre draws the most detailed level meanwhile
            const CStageCaptureScope::SMeshLodBias remembered = CStageCaptureScope::GetMeshLodBias( *entity );
            ASSERT_TRUE( 0.5f == remembered.factor && 2 == remembered.maxDetailIndex && 3 == remembered.minDetailIndex );
        }
        ASSERT_FALSE( stage.IsCaptureFrozen() );
        ASSERT_TRUE( 0.5f == controllers.getTimeFactor() && fabsf( particles->getSpeedFactor() - 0.7f ) < 1e-6f );
        const CStageCaptureScope::SMeshLodBias after = CStageCaptureScope::GetMeshLodBias( *entity );
        ASSERT_TRUE( 0.5f == after.factor && 2 == after.maxDetailIndex && 3 == after.minDetailIndex );
        // an entity the bias was not set for has the defaults of Ogre
        Ogre::Entity* plain = stage.GetSceneManager()->createEntity( FlatSphere( stage ) );
        const CStageCaptureScope::SMeshLodBias defaults = CStageCaptureScope::GetMeshLodBias( *plain );
        ASSERT_TRUE( 1.0f == defaults.factor && 0 == defaults.maxDetailIndex && 99 == defaults.minDetailIndex );
        stage.GetSceneManager()->destroyEntity( plain );

        controllers.setTimeFactor( timeFactor );
        particleNode->detachObject( particles );
        stage.GetSceneManager()->destroyParticleSystem( particles );
        stage.GetSceneManager()->destroySceneNode( particleNode );
        DetachMesh( stage, entity );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoHidesOverlays( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: grid, axes, bounds and line objects shown in the stage are not in a transparent photo, the line object is with includeOverlays, and the interactive view keeps its grid" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 96 ) );
        CWorkbenchStage& stage = capture.GetStage();
        stage.SetGridVisible( true );
        stage.SetAxesVisible( true );
        COrbitController controller;
        controller.SetAspectRatio( 1.0f );
        controller.SetBounds( COrbitController::SVector3(), 1.0f );
        controller.ApplyPreset( COrbitController::VIEWPRESET_THREE_QUARTER );
        stage.ApplyController( controller );

        CWorkbenchStage::TLineVertexVector lines;
        CWorkbenchStage::AddBoxLines( lines, Ogre::AxisAlignedBox( -0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f ), 1.0f, 1.0f, 0.0f );
        CWorkbenchStage::FillLineObject( *stage.GetLineObject( "Bounds" ), lines );
        lines.clear();
        CWorkbenchStage::SLineVertex from = { -0.8f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f };
        CWorkbenchStage::SLineVertex to = { 0.8f, 0.3f, 0.0f, 0.0f, 1.0f, 1.0f };
        for ( UInt32 i=0; i<8; ++i )
        {
            from.y = to.y = -0.4f + 0.1f * (Float32) i;
            lines.push_back( from );
            lines.push_back( to );
        }
        CWorkbenchStage::FillLineObject( *stage.GetLineObject( "Normals" ), lines );

        // the view shows the grid and the lines
        IMAGE::TPixelMapPtr view, viewAfter;
        ASSERT_TRUE( capture.RenderStage( view ) );

        CPhotoboothCapture photo( stage, AsOgreWindow( GetMainTestWindow() ) );
        CPhotoboothResult result;
        CPhotoboothSettings settings = SmallPhoto( 96, 96, 1 );
        ASSERT_TRUE( photo.Run( settings, result ) && result.success && result.matted );
        ASSERT_TRUE( 0 == CountAlphaAbove( result.picture, 0 ) );
        settings.includeOverlays = true;
        CPhotoboothResult withOverlays;
        ASSERT_TRUE( photo.Run( settings, withOverlays ) );
        const UInt32 linePixels = CountAlphaAbove( withOverlays.picture, 128 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth: a photo with overlays has " << linePixels << " covered pixels, one without has none" );
        ASSERT_TRUE( linePixels > 20 );
        DumpPicture( withOverlays.picture, "photobooth_overlays_" + RendererKey() );

        // the view is as it was: same grid, nothing changed by the photos
        ASSERT_TRUE( stage.IsGridVisible() && stage.IsAxesVisible() );
        ASSERT_TRUE( capture.RenderStage( viewAfter ) && 0 == memcmp( view->GetDataPtr(), viewAfter->GetDataPtr(), view->GetPixelCount() * 4 ) );
        stage.SetGridVisible( false );
        IMAGE::TPixelMapPtr noGrid;
        ASSERT_TRUE( capture.RenderStage( noGrid ) && MeanDifference( view, noGrid ) > 0.1 );
        stage.ClearLineObjects();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoMatteBasics( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the corners of a transparent photo have alpha 0, the inside of an opaque sphere alpha 255, and a quad blended with alpha 0.5 in colour (200,100,50) gives alpha 128 +- 1 and that straight colour +- 2" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        MakePhotoMaterials();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        CWorkbenchStage& stage = capture.GetStage();
        stage.SetGridVisible( false );
        stage.SetAxesVisible( false );
        COrbitController controller;
        FrameFront( stage, 1.0f, 1.0f, controller );
        CPhotoboothCapture photo( stage, AsOgreWindow( GetMainTestWindow() ) );

        // the blended quad
        Ogre::Entity* quad = AttachMesh( stage, MakeQuad( stage, "PB7QuadBlend", BlendColour ), "PB7/VertexBlend", Ogre::Vector3::ZERO, 0.5f );
        CPhotoboothResult result;
        ASSERT_TRUE( photo.Run( SmallPhoto( 64, 64, 1 ), result ) );
        DetachMesh( stage, quad );
        Int32 centre[ 4 ], corner[ 4 ];
        ReadRgba( result.picture, 32, 32, centre );
        ReadRgba( result.picture, 0, 0, corner );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth: blended quad " << RendererKey() << ": rgba " << centre[ 0 ] << " " << centre[ 1 ] << " " << centre[ 2 ] << " " << centre[ 3 ] );
        ASSERT_TRUE( AbsDiff( centre[ 3 ], 128 ) <= 1 && AbsDiff( centre[ 0 ], 200 ) <= 2 && AbsDiff( centre[ 1 ], 100 ) <= 2 && AbsDiff( centre[ 2 ], 50 ) <= 2 );
        ASSERT_TRUE( 0 == corner[ 3 ] && 0 == corner[ 0 ] );
        ASSERT_TRUE( 0 == result.glowPixels );

        // the opaque lit sphere
        Ogre::Entity* sphere = AttachMesh( stage, LitSphere( stage ), "PB0/LitGrey", Ogre::Vector3::ZERO, 0.6f );
        FrameFront( stage, 1.0f, 1.0f, controller );
        ASSERT_TRUE( photo.Run( SmallPhoto( 64, 64, 1 ), result ) );
        DetachMesh( stage, sphere );
        ReadRgba( result.picture, 32, 32, centre );
        ASSERT_TRUE( 255 == centre[ 3 ] && centre[ 0 ] > 0 );
        for ( UInt32 c=0; c<4; ++c )
        {
            ReadRgba( result.picture, 0 == ( c & 1 ) ? 0 : 63, 0 == ( c & 2 ) ? 0 : 63, corner );
            ASSERT_TRUE( 0 == corner[ 3 ] );
        }
        DumpPicture( result.picture, "photobooth_sphere_" + RendererKey() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoEdgeAlpha( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: at supersample 4 the silhouette of an opaque sphere has alpha between 0 and 255 with the straight colour of the inside (no dark fringe), and with dilateColour the transparent neighbours of the edge carry the edge colour" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        MakePhotoMaterials();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        CWorkbenchStage& stage = capture.GetStage();
        COrbitController controller;
        FrameFront( stage, 1.0f, 1.0f, controller );
        Ogre::Entity* sphere = AttachMesh( stage, FlatSphere( stage ), "PB7/VertexOpaque", Ogre::Vector3::ZERO, 0.7f );
        CPhotoboothCapture photo( stage, AsOgreWindow( GetMainTestWindow() ) );
        CPhotoboothResult result, dilated;
        CPhotoboothSettings settings = SmallPhoto( 64, 64, 4 );
        ASSERT_TRUE( photo.Run( settings, result ) );
        settings.dilateColour = true;
        ASSERT_TRUE( photo.Run( settings, dilated ) );
        DetachMesh( stage, sphere );
        DumpPicture( result.picture, "photobooth_edge_" + RendererKey() );

        UInt32 edges = 0, fringes = 0, neighbours = 0, wrongNeighbours = 0;
        Float32 worst = 0.0f;
        const Int32 offsets[ 8 ][ 2 ] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }, { -1, -1 }, { 1, -1 }, { -1, 1 }, { 1, 1 } };
        for ( Int32 y=1; y<63; ++y )
        {
            for ( Int32 x=1; x<63; ++x )
            {
                Int32 p[ 4 ];
                ReadRgba( result.picture, x, y, p );
                if ( p[ 3 ] > 0 && p[ 3 ] < 255 )
                {
                    ++edges;
                    // the straight colour against an opaque neighbour
                    for ( UInt32 n=0; n<4; ++n )
                    {
                        Int32 q[ 4 ];
                        ReadRgba( result.picture, x + offsets[ n ][ 0 ], y + offsets[ n ][ 1 ], q );
                        if ( 255 == q[ 3 ] )
                        {
                            const Float32 difference = fabsf( Luminance( p ) - Luminance( q ) ) / Luminance( q );
                            worst = difference > worst ? difference : worst;
                            if ( difference > 0.03f )
                                ++fringes;
                            break;
                        }
                    }
                }
                Int32 d[ 4 ];
                ReadRgba( dilated.picture, x, y, d );
                if ( 0 == d[ 3 ] )
                {
                    // a transparent pixel next to the edge takes the colour of a covered neighbour
                    bool nextToEdge = false, matches = false;
                    for ( UInt32 n=0; n<8; ++n )
                    {
                        Int32 q[ 4 ];
                        ReadRgba( dilated.picture, x + offsets[ n ][ 0 ], y + offsets[ n ][ 1 ], q );
                        if ( q[ 3 ] > 0 )
                        {
                            nextToEdge = true;
                            matches = matches || ( q[ 0 ] == d[ 0 ] && q[ 1 ] == d[ 1 ] && q[ 2 ] == d[ 2 ] );
                        }
                    }
                    if ( nextToEdge )
                    {
                        ++neighbours;
                        if ( !matches )
                            ++wrongNeighbours;
                    }
                }
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth: " << edges << " edge pixels, " << fringes << " with a fringe, worst luminance difference " << worst
                   << "; " << neighbours << " transparent neighbours, " << wrongNeighbours << " without the edge colour" );
        ASSERT_TRUE( edges > 20 && 0 == fringes && neighbours > 20 && 0 == wrongNeighbours );
        ASSERT_TRUE( CountAlphaAbove( result.picture, 0 ) == CountAlphaAbove( dilated.picture, 0 ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoCompositeEquivalence( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the matte composited over a colour equals a direct render over that colour within 1 LSB per channel (supersample 1)" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        MakePhotoMaterials();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        CWorkbenchStage& stage = capture.GetStage();
        COrbitController controller;
        FrameFront( stage, 1.0f, 1.0f, controller );
        Ogre::Entity* sphere = AttachMesh( stage, LitSphere( stage ), "PB0/LitGrey", Ogre::Vector3( -0.3f, 0.0f, -0.5f ), 0.5f );
        Ogre::Entity* quad = AttachMesh( stage, MakeQuad( stage, "PB7QuadBlend", BlendColour ), "PB7/VertexBlend", Ogre::Vector3( 0.2f, 0.1f, 0.0f ), 0.5f );
        CPhotoboothCapture photo( stage, AsOgreWindow( GetMainTestWindow() ) );

        const Float32 backgrounds[ 3 ][ 3 ] = { { 0.2f, 0.6f, 0.9f }, { 1.0f, 1.0f, 1.0f }, { 0.05f, 0.0f, 0.3f } };
        Int32 worst = 0;
        bool ok = true;
        for ( UInt32 i=0; i<3; ++i )
        {
            CPhotoboothSettings settings = SmallPhoto( 64, 64, 1 );
            settings.transparent = false;
            memcpy( settings.backgroundColour, backgrounds[ i ], sizeof( backgrounds[ i ] ) );
            CPhotoboothResult direct, matted;
            ok = ok && photo.Run( settings, direct ) && !direct.matted;
            settings.separateMask = true;
            ok = ok && photo.Run( settings, matted ) && matted.matted;
            if ( !ok )
                break;
            ASSERT_TRUE( IMAGE::PSF_RGB == direct.picture->GetPixelStorageFormat() && IMAGE::PSF_RGB == matted.picture->GetPixelStorageFormat() );
            Float64 mean = 0.0;
            Int32 largest = 0;
            CompareBytes( direct.picture, matted.picture, mean, largest );
            worst = largest > worst ? largest : worst;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth: composite over background " << i << " " << RendererKey() << ": mean difference " << mean << ", largest " << largest );
        }
        DetachMesh( stage, quad );
        DetachMesh( stage, sphere );
        ASSERT_TRUE( ok && worst <= 1 );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

/** The smallest and largest value of every channel value over a set of pictures of the same size */
struct SChannelRange
{
    GUCEF::vector< UInt8 > lowest;
    GUCEF::vector< UInt8 > highest;

    void Add( const IMAGE::TPixelMapPtr& picture )
    {
        const size_t count = (size_t) picture->GetPixelCount() * picture->GetNumberOfChannelsPerPixel();
        const UInt8* data = static_cast< const UInt8* >( picture->GetDataPtr() );
        if ( lowest.empty() )
        {
            lowest.assign( data, data + count );
            highest.assign( data, data + count );
            return;
        }
        for ( size_t i=0; i<count; ++i )
        {
            lowest[ i ] = data[ i ] < lowest[ i ] ? data[ i ] : lowest[ i ];
            highest[ i ] = data[ i ] > highest[ i ] ? data[ i ] : highest[ i ];
        }
    }

    /** Pixels of which a channel value of the picture is more than the tolerance outside of the range */
    UInt32 CountPixelsOutside( const IMAGE::TPixelMapPtr& picture, Int32 tolerance ) const
    {
        const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
        const UInt8* data = static_cast< const UInt8* >( picture->GetDataPtr() );
        UInt32 pixels = 0;
        for ( UInt32 i=0; i<picture->GetPixelCount(); ++i )
        {
            bool outside = false;
            for ( UInt32 c=0; c<channels; ++c )
            {
                const size_t at = (size_t) i * channels + c;
                outside = outside || (Int32) data[ at ] < (Int32) lowest[ at ] - tolerance || (Int32) data[ at ] > (Int32) highest[ at ] + tolerance;
            }
            pixels += outside ? 1 : 0;
        }
        return pixels;
    }

    /** Pixels of which a channel value varies by more than the tolerance over the pictures */
    UInt32 CountPixelsThatVary( UInt32 channels, Int32 tolerance ) const
    {
        UInt32 pixels = 0;
        for ( size_t i=0; i + channels <= lowest.size(); i += channels )
        {
            bool varies = false;
            for ( UInt32 c=0; c<channels; ++c )
                varies = varies || (Int32) highest[ i + c ] - (Int32) lowest[ i + c ] > tolerance;
            pixels += varies ? 1 : 0;
        }
        return pixels;
    }
};

/**
 *  The single tile photo with the content where it is and moved by 1/128 of a render pixel in the 8 directions of the picture.
 *  A rasteriser places vertices on a grid of subpixels (1/256 of a pixel with 8 subpixel bits), so a sample that lies closer to a
 *  triangle edge, or to where two surfaces cross, is covered or not depending on how the vertex positions round. The pixels that
 *  differ between these photos are the ones that holds for; all others have one value.
 */
bool
TakeSubPixelRange( CPhotoboothCapture& photo, CWorkbenchStage& stage, const CPhotoboothSettings& settings, const IMAGE::TPixelMapPtr& unmoved, SChannelRange& range )
{
    Ogre::Camera* camera = stage.GetCamera();
    Ogre::SceneNode* content = stage.GetContentNode();
    const Ogre::Vector3 home = content->getPosition();
    const Float32 viewHeight = CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == settings.projection
                                   ? stage.GetMainOrthoHeight()
                                   : 2.0f * Ogre::Math::Tan( camera->getFOVy() * 0.5f ) * ( camera->getParentSceneNode()->_getDerivedPosition() - content->_getDerivedPosition() ).length();
    const Float32 step = viewHeight / (Float32) ( settings.height * settings.supersample ) / 128.0f;
    const Ogre::Quaternion orientation = camera->getParentSceneNode()->_getDerivedOrientation();
    const Ogre::Vector3 right = orientation * Ogre::Vector3::UNIT_X;
    const Ogre::Vector3 up = orientation * Ogre::Vector3::UNIT_Y;

    range.lowest.clear();
    range.highest.clear();
    range.Add( unmoved );
    bool ok = true;
    for ( Int32 y=-1; y<=1 && ok; ++y )
    {
        for ( Int32 x=-1; x<=1 && ok; ++x )
        {
            if ( 0 == x && 0 == y )
                continue;
            content->setPosition( home + right * ( step * (Float32) x ) + up * ( step * (Float32) y ) );
            CPhotoboothResult moved;
            ok = photo.Run( settings, moved ) && 1 == moved.tiles;
            if ( ok )
                range.Add( moved.picture );
        }
    }
    content->setPosition( home );
    return ok;
}

}

/*-------------------------------------------------------------------------*/

static void
TestPhotoTiledEqualsSingle( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: a 320x200 photo in render tiles of 64 and 100 equals the single tile photo, at supersample 1 and 2, perspective and orthographic: mean difference below 0.05 LSB, no channel value off by more than 2 from what the single tile photo has with the content within 1/128 render pixel of its place" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        MakePhotoMaterials();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        CWorkbenchStage& stage = capture.GetStage();
        stage.SetLightPreset( CWorkbenchStage::LIGHTPRESET_THREE_POINT );
        Ogre::Entity* sphere = AttachMesh( stage, LitSphere( stage ), "PB0/LitGrey", Ogre::Vector3( -0.4f, 0.1f, 0.0f ), 0.6f );
        Ogre::Entity* quad = AttachMesh( stage, MakeQuad( stage, "PB7QuadBlend", BlendColour ), "PB7/VertexBlend", Ogre::Vector3( 0.5f, -0.1f, 0.3f ), 0.45f );
        COrbitController controller;
        controller.SetAspectRatio( 320.0f / 200.0f );
        controller.SetBounds( COrbitController::SVector3(), 1.0f );
        controller.ApplyPreset( COrbitController::VIEWPRESET_THREE_QUARTER );
        stage.ApplyController( controller );
        CPhotoboothCapture photo( stage, AsOgreWindow( GetMainTestWindow() ) );

        const UInt32 tileSizes[ 2 ] = { 64, 100 };
        UInt32 failures = 0;
        for ( UInt32 projection=0; projection<2; ++projection )
        {
            for ( UInt32 s=1; s<=2; ++s )
            {
                CPhotoboothSettings settings = SmallPhoto( 320, 200, s );
                settings.projection = 0 == projection ? CWorkbenchViewLayout::PROJECTION_PERSPECTIVE : CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC;
                settings.maxRenderTile = 1024;
                CPhotoboothResult single;
                ASSERT_TRUE( photo.Run( settings, single ) && 1 == single.tiles );
                SChannelRange range;
                ASSERT_TRUE( TakeSubPixelRange( photo, stage, settings, single.picture, range ) );
                // edges and crossing surfaces only: the check below is exact for all but a few pixels
                const UInt32 undecided = range.CountPixelsThatVary( single.picture->GetNumberOfChannelsPerPixel(), 2 );
                ASSERT_TRUE( undecided < single.picture->GetPixelCount() / 200 );
                for ( UInt32 t=0; t<2; ++t )
                {
                    settings.maxRenderTile = tileSizes[ t ];
                    CPhotoboothResult tiled;
                    ASSERT_TRUE( photo.Run( settings, tiled ) && tiled.tiles > 1 && tileSizes[ t ] == tiled.renderTileSize );
                    Float64 mean = 0.0;
                    Int32 largest = 0;
                    CompareBytes( single.picture, tiled.picture, mean, largest );
                    const UInt32 outside = range.CountPixelsOutside( tiled.picture, 2 );
                    const bool ok = mean < 0.05 && 0 == outside;
                    if ( !ok )
                    {
                        ++failures;
                        DumpPicture( single.picture, "photobooth_single_" + RendererKey() + "_" + CORE::UInt32ToString( projection ) + "_" + CORE::UInt32ToString( s ) );
                        DumpPicture( tiled.picture, "photobooth_tiled_" + RendererKey() + "_" + CORE::UInt32ToString( projection ) + "_" + CORE::UInt32ToString( s ) + "_" + CORE::UInt32ToString( tileSizes[ t ] ) );
                    }
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth tiled | " << RendererKey() << " | " << ( 0 == projection ? "perspective" : "orthographic" ) << " | supersample " << s
                               << " | tile " << tileSizes[ t ] << " | " << tiled.tiles << " tiles | mean " << mean << " | largest " << largest
                               << " | undecided pixels " << undecided << " | pixels off by more than 2 from the range " << outside << ( ok ? " | ok" : " | FAIL" ) );
                }
            }
        }
        DetachMesh( stage, quad );
        DetachMesh( stage, sphere );
        stage.SetLightPreset( CWorkbenchStage::LIGHTPRESET_STUDIO );
        ASSERT_TRUE( 0 == failures );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoPngThroughVfs( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: a photo is written as PNG through the VFS atomically, and an existing file is not replaced" )
    try
    {
        const CORE::CString dir = MakeCleanTestDir( "photobooth_png" );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        vfs.UnmountArchiveByName( "pb7png" );
        ASSERT_TRUE( vfs.AddRoot( dir, "pb7png", true, false, "pb7png" ) );
        IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 3, 2, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) );
        memset( picture->GetDataPtr(), 77, 3 * 2 * 4 );
        CORE::CString problem;
        ASSERT_TRUE( CPhotoboothCapture::WritePng( *picture, "pb7png/photo.png", problem ) && problem.IsNULLOrEmpty() );
        const CORE::CString native = CORE::CombinePath( dir, "photo.png" );
        CORE::CDynamicBuffer first;
        ASSERT_TRUE( first.LoadContentFromFile( native ) && first.GetDataSize() > 8 && 0 == memcmp( first.GetConstBufferPtr(), "\x89PNG", 4 ) );
        memset( picture->GetDataPtr(), 12, 3 * 2 * 4 );
        ASSERT_FALSE( CPhotoboothCapture::WritePng( *picture, "pb7png/photo.png", problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        CORE::CDynamicBuffer second;
        ASSERT_TRUE( second.LoadContentFromFile( native ) && second.GetDataSize() == first.GetDataSize() && 0 == memcmp( first.GetConstBufferPtr(), second.GetConstBufferPtr(), first.GetDataSize() ) );
        vfs.UnmountArchiveByName( "pb7png" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A transparent photo of a real model when GUCEF_TEST_PHOTOBOOTH_MODEL names a model file of the disk; written to GUCEF_TEST_PHOTOBOOTH_OUT */
static void
TakeRealModelPhoto( void )
{GUCEF_TRACE;

    const char* modelPath = ::getenv( "GUCEF_TEST_PHOTOBOOTH_MODEL" );
    const char* outPath = ::getenv( "GUCEF_TEST_PHOTOBOOTH_OUT" );
    if ( GUCEF_NULL == modelPath || '\0' == modelPath[ 0 ] || GUCEF_NULL == outPath || '\0' == outPath[ 0 ] || !HaveWindow() )
        return;
    GUCEF_TESTFW_TESTCASE( "Photobooth: a transparent photo of the model of GUCEF_TEST_PHOTOBOOTH_MODEL" )
    try
    {
        const CORE::CString model( modelPath );
        const CORE::CString dir = CORE::StripFilename( model );
        const CORE::CString file = CORE::ExtractFilename( model );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "pb7model", dir ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "/pb7model/" + file, relative );
        ASSERT_TRUE( !group.IsNULLOrEmpty() );
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 256 ) );
        CWorkbenchStage& stage = capture.GetStage();
        CModelView view( stage );
        ASSERT_TRUE( view.LoadMesh( group, relative ) );
        COrbitController controller;
        controller.SetAspectRatio( 1.0f );
        view.FrameInController( controller );
        controller.ApplyPreset( COrbitController::VIEWPRESET_THREE_QUARTER );
        view.Update( controller );
        stage.ApplyController( controller );
        stage.SetLightPreset( CWorkbenchStage::LIGHTPRESET_THREE_POINT );

        CPhotoboothCapture photo( stage, AsOgreWindow( GetMainTestWindow() ) );
        CPhotoboothSettings settings;
        settings.width = 1024;
        settings.height = 1024;
        settings.supersample = 2;
        CPhotoboothResult result;
        ASSERT_TRUE( photo.Run( settings, result ) );
        CORE::CString problem;
        const CORE::CString target = CORE::CombinePath( outPath, CORE::StripFileExtention( file ) + "_photo.png" );
        ASSERT_TRUE( IMAGE::CPngImageCodec::WritePixelMapToFile( *result.picture, target, problem ) );
        // the view the photo was taken of, beside it, for the eyes
        stage.SetGridVisible( false );
        stage.SetAxesVisible( false );
        IMAGE::TPixelMapPtr shown;
        if ( capture.RenderStage( shown ) )
            IMAGE::CPngImageCodec::WritePixelMapToFile( *shown, CORE::CombinePath( outPath, CORE::StripFileExtention( file ) + "_view.png" ), problem );

        // the same with the shadows of the rig: transparent, over a grey, and the view
        CStageLightRig shadowRig;
        ASSERT_TRUE( CStageLightRig::MakeSeeded( (UInt32) CWorkbenchStage::LIGHTPRESET_THREE_POINT, shadowRig ) );
        shadowRig.shadows = true;
        stage.SetLightRig( shadowRig );
        ASSERT_TRUE( stage.AreShadowsActive() );
        CPhotoboothResult shadowed;
        ASSERT_TRUE( photo.Run( settings, shadowed ) );
        ASSERT_TRUE( IMAGE::CPngImageCodec::WritePixelMapToFile( *shadowed.picture, CORE::CombinePath( outPath, CORE::StripFileExtention( file ) + "_shadow_photo.png" ), problem ) );
        CPhotoboothSettings overGrey( settings );
        overGrey.transparent = false;
        overGrey.backgroundColour[ 0 ] = overGrey.backgroundColour[ 1 ] = overGrey.backgroundColour[ 2 ] = 0.55f;
        CPhotoboothResult shadowedGrey;
        ASSERT_TRUE( photo.Run( overGrey, shadowedGrey ) );
        ASSERT_TRUE( IMAGE::CPngImageCodec::WritePixelMapToFile( *shadowedGrey.picture, CORE::CombinePath( outPath, CORE::StripFileExtention( file ) + "_shadow_photo_grey.png" ), problem ) );
        IMAGE::TPixelMapPtr shownShadowed;
        if ( capture.RenderStage( shownShadowed ) )
            IMAGE::CPngImageCodec::WritePixelMapToFile( *shownShadowed, CORE::CombinePath( outPath, CORE::StripFileExtention( file ) + "_shadow_view.png" ), problem );
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: shadow photo of " << model << ": " << shadowed.tiles << " tiles, rendered in " << shadowed.renderMs << " ms (without shadows "
                   << result.renderMs << " ms), " << stage.GetShadowCasterCount() << " shadow casting lights" );
        stage.SetLightPreset( CWorkbenchStage::LIGHTPRESET_THREE_POINT );

        Int32 corner[ 4 ];
        ReadRgba( result.picture, 0, 0, corner );
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: photo of " << model << " written to " << target << ": " << result.tiles << " tiles, rendered in " << result.renderMs
                   << " ms, processed in " << result.processMs << " ms, " << CountAlphaAbove( result.picture, 0 ) << " covered pixels, corner alpha " << corner[ 3 ] );
        ASSERT_TRUE( 0 == corner[ 3 ] && CountAlphaAbove( result.picture, 0 ) > 1000 );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

const UInt8 RedTexel[ 4 ] = { 255, 0, 0, 255 };
const UInt8 BlueTexel[ 4 ] = { 0, 0, 255, 255 };
const Float32 UncoveredColour[ 3 ] = { 0.2f, 0.6f, 0.4f };

/** An RGBA picture of two texels side by side */
IMAGE::TPixelMapPtr
MakePair( const UInt8 left[ 4 ], const UInt8 right[ 4 ] )
{
    IMAGE::TPixelMapPtr map( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 2, 1, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) );
    memcpy( map->GetDataPtr(), left, 4 );
    memcpy( static_cast< UInt8* >( map->GetDataPtr() ) + 4, right, 4 );
    return map;
}

bool
RgbaNear( const IMAGE::TPixelMapPtr& picture, UInt32 x, UInt32 y, Int32 r, Int32 g, Int32 b, Int32 a, Int32 tolerance )
{
    Int32 p[ 4 ] = { 0, 0, 0, 255 };
    ReadRgba( picture, x, y, p );
    const bool ok = AbsDiff( p[ 0 ], r ) <= tolerance && AbsDiff( p[ 1 ], g ) <= tolerance && AbsDiff( p[ 2 ], b ) <= tolerance &&
                    ( IMAGE::PSF_RGB == picture->GetPixelStorageFormat() || AbsDiff( p[ 3 ], a ) <= tolerance );
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: pixel " << x << "," << y << " is " << p[ 0 ] << "," << p[ 1 ] << "," << p[ 2 ] << "," << p[ 3 ]
                         << ", expected " << r << "," << g << "," << b << "," << a );
    return ok;
}

/** What the placement of a 2x1 picture has to be, and pixels of the photo: where the two texel centres fall and a place it leaves uncovered (x < 0: none) */
struct SFitCase
{
    UInt32 width, height;
    CPhotoBackgroundCompositor::EImageFit fit;
    Int32 left, top;
    UInt32 placedWidth, placedHeight;
    Int32 redX, blueX, row;
    Int32 uncoveredX, uncoveredY;
};

const SFitCase FitCases[] =
{
    { 300, 100, CPhotoBackgroundCompositor::IMAGEFIT_FIT,       50,    0, 200, 100, 100, 199, 50,  20,  50 },
    { 300, 100, CPhotoBackgroundCompositor::IMAGEFIT_FILL,       0,  -25, 300, 150,  75, 224, 50,  -1,  -1 },
    { 300, 100, CPhotoBackgroundCompositor::IMAGEFIT_STRETCH,    0,    0, 300, 100,  75, 224, 50,  -1,  -1 },
    { 300, 100, CPhotoBackgroundCompositor::IMAGEFIT_CENTRE,   149,   49,   2,   1, 149, 150, 49, 148,  49 },
    { 100, 300, CPhotoBackgroundCompositor::IMAGEFIT_FIT,        0,  125, 100,  50,  25,  74, 150, 50,  60 },
    { 100, 300, CPhotoBackgroundCompositor::IMAGEFIT_FILL,    -250,    0, 600, 300,   2,  97, 150, -1,  -1 },
    { 100, 300, CPhotoBackgroundCompositor::IMAGEFIT_STRETCH,    0,    0, 100, 300,  25,  74, 150, -1,  -1 },
    { 100, 300, CPhotoBackgroundCompositor::IMAGEFIT_CENTRE,    49,  149,   2,   1,  49,  50, 149, 50, 150 }
};
const UInt32 FitCaseCount = sizeof( FitCases ) / sizeof( FitCases[ 0 ] );

/** In the filled portrait photo only the middle of the pair is left: red fades into blue across it */
bool
CheckFitPixels( const IMAGE::TPixelMapPtr& picture, const SFitCase& c, Int32 tolerance )
{
    bool ok = true;
    if ( CPhotoBackgroundCompositor::IMAGEFIT_FILL == c.fit && 100 == c.width )
    {
        Int32 l[ 4 ], r[ 4 ];
        ReadRgba( picture, c.redX, c.row, l );
        ReadRgba( picture, c.blueX, c.row, r );
        ok = l[ 0 ] > l[ 2 ] && r[ 2 ] > r[ 0 ] && l[ 1 ] <= tolerance && r[ 1 ] <= tolerance;
    }
    else
        ok = RgbaNear( picture, c.redX, c.row, 255, 0, 0, 255, tolerance ) && RgbaNear( picture, c.blueX, c.row, 0, 0, 255, 255, tolerance );
    if ( c.uncoveredX >= 0 )
        ok = RgbaNear( picture, c.uncoveredX, c.uncoveredY, ToByte( UncoveredColour[ 0 ] ), ToByte( UncoveredColour[ 1 ] ), ToByte( UncoveredColour[ 2 ] ), 255, 1 ) && ok;
    return ok;
}

/** The VFS mount of a folder of the tests, gone again with the object */
class CTestMount
{
    public:

    CTestMount( const CORE::CString& name, const CORE::CString& dir ) : m_name( name )
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        vfs.UnmountArchiveByName( m_name );
        m_mounted = vfs.AddRoot( dir, m_name, true, false, m_name );
    }

    ~CTestMount()
    {
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_name );
    }

    bool IsMounted( void ) const { return m_mounted; }

    private:

    CORE::CString m_name;
    bool m_mounted;
};

bool
LoadNative( const CORE::CString& dir, const CORE::CString& file, CORE::CDynamicBuffer& data )
{
    data.Clear( true );
    return data.LoadContentFromFile( CORE::CombinePath( dir, file ) ) && data.GetDataSize() > 0;
}

bool
SameBytes( const CORE::CDynamicBuffer& a, const CORE::CDynamicBuffer& b )
{
    return a.GetDataSize() == b.GetDataSize() && 0 == memcmp( a.GetConstBufferPtr(), b.GetConstBufferPtr(), a.GetDataSize() );
}

/** Whether a pixel map has the size and the pixels of an expected map of RGBA or RGB bytes (alpha 255 for RGB) */
bool
SamePixels( const IMAGE::TPixelMapPtr& expected, const IMAGE::TPixelMapPtr& actual, const char* what, UInt32 level )
{
    if ( expected.IsNULL() || actual.IsNULL() || expected->GetWidthInPixels() != actual->GetWidthInPixels() || expected->GetHeightInPixels() != actual->GetHeightInPixels() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << what << " level " << level << " has another size or is not there" );
        return false;
    }
    UInt32 differing = 0;
    for ( UInt32 y=0; y<expected->GetHeightInPixels(); ++y )
    {
        for ( UInt32 x=0; x<expected->GetWidthInPixels(); ++x )
        {
            Int32 e[ 4 ] = { 0, 0, 0, 255 }, a[ 4 ] = { 0, 0, 0, 255 };
            ReadRgba( expected, x, y, e );
            ReadRgba( actual, x, y, a );
            if ( e[ 0 ] != a[ 0 ] || e[ 1 ] != a[ 1 ] || e[ 2 ] != a[ 2 ] || e[ 3 ] != a[ 3 ] )
                ++differing;
        }
    }
    if ( differing > 0 )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << what << " level " << level << " differs in " << differing << " pixels" );
    return 0 == differing;
}

class CVfsLevelProvider : public IMAGE::CIMipLevelFileProvider
{
    public:

    explicit CVfsLevelProvider( const CORE::CString& folder ) : m_folder( folder ) {}

    virtual bool GetFile( const CORE::CString& fileName, CORE::CDynamicBuffer& bytes ) GUCEF_VIRTUAL_OVERRIDE
    {
        return VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, m_folder + "/" + fileName, "rb" );
    }

    private:

    CORE::CString m_folder;
};

/** The levels a shot of the picture has to have */
bool
ExpectedLevels( const CPhotoboothSettings& settings, const IMAGE::TPixelMapPtr& picture, IMAGE::CMipChainGenerator::TPixelMapPtrVector& levels )
{
    if ( !IMAGE::CMipChainGenerator::Generate( *picture, settings.mipChain, levels ) )
        return false;
    levels[ 0 ] = picture;
    for ( size_t i=1; i<levels.size(); ++i )
        if ( settings.dilateColour && picture->GetHasAlpha() && !IMAGE::CChannelOperations::DilateColour( *levels[ i ], 0 ) )
            return false;
    return true;
}

bool
CompareLevels( const IMAGE::CImage& image, const IMAGE::CMipChainGenerator::TPixelMapPtrVector& expected, const char* what )
{
    if ( 1 != image.GetFrameCount() || (size_t) image.GetMipmapLevels( 0 ) != expected.size() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << what << " has not " << (UInt32) expected.size() << " levels" );
        return false;
    }
    bool ok = true;
    for ( UInt32 i=0; i<(UInt32) expected.size(); ++i )
        ok = SamePixels( expected[ i ], image.GetPixelMap( 0, i ), what, i ) && ok;
    return ok;
}

/** Reads every mip file of the shot back through its codec and compares all levels; the PNG files where there is a PNG decoder */
bool
CheckShotFiles( const CPhotoboothSettings& settings, const CPhotoboothResult& result, const CORE::CString& dir, const CORE::CString& vfsFolder )
{
    IMAGE::CMipChainGenerator::TPixelMapPtrVector expected;
    if ( !ExpectedLevels( settings, result.picture, expected ) )
        return false;
    bool ok = true;
    CORE::CDynamicBuffer data;
    const CORE::CString& base = result.baseName;
    if ( settings.mipDds )
    {
        IMAGE::CImage image;
        IMAGE::CDdsImageCodec codec;
        ok = LoadNative( dir, base + ".dds", data ) && ok;
        CORE::CDynamicBufferAccess access( data );
        ok = codec.Decode( access, image ) && CompareLevels( image, expected, "DDS" ) && ok;
    }
    if ( settings.mipKtx2 )
    {
        IMAGE::CImage image;
        IMAGE::CKtx2ImageCodec codec;
        ok = LoadNative( dir, base + ".ktx2", data ) && ok;
        CORE::CDynamicBufferAccess access( data );
        ok = codec.Decode( access, image ) && CompareLevels( image, expected, "KTX2" ) && ok;
    }
    if ( settings.mipGupImg )
    {
        IMAGE::CImage image;
        IMAGE::CGupImgImageCodec codec;
        ok = LoadNative( dir, base + ".gupimg", data ) && ok;
        CORE::CDynamicBufferAccess access( data );
        ok = codec.Decode( access, image ) && CompareLevels( image, expected, "gupimg" ) && IMAGE::PSF_RGBA == image.GetPixelMap( 0, 0 )->GetPixelStorageFormat() && ok;
    }
    IMAGE::CImageCodecCapabilities::SImageCodecInfo png;
    const bool canReadPng = IMAGE::CImageCodecCapabilities::TryGetCodec( "png", png ) && png.canDecode;
    if ( !canReadPng )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: there is no PNG decoder, the PNG files are not read back" );
        return ok;
    }
    CORE::CString problem;
    IMAGE::TPixelMapPtr pixels;
    if ( settings.png )
        ok = CWorkbenchImageReader::ReadPixelMap( vfsFolder + "/" + base + ".png", pixels, problem ) && SamePixels( result.picture, pixels, "PNG", 0 ) && ok;
    if ( settings.separateMask )
    {
        ok = CWorkbenchImageReader::ReadPixelMap( vfsFolder + "/" + base + "_mask.png", pixels, problem ) && ok;
        UInt32 differing = 0;
        for ( UInt32 y=0; ok && y<result.picture->GetHeightInPixels(); ++y )
            for ( UInt32 x=0; x<result.picture->GetWidthInPixels(); ++x )
            {
                Int32 p[ 4 ];
                ReadRgba( pixels, x, y, p );
                if ( p[ 0 ] != (Int32) static_cast< const UInt8* >( result.coverage->GetDataPtr() )[ (size_t) y * result.picture->GetWidthInPixels() + x ] )
                    ++differing;
            }
        ok = 0 == differing && ok;
    }
    if ( settings.mipPngPerLevel )
    {
        CORE::CDStoreCodecRegistry::TDStoreCodecPtr json;
        CORE::CDataNode index;
        IMAGE::CImage image;
        CVfsLevelProvider provider( vfsFolder );
        ok = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", json, false ) &&
             json->BuildDataTree( &index, CORE::CombinePath( dir, base + ".mips.json" ) ) &&
             IMAGE::CMipLevelFileSet::Decode( index, provider, image ) && (size_t) image.GetMipmapLevels( 0 ) == expected.size() && ok;
        for ( UInt32 i=0; ok && i<(UInt32) expected.size(); ++i )
        {
            IMAGE::TPixelMapPtr level;
            ok = CWorkbenchImageReader::ConvertToRgba8( *image.GetPixelMap( 0, i ), level, problem ) && SamePixels( expected[ i ], level, "PNG per level", i );
        }
    }
    return ok;
}

/** A photo made by hand: a disc with a soft edge in a picture of a size that is not a power of two */
void
MakePhotoResult( UInt32 width, UInt32 height, bool alpha, CPhotoboothResult& result )
{
    result.Clear();
    result.success = true;
    result.picture = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, alpha ? IMAGE::PSF_RGBA : IMAGE::PSF_RGB, DATATYPE_UINT8 ) );
    result.coverage = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, DATATYPE_UINT8 ) );
    const UInt32 channels = alpha ? 4 : 3;
    UInt8* data = static_cast< UInt8* >( result.picture->GetDataPtr() );
    UInt8* coverage = static_cast< UInt8* >( result.coverage->GetDataPtr() );
    for ( UInt32 y=0; y<height; ++y )
    {
        for ( UInt32 x=0; x<width; ++x )
        {
            const Float32 dx = (Float32) x - 0.5f * (Float32) width;
            const Float32 dy = (Float32) y - 0.5f * (Float32) height;
            Float32 a = ( 0.4f * (Float32) height - sqrtf( dx * dx + dy * dy ) ) / 3.0f;
            a = a < 0.0f ? 0.0f : ( a > 1.0f ? 1.0f : a );
            UInt8* p = data + ( (size_t) y * width + x ) * channels;
            p[ 0 ] = (UInt8) ( x * 255 / width );
            p[ 1 ] = (UInt8) ( y * 255 / height );
            p[ 2 ] = 90;
            if ( alpha )
                p[ 3 ] = (UInt8) ( a * 255.0f + 0.5f );
            coverage[ (size_t) y * width + x ] = (UInt8) ( a * 255.0f + 0.5f );
        }
    }
    result.tiles = 1;
    result.hasPivot = true;
    result.pivotX = 0.5f * (Float32) width;
    result.pivotY = 0.75f * (Float32) height;
    result.boundsX = 1;
    result.boundsY = 2;
    result.boundsWidth = 3;
    result.boundsHeight = 4;
    CStageLightRig::MakeSeeded( 1, result.lightRig );
}

void
AllOutputs( CPhotoboothSettings& settings )
{
    settings.png = true;
    settings.separateMask = true;
    settings.mipsEnabled = true;
    settings.mipPngPerLevel = true;
    settings.mipGupImg = true;
    settings.mipDds = true;
    settings.mipKtx2 = true;
    settings.sidecar = true;
}

}

/*-------------------------------------------------------------------------*/

static void
TestBackgroundPlacement( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: a 2x1 picture in every fit mode at 300x100 and 100x300 is placed as expected, and the fitted picture has its colours and the uncovered colour at known pixels" )
    try
    {
        const IMAGE::TPixelMapPtr pair = MakePair( RedTexel, BlueTexel );
        for ( UInt32 i=0; i<FitCaseCount; ++i )
        {
            const SFitCase& c = FitCases[ i ];
            CPhotoBackgroundCompositor::SPlacement placement;
            ASSERT_TRUE( CPhotoBackgroundCompositor::ComputePlacement( 2, 1, c.width, c.height, c.fit, placement ) );
            ASSERT_TRUE( c.left == placement.left && c.top == placement.top && c.placedWidth == placement.width && c.placedHeight == placement.height );
            CPhotoBackgroundCompositor compositor;
            CORE::CString problem;
            ASSERT_TRUE( compositor.SetImage( *pair, c.width, c.height, c.fit, UncoveredColour, problem ) );
            ASSERT_FALSE( compositor.HasAlpha() );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth: fit case " << i << " " << CPhotoBackgroundCompositor::GetFitName( c.fit ) << " at " << c.width << "x" << c.height );
            // the output pixel next to a texel centre sits a hundredth of a texel off it: filtered in linear light that is some 20 steps of sRGB
            ASSERT_TRUE( CheckFitPixels( compositor.GetCanvas(), c, 24 ) );
            CPhotoBackgroundCompositor::EImageFit named = CPhotoBackgroundCompositor::IMAGEFIT_COUNT;
            ASSERT_TRUE( CPhotoBackgroundCompositor::TryGetFit( CPhotoBackgroundCompositor::GetFitName( c.fit ), named ) && named == c.fit );
        }
        CPhotoBackgroundCompositor::SPlacement placement;
        ASSERT_FALSE( CPhotoBackgroundCompositor::ComputePlacement( 0, 1, 10, 10, CPhotoBackgroundCompositor::IMAGEFIT_FIT, placement ) );
        ASSERT_FALSE( CPhotoBackgroundCompositor::ComputePlacement( 1, 1000000, 16384, 16384, CPhotoBackgroundCompositor::IMAGEFIT_FILL, placement ) );

        // a picture filled far past the photo is cropped before it is filtered: the part that shows is where the whole picture puts it
        IMAGE::TPixelMapPtr stripes( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 400, 40, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) );
        UInt8* s = static_cast< UInt8* >( stripes->GetDataPtr() );
        for ( UInt32 i=0; i<400 * 40; ++i )
            memcpy( s + i * 4, ( i % 400 ) < 200 ? RedTexel : BlueTexel, 4 );
        CPhotoBackgroundCompositor compositor;
        CORE::CString problem;
        ASSERT_TRUE( compositor.SetImage( *stripes, 64, 64, CPhotoBackgroundCompositor::IMAGEFIT_FILL, UncoveredColour, problem ) );
        ASSERT_TRUE( RgbaNear( compositor.GetCanvas(), 4, 30, 255, 0, 0, 255, 4 ) && RgbaNear( compositor.GetCanvas(), 60, 30, 0, 0, 255, 255, 4 ) );

        // alpha: a transparent texel contributes no colour, the canvas keeps its alpha and the composite is a + ( 1 - a ) * bg.a
        const UInt8 clearGreen[ 4 ] = { 0, 255, 0, 0 };
        const IMAGE::TPixelMapPtr half = MakePair( RedTexel, clearGreen );
        ASSERT_TRUE( compositor.SetImage( *half, 64, 32, CPhotoBackgroundCompositor::IMAGEFIT_STRETCH, UncoveredColour, problem ) && compositor.HasAlpha() );
        Int32 middle[ 4 ];
        ReadRgba( compositor.GetCanvas(), 32, 16, middle );
        ASSERT_TRUE( middle[ 3 ] > 80 && middle[ 3 ] < 175 && middle[ 0 ] >= 250 && middle[ 1 ] <= 4 );
        IMAGE::TPixelMapPtr halves( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 64, 32, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) );
        for ( UInt32 i=0; i<64 * 32; ++i )
            memcpy( static_cast< UInt8* >( halves->GetDataPtr() ) + i * 4, ( i % 64 ) < 32 ? RedTexel : clearGreen, 4 );
        ASSERT_TRUE( compositor.SetImage( *halves, 64, 32, CPhotoBackgroundCompositor::IMAGEFIT_CENTRE, UncoveredColour, problem ) && compositor.HasAlpha() );
        IMAGE::TPixelMapPtr tile( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 64, 32, IMAGE::PSF_RGBA, static_cast< TBuildinDataType >( GUCEF_DATATYPE_FLOAT32 ) ) );
        Float32* t = static_cast< Float32* >( tile->GetDataPtr() );
        memset( t, 0, 64 * 32 * 4 * sizeof( Float32 ) );
        // a half covering white texel at the right, where the picture lets through, and one at the left, where it does not
        const size_t right = ( 16 * 64 + 62 ) * 4;
        const size_t left = ( 16 * 64 + 1 ) * 4;
        t[ right ] = t[ right+1 ] = t[ right+2 ] = t[ right+3 ] = 0.5f;
        t[ left ] = t[ left+1 ] = t[ left+2 ] = t[ left+3 ] = 0.5f;
        IMAGE::TPixelMapPtr rgba( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 64, 32, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) );
        IMAGE::TPixelMapPtr rgb( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 64, 32, IMAGE::PSF_RGB, DATATYPE_UINT8 ) );
        IMAGE::TPixelMapPtr coverage( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 64, 32, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, DATATYPE_UINT8 ) );
        ASSERT_FALSE( compositor.Composite( *tile, *rgb, 0, 0 ) );
        ASSERT_TRUE( compositor.Composite( *tile, *rgba, 0, 0, coverage.GetPointerAlways() ) );
        ASSERT_TRUE( RgbaNear( rgba, 62, 16, 255, 255, 255, 128, 1 ) && RgbaNear( rgba, 1, 16, 255, 128, 128, 255, 1 ) && RgbaNear( rgba, 40, 2, 0, 0, 0, 0, 0 ) && RgbaNear( rgba, 4, 2, 255, 0, 0, 255, 0 ) );
        ASSERT_TRUE( 128 == static_cast< const UInt8* >( coverage->GetDataPtr() )[ 16 * 64 + 62 ] && 0 == static_cast< const UInt8* >( coverage->GetDataPtr() )[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBackgroundPreview( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the rectangle of the preview has the corners of the placement and shows the picture there; squares of greys show where the photo is transparent; several views and the photo have neither" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        CWorkbenchStage& stage = capture.GetStage();
        stage.SetGridVisible( false );
        stage.SetAxesVisible( false );
        stage.SetBackgroundColour( UncoveredColour[ 0 ], UncoveredColour[ 1 ], UncoveredColour[ 2 ] );
        ASSERT_FALSE( stage.IsTransparencyBackdropVisible() );
        const IMAGE::TPixelMapPtr pair = MakePair( RedTexel, BlueTexel );
        for ( UInt32 i=0; i<FitCaseCount; ++i )
        {
            const SFitCase& c = FitCases[ i ];
            ASSERT_TRUE( stage.Resize( c.width, c.height ) );
            stage.SetBackgroundOutputSize( c.width, c.height );
            ASSERT_TRUE( stage.SetBackgroundImage( pair, c.fit ) && stage.HasBackgroundImage() );
            Float32 left = 0, top = 0, right = 0, bottom = 0;
            ASSERT_TRUE( stage.GetBackgroundImageCorners( left, top, right, bottom ) );
            ASSERT_TRUE( fabsf( ( left + 1.0f ) * 0.5f * (Float32) c.width - (Float32) c.left ) < 0.01f );
            ASSERT_TRUE( fabsf( ( 1.0f - top ) * 0.5f * (Float32) c.height - (Float32) c.top ) < 0.01f );
            ASSERT_TRUE( fabsf( ( right - left ) * 0.5f * (Float32) c.width - (Float32) c.placedWidth ) < 0.01f );
            ASSERT_TRUE( fabsf( ( top - bottom ) * 0.5f * (Float32) c.height - (Float32) c.placedHeight ) < 0.01f );
            IMAGE::TPixelMapPtr shown;
            ASSERT_TRUE( capture.RenderStage( shown ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth: preview case " << i << " " << RendererKey() );
            DumpPicture( shown, "photobooth_preview_" + RendererKey() + "_" + CORE::UInt32ToString( i ) );
            // a magnified pair is filtered linearly by the GPU: the two pixels of the centre mode and the middle of the portrait fill included
            ASSERT_TRUE( CheckFitPixels( shown, c, 16 ) );
        }
        ASSERT_FALSE( stage.IsTransparencyBackdropVisible() );

        // the frame of the photo: the picture is placed in the view of the frame, and for centre in pixels of the photo
        ASSERT_TRUE( stage.Resize( 200, 100 ) );
        stage.SetViewFrameAspect( 1.0f );
        stage.SetBackgroundOutputSize( 4, 4 );
        ASSERT_TRUE( stage.SetBackgroundImage( pair, CPhotoBackgroundCompositor::IMAGEFIT_CENTRE ) );
        Float32 left = 0, top = 0, right = 0, bottom = 0;
        ASSERT_TRUE( stage.GetBackgroundImageCorners( left, top, right, bottom ) );
        ASSERT_TRUE( fabsf( left + 0.5f ) < 1e-6f && fabsf( right - 0.5f ) < 1e-6f && fabsf( top - 0.5f ) < 1e-6f && fabsf( bottom ) < 1e-6f );
        IMAGE::TPixelMapPtr shown;
        ASSERT_TRUE( capture.RenderStage( shown ) );
        ASSERT_TRUE( RgbaNear( shown, 80, 37, 255, 0, 0, 255, 70 ) && RgbaNear( shown, 20, 50, 18, 19, 23, 255, 2 ) );
        stage.SetViewFrameAspect( 0.0f );
        stage.SetBackgroundOutputSize( 0, 0 );

        // a transparent background: squares of two greys, 12 pixels each
        ASSERT_TRUE( stage.SetBackgroundImage( IMAGE::TPixelMapPtr(), CPhotoBackgroundCompositor::IMAGEFIT_FILL ) && !stage.HasBackgroundImage() );
        ASSERT_FALSE( stage.GetBackgroundImageCorners( left, top, right, bottom ) );
        ASSERT_TRUE( stage.Resize( 96, 96 ) );
        stage.SetBackgroundColour( 0.9f, 0.1f, 0.1f, 0.0f );
        ASSERT_TRUE( stage.IsTransparencyBackdropVisible() );
        ASSERT_TRUE( capture.RenderStage( shown ) );
        DumpPicture( shown, "photobooth_checker_" + RendererKey() );
        ASSERT_TRUE( RgbaNear( shown, 6, 6, 204, 204, 204, 255, 1 ) && RgbaNear( shown, 18, 6, 153, 153, 153, 255, 1 ) );
        ASSERT_TRUE( RgbaNear( shown, 6, 18, 153, 153, 153, 255, 1 ) && RgbaNear( shown, 18, 18, 204, 204, 204, 255, 1 ) );
        // wireframe draws the content as lines, not the backdrop
        stage.SetWireframe( true );
        ASSERT_TRUE( capture.RenderStage( shown ) && RgbaNear( shown, 6, 6, 204, 204, 204, 255, 1 ) );
        stage.SetWireframe( false );

        // the photo renders neither the squares nor the picture
        CPhotoboothCapture photo( stage, AsOgreWindow( GetMainTestWindow() ) );
        CPhotoboothResult result;
        ASSERT_TRUE( photo.Run( SmallPhoto( 32, 32, 1 ), result ) );
        ASSERT_TRUE( 0 == CountAlphaAbove( result.picture, 0 ) && 0 == result.boundsWidth && 0 == result.boundsHeight );
        ASSERT_TRUE( stage.SetBackgroundImage( pair, CPhotoBackgroundCompositor::IMAGEFIT_STRETCH ) );
        ASSERT_FALSE( stage.IsTransparencyBackdropVisible() );
        ASSERT_TRUE( photo.Run( SmallPhoto( 32, 32, 1 ), result ) );
        ASSERT_TRUE( 0 == CountAlphaAbove( result.picture, 0 ) );

        // a picture with alpha has the squares behind it
        const UInt8 clearGreen[ 4 ] = { 0, 255, 0, 0 };
        ASSERT_TRUE( stage.SetBackgroundImage( MakePair( RedTexel, clearGreen ), CPhotoBackgroundCompositor::IMAGEFIT_STRETCH ) );
        ASSERT_TRUE( stage.IsTransparencyBackdropVisible() );
        ASSERT_TRUE( capture.RenderStage( shown ) );
        ASSERT_TRUE( RgbaNear( shown, 6, 6, 255, 0, 0, 255, 4 ) && RgbaNear( shown, 90, 6, 153, 153, 153, 255, 4 ) );

        // several views show neither
        ASSERT_TRUE( stage.SetViewLayout( CWorkbenchViewLayout::MakeFourViews() ) );
        const Ogre::RenderTarget* target = stage.GetRenderTexture()->getBuffer()->getRenderTarget();
        for ( unsigned short i=1; i<target->getNumViewports(); ++i )
            ASSERT_TRUE( 0 == ( const_cast< Ogre::RenderTarget* >( target )->getViewport( i )->getVisibilityMask() & CWorkbenchStage::VISIBILITY_BACKGROUNDIMAGE ) );
        ASSERT_TRUE( stage.SetViewLayout( CWorkbenchViewLayout::MakeSingle() ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoOverImage( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: a photo over a background picture read through the VFS equals the transparent photo composited over the fitted picture, with the coverage, box and pivot of the model" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        MakePhotoMaterials();
        const CORE::CString dir = MakeCleanTestDir( "photobooth_background" );
        CTestMount mount( "pb8bg", dir );
        ASSERT_TRUE( mount.IsMounted() );
        CORE::CString problem;
        const IMAGE::TPixelMapPtr pair = MakePair( RedTexel, BlueTexel );
        ASSERT_TRUE( CPhotoboothCapture::WritePng( *pair, "pb8bg/pair.png", problem ) );
        IMAGE::TPixelMapPtr readBack;
        ASSERT_TRUE( CWorkbenchImageReader::ReadPixelMap( "pb8bg/pair.png", readBack, problem ) && SamePixels( pair, readBack, "reader", 0 ) );
        ASSERT_FALSE( CWorkbenchImageReader::ReadPixelMap( "pb8bg/none.png", readBack, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        // grey of 16 bits becomes grey of 8 bits with alpha 255
        IMAGE::TPixelMapPtr grey( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 1, 1, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, static_cast< TBuildinDataType >( GUCEF_DATATYPE_UINT16 ) ) );
        *static_cast< UInt16* >( grey->GetDataPtr() ) = 0x8080;
        ASSERT_TRUE( CWorkbenchImageReader::ConvertToRgba8( *grey, readBack, problem ) && RgbaNear( readBack, 0, 0, 128, 128, 128, 255, 0 ) );

        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        CWorkbenchStage& stage = capture.GetStage();
        COrbitController controller;
        FrameFront( stage, 1.0f, 2.0f, controller );
        Ogre::Entity* sphere = AttachMesh( stage, FlatSphere( stage ), "PB7/VertexOpaque", Ogre::Vector3::ZERO, 0.5f );
        CPhotoboothCapture photo( stage, AsOgreWindow( GetMainTestWindow() ) );
        CPhotoboothSettings settings = SmallPhoto( 128, 64, 2 );
        CPhotoboothResult cut, over;
        ASSERT_TRUE( photo.Run( settings, cut ) );
        settings.backgroundMode = CPhotoboothSettings::BACKGROUNDMODE_IMAGE;
        settings.backgroundImage = "pb8bg/pair.png";
        settings.imageFit = CPhotoBackgroundCompositor::IMAGEFIT_FILL;
        ASSERT_TRUE( photo.Run( settings, over ) );
        DetachMesh( stage, sphere );
        DumpPicture( over.picture, "photobooth_over_image_" + RendererKey() );
        ASSERT_TRUE( over.matted && IMAGE::PSF_RGB == over.picture->GetPixelStorageFormat() && !over.coverage.IsNULL() );

        CPhotoBackgroundCompositor compositor;
        ASSERT_TRUE( compositor.SetImage( *pair, 128, 64, CPhotoBackgroundCompositor::IMAGEFIT_FILL, settings.backgroundColour, problem ) );
        Int32 worst = 0;
        for ( UInt32 y=0; y<64; ++y )
        {
            for ( UInt32 x=0; x<128; ++x )
            {
                Int32 f[ 4 ], b[ 4 ], o[ 4 ];
                ReadRgba( cut.picture, x, y, f );
                ReadRgba( compositor.GetCanvas(), x, y, b );
                ReadRgba( over.picture, x, y, o );
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float32 a = (Float32) f[ 3 ] / 255.0f;
                    const Int32 expected = (Int32) ( (Float32) f[ c ] * a + ( 1.0f - a ) * (Float32) b[ c ] + 0.5f );
                    worst = AbsDiff( expected, o[ c ] ) > worst ? AbsDiff( expected, o[ c ] ) : worst;
                }
                ASSERT_TRUE( f[ 3 ] == (Int32) static_cast< const UInt8* >( over.coverage->GetDataPtr() )[ y * 128 + x ] );
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth: the photo over the picture differs from the composited transparent photo by at most " << worst );
        ASSERT_TRUE( worst <= 1 );
        // the sphere of radius 0.5 sits in the middle of the picture, and so does the origin of the content
        ASSERT_TRUE( over.hasPivot && fabsf( over.pivotX - 64.0f ) < 0.01f && fabsf( over.pivotY - 32.0f ) < 0.01f );
        ASSERT_TRUE( over.boundsWidth > 8 && over.boundsWidth < 64 && AbsDiff( (Int32) ( over.boundsX * 2 + over.boundsWidth ), 128 ) <= 2 &&
                     AbsDiff( (Int32) ( over.boundsY * 2 + over.boundsHeight ), 64 ) <= 2 );

        // a file of the disk that no mount holds
        const CORE::CString loose = MakeCleanTestDir( "photobooth_loose" );
        ASSERT_TRUE( IMAGE::CPngImageCodec::WritePixelMapToFile( *pair, CORE::CombinePath( loose, "loose.png" ), problem ) );
        ASSERT_TRUE( CWorkbenchImageReader::ReadPixelMapOfPath( CORE::CombinePath( loose, "loose.png" ), readBack, problem ) && SamePixels( pair, readBack, "loose file", 0 ) );

        settings.backgroundImage = "pb8bg/none.png";
        ASSERT_FALSE( photo.Run( settings, over ) );
        ASSERT_TRUE( !over.problem.IsNULLOrEmpty() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoNaming( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the next number follows the highest of all files of a shot, names are sanitised and shortened within 200 bytes, a file that is there keeps its bytes and a taken name gives the next number" )
    try
    {
        const CORE::CString dir = MakeCleanTestDir( "photobooth_naming" );
        const CORE::CString keep = "keep me";
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( dir, "m_r_0001.png" ), keep ) && WriteTestFile( CORE::CombinePath( dir, "m_r_0002_mask.png" ), keep ) &&
                     WriteTestFile( CORE::CombinePath( dir, "M_R_0004.ktx2" ), keep ) && WriteTestFile( CORE::CombinePath( dir, "m_r_0009.txt" ), keep ) &&
                     WriteTestFile( CORE::CombinePath( dir, "m_r_0007_0001.png" ), keep ) );
        CTestMount mount( "pb9names", dir );
        ASSERT_TRUE( mount.IsMounted() );
        const CORE::CString prefix = CPhotoFileNamer::MakePrefix( "packs/x/m.glb", "r" );
        ASSERT_TRUE( prefix == "m_r_" );
        ASSERT_TRUE( 5 == CPhotoFileNamer::GetNextNumberInFolder( "pb9names", prefix ) );
        UInt64 number = 0;
        ASSERT_TRUE( CPhotoFileNamer::TryGetNumber( "m_r_0012_mip3.png", prefix, number ) && 12 == number );
        ASSERT_TRUE( CPhotoFileNamer::TryGetNumber( "m_r_10000.mips.json", prefix, number ) && 10000 == number );
        ASSERT_FALSE( CPhotoFileNamer::TryGetNumber( "m_r_.png", prefix, number ) );
        ASSERT_TRUE( CPhotoFileNamer::MakeBaseName( prefix, 7 ) == "m_r_0007" && CPhotoFileNamer::MakeBaseName( prefix, 10000 ) == "m_r_10000" );

        ASSERT_TRUE( CPhotoFileNamer::MakePrefix( "a/b/H\xC3\xA9ro  (v2).final.glb", "Three point" ) == "H_ro_v2_final_Three_point_" );
        ASSERT_TRUE( CPhotoFileNamer::Sanitise( "\xE6\x97\xA5\xE6\x9C\xAC" ) == "_" );
        ASSERT_TRUE( CPhotoFileNamer::GetModelStem( "a.b/.hidden" ) == ".hidden" );
        CORE::CString longName;
        for ( UInt32 i=0; i<300; ++i )
            longName += "x";
        const CORE::CString longPrefix = CPhotoFileNamer::MakePrefix( longName + ".glb", "Three point" );
        const CORE::CString longest = CPhotoFileNamer::MakeBaseName( longPrefix, 4294967295u ) + ".mips.json";
        ASSERT_TRUE( longest.ByteSize() - 1 <= CAssetCapture::MaxSheetFileNameBytes && longest.ByteSize() - 1 > 180 );
        ASSERT_TRUE( ( CPhotoFileNamer::MakeBaseName( CPhotoFileNamer::MakePrefix( longName, longName ), 1 ) + "_mip32.png" ).ByteSize() - 1 <= CAssetCapture::MaxSheetFileNameBytes );

        // a shot in that folder is number 5; a directory that holds the name of number 5 is not seen by the numbering: the shot takes 6
        CPhotoboothSettings settings;
        AllOutputs( settings );
        settings.mipPngPerLevel = false;
        CPhotoboothResult result;
        MakePhotoResult( 20, 12, true, result );
        result.lightRig.name = "r";
        CPhotoOutputWriter writer;
        CORE::CString problem;
        ASSERT_TRUE( writer.Open( dir, problem ) );
        ASSERT_TRUE( writer.Write( settings, "packs/x/m.glb", result ) );
        ASSERT_TRUE( result.baseName == "m_r_0005" && result.mainFile == "m_r_0005.png" );
        ASSERT_TRUE( CORE::CreatePathDirectories( CORE::CombinePath( dir, "m_r_0006.png" ) + "/" ) );
        CORE::CDynamicBuffer first, again;
        ASSERT_TRUE( LoadNative( dir, "m_r_0005.png", first ) );
        MakePhotoResult( 20, 12, true, result );
        result.lightRig.name = "r";
        ASSERT_TRUE( writer.Write( settings, "packs/x/m.glb", result ) );
        ASSERT_TRUE( result.baseName == "m_r_0007" );
        ASSERT_TRUE( LoadNative( dir, "m_r_0005.png", again ) && SameBytes( first, again ) );
        CORE::CDynamicBuffer old;
        ASSERT_TRUE( LoadNative( dir, "m_r_0001.png", old ) && old.GetDataSize() == keep.ByteSize() - 1 );

        // a file of the shot that cannot be stored takes the shot with it: a directory has the name of the DDS file of the next number
        ASSERT_TRUE( CORE::CreatePathDirectories( CORE::CombinePath( dir, "m_r_0008.dds" ) + "/" ) );
        MakePhotoResult( 20, 12, true, result );
        result.lightRig.name = "r";
        ASSERT_FALSE( writer.Write( settings, "packs/x/m.glb", result ) );
        ASSERT_TRUE( !result.success && !result.problem.IsNULLOrEmpty() && result.files.empty() );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( dir, "m_r_0008.png" ) ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( dir, "m_r_0008.gupimg" ) ) );

        // a folder that is a file is refused before anything is rendered
        CPhotoOutputWriter refused;
        ASSERT_FALSE( refused.Open( CORE::CombinePath( dir, "m_r_0001.png" ), problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() && !refused.IsOpen() );
        ASSERT_FALSE( refused.Open( "not/a/full/path", problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoSettingsData( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the settings round trip through a data tree and JSON, and settings that are not valid are refused with a reason" )
    try
    {
        CPhotoboothSettings written;
        written.width = 640;
        written.height = 480;
        written.supersample = 4;
        written.projection = CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC;
        written.cameraFrame = CPhotoboothSettings::CAMERAFRAME_KEEP;
        written.cameraTarget[ 1 ] = 1.25f;
        written.cameraYaw = 12.5f;
        written.modelRotation[ 2 ] = 90.0f;
        written.modelScale = 2.0f;
        written.backgroundMode = CPhotoboothSettings::BACKGROUNDMODE_IMAGE;
        written.backgroundImage = "packs/sky.png";
        written.imageFit = CPhotoBackgroundCompositor::IMAGEFIT_CENTRE;
        written.transparent = false;
        written.lightRigName = "Studio";
        written.outputFolder = "/somewhere/else";
        AllOutputs( written );
        written.keepGlow = true;
        written.dilateColour = false;
        written.ddsLegacyHeader = true;
        written.mipChain.filter = IMAGE::RESAMPLEFILTER_BOX;
        written.mipChain.minimumSize = 4;
        CORE::CDataNode tree, read;
        ASSERT_TRUE( written.SaveConfig( tree ) );
        ASSERT_TRUE( JsonRoundTrip( tree, read ) );
        CPhotoboothSettings loaded;
        CORE::CString reason;
        ASSERT_TRUE( loaded.Load( read, reason ) );
        ASSERT_TRUE( 640 == loaded.width && 480 == loaded.height && 4 == loaded.supersample && written.projection == loaded.projection );
        ASSERT_TRUE( written.cameraFrame == loaded.cameraFrame && 1.25f == loaded.cameraTarget[ 1 ] && 12.5f == loaded.cameraYaw && 90.0f == loaded.modelRotation[ 2 ] && 2.0f == loaded.modelScale );
        ASSERT_TRUE( written.backgroundMode == loaded.backgroundMode && loaded.backgroundImage == "packs/sky.png" && written.imageFit == loaded.imageFit && !loaded.transparent );
        ASSERT_TRUE( fabsf( written.backgroundColour[ 2 ] - loaded.backgroundColour[ 2 ] ) < 1e-5f );
        ASSERT_TRUE( loaded.lightRigName == "Studio" && loaded.outputFolder == "/somewhere/else" && loaded.separateMask && loaded.keepGlow && !loaded.dilateColour );
        ASSERT_TRUE( loaded.mipsEnabled && loaded.mipPngPerLevel && loaded.mipGupImg && loaded.mipDds && loaded.mipKtx2 && loaded.ddsLegacyHeader && loaded.sidecar );
        ASSERT_TRUE( IMAGE::RESAMPLEFILTER_BOX == loaded.mipChain.filter && 4 == loaded.mipChain.minimumSize && loaded.mipChain.alphaWeighted && IMAGE::WRAPMODE_CLAMP == loaded.mipChain.wrapMode );
        ASSERT_TRUE( loaded.NeedsMatte() && !loaded.HasAlpha() );

        read.FindChild( "Photobooth" )->SetAttribute( "supersample", (UInt32) 3 );
        CPhotoboothSettings kept;
        ASSERT_FALSE( kept.Load( read, reason ) );
        ASSERT_TRUE( !reason.IsNULLOrEmpty() && CPhotoboothSettings::DefaultSide == kept.width );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoOutputFiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: every file of a shot with all outputs reads back with the pixels of all levels (DDS, KTX2, gupimg, PNG per level, mask) and the sidecar records the shot; an opaque photo gives RGB PNG and RGBA containers" )
    try
    {
        const CORE::CString dir = MakeCleanTestDir( "photobooth_output" );
        CTestMount mount( "pb9out", dir );
        ASSERT_TRUE( mount.IsMounted() );
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            const bool alpha = 0 == pass;
            CPhotoboothSettings settings;
            settings.width = 37;
            settings.height = 21;
            settings.transparent = alpha;
            settings.ddsLegacyHeader = !alpha;
            AllOutputs( settings );
            CPhotoboothResult result;
            MakePhotoResult( 37, 21, alpha, result );
            CPhotoOutputWriter writer;
            CORE::CString problem;
            // the folder is made when it is not there, below a folder that is mounted already
            const CORE::CString folder = CORE::CombinePath( dir, alpha ? "alpha" : "opaque" );
            ASSERT_TRUE( writer.Open( folder, problem ) && CORE::DirExists( folder ) );
            ASSERT_TRUE( writer.Write( settings, "packs/x/Disc.glb", result ) );
            ASSERT_TRUE( result.baseName == "Disc_Three_point_0001" && result.sidecarFile == result.baseName + ".json" );
            // 37x21 has 6 levels: png, mask, 5 level files, index, gupimg, dds, ktx2, sidecar
            ASSERT_TRUE( 12 == result.files.size() );
            for ( size_t i=0; i<result.files.size(); ++i )
            {
                CORE::CDynamicBuffer data;
                ASSERT_TRUE( LoadNative( folder, result.files[ i ].name, data ) && data.GetDataSize() == result.files[ i ].size );
            }
            ASSERT_TRUE( CheckShotFiles( settings, result, folder, writer.GetVfsFolder() ) );

            CORE::CDStoreCodecRegistry::TDStoreCodecPtr json;
            CORE::CDataNode sidecar;
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", json, false ) && json->BuildDataTree( &sidecar, CORE::CombinePath( folder, result.sidecarFile ) ) );
            ASSERT_TRUE( 1 == sidecar.GetAttributeValueOrChildValueByName( "photobooth" ).AsUInt32( 0, true ) );
            ASSERT_TRUE( sidecar.GetAttributeValueOrChildValueByName( "model" ).AsString( CORE::CString::Empty, true ) == "packs/x/Disc.glb" );
            const CORE::CDataNode* image = sidecar.FindChild( "image" );
            ASSERT_TRUE( GUCEF_NULL != image && image->GetAttributeValueOrChildValueByName( "alphaMode" ).AsString( CORE::CString::Empty, true ) == ( alpha ? "straight" : "opaque" ) );
            ASSERT_TRUE( 37 == image->GetAttributeValueOrChildValueByName( "width" ).AsUInt32( 0, true ) );
            CPhotoboothSettings repeated;
            CORE::CString reason;
            const CORE::CDataNode* section = sidecar.FindChild( "settings" );
            ASSERT_TRUE( GUCEF_NULL != section && repeated.Load( *section, reason ) && 37 == repeated.width && repeated.mipKtx2 );
            CStageLightRig rig;
            const CORE::CDataNode* rigNode = sidecar.FindChild( "lightRig" );
            ASSERT_TRUE( GUCEF_NULL != rigNode && rig.LoadConfig( *rigNode ) && rig == result.lightRig );
            const CORE::CDataNode* bounds = sidecar.FindChild( "bounds" );
            ASSERT_TRUE( GUCEF_NULL != bounds && 3 == bounds->GetAttributeValueOrChildValueByName( "width" ).AsUInt32( 0, true ) );
            const CORE::CDataNode* frames = sidecar.FindChild( "frames" );
            ASSERT_TRUE( GUCEF_NULL != frames && 1 == frames->GetNrOfDirectChildNodes() );
            ASSERT_TRUE( GUCEF_NULL != sidecar.FindChild( "pivot" ) && GUCEF_NULL != sidecar.FindChild( "mips" ) && GUCEF_NULL != sidecar.FindChild( "statistics" ) );
        }

        // without a PNG the first container takes the number; without any picture there is nothing to write
        CPhotoboothSettings settings;
        settings.png = false;
        settings.mipsEnabled = true;
        settings.mipDds = true;
        settings.sidecar = false;
        CPhotoboothResult result;
        MakePhotoResult( 8, 8, true, result );
        CPhotoOutputWriter writer;
        CORE::CString problem;
        ASSERT_TRUE( writer.Open( dir, problem ) && writer.Write( settings, "Disc.glb", result ) );
        ASSERT_TRUE( 1 == result.files.size() && result.mainFile == "Disc_Three_point_0001.dds" );
        settings.mipsEnabled = false;
        ASSERT_FALSE( writer.Write( settings, "Disc.glb", result ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestOgreReadsOurDds( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: Ogre::Image loads the DDS files of the photobooth, both headers, with the same pixels and mip count" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "photobooth_dds" );
        for ( UInt32 legacy=0; legacy<2; ++legacy )
        {
            CPhotoboothSettings settings;
            settings.png = false;
            settings.mipsEnabled = true;
            settings.mipDds = true;
            settings.sidecar = false;
            settings.ddsLegacyHeader = 1 == legacy;
            CPhotoboothResult result;
            MakePhotoResult( 37, 21, true, result );
            CPhotoOutputWriter writer;
            CORE::CString problem;
            ASSERT_TRUE( writer.Open( dir, problem ) && writer.Write( settings, "Disc.glb", result ) );
            CORE::CDynamicBuffer data;
            ASSERT_TRUE( LoadNative( dir, result.mainFile, data ) );
            Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( data.GetBufferPtr(), data.GetDataSize(), false, true ) );
            Ogre::Image image;
            image.load( stream, "dds" );
            IMAGE::CMipChainGenerator::TPixelMapPtrVector expected;
            ASSERT_TRUE( ExpectedLevels( settings, result.picture, expected ) );
            ASSERT_TRUE( 37 == image.getWidth() && 21 == image.getHeight() && (size_t) image.getNumMipmaps() + 1 == expected.size() );
            for ( UInt32 i=0; i<(UInt32) expected.size(); ++i )
            {
                IMAGE::TPixelMapPtr level;
                ASSERT_TRUE( CWorkbenchImageReader::ConvertPixelBox( image.getPixelBox( 0, i ), level, problem ) );
                ASSERT_TRUE( SamePixels( expected[ i ], level, "DDS read by Ogre", i ) );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth: Ogre reads the " << ( 1 == legacy ? "legacy" : "DX10" ) << " DDS as " << Ogre::PixelUtil::getFormatName( image.getFormat() ).c_str() );
            // and the same file through the one reader of the workbench
            CTestMount mount( "pb9dds", dir );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( CWorkbenchImageReader::ReadPixelMap( "pb9dds/" + result.mainFile, pixels, problem ) && SamePixels( result.picture, pixels, "DDS through the reader", 0 ) );
        }
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

/** A picture to put a model in front of: a sky that gets lighter downwards and a floor of tiles, wider than a square photo */
IMAGE::TPixelMapPtr
MakeBackdropPicture( UInt32 width, UInt32 height )
{
    IMAGE::TPixelMapPtr map( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( map->GetDataPtr() );
    const UInt32 horizon = height * 6 / 10;
    for ( UInt32 y=0; y<height; ++y )
    {
        for ( UInt32 x=0; x<width; ++x )
        {
            UInt8* p = data + ( (size_t) y * width + x ) * 4;
            if ( y < horizon )
            {
                const Float32 t = (Float32) y / (Float32) horizon;
                p[ 0 ] = (UInt8) ( 40.0f + 160.0f * t );
                p[ 1 ] = (UInt8) ( 80.0f + 140.0f * t );
                p[ 2 ] = (UInt8) ( 160.0f + 80.0f * t );
            }
            else
            {
                const Float32 depth = 120.0f / (Float32) ( y - horizon + 8 );
                const Int32 column = (Int32) floorf( ( (Float32) x - 0.5f * (Float32) width ) * depth / 90.0f );
                const Int32 row = (Int32) floorf( depth );
                const bool dark = 0 != ( ( column + row ) & 1 );
                p[ 0 ] = dark ? 90 : 150;
                p[ 1 ] = dark ? 70 : 120;
                p[ 2 ] = dark ? 50 : 90;
            }
            p[ 3 ] = 255;
        }
    }
    return map;
}

}

/** The model of GUCEF_TEST_PHOTOBOOTH_MODEL over a background picture with every output, read back, with the preview of the stage beside it */
static void
TakeRealModelShot( void )
{GUCEF_TRACE;

    const char* modelPath = ::getenv( "GUCEF_TEST_PHOTOBOOTH_MODEL" );
    const char* outPath = ::getenv( "GUCEF_TEST_PHOTOBOOTH_OUT" );
    if ( GUCEF_NULL == modelPath || '\0' == modelPath[ 0 ] || GUCEF_NULL == outPath || '\0' == outPath[ 0 ] || !HaveWindow() )
        return;
    GUCEF_TESTFW_TESTCASE( "Photobooth: a photo of the model of GUCEF_TEST_PHOTOBOOTH_MODEL over a background picture with mask, all mip formats and sidecar, read back" )
    try
    {
        const CORE::CString model( modelPath );
        const CORE::CString dir = CORE::StripFilename( model );
        const CORE::CString file = CORE::ExtractFilename( model );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "pb9model", dir ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "/pb9model/" + file, relative );
        ASSERT_TRUE( !group.IsNULLOrEmpty() );
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 256 ) );
        CWorkbenchStage& stage = capture.GetStage();
        CModelView view( stage );
        ASSERT_TRUE( view.LoadMesh( group, relative ) );
        COrbitController controller;
        controller.SetAspectRatio( 1.0f );
        view.FrameInController( controller );
        controller.ApplyPreset( COrbitController::VIEWPRESET_THREE_QUARTER );
        view.Update( controller );
        stage.ApplyController( controller );
        stage.SetLightPreset( CWorkbenchStage::LIGHTPRESET_THREE_POINT );

        CORE::CString problem;
        CPhotoOutputWriter writer;
        ASSERT_TRUE( writer.Open( outPath, problem ) );
        const IMAGE::TPixelMapPtr backdrop = MakeBackdropPicture( 1600, 900 );
        const CORE::CString backdropFile = CORE::CombinePath( outPath, "backdrop.png" );
        ASSERT_TRUE( IMAGE::CPngImageCodec::WritePixelMapToFile( *backdrop, backdropFile, problem ) );

        CPhotoboothSettings settings;
        settings.width = 1024;
        settings.height = 1024;
        settings.supersample = 2;
        settings.backgroundMode = CPhotoboothSettings::BACKGROUNDMODE_IMAGE;
        settings.backgroundImage = writer.GetVfsFolder() + "/backdrop.png";
        settings.imageFit = CPhotoBackgroundCompositor::IMAGEFIT_FILL;
        AllOutputs( settings );
        CPhotoboothCapture photo( stage, AsOgreWindow( GetMainTestWindow() ) );
        CPhotoboothResult result;
        ASSERT_TRUE( photo.Run( settings, result ) );
        ASSERT_TRUE( writer.Write( settings, "pb9model/" + file, result ) );
        ASSERT_TRUE( CheckShotFiles( settings, result, writer.GetNativeFolder(), writer.GetVfsFolder() ) );

        // and a transparent one, whose mip levels have alpha
        CPhotoboothSettings cut( settings );
        cut.backgroundMode = CPhotoboothSettings::BACKGROUNDMODE_COLOUR;
        CPhotoboothResult transparent;
        ASSERT_TRUE( photo.Run( cut, transparent ) && writer.Write( cut, "pb9model/" + file, transparent ) );
        ASSERT_TRUE( CheckShotFiles( cut, transparent, writer.GetNativeFolder(), writer.GetVfsFolder() ) );

        // the preview of the photo mode: the frame of the photo with the picture behind the model
        ASSERT_TRUE( stage.Resize( 1280, 720 ) );
        stage.SetGridVisible( false );
        stage.SetAxesVisible( false );
        stage.SetViewFrameAspect( 1.0f );
        stage.SetBackgroundOutputSize( settings.width, settings.height );
        ASSERT_TRUE( stage.SetBackgroundImage( backdrop, settings.imageFit ) );
        IMAGE::TPixelMapPtr shown;
        ASSERT_TRUE( capture.RenderStage( shown ) );
        ASSERT_TRUE( IMAGE::CPngImageCodec::WritePixelMapToFile( *shown, CORE::CombinePath( outPath, result.baseName + "_preview.png" ), problem ) );
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: shots " << result.baseName << " and " << transparent.baseName << " of " << model << " in " << writer.GetNativeFolder()
                   << ", box " << result.boundsX << "," << result.boundsY << " " << result.boundsWidth << "x" << result.boundsHeight << ", pivot " << result.pivotX << "," << result.pivotY
                   << ", rendered in " << result.renderMs << " ms, processed in " << result.processMs << " ms" );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

const Float32 ShadowFloorY = -0.6f;
const Float32 ShadowAmbient = 0.15f;
const Float32 ShadowSunIntensity = 0.85f;
const Float32 ShadowDiffuse = 0.8f;

UInt64
TestNowMs( void )
{
    const UInt64 resolution = MT::PrecisionTimerResolution();
    return 0 == resolution ? 0 : MT::PrecisionTickCount() * 1000 / resolution;
}

/** One directional light in world space, from above and to the side, that casts shadows; no specular, so a pixel is ambient plus diffuse */
CStageLightRig
MakeSunRig( bool shadows, UInt32 shadowMapSize )
{
    CStageLightRig rig;
    rig.name = "PB14 sun";
    rig.ambient[ 0 ] = rig.ambient[ 1 ] = rig.ambient[ 2 ] = ShadowAmbient;
    rig.shadows = shadows;
    rig.shadowMapSize = shadowMapSize;
    SStageLight sun;
    sun.name = "Sun";
    sun.space = SStageLight::LIGHTSPACE_WORLD;
    sun.azimuthDegrees = 35.0f;
    sun.elevationDegrees = 55.0f;
    sun.intensity = ShadowSunIntensity;
    sun.specularFactor = 0.0f;
    sun.castShadows = true;
    rig.AddLight( sun );
    return rig;
}

/** A lit white material without specular, culled on the back as the cooked materials are */
void
MakeShadowMaterials( void )
{
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    if ( materials.resourceExists( "PB14/Lit", PhotoGroup ) )
        return;
    Ogre::MaterialPtr lit = materials.create( "PB14/Lit", PhotoGroup );
    Ogre::Pass* pass = lit->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( true );
    pass->setAmbient( 1.0f, 1.0f, 1.0f );
    pass->setDiffuse( ShadowDiffuse, ShadowDiffuse, ShadowDiffuse, 1.0f );
    pass->setSpecular( 0.0f, 0.0f, 0.0f, 1.0f );
    // two sided, as the cooker writes double sided materials: its back faces cast towards the lit side too
    Ogre::MaterialPtr twoSided = lit->clone( "PB14/LitTwoSided" );
    twoSided->getTechnique( 0 )->getPass( 0 )->setCullingMode( Ogre::CULL_NONE );
}

/** The scene of the shadow measurements: a floor, a sphere that floats above it and one that stands on it */
struct SShadowScene
{
    Ogre::Entity* floor;
    Ogre::Entity* spheres[ 2 ];
    Ogre::Vector3 centres[ 2 ];
    Float32 radii[ 2 ];
};

void
SetUpShadowScene( CWorkbenchStage& stage, SShadowScene& scene )
{
    MakeShadowMaterials();
    scene.centres[ 0 ] = Ogre::Vector3( -0.25f, -0.15f, -0.1f );
    scene.radii[ 0 ] = 0.3f;
    scene.centres[ 1 ] = Ogre::Vector3( 0.45f, ShadowFloorY + 0.25f, 0.25f );
    scene.radii[ 1 ] = 0.25f;
    const Ogre::MeshPtr sphere = LitSphere( stage );
    for ( UInt32 i=0; i<2; ++i )
        scene.spheres[ i ] = AttachMesh( stage, sphere, 0 == i ? "PB14/LitTwoSided" : "PB14/Lit", scene.centres[ i ], scene.radii[ i ] );
    scene.floor = AttachMesh( stage, MakeQuad( stage, "PB14Floor", GUCEF_NULL ), "PB14/Lit", Ogre::Vector3( 0.0f, ShadowFloorY, 0.0f ), 1.0f );
    scene.floor->getParentSceneNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), Ogre::Vector3::UNIT_X ) );
}

void
TearDownShadowScene( CWorkbenchStage& stage, SShadowScene& scene )
{
    DetachMesh( stage, scene.floor );
    DetachMesh( stage, scene.spheres[ 0 ] );
    DetachMesh( stage, scene.spheres[ 1 ] );
}

/** What the ray of the camera through a pixel hits: 0 nothing, 1 the floor, 2 and 3 the spheres; with the point and the normal */
UInt32
ShadowSceneHit( const SShadowScene& scene, const Ogre::Ray& ray, Ogre::Vector3& point, Ogre::Vector3& normal )
{
    UInt32 hit = 0;
    Float32 nearest = 1.0e30f;
    for ( UInt32 i=0; i<2; ++i )
    {
        std::pair< bool, Ogre::Real > t = Ogre::Math::intersects( ray, Ogre::Sphere( scene.centres[ i ], scene.radii[ i ] ) );
        if ( t.first && t.second > 0.0f && t.second < nearest )
        {
            nearest = t.second;
            hit = 2 + i;
        }
    }
    const Ogre::Vector3& origin = ray.getOrigin();
    const Ogre::Vector3& direction = ray.getDirection();
    if ( origin.y > ShadowFloorY && direction.y < 0.0f )
    {
        const Float32 t = ( ShadowFloorY - origin.y ) / direction.y;
        const Ogre::Vector3 p = ray.getPoint( t );
        if ( t < nearest && fabsf( p.x ) < 0.97f && fabsf( p.z ) < 0.97f )
        {
            nearest = t;
            hit = 1;
        }
    }
    if ( 0 == hit )
        return 0;
    point = ray.getPoint( nearest );
    normal = 1 == hit ? Ogre::Vector3::UNIT_Y : ( point - scene.centres[ hit - 2 ] ).normalisedCopy();
    return hit;
}

/**
 *  How a pixel of the stage is lit by the sun, from the geometry: -1 no clear answer (an edge, grazing light, near the border of
 *  a shadow), 0 lit, 1 in the shadow of a sphere. 'facing' is the cosine between the normal and the sun
 */
Int32
ShadowExpectation( const SShadowScene& scene, Ogre::Camera& camera, UInt32 x, UInt32 y, UInt32 width, UInt32 height, const Ogre::Vector3& sun, Float32& facing )
{
    Ogre::Vector3 point, normal, otherPoint, otherNormal;
    const Ogre::Ray ray = camera.getCameraToViewportRay( ( (Float32) x + 0.5f ) / (Float32) width, ( (Float32) y + 0.5f ) / (Float32) height );
    const UInt32 hit = ShadowSceneHit( scene, ray, point, normal );
    if ( 0 == hit )
        return -1;
    // the same object on the four sides: not an edge
    const Int32 dx[ 4 ] = { -1, 1, 0, 0 };
    const Int32 dy[ 4 ] = { 0, 0, -1, 1 };
    for ( UInt32 n=0; n<4; ++n )
    {
        const Ogre::Ray side = camera.getCameraToViewportRay( ( (Float32) x + 0.5f + (Float32) dx[ n ] ) / (Float32) width, ( (Float32) y + 0.5f + (Float32) dy[ n ] ) / (Float32) height );
        if ( ShadowSceneHit( scene, side, otherPoint, otherNormal ) != hit )
            return -1;
    }
    facing = normal.dotProduct( sun );
    if ( facing < 0.25f || ( hit > 1 && normal.dotProduct( -ray.getDirection() ) < 0.25f ) )
        return -1;
    Float32 closest = 1.0e30f;
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( hit == 2 + i )
            continue;
        const Ogre::Vector3 toCentre = scene.centres[ i ] - point;
        const Float32 along = toCentre.dotProduct( sun );
        if ( along <= 0.0f )
            continue;
        const Float32 ratio = ( toCentre - sun * along ).length() / scene.radii[ i ];
        closest = ratio < closest ? ratio : closest;
    }
    if ( closest > 1.1f )
        return 0;
    if ( closest < 0.85f )
        return 1;
    return -1;
}

struct SShadowMeasure
{
    UInt32 lit;             /**< pixels that are lit by the geometry */
    UInt32 litDarkened;     /**< of those, darker or brighter than without shadows by more than 2 (acne, light leaking) */
    UInt32 shadowed;        /**< pixels in the shadow of a sphere by the geometry */
    UInt32 shadowMissing;   /**< of those, not darkened by half of the light of the sun at least (no shadow, detached shadow) */
    UInt32 darker;          /**< all pixels darker than without shadows by more than 8 */
};

Float32
PixelLuminance( const IMAGE::TPixelMapPtr& picture, UInt32 x, UInt32 y )
{
    Int32 p[ 4 ];
    ReadRgba( picture, x, y, p );
    return Luminance( p );
}

/** Compares a picture with shadows against the one without, pixel by pixel, with the expectation of the geometry */
SShadowMeasure
MeasureShadows( const SShadowScene& scene, CWorkbenchStage& stage, const IMAGE::TPixelMapPtr& off, const IMAGE::TPixelMapPtr& on )
{
    SShadowMeasure measure = { 0, 0, 0, 0, 0 };
    Ogre::Vector3 sun;
    stage.GetLightRig().lights[ 0 ].GetFromVector( sun.x, sun.y, sun.z );
    sun.normalise();
    Ogre::Camera& camera = *stage.GetCamera();
    const UInt32 width = off->GetWidthInPixels();
    const UInt32 height = off->GetHeightInPixels();
    for ( UInt32 y=1; y+1<height; ++y )
    {
        for ( UInt32 x=1; x+1<width; ++x )
        {
            Int32 a[ 4 ], b[ 4 ];
            ReadRgba( off, x, y, a );
            ReadRgba( on, x, y, b );
            const Float32 drop = Luminance( a ) - Luminance( b );
            if ( drop > 8.0f )
                ++measure.darker;
            Float32 facing = 0.0f;
            const Int32 expected = ShadowExpectation( scene, camera, x, y, width, height, sun, facing );
            if ( 0 == expected )
            {
                ++measure.lit;
                if ( AbsDiff( a[ 0 ], b[ 0 ] ) > 2 || AbsDiff( a[ 1 ], b[ 1 ] ) > 2 || AbsDiff( a[ 2 ], b[ 2 ] ) > 2 )
                    ++measure.litDarkened;
            }
            else
            if ( 1 == expected )
            {
                ++measure.shadowed;
                const Float32 sunLight = 255.0f * ShadowSunIntensity * ShadowDiffuse * facing;
                if ( drop < 0.5f * sunLight )
                    ++measure.shadowMissing;
            }
        }
    }
    return measure;
}

/** The average time of a render of the stage and its read back, in milliseconds */
Float64
AverageRenderMs( CAssetCapture& capture, UInt32 count, IMAGE::TPixelMapPtr& picture )
{
    const UInt64 start = TestNowMs();
    for ( UInt32 i=0; i<count; ++i )
    {
        capture.GetStage().MarkDirty();
        if ( !capture.RenderStage( picture ) )
            return -1.0;
    }
    return (Float64) ( TestNowMs() - start ) / (Float64) count;
}

CORE::CString
ShadowFormatName( Ogre::PixelFormat format )
{
    return CORE::CString( Ogre::PixelUtil::getFormatName( format ).c_str() );
}

}

/*-------------------------------------------------------------------------*/

static void
TestShadowTechniques( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: texture shadows of the shader generator per shadow texture format: a lit floor and spheres with shadows equal the picture without shadows where the geometry says lit (no acne) and are darkened where it says shadow (no missing or detached shadow); with shadows off again the picture is byte identical" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 384 ) );
        CWorkbenchStage& stage = capture.GetStage();
        stage.SetGridVisible( false );
        stage.SetAxesVisible( false );
        SShadowScene scene;
        SetUpShadowScene( stage, scene );
        COrbitController controller;
        controller.SetAspectRatio( 1.0f );
        controller.SetBounds( COrbitController::SVector3(), 1.1f );
        controller.ApplyPreset( COrbitController::VIEWPRESET_THREE_QUARTER );
        stage.ApplyController( controller );

        stage.SetLightRig( MakeSunRig( false, 2048 ) );
        ASSERT_FALSE( stage.AreShadowsActive() );
        const Ogre::String plainScheme = stage.GetRenderTexture()->getBuffer()->getRenderTarget()->getViewport( 0 )->getMaterialScheme();
        IMAGE::TPixelMapPtr off;
        const Float64 offMs = AverageRenderMs( capture, 8, off );
        ASSERT_TRUE( offMs >= 0.0 && !off.IsNULL() );
        DumpPicture( off, "shadows_off_" + RendererKey() );

        // a rig with shadows on whose light does not cast draws as without shadows
        CStageLightRig noCaster = MakeSunRig( true, 2048 );
        noCaster.lights[ 0 ].castShadows = false;
        stage.SetLightRig( noCaster );
        ASSERT_FALSE( stage.AreShadowsActive() );

        // the variants: format, casters drawn with their back faces (Ogre's default) or front faces, depth bias of the casters
        struct SVariant
        {
            Ogre::PixelFormat format;
            bool backFaces;
            Float32 constantBias;
            Float32 slopeBias;
        };
        const SVariant variants[] =
        {
            { Ogre::PF_DEPTH16, true, -1.0f, -1.0f },
            { Ogre::PF_DEPTH32F, true, -1.0f, -1.0f },
            { Ogre::PF_FLOAT32_R, true, -1.0f, -1.0f },
            { Ogre::PF_FLOAT16_R, true, -1.0f, -1.0f },
            { Ogre::PF_DEPTH16, false, -1.0f, -1.0f },
            { Ogre::PF_DEPTH16, true, -1.0f, -2.0f },
            { Ogre::PF_DEPTH16, true, -1.0f, -4.0f },
            { Ogre::PF_DEPTH16, true, -4.0f, -8.0f },
            { Ogre::PF_DEPTH32F, true, -1.0f, -4.0f }
        };
        const UInt32 variantCount = sizeof( variants ) / sizeof( variants[ 0 ] );
        Float32 defaultConstantBias = 0.0f, defaultSlopeBias = 0.0f;
        CWorkbenchStage::GetShadowCasterDepthBias( defaultConstantBias, defaultSlopeBias );
        const Ogre::PixelFormat defaultFormat = CWorkbenchStage::GetShadowTextureFormat();
        bool defaultOk = false;
        bool defaultMeasured = false;
        for ( UInt32 f=0; f<variantCount; ++f )
        {
            const Ogre::PixelFormat format = variants[ f ].format;
            CWorkbenchStage::SetShadowTextureFormat( format );
            CWorkbenchStage::SetShadowCasterDepthBias( variants[ f ].constantBias, variants[ f ].slopeBias );
            stage.SetLightRig( MakeSunRig( true, 2048 ) );
            ASSERT_TRUE( stage.AreShadowsActive() && 1 == stage.GetShadowCasterCount() );
            ASSERT_TRUE( stage.GetRenderTexture()->getBuffer()->getRenderTarget()->getViewport( 0 )->getMaterialScheme() == CWorkbenchStage::GetShadowSchemeName( 1 ).STL_String() );
            stage.GetSceneManager()->setShadowCasterRenderBackFaces( variants[ f ].backFaces );
            IMAGE::TPixelMapPtr on;
            Float64 onMs = -1.0;
            try
            {
                onMs = AverageRenderMs( capture, 8, on );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: shadows in " << ShadowFormatName( format ) << " do not render: " << e.getFullDescription() );
            }
            stage.GetSceneManager()->setShadowCasterRenderBackFaces( true );
            if ( onMs < 0.0 || on.IsNULL() )
            {
                GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth shadows | " << RendererKey() << " | " << ShadowFormatName( format ) << " | does not render" );
                continue;
            }
            const SShadowMeasure m = MeasureShadows( scene, stage, off, on );
            const bool ok = m.shadowed > 500 && m.lit > 5000 && m.litDarkened * 200 < m.lit && m.shadowMissing * 50 < m.shadowed;
            const bool isDefault = format == defaultFormat && variants[ f ].backFaces && variants[ f ].constantBias == defaultConstantBias && variants[ f ].slopeBias == defaultSlopeBias;
            if ( isDefault )
            {
                defaultOk = ok;
                defaultMeasured = true;
            }
            const CORE::CString variant = ShadowFormatName( format ) + ( variants[ f ].backFaces ? "_back" : "_front" ) + "_bias" + CORE::Int32ToString( (Int32) variants[ f ].constantBias )
                                          + "_" + CORE::Int32ToString( (Int32) variants[ f ].slopeBias ) + ( isDefault ? "_default" : "" );
            DumpPicture( on, "shadows_on_" + RendererKey() + "_" + variant );
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth shadows | " << RendererKey() << " | " << variant << " | lit " << m.lit << ", changed " << m.litDarkened
                       << " | shadowed " << m.shadowed << ", not darkened " << m.shadowMissing << " | darker pixels " << m.darker << " | render " << onMs << " ms (without shadows "
                       << offMs << " ms)" << ( ok ? " | ok" : " | FAIL" ) );
        }
        CWorkbenchStage::SetShadowTextureFormat( defaultFormat );
        CWorkbenchStage::SetShadowCasterDepthBias( defaultConstantBias, defaultSlopeBias );

        // shadows off again: the scheme of every viewport and byte identical pictures
        stage.SetLightRig( MakeSunRig( false, 2048 ) );
        ASSERT_FALSE( stage.AreShadowsActive() );
        ASSERT_TRUE( Ogre::SHADOWTYPE_NONE == stage.GetSceneManager()->getShadowTechnique() );
        ASSERT_TRUE( stage.GetRenderTexture()->getBuffer()->getRenderTarget()->getViewport( 0 )->getMaterialScheme() == plainScheme );
        IMAGE::TPixelMapPtr again;
        stage.MarkDirty();
        ASSERT_TRUE( capture.RenderStage( again ) );
        Float64 mean = 0.0;
        Int32 largest = 0;
        CompareBytes( off, again, mean, largest );
        ASSERT_TRUE( 0 == largest );

        TearDownShadowScene( stage, scene );
        stage.SetLightPreset( CWorkbenchStage::LIGHTPRESET_STUDIO );
        ASSERT_TRUE( defaultMeasured && defaultOk );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

/** The pixels whose channel values differ between two pictures of the same size, as a mask of 0 and 1 */
void
DifferenceMask( const IMAGE::TPixelMapPtr& a, const IMAGE::TPixelMapPtr& b, Int32 above, GUCEF::vector< UInt8 >& mask )
{
    const UInt32 count = a->GetPixelCount();
    const UInt32 channels = a->GetNumberOfChannelsPerPixel();
    const UInt8* left = static_cast< const UInt8* >( a->GetDataPtr() );
    const UInt8* right = static_cast< const UInt8* >( b->GetDataPtr() );
    mask.assign( count, 0 );
    for ( UInt32 i=0; i<count; ++i )
    {
        for ( UInt32 c=0; c<channels; ++c )
        {
            if ( AbsDiff( left[ i * channels + c ], right[ i * channels + c ] ) > above )
                mask[ i ] = 1;
        }
    }
}

}

/*-------------------------------------------------------------------------*/

static void
TestPhotoTiledEqualsSingleWithShadows( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: with shadows on, a tiled photo differs from the single tile photo only where it does without shadows (triangle edges): the shadows have no seams, and where the tiled photo is within the tolerance without shadows it is with them" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        MakePhotoMaterials();
        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        CWorkbenchStage& stage = capture.GetStage();
        // the scene of the tiled photo test with a floor under it that catches the shadows
        Ogre::Entity* sphere = AttachMesh( stage, LitSphere( stage ), "PB0/LitGrey", Ogre::Vector3( -0.4f, 0.1f, 0.0f ), 0.6f );
        Ogre::Entity* quad = AttachMesh( stage, MakeQuad( stage, "PB7QuadBlend", BlendColour ), "PB7/VertexBlend", Ogre::Vector3( 0.5f, -0.1f, 0.3f ), 0.45f );
        MakeShadowMaterials();
        Ogre::Entity* floor = AttachMesh( stage, MakeQuad( stage, "PB14Floor", GUCEF_NULL ), "PB14/Lit", Ogre::Vector3( 0.0f, -0.7f, 0.0f ), 1.2f );
        floor->getParentSceneNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), Ogre::Vector3::UNIT_X ) );
        COrbitController controller;
        controller.SetAspectRatio( 320.0f / 200.0f );
        controller.SetBounds( COrbitController::SVector3(), 1.0f );
        controller.ApplyPreset( COrbitController::VIEWPRESET_THREE_QUARTER );
        stage.ApplyController( controller );
        CStageLightRig plain;
        ASSERT_TRUE( CStageLightRig::MakeSeeded( (UInt32) CWorkbenchStage::LIGHTPRESET_THREE_POINT, plain ) );
        CStageLightRig shadowed( plain );
        shadowed.shadows = true;
        shadowed.shadowMapSize = 2048;
        CPhotoboothCapture photo( stage, AsOgreWindow( GetMainTestWindow() ) );

        const UInt32 tileSizes[ 2 ] = { 64, 100 };
        UInt32 seamPixels = 0;
        UInt32 failures = 0;
        for ( UInt32 projection=0; projection<2; ++projection )
        {
            for ( UInt32 s=1; s<=2; ++s )
            {
                CPhotoboothSettings settings = SmallPhoto( 320, 200, s );
                settings.projection = 0 == projection ? CWorkbenchViewLayout::PROJECTION_PERSPECTIVE : CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC;
                for ( UInt32 t=0; t<2; ++t )
                {
                    CPhotoboothResult single[ 2 ], tiled[ 2 ];
                    for ( UInt32 shadows=0; shadows<2; ++shadows )
                    {
                        stage.SetLightRig( 0 == shadows ? plain : shadowed );
                        ASSERT_TRUE( stage.AreShadowsActive() == ( 1 == shadows ) );
                        settings.maxRenderTile = 1024;
                        ASSERT_TRUE( photo.Run( settings, single[ shadows ] ) && 1 == single[ shadows ].tiles );
                        settings.maxRenderTile = tileSizes[ t ];
                        ASSERT_TRUE( photo.Run( settings, tiled[ shadows ] ) && tiled[ shadows ].tiles > 1 );
                    }
                    // the shadows are there: the photo with shadows is darker in places
                    GUCEF::vector< UInt8 > shadowArea;
                    DifferenceMask( single[ 0 ].picture, single[ 1 ].picture, 8, shadowArea );
                    UInt32 shadowAreaPixels = 0;
                    for ( size_t i=0; i<shadowArea.size(); ++i )
                        shadowAreaPixels += shadowArea[ i ];
                    ASSERT_TRUE( shadowAreaPixels > 500 );

                    Float64 meanOff = 0.0, meanOn = 0.0;
                    Int32 largestOff = 0, largestOn = 0;
                    CompareBytes( single[ 0 ].picture, tiled[ 0 ].picture, meanOff, largestOff );
                    CompareBytes( single[ 1 ].picture, tiled[ 1 ].picture, meanOn, largestOn );
                    GUCEF::vector< UInt8 > edgesOff, differOn, differOnLarge;
                    DifferenceMask( single[ 0 ].picture, tiled[ 0 ].picture, 0, edgesOff );
                    DifferenceMask( single[ 1 ].picture, tiled[ 1 ].picture, 0, differOn );
                    DifferenceMask( single[ 1 ].picture, tiled[ 1 ].picture, 2, differOnLarge );
                    // a pixel that differs with shadows is an edge flip when it, or a neighbour, differs without shadows too; the others are
                    // rounding (at most 2, the tolerance of the tiled photo) or a seam of the shadows (more than 2)
                    const UInt32 width = single[ 0 ].picture->GetWidthInPixels();
                    const UInt32 height = single[ 0 ].picture->GetHeightInPixels();
                    UInt32 edgeFlips = 0, rounding = 0, shadowEdgeFlips = 0, seams = 0;
                    for ( UInt32 y=0; y<height; ++y )
                    {
                        for ( UInt32 x=0; x<width; ++x )
                        {
                            if ( 0 == differOn[ y * width + x ] )
                                continue;
                            bool edge = false;
                            for ( Int32 ny=(Int32) y-1; ny<=(Int32) y+1 && !edge; ++ny )
                                for ( Int32 nx=(Int32) x-1; nx<=(Int32) x+1 && !edge; ++nx )
                                    edge = nx >= 0 && ny >= 0 && nx < (Int32) width && ny < (Int32) height && 0 != edgesOff[ ny * width + nx ];
                            if ( edge )
                            {
                                ++edgeFlips;
                                continue;
                            }
                            if ( 0 == differOnLarge[ y * width + x ] )
                            {
                                ++rounding;
                                continue;
                            }
                            // on the border of a shadow (the shadow area changes within 2 pixels): the rasteriser interpolates the
                            // position in the shadow texture a little differently with the projection of a tile, as it does edges
                            bool shadowEdge = false;
                            const UInt8 here = shadowArea[ y * width + x ];
                            for ( Int32 ny=(Int32) y-2; ny<=(Int32) y+2 && !shadowEdge; ++ny )
                                for ( Int32 nx=(Int32) x-2; nx<=(Int32) x+2 && !shadowEdge; ++nx )
                                    shadowEdge = nx >= 0 && ny >= 0 && nx < (Int32) width && ny < (Int32) height && here != shadowArea[ ny * width + nx ];
                            if ( shadowEdge )
                                ++shadowEdgeFlips;
                            else
                                ++seams;
                        }
                    }
                    const bool okOff = meanOff < 0.05 && largestOff <= 2;
                    const bool okOn = meanOn < 0.05 && largestOn <= 2;
                    seamPixels += seams;
                    if ( ( okOff && !okOn ) || seams > 0 )
                    {
                        ++failures;
                        DumpPicture( single[ 1 ].picture, "photobooth_shadow_single_" + RendererKey() + "_" + CORE::UInt32ToString( projection ) + "_" + CORE::UInt32ToString( s ) );
                        DumpPicture( tiled[ 1 ].picture, "photobooth_shadow_tiled_" + RendererKey() + "_" + CORE::UInt32ToString( projection ) + "_" + CORE::UInt32ToString( s ) + "_" + CORE::UInt32ToString( tileSizes[ t ] ) );
                    }
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth tiled with shadows | " << RendererKey() << " | " << ( 0 == projection ? "perspective" : "orthographic" ) << " | supersample " << s
                               << " | tile " << tileSizes[ t ] << " | " << tiled[ 1 ].tiles << " tiles | shadow pixels " << shadowAreaPixels << " | without shadows mean " << meanOff << " largest " << largestOff
                               << ( okOff ? " ok" : " FAIL" ) << " | with shadows mean " << meanOn << " largest " << largestOn << ( okOn ? " ok" : " FAIL" ) << " | edge flips " << edgeFlips << " | other pixels off by at most 2 " << rounding << " | shadow border pixels off by more than 2 " << shadowEdgeFlips << " | other pixels off by more than 2 (seams) " << seams );
                }
            }
        }
        stage.SetLightRig( plain );
        DetachMesh( stage, floor );
        DetachMesh( stage, quad );
        DetachMesh( stage, sphere );
        stage.SetLightPreset( CWorkbenchStage::LIGHTPRESET_STUDIO );
        ASSERT_TRUE( 0 == seamPixels );
        ASSERT_TRUE( 0 == failures );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestShadowSchemeKeepsMaterialRenderState( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: a material with a render state of its own (rtshader_system lighting_stage metal_roughness, as the cooker writes) keeps it in the shadow scheme: the scheme has the sub render state and a lone sphere draws as without shadows outside of its own shadow" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        EnsureGroup();
        Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
        if ( !materials.resourceExists( "PB14/MetalRough", PhotoGroup ) )
        {
            const CORE::CString script = "material \"PB14/MetalRough\"\n{\n technique\n {\n pass\n {\n lighting on\n diffuse 0.8 0.3 0.2 1\n specular 0.2 0.6 0 1\n"
                                         " rtshader_system\n {\n lighting_stage metal_roughness\n }\n }\n }\n}\n";
            Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( "PB14.material", const_cast< char* >( script.C_String() ), script.ByteSize() - 1, false, true ) );
            materials.parseScript( stream, PhotoGroup );
        }
        Ogre::MaterialPtr material = materials.getByName( "PB14/MetalRough", PhotoGroup );
        ASSERT_TRUE( (bool) material );
        Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
        const Ogre::RTShader::RenderState* own = generator.getRenderState( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, *material, 0 );
        ASSERT_TRUE( GUCEF_NULL != own && GUCEF_NULL != own->getSubRenderState( Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING ) );

        CAssetCapture capture( AsOgreWindow( GetMainTestWindow() ) );
        ASSERT_TRUE( capture.Initialize( 256 ) );
        CWorkbenchStage& stage = capture.GetStage();
        stage.SetGridVisible( false );
        stage.SetAxesVisible( false );
        Ogre::Entity* sphere = AttachMesh( stage, LitSphere( stage ), "PB14/MetalRough", Ogre::Vector3::ZERO, 0.8f );
        COrbitController controller;
        controller.SetAspectRatio( 1.0f );
        controller.SetBounds( COrbitController::SVector3(), 1.0f );
        controller.ApplyPreset( COrbitController::VIEWPRESET_THREE_QUARTER );
        stage.ApplyController( controller );
        stage.SetLightRig( MakeSunRig( false, 2048 ) );
        IMAGE::TPixelMapPtr off, on;
        ASSERT_TRUE( capture.RenderStage( off ) );
        stage.SetLightRig( MakeSunRig( true, 2048 ) );
        ASSERT_TRUE( stage.AreShadowsActive() );
        ASSERT_TRUE( capture.RenderStage( on ) );
        const Ogre::RTShader::RenderState* copied = generator.getRenderState( CWorkbenchStage::GetShadowSchemeName( 1 ).STL_String(), *material, 0 );
        ASSERT_TRUE( GUCEF_NULL != copied && GUCEF_NULL != copied->getSubRenderState( Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING ) );
        GUCEF::vector< UInt8 > changed;
        DifferenceMask( off, on, 2, changed );
        UInt32 changedPixels = 0, covered = 0;
        for ( size_t i=0; i<changed.size(); ++i )
            changedPixels += changed[ i ];
        for ( UInt32 y=0; y<off->GetHeightInPixels(); ++y )
            for ( UInt32 x=0; x<off->GetWidthInPixels(); ++x )
                covered += PixelLuminance( off, x, y ) > 0.0f ? 1 : 0;
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth metal roughness in the shadow scheme | " << RendererKey() << " | " << changedPixels << " of " << covered << " pixels changed by more than 2" );
        DumpPicture( on, "shadows_metalrough_" + RendererKey() );
        stage.SetLightRig( MakeSunRig( false, 2048 ) );
        DetachMesh( stage, sphere );
        stage.SetLightPreset( CWorkbenchStage::LIGHTPRESET_STUDIO );
        // a lone sphere only shadows its own dark side: lit pixels stay as they are
        ASSERT_TRUE( changedPixels * 100 < covered );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: " << e.getFullDescription() );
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
PerformAssetWorkbenchPhotoboothTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Photobooth" );

    TestRenderTextureAlpha();
    TestDifferenceMatting();
    TestFloatDifferenceMatting();
    TestLightPresetGoldens();
    TestSeededRigPictures();
    TestLightRigData();
    TestLightRigPreferences();
    TestLightRigOnStage();
    TestPhotoTilePlan();
    TestPhotoMatteMath();
    TestStagePhotoState();
    TestCaptureScopeRestores();
    TestPhotoHidesOverlays();
    TestPhotoMatteBasics();
    TestPhotoEdgeAlpha();
    TestPhotoCompositeEquivalence();
    TestPhotoTiledEqualsSingle();
    TestShadowTechniques();
    TestPhotoTiledEqualsSingleWithShadows();
    TestShadowSchemeKeepsMaterialRenderState();
    TestPhotoPngThroughVfs();
    TestBackgroundPlacement();
    TestBackgroundPreview();
    TestPhotoOverImage();
    TestPhotoNaming();
    TestPhotoSettingsData();
    TestPhotoOutputFiles();
    TestOgreReadsOurDds();
    TakeRealModelPhoto();
    TakeRealModelShot();

    DestroyGroup();
}

/*-------------------------------------------------------------------------*/
