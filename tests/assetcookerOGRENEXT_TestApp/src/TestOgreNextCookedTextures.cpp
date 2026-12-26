/*
 *  assetcookerOGRENEXT_TestApp: tests of the compressed textures of cooked materials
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

#include "OgreRoot.h"
#include "OgreCamera.h"
#include "OgreDataStream.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreImage2.h"
#include "OgreItem.h"
#include "OgreLight.h"
#include "OgreMesh.h"
#include "OgreMesh2.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorWorkspace.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H
#include "assetcookerOGRENEXT_CHlmsMaterialWriter.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#include "assetcookerOGRENEXT_CMaterialPlanTable.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALTEXTUREDERIVER_H
#include "assetcookerOGRENEXT_CMaterialTextureDeriver.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALTEXTUREDERIVER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALTEXTUREDERIVER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_IMAGE_CBCBLOCKDECODER_H
#include "gucefIMAGE_CBcBlockDecoder.h"
#define GUCEF_IMAGE_CBCBLOCKDECODER_H
#endif /* GUCEF_IMAGE_CBCBLOCKDECODER_H ? */

#ifndef GUCEF_MATH_PACKINGFUNCTIONS_H
#include "gucefMATH_PackingFunctions.h"
#define GUCEF_MATH_PACKINGFUNCTIONS_H
#endif /* GUCEF_MATH_PACKINGFUNCTIONS_H ? */

#include "TestOgreNextCookSupport.h"
#include "TestOgreNextCookedTextures.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const EnginePluginGroup = "assetcookerOGRENEXT_TestApp_Textures";
const char* const CompressorPluginGroup = "assetcookerOGRENEXT_TestApp_Compressors";
const char* const WorkFolder = "work/cookedtextures";
const char* const PlaneMesh = "assetcookerOGRENEXT_TestApp/TexturePlane";
const char* const ViewWorkspace = "assetcookerOGRENEXT_TestApp/TextureWorkspace";
const char* const ResourceGroup = "CookedTextures";
const UInt32 ViewSize = 256;
const UInt32 KindCount = 5;
const char* const Kinds[ KindCount ] = { "Ramp", "Bumps", "Rough", "Cut", "Glass" };

typedef GUCEF::vector< UInt8 > TPixelVector;

/** The light of the drawn view: that from above and from below, and that of the directional light */
class CViewLight
{
    public:

    Float32 above;
    Float32 below;
    Float32 direct;

    CViewLight( Float32 aboveStrength, Float32 belowStrength, Float32 directStrength )
        : above( aboveStrength )
        , below( belowStrength )
        , direct( directStrength )
    {GUCEF_TRACE;

    }
};

/*-------------------------------------------------------------------------*/

/** A preset with the formats that the texture of each kind has on the GPU */
class CPresetCase
{
    public:

    CORE::CString preset;
    Ogre::PixelFormatGpu formats[ KindCount ];

    CPresetCase( const char* presetName, Ogre::PixelFormatGpu colour, Ogre::PixelFormatGpu alpha, Ogre::PixelFormatGpu normal, Ogre::PixelFormatGpu mask )
        : preset( presetName )
    {GUCEF_TRACE;

        formats[ 0 ] = colour;
        formats[ 1 ] = normal;
        formats[ 2 ] = mask;
        formats[ 3 ] = formats[ 4 ] = alpha;
    }
};
typedef GUCEF::vector< CPresetCase > TPresetCaseVector;

/** The first case has pictures: what the others are compared with */
void
GetPresetCases( TPresetCaseVector& cases )
{GUCEF_TRACE;

    cases.push_back( CPresetCase( "pictures", Ogre::PFG_BGRA8_UNORM_SRGB, Ogre::PFG_BGRA8_UNORM_SRGB, Ogre::PFG_BGRA8_UNORM, Ogre::PFG_R8_UNORM ) );
    cases.push_back( CPresetCase( "desktop", Ogre::PFG_BC7_UNORM_SRGB, Ogre::PFG_BC7_UNORM_SRGB, Ogre::PFG_BC5_UNORM, Ogre::PFG_BC4_UNORM ) );
    cases.push_back( CPresetCase( "desktop-legacy", Ogre::PFG_BC1_UNORM_SRGB, Ogre::PFG_BC3_UNORM_SRGB, Ogre::PFG_BC5_UNORM, Ogre::PFG_BC4_UNORM ) );
    cases.push_back( CPresetCase( "web", Ogre::PFG_BC1_UNORM_SRGB, Ogre::PFG_BC3_UNORM_SRGB, Ogre::PFG_BC5_UNORM, Ogre::PFG_BC4_UNORM ) );
    cases.push_back( CPresetCase( "mobile-es3", Ogre::PFG_ETC2_RGB8_UNORM_SRGB, Ogre::PFG_ETC2_RGBA8_UNORM_SRGB, Ogre::PFG_ETC2_RGB8_UNORM, Ogre::PFG_ETC2_RGB8_UNORM ) );
    cases.push_back( CPresetCase( "mobile", Ogre::PFG_ASTC_RGBA_UNORM_6X6_sRGB, Ogre::PFG_ASTC_RGBA_UNORM_5X5_sRGB, Ogre::PFG_ASTC_RGBA_UNORM_4X4_LDR, Ogre::PFG_ASTC_RGBA_UNORM_6X6_LDR ) );
}

/*-------------------------------------------------------------------------*/

