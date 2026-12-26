/*
 *  dstorepluginJSONPARSER: Plugin adding the ability to use jsonparser & jsonbuilder
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#include <stdlib.h>     /* memory management */
#include <stdio.h>      /* standard I/O utils */
#include <string.h>     /* standard string utils */
#include <float.h>      /* range of double */

#ifndef _JSON_H
#include "json.h"   /* json-parser JSON parser library in ANSI C */
#define _JSON_H
#endif /* _JSON_H ? */

#ifndef _JSON_BUILDER_H
#include "json-builder.h"  /* json-builder JSON serialization library in ANSI C */
#define _JSON_BUILDER_H
#endif /* _JSON_BUILDER_H ? */

#include "DLLMainDSTOREpluginJSONPARSER.h"    /* gucefCORE DSTORE codec plugin API */

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"  /* gucefCORE macros, used here for the export and callspec macros */
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_CORE_C_LOGGING_H
#include "gucefCORE_c_logging.h"
#define GUCEF_CORE_C_LOGGING_H
#endif /* GUCEF_CORE_C_LOGGING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define VERSION_MAJOR_FIELD     0
#define VERSION_MINOR_FIELD     1
#define VERSION_PATCH_FIELD     0
#define VERSION_RELEASE_FIELD   0

/* how deep objects and arrays may nest in a document that is read: every level is a level of recursion for its readers */
#define JSON_MAX_NESTING_DEPTH  1024

