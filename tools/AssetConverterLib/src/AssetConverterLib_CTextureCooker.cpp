/*
 *  AssetConverterLib: conversion of asset packs into an engine-neutral intermediate and its cooking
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_IMAGE_CIMAGECOMPRESSOR_H
#include "gucefIMAGE_CImageCompressor.h"
#define GUCEF_IMAGE_CIMAGECOMPRESSOR_H
#endif /* GUCEF_IMAGE_CIMAGECOMPRESSOR_H ? */

#ifndef GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#include "gucefIMAGE_CImageCompressorRegistry.h"
#define GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_MATH_PACKINGFUNCTIONS_H
#include "gucefMATH_PackingFunctions.h"
#define GUCEF_MATH_PACKINGFUNCTIONS_H
#endif /* GUCEF_MATH_PACKINGFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CFLOAT16_H
#include "gucefMATH_CFloat16.h"
#define GUCEF_MATH_CFLOAT16_H
#endif /* GUCEF_MATH_CFLOAT16_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CENCODEDTEXTURELEDGER_H
#include "AssetConverterLib_CEncodedTextureLedger.h"
#define ASSETCONVERTERLIB_CENCODEDTEXTURELEDGER_H
#endif /* ASSETCONVERTERLIB_CENCODEDTEXTURELEDGER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURESIZERULE_H
#include "AssetConverterLib_CTextureSizeRule.h"
#define ASSETCONVERTERLIB_CTEXTURESIZERULE_H
#endif /* ASSETCONVERTERLIB_CTEXTURESIZERULE_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#include "AssetConverterLib_CTextureEncoder.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */

#include "AssetConverterLib_CCookedFileNames.h"
#include "AssetConverterLib_CTextureCooker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CTextureCooker::LeastRoughnessGain = 0.02f;

/*-------------------------------------------------------------------------*/

