/*
 *  OgreNextCodec_GucefIMAGE: OgreNext plugin that decodes and encodes the image formats of gucefIMAGE for OgreNext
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

#include <string.h>

#include "OgrePlatform.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreMemoryAllocatorConfig.h"

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "OgreNextCodec_GucefIMAGE_CGucefImageNextConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The number of bytes of a row of the given width in the memory of an image of OgreNext: aligned to four bytes */
static size_t
GetAlignedRowBytes( UInt32 width, UInt32 bytesPerPixel )
{GUCEF_TRACE;

    const size_t rowBytes = (size_t) width * bytesPerPixel;
    return ( rowBytes + 3 ) & ~( (size_t) 3 );
}

/*-------------------------------------------------------------------------*/

/** Copies a row of pixels, and when the destination has one channel more than the source, fills it with 'extraChannel' */
static void
CopyRow( const UInt8* source              ,
         UInt8* destination               ,
         UInt32 width                     ,
         UInt32 sourcePixelBytes          ,
         UInt32 destinationPixelBytes     ,
         const UInt8* extraChannel        )
{GUCEF_TRACE;

    if ( sourcePixelBytes == destinationPixelBytes )
    {
        memcpy( destination, source, (size_t) width * sourcePixelBytes );
        return;
    }

    const UInt32 extraBytes = destinationPixelBytes - sourcePixelBytes;
    for ( UInt32 x=0; x<width; ++x )
    {
        memcpy( destination, source, sourcePixelBytes );
        memcpy( destination + sourcePixelBytes, extraChannel, extraBytes );
        source += sourcePixelBytes;
        destination += destinationPixelBytes;
    }
}

/*-------------------------------------------------------------------------*/