/** 256 x 256: a ramp of tinted greys, a normal map of round bumps, roughness and metalness, a cut out, a fading opacity */
bool
WriteTexturePicture( UInt32 kind, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const UInt32 side = 256;
    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, side, side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* texel = static_cast< UInt8* >( picture->GetDataPtr() );
    for ( UInt32 y=0; y<side; ++y )
    {
        for ( UInt32 x=0; x<side; ++x, texel += 4 )
        {
            texel[ 3 ] = 255;
            if ( 1 == kind )
            {
                const Float32 slope[ 2 ] = { 0.6f * sinf( x * 6.2832f / 64.0f ), 0.6f * sinf( y * 6.2832f / 64.0f ) };
                const Float32 z = sqrtf( 1.0f - slope[ 0 ] * slope[ 0 ] - slope[ 1 ] * slope[ 1 ] );
                texel[ 0 ] = (UInt8) ( 127.5f + 127.5f * slope[ 0 ] + 0.5f );
                texel[ 1 ] = (UInt8) ( 127.5f + 127.5f * slope[ 1 ] + 0.5f );
                texel[ 2 ] = (UInt8) ( 127.5f + 127.5f * z + 0.5f );
            }
            else
            if ( 2 == kind )
            {
                texel[ 0 ] = 255;
                texel[ 1 ] = (UInt8) ( 64 + x / 2 );
                texel[ 2 ] = (UInt8) ( y / 2 );
            }
            else
            {
                texel[ 0 ] = (UInt8) x;
                texel[ 1 ] = (UInt8) ( ( x * 7 ) / 8 );
                texel[ 2 ] = (UInt8) ( ( x + y ) / 2 );
                if ( 3 == kind )
                    texel[ 3 ] = ( ( x / 32 ) + ( y / 32 ) ) % 2 ? 255 : 0;
                if ( 4 == kind )
                    texel[ 3 ] = (UInt8) ( 32 + ( y * 3 ) / 4 );
            }
        }
    }
    return CTextureBaker::SavePng( vfsPath, *picture );
}

/*-------------------------------------------------------------------------*/

/** The light of the faces of the test cube, in the order of the profile of a cube: +X, -X, +Y, -Y, +Z, -Z */
const Float32 LightFaces[ 6 ][ 3 ] = { { 32.0f, 8.0f, 2.0f }, { 0.25f, 0.5f, 1.0f }, { 1.0f, 64.0f, 4.0f }, { 0.125f, 0.125f, 0.125f }, { 6.0f, 3.0f, 1.5f }, { 2.0f, 8.0f, 256.0f } };

