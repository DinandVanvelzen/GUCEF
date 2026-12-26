/*
 *  imgpluginWEBP: GUCEF image codec plugin providing support for WebP images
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

#include <ctype.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "webp/decode.h"
#include "webp/demux.h"
#include "webp/encode.h"
#include "webp/mux.h"

#include "imgpluginWEBP.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

#define IMGPLUGIN_WEBP_MAJOR_VERSION       0
#define IMGPLUGIN_WEBP_MINOR_VERSION       1
#define IMGPLUGIN_WEBP_PATCH_VERSION       0
#define IMGPLUGIN_WEBP_RELEASE_VERSION     0

static const char* supportedTypes[] = {
    "webp"
};

static const UInt32 codecCount = (UInt32) ( sizeof( supportedTypes ) / sizeof( supportedTypes[ 0 ] ) );

static const UInt32 ReadChunkSize = 4096;
static const UInt32 MaxWebPDimension = 16384;
static const float DefaultQuality = 80.0f;
static const int DefaultLossless = 0;

static CORE::TCodecPluginLink* codecLinks = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL HELPERS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SWebPEncodeOptions
{
    float quality;
    int lossless;
};

struct SFrameRect
{
    UInt32 x;
    UInt32 y;
    UInt32 width;
    UInt32 height;
};

/*---------------------------------------------------------------------------*/

static void
SetErrorMessage( CORE::TCodecErrorInfo* error, const char* message )
{
    size_t len = 0;

    if ( GUCEF_NULL == error || GUCEF_NULL == message || error->structSize < sizeof( CORE::TCodecErrorInfo ) )
        return;

    len = strlen( message );
    if ( len >= GUCEF_CODEC_ERRORINFO_MESSAGE_SIZE )
        len = GUCEF_CODEC_ERRORINFO_MESSAGE_SIZE - 1;

    memcpy( error->message, message, len );
    error->message[ len ] = '\0';
}

/*---------------------------------------------------------------------------*/

static bool
EqualsIgnoreCase( const char* a, const char* b )
{
    if ( GUCEF_NULL == a || GUCEF_NULL == b )
        return false;

    while ( '\0' != *a && '\0' != *b )
    {
        if ( tolower( (unsigned char) *a ) != tolower( (unsigned char) *b ) )
            return false;
        ++a;
        ++b;
    }
    return *a == *b;
}

/*---------------------------------------------------------------------------*/

static bool
IsSupportedCodecType( const char* codecType )
{
    UInt32 i = 0;
    for ( i = 0; i < codecCount; ++i )
    {
        if ( EqualsIgnoreCase( codecType, supportedTypes[ i ] ) )
            return true;
    }
    return false;
}

/*---------------------------------------------------------------------------*/

static UInt32
GetBytesPerPixel( Int32 pixelStorageFormat, Int32 pixelComponentDataType )
{
    if ( GUCEF_DATATYPE_UINT8 != pixelComponentDataType )
        return 0;

    switch ( pixelStorageFormat )
    {
        case PSF_RGB:
        case PSF_BGR:
            return 3;
        case PSF_RGBA:
        case PSF_BGRA:
            return 4;
        default:
            return 0;
    }
}

/*---------------------------------------------------------------------------*/

static bool
GetParam( const CORE::TVariantMapApi* params, const char* name, CORE::TVariantData* outValue )
{
    CORE::TVariantData key;

    if ( GUCEF_NULL == params || GUCEF_NULL == params->at_key || GUCEF_NULL == name || GUCEF_NULL == outValue )
        return false;

    memset( &key, 0, sizeof( key ) );
    key.containedType = GUCEF_DATATYPE_ASCII_STRING;
    key.union_data.heap_data.union_data.const_char_heap_data = name;
    key.union_data.heap_data.heap_data_size = (UInt32) strlen( name ) + 1;
    key.union_data.heap_data.heap_data_is_linked = 1;

    memset( outValue, 0, sizeof( *outValue ) );
    params->at_key( params->privateData, &key, outValue );
    return GUCEF_DATATYPE_UNKNOWN != outValue->containedType;
}

/*---------------------------------------------------------------------------*/

static bool
ReadStringParam( const CORE::TVariantData* value, char* outBuffer, size_t outCapacity )
{
    const char* src = GUCEF_NULL;
    size_t len = 0;

    if ( GUCEF_NULL == value || GUCEF_NULL == outBuffer || 0 == outCapacity )
        return false;

    if ( GUCEF_DATATYPE_ASCII_STRING != value->containedType &&
         GUCEF_DATATYPE_UTF8_STRING != value->containedType &&
         GUCEF_DATATYPE_BOOLEAN_ASCII_STRING != value->containedType &&
         GUCEF_DATATYPE_BOOLEAN_UTF8_STRING != value->containedType )
    {
        return false;
    }

    src = value->union_data.heap_data.union_data.const_char_heap_data;
    if ( GUCEF_NULL == src )
        return false;

    len = (size_t) value->union_data.heap_data.heap_data_size;
    while ( len > 0 && '\0' == src[ len - 1 ] )
        --len;

    if ( len >= outCapacity )
        len = outCapacity - 1;

    memcpy( outBuffer, src, len );
    outBuffer[ len ] = '\0';
    return true;
}

/*---------------------------------------------------------------------------*/

static bool
TryParseFloatParam( const CORE::TVariantData* value, float* outValue )
{
    char text[ 64 ];
    char* endPtr = GUCEF_NULL;
    double parsed = 0.0;

    if ( GUCEF_NULL == value || GUCEF_NULL == outValue )
        return false;

    switch ( value->containedType )
    {
        case GUCEF_DATATYPE_FLOAT32: *outValue = value->union_data.float32_data; return true;
        case GUCEF_DATATYPE_FLOAT64: *outValue = (float) value->union_data.float64_data; return true;
        case GUCEF_DATATYPE_INT8:    *outValue = (float) value->union_data.int8_data; return true;
        case GUCEF_DATATYPE_UINT8:   *outValue = (float) value->union_data.uint8_data; return true;
        case GUCEF_DATATYPE_INT16:   *outValue = (float) value->union_data.int16_data; return true;
        case GUCEF_DATATYPE_UINT16:  *outValue = (float) value->union_data.uint16_data; return true;
        case GUCEF_DATATYPE_INT32:   *outValue = (float) value->union_data.int32_data; return true;
        case GUCEF_DATATYPE_UINT32:  *outValue = (float) value->union_data.uint32_data; return true;
        case GUCEF_DATATYPE_INT64:   *outValue = (float) value->union_data.int64_data; return true;
        case GUCEF_DATATYPE_UINT64:  *outValue = (float) value->union_data.uint64_data; return true;
        default:
            break;
    }

    if ( ReadStringParam( value, text, sizeof( text ) ) && '\0' != text[ 0 ] )
    {
        parsed = strtod( text, &endPtr );
        if ( endPtr != text )
        {
            *outValue = (float) parsed;
            return true;
        }
    }
    return false;
}

