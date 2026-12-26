/*
 *  assetcookerOGRENEXT_TestApp: tests of the array textures of the layers of a surface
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

#include "OgreException.h"
#include "OgreImage2.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreResourceGroupManager.h"
#include "OgreTextureBox.h"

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

#ifndef GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#include "gucefIMAGE_CBlockCompression.h"
#define GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#endif /* GUCEF_IMAGE_CBLOCKCOMPRESSION_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H
#include "assetcookerOGRENEXT_CLayerArrayCook.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H ? */

#include "TestOgreNextCookSupport.h"
#include "TestOgreNextLayerArrays.h"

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

const char* const LayerCookerGroup = "assetcookerOGRENEXT_TestApp_LayerCooker";
const char* const LayerCompressorGroup = "assetcookerOGRENEXT_TestApp_LayerCompressors";
const char* const LayerEngineGroup = "assetcookerOGRENEXT_TestApp_LayerEngine";

/*-------------------------------------------------------------------------*/

/**
 *  16 x 16 texels:
 *      0  a colour that goes from the left to the right, darker in the lower half
 *      1  normals that lean to the left and to the right in turns in the upper half and up in the lower half
 *      2  occlusion 0.8, roughness 0.4
 *      3  heights that rise downwards
 */
bool
WriteLayerPicture( UInt32 kind, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 16, 16, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* texel = static_cast< UInt8* >( picture->GetDataPtr() );
    for ( UInt32 y=0; y<16; ++y )
        for ( UInt32 x=0; x<16; ++x, texel+=4 )
        {
            texel[ 0 ] = texel[ 1 ] = texel[ 2 ] = 0;
            texel[ 3 ] = 255;
            if ( 0 == kind )
            {
                texel[ 0 ] = (UInt8) ( 40 + 10 * x );
                texel[ 1 ] = y < 8 ? 200 : 100;
            }
            else
            if ( 1 == kind )
            {
                // the sine and the cosine of the angle are 0.6 and 0.8
                texel[ 0 ] = y < 8 ? ( 0 == x % 2 ? 204 : 51 ) : 128;
                texel[ 1 ] = y < 8 ? 128 : 204;
                texel[ 2 ] = 230;
            }
            else
            if ( 2 == kind )
            {
                texel[ 0 ] = 204;
                texel[ 1 ] = 102;
            }
            else
                texel[ 0 ] = (UInt8) ( 16 * y );
        }
    return CTextureBaker::SavePng( vfsPath, *picture );
}

/*-------------------------------------------------------------------------*/

Int32
AddLayerTexture( CAssetScene& scene, const CORE::CString& path, TTextureUsage usage )
{GUCEF_TRACE;

    CAssetTexture texture;
    texture.name = CORE::ExtractFilename( path );
    texture.sources.push_back( path );
    texture.usage = usage;
    scene.textures.push_back( texture );
    return (Int32) scene.textures.size() - 1;
}

/*-------------------------------------------------------------------------*/