/** Six Radiance pictures of 16 x 16 texels in the 'src' folder, one of each light */
bool
WriteLightFaces( const CORE::CString& folder, CORE::CString::StringVector& files )
{GUCEF_TRACE;

    const CORE::CString header( "#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y 16 +X 16\n" );
    for ( UInt32 f=0; f<6; ++f )
    {
        int exponent = 0;
        frexp( std::max( LightFaces[ f ][ 0 ], std::max( LightFaces[ f ][ 1 ], LightFaces[ f ][ 2 ] ) ), &exponent );
        GUCEF::vector< UInt8 > file( header.C_String(), header.C_String() + header.ByteSize() - 1 );
        for ( UInt32 t=0; t<16*16; ++t )
        {
            for ( UInt32 c=0; c<3; ++c )
                file.push_back( (UInt8) ldexp( LightFaces[ f ][ c ], 8 - exponent ) );
            file.push_back( (UInt8) ( exponent + 128 ) );
        }
        CORE::CDynamicBuffer bytes;
        bytes.CopyFrom( (UInt32) file.size(), &file[ 0 ] );
        files.push_back( folder + "/src/light" + CORE::ToString( f ) + ".hdr" );
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( files.back(), bytes, 0, true ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether the first texel or block of a level has the light, to within 1.6% */
bool
HasLight( const UInt8* data, bool isBlock, const Float32 light[ 3 ] )
{GUCEF_TRACE;

    Float32 texels[ 64 ];
    if ( isBlock )
        IMAGE::CBcBlockDecoder::DecodeBc6h( data, false, texels );
    else
    {
        UInt32 packed = 0;
        memcpy( &packed, data, sizeof( packed ) );
        MATH::UnpackR11G11B10Float< Float32 >( packed, texels );
    }
    for ( UInt32 c=0; c<3; ++c )
        if ( fabsf( texels[ c ] - light[ c ] ) > 0.016f * light[ c ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The cube of light as a preset cooks it */
bool
CookLightCube( const CORE::CString& preset )
{GUCEF_TRACE;

    const CORE::CString folder( WorkFolder );
    CAssetTexture cube;
    cube.name = "Light";
    cube.shape = TEXTURESHAPE_CUBE;
    cube.usage = TEXTUREUSAGE_HDR;
    CTextureCooker cooker( folder + "/out/" + preset, preset, folder + "/inter", folder + "/src", CCookProfile( preset ), "ogrenext" );
    CConversionReport report;
    report.SelectAsset( "asset" );
    CORE::CString name;
    return WriteLightFaces( folder, cube.faceFiles ) && cooker.Cook( cube, name, report ) && preset + "/Light.cube.dds" == name && 0 == CountReportedErrors( report );
}

/*-------------------------------------------------------------------------*/

/** OgreNext loads the one file of the cube with its mipmaps, and the texture on the GPU has the light of each face */
void
TestLightCube( const CORE::CString& preset, Ogre::PixelFormatGpu format )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* manager = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* cube = manager->createOrRetrieveTexture( ( preset + "/Light.cube.dds" ).STL_String(), Ogre::GpuPageOutStrategy::Discard, 0, Ogre::TextureTypes::TypeCube, ResourceGroup );
    cube->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    cube->waitForData();
    ASSERT_TRUE( format == cube->getPixelFormat() && Ogre::TextureTypes::TypeCube == cube->getTextureType() );
    ASSERT_TRUE( 16 == cube->getWidth() && 6 == cube->getNumSlices() && 5 == cube->getNumMipmaps() );
    if ( format == cube->getPixelFormat() && 5 == cube->getNumMipmaps() )
    {
        Ogre::Image2 image;
        image.convertFromTexture( cube, 0, 4 );
        for ( Ogre::uint8 level=0; level<5; ++level )
        {
            const Ogre::TextureBox box = image.getData( level );
            for ( UInt32 f=0; f<6; ++f )
                ASSERT_TRUE( HasLight( static_cast< const UInt8* >( box.data ) + f * box.bytesPerImage, Ogre::PFG_BC6H_UF16 == format, LightFaces[ f ] ) );
        }
    }
    manager->destroyTexture( cube );
}

/*-------------------------------------------------------------------------*/

/** The colours of the faces of a cube texture */
const UInt8 FaceColours[ 6 ][ 3 ] = { { 200, 30, 10 }, { 20, 180, 40 }, { 30, 60, 220 }, { 240, 240, 10 }, { 10, 200, 200 }, { 90, 90, 90 } };

/** A cube of colours as a preset cooks it for OgreNext: one file of blocks, or six pictures when the faces of the blocks would be files of their own */
bool
CookColourCube( const CORE::CString& preset, const CORE::CString& expectedName )
{GUCEF_TRACE;

    const CORE::CString folder( WorkFolder );
    CAssetTexture cube;
    cube.name = "Tones";
    cube.shape = TEXTURESHAPE_CUBE;
    cube.usage = TEXTUREUSAGE_COLOUR;
    for ( UInt32 f=0; f<6; ++f )
    {
        cube.faceFiles.push_back( folder + "/src/tone" + CORE::ToString( f ) + ".png" );
        if ( !WriteTestPicture( cube.faceFiles[ f ], FaceColours[ f ][ 0 ], FaceColours[ f ][ 1 ], FaceColours[ f ][ 2 ], 255 ) )
            return false;
    }
    CTextureCooker cooker( folder + "/out/" + preset, preset, folder + "/inter", folder + "/src", CCookProfile( preset ), "ogrenext" );
    cooker.SetCompressedFaceFiles( false );
    CConversionReport report;
    report.SelectAsset( "asset" );
    CORE::CString name;
    return cooker.Cook( cube, name, report, CTextureCooker::READER_ALL_CHANNELS ) && preset + expectedName == name && 0 == CountReportedErrors( report );
}

/*-------------------------------------------------------------------------*/

/** OgreNext loads the cube by its name, and each face on the GPU has its colour */
void
TestColourCube( const CORE::CString& name, Ogre::PixelFormatGpu format )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* manager = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* cube = manager->createOrRetrieveTexture( name.STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::PrefersLoadingFromFileAsSRGB, Ogre::TextureTypes::TypeCube, ResourceGroup );
    cube->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    cube->waitForData();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked textures: the cube " << name << " is " << Ogre::PixelFormatGpuUtils::toString( cube->getPixelFormat() ) << " with " << (UInt32) cube->getNumSlices() << " slices" );
    ASSERT_TRUE( format == cube->getPixelFormat() && Ogre::TextureTypes::TypeCube == cube->getTextureType() && 6 == cube->getNumSlices() );
    if ( format == cube->getPixelFormat() && 6 == cube->getNumSlices() )
    {
        Ogre::Image2 image;
        image.convertFromTexture( cube, 0, 0 );
        const Ogre::TextureBox box = image.getData( 0 );
        for ( UInt32 f=0; f<6; ++f )
        {
            const UInt8* data = static_cast< const UInt8* >( box.data ) + f * box.bytesPerImage;
            UInt8 texels[ 64 ];
            if ( Ogre::PFG_BC7_UNORM_SRGB == format )
                IMAGE::CBcBlockDecoder::DecodeBc7( data, texels );
            else
            {
                // blue is first
                for ( UInt32 c=0; c<3; ++c )
                    texels[ c ] = data[ 2 - c ];
            }
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( abs( (int) texels[ c ] - (int) FaceColours[ f ][ c ] ) <= 3 );
        }
    }
    manager->destroyTexture( cube );
}

/*-------------------------------------------------------------------------*/

/** The document with the materials of a preset, whose names and texture names start with that of the preset */
bool
CookPreset( const CORE::CString& preset, CORE::CString& document )
{GUCEF_TRACE;

    CAssetScene scene;
    const CORE::CString folder( WorkFolder );
    for ( UInt32 i=0; i<KindCount; ++i )
    {
        CAssetTexture texture;
        texture.name = Kinds[ i ];
        texture.usage = 1 == i ? TEXTUREUSAGE_NORMAL : ( 2 == i ? TEXTUREUSAGE_MASK : TEXTUREUSAGE_COLOUR );
        texture.sources.push_back( folder + "/src/" + Kinds[ i ] + ".png" );
        texture.bakedPath = texture.sources[ 0 ];
        scene.textures.push_back( texture );
        CAssetMaterial material;
        material.name = preset + Kinds[ i ];
        material.metallicFactor = 2 == i ? 1.0f : 0.0f;
        material.roughnessFactor = 1.0f;
        CAssetTextureReference& reference = 1 == i ? material.normalTexture : ( 2 == i ? material.metallicRoughnessTexture : material.baseColorTexture );
        reference.textureIndex = (Int32) i;
        if ( 3 == i )
            material.alphaMode = ALPHAMODE_MASK;
        if ( 4 == i )
            material.alphaMode = ALPHAMODE_BLEND;
        scene.materials.push_back( material );
    }
    CCookProfile profile( "pictures" == preset ? CORE::CString( "desktop" ) : preset );
    if ( "pictures" == preset )
    {
        profile.alphaTextureFormat.Clear();
        for ( UInt32 u=0; u<TEXTUREUSAGE_COUNT; ++u )
            profile.textureFormats[ u ] = "png";
    }
    CMaterialTextureDeriver::AdaptFormats( profile );
    CConversionReport report;
    report.SelectAsset( "asset" );
    CMaterialPlanTable plans( scene, report );
    CTextureCooker textures( folder + "/out/" + preset, preset, folder + "/inter", folder + "/src", profile, "ogrenext" );
    CHlmsMaterialWriter writer( scene, plans, textures, profile, preset + "/asset", report );
    for ( UInt32 i=0; i<KindCount; ++i )
        writer.AddMaterial( scene.materials[ i ].name, (Int32) i );
    document = writer.GetText();
    return 0 == CountReportedErrors( report ) && !document.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

/** The document with a light surface without and with an occlusion map, black in its left half and white in the other, and one with a picture as well */
bool
CookOcclusion( CORE::CString& document )
{GUCEF_TRACE;

    const CORE::CString folder( WorkFolder );
    const UInt32 side = 64;
    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, side, side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* texel = static_cast< UInt8* >( picture->GetDataPtr() );
    for ( UInt32 i=0; i<side*side; ++i, texel+=4 )
    {
        texel[ 0 ] = i % side < side / 2 ? 0 : 255;
        texel[ 1 ] = texel[ 2 ] = 128;
        texel[ 3 ] = 255;
    }
    if ( !CTextureBaker::SavePng( folder + "/src/Occlusion.png", *picture ) )
        return false;

    CAssetScene scene;
    const char* const textureNames[ 2 ] = { "Occlusion", "Ramp" };
    for ( UInt32 i=0; i<2; ++i )
    {
        CAssetTexture texture;
        texture.name = textureNames[ i ];
        texture.usage = 0 == i ? TEXTUREUSAGE_MASK : TEXTUREUSAGE_COLOUR;
        texture.sources.push_back( folder + "/src/" + textureNames[ i ] + ".png" );
        texture.bakedPath = texture.sources[ 0 ];
        scene.textures.push_back( texture );
    }
    const char* const names[ 5 ] = { "occlusionNone", "occlusionFull", "occlusionHalf", "occlusionPicture", "occlusionPictureNone" };
    const Float32 strengths[ 5 ] = { 0.0f, 1.0f, 0.5f, 1.0f, 0.0f };
    for ( UInt32 i=0; i<5; ++i )
    {
        CAssetMaterial material;
        material.name = names[ i ];
        material.metallicFactor = 0.0f;
        material.roughnessFactor = 1.0f;
        if ( strengths[ i ] > 0.0f )
        {
            material.occlusionTexture = CAssetTextureReference( 0 );
            material.occlusionTexture.scale = strengths[ i ];
        }
        if ( i >= 3 )
            material.baseColorTexture = CAssetTextureReference( 1 );
        scene.materials.push_back( material );
    }
    CCookProfile profile;
    CMaterialTextureDeriver::AdaptFormats( profile );
    CConversionReport report;
    report.SelectAsset( "asset" );
    CMaterialPlanTable plans( scene, report );
    CTextureCooker textures( folder + "/out/occlusion", "occlusion", folder + "/inter", folder + "/src", profile, "ogrenext" );
    CHlmsMaterialWriter writer( scene, plans, textures, profile, "occlusion/asset", report );
    for ( UInt32 i=0; i<5; ++i )
        writer.AddMaterial( scene.materials[ i ].name, (Int32) i );
    document = writer.GetText();
    return 0 == CountReportedErrors( report ) && document.HasSubstr( "detail_diffuse3" ) >= 0;
}

/*-------------------------------------------------------------------------*/

/** OgreNext on OpenGL without a display. False when the system has no such driver */
bool
StartEngine( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance() )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", CORE::CString( EnginePluginGroup ) );
    group->SetAttribute( "LoadImmediately", true );
    const char* const plugins[ 3 ] = { "OgreNextRenderSystem_GL3Plus", "OgreNextPlugin_GucefVFS", "OgreNextCodec_GucefIMAGE" };
    for ( UInt32 p=0; p<3; ++p )
    {
        const CORE::CString name( plugins[ p ] );
        CORE::CDataNode* entry = group->AddChild( "PluginMetaData" );
        entry->SetAttribute( "Description", name );
        entry->SetAttribute( "Path", CORE::CString( "$MODULEDIR$" ) );
        entry->SetAttribute( "Filename", name );
        entry->SetAttribute( "AltFilename", name + "_d" );
        entry->SetAttribute( "Type", CORE::CString( "OgreNextPlugin" ) );
        entry->SetAttribute( "LoadFailAllowed", false );
    }
    if ( !CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) )
        return false;
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& setup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup::SRenderSystemOption offscreen;
    offscreen.renderer = "OpenGL 3+ Rendering Subsystem";
    offscreen.name = "Interface";
    offscreen.value = "Headless EGL / PBuffer";
    setup.AddRenderSystemOption( offscreen );
    return setup.InitialiseRoot( "OpenGL" ) && GUCEF_NULL != Ogre::Root::getSingletonPtr() &&
           GUCEF_NULL != Ogre::Root::getSingleton().createRenderWindow( "CookedTextures", 64, 64, false ) && setup.RegisterHlms();
}

/*-------------------------------------------------------------------------*/

void
StopEngine( void )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( EnginePluginGroup );
    pluginControl.ClearMetaDataFromGroup( EnginePluginGroup );
    PLUGINGLUE::OGRENEXT::COgreNextGlobal::Deinstance();
}

/*-------------------------------------------------------------------------*/

/** A plane with tangents that fills most of the view of a camera, lit from the side */
void
DrawDatablock( const Ogre::String& datablockName, const CViewLight& viewLight, TPixelVector& pixels, const Ogre::String& meshName = PlaneMesh )
{GUCEF_TRACE;

    Ogre::Root& root = Ogre::Root::getSingleton();
    const Ogre::String& group = Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME;
    if ( !Ogre::MeshManager::getSingleton().getByName( PlaneMesh ) )
    {
        const Ogre::String oldName = Ogre::String( PlaneMesh ) + "_v1";
        Ogre::v1::MeshPtr old = Ogre::v1::MeshManager::getSingleton().createPlane( oldName, group, Ogre::Plane( Ogre::Vector3::UNIT_Z, 0.0f ), 3.0f, 3.0f );
        old->buildTangentVectors();
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createByImportingV1( PlaneMesh, group, old.get(), true, true, true );
        mesh->load();
        old->unload();
        Ogre::v1::MeshManager::getSingleton().remove( oldName );
    }
    Ogre::SceneManager* sceneManager = root.createSceneManager( Ogre::ST_GENERIC, 1, "CookedTextures" );
    sceneManager->setAmbientLight( Ogre::ColourValue( viewLight.above, viewLight.above, viewLight.above ), Ogre::ColourValue( viewLight.below, viewLight.below, viewLight.below ), Ogre::Vector3::UNIT_Y );
    Ogre::Light* light = sceneManager->createLight();
    light->setType( Ogre::Light::LT_DIRECTIONAL );
    light->setPowerScale( viewLight.direct );
    Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    lightNode->attachObject( light );
    light->setDirection( Ogre::Vector3( -0.5f, -0.2f, -1.0f ).normalisedCopy() );
    Ogre::Item* item = sceneManager->createItem( Ogre::MeshManager::getSingleton().getByName( meshName ) );
    item->setDatablock( root.getHlmsManager()->getDatablock( datablockName ) );
    sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( item );
    Ogre::Camera* camera = sceneManager->createCamera( "camera" );
    camera->setPosition( 0.2f, 0.1f, 4.5f );
    camera->lookAt( 0.0f, 0.0f, 0.0f );
    camera->setFOVy( Ogre::Radian( 0.8f ) );
    camera->setAspectRatio( 1.0f );
    camera->setNearClipDistance( 0.1f );
    camera->setFarClipDistance( 100.0f );

    Ogre::TextureGpuManager* textures = root.getRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* view = textures->createTexture( "CookedTexturesView", Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
    view->setResolution( ViewSize, ViewSize );
    view->setPixelFormat( Ogre::PFG_RGBA8_UNORM_SRGB );
    view->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    Ogre::CompositorManager2* compositor = root.getCompositorManager2();
    if ( !compositor->hasWorkspaceDefinition( ViewWorkspace ) )
        compositor->createBasicWorkspaceDef( ViewWorkspace, Ogre::ColourValue( 0.0f, 0.0f, 0.3f, 1.0f ) );
    Ogre::CompositorWorkspace* workspace = compositor->addWorkspace( sceneManager, view, camera, ViewWorkspace, true );
    // the first frame asks for the textures, the next one has them
    root.renderOneFrame();
    textures->waitForStreamingCompletion();
    root.renderOneFrame();
    Ogre::Image2 image;
    image.convertFromTexture( view, 0, 0 );
    pixels.assign( (size_t) ViewSize * ViewSize * 4, 0 );
    const Ogre::TextureBox box = image.getData( 0 );
    for ( UInt32 y=0; y<ViewSize; ++y )
        memcpy( &pixels[ (size_t) y * ViewSize * 4 ], box.at( 0, y, 0 ), (size_t) ViewSize * 4 );
    compositor->removeWorkspace( workspace );
    textures->destroyTexture( view );
    root.destroySceneManager( sceneManager );
}

/*-------------------------------------------------------------------------*/

/** Whether two pictures are alike but for the losses of a block compression */
bool
IsClosePicture( const CORE::CString& what, const TPixelVector& a, const TPixelVector& b )
{GUCEF_TRACE;

    UInt32 covered = 0, strong = 0;
    Float64 sum = 0.0;
    for ( size_t i=0; i+3<a.size() && a.size() == b.size(); i+=4 )
    {
        bool isCovered = false, isStrong = false;
        UInt32 difference = 0;
        for ( size_t c=0; c<3; ++c )
        {
            const int channel = abs( (int) a[ i + c ] - (int) b[ i + c ] );
            difference += (UInt32) channel;
            isStrong = isStrong || channel > 24;
            isCovered = isCovered || abs( (int) b[ i + c ] - (int) b[ c ] ) > 6;
        }
        if ( !isCovered )
            continue;
        ++covered;
        strong += isStrong ? 1 : 0;
        sum += difference / 3.0;
    }
    const Float64 mean = 0 < covered ? sum / covered : 255.0;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked textures, " << what << ": " << covered << " pixels covered, mean difference " << mean << ", " << strong << " differ strongly" );
    return 5000 < covered && mean < 2.5 && strong * 50 <= covered;
}

/*-------------------------------------------------------------------------*/

/** The texture of a kind in the datablock of a preset */
Ogre::TextureGpu*
GetTexture( const CORE::CString& preset, UInt32 kind )
{GUCEF_TRACE;

    const Ogre::HlmsPbsDatablock* datablock = dynamic_cast< Ogre::HlmsPbsDatablock* >( Ogre::Root::getSingleton().getHlmsManager()->getDatablockNoDefault( ( preset + Kinds[ kind ] ).STL_String() ) );
    if ( GUCEF_NULL == datablock )
        return GUCEF_NULL;
    return datablock->getTexture( 1 == kind ? Ogre::PBSM_NORMAL : ( 2 == kind ? Ogre::PBSM_ROUGHNESS : Ogre::PBSM_DIFFUSE ) );
}

/*-------------------------------------------------------------------------*/

bool
IsSupported( const CPresetCase& presetCase )
{GUCEF_TRACE;

    // checkSupport() of the texture manager only knows the limits of the texture types, not the compressed formats
    const Ogre::RenderSystemCapabilities* capabilities = Ogre::Root::getSingleton().getRenderSystem()->getCapabilities();
    switch ( presetCase.formats[ 0 ] )
    {
        case Ogre::PFG_BC7_UNORM_SRGB: return capabilities->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_BC6H_BC7 );
        case Ogre::PFG_BC1_UNORM_SRGB: return capabilities->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_DXT );
        case Ogre::PFG_ETC2_RGB8_UNORM_SRGB: return capabilities->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_ETC2 );
        case Ogre::PFG_ASTC_RGBA_UNORM_6X6_sRGB: return capabilities->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_ASTC );
        default: return true;
    }
}