/*---------------------------------------------------------------------------*/

static bool
TryParseBoolParam( const CORE::TVariantData* value, int* outValue )
{
    char text[ 64 ];
    float floatVal = 0.0f;

    if ( GUCEF_NULL == value || GUCEF_NULL == outValue )
        return false;

    switch ( value->containedType )
    {
        case GUCEF_DATATYPE_BOOLEAN:
        case GUCEF_DATATYPE_BOOLEAN_INT32:
            *outValue = ( 0 != value->union_data.int32_data ) ? 1 : 0;
            return true;
        case GUCEF_DATATYPE_INT8:   *outValue = ( 0 != value->union_data.int8_data ) ? 1 : 0; return true;
        case GUCEF_DATATYPE_UINT8:  *outValue = ( 0 != value->union_data.uint8_data ) ? 1 : 0; return true;
        case GUCEF_DATATYPE_INT16:  *outValue = ( 0 != value->union_data.int16_data ) ? 1 : 0; return true;
        case GUCEF_DATATYPE_UINT16: *outValue = ( 0 != value->union_data.uint16_data ) ? 1 : 0; return true;
        case GUCEF_DATATYPE_INT32:  *outValue = ( 0 != value->union_data.int32_data ) ? 1 : 0; return true;
        case GUCEF_DATATYPE_UINT32: *outValue = ( 0 != value->union_data.uint32_data ) ? 1 : 0; return true;
        case GUCEF_DATATYPE_INT64:  *outValue = ( 0 != value->union_data.int64_data ) ? 1 : 0; return true;
        case GUCEF_DATATYPE_UINT64: *outValue = ( 0 != value->union_data.uint64_data ) ? 1 : 0; return true;
        case GUCEF_DATATYPE_FLOAT32:
        case GUCEF_DATATYPE_FLOAT64:
            if ( TryParseFloatParam( value, &floatVal ) )
            {
                *outValue = ( 0.0f != floatVal ) ? 1 : 0;
                return true;
            }
            return false;
        default:
            break;
    }

    if ( ReadStringParam( value, text, sizeof( text ) ) )
    {
        if ( EqualsIgnoreCase( text, "1" ) ||
             EqualsIgnoreCase( text, "true" ) ||
             EqualsIgnoreCase( text, "yes" ) ||
             EqualsIgnoreCase( text, "on" ) )
        {
            *outValue = 1;
            return true;
        }
        if ( EqualsIgnoreCase( text, "0" ) ||
             EqualsIgnoreCase( text, "false" ) ||
             EqualsIgnoreCase( text, "no" ) ||
             EqualsIgnoreCase( text, "off" ) )
        {
            *outValue = 0;
            return true;
        }
    }
    return false;
}

/*---------------------------------------------------------------------------*/

static void
ReadEncodeOptions( const CORE::TVariantMapApi* params, SWebPEncodeOptions* options )
{
    CORE::TVariantData value;
    float quality = DefaultQuality;
    int lossless = DefaultLossless;

    options->quality = DefaultQuality;
    options->lossless = DefaultLossless;

    if ( GetParam( params, "quality", &value ) && TryParseFloatParam( &value, &quality ) )
    {
        if ( quality < 0.0f )
            quality = 0.0f;
        else if ( quality > 100.0f )
            quality = 100.0f;
        options->quality = quality;
    }

    if ( GetParam( params, "lossless", &value ) && TryParseBoolParam( &value, &lossless ) )
    {
        options->lossless = lossless ? 1 : 0;
    }
}

/*---------------------------------------------------------------------------*/

static bool
ReadAllInput( CORE::TIOAccess* input, UInt8** outData, size_t* outSize )
{
    UInt8* buffer = GUCEF_NULL;
    size_t capacity = 0;
    size_t totalSize = 0;

    if ( GUCEF_NULL == input || GUCEF_NULL == input->read || GUCEF_NULL == outData || GUCEF_NULL == outSize )
        return false;

    *outData = GUCEF_NULL;
    *outSize = 0;

    for ( ;; )
    {
        UInt32 bytesRead = 0;
        if ( totalSize + ReadChunkSize > capacity )
        {
            size_t newCapacity = ( 0 == capacity ) ? ReadChunkSize : ( capacity * 2 );
            UInt8* newBuffer = GUCEF_NULL;
            if ( newCapacity < capacity || newCapacity < totalSize + ReadChunkSize )
            {
                GUCEF_FREE( buffer );
                return false;
            }
            newBuffer = (UInt8*) GUCEF_REALLOC( buffer, newCapacity );
            if ( GUCEF_NULL == newBuffer )
            {
                GUCEF_FREE( buffer );
                return false;
            }
            buffer = newBuffer;
            capacity = newCapacity;
        }

        bytesRead = input->read( input, buffer + totalSize, 1, ReadChunkSize );
        totalSize += (size_t) bytesRead;
        if ( bytesRead < ReadChunkSize )
            break;
    }

    if ( 0 == totalSize )
    {
        GUCEF_FREE( buffer );
        return false;
    }

    *outData = buffer;
    *outSize = totalSize;
    return true;
}

/*---------------------------------------------------------------------------*/

static void
ClearCanvasRect( UInt8* canvas, UInt32 canvasWidth, UInt32 canvasHeight, const SFrameRect* rect )
{
    UInt32 y = 0;
    UInt32 xEnd = 0;
    UInt32 yEnd = 0;
    UInt32 rowBytes = 0;

    if ( GUCEF_NULL == canvas || GUCEF_NULL == rect )
        return;
    if ( rect->x >= canvasWidth || rect->y >= canvasHeight || 0 == rect->width || 0 == rect->height )
        return;

    xEnd = ( rect->width > canvasWidth - rect->x ) ? canvasWidth : ( rect->x + rect->width );
    yEnd = ( rect->height > canvasHeight - rect->y ) ? canvasHeight : ( rect->y + rect->height );
    rowBytes = ( xEnd - rect->x ) * 4;

    for ( y = rect->y; y < yEnd; ++y )
    {
        memset( canvas + ( (size_t) y * canvasWidth + rect->x ) * 4, 0, rowBytes );
    }
}

/*---------------------------------------------------------------------------*/

