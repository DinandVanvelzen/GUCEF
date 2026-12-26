/*
 *  assetcookerOGRENEXT: Lightmap pages as linear light of one size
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

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#include "assetcookerOGRENEXT_CLinearLightmapCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
IsUnreal( MATERIAL::CBakedLightingDefinition::ELightmapEncoding encoding )
{GUCEF_TRACE;

    return MATERIAL::CBakedLightingDefinition::LIGHTMAPENCODING_UNREAL_HQ == encoding || MATERIAL::CBakedLightingDefinition::LIGHTMAPENCODING_UNREAL_LQ == encoding;
}

/*-------------------------------------------------------------------------*/

static bool
IsShadow( MATERIAL::CBakedLightingDefinition::ELightmapEncoding encoding )
{GUCEF_TRACE;

    return MATERIAL::CBakedLightingDefinition::LIGHTMAPENCODING_SHADOW_DISTANCE_FIELD == encoding || MATERIAL::CBakedLightingDefinition::LIGHTMAPENCODING_SHADOWMASK == encoding;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLinearLightmapCook::SPicture::SPicture( void )
    : width( 0 )
    , height( 0 )
    , texels()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLinearLightmapCook::CLinearLightmapCook( OGRECOMMON::COutputNames& names              ,
                                          const ASSETCONVERTER::CCookProfile& profile  ,
                                          ASSETCONVERTER::CConversionReport& report    )
    : m_names( names )
    , m_profile( profile )
    , m_report( report )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLinearLightmapCook::~CLinearLightmapCook()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLinearLightmapCook::DecodeUnreal( const TDefinition::CBinding& binding, bool isHighQuality, const Float32 first[ 4 ], const Float32 second[ 4 ], Float32 light[ 3 ], Float32 direction[ 3 ] )
{GUCEF_TRACE;

    const UInt32 set = isHighQuality ? 0 : 2;
    const Float32* scale0 = binding.coefficientScale[ set ];
    const Float32* add0 = binding.coefficientAdd[ set ];
    const Float32* scale1 = binding.coefficientScale[ set + 1 ];
    const Float32* add1 = binding.coefficientAdd[ set + 1 ];

    Float32 colour[ 3 ];
    if ( isHighQuality )
    {
        const Float32 logLuminance = ( first[ 3 ] + second[ 3 ] / 255.0f - 0.5f / 255.0f ) * scale0[ 3 ] + add0[ 3 ];
        const Float32 luminance = std::max( powf( 2.0f, logLuminance ) - 0.01858136f, 0.0f );
        for ( UInt32 c=0; c<3; ++c )
            colour[ c ] = ( first[ c ] * first[ c ] * scale0[ c ] + add0[ c ] ) * luminance;
    }
    else
    {
        for ( UInt32 c=0; c<3; ++c )
            colour[ c ] = powf( 2.0f, first[ c ] * scale0[ c ] + add0[ c ] ) - 0.00390625f;
    }

    // the harmonics are in the order y, z, x, constant
    Float32 harmonics[ 4 ];
    for ( UInt32 h=0; h<4; ++h )
        harmonics[ h ] = second[ h ] * scale1[ h ] + add1[ h ];
    const Float32 twice = 2.0f * std::max( harmonics[ 3 ], 1.0e-4f );
    const Float32 vector[ 3 ] = { harmonics[ 2 ], harmonics[ 0 ], harmonics[ 1 ] };
    for ( UInt32 c=0; c<3; ++c )
    {
        light[ c ] = std::max( colour[ c ], 0.0f ) * twice;
        direction[ c ] = std::min( std::max( vector[ c ] / twice, -1.0f ), 1.0f );
    }
}

/*-------------------------------------------------------------------------*/

bool
CLinearLightmapCook::Load( const CORE::CString& path, const CORE::CString& label, SPicture& picture )
{GUCEF_TRACE;

    CORE::CString problem;
    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( path ).Lowercase();
    if ( "exr" == extension || "hdr" == extension )
    {
        if ( ASSETCONVERTER::CTextureCooker::LoadFloatPicture( path, picture.width, picture.height, picture.texels, problem ) )
            return true;
        m_report.AddError( COgreNextCooker::TargetName, label, "the picture " + path + " cannot be read with floating point channels: " + problem );
        return false;
    }

    IMAGE::TPixelMapPtr pixels;
    if ( !ASSETCONVERTER::CTextureBaker::LoadPicture( path, pixels, problem ) || pixels.IsNULL() )
    {
        m_report.AddError( COgreNextCooker::TargetName, label, "the picture " + path + " cannot be read: " + problem );
        return false;
    }
    if ( sizeof( UInt8 ) != pixels->GetPixelChannelSize() )
    {
        m_report.AddError( COgreNextCooker::TargetName, label, "the picture " + path + " does not have channels of 8 bits" );
        return false;
    }
    picture.width = pixels->GetWidthInPixels();
    picture.height = pixels->GetHeightInPixels();
    const UInt32 channels = pixels->GetNumberOfChannelsPerPixel();
    const UInt8* source = static_cast< const UInt8* >( pixels->GetDataPtr() );
    const size_t count = (size_t) picture.width * picture.height;
    picture.texels.resize( count * 4 );
    for ( size_t t=0; t<count; ++t )
    {
        const UInt8* in = source + t * channels;
        Float32* out = &picture.texels[ t * 4 ];
        for ( UInt32 c=0; c<3; ++c )
            out[ c ] = in[ channels >= 3 ? c : 0 ] / 255.0f;
        out[ 3 ] = 4 == channels ? in[ 3 ] / 255.0f : 1.0f;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLinearLightmapCook::GetRectangles( size_t page, bool isShadow, UInt32 width, UInt32 height, const TDefinition& definition, const MATERIAL::CBakedLightingData::TFloatVectorVector& instanceBiases, const TUInt32Vector& biasBlocks, TRectangleVector& rectangles )
{GUCEF_TRACE;

    rectangles.clear();
    for ( size_t b=0; b<definition.bindings.size(); ++b )
    {
        const TDefinition::CBinding& binding = definition.bindings[ b ];
        if ( ( isShadow ? binding.shadowPage : binding.page ) != (Int32) page )
            continue;
        const Float32* place = isShadow ? binding.shadowScaleBias : binding.scaleBias;
        const UInt32 block = b < biasBlocks.size() ? biasBlocks[ b ] : 0;
        const TFloatVector* biases = block > 0 && block <= instanceBiases.size() ? &instanceBiases[ block - 1 ] : GUCEF_NULL;
        const size_t count = GUCEF_NULL != biases ? biases->size() / 4 : 1;
        for ( size_t i=0; i<count; ++i )
        {
            const Float32* bias = GUCEF_NULL != biases ? &(*biases)[ i * 4 + ( isShadow ? 2 : 0 ) ] : GUCEF_NULL;
            const Float32 startU = place[ 2 ] + ( GUCEF_NULL != bias ? bias[ 0 ] : 0.0f );
            const Float32 startV = place[ 3 ] + ( GUCEF_NULL != bias ? bias[ 1 ] : 0.0f );
            const Float32 endU = startU + place[ 0 ];
            const Float32 endV = startV + place[ 1 ];
            SRectangle rectangle;
            rectangle.left = std::max( (Int32) floorf( std::min( startU, endU ) * width ), (Int32) 0 );
            rectangle.top = std::max( (Int32) floorf( std::min( startV, endV ) * height ), (Int32) 0 );
            rectangle.right = std::min( (Int32) ceilf( std::max( startU, endU ) * width ), (Int32) width );
            rectangle.bottom = std::min( (Int32) ceilf( std::max( startV, endV ) * height ), (Int32) height );
            rectangle.binding = &binding;
            rectangles.push_back( rectangle );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CLinearLightmapCook::DecodeTexel( const SPicture& source, TDefinition::ELightmapEncoding encoding, const TDefinition::CBinding& binding, UInt32 x, UInt32 y, SPicture& main, SPicture& direction )
{GUCEF_TRACE;

    const size_t target = ( (size_t) y * main.width + x ) * 4;
    const Float32* in = &source.texels[ target ];
    if ( TDefinition::LIGHTMAPENCODING_SHADOW_DISTANCE_FIELD == encoding )
    {
        for ( UInt32 c=0; c<4; ++c )
            main.texels[ target + c ] = std::min( std::max( ( in[ c ] - 0.5f ) * binding.invPenumbra[ c ] + 0.5f, 0.0f ), 1.0f );
        return;
    }
    Float32 vector[ 3 ];
    DecodeUnreal( binding, TDefinition::LIGHTMAPENCODING_UNREAL_HQ == encoding, in, in + (size_t) main.height * main.width * 4, &main.texels[ target ], vector );
    main.texels[ target + 3 ] = 1.0f;
    for ( UInt32 c=0; c<3; ++c )
        direction.texels[ target + c ] = vector[ c ] * 0.5f + 0.5f;
    direction.texels[ target + 3 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CLinearLightmapCook::Decode( const SPicture& source, TDefinition::ELightmapEncoding encoding, const TRectangleVector& rectangles, SPicture& main, SPicture& direction )
{GUCEF_TRACE;

    main.width = source.width;
    main.height = IsUnreal( encoding ) ? source.height / 2 : source.height;
    main.texels.assign( (size_t) main.width * main.height * 4, 0.0f );
    if ( IsUnreal( encoding ) )
    {
        direction.width = main.width;
        direction.height = main.height;
        direction.texels.assign( main.texels.size(), 0.5f );
        for ( size_t t=3; t<main.texels.size(); t+=4 )
            main.texels[ t ] = direction.texels[ t ] = 1.0f;
    }

    // the texels of the bindings, then the ones around them that are of no binding
    GUCEF::vector< UInt8 > owned( (size_t) main.width * main.height, 0 );
    for ( Int32 border=0; border<2; ++border )
        for ( size_t r=0; r<rectangles.size(); ++r )
        {
            const SRectangle& rectangle = rectangles[ r ];
            for ( Int32 y=std::max( rectangle.top - border, (Int32) 0 ); y<std::min( rectangle.bottom + border, (Int32) main.height ); ++y )
                for ( Int32 x=std::max( rectangle.left - border, (Int32) 0 ); x<std::min( rectangle.right + border, (Int32) main.width ); ++x )
                {
                    UInt8& owner = owned[ (size_t) y * main.width + x ];
                    if ( 0 != owner )
                        continue;
                    owner = 1;
                    DecodeTexel( source, encoding, *rectangle.binding, (UInt32) x, (UInt32) y, main, direction );
                }
        }
}

/*-------------------------------------------------------------------------*/

bool
CLinearLightmapCook::MakePage( size_t page, const SPageFiles& files, const TDefinition& definition, const MATERIAL::CBakedLightingData::TFloatVectorVector& instanceBiases, const TUInt32Vector& biasBlocks, SPicture pictures[ KIND_COUNT ] )
{GUCEF_TRACE;

    const CORE::CString label = "lightmap page " + CORE::UInt32ToString( (UInt32) page );
    const TDefinition::ELightmapEncoding encoding = definition.pages[ page ].encoding;
    SPicture source;
    if ( !Load( files.light, label, source ) )
        return false;
    const EKind kind = IsShadow( encoding ) ? KIND_SHADOW : KIND_LIGHT;
    if ( IsUnreal( encoding ) || TDefinition::LIGHTMAPENCODING_SHADOW_DISTANCE_FIELD == encoding )
    {
        if ( IsUnreal( encoding ) && ( source.height < 2 || 0 != source.height % 2 ) )
        {
            m_report.AddError( COgreNextCooker::TargetName, label, "the picture " + files.light + " does not have two halves with the coefficients of the light" );
            return false;
        }
        TRectangleVector rectangles;
        GetRectangles( page, KIND_SHADOW == kind, source.width, IsUnreal( encoding ) ? source.height / 2 : source.height, definition, instanceBiases, biasBlocks, rectangles );
        Decode( source, encoding, rectangles, pictures[ kind ], pictures[ KIND_DIRECTION ] );
        return true;
    }
    pictures[ kind ].width = source.width;
    pictures[ kind ].height = source.height;
    pictures[ kind ].texels.swap( source.texels );
    if ( TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL == encoding && !files.direction.IsNULLOrEmpty() && !Load( files.direction, label + " direction map", pictures[ KIND_DIRECTION ] ) )
        pictures[ KIND_DIRECTION ] = SPicture();
    Resize( pictures[ KIND_DIRECTION ], source.width, source.height );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLinearLightmapCook::Resize( SPicture& picture, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( 0 == picture.width || ( picture.width == width && picture.height == height ) )
        return;
    TFloatVector texels( (size_t) width * height * 4 );
    for ( UInt32 y=0; y<height; ++y )
    {
        const Float32 v = std::max( ( y + 0.5f ) * picture.height / height - 0.5f, 0.0f );
        const UInt32 top = std::min( (UInt32) v, picture.height - 1 );
        const UInt32 bottom = std::min( top + 1, picture.height - 1 );
        const Float32 down = v - top;
        for ( UInt32 x=0; x<width; ++x )
        {
            const Float32 u = std::max( ( x + 0.5f ) * picture.width / width - 0.5f, 0.0f );
            const UInt32 left = std::min( (UInt32) u, picture.width - 1 );
            const UInt32 right = std::min( left + 1, picture.width - 1 );
            const Float32 along = u - left;
            for ( UInt32 c=0; c<4; ++c )
            {
                const Float32 upper = picture.texels[ ( (size_t) top * picture.width + left ) * 4 + c ] * ( 1.0f - along ) + picture.texels[ ( (size_t) top * picture.width + right ) * 4 + c ] * along;
                const Float32 lower = picture.texels[ ( (size_t) bottom * picture.width + left ) * 4 + c ] * ( 1.0f - along ) + picture.texels[ ( (size_t) bottom * picture.width + right ) * 4 + c ] * along;
                texels[ ( (size_t) y * width + x ) * 4 + c ] = upper * ( 1.0f - down ) + lower * down;
            }
        }
    }
    picture.texels.swap( texels );
    picture.width = width;
    picture.height = height;
}

/*-------------------------------------------------------------------------*/

void
CLinearLightmapCook::Pad( SPicture& picture, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( picture.width == width && picture.height == height )
        return;
    TFloatVector texels( (size_t) width * height * 4 );
    for ( UInt32 y=0; y<height; ++y )
        for ( UInt32 x=0; x<width; ++x )
        {
            const Float32* in = &picture.texels[ ( (size_t) std::min( y, picture.height - 1 ) * picture.width + std::min( x, picture.width - 1 ) ) * 4 ];
            Float32* out = &texels[ ( (size_t) y * width + x ) * 4 ];
            for ( UInt32 c=0; c<4; ++c )
                out[ c ] = in[ c ];
        }
    picture.texels.swap( texels );
    picture.width = width;
    picture.height = height;
}

/*-------------------------------------------------------------------------*/

bool
CLinearLightmapCook::Write( EKind kind, const CORE::CString& lightFormat, const SPicture& picture, const CORE::CString& stem, size_t page, OGRECOMMON::CFoliageCook::TFileCallback addFile, void* context, CORE::CString& name )
{GUCEF_TRACE;

    static const char* const kindNames[ KIND_COUNT ] = { "lightmap", "lightmapdirection", "shadowmask", "skyocclusion", "aomask" };
    const CORE::CString label = CORE::CString( kindNames[ kind ] ) + " page " + CORE::UInt32ToString( (UInt32) page );
    const IMAGE::CDdsFile::TFormat format = KIND_LIGHT != kind ? IMAGE::CDdsFile::FORMAT_RGBA8 : ASSETCONVERTER::CTextureCooker::GetLightDdsFormat( lightFormat );
    IMAGE::CDdsFile dds;
    if ( !dds.Create( format, picture.width, picture.height, 1, 1, 1, false ) )
    {
        m_report.AddError( COgreNextCooker::TargetName, label, "a texture of " + CORE::UInt32ToString( picture.width ) + "x" + CORE::UInt32ToString( picture.height ) + " texels cannot be made" );
        return false;
    }
    UInt8* target = static_cast< UInt8* >( dds.GetLevelData( 0, 0 ) );
    if ( KIND_LIGHT == kind )
    {
        UInt32 limited = 0;
        if ( !ASSETCONVERTER::CTextureCooker::StoreLight( picture.texels, picture.width, picture.height, lightFormat, m_profile.m_textureQuality, target, dds.GetLevelSize( 0 ), limited ) )
        {
            m_report.AddError( COgreNextCooker::TargetName, label, "the light cannot be written as " + lightFormat );
            return false;
        }
        if ( limited > 0 )
            m_report.AddApproximation( COgreNextCooker::TargetName, label, CORE::UInt32ToString( limited ) + " value(s) are beyond the range of the format and are limited to it" );
    }
    else
        for ( size_t t=0; t<picture.texels.size(); ++t )
            target[ t ] = (UInt8) ( std::min( std::max( picture.texels[ t ], 0.0f ), 1.0f ) * 255.0f + 0.5f );
    dds.SetAlphaMode( "RGBA16F" != lightFormat && KIND_LIGHT == kind ? IMAGE::CDdsFile::ALPHAMODE_OPAQUE : IMAGE::CDdsFile::ALPHAMODE_STRAIGHT );

    CORE::CDynamicBuffer bytes;
    CORE::CDynamicBufferAccess access( &bytes, false );
    name = m_names.MakeFileName( stem + "." + kindNames[ kind ] + CORE::UInt32ToString( (UInt32) page ), "dds", "lightmap" );
    if ( !dds.Save( access ) )
    {
        m_report.AddError( COgreNextCooker::TargetName, label, "the texture cannot be written as DDS" );
        return false;
    }
    return GUCEF_NULL != addFile && addFile( context, name, bytes, CORE::CString::StringVector() );
}

/*-------------------------------------------------------------------------*/

bool
CLinearLightmapCook::CookPages( const TPageFilesVector& files                                  ,
                                const CORE::CString& sceneStem                                 ,
                                MATERIAL::CBakedLightingDefinition& definition                 ,
                                MATERIAL::CBakedLightingData::TFloatVectorVector& instanceBiases ,
                                const TUInt32Vector& biasBlocks                                ,
                                OGRECOMMON::CFoliageCook::TFileCallback addFile                ,
                                void* context                                                  ,
                                CORE::CString::StringVector& written                           )
{GUCEF_TRACE;

    const size_t count = std::min( files.size(), definition.pages.size() );

    // the sizes and the format of the light are those of all pages: the pages are made for them first, and once more to be written.
    // The pictures of all pages at once would take gigabytes
    UInt32 widths[ KIND_COUNT ] = { 0, 0, 0, 0, 0 };
    UInt32 heights[ KIND_COUNT ] = { 0, 0, 0, 0, 0 };
    CORE::CString lightFormat;      // the direction, sky occlusion and ambient occlusion maps have the size of the light
    GUCEF::vector< bool > isUsable( count, false );
    GUCEF::vector< UInt32 > pageWidths( count, 0 ), pageHeights( count, 0 );
    for ( size_t p=0; p<count; ++p )
    {
        SPicture pictures[ KIND_COUNT ];
        if ( !MakePage( p, files[ p ], definition, instanceBiases, biasBlocks, pictures ) )
            continue;
        isUsable[ p ] = true;
        const EKind kind = IsShadow( definition.pages[ p ].encoding ) ? KIND_SHADOW : KIND_LIGHT;
        pageWidths[ p ] = pictures[ kind ].width;
        pageHeights[ p ] = pictures[ kind ].height;
        if ( KIND_LIGHT == kind )
            lightFormat = ASSETCONVERTER::CTextureCooker::CombineLightFormats( lightFormat, ASSETCONVERTER::CTextureCooker::GetLightFormat( m_profile, pictures[ kind ].texels, 4, 4 ) );
        widths[ kind ] = std::max( widths[ kind ], pictures[ kind ].width );
        heights[ kind ] = std::max( heights[ kind ], pictures[ kind ].height );
    }
    if ( "BC6H" == lightFormat )
    {
        // whole blocks: the pages are padded, and the places of the bindings follow
        widths[ KIND_LIGHT ] = ( widths[ KIND_LIGHT ] + 3 ) / 4 * 4;
        heights[ KIND_LIGHT ] = ( heights[ KIND_LIGHT ] + 3 ) / 4 * 4;
    }

    for ( size_t p=0; p<count; ++p )
    {
        if ( !isUsable[ p ] )
            continue;
        TDefinition::CPage& page = definition.pages[ p ];
        const CORE::CString label = "lightmap page " + CORE::UInt32ToString( (UInt32) p );
        SPicture pictures[ KIND_COUNT ];
        if ( !MakePage( p, files[ p ], definition, instanceBiases, biasBlocks, pictures ) )
            return false;
        const EKind kind = IsShadow( page.encoding ) ? KIND_SHADOW : KIND_LIGHT;
        if ( TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL == page.encoding && 0 == pictures[ KIND_DIRECTION ].width && !files[ p ].direction.IsNULLOrEmpty() )
            m_report.AddApproximation( COgreNextCooker::TargetName, label, "the page is lit without its direction map" );
        const bool hasDirection = pictures[ KIND_DIRECTION ].width > 0;
        Pad( pictures[ kind ], widths[ kind ], heights[ kind ] );
        CORE::CString name;
        if ( !Write( kind, lightFormat, pictures[ kind ], sceneStem, p, addFile, context, name ) )
            return false;
        written.push_back( name );
        page.texture = name;
        page.width = widths[ kind ];
        page.height = heights[ kind ];
        page.direction.Clear();
        if ( hasDirection )
        {
            Pad( pictures[ KIND_DIRECTION ], widths[ KIND_LIGHT ], heights[ KIND_LIGHT ] );
            if ( !Write( KIND_DIRECTION, lightFormat, pictures[ KIND_DIRECTION ], sceneStem, p, addFile, context, name ) )
                return false;
            written.push_back( name );
            page.direction = name;
            if ( IsUnreal( page.encoding ) )
                page.directionScale = 2.0f;     // the directions of DecodeTexel() are up to the length 1
        }
        page.skyOcclusion.Clear();
        page.aoMask.Clear();
        const EKind mapKinds[ 2 ] = { KIND_SKYOCCLUSION, KIND_AOMASK };
        const CORE::CString* const mapFiles[ 2 ] = { &files[ p ].skyOcclusion, &files[ p ].aoMask };
        CORE::CString* const mapNames[ 2 ] = { &page.skyOcclusion, &page.aoMask };
        for ( UInt32 m=0; KIND_LIGHT == kind && m<2; ++m )
        {
            SPicture map;
            if ( mapFiles[ m ]->IsNULLOrEmpty() || !Load( *mapFiles[ m ], label + ( 0 == m ? " sky occlusion map" : " ambient occlusion mask" ), map ) )
                continue;
            Resize( map, pageWidths[ p ], pageHeights[ p ] );
            Pad( map, widths[ KIND_LIGHT ], heights[ KIND_LIGHT ] );
            if ( !Write( mapKinds[ m ], lightFormat, map, sceneStem, p, addFile, context, name ) )
                return false;
            written.push_back( name );
            *mapNames[ m ] = name;
        }
    }

    // the encodings and places come last: the decoding above reads those of the bake
    for ( size_t p=0; p<count; ++p )
    {
        TDefinition::CPage& page = definition.pages[ p ];
        if ( IsShadow( page.encoding ) )
            page.encoding = TDefinition::LIGHTMAPENCODING_SHADOWMASK;
        else
            page.encoding = page.direction.IsNULLOrEmpty() ? TDefinition::LIGHTMAPENCODING_LINEAR : TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL;
    }
    for ( size_t b=0; b<definition.bindings.size(); ++b )
    {
        TDefinition::CBinding& binding = definition.bindings[ b ];
        Float32 factors[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };      // of the light, then of the shadow
        for ( UInt32 s=0; s<2; ++s )
        {
            Int32& page = 0 == s ? binding.page : binding.shadowPage;
            if ( page < 0 || (size_t) page >= count )
                continue;
            if ( !isUsable[ page ] )
            {
                page = -1;
                continue;
            }
            factors[ s * 2 ] = (Float32) pageWidths[ page ] / (Float32) definition.pages[ page ].width;
            factors[ s * 2 + 1 ] = (Float32) pageHeights[ page ] / (Float32) definition.pages[ page ].height;
            Float32* place = 0 == s ? binding.scaleBias : binding.shadowScaleBias;
            for ( UInt32 c=0; c<4; ++c )
                place[ c ] *= factors[ s * 2 + c % 2 ];
        }
        for ( UInt32 set=0; set<4; ++set )
            for ( UInt32 c=0; c<4; ++c )
            {
                binding.coefficientScale[ set ][ c ] = 1.0f;
                binding.coefficientAdd[ set ][ c ] = 0.0f;
            }
        for ( UInt32 c=0; c<4; ++c )
            binding.invPenumbra[ c ] = 1.0f;
        const UInt32 block = b < biasBlocks.size() ? biasBlocks[ b ] : 0;
        if ( block > 0 && block <= instanceBiases.size() )
        {
            MATERIAL::CBakedLightingData::TFloatVector& biases = instanceBiases[ block - 1 ];
            for ( size_t v=0; v<biases.size(); ++v )
                biases[ v ] *= factors[ v % 4 ];
        }
    }
    return true;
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