/*-------------------------------------------------------------------------*/

void
TestPreset( const CPresetCase& presetCase, const CORE::CString& document, GUCEF::vector< TPixelVector >& references )
{GUCEF_TRACE;

    Ogre::String copy = document.STL_String();
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( ( presetCase.preset + ".material.json" ).STL_String(), &copy[ 0 ], copy.size(), false, true ) );
    Ogre::Root::getSingleton().getHlmsManager()->parseScript( stream, ResourceGroup );
    for ( UInt32 i=0; i<KindCount; ++i )
    {
        const CORE::CString what = presetCase.preset + " " + Kinds[ i ];
        TPixelVector picture;
        DrawDatablock( ( presetCase.preset + Kinds[ i ] ).STL_String(), CViewLight( 0.1f, 0.1f, 3.0f ), picture );
        Ogre::TextureGpu* texture = GetTexture( presetCase.preset, i );
        ASSERT_TRUE( GUCEF_NULL != texture );
        if ( GUCEF_NULL == texture )
            continue;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked textures, " << what << ": " << texture->getNameStr() << " is " << Ogre::PixelFormatGpuUtils::toString( texture->getPixelFormat() )
            << " with " << (UInt32) texture->getNumMipmaps() << " levels" );
        ASSERT_TRUE( presetCase.formats[ i ] == texture->getPixelFormat() );
        ASSERT_TRUE( 256 == texture->getWidth() && 256 == texture->getHeight() && 9 == texture->getNumMipmaps() );
        if ( references.size() <= i )
            references.push_back( picture );
        else
            ASSERT_TRUE( IsClosePicture( what, picture, references[ i ] ) );
    }
}