static void
BlendPixelOver( const UInt8* src, UInt8* dst )
{
    UInt32 srcA = src[ 3 ];
    UInt32 dstA = dst[ 3 ];
    UInt32 invSrcA = 255U - srcA;
    UInt32 outA = 0;
    UInt32 dstWeight = 0;
    UInt32 c = 0;

    if ( 255U == srcA || 0U == dstA )
    {
        dst[ 0 ] = src[ 0 ];
        dst[ 1 ] = src[ 1 ];
        dst[ 2 ] = src[ 2 ];
        dst[ 3 ] = src[ 3 ];
        return;
    }
    if ( 0U == srcA )
        return;

    /* WebP non-premultiplied source-over alpha compositing */
    outA = srcA + ( ( dstA * invSrcA + 127U ) / 255U );
    if ( 0U == outA )
    {
        dst[ 0 ] = 0;
        dst[ 1 ] = 0;
        dst[ 2 ] = 0;
        dst[ 3 ] = 0;
        return;
    }
    if ( outA > 255U )
        outA = 255U;

    dstWeight = ( dstA * invSrcA + 127U ) / 255U;
    for ( c = 0; c < 3; ++c )
    {
        UInt32 blended = ( (UInt32) src[ c ] * srcA + (UInt32) dst[ c ] * dstWeight + ( outA / 2U ) ) / outA;
        dst[ c ] = (UInt8) ( blended > 255U ? 255U : blended );
    }
    dst[ 3 ] = (UInt8) outA;
}

/*---------------------------------------------------------------------------*/

static void
CompositeFrameOntoCanvas( UInt8* canvas,
                          UInt32 canvasWidth,
                          UInt32 canvasHeight,
                          const UInt8* frameRgba,
                          UInt32 frameWidth,
                          UInt32 frameHeight,
                          Int32 xOffset,
                          Int32 yOffset,
                          WebPMuxAnimBlend blendMethod,
                          SFrameRect* outClippedRect )
{
    Int32 dstStartX = xOffset < 0 ? 0 : xOffset;
    Int32 dstStartY = yOffset < 0 ? 0 : yOffset;
    Int32 srcStartX = xOffset < 0 ? -xOffset : 0;
    Int32 srcStartY = yOffset < 0 ? -yOffset : 0;
    UInt32 copyWidth = 0;
    UInt32 copyHeight = 0;
    UInt32 row = 0;
    UInt32 col = 0;

    outClippedRect->x = 0;
    outClippedRect->y = 0;
    outClippedRect->width = 0;
    outClippedRect->height = 0;

    if ( (UInt32) dstStartX >= canvasWidth || (UInt32) dstStartY >= canvasHeight )
        return;
    if ( (UInt32) srcStartX >= frameWidth || (UInt32) srcStartY >= frameHeight )
        return;

    copyWidth = frameWidth - (UInt32) srcStartX;
    if ( copyWidth > canvasWidth - (UInt32) dstStartX )
        copyWidth = canvasWidth - (UInt32) dstStartX;

    copyHeight = frameHeight - (UInt32) srcStartY;
    if ( copyHeight > canvasHeight - (UInt32) dstStartY )
        copyHeight = canvasHeight - (UInt32) dstStartY;

    if ( WEBP_MUX_NO_BLEND == blendMethod )
    {
        for ( row = 0; row < copyHeight; ++row )
        {
            const UInt8* srcRow = frameRgba + ( (size_t) ( srcStartY + row ) * frameWidth + srcStartX ) * 4;
            UInt8* dstRow = canvas + ( (size_t) ( dstStartY + row ) * canvasWidth + dstStartX ) * 4;
            memcpy( dstRow, srcRow, (size_t) copyWidth * 4 );
        }
    }
    else
    {
        for ( row = 0; row < copyHeight; ++row )
        {
            const UInt8* srcRow = frameRgba + ( (size_t) ( srcStartY + row ) * frameWidth + srcStartX ) * 4;
            UInt8* dstRow = canvas + ( (size_t) ( dstStartY + row ) * canvasWidth + dstStartX ) * 4;
            for ( col = 0; col < copyWidth; ++col )
            {
                BlendPixelOver( srcRow + col * 4, dstRow + col * 4 );
            }
        }
    }

    outClippedRect->x = (UInt32) dstStartX;
    outClippedRect->y = (UInt32) dstStartY;
    outClippedRect->width = copyWidth;
    outClippedRect->height = copyHeight;
}

/*---------------------------------------------------------------------------*/

static bool
AllocateSingleLevelFrame( TImageFrame* frame,
                          UInt32 width,
                          UInt32 height,
                          TPixelStorageFormat storageFormat,
                          UInt32 durationInMs )
{
    UInt32 bytesPerPixel = ( PSF_RGBA == storageFormat ) ? 4 : 3;
    UInt64 bufferSize = (UInt64) width * (UInt64) height * (UInt64) bytesPerPixel;
    TImageMipMapLevel* mipLevel = GUCEF_NULL;

    if ( 0 == bufferSize || bufferSize > GUCEF_UINT32MAX )
        return false;

    mipLevel = (TImageMipMapLevel*) GUCEF_CALLOC( 1, sizeof( TImageMipMapLevel ) );
    if ( GUCEF_NULL == mipLevel )
        return false;

    mipLevel->pixelData = GUCEF_MALLOC( (size_t) bufferSize );
    if ( GUCEF_NULL == mipLevel->pixelData )
    {
        GUCEF_FREE( mipLevel );
        return false;
    }

    frame->version = GUCEF_IMAGE_TIMAGEFRAME_VERSION;
    frame->frameInfo.version = GUCEF_IMAGE_TIMAGEFRAMEINFO_VERSION;
    frame->frameInfo.nrOfMipmapLevels = 1;
    frame->frameInfo.frameDurationInMs = durationInMs;
    frame->mipmapLevel = mipLevel;

    mipLevel->version = GUCEF_IMAGE_TIMAGEMIPMAPLEVEL_VERSION;
    mipLevel->mipLevelInfo.version = GUCEF_IMAGE_TIMAGEMIPMAPLEVELINFO_VERSION;
    mipLevel->mipLevelInfo.pixelComponentDataType = GUCEF_DATATYPE_UINT8;
    mipLevel->mipLevelInfo.frameWidth = width;
    mipLevel->mipLevelInfo.frameHeight = height;
    mipLevel->mipLevelInfo.pixelStorageFormat = (Int32) storageFormat;
    mipLevel->pixelDataSizeInBytes = (UInt32) bufferSize;

    return true;
}

/*---------------------------------------------------------------------------*/

