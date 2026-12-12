/*
 *  codecspluginLZ4: Codec plugin for LZ4 frame and block compression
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

#include "lz4.h"
#include "lz4hc.h"
#include "lz4frame.h"

#include "codecspluginLZ4.h"      /* function prototypes for this plugin */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

#define CODECSPLUGIN_LZ4_MAYOR_VERSION        0
#define CODECSPLUGIN_LZ4_MINOR_VERSION        1
#define CODECSPLUGIN_LZ4_PATCH_VERSION        0
#define CODECSPLUGIN_LZ4_RELEASE_VERSION      0

#define TEMP_READ_BUFFER_SIZE                 (64 * 1024)

/* The slowest the fast levels go: level -n of the codec is an acceleration of n + 1 */
#define LOWEST_COMPRESSION_LEVEL              (-65535)

/* What a codec of this plugin does, the codecData of its link */
typedef enum ELz4CodecKind
{
    LZ4CODEC_FRAME = 0,
    LZ4CODEC_BLOCK
} TLz4CodecKind;

typedef struct SLz4Codec
{
    TLz4CodecKind kind;
} TLz4Codec;

static TLz4Codec frameCodec = { LZ4CODEC_FRAME };
static TLz4Codec blockCodec = { LZ4CODEC_BLOCK };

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