/*-------------------------------------------------------------------------*/

/** The linear light of the green channel in a square of 16 x 16 pixels in the middle of the left or the right half of the plane */
Float32
GetSideLight( const TPixelVector& pixels, bool isRight )
{GUCEF_TRACE;

    Float64 sum = 0.0;
    for ( UInt32 y=120; y<136; ++y )
        for ( UInt32 x=0; x<16; ++x )
            sum += pow( pixels[ ( (size_t) y * ViewSize + ( isRight ? 162 : 68 ) + x ) * 4 + 1 ] / 255.0, 2.2 );
    return (Float32) ( sum / 256.0 );
}

/*-------------------------------------------------------------------------*/

/** What the occlusion map takes of the light, by the kind of light, its strength and the material */
void
TestOcclusion( const CORE::CString& document )
{GUCEF_TRACE;

    Ogre::String copy = document.STL_String();
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( "occlusion.material.json", &copy[ 0 ], copy.size(), false, true ) );
    Ogre::Root::getSingleton().getHlmsManager()->parseScript( stream, ResourceGroup );

    // the shaders of a light from around of one strength and of one that differs above and below are not the same
    const CViewLight around[ 2 ] = { CViewLight( 0.5f, 0.5f, 0.0f ), CViewLight( 0.6f, 0.4f, 0.0f ) };
    for ( UInt32 a=0; a<2; ++a )
    {
        TPixelVector none, full, half, picture, pictureNone;
        DrawDatablock( "occlusionNone", around[ a ], none );
        DrawDatablock( "occlusionFull", around[ a ], full );
        DrawDatablock( "occlusionHalf", around[ a ], half );
        DrawDatablock( "occlusionPicture", around[ a ], picture );
        DrawDatablock( "occlusionPictureNone", around[ a ], pictureNone );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked textures, occlusion " << a << ": none " << GetSideLight( none, false ) << " " << GetSideLight( none, true ) << ", full " << GetSideLight( full, false ) << " "
            << GetSideLight( full, true ) << ", half " << GetSideLight( half, false ) << " " << GetSideLight( half, true ) << ", picture " << GetSideLight( picture, false ) << " " << GetSideLight( picture, true )
            << ", picture without " << GetSideLight( pictureNone, false ) << " " << GetSideLight( pictureNone, true ) );
        ASSERT_TRUE( GetSideLight( none, false ) > 0.1f && GetSideLight( none, true ) > 0.1f );
        ASSERT_TRUE( GetSideLight( full, false ) < 0.02f && IsNearValue( GetSideLight( full, true ), GetSideLight( none, true ), 0.01f ) );
        ASSERT_TRUE( IsNearValue( GetSideLight( half, false ) / GetSideLight( none, false ), 0.5f, 0.05f ) && IsNearValue( GetSideLight( half, true ), GetSideLight( none, true ), 0.01f ) );
        ASSERT_TRUE( GetSideLight( pictureNone, false ) > 0.002f && GetSideLight( picture, false ) < 0.1f * GetSideLight( pictureNone, false ) );
        ASSERT_TRUE( IsNearValue( GetSideLight( picture, true ), GetSideLight( pictureNone, true ), 0.01f ) );
    }

    TPixelVector none, full;
    DrawDatablock( "occlusionNone", CViewLight( 0.0f, 0.0f, 3.0f ), none );
    DrawDatablock( "occlusionFull", CViewLight( 0.0f, 0.0f, 3.0f ), full );
    ASSERT_TRUE( GetSideLight( none, false ) > 0.1f && IsNearValue( GetSideLight( none, false ), GetSideLight( full, false ), 0.005f ) && IsNearValue( GetSideLight( none, true ), GetSideLight( full, true ), 0.005f ) );

    // switched off, the map changes nothing
    PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs* hlms = dynamic_cast< PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs* >( Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS ) );
    ASSERT_TRUE( GUCEF_NULL != hlms && hlms->IsOcclusionEnabled() );
    if ( GUCEF_NULL == hlms )
        return;
    hlms->SetOcclusionEnabled( false );
    DrawDatablock( "occlusionNone", around[ 0 ], none );
    DrawDatablock( "occlusionFull", around[ 0 ], full );
    hlms->SetOcclusionEnabled( true );
    ASSERT_TRUE( GetSideLight( none, false ) > 0.1f && IsNearValue( GetSideLight( none, false ), GetSideLight( full, false ), 0.005f ) );
}