/** The bytes of the maximum alpha for a component of the data type: all bits set for integers, 1.0 for floating point */
static void
GetOpaqueChannel( TBuildinDataType componentDataType, UInt8* channel )
{GUCEF_TRACE;

    memset( channel, 0xFF, 4 );
    if ( DATATYPE_LE_FLOAT32 == componentDataType || DATATYPE_BE_FLOAT32 == componentDataType )
    {
        const Float32 one = 1.0f;
        memcpy( channel, &one, sizeof( one ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Ogre::PixelFormatGpu
CGucefImageNextConverter::ToPixelFormatGpu( IMAGE::TPixelStorageFormat storageFormat ,
                                            TBuildinDataType componentDataType       ,
                                            bool& isExpanded                         )
{GUCEF_TRACE;

    #if OGRE_ENDIAN == OGRE_ENDIAN_LITTLE
    const TBuildinDataType uint16Type = DATATYPE_LE_UINT16;
    const TBuildinDataType float32Type = DATATYPE_LE_FLOAT32;
    #else
    const TBuildinDataType uint16Type = DATATYPE_BE_UINT16;
    const TBuildinDataType float32Type = DATATYPE_BE_FLOAT32;
    #endif

    isExpanded = false;
    if ( DATATYPE_UINT8 == componentDataType )
    {
        switch ( storageFormat )
        {
            case IMAGE::PSF_RGBA :                          return Ogre::PFG_RGBA8_UNORM;
            case IMAGE::PSF_BGRA :                          return Ogre::PFG_BGRA8_UNORM;
            case IMAGE::PSF_RGB :                           isExpanded = true; return Ogre::PFG_RGBA8_UNORM;
            case IMAGE::PSF_BGR :                           isExpanded = true; return Ogre::PFG_BGRA8_UNORM;
            case IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE :
            case IMAGE::PSF_SINGLE_CHANNEL_STD_LUMINANCE :
            case IMAGE::PSF_SINGLE_CHANNEL_RED :            return Ogre::PFG_R8_UNORM;
            case IMAGE::PSF_SINGLE_CHANNEL_ALPHA :          return Ogre::PFG_A8_UNORM;
            case IMAGE::PSF_LUMINANCE_ALPHA :               return Ogre::PFG_RG8_UNORM;
            default :                                       return Ogre::PFG_UNKNOWN;
        }
    }
    if ( uint16Type == componentDataType )
    {
        switch ( storageFormat )
        {
            case IMAGE::PSF_RGBA :                          return Ogre::PFG_RGBA16_UNORM;
            case IMAGE::PSF_RGB :                           isExpanded = true; return Ogre::PFG_RGBA16_UNORM;
            case IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE :
            case IMAGE::PSF_SINGLE_CHANNEL_STD_LUMINANCE :  return Ogre::PFG_R16_UNORM;
            default :                                       return Ogre::PFG_UNKNOWN;
        }
    }
    if ( float32Type == componentDataType )
    {
        switch ( storageFormat )
        {
            case IMAGE::PSF_RGBA :                          return Ogre::PFG_RGBA32_FLOAT;
            case IMAGE::PSF_RGB :                           isExpanded = true; return Ogre::PFG_RGBA32_FLOAT;
            case IMAGE::PSF_SINGLE_CHANNEL_RED :
            case IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE :
            case IMAGE::PSF_SINGLE_CHANNEL_STD_LUMINANCE :  return Ogre::PFG_R32_FLOAT;
            default :                                       return Ogre::PFG_UNKNOWN;
        }
    }
    return Ogre::PFG_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

bool
CGucefImageNextConverter::FromPixelFormatGpu( Ogre::PixelFormatGpu format               ,
                                              IMAGE::TPixelStorageFormat& storageFormat ,
                                              TBuildinDataType& componentDataType       )
{GUCEF_TRACE;

    componentDataType = DATATYPE_UINT8;
    switch ( format )
    {
        case Ogre::PFG_RGBA8_UNORM :
        case Ogre::PFG_RGBA8_UNORM_SRGB :   { storageFormat = IMAGE::PSF_RGBA; return true; }
        case Ogre::PFG_BGRA8_UNORM :
        case Ogre::PFG_BGRA8_UNORM_SRGB :   { storageFormat = IMAGE::PSF_BGRA; return true; }
        case Ogre::PFG_R8_UNORM :           { storageFormat = IMAGE::PSF_SINGLE_CHANNEL_RED; return true; }
        case Ogre::PFG_A8_UNORM :           { storageFormat = IMAGE::PSF_SINGLE_CHANNEL_ALPHA; return true; }
        case Ogre::PFG_RG8_UNORM :          { storageFormat = IMAGE::PSF_LUMINANCE_ALPHA; return true; }
        default :                           { return false; }
    }
}

/*-------------------------------------------------------------------------*/

bool
CGucefImageNextConverter::ToImageData( const IMAGE::CImage& source           ,
                                       Ogre::ImageCodec2::ImageData2& target ,
                                       Ogre::String& problem                 )
{GUCEF_TRACE;

    const UInt32 frameCount = source.GetFrameCount();
    if ( 0 == frameCount )
    {
        problem = "the decoded image has no frames";
        return false;
    }

    // a cube map is six faces, six frames of an animation are not
    const bool isCubeMap = 6 == frameCount && !source.IsAnimation();
    const UInt32 faceCount = isCubeMap ? 6 : 1;
    if ( frameCount > 1 && !isCubeMap )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CGucefImageNextConverter: image has " << frameCount << " frames, the first one is used" );
    }

    IMAGE::TPixelMapPtr base;
    if ( !source.TryGetPixelMap( 0, 0, base ) || base.IsNULL() )
    {
        problem = "the decoded image has no pixels";
        return false;
    }
    if ( IMAGE::PSF_PALETTE_INDICES == base->GetPixelStorageFormat() )
    {
        problem = "the decoded image holds palette indices, the palette is not part of the pixel map";
        return false;
    }
    const UInt32 width = base->GetWidthInPixels();
    const UInt32 height = base->GetHeightInPixels();
    if ( 0 == width || 0 == height )
    {
        problem = "the decoded image is empty";
        return false;
    }

    // the format of the first level is the format of all, formats without a pixel format of the GPU become 8 bit RGBA
    IMAGE::TPixelStorageFormat storageFormat = base->GetPixelStorageFormat();
    TBuildinDataType dataType = base->GetPixelComponentDataType();
    bool isExpanded = false;
    Ogre::PixelFormatGpu gpuFormat = ToPixelFormatGpu( storageFormat, dataType, isExpanded );
    if ( Ogre::PFG_UNKNOWN == gpuFormat )
    {
        storageFormat = IMAGE::PSF_RGBA;
        dataType = DATATYPE_UINT8;
        gpuFormat = Ogre::PFG_RGBA8_UNORM;
        isExpanded = false;
    }

    // the levels every face has, as far as they are the halved size of the one before
    UInt32 levelCount = source.GetMipmapLevels( 0 );
    for ( UInt32 face=1; face<faceCount; ++face )
    {
        const UInt32 faceLevels = source.GetMipmapLevels( face );
        if ( faceLevels < levelCount )
            levelCount = faceLevels;
    }
    if ( 0 == levelCount )
        levelCount = 1;
    const UInt32 maxLevels = Ogre::PixelFormatGpuUtils::getMaxMipmapCount( width, height );
    if ( levelCount > maxLevels )
        levelCount = maxLevels;

    UInt32 validLevels = 1;
    for ( UInt32 level=1; level<levelCount; ++level )
    {
        const UInt32 expectedWidth = ( width >> level ) > 0 ? ( width >> level ) : 1;
        const UInt32 expectedHeight = ( height >> level ) > 0 ? ( height >> level ) : 1;
        bool levelIsValid = true;
        for ( UInt32 face=0; face<faceCount && levelIsValid; ++face )
        {
            IMAGE::TPixelMapPtr levelMap;
            levelIsValid = source.TryGetPixelMap( face, level, levelMap ) && !levelMap.IsNULL() &&
                           levelMap->GetWidthInPixels() == expectedWidth && levelMap->GetHeightInPixels() == expectedHeight;
        }
        if ( !levelIsValid )
            break;
        validLevels = level + 1;
    }

    // every face and level in the one format
    GUCEF::vector< IMAGE::TPixelMapPtr > maps;
    maps.reserve( (size_t) faceCount * validLevels );
    for ( UInt32 face=0; face<faceCount; ++face )
    {
        for ( UInt32 level=0; level<validLevels; ++level )
        {
            IMAGE::TPixelMapPtr map;
            if ( !source.TryGetPixelMap( face, level, map ) || map.IsNULL() )
            {
                problem = "a level of the decoded image has no pixels";
                return false;
            }
            if ( map->GetPixelStorageFormat() != storageFormat || map->GetPixelComponentDataType() != dataType )
            {
                IMAGE::TPixelMapPtr converted;
                if ( !map->ConvertFormatTo( storageFormat, dataType, converted ) || converted.IsNULL() )
                {
                    problem = "a level of the decoded image could not be converted to the pixel format of its first level";
                    return false;
                }
                map = converted;
            }
            maps.push_back( map );
        }
    }

    const UInt32 destinationPixelBytes = Ogre::PixelFormatGpuUtils::getBytesPerPixel( gpuFormat );
    const UInt32 sourcePixelBytes = maps[ 0 ]->GetSizeOfPixelInBytes();
    if ( sourcePixelBytes > destinationPixelBytes || ( !isExpanded && sourcePixelBytes != destinationPixelBytes ) )
    {
        problem = "the pixels of the decoded image do not fit the pixel format of the GPU";
        return false;
    }
    UInt8 extraChannel[ 4 ];
    GetOpaqueChannel( dataType, extraChannel );

    // the memory of all levels: the levels one after the other, each with the slices one after the other
    size_t totalBytes = 0;
    for ( UInt32 level=0; level<validLevels; ++level )
    {
        const UInt32 levelWidth = ( width >> level ) > 0 ? ( width >> level ) : 1;
        const UInt32 levelHeight = ( height >> level ) > 0 ? ( height >> level ) : 1;
        totalBytes += GetAlignedRowBytes( levelWidth, destinationPixelBytes ) * levelHeight * faceCount;
    }

    void* memory = OGRE_MALLOC_SIMD( totalBytes, Ogre::MEMCATEGORY_RESOURCE );
    if ( GUCEF_NULL == memory )
    {
        problem = "the memory for the pixels could not be allocated";
        return false;
    }
    memset( memory, 0, totalBytes );

    // the image data owns the memory from here on
    if ( target.freeOnDestruction && GUCEF_NULL != target.box.data )
        OGRE_FREE_SIMD( target.box.data, Ogre::MEMCATEGORY_RESOURCE );
    target.box = Ogre::TextureBox( width, height, 1, faceCount, destinationPixelBytes,
                                   (Ogre::uint32) GetAlignedRowBytes( width, destinationPixelBytes ),
                                   GetAlignedRowBytes( width, destinationPixelBytes ) * height );
    target.box.data = memory;
    target.textureType = isCubeMap ? Ogre::TextureTypes::TypeCube : Ogre::TextureTypes::Type2D;
    target.format = gpuFormat;
    target.numMipmaps = (Ogre::uint8) validLevels;
    target.freeOnDestruction = true;

    UInt8* levelStart = static_cast< UInt8* >( memory );
    for ( UInt32 level=0; level<validLevels; ++level )
    {
        const UInt32 levelWidth = ( width >> level ) > 0 ? ( width >> level ) : 1;
        const UInt32 levelHeight = ( height >> level ) > 0 ? ( height >> level ) : 1;
        const size_t rowBytes = GetAlignedRowBytes( levelWidth, destinationPixelBytes );
        const size_t sliceBytes = rowBytes * levelHeight;
        for ( UInt32 face=0; face<faceCount; ++face )
        {
            const IMAGE::TPixelMapPtr& map = maps[ (size_t) face * validLevels + level ];
            if ( map->GetWidthInPixels() != levelWidth || map->GetHeightInPixels() != levelHeight ||
                 map->GetSizeOfPixelInBytes() != sourcePixelBytes )
            {
                problem = "a level of the decoded image does not have the size of the OgreNext image";
                return false;
            }

            UInt8* slice = levelStart + face * sliceBytes;
            for ( UInt32 row=0; row<levelHeight; ++row )
            {
                CopyRow( static_cast< const UInt8* >( map->GetDataAtScanLine( row ) ), slice + row * rowBytes,
                         levelWidth, sourcePixelBytes, destinationPixelBytes, extraChannel );
            }
        }
        levelStart += sliceBytes * faceCount;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGucefImageNextConverter::FromImageData( const Ogre::ImageCodec2::ImageData2& source ,
                                         IMAGE::CImage& target                       ,
                                         Ogre::String& problem                       )
{GUCEF_TRACE;

    const Ogre::TextureBox& box = source.box;
    if ( GUCEF_NULL == box.data || 0 == box.width || 0 == box.height )
    {
        problem = "the OgreNext image has no pixels";
        return false;
    }
    if ( box.isCompressed() || Ogre::PixelFormatGpuUtils::isCompressed( source.format ) )
    {
        problem = "the OgreNext image is in a compressed pixel format of the GPU";
        return false;
    }

    // formats of gucefIMAGE are the byte formats: every other format of the GPU is not written
    IMAGE::TPixelStorageFormat storageFormat = IMAGE::PSF_UNKNOWN;
    TBuildinDataType dataType = DATATYPE_UINT8;
    if ( !FromPixelFormatGpu( source.format, storageFormat, dataType ) )
    {
        problem = "the pixel format of the OgreNext image cannot be converted";
        return false;
    }

    // the rows of the image go together without padding, the pixel map keeps them that way
    const size_t pixelBytes = box.bytesPerPixel;
    const size_t rowBytes = (size_t) box.width * pixelBytes;
    GUCEF::vector< UInt8 > packed;
    packed.resize( rowBytes * box.height );
    const UInt8* sourceData = static_cast< const UInt8* >( box.data );
    for ( size_t row=0; row<box.height; ++row )
    {
        memcpy( &packed[ row * rowBytes ], sourceData + row * (size_t) box.bytesPerRow, rowBytes );
    }

    IMAGE::TPixelMapPtr map( GUCEF_NEW IMAGE::CPixelMap( &packed[ 0 ], box.width, box.height, storageFormat, dataType ) );
    target.Assign( map );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