static TImage*
DecodeSingleFrameWebP( const UInt8* data, size_t dataSize, const WebPBitstreamFeatures* features )
{
    UInt32 width = (UInt32) features->width;
    UInt32 height = (UInt32) features->height;
    TPixelStorageFormat storageFormat = features->has_alpha ? PSF_RGBA : PSF_RGB;
    UInt32 bytesPerPixel = features->has_alpha ? 4 : 3;
    int stride = (int) ( width * bytesPerPixel );
    TImage* image = GUCEF_NULL;
    UInt8* decoded = GUCEF_NULL;

    if ( 0 == width || 0 == height || width > MaxWebPDimension || height > MaxWebPDimension )
        return GUCEF_NULL;

    image = (TImage*) GUCEF_CALLOC( 1, sizeof( TImage ) );
    if ( GUCEF_NULL == image )
        return GUCEF_NULL;

    image->version = GUCEF_IMAGE_TIMAGE_VERSION;
    image->imageInfo.version = GUCEF_IMAGE_TIMAGEINFO_VERSION;
    image->imageInfo.nrOfFramesInImage = 1;
    image->imageInfo.loopCount = 0;

    image->frames = (TImageFrame*) GUCEF_CALLOC( 1, sizeof( TImageFrame ) );
    if ( GUCEF_NULL == image->frames )
    {
        GUCEF_FREE( image );
        return GUCEF_NULL;
    }

    if ( !AllocateSingleLevelFrame( &image->frames[ 0 ], width, height, storageFormat, 0 ) )
    {
        GUCEF_FREE( image->frames );
        GUCEF_FREE( image );
        return GUCEF_NULL;
    }

    if ( features->has_alpha )
    {
        decoded = WebPDecodeRGBAInto( data,
                                      dataSize,
                                      (uint8_t*) image->frames[ 0 ].mipmapLevel[ 0 ].pixelData,
                                      (size_t) image->frames[ 0 ].mipmapLevel[ 0 ].pixelDataSizeInBytes,
                                      stride );
    }
    else
    {
        decoded = WebPDecodeRGBInto( data,
                                     dataSize,
                                     (uint8_t*) image->frames[ 0 ].mipmapLevel[ 0 ].pixelData,
                                     (size_t) image->frames[ 0 ].mipmapLevel[ 0 ].pixelDataSizeInBytes,
                                     stride );
    }

    if ( GUCEF_NULL == decoded )
    {
        IMGCODECPLUGIN_FreeImageStorage( image, GUCEF_NULL );
        return GUCEF_NULL;
    }

    return image;
}

/*---------------------------------------------------------------------------*/

static TImage*
DecodeAnimatedWebP( const UInt8* data, size_t dataSize )
{
    WebPData webpData;
    WebPDemuxer* demux = GUCEF_NULL;
    UInt32 canvasWidth = 0;
    UInt32 canvasHeight = 0;
    UInt32 loopCount = 0;
    UInt32 frameCount = 0;
    UInt64 canvasSizeBytes = 0;
    UInt8* canvas = GUCEF_NULL;
    TImage* image = GUCEF_NULL;
    WebPIterator iter;
    bool haveIter = false;
    UInt32 decodedCount = 0;
    SFrameRect prevRect;
    WebPMuxAnimDispose prevDispose = WEBP_MUX_DISPOSE_NONE;
    bool ok = false;

    memset( &webpData, 0, sizeof( webpData ) );
    memset( &iter, 0, sizeof( iter ) );
    memset( &prevRect, 0, sizeof( prevRect ) );

    webpData.bytes = data;
    webpData.size = dataSize;

    demux = WebPDemux( &webpData );
    if ( GUCEF_NULL == demux )
        return GUCEF_NULL;

    canvasWidth = (UInt32) WebPDemuxGetI( demux, WEBP_FF_CANVAS_WIDTH );
    canvasHeight = (UInt32) WebPDemuxGetI( demux, WEBP_FF_CANVAS_HEIGHT );
    loopCount = (UInt32) WebPDemuxGetI( demux, WEBP_FF_LOOP_COUNT );
    frameCount = (UInt32) WebPDemuxGetI( demux, WEBP_FF_FRAME_COUNT );

    if ( 0 == canvasWidth || 0 == canvasHeight ||
         canvasWidth > MaxWebPDimension || canvasHeight > MaxWebPDimension ||
         0 == frameCount )
    {
        goto Cleanup;
    }

    canvasSizeBytes = (UInt64) canvasWidth * (UInt64) canvasHeight * 4ULL;
    if ( 0 == canvasSizeBytes || canvasSizeBytes > GUCEF_UINT32MAX )
        goto Cleanup;

    canvas = (UInt8*) GUCEF_CALLOC( 1, (size_t) canvasSizeBytes );
    if ( GUCEF_NULL == canvas )
        goto Cleanup;

    image = (TImage*) GUCEF_CALLOC( 1, sizeof( TImage ) );
    if ( GUCEF_NULL == image )
        goto Cleanup;

    image->version = GUCEF_IMAGE_TIMAGE_VERSION;
    image->imageInfo.version = GUCEF_IMAGE_TIMAGEINFO_VERSION;
    image->imageInfo.nrOfFramesInImage = frameCount;
    image->imageInfo.loopCount = loopCount;

    image->frames = (TImageFrame*) GUCEF_CALLOC( frameCount, sizeof( TImageFrame ) );
    if ( GUCEF_NULL == image->frames )
    {
        GUCEF_FREE( image );
        image = GUCEF_NULL;
        goto Cleanup;
    }

    if ( !WebPDemuxGetFrame( demux, 1, &iter ) )
        goto Cleanup;
    haveIter = true;

    do
    {
        int frameW = 0;
        int frameH = 0;
        uint8_t* frameRgba = GUCEF_NULL;
        SFrameRect currRect;
        UInt32 durationMs = 0;

        if ( decodedCount >= frameCount )
            goto Cleanup;
        if ( !iter.complete || GUCEF_NULL == iter.fragment.bytes || 0 == iter.fragment.size )
            goto Cleanup;

        frameRgba = WebPDecodeRGBA( iter.fragment.bytes, iter.fragment.size, &frameW, &frameH );
        if ( GUCEF_NULL == frameRgba || frameW <= 0 || frameH <= 0 )
        {
            free( frameRgba );
            goto Cleanup;
        }

        if ( WEBP_MUX_DISPOSE_BACKGROUND == prevDispose )
            ClearCanvasRect( canvas, canvasWidth, canvasHeight, &prevRect );

        CompositeFrameOntoCanvas( canvas,
                                  canvasWidth,
                                  canvasHeight,
                                  frameRgba,
                                  (UInt32) frameW,
                                  (UInt32) frameH,
                                  iter.x_offset,
                                  iter.y_offset,
                                  iter.blend_method,
                                  &currRect );
        free( frameRgba );

        durationMs = ( iter.duration >= 0 ) ? (UInt32) iter.duration : 0;
        if ( !AllocateSingleLevelFrame( &image->frames[ decodedCount ],
                                        canvasWidth,
                                        canvasHeight,
                                        PSF_RGBA,
                                        durationMs ) )
        {
            goto Cleanup;
        }

        memcpy( image->frames[ decodedCount ].mipmapLevel[ 0 ].pixelData,
                canvas,
                (size_t) canvasSizeBytes );

        prevRect = currRect;
        prevDispose = iter.dispose_method;
        ++decodedCount;
    }
    while ( WebPDemuxNextFrame( &iter ) );

    if ( decodedCount != frameCount )
        goto Cleanup;

    ok = true;

Cleanup:
    if ( haveIter )
        WebPDemuxReleaseIterator( &iter );
    if ( GUCEF_NULL != demux )
        WebPDemuxDelete( demux );
    GUCEF_FREE( canvas );

    if ( !ok && GUCEF_NULL != image )
    {
        IMGCODECPLUGIN_FreeImageStorage( image, GUCEF_NULL );
        image = GUCEF_NULL;
    }
    return image;
}

