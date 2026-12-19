/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#include "assetcookerOGRE_COutputNames.h"
#include "assetcookerOGRE_CTextureCooker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "ogre";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTextureCooker::CTextureCooker( const CORE::CString& profileDir      ,
                                const CORE::CString& resourcePath    ,
                                const CORE::CString& intermediateDir ,
                                const CORE::CString& sourceRoot      ,
                                const ASSETCONVERTER::CCookProfile& profile )
    : m_profileDir( ASSETCONVERTER::CVfsPaths::Normalize( profileDir ) )
    , m_resourcePath( ASSETCONVERTER::CVfsPaths::Normalize( resourcePath ) )
    , m_intermediateDir( ASSETCONVERTER::CVfsPaths::Normalize( intermediateDir ) )
    , m_sourceRoot( ASSETCONVERTER::CVfsPaths::Normalize( sourceRoot ) )
    , m_profile( profile )
    , m_baker( ASSETCONVERTER::CVfsPaths::Join( profileDir, "textures/derived" ) )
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

    return ASSETCONVERTER::CVfsPaths::Join( m_profileDir, COutputNames::ToOutputPath( name, m_resourcePath ) );
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::ToResourceName( const CORE::CString& vfsPath, CORE::CString& name ) const
{GUCEF_TRACE;

    CORE::CString relative;
    if ( !ASSETCONVERTER::CVfsPaths::MakeRelative( m_profileDir, vfsPath, relative ) )
        return false;
    name = COutputNames::ToResourceName( relative, m_resourcePath );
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
    if ( !m_intermediateDir.IsNULLOrEmpty() && ASSETCONVERTER::CVfsPaths::MakeRelative( m_intermediateDir, sourcePath, relative ) )
        return ASSETCONVERTER::CVfsPaths::Join( m_resourcePath, COutputNames::SanitizePath( relative ) );
    if ( !m_sourceRoot.IsNULLOrEmpty() && ASSETCONVERTER::CVfsPaths::MakeRelative( m_sourceRoot, sourcePath, relative ) )
        return ASSETCONVERTER::CVfsPaths::Join( m_resourcePath, COutputNames::SanitizePath( relative ) );
    return ASSETCONVERTER::CVfsPaths::Join( m_resourcePath, "textures/" + COutputNames::Sanitize( ASSETCONVERTER::CVfsPaths::NameOf( sourcePath ), "texture" ) );
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::FitToProfile( const CORE::CString& vfsPath, const ASSETCONVERTER::CAssetTexture& texture, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( 0 == m_profile.maxTextureSize )
        return true;
    IMAGE::TPixelMapPtr picture;
    if ( !ASSETCONVERTER::CTextureBaker::LoadPicture( vfsPath, picture ) || picture.IsNULL() )
        return false;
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
         resampled.IsNULL() || !ASSETCONVERTER::CTextureBaker::SavePng( vfsPath, *resampled ) )
    {
        report.AddError( SourceName, texture.name, "the texture cannot be brought to the largest size of the profile" );
        return false;
    }
    report.AddInfo( SourceName, texture.name, "scaled from " + CORE::UInt32ToString( width ) + "x" + CORE::UInt32ToString( height ) + " to " +
                    CORE::UInt32ToString( newWidth ) + "x" + CORE::UInt32ToString( newHeight ) + " for profile " + m_profile.name );
    return true;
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

bool
CTextureCooker::Cook( const ASSETCONVERTER::CAssetTexture& texture, CORE::CString& name, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( texture.IsCube() )
        return CookCube( texture, name, report );
    if ( texture.sources.empty() || texture.sources[ 0 ].IsNULLOrEmpty() )
    {
        report.AddWarning( SourceName, texture.name, "the texture has no file: the material is cooked without it" );
        return false;
    }
    const CORE::CString source = ASSETCONVERTER::CVfsPaths::Normalize( texture.sources[ 0 ] );
    TStringMap::const_iterator done = m_cooked.find( source );
    if ( done != m_cooked.end() )
    {
        name = (*done).second;
        return true;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.FileExists( source ) )
    {
        report.AddWarning( SourceName, texture.name, "the file " + source + " of the texture is not there: the material is cooked without it" );
        return false;
    }

    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( source );

    // floating point sources keep their values: EXR and Radiance pictures are cooked to half float DDS, a half float DDS is copied as it is
    if ( "exr" == extension || "hdr" == extension )
    {
        UInt32 floatWidth = 0;
        UInt32 floatHeight = 0;
        if ( !CookFloatPicture( source, texture.name, name, floatWidth, floatHeight, report ) )
            return false;
        m_cooked[ source ] = name;
        return true;
    }
    const bool halfFloatDds = "dds" == extension && IsHalfFloatDds( source );
    bool copyAsIs = halfFloatDds || "png" == extension || "jpg" == extension || "jpeg" == extension;
    if ( copyAsIs && !halfFloatDds && m_profile.maxTextureSize > 0 )
    {
        // a file larger than the profile allows is written resampled, as PNG
        IMAGE::TPixelMapPtr picture;
        if ( ASSETCONVERTER::CTextureBaker::LoadPicture( source, picture ) && !picture.IsNULL() &&
             ( picture->GetWidthInPixels() > m_profile.maxTextureSize || picture->GetHeightInPixels() > m_profile.maxTextureSize ) )
            copyAsIs = false;
    }
    CORE::CString outputName = GetOutputName( source );
    if ( !copyAsIs )
        outputName = ASSETCONVERTER::CVfsPaths::WithoutExtension( outputName ) + ".png";

    // two different sources could map to one name (a.tga next to a.png): the later one keeps its own extension in the name
    TStringMap::const_iterator owner = m_owners.find( outputName.Lowercase() );
    if ( owner != m_owners.end() && (*owner).second != source )
        outputName = ASSETCONVERTER::CVfsPaths::WithoutExtension( outputName ) + "_" + extension + ( halfFloatDds ? ".dds" : ".png" );

    const CORE::CString format = m_profile.GetTextureFormat( texture.usage );
    if ( !format.Equals( "png", false ) )
        report.AddApproximation( SourceName, texture.name, "the profile " + m_profile.name + " asks for " + format + ", which is not made yet: written as " + ( copyAsIs ? extension : CORE::CString( "png" ) ) );

    const CORE::CString target = ToVfsPath( outputName );
    bool ok = false;
    if ( copyAsIs )
    {
        CORE::CDynamicBuffer bytes;
        vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( target ) );
        ok = vfs.LoadFile( bytes, source, "rb" ) && vfs.StoreAsFile( target, bytes, 0, true );
    }
    else
    {
        IMAGE::TPixelMapPtr picture;
        ok = ASSETCONVERTER::CTextureBaker::LoadPicture( source, picture ) && !picture.IsNULL() && ASSETCONVERTER::CTextureBaker::SavePng( target, *picture );
        if ( ok )
            report.AddInfo( SourceName, texture.name, "written as PNG from " + extension );
    }
    if ( !ok )
    {
        report.AddError( SourceName, texture.name, "the texture " + source + " cannot be written to " + target );
        return false;
    }
    if ( halfFloatDds )
        report.AddInfo( SourceName, texture.name, "half float texture copied as it is: the values are not resampled or clamped" );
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

    static const char* const suffixes[ ASSETCONVERTER::CAssetTexture::CubeFaceCount ] = { "_rt", "_lf", "_up", "_dn", "_fr", "_bk" };
    return face < ASSETCONVERTER::CAssetTexture::CubeFaceCount ? suffixes[ face ] : "";
}

