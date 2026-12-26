/*
 *  assetpluginUNREAL: Puts a TextureCube into the scene as a cube texture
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

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H
#include "assetpluginUNREAL_CUnrealPngWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTUREREADER_H
#include "assetpluginUNREAL_CUnrealTextureReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTUREREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTUREREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECUBECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureCubeConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECUBECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECUBECONVERTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "unreal";
static const Float32 Pi = 3.14159265358979323846f;

/** An 8 bit RGBA picture, rows from the top */
struct SPicture
{
    UInt32 width;
    UInt32 height;
    bool hasAlpha;                      /**< some pixel is not opaque */
    GUCEF::vector< UInt8 > rgba;

    SPicture( void ) : width( 0 ), height( 0 ), hasAlpha( false ), rgba() {}
};

/** The texel at the clamped position */
inline const UInt8*
TexelAt( const SPicture& picture, Int32 x, Int32 y )
{
    x = x < 0 ? 0 : ( x >= (Int32) picture.width ? (Int32) picture.width - 1 : x );
    y = y < 0 ? 0 : ( y >= (Int32) picture.height ? (Int32) picture.height - 1 : y );
    return &picture.rgba[ ( (size_t) y * picture.width + (size_t) x ) * 4 ];
}

/** Bilinear sample at texel coordinates (texel centres at integers), clamped, or wrapping horizontally */
void
Sample( const SPicture& picture, Float32 x, Float32 y, bool wrapX, Float32 ( &out )[ 4 ] )
{GUCEF_TRACE;

    const Float32 fx = (Float32) floor( x );
    const Float32 fy = (Float32) floor( y );
    const Float32 tx = x - fx;
    const Float32 ty = y - fy;
    Int32 x0 = (Int32) fx, x1 = x0 + 1;
    const Int32 y0 = (Int32) fy, y1 = y0 + 1;
    if ( wrapX )
    {
        const Int32 w = (Int32) picture.width;
        x0 = ( ( x0 % w ) + w ) % w;
        x1 = ( ( x1 % w ) + w ) % w;
    }
    const UInt8* a = TexelAt( picture, x0, y0 );
    const UInt8* b = TexelAt( picture, x1, y0 );
    const UInt8* c = TexelAt( picture, x0, y1 );
    const UInt8* d = TexelAt( picture, x1, y1 );
    for ( UInt32 i=0; i<4; ++i )
    {
        const Float32 top = a[ i ] + ( b[ i ] - a[ i ] ) * tx;
        const Float32 bottom = c[ i ] + ( d[ i ] - c[ i ] ) * tx;
        out[ i ] = top + ( bottom - top ) * ty;
    }
}

/** Grey or RGBA 8 bit samples to a picture of four channels */
void
ToPicture( const GUCEF::vector< UInt8 >& pixels, UInt32 channels, UInt32 width, UInt32 height, SPicture& picture )
{GUCEF_TRACE;

    picture.width = width;
    picture.height = height;
    picture.hasAlpha = false;
    const size_t count = (size_t) width * height;
    picture.rgba.resize( count * 4 );
    for ( size_t i=0; i<count; ++i )
    {
        if ( 1 == channels )
        {
            picture.rgba[ i * 4 ] = picture.rgba[ i * 4 + 1 ] = picture.rgba[ i * 4 + 2 ] = pixels[ i ];
            picture.rgba[ i * 4 + 3 ] = 255;
        }
        else
        {
            for ( UInt32 c=0; c<4; ++c )
                picture.rgba[ i * 4 + c ] = pixels[ i * 4 + c ];
        }
        if ( 255 != picture.rgba[ i * 4 + 3 ] )
            picture.hasAlpha = true;
    }
}