static const char* base64_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static const int base64_table[ 256 ] =
{
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  62, 63, 62, 62, 63,
    52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 0,  0,  0,  0,  0,  0,
    0,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14,
    15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 0,  0,  0,  0,  63,
    0,  26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
    41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SDestFileData
{
    TIOAccess* fptr;
    json_value* jsonDoc;
    json_value* currentJsonNode;
    char activeNodeIsValueNode;
    const char* pendingObjectName;  /* an object with one attribute: a value of the parent, or an object with one member */
    char* processingBuffer;
    size_t processingBufferSize;
    char* utf8Buffer;               /* text in which what is no UTF-8 is replaced */
    size_t utf8BufferSize;
    char rootIsValue;               /* the document is one value: its node has no name, only a value */
    char hasFailed;                 /* a part of the document could not be made or written */
};
typedef struct SDestFileData TDestFileData;

/*---------------------------------------------------------------------------*/

struct SSrcFileData
{
    TIOAccess* access;
    json_value* jsonDoc;
    void* privdata;
    TReadHandlers handlers;
};
typedef struct SSrcFileData TSrcFileData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( !defined stricmp )
  #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    #define stricmp   _stricmp
  #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    #define stricmp   strcasecmp
  #endif
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static TGucefCoreCApi g_libApi;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

char*
GetProcessingBuffer( TDestFileData* fd, size_t spaceNeeded )
{    
    if ( fd->processingBufferSize < spaceNeeded )
    {
        char* newBuffer = (char*) realloc( fd->processingBuffer, spaceNeeded );
        if ( GUCEF_NULL != newBuffer )
        {
            fd->processingBuffer = newBuffer;
            fd->processingBufferSize = spaceNeeded;
        }
        else
        {
            fd->hasFailed = 1;
        }
        return newBuffer;
    }
    return fd->processingBuffer;
}

/*-------------------------------------------------------------------------*/

const char*
GarantueeStringNullTerm( TDestFileData* fd, const char* str, size_t strLen ) 
{    
    if ( GUCEF_NULL != str && strLen > 0 )
    {
        char* tempStr = GUCEF_NULL;

        if ( '\0' == str[ strLen-1 ] )
            return str;

        tempStr = GetProcessingBuffer( fd, strLen+1 );
        if ( GUCEF_NULL != tempStr )
        {
            memcpy( tempStr, str, strLen );
            tempStr[ strLen ] = '\0';
            return tempStr;
        }
    }
    return "";
}

/*-------------------------------------------------------------------------*/

int
Base64Encode( const void* inByteBuffer , 
              UInt32 inBufferSize      ,
              TDestFileData* fd        )
{
    GUCEF_BEGIN;

    UInt32 base64StrLength = ( ( inBufferSize + 2 ) / 3 ) * 4;
    char* str = GetProcessingBuffer( fd, base64StrLength+1 );         
    const unsigned char* p = (const unsigned char*) inByteBuffer;
    UInt32 j = 0, pad = inBufferSize % 3;
    const UInt32 last = inBufferSize - pad;

    // Base64 encoding can really add up wrt size requirements
    // We need to sanity check that we were able to allocate enough memory
    if ( GUCEF_NULL == str )
    {
        GUCEF_END;
        return 0;
    }
    memset( str, '=', base64StrLength );    

    for ( size_t i = 0; i < last; i+=3 )
    {
        int pi = (int) p[ i ];
        int piNext = (int) p[ i +1 ];
        int n = pi << 16 | piNext << 8 | p[ i + 2 ];
        str[ j++ ] = base64_chars[ n >> 18 ];
        str[ j++ ] = base64_chars[ n >> 12 & 0x3F ];
        str[ j++ ] = base64_chars[ n >> 6 & 0x3F ];
        str[ j++ ] = base64_chars[ n & 0x3F ];
    }

    if ( pad > 0 )
    {
        int pLast = (int) p[ last ];
        int n = --pad ? pLast << 8 | p[ last + 1 ] : p[ last ];
        str[ j++ ] = base64_chars[ pad ? n >> 10 & 0x3F : n >> 2 ];
        str[ j++ ] = base64_chars[ pad ? n >> 4 & 0x03F : n << 4 & 0x3F ];
        str[ j++ ] = pad ? base64_chars[ n << 2 & 0x3F ] : '=';
    }

    str[ base64StrLength ] = '\0';
    GUCEF_END;
    return 1;
}

/*---------------------------------------------------------------------------*/

/*
 *  Numbers that need exactness beyond an IEEE double travel as JSON strings (I-JSON, RFC 7493 section 2.2): 64 bit
 *  integers outside +-(2^53-1), decimals and fractions. Readers hand such a string on as a string variant: the consumer
 *  converts it (CVariant AsInt64(), AsUInt64(), AsDecimal() and the AsXFraction() conversions parse the text exactly).
 *  Doubles are written by json-builder as the shortest text that reads back bit-identical.
 */
#define JSON_MAX_SAFE_INTEGER   9007199254740991LL

/*---------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM_BYTEORDER_ENDIAN == GUCEF_BYTEORDER_LITTLE_ENDIAN )
  #define JSON_HOST_IS_LITTLE_ENDIAN    1
#else
  #define JSON_HOST_IS_LITTLE_ENDIAN    0
#endif

/*---------------------------------------------------------------------------*/

static UInt64
SwapBytes64( UInt64 value )
{
    UInt64 result = 0;
    int i;
    for ( i=0; i<8; ++i )
    {
        result = ( result << 8 ) | ( value & 0xFF );
        value >>= 8;
    }
    return result;
}

/*---------------------------------------------------------------------------*/

static UInt32
SwapBytes32( UInt32 value )
{
    return (UInt32) ( ( SwapBytes64( (UInt64) value ) >> 32 ) & 0xFFFFFFFFUL );
}

/*---------------------------------------------------------------------------*/

/**
 *  JSON is UTF-8 (RFC 8259): the text, in which every byte that is not part of a valid UTF-8 sequence is replaced by U+FFFD.
 *  The returned pointer is the text itself or a buffer which the next call uses again
 */
static const char*
ToValidUtf8( TDestFileData* fd, const char* text )
{
    size_t length, invalidCount = 0, i = 0;
    char* out;

    if ( GUCEF_NULL == text )
        return "";

    length = strlen( text );
    while ( i < length )
    {
        UInt32 size = 1;
        if ( 0 != ( (unsigned char) text[ i ] & 0x80 ) )
        {
            size = g_libApi.DecodeUtf8( text+i, (UInt32) ( length-i < 4 ? length-i : 4 ), GUCEF_NULL );
            if ( 0 == size )
            {
                ++invalidCount;
                size = 1;
            }
        }
        i += size;
    }
    if ( 0 == invalidCount )
        return text;

    GUCEF_C_WARNING_LOG( g_libApi, GUCEF_LOGLEVEL_NORMAL, "dstorepluginJSONPARSER: text that is not UTF-8: each byte that is not is written as U+FFFD" );
    if ( fd->utf8BufferSize < length + 2*invalidCount + 1 )
    {
        out = (char*) realloc( fd->utf8Buffer, length + 2*invalidCount + 1 );
        if ( GUCEF_NULL == out )
        {
            fd->hasFailed = 1;
            return "";
        }
        fd->utf8Buffer = out;
        fd->utf8BufferSize = length + 2*invalidCount + 1;
    }

    out = fd->utf8Buffer;
    i = 0;
    while ( i < length )
    {
        UInt32 size = 1;
        if ( 0 != ( (unsigned char) text[ i ] & 0x80 ) )
            size = g_libApi.DecodeUtf8( text+i, (UInt32) ( length-i < 4 ? length-i : 4 ), GUCEF_NULL );
        if ( 0 == size )
        {
            memcpy( out, "\xEF\xBF\xBD", 3 );
            out += 3;
            ++i;
        }
        else
        {
            memcpy( out, text+i, size );
            out += size;
            i += size;
        }
    }
    *out = '\0';
    return fd->utf8Buffer;
}

/*---------------------------------------------------------------------------*/

/** Adds the value to the object or array that is being built, as the attribute 'attname' or, without one, as a member named 'nodename' */
static void
PushValue( TDestFileData* fd, const char* nodename, const char* attname, json_value* att )
{
    if ( fd->currentJsonNode->type == json_array )
        json_array_push( fd->currentJsonNode, att );
    else
    if ( fd->currentJsonNode->type == json_object )
    {
        if ( GUCEF_NULL != attname )
            json_object_push( fd->currentJsonNode, ToValidUtf8( fd, attname ), att );
        else
            json_object_push( fd->currentJsonNode, ToValidUtf8( fd, nodename ), att );
    }
}

/*---------------------------------------------------------------------------*/

/** Canonical decimal text: '-' when negative, the integer digits, and for scale > 0 a '.' followed by exactly 'scale' digits */
static void
DecimalToText( char* buffer, Int64 unscaled, UInt8 scale )
{
    char digits[ 24 ];
    int count = 0, i;
    UInt64 magnitude = unscaled < 0 ? (UInt64) 0 - (UInt64) unscaled : (UInt64) unscaled;
    do
    {
        digits[ count++ ] = (char) ( '0' + (int) ( magnitude % 10 ) );
        magnitude /= 10;
    }
    while ( magnitude > 0 );
    while ( count <= (int) scale )
        digits[ count++ ] = '0';

    if ( unscaled < 0 )
        *buffer++ = '-';
    for ( i=count-1; i>=0; --i )
    {
        *buffer++ = digits[ i ];
        if ( i == (int) scale && scale > 0 )
            *buffer++ = '.';
    }
    *buffer = '\0';
}

/*---------------------------------------------------------------------------*/

/** The text form of the decimal and fraction variant types, as a json string, or NULL when the type is not one of those or its data is not there */
static json_value*
NewExactNumberString( const TVariantData* v )
{
    char text[ 96 ];
    const int id = (int) v->containedType;
    const int swap = ( 0 == ( id % 2 ) ) != JSON_HOST_IS_LITTLE_ENDIAN;   /* even ids are the little endian variants */

    switch ( id )
    {
        case GUCEF_DATATYPE_INT64_UINT8_LE_DECIMAL:
        case GUCEF_DATATYPE_INT64_UINT8_BE_DECIMAL:
        {
            Int64 unscaled = v->union_data.decimal_data.unscaled;
            if ( swap )
                unscaled = (Int64) SwapBytes64( (UInt64) unscaled );
            DecimalToText( text, unscaled, v->union_data.decimal_data.scale );
            return json_string_new( text );
        }
        case GUCEF_DATATYPE_INT32T2_LE_FRACTION:
        case GUCEF_DATATYPE_INT32T2_BE_FRACTION:
        {
            Int32 n = v->union_data.fraction_data.union_data.int32t2_data.numerator;
            Int32 d = v->union_data.fraction_data.union_data.int32t2_data.denominator;
            if ( swap ) { n = (Int32) SwapBytes32( (UInt32) n ); d = (Int32) SwapBytes32( (UInt32) d ); }
            sprintf( text, "%ld/%ld", (long) n, (long) d );
            return json_string_new( text );
        }
        case GUCEF_DATATYPE_UINT32T2_LE_FRACTION:
        case GUCEF_DATATYPE_UINT32T2_BE_FRACTION:
        {
            UInt32 n = v->union_data.fraction_data.union_data.uint32t2_data.numerator;
            UInt32 d = v->union_data.fraction_data.union_data.uint32t2_data.denominator;
            if ( swap ) { n = SwapBytes32( n ); d = SwapBytes32( d ); }
            sprintf( text, "%lu/%lu", (unsigned long) n, (unsigned long) d );
            return json_string_new( text );
        }
        case GUCEF_DATATYPE_INT64_INT32_LE_FRACTION:
        case GUCEF_DATATYPE_INT64_INT32_BE_FRACTION:
        {
            Int64 n = v->union_data.fraction_data.union_data.int64_int32_data.numerator;
            Int32 d = v->union_data.fraction_data.union_data.int64_int32_data.denominator;
            if ( swap ) { n = (Int64) SwapBytes64( (UInt64) n ); d = (Int32) SwapBytes32( (UInt32) d ); }
            sprintf( text, "%lld/%ld", (long long) n, (long) d );
            return json_string_new( text );
        }
        case GUCEF_DATATYPE_UINT64_UINT32_LE_FRACTION:
        case GUCEF_DATATYPE_UINT64_UINT32_BE_FRACTION:
        {
            UInt64 n = v->union_data.fraction_data.union_data.uint64_uint32_data.numerator;
            UInt32 d = v->union_data.fraction_data.union_data.uint64_uint32_data.denominator;
            if ( swap ) { n = SwapBytes64( n ); d = SwapBytes32( d ); }
            sprintf( text, "%llu/%lu", (unsigned long long) n, (unsigned long) d );
            return json_string_new( text );
        }
        case GUCEF_DATATYPE_INT64T2_LE_FRACTION:
        case GUCEF_DATATYPE_INT64T2_BE_FRACTION:
        {
            Int64 n, d;
            if ( GUCEF_NULL == v->union_data.heap_data.union_data.void_heap_data || v->union_data.heap_data.heap_data_size < sizeof( TInt64T2Fraction ) )
                return GUCEF_NULL;
            n = v->union_data.heap_data.union_data.fraction_int64t2_data->numerator;
            d = v->union_data.heap_data.union_data.fraction_int64t2_data->denominator;
            if ( swap ) { n = (Int64) SwapBytes64( (UInt64) n ); d = (Int64) SwapBytes64( (UInt64) d ); }
            sprintf( text, "%lld/%lld", (long long) n, (long long) d );
            return json_string_new( text );
        }
        case GUCEF_DATATYPE_UINT64T2_LE_FRACTION:
        case GUCEF_DATATYPE_UINT64T2_BE_FRACTION:
        {
            UInt64 n, d;
            if ( GUCEF_NULL == v->union_data.heap_data.union_data.void_heap_data || v->union_data.heap_data.heap_data_size < sizeof( TUInt64T2Fraction ) )
                return GUCEF_NULL;
            n = v->union_data.heap_data.union_data.fraction_uint64t2_data->numerator;
            d = v->union_data.heap_data.union_data.fraction_uint64t2_data->denominator;
            if ( swap ) { n = SwapBytes64( n ); d = SwapBytes64( d ); }
            sprintf( text, "%llu/%llu", (unsigned long long) n, (unsigned long long) d );
            return json_string_new( text );
        }
        default:
            return GUCEF_NULL;
    }
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Init( void** plugdata, TGucefCoreCApi* libApi ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    /* json-parser itself does not require global initialization */
    if ( GUCEF_NULL != plugdata )
        *plugdata = GUCEF_NULL;

    /* link the gucefCORE API, reading and writing need it */
    if ( GUCEF_NULL == libApi )
        return 0;
    g_libApi = *libApi;

    return 1;
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Shutdown( void** plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    /* json-parser itself does not require global cleanup */

    memset( &g_libApi, 0, sizeof g_libApi );
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Dest_File_Open( void** plugdata    ,
                           void** codecdata   ,
                           void** filedata    ,
                           TIOAccess* outFile ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    *filedata = GUCEF_NULL;
    if ( outFile != GUCEF_NULL )
    {
        TDestFileData* fd = (TDestFileData*) malloc( sizeof( TDestFileData ) );
        if ( GUCEF_NULL != fd )
        {
            memset( fd, 0, sizeof( TDestFileData ) );
            fd->fptr = outFile;
            fd->activeNodeIsValueNode = 0;
            fd->processingBuffer = GUCEF_NULL;
            fd->processingBufferSize = 0;
            *filedata = fd;
            return 1;
        }
    }
    return 0;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Dest_File_Close( void** plugdata ,
                            void** codecdata ,
                            void** filedata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    if ( filedata == GUCEF_NULL )
        return 0;
    if ( *filedata == GUCEF_NULL )
        return 0;

    TDestFileData* fd = (TDestFileData*)*filedata;
    UInt32 isWritten;
    if ( fd->jsonDoc != GUCEF_NULL )
    {
        /*
         * Thus far we have only created the DOM in json_value format
         * This is where we actually do the serialization from the DOM
         * we constructed
         */

        size_t measured = json_measure( fd->jsonDoc );
        char* serializationBuffer = (char*) malloc( measured );
        if ( GUCEF_NULL != serializationBuffer )
        {
            json_serialize( serializationBuffer, fd->jsonDoc );
            json_builder_free( fd->jsonDoc );
            fd->jsonDoc = fd->currentJsonNode = GUCEF_NULL;

           /*
            *   json_measure() is an upper bound of the text, not its length: it counts room for a ".0" after every
            *   number, which json_serialize() only writes when the number's text has no fraction or exponent. The
            *   text ends at the null terminator json_serialize() writes; writing the measured size would put that
            *   null and the bytes of the buffer behind it (uninitialised memory) after the text. The text holds no
            *   other null: every string and name of the document is made from a null terminated string.
            *   When writing to a file type media it is not appropriate to include the null terminator
            */
            measured = strlen( serializationBuffer );

            if ( measured != fd->fptr->write( fd->fptr, serializationBuffer, 1, (UInt32) measured ) )
                fd->hasFailed = 1;

            free( serializationBuffer );
            serializationBuffer = GUCEF_NULL;
        }
        else
        {
            GUCEF_C_ERROR_LOG( g_libApi, GUCEF_LOGLEVEL_NORMAL, "dstorepluginJSONPARSER: no memory for the text of the document, nothing is written" );
            fd->hasFailed = 1;
            json_builder_free( fd->jsonDoc );
            fd->jsonDoc = fd->currentJsonNode = GUCEF_NULL;
        }
    }
    if ( 0 != fd->fptr->close( fd->fptr ) )
        fd->hasFailed = 1;
    isWritten = 0 == fd->hasFailed ? 1 : 0;

    if ( GUCEF_NULL != fd->processingBuffer )
    {
        free( fd->processingBuffer );
        fd->processingBuffer = GUCEF_NULL;
    }
    free( fd->utf8Buffer );
    free( *filedata );
    *filedata = GUCEF_NULL;
    return isWritten;
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Begin_Node_Store( void** plugdata      ,
                             void** codecdata     ,
                             void** filedata      ,
                             const char* nodename ,
                             Int32 nodeType       ,
                             UInt32 attscount     ,
                             UInt32 haschildren   ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    TDestFileData* fd = (TDestFileData*)*filedata;
    fd->activeNodeIsValueNode = 0;
    fd->pendingObjectName = GUCEF_NULL;

    if ( GUCEF_NULL == fd->currentJsonNode )
    {
        if ( nodeType == GUCEF_DATATYPE_ARRAY )
        {
            fd->jsonDoc = fd->currentJsonNode = json_array_new( attscount + haschildren );
        }
        else
        if ( 1 == attscount && 0 == haschildren && ( GUCEF_NULL == nodename || '\0' == *nodename ) )
        {
            /* without a name for the one attribute as well the document is that value, with one it is an object: Store_Node_Att decides */
            fd->rootIsValue = 1;
        }
        else
        {
            fd->jsonDoc = fd->currentJsonNode = json_object_new( attscount + haschildren );
        }
    }
    else
    {
        json_value* childNode = GUCEF_NULL;
        if ( nodeType == GUCEF_DATATYPE_ARRAY )
        {
            childNode = json_array_new( attscount + haschildren );
        }
        else
        if ( nodeType == GUCEF_DATATYPE_OBJECT )
        {
            if ( 1 != attscount || 0 != haschildren )
            {
                childNode = json_object_new( attscount + haschildren );
            }
            else
            {
                /* the one attribute decides: without a name it is the value of the node, a member of the parent;
                   with a name the node is an object with that one member */
                fd->activeNodeIsValueNode = 1;
                fd->pendingObjectName = GUCEF_NULL != nodename ? nodename : "noname";
            }
        }

        if ( GUCEF_NULL != childNode )
        {
            if ( GUCEF_NULL == nodename )
                nodename = "noname";
            if ( fd->currentJsonNode->type == json_object )
                json_object_push( fd->currentJsonNode, ToValidUtf8( fd, nodename ), childNode );
            else
            if ( fd->currentJsonNode->type == json_array )
                json_array_push( fd->currentJsonNode, childNode );
            fd->currentJsonNode = childNode;
        }
        else
        {
            if ( 0 == attscount && 0 == haschildren )
            {
                /* the text is the name of the node: what the type of the node is says nothing about how to read it */
                TVariantData var;
                memset( &var, 0, sizeof var );
                if ( GUCEF_DATATYPE_NULL == nodeType || GUCEF_DATATYPE_NIL == nodeType ||
                     GUCEF_DATATYPE_BOOLEAN_ASCII_STRING == nodeType || GUCEF_DATATYPE_BOOLEAN_UTF8_STRING == nodeType )
                    var.containedType = (UInt8) nodeType;
                else
                    var.containedType = GUCEF_DATATYPE_UTF8_STRING;
                var.union_data.heap_data.union_data.char_heap_data = (char*) nodename;
                var.union_data.heap_data.heap_data_size = (UInt32) ( GUCEF_NULL != nodename ? strlen( nodename ) : 0 );
                
                DSTOREPLUG_Store_Node_Att( plugdata, codecdata, filedata, GUCEF_NULL, 1, 0, GUCEF_NULL, &var, haschildren );
            }
            if ( nodeType != GUCEF_DATATYPE_ARRAY && nodeType != GUCEF_DATATYPE_OBJECT )
            {
                fd->activeNodeIsValueNode = 1;
            }
        }
    }
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_End_Node_Store( void** plugdata      ,
                           void** codecdata     ,
                           void** filedata      ,
                           const char* nodename ,
                           UInt32 attscount     ,
                           UInt32 haschildren   ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    TDestFileData* fd = (TDestFileData*)*filedata;
    if ( ( GUCEF_NULL != fd->currentJsonNode ) && ( 0 == fd->activeNodeIsValueNode ) )
        fd->currentJsonNode = fd->currentJsonNode->parent;
    fd->activeNodeIsValueNode = 0;
    fd->pendingObjectName = GUCEF_NULL;
}

/*---------------------------------------------------------------------------*/

/** A json number, a number that is not finite has no json form and is written as text */
static json_value*
NewNumber( double number )
{
    if ( number != number )
        return json_string_new( "NaN" );
    if ( number > DBL_MAX )
        return json_string_new( "Infinity" );
    if ( number < -DBL_MAX )
        return json_string_new( "-Infinity" );
    return json_double_new( number );
}

/*---------------------------------------------------------------------------*/

/** 64 bit integers outside +-(2^53-1) travel as strings: a reader that holds numbers as doubles would round them */
static json_value*
NewSignedInteger( Int64 integer )
{
    if ( integer > JSON_MAX_SAFE_INTEGER || integer < -JSON_MAX_SAFE_INTEGER )
    {
        char text[ 32 ];
        sprintf( text, "%lld", (long long) integer );
        return json_string_new( text );
    }
    return json_integer_new( integer );
}

/*---------------------------------------------------------------------------*/

static json_value*
NewUnsignedInteger( UInt64 integer )
{
    if ( integer > (UInt64) JSON_MAX_SAFE_INTEGER )
    {
        char text[ 32 ];
        sprintf( text, "%llu", (unsigned long long) integer );
        return json_string_new( text );
    }
    return json_integer_new( (json_int_t) integer );
}

/*---------------------------------------------------------------------------*/

static json_value*
NewBase64String( TDestFileData* fd, const void* data, UInt32 size )
{
    if ( GUCEF_NULL == data )
        size = 0;
    if ( 0 != Base64Encode( data, size, fd ) )
        return json_string_new( fd->processingBuffer );
    return GUCEF_NULL;
}

/*---------------------------------------------------------------------------*/

/**
 *  The json value for a variant, NULL when memory for it could not be had.
 *  Which member of the union holds the data depends on the type, a type that is not listed is not read at all
 */
static json_value*
JsonValueFromVariant( TDestFileData* fd, const TVariantData* v )
{
    switch ( v->containedType )
    {
        /* an address means nothing outside the process that holds it */
        case GUCEF_DATATYPE_NULL:
        case GUCEF_DATATYPE_NIL:
        case GUCEF_DATATYPE_VOID:
        case GUCEF_DATATYPE_DATA_MEMORY_ADDRESS:
        case GUCEF_DATATYPE_CONST_DATA_MEMORY_ADDRESS:
        case GUCEF_DATATYPE_FUNCTION_MEMORY_ADDRESS:
            return json_null_new();

        case GUCEF_DATATYPE_UNKNOWN:
            return json_string_new( "" );

        case GUCEF_DATATYPE_BOOLEAN_ASCII_STRING:
        case GUCEF_DATATYPE_BOOLEAN_UTF8_STRING:
        {
            const char* text = GarantueeStringNullTerm( fd                                            ,
                                                        v->union_data.heap_data.union_data.char_heap_data ,
                                                        v->union_data.heap_data.heap_data_size            );
            if ( 0 == stricmp( text, "true" ) )
                return json_boolean_new( 1 );
            if ( 0 == stricmp( text, "false" ) )
                return json_boolean_new( 0 );
            return json_string_new( ToValidUtf8( fd, text ) );
        }
        case GUCEF_DATATYPE_BOOLEAN_INT32:
            return json_boolean_new( 0 != v->union_data.int32_data );

        case GUCEF_DATATYPE_FLOAT32:
            return NewNumber( v->union_data.float32_data );
        case GUCEF_DATATYPE_FLOAT64:
        case GUCEF_DATATYPE_NUMERIC:
            return NewNumber( v->union_data.float64_data );

        case GUCEF_DATATYPE_INT8:
            return NewSignedInteger( v->union_data.int8_data );
        case GUCEF_DATATYPE_UINT8:
            return NewUnsignedInteger( v->union_data.uint8_data );
        case GUCEF_DATATYPE_INT16:
            return NewSignedInteger( v->union_data.int16_data );
        case GUCEF_DATATYPE_UINT16:
            return NewUnsignedInteger( v->union_data.uint16_data );
        case GUCEF_DATATYPE_INT32:
            return NewSignedInteger( v->union_data.int32_data );
        case GUCEF_DATATYPE_UINT32:
            return NewUnsignedInteger( v->union_data.uint32_data );
        case GUCEF_DATATYPE_INT64:
            return NewSignedInteger( v->union_data.int64_data );
        case GUCEF_DATATYPE_UINT64:
            return NewUnsignedInteger( v->union_data.uint64_data );

        /* values that need exactness beyond a double: written as their text, see NewExactNumberString() */
        case GUCEF_DATATYPE_INT32T2_LE_FRACTION:
        case GUCEF_DATATYPE_INT32T2_BE_FRACTION:
        case GUCEF_DATATYPE_UINT32T2_LE_FRACTION:
        case GUCEF_DATATYPE_UINT32T2_BE_FRACTION:
        case GUCEF_DATATYPE_INT64T2_LE_FRACTION:
        case GUCEF_DATATYPE_INT64T2_BE_FRACTION:
        case GUCEF_DATATYPE_UINT64T2_LE_FRACTION:
        case GUCEF_DATATYPE_UINT64T2_BE_FRACTION:
        case GUCEF_DATATYPE_INT64_INT32_LE_FRACTION:
        case GUCEF_DATATYPE_INT64_INT32_BE_FRACTION:
        case GUCEF_DATATYPE_UINT64_UINT32_LE_FRACTION:
        case GUCEF_DATATYPE_UINT64_UINT32_BE_FRACTION:
        case GUCEF_DATATYPE_INT64_UINT8_LE_DECIMAL:
        case GUCEF_DATATYPE_INT64_UINT8_BE_DECIMAL:
            return NewExactNumberString( v );

        case GUCEF_DATATYPE_BINARY_BLOB:
            return NewBase64String( fd, v->union_data.heap_data.union_data.void_heap_data, v->union_data.heap_data.heap_data_size );
        case GUCEF_DATATYPE_BINARY_BSOB:
            return NewBase64String( fd, v->union_data.bsob_data, (UInt32) sizeof v->union_data.bsob_data );

        case GUCEF_DATATYPE_ASCII_STRING:
        case GUCEF_DATATYPE_UTF8_STRING:
        case GUCEF_DATATYPE_DATETIME_ISO8601_ASCII_STRING:
        case GUCEF_DATATYPE_DATETIME_ISO8601_UTF8_STRING:
            return json_string_new( ToValidUtf8( fd, GarantueeStringNullTerm( fd                                            ,
                                                                              v->union_data.heap_data.union_data.char_heap_data ,
                                                                              v->union_data.heap_data.heap_data_size            ) ) );

        default:
        {
            char message[ 96 ];
            sprintf( message, "dstorepluginJSONPARSER: a value of variant type %d is written as null", (int) v->containedType );
            GUCEF_C_WARNING_LOG( g_libApi, GUCEF_LOGLEVEL_NORMAL, message );
            return json_null_new();
        }
    }
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Store_Node_Att( void** plugdata              ,
                           void** codecdata             ,
                           void** filedata              ,
                           const char* nodename         ,
                           UInt32 attscount             ,
                           UInt32 attindex              ,
                           const char* attname          ,
                           const TVariantData* attvalue ,
                           UInt32 haschildren           ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    TDestFileData* fd = (TDestFileData*)*filedata;
    json_value* att;

    if ( 0 == attscount )
        return;

    if ( GUCEF_NULL == attvalue )
    {
        static TVariantData dummy;
        memset( &dummy, 0, sizeof dummy );
        attvalue = &dummy;
    }
    if ( GUCEF_NULL == nodename )
    {
        nodename = "noname";
    }

    if ( 0 != fd->rootIsValue )
    {
        fd->rootIsValue = 0;
        if ( GUCEF_NULL == attname )
        {
            fd->jsonDoc = JsonValueFromVariant( fd, attvalue );
            if ( GUCEF_NULL == fd->jsonDoc )
                fd->hasFailed = 1;
            return;
        }
        fd->jsonDoc = fd->currentJsonNode = json_object_new( 1 );
    }
    if ( GUCEF_NULL == fd->currentJsonNode )
        return;

    /* an object with one named attribute is an object after all: make it and put the attribute in it */
    if ( GUCEF_NULL != fd->pendingObjectName && GUCEF_NULL != attname )
    {
        json_value* objectNode = json_object_new( 1 );
        if ( fd->currentJsonNode->type == json_object )
            json_object_push( fd->currentJsonNode, ToValidUtf8( fd, fd->pendingObjectName ), objectNode );
        else
        if ( fd->currentJsonNode->type == json_array )
            json_array_push( fd->currentJsonNode, objectNode );
        fd->currentJsonNode = objectNode;
        fd->activeNodeIsValueNode = 0;
    }
    fd->pendingObjectName = GUCEF_NULL;

    att = JsonValueFromVariant( fd, attvalue );
    if ( GUCEF_NULL != att )
        PushValue( fd, nodename, attname, att );
    else
        fd->hasFailed = 1;
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Begin_Node_Children( void** plugdata      ,
                                void** codecdata     ,
                                void** filedata      ,
                                const char* nodename ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{

}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_End_Node_Children( void** plugdata      ,
                              void** codecdata     ,
                              void** filedata      ,
                              const char* nodename ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{

}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Src_File_Open( void** plugdata  ,
                          void** codecdata ,
                          void** filedata  ,
                          TIOAccess* file  ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    /* plugdata and codecdata belong to the module and the codec, not to this read: documents are read on several
       threads at once, so they are left as they are */
    TSrcFileData* sd = (TSrcFileData*) malloc( sizeof(TSrcFileData) );
    if ( GUCEF_NULL != sd )
    {
        memset( sd, 0, sizeof( TSrcFileData ) );
        sd->access = file;
        *filedata = sd;
        return 1;
    }
    return 0;
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Src_File_Close( void** plugdata  ,
                           void** codecdata ,
                           void** filedata  ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    if ( *filedata != GUCEF_NULL )
    {
        TSrcFileData* sd = (TSrcFileData*) *filedata;
        if ( GUCEF_NULL != sd->jsonDoc )
            json_value_free( sd->jsonDoc );
        sd->access->close( sd->access );
        free( sd );
    }
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Set_Read_Handlers( void** plugdata                ,
                              void** codecdata               ,
                              void** filedata                ,
                              const TReadHandlers* rhandlers ,
                              void* privdata                 ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    if ( *filedata != GUCEF_NULL )
    {
        TSrcFileData* sd = (TSrcFileData*) *filedata;
        sd->handlers = *rhandlers;
        sd->privdata = privdata;
    }
}

/*---------------------------------------------------------------------------*/

/* forward declaration for recursive functions below */
static void process_value( TSrcFileData* sd, const char* objName, const char* name, json_value* value );

/*---------------------------------------------------------------------------*/

static void process_object( TSrcFileData* sd, const char* name, json_value* value )
{
    int length=0, x=0, childNodes=0;
    if ( GUCEF_NULL == value )
        return;

    sd->handlers.OnNodeBegin( sd->privdata, name, GUCEF_DATATYPE_OBJECT );
    length = value->u.object.length;
    for ( x=0; x<length; x++ )
    {
        if ( value->type != json_object && value->type != json_array )
            process_value( sd, name, value->u.object.values[x].name, value->u.object.values[x].value );
        else
            childNodes++;
    }
    if ( childNodes > 0 )
    {
        sd->handlers.OnNodeChildrenBegin( sd->privdata, name );
        for ( x=0; x<length; x++ )
        {
            if ( value->type == json_object || value->type == json_array )
                process_value( sd, name, value->u.object.values[x].name, value->u.object.values[x].value );
        }
        sd->handlers.OnNodeChildrenEnd( sd->privdata, name );
    }
    sd->handlers.OnNodeEnd( sd->privdata, name );
}

/*---------------------------------------------------------------------------*/

int
json_type_to_gucef_type( json_type type )
{
    switch ( type )
    {
        case json_object:
            return GUCEF_DATATYPE_OBJECT;
        case json_array:
            return GUCEF_DATATYPE_ARRAY;
        case json_integer:
            return GUCEF_DATATYPE_INT64;
        case json_double:
            return GUCEF_DATATYPE_FLOAT64;
        case json_string:
            return GUCEF_DATATYPE_STRING;
        case json_boolean:
            return GUCEF_DATATYPE_BOOLEAN_STRING;
        case json_null:
            return GUCEF_DATATYPE_NIL;
        case json_none:
        default: 
            return GUCEF_DATATYPE_UNKNOWN;
    }
}

/*---------------------------------------------------------------------------*/

static void
process_array( TSrcFileData* sd, const char* name, json_value* value )
{
    int length=0, x=0;

    if ( GUCEF_NULL == value )
        return;

    sd->handlers.OnNodeBegin( sd->privdata, name, GUCEF_DATATYPE_ARRAY );
    sd->handlers.OnNodeChildrenBegin( sd->privdata, name );
    length = value->u.array.length;
    for ( x=0; x<length; x++ )
    {
        process_value( sd, name, GUCEF_NULL, value->u.array.values[x] );
    }
    sd->handlers.OnNodeChildrenEnd( sd->privdata, name );
    sd->handlers.OnNodeEnd( sd->privdata, name );
}

/*---------------------------------------------------------------------------*/

static void
process_value( TSrcFileData* sd    ,
               const char* objName ,
               const char* name    ,
               json_value* value   )
{
    TVariantData key;
    
    if ( GUCEF_NULL == value )
        return;

    memset( &key, 0, sizeof( key ) );
    key.containedType = GUCEF_DATATYPE_UTF8_STRING; 
    key.union_data.heap_data.heap_data_is_linked = 1;
    key.union_data.heap_data.heap_data_size = (UInt32) ( GUCEF_NULL != name ? strlen( name ) : 0 );
    key.union_data.heap_data.union_data.const_char_heap_data = name;

    switch ( value->type )
    {
        case json_none:
        {
            break;
        }
        case json_null:
        {            
            TVariantData var;
            memset( &var, 0, sizeof( var ) );
            var.containedType = GUCEF_DATATYPE_NIL;
            sd->handlers.OnNodeAtt( sd->privdata, objName, &key, &var );
            break;
        }
        case json_object:
        {
            process_object( sd, name, value );
            break;
        }
        case json_array:
        {
            process_array( sd, name, value );
            break;
        }
        case json_integer:
        {
            TVariantData var;
            memset( &var, 0, sizeof( var ) );
            var.containedType = GUCEF_DATATYPE_INT64; 
            var.union_data.int64_data = value->u.integer;

            sd->handlers.OnNodeAtt( sd->privdata, objName, &key, &var );
            break;
        }
        case json_double:
        {
            TVariantData var;
            memset( &var, 0, sizeof( var ) );
            var.containedType = GUCEF_DATATYPE_FLOAT64; 
            var.union_data.float64_data = value->u.dbl;

            sd->handlers.OnNodeAtt( sd->privdata, objName, &key, &var );
            break;
        }
        case json_string:
        {
            TVariantData var;
            memset( &var, 0, sizeof( var ) );
            var.containedType = GUCEF_DATATYPE_UTF8_STRING; 
            var.union_data.heap_data.heap_data_is_linked = 1;
            var.union_data.heap_data.heap_data_size = value->u.string.length;
            var.union_data.heap_data.union_data.char_heap_data = value->u.string.ptr;

            sd->handlers.OnNodeAtt( sd->privdata, objName, &key, &var );
            break;
        }
        case json_boolean:
        {
            TVariantData var;
            memset( &var, 0, sizeof( var ) );
            var.containedType = GUCEF_DATATYPE_BOOLEAN_INT32; 
            var.union_data.int32_data = value->u.boolean;

            sd->handlers.OnNodeAtt( sd->privdata, objName, &key, &var );
            break;
        }
    }
}

/*---------------------------------------------------------------------------*/

/** The value of four hexadecimal digits */
static UInt32
HexValue( const json_char* digits )
{
    UInt32 value = 0;
    int i;
    for ( i=0; i<4; ++i )
    {
        const char c = digits[ i ];
        value = ( value << 4 ) | (UInt32) ( c <= '9' ? c - '0' : ( c | 0x20 ) - 'a' + 10 );
    }
    return value;
}

/*---------------------------------------------------------------------------*/

/**
 *  Replaces escapes in the text of a valid document in place and returns its new length:
 *  - half a surrogate pair, which stands for no character, by U+FFFD: json-parser refuses it
 *  - \u0000 by U+FFFD: the strings of the data tree end at a null character, the rest of the text would be lost
 */
static size_t
ReplaceSpecialEscapes( json_char* text, size_t length )
{
    size_t in = 0, out = 0;
    while ( in < length )
    {
        UInt32 unit;
        if ( '\\' != text[ in ] )
        {
            text[ out++ ] = text[ in++ ];
            continue;
        }
        if ( 'u' != text[ in+1 ] )
        {
            text[ out++ ] = text[ in++ ];
            text[ out++ ] = text[ in++ ];
            continue;
        }

        unit = HexValue( text+in+2 );
        if ( 0 != unit && ( unit < 0xD800 || unit > 0xDFFF ) )
        {
            memmove( text+out, text+in, 6 );
            in += 6;
            out += 6;
            continue;
        }
        in += 6;
        if ( unit >= 0xD800 && unit <= 0xDBFF && '\\' == text[ in ] && 'u' == text[ in+1 ] )
        {
            const UInt32 low = HexValue( text+in+2 );
            if ( low >= 0xDC00 && low <= 0xDFFF )
            {
                memmove( text+out, text+in-6, 12 );
                out += 12;
                in += 6;
                continue;
            }
        }
        memcpy( text+out, "\xEF\xBF\xBD", 3 );
        out += 3;
    }
    return out;
}

/*---------------------------------------------------------------------------*/

/** Hands out a document that is one string, number, true, false or null: a node without a name that holds the value */
static void
process_root_value( TSrcFileData* sd, json_value* value )
{
    TVariantData var;
    memset( &var, 0, sizeof( var ) );
    switch ( value->type )
    {
        case json_integer:
        {
            var.containedType = GUCEF_DATATYPE_INT64;
            var.union_data.int64_data = value->u.integer;
            break;
        }
        case json_double:
        {
            var.containedType = GUCEF_DATATYPE_FLOAT64;
            var.union_data.float64_data = value->u.dbl;
            break;
        }
        case json_string:
        {
            var.containedType = GUCEF_DATATYPE_UTF8_STRING;
            var.union_data.heap_data.heap_data_is_linked = 1;
            var.union_data.heap_data.heap_data_size = value->u.string.length;
            var.union_data.heap_data.union_data.char_heap_data = value->u.string.ptr;
            break;
        }
        case json_boolean:
        {
            var.containedType = GUCEF_DATATYPE_BOOLEAN_INT32;
            var.union_data.int32_data = value->u.boolean;
            break;
        }
        default:
        {
            var.containedType = GUCEF_DATATYPE_NIL;
            break;
        }
    }
    sd->handlers.OnNodeBegin( sd->privdata, "", json_type_to_gucef_type( value->type ) );
    sd->handlers.OnNodeValue( sd->privdata, "", &var );
    sd->handlers.OnNodeEnd( sd->privdata, "" );
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Start_Reading( void** plugdata  ,
                          void** codecdata ,
                          void** filedata  ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    if ( GUCEF_NULL != filedata )
    {
        TSrcFileData* sd = (TSrcFileData*) *filedata;
        if ( GUCEF_NULL != sd )
        {
            UInt64 fileSize = 0, bytesRead = 0;
            json_char* fileBuffer = GUCEF_NULL;
            json_char* text = GUCEF_NULL;
            size_t textLength = 0;
            char error[ 256 ];
            json_value* jsonDoc = GUCEF_NULL;

            sd->access->seek( sd->access, 0, SEEK_END );
            fileSize = sd->access->tell( sd->access );
            sd->access->seek( sd->access, 0, SEEK_SET );

            if ( fileSize > GUCEF_UINT32MAX )
            {
                sd->handlers.OnError( sd->privdata, 4, "DSTOREPLUG_Start_Reading: The document is too large" );
                return 4;
            }

            fileBuffer = (json_char*) malloc( (size_t) fileSize + 1 );
            if ( GUCEF_NULL != fileBuffer )
            {
                bytesRead = sd->access->read( sd->access, fileBuffer, 1, fileSize );
                if ( bytesRead != fileSize )
                {
                    free( fileBuffer );
                    sd->handlers.OnError( sd->privdata, 2, "DSTOREPLUG_Start_Reading: Incorrect nr of bytes read" );
                    return 2;
                }

                /* a reader may skip a byte order mark (RFC 8259 section 8.1) */
                text = fileBuffer;
                textLength = (size_t) bytesRead;
                if ( textLength >= 3 && 0 == memcmp( text, "\xEF\xBB\xBF", 3 ) )
                {
                    text += 3;
                    textLength -= 3;
                }

                /* json-parser takes more than JSON: trailing commas, control characters, unknown escapes, bytes that are not UTF-8 */
                if ( 0 == g_libApi.IsValidJson( text, (UInt32) textLength, JSON_MAX_NESTING_DEPTH, error, (UInt32) sizeof error ) )
                {
                    sd->handlers.OnError( sd->privdata, 3, error );
                    free( fileBuffer );
                    return 3;
                }

                textLength = ReplaceSpecialEscapes( text, textLength );
                jsonDoc = json_parse( text, textLength );
                if ( GUCEF_NULL == jsonDoc )
                {
                    sd->handlers.OnError( sd->privdata, 3, "DSTOREPLUG_Start_Reading: Unable to create json document object from data" );
                    free( fileBuffer );
                    return 3;
                }
                free( fileBuffer );

                json_builder_free( sd->jsonDoc );
                sd->jsonDoc = jsonDoc;

                /* Now we actually commence the reading itself
                   We treat the DOM tree in a SAX manner essentially */
                (*sd->handlers.OnTreeBegin)( sd->privdata );
                if ( json_object == jsonDoc->type || json_array == jsonDoc->type )
                    process_value( sd, "", "", jsonDoc );
                else
                    process_root_value( sd, jsonDoc );
                (*sd->handlers.OnTreeEnd)( sd->privdata );

                return 0;
            }
            else
            {
                sd->handlers.OnError( sd->privdata, 0, "DSTOREPLUG_Start_Reading: Unable to allocate memory for file buffer" );
            }
        }
    }
    return 1;
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Type( const void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "json";
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Name( const void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "gucefCORE DSTORE codec plugin utilizing json-parser for parsing and json-builder for serializing";
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Copyright( const void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "Copyright (C) Dinand Vanvelzen. 2002 - 2005. LGPLv3.";
}

/*---------------------------------------------------------------------------*/

const TVersion* GUCEF_PLUGIN_CALLSPEC_PREFIX
DSTOREPLUG_Version( const void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    static TVersion version;
    version.major = VERSION_MAJOR_FIELD;
    version.minor = VERSION_MINOR_FIELD;
    version.patch = VERSION_PATCH_FIELD;
    version.release = VERSION_RELEASE_FIELD;

    return &version;
}

/*---------------------------------------------------------------------------*/
