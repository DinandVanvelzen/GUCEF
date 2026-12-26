/*
 *  assetcookerOGRENEXT: the array textures of the layers of a surface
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
#include <string.h>
#include <algorithm>
#include "OgreDataStream.h"
#include "OgreException.h"
#include "OgreImage2.h"
#include "OgreTextureBox.h"

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#include "gucefIMAGE_CPixelMapChannelAccess.h"
#define GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#endif /* GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#include "AssetConverterLib_CAssetPackManifest.h"
#define ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#endif /* ASSETCONVERTERLIB_CASSETPACKMANIFEST_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#include "AssetConverterLib_CTextureEncoder.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H
#include "assetcookerOGRENEXT_CMaterialPlan.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H
#include "assetcookerOGRENEXT_CLayerArrayCook.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

static const char* const ArrayNames[ CLayerArrayCook::ARRAY_COUNT ] = { "layercolours", "layernormals", "layersurfaces" };

/** The extension with the height of a layer, which the cooker for Ogre 1.x reads too */
static const char* const HeightExtension = "GUCEF_terrain_layer";

/** The height and the porosity of a layer that has none */
static const Float32 MiddleValue = 0.5f;

/*-------------------------------------------------------------------------*/

const CORE::CString CLayerArrayCook::SettingName = "layerArrays";

/*-------------------------------------------------------------------------*/