/** The picture of a PNG or JPEG file of the source */
bool
DecodeEncoded( const UInt8* bytes, UInt32 size, const CORE::CString& extension, SPicture& picture, CORE::CString& problem )
{GUCEF_TRACE;

    IMAGE::CImageGlobal::Instance();    // the image codecs of gucefIMAGE register with it
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( size, bytes );
    CORE::CDynamicBufferAccess access( &buffer, false );
    IMAGE::CImage image;
    if ( !image.Load( access, extension, true, false ) || !image.HasFrames() )
    {
        problem = "the " + extension + " source cannot be decoded (no image codec for it is loaded, or the file is damaged)";
        return false;
    }
    IMAGE::TPixelMapPtr pixels = image.GetPixelMap( 0, 0 );
    if ( pixels.IsNULL() )
    {
        problem = "the decoded source has no pixels";
        return false;
    }
    IMAGE::CPixelMap converted( *pixels );
    if ( GUCEF::DATATYPE_UINT8 != converted.GetPixelComponentDataType() && !converted.ConvertFormatTo( GUCEF::DATATYPE_UINT8 ) )
    {
        problem = "the channels of the decoded source cannot be reduced to 8 bits";
        return false;
    }
    if ( IMAGE::PSF_RGBA != converted.GetPixelStorageFormat() && !converted.ConvertFormatTo( IMAGE::PSF_RGBA ) )
    {
        problem = "the pixel format of the decoded source cannot be converted to RGBA";
        return false;
    }
    picture.width = converted.GetWidthInPixels();
    picture.height = converted.GetHeightInPixels();
    const size_t count = (size_t) picture.width * picture.height;
    const UInt8* data = static_cast< const UInt8* >( converted.GetDataPtr() );
    picture.rgba.assign( data, data + count * 4 );
    picture.hasAlpha = false;
    for ( size_t i=0; i<count; ++i )
        if ( 255 != picture.rgba[ i * 4 + 3 ] )
            picture.hasAlpha = true;
    return true;
}