/*---------------------------------------------------------------------------*/

static bool
EncodeSingleMipLevel( const TImageMipMapLevel* level,
                      const SWebPEncodeOptions* options,
                      UInt8** outBytes,
                      size_t* outSize )
{
    UInt32 width = 0;
    UInt32 height = 0;
    UInt32 bytesPerPixel = 0;
    UInt64 requiredBytes = 0;
    int stride = 0;
    const uint8_t* pixels = GUCEF_NULL;
    uint8_t* encoded = GUCEF_NULL;
    size_t encodedSize = 0;

    if ( GUCEF_NULL == level || GUCEF_NULL == options || GUCEF_NULL == outBytes || GUCEF_NULL == outSize )
        return false;
    if ( GUCEF_NULL == level->pixelData )
        return false;

    width = level->mipLevelInfo.frameWidth;
    height = level->mipLevelInfo.frameHeight;
    if ( 0 == width || 0 == height || width > MaxWebPDimension || height > MaxWebPDimension )
        return false;

    bytesPerPixel = GetBytesPerPixel( level->mipLevelInfo.pixelStorageFormat,
                                      level->mipLevelInfo.pixelComponentDataType );
    if ( 0 == bytesPerPixel )
        return false;

    requiredBytes = (UInt64) width * (UInt64) height * (UInt64) bytesPerPixel;
    if ( requiredBytes > (UInt64) level->pixelDataSizeInBytes || requiredBytes > (UInt64) INT_MAX )
        return false;
    if ( (UInt64) width * (UInt64) bytesPerPixel > (UInt64) INT_MAX )
        return false;

    stride = (int) ( width * bytesPerPixel );
    pixels = (const uint8_t*) level->pixelData;

    if ( 0 != options->lossless )
    {
        switch ( level->mipLevelInfo.pixelStorageFormat )
        {
            case PSF_RGB:
                encodedSize = WebPEncodeLosslessRGB( pixels, (int) width, (int) height, stride, &encoded );
                break;
            case PSF_RGBA:
                encodedSize = WebPEncodeLosslessRGBA( pixels, (int) width, (int) height, stride, &encoded );
                break;
            case PSF_BGR:
                encodedSize = WebPEncodeLosslessBGR( pixels, (int) width, (int) height, stride, &encoded );
                break;
            case PSF_BGRA:
                encodedSize = WebPEncodeLosslessBGRA( pixels, (int) width, (int) height, stride, &encoded );
                break;
            default:
                return false;
        }
    }
    else
    {
        switch ( level->mipLevelInfo.pixelStorageFormat )
        {
            case PSF_RGB:
                encodedSize = WebPEncodeRGB( pixels, (int) width, (int) height, stride, options->quality, &encoded );
                break;
            case PSF_RGBA:
                encodedSize = WebPEncodeRGBA( pixels, (int) width, (int) height, stride, options->quality, &encoded );
                break;
            case PSF_BGR:
                encodedSize = WebPEncodeBGR( pixels, (int) width, (int) height, stride, options->quality, &encoded );
                break;
            case PSF_BGRA:
                encodedSize = WebPEncodeBGRA( pixels, (int) width, (int) height, stride, options->quality, &encoded );
                break;
            default:
                return false;
        }
    }

    if ( 0 == encodedSize || GUCEF_NULL == encoded )
    {
        free( encoded );
        return false;
    }

    *outBytes = encoded;
    *outSize = encodedSize;
    return true;
}

/*---------------------------------------------------------------------------*/

static bool
WriteAllOutput( CORE::TIOAccess* output, const UInt8* data, size_t size )
{
    if ( GUCEF_NULL == output || GUCEF_NULL == output->write || GUCEF_NULL == data || 0 == size )
        return false;
    if ( size > GUCEF_UINT32MAX )
        return false;

    return 1 == output->write( output, data, (UInt32) size, 1 );
}

/*---------------------------------------------------------------------------*/