/*-------------------------------------------------------------------------*/

/** A square that faces the camera, whose normals point away from its middle for a 'splay' above 0 */
CAssetMesh
MakeFrameSquare( const CORE::CString& name, Float32 splay )
{GUCEF_TRACE;

    CAssetSubMesh square;
    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 x = 1 == c || 2 == c ? 1.0f : -1.0f, y = c >= 2 ? 1.0f : -1.0f;
        const Float32 length = sqrtf( 1.0f + 2.0f * splay * splay );
        const Float32 values[ 6 ] = { 1.5f * x, 1.5f * y, 0.0f, x * splay / length, y * splay / length, 1.0f / length };
        square.positions.insert( square.positions.end(), values, values + 3 );
        square.normals.insert( square.normals.end(), values + 3, values + 6 );
        square.uvSets[ 0 ].push_back( 0.5f + 0.5f * x );
        square.uvSets[ 0 ].push_back( 0.5f - 0.5f * y );
    }
    static const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    square.indices.assign( indices, indices + 6 );
    CMeshPreparation::GenerateTangents( square, 0 );
    CAssetMesh mesh;
    mesh.name = name;
    mesh.subMeshes.push_back( square );
    return mesh;
}

/*-------------------------------------------------------------------------*/

const char* const FrameMaterials[ 3 ] = { "frameNone", "frameNormalised", "frameInterpolated" };