/* The compression level from the parameters: "level", 0 (fast, the default), negative (faster) or up to LZ4HC_CLEVEL_MAX (smaller) */
static TCodecStatus
GetCompressionLevel( const TVariantMapApi* params, int* level, TCodecErrorInfo* error )
{
    Int64 value = 0;
    int isPresent = 0;

    *level = 0;
    if ( 0 == GetIntParam( params, "level", &value, &isPresent ) )
    {
        if ( 0 != isPresent )
            return SetError( error, GUCEF_CODEC_STATUS_INVALID_PARAMETER, "The parameter \"level\" must be a whole number" );
        return GUCEF_CODEC_STATUS_OK;
    }
    if ( value < LOWEST_COMPRESSION_LEVEL || value > LZ4F_compressionLevel_max() )
        return SetError( error, GUCEF_CODEC_STATUS_INVALID_PARAMETER, "The parameter \"level\" is outside the range of levels of LZ4" );
    *level = (int) value;
    return GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

static TCodecStatus
SetLz4FrameError( TCodecErrorInfo* error, size_t lz4Result, TCodecStatus status, const char* what )
{
    char message[ GUCEF_CODEC_ERRORINFO_MESSAGE_SIZE ];
    const char* detail = LZ4F_getErrorName( lz4Result );
    size_t whatSize = strlen( what );
    size_t i = 0;

    if ( whatSize > sizeof( message ) - 3 )
        whatSize = sizeof( message ) - 3;
    memcpy( message, what, whatSize );
    message[ whatSize++ ] = ':';
    message[ whatSize++ ] = ' ';
    for ( i = 0; whatSize < sizeof( message ) - 1 && '\0' != detail[ i ]; ++i, ++whatSize )
        message[ whatSize ] = detail[ i ];
    message[ whatSize ] = '\0';
    return SetError( error, status, message );
}

/*---------------------------------------------------------------------------*/

static TCodecStatus
Lz4FrameCompress( TIOAccess* input        ,
                  TIOAccess* output       ,
                  int level               ,
                  TCodecErrorInfo* error  )
{
    TCodecStatus status = GUCEF_CODEC_STATUS_OK;
    LZ4F_cctx* context = GUCEF_NULL;
    LZ4F_preferences_t preferences;
    size_t lz4Result = 0;
    size_t outputBufferSize = 0;
    UInt8* tempInputBuffer = (UInt8*) malloc( TEMP_READ_BUFFER_SIZE );
    UInt8* tempOutputBuffer = GUCEF_NULL;
    UInt32 bytesRead = 0;

    memset( &preferences, 0, sizeof( preferences ) );
    preferences.compressionLevel = level;
    preferences.frameInfo.contentChecksumFlag = LZ4F_contentChecksumEnabled;

    /* room for the header, for the compressed form of one block of input and for the end of the frame: the largest of the three */
    outputBufferSize = LZ4F_compressBound( TEMP_READ_BUFFER_SIZE, &preferences );
    if ( outputBufferSize < LZ4F_HEADER_SIZE_MAX )
        outputBufferSize = LZ4F_HEADER_SIZE_MAX;
    tempOutputBuffer = (UInt8*) malloc( outputBufferSize );

    lz4Result = LZ4F_createCompressionContext( &context, LZ4F_VERSION );
    if ( GUCEF_NULL == tempInputBuffer || GUCEF_NULL == tempOutputBuffer || LZ4F_isError( lz4Result ) )
    {
        LZ4F_freeCompressionContext( context );
        free( tempInputBuffer );
        free( tempOutputBuffer );
        return SetError( error, GUCEF_CODEC_STATUS_FAILED, "Out of memory" );
    }

    lz4Result = LZ4F_compressBegin( context, tempOutputBuffer, outputBufferSize, &preferences );
    if ( LZ4F_isError( lz4Result ) )
        status = SetLz4FrameError( error, lz4Result, GUCEF_CODEC_STATUS_FAILED, "LZ4 failed to start the frame" );
    else
    if ( 0 == WriteAllToOutput( output, tempOutputBuffer, (UInt32) lz4Result ) )
        status = SetError( error, GUCEF_CODEC_STATUS_FAILED, "Unable to write the output" );

    /* read blocks of data from the input, encode them and write them to the output */
    while ( GUCEF_CODEC_STATUS_OK == status )
    {
        bytesRead = input->read( input, tempInputBuffer, 1, TEMP_READ_BUFFER_SIZE );
        if ( 0 == bytesRead )
            break;

        lz4Result = LZ4F_compressUpdate( context, tempOutputBuffer, outputBufferSize, tempInputBuffer, bytesRead, GUCEF_NULL );
        if ( LZ4F_isError( lz4Result ) )
            status = SetLz4FrameError( error, lz4Result, GUCEF_CODEC_STATUS_FAILED, "LZ4 failed to compress" );
        else
        if ( 0 == WriteAllToOutput( output, tempOutputBuffer, (UInt32) lz4Result ) )
            status = SetError( error, GUCEF_CODEC_STATUS_FAILED, "Unable to write the output" );
    }

    if ( GUCEF_CODEC_STATUS_OK == status )
    {
        lz4Result = LZ4F_compressEnd( context, tempOutputBuffer, outputBufferSize, GUCEF_NULL );
        if ( LZ4F_isError( lz4Result ) )
            status = SetLz4FrameError( error, lz4Result, GUCEF_CODEC_STATUS_FAILED, "LZ4 failed to end the frame" );
        else
        if ( 0 == WriteAllToOutput( output, tempOutputBuffer, (UInt32) lz4Result ) )
            status = SetError( error, GUCEF_CODEC_STATUS_FAILED, "Unable to write the output" );
    }

    LZ4F_freeCompressionContext( context );
    free( tempInputBuffer );
    free( tempOutputBuffer );
    return status;
}

/*---------------------------------------------------------------------------*/

#define FRAME_OUTPUT_BUFFER_SIZE        (256 * 1024)

static TCodecStatus
Lz4FrameDecompress( TIOAccess* input       ,
                    TIOAccess* output      ,
                    TCodecErrorInfo* error )
{
    TCodecStatus status = GUCEF_CODEC_STATUS_OK;
    LZ4F_dctx* context = GUCEF_NULL;
    size_t lz4Result = 1;       /* 0 once a frame ended, so what is left at the end of the input tells if the last frame is complete */
    UInt8* tempInputBuffer = (UInt8*) malloc( TEMP_READ_BUFFER_SIZE );
    UInt8* tempOutputBuffer = (UInt8*) malloc( FRAME_OUTPUT_BUFFER_SIZE );
    size_t createResult = LZ4F_createDecompressionContext( &context, LZ4F_VERSION );

    if ( GUCEF_NULL == tempInputBuffer || GUCEF_NULL == tempOutputBuffer || LZ4F_isError( createResult ) )
    {
        LZ4F_freeDecompressionContext( context );
        free( tempInputBuffer );
        free( tempOutputBuffer );
        return SetError( error, GUCEF_CODEC_STATUS_FAILED, "Out of memory" );
    }

    /*
     *  read blocks of data from the input, decode them and write them to the output until the end of the input
     *  the input holds any number of frames, one after the other, and skippable frames
     */
    while ( GUCEF_CODEC_STATUS_OK == status )
    {
        size_t inputPos = 0;
        size_t inputSize = input->read( input, tempInputBuffer, 1, TEMP_READ_BUFFER_SIZE );
        if ( 0 == inputSize )
            break;

        /* keep decoding until all input is taken and the decoder has no more output buffered */
        while ( GUCEF_CODEC_STATUS_OK == status )
        {
            size_t outputSize = FRAME_OUTPUT_BUFFER_SIZE;
            size_t inputTaken = inputSize - inputPos;

            lz4Result = LZ4F_decompress( context, tempOutputBuffer, &outputSize, tempInputBuffer + inputPos, &inputTaken, GUCEF_NULL );
            if ( LZ4F_isError( lz4Result ) )
            {
                status = SetLz4FrameError( error, lz4Result, GUCEF_CODEC_STATUS_INVALID_INPUT, "The input is not valid compressed data" );
                break;
            }
            if ( 0 == WriteAllToOutput( output, tempOutputBuffer, (UInt32) outputSize ) )
            {
                status = SetError( error, GUCEF_CODEC_STATUS_FAILED, "Unable to write the output" );
                break;
            }
            inputPos += inputTaken;
            /* a full output buffer means more may be buffered, unless the frame ended: a further call would only be asked for the header of a next frame */
            if ( inputPos >= inputSize && ( outputSize < FRAME_OUTPUT_BUFFER_SIZE || 0 == lz4Result ) )
                break;
            if ( 0 == inputTaken && 0 == outputSize )
            {
                status = SetError( error, GUCEF_CODEC_STATUS_INVALID_INPUT, "The decoder makes no progress on the input" );
                break;
            }
        }
    }

    if ( GUCEF_CODEC_STATUS_OK == status && 0 != lz4Result )
        status = SetError( error, GUCEF_CODEC_STATUS_INVALID_INPUT, "The input ended before the end of the compressed data" );

    LZ4F_freeDecompressionContext( context );
    free( tempInputBuffer );
    free( tempOutputBuffer );
    return status;
}

/*---------------------------------------------------------------------------*/

/* Reads all of the input into one buffer, which the caller frees. Returns 1 on success */
static int
ReadAllFromInput( TIOAccess* input, UInt8** data, size_t* dataSize )
{
    size_t capacity = TEMP_READ_BUFFER_SIZE;
    size_t size = 0;
    UInt8* buffer = (UInt8*) malloc( capacity );
    UInt32 bytesRead = 0;

    if ( GUCEF_NULL == buffer )
        return 0;

    for ( ;; )
    {
        if ( capacity - size < TEMP_READ_BUFFER_SIZE )
        {
            UInt8* grown = GUCEF_NULL;
            capacity *= 2;
            grown = (UInt8*) realloc( buffer, capacity );
            if ( GUCEF_NULL == grown )
            {
                free( buffer );
                return 0;
            }
            buffer = grown;
        }
        bytesRead = input->read( input, buffer + size, 1, TEMP_READ_BUFFER_SIZE );
        if ( 0 == bytesRead )
            break;
        size += bytesRead;
    }

    *data = buffer;
    *dataSize = size;
    return 1;
}

/*---------------------------------------------------------------------------*/

/* One raw LZ4 block: it holds no sizes of its own, so the whole input is one block */
static TCodecStatus
Lz4BlockCompress( TIOAccess* input        ,
                  TIOAccess* output       ,
                  int level               ,
                  TCodecErrorInfo* error  )
{
    TCodecStatus status = GUCEF_CODEC_STATUS_OK;
    UInt8* data = GUCEF_NULL;
    size_t dataSize = 0;
    UInt8* compressed = GUCEF_NULL;
    int compressedCapacity = 0;
    int compressedSize = 0;

    if ( 0 == ReadAllFromInput( input, &data, &dataSize ) )
        return SetError( error, GUCEF_CODEC_STATUS_FAILED, "Out of memory" );
    if ( dataSize > (size_t) LZ4_MAX_INPUT_SIZE )
    {
        free( data );
        return SetError( error, GUCEF_CODEC_STATUS_INVALID_INPUT, "An LZ4 block holds at most 2113929216 bytes of input, use the frame format" );
    }

    compressedCapacity = LZ4_compressBound( (int) dataSize );
    compressed = (UInt8*) malloc( (size_t) compressedCapacity );
    if ( GUCEF_NULL == compressed )
    {
        free( data );
        return SetError( error, GUCEF_CODEC_STATUS_FAILED, "Out of memory" );
    }

    if ( level < 0 )
        compressedSize = LZ4_compress_fast( (const char*) data, (char*) compressed, (int) dataSize, compressedCapacity, 1 - level );
    else
    if ( 0 == level )
        compressedSize = LZ4_compress_default( (const char*) data, (char*) compressed, (int) dataSize, compressedCapacity );
    else
        compressedSize = LZ4_compress_HC( (const char*) data, (char*) compressed, (int) dataSize, compressedCapacity, level );

    if ( compressedSize <= 0 )
        status = SetError( error, GUCEF_CODEC_STATUS_FAILED, "LZ4 failed to compress" );
    else
    if ( 0 == WriteAllToOutput( output, compressed, (UInt32) compressedSize ) )
        status = SetError( error, GUCEF_CODEC_STATUS_FAILED, "Unable to write the output" );

    free( data );
    free( compressed );
    return status;
}

/*---------------------------------------------------------------------------*/

/* The size that a block decodes to: the parameter "decodedSize" */
static TCodecStatus
GetDecodedSize( const TVariantMapApi* params, size_t* decodedSize, TCodecErrorInfo* error )
{
    Int64 value = 0;
    int isPresent = 0;

    if ( 0 == GetIntParam( params, "decodedSize", &value, &isPresent ) )
    {
        if ( 0 != isPresent )
            return SetError( error, GUCEF_CODEC_STATUS_INVALID_PARAMETER, "The parameter \"decodedSize\" must be a whole number" );
        return SetError( error, GUCEF_CODEC_STATUS_MISSING_PARAMETER, "The parameter \"decodedSize\" is required to decode an LZ4 block" );
    }
    if ( value < 0 || value > 0x7FFFFFFF )
        return SetError( error, GUCEF_CODEC_STATUS_INVALID_PARAMETER, "The parameter \"decodedSize\" must be 0 to 2147483647" );
    *decodedSize = (size_t) value;
    return GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

static TCodecStatus
Lz4BlockDecompress( TIOAccess* input        ,
                    TIOAccess* output       ,
                    size_t decodedSize      ,
                    TCodecErrorInfo* error  )
{
    TCodecStatus status = GUCEF_CODEC_STATUS_OK;
    UInt8* data = GUCEF_NULL;
    size_t dataSize = 0;
    UInt8* decoded = GUCEF_NULL;
    int decodeResult = 0;

    if ( 0 == ReadAllFromInput( input, &data, &dataSize ) )
        return SetError( error, GUCEF_CODEC_STATUS_FAILED, "Out of memory" );
    if ( dataSize > 0x7FFFFFFF )
    {
        free( data );
        return SetError( error, GUCEF_CODEC_STATUS_INVALID_INPUT, "The input is larger than an LZ4 block can be" );
    }

    /* zeroed: a block can name an offset that reads output that was not written yet, which then gives zeros instead of what was in the memory before */
    decoded = (UInt8*) calloc( decodedSize > 0 ? decodedSize : 1, 1 );
    if ( GUCEF_NULL == decoded )
    {
        free( data );
        return SetError( error, GUCEF_CODEC_STATUS_FAILED, "Out of memory" );
    }

    decodeResult = LZ4_decompress_safe( (const char*) data, (char*) decoded, (int) dataSize, (int) decodedSize );
    if ( decodeResult < 0 || (size_t) decodeResult != decodedSize )
        status = SetError( error, GUCEF_CODEC_STATUS_INVALID_INPUT, "The input is not a block that decodes to \"decodedSize\" bytes" );
    else
    if ( 0 == WriteAllToOutput( output, decoded, (UInt32) decodedSize ) )
        status = SetError( error, GUCEF_CODEC_STATUS_FAILED, "Unable to write the output" );

    free( data );
    free( decoded );
    return status;
}

/*---------------------------------------------------------------------------*/

static TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
Lz4Encode( void* pluginData             ,
           void* codecData              ,
           const TVariantMapApi* params ,
           TIOAccess* input             ,
           TIOAccess* output            ,
           TCodecErrorInfo* error       ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    const TLz4Codec* codec = (const TLz4Codec*) codecData;
    int level = 0;
    TCodecStatus status = GUCEF_CODEC_STATUS_OK;

    if ( GUCEF_NULL == codec || GUCEF_NULL == input || GUCEF_NULL == output )
        return SetError( error, GUCEF_CODEC_STATUS_INVALID_PARAMETER, "No codec, input or output" );

    status = GetCompressionLevel( params, &level, error );
    if ( GUCEF_CODEC_STATUS_OK != status )
        return status;
    if ( LZ4CODEC_BLOCK == codec->kind )
        return Lz4BlockCompress( input, output, level, error );
    return Lz4FrameCompress( input, output, level, error );
}

/*---------------------------------------------------------------------------*/

static TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
Lz4Decode( void* pluginData             ,
           void* codecData              ,
           const TVariantMapApi* params ,
           TIOAccess* input             ,
           TIOAccess* output            ,
           TCodecErrorInfo* error       ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    const TLz4Codec* codec = (const TLz4Codec*) codecData;
    size_t decodedSize = 0;
    TCodecStatus status = GUCEF_CODEC_STATUS_OK;

    if ( GUCEF_NULL == codec || GUCEF_NULL == input || GUCEF_NULL == output )
        return SetError( error, GUCEF_CODEC_STATUS_INVALID_PARAMETER, "No codec, input or output" );

    if ( LZ4CODEC_BLOCK == codec->kind )
    {
        status = GetDecodedSize( params, &decodedSize, error );
        if ( GUCEF_CODEC_STATUS_OK != status )
            return status;
        return Lz4BlockDecompress( input, output, decodedSize, error );
    }
    return Lz4FrameDecompress( input, output, error );
}

/*---------------------------------------------------------------------------*/

static TCodecStatus GUCEF_PLUGIN_CALLSPEC_PREFIX
Lz4GetParameterInfo( void* pluginData          ,
                     void* codecData           ,
                     UInt32 index              ,
                     TCodecParameterInfo* info ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    const TLz4Codec* codec = (const TLz4Codec*) codecData;

    if ( GUCEF_NULL == codec || GUCEF_NULL == info || index > ( LZ4CODEC_BLOCK == codec->kind ? 1U : 0U ) )
        return GUCEF_CODEC_STATUS_UNSUPPORTED;

    if ( 0 == index )
    {
        info->name = "level";
        info->typeId = GUCEF_DATATYPE_INT32;
        info->required = 0;
        info->defaultValue = "0";
        info->description = "Compression level: 0 is the fast mode of LZ4, negative levels are faster and larger, 1 to 12 are the high compression modes (larger is smaller and slower). Decompression ignores it";
        return GUCEF_CODEC_STATUS_OK;
    }
    info->name = "decodedSize";
    info->typeId = GUCEF_DATATYPE_UINT64;
    info->required = 1;
    info->defaultValue = GUCEF_NULL;
    info->description = "Decompression: the number of bytes the block decodes to, from 0 to 2147483647. A raw block does not hold it. Compression ignores it";
    return GUCEF_CODEC_STATUS_OK;
}

/*---------------------------------------------------------------------------*/

#define LZ4_CODEC_CAPABILITIES   ( GUCEF_CODEC_CAPABILITY_ENCODE | GUCEF_CODEC_CAPABILITY_DECODE | GUCEF_CODEC_CAPABILITY_DETERMINISTIC )

static TCodecPluginLink codecLinks[] =
{
    { sizeof( TCodecPluginLink ), "CompressionCodec", "lz4", &frameCodec, LZ4_CODEC_CAPABILITIES, 0, 0,
      Lz4Encode, Lz4Decode, Lz4GetParameterInfo, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL },
    { sizeof( TCodecPluginLink ), "CompressionCodec", "lz4-block", &blockCodec, LZ4_CODEC_CAPABILITIES, 0, 0,
      Lz4Encode, Lz4Decode, Lz4GetParameterInfo, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL }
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
    return "codecspluginLZ4: LZ4 frame format (lz4) and raw block (lz4-block) (de)compression codecs using LZ4 1.11.1\0";
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Copyright( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "Plugin Copyright (C) Dinand Vanvelzen. 1998 - 2026.  Licensed under the Apache License, Version 2.0. LZ4 Copyright (c) Yann Collet, BSD 2-Clause licensed\0";
}

/*---------------------------------------------------------------------------*/

TVersion GUCEF_PLUGIN_CALLSPEC_PREFIX
CODECPLUGIN_Version( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    TVersion version;

    version.major = CODECSPLUGIN_LZ4_MAYOR_VERSION;
    version.minor = CODECSPLUGIN_LZ4_MINOR_VERSION;
    version.patch = CODECSPLUGIN_LZ4_PATCH_VERSION;
    version.release = CODECSPLUGIN_LZ4_RELEASE_VERSION;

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