/** "Ground" with every texture, "Plain" with values alone, "Wall" as the ground */
bool
BuildLayers( CAssetScene& scene, const CORE::CString& folder )
{GUCEF_TRACE;

    const CORE::CString source = "work/" + folder + "/src/";
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( source );
    static const char* const files[ 4 ] = { "colour.png", "normal.png", "surface.png", "height.png" };
    static const TTextureUsage usages[ 4 ] = { TEXTUREUSAGE_COLOUR, TEXTUREUSAGE_NORMAL, TEXTUREUSAGE_MASK, TEXTUREUSAGE_MASK };
    Int32 textures[ 4 ];
    for ( UInt32 i=0; i<4; ++i )
    {
        if ( !WriteLayerPicture( i, source + files[ i ] ) )
            return false;
        textures[ i ] = AddLayerTexture( scene, source + files[ i ], usages[ i ] );
    }
    static const char* const names[ 3 ] = { "Ground", "Plain", "Wall" };
    for ( UInt32 m=0; m<3; ++m )
    {
        CAssetMaterial material;
        material.name = names[ m ];
        material.metallicFactor = 0.0f;
        material.roughnessFactor = 1 == m ? 0.5f : 1.0f;
        CORE::CDataNode* height = material.extensions.AddChild( "GUCEF_terrain_layer", GUCEF_DATATYPE_OBJECT );
        if ( 1 == m )
        {
            material.baseColorFactor[ 0 ] = 0.25f;
            material.emissiveFactor[ 0 ] = 1.0f;
            height->SetAttribute( "heightConstant", 0.25f );
        }
        else
        {
            material.baseColorTexture = CAssetTextureReference( textures[ 0 ] );
            material.normalTexture = CAssetTextureReference( textures[ 1 ] );
            material.metallicRoughnessTexture = CAssetTextureReference( textures[ 2 ] );
            material.occlusionTexture = CAssetTextureReference( textures[ 2 ] );
            height->SetAttribute( "heightTexture", textures[ 3 ] );
        }
        scene.materials.push_back( material );
    }
    scene.AddNode( "Layers" );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The setting with one set of the three materials */
void
SetLayerSetting( CCookSettings& settings, const char* lastMaterial )
{GUCEF_TRACE;

    CORE::CDataNode* set = settings.settings.AddChild( CLayerArrayCook::SettingName, GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    set->SetAttribute( "name", "set" );
    CORE::CDataNode* layers = set->AddChild( "layers", GUCEF_DATATYPE_ARRAY );
    const char* const names[ 3 ] = { "Ground", "Plain", lastMaterial };
    for ( UInt32 l=0; l<3; ++l )
    {
        CORE::CDataNode* layer = layers->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        layer->SetAttribute( "material", names[ l ] );
        if ( 0 == l )
            layer->SetAttribute( "porosity", 0.75f );
        if ( 2 == l )
            layer->SetAttribute( "isWall", true );
    }
}

/*-------------------------------------------------------------------------*/

/** The texels of a level and slice as RGBA, with the blocks decoded */
bool
ReadLayerLevel( Ogre::Image2& image, UInt32 slice, UInt8 level, IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    const UInt32 side = image.getWidth() >> level;
    const Ogre::TextureBox box = image.getData( level );
    const Ogre::PixelFormatGpu format = image.getPixelFormat();
    if ( Ogre::PixelFormatGpuUtils::isCompressed( format ) )
    {
        CORE::CString problem;
        return IMAGE::CBlockCompression::DecodeLevel( Ogre::PFG_BC5_UNORM == format ? IMAGE::CBlockCompression::FORMAT_BC5_UNORM : IMAGE::CBlockCompression::FORMAT_BC7,
                                                      static_cast< const UInt8* >( box.data ) + box.bytesPerImage * slice, box.bytesPerImage, side, side, pixels, problem );
    }
    pixels = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, side, side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    const UInt32 channels = Ogre::PFG_RG8_UNORM == format ? 2 : 4;
    UInt8* out = static_cast< UInt8* >( pixels->GetDataPtr() );
    for ( UInt32 y=0; y<side; ++y )
        for ( UInt32 x=0; x<side; ++x, out+=4 )
        {
            const UInt8* in = static_cast< const UInt8* >( box.at( 0, y, slice ) ) + x * channels;
            for ( UInt32 c=0; c<4; ++c )
                out[ c ] = c < channels ? in[ c ] : 0;
        }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
HasTexel( Ogre::Image2& image, UInt32 slice, UInt8 level, UInt32 x, UInt32 y, Int32 r, Int32 g, Int32 b, Int32 a, Int32 tolerance )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr pixels;
    if ( !ReadLayerLevel( image, slice, level, pixels ) )
        return false;
    const UInt8* texel = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( y * ( image.getWidth() >> level ) + x ) * 4;
    const Int32 expected[ 4 ] = { r, g, b, a };
    for ( UInt32 c=0; c<4; ++c )
        if ( expected[ c ] >= 0 && abs( (Int32) texel[ c ] - expected[ c ] ) > tolerance )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Layer arrays: the texel " << x << "," << y << " of slice " << slice << " and level " << (UInt32) level << " has " << (UInt32) texel[ c ] << " in channel " << c << ", expected " << expected[ c ] );
            return false;
        }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Cooks the layers and reads the arrays as OgreNext does */
bool
CookLayers( const CORE::CString& folder, const char* preset, CConversionReport& report, Ogre::Image2 images[ 3 ] )
{GUCEF_TRACE;

    CAssetScene scene;
    CCookSettings settings;
    settings.profile = CCookProfile( preset );
    SetLayerSetting( settings, "Wall" );
    if ( !BuildLayers( scene, folder ) || !WriteCookTestAsset( scene, folder, "layers/layers.fbx", settings ) || !CookTestAssets( "ogrenext", folder, "out", settings, report ) )
        return false;
    static const char* const names[ 3 ] = { "set.layercolours.oitd", "set.layernormals.oitd", "set.layersurfaces.oitd" };
    const CORE::CString out = "work/" + folder + "/out";
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.addResourceLocation( out.STL_String(), "GucefVFS", folder.STL_String(), true );
    bool ok = true;
    for ( UInt32 k=0; k<3; ++k )
    {
        const CORE::CString file = FindCookedFile( report, out, names[ k ] );
        ok = ok && !file.IsNULLOrEmpty();
        if ( ok )
            images[ k ].load( file.STL_String(), folder.STL_String() );
        ok = ok && Ogre::TextureTypes::Type2DArray == images[ k ].getTextureType() && 16 == images[ k ].getWidth() && 16 == images[ k ].getHeight() && 3 == images[ k ].getNumSlices() && 5 == images[ k ].getNumMipmaps();
    }
    groups.destroyResourceGroup( folder.STL_String() );
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CheckLayers( Ogre::Image2 images[ 3 ], Int32 tolerance )
{GUCEF_TRACE;

    Ogre::Image2& colours = images[ 0 ];
    Ogre::Image2& normals = images[ 1 ];
    Ogre::Image2& surfaces = images[ 2 ];
    // the ground has the rows of the pictures, and what is up in them goes against the rows
    ASSERT_TRUE( HasTexel( colours, 0, 0, 2, 1, 60, 200, 0, 16, tolerance ) && HasTexel( colours, 0, 0, 13, 14, 170, 100, 0, 224, tolerance ) );
    ASSERT_TRUE( HasTexel( normals, 0, 0, 2, 12, 128, 51, -1, -1, tolerance ) );
    // the wall has them turned, and up stays up
    ASSERT_TRUE( HasTexel( colours, 2, 0, 2, 14, 60, 200, 0, 16, tolerance ) && HasTexel( normals, 2, 0, 2, 3, 128, 204, -1, -1, tolerance ) );
    // the values of a material without textures, on every level: sRGB 0.25 is 137
    for ( UInt8 level=0; level<5; ++level )
    {
        ASSERT_TRUE( HasTexel( colours, 1, level, 0, 0, 137, 255, 255, 64, tolerance ) && HasTexel( normals, 1, level, 0, 0, 128, 128, -1, -1, tolerance ) );
        ASSERT_TRUE( HasTexel( surfaces, 1, level, 0, 0, 128, 255, 128, 255, tolerance ) );
    }
    ASSERT_TRUE( HasTexel( surfaces, 0, 0, 5, 5, 102, 204, 191, 0, tolerance ) && HasTexel( surfaces, 2, 0, 5, 5, 102, 204, 128, 0, tolerance ) );
    // normals that lean both ways by the sine 0.6 have a mean of the length 0.8 straight up; where all lean alike nothing changes
    const Int32 widened = (Int32) ( CLayerArrayCook::WidenRoughness( 0.4f * 0.4f * 0.4f * 0.4f, 0.8f ) * 255.0f + 0.5f );
    ASSERT_TRUE( HasTexel( normals, 0, 1, 3, 1, 128, 128, -1, -1, tolerance ) && HasTexel( surfaces, 0, 1, 3, 1, widened, 204, 191, 0, tolerance + 1 ) );
    ASSERT_TRUE( HasTexel( normals, 0, 1, 3, 6, 128, 51, -1, -1, tolerance ) && HasTexel( surfaces, 0, 1, 3, 6, 102, 204, 191, 0, tolerance ) );
}

}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextLayerArrayTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.LayerArrays" );

    GUCEF_TESTFW_TESTCASE( "Layer arrays: the variation of the normals widens the roughness, more for shorter means, and one direction leaves it" )
    try
    {
        ASSERT_TRUE( IsNearValue( CLayerArrayCook::WidenRoughness( 0.0625f, 1.0f ), 0.5f ) && IsNearValue( CLayerArrayCook::WidenRoughness( 0.0f, 1.0f ), 0.0f ) );
        // 2 / ( ( 3 x 0.8 - 0.8^3 ) / ( 1 - 0.8^2 ) ) = 0.38136 is the square of the width
        ASSERT_TRUE( IsNearValue( CLayerArrayCook::WidenRoughness( 0.0f, 0.8f ), 0.78584f, 0.001f ) );
        Float32 last = 0.5f;
        for ( UInt32 i=1; i<=10; ++i )
        {
            const Float32 roughness = CLayerArrayCook::WidenRoughness( 0.0625f, 1.0f - 0.1f * (Float32) i );
            ASSERT_TRUE( roughness >= last && roughness <= 1.0f );
            last = roughness;
        }
        ASSERT_TRUE( 1.0f == last );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Layer arrays: the widened roughness is that of the slopes of the facets on the normals that were averaged" )
    try
    {
        // the slopes of the facets of a lobe of the width a have the mean square a^2, and those of the normals below them come on top
        for ( UInt32 i=1; i<=4; ++i )
        {
            const Float64 spread = 0.04 * i;
            Float64 weights = 0.0, slopes = 0.0, upward = 0.0;
            for ( Int32 y=-50; y<=50; ++y )
                for ( Int32 x=-50; x<=50; ++x )
                {
                    const Float64 u = x * 0.1, v = y * 0.1;
                    const Float64 weight = exp( -0.5 * ( u * u + v * v ) );
                    const Float64 square = ( u * u + v * v ) * spread * spread;
                    weights += weight;
                    slopes += weight * square;
                    upward += weight / sqrt( 1.0 + square );
                }
            const Float64 lobe = 0.15 * 0.15;
            const Float32 widened = CLayerArrayCook::WidenRoughness( (Float32) lobe, (Float32) ( upward / weights ) );
            const Float64 expected = sqrt( lobe + slopes / weights );
            ASSERT_TRUE( fabs( widened * widened - expected ) < 0.03 * expected );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Layer arrays: a set of materials is cooked into three arrays with their mipmaps, plain without compressors and as blocks with them" )
    try
    {
        ASSERT_TRUE( LoadCookTestPlugin( "assetcookerOGRENEXT", LayerCookerGroup ) );
        const bool ready = StartTestOgreNext( LayerEngineGroup );
        ASSERT_TRUE( ready );
        if ( ready )
        {
            CConversionReport plainReport, blockReport;
            Ogre::Image2 plain[ 3 ], blocks[ 3 ];
            const bool isPlainCooked = CookLayers( "layersplain", "desktop", plainReport, plain );
            ASSERT_TRUE( isPlainCooked && 0 == CountReportedErrors( plainReport ) );
            if ( isPlainCooked )
            {
                ASSERT_TRUE( Ogre::PFG_RGBA8_UNORM_SRGB == plain[ 0 ].getPixelFormat() && Ogre::PFG_RG8_UNORM == plain[ 1 ].getPixelFormat() && Ogre::PFG_RGBA8_UNORM == plain[ 2 ].getPixelFormat() );
                ASSERT_TRUE( ReportHasItem( plainReport, REPORTITEM_APPROXIMATION, "not compressed" ) );
                CheckLayers( plain, 1 );
            }
            ASSERT_TRUE( LoadCookTestPlugin( "imgcompresspluginBC7ENC", LayerCompressorGroup ) && LoadCookTestPlugin( "imgcompresspluginSQUISH", LayerCompressorGroup ) );
            const bool isBlockCooked = CookLayers( "layersblocks", "desktop", blockReport, blocks );
            ASSERT_TRUE( isBlockCooked && 0 == CountReportedErrors( blockReport ) );
            if ( isBlockCooked )
            {
                ASSERT_TRUE( Ogre::PFG_BC7_UNORM_SRGB == blocks[ 0 ].getPixelFormat() && Ogre::PFG_BC5_UNORM == blocks[ 1 ].getPixelFormat() && Ogre::PFG_BC7_UNORM == blocks[ 2 ].getPixelFormat() );
                ASSERT_FALSE( ReportHasItem( blockReport, REPORTITEM_APPROXIMATION, "not compressed" ) );
                CheckLayers( blocks, 10 );
            }
            UnloadCookTestPlugins( LayerCompressorGroup );
        }
        StopTestOgreNext( LayerEngineGroup );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Layer arrays: " << e.getFullDescription() );
        StopTestOgreNext( LayerEngineGroup );
        ERRORHERE;
    }
    catch ( ... )
    {
        StopTestOgreNext( LayerEngineGroup );
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Layer arrays: a material that the asset does not have is an error, and an asset without the setting has no arrays" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
        {
            CAssetScene scene;
            CCookSettings settings;
            if ( 0 == i )
                SetLayerSetting( settings, "Nothing" );
            CConversionReport report;
            const CORE::CString folder = 0 == i ? "layerswrong" : "layersnone";
            ASSERT_TRUE( BuildLayers( scene, folder ) && WriteCookTestAsset( scene, folder, "layers/layers.fbx", settings ) );
            ASSERT_TRUE( CookTestAssets( "ogrenext", folder, "out", settings, report ) );
            ASSERT_TRUE( ( 0 == i ) == ReportHasItem( report, REPORTITEM_ERROR, "Nothing" ) );
            ASSERT_TRUE( FindCookedFile( report, "work/" + folder + "/out", ".oitd" ).IsNULLOrEmpty() );
        }

        // a value, an object and an empty list are no sets of layers
        for ( UInt32 i=0; i<3; ++i )
        {
            CAssetScene scene;
            CCookSettings settings;
            if ( 0 == i )
                settings.settings.SetAttribute( CLayerArrayCook::SettingName, "Ground" );
            else
                settings.settings.AddChild( CLayerArrayCook::SettingName, 1 == i ? GUCEF_DATATYPE_OBJECT : GUCEF_DATATYPE_ARRAY )->SetAttribute( "name", "set" );
            if ( 2 == i )
                settings.settings.FindChild( CLayerArrayCook::SettingName )->DelAttribute( "name" );
            CConversionReport report;
            const CORE::CString folder = "layersform" + CORE::UInt32ToString( i );
            ASSERT_TRUE( BuildLayers( scene, folder ) && WriteCookTestAsset( scene, folder, "layers/layers.fbx", settings ) );
            ASSERT_TRUE( CookTestAssets( "ogrenext", folder, "out", settings, report ) );
            ASSERT_TRUE( ReportHasItem( report, REPORTITEM_ERROR, "not a list of sets" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    UnloadCookTestPlugins( LayerCookerGroup );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