static bool
EncodeImageInternal( TImage* inputImage,
                     const CORE::TVariantMapApi* params,
                     CORE::TIOAccess* output )
{
    SWebPEncodeOptions options;
    UInt32 frameCount = 0;

    if ( GUCEF_NULL == inputImage || GUCEF_NULL == inputImage->frames || GUCEF_NULL == output )
        return false;

    frameCount = inputImage->imageInfo.nrOfFramesInImage;
    if ( 0 == frameCount )
        return false;

    ReadEncodeOptions( params, &options );

    if ( 1 == frameCount )
    {
        TImageFrame* frame = &inputImage->frames[ 0 ];
        UInt8* encodedBytes = GUCEF_NULL;
        size_t encodedSize = 0;
        bool wrote = false;

        if ( 0 == frame->frameInfo.nrOfMipmapLevels || GUCEF_NULL == frame->mipmapLevel )
            return false;

        if ( !EncodeSingleMipLevel( &frame->mipmapLevel[ 0 ], &options, &encodedBytes, &encodedSize ) )
            return false;

        wrote = WriteAllOutput( output, encodedBytes, encodedSize );
        free( encodedBytes );
        return wrote;
    }
    else
    {
        WebPMux* mux = GUCEF_NULL;
        WebPMuxAnimParams animParams;
        WebPData assembledData;
        UInt32 canvasWidth = 0;
        UInt32 canvasHeight = 0;
        UInt32 i = 0;
        bool ok = false;

        WebPDataInit( &assembledData );

        if ( 0 == inputImage->frames[ 0 ].frameInfo.nrOfMipmapLevels ||
             GUCEF_NULL == inputImage->frames[ 0 ].mipmapLevel )
        {
            return false;
        }

        canvasWidth = inputImage->frames[ 0 ].mipmapLevel[ 0 ].mipLevelInfo.frameWidth;
        canvasHeight = inputImage->frames[ 0 ].mipmapLevel[ 0 ].mipLevelInfo.frameHeight;
        if ( 0 == canvasWidth || 0 == canvasHeight ||
             canvasWidth > MaxWebPDimension || canvasHeight > MaxWebPDimension )
        {
            return false;
        }

        mux = WebPMuxNew();
        if ( GUCEF_NULL == mux )
            return false;

        if ( WEBP_MUX_OK != WebPMuxSetCanvasSize( mux, (int) canvasWidth, (int) canvasHeight ) )
            goto CleanupMux;

        memset( &animParams, 0, sizeof( animParams ) );
        animParams.bgcolor = 0;
        animParams.loop_count = (int) inputImage->imageInfo.loopCount;
        if ( WEBP_MUX_OK != WebPMuxSetAnimationParams( mux, &animParams ) )
            goto CleanupMux;

        for ( i = 0; i < frameCount; ++i )
        {
            TImageFrame* frame = &inputImage->frames[ i ];
            TImageMipMapLevel* level = GUCEF_NULL;
            UInt8* frameBytes = GUCEF_NULL;
            size_t frameSize = 0;
            WebPMuxFrameInfo muxFrame;
            WebPMuxError muxErr = WEBP_MUX_OK;

            if ( 0 == frame->frameInfo.nrOfMipmapLevels || GUCEF_NULL == frame->mipmapLevel )
                goto CleanupMux;

            level = &frame->mipmapLevel[ 0 ];
            if ( level->mipLevelInfo.frameWidth != canvasWidth ||
                 level->mipLevelInfo.frameHeight != canvasHeight )
            {
                goto CleanupMux;
            }

            if ( !EncodeSingleMipLevel( level, &options, &frameBytes, &frameSize ) )
                goto CleanupMux;

            memset( &muxFrame, 0, sizeof( muxFrame ) );
            muxFrame.bitstream.bytes = frameBytes;
            muxFrame.bitstream.size = frameSize;
            muxFrame.x_offset = 0;
            muxFrame.y_offset = 0;
            muxFrame.duration = (int) frame->frameInfo.frameDurationInMs;
            muxFrame.id = WEBP_CHUNK_ANMF;
            muxFrame.dispose_method = WEBP_MUX_DISPOSE_BACKGROUND;
            muxFrame.blend_method = WEBP_MUX_NO_BLEND;

            muxErr = WebPMuxPushFrame( mux, &muxFrame, 1 );
            free( frameBytes );
            if ( WEBP_MUX_OK != muxErr )
                goto CleanupMux;
        }

        if ( WEBP_MUX_OK != WebPMuxAssemble( mux, &assembledData ) )
            goto CleanupMux;

        ok = WriteAllOutput( output, assembledData.bytes, assembledData.size );

CleanupMux:
        WebPDataClear( &assembledData );
        WebPMuxDelete( mux );
        return ok;
    }
}

/*---------------------------------------------------------------------------*/

static UInt32
ImageStreamDecode( void* pluginData       ,
                   void* codecData        ,
                   const char* familyType ,
                   const char* codecType  ,
                   CORE::TIOAccess* input ,
                   CORE::TIOAccess* output )
{
    TImage* image = GUCEF_NULL;
    void* imageData = GUCEF_NULL;
    UInt32 i = 0;
    UInt32 n = 0;
    bool ok = true;

    if ( GUCEF_NULL == familyType || GUCEF_NULL == codecType || GUCEF_NULL == input || GUCEF_NULL == output )
        return 0;
    if ( 0 != strcmp( familyType, "ImageCodec" ) )
        return 0;

    if ( 0 == IMGCODECPLUGIN_DecodeImage( pluginData, codecData, codecType, input, &image, &imageData ) )
        return 0;

    if ( 1 != output->write( output, &image->imageInfo, sizeof( TImageInfo ), 1 ) )
        ok = false;

    for ( i = 0; ok && i < image->imageInfo.nrOfFramesInImage; ++i )
    {
        TImageFrame* frame = &image->frames[ i ];
        if ( 1 != output->write( output, &frame->frameInfo, sizeof( TImageFrameInfo ), 1 ) )
        {
            ok = false;
            break;
        }
        for ( n = 0; n < frame->frameInfo.nrOfMipmapLevels; ++n )
        {
            if ( 1 != output->write( output, &frame->mipmapLevel[ n ].mipLevelInfo, sizeof( TImageMipMapLevelInfo ), 1 ) )
            {
                ok = false;
                break;
            }
        }
    }

    for ( i = 0; ok && i < image->imageInfo.nrOfFramesInImage; ++i )
    {
        TImageFrame* frame = &image->frames[ i ];
        for ( n = 0; n < frame->frameInfo.nrOfMipmapLevels; ++n )
        {
            TImageMipMapLevel* mipMapLevel = &frame->mipmapLevel[ n ];
            if ( 1 != output->write( output, mipMapLevel->pixelData, mipMapLevel->pixelDataSizeInBytes, 1 ) )
            {
                ok = false;
                break;
            }
        }
    }

    IMGCODECPLUGIN_FreeImageStorage( image, imageData );
    return ok ? 1 : 0;
}

/*---------------------------------------------------------------------------*/