/** Bakes a flat square onto one whose normals are far apart, for both frames, and writes a material with each normal map and one without */
bool
CookFrames( CORE::CString& document )
{GUCEF_TRACE;

    const CORE::CString folder( WorkFolder );
    const CAssetMesh flat = MakeFrameSquare( "flat", 0.0f ), splayed = MakeFrameSquare( "splayed", 0.6f );
    CMaterialSurfaceSampler surfaces;
    if ( !surfaces.SetGeometry( flat ) )
        return false;
    CAssetScene scene;
    for ( UInt32 m=0; m<3; ++m )
    {
        CAssetMaterial material;
        material.name = FrameMaterials[ m ];
        material.metallicFactor = 0.0f;
        material.roughnessFactor = 0.5f;
        if ( m > 0 )
        {
            CSurfaceTransferSettings settings;
            settings.tangentFrame = 1 == m ? CSurfaceTransferSettings::TANGENTFRAME_NORMALISED : CSurfaceTransferSettings::TANGENTFRAME_INTERPOLATED;
            CSurfaceTransferBaker::CInput input;
            input.source = &surfaces;
            input.target = &splayed;
            input.side = 256;
            CSurfaceTransferBaker::CResult baked;
            CORE::CString problem;
            CAssetTexture texture;
            texture.name = material.name;
            texture.usage = TEXTUREUSAGE_NORMAL;
            texture.sources.push_back( folder + "/src/" + material.name + ".png" );
            texture.bakedPath = texture.sources[ 0 ];
            if ( !CSurfaceTransferBaker::Bake( input, settings, baked, problem ) || baked.normal.IsNULL() || !CTextureBaker::SavePng( texture.bakedPath, *baked.normal ) )
                return false;
            material.normalTexture = CAssetTextureReference( (Int32) scene.textures.size() );
            scene.textures.push_back( texture );
        }
        scene.materials.push_back( material );
    }
    // pictures as they are: the loss of a compression is not what is measured
    CCookProfile profile;
    profile.alphaTextureFormat.Clear();
    for ( UInt32 u=0; u<TEXTUREUSAGE_COUNT; ++u )
        profile.textureFormats[ u ] = "png";
    CMaterialTextureDeriver::AdaptFormats( profile );
    CConversionReport report;
    report.SelectAsset( "asset" );
    CMaterialPlanTable plans( scene, report );
    CTextureCooker textures( folder + "/out/frames", "frames", folder + "/inter", folder + "/src", profile, "ogrenext" );
    CHlmsMaterialWriter writer( scene, plans, textures, profile, "frames/asset", report );
    for ( UInt32 m=0; m<3; ++m )
        writer.AddMaterial( FrameMaterials[ m ], (Int32) m );
    document = writer.GetText();
    return 0 == CountReportedErrors( report );
}

/*-------------------------------------------------------------------------*/

/** The average difference of the channels of two views in steps of 8 bits */
Float32
GetAverageDifference( const TPixelVector& a, const TPixelVector& b )
{GUCEF_TRACE;

    UInt64 sum = 0;
    for ( size_t i=0; i<a.size() && i<b.size(); ++i )
        sum += (UInt64) abs( (Int32) a[ i ] - (Int32) b[ i ] );
    return a.empty() ? 0.0f : (Float32) sum / (Float32) ( a.size() / 4 * 3 );
}

/*-------------------------------------------------------------------------*/