/** The next power of two at or above a value (1 for 0) */
UInt32
NextPowerOfTwo( UInt32 value )
{GUCEF_TRACE;

    UInt32 result = 1;
    while ( result < value && result < 0x80000000U )
        result <<= 1;
    return result;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CUnrealTextureCubeConverter::FaceDirection( UInt32 face, Float32 u, Float32 v, Float32 ( &direction )[ 3 ] )
{GUCEF_TRACE;

    // Unreal world: +X forward, +Y right, +Z up. Per face: the direction it looks along, the one the columns run towards, the one at the top
    static const Float32 normals[ 6 ][ 3 ] = { { 0, 1, 0 }, { 0, -1, 0 }, { 0, 0, 1 }, { 0, 0, -1 }, { 1, 0, 0 }, { -1, 0, 0 } };
    static const Float32 columns[ 6 ][ 3 ] = { { -1, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 0, 1, 0 }, { 0, 1, 0 }, { 0, -1, 0 } };
    static const Float32 tops[ 6 ][ 3 ] = { { 0, 0, 1 }, { 0, 0, 1 }, { 1, 0, 0 }, { -1, 0, 0 }, { 0, 0, 1 }, { 0, 0, 1 } };
    face = face < 6 ? face : 0;
    for ( UInt32 i=0; i<3; ++i )
        direction[ i ] = normals[ face ][ i ] + u * columns[ face ][ i ] - v * tops[ face ][ i ];
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealTextureCubeConverter::SourceFaceOfDirection( const Float32 ( &direction )[ 3 ], Float32& u, Float32& v )
{GUCEF_TRACE;

    // the engine's cube space (the faces of Direct3D) of an Unreal direction: (X, Z, Y)
    const Float32 x = direction[ 0 ];
    const Float32 y = direction[ 2 ];
    const Float32 z = direction[ 1 ];
    const Float32 ax = (Float32) fabs( x ), ay = (Float32) fabs( y ), az = (Float32) fabs( z );
    if ( ax >= ay && ax >= az )
    {
        if ( x >= 0.0f ) { u = -z / ax; v = -y / ax; return 0; }
        u = z / ax; v = -y / ax; return 1;
    }
    if ( ay >= az )
    {
        if ( y >= 0.0f ) { u = x / ay; v = z / ay; return 2; }
        u = x / ay; v = -z / ay; return 3;
    }
    if ( z >= 0.0f ) { u = x / az; v = -y / az; return 4; }
    u = -x / az; v = -y / az; return 5;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealTextureCubeConverter::AddToScene( CUnrealPackage& package, UInt32 exportIndex, CIUnrealOodleProvider* provider, const CORE::CString& folder, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, Int32& textureIndex )
{GUCEF_TRACE;

    textureIndex = -1;
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( exportIndex >= exports.size() )
    {
        report.AddWarning( SourceName, package.GetSource().GetName(), "The export of the TextureCube does not exist" );
        return false;
    }
    const CORE::CString name = exports[ exportIndex ].objectName;
    if ( folder.IsNULLOrEmpty() )
    {
        report.AddWarning( SourceName, name, "The cube texture is not extracted: the manifest has no intermediate folder to write the faces to" );
        return false;
    }

    CUnrealTextureReader reader;
    CUnrealTextureReader::STextureSource source;
    if ( !reader.Read( package, exportIndex, source ) )
    {
        report.AddWarning( SourceName, name, "The cube texture cannot be read: " + reader.GetError() );
        return false;
    }
    const bool encoded = "TSCF_PNG" == source.compressionFormat || "TSCF_JPEG" == source.compressionFormat;
    if ( !encoded && "TSCF_None" != source.compressionFormat )
    {
        report.AddSkipped( SourceName, name, "Unsupported cube texture source: the source compression format " + source.compressionFormat + " is not supported for cube textures" );
        return false;
    }
    const bool sixSlices = 6 == source.slices;
    if ( !sixSlices && 1 != source.slices )
    {
        report.AddSkipped( SourceName, name, "Unsupported cube texture source: " + CORE::UInt32ToString( source.slices ) + " slices (6 faces or 1 long-lat panorama are known)" );
        return false;
    }
    if ( sixSlices && ( encoded || source.width != source.height ) )
    {
        report.AddSkipped( SourceName, name, "Unsupported cube texture source: six slices of " + CORE::UInt32ToString( source.width ) + " x " + CORE::UInt32ToString( source.height ) + ( encoded ? " stored as an image file" : CORE::CString::Empty ) + " (square raw faces are known)" );
        return false;
    }

    // the bytes
    CUnrealTextureConverter::SResult result;
    CORE::CDynamicBuffer data;
    if ( !CUnrealTextureConverter::ReadSourceBytes( package, source, provider, &report, data, result ) )
    {
        if ( result.providerMissing )
            report.AddSkipped( SourceName, name, result.error );
        else
            report.AddWarning( SourceName, name, "The cube texture cannot be read: " + result.error + ( 0 != result.toolCode ? " (exit code " + CORE::Int32ToString( result.toolCode ) + ")" : CORE::CString::Empty ) );
        return false;
    }
    const UInt8* bytes = static_cast< const UInt8* >( data.GetConstBufferPtr() );

    // the source pictures
    GUCEF::vector< SPicture > pictures( source.slices );
    bool reduced = false;
    if ( encoded )
    {
        CORE::CString problem;
        if ( !DecodeEncoded( bytes, data.GetDataSize(), "TSCF_PNG" == source.compressionFormat ? "png" : "jpg", pictures[ 0 ], problem ) )
        {
            report.AddWarning( SourceName, name, "The cube texture cannot be read: " + problem );
            return false;
        }
        if ( source.HasSwappedRedAndBlue() )
        {
            GUCEF::vector< UInt8 >& rgba = pictures[ 0 ].rgba;
            for ( size_t i=0; i+3<rgba.size(); i+=4 )
            {
                const UInt8 blue = rgba[ i ];
                rgba[ i ] = rgba[ i + 2 ];
                rgba[ i + 2 ] = blue;
            }
        }
    }
    else
    {
        const UInt32 bytesPerPixel = source.GetBytesPerPixel();
        if ( 0 == bytesPerPixel )
        {
            report.AddSkipped( SourceName, name, "Unsupported cube texture source: the source pixel format " + source.format + " is not supported" );
            return false;
        }
        const UInt64 sliceSize = (UInt64) source.width * source.height * bytesPerPixel;
        if ( data.GetDataSize() < sliceSize * source.slices )
        {
            report.AddWarning( SourceName, name, "The cube texture cannot be read: the raw source holds " + CORE::UInt32ToString( data.GetDataSize() ) + " bytes where " + CORE::UInt64ToString( sliceSize * source.slices ) + " are needed for the first mip of " + CORE::UInt32ToString( source.slices ) + " slices" );
            return false;
        }
        for ( UInt32 s=0; s<source.slices; ++s )
        {
            GUCEF::vector< UInt8 > pixels;
            UInt32 channels = 0, bits = 0;
            bool sliceReduced = false;
            if ( !CUnrealTextureConverter::DecodeRawPixels( source, bytes + (size_t) sliceSize * s, pixels, channels, bits, sliceReduced ) )
            {
                report.AddSkipped( SourceName, name, "Unsupported cube texture source: the source pixel format " + source.format + " is not supported" );
                return false;
            }
            reduced = reduced || sliceReduced;
            ToPicture( pixels, channels, source.width, source.height, pictures[ s ] );
        }
    }

    // the faces
    const bool longLat = !sixSlices;
    const UInt32 faceSize = longLat ? NextPowerOfTwo( ( pictures[ 0 ].width + 3 ) / 4 ) : source.width;
    bool hasAlpha = false;
    for ( size_t s=0; s<pictures.size(); ++s )
        hasAlpha = hasAlpha || pictures[ s ].hasAlpha;
    const UInt32 channels = hasAlpha ? 4 : 3;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( folder );
    ASSETCONVERTER::CAssetTexture texture;
    texture.m_name = name;
    texture.m_shape = ASSETCONVERTER::TEXTURESHAPE_CUBE;
    texture.m_faceSize = faceSize;
    texture.m_width = faceSize;
    texture.m_height = faceSize;
    texture.m_wrapS = IMAGE::WRAPMODE_CLAMP;
    texture.m_wrapT = IMAGE::WRAPMODE_CLAMP;
    const bool hdrFormat = "TSF_RGBA16F" == source.format || "TSF_BGRE8" == source.format || "TSF_RGBE8" == source.format;
    texture.m_usage = hdrFormat ? ASSETCONVERTER::TEXTUREUSAGE_HDR : ( source.srgb ? ASSETCONVERTER::TEXTUREUSAGE_COLOUR : ASSETCONVERTER::TEXTUREUSAGE_MASK );

    GUCEF::vector< UInt8 > face( (size_t) faceSize * faceSize * channels );
    CORE::CString::StringVector files;
    for ( UInt32 f=0; f<ASSETCONVERTER::CAssetTexture::CubeFaceCount; ++f )
    {
        for ( UInt32 y=0; y<faceSize; ++y )
        {
            for ( UInt32 x=0; x<faceSize; ++x )
            {
                const Float32 u = ( (Float32) x + 0.5f ) * 2.0f / (Float32) faceSize - 1.0f;
                const Float32 v = ( (Float32) y + 0.5f ) * 2.0f / (Float32) faceSize - 1.0f;
                Float32 direction[ 3 ];
                FaceDirection( f, u, v, direction );
                Float32 value[ 4 ];
                if ( longLat )
                {
                    const Float32 length = MATH::TFloat32Vector3D( direction[ 0 ], direction[ 1 ], direction[ 2 ] ).GetLength();
                    Float32 z = direction[ 2 ] / length;
                    z = z > 1.0f ? 1.0f : ( z < -1.0f ? -1.0f : z );
                    const Float32 s = (Float32) atan2( direction[ 1 ], direction[ 0 ] ) / ( 2.0f * Pi ) + 0.5f;
                    const Float32 t = (Float32) acos( z ) / Pi;
                    Sample( pictures[ 0 ], s * (Float32) pictures[ 0 ].width - 0.5f, t * (Float32) pictures[ 0 ].height - 0.5f, true, value );
                }
                else
                {
                    Float32 su = 0.0f, sv = 0.0f;
                    const UInt32 sourceFace = SourceFaceOfDirection( direction, su, sv );
                    Sample( pictures[ sourceFace ], ( su + 1.0f ) * 0.5f * (Float32) faceSize - 0.5f, ( sv + 1.0f ) * 0.5f * (Float32) faceSize - 0.5f, false, value );
                }
                UInt8* out = &face[ ( (size_t) y * faceSize + x ) * channels ];
                for ( UInt32 c=0; c<channels; ++c )
                {
                    const Float32 clipped = value[ c ] < 0.0f ? 0.0f : ( value[ c ] > 255.0f ? 255.0f : value[ c ] );
                    out[ c ] = (UInt8) ( clipped + 0.5f );
                }
            }
        }
        CORE::CDynamicBuffer png;
        if ( !CUnrealPngWriter::Write( &face[ 0 ], faceSize, faceSize, channels, 8, png ) )
        {
            report.AddError( SourceName, name, "The PNG file of the face " + CORE::CString( ASSETCONVERTER::CAssetTexture::GetFaceName( f ) ) + " cannot be made" );
            return false;
        }
        const CORE::CString file = ASSETCONVERTER::CVfsPaths::Join( folder, name + "_" + ASSETCONVERTER::CAssetTexture::GetFaceName( f ) + ".png" );
        if ( !vfs.StoreAsFile( file, png, 0, true ) )
        {
            report.AddError( SourceName, name, "The image file cannot be written to " + file );
            return false;
        }
        files.push_back( file );
    }
    texture.m_faceFiles = files;
    for ( size_t f=0; f<files.size(); ++f )
        report.AddOutputFile( files[ f ], CORE::CString::StringVector() );
    scene.m_textures.push_back( texture );
    textureIndex = (Int32) scene.m_textures.size() - 1;

    if ( reduced )
        report.AddApproximation( SourceName, name, "the source has 16 bits per channel or floating point channels; the face images have 8 bits per channel with values above 1 clipped" );
    report.AddInfo( SourceName, name, "cube texture of 6 faces of " + CORE::UInt32ToString( faceSize ) + " x " + CORE::UInt32ToString( faceSize ) + " from " +
                    ( longLat ? "a long-lat panorama of " + CORE::UInt32ToString( pictures[ 0 ].width ) + " x " + CORE::UInt32ToString( pictures[ 0 ].height ) + ", face size a quarter of the width rounded up to a power of two"
                              : CORE::CString( "6 slices" ) ) +
                    ", source " + source.compressionFormat + "/" + source.format );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
