/*
 *  codecspluginZSTD: Codec plugin for Zstandard (zstd) compression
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

#include <stdlib.h>               /* for memory utils */
#include <string.h>               /* for memset */

#include "zstd.h"
#include "zstd_errors.h"

#include "codecspluginZSTD.h"     /* function prototypes for this plugin */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

#define CODECSPLUGIN_ZSTD_MAYOR_VERSION       0
#define CODECSPLUGIN_ZSTD_MINOR_VERSION       1
#define CODECSPLUGIN_ZSTD_PATCH_VERSION       0
#define CODECSPLUGIN_ZSTD_RELEASE_VERSION     0

/*---------------------------------------------------------------------------*/

static TCodecStatus
SetError( TCodecErrorInfo* error, TCodecStatus status, const char* message )
{
    if ( GUCEF_NULL != error && GUCEF_NULL != message )
    {
        strncpy( error->message, message, GUCEF_CODEC_ERRORINFO_MESSAGE_SIZE-1 );
        error->message[ GUCEF_CODEC_ERRORINFO_MESSAGE_SIZE-1 ] = '\0';
    }
    return status;
}

/*---------------------------------------------------------------------------*/

/* Looks up a parameter, returns 1 when it is there */
static int
GetParam( const TVariantMapApi* params, const char* name, TVariantData* value )
{
    TVariantData key;

    if ( GUCEF_NULL == params || GUCEF_NULL == params->at_key )
        return 0;

    memset( &key, 0, sizeof( key ) );
    key.containedType = GUCEF_DATATYPE_ASCII_STRING;
    key.union_data.heap_data.union_data.const_char_heap_data = name;
    key.union_data.heap_data.heap_data_size = (UInt32) strlen( name ) + 1;
    key.union_data.heap_data.heap_data_is_linked = 1;

    memset( value, 0, sizeof( *value ) );
    params->at_key( params->privateData, &key, value );
    return GUCEF_DATATYPE_UNKNOWN != value->containedType ? 1 : 0;
}

/*---------------------------------------------------------------------------*/

/* A parameter as a whole number: native integers, or text that is a decimal number. Returns 1 when it is one */
static int
GetIntParam( const TVariantMapApi* params, const char* name, Int64* result, int* isPresent )
{
    TVariantData value;
    *isPresent = GetParam( params, name, &value );
    if ( 0 == *isPresent )
        return 0;

    switch ( value.containedType )
    {
        case GUCEF_DATATYPE_INT8 : { *result = value.union_data.int8_data; return 1; }
        case GUCEF_DATATYPE_UINT8 : { *result = value.union_data.uint8_data; return 1; }
        case GUCEF_DATATYPE_INT16 : { *result = value.union_data.int16_data; return 1; }
        case GUCEF_DATATYPE_UINT16 : { *result = value.union_data.uint16_data; return 1; }
        case GUCEF_DATATYPE_INT32 : { *result = value.union_data.int32_data; return 1; }
        case GUCEF_DATATYPE_UINT32 : { *result = value.union_data.uint32_data; return 1; }
        case GUCEF_DATATYPE_INT64 : { *result = value.union_data.int64_data; return 1; }
        case GUCEF_DATATYPE_UINT64 : { *result = (Int64) value.union_data.uint64_data; return 1; }
        case GUCEF_DATATYPE_ASCII_STRING :
        case GUCEF_DATATYPE_UTF8_STRING :
        {
            const char* text = value.union_data.heap_data.union_data.const_char_heap_data;
            UInt32 size = value.union_data.heap_data.heap_data_size;
            UInt32 i = 0;
            Int64 number = 0;
            int negative = 0;
            int digits = 0;

            if ( GUCEF_NULL == text )
                return 0;
            if ( i < size && '-' == text[ i ] ) { negative = 1; ++i; }
            for ( ; i < size && '\0' != text[ i ]; ++i )
            {
                if ( text[ i ] < '0' || text[ i ] > '9' || digits > 9 )
                    return 0;
                number = number * 10 + ( text[ i ] - '0' );
                ++digits;
            }
            if ( 0 == digits )
                return 0;
            *result = negative ? -number : number;
            return 1;
        }
        default :
            return 0;
    }
}