/*-------------------------------------------------------------------------*/

void
CTextureCooker::GetCubeFaceNames( const CORE::CString& name, CORE::CString::StringVector& faces )
{GUCEF_TRACE;

    faces.clear();
    const CORE::CString base = ASSETCONVERTER::CVfsPaths::WithoutExtension( name );
    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( name );
    for ( UInt32 f=0; f<ASSETCONVERTER::CAssetTexture::CubeFaceCount; ++f )
        faces.push_back( base + GetCubeFaceSuffix( f ) + ( extension.IsNULLOrEmpty() ? CORE::CString::Empty : "." + extension ) );
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CookCube( const ASSETCONVERTER::CAssetTexture& texture, CORE::CString& name, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( !texture.IsCube() )
    {
        report.AddWarning( SourceName, texture.name, "the cube texture does not list its six faces: the material is cooked without it" );
        return false;
    }

    CORE::CString key = "<cube>";
    CORE::CString::StringVector sources;
    for ( UInt32 f=0; f<ASSETCONVERTER::CAssetTexture::CubeFaceCount; ++f )
    {
        sources.push_back( ASSETCONVERTER::CVfsPaths::Normalize( texture.faceFiles[ f ] ) );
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
    GUCEF::vector< IMAGE::TPixelMapPtr > pictures( ASSETCONVERTER::CAssetTexture::CubeFaceCount );
    UInt32 size = 0;
    for ( UInt32 f=0; f<ASSETCONVERTER::CAssetTexture::CubeFaceCount; ++f )
    {
        if ( sources[ f ].IsNULLOrEmpty() || !vfs.FileExists( sources[ f ] ) )
        {
            report.AddWarning( SourceName, texture.name, CORE::CString( "the face " ) + ASSETCONVERTER::CAssetTexture::GetFaceName( f ) + " of the cube texture is not there (" + sources[ f ] + "): the material is cooked without it" );
            return false;
        }
        if ( !ASSETCONVERTER::CTextureBaker::LoadPicture( sources[ f ], pictures[ f ] ) || pictures[ f ].IsNULL() )
        {
            report.AddError( SourceName, texture.name, CORE::CString( "the face " ) + ASSETCONVERTER::CAssetTexture::GetFaceName( f ) + " of the cube texture cannot be read" );
            return false;
        }
        const UInt32 width = pictures[ f ]->GetWidthInPixels();
        if ( 0 == width || width != pictures[ f ]->GetHeightInPixels() || ( f > 0 && width != size ) )
        {
            report.AddError( SourceName, texture.name, "the faces of the cube texture are not squares of one size" );
            return false;
        }
        size = width;
    }

    // the base name: the folder of the first face and the name of the texture; another cube that has the name gets a number
    const CORE::CString folder = ASSETCONVERTER::CVfsPaths::FolderOf( GetOutputName( sources[ 0 ] ) );
    const CORE::CString stem = COutputNames::Sanitize( texture.name, "cube" );
    CORE::CString baseName;
    CORE::CString::StringVector faceNames;
    for ( UInt32 attempt=0; ; ++attempt )
    {
        baseName = ASSETCONVERTER::CVfsPaths::Join( folder, stem + ( 0 == attempt ? CORE::CString::Empty : "_" + CORE::UInt32ToString( attempt ) ) + ".png" );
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

    const CORE::CString format = m_profile.GetTextureFormat( texture.usage );
    if ( !format.Equals( "png", false ) )
        report.AddApproximation( SourceName, texture.name, "the profile " + m_profile.name + " asks for " + format + ", which is not made yet: the faces are written as png" );

    for ( UInt32 f=0; f<ASSETCONVERTER::CAssetTexture::CubeFaceCount; ++f )
    {
        const CORE::CString target = ToVfsPath( faceNames[ f ] );
        vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( target ) );
        if ( !ASSETCONVERTER::CTextureBaker::SavePng( target, *pictures[ f ] ) )
        {
            report.AddError( SourceName, texture.name, "the face " + sources[ f ] + " of the cube texture cannot be written to " + target );
            return false;
        }
        FitToProfile( target, texture, report );
        m_owners[ faceNames[ f ].Lowercase() ] = key;
        ++m_written;
    }
    m_cooked[ key ] = baseName;
    name = baseName;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::HasOpaqueAlpha( const ASSETCONVERTER::CAssetTexture& texture )
{GUCEF_TRACE;

    if ( texture.sources.empty() || texture.sources[ 0 ].IsNULLOrEmpty() )
        return false;
    const CORE::CString source = ASSETCONVERTER::CVfsPaths::Normalize( texture.sources[ 0 ] );
    GUCEF::map< CORE::CString, bool >::const_iterator known = m_opaqueAlpha.find( source );
    if ( known != m_opaqueAlpha.end() )
        return (*known).second;
    bool opaque = false;
    IMAGE::TPixelMapPtr picture;
    if ( ASSETCONVERTER::CTextureBaker::LoadPicture( source, picture ) && !picture.IsNULL() )
    {
        if ( !picture->GetHasAlpha() )
            opaque = true;
        else
        if ( picture->ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) )
        {
            const UInt8* pixels = static_cast< const UInt8* >( picture->GetDataPtr() );
            const UInt32 count = picture->GetPixelCount();
            opaque = true;
            for ( UInt32 p=0; p<count && opaque; ++p )
                opaque = 255 == pixels[ p * 4 + 3 ];
        }
    }
    m_opaqueAlpha[ source ] = opaque;
    return opaque;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CookSoftDot( CORE::CString& name, ASSETCONVERTER::CConversionReport& report )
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
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( target ) );
    if ( !ASSETCONVERTER::CTextureBaker::SavePng( target, picture ) )
    {
        report.AddWarning( SourceName, outputName, "the generated soft dot cannot be written to " + target );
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
    if ( !image.Load( *resource->GetAccess(), ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath ).Lowercase(), true, false ) || !image.HasFrames() )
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
CTextureCooker::CookFloatPicture( const CORE::CString& source, const CORE::CString& label, CORE::CString& name, UInt32& width, UInt32& height, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CORE::CString path = ASSETCONVERTER::CVfsPaths::Normalize( source );
    const CORE::CString key = path + "|float";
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
        report.AddWarning( SourceName, label, "the file " + path + " is not there" );
        return false;
    }
    CORE::CString problem;
    GUCEF::vector< Float32 > rgba;
    if ( !LoadFloatPicture( path, width, height, rgba, problem ) )
    {
        report.AddError( SourceName, label, "the picture " + path + " cannot be read with floating point channels: " + problem );
        return false;
    }

    // half floats: the largest finite value and 0 for not a number, so the texels stay finite for the sampler
    IMAGE::CDdsFile dds;
    if ( !dds.Create( IMAGE::CDdsFile::FORMAT_RGBA16F, width, height, 1, 1, 1, false ) )
    {
        report.AddError( SourceName, label, "the picture " + path + " of " + CORE::UInt32ToString( width ) + "x" + CORE::UInt32ToString( height ) + " cannot be made into a texture" );
        return false;
    }
    UInt16* texels = reinterpret_cast< UInt16* >( dds.GetLevelData( 0, 0 ) );
    UInt32 limited = 0;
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
    dds.SetAlphaMode( IMAGE::CDdsFile::ALPHAMODE_STRAIGHT );
    CORE::CDynamicBuffer bytes;
    CORE::CDynamicBufferAccess access( &bytes, false );
    const CORE::CString target0 = ASSETCONVERTER::CVfsPaths::WithoutExtension( GetOutputName( path ) ) + ".dds";
    CORE::CString outputName = target0;
    TStringMap::const_iterator owner = m_owners.find( outputName.Lowercase() );
    if ( owner != m_owners.end() && (*owner).second != key )
        outputName = ASSETCONVERTER::CVfsPaths::WithoutExtension( target0 ) + "_" + ASSETCONVERTER::CVfsPaths::ExtensionOf( path ) + ".dds";
    const CORE::CString target = ToVfsPath( outputName );
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( target ) );
    if ( !dds.Save( access ) || !vfs.StoreAsFile( target, bytes, 0, true ) )
    {
        report.AddError( SourceName, label, "the texture " + path + " cannot be written to " + target );
        return false;
    }
    if ( limited > 0 )
        report.AddApproximation( SourceName, label, CORE::UInt32ToString( limited ) + " value(s) of " + path + " are beyond the range of a half float: limited to 65504" );
    report.AddInfo( SourceName, label, "written as DDS of half floats from " + ASSETCONVERTER::CVfsPaths::ExtensionOf( path ) );
    ++m_written;
    m_cooked[ key ] = outputName;
    m_owners[ outputName.Lowercase() ] = key;
    m_floatSizes[ key ] = std::pair< UInt32, UInt32 >( width, height );
    name = outputName;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureCooker::CookDerived( const ASSETCONVERTER::CAssetTexture& derived, CORE::CString& name, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetTexture baked( derived );
    baked.bakedPath.Clear();
    if ( !m_baker.Bake( baked, report ) || baked.missing || baked.bakedPath.IsNULLOrEmpty() )
    {
        report.AddWarning( SourceName, derived.name, "the derived texture cannot be made" );
        return false;
    }
    const CORE::CString path = ASSETCONVERTER::CVfsPaths::Normalize( baked.bakedPath );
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

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