static UInt32
ImageStreamEncode( void* pluginData                  ,
                   void* codecData                   ,
                   const char* familyType            ,
                   const char* codecType             ,
                   const CORE::TVariantMapApi* params ,
                   CORE::TIOAccess* input            ,
                   CORE::TIOAccess* output           )
{
    TImageInfo imageInfo;
    TImage image;
    UInt32 i = 0;
    UInt32 n = 0;
    bool ok = false;

    (void) pluginData;
    (void) codecData;

    if ( GUCEF_NULL == familyType || GUCEF_NULL == codecType || GUCEF_NULL == input || GUCEF_NULL == output )
        return 0;
    if ( 0 != strcmp( familyType, "ImageCodec" ) || !IsSupportedCodecType( codecType ) )
        return 0;

    memset( &imageInfo, 0, sizeof( imageInfo ) );
    memset( &image, 0, sizeof( image ) );

    if ( 1 != input->read( input, &imageInfo, sizeof( TImageInfo ), 1 ) ||
         GUCEF_IMAGE_TIMAGEINFO_VERSION != imageInfo.version ||
         0 == imageInfo.nrOfFramesInImage )
    {
        return 0;
    }

    image.version = GUCEF_IMAGE_TIMAGE_VERSION;
    image.imageInfo = imageInfo;
    image.frames = (TImageFrame*) GUCEF_CALLOC( imageInfo.nrOfFramesInImage, sizeof( TImageFrame ) );
    if ( GUCEF_NULL == image.frames )
        return 0;

    for ( i = 0; i < imageInfo.nrOfFramesInImage; ++i )
    {
        TImageFrame* frame = &image.frames[ i ];
        frame->version = GUCEF_IMAGE_TIMAGEFRAME_VERSION;
        if ( 1 != input->read( input, &frame->frameInfo, sizeof( TImageFrameInfo ), 1 ) ||
             GUCEF_IMAGE_TIMAGEFRAMEINFO_VERSION != frame->frameInfo.version ||
             0 == frame->frameInfo.nrOfMipmapLevels )
        {
            goto Cleanup;
        }

        frame->mipmapLevel = (TImageMipMapLevel*) GUCEF_CALLOC( frame->frameInfo.nrOfMipmapLevels, sizeof( TImageMipMapLevel ) );
        if ( GUCEF_NULL == frame->mipmapLevel )
            goto Cleanup;

        for ( n = 0; n < frame->frameInfo.nrOfMipmapLevels; ++n )
        {
            TImageMipMapLevel* mipLevel = &frame->mipmapLevel[ n ];
            mipLevel->version = GUCEF_IMAGE_TIMAGEMIPMAPLEVEL_VERSION;
            if ( 1 != input->read( input, &mipLevel->mipLevelInfo, sizeof( TImageMipMapLevelInfo ), 1 ) ||
                 GUCEF_IMAGE_TIMAGEMIPMAPLEVELINFO_VERSION != mipLevel->mipLevelInfo.version )
            {
                goto Cleanup;
            }
        }
    }

    for ( i = 0; i < imageInfo.nrOfFramesInImage; ++i )
    {
        TImageFrame* frame = &image.frames[ i ];
        for ( n = 0; n < frame->frameInfo.nrOfMipmapLevels; ++n )
        {
            TImageMipMapLevel* mipLevel = &frame->mipmapLevel[ n ];
            UInt32 bpp = GetBytesPerPixel( mipLevel->mipLevelInfo.pixelStorageFormat,
                                           mipLevel->mipLevelInfo.pixelComponentDataType );
            UInt64 pixelDataSize = (UInt64) bpp *
                                   (UInt64) mipLevel->mipLevelInfo.frameWidth *
                                   (UInt64) mipLevel->mipLevelInfo.frameHeight;
            if ( 0 == pixelDataSize || pixelDataSize > GUCEF_UINT32MAX )
                goto Cleanup;

            mipLevel->pixelDataSizeInBytes = (UInt32) pixelDataSize;
            mipLevel->pixelData = GUCEF_MALLOC( (size_t) pixelDataSize );
            if ( GUCEF_NULL == mipLevel->pixelData )
                goto Cleanup;

            if ( 1 != input->read( input, mipLevel->pixelData, (UInt32) pixelDataSize, 1 ) )
                goto Cleanup;
        }
    }

    ok = EncodeImageInternal( &image, params, output );

Cleanup:
    for ( i = 0; i < image.imageInfo.nrOfFramesInImage; ++i )
    {
        TImageFrame* frame = &image.frames[ i ];
        if ( GUCEF_NULL != frame->mipmapLevel )
        {
            for ( n = 0; n < frame->frameInfo.nrOfMipmapLevels; ++n )
                GUCEF_FREE( frame->mipmapLevel[ n ].pixelData );
            GUCEF_FREE( frame->mipmapLevel );
        }
    }
    GUCEF_FREE( image.frames );
    return ok ? 1 : 0;
}

/*---------------------------------------------------------------------------*/

static CORE::TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
ImageCodecLinkEncode( void* pluginData                    ,
                      void* codecData                     ,
                      const CORE::TVariantMapApi* params  ,
                      CORE::TIOAccess* input              ,
                      CORE::TIOAccess* output             ,
                      CORE::TCodecErrorInfo* error        ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    if ( 0 != ImageStreamEncode( pluginData, GUCEF_NULL, "ImageCodec", (const char*) codecData, params, input, output ) )
        return CORE::GUCEF_CODEC_STATUS_OK;

    SetErrorMessage( error, "Unable to encode the WebP image" );
    return CORE::GUCEF_CODEC_STATUS_FAILED;
}

/*---------------------------------------------------------------------------*/

static CORE::TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
ImageCodecLinkDecode( void* pluginData                    ,
                      void* codecData                     ,
                      const CORE::TVariantMapApi* params  ,
                      CORE::TIOAccess* input              ,
                      CORE::TIOAccess* output             ,
                      CORE::TCodecErrorInfo* error        ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    (void) params;
    if ( 0 != ImageStreamDecode( pluginData, GUCEF_NULL, "ImageCodec", (const char*) codecData, input, output ) )
        return CORE::GUCEF_CODEC_STATUS_OK;

    SetErrorMessage( error, "Unable to decode the WebP image" );
    return CORE::GUCEF_CODEC_STATUS_FAILED;
}

/*---------------------------------------------------------------------------*/

