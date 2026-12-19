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

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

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
    , m_baker( CVfsPaths::Join( profileDir, "textures/derived" ) )
    , m_cooked()
    , m_opaqueAlpha()
    , m_owners()
    , m_written( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTextureCooker::~CTextureCooker()
{GUCEF_TRACE;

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
CTextureCooker::FitToProfile( const CORE::CString& vfsPath, const CAssetTexture& texture, CConversionReport& report )
{GUCEF_TRACE;

    if ( 0 == m_profile.maxTextureSize )
        return true;
    IMAGE::TPixelMapPtr picture;
    if ( !CTextureBaker::LoadPicture( vfsPath, picture ) || picture.IsNULL() )
        return false;
    const IMAGE::TPixelMapPtr original = picture;
    if ( !FitPicture( picture, texture, report ) )
        return false;
    if ( picture.GetPointerAlways() == original.GetPointerAlways() )
        return true;
    if ( !CTextureBaker::SavePng( vfsPath, *picture ) )
    {
        report.AddError( m_reportSource, texture.name, "the texture of the largest size of the profile cannot be written" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::FitPicture( IMAGE::TPixelMapPtr& picture, const CAssetTexture& texture, CConversionReport& report ) const
{GUCEF_TRACE;

    if ( 0 == m_profile.maxTextureSize )
        return true;
    const UInt32 width = picture->GetWidthInPixels();
    const UInt32 height = picture->GetHeightInPixels();
    const UInt32 largest = width > height ? width : height;
    if ( largest <= m_profile.maxTextureSize )
        return true;
    const Float64 factor = (Float64) m_profile.maxTextureSize / (Float64) largest;
    UInt32 newWidth = (UInt32) ( width * factor + 0.5 );
    UInt32 newHeight = (UInt32) ( height * factor + 0.5 );
    if ( 0 == newWidth ) newWidth = 1;
    if ( 0 == newHeight ) newHeight = 1;
    IMAGE::TPixelMapPtr resampled;
    if ( !IMAGE::CPixelMapResampler::Resample( *picture, newWidth, newHeight, IMAGE::RESAMPLEFILTER_KAISER, texture.GetColourSpace(), texture.wrapS, resampled ) ||
         resampled.IsNULL() )
    {
        report.AddError( m_reportSource, texture.name, "the texture cannot be brought to the largest size of the profile" );
        return false;
    }
    report.AddInfo( m_reportSource, texture.name, "scaled from " + CORE::UInt32ToString( width ) + "x" + CORE::UInt32ToString( height ) + " to " +
                    CORE::UInt32ToString( newWidth ) + "x" + CORE::UInt32ToString( newHeight ) + " for profile " + m_profile.name );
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
    report.AddInfo( m_reportSource, m_profile.name, "the profile " + m_profile.name + " asks for " + format +
                    ( plugin.IsNULLOrEmpty() ? CORE::CString( ", which the cooker does not make" ) : ", for which no image compressor is loaded (plugin " + plugin + ")" ) +
                    ": the pictures of this format are written as " + writtenAs );
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CTextureCooker: The profile " << m_profile.name << " asks for textures of the format " << format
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

CORE::CString
CTextureCooker::SelectBlockFormat( TTextureUsage usage, TReader reader, bool hasAlpha ) const
{GUCEF_TRACE;

    if ( READER_PICTURE == reader )
        return CORE::CString::Empty;
    const CORE::CString& alphaFormat = m_profile.alphaTextureFormat.IsNULLOrEmpty() ? m_profile.GetTextureFormat( TEXTUREUSAGE_COLOUR ) : m_profile.alphaTextureFormat;
    CORE::CString format = m_profile.GetTextureFormat( usage );
    const UInt32 channels = CTextureEncoder::GetChannelCount( format );
    if ( 0 == channels )
        return CORE::CString::Empty;
    const bool isEac = 0 == format.HasSubstr( "EAC_" );     // neither Ogre nor OgreNext reads a KTX file of these
    if ( READER_RED == reader && !isEac )
        return format;
    if ( READER_NORMAL_XY == reader && !isEac && channels >= 2 )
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
    if ( TEXTUREUSAGE_NORMAL == texture.usage )
    {
        usualUsage = TEXTUREUSAGE_NORMAL;
        suffix = CTextureEncoder::GetChannelCount( format ) < 3 ? ".normal" : ".normalxyz";
    }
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
    if ( usualUsage != texture.usage && SelectBlockFormat( usualUsage, reader, hasAlpha ) != format )
        suffix += "." + format.Lowercase();
    if ( IMAGE::WRAPMODE_CLAMP == texture.wrapS )
        suffix += ".clamp";
    else
    if ( IMAGE::WRAPMODE_MIRROR == texture.wrapS )
        suffix += ".mirror";
    return suffix;
}

/*-------------------------------------------------------------------------*/

CTextureEncodeSettings
CTextureCooker::GetEncodeSettings( const CAssetTexture& texture, TReader reader, Float32 alphaCutoff, const CORE::CString& format ) const
{GUCEF_TRACE;

    CTextureEncodeSettings settings;
    settings.format = format;
    settings.container = CTextureEncoder::GetContainer( format, m_profile.container );
    settings.quality = m_profile.textureQuality;
    settings.colourSpace = texture.GetColourSpace();
    settings.content = TEXTUREUSAGE_NORMAL == texture.usage ? IMAGE::IMAGECONTENT_NORMALMAP
                     : ( IMAGE::COLOURSPACE_SRGB == settings.colourSpace ? IMAGE::IMAGECONTENT_COLOUR : IMAGE::IMAGECONTENT_DATA );
    settings.wrapMode = texture.IsCube() ? IMAGE::WRAPMODE_CLAMP : texture.wrapS;
    settings.generateMips = m_profile.generateMips;
    settings.isAlphaOpacity = READER_OPACITY == reader;
    for ( size_t o=0; o<texture.operations.size(); ++o )
        if ( TEXTUREOPERATION_PREMULTIPLYALPHA == texture.operations[ o ].type )
            settings.isAlphaOpacity = false;    // weighted by its opacity already
    if ( settings.isAlphaOpacity )
        settings.alphaCutoff = alphaCutoff;
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::WriteBlocks( const IMAGE::TPixelMapPtr& picture, const CAssetTexture& texture, const CTextureEncodeSettings& settings,
                             const CORE::CString& contentKey, const CORE::CString& outputName, CConversionReport& report )
{GUCEF_TRACE;

    CAssetConverterGlobal* global = CAssetConverterGlobal::Instance();
    if ( GUCEF_NULL == global )
        return false;
    CEncodedTextureLedger& ledger = global->GetEncodedTextureLedger();
    const CORE::CString target = ToVfsPath( outputName );
    const CORE::CString key = contentKey + "|" + CORE::UInt32ToString( CTextureEncoder::Version ) + "|" + settings.GetKeyText() + "|" + CORE::UInt32ToString( m_profile.maxTextureSize );
    if ( ledger.Begin( target, key ) )
    {
        ledger.End( target, true );
        return true;
    }

    IMAGE::TPixelMapPtr fitted = picture;
    CORE::CDynamicBuffer file;
    CORE::CString problem;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( CVfsPaths::FolderOf( target ) );
    const bool isFitted = FitPicture( fitted, texture, report );
    bool ok = isFitted && CTextureEncoder::Encode( *fitted, settings, file, problem );
    if ( ok && !vfs.StoreAsFile( target, file, 0, true ) )
    {
        problem = "the file " + target + " cannot be written";
        ok = false;
    }
    ledger.End( target, ok );
    if ( !ok && isFitted )
        report.AddError( m_reportSource, texture.name, "the texture cannot be written as " + settings.format + ": " + problem );
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CookBlocks( const IMAGE::TPixelMapPtr& picture, const CAssetTexture& texture, TReader reader, Float32 alphaCutoff, const CORE::CString& cookKey,
                            const CORE::CString& contentKey, const CORE::CString& stem, bool& isHandled, CORE::CString& name, CConversionReport& report )
{GUCEF_TRACE;

    CORE::CString format;
    const bool hasAlpha = !CTextureEncoder::IsOpaque( *picture );
    alphaCutoff = hasAlpha && READER_OPACITY == reader ? NormaliseCutoff( alphaCutoff ) : -1.0f;
    isHandled = CanCompress( texture.usage, reader, hasAlpha, format, report );
    if ( !isHandled )
        return false;
    const CORE::CString extension = "." + CTextureEncoder::GetContainer( format, m_profile.container );
    const CORE::CString base = stem + GetKindSuffix( texture, reader, alphaCutoff, hasAlpha, format );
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
    if ( !WriteBlocks( picture, texture, settings, contentKey, outputName, report ) )
        return false;
    if ( m_owners.find( outputName.Lowercase() ) == m_owners.end() )
        ++m_written;
    m_cooked[ cookKey ] = outputName;
    m_owners[ outputName.Lowercase() ] = ownerKey;
    m_blockFormats[ outputName ] = format;
    name = outputName;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::Cook( const CAssetTexture& texture, CORE::CString& name, CConversionReport& report, TReader reader, Float32 alphaCutoff )
{GUCEF_TRACE;

    if ( texture.IsCube() )
        return CookCube( texture, name, report, reader );
    if ( texture.sources.empty() || texture.sources[ 0 ].IsNULLOrEmpty() )
    {
        report.AddWarning( m_reportSource, texture.name, "the texture has no file: the material is cooked without it" );
        return false;
    }
    const CORE::CString source = CVfsPaths::Normalize( texture.sources[ 0 ] );
    // one source can serve as colour, as a normal map and as data
    const CORE::CString blockKey = source + "|" + CORE::UInt32ToString( (UInt32) reader ) + "|" + CORE::UInt32ToString( (UInt32) texture.usage ) + "|" +
                                   CORE::UInt32ToString( (UInt32) texture.GetColourSpace() ) + "|" + CORE::UInt32ToString( (UInt32) texture.wrapS ) + "|" + CORE::ToString( NormaliseCutoff( alphaCutoff ) );
    TStringMap::const_iterator done = m_cooked.find( blockKey );
    if ( done != m_cooked.end() )
    {
        name = (*done).second;
        return true;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.FileExists( source ) )
    {
        report.AddWarning( m_reportSource, texture.name, "the file " + source + " of the texture is not there: the material is cooked without it" );
        return false;
    }

    const CORE::CString extension = CVfsPaths::ExtensionOf( source );

    // floating point sources keep their values: EXR and Radiance pictures are cooked to half float DDS, a half float DDS is copied as it is
    if ( "exr" == extension || "hdr" == extension )
    {
        UInt32 floatWidth = 0;
        UInt32 floatHeight = 0;
        if ( !CookFloatPicture( source, texture.name, name, floatWidth, floatHeight, report ) )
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
            const bool ok = CookBlocks( picture, texture, reader, alphaCutoff, blockKey, CContentHash::HashFile( source ),
                                        GetConvertedStem( source ), isHandled, name, report );
            if ( isHandled )
                return ok;
        }
    }

    // a picture is the same for every use
    done = m_cooked.find( source );
    if ( done != m_cooked.end() )
    {
        name = (*done).second;
        return true;
    }
    bool copyAsIs = halfFloatDds || "png" == extension || "jpg" == extension || "jpeg" == extension;
    if ( copyAsIs && !halfFloatDds && m_profile.maxTextureSize > 0 )
    {
        // a file larger than the profile allows is written resampled, as PNG
        IMAGE::TPixelMapPtr picture;
        if ( CTextureBaker::LoadPicture( source, picture ) && !picture.IsNULL() &&
             ( picture->GetWidthInPixels() > m_profile.maxTextureSize || picture->GetHeightInPixels() > m_profile.maxTextureSize ) )
            copyAsIs = false;
    }
    CORE::CString outputName = GetOutputName( source );
    if ( !copyAsIs )
        outputName = GetConvertedStem( source ) + ".png";

    // two sources can have names that are the same without the characters that a file name cannot have
    TStringMap::const_iterator owner = m_owners.find( outputName.Lowercase() );
    if ( owner != m_owners.end() && (*owner).second != source )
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
            report.AddInfo( m_reportSource, texture.name, "written as PNG from " + extension );
    }
    if ( !ok )
    {
        report.AddError( m_reportSource, texture.name, "the texture " + source + " cannot be written to " + target );
        return false;
    }
    if ( halfFloatDds )
        report.AddInfo( m_reportSource, texture.name, "half float texture copied as it is: the values are not resampled or clamped" );
    else
        FitToProfile( target, texture, report );

    ++m_written;
    m_cooked[ source ] = outputName;
    m_owners[ outputName.Lowercase() ] = source;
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

void
CTextureCooker::GetCubeFaceNames( const CORE::CString& name, CORE::CString::StringVector& faces )
{GUCEF_TRACE;

    faces.clear();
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
        report.AddWarning( m_reportSource, texture.name, "the cube texture does not list its six faces: the material is cooked without it" );
        return false;
    }

    CORE::CString key = "<cube>" + CORE::UInt32ToString( (UInt32) reader ) + CORE::UInt32ToString( (UInt32) texture.usage );
    CORE::CString::StringVector sources;
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
    {
        sources.push_back( CVfsPaths::Normalize( texture.faceFiles[ f ] ) );
        key += "|" + sources[ f ];
    }
    TStringMap::const_iterator done = m_cooked.find( key );
    if ( done != m_cooked.end() )
    {
        name = (*done).second;
        return true;
    }

    // every face is a picture and the six are squares of one size
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    GUCEF::vector< IMAGE::TPixelMapPtr > pictures( CAssetTexture::CubeFaceCount );
    UInt32 size = 0;
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
    {
        if ( sources[ f ].IsNULLOrEmpty() || !vfs.FileExists( sources[ f ] ) )
        {
            report.AddWarning( m_reportSource, texture.name, CORE::CString( "the face " ) + CAssetTexture::GetFaceName( f ) + " of the cube texture is not there (" + sources[ f ] + "): the material is cooked without it" );
            return false;
        }
        if ( !CTextureBaker::LoadPicture( sources[ f ], pictures[ f ] ) || pictures[ f ].IsNULL() )
        {
            report.AddError( m_reportSource, texture.name, CORE::CString( "the face " ) + CAssetTexture::GetFaceName( f ) + " of the cube texture cannot be read" );
            return false;
        }
        const UInt32 width = pictures[ f ]->GetWidthInPixels();
        if ( 0 == width || width != pictures[ f ]->GetHeightInPixels() || ( f > 0 && width != size ) )
        {
            report.AddError( m_reportSource, texture.name, "the faces of the cube texture are not squares of one size" );
            return false;
        }
        size = width;
    }

    bool hasAlpha = false;
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount && !hasAlpha && READER_PICTURE != reader; ++f )
        hasAlpha = !CTextureEncoder::IsOpaque( *pictures[ f ] );
    CORE::CString format;
    const bool isCompressed = CanCompress( texture.usage, reader, hasAlpha, format, report );
    const CORE::CString extension = isCompressed ? "." + CTextureEncoder::GetContainer( format, m_profile.container ) : CORE::CString( ".png" );

    // the base name: the folder of the first face and the name of the texture; another cube that has the name gets a number
    const CORE::CString folder = CVfsPaths::FolderOf( GetOutputName( sources[ 0 ] ) );
    const CORE::CString stem = CCookedFileNames::Sanitize( texture.name, "cube" );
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

    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
    {
        if ( isCompressed )
        {
            if ( !WriteBlocks( pictures[ f ], texture, GetEncodeSettings( texture, reader, -1.0f, format ), CContentHash::HashFile( sources[ f ] ), faceNames[ f ], report ) )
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
            report.AddError( m_reportSource, texture.name, "the face " + sources[ f ] + " of the cube texture cannot be written to " + target );
            return false;
        }
        FitToProfile( target, texture, report );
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
CTextureCooker::HasOpaqueAlpha( const CAssetTexture& texture )
{GUCEF_TRACE;

    if ( texture.sources.empty() || texture.sources[ 0 ].IsNULLOrEmpty() )
        return false;
    const CORE::CString source = CVfsPaths::Normalize( texture.sources[ 0 ] );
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
    const CORE::CString outputName = "textures/gucef_soft_dot.png";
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

bool
CTextureCooker::CanPackLight( const CCookProfile& profile, const GUCEF::vector< Float32 >& rgba )
{GUCEF_TRACE;

    if ( "R11G11B10F" != profile.GetTextureFormat( TEXTUREUSAGE_HDR ) )
        return false;
    for ( size_t i=0; i<rgba.size(); ++i )
        if ( 3 == i % 4 ? 1.0f != rgba[ i ] : rgba[ i ] < 0.0f )
            return false;
    return true;
}
/*-------------------------------------------------------------------------*/

void
CTextureCooker::StoreFloatTexels( const GUCEF::vector< Float32 >& rgba, bool isPacked, void* target, UInt32& limited )
{GUCEF_TRACE;

    if ( isPacked )
    {
        UInt32* words = static_cast< UInt32* >( target );
        for ( size_t i=0; i+3<rgba.size(); i+=4 )
        {
            limited += ( rgba[ i ] > 65024.0f ? 1 : 0 ) + ( rgba[ i + 1 ] > 65024.0f ? 1 : 0 ) + ( rgba[ i + 2 ] > 64512.0f ? 1 : 0 );
            words[ i / 4 ] = MATH::PackR11G11B10Float< Float32 >( &rgba[ i ] );
        }
        return;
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
}
/*-------------------------------------------------------------------------*/

const CCookProfile&
CTextureCooker::GetProfile( void ) const
{GUCEF_TRACE;

    return m_profile;
}
/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CookFloatPicture( const CORE::CString& source, const CORE::CString& label, CORE::CString& name, UInt32& width, UInt32& height, CConversionReport& report, bool isLight )
{GUCEF_TRACE;

    const CORE::CString path = CVfsPaths::Normalize( source );
    const CORE::CString key = path + ( isLight ? "|light" : "|float" );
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

    const bool isPacked = isLight && CanPackLight( m_profile, rgba );
    IMAGE::CDdsFile dds;
    if ( !dds.Create( isPacked ? IMAGE::CDdsFile::FORMAT_R11G11B10F : IMAGE::CDdsFile::FORMAT_RGBA16F, width, height, 1, 1, 1, false ) )
    {
        report.AddError( m_reportSource, label, "the picture " + path + " of " + CORE::UInt32ToString( width ) + "x" + CORE::UInt32ToString( height ) + " cannot be made into a texture" );
        return false;
    }
    UInt32 limited = 0;
    StoreFloatTexels( rgba, isPacked, dds.GetLevelData( 0, 0 ), limited );
    dds.SetAlphaMode( isPacked ? IMAGE::CDdsFile::ALPHAMODE_OPAQUE : IMAGE::CDdsFile::ALPHAMODE_STRAIGHT );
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
        report.AddApproximation( m_reportSource, label, CORE::UInt32ToString( limited ) + " value(s) of " + path + " are beyond the range of a half float: limited to " + ( isPacked ? "65024 (red, green) and 64512 (blue)" : "65504" ) );
    report.AddInfo( m_reportSource, label, CORE::CString( "written as DDS of " ) + ( isPacked ? "R11G11B10 floats" : "half floats" ) + " from " + CVfsPaths::ExtensionOf( path ) );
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

    if ( !SelectBlockFormat( derived.usage, reader, true ).IsNULLOrEmpty() )
    {
        IMAGE::TPixelMapPtr picture;
        CORE::CString bakedName;
        CORE::CString problem;
        if ( !CTextureBaker::BakePicture( derived, picture, bakedName, problem ) || picture.IsNULL() )
        {
            report.AddError( m_reportSource, derived.name, problem );
            report.AddWarning( m_reportSource, derived.name, "the derived texture cannot be made" );
            return false;
        }
        const CORE::CString stem = CVfsPaths::Join( m_resourcePath, "textures/derived/" + bakedName );
        const CORE::CString key = "<derived>" + stem + "|" + CORE::UInt32ToString( (UInt32) reader ) + "|" + CORE::UInt32ToString( (UInt32) derived.usage ) + "|" +
                                  CORE::UInt32ToString( (UInt32) derived.GetColourSpace() ) + "|" + CORE::UInt32ToString( (UInt32) derived.wrapS ) + "|" + CORE::ToString( NormaliseCutoff( alphaCutoff ) );
        TStringMap::const_iterator known = m_cooked.find( key );
        if ( known != m_cooked.end() )
        {
            name = (*known).second;
            return true;
        }
        bool isHandled = false;
        const bool ok = CookBlocks( picture, derived, reader, alphaCutoff, key, bakedName, stem, isHandled, name, report );
        if ( isHandled )
            return ok;
    }

    CAssetTexture baked( derived );
    baked.bakedPath.Clear();
    if ( !m_baker.Bake( baked, report ) || baked.missing || baked.bakedPath.IsNULLOrEmpty() )
    {
        report.AddWarning( m_reportSource, derived.name, "the derived texture cannot be made" );
        return false;
    }
    const CORE::CString path = CVfsPaths::Normalize( baked.bakedPath );
    CORE::CString relative;
    if ( !ToResourceName( path, relative ) )
        return false;
    TStringMap::const_iterator done = m_cooked.find( path );
    if ( done == m_cooked.end() )
    {
        FitToProfile( path, baked, report );
        m_cooked[ path ] = relative;
        m_owners[ relative.Lowercase() ] = path;
        ++m_written;
    }
    name = relative;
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