void
TestFrames( const CORE::CString& document )
{GUCEF_TRACE;

    Ogre::String copy = document.STL_String();
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( "frames.material.json", &copy[ 0 ], copy.size(), false, true ) );
    Ogre::Root::getSingleton().getHlmsManager()->parseScript( stream, ResourceGroup );

    // the meshes as the cooker makes them: the packed tangent frame is part of what the bake has to agree with
    CAssetScene scene;
    scene.meshes.push_back( MakeFrameSquare( "flat", 0.0f ) );
    scene.meshes.push_back( MakeFrameSquare( "splayed", 0.6f ) );
    for ( Int32 m=0; m<2; ++m )
    {
        const UInt32 node = scene.AddNode( scene.meshes[ (size_t) m ].name );
        scene.nodes[ node ].mesh = m;
    }
    COgreNextCooker cooker;
    ASSERT_TRUE( cooker.UsesNormalisedTangentFrame() );
    CORE::CDataNode options( "options" ), built;
    options.SetAttribute( "name", CORE::CString( "frames" ) );
    CConversionReport report;
    const bool isBuilt = cooker.BuildInMemory( scene, options, built, report );
    ASSERT_TRUE( isBuilt );
    Ogre::String names[ 2 ];
    for ( CORE::CDataNode::const_iterator i = built.ConstBegin(); i != built.ConstEnd(); ++i )
        if ( (*i)->GetName() == "mesh" )
            names[ "1" == (*i)->GetAttributeValue( "mesh" ).AsString() ? 1 : 0 ] = (*i)->GetAttributeValue( "name" ).AsString().STL_String();
    ASSERT_TRUE( !names[ 0 ].empty() && !names[ 1 ].empty() );
    if ( isBuilt && !names[ 0 ].empty() && !names[ 1 ].empty() )
    {
        const CViewLight light( 0.0f, 0.0f, 3.0f );
        TPixelVector wanted, without, normalised, interpolated;
        DrawDatablock( FrameMaterials[ 0 ], light, wanted, names[ 0 ] );
        DrawDatablock( FrameMaterials[ 0 ], light, without, names[ 1 ] );
        DrawDatablock( FrameMaterials[ 1 ], light, normalised, names[ 1 ] );
        DrawDatablock( FrameMaterials[ 2 ], light, interpolated, names[ 1 ] );
        const Float32 differences[ 3 ] = { GetAverageDifference( wanted, without ), GetAverageDifference( wanted, normalised ), GetAverageDifference( wanted, interpolated ) };
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked textures, frames: difference to a flat square without a map " << differences[ 0 ] << ", baked for normalised frames " << differences[ 1 ]
            << ", for interpolated ones " << differences[ 2 ] );
        ASSERT_TRUE( differences[ 0 ] > 5.0f );
        ASSERT_TRUE( differences[ 1 ] < 0.7f );
        ASSERT_TRUE( differences[ 2 ] > 2.0f * differences[ 1 ] );
    }
    cooker.ReleaseInMemory( built );
}

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformOgreNextCookedTextureTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.CookedTextures" );

    TPresetCaseVector cases;
    GetPresetCases( cases );
    CORE::CString::StringVector documents;
    CORE::CString occlusionDocument;
    CORE::CString framesDocument;
    bool isCooked = false;
    GUCEF_TESTFW_TESTCASE( "Cooked textures: materials with textures of every kind are cooked with every preset" )
    try
    {
        for ( UInt32 i=0; i<KindCount; ++i )
        {
            VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( CORE::CString( WorkFolder ) + "/src" );
            ASSERT_TRUE( WriteTexturePicture( i, CORE::CString( WorkFolder ) + "/src/" + Kinds[ i ] + ".png" ) );
        }
        const char* const plugins[ 4 ] = { "imgcompresspluginSQUISH", "imgcompresspluginBC7ENC", "imgcompresspluginETCPAK", "imgcompresspluginASTCENC" };
        for ( UInt32 i=0; i<4; ++i )
            ASSERT_TRUE( LoadCookTestPlugin( plugins[ i ], CompressorPluginGroup ) );
        isCooked = true;
        for ( size_t c=0; c<cases.size(); ++c )
        {
            CORE::CString document;
            isCooked = CookPreset( cases[ c ].preset, document ) && isCooked;
            documents.push_back( document );
        }
        ASSERT_TRUE( isCooked );
        ASSERT_TRUE( CookOcclusion( occlusionDocument ) );
        ASSERT_TRUE( CookFrames( framesDocument ) );
        ASSERT_TRUE( CookLightCube( "desktop" ) && CookLightCube( "mobile" ) );
        ASSERT_TRUE( CookColourCube( "desktop", "/Tones.cube.dds" ) && CookColourCube( "mobile", "/Tones.png" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    UnloadCookTestPlugins( CompressorPluginGroup );
    GUCEF_TESTFW_TESTCASE_END
    if ( !isCooked )
        return;

    bool isReady = false;
    GUCEF_TESTFW_TESTCASE( "Cooked textures: OgreNext starts on OpenGL without a display" )
        if ( CORE::GetEnv( "GUCEF_TEST_RENDER_GPU" ) == "0" )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_RENDER_GPU=0" );
        try
        {
            isReady = StartEngine();
            if ( isReady )
            {
                Ogre::ResourceGroupManager::getSingleton().createResourceGroup( ResourceGroup, false );
                Ogre::ResourceGroupManager::getSingleton().addResourceLocation( Ogre::String( WorkFolder ) + "/out", "GucefVFS", ResourceGroup, true );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked textures: " << e.getFullDescription() );
            isReady = false;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( !isReady )
        {
            StopEngine();
            GUCEF_TESTFW_SKIP( "the renderer cannot be used on this system" );
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !isReady )
        return;

    GUCEF::vector< TPixelVector > references;
    for ( size_t c=0; c<cases.size(); ++c )
    {
        const CORE::CString title = "Cooked textures: those of " + cases[ c ].preset + " have their formats and mipmaps on the GPU and draw what the pictures draw";
        GUCEF_TESTFW_TESTCASE( title.C_String() )
        const bool isSupported = IsSupported( cases[ c ] );
        try
        {
            if ( isSupported )
                TestPreset( cases[ c ], documents[ c ], references );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked textures: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( !isSupported )
            GUCEF_TESTFW_SKIP( "the render system has not the formats of the preset" );
        GUCEF_TESTFW_TESTCASE_END
    }

    GUCEF_TESTFW_TESTCASE( "Cooked textures: a cube of light is one file with its mipmaps, in BC6H on a desktop and in packed floats on a phone, and keeps values beyond 1" )
    try
    {
        TestLightCube( "desktop", Ogre::PFG_BC6H_UF16 );
        TestLightCube( "mobile", Ogre::PFG_R11G11B10_FLOAT );
        TestColourCube( "desktop/Tones.cube.dds", Ogre::PFG_BC7_UNORM_SRGB );
        TestColourCube( "mobile/Tones.png", Ogre::PFG_BGRA8_UNORM_SRGB );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked textures: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooked textures: an occlusion map lowers the light from around by its strength and leaves the light of light sources" )
    try
    {
        TestOcclusion( occlusionDocument );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked textures: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooked textures: a normal map that is baked for normalised frames makes a large square with splayed normals look flat" )
    try
    {
        TestFrames( framesDocument );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked textures: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooked textures: OgreNext goes down in order" )
    try
    {
        StopEngine();
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