/*---------------------------------------------------------------------------*/

/**
 *  Writes all of the given bytes to the output, also when the output only accepts part of the data per write call
 *  Returns 1 on success and 0 if the output stops accepting data
 */
static int
WriteAllToOutput( TIOAccess* output    ,
                  const UInt8* data    ,
                  UInt32 dataSize      )
{
    while ( dataSize > 0 )
    {
        UInt32 bytesWritten = output->write( output, data, 1, dataSize );
        if ( 0 == bytesWritten || bytesWritten > dataSize )
            return 0;
        data += bytesWritten;
        dataSize -= bytesWritten;
    }
    return 1;
}


/*---------------------------------------------------------------------------*/

/* Maps a failure of zstd to the status of the codec interface: damaged input or a failure of the system */
static TCodecStatus
SetZstdError( TCodecErrorInfo* error, size_t zstdResult, const char* what )
{
    ZSTD_ErrorCode code = ZSTD_getErrorCode( zstdResult );
    char message[ GUCEF_CODEC_ERRORINFO_MESSAGE_SIZE ];
    size_t i = 0;
    const char* detail = ZSTD_getErrorName( zstdResult );
    size_t whatSize = strlen( what );

    if ( GUCEF_NULL != error )
    {
        /* what + ": " + the zstd text, cut to what fits */
        if ( whatSize > sizeof( message ) - 3 )
            whatSize = sizeof( message ) - 3;
        memcpy( message, what, whatSize );
        message[ whatSize++ ] = ':';
        message[ whatSize++ ] = ' ';
        for ( i = 0; whatSize < sizeof( message ) - 1 && '\0' != detail[ i ]; ++i, ++whatSize )
            message[ whatSize ] = detail[ i ];
        message[ whatSize ] = '\0';
    }
    else
    {
        message[ 0 ] = '\0';
    }

    if ( ZSTD_error_memory_allocation == code || ZSTD_error_workSpace_tooSmall == code || ZSTD_error_dstSize_tooSmall == code )
        return SetError( error, GUCEF_CODEC_STATUS_FAILED, message );
    return SetError( error, GUCEF_CODEC_STATUS_INVALID_INPUT, message );
}

/*---------------------------------------------------------------------------*/