static CORE::TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
ImageCodecLinkGetParameterInfo( void* pluginData                    ,
                                void* codecData                     ,
                                UInt32 index                        ,
                                CORE::TCodecParameterInfo* info     ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    (void) pluginData;
    (void) codecData;

    if ( GUCEF_NULL == info || info->structSize < offsetof( CORE::TCodecParameterInfo, minSize ) )
        return CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER;

    if ( 0 == index )
    {
        info->name = "quality";
        info->typeId = GUCEF_DATATYPE_FLOAT32;
        info->required = 0;
        info->defaultValue = "80";
        info->description = "Lossy compression quality in the range 0 to 100";
    }
    else if ( 1 == index )
    {
        info->name = "lossless";
        info->typeId = GUCEF_DATATYPE_UINT8;
        info->required = 0;
        info->defaultValue = "0";
        info->description = "Enable lossless encoding when non-zero";
    }
    else
    {
        return CORE::GUCEF_CODEC_STATUS_UNSUPPORTED;
    }

    if ( info->structSize >= sizeof( CORE::TCodecParameterInfo ) )
    {
        info->minSize = 0;
        info->maxSize = 0;
    }

    return CORE::GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

static CORE::TCodecStatus
BuildCodecLinks( void )
{
    UInt32 i = 0;

    GUCEF_FREE( codecLinks );
    codecLinks = (CORE::TCodecPluginLink*) GUCEF_CALLOC( codecCount > 0 ? codecCount : 1, sizeof( CORE::TCodecPluginLink ) );
    if ( GUCEF_NULL == codecLinks )
        return CORE::GUCEF_CODEC_STATUS_FAILED;

    for ( i = 0; i < codecCount; ++i )
    {
        codecLinks[ i ].structSize = sizeof( CORE::TCodecPluginLink );
        codecLinks[ i ].codecFamily = "ImageCodec";
        codecLinks[ i ].codecType = supportedTypes[ i ];
        codecLinks[ i ].codecData = (void*) supportedTypes[ i ];
        codecLinks[ i ].capabilities = GUCEF_CODEC_CAPABILITY_DECODE |
                                       GUCEF_CODEC_CAPABILITY_ENCODE |
                                       GUCEF_CODEC_CAPABILITY_MULTIPLE_FRAMES;
        codecLinks[ i ].encode = ImageCodecLinkEncode;
        codecLinks[ i ].decode = ImageCodecLinkDecode;
        codecLinks[ i ].getParameterInfo = ImageCodecLinkGetParameterInfo;
    }
    return CORE::GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

static void
FreeCodecLinks( void )
{
    GUCEF_FREE( codecLinks );
    codecLinks = GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      PLUGIN EXPORTS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_GetApiVersion( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return GUCEF_CODECPLUGIN_API_VERSION;
}

/*---------------------------------------------------------------------------*/

CORE::TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Init( void** plugdata                        ,
                  TGucefCoreCApi* coreApi                ,
                  const CORE::TVariantMapApi* pluginParams ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    (void) coreApi;
    (void) pluginParams;

    if ( GUCEF_NULL != plugdata )
        *plugdata = GUCEF_NULL;
    return BuildCodecLinks();
}

/*---------------------------------------------------------------------------*/

CORE::TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Shutdown( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    (void) plugdata;

    FreeCodecLinks();
    return CORE::GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Description( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    (void) plugdata;

    return "imgpluginWEBP: image codec supporting single-frame and animated WebP images";
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Copyright( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    (void) plugdata;

    return "Copyright (C) 1998 - 2026.  Dinand Vanvelzen.  Apache 2.0 license";
}

/*---------------------------------------------------------------------------*/

CORE::TVersion GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Version( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CORE::TVersion version;
    (void) plugdata;

    version.major = IMGPLUGIN_WEBP_MAJOR_VERSION;
    version.minor = IMGPLUGIN_WEBP_MINOR_VERSION;
    version.patch = IMGPLUGIN_WEBP_PATCH_VERSION;
    version.release = IMGPLUGIN_WEBP_RELEASE_VERSION;

    return version;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_GetCodecCount( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    (void) plugdata;

    return ( GUCEF_NULL != codecLinks ) ? codecCount : 0;
}

/*---------------------------------------------------------------------------*/

CORE::TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_GetCodecLink( void* plugdata                       ,
                          UInt32 index                         ,
                          const CORE::TCodecPluginLink** codecLink ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    (void) plugdata;

    if ( GUCEF_NULL == codecLink )
        return CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER;
    if ( GUCEF_NULL == codecLinks || index >= codecCount )
    {
        *codecLink = GUCEF_NULL;
        return CORE::GUCEF_CODEC_STATUS_UNSUPPORTED;
    }
    *codecLink = &codecLinks[ index ];
    return CORE::GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCODECPLUGIN_FreeImageStorage( TImage* image   ,
                                 void* imageData ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    (void) imageData;

    if ( GUCEF_NULL != image )
    {
        UInt32 i = 0;
        UInt32 frameCount = image->imageInfo.nrOfFramesInImage;
        if ( GUCEF_NULL != image->frames )
        {
            for ( i = 0; i < frameCount; ++i )
            {
                TImageFrame* frame = &image->frames[ i ];
                if ( GUCEF_NULL != frame->mipmapLevel )
                {
                    UInt32 n = 0;
                    for ( n = 0; n < frame->frameInfo.nrOfMipmapLevels; ++n )
                        GUCEF_FREE( frame->mipmapLevel[ n ].pixelData );
                    GUCEF_FREE( frame->mipmapLevel );
                }
            }
            GUCEF_FREE( image->frames );
        }
        GUCEF_FREE( image );
        return 1;
    }
    return 0;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCODECPLUGIN_DecodeImage( void* pluginData       ,
                            void* codecData        ,
                            const char* codecType  ,
                            CORE::TIOAccess* input ,
                            TImage** imageOutput   ,
                            void** imageData       ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    UInt8* fileBytes = GUCEF_NULL;
    size_t fileSize = 0;
    WebPBitstreamFeatures features;
    TImage* image = GUCEF_NULL;

    (void) pluginData;
    (void) codecData;

    if ( GUCEF_NULL == imageOutput || GUCEF_NULL == codecType || GUCEF_NULL == input || GUCEF_NULL == imageData )
        return 0;
    if ( !IsSupportedCodecType( codecType ) )
        return 0;

    *imageOutput = GUCEF_NULL;
    *imageData = GUCEF_NULL;

    if ( !ReadAllInput( input, &fileBytes, &fileSize ) )
        return 0;

    memset( &features, 0, sizeof( features ) );
    if ( VP8_STATUS_OK != WebPGetFeatures( fileBytes, fileSize, &features ) )
    {
        GUCEF_FREE( fileBytes );
        return 0;
    }

    if ( 0 != features.has_animation )
        image = DecodeAnimatedWebP( fileBytes, fileSize );
    else
        image = DecodeSingleFrameWebP( fileBytes, fileSize, &features );

    GUCEF_FREE( fileBytes );

    if ( GUCEF_NULL == image )
        return 0;

    *imageOutput = image;
    *imageData = GUCEF_NULL;
    return 1;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCODECPLUGIN_DecodeImageMetaData( void* pluginData                             ,
                                    void* codecData                              ,
                                    const char* codecType                        ,
                                    CORE::TIOAccess* input                       ,
                                    CORE::TValueMapParserCallbacks* mapCallbacks ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    (void) pluginData;
    (void) codecData;
    (void) codecType;
    (void) input;

    if ( GUCEF_NULL != mapCallbacks &&
         GUCEF_NULL != mapCallbacks->OnValueMapBegin &&
         GUCEF_NULL != mapCallbacks->OnValueMapEnd )
    {
        mapCallbacks->OnValueMapBegin( mapCallbacks->privateData, 0, 0 );
        mapCallbacks->OnValueMapEnd( mapCallbacks->privateData );
        return 1;
    }
    return 0;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCODECPLUGIN_EncodeImage( void* pluginData        ,
                            void* codecData         ,
                            const char* codecType   ,
                            TImage* inputImage      ,
                            CORE::TIOAccess* output ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    (void) pluginData;
    (void) codecData;

    if ( GUCEF_NULL == codecType || GUCEF_NULL == inputImage || GUCEF_NULL == output )
        return 0;
    if ( !IsSupportedCodecType( codecType ) )
        return 0;

    return EncodeImageInternal( inputImage, GUCEF_NULL, output ) ? 1 : 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
