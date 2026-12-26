/*
 *  AssetConverterLib: the textures of a folder that is packed as a whole, in the sizes and the formats of the pack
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#include "AssetConverterLib_CPlatformProfileResolver.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#include "AssetConverterLib_CTextureEncoder.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#include "AssetConverterLib_CPackBuildFolderTextures.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const UseNames[] = { "colour", "alpha", "normal", "mask", "data" };

/*-------------------------------------------------------------------------*/

bool
IsMatch( const CORE::CDataNode& rule, const CORE::CString& file )
{GUCEF_TRACE;

    CORE::CString::StringVector patterns;
    CPackProject::ReadTextList( rule, "match", patterns );
    for ( size_t p=0; p<patterns.size(); ++p )
        if ( file.WildcardEquals( patterns[ p ], '*', true ) || CVfsPaths::NameOf( file ).WildcardEquals( patterns[ p ], '*', true ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether the alpha covers all, but for what a block format of four channels rounds away */
bool
IsCovering( const IMAGE::CPixelMap& picture )
{GUCEF_TRACE;

    if ( CTextureEncoder::IsOpaque( picture ) )
        return true;
    IMAGE::CPixelMap rgba( picture );
    if ( !rgba.ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) )
        return false;
    const UInt8* pixels = static_cast< const UInt8* >( rgba.GetDataPtr() );
    const size_t count = (size_t) rgba.GetPixelCount();
    for ( size_t p=0; p<count; ++p )
        if ( pixels[ p * 4 + 3 ] < 255 - CPackBuildFolderTextures::FlatRange )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether all texels are alike to the eye */
bool
IsFlat( const IMAGE::CPixelMap& picture )
{GUCEF_TRACE;

    IMAGE::CPixelMap rgba( picture );
    if ( !rgba.ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) || 0 == rgba.GetPixelCount() )
        return false;
    const UInt8* pixels = static_cast< const UInt8* >( rgba.GetDataPtr() );
    const size_t count = (size_t) rgba.GetPixelCount();
    for ( UInt32 c=0; c<4; ++c )
    {
        Int32 least = 255;
        Int32 most = 0;
        for ( size_t p=0; p<count; ++p )
        {
            const Int32 value = pixels[ p * 4 + c ];
            least = value < least ? value : least;
            most = value > most ? value : most;
        }
        if ( most - least > CPackBuildFolderTextures::FlatRange )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CPackBuildFolderTextures::ReadFormat( const CORE::CDataNode& settings, const char* use, CORE::CString& encoding, CORE::CString& problem )
{GUCEF_TRACE;

    encoding.Clear();
    const CORE::CDataNode* formats = settings.FindChild( "formats" );
    const CORE::CString format = GUCEF_NULL != formats ? CPackProject::ReadText( *formats, use ).Lowercase() : CORE::CString::Empty;
    if ( format.IsNULLOrEmpty() )
        return true;
    encoding = 0 == format.HasSubstr( "dds:", true ) ? format.CutChars( 4, true ).Uppercase() : CORE::CString::Empty;
    if ( CTextureEncoder::IsBlockFormat( encoding ) && "dds" == CTextureEncoder::GetContainer( encoding, "dds" ) )
        return true;
    problem = "The format \"" + format + "\" of \"" + use + "\" is no block format of a DDS file, such as \"dds:bc7\"";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildFolderTextures::CheckMembers( const CORE::CDataNode& settings, bool isRule, CORE::CString& problem )
{GUCEF_TRACE;

    static const char* const known[] = { "maxSize", "quality", "shrinkFlat", "keep", "formats", "match", "rules", "folder", "main", "without" };
    CORE::CString::StringVector names;
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = settings.AttributeBegin(); a != settings.AttributeEnd(); ++a )
        names.push_back( (*a).first );
    for ( CORE::CDataNode::const_iterator c = settings.ConstBegin(); c != settings.ConstEnd(); ++c )
        names.push_back( (*c)->GetName() );
    for ( size_t n=0; n<names.size(); ++n )
    {
        bool isKnown = false;
        for ( size_t k=0; k<( isRule ? 6 : sizeof( known ) / sizeof( known[ 0 ] ) ); ++k )
            isKnown = isKnown || ( names[ n ] == known[ k ] && ( isRule || ( 3 != k && 5 != k ) ) );
        if ( !isKnown )
        {
            problem = "The textures of a folder have no setting \"" + names[ n ] + "\"";
            return false;
        }
    }
    const CORE::CDataNode* formats = settings.FindChild( "formats" );
    if ( GUCEF_NULL != formats )
        for ( CORE::CDataNode::TAttributeMap::const_iterator a = formats->AttributeBegin(); a != formats->AttributeEnd(); ++a )
        {
            bool isKnown = false;
            for ( size_t u=0; u<sizeof( UseNames ) / sizeof( UseNames[ 0 ] ); ++u )
                isKnown = isKnown || (*a).first == UseNames[ u ];
            CORE::CString encoding;
            if ( !isKnown )
                problem = "There is no use \"" + (*a).first + "\" of a texture: it is colour, alpha, normal, mask or data";
            if ( !isKnown || !ReadFormat( settings, (*a).first.C_String(), encoding, problem ) )
                return false;
        }
    if ( isRule && GUCEF_NULL == settings.FindChild( "match" ) )
    {
        problem = "A rule for the textures of a folder needs \"match\", a list of names";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildFolderTextures::Check( const CORE::CDataNode& settings, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    if ( !CheckMembers( settings, false, problem ) )
        return false;
    const CORE::CDataNode* rules = settings.FindChild( "rules" );
    if ( GUCEF_NULL != rules )
        for ( CORE::CDataNode::const_iterator r = rules->ConstBegin(); r != rules->ConstEnd(); ++r )
            if ( !CheckMembers( *(*r), true, problem ) )
                return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildFolderTextures::GetFormats( const CORE::CDataNode& settings, CORE::CString::StringSet& formats )
{GUCEF_TRACE;

    formats.clear();
    GUCEF::vector< const CORE::CDataNode* > lists( 1, &settings );
    const CORE::CDataNode* rules = settings.FindChild( "rules" );
    if ( GUCEF_NULL != rules )
        for ( CORE::CDataNode::const_iterator r = rules->ConstBegin(); r != rules->ConstEnd(); ++r )
            lists.push_back( *r );
    for ( size_t l=0; l<lists.size(); ++l )
        for ( size_t u=0; u<sizeof( UseNames ) / sizeof( UseNames[ 0 ] ); ++u )
        {
            CORE::CString encoding;
            CORE::CString problem;
            if ( ReadFormat( *lists[ l ], UseNames[ u ], encoding, problem ) && !encoding.IsNULLOrEmpty() )
                formats.insert( encoding );
        }
}

/*-------------------------------------------------------------------------*/

void
CPackBuildFolderTextures::GetSettingsOfFile( const CORE::CDataNode& settings, const CORE::CString& file, CORE::CDataNode& result )
{GUCEF_TRACE;

    result = settings;
    result.DelChild( "rules" );
    const CORE::CDataNode* rules = settings.FindChild( "rules" );
    if ( GUCEF_NULL == rules )
        return;
    for ( CORE::CDataNode::const_iterator r = rules->ConstBegin(); r != rules->ConstEnd(); ++r )
        if ( IsMatch( *(*r), file ) )
        {
            CORE::CDataNode change( *(*r) );
            change.DelChild( "match" );
            CPlatformProfileResolver::Merge( result, change );
        }
}

/*-------------------------------------------------------------------------*/

CPackBuildFolderTextures::TUse
CPackBuildFolderTextures::GetUse( const IMAGE::CDdsFile& texture )
{GUCEF_TRACE;

    if ( !texture.IsValid() || texture.IsVolume() || texture.IsCube() || 1 != texture.GetSliceCount() )
        return USE_NONE;
    switch ( texture.GetFormat() )
    {
        case IMAGE::CDdsFile::FORMAT_BC1_SRGB:
        case IMAGE::CDdsFile::FORMAT_BC3_SRGB:
        case IMAGE::CDdsFile::FORMAT_BC7_SRGB: return USE_COLOUR;
        case IMAGE::CDdsFile::FORMAT_BC1:
        case IMAGE::CDdsFile::FORMAT_BC3:
        case IMAGE::CDdsFile::FORMAT_BC7:      return USE_DATA;
        case IMAGE::CDdsFile::FORMAT_BC4:      return USE_MASK;
        case IMAGE::CDdsFile::FORMAT_BC5:      return USE_NORMAL;
        default:                               return USE_NONE;
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildFolderTextures::Make( const CORE::CDataNode& settings, const CORE::CString& path, const IMAGE::CDdsFile& source, CORE::CDynamicBuffer& file, CORE::CString& problem )
{GUCEF_TRACE;

    file.Clear();
    TUse use = GetUse( source );
    if ( USE_NONE == use || CPackProject::ReadFlag( settings, "keep", false ) )
        return true;

    IMAGE::TPixelMapPtr picture;
    if ( !CTextureBaker::LoadPicture( path, picture, problem ) || picture.IsNULL() )
        return false;
    const bool isOpaque = IsCovering( *picture );
    const bool isLinear = USE_COLOUR != use;
    if ( USE_COLOUR == use && !isOpaque )
        use = USE_ALPHA;

    CTextureEncodeSettings encode;
    encode.m_container = "dds";
    if ( !ReadFormat( settings, UseNames[ use - USE_COLOUR ], encode.m_format, problem ) )
        return false;
    if ( encode.m_format.IsNULLOrEmpty() )
    {
        switch ( source.GetFormat() )
        {
            case IMAGE::CDdsFile::FORMAT_BC1:
            case IMAGE::CDdsFile::FORMAT_BC1_SRGB: encode.m_format = isOpaque ? "BC1" : "BC3"; break;
            case IMAGE::CDdsFile::FORMAT_BC3:
            case IMAGE::CDdsFile::FORMAT_BC3_SRGB: encode.m_format = "BC3"; break;
            case IMAGE::CDdsFile::FORMAT_BC4:      encode.m_format = "BC4"; break;
            case IMAGE::CDdsFile::FORMAT_BC5:      encode.m_format = "BC5"; break;
            default:                               encode.m_format = "BC7"; break;
        }
    }
    const CORE::CVariant quality = settings.GetAttributeValueOrChildValueByName( "quality" );
    encode.m_quality = quality.IsInitialized() && !quality.IsNULL() ? quality.AsFloat32( encode.m_quality ) : encode.m_quality;
    encode.m_colourSpace = isLinear ? IMAGE::COLOURSPACE_LINEAR : IMAGE::COLOURSPACE_SRGB;
    encode.m_content = USE_NORMAL == use ? IMAGE::IMAGECONTENT_NORMALMAP : ( isLinear ? IMAGE::IMAGECONTENT_DATA : IMAGE::IMAGECONTENT_COLOUR );
    encode.m_isAlphaOpacity = USE_ALPHA == use;
    encode.m_isNormalInAlpha = USE_NORMAL == use && CTextureEncoder::HasAlphaBlocks( encode.m_format );

    UInt32 maxSize = (UInt32) CPackProject::ReadNumber( settings, "maxSize", 0 );
    if ( CPackProject::ReadFlag( settings, "shrinkFlat", true ) && IsFlat( *picture ) )
        maxSize = 4;
    const UInt32 sourceWidth = source.GetWidth();
    const UInt32 sourceHeight = source.GetHeight();
    const UInt32 largest = sourceWidth > sourceHeight ? sourceWidth : sourceHeight;
    // BC3 keeps an alpha that BC1 has not, so the format of the blocks counts and not what could serve in its place
    const CORE::CString copyFormat = CTextureEncoder::GetCopyFormat( source, encode, maxSize, isOpaque );
    if ( copyFormat == encode.m_format )
    {
        if ( 0 == maxSize || largest <= maxSize )
            return true;
        if ( CTextureEncoder::CopyBlocks( source, encode, maxSize, isOpaque, file ) )
            return true;
    }

    UInt32 width = sourceWidth;
    UInt32 height = sourceHeight;
    if ( maxSize > 0 && largest > maxSize )
    {
        width = (UInt32) ( (UInt64) width * maxSize / largest );
        height = (UInt32) ( (UInt64) height * maxSize / largest );
    }
    // whole blocks: a texture of another size cannot be made on every renderer
    width = width > 4 ? ( ( width + 3 ) / 4 ) * 4 : 4;
    height = height > 4 ? ( ( height + 3 ) / 4 ) * 4 : 4;
    if ( width != picture->GetWidthInPixels() || height != picture->GetHeightInPixels() )
    {
        IMAGE::TPixelMapPtr scaled;
        if ( !CTextureEncoder::Resize( *picture, width, height, encode, scaled ) )
        {
            problem = "The picture cannot be scaled";
            return false;
        }
        picture = scaled;
    }
    return CTextureEncoder::Encode( *picture, encode, file, problem );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