/* The compression level from the parameters: "level", from ZSTD_minCLevel() (fastest) to ZSTD_maxCLevel() (smallest) */
static TCodecStatus
GetCompressionLevel( const TVariantMapApi* params, int* level, TCodecErrorInfo* error )
{
    Int64 value = 0;
    int isPresent = 0;

    *level = ZSTD_defaultCLevel();
    if ( 0 == GetIntParam( params, "level", &value, &isPresent ) )
    {
        if ( 0 != isPresent )
            return SetError( error, GUCEF_CODEC_STATUS_INVALID_PARAMETER, "The parameter \"level\" must be a whole number" );
        return GUCEF_CODEC_STATUS_OK;
    }
    if ( value < ZSTD_minCLevel() || value > ZSTD_maxCLevel() )
        return SetError( error, GUCEF_CODEC_STATUS_INVALID_PARAMETER, "The parameter \"level\" is outside the range of levels of zstd" );
    *level = (int) value;
    return GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

/* The largest window, as log2 of its size, a frame may ask of the decoder: "windowLogMax", by default all that zstd supports */
static TCodecStatus
GetWindowLogMax( const TVariantMapApi* params, int* windowLogMax, TCodecErrorInfo* error )
{
    Int64 value = 0;
    int isPresent = 0;
    ZSTD_bounds bounds = ZSTD_dParam_getBounds( ZSTD_d_windowLogMax );

    *windowLogMax = bounds.upperBound;
    if ( 0 == GetIntParam( params, "windowLogMax", &value, &isPresent ) )
    {
        if ( 0 != isPresent )
            return SetError( error, GUCEF_CODEC_STATUS_INVALID_PARAMETER, "The parameter \"windowLogMax\" must be a whole number" );
        return GUCEF_CODEC_STATUS_OK;
    }
    if ( value < bounds.lowerBound || value > bounds.upperBound )
        return SetError( error, GUCEF_CODEC_STATUS_INVALID_PARAMETER, "The parameter \"windowLogMax\" is outside the range of window sizes of zstd" );
    *windowLogMax = (int) value;
    return GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

static TCodecStatus
ZstdCompress( TIOAccess* input        ,
              TIOAccess* output       ,
              int level               ,
              TCodecErrorInfo* error  )
{
    TCodecStatus status = GUCEF_CODEC_STATUS_OK;
    size_t inputBufferSize = ZSTD_CStreamInSize();
    size_t outputBufferSize = ZSTD_CStreamOutSize();
    UInt8* tempInputBuffer = (UInt8*) malloc( inputBufferSize );
    UInt8* tempOutputBuffer = (UInt8*) malloc( outputBufferSize );
    ZSTD_CCtx* context = ZSTD_createCCtx();
    int isLastChunk = 0;
    size_t zstdResult = 0;

    if ( GUCEF_NULL == tempInputBuffer || GUCEF_NULL == tempOutputBuffer || GUCEF_NULL == context )
    {
        ZSTD_freeCCtx( context );
        free( tempInputBuffer );
        free( tempOutputBuffer );
        return SetError( error, GUCEF_CODEC_STATUS_FAILED, "Out of memory" );
    }

    zstdResult = ZSTD_CCtx_setParameter( context, ZSTD_c_compressionLevel, level );
    if ( ZSTD_isError( zstdResult ) )
        status = SetZstdError( error, zstdResult, "zstd refused the compression level" );

    /* read blocks of data from the input, encode them and write them to the output, at the end of the input the frame is ended */
    while ( GUCEF_CODEC_STATUS_OK == status && 0 == isLastChunk )
    {
        ZSTD_inBuffer in;
        ZSTD_EndDirective mode;
        int isFrameDone = 0;

        in.src = tempInputBuffer;
        in.size = input->read( input, tempInputBuffer, 1, (UInt32) inputBufferSize );
        in.pos = 0;
        isLastChunk = ( 0 == in.size ) ? 1 : 0;
        mode = isLastChunk ? ZSTD_e_end : ZSTD_e_continue;

        do
        {
            ZSTD_outBuffer out;
            out.dst = tempOutputBuffer;
            out.size = outputBufferSize;
            out.pos = 0;

            zstdResult = ZSTD_compressStream2( context, &out, &in, mode );
            if ( ZSTD_isError( zstdResult ) )
            {
                status = SetZstdError( error, zstdResult, "zstd failed to compress" );
                break;
            }
            if ( 0 == WriteAllToOutput( output, tempOutputBuffer, (UInt32) out.pos ) )
            {
                status = SetError( error, GUCEF_CODEC_STATUS_FAILED, "Unable to write the output" );
                break;
            }
            isFrameDone = isLastChunk ? ( 0 == zstdResult ) : ( in.pos == in.size );
        }
        while ( 0 == isFrameDone );
    }

    ZSTD_freeCCtx( context );
    free( tempInputBuffer );
    free( tempOutputBuffer );
    return status;
}

/*---------------------------------------------------------------------------*/

static TCodecStatus
ZstdDecompress( TIOAccess* input        ,
                TIOAccess* output       ,
                int windowLogMax        ,
                TCodecErrorInfo* error  )
{
    TCodecStatus status = GUCEF_CODEC_STATUS_OK;
    size_t inputBufferSize = ZSTD_DStreamInSize();
    size_t outputBufferSize = ZSTD_DStreamOutSize();
    UInt8* tempInputBuffer = (UInt8*) malloc( inputBufferSize );
    UInt8* tempOutputBuffer = (UInt8*) malloc( outputBufferSize );
    ZSTD_DCtx* context = ZSTD_createDCtx();
    size_t zstdResult = 1;      /* 0 once a frame ended, so what is left at the end of the input tells if the last frame is complete */
    int isEndOfInput = 0;

    if ( GUCEF_NULL == tempInputBuffer || GUCEF_NULL == tempOutputBuffer || GUCEF_NULL == context )
    {
        ZSTD_freeDCtx( context );
        free( tempInputBuffer );
        free( tempOutputBuffer );
        return SetError( error, GUCEF_CODEC_STATUS_FAILED, "Out of memory" );
    }

    zstdResult = ZSTD_DCtx_setParameter( context, ZSTD_d_windowLogMax, windowLogMax );
    if ( ZSTD_isError( zstdResult ) )
        status = SetZstdError( error, zstdResult, "zstd refused the window size" );
    zstdResult = 1;

    /*
     *  read blocks of data from the input, decode them and write them to the output until the end of the input
     *  the input holds any number of frames, one after the other, and skippable frames (as seekable zstd files have)
     */
    while ( GUCEF_CODEC_STATUS_OK == status && 0 == isEndOfInput )
    {
        ZSTD_inBuffer in;
        ZSTD_outBuffer out;

        in.src = tempInputBuffer;
        in.size = input->read( input, tempInputBuffer, 1, (UInt32) inputBufferSize );
        in.pos = 0;
        if ( 0 == in.size )
        {
            isEndOfInput = 1;
            break;
        }

        /*
         *  keep decoding until all input is taken and the decoder has no more output buffered: a full output buffer
         *  means more may be buffered, unless the frame ended (zstd returned 0: ended and flushed), as then a further
         *  call would only be asked for the header of a next frame
         */
        do
        {
            out.dst = tempOutputBuffer;
            out.size = outputBufferSize;
            out.pos = 0;

            zstdResult = ZSTD_decompressStream( context, &out, &in );
            if ( ZSTD_isError( zstdResult ) )
            {
                status = SetZstdError( error, zstdResult, "The input is not valid compressed data" );
                break;
            }
            if ( 0 == WriteAllToOutput( output, tempOutputBuffer, (UInt32) out.pos ) )
            {
                status = SetError( error, GUCEF_CODEC_STATUS_FAILED, "Unable to write the output" );
                break;
            }
        }
        while ( in.pos < in.size || ( out.pos == out.size && 0 != zstdResult ) );
    }

    if ( GUCEF_CODEC_STATUS_OK == status && 0 != zstdResult )
        status = SetError( error, GUCEF_CODEC_STATUS_INVALID_INPUT, "The input ended before the end of the compressed data" );

    ZSTD_freeDCtx( context );
    free( tempInputBuffer );
    free( tempOutputBuffer );
    return status;
}

/*---------------------------------------------------------------------------*/

static TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
ZstdEncode( void* pluginData             ,
            void* codecData              ,
            const TVariantMapApi* params ,
            TIOAccess* input             ,
            TIOAccess* output            ,
            TCodecErrorInfo* error       ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    int level = 0;
    TCodecStatus status = GUCEF_CODEC_STATUS_OK;

    if ( GUCEF_NULL == input || GUCEF_NULL == output )
        return SetError( error, GUCEF_CODEC_STATUS_INVALID_PARAMETER, "No input or output" );

    status = GetCompressionLevel( params, &level, error );
    if ( GUCEF_CODEC_STATUS_OK != status )
        return status;
    return ZstdCompress( input, output, level, error );
}

/*---------------------------------------------------------------------------*/

static TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
ZstdDecode( void* pluginData             ,
            void* codecData              ,
            const TVariantMapApi* params ,
            TIOAccess* input             ,
            TIOAccess* output            ,
            TCodecErrorInfo* error       ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    int windowLogMax = 0;
    TCodecStatus status = GUCEF_CODEC_STATUS_OK;

    if ( GUCEF_NULL == input || GUCEF_NULL == output )
        return SetError( error, GUCEF_CODEC_STATUS_INVALID_PARAMETER, "No input or output" );

    status = GetWindowLogMax( params, &windowLogMax, error );
    if ( GUCEF_CODEC_STATUS_OK != status )
        return status;
    return ZstdDecompress( input, output, windowLogMax, error );
}

/*---------------------------------------------------------------------------*/

static TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
ZstdGetParameterInfo( void* pluginData          ,
                      void* codecData           ,
                      UInt32 index              ,
                      TCodecParameterInfo* info ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    if ( GUCEF_NULL == info || index > 1 )
        return GUCEF_CODEC_STATUS_UNSUPPORTED;

    if ( 0 == index )
    {
        info->name = "level";
        info->typeId = GUCEF_DATATYPE_INT32;
        info->required = 0;
        info->defaultValue = "3";
        info->description = "Compression level: negative levels are faster and larger, 1 to 19 are the regular levels, 20 to 22 the ultra levels that need much memory. The range is given by ZSTD_minCLevel() and ZSTD_maxCLevel(). Decompression ignores it";
        return GUCEF_CODEC_STATUS_OK;
    }
    info->name = "windowLogMax";
    info->typeId = GUCEF_DATATYPE_INT32;
    info->required = 0;
    info->defaultValue = GUCEF_NULL;
    info->description = "Decompression: the largest window a frame may use, as log2 of its size in bytes. By default the largest window zstd supports. Compression ignores it";
    return GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

#define ZSTD_COMPRESSION_CAPABILITIES   ( GUCEF_CODEC_CAPABILITY_ENCODE | GUCEF_CODEC_CAPABILITY_DECODE | GUCEF_CODEC_CAPABILITY_DETERMINISTIC )

static TCodecPluginLink codecLinks[] =
{
    { sizeof( TCodecPluginLink ), "CompressionCodec", "zstd", GUCEF_NULL, ZSTD_COMPRESSION_CAPABILITIES, 0, 0,
      ZstdEncode, ZstdDecode, ZstdGetParameterInfo, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL }
};
static const UInt32 codecLinkCount = (UInt32) ( sizeof( codecLinks ) / sizeof( codecLinks[ 0 ] ) );

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_GetApiVersion( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return GUCEF_CODECPLUGIN_API_VERSION;
}

/*---------------------------------------------------------------------------*/

TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Init( void** plugdata                    ,
                  TGucefCoreCApi* coreApi            ,
                  const TVariantMapApi* pluginParams ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    *plugdata = GUCEF_NULL;
    return GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Shutdown( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Description( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "codecspluginZSTD: Zstandard (de)compression codec using zstd 1.6.0\0";
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Copyright( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "Plugin Copyright (C) Dinand Vanvelzen. 1998 - 2026.  Licensed under the Apache License, Version 2.0. Zstandard Copyright (c) Meta Platforms, Inc. and affiliates, BSD licensed\0";
}

/*---------------------------------------------------------------------------*/

TVersion GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Version( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    TVersion version;

    version.major = CODECSPLUGIN_ZSTD_MAYOR_VERSION;
    version.minor = CODECSPLUGIN_ZSTD_MINOR_VERSION;
    version.patch = CODECSPLUGIN_ZSTD_PATCH_VERSION;
    version.release = CODECSPLUGIN_ZSTD_RELEASE_VERSION;

    return version;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_GetCodecCount( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return codecLinkCount;
}

/*---------------------------------------------------------------------------*/

TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_GetCodecLink( void* plugdata                     ,
                          UInt32 index                       ,
                          const TCodecPluginLink** codecLink ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    if ( GUCEF_NULL == codecLink )
        return GUCEF_CODEC_STATUS_INVALID_PARAMETER;
    if ( index >= codecLinkCount )
    {
        *codecLink = GUCEF_NULL;
        return GUCEF_CODEC_STATUS_UNSUPPORTED;
    }
    *codecLink = &codecLinks[ index ];
    return GUCEF_CODEC_STATUS_OK;
}

/*-------------------------------------------------------------------------*/