CTextureCooker::CTextureCooker( const CORE::CString& profileDir      ,
                                const CORE::CString& resourcePath    ,
                                const CORE::CString& intermediateDir ,
                                const CORE::CString& sourceRoot      ,
                                const CCookProfile& profile          ,
                                const CORE::CString& reportSource    )
    : m_profileDir( CVfsPaths::Normalize( profileDir ) )
    , m_resourcePath( CVfsPaths::Normalize( resourcePath ) )
    , m_intermediateDir( CVfsPaths::Normalize( intermediateDir ) )
    , m_sourceRoot( CVfsPaths::Normalize( sourceRoot ) )
    , m_profile( profile )
    , m_reportSource( reportSource )
    , m_hasCompressedFaceFiles( true )
    , m_baker( CVfsPaths::Join( profileDir, "textures/derived" ) )
    , m_cooked()
    , m_opaqueAlpha()
    , m_flatChannels()
    , m_owners()
    , m_withoutRelief()
    , m_written( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTextureCooker::~CTextureCooker()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTextureCooker::SetCompressedFaceFiles( bool hasCompressedFaceFiles )
{GUCEF_TRACE;

    m_hasCompressedFaceFiles = hasCompressedFaceFiles;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTextureCooker::ToVfsPath( const CORE::CString& name ) const
{GUCEF_TRACE;

    return CVfsPaths::Join( m_profileDir, CCookedFileNames::ToOutputPath( name, m_resourcePath ) );
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::ToResourceName( const CORE::CString& vfsPath, CORE::CString& name ) const
{GUCEF_TRACE;

    CORE::CString relative;
    if ( !CVfsPaths::MakeRelative( m_profileDir, vfsPath, relative ) )
        return false;
    name = CCookedFileNames::ToResourceName( relative, m_resourcePath );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureCooker::GetWrittenCount( void ) const
{GUCEF_TRACE;

    return m_written;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTextureCooker::GetOutputName( const CORE::CString& sourcePath ) const
{GUCEF_TRACE;

    CORE::CString relative;
    if ( !m_intermediateDir.IsNULLOrEmpty() && CVfsPaths::MakeRelative( m_intermediateDir, sourcePath, relative ) )
        return CVfsPaths::Join( m_resourcePath, CCookedFileNames::SanitizePath( relative ) );
    if ( !m_sourceRoot.IsNULLOrEmpty() && CVfsPaths::MakeRelative( m_sourceRoot, sourcePath, relative ) )
        return CVfsPaths::Join( m_resourcePath, CCookedFileNames::SanitizePath( relative ) );
    return CVfsPaths::Join( m_resourcePath, "textures/" + CCookedFileNames::Sanitize( CVfsPaths::NameOf( sourcePath ), "texture" ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTextureCooker::GetConvertedStem( const CORE::CString& sourcePath ) const
{GUCEF_TRACE;

    const CORE::CString extension = CVfsPaths::ExtensionOf( sourcePath );
    return CVfsPaths::WithoutExtension( GetOutputName( sourcePath ) ) + ( extension.IsNULLOrEmpty() || "png" == extension ? CORE::CString::Empty : "_" + extension );
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::FitToProfile( const CORE::CString& vfsPath, const CAssetTexture& texture, TReader reader, CConversionReport& report )
{GUCEF_TRACE;

    if ( !MayChangeSize( texture ) )
        return true;
    IMAGE::TPixelMapPtr picture;
    if ( !CTextureBaker::LoadPicture( vfsPath, picture ) || picture.IsNULL() )
        return false;
    const IMAGE::TPixelMapPtr original = picture;
    if ( !FitPicture( picture, texture, GetContent( texture, reader ), READER_OPACITY == reader, report ) )
        return false;
    if ( picture.GetPointerAlways() == original.GetPointerAlways() )
        return true;
    if ( !CTextureBaker::SavePng( vfsPath, *picture ) )
    {
        report.AddError( m_reportSource, texture.m_name, "the texture of the largest size of the profile cannot be written" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTextureCooker::GetFittedSize( const CAssetTexture& texture, UInt32 width, UInt32 height, UInt32& fittedWidth, UInt32& fittedHeight ) const
{GUCEF_TRACE;

    fittedWidth = width;
    fittedHeight = height;
    const UInt32 largest = width > height ? width : height;
    const UInt32 side = CTextureSizeRule::FitSide( largest, texture.m_maxSize, m_profile );
    if ( side >= largest )
        return;
    const Float64 factor = (Float64) side / (Float64) largest;
    fittedWidth = (UInt32) ( width * factor + 0.5 );
    fittedHeight = (UInt32) ( height * factor + 0.5 );
    if ( 0 == fittedWidth ) fittedWidth = 1;
    if ( 0 == fittedHeight ) fittedHeight = 1;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::MayChangeSize( const CAssetTexture& texture ) const
{GUCEF_TRACE;

    return m_profile.m_maxTextureSize > 0 || m_profile.m_textureScale < 1.0f || texture.m_maxSize > 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureCooker::GetSideLimit( const CAssetTexture& texture, UInt32 width, UInt32 height ) const
{GUCEF_TRACE;

    const UInt32 largest = std::max( width, height );
    const UInt32 side = CTextureSizeRule::FitSide( largest, texture.m_maxSize, m_profile );
    return side < largest ? side : 0;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTextureCooker::GetSizeSuffix( const CAssetTexture& texture, UInt32 width, UInt32 height ) const
{GUCEF_TRACE;

    const UInt32 largest = std::max( width, height );
    const UInt32 side = CTextureSizeRule::FitSide( largest, texture.m_maxSize, m_profile );
    return side == CTextureSizeRule::FitSide( largest, 0, m_profile ) ? CORE::CString::Empty : ".s" + CORE::UInt32ToString( side );
}

/*-------------------------------------------------------------------------*/

IMAGE::TImageContent
CTextureCooker::GetContent( const CAssetTexture& texture, TReader reader )
{GUCEF_TRACE;

    if ( TEXTUREUSAGE_NORMAL == texture.m_usage )
        return IMAGE::IMAGECONTENT_NORMALMAP;
    if ( READER_ROUGHNESS == reader )
        return IMAGE::IMAGECONTENT_ROUGHNESS;
    return IMAGE::COLOURSPACE_SRGB == texture.GetColourSpace() ? IMAGE::IMAGECONTENT_COLOUR : IMAGE::IMAGECONTENT_DATA;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::FitPicture( IMAGE::TPixelMapPtr& picture, const CAssetTexture& texture, IMAGE::TImageContent content, bool isAlphaOpacity, CConversionReport& report ) const
{GUCEF_TRACE;

    const UInt32 width = picture->GetWidthInPixels();
    const UInt32 height = picture->GetHeightInPixels();
    UInt32 newWidth = width;
    UInt32 newHeight = height;
    GetFittedSize( texture, width, height, newWidth, newHeight );
    if ( newWidth == width && newHeight == height )
        return true;
    IMAGE::TPixelMapPtr resampled;
    CTextureEncodeSettings settings;
    settings.m_colourSpace = texture.GetColourSpace();
    settings.m_content = content;
    settings.m_wrapMode = texture.m_wrapS;
    settings.m_isAlphaOpacity = isAlphaOpacity;
    if ( !CTextureEncoder::Resize( *picture, newWidth, newHeight, settings, resampled ) )
    {
        report.AddError( m_reportSource, texture.m_name, "the texture cannot be brought to the largest size of the profile" );
        return false;
    }
    report.AddInfo( m_reportSource, texture.m_name, "scaled from " + CORE::UInt32ToString( width ) + "x" + CORE::UInt32ToString( height ) + " to " +
                    CORE::UInt32ToString( newWidth ) + "x" + CORE::UInt32ToString( newHeight ) + " for profile " + m_profile.m_name );
    picture = resampled;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTextureCooker::ReportMissingFormat( const CORE::CString& format, const CORE::CString& writtenAs, CConversionReport& report )
{GUCEF_TRACE;

    if ( format.Equals( "png", false ) || !m_missingFormats.insert( format ).second )
        return;
    const CORE::CString plugin = CTextureEncoder::GetPluginName( format );
    report.AddInfo( m_reportSource, m_profile.m_name, "the profile " + m_profile.m_name + " asks for " + format +
                    ( plugin.IsNULLOrEmpty() ? CORE::CString( ", which the cooker does not make" ) : ", for which no image compressor is loaded (plugin " + plugin + ")" ) +
                    ": the pictures of this format are written as " + writtenAs );
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CTextureCooker: The profile " << m_profile.m_name << " asks for textures of the format " << format
        << ", which cannot be made (plugin " << plugin << "): pictures are written as " << writtenAs );
}

/*-------------------------------------------------------------------------*/

/** An alpha cutoff in the steps of 8 bits, which is what names and keys tell apart; -1 for one that cuts nothing or everything */
static Float32
NormaliseCutoff( Float32 cutoff )
{GUCEF_TRACE;

    const Float32 steps = floorf( cutoff * 255.0f + 0.5f );
    return steps < 1.0f || steps > 255.0f ? -1.0f : steps / 255.0f;
}

/*-------------------------------------------------------------------------*/

/** Whether the VFS file is a DDS file of the format R16G16B16A16_FLOAT */
static bool
IsHalfFloatDds( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) )
        return false;
    CORE::CDynamicBufferAccess access( &bytes, false );
    IMAGE::CDdsFile dds;
    return dds.Load( access ) && IMAGE::CDdsFile::FORMAT_RGBA16F == dds.GetFormat();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTextureCooker::GetBlockFormat( const CORE::CString& name ) const
{GUCEF_TRACE;

    TStringMap::const_iterator i = m_blockFormats.find( name );
    return i != m_blockFormats.end() ? (*i).second : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::IsNormalInAlpha( const CORE::CString& name ) const
{GUCEF_TRACE;

    return m_normalsInAlpha.end() != m_normalsInAlpha.find( name );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTextureCooker::SelectBlockFormat( TTextureUsage usage, TReader reader, bool hasAlpha ) const
{GUCEF_TRACE;

    if ( READER_PICTURE == reader )
        return CORE::CString::Empty;
    const CORE::CString& alphaFormat = m_profile.m_alphaTextureFormat.IsNULLOrEmpty() ? m_profile.GetTextureFormat( TEXTUREUSAGE_COLOUR ) : m_profile.m_alphaTextureFormat;
    CORE::CString format = m_profile.GetTextureFormat( usage );
    // the format of light is for sources with floating point channels, which are not cooked here
    if ( TEXTUREUSAGE_HDR == usage || "BC6H" == format )
        return CORE::CString::Empty;
    const UInt32 channels = CTextureEncoder::GetChannelCount( format );
    if ( 0 == channels )
        return CORE::CString::Empty;
    const bool isEac = 0 == format.HasSubstr( "EAC_" );     // neither Ogre nor OgreNext reads a KTX file of these
    if ( ( READER_RED == reader || READER_ROUGHNESS == reader ) && !isEac )
        return format;
    if ( ( READER_NORMAL_XY == reader || READER_NORMAL_XA_Y == reader ) && !isEac && channels >= 2 )
        return format;

    // every channel is read: a format with fewer channels gives way to that of colour. Opaque colour formats of 4 bits a
    // texel are too coarse for normals, which take the format of colour with alpha
    if ( channels < 3 )
        format = TEXTUREUSAGE_NORMAL == usage ? alphaFormat : m_profile.GetTextureFormat( TEXTUREUSAGE_COLOUR );
    if ( hasAlpha && ( TEXTUREUSAGE_NORMAL != usage || CTextureEncoder::GetChannelCount( format ) < 4 ) )
        format = alphaFormat;
    return CTextureEncoder::IsBlockFormat( format ) ? format : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CanCompress( TTextureUsage usage, TReader reader, bool hasAlpha, CORE::CString& format, CConversionReport& report )
{GUCEF_TRACE;

    format = SelectBlockFormat( usage, reader, hasAlpha );
    if ( format.IsNULLOrEmpty() )
        return false;
    if ( CTextureEncoder::IsAvailable( format ) )
        return true;
    ReportMissingFormat( format, "png", report );
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTextureCooker::GetKindSuffix( const CAssetTexture& texture, TReader reader, Float32 alphaCutoff, bool hasAlpha, const CORE::CString& format ) const
{GUCEF_TRACE;

    CORE::CString suffix;
    TTextureUsage usualUsage = TEXTUREUSAGE_MASK;
    const bool isLinear = IMAGE::COLOURSPACE_LINEAR == texture.GetColourSpace();
    if ( TEXTUREUSAGE_NORMAL == texture.m_usage )
    {
        usualUsage = TEXTUREUSAGE_NORMAL;
        suffix = CTextureEncoder::GetChannelCount( format ) < 3 ? ".normal" : ( READER_NORMAL_XA_Y == reader && CTextureEncoder::HasAlphaBlocks( format ) ? ".normalag" : ".normalxyz" );
    }
    else
    if ( READER_ROUGHNESS == reader )
        suffix = ".roughness";
    else
    if ( READER_RED == reader )
        suffix = isLinear ? ".red" : ".red.srgb";
    else
    if ( isLinear )
        suffix = READER_OPACITY == reader ? ".mask.opacity" : ".mask";
    else
    {
        usualUsage = TEXTUREUSAGE_COLOUR;
        if ( READER_OPACITY == reader )
            suffix = ".opacity";
        if ( alphaCutoff >= 0.0f )
            suffix += ".cut" + CORE::UInt32ToString( (UInt32) ( alphaCutoff * 255.0f + 0.5f ) );
    }
    // a usage that has another format in the profile than the one this kind of file has: two files
    if ( usualUsage != texture.m_usage && SelectBlockFormat( usualUsage, reader, hasAlpha ) != format )
        suffix += "." + format.Lowercase();
    if ( IMAGE::WRAPMODE_CLAMP == texture.m_wrapS )
        suffix += ".clamp";
    else
    if ( IMAGE::WRAPMODE_MIRROR == texture.m_wrapS )
        suffix += ".mirror";
    return suffix;
}

/*-------------------------------------------------------------------------*/

CTextureEncodeSettings
CTextureCooker::GetEncodeSettings( const CAssetTexture& texture, TReader reader, Float32 alphaCutoff, const CORE::CString& format ) const
{GUCEF_TRACE;

    CTextureEncodeSettings settings;
    settings.m_format = format;
    settings.m_container = CTextureEncoder::GetContainer( format, m_profile.m_container );
    settings.m_quality = m_profile.m_textureQuality;
    settings.m_colourSpace = texture.GetColourSpace();
    settings.m_content = GetContent( texture, reader );
    settings.m_isNormalInAlpha = READER_NORMAL_XA_Y == reader && TEXTUREUSAGE_NORMAL == texture.m_usage && CTextureEncoder::HasAlphaBlocks( format );
    settings.m_wrapMode = texture.IsCube() ? IMAGE::WRAPMODE_CLAMP : texture.m_wrapS;
    settings.m_generateMips = m_profile.m_generateMips;
    settings.m_isAlphaOpacity = READER_OPACITY == reader;
    for ( size_t o=0; o<texture.m_operations.size(); ++o )
        if ( TEXTUREOPERATION_PREMULTIPLYALPHA == texture.m_operations[ o ].type )
            settings.m_isAlphaOpacity = false;    // weighted by its opacity already
    if ( settings.m_isAlphaOpacity )
        settings.m_alphaCutoff = alphaCutoff;
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::LoadSourceBlocks( const CORE::CString& source, IMAGE::CDdsFile& blocks )
{GUCEF_TRACE;

    if ( "dds" != CVfsPaths::ExtensionOf( source ).Lowercase() )
        return false;
    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, source, "rb" ) )
        return false;
    CORE::CDynamicBufferAccess access( &bytes, false );
    return blocks.Load( access ) && IMAGE::CDdsFile::IsBlockCompressed( blocks.GetFormat() );
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::EncodePicture( const IMAGE::TPixelMapPtr& picture, const IMAGE::CDdsFile* blocks, const CAssetTexture& texture, const CTextureEncodeSettings& settings,
                               CORE::CDynamicBuffer& file, CORE::CString& problem, CConversionReport& report ) const
{GUCEF_TRACE;

    problem.Clear();
    if ( GUCEF_NULL != blocks && CTextureEncoder::CopyBlocks( *blocks, settings, GetSideLimit( texture, blocks->GetWidth(), blocks->GetHeight() ), CTextureEncoder::IsOpaque( *picture ), file ) )
        return true;
    IMAGE::TPixelMapPtr fitted = picture;
    return FitPicture( fitted, texture, settings.m_content, settings.m_isAlphaOpacity, report ) && CTextureEncoder::Encode( *fitted, settings, file, problem );
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::WriteBlocks( const IMAGE::TPixelMapPtr& picture, const IMAGE::CDdsFile* blocks, const CAssetTexture& texture, const CTextureEncodeSettings& settings,
                             const CORE::CString& contentKey, const CORE::CString& outputName, CConversionReport& report )
{GUCEF_TRACE;

    CAssetConverterGlobal* global = CAssetConverterGlobal::Instance();
    if ( GUCEF_NULL == global )
        return false;
    CEncodedTextureLedger& ledger = global->GetEncodedTextureLedger();
    const CORE::CString target = ToVfsPath( outputName );
    const CORE::CString key = contentKey + "|" + CORE::UInt32ToString( CTextureEncoder::Version ) + "|" + settings.GetKeyText() + "|" + CORE::UInt32ToString( GetSideLimit( texture, picture->GetWidthInPixels(), picture->GetHeightInPixels() ) );
    if ( ledger.Begin( target, key ) )
    {
        ledger.End( target, true );
        return true;
    }

    CORE::CDynamicBuffer file;
    CORE::CString problem;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( CVfsPaths::FolderOf( target ) );
    bool ok = EncodePicture( picture, blocks, texture, settings, file, problem, report );
    if ( ok && !vfs.StoreAsFile( target, file, 0, true ) )
    {
        problem = "the file " + target + " cannot be written";
        ok = false;
    }
    ledger.End( target, ok );
    if ( !ok && !problem.IsNULLOrEmpty() )
        report.AddError( m_reportSource, texture.m_name, "the texture cannot be written as " + settings.m_format + ": " + problem );
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::WriteCubeBlocks( GUCEF::vector< IMAGE::TPixelMapPtr >& faces, const GUCEF::vector< IMAGE::CDdsFile >& blocks, const CAssetTexture& texture, const CTextureEncodeSettings& settings,
                                 const CORE::CString& contentKey, const CORE::CString& outputName, CConversionReport& report )
{GUCEF_TRACE;

    CAssetConverterGlobal* global = CAssetConverterGlobal::Instance();
    if ( GUCEF_NULL == global )
        return false;
    CEncodedTextureLedger& ledger = global->GetEncodedTextureLedger();
    const CORE::CString target = ToVfsPath( outputName );
    const CORE::CString key = "<cube>" + contentKey + "|" + CORE::UInt32ToString( CTextureEncoder::Version ) + "|" + settings.GetKeyText() + "|" +
                              CORE::UInt32ToString( faces.empty() ? 0 : GetSideLimit( texture, faces[ 0 ]->GetWidthInPixels(), faces[ 0 ]->GetHeightInPixels() ) );
    if ( ledger.Begin( target, key ) )
    {
        ledger.End( target, true );
        return true;
    }

    IMAGE::CDdsFile cube;
    CORE::CString problem;
    bool ok = true;
    for ( UInt32 f=0; f<faces.size() && ok; ++f )
    {
        CORE::CDynamicBuffer encoded;
        ok = EncodePicture( faces[ f ], f < blocks.size() ? &blocks[ f ] : GUCEF_NULL, texture, settings, encoded, problem, report );
        faces[ f ].Unlink();
        if ( !ok )
            break;
        IMAGE::CDdsFile face;
        CORE::CDynamicBufferAccess access( &encoded, false );
        ok = face.Load( access );
        if ( ok && 0 == f )
        {
            ok = cube.Create( face.GetFormat(), face.GetWidth(), face.GetHeight(), 1, face.GetMipCount(), 1, true );
            cube.SetAlphaMode( face.GetAlphaMode() );
        }
        ok = ok && face.GetFormat() == cube.GetFormat() && face.GetWidth() == cube.GetWidth() && face.GetMipCount() == cube.GetMipCount();
        for ( UInt32 level=0; ok && level<cube.GetMipCount(); ++level )
            memcpy( cube.GetLevelData( f, level ), face.GetLevelData( 0, level ), cube.GetLevelSize( level ) );
        if ( !ok )
            problem = CORE::CString( "the face " ) + CAssetTexture::GetFaceName( f ) + " does not fit the others";
    }
    if ( ok )
    {
        CORE::CDynamicBuffer bytes;
        CORE::CDynamicBufferAccess access( &bytes, false );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        vfs.CreateDir( CVfsPaths::FolderOf( target ) );
        ok = cube.Save( access ) && vfs.StoreAsFile( target, bytes, 0, true );
        if ( !ok )
            problem = "the file " + target + " cannot be written";
    }
    ledger.End( target, ok );
    if ( !ok && !problem.IsNULLOrEmpty() )
        report.AddError( m_reportSource, texture.m_name, "the cube texture cannot be written as " + settings.m_format + ": " + problem );
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CookBlocks( const IMAGE::TPixelMapPtr& picture, const IMAGE::CDdsFile* blocks, const CAssetTexture& texture, TReader reader, Float32 alphaCutoff, const CORE::CString& cookKey,
                            const CORE::CString& contentKey, const CORE::CString& stem, bool& isHandled, CORE::CString& name, CConversionReport& report )
{GUCEF_TRACE;

    CORE::CString format;
    const bool hasAlpha = !CTextureEncoder::IsOpaque( *picture );
    alphaCutoff = hasAlpha && READER_OPACITY == reader ? NormaliseCutoff( alphaCutoff ) : -1.0f;
    isHandled = CanCompress( texture.m_usage, reader, hasAlpha, format, report );
    if ( !isHandled )
        return false;
    if ( GUCEF_NULL != blocks )
    {
        const CORE::CString copyFormat = CTextureEncoder::GetCopyFormat( *blocks, GetEncodeSettings( texture, reader, alphaCutoff, format ), GetSideLimit( texture, blocks->GetWidth(), blocks->GetHeight() ), !hasAlpha );
        if ( !copyFormat.IsNULLOrEmpty() )
            format = copyFormat;
    }
    const CORE::CString extension = "." + CTextureEncoder::GetContainer( format, m_profile.m_container );
    const CORE::CString base = stem + GetSizeSuffix( texture, picture->GetWidthInPixels(), picture->GetHeightInPixels() ) + GetKindSuffix( texture, reader, alphaCutoff, hasAlpha, format );
    const CTextureEncodeSettings settings = GetEncodeSettings( texture, reader, alphaCutoff, format );
    const CORE::CString ownerKey = contentKey + "|" + settings.GetKeyText();

    // the kind tells apart what one source is encoded to. Two sources can still have names that are the same without the characters
    // that a file name cannot have: the later one gets a number
    CORE::CString outputName = base + extension;
    for ( UInt32 attempt=1; ; ++attempt )
    {
        TStringMap::const_iterator owner = m_owners.find( outputName.Lowercase() );
        if ( owner == m_owners.end() || (*owner).second == ownerKey )
            break;
        outputName = base + "_" + CORE::UInt32ToString( attempt ) + extension;
    }
    if ( !WriteBlocks( picture, blocks, texture, settings, contentKey, outputName, report ) )
        return false;
    if ( m_owners.find( outputName.Lowercase() ) == m_owners.end() )
        ++m_written;
    m_cooked[ cookKey ] = outputName;
    m_owners[ outputName.Lowercase() ] = ownerKey;
    m_blockFormats[ outputName ] = format;
    if ( settings.m_isNormalInAlpha )
        m_normalsInAlpha.insert( outputName );
    name = outputName;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::Cook( const CAssetTexture& texture, CORE::CString& name, CConversionReport& report, TReader reader, Float32 alphaCutoff )
{GUCEF_TRACE;

    if ( texture.IsCube() )
        return CookCube( texture, name, report, reader );
    if ( texture.m_sources.empty() || texture.m_sources[ 0 ].IsNULLOrEmpty() )
    {
        report.AddWarning( m_reportSource, texture.m_name, "the texture has no file: the material is cooked without it" );
        return false;
    }
    const CORE::CString source = CVfsPaths::Normalize( texture.m_sources[ 0 ] );
    // one source can serve as colour, as a normal map and as data
    const CORE::CString blockKey = source + "|" + CORE::UInt32ToString( (UInt32) reader ) + "|" + CORE::UInt32ToString( (UInt32) texture.m_usage ) + "|" +
                                   CORE::UInt32ToString( (UInt32) texture.GetColourSpace() ) + "|" + CORE::UInt32ToString( (UInt32) texture.m_wrapS ) + "|" + CORE::ToString( NormaliseCutoff( alphaCutoff ) ) + "|" + CORE::UInt32ToString( texture.m_maxSize );
    TStringMap::const_iterator done = m_cooked.find( blockKey );
    if ( done != m_cooked.end() )
    {
        name = (*done).second;
        return true;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.FileExists( source ) )
    {
        report.AddWarning( m_reportSource, texture.m_name, "the file " + source + " of the texture is not there: the material is cooked without it" );
        return false;
    }

    const CORE::CString extension = CVfsPaths::ExtensionOf( source );

    // floating point sources keep their values: EXR and Radiance pictures are cooked to DDS, light in the format of the profile and
    // the others as half floats, a half float DDS is copied as it is
    if ( "exr" == extension || "hdr" == extension )
    {
        UInt32 floatWidth = 0;
        UInt32 floatHeight = 0;
        if ( !CookFloatPicture( source, texture.m_name, name, floatWidth, floatHeight, report, TEXTUREUSAGE_HDR == texture.m_usage, TEXTUREUSAGE_HDR == texture.m_usage && m_profile.m_generateMips ) )
            return false;
        return true;
    }
    const bool halfFloatDds = "dds" == extension && IsHalfFloatDds( source );
    if ( !halfFloatDds && READER_PICTURE != reader )
    {
        IMAGE::TPixelMapPtr picture;
        if ( CTextureBaker::LoadPicture( source, picture ) && !picture.IsNULL() )
        {
            bool isHandled = false;
            IMAGE::CDdsFile blocks;
            const bool hasBlocks = LoadSourceBlocks( source, blocks );
            const bool ok = CookBlocks( picture, hasBlocks ? &blocks : GUCEF_NULL, texture, reader, alphaCutoff, blockKey, CContentHash::HashFile( source ),
                                        GetConvertedStem( source ), isHandled, name, report );
            if ( isHandled )
                return ok;
        }
    }

    // a picture is the same for every use of the same size
    CORE::CString sizeSuffix;
    IMAGE::TPixelMapPtr sized;
    if ( !halfFloatDds && MayChangeSize( texture ) && CTextureBaker::LoadPicture( source, sized ) && !sized.IsNULL() )
        sizeSuffix = GetSizeSuffix( texture, sized->GetWidthInPixels(), sized->GetHeightInPixels() );
    const CORE::CString pictureKey = source + sizeSuffix;
    done = m_cooked.find( pictureKey );
    if ( done != m_cooked.end() )
    {
        name = (*done).second;
        return true;
    }
    bool copyAsIs = halfFloatDds || "png" == extension || "jpg" == extension || "jpeg" == extension;
    // a file larger than the texture is cooked in is written resampled, as PNG
    if ( copyAsIs && !sized.IsNULL() && GetSideLimit( texture, sized->GetWidthInPixels(), sized->GetHeightInPixels() ) > 0 )
        copyAsIs = false;
    sized.Unlink();
    CORE::CString outputName = GetOutputName( source );
    if ( !copyAsIs )
        outputName = GetConvertedStem( source ) + sizeSuffix + ".png";

    // two sources can have names that are the same without the characters that a file name cannot have
    TStringMap::const_iterator owner = m_owners.find( outputName.Lowercase() );
    if ( owner != m_owners.end() && (*owner).second != pictureKey )
        outputName = CVfsPaths::WithoutExtension( outputName ) + "_" + extension + ( halfFloatDds ? ".dds" : ".png" );

    const CORE::CString target = ToVfsPath( outputName );
    bool ok = false;
    if ( copyAsIs )
    {
        CORE::CDynamicBuffer bytes;
        vfs.CreateDir( CVfsPaths::FolderOf( target ) );
        ok = vfs.LoadFile( bytes, source, "rb" ) && vfs.StoreAsFile( target, bytes, 0, true );
    }
    else
    {
        IMAGE::TPixelMapPtr picture;
        ok = CTextureBaker::LoadPicture( source, picture ) && !picture.IsNULL() && CTextureBaker::SavePng( target, *picture );
        if ( ok )
            report.AddInfo( m_reportSource, texture.m_name, "written as PNG from " + extension );
    }
    if ( !ok )
    {
        report.AddError( m_reportSource, texture.m_name, "the texture " + source + " cannot be written to " + target );
        return false;
    }
    if ( halfFloatDds )
        report.AddInfo( m_reportSource, texture.m_name, "half float texture copied as it is: the values are not resampled or clamped" );
    else
        FitToProfile( target, texture, reader, report );

    ++m_written;
    m_cooked[ pictureKey ] = outputName;
    m_owners[ outputName.Lowercase() ] = pictureKey;
    name = outputName;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CTextureCooker::GetCubeFaceSuffix( UInt32 face )
{GUCEF_TRACE;

    static const char* const suffixes[ CAssetTexture::CubeFaceCount ] = { "_rt", "_lf", "_up", "_dn", "_fr", "_bk" };
    return face < CAssetTexture::CubeFaceCount ? suffixes[ face ] : "";
}

/*-------------------------------------------------------------------------*/

/** What tells the name of a cube with all faces in one file from the base name of six files */
static const char* const OneFileCubeEnd = ".cube.dds";

/** Whether the name of a cube texture is that of one file with all faces */
static bool
IsOneFileCube( const CORE::CString& name )
{GUCEF_TRACE;

    return "dds" == CVfsPaths::ExtensionOf( name ).Lowercase() && "cube" == CVfsPaths::ExtensionOf( CVfsPaths::WithoutExtension( name ) ).Lowercase();
}

/*-------------------------------------------------------------------------*/

void
CTextureCooker::GetCubeFaceNames( const CORE::CString& name, CORE::CString::StringVector& faces )
{GUCEF_TRACE;

    faces.clear();
    if ( IsOneFileCube( name ) )
    {
        faces.push_back( name );
        return;
    }
    const CORE::CString base = CVfsPaths::WithoutExtension( name );
    const CORE::CString extension = CVfsPaths::ExtensionOf( name );
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
        faces.push_back( base + GetCubeFaceSuffix( f ) + ( extension.IsNULLOrEmpty() ? CORE::CString::Empty : "." + extension ) );
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CookCube( const CAssetTexture& texture, CORE::CString& name, CConversionReport& report, TReader reader )
{GUCEF_TRACE;

    if ( !texture.IsCube() )
    {
        report.AddWarning( m_reportSource, texture.m_name, "the cube texture does not list its six faces: the material is cooked without it" );
        return false;
    }

    CORE::CString key = "<cube>" + CORE::UInt32ToString( (UInt32) reader ) + CORE::UInt32ToString( (UInt32) texture.m_usage );
    CORE::CString::StringVector sources;
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
    {
        sources.push_back( CVfsPaths::Normalize( texture.m_faceFiles[ f ] ) );
        key += "|" + sources[ f ];
    }
    TStringMap::const_iterator done = m_cooked.find( key );
    if ( done != m_cooked.end() )
    {
        name = (*done).second;
        return true;
    }

    bool isFloatCube = true;
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount && isFloatCube; ++f )
        isFloatCube = "exr" == CVfsPaths::ExtensionOf( sources[ f ] ).Lowercase() || "hdr" == CVfsPaths::ExtensionOf( sources[ f ] ).Lowercase();
    if ( isFloatCube )
        return CookFloatCube( texture, sources, key, name, report );

    // every face is a picture and the six are squares of one size
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    GUCEF::vector< IMAGE::TPixelMapPtr > pictures( CAssetTexture::CubeFaceCount );
    UInt32 size = 0;
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
    {
        if ( sources[ f ].IsNULLOrEmpty() || !vfs.FileExists( sources[ f ] ) )
        {
            report.AddWarning( m_reportSource, texture.m_name, CORE::CString( "the face " ) + CAssetTexture::GetFaceName( f ) + " of the cube texture is not there (" + sources[ f ] + "): the material is cooked without it" );
            return false;
        }
        if ( !CTextureBaker::LoadPicture( sources[ f ], pictures[ f ] ) || pictures[ f ].IsNULL() )
        {
            report.AddError( m_reportSource, texture.m_name, CORE::CString( "the face " ) + CAssetTexture::GetFaceName( f ) + " of the cube texture cannot be read" );
            return false;
        }
        const UInt32 width = pictures[ f ]->GetWidthInPixels();
        if ( 0 == width || width != pictures[ f ]->GetHeightInPixels() || ( f > 0 && width != size ) )
        {
            report.AddError( m_reportSource, texture.m_name, "the faces of the cube texture are not squares of one size" );
            return false;
        }
        size = width;
    }

    bool hasAlpha = false;
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount && !hasAlpha && READER_PICTURE != reader; ++f )
        hasAlpha = !CTextureEncoder::IsOpaque( *pictures[ f ] );
    CORE::CString format;
    const bool isCompressed = CanCompress( texture.m_usage, reader, hasAlpha, format, report ) && ( m_hasCompressedFaceFiles || "dds" == CTextureEncoder::GetContainer( format, m_profile.m_container ) );
    // blocks that are copied: only when all faces have the same format
    GUCEF::vector< IMAGE::CDdsFile > blocks;
    CORE::CString copyFormat;
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount && isCompressed; ++f )
    {
        IMAGE::CDdsFile face;
        CORE::CString faceFormat;
        if ( LoadSourceBlocks( sources[ f ], face ) )
            faceFormat = CTextureEncoder::GetCopyFormat( face, GetEncodeSettings( texture, reader, -1.0f, format ), GetSideLimit( texture, face.GetWidth(), face.GetHeight() ), !hasAlpha );
        if ( faceFormat.IsNULLOrEmpty() || ( f > 0 && faceFormat != copyFormat ) )
        {
            blocks.clear();
            break;
        }
        copyFormat = faceFormat;
        blocks.push_back( face );
    }
    if ( !blocks.empty() )
        format = copyFormat;
    CORE::CString extension = isCompressed ? "." + CTextureEncoder::GetContainer( format, m_profile.m_container ) : CORE::CString( ".png" );
    // a DDS file has all faces, which is one read instead of six
    const bool isOneFile = ".dds" == extension;
    if ( isOneFile )
        extension = OneFileCubeEnd;

    // the base name: the folder of the first face and the name of the texture; another cube that has the name gets a number
    const CORE::CString folder = CVfsPaths::FolderOf( GetOutputName( sources[ 0 ] ) );
    CORE::CString stem = CCookedFileNames::Sanitize( texture.m_name, "cube" );
    if ( !isOneFile && IsOneFileCube( stem + ".dds" ) )
        stem += "_";
    CORE::CString baseName;
    CORE::CString::StringVector faceNames;
    for ( UInt32 attempt=0; ; ++attempt )
    {
        baseName = CVfsPaths::Join( folder, stem + ( 0 == attempt ? CORE::CString::Empty : "_" + CORE::UInt32ToString( attempt ) ) + extension );
        GetCubeFaceNames( baseName, faceNames );
        bool taken = false;
        for ( size_t f=0; f<faceNames.size() && !taken; ++f )
        {
            TStringMap::const_iterator owner = m_owners.find( faceNames[ f ].Lowercase() );
            taken = owner != m_owners.end() && (*owner).second != key;
        }
        if ( !taken )
            break;
    }

    if ( isOneFile )
    {
        CORE::CString contentKey;
        for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
            contentKey += CContentHash::HashFile( sources[ f ] ) + "|";
        if ( !WriteCubeBlocks( pictures, blocks, texture, GetEncodeSettings( texture, reader, -1.0f, format ), contentKey, baseName, report ) )
            return false;
        m_owners[ baseName.Lowercase() ] = key;
        ++m_written;
    }
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount && !isOneFile; ++f )
    {
        if ( isCompressed )
        {
            if ( !WriteBlocks( pictures[ f ], blocks.empty() ? GUCEF_NULL : &blocks[ f ], texture, GetEncodeSettings( texture, reader, -1.0f, format ), CContentHash::HashFile( sources[ f ] ), faceNames[ f ], report ) )
                return false;
            m_blockFormats[ faceNames[ f ] ] = format;
            m_owners[ faceNames[ f ].Lowercase() ] = key;
            ++m_written;
            continue;
        }
        const CORE::CString target = ToVfsPath( faceNames[ f ] );
        vfs.CreateDir( CVfsPaths::FolderOf( target ) );
        if ( !CTextureBaker::SavePng( target, *pictures[ f ] ) )
        {
            report.AddError( m_reportSource, texture.m_name, "the face " + sources[ f ] + " of the cube texture cannot be written to " + target );
            return false;
        }
        FitToProfile( target, texture, reader, report );
        m_owners[ faceNames[ f ].Lowercase() ] = key;
        ++m_written;
    }
    if ( isCompressed )
        m_blockFormats[ baseName ] = format;
    m_cooked[ key ] = baseName;
    name = baseName;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CookFloatCube( const CAssetTexture& texture, const CORE::CString::StringVector& sources, const CORE::CString& key, CORE::CString& name, CConversionReport& report )
{GUCEF_TRACE;

    CheckLightFormat( report );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    GUCEF::vector< GUCEF::vector< Float32 > > faces( CAssetTexture::CubeFaceCount );
    UInt32 size = 0;
    CORE::CString format;
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
    {
        const CORE::CString face = CORE::CString( "the face " ) + CAssetTexture::GetFaceName( f ) + " of the cube texture ";
        if ( !vfs.FileExists( sources[ f ] ) )
        {
            report.AddWarning( m_reportSource, texture.m_name, face + "is not there (" + sources[ f ] + "): the material is cooked without it" );
            return false;
        }
        UInt32 width = 0, height = 0;
        CORE::CString problem;
        if ( !LoadFloatPicture( sources[ f ], width, height, faces[ f ], problem ) )
        {
            report.AddError( m_reportSource, texture.m_name, face + "cannot be read: " + problem );
            return false;
        }
        if ( width != height || ( f > 0 && width != size ) )
        {
            report.AddError( m_reportSource, texture.m_name, "the faces of the cube texture are not squares of one size" );
            return false;
        }
        size = width;
        format = CombineLightFormats( format, GetLightFormat( m_profile, faces[ f ], width, height ) );
    }

    UInt32 fittedSize = size;
    while ( fittedSize > 1 && fittedSize > CTextureSizeRule::FitSide( size, texture.m_maxSize, m_profile ) )
        fittedSize /= 2;
    if ( "BC6H" == format && 0 != fittedSize % 4 )
        format = "RGBA16F";
    IMAGE::CDdsFile dds;
    if ( !dds.Create( GetLightDdsFormat( format ), fittedSize, fittedSize, 1, m_profile.m_generateMips ? 0 : 1, 1, true ) )
    {
        report.AddError( m_reportSource, texture.m_name, "a cube texture of " + CORE::UInt32ToString( fittedSize ) + " texels cannot be made" );
        return false;
    }
    UInt32 limited = 0;
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
    {
        UInt32 width = size, height = size;
        while ( width > fittedSize )
            HalveFloatPicture( faces[ f ], width, height );
        for ( UInt32 level=0; level<dds.GetMipCount(); ++level )
        {
            if ( level > 0 )
                HalveFloatPicture( faces[ f ], width, height );
            UInt32 levelLimited = 0;
            if ( !StoreLight( faces[ f ], width, height, format, m_profile.m_textureQuality, dds.GetLevelData( f, level ), dds.GetLevelSize( level ), levelLimited ) )
            {
                report.AddError( m_reportSource, texture.m_name, "the cube texture cannot be written as " + format );
                return false;
            }
            limited += 0 == level ? levelLimited : 0;
        }
        GUCEF::vector< Float32 >().swap( faces[ f ] );
    }
    dds.SetAlphaMode( "RGBA16F" != format ? IMAGE::CDdsFile::ALPHAMODE_OPAQUE : IMAGE::CDdsFile::ALPHAMODE_STRAIGHT );

    // the folder of the first face and the name of the texture; another cube that has the name gets a number
    const CORE::CString folder = CVfsPaths::FolderOf( GetOutputName( sources[ 0 ] ) );
    const CORE::CString stem = CCookedFileNames::Sanitize( texture.m_name, "cube" );
    CORE::CString outputName;
    for ( UInt32 attempt=0; ; ++attempt )
    {
        outputName = CVfsPaths::Join( folder, stem + ( 0 == attempt ? CORE::CString::Empty : "_" + CORE::UInt32ToString( attempt ) ) + OneFileCubeEnd );
        TStringMap::const_iterator owner = m_owners.find( outputName.Lowercase() );
        if ( owner == m_owners.end() || (*owner).second == key )
            break;
    }
    const CORE::CString target = ToVfsPath( outputName );
    CORE::CDynamicBuffer bytes;
    CORE::CDynamicBufferAccess access( &bytes, false );
    vfs.CreateDir( CVfsPaths::FolderOf( target ) );
    if ( !dds.Save( access ) || !vfs.StoreAsFile( target, bytes, 0, true ) )
    {
        report.AddError( m_reportSource, texture.m_name, "the cube texture cannot be written to " + target );
        return false;
    }
    if ( limited > 0 )
        report.AddApproximation( m_reportSource, texture.m_name, CORE::UInt32ToString( limited ) + " value(s) are beyond the range of " + format + " and are limited to it" );
    report.AddInfo( m_reportSource, texture.m_name, "written as one DDS cube of " + format );
    ++m_written;
    m_cooked[ key ] = outputName;
    m_owners[ outputName.Lowercase() ] = key;
    name = outputName;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::HasOpaqueAlpha( const CAssetTexture& texture )
{GUCEF_TRACE;

    if ( texture.m_sources.empty() || texture.m_sources[ 0 ].IsNULLOrEmpty() )
        return false;
    const CORE::CString source = CVfsPaths::Normalize( texture.m_sources[ 0 ] );
    GUCEF::map< CORE::CString, bool >::const_iterator known = m_opaqueAlpha.find( source );
    if ( known != m_opaqueAlpha.end() )
        return (*known).second;
    bool opaque = false;
    IMAGE::TPixelMapPtr picture;
    if ( CTextureBaker::LoadPicture( source, picture ) && !picture.IsNULL() )
    {
        opaque = CTextureEncoder::IsOpaque( *picture );
    }
    m_opaqueAlpha[ source ] = opaque;
    return opaque;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::IsFlatChannel( const CAssetTexture& texture, UInt32 channel, Float32& value )
{GUCEF_TRACE;

    static const Int32 FlatRange = 4;
    if ( channel > 3 || texture.m_sources.empty() || texture.m_sources[ 0 ].IsNULLOrEmpty() )
        return false;
    const CORE::CString source = CVfsPaths::Normalize( texture.m_sources[ 0 ] );
    GUCEF::map< CORE::CString, GUCEF::vector< Float32 > >::iterator known = m_flatChannels.find( source );
    if ( known == m_flatChannels.end() )
    {
        GUCEF::vector< Float32 > values( 4, -1.0f );
        IMAGE::TPixelMapPtr picture;
        if ( CTextureBaker::LoadPicture( source, picture ) && !picture.IsNULL() )
        {
            IMAGE::CPixelMap rgba( *picture );
            if ( rgba.ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) && rgba.GetPixelCount() > 0 )
            {
                const UInt8* pixels = static_cast< const UInt8* >( rgba.GetDataPtr() );
                const size_t count = (size_t) rgba.GetPixelCount();
                for ( UInt32 c=0; c<4; ++c )
                {
                    Int32 least = 255;
                    Int32 most = 0;
                    for ( size_t p=0; p<count && most - least <= FlatRange; ++p )
                    {
                        const Int32 texel = pixels[ p * 4 + c ];
                        least = texel < least ? texel : least;
                        most = texel > most ? texel : most;
                    }
                    if ( most - least <= FlatRange )
                        values[ c ] = (Float32) ( least + most ) / 510.0f;
                }
            }
        }
        known = m_flatChannels.insert( std::pair< const CORE::CString, GUCEF::vector< Float32 > >( source, values ) ).first;
    }
    if ( (*known).second[ channel ] < 0.0f )
        return false;
    value = (*known).second[ channel ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CookSoftDot( CORE::CString& name, CConversionReport& report )
{GUCEF_TRACE;

    static const char* const SoftDotKey = "<generated soft dot>";
    TStringMap::const_iterator done = m_cooked.find( SoftDotKey );
    if ( done != m_cooked.end() )
    {
        name = (*done).second;
        return true;
    }
    const UInt32 size = 64;
    GUCEF::vector< UInt8 > pixels( size * size * 4 );
    for ( UInt32 y=0; y<size; ++y )
        for ( UInt32 x=0; x<size; ++x )
        {
            const Float32 dx = ( (Float32) x + 0.5f ) / (Float32) size * 2.0f - 1.0f;
            const Float32 dy = ( (Float32) y + 0.5f ) / (Float32) size * 2.0f - 1.0f;
            Float32 falloff = 1.0f - ( dx * dx + dy * dy );
            falloff = falloff < 0.0f ? 0.0f : falloff * falloff;
            const UInt8 value = (UInt8) ( falloff * 255.0f + 0.5f );
            UInt8* pixel = &pixels[ ( y * size + x ) * 4 ];
            pixel[ 0 ] = pixel[ 1 ] = pixel[ 2 ] = 255;     // the shape is in the opacity only
            pixel[ 3 ] = value;
        }
    const IMAGE::CPixelMap picture( &pixels[ 0 ], size, size, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
    const CORE::CString outputName = CVfsPaths::Join( m_resourcePath, "textures/gucef_soft_dot.png" );
    const CORE::CString target = ToVfsPath( outputName );
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( CVfsPaths::FolderOf( target ) );
    if ( !CTextureBaker::SavePng( target, picture ) )
    {
        report.AddWarning( m_reportSource, outputName, "the generated soft dot cannot be written to " + target );
        return false;
    }
    ++m_written;
    m_cooked[ SoftDotKey ] = outputName;
    m_owners[ outputName.Lowercase() ] = SoftDotKey;
    name = outputName;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::LoadFloatPicture( const CORE::CString& vfsPath, UInt32& width, UInt32& height, GUCEF::vector< Float32 >& rgba, CORE::CString& problem )
{GUCEF_TRACE;

    VFS::TBasicVfsResourcePtr resource = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( vfsPath, "rb", false );
    if ( resource.IsNULL() || resource->GetAccess().IsNULL() )
    {
        problem = "the file cannot be opened";
        return false;
    }
    IMAGE::CImage image;
    if ( !image.Load( *resource->GetAccess(), CVfsPaths::ExtensionOf( vfsPath ).Lowercase(), true, false ) || !image.HasFrames() )
    {
        problem = "no image codec reads the file (not loaded, or a variant it does not support)";
        return false;
    }
    IMAGE::TPixelMapPtr pixels = image.GetPixelMap( 0, 0 );
    if ( pixels.IsNULL() || pixels->GetWidthInPixels() == 0 || pixels->GetHeightInPixels() == 0 )
    {
        problem = "the decoded image has no pixels";
        return false;
    }
    const IMAGE::TPixelStorageFormat storage = pixels->GetPixelStorageFormat();
    if ( GUCEF::DATATYPE_LE_FLOAT32 != pixels->GetPixelComponentDataType() ||
         ( IMAGE::PSF_RGB != storage && IMAGE::PSF_RGBA != storage && IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE != storage ) )
    {
        problem = "the picture has no floating point channels in the order red green blue (alpha)";
        return false;
    }
    width = pixels->GetWidthInPixels();
    height = pixels->GetHeightInPixels();
    const UInt32 channels = pixels->GetNumberOfChannelsPerPixel();
    const UInt32 count = pixels->GetPixelCount();
    const Float32* source = static_cast< const Float32* >( pixels->GetDataPtr() );
    rgba.resize( (size_t) count * 4 );
    for ( UInt32 p=0; p<count; ++p )
    {
        const Float32* in = source + (size_t) p * channels;
        Float32* out = &rgba[ (size_t) p * 4 ];
        out[ 0 ] = in[ 0 ];
        out[ 1 ] = channels >= 3 ? in[ 1 ] : in[ 0 ];
        out[ 2 ] = channels >= 3 ? in[ 2 ] : in[ 0 ];
        out[ 3 ] = 4 == channels ? in[ 3 ] : 1.0f;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTextureCooker::GetLightFormat( const CCookProfile& profile, const GUCEF::vector< Float32 >& rgba, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    const CORE::CString& format = profile.GetTextureFormat( TEXTUREUSAGE_HDR );
    const bool isBlockFormat = "BC6H" == format;
    if ( "R11G11B10F" != format && ( !isBlockFormat || 0 != width % 4 || 0 != height % 4 || !CTextureEncoder::IsAvailable( format ) ) )
        return "RGBA16F";
    for ( size_t i=0; i<rgba.size(); ++i )
        if ( 3 == i % 4 ? 1.0f != rgba[ i ] : rgba[ i ] < 0.0f )
            return "RGBA16F";
    return format;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTextureCooker::CombineLightFormats( const CORE::CString& first, const CORE::CString& second )
{GUCEF_TRACE;

    if ( first.IsNULLOrEmpty() || first == second )
        return second;
    return second.IsNULLOrEmpty() ? first : CORE::CString( "RGBA16F" );
}

/*-------------------------------------------------------------------------*/

IMAGE::CDdsFile::TFormat
CTextureCooker::GetLightDdsFormat( const CORE::CString& format )
{GUCEF_TRACE;

    if ( "BC6H" == format )
        return IMAGE::CDdsFile::FORMAT_BC6H;
    return "R11G11B10F" == format ? IMAGE::CDdsFile::FORMAT_R11G11B10F : IMAGE::CDdsFile::FORMAT_RGBA16F;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::StoreLight( const GUCEF::vector< Float32 >& rgba, UInt32 width, UInt32 height, const CORE::CString& format, Float32 quality, void* target, UInt64 targetSize, UInt32& limited )
{GUCEF_TRACE;

    const UInt64 texelCount = (UInt64) width * height;
    if ( GUCEF_NULL == target || 0 == texelCount || rgba.size() != texelCount * 4 )
        return false;
    if ( "BC6H" == format )
    {
        IMAGE::CImageCompressor* compressor = IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( format );
        if ( GUCEF_NULL == compressor )
            return false;
        for ( size_t i=0; i<rgba.size(); ++i )
            limited += 3 != i % 4 && rgba[ i ] > 65504.0f ? 1 : 0;
        const IMAGE::CPixelMap level( &rgba[ 0 ], width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_LE_FLOAT32 );
        CORE::CDynamicBuffer blocks;
        if ( !compressor->Compress( level, format, quality, IMAGE::COLOURSPACE_LINEAR, blocks, GUCEF_NULL ) || blocks.GetDataSize() != targetSize )
            return false;
        memcpy( target, blocks.GetConstBufferPtr(), blocks.GetDataSize() );
        return true;
    }
    const bool isPacked = "R11G11B10F" == format;
    if ( targetSize != texelCount * ( isPacked ? 4 : 8 ) )
        return false;
    if ( isPacked )
    {
        UInt32* words = static_cast< UInt32* >( target );
        for ( size_t i=0; i+3<rgba.size(); i+=4 )
        {
            limited += ( rgba[ i ] > 65024.0f ? 1 : 0 ) + ( rgba[ i + 1 ] > 65024.0f ? 1 : 0 ) + ( rgba[ i + 2 ] > 64512.0f ? 1 : 0 );
            words[ i / 4 ] = MATH::PackR11G11B10Float< Float32 >( &rgba[ i ] );
        }
        return true;
    }
    UInt16* texels = static_cast< UInt16* >( target );
    for ( size_t i=0; i<rgba.size(); ++i )
    {
        Float32 v = rgba[ i ];
        if ( v != v )
            v = 0.0f;
        else
        if ( v > 65504.0f || v < -65504.0f )
        {
            v = v > 0.0f ? 65504.0f : -65504.0f;
            ++limited;
        }
        texels[ i ] = MATH::CFloat16::FromFloat32( v ).GetBits();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTextureCooker::HalveFloatPicture( GUCEF::vector< Float32 >& rgba, UInt32& width, UInt32& height )
{GUCEF_TRACE;

    const UInt32 halfWidth = width > 1 ? width / 2 : 1;
    const UInt32 halfHeight = height > 1 ? height / 2 : 1;
    GUCEF::vector< Float32 > half( (size_t) halfWidth * halfHeight * 4 );
    for ( UInt32 y=0; y<halfHeight; ++y )
        for ( UInt32 x=0; x<halfWidth; ++x )
        {
            // an odd size gives texels that cover a part of a texel: those count for that part
            const Float32 left = (Float32) x * width / halfWidth, right = (Float32) ( x + 1 ) * width / halfWidth;
            const Float32 top = (Float32) y * height / halfHeight, bottom = (Float32) ( y + 1 ) * height / halfHeight;
            Float32 sum[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            Float32 total = 0.0f;
            for ( UInt32 v=(UInt32) top; v<height && (Float32) v < bottom; ++v )
                for ( UInt32 u=(UInt32) left; u<width && (Float32) u < right; ++u )
                {
                    const Float32 weight = ( std::min( right, (Float32) ( u + 1 ) ) - std::max( left, (Float32) u ) ) * ( std::min( bottom, (Float32) ( v + 1 ) ) - std::max( top, (Float32) v ) );
                    const Float32* texel = &rgba[ ( (size_t) v * width + u ) * 4 ];
                    for ( UInt32 c=0; c<4; ++c )
                        sum[ c ] += texel[ c ] * weight;
                    total += weight;
                }
            for ( UInt32 c=0; c<4; ++c )
                half[ ( (size_t) y * halfWidth + x ) * 4 + c ] = sum[ c ] / total;
        }
    rgba.swap( half );
    width = halfWidth;
    height = halfHeight;
}

/*-------------------------------------------------------------------------*/

void
CTextureCooker::CheckLightFormat( CConversionReport& report )
{GUCEF_TRACE;

    const CORE::CString& format = m_profile.GetTextureFormat( TEXTUREUSAGE_HDR );
    if ( "BC6H" == format )
    {
        if ( !CTextureEncoder::IsAvailable( format ) )
            ReportMissingFormat( format, "RGBA16F", report );
        return;
    }
    if ( "R11G11B10F" != format && "RGBA16F" != format && !format.Equals( "png", false ) && m_missingFormats.insert( format ).second )
        report.AddWarning( m_reportSource, m_profile.m_name, "the profile " + m_profile.m_name + " asks for " + format + " for light, which is not one of BC6H, R11G11B10F and RGBA16F: light is written as RGBA16F" );
}

/*-------------------------------------------------------------------------*/

const CCookProfile&
CTextureCooker::GetProfile( void ) const
{GUCEF_TRACE;

    return m_profile;
}
/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CookFloatPicture( const CORE::CString& source, const CORE::CString& label, CORE::CString& name, UInt32& width, UInt32& height, CConversionReport& report, bool isLight, bool withMips )
{GUCEF_TRACE;

    const CORE::CString path = CVfsPaths::Normalize( source );
    const CORE::CString key = path + ( isLight ? "|light" : "|float" ) + ( withMips ? "|mips" : "" );
    TStringMap::const_iterator done = m_cooked.find( key );
    TSizeMap::const_iterator size = m_floatSizes.find( key );
    if ( done != m_cooked.end() && size != m_floatSizes.end() )
    {
        name = (*done).second;
        width = (*size).second.first;
        height = (*size).second.second;
        return true;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.FileExists( path ) )
    {
        report.AddWarning( m_reportSource, label, "the file " + path + " is not there" );
        return false;
    }
    CORE::CString problem;
    GUCEF::vector< Float32 > rgba;
    if ( !LoadFloatPicture( path, width, height, rgba, problem ) )
    {
        report.AddError( m_reportSource, label, "the picture " + path + " cannot be read with floating point channels: " + problem );
        return false;
    }

    if ( isLight )
        CheckLightFormat( report );
    const CORE::CString format = isLight ? GetLightFormat( m_profile, rgba, width, height ) : CORE::CString( "RGBA16F" );
    IMAGE::CDdsFile dds;
    if ( !dds.Create( GetLightDdsFormat( format ), width, height, 1, withMips ? 0 : 1, 1, false ) )
    {
        report.AddError( m_reportSource, label, "the picture " + path + " of " + CORE::UInt32ToString( width ) + "x" + CORE::UInt32ToString( height ) + " cannot be made into a texture" );
        return false;
    }
    UInt32 limited = 0;
    UInt32 levelWidth = width, levelHeight = height;
    for ( UInt32 level=0; level<dds.GetMipCount(); ++level )
    {
        if ( level > 0 )
            HalveFloatPicture( rgba, levelWidth, levelHeight );
        UInt32 levelLimited = 0;
        if ( !StoreLight( rgba, levelWidth, levelHeight, format, m_profile.m_textureQuality, dds.GetLevelData( 0, level ), dds.GetLevelSize( level ), levelLimited ) )
        {
            report.AddError( m_reportSource, label, "the picture " + path + " cannot be written as " + format );
            return false;
        }
        limited += 0 == level ? levelLimited : 0;
    }
    dds.SetAlphaMode( "RGBA16F" != format ? IMAGE::CDdsFile::ALPHAMODE_OPAQUE : IMAGE::CDdsFile::ALPHAMODE_STRAIGHT );
    CORE::CDynamicBuffer bytes;
    CORE::CDynamicBufferAccess access( &bytes, false );
    const CORE::CString target0 = GetConvertedStem( path ) + ".dds";
    CORE::CString outputName = target0;
    TStringMap::const_iterator owner = m_owners.find( outputName.Lowercase() );
    if ( owner != m_owners.end() && (*owner).second != key )
        outputName = CVfsPaths::WithoutExtension( target0 ) + "_" + CVfsPaths::ExtensionOf( path ) + ".dds";
    const CORE::CString target = ToVfsPath( outputName );
    vfs.CreateDir( CVfsPaths::FolderOf( target ) );
    if ( !dds.Save( access ) || !vfs.StoreAsFile( target, bytes, 0, true ) )
    {
        report.AddError( m_reportSource, label, "the texture " + path + " cannot be written to " + target );
        return false;
    }
    if ( limited > 0 )
        report.AddApproximation( m_reportSource, label, CORE::UInt32ToString( limited ) + " value(s) of " + path + " are beyond the range of a half float: limited to " + ( "R11G11B10F" == format ? "65024 (red, green) and 64512 (blue)" : "65504" ) );
    report.AddInfo( m_reportSource, label, CORE::CString( "written as DDS of " ) + ( "BC6H" == format ? "BC6H blocks" : ( "R11G11B10F" == format ? "R11G11B10 floats" : "half floats" ) ) + " from " + CVfsPaths::ExtensionOf( path ) );
    ++m_written;
    m_cooked[ key ] = outputName;
    m_owners[ outputName.Lowercase() ] = key;
    m_floatSizes[ key ] = std::pair< UInt32, UInt32 >( width, height );
    name = outputName;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CookDerived( const CAssetTexture& derived, CORE::CString& name, CConversionReport& report, TReader reader, Float32 alphaCutoff )
{GUCEF_TRACE;

    if ( !SelectBlockFormat( derived.m_usage, reader, true ).IsNULLOrEmpty() )
    {
        IMAGE::TPixelMapPtr picture;
        CORE::CString bakedName;
        CORE::CString problem;
        if ( !CTextureBaker::BakePicture( derived, picture, bakedName, problem ) || picture.IsNULL() )
        {
            report.AddError( m_reportSource, derived.m_name, problem );
            report.AddWarning( m_reportSource, derived.m_name, "the derived texture cannot be made" );
            return false;
        }
        const CORE::CString stem = CVfsPaths::Join( m_resourcePath, "textures/derived/" + bakedName );
        const CORE::CString key = "<derived>" + stem + "|" + CORE::UInt32ToString( (UInt32) reader ) + "|" + CORE::UInt32ToString( (UInt32) derived.m_usage ) + "|" +
                                  CORE::UInt32ToString( (UInt32) derived.GetColourSpace() ) + "|" + CORE::UInt32ToString( (UInt32) derived.m_wrapS ) + "|" + CORE::ToString( NormaliseCutoff( alphaCutoff ) ) + "|" + CORE::UInt32ToString( derived.m_maxSize );
        TStringMap::const_iterator known = m_cooked.find( key );
        if ( known != m_cooked.end() )
        {
            name = (*known).second;
            return true;
        }
        bool isHandled = false;
        const bool ok = CookBlocks( picture, GUCEF_NULL, derived, reader, alphaCutoff, key, bakedName, stem, isHandled, name, report );
        if ( isHandled )
            return ok;
    }

    if ( derived.m_maxSize > 0 )
    {
        // a picture that is smaller than the profile asks for: the output can have the texture in another size as well
        IMAGE::TPixelMapPtr picture;
        CORE::CString bakedName;
        CORE::CString problem;
        const bool isBaked = CTextureBaker::BakePicture( derived, picture, bakedName, problem ) && !picture.IsNULL();
        const CORE::CString sizeSuffix = isBaked ? GetSizeSuffix( derived, picture->GetWidthInPixels(), picture->GetHeightInPixels() ) : CORE::CString::Empty;
        if ( !sizeSuffix.IsNULLOrEmpty() )
        {
            const CORE::CString outputName = CVfsPaths::Join( m_resourcePath, "textures/derived/" + bakedName ) + sizeSuffix + ".png";
            const CORE::CString target = ToVfsPath( outputName );
            if ( m_cooked.find( target ) == m_cooked.end() )
            {
                VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( CVfsPaths::FolderOf( target ) );
                if ( !FitPicture( picture, derived, GetContent( derived, reader ), READER_OPACITY == reader, report ) || !CTextureBaker::SavePng( target, *picture ) )
                {
                    report.AddError( m_reportSource, derived.m_name, "the derived texture cannot be written to " + target );
                    return false;
                }
                m_cooked[ target ] = outputName;
                m_owners[ outputName.Lowercase() ] = target;
                ++m_written;
            }
            name = outputName;
            return true;
        }
    }

    CAssetTexture baked( derived );
    baked.m_bakedPath.Clear();
    if ( !m_baker.Bake( baked, report ) || baked.m_missing || baked.m_bakedPath.IsNULLOrEmpty() )
    {
        report.AddWarning( m_reportSource, derived.m_name, "the derived texture cannot be made" );
        return false;
    }
    const CORE::CString path = CVfsPaths::Normalize( baked.m_bakedPath );
    CORE::CString relative;
    if ( !ToResourceName( path, relative ) )
        return false;
    TStringMap::const_iterator done = m_cooked.find( path );
    if ( done == m_cooked.end() )
    {
        FitToProfile( path, baked, reader, report );
        m_cooked[ path ] = relative;
        m_owners[ relative.Lowercase() ] = path;
        ++m_written;
    }
    name = relative;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CookRoughness( const CAssetTexture& surface, const Float32* flatValues, UInt32 roughnessChannel, const CAssetTexture& normals, Float32 normalScale,
                               TReader reader, CORE::CString& name, CConversionReport& report )
{GUCEF_TRACE;

    const bool isFlat = surface.m_sources.empty();
    if ( roughnessChannel > 3 || normals.IsCube() || normals.m_sources.empty() || normals.m_sources[ 0 ].IsNULLOrEmpty() || ( isFlat && GUCEF_NULL == flatValues ) )
        return false;
    const CORE::CString normalSource = CVfsPaths::Normalize( normals.m_sources[ 0 ] );
    CORE::CString chain = surface.GetChainKeyText() + "|" + CORE::UInt32ToString( roughnessChannel ) + "|" + CORE::ToString( normalScale );
    for ( UInt32 v=0; v<4 && isFlat; ++v )
        chain += "|" + CORE::ToString( flatValues[ v ] );
    CORE::CString key = "<roughness>" + normalSource + "|" + chain + "|" + CORE::UInt32ToString( (UInt32) reader ) + "|" + CORE::UInt32ToString( (UInt32) surface.m_usage ) + "|" + CORE::UInt32ToString( (UInt32) surface.m_wrapS ) +
                        "|" + CORE::UInt32ToString( surface.m_maxSize ) + "|" + CORE::UInt32ToString( normals.m_maxSize );
    for ( size_t s=0; s<surface.m_sources.size(); ++s )
        key += "|" + CVfsPaths::Normalize( surface.m_sources[ s ] );
    TStringMap::const_iterator known = m_cooked.find( key );
    if ( known != m_cooked.end() )
    {
        name = (*known).second;
        return true;
    }
    if ( m_withoutRelief.end() != m_withoutRelief.find( key ) )
        return false;
    m_withoutRelief.insert( key );      // until the texture is there

    IMAGE::TPixelMapPtr picture;
    IMAGE::TPixelMapPtr relief;
    CORE::CString problem;
    CORE::CString contentKey = CContentHash::HashFile( normalSource );
    if ( contentKey.IsNULLOrEmpty() || !CTextureBaker::LoadPicture( normalSource, relief ) || relief.IsNULL() )
        return false;
    if ( isFlat )
    {
        contentKey += "|flat|" + chain;
        picture = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( flatValues, 1, 1, IMAGE::PSF_RGBA, GUCEF::DATATYPE_LE_FLOAT32 ) );
    }
    else
    {
        CORE::CString bakedName;
        if ( !CTextureBaker::BakePicture( surface, picture, bakedName, problem ) || picture.IsNULL() )
            return false;
        contentKey += "|" + bakedName + "|" + chain;
    }

    const bool hasAlpha = !isFlat && !CTextureEncoder::IsOpaque( *picture );
    CORE::CString format;
    const bool isCompressed = CanCompress( surface.m_usage, reader, hasAlpha, format, report );
    CTextureEncodeSettings settings = GetEncodeSettings( surface, reader, -1.0f, format );
    settings.m_generateMips = isCompressed && settings.m_generateMips;

    // the relief that the normal map still has at the size of a texel is not in the roughness, so the smaller one cannot say the size
    UInt32 width = 0;
    UInt32 height = 0;
    UInt32 normalWidth = 0;
    UInt32 normalHeight = 0;
    GetFittedSize( surface, picture->GetWidthInPixels(), picture->GetHeightInPixels(), width, height );
    GetFittedSize( normals, relief->GetWidthInPixels(), relief->GetHeightInPixels(), normalWidth, normalHeight );
    width = std::max( width, normalWidth );
    height = std::max( height, normalHeight );

    IMAGE::CMipChainGenerator::TPixelMapPtrVector levels;
    Float32 gain = 0.0f;
    if ( !CTextureEncoder::MakeRoughnessLevels( *picture, roughnessChannel, *relief, normalScale, width, height, settings, levels, gain, problem ) )
    {
        report.AddWarning( m_reportSource, surface.m_name, "the relief of the normal map " + normals.m_name + " cannot be added to the roughness: " + problem );
        return false;
    }
    if ( ( isFlat || !settings.m_generateMips ) && gain <= LeastRoughnessGain )
        return false;

    const CORE::CString stem = CVfsPaths::Join( m_resourcePath, "textures/derived/" + CContentHash::HashText( contentKey ).SubstrFromRange( 0, 16 ) );
    CAssetTexture unsizedSurface( surface );
    CAssetTexture unsizedNormals( normals );
    unsizedSurface.m_maxSize = unsizedNormals.m_maxSize = 0;
    UInt32 usualWidth = 0;
    UInt32 usualHeight = 0;
    GetFittedSize( unsizedSurface, picture->GetWidthInPixels(), picture->GetHeightInPixels(), usualWidth, usualHeight );
    GetFittedSize( unsizedNormals, relief->GetWidthInPixels(), relief->GetHeightInPixels(), normalWidth, normalHeight );
    const CORE::CString sizeSuffix = std::max( usualWidth, normalWidth ) == width && std::max( usualHeight, normalHeight ) == height ? CORE::CString::Empty : ".s" + CORE::UInt32ToString( std::max( width, height ) );
    const CORE::CString outputName = stem + sizeSuffix + ( isCompressed ? GetKindSuffix( surface, reader, -1.0f, hasAlpha, format ) + "." + settings.m_container : CORE::CString( ".png" ) );
    const CORE::CString target = ToVfsPath( outputName );
    CAssetConverterGlobal* global = CAssetConverterGlobal::Instance();
    if ( GUCEF_NULL == global )
        return false;
    CEncodedTextureLedger& ledger = global->GetEncodedTextureLedger();
    const CORE::CString ledgerKey = contentKey + "|" + CORE::UInt32ToString( CTextureEncoder::Version ) + "|" + settings.GetKeyText() + "|" + CORE::UInt32ToString( width ) + "x" + CORE::UInt32ToString( height );
    bool ok = ledger.Begin( target, ledgerKey );
    if ( !ok )
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        vfs.CreateDir( CVfsPaths::FolderOf( target ) );
        if ( isCompressed )
        {
            CORE::CDynamicBuffer file;
            ok = CTextureEncoder::EncodeLevels( levels, settings, file, problem ) && vfs.StoreAsFile( target, file, 0, true );
        }
        else
            ok = CTextureBaker::SavePng( target, *levels[ 0 ] );
    }
    ledger.End( target, ok );
    if ( !ok )
    {
        report.AddError( m_reportSource, surface.m_name, "the roughness with the relief of the normal map cannot be written to " + target + ( problem.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + problem ) );
        return false;
    }
    report.AddInfo( m_reportSource, surface.m_name, "the roughness has the relief that the normal map " + normals.m_name + " loses when it is made smaller, at most " + CORE::ToString( gain ) + " more" );
    ++m_written;
    m_withoutRelief.erase( key );
    m_cooked[ key ] = outputName;
    m_owners[ outputName.Lowercase() ] = contentKey;
    if ( isCompressed )
        m_blockFormats[ outputName ] = format;
    name = outputName;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
