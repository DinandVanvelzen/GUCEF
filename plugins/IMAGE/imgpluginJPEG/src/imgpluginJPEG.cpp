/*
 *  imgpluginJPEG: GUCEF image codec plugin providing support for JPEG images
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

#ifndef GUCEF_DONT_TYPEDEF_BYTE
#define GUCEF_DONT_TYPEDEF_BYTE
#endif

#include "imgpluginJPEG.h"

#ifndef GUCEF_IMAGE_IMAGETAGS_H
#include "gucefIMAGE_c_image_tags.h"
#define GUCEF_IMAGE_IMAGETAGS_H
#endif /* GUCEF_IMAGE_IMAGETAGS_H ? */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>

#include "jpeglib.h"
#include "jerror.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define IMGPLUGIN_JPEG_MAJOR_VERSION    1
#define IMGPLUGIN_JPEG_MINOR_VERSION    0
#define IMGPLUGIN_JPEG_PATCH_VERSION    0
#define IMGPLUGIN_JPEG_RELEASE_VERSION  0

#define JPEG_IO_BUFFER_SIZE             4096
#define JPEG_DEFAULT_QUALITY            85
#define JPEG_MIN_QUALITY                1
#define JPEG_MAX_QUALITY                100

static const char* g_supportedTypes[] = {
    "jpg",
    "jpeg",
    "jpe"
};

static const UInt32 g_codecCount = (UInt32)( sizeof( g_supportedTypes ) / sizeof( g_supportedTypes[ 0 ] ) );

/* Host core API pointer, valid from CODECPLUGIN_Init until CODECPLUGIN_Shutdown */
static TGucefCoreCApi* g_coreApi = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SJpegErrorMgr
{
    struct jpeg_error_mgr pub;
    jmp_buf setjmpBuffer;
    char lastErrorMsg[ JMSG_LENGTH_MAX ];
};

/*---------------------------------------------------------------------------*/

struct SJpegIOAccessSrcMgr
{
    struct jpeg_source_mgr pub;
    CORE::TIOAccess* io;
    JOCTET buffer[ JPEG_IO_BUFFER_SIZE ];
    boolean startOfStream;
    int hitEof;
};

/*---------------------------------------------------------------------------*/