CLayerArrayCook::CLayer::CLayer( void )
    : material( -1 )
    , porosity( MiddleValue )
    , isWall( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLayerArrayCook::CLayerArrayCook( const ASSETCONVERTER::CAssetScene& scene    ,
                                  OGRECOMMON::COutputNames& names             ,
                                  const ASSETCONVERTER::CCookProfile& profile ,
                                  ASSETCONVERTER::CConversionReport& report   )
    : m_scene( scene )
    , m_names( names )
    , m_profile( profile )
    , m_report( report )
    , m_files()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLayerArrayCook::~CLayerArrayCook()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CLayerArrayCook::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

Float32
CLayerArrayCook::WidenRoughness( Float32 roughness4, Float32 length )
{GUCEF_TRACE;

    // the concentration of the distribution whose mean has this length, Banerjee et al. 2005; a lobe of the width 1 / ( 2 x it ) is added to the square of the width
    Float32 widened = roughness4;
    if ( length < 0.9999f )
    {
        const Float32 r = length > 0.0001f ? length : 0.0001f;
        const Float32 concentration = ( 3.0f * r - r * r * r ) / ( 1.0f - r * r );
        widened += 0.5f / concentration;
    }
    return sqrtf( sqrtf( MATH::Clamp( widened, 0.0f, 1.0f ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CLayerArrayCook::ReadLayers( const CORE::CDataNode& set, const CORE::CString& subject, TLayerVector& layers )
{GUCEF_TRACE;

    const CORE::CDataNode* list = set.FindChild( "layers" );
    for ( CORE::CDataNode::const_iterator i = GUCEF_NULL != list ? list->ConstBegin() : set.ConstEnd(); GUCEF_NULL != list && i != list->ConstEnd(); ++i )
    {
        const CORE::CDataNode& entry = *(*i);
        const CORE::CString material = entry.GetAttributeValueOrChildValueByName( "material" ).AsString();
        CLayer layer;
        for ( size_t m=0; m<m_scene.materials.size() && layer.material < 0; ++m )
            if ( m_scene.materials[ m ].name == material )
                layer.material = (Int32) m;
        if ( layer.material < 0 )
        {
            m_report.AddError( COgreNextCooker::TargetName, subject, "the asset has no material \"" + material + "\" for a layer" );
            return false;
        }
        layer.porosity = MATH::Clamp( entry.GetAttributeValueOrChildValueByName( "porosity" ).AsFloat32( MiddleValue ), 0.0f, 1.0f );
        layer.isWall = entry.GetAttributeValueOrChildValueByName( "isWall" ).AsBool( false );
        layers.push_back( layer );
    }
    if ( layers.empty() || layers.size() > MaxSliceCount )
    {
        m_report.AddError( COgreNextCooker::TargetName, subject, "a set of layer arrays has 1 to " + CORE::ToString( (UInt32) MaxSliceCount ) + " layers" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLayerArrayCook::GetPicture( const ASSETCONVERTER::CAssetTextureReference& reference, bool isColour, UInt32& width, UInt32& height, TFloatVector& texels )
{GUCEF_TRACE;

    width = height = 0;
    texels.clear();
    if ( !CMaterialPlan::IsPicture( m_scene, reference ) )
        return true;
    const ASSETCONVERTER::CAssetTexture& texture = m_scene.textures[ reference.textureIndex ];
    IMAGE::TPixelMapPtr pixels;
    IMAGE::CPixelMapChannelAccess::TFloatVector values;
    CORE::CString name, problem;
    if ( !ASSETCONVERTER::CTextureBaker::BakePicture( texture, pixels, name, problem ) || pixels.IsNULL() || !IMAGE::CPixelMapChannelAccess::Read( *pixels, values ) || values.empty() )
    {
        m_report.AddError( COgreNextCooker::TargetName, texture.name, "the texture of a layer cannot be read: " + problem );
        return false;
    }
    if ( reference.hasTransform )
        m_report.AddApproximation( COgreNextCooker::TargetName, texture.name, "a slice of a layer array has the whole texture: its transform is left out" );

    const UInt32 channels = pixels->GetNumberOfChannelsPerPixel();
    const size_t count = (size_t) pixels->GetWidthInPixels() * pixels->GetHeightInPixels();
    texels.resize( count * 4 );
    for ( size_t t=0; t<count; ++t )
    {
        const Float32* in = &values[ t * channels ];
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32 value = in[ channels >= 3 ? c : 0 ];
            texels[ t * 4 + c ] = isColour ? IMAGE::CPixelMapChannelAccess::SrgbToLinear( value ) : value;
        }
        texels[ t * 4 + 3 ] = 4 == channels ? in[ 3 ] : 1.0f;
    }
    width = pixels->GetWidthInPixels();
    height = pixels->GetHeightInPixels();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLayerArrayCook::GetSliceSize( const CORE::CDataNode& set, const TLayerVector& layers, UInt32& size )
{GUCEF_TRACE;

    UInt32 limit = MATH::Clamp( set.GetAttributeValueOrChildValueByName( "size" ).AsUInt32( MaxSliceSize ), (UInt32) MinSliceSize, (UInt32) MaxSliceSize );
    if ( 0 != m_profile.maxTextureSize )
        limit = std::min( limit, std::max( m_profile.maxTextureSize, (UInt32) MinSliceSize ) );
    UInt32 largest = 1;
    for ( size_t l=0; l<layers.size(); ++l )
    {
        const ASSETCONVERTER::CAssetMaterial& material = m_scene.materials[ layers[ l ].material ];
        const ASSETCONVERTER::CAssetTextureReference* const references[ 2 ] = { &material.baseColorTexture, &material.normalTexture };
        for ( UInt32 i=0; i<2 && largest < limit; ++i )
        {
            UInt32 width = 0, height = 0;
            TFloatVector texels;
            if ( !GetPicture( *references[ i ], false, width, height, texels ) )
                return false;
            largest = std::max( largest, std::max( width, height ) );
        }
    }
    size = MinSliceSize;
    while ( size < largest && size * 2 <= limit )
        size *= 2;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLayerArrayCook::GetSlicePicture( const ASSETCONVERTER::CAssetTextureReference& reference, bool isColour, bool isNormal, bool isRoughness, Float32 factor, UInt32 size, TFloatVector& texels )
{GUCEF_TRACE;

    UInt32 width = 0, height = 0;
    TFloatVector picture;
    if ( !GetPicture( reference, isColour, width, height, picture ) )
        return false;
    if ( picture.empty() )
    {
        width = height = 1;
        picture.assign( 4, 1.0f );
        if ( isNormal )
            picture[ 0 ] = picture[ 1 ] = 0.5f;
    }
    // the mean of unit vectors and that of the fourth power have a meaning, those of the stored values have not
    for ( size_t t=0; t<picture.size() && ( isNormal || isRoughness ); t+=4 )
    {
        if ( isNormal )
        {
            const Float32 x = ( picture[ t ] * 2.0f - 1.0f ) * factor, y = ( picture[ t + 1 ] * 2.0f - 1.0f ) * factor;
            const Float32 z = std::max( picture[ t + 2 ] * 2.0f - 1.0f, 0.001f );
            const Float32 length = sqrtf( x * x + y * y + z * z );
            picture[ t ] = x / length;
            picture[ t + 1 ] = y / length;
            picture[ t + 2 ] = z / length;
        }
        else
        {
            const Float32 squared = picture[ t + 1 ] * factor * picture[ t + 1 ] * factor;
            picture[ t + 1 ] = squared * squared;
        }
    }
    if ( width == size && height == size )
    {
        texels.swap( picture );
        return true;
    }
    const IMAGE::TResampleFilter filter = width > size || height > size ? IMAGE::RESAMPLEFILTER_BOX : IMAGE::RESAMPLEFILTER_TRIANGLE;
    IMAGE::CPixelMapChannelAccess::TFloatVector result;
    if ( !IMAGE::CPixelMapResampler::ResampleChannels( &picture[ 0 ], width, height, 4, size, size, filter, IMAGE::WRAPMODE_REPEAT, result ) )
    {
        m_report.AddError( COgreNextCooker::TargetName, m_scene.textures[ reference.textureIndex ].name, "the texture of a layer cannot be scaled" );
        return false;
    }
    texels.assign( result.begin(), result.end() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLayerArrayCook::FlipRows( UInt32 size, TFloatVector& texels )
{GUCEF_TRACE;

    const size_t row = (size_t) size * 4;
    for ( UInt32 y=0; y<size/2; ++y )
        std::swap_ranges( texels.begin() + y * row, texels.begin() + ( y + 1 ) * row, texels.begin() + ( size - 1 - y ) * row );
}

/*-------------------------------------------------------------------------*/

bool
CLayerArrayCook::MakeLayer( const CLayer& layer, UInt32 size, CLevel& level )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetMaterial& material = m_scene.materials[ layer.material ];
    const CORE::CDataNode* extension = material.extensions.FindChild( HeightExtension );
    const ASSETCONVERTER::CAssetTextureReference height( GUCEF_NULL != extension ? extension->GetAttributeValueOrChildValueByName( "heightTexture" ).AsInt32( -1 ) : -1 );
    const Float32 heightConstant = GUCEF_NULL != extension ? extension->GetAttributeValueOrChildValueByName( "heightConstant" ).AsFloat32( MiddleValue ) : MiddleValue;
    const UInt32 heightChannel = GUCEF_NULL != extension ? extension->GetAttributeValueOrChildValueByName( "heightChannel" ).AsUInt32( 0 ) & 3 : 0;
    TFloatVector heights, roughness, occlusion, emission;
    if ( !GetSlicePicture( material.baseColorTexture, true, false, false, 1.0f, size, level.colours ) ||
         !GetSlicePicture( height, false, false, false, 1.0f, size, heights ) ||
         !GetSlicePicture( material.normalTexture, false, true, false, material.normalTexture.scale, size, level.normals ) ||
         !GetSlicePicture( material.metallicRoughnessTexture, false, false, true, material.roughnessFactor, size, roughness ) ||
         !GetSlicePicture( material.occlusionTexture, false, false, false, 1.0f, size, occlusion ) ||
         !GetSlicePicture( material.emissiveTexture, true, false, false, 1.0f, size, emission ) )
        return false;

    const bool hasHeight = CMaterialPlan::IsPicture( m_scene, height );
    const Float32 brightest = std::max( material.emissiveFactor[ 0 ], std::max( material.emissiveFactor[ 1 ], material.emissiveFactor[ 2 ] ) );
    level.surfaces.assign( level.colours.size(), 0.0f );
    for ( size_t t=0; t<level.colours.size(); t+=4 )
    {
        for ( UInt32 c=0; c<3; ++c )
            level.colours[ t + c ] *= material.baseColorFactor[ c ];
        level.colours[ t + 3 ] = hasHeight ? heights[ t + heightChannel ] : heightConstant;
        // green goes up in the picture and the rows go down
        if ( !layer.isWall )
            level.normals[ t + 1 ] = -level.normals[ t + 1 ];
        level.normals[ t + 3 ] = roughness[ t + 1 ];
        level.surfaces[ t + 1 ] = 1.0f + ( occlusion[ t ] - 1.0f ) * material.occlusionTexture.scale;
        level.surfaces[ t + 2 ] = layer.porosity;
        Float32 light = 0.0f;
        for ( UInt32 c=0; c<3 && brightest > 0.0f; ++c )
            light = std::max( light, emission[ t + c ] * material.emissiveFactor[ c ] / brightest );
        level.surfaces[ t + 3 ] = light;
    }
    if ( layer.isWall )
    {
        FlipRows( size, level.colours );
        FlipRows( size, level.normals );
        FlipRows( size, level.surfaces );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLayerArrayCook::MakeHalf( const TFloatVector& texels, UInt32 size, TFloatVector& half )
{GUCEF_TRACE;

    const size_t side = size / 2, row = (size_t) size * 4;
    half.resize( side * side * 4 );
    for ( size_t y=0; y<side; ++y )
        for ( size_t x=0; x<side; ++x )
        {
            const Float32* in = &texels[ y * 2 * row + x * 8 ];
            Float32* out = &half[ ( y * side + x ) * 4 ];
            for ( UInt32 c=0; c<4; ++c )
                out[ c ] = 0.25f * ( in[ c ] + in[ c + 4 ] + in[ row + c ] + in[ row + c + 4 ] );
        }
}

/*-------------------------------------------------------------------------*/

void
CLayerArrayCook::StoreTexels( EArray kind, const CLevel& level, UInt32 size, UInt8* rgba )
{GUCEF_TRACE;

    const size_t count = (size_t) size * size * 4;
    for ( size_t t=0; t<count; t+=4 )
    {
        Float32 values[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        const Float32* normal = &level.normals[ t ];
        const Float32 length = sqrtf( normal[ 0 ] * normal[ 0 ] + normal[ 1 ] * normal[ 1 ] + normal[ 2 ] * normal[ 2 ] );
        if ( ARRAY_COLOUR == kind )
        {
            for ( UInt32 c=0; c<4; ++c )
                values[ c ] = c < 3 ? IMAGE::CPixelMapChannelAccess::LinearToSrgb( level.colours[ t + c ] ) : level.colours[ t + c ];
        }
        else
        if ( ARRAY_NORMAL == kind )
        {
            for ( UInt32 c=0; c<2; ++c )
                values[ c ] = 0.5f + 0.5f * normal[ c ] / std::max( length, 0.001f );
        }
        else
        {
            values[ 0 ] = WidenRoughness( normal[ 3 ], length );
            for ( UInt32 c=1; c<4; ++c )
                values[ c ] = level.surfaces[ t + c ];
        }
        for ( UInt32 c=0; c<4; ++c )
            rgba[ t + c ] = (UInt8) ( MATH::Clamp( values[ c ], 0.0f, 1.0f ) * 255.0f + 0.5f );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLayerArrayCook::GetBlockFormat( EArray kind ) const
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CTextureEncoder TEncoder;
    CORE::CString format = m_profile.GetTextureFormat( ARRAY_COLOUR == kind ? ASSETCONVERTER::TEXTUREUSAGE_COLOUR : ( ARRAY_NORMAL == kind ? ASSETCONVERTER::TEXTUREUSAGE_NORMAL : ASSETCONVERTER::TEXTUREUSAGE_MASK ) );
    if ( ARRAY_COLOUR == kind && !m_profile.alphaTextureFormat.IsNULLOrEmpty() )
        format = m_profile.alphaTextureFormat;
    // a profile without blocks of DDS files is for hardware that does not have them
    if ( !TEncoder::IsBlockFormat( format ) || format.HasSubstr( "BC" ) != 0 )
        return CORE::CString::Empty;
    if ( ARRAY_NORMAL == kind )
        format = "BC5";
    else
    if ( "BC3" != format )
        format = "BC7";
    return TEncoder::IsAvailable( format ) ? format : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CLayerArrayCook::WriteArrays( const TLayerVector& layers, UInt32 size, const CORE::CString& name, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    UInt32 levels = 1;
    while ( ( size >> levels ) > 0 )
        ++levels;
    CORE::CString files[ ARRAY_COUNT ], formats[ ARRAY_COUNT ];
    for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
    {
        files[ k ] = m_names.MakeFileName( name + "." + ArrayNames[ k ], "oitd", CORE::CString( "asset." ) + ArrayNames[ k ] );
        formats[ k ] = GetBlockFormat( (EArray) k );
        if ( formats[ k ].IsNULLOrEmpty() )
            m_report.AddApproximation( COgreNextCooker::TargetName, files[ k ], "the profile or the converter has no block format of DDS files for this array: its texels are not compressed" );
    }
    try
    {
        Ogre::Image2 images[ ARRAY_COUNT ];
        for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
        {
            Ogre::PixelFormatGpu format = ARRAY_COLOUR == k ? Ogre::PFG_RGBA8_UNORM_SRGB : ( ARRAY_NORMAL == k ? Ogre::PFG_RG8_UNORM : Ogre::PFG_RGBA8_UNORM );
            if ( "BC5" == formats[ k ] )
                format = Ogre::PFG_BC5_UNORM;
            else
            if ( !formats[ k ].IsNULLOrEmpty() )
                format = "BC7" == formats[ k ] ? ( ARRAY_COLOUR == k ? Ogre::PFG_BC7_UNORM_SRGB : Ogre::PFG_BC7_UNORM ) : ( ARRAY_COLOUR == k ? Ogre::PFG_BC3_UNORM_SRGB : Ogre::PFG_BC3_UNORM );
            images[ k ].createEmptyImage( size, size, (UInt32) layers.size(), Ogre::TextureTypes::Type2DArray, format, (UInt8) levels );
        }
        for ( size_t s=0; s<layers.size(); ++s )
        {
            CLevel level;
            if ( !MakeLayer( layers[ s ], size, level ) )
                return false;
            IMAGE::CMipChainGenerator::TPixelMapPtrVector pictures[ ARRAY_COUNT ];
            for ( UInt32 l=0; l<levels; ++l )
            {
                const UInt32 side = size >> l;
                if ( l > 0 )
                {
                    TFloatVector half;
                    MakeHalf( level.colours, side * 2, half );
                    level.colours.swap( half );
                    MakeHalf( level.normals, side * 2, half );
                    level.normals.swap( half );
                    MakeHalf( level.surfaces, side * 2, half );
                    level.surfaces.swap( half );
                }
                for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
                {
                    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, side, side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
                    StoreTexels( (EArray) k, level, side, static_cast< UInt8* >( picture->GetDataPtr() ) );
                    pictures[ k ].push_back( picture );
                }
            }
            for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
            {
                IMAGE::CDdsFile blocks;
                if ( !formats[ k ].IsNULLOrEmpty() )
                {
                    ASSETCONVERTER::CTextureEncodeSettings settings;
                    settings.format = formats[ k ];
                    settings.container = "dds";
                    settings.quality = m_profile.textureQuality;
                    settings.colourSpace = ARRAY_COLOUR == k ? IMAGE::COLOURSPACE_SRGB : IMAGE::COLOURSPACE_LINEAR;
                    settings.content = ARRAY_COLOUR == k ? IMAGE::IMAGECONTENT_COLOUR : ( ARRAY_NORMAL == k ? IMAGE::IMAGECONTENT_NORMALMAP : IMAGE::IMAGECONTENT_DATA );
                    CORE::CDynamicBuffer file;
                    CORE::CString problem;
                    bool isRead = ASSETCONVERTER::CTextureEncoder::EncodeLevels( pictures[ k ], settings, file, problem );
                    if ( isRead )
                    {
                        CORE::CDynamicBufferAccess access( file );
                        isRead = blocks.Load( access ) && blocks.GetMipCount() == levels;
                    }
                    if ( !isRead )
                    {
                        m_report.AddError( COgreNextCooker::TargetName, files[ k ], "a slice cannot be compressed as " + formats[ k ] + ": " + problem );
                        return false;
                    }
                }
                for ( UInt32 l=0; l<levels; ++l )
                {
                    const UInt32 side = size >> l;
                    Ogre::TextureBox box = images[ k ].getData( (UInt8) l );
                    if ( !formats[ k ].IsNULLOrEmpty() )
                    {
                        const size_t rows = ( side + 3 ) / 4, rowSize = (size_t) blocks.GetLevelSize( l ) / rows;
                        for ( size_t y=0; y<rows; ++y )
                            memcpy( static_cast< UInt8* >( box.at( 0, 0, s ) ) + y * box.bytesPerRow, blocks.GetLevelData( 0, l ) + y * rowSize, rowSize );
                        continue;
                    }
                    const UInt8* in = static_cast< const UInt8* >( pictures[ k ][ l ]->GetDataPtr() );
                    const UInt32 channels = ARRAY_NORMAL == k ? 2 : 4;
                    for ( UInt32 y=0; y<side; ++y )
                    {
                        UInt8* out = static_cast< UInt8* >( box.at( 0, y, s ) );
                        for ( UInt32 x=0; x<side; ++x, in+=4, out+=channels )
                            memcpy( out, in, channels );
                    }
                }
            }
        }
        for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
        {
            const Ogre::DataStreamPtr stream = images[ k ].encode( "oitd", 0, (UInt8) levels );
            CORE::CDynamicBuffer bytes;
            bytes.SetBufferSize( (UInt32) stream->size(), true, false );
            stream->read( bytes.GetBufferPtr(), stream->size() );
            bytes.SetDataSize( (UInt32) stream->size() );
            if ( !addFile( context, files[ k ], bytes, CORE::CString::StringVector() ) )
                return false;
            m_files.push_back( files[ k ] );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( COgreNextCooker::TargetName, name, "the arrays of the layers cannot be made: " + CORE::CString( e.getDescription() ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLayerArrayCook::Cook( const CORE::CDataNode& settings, const CORE::CString& stem, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    m_files.clear();
    const CORE::CDataNode* sets = settings.FindChild( SettingName );
    if ( GUCEF_NULL == sets && !ASSETCONVERTER::CAssetPackManifest::HasRule( settings, SettingName ) )
        return true;
    if ( GUCEF_NULL == sets || GUCEF_DATATYPE_ARRAY != sets->GetNodeType() || sets->ConstBegin() == sets->ConstEnd() )
    {
        m_report.AddError( COgreNextCooker::TargetName, stem, SettingName + " is not a list of sets of layers" );
        return false;
    }
    bool ok = true;
    UInt32 index = 0;
    for ( CORE::CDataNode::const_iterator i = sets->ConstBegin(); i != sets->ConstEnd(); ++i, ++index )
    {
        const CORE::CDataNode& set = *(*i);
        const CORE::CString setName = set.GetAttributeValueOrChildValueByName( "name" ).AsString( "layers" + CORE::ToString( index ) );
        const CORE::CString name = stem + "." + setName;
        TLayerVector layers;
        UInt32 size = 0;
        ok = ReadLayers( set, name, layers ) && GetSliceSize( set, layers, size ) && WriteArrays( layers, size, name, addFile, context ) && ok;
    }
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