struct SJpegIOAccessDestMgr
{
    struct jpeg_destination_mgr pub;
    CORE::TIOAccess* io;
    JOCTET buffer[ JPEG_IO_BUFFER_SIZE ];
    int writeFailed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
LogMessage( int logType, int logLevel, const char* message )
{
    if ( GUCEF_NULL != g_coreApi && GUCEF_NULL != g_coreApi->Log && GUCEF_NULL != message )
    {
        g_coreApi->Log( logType, logLevel, message );
    }
}

/*---------------------------------------------------------------------------*/

static CORE::TCodecStatus
SetErrorInfo( CORE::TCodecErrorInfo* error, CORE::TCodecStatus status, const char* message )
{
    if ( GUCEF_NULL != error && GUCEF_NULL != message )
    {
        strncpy( error->message, message, GUCEF_CODEC_ERRORINFO_MESSAGE_SIZE - 1 );
        error->message[ GUCEF_CODEC_ERRORINFO_MESSAGE_SIZE - 1 ] = '\0';
    }
    return status;
}

/*---------------------------------------------------------------------------*/

static int
AsciiToLower( int ch )
{
    if ( ch >= 'A' && ch <= 'Z' )
        return ch + ( 'a' - 'A' );
    return ch;
}

/*---------------------------------------------------------------------------*/

static int
AsciiStrEqualIgnoreCase( const char* a, const char* b )
{
    if ( GUCEF_NULL == a || GUCEF_NULL == b )
        return 0;

    while ( '\0' != *a && '\0' != *b )
    {
        if ( AsciiToLower( (unsigned char)*a ) != AsciiToLower( (unsigned char)*b ) )
            return 0;
        ++a;
        ++b;
    }
    return ( *a == *b ) ? 1 : 0;
}

/*---------------------------------------------------------------------------*/

static int
IsSupportedCodecType( const char* codecType )
{
    UInt32 i = 0;
    if ( GUCEF_NULL == codecType )
        return 0;

    for ( i = 0; i < g_codecCount; ++i )
    {
        if ( AsciiStrEqualIgnoreCase( codecType, g_supportedTypes[ i ] ) )
            return 1;
    }
    return 0;
}

/*---------------------------------------------------------------------------*/

static UInt32
GetChannelCountForFormat( Int32 pixelStorageFormat )
{
    switch ( pixelStorageFormat )
    {
        case PSF_RGB:
        case PSF_BGR:
            return 3;
        case PSF_RGBA:
        case PSF_BGRA:
            return 4;
        case PSF_SINGLE_CHANNEL_GRAYSCALE:
        case PSF_SINGLE_CHANNEL_RED:
        case PSF_SINGLE_CHANNEL_GREEN:
        case PSF_SINGLE_CHANNEL_BLUE:
        case PSF_SINGLE_CHANNEL_ALPHA:
        case PSF_SINGLE_CHANNEL_STD_LUMINANCE:
        case PSF_SINGLE_CHANNEL_P1_LUMINANCE:
        case PSF_SINGLE_CHANNEL_P2_LUMINANCE:
            return 1;
        default:
            return 0;
    }
}

/*---------------------------------------------------------------------------*/

static UInt32
GetPixelChannelSize( Int32 pixelComponentDataType )
{
    switch ( pixelComponentDataType )
    {
        case GUCEF_DATATYPE_INT8:
        case GUCEF_DATATYPE_UINT8:
            return 1;
        case GUCEF_DATATYPE_INT16:
        case GUCEF_DATATYPE_UINT16:
            return 2;
        case GUCEF_DATATYPE_INT32:
        case GUCEF_DATATYPE_UINT32:
        case GUCEF_DATATYPE_FLOAT32:
            return 4;
        case GUCEF_DATATYPE_INT64:
        case GUCEF_DATATYPE_UINT64:
        case GUCEF_DATATYPE_FLOAT64:
            return 8;
        default:
            return 0;
    }
}

/*---------------------------------------------------------------------------*/

static UInt32
GetPixelSize( Int32 pixelStorageFormat, Int32 pixelComponentDataType )
{
    return GetChannelCountForFormat( pixelStorageFormat ) * GetPixelChannelSize( pixelComponentDataType );
}

/*---------------------------------------------------------------------------*/

static int
WriteAllToIOAccess( CORE::TIOAccess* output, const void* data, size_t size )
{
    const UInt8* ptr = (const UInt8*)data;
    size_t remaining = size;

    if ( GUCEF_NULL == output || GUCEF_NULL == output->write )
        return 0;

    while ( remaining > 0 )
    {
        UInt32 chunk = ( remaining > (size_t)GUCEF_UINT32MAX ) ? GUCEF_UINT32MAX : (UInt32)remaining;
        UInt32 written = output->write( output, ptr, 1, chunk );
        if ( 0 == written || written > chunk )
            return 0;
        ptr += written;
        remaining -= written;
    }
    return 1;
}

/*---------------------------------------------------------------------------*/

static int
ReadAllFromIOAccess( CORE::TIOAccess* input, void* data, size_t size )
{
    UInt8* ptr = (UInt8*)data;
    size_t remaining = size;

    if ( GUCEF_NULL == input || GUCEF_NULL == input->read )
        return 0;

    while ( remaining > 0 )
    {
        UInt32 chunk = ( remaining > (size_t)GUCEF_UINT32MAX ) ? GUCEF_UINT32MAX : (UInt32)remaining;
        UInt32 got = input->read( input, ptr, 1, chunk );
        if ( 0 == got || got > chunk )
            return 0;
        ptr += got;
        remaining -= got;
    }
    return 1;
}

/*---------------------------------------------------------------------------*/

static int
ClampQuality( Int64 rawQuality )
{
    if ( rawQuality < JPEG_MIN_QUALITY )
        return JPEG_MIN_QUALITY;
    if ( rawQuality > JPEG_MAX_QUALITY )
        return JPEG_MAX_QUALITY;
    return (int)rawQuality;
}

/*---------------------------------------------------------------------------*/

static int
GetParam( const CORE::TVariantMapApi* params, const char* name, CORE::TVariantData* value )
{
    CORE::TVariantData key;

    if ( GUCEF_NULL == params || GUCEF_NULL == params->at_key )
        return 0;

    memset( &key, 0, sizeof( key ) );
    key.containedType = GUCEF_DATATYPE_ASCII_STRING;
    key.union_data.heap_data.union_data.const_char_heap_data = name;
    key.union_data.heap_data.heap_data_size = (UInt32)strlen( name ) + 1;
    key.union_data.heap_data.heap_data_is_linked = 1;

    memset( value, 0, sizeof( *value ) );
    params->at_key( params->privateData, &key, value );
    return ( GUCEF_DATATYPE_UNKNOWN != value->containedType ) ? 1 : 0;
}

/*---------------------------------------------------------------------------*/

static int
GetIntParam( const CORE::TVariantMapApi* params, const char* name, Int64* result, int* isPresent )
{
    CORE::TVariantData value;
    *isPresent = GetParam( params, name, &value );
    if ( 0 == *isPresent )
        return 0;

    switch ( value.containedType )
    {
        case GUCEF_DATATYPE_INT8:   *result = value.union_data.int8_data; return 1;
        case GUCEF_DATATYPE_UINT8:  *result = value.union_data.uint8_data; return 1;
        case GUCEF_DATATYPE_INT16:  *result = value.union_data.int16_data; return 1;
        case GUCEF_DATATYPE_UINT16: *result = value.union_data.uint16_data; return 1;
        case GUCEF_DATATYPE_INT32:  *result = value.union_data.int32_data; return 1;
        case GUCEF_DATATYPE_UINT32: *result = value.union_data.uint32_data; return 1;
        case GUCEF_DATATYPE_INT64:  *result = value.union_data.int64_data; return 1;
        case GUCEF_DATATYPE_UINT64: *result = (Int64)value.union_data.uint64_data; return 1;
        case GUCEF_DATATYPE_FLOAT32: *result = (Int64)value.union_data.float32_data; return 1;
        case GUCEF_DATATYPE_FLOAT64: *result = (Int64)value.union_data.float64_data; return 1;
        case GUCEF_DATATYPE_ASCII_STRING:
        case GUCEF_DATATYPE_UTF8_STRING:
        {
            const char* text = value.union_data.heap_data.union_data.const_char_heap_data;
            UInt32 size = value.union_data.heap_data.heap_data_size;
            UInt32 i = 0;
            Int64 number = 0;
            int negative = 0;
            int digits = 0;

            if ( GUCEF_NULL == text )
                return 0;
            if ( i < size && '-' == text[ i ] )
            {
                negative = 1;
                ++i;
            }
            for ( ; i < size && '\0' != text[ i ]; ++i )
            {
                if ( text[ i ] < '0' || text[ i ] > '9' || digits >= 9 )
                    return 0;
                number = number * 10 + ( text[ i ] - '0' );
                ++digits;
            }
            if ( 0 == digits )
                return 0;
            *result = negative ? -number : number;
            return 1;
        }
        default:
            return 0;
    }
}

/*---------------------------------------------------------------------------*/

static int
GetBoolParam( const CORE::TVariantMapApi* params, const char* name, int* result, int* isPresent )
{
    CORE::TVariantData value;
    *isPresent = GetParam( params, name, &value );
    if ( 0 == *isPresent )
        return 0;

    switch ( value.containedType )
    {
        case GUCEF_DATATYPE_BOOLEAN_INT32: *result = ( 0 != value.union_data.int32_data ) ? 1 : 0; return 1;
        case GUCEF_DATATYPE_INT8:   *result = ( 0 != value.union_data.int8_data ) ? 1 : 0; return 1;
        case GUCEF_DATATYPE_UINT8:  *result = ( 0 != value.union_data.uint8_data ) ? 1 : 0; return 1;
        case GUCEF_DATATYPE_INT16:  *result = ( 0 != value.union_data.int16_data ) ? 1 : 0; return 1;
        case GUCEF_DATATYPE_UINT16: *result = ( 0 != value.union_data.uint16_data ) ? 1 : 0; return 1;
        case GUCEF_DATATYPE_INT32:  *result = ( 0 != value.union_data.int32_data ) ? 1 : 0; return 1;
        case GUCEF_DATATYPE_UINT32: *result = ( 0 != value.union_data.uint32_data ) ? 1 : 0; return 1;
        case GUCEF_DATATYPE_INT64:  *result = ( 0 != value.union_data.int64_data ) ? 1 : 0; return 1;
        case GUCEF_DATATYPE_UINT64: *result = ( 0 != value.union_data.uint64_data ) ? 1 : 0; return 1;
        case GUCEF_DATATYPE_ASCII_STRING:
        case GUCEF_DATATYPE_UTF8_STRING:
        {
            const char* text = value.union_data.heap_data.union_data.const_char_heap_data;
            if ( GUCEF_NULL == text )
                return 0;
            if ( 0 == strcmp( text, "1" ) || AsciiStrEqualIgnoreCase( text, "true" ) || AsciiStrEqualIgnoreCase( text, "yes" ) || AsciiStrEqualIgnoreCase( text, "on" ) )
            {
                *result = 1;
                return 1;
            }
            if ( 0 == strcmp( text, "0" ) || AsciiStrEqualIgnoreCase( text, "false" ) || AsciiStrEqualIgnoreCase( text, "no" ) || AsciiStrEqualIgnoreCase( text, "off" ) )
            {
                *result = 0;
                return 1;
            }
            return 0;
        }
        default:
            return 0;
    }
}

/*---------------------------------------------------------------------------*/

static CORE::TCodecStatus
GetQualityParam( const CORE::TVariantMapApi* params, int* outQuality, CORE::TCodecErrorInfo* error )
{
    Int64 rawValue = JPEG_DEFAULT_QUALITY;
    int isPresent = 0;

    *outQuality = JPEG_DEFAULT_QUALITY;
    if ( 0 == GetIntParam( params, "quality", &rawValue, &isPresent ) )
    {
        if ( 0 != isPresent )
            return SetErrorInfo( error, CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER, "The parameter \"quality\" must be a numeric value" );
        return CORE::GUCEF_CODEC_STATUS_OK;
    }

    *outQuality = ClampQuality( rawValue );
    return CORE::GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

static CORE::TCodecStatus
GetOptionalBoolParam( const CORE::TVariantMapApi* params, const char* name, int* outValue, CORE::TCodecErrorInfo* error )
{
    int isPresent = 0;
    *outValue = 0;
    if ( 0 == GetBoolParam( params, name, outValue, &isPresent ) )
    {
        if ( 0 != isPresent )
            return SetErrorInfo( error, CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER, "Boolean parameter must be true/false or 1/0" );
        return CORE::GUCEF_CODEC_STATUS_OK;
    }
    return CORE::GUCEF_CODEC_STATUS_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      LIBJPEG ERROR HANDLER                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
JpegErrorExit( j_common_ptr cinfo )
{
    SJpegErrorMgr* errMgr = (SJpegErrorMgr*)cinfo->err;
    errMgr->lastErrorMsg[ 0 ] = '\0';
    ( *cinfo->err->format_message )( cinfo, errMgr->lastErrorMsg );
    errMgr->lastErrorMsg[ JMSG_LENGTH_MAX - 1 ] = '\0';

    if ( '\0' != errMgr->lastErrorMsg[ 0 ] )
    {
        char logBuf[ JMSG_LENGTH_MAX + 32 ];
        sprintf( logBuf, "imgpluginJPEG: %.*s", JMSG_LENGTH_MAX - 1, errMgr->lastErrorMsg );
        LogMessage( GUCEF_LOGMSGTYPE_ERROR, GUCEF_LOGLEVEL_IMPORTANT, logBuf );
    }

    longjmp( errMgr->setjmpBuffer, 1 );
}

/*---------------------------------------------------------------------------*/

static void
JpegOutputMessage( j_common_ptr cinfo )
{
    char msg[ JMSG_LENGTH_MAX ];
    char logBuf[ JMSG_LENGTH_MAX + 32 ];

    msg[ 0 ] = '\0';
    ( *cinfo->err->format_message )( cinfo, msg );
    msg[ JMSG_LENGTH_MAX - 1 ] = '\0';

    sprintf( logBuf, "imgpluginJPEG: %.*s", JMSG_LENGTH_MAX - 1, msg );
    LogMessage( GUCEF_LOGMSGTYPE_WARNING, GUCEF_LOGLEVEL_NORMAL, logBuf );
}

/*---------------------------------------------------------------------------*/

static void
InitJpegErrorMgr( SJpegErrorMgr* errMgr )
{
    memset( errMgr, 0, sizeof( SJpegErrorMgr ) );
    jpeg_std_error( &errMgr->pub );
    errMgr->pub.error_exit = JpegErrorExit;
    errMgr->pub.output_message = JpegOutputMessage;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TIOACCESS-BACKED LIBJPEG SOURCE MANAGER                            //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
JpegSrcInit( j_decompress_ptr cinfo )
{
    SJpegIOAccessSrcMgr* src = (SJpegIOAccessSrcMgr*)cinfo->src;
    src->startOfStream = TRUE;
    src->hitEof = 0;
}

/*---------------------------------------------------------------------------*/

static boolean
JpegSrcFillInputBuffer( j_decompress_ptr cinfo )
{
    SJpegIOAccessSrcMgr* src = (SJpegIOAccessSrcMgr*)cinfo->src;
    UInt32 nbytes = 0;

    if ( GUCEF_NULL == src->io || GUCEF_NULL == src->io->read )
        ERREXIT( cinfo, JERR_INPUT_EMPTY );

    nbytes = src->io->read( src->io, src->buffer, 1, JPEG_IO_BUFFER_SIZE );
    if ( 0 == nbytes )
    {
        if ( src->startOfStream )
            ERREXIT( cinfo, JERR_INPUT_EMPTY );

        src->hitEof = 1;
        ERREXIT( cinfo, JERR_INPUT_EOF );
    }

    src->pub.next_input_byte = src->buffer;
    src->pub.bytes_in_buffer = (size_t)nbytes;
    src->startOfStream = FALSE;

    return TRUE;
}

/*---------------------------------------------------------------------------*/

static void
JpegSrcSkipInputData( j_decompress_ptr cinfo, long numBytes )
{
    struct jpeg_source_mgr* src = cinfo->src;
    if ( numBytes > 0 )
    {
        while ( numBytes > (long)src->bytes_in_buffer )
        {
            numBytes -= (long)src->bytes_in_buffer;
            (void)( *src->fill_input_buffer )( cinfo );
        }
        src->next_input_byte += (size_t)numBytes;
        src->bytes_in_buffer -= (size_t)numBytes;
    }
}

/*---------------------------------------------------------------------------*/

static void
JpegSrcTerm( j_decompress_ptr cinfo )
{
    (void)cinfo;
}

/*---------------------------------------------------------------------------*/

static void
SetupIOAccessSource( j_decompress_ptr cinfo, SJpegIOAccessSrcMgr* srcMgr, CORE::TIOAccess* input )
{
    memset( srcMgr, 0, sizeof( SJpegIOAccessSrcMgr ) );
    srcMgr->pub.init_source = JpegSrcInit;
    srcMgr->pub.fill_input_buffer = JpegSrcFillInputBuffer;
    srcMgr->pub.skip_input_data = JpegSrcSkipInputData;
    srcMgr->pub.resync_to_restart = jpeg_resync_to_restart;
    srcMgr->pub.term_source = JpegSrcTerm;
    srcMgr->pub.bytes_in_buffer = 0;
    srcMgr->pub.next_input_byte = GUCEF_NULL;
    srcMgr->io = input;
    srcMgr->startOfStream = TRUE;
    srcMgr->hitEof = 0;
    cinfo->src = &srcMgr->pub;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TIOACCESS-BACKED LIBJPEG DESTINATION MANAGER                       //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
JpegDestInit( j_compress_ptr cinfo )
{
    SJpegIOAccessDestMgr* dest = (SJpegIOAccessDestMgr*)cinfo->dest;
    dest->pub.next_output_byte = dest->buffer;
    dest->pub.free_in_buffer = JPEG_IO_BUFFER_SIZE;
    dest->writeFailed = 0;
}

/*---------------------------------------------------------------------------*/

static boolean
JpegDestEmptyOutputBuffer( j_compress_ptr cinfo )
{
    SJpegIOAccessDestMgr* dest = (SJpegIOAccessDestMgr*)cinfo->dest;
    if ( !WriteAllToIOAccess( dest->io, dest->buffer, JPEG_IO_BUFFER_SIZE ) )
    {
        dest->writeFailed = 1;
        ERREXIT( cinfo, JERR_FILE_WRITE );
    }

    dest->pub.next_output_byte = dest->buffer;
    dest->pub.free_in_buffer = JPEG_IO_BUFFER_SIZE;
    return TRUE;
}

/*---------------------------------------------------------------------------*/

static void
JpegDestTerm( j_compress_ptr cinfo )
{
    SJpegIOAccessDestMgr* dest = (SJpegIOAccessDestMgr*)cinfo->dest;
    size_t dataCount = JPEG_IO_BUFFER_SIZE - dest->pub.free_in_buffer;
    if ( dataCount > 0 )
    {
        if ( !WriteAllToIOAccess( dest->io, dest->buffer, dataCount ) )
        {
            dest->writeFailed = 1;
            ERREXIT( cinfo, JERR_FILE_WRITE );
        }
    }
}

/*---------------------------------------------------------------------------*/

static void
SetupIOAccessDest( j_compress_ptr cinfo, SJpegIOAccessDestMgr* destMgr, CORE::TIOAccess* output )
{
    memset( destMgr, 0, sizeof( SJpegIOAccessDestMgr ) );
    destMgr->pub.init_destination = JpegDestInit;
    destMgr->pub.empty_output_buffer = JpegDestEmptyOutputBuffer;
    destMgr->pub.term_destination = JpegDestTerm;
    destMgr->io = output;
    destMgr->writeFailed = 0;
    cinfo->dest = &destMgr->pub;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      COLOR CONVERSION HELPERS                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
ConvertCmykRowToRgb( const UInt8* cmykRow, UInt8* rgbRow, UInt32 width, int isInverted )
{
    UInt32 x = 0;
    for ( x = 0; x < width; ++x )
    {
        UInt32 c = cmykRow[ x * 4 + 0 ];
        UInt32 m = cmykRow[ x * 4 + 1 ];
        UInt32 y = cmykRow[ x * 4 + 2 ];
        UInt32 k = cmykRow[ x * 4 + 3 ];
        if ( isInverted )
        {
            rgbRow[ x * 3 + 0 ] = (UInt8)( ( c * k ) / 255 );
            rgbRow[ x * 3 + 1 ] = (UInt8)( ( m * k ) / 255 );
            rgbRow[ x * 3 + 2 ] = (UInt8)( ( y * k ) / 255 );
        }
        else
        {
            UInt32 invK = 255 - k;
            rgbRow[ x * 3 + 0 ] = (UInt8)( ( ( 255 - c ) * invK ) / 255 );
            rgbRow[ x * 3 + 1 ] = (UInt8)( ( ( 255 - m ) * invK ) / 255 );
            rgbRow[ x * 3 + 2 ] = (UInt8)( ( ( 255 - y ) * invK ) / 255 );
        }
    }
}

/*---------------------------------------------------------------------------*/

static void
StripRgbaRowToRgb( const UInt8* rgbaRow, UInt8* rgbRow, UInt32 width )
{
    UInt32 x = 0;
    for ( x = 0; x < width; ++x )
    {
        rgbRow[ x * 3 + 0 ] = rgbaRow[ x * 4 + 0 ];
        rgbRow[ x * 3 + 1 ] = rgbaRow[ x * 4 + 1 ];
        rgbRow[ x * 3 + 2 ] = rgbaRow[ x * 4 + 2 ];
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CORE ENCODE / DECODE IMPLEMENTATION                                //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt32
DecodeJpegImage( CORE::TIOAccess* input, TImage** imageOutput, void** imageData )
{
    struct jpeg_decompress_struct cinfo;
    SJpegErrorMgr jerr;
    SJpegIOAccessSrcMgr srcMgr;
    UInt8* pixelBuffer = GUCEF_NULL;
    UInt8* cmykRowBuffer = GUCEF_NULL;
    TImage* image = GUCEF_NULL;
    TImageFrame* frame = GUCEF_NULL;
    TImageMipMapLevel* mipLevel = GUCEF_NULL;
    UInt32 width = 0;
    UInt32 height = 0;
    UInt32 outChannels = 0;
    UInt32 rowBytes = 0;
    UInt32 pixelDataSize = 0;
    UInt64 totalBytes64 = 0;
    Int32 outFormat = PSF_RGB;
    int convertFromCmyk = 0;
    int isInvertedCmyk = 1;
    JSAMPROW rowPtr[ 1 ];

    memset( &cinfo, 0, sizeof( cinfo ) );
    InitJpegErrorMgr( &jerr );
    cinfo.err = &jerr.pub;

    if ( setjmp( jerr.setjmpBuffer ) )
    {
        GUCEF_FREE( cmykRowBuffer );
        GUCEF_FREE( pixelBuffer );
        if ( GUCEF_NULL != image )
        {
            IMGCODECPLUGIN_FreeImageStorage( image, GUCEF_NULL );
        }
        jpeg_destroy_decompress( &cinfo );
        return 0;
    }

    jpeg_create_decompress( &cinfo );
    SetupIOAccessSource( &cinfo, &srcMgr, input );

    if ( JPEG_HEADER_OK != jpeg_read_header( &cinfo, TRUE ) )
    {
        jpeg_destroy_decompress( &cinfo );
        return 0;
    }

    if ( 0 == cinfo.image_width || 0 == cinfo.image_height )
    {
        jpeg_destroy_decompress( &cinfo );
        return 0;
    }

    if ( JCS_GRAYSCALE == cinfo.jpeg_color_space )
    {
        cinfo.out_color_space = JCS_GRAYSCALE;
        outFormat = PSF_SINGLE_CHANNEL_GRAYSCALE;
        outChannels = 1;
        convertFromCmyk = 0;
    }
    else if ( JCS_CMYK == cinfo.jpeg_color_space || JCS_YCCK == cinfo.jpeg_color_space )
    {
        cinfo.out_color_space = JCS_CMYK;
        outFormat = PSF_RGB;
        outChannels = 3;
        convertFromCmyk = 1;
        isInvertedCmyk = ( JCS_YCCK == cinfo.jpeg_color_space || 0 != cinfo.saw_Adobe_marker ) ? 1 : 0;
    }
    else
    {
        cinfo.out_color_space = JCS_RGB;
        outFormat = PSF_RGB;
        outChannels = 3;
        convertFromCmyk = 0;
    }

    if ( !jpeg_start_decompress( &cinfo ) )
    {
        jpeg_destroy_decompress( &cinfo );
        return 0;
    }

    width = (UInt32)cinfo.output_width;
    height = (UInt32)cinfo.output_height;

    if ( 0 == width || 0 == height )
    {
        jpeg_destroy_decompress( &cinfo );
        return 0;
    }

    if ( convertFromCmyk )
    {
        if ( 4 != cinfo.output_components )
        {
            jpeg_destroy_decompress( &cinfo );
            return 0;
        }
    }
    else
    {
        if ( (int)outChannels != cinfo.output_components )
        {
            jpeg_destroy_decompress( &cinfo );
            return 0;
        }
    }

    totalBytes64 = (UInt64)width * (UInt64)height * (UInt64)outChannels;
    if ( 0 == totalBytes64 || totalBytes64 > (UInt64)GUCEF_UINT32MAX )
    {
        jpeg_destroy_decompress( &cinfo );
        return 0;
    }

    pixelDataSize = (UInt32)totalBytes64;
    rowBytes = width * outChannels;

    pixelBuffer = (UInt8*)GUCEF_MALLOC( (size_t)pixelDataSize );
    if ( GUCEF_NULL == pixelBuffer )
    {
        jpeg_destroy_decompress( &cinfo );
        return 0;
    }

    if ( convertFromCmyk )
    {
        UInt64 cmykRowBytes64 = (UInt64)width * 4;
        if ( 0 == cmykRowBytes64 || cmykRowBytes64 > (UInt64)GUCEF_UINT32MAX )
        {
            GUCEF_FREE( pixelBuffer );
            jpeg_destroy_decompress( &cinfo );
            return 0;
        }
        cmykRowBuffer = (UInt8*)GUCEF_MALLOC( (size_t)cmykRowBytes64 );
        if ( GUCEF_NULL == cmykRowBuffer )
        {
            GUCEF_FREE( pixelBuffer );
            jpeg_destroy_decompress( &cinfo );
            return 0;
        }
    }

    while ( cinfo.output_scanline < cinfo.output_height )
    {
        UInt32 y = (UInt32)cinfo.output_scanline;
        UInt8* destRow = pixelBuffer + ( (size_t)y * (size_t)rowBytes );

        if ( convertFromCmyk )
        {
            rowPtr[ 0 ] = (JSAMPROW)cmykRowBuffer;
            if ( 1 != jpeg_read_scanlines( &cinfo, rowPtr, 1 ) )
            {
                GUCEF_FREE( cmykRowBuffer );
                GUCEF_FREE( pixelBuffer );
                jpeg_destroy_decompress( &cinfo );
                return 0;
            }
            ConvertCmykRowToRgb( cmykRowBuffer, destRow, width, isInvertedCmyk );
        }
        else
        {
            rowPtr[ 0 ] = (JSAMPROW)destRow;
            if ( 1 != jpeg_read_scanlines( &cinfo, rowPtr, 1 ) )
            {
                GUCEF_FREE( pixelBuffer );
                jpeg_destroy_decompress( &cinfo );
                return 0;
            }
        }
    }

    GUCEF_FREE( cmykRowBuffer );
    cmykRowBuffer = GUCEF_NULL;

    if ( !jpeg_finish_decompress( &cinfo ) || 0 != srcMgr.hitEof )
    {
        GUCEF_FREE( pixelBuffer );
        jpeg_destroy_decompress( &cinfo );
        return 0;
    }

    jpeg_destroy_decompress( &cinfo );

    /* Build GUCEF TImage hierarchy */
    image = (TImage*)GUCEF_MALLOC( sizeof( TImage ) );
    if ( GUCEF_NULL == image )
    {
        GUCEF_FREE( pixelBuffer );
        return 0;
    }
    memset( image, 0, sizeof( TImage ) );

    frame = (TImageFrame*)GUCEF_MALLOC( sizeof( TImageFrame ) );
    if ( GUCEF_NULL == frame )
    {
        GUCEF_FREE( image );
        GUCEF_FREE( pixelBuffer );
        return 0;
    }
    memset( frame, 0, sizeof( TImageFrame ) );

    mipLevel = (TImageMipMapLevel*)GUCEF_MALLOC( sizeof( TImageMipMapLevel ) );
    if ( GUCEF_NULL == mipLevel )
    {
        GUCEF_FREE( frame );
        GUCEF_FREE( image );
        GUCEF_FREE( pixelBuffer );
        return 0;
    }
    memset( mipLevel, 0, sizeof( TImageMipMapLevel ) );

    mipLevel->version = GUCEF_IMAGE_TIMAGEMIPMAPLEVEL_VERSION;
    mipLevel->mipLevelInfo.version = GUCEF_IMAGE_TIMAGEMIPMAPLEVELINFO_VERSION;
    mipLevel->mipLevelInfo.pixelComponentDataType = GUCEF_DATATYPE_UINT8;
    mipLevel->mipLevelInfo.frameWidth = width;
    mipLevel->mipLevelInfo.frameHeight = height;
    mipLevel->mipLevelInfo.pixelStorageFormat = outFormat;
    mipLevel->pixelData = pixelBuffer;
    mipLevel->pixelDataSizeInBytes = pixelDataSize;

    frame->version = GUCEF_IMAGE_TIMAGEFRAME_VERSION;
    frame->frameInfo.version = GUCEF_IMAGE_TIMAGEFRAMEINFO_VERSION;
    frame->frameInfo.nrOfMipmapLevels = 1;
    frame->frameInfo.frameDurationInMs = 0;
    frame->mipmapLevel = mipLevel;

    image->version = GUCEF_IMAGE_TIMAGE_VERSION;
    image->imageInfo.version = GUCEF_IMAGE_TIMAGEINFO_VERSION;
    image->imageInfo.nrOfFramesInImage = 1;
    image->imageInfo.loopCount = 0;
    image->frames = frame;

    *imageOutput = image;
    *imageData = GUCEF_NULL;
    return 1;
}

/*---------------------------------------------------------------------------*/

static UInt32
EncodeJpegImage( TImage* inputImage, CORE::TIOAccess* output, int quality, int optimizeCoding, int progressive )
{
    struct jpeg_compress_struct cinfo;
    SJpegErrorMgr jerr;
    SJpegIOAccessDestMgr destMgr;
    TImageFrame* frame = GUCEF_NULL;
    TImageMipMapLevel* mipLevel = GUCEF_NULL;
    const UInt8* srcPixels = GUCEF_NULL;
    UInt8* rgbRowBuffer = GUCEF_NULL;
    UInt32 width = 0;
    UInt32 height = 0;
    UInt32 srcBytesPerPixel = 0;
    UInt64 expectedBytes64 = 0;
    Int32 format = PSF_UNKNOWN;
    Int32 dataType = GUCEF_DATATYPE_UNKNOWN;
    J_COLOR_SPACE colorSpace = JCS_RGB;
    int inputComponents = 3;
    int stripAlpha = 0;
    JSAMPROW rowPtr[ 1 ];

    if ( GUCEF_NULL == inputImage || GUCEF_NULL == output || GUCEF_NULL == output->write )
        return 0;
    if ( 0 == inputImage->imageInfo.nrOfFramesInImage || GUCEF_NULL == inputImage->frames )
        return 0;

    frame = &inputImage->frames[ 0 ];
    if ( 0 == frame->frameInfo.nrOfMipmapLevels || GUCEF_NULL == frame->mipmapLevel )
        return 0;

    mipLevel = &frame->mipmapLevel[ 0 ];
    width = mipLevel->mipLevelInfo.frameWidth;
    height = mipLevel->mipLevelInfo.frameHeight;
    format = mipLevel->mipLevelInfo.pixelStorageFormat;
    dataType = mipLevel->mipLevelInfo.pixelComponentDataType;
    srcPixels = (const UInt8*)mipLevel->pixelData;

    if ( 0 == width || 0 == height || GUCEF_NULL == srcPixels )
        return 0;
    if ( GUCEF_DATATYPE_UINT8 != dataType )
        return 0;

    switch ( format )
    {
        case PSF_RGB:
            colorSpace = JCS_RGB;
            inputComponents = 3;
            srcBytesPerPixel = 3;
            stripAlpha = 0;
            break;
        case PSF_RGBA:
            colorSpace = JCS_RGB;
            inputComponents = 3;
            srcBytesPerPixel = 4;
            stripAlpha = 1;
            break;
        case PSF_SINGLE_CHANNEL_GRAYSCALE:
            colorSpace = JCS_GRAYSCALE;
            inputComponents = 1;
            srcBytesPerPixel = 1;
            stripAlpha = 0;
            break;
        default:
            return 0;
    }

    expectedBytes64 = (UInt64)width * (UInt64)height * (UInt64)srcBytesPerPixel;
    if ( 0 == expectedBytes64 || expectedBytes64 > (UInt64)mipLevel->pixelDataSizeInBytes )
        return 0;

    quality = ClampQuality( quality );

    if ( stripAlpha )
    {
        UInt64 rgbRowBytes64 = (UInt64)width * 3;
        if ( 0 == rgbRowBytes64 || rgbRowBytes64 > (UInt64)GUCEF_UINT32MAX )
            return 0;
        rgbRowBuffer = (UInt8*)GUCEF_MALLOC( (size_t)rgbRowBytes64 );
        if ( GUCEF_NULL == rgbRowBuffer )
            return 0;
    }

    memset( &cinfo, 0, sizeof( cinfo ) );
    InitJpegErrorMgr( &jerr );
    cinfo.err = &jerr.pub;

    if ( setjmp( jerr.setjmpBuffer ) )
    {
        GUCEF_FREE( rgbRowBuffer );
        jpeg_destroy_compress( &cinfo );
        return 0;
    }

    jpeg_create_compress( &cinfo );
    SetupIOAccessDest( &cinfo, &destMgr, output );

    cinfo.image_width = (JDIMENSION)width;
    cinfo.image_height = (JDIMENSION)height;
    cinfo.input_components = inputComponents;
    cinfo.in_color_space = colorSpace;

    jpeg_set_defaults( &cinfo );
    jpeg_set_quality( &cinfo, quality, TRUE );
    if ( 0 != optimizeCoding )
        cinfo.optimize_coding = TRUE;
    if ( 0 != progressive )
        jpeg_simple_progression( &cinfo );
    jpeg_start_compress( &cinfo, TRUE );

    while ( cinfo.next_scanline < cinfo.image_height )
    {
        UInt32 y = (UInt32)cinfo.next_scanline;
        const UInt8* srcRow = srcPixels + ( (size_t)y * (size_t)width * (size_t)srcBytesPerPixel );
        if ( stripAlpha )
        {
            StripRgbaRowToRgb( srcRow, rgbRowBuffer, width );
            rowPtr[ 0 ] = (JSAMPROW)rgbRowBuffer;
        }
        else
        {
            rowPtr[ 0 ] = (JSAMPROW)srcRow;
        }
        if ( 1 != jpeg_write_scanlines( &cinfo, rowPtr, 1 ) )
        {
            GUCEF_FREE( rgbRowBuffer );
            jpeg_destroy_compress( &cinfo );
            return 0;
        }
    }

    jpeg_finish_compress( &cinfo );
    jpeg_destroy_compress( &cinfo );
    GUCEF_FREE( rgbRowBuffer );

    return ( 0 == destMgr.writeFailed ) ? 1 : 0;
}

/*---------------------------------------------------------------------------*/

static void
EmitMetaUInt32( CORE::TValueMapParserCallbacks* mapCallbacks, UInt32 tagId, UInt32 value )
{
    CORE::TVariantData keyVariant;
    CORE::TVariantData valVariant;

    memset( &keyVariant, 0, sizeof( keyVariant ) );
    memset( &valVariant, 0, sizeof( valVariant ) );

    keyVariant.containedType = GUCEF_DATATYPE_UINT32;
    keyVariant.union_data.uint32_data = tagId;

    valVariant.containedType = GUCEF_DATATYPE_UINT32;
    valVariant.union_data.uint32_data = value;

    mapCallbacks->OnKeyValuePair( mapCallbacks->privateData, &keyVariant, &valVariant );
}

/*---------------------------------------------------------------------------*/

static void
EmitMetaUInt16( CORE::TValueMapParserCallbacks* mapCallbacks, UInt32 tagId, UInt16 value )
{
    CORE::TVariantData keyVariant;
    CORE::TVariantData valVariant;

    memset( &keyVariant, 0, sizeof( keyVariant ) );
    memset( &valVariant, 0, sizeof( valVariant ) );

    keyVariant.containedType = GUCEF_DATATYPE_UINT32;
    keyVariant.union_data.uint32_data = tagId;

    valVariant.containedType = GUCEF_DATATYPE_UINT16;
    valVariant.union_data.uint16_data = value;

    mapCallbacks->OnKeyValuePair( mapCallbacks->privateData, &keyVariant, &valVariant );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERIC CODEC LINK ADAPTERS                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt32
ImageStreamDecode( CORE::TIOAccess* input, CORE::TIOAccess* output, const char* codecType )
{
    TImage* image = GUCEF_NULL;
    void* imageData = GUCEF_NULL;
    UInt32 i = 0;
    UInt32 n = 0;
    int ok = 1;

    if ( GUCEF_NULL == input || GUCEF_NULL == output || GUCEF_NULL == codecType )
        return 0;

    if ( 0 == IMGCODECPLUGIN_DecodeImage( GUCEF_NULL, GUCEF_NULL, codecType, input, &image, &imageData ) )
        return 0;

    ok = ok && WriteAllToIOAccess( output, &image->imageInfo, sizeof( TImageInfo ) );
    for ( i = 0; ok && i < image->imageInfo.nrOfFramesInImage; ++i )
    {
        TImageFrame* frame = &image->frames[ i ];
        ok = ok && WriteAllToIOAccess( output, &frame->frameInfo, sizeof( TImageFrameInfo ) );
        for ( n = 0; ok && n < frame->frameInfo.nrOfMipmapLevels; ++n )
        {
            TImageMipMapLevelInfo* mipInfo = &frame->mipmapLevel[ n ].mipLevelInfo;
            ok = ok && WriteAllToIOAccess( output, mipInfo, sizeof( TImageMipMapLevelInfo ) );
        }
    }

    for ( i = 0; ok && i < image->imageInfo.nrOfFramesInImage; ++i )
    {
        TImageFrame* frame = &image->frames[ i ];
        for ( n = 0; ok && n < frame->frameInfo.nrOfMipmapLevels; ++n )
        {
            TImageMipMapLevel* mipLevel = &frame->mipmapLevel[ n ];
            ok = ok && WriteAllToIOAccess( output, mipLevel->pixelData, mipLevel->pixelDataSizeInBytes );
        }
    }

    IMGCODECPLUGIN_FreeImageStorage( image, imageData );
    return ok ? 1 : 0;
}

/*---------------------------------------------------------------------------*/

static UInt32
ImageStreamEncode( CORE::TIOAccess* input, CORE::TIOAccess* output, int quality, int optimizeCoding, int progressive )
{
    TImageInfo imageInfo;
    TImageFrameInfo frameInfo;
    TImageFrameInfo firstFrameInfo;
    TImageMipMapLevelInfo levelInfo;
    TImageMipMapLevelInfo firstLevelInfo;
    TImage image;
    TImageFrame frame;
    TImageMipMapLevel level;
    UInt32 i = 0;
    UInt32 n = 0;
    UInt32 pixelSize = 0;
    UInt64 pixelDataSize = 0;
    void* pixelData = GUCEF_NULL;
    UInt32 result = 0;

    if ( GUCEF_NULL == input || GUCEF_NULL == output )
        return 0;

    memset( &firstFrameInfo, 0, sizeof( firstFrameInfo ) );
    memset( &firstLevelInfo, 0, sizeof( firstLevelInfo ) );

    if ( !ReadAllFromIOAccess( input, &imageInfo, sizeof( TImageInfo ) ) ||
         GUCEF_IMAGE_TIMAGEINFO_VERSION != imageInfo.version ||
         0 == imageInfo.nrOfFramesInImage )
        return 0;

    for ( i = 0; i < imageInfo.nrOfFramesInImage; ++i )
    {
        if ( !ReadAllFromIOAccess( input, &frameInfo, sizeof( TImageFrameInfo ) ) ||
             GUCEF_IMAGE_TIMAGEFRAMEINFO_VERSION != frameInfo.version ||
             ( 0 == i && 0 == frameInfo.nrOfMipmapLevels ) )
            return 0;
        if ( 0 == i )
            firstFrameInfo = frameInfo;

        for ( n = 0; n < frameInfo.nrOfMipmapLevels; ++n )
        {
            if ( !ReadAllFromIOAccess( input, &levelInfo, sizeof( TImageMipMapLevelInfo ) ) ||
                 GUCEF_IMAGE_TIMAGEMIPMAPLEVELINFO_VERSION != levelInfo.version )
                return 0;
            if ( 0 == i && 0 == n )
                firstLevelInfo = levelInfo;
        }
    }

    pixelSize = GetPixelSize( firstLevelInfo.pixelStorageFormat, firstLevelInfo.pixelComponentDataType );
    pixelDataSize = (UInt64)pixelSize * (UInt64)firstLevelInfo.frameWidth * (UInt64)firstLevelInfo.frameHeight;
    if ( 0 == pixelDataSize || pixelDataSize > (UInt64)GUCEF_UINT32MAX )
        return 0;

    pixelData = GUCEF_MALLOC( (size_t)pixelDataSize );
    if ( GUCEF_NULL == pixelData )
        return 0;

    if ( !ReadAllFromIOAccess( input, pixelData, (size_t)pixelDataSize ) )
    {
        GUCEF_FREE( pixelData );
        return 0;
    }

    memset( &level, 0, sizeof( level ) );
    level.version = GUCEF_IMAGE_TIMAGEMIPMAPLEVEL_VERSION;
    level.mipLevelInfo = firstLevelInfo;
    level.pixelData = pixelData;
    level.pixelDataSizeInBytes = (UInt32)pixelDataSize;

    memset( &frame, 0, sizeof( frame ) );
    frame.version = GUCEF_IMAGE_TIMAGEFRAME_VERSION;
    frame.frameInfo = firstFrameInfo;
    frame.frameInfo.nrOfMipmapLevels = 1;
    frame.mipmapLevel = &level;

    memset( &image, 0, sizeof( image ) );
    image.version = GUCEF_IMAGE_TIMAGE_VERSION;
    image.imageInfo = imageInfo;
    image.imageInfo.nrOfFramesInImage = 1;
    image.frames = &frame;

    result = EncodeJpegImage( &image, output, quality, optimizeCoding, progressive );
    GUCEF_FREE( pixelData );
    return result;
}

/*---------------------------------------------------------------------------*/

static CORE::TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
ImageCodecLinkEncode( void* pluginData                  ,
                      void* codecData                   ,
                      const CORE::TVariantMapApi* params,
                      CORE::TIOAccess* input            ,
                      CORE::TIOAccess* output           ,
                      CORE::TCodecErrorInfo* error      ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    int quality = JPEG_DEFAULT_QUALITY;
    int optimizeCoding = 0;
    int progressive = 0;
    CORE::TCodecStatus paramStatus = GetQualityParam( params, &quality, error );
    (void)pluginData;
    (void)codecData;

    if ( CORE::GUCEF_CODEC_STATUS_OK != paramStatus )
        return paramStatus;

    paramStatus = GetOptionalBoolParam( params, "optimizeCoding", &optimizeCoding, error );
    if ( CORE::GUCEF_CODEC_STATUS_OK != paramStatus )
        return paramStatus;

    paramStatus = GetOptionalBoolParam( params, "progressive", &progressive, error );
    if ( CORE::GUCEF_CODEC_STATUS_OK != paramStatus )
        return paramStatus;

    if ( 0 != ImageStreamEncode( input, output, quality, optimizeCoding, progressive ) )
        return CORE::GUCEF_CODEC_STATUS_OK;

    return SetErrorInfo( error, CORE::GUCEF_CODEC_STATUS_FAILED, "Unable to encode JPEG image" );
}

/*---------------------------------------------------------------------------*/

static CORE::TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
ImageCodecLinkDecode( void* pluginData                  ,
                      void* codecData                   ,
                      const CORE::TVariantMapApi* params,
                      CORE::TIOAccess* input            ,
                      CORE::TIOAccess* output           ,
                      CORE::TCodecErrorInfo* error      ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    (void)pluginData;
    (void)params;

    if ( 0 != ImageStreamDecode( input, output, (const char*)codecData ) )
        return CORE::GUCEF_CODEC_STATUS_OK;

    return SetErrorInfo( error, CORE::GUCEF_CODEC_STATUS_INVALID_INPUT, "Unable to decode JPEG image" );
}

/*---------------------------------------------------------------------------*/

static CORE::TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
ImageCodecLinkGetParameterInfo( void* pluginData                ,
                                void* codecData                 ,
                                UInt32 index                    ,
                                CORE::TCodecParameterInfo* info ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    (void)pluginData;
    (void)codecData;

    if ( GUCEF_NULL == info )
        return CORE::GUCEF_CODEC_STATUS_UNSUPPORTED;

    if ( 0 == index )
    {
        info->name = "quality";
        info->typeId = GUCEF_DATATYPE_INT32;
        info->required = 0;
        info->defaultValue = "85";
        info->description = "JPEG encoding quality from 1 (lowest) to 100 (highest). Out-of-range values are clamped. Decoding ignores it.";
    }
    else if ( 1 == index )
    {
        info->name = "optimizeCoding";
        info->typeId = GUCEF_DATATYPE_BOOLEAN_INT32;
        info->required = 0;
        info->defaultValue = "false";
        info->description = "Enable lossless Huffman table optimization for smaller JPEGs. Decoding ignores it.";
    }
    else if ( 2 == index )
    {
        info->name = "progressive";
        info->typeId = GUCEF_DATATYPE_BOOLEAN_INT32;
        info->required = 0;
        info->defaultValue = "false";
        info->description = "Write a progressive JPEG scan sequence. Decoding ignores it.";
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

#define JPEG_CODEC_CAPABILITIES ( GUCEF_CODEC_CAPABILITY_ENCODE | GUCEF_CODEC_CAPABILITY_DECODE )

#define JPEG_CODEC_LINK( ext )                                                      \
    { sizeof( CORE::TCodecPluginLink ), "ImageCodec", ext, (void*)ext,              \
      JPEG_CODEC_CAPABILITIES, 0, 0,                                                \
      ImageCodecLinkEncode, ImageCodecLinkDecode, ImageCodecLinkGetParameterInfo,   \
      GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL }

static const CORE::TCodecPluginLink g_codecLinks[] =
{
    JPEG_CODEC_LINK( "jpg"  ),
    JPEG_CODEC_LINK( "jpeg" ),
    JPEG_CODEC_LINK( "jpe"  )
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED GENERIC CODEC PLUGIN API                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_GetApiVersion( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return GUCEF_CODECPLUGIN_API_VERSION;
}

/*---------------------------------------------------------------------------*/

CORE::TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Init( void** plugdata                        ,
                  TGucefCoreCApi* coreApi                ,
                  const CORE::TVariantMapApi* pluginParams ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    (void)pluginParams;

    g_coreApi = coreApi;
    if ( GUCEF_NULL != plugdata )
        *plugdata = GUCEF_NULL;
    return CORE::GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

CORE::TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Shutdown( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    (void)plugdata;

    g_coreApi = GUCEF_NULL;
    return CORE::GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Description( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    (void)plugdata;
    return "imgpluginJPEG: image codec providing JPEG support via libjpeg";
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Copyright( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    (void)plugdata;
    return "Copyright (C) 1998 - 2026.  Dinand Vanvelzen.  Apache License 2.0.  Uses IJG libjpeg.";
}

/*---------------------------------------------------------------------------*/

CORE::TVersion GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Version( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    CORE::TVersion version;
    (void)plugdata;

    version.major = IMGPLUGIN_JPEG_MAJOR_VERSION;
    version.minor = IMGPLUGIN_JPEG_MINOR_VERSION;
    version.patch = IMGPLUGIN_JPEG_PATCH_VERSION;
    version.release = IMGPLUGIN_JPEG_RELEASE_VERSION;
    return version;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_GetCodecCount( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    (void)plugdata;
    return g_codecCount;
}

/*---------------------------------------------------------------------------*/

CORE::TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_GetCodecLink( void* plugdata                        ,
                          UInt32 index                          ,
                          const CORE::TCodecPluginLink** codecLink ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    (void)plugdata;

    if ( GUCEF_NULL == codecLink )
        return CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER;
    if ( index >= g_codecCount )
    {
        *codecLink = GUCEF_NULL;
        return CORE::GUCEF_CODEC_STATUS_UNSUPPORTED;
    }
    *codecLink = &g_codecLinks[ index ];
    return CORE::GUCEF_CODEC_STATUS_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED IMAGE CODEC PLUGIN API                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCODECPLUGIN_FreeImageStorage( TImage* image   ,
                                 void* imageData ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    UInt32 i = 0;
    UInt32 frameCount = 0;
    (void)imageData;

    if ( GUCEF_NULL == image )
        return 0;

    frameCount = image->imageInfo.nrOfFramesInImage;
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

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCODECPLUGIN_DecodeImage( void* pluginData       ,
                            void* codecData        ,
                            const char* codecType  ,
                            CORE::TIOAccess* input ,
                            TImage** imageOutput   ,
                            void** imageData       ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    (void)pluginData;
    (void)codecData;

    if ( GUCEF_NULL == codecType || GUCEF_NULL == input || GUCEF_NULL == imageOutput || GUCEF_NULL == imageData )
        return 0;
    if ( !IsSupportedCodecType( codecType ) )
        return 0;

    return DecodeJpegImage( input, imageOutput, imageData );
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCODECPLUGIN_DecodeImageMetaData( void* pluginData                             ,
                                    void* codecData                              ,
                                    const char* codecType                        ,
                                    CORE::TIOAccess* input                       ,
                                    CORE::TValueMapParserCallbacks* mapCallbacks ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    struct jpeg_decompress_struct cinfo;
    SJpegErrorMgr jerr;
    SJpegIOAccessSrcMgr srcMgr;
    (void)pluginData;
    (void)codecData;

    if ( GUCEF_NULL == mapCallbacks || GUCEF_NULL == codecType || GUCEF_NULL == input )
        return 0;
    if ( !IsSupportedCodecType( codecType ) )
        return 0;

    memset( &cinfo, 0, sizeof( cinfo ) );
    InitJpegErrorMgr( &jerr );
    cinfo.err = &jerr.pub;

    if ( setjmp( jerr.setjmpBuffer ) )
    {
        jpeg_destroy_decompress( &cinfo );
        return 0;
    }

    jpeg_create_decompress( &cinfo );
    SetupIOAccessSource( &cinfo, &srcMgr, input );

    if ( JPEG_HEADER_OK != jpeg_read_header( &cinfo, TRUE ) )
    {
        jpeg_destroy_decompress( &cinfo );
        return 0;
    }

    if ( GUCEF_NULL != mapCallbacks->OnValueMapBegin )
        mapCallbacks->OnValueMapBegin( mapCallbacks->privateData, 0, 0 );

    if ( GUCEF_NULL != mapCallbacks->OnKeyValuePair )
    {
        EmitMetaUInt32( mapCallbacks, GUCEF_IMAGE_TAG_EXIF_IFD_IMAGE_WIDTH, (UInt32)cinfo.image_width );
        EmitMetaUInt32( mapCallbacks, GUCEF_IMAGE_TAG_EXIF_IFD_IMAGE_HEIGHT, (UInt32)cinfo.image_height );
        EmitMetaUInt32( mapCallbacks, GUCEF_IMAGE_TAG_EXIF_IFD_SAMPLES_PER_PIXEL, (UInt32)cinfo.num_components );
        EmitMetaUInt32( mapCallbacks, GUCEF_IMAGE_TAG_EXIF_IFD_BITS_PER_SAMPLE, (UInt32)cinfo.data_precision );

        if ( cinfo.saw_JFIF_marker && 0 != cinfo.density_unit )
        {
            UInt16 exifUnit = ( 1 == cinfo.density_unit ) ? 2 : ( ( 2 == cinfo.density_unit ) ? 3 : 1 );
            EmitMetaUInt32( mapCallbacks, GUCEF_IMAGE_TAG_EXIF_IFD_X_RESOLUTION, (UInt32)cinfo.X_density );
            EmitMetaUInt32( mapCallbacks, GUCEF_IMAGE_TAG_EXIF_IFD_Y_RESOLUTION, (UInt32)cinfo.Y_density );
            EmitMetaUInt16( mapCallbacks, GUCEF_IMAGE_TAG_EXIF_IFD_RESOLUTION_UNIT, exifUnit );
        }
    }

    if ( GUCEF_NULL != mapCallbacks->OnValueMapEnd )
        mapCallbacks->OnValueMapEnd( mapCallbacks->privateData );

    jpeg_destroy_decompress( &cinfo );
    return 1;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCODECPLUGIN_EncodeImage( void* pluginData        ,
                            void* codecData         ,
                            const char* codecType   ,
                            TImage* inputImage      ,
                            CORE::TIOAccess* output ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    (void)pluginData;
    (void)codecData;

    if ( GUCEF_NULL == codecType || GUCEF_NULL == inputImage || GUCEF_NULL == output )
        return 0;
    if ( !IsSupportedCodecType( codecType ) )
        return 0;

    return EncodeJpegImage( inputImage, output, JPEG_DEFAULT_QUALITY, 0, 0 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
