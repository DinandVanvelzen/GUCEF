/*
 *  dstorepluginPARSIFALXML: Plugin adding the ability to use Parsifal XML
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

#ifndef PARSIFAL__H
#include "parsifal.h"   /* Parsifal XML Parser API */
#define PARSIFAL__H
#endif /* PARSIFAL__H ? */

/* Parsifal defines BYTE in the global namesapce which can cause problems :( */
#undef BYTE

#include "DLLMainDSTOREpluginPARSIFALXML.h"    /* gucefCORE DSTORE codec plugin API */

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

#define NODE_STORE_INDENT       1
#define INDENT_CHAR             9  /* horizontal tab */

#define VERSION_MAJOR_FIELD     1
#define VERSION_MINOR_FIELD     1
#define VERSION_PATCH_FIELD     0
#define VERSION_RELEASE_FIELD   0

/* how deep elements may nest in a document that is read: every level is a level of recursion for its readers */
#define XML_MAX_NESTING_DEPTH   1024

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
  #define strdup _strdup
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SDestFileData
{
    TIOAccess* fptr;
    Int32 indent;
    char* line;
    UInt32 linelen;

    char* buffer;
    UInt32 bufferSize;

    Int32 currentNodeType;
    int hasFailed;              /* a part of the document could not be made or written */
};

typedef struct SDestFileData TDestFileData;

/*---------------------------------------------------------------------------*/

/** An element whose end tag has not been read yet */
struct SOpenElement
{
    char* name;
    char* value;                /* the element's own text so far, without what is indentation */
    UInt32 valueLength;
    UInt32 valueCapacity;
    int hasChildren;
    int isValuePending;         /* the value has text which was not handed out yet */
};

typedef struct SOpenElement TOpenElement;

/*---------------------------------------------------------------------------*/

/** The bytes of a document on their way to the parser */
struct SXmlInput
{
    char start[ 4 ];            /* the first bytes, read ahead to see the encoding */
    UInt32 startCount;
    UInt32 startPos;
    int isStarted;
    int isUtf16;                /* the document is UTF-16, the parser gets it as UTF-8 */
    int isBigEndian;
    char character[ 4 ];        /* the UTF-8 sequence being handed out */
    UInt32 characterSize;
    UInt32 characterPos;
};

typedef struct SXmlInput TXmlInput;

/*---------------------------------------------------------------------------*/

struct SSrcFileData
{
    TIOAccess* access;
    TXmlInput input;
    LPXMLPARSER parser;
    TReadHandlers handlers;
    void* privdata;
    XMLSTRINGBUF textBuffer;
    TOpenElement* openElements; /* the innermost last */
    UInt32 openElementCount;
    UInt32 openElementCapacity;
    int cdataStart;             /* where in textBuffer the first CDATA section since the last tag starts, -1 without one */
    int cdataEnd;               /* where in textBuffer the last one ends */
};

typedef struct SSrcFileData TSrcFileData;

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

static void
LogParsifalError( LPXMLPARSER parser )
{
    char fullErrorString[ 256 ];

    if ( GUCEF_NULL == parser )
        return;

    snprintf( fullErrorString, 256, "Parsifal Error %d at line %d column %d: %s", 
        parser->ErrorCode, parser->ErrorLine, parser->ErrorColumn, (const char*) parser->ErrorString );
                                                                  
    GUCEF_C_ERROR_LOG( g_libApi, GUCEF_LOGLEVEL_NORMAL, fullErrorString );    
}

/*---------------------------------------------------------------------------*/

/** The value of the hexadecimal digits, -1 when one of them is none */
static Int32
HexValue( const char* digits ,
          UInt32 count       )
{
    UInt32 value = 0;
    UInt32 i = 0;
    for ( i=0; i<count; ++i )
    {
        const char c = digits[ i ];
        UInt32 digit = 0;
        if ( c >= '0' && c <= '9' )
            digit = (UInt32) ( c - '0' );
        else
        if ( ( c >= 'A' && c <= 'F' ) || ( c >= 'a' && c <= 'f' ) )
            digit = (UInt32) ( ( c | 0x20 ) - 'a' + 10 );
        else
            return -1;
        value = ( value << 4 ) | digit;
        if ( value > 0x10FFFF )
            return -1;
    }
    return (Int32) value;
}

/*---------------------------------------------------------------------------*/

/** Writes the UTF-8 sequence of the code point, 0 for one that has none. The buffer has room for 4 bytes */
static UInt32
EncodeUtf8( UInt32 codePoint ,
            char* bytes      )
{
    if ( codePoint > 0x10FFFF || ( codePoint >= 0xD800 && codePoint <= 0xDFFF ) )
        return 0;
    if ( codePoint < 0x80 )
    {
        bytes[ 0 ] = (char) codePoint;
        return 1;
    }
    if ( codePoint < 0x800 )
    {
        bytes[ 0 ] = (char) ( 0xC0 | ( codePoint >> 6 ) );
        bytes[ 1 ] = (char) ( 0x80 | ( codePoint & 0x3F ) );
        return 2;
    }
    if ( codePoint < 0x10000 )
    {
        bytes[ 0 ] = (char) ( 0xE0 | ( codePoint >> 12 ) );
        bytes[ 1 ] = (char) ( 0x80 | ( ( codePoint >> 6 ) & 0x3F ) );
        bytes[ 2 ] = (char) ( 0x80 | ( codePoint & 0x3F ) );
        return 3;
    }
    bytes[ 0 ] = (char) ( 0xF0 | ( codePoint >> 18 ) );
    bytes[ 1 ] = (char) ( 0x80 | ( ( codePoint >> 12 ) & 0x3F ) );
    bytes[ 2 ] = (char) ( 0x80 | ( ( codePoint >> 6 ) & 0x3F ) );
    bytes[ 3 ] = (char) ( 0x80 | ( codePoint & 0x3F ) );
    return 4;
}

/*---------------------------------------------------------------------------*/

/** The next bytes of the document, the ones that were read ahead first */
static UInt32
ReadInput( TSrcFileData* sd ,
           char* bytes      ,
           UInt32 count     )
{
    TXmlInput* input = &sd->input;
    UInt32 copied = 0;
    while ( copied < count && input->startPos < input->startCount )
        bytes[ copied++ ] = input->start[ input->startPos++ ];
    if ( copied < count )
        copied += (UInt32) sd->access->read( sd->access, bytes+copied, 1, count-copied );
    return copied;
}

/*---------------------------------------------------------------------------*/

/** The next 16 bit unit of UTF-16 text, -1 at the end and -2 when only half of one is left */
static Int32
ReadUtf16Unit( TSrcFileData* sd )
{
    unsigned char bytes[ 2 ];
    const UInt32 count = ReadInput( sd, (char*) bytes, 2 );
    if ( 2 != count )
        return 0 == count ? -1 : -2;
    return sd->input.isBigEndian ? ( bytes[ 0 ] << 8 ) | bytes[ 1 ] : ( bytes[ 1 ] << 8 ) | bytes[ 0 ];
}

/*---------------------------------------------------------------------------*/

/** Fills the buffer with the UTF-8 form of a UTF-16 document, 0 when the document is not valid UTF-16 */
static int
ReadUtf16AsUtf8( TSrcFileData* sd ,
                 char* bytes      ,
                 UInt32 count     ,
                 UInt32* copied   )
{
    TXmlInput* input = &sd->input;
    *copied = 0;
    while ( *copied < count )
    {
        Int32 unit = 0;
        if ( input->characterPos < input->characterSize )
        {
            bytes[ (*copied)++ ] = input->character[ input->characterPos++ ];
            continue;
        }

        unit = ReadUtf16Unit( sd );
        if ( -1 == unit )
            return 1;
        if ( unit >= 0xD800 && unit <= 0xDBFF )
        {
            const Int32 low = ReadUtf16Unit( sd );
            if ( low < 0xDC00 || low > 0xDFFF )
                return 0;
            unit = 0x10000 + ( ( unit - 0xD800 ) << 10 ) + ( low - 0xDC00 );
        }
        input->characterPos = 0;
        input->characterSize = unit < 0 ? 0 : EncodeUtf8( (UInt32) unit, input->character );
        if ( 0 == input->characterSize )
            return 0;
    }
    return 1;
}

/*---------------------------------------------------------------------------*/

static int
ParsifalReader( unsigned char* buf ,
                int cbytes         ,
                int *cbytesactual  ,
                void* inputdata    )
{
    TSrcFileData* sd = (TSrcFileData*) inputdata;
    TXmlInput* input = &sd->input;
    UInt32 count = 0;

    *cbytesactual = 0;
    if ( 0 == input->isStarted )
    {
        input->isStarted = 1;
        input->startCount = (UInt32) sd->access->read( sd->access, input->start, 1, sizeof( input->start ) );
        if ( input->startCount >= 2 )
        {
            const int isLittleEndian = 0 == memcmp( input->start, "\xFF\xFE", 2 ) &&
                                       !( 4 == input->startCount && '\0' == input->start[ 2 ] && '\0' == input->start[ 3 ] ); /* UTF-32 */
            input->isBigEndian = 0 == memcmp( input->start, "\xFE\xFF", 2 );
            input->isUtf16 = isLittleEndian || input->isBigEndian;
            if ( 0 != input->isUtf16 )
                input->startPos = 2;
        }
    }

    if ( 0 == input->isUtf16 )
    {
        count = ReadInput( sd, (char*) buf, (UInt32) cbytes );
    }
    else
    if ( 0 == ReadUtf16AsUtf8( sd, (char*) buf, (UInt32) cbytes, &count ) )
    {
        (*sd->handlers.OnError)( sd->privdata, ERR_XMLP_ENCODING, "The document is not valid UTF-16" );
        return BIS_ERR_INPUT;
    }
    *cbytesactual = (int) count;
    return count < (UInt32) cbytes;
}

/*---------------------------------------------------------------------------*/

/** The encoding a document declares, as the parser gets to see the document */
static XMLCH*
ParsifalEncodingAlias( void* userdata         ,
                       const XMLCH* encoding )
{
    static XMLCH utf8[] = "UTF-8";
    static XMLCH utf16[] = "UTF-16";
    static const char* const utf16Names[] = { "utf-16", "utf-16le", "utf-16be" };
    TSrcFileData* sd = (TSrcFileData*) userdata;
    UInt32 i = 0;

    if ( 0 == sd->input.isUtf16 )
        return GUCEF_NULL;
    for ( i=0; i<3; ++i )
    {
        const char* name = utf16Names[ i ];
        const char* given = (const char*) encoding;
        while ( '\0' != *name && ( *given == *name || ( *given >= 'A' && *given <= 'Z' && *given + ( 'a' - 'A' ) == *name ) ) )
        {
            ++name;
            ++given;
        }
        if ( '\0' == *name && '\0' == *given )
            return utf8;
    }
    /* a UTF-16 document that declares another encoding: the parser refuses the name it is given */
    return utf16;
}

/*---------------------------------------------------------------------------*/

static void
ParsifalError( struct tagXMLPARSER *parser )
{
    TSrcFileData* sd = (TSrcFileData*) parser->UserData;
    LogParsifalError( sd->parser );
    (*sd->handlers.OnError)( sd->privdata, parser->ErrorCode, parser->ErrorString );
}

/*---------------------------------------------------------------------------*/

static int
ParsifalDocumentStart( void* userdata )
{
        TSrcFileData* sd = (TSrcFileData*) userdata;
        (*sd->handlers.OnTreeBegin)( sd->privdata );
        return XML_OK;
}

/*---------------------------------------------------------------------------*/

static int
ParsifalDocumentEnd( void* userdata )
{
        TSrcFileData* sd = (TSrcFileData*) userdata;
        (*sd->handlers.OnTreeEnd)( sd->privdata );
        return XML_OK;
}

/*---------------------------------------------------------------------------*/

static int
ParsifalCharacters( void *userdata     ,
                    const XMLCH *chars ,
                    int cbChars        )
{
    TSrcFileData* sd = (TSrcFileData*) userdata;
	XMLStringbuf_Append( &sd->textBuffer, (XMLCH*)chars, cbChars );
	return XML_OK;
}
/*---------------------------------------------------------------------------*/

static int
ParsifalCDataStart( void *userdata )
{
    TSrcFileData* sd = (TSrcFileData*) userdata;
    if ( sd->cdataStart < 0 )
        sd->cdataStart = sd->textBuffer.len;
    return XML_OK;
}

/*---------------------------------------------------------------------------*/

static int
ParsifalCDataEnd( void *userdata )
{
    TSrcFileData* sd = (TSrcFileData*) userdata;
    sd->cdataEnd = sd->textBuffer.len;
    return XML_OK;
}

/*---------------------------------------------------------------------------*/

static int
IsXmlSpace( char c )
{
    return ' ' == c || '\t' == c || '\n' == c || '\r' == c;
}

/*---------------------------------------------------------------------------*/

static int
AppendToValue( TOpenElement* element ,
               const char* text      ,
               UInt32 length         )
{
    if ( element->valueLength + length + 1 > element->valueCapacity )
    {
        UInt32 capacity = element->valueLength + length + 1;
        char* value = (char*) realloc( element->value, capacity );
        if ( GUCEF_NULL == value )
            return 0;
        element->value = value;
        element->valueCapacity = capacity;
    }
    memcpy( element->value + element->valueLength, text, length );
    element->valueLength += length;
    element->value[ element->valueLength ] = '\0';
    element->isValuePending = 1;
    return 1;
}

/*---------------------------------------------------------------------------*/

/**
 *  Adds the text read since the last tag to the value of the element it stands in, as written. The white space which
 *  lays out the tags is not part of it: a run of white space with a line break at the start or the end of the text.
 *  In an element without child elements and without a CDATA section such runs are layout only around a value of a
 *  single line, a value of more than one line is kept whole, and a text of only white space without a line break is
 *  a value. A CDATA section, also an empty one, is never part of the layout, neither is anything between it and the
 *  text on its other side.
 */
static int
TakePendingText( TSrcFileData* sd      ,
                 TOpenElement* element )
{
    const char* text = GUCEF_NULL;
    int length = sd->textBuffer.len;
    int hasCData = sd->cdataStart >= 0;
    int protectedStart = hasCData ? sd->cdataStart : length;
    int protectedEnd = hasCData ? sd->cdataEnd : 0;
    int isBlank = 1;
    int hasLineBreak = 0;
    int start = 0;
    int end = length;
    int i = 0;
    int isOk = 1;
    int leadingEnd = 0;
    int trailingStart = length;
    int isLeadingLayout = 0;
    int isTrailingLayout = 0;
    int isMultiLine = 0;

    sd->cdataStart = -1;
    if ( length <= 0 )
        return 1;

    text = (const char*) XMLStringbuf_ToString( &sd->textBuffer );
    if ( GUCEF_NULL == text )
        return 0;

    for ( i=0; i<length; ++i )
    {
        if ( !IsXmlSpace( text[ i ] ) )
            isBlank = 0;
        if ( '\n' == text[ i ] || '\r' == text[ i ] )
            hasLineBreak = 1;
    }

    if ( isBlank && !hasCData && ( element->hasChildren || hasLineBreak ) )
        end = 0;
    else
    {
        /* the runs of white space at both ends, up to any CDATA section */
        for ( ; leadingEnd<protectedStart && IsXmlSpace( text[ leadingEnd ] ); ++leadingEnd )
            isLeadingLayout = isLeadingLayout || '\n' == text[ leadingEnd ] || '\r' == text[ leadingEnd ];
        for ( ; trailingStart>protectedEnd && trailingStart>leadingEnd && IsXmlSpace( text[ trailingStart-1 ] ); --trailingStart )
            isTrailingLayout = isTrailingLayout || '\n' == text[ trailingStart-1 ] || '\r' == text[ trailingStart-1 ];
        for ( i=leadingEnd; i<trailingStart; ++i )
            isMultiLine = isMultiLine || '\n' == text[ i ] || '\r' == text[ i ];

        if ( element->hasChildren || hasCData || !isMultiLine )
        {
            if ( isLeadingLayout )
                start = leadingEnd;
            if ( isTrailingLayout )
                end = trailingStart;
        }
    }

    if ( end > start )
        isOk = AppendToValue( element, text+start, (UInt32) ( end-start ) );

    /* we'll reuse Stringbuf just setting its length to 0: */
    XMLStringbuf_SetLength( &sd->textBuffer, 0 );
    return isOk;
}

/*---------------------------------------------------------------------------*/

/** Hands the value of an element out, when it has text which was not handed out yet */
static void
EmitValue( TSrcFileData* sd      ,
           TOpenElement* element )
{
    if ( 0 != element->isValuePending )
    {
        TVariantData var;
        memset( &var, 0, sizeof( var ) );
        var.containedType = GUCEF_DATATYPE_UTF8_STRING;
        var.union_data.heap_data.heap_data_is_linked = 1;
        var.union_data.heap_data.heap_data_size = element->valueLength;
        var.union_data.heap_data.union_data.char_heap_data = element->value;

        /* the value is handed out as linked data, valid for the duration of the callback only */
        (*sd->handlers.OnNodeValue)( sd->privdata  ,
                                     element->name ,
                                     &var          );
        element->isValuePending = 0;
    }
}

/*---------------------------------------------------------------------------*/

/** The number of bytes of the UTF-8 sequence at the start of the text, 0 when it does not start with a valid one */
static UInt32
Utf8SequenceSize( const char* text ,
                  UInt32 length    ,
                  UInt32* codePoint )
{
    if ( (unsigned char) text[ 0 ] < 0x80 )
    {
        *codePoint = (unsigned char) text[ 0 ];
        return 1;
    }
    return g_libApi.DecodeUtf8( text, length < 4 ? length : 4, codePoint );
}

/*---------------------------------------------------------------------------*/

/**
 *  Whether the character can stand in a name as it is. The ':' of a prefix is told apart by the caller
 */
static int
IsPlainNameCharacter( const char* bytes ,
                      UInt32 size       ,
                      int isAtStart     )
{
    const char c = *bytes;
    if ( 1 == size )
    {
        if ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || '_' == c )
            return 1;
        return 0 == isAtStart && ( ( c >= '0' && c <= '9' ) || '-' == c || '.' == c );
    }
    if ( 0 != isAtStart )
        return 0 != XMLIsNameStartChar( (XMLCH*) bytes, (int) size );
    return 0 != XMLIsNameChar( (XMLCH*) bytes, (int) size );
}

/*---------------------------------------------------------------------------*/

/**
 *  Names of nodes and attributes can hold characters which XML does not allow in a name. Each is written as _xHHHH_,
 *  the hexadecimal value of its code point in 4 or 8 digits (the convention of ISO/IEC 9075-14, SQL/XML), and so is a
 *  '_' that would read as the start of such an escape.
 *  Only an escape of a character which has to be escaped is one: _x0041_ in a document is a name like any other.
 *
 *  @return the length of the escape at the start of the text, 0 when there is none
 */
static UInt32
NameEscapeLength( const char* text  ,
                  UInt32 length     ,
                  int isAtStart     ,
                  UInt32* codePoint )
{
    char bytes[ 4 ];
    UInt32 digits = 0;
    if ( length < 7 || '_' != text[ 0 ] || 'x' != text[ 1 ] )
        return 0;
    for ( digits=4; digits<=8; digits+=4 )
    {
        if ( length >= digits+3 && '_' == text[ digits+2 ] )
        {
            const Int32 value = HexValue( text+2, digits );
            UInt32 size = value > 0 ? EncodeUtf8( (UInt32) value, bytes ) : 0;
            if ( 0 != size && ( '_' == value || 0 == IsPlainNameCharacter( bytes, size, isAtStart ) ) )
            {
                *codePoint = (UInt32) value;
                return digits+3;
            }
        }
    }
    return 0;
}

/*---------------------------------------------------------------------------*/

/** The name as it is written in a document, to be freed by the caller; NULL when memory for it could not be had */
static char*
NewXmlName( const char* name )
{
    static const char* hexDigits = "0123456789ABCDEF";
    const UInt32 length = (UInt32) strlen( name );
    const char* colon = strchr( name, ':' );
    char* text = GUCEF_NULL;
    char* out = GUCEF_NULL;
    UInt32 size = 0;
    UInt32 i = 0;
    int isAtStart = 1;

    /* one ':' with a name on both sides separates a prefix */
    if ( GUCEF_NULL != colon && ( colon == name || '\0' == colon[ 1 ] || GUCEF_NULL != strchr( colon+1, ':' ) ) )
        colon = GUCEF_NULL;

    /* an escape has at most 11 characters */
    text = out = (char*) malloc( (size_t) length * 11 + 1 );
    if ( GUCEF_NULL == text )
        return GUCEF_NULL;

    for ( i=0; i<length; i+=size )
    {
        UInt32 codePoint = 0;
        UInt32 ignored = 0;
        size = Utf8SequenceSize( name+i, length-i, &codePoint );
        if ( name+i == colon )
        {
            *out++ = ':';
            isAtStart = 1;
            continue;
        }
        if ( 0 != size && 0 != IsPlainNameCharacter( name+i, size, isAtStart ) && 0 == NameEscapeLength( name+i, length-i, isAtStart, &ignored ) )
        {
            memcpy( out, name+i, size );
            out += size;
        }
        else
        {
            int shift = 0;
            if ( 0 == size )
            {
                size = 1;
                codePoint = 0xFFFD;
            }
            *out++ = '_';
            *out++ = 'x';
            for ( shift = codePoint > 0xFFFF ? 28 : 12; shift>=0; shift-=4 )
                *out++ = hexDigits[ ( codePoint >> shift ) & 0x0F ];
            *out++ = '_';
        }
        isAtStart = 0;
    }
    *out = '\0';
    return text;
}

/*---------------------------------------------------------------------------*/

/** Turns the escapes of a name in a document back into their characters, in place: an escape is longer than its character */
static void
DecodeXmlName( char* name )
{
    UInt32 length = (UInt32) strlen( name );
    UInt32 in = 0;
    UInt32 out = 0;
    int isAtStart = 1;

    if ( GUCEF_NULL == strstr( name, "_x" ) )
        return;
    while ( in < length )
    {
        UInt32 codePoint = 0;
        const UInt32 escapeLength = NameEscapeLength( name+in, length-in, isAtStart, &codePoint );
        if ( 0 != escapeLength )
        {
            out += EncodeUtf8( codePoint, name+out );
            in += escapeLength;
            isAtStart = 0;
        }
        else
        {
            isAtStart = ':' == name[ in ];
            name[ out++ ] = name[ in++ ];
        }
    }
    name[ out ] = '\0';
}

/*---------------------------------------------------------------------------*/


static int
PushOpenElement( TSrcFileData* sd ,
                 const XMLCH* name )
{
    TOpenElement* element = GUCEF_NULL;
    char* copy = GUCEF_NULL;

    if ( sd->openElementCount >= XML_MAX_NESTING_DEPTH )
    {
        (*sd->handlers.OnError)( sd->privdata, ERR_XMLP_ABORT, "Elements nest deeper than allowed" );
        return 0;
    }
    if ( sd->openElementCount == sd->openElementCapacity )
    {
        UInt32 capacity = sd->openElementCapacity + 16;
        TOpenElement* elements = (TOpenElement*) realloc( sd->openElements, capacity * sizeof( TOpenElement ) );
        if ( GUCEF_NULL == elements )
            return 0;
        sd->openElements = elements;
        sd->openElementCapacity = capacity;
    }

    copy = strdup( (const char*) name );
    if ( GUCEF_NULL == copy )
        return 0;
    DecodeXmlName( copy );
    element = &sd->openElements[ sd->openElementCount++ ];
    memset( element, 0, sizeof( TOpenElement ) );
    element->name = copy;
    return 1;
}

/*---------------------------------------------------------------------------*/

static void
PopOpenElement( TSrcFileData* sd )
{
    if ( sd->openElementCount > 0 )
    {
        TOpenElement* element = &sd->openElements[ --sd->openElementCount ];
        free( element->name );
        free( element->value );
    }
}

/*---------------------------------------------------------------------------*/

static int
ParsifalElementStart( void* userdata         ,
                      const XMLCH *uri       ,
                      const XMLCH *localname ,
                      const XMLCH *qname     ,
                      LPXMLVECTOR atts       )
{
    Int32 i;
    LPXMLRUNTIMEATT att;
    const char* name = GUCEF_NULL;
    TVariantData key;
    TVariantData var;

    TSrcFileData* sd = (TSrcFileData*) userdata;

    /* text ahead of a child element belongs to the parent */
    if ( sd->openElementCount > 0 )
    {
        TOpenElement* parent = &sd->openElements[ sd->openElementCount-1 ];
        parent->hasChildren = 1;
        if ( 0 == TakePendingText( sd, parent ) )
            return XML_ABORT;
        EmitValue( sd, parent );
    }
    if ( 0 == PushOpenElement( sd, qname ) )
        return XML_ABORT;

    name = sd->openElements[ sd->openElementCount-1 ].name;

    (*sd->handlers.OnNodeBegin)( sd->privdata, name, GUCEF_DATATYPE_OBJECT );
    if ( atts->length )
    {
        for ( i=0; i<atts->length; ++i )
        {            
            att = (LPXMLRUNTIMEATT) XMLVector_Get( atts, i );
            DecodeXmlName( (char*) att->qname );

            memset( &key, 0, sizeof( key ) );
            key.containedType = GUCEF_DATATYPE_UTF8_STRING; 
            key.union_data.heap_data.heap_data_is_linked = 1;
            key.union_data.heap_data.heap_data_size = (UInt32) strlen( att->qname );
            key.union_data.heap_data.union_data.char_heap_data = att->qname;

            memset( &var, 0, sizeof( var ) );
            var.containedType = GUCEF_DATATYPE_UTF8_STRING; 
            var.union_data.heap_data.heap_data_is_linked = 1;
            var.union_data.heap_data.heap_data_size = (UInt32) strlen( att->value );
            var.union_data.heap_data.union_data.char_heap_data = att->value;
            
            (*sd->handlers.OnNodeAtt)( sd->privdata ,
                                       name         ,
                                       &key         ,
                                       &var         );
        }
    }
    return XML_OK;
}

/*---------------------------------------------------------------------------*/

void
GuaranteeMinBufferSize( char** destBuffer        ,
                        UInt32* destBufferLength ,
                        UInt32 desiredSize       )
{
    if ( NULL != destBuffer && NULL != destBufferLength )
    {
        if ( NULL != *destBuffer )
        {
            if ( desiredSize > *destBufferLength )
            {
                *destBuffer = realloc( *destBuffer, desiredSize );
                *destBufferLength = desiredSize;
            }
        }
        else
        {
            *destBuffer = malloc( desiredSize );
            *destBufferLength = desiredSize;
        }
    }
}

/*---------------------------------------------------------------------------*/

/**
 *  What is written for the character at the start of the text, NULL when that is the character itself.
 *  XML has no control characters other than tab and line ends, no U+FFFE and no U+FFFF, not as a character reference
 *  either, and a document with bytes that are not UTF-8 cannot be read: each of those is written as U+FFFD.
 *  Line breaks and tabs are character references: an XML reader turns them into spaces otherwise (attribute value
 *  normalization)
 */
static const char*
EscapeOf( const char* text ,
          UInt32 length    ,
          UInt32* size     )
{
    static const char* const replacementCharacter = "\xEF\xBF\xBD";
    UInt32 codePoint = 0;

    *size = Utf8SequenceSize( text, length, &codePoint );
    if ( 0 == *size )
    {
        *size = 1;
        return replacementCharacter;
    }
    switch ( codePoint )
    {
        case '<':  return "&lt;";
        case '>':  return "&gt;";
        case '&':  return "&amp;";
        case '\'': return "&apos;";
        case '\"': return "&quot;";
        case '\n': return "&#10;";
        case '\r': return "&#13;";
        case '\t': return "&#9;";
        case 0xFFFE:
        case 0xFFFF:
            return replacementCharacter;
        default:
            return codePoint < 0x20 ? replacementCharacter : GUCEF_NULL;
    }
}

/*---------------------------------------------------------------------------*/

void
HandleEscapeCharacters( const char* srcStr       ,
                        UInt32 srcStrLen         ,
                        char** destBuffer        ,
                        UInt32* destBufferLength ,
                        UInt32* strLen           )
{
    char* out = GUCEF_NULL;
    const char* escape = GUCEF_NULL;
    UInt32 length = 0;
    UInt32 size = 0;
    UInt32 i = 0;
    int isReplacing = 0;

    *strLen = 0;
    if ( GUCEF_NULL == srcStr )
        srcStrLen = 0;

    for ( i=0; i<srcStrLen; i+=size )
    {
        escape = EscapeOf( srcStr+i, srcStrLen-i, &size );
        length += GUCEF_NULL != escape ? (UInt32) strlen( escape ) : size;
        isReplacing = isReplacing || ( GUCEF_NULL != escape && '&' != *escape );
    }
    if ( 0 != isReplacing )
    {
        GUCEF_C_WARNING_LOG( g_libApi, GUCEF_LOGLEVEL_NORMAL, "DSTOREPLUG PARSIFAL XML: XML cannot carry control characters, U+FFFE, U+FFFF and bytes that are not UTF-8, they are written as U+FFFD" );
    }

    GuaranteeMinBufferSize( destBuffer, destBufferLength, length+1 );
    out = *destBuffer;
    for ( i=0; i<srcStrLen; i+=size )
    {
        escape = EscapeOf( srcStr+i, srcStrLen-i, &size );
        if ( GUCEF_NULL != escape )
        {
            const UInt32 escapeLength = (UInt32) strlen( escape );
            memcpy( out, escape, escapeLength );
            out += escapeLength;
        }
        else
        {
            memcpy( out, srcStr+i, size );
            out += size;
        }
    }
    *out = '\0';
    *strLen = length;
}

/*---------------------------------------------------------------------------*/

/** The length of the white space character, written as itself or as a reference, the escaped text starts with */
static UInt32
LeadingSpaceLength( const char* escapedText )
{
    if ( ' ' == escapedText[ 0 ] )
        return 1;
    if ( 0 == strncmp( escapedText, "&#9;", 4 ) )
        return 4;
    if ( 0 == strncmp( escapedText, "&#10;", 5 ) || 0 == strncmp( escapedText, "&#13;", 5 ) )
        return 5;
    return 0;
}

/*---------------------------------------------------------------------------*/

/** The length of the white space character the escaped text ends in, written as itself or as a reference */
static UInt32
TrailingSpaceLength( const char* escapedText ,
                     UInt32 length           )
{
    UInt32 size = 1;
    for ( size=1; size<=5 && size<=length; ++size )
    {
        if ( LeadingSpaceLength( escapedText+length-size ) == size )
            return size;
    }
    return 0;
}

/*---------------------------------------------------------------------------*/

/** Whether the escaped text starts with a reference to a line break */
static int
IsLineBreakReference( const char* escapedText )
{
    return 0 == strncmp( escapedText, "&#10;", 5 ) || 0 == strncmp( escapedText, "&#13;", 5 );
}

/*---------------------------------------------------------------------------*/

/** The shortest text that reads back as the same number, a number that is not finite by its name */
static void
PrintFloatingPoint( char* text    ,
                    double number ,
                    int isFloat32 )
{
    if ( number != number )
        strcpy( text, "NaN" );
    else
    if ( number > DBL_MAX )
        strcpy( text, "Infinity" );
    else
    if ( number < -DBL_MAX )
        strcpy( text, "-Infinity" );
    else
    {
        int precision = isFloat32 ? 6 : 15;
        const int maxPrecision = isFloat32 ? 9 : 17;
        for (;;)
        {
            sprintf( text, "%.*g", precision, number );
            if ( precision >= maxPrecision )
                break;
            if ( isFloat32 ? (float) strtod( text, NULL ) == (float) number : strtod( text, NULL ) == number )
                break;
            ++precision;
        }
    }
}

/*---------------------------------------------------------------------------*/

/** The base64 text of the bytes, to be freed by the caller; NULL when memory for it could not be had */
static char*
NewBase64Text( const void* data ,
               UInt32 size      )
{
    static const char* characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    const unsigned char* bytes = (const unsigned char*) data;
    char* text = (char*) malloc( ( ( (size_t) size + 2 ) / 3 ) * 4 + 1 );
    char* out = text;
    UInt32 i;

    if ( GUCEF_NULL == text )
        return GUCEF_NULL;

    for ( i=0; i<size; i+=3 )
    {
        const UInt32 available = size - i;
        const UInt32 group = ( (UInt32) bytes[ i ] << 16 )                                  |
                             ( available > 1 ? (UInt32) bytes[ i+1 ] << 8 : 0 )             |
                             ( available > 2 ? (UInt32) bytes[ i+2 ] : 0 );
        *out++ = characters[ ( group >> 18 ) & 0x3F ];
        *out++ = characters[ ( group >> 12 ) & 0x3F ];
        *out++ = available > 1 ? characters[ ( group >> 6 ) & 0x3F ] : '=';
        *out++ = available > 2 ? characters[ group & 0x3F ] : '=';
        if ( available <= 3 )
            break;
    }
    *out = '\0';
    return text;
}

/*---------------------------------------------------------------------------*/

/**
 *  Puts the text of the value, escaped for use in a document, in the destination buffer.
 *  Which member of the union holds the data depends on the type, a type that is not listed is not read at all
 */
void
HandleEscapeCharactersInVariant( const TVariantData* src  ,
                                 char** destBuffer        ,
                                 UInt32* destBufferLength ,
                                 UInt32* strLen           )
{
    char number[ 64 ];
    char* base64 = GUCEF_NULL;
    const char* text = number;

    number[ 0 ] = '\0';
    switch ( src->containedType )
    {
        case GUCEF_DATATYPE_INT8:          { sprintf( number, "%d", (int) src->union_data.int8_data ); break; }
        case GUCEF_DATATYPE_UINT8:         { sprintf( number, "%u", (unsigned int) src->union_data.uint8_data ); break; }
        case GUCEF_DATATYPE_INT16:         { sprintf( number, "%d", (int) src->union_data.int16_data ); break; }
        case GUCEF_DATATYPE_UINT16:        { sprintf( number, "%u", (unsigned int) src->union_data.uint16_data ); break; }
        case GUCEF_DATATYPE_BOOLEAN_INT32:
        case GUCEF_DATATYPE_INT32:         { sprintf( number, "%d", (int) src->union_data.int32_data ); break; }
        case GUCEF_DATATYPE_UINT32:        { sprintf( number, "%u", (unsigned int) src->union_data.uint32_data ); break; }
        case GUCEF_DATATYPE_INT64:         { sprintf( number, "%lld", (long long) src->union_data.int64_data ); break; }
        case GUCEF_DATATYPE_UINT64:        { sprintf( number, "%llu", (unsigned long long) src->union_data.uint64_data ); break; }
        case GUCEF_DATATYPE_FLOAT32:       { PrintFloatingPoint( number, src->union_data.float32_data, 1 ); break; }
        case GUCEF_DATATYPE_FLOAT64:
        case GUCEF_DATATYPE_NUMERIC:       { PrintFloatingPoint( number, src->union_data.float64_data, 0 ); break; }

        case GUCEF_DATATYPE_ASCII_STRING:
        case GUCEF_DATATYPE_UTF8_STRING:
        case GUCEF_DATATYPE_BOOLEAN_ASCII_STRING:
        case GUCEF_DATATYPE_BOOLEAN_UTF8_STRING:
        case GUCEF_DATATYPE_DATETIME_ISO8601_ASCII_STRING:
        case GUCEF_DATATYPE_DATETIME_ISO8601_UTF8_STRING:
        {
            if ( GUCEF_NULL != src->union_data.heap_data.union_data.char_heap_data )
                text = src->union_data.heap_data.union_data.char_heap_data;
            break;
        }
        case GUCEF_DATATYPE_BINARY_BLOB:
        {
            if ( GUCEF_NULL != src->union_data.heap_data.union_data.void_heap_data )
                base64 = NewBase64Text( src->union_data.heap_data.union_data.void_heap_data, src->union_data.heap_data.heap_data_size );
            break;
        }
        case GUCEF_DATATYPE_BINARY_BSOB:
        {
            base64 = NewBase64Text( src->union_data.bsob_data, (UInt32) sizeof( src->union_data.bsob_data ) );
            break;
        }

        /* no value, or an address which means nothing outside the process that holds it */
        case GUCEF_DATATYPE_UNKNOWN:
        case GUCEF_DATATYPE_NULL:
        case GUCEF_DATATYPE_NIL:
        case GUCEF_DATATYPE_VOID:
        case GUCEF_DATATYPE_DATA_MEMORY_ADDRESS:
        case GUCEF_DATATYPE_CONST_DATA_MEMORY_ADDRESS:
        case GUCEF_DATATYPE_FUNCTION_MEMORY_ADDRESS:
            break;

        default:
        {
            char message[ 96 ];
            sprintf( message, "dstorepluginPARSIFALXML: a value of variant type %d is written as empty", (int) src->containedType );
            GUCEF_C_WARNING_LOG( g_libApi, GUCEF_LOGLEVEL_NORMAL, message );
            break;
        }
    }
    if ( GUCEF_NULL != base64 )
        text = base64;

    if ( text == number || text == base64 )
    {
        HandleEscapeCharacters( text, (UInt32) strlen( text ), destBuffer, destBufferLength, strLen );
    }
    else
    {
        /* text of a variant: ends at its terminator or, without one, at the end of its data */
        const char* terminator = (const char*) memchr( text, '\0', src->union_data.heap_data.heap_data_size );
        const UInt32 length = GUCEF_NULL != terminator ? (UInt32) ( terminator - text ) : src->union_data.heap_data.heap_data_size;
        HandleEscapeCharacters( text, length, destBuffer, destBufferLength, strLen );
    }

    free( base64 );
}

/*---------------------------------------------------------------------------*/

static int
ParsifalElementEnd( void* userdata         ,
                    const XMLCH *uri       ,
                    const XMLCH *localname ,
                    const XMLCH *qname     )
{
    TSrcFileData* sd = (TSrcFileData*) userdata;

    if ( sd->openElementCount > 0 )
    {
        TOpenElement* element = &sd->openElements[ sd->openElementCount-1 ];
        if ( 0 == TakePendingText( sd, element ) )
            return XML_ABORT;
        EmitValue( sd, element );
        (*sd->handlers.OnNodeEnd)( sd->privdata, element->name );
        PopOpenElement( sd );
    }
    return XML_OK;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Init )( void** plugdata, TGucefCoreCApi* libApi ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    /* parsifal itself does not require global initialization */
    if ( GUCEF_NULL != plugdata )
        *plugdata = GUCEF_NULL;

    /* link the gucefCORE API, writing needs it */
    if ( GUCEF_NULL == libApi )
        return 0;
    g_libApi = *libApi;

    return 1;
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Shutdown )( void** plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    /* parsifal itself does not require global cleanup */

    memset( &g_libApi, 0, sizeof g_libApi );
}

/*---------------------------------------------------------------------------*/

/** Writes the text without its null terminator, a failure is remembered for Dest_File_Close */
static void
WriteText( TDestFileData* fd, const char* text )
{
    if ( 1 != fd->fptr->write( fd->fptr, text, (UInt32) strlen( text ), 1 ) )
        fd->hasFailed = 1;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Dest_File_Open )( void** plugdata    ,
                                                  void** codecdata   ,
                                                  void** filedata    ,
                                                  TIOAccess* outFile ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    if ( GUCEF_NULL == filedata )
        return 0;    
    *filedata = GUCEF_NULL;

    if ( outFile != GUCEF_NULL )
    {
        char outBuffer[ 275 ];
        TDestFileData* fd = (TDestFileData*) malloc( sizeof( TDestFileData ) );
        if ( GUCEF_NULL == fd )
            return 0;
        fd->fptr = outFile;
        fd->hasFailed = 0;
        fd->indent = 0;
        fd->line = GUCEF_NULL;
        fd->linelen = 0;
        fd->buffer = GUCEF_NULL;
        fd->bufferSize = 0;
        fd->currentNodeType = GUCEF_DATATYPE_UNKNOWN;
        *filedata = fd;

        /* start with a buffer large enough to hold 64 bit numbers when printed */
        GuaranteeMinBufferSize( &fd->line, &fd->linelen, 21 );
                
        sprintf( outBuffer, "<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\r\n" );
        WriteText( fd, outBuffer );
        sprintf( outBuffer, "<!-- Generated using dstorepluginXMLPARSIFAL (v%d.%d.%d.%d) for the GUCEF platform - Copyright (C) Dinand Vanvelzen. Apache License 2.0 -->\r\n", VERSION_MAJOR_FIELD, VERSION_MINOR_FIELD, VERSION_PATCH_FIELD, VERSION_RELEASE_FIELD );
        WriteText( fd, outBuffer );
        return 1;
    }
    return 0;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Dest_File_Close )( void** plugdata  ,
                                                   void** codecdata ,
                                                   void** filedata  ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    UInt32 isWritten = 0;
    if ( filedata )
    {
        if ( *filedata )
        {
            TDestFileData* fd = (TDestFileData*)*filedata;
            if ( 0 != fd->fptr->close( fd->fptr ) )
                fd->hasFailed = 1;
            isWritten = 0 == fd->hasFailed ? 1 : 0;
            if ( fd->line && fd->linelen )
            {
                free( fd->line );
                fd->line = NULL;
            }
            if ( fd->buffer && fd->bufferSize )
            {
                free( fd->buffer );
                fd->buffer = NULL;
            }
            free( fd );
            *filedata = GUCEF_NULL;
        }
    }
    return isWritten;
}

/*---------------------------------------------------------------------------*/

const char* 
NodeNameFromType( Int32 type )
{
    switch ( type )
    {
        case GUCEF_DATATYPE_UINT8:
            return GUCEF_DATATYPE_NAME_UINT8;
        case GUCEF_DATATYPE_INT8:
            return GUCEF_DATATYPE_NAME_INT8;
        case GUCEF_DATATYPE_LE_UINT16:
            return GUCEF_DATATYPE_NAME_LE_UINT16;
        case GUCEF_DATATYPE_BE_UINT16:
            return GUCEF_DATATYPE_NAME_BE_UINT16;
        case GUCEF_DATATYPE_LE_INT16:
            return GUCEF_DATATYPE_NAME_LE_INT16;
        case GUCEF_DATATYPE_BE_INT16:
            return GUCEF_DATATYPE_NAME_BE_INT16;
        case GUCEF_DATATYPE_LE_UINT32:
            return GUCEF_DATATYPE_NAME_LE_UINT32;
        case GUCEF_DATATYPE_BE_UINT32:
            return GUCEF_DATATYPE_NAME_BE_UINT32;
        case GUCEF_DATATYPE_LE_INT32:
            return GUCEF_DATATYPE_NAME_LE_INT32;
        case GUCEF_DATATYPE_BE_INT32:
            return GUCEF_DATATYPE_NAME_BE_INT32;
        case GUCEF_DATATYPE_LE_UINT64:
            return GUCEF_DATATYPE_NAME_LE_UINT64;
        case GUCEF_DATATYPE_BE_UINT64:
            return GUCEF_DATATYPE_NAME_BE_UINT64;
        case GUCEF_DATATYPE_LE_INT64:
            return GUCEF_DATATYPE_NAME_LE_INT64;
        case GUCEF_DATATYPE_BE_INT64:
            return GUCEF_DATATYPE_NAME_BE_INT64;
        case GUCEF_DATATYPE_LE_FLOAT32:
            return GUCEF_DATATYPE_NAME_LE_FLOAT32;
        case GUCEF_DATATYPE_BE_FLOAT32:
            return GUCEF_DATATYPE_NAME_BE_FLOAT32;
        case GUCEF_DATATYPE_LE_FLOAT64:
            return GUCEF_DATATYPE_NAME_LE_FLOAT64;
        case GUCEF_DATATYPE_BE_FLOAT64:
            return GUCEF_DATATYPE_NAME_BE_FLOAT64;

        case GUCEF_DATATYPE_NUMERIC:
            return GUCEF_DATATYPE_NAME_NUMERIC; 
        case GUCEF_DATATYPE_ASCII_STRING:
            return GUCEF_DATATYPE_NAME_ASCII_STRING;
        case GUCEF_DATATYPE_UTF8_STRING:
            return GUCEF_DATATYPE_NAME_UTF8_STRING;
        case GUCEF_DATATYPE_UTF16_LE_STRING:
            return GUCEF_DATATYPE_NAME_UTF16_LE_STRING;
        case GUCEF_DATATYPE_UTF16_BE_STRING:
            return GUCEF_DATATYPE_NAME_UTF16_BE_STRING;
        case GUCEF_DATATYPE_UTF32_LE_STRING:
            return GUCEF_DATATYPE_NAME_UTF32_LE_STRING;
        case GUCEF_DATATYPE_UTF32_BE_STRING:
            return GUCEF_DATATYPE_NAME_UTF32_BE_STRING;

        case GUCEF_DATATYPE_BOOLEAN_INT32:
            return GUCEF_DATATYPE_NAME_BOOLEAN_INT32;
        case GUCEF_DATATYPE_BOOLEAN_ASCII_STRING:
            return GUCEF_DATATYPE_NAME_BOOLEAN_ASCII_STRING;
        case GUCEF_DATATYPE_BOOLEAN_UTF8_STRING:
            return GUCEF_DATATYPE_NAME_BOOLEAN_UTF8_STRING;
        case GUCEF_DATATYPE_BOOLEAN_UTF16_LE_STRING:
            return GUCEF_DATATYPE_NAME_BOOLEAN_UTF16_LE_STRING;
        case GUCEF_DATATYPE_BOOLEAN_UTF16_BE_STRING:
            return GUCEF_DATATYPE_NAME_BOOLEAN_UTF16_BE_STRING;
        case GUCEF_DATATYPE_BOOLEAN_UTF32_LE_STRING:
            return GUCEF_DATATYPE_NAME_BOOLEAN_UTF32_LE_STRING;
        case GUCEF_DATATYPE_BOOLEAN_UTF32_BE_STRING:
            return GUCEF_DATATYPE_NAME_BOOLEAN_UTF32_BE_STRING;

        case GUCEF_DATATYPE_BINARY_BLOB:
            return GUCEF_DATATYPE_NAME_BINARY_BLOB;
        case GUCEF_DATATYPE_BINARY_BSOB:
            return GUCEF_DATATYPE_NAME_BINARY_BSOB;

        case GUCEF_DATATYPE_DATETIME_ISO8601_ASCII_STRING:
            return GUCEF_DATATYPE_NAME_DATETIME_ISO8601_ASCII_STRING;
        case GUCEF_DATATYPE_DATETIME_ISO8601_UTF8_STRING:
            return GUCEF_DATATYPE_NAME_DATETIME_ISO8601_UTF8_STRING;

        case GUCEF_DATATYPE_LE_TIMESTAMP_IN_SECS_SINCE_UNIX_EPOCH:
            return GUCEF_DATATYPE_NAME_LE_TIMESTAMP_IN_SECS_SINCE_UNIX_EPOCH;
        case GUCEF_DATATYPE_BE_TIMESTAMP_IN_SECS_SINCE_UNIX_EPOCH:
            return GUCEF_DATATYPE_NAME_BE_TIMESTAMP_IN_SECS_SINCE_UNIX_EPOCH;
        case GUCEF_DATATYPE_LE_TIMESTAMP_IN_MS_SINCE_UNIX_EPOCH:
            return GUCEF_DATATYPE_NAME_LE_TIMESTAMP_IN_MS_SINCE_UNIX_EPOCH;
        case GUCEF_DATATYPE_BE_TIMESTAMP_IN_MS_SINCE_UNIX_EPOCH:
            return GUCEF_DATATYPE_NAME_BE_TIMESTAMP_IN_MS_SINCE_UNIX_EPOCH;

        case GUCEF_DATATYPE_NIL: 
            return GUCEF_DATATYPE_NAME_NIL;
        case GUCEF_DATATYPE_NULL: 
            return GUCEF_DATATYPE_NAME_NULL;
        case GUCEF_DATATYPE_SET: 
            return GUCEF_DATATYPE_NAME_SET;
        case GUCEF_DATATYPE_ARRAY: 
            return GUCEF_DATATYPE_NAME_ARRAY;

        case GUCEF_DATATYPE_OBJECT:
        default:
            return "noname";
    }
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Begin_Node_Store )( void** plugdata      ,
                                                    void** codecdata     ,
                                                    void** filedata      ,
                                                    const char* nodename ,
                                                    Int32 nodeType       ,
                                                    UInt32 attscount     ,
                                                    UInt32 haschildren   ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    TDestFileData* fd = (TDestFileData*)*filedata;
    UInt32 max, len;
    char* escNodeName = GUCEF_NULL;

    if ( GUCEF_NULL == fd ) 
        return;
    fd->currentNodeType = nodeType;

    if ( GUCEF_NULL == nodename )
        nodename = NodeNameFromType( fd->currentNodeType );         
    if ( *nodename == '\0' )
        nodename = NodeNameFromType( fd->currentNodeType );

    escNodeName = NewXmlName( nodename );
    if ( GUCEF_NULL == escNodeName )
    {
        fd->hasFailed = 1;
        return;
    }

    len = (UInt32)strlen( escNodeName );
    max = len + 5*attscount + 6 + fd->indent;
    if ( fd->linelen < max )
    {
        char* newLine = realloc( fd->line, max );
        if ( GUCEF_NULL != newLine )
        {
            fd->line = newLine;
            *(fd->line) = 0;
            fd->linelen = max;
        }
    }
    memset( fd->line, INDENT_CHAR, fd->indent );
    if ( attscount > 0 )
    {
        sprintf( fd->line+fd->indent, "<%s ", escNodeName );
    }
    else
    {
        haschildren ? sprintf( fd->line+fd->indent, "<%s>\r\n", escNodeName ) : sprintf( fd->line+fd->indent, "<%s/>\r\n", escNodeName );
        WriteText( fd, fd->line );
    }

    free( escNodeName );
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_End_Node_Store )( void** plugdata      ,
                                                  void** codecdata     ,
                                                  void** filedata      ,
                                                  const char* nodename ,
                                                  UInt32 attscount     ,
                                                  UInt32 haschildren   ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    TDestFileData* fd = (TDestFileData*) *filedata;

    if ( GUCEF_NULL == fd ) 
        return;
    if ( GUCEF_NULL == nodename )
        nodename = NodeNameFromType( fd->currentNodeType );         
    if ( *nodename == '\0' )
        nodename = NodeNameFromType( fd->currentNodeType );

    if ( haschildren )
    {        
        char* escNodeName = NewXmlName( nodename );
        if ( GUCEF_NULL == escNodeName )
        {
            fd->hasFailed = 1;
            return;
        }

        GuaranteeMinBufferSize( &fd->line, &fd->linelen, (UInt32) strlen( escNodeName ) + fd->indent + 6 );
        memset( fd->line, INDENT_CHAR, fd->indent );
        sprintf( fd->line+fd->indent, "</%s>\r\n", escNodeName );
        WriteText( fd, fd->line );

        free( escNodeName );
    }
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Store_Node_Att )( void** plugdata              ,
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
    UInt32 linelen = 0;
    UInt32 len = 0;
    UInt32 strLen = 0;
    char* escAttName = GUCEF_NULL;
    char* escAttValue = GUCEF_NULL;
    char* escNodeName = GUCEF_NULL;
    UInt32 valueLength = 0;
    UInt32 spaceLength = 0;
    UInt32 i = 0;
    int hasLeadingBreak = 0;
    int hasTrailingBreak = 0;
    const char* markBefore = "";
    const char* markAfter = "";

    if ( GUCEF_NULL == fd ) 
        return;
    linelen = (UInt32)strlen( fd->line );
    if ( GUCEF_NULL == nodename )
        nodename = NodeNameFromType( fd->currentNodeType );         
    if ( *nodename == '\0' )
        nodename = NodeNameFromType( fd->currentNodeType );

    if ( 0 == attscount ) 
        return;

    if ( GUCEF_NULL == attvalue )
    {
        static TVariantData dummy;
        memset( &dummy, 0, sizeof dummy );
        attvalue = &dummy;
    }

    HandleEscapeCharactersInVariant( attvalue, &fd->buffer, &fd->bufferSize, &strLen );
    escAttValue = (char*) malloc( strLen+1 );
    if ( GUCEF_NULL == escAttValue )
    {
        fd->hasFailed = 1;
        return;
    }
    memcpy( escAttValue, fd->buffer, strLen+1 );

    if ( GUCEF_NULL != attname )
    {
        escAttName = NewXmlName( '\0' != *attname ? attname : "noname" );
        if ( GUCEF_NULL == escAttName )
        {
            fd->hasFailed = 1;
            free( escAttValue );
            return;
        }

        len = (UInt32)strlen( escAttName )+(UInt32)strlen( escAttValue )+2;
        if ( fd->linelen < linelen+10+len )
        {
            GuaranteeMinBufferSize( &fd->line, &fd->linelen, linelen+11+len ); 
        }
        if ( attindex+1 < attscount )
        {
            sprintf( fd->line+linelen, "%s=\"%s\" ", escAttName, escAttValue );
            free( escAttName );
            free( escAttValue );
            return;
        }
        if ( haschildren )
        {
            sprintf( fd->line+linelen, "%s=\"%s\" >\r\n", escAttName, escAttValue );
        }
        else
        {
            sprintf( fd->line+linelen, "%s=\"%s\" />\r\n", escAttName, escAttValue );
        }
        WriteText( fd, fd->line );

        free( escAttName );
        
    }
    else
    {
        escNodeName = NewXmlName( nodename );
        if ( GUCEF_NULL == escNodeName )
        {
            fd->hasFailed = 1;
            free( escAttValue );
            return;
        }

        /* room for the value, the name and two empty CDATA sections of 12 characters */
        len = (UInt32)strlen( escAttValue )+(UInt32)strlen( escNodeName )+24;
        if ( fd->linelen < linelen+10+len )
        {
            GuaranteeMinBufferSize( &fd->line, &fd->linelen, linelen+11+len );
        }
        /* white space the reader would take for the layout of the tags is told apart by an empty CDATA section: */
        /* a run of it with a line break at either end of the value, and any of it at either end in an element with */
        /* children */
        valueLength = (UInt32) strlen( escAttValue );
        for ( i=0; i<valueLength; i+=spaceLength )
        {
            spaceLength = LeadingSpaceLength( escAttValue+i );
            if ( 0 == spaceLength )
                break;
            hasLeadingBreak = hasLeadingBreak || IsLineBreakReference( escAttValue+i );
        }
        for ( i=valueLength; i>0; i-=spaceLength )
        {
            spaceLength = TrailingSpaceLength( escAttValue, i );
            if ( 0 == spaceLength )
                break;
            hasTrailingBreak = hasTrailingBreak || IsLineBreakReference( escAttValue+i-spaceLength );
        }
        markBefore = hasLeadingBreak || ( haschildren && 0 != LeadingSpaceLength( escAttValue ) ) ? "<![CDATA[]]>" : "";
        markAfter = hasTrailingBreak || ( haschildren && 0 != TrailingSpaceLength( escAttValue, valueLength ) ) ? "<![CDATA[]]>" : "";

        /* with children the element is closed after them, by End_Node_Store */
        if ( haschildren )
            sprintf( fd->line+linelen-1, ">%s%s%s\r\n", markBefore, escAttValue, markAfter );
        else
            sprintf( fd->line+linelen-1, ">%s%s%s</%s>\r\n", markBefore, escAttValue, markAfter, escNodeName );
        WriteText( fd, fd->line );

        free( escNodeName );
    }

    free( escAttValue );
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Begin_Node_Children )( void** plugdata      ,
                                                       void** codecdata     ,
                                                       void** filedata      ,
                                                       const char* nodename ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    TDestFileData* fd = (TDestFileData*)*filedata;
    fd->indent += NODE_STORE_INDENT;
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_End_Node_Children )( void** plugdata      ,
                                                     void** codecdata     ,
                                                     void** filedata      ,
                                                     const char* nodename ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    TDestFileData* fd = (TDestFileData*)*filedata;
    fd->indent -= NODE_STORE_INDENT;
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Src_File_Open )( void** plugdata  ,
                                                 void** codecdata ,
                                                 void** filedata  ,
                                                 TIOAccess* file  ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    /* plugdata and codecdata belong to the module and the codec, not to this read: documents are read on several
       threads at once, so they are left as they are */
    TSrcFileData* sd = (TSrcFileData*) malloc( sizeof(TSrcFileData) );
    if ( GUCEF_NULL == sd )
        return 0;
    sd->access = file;
    memset( &sd->input, 0, sizeof( sd->input ) );
    sd->openElements = NULL;
    sd->openElementCount = 0;
    sd->openElementCapacity = 0;
    sd->cdataStart = -1;
    sd->cdataEnd = 0;

    if ( XMLParser_Create( &sd->parser ) )
    {
        sd->privdata = NULL;
        memset( &sd->handlers, 0, sizeof(TReadHandlers) );

        /* init Stringbuf: blockSize 256, no pre-allocation: */
        XMLStringbuf_Init( &sd->textBuffer, 256, 0 );

        sd->parser->startDocumentHandler = &ParsifalDocumentStart;
        sd->parser->endDocumentHandler = &ParsifalDocumentEnd;
        sd->parser->startElementHandler = &ParsifalElementStart;
        sd->parser->endElementHandler = &ParsifalElementEnd;
        sd->parser->charactersHandler = &ParsifalCharacters;
        /* a text of only white space, character references to white space included, goes to this one */
        sd->parser->ignorableWhitespaceHandler = &ParsifalCharacters;
        sd->parser->startCDATAHandler = &ParsifalCDataStart;
        sd->parser->endCDATAHandler = &ParsifalCDataEnd;
        sd->parser->errorHandler = &ParsifalError;
        sd->parser->encodingAliasHandler = &ParsifalEncodingAlias;
        /* a tree holds the names as written, with the attributes that declare their prefixes as attributes */
        _XMLParser_SetFlag( sd->parser, XMLFLAG_NAMESPACES, 0 );
        sd->parser->UserData = sd;
        *filedata = sd;
        return 1;
    }
    free( sd );
    return 0;
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Src_File_Close )( void** plugdata  ,
                                                  void** codecdata ,
                                                  void** filedata  ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
        if ( *filedata )
        {
                TSrcFileData* sd = (TSrcFileData*) *filedata;
                XMLParser_Free( sd->parser );
                XMLStringbuf_Free( &sd->textBuffer );
                while ( sd->openElementCount > 0 )
                    PopOpenElement( sd );
                free( sd->openElements );
                sd->access->close( sd->access );
                free( sd );
                *filedata = GUCEF_NULL;
        }
}

/*---------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Set_Read_Handlers )( void** plugdata                ,
                                                     void** codecdata               ,
                                                     void** filedata                ,
                                                     const TReadHandlers* rhandlers ,
                                                     void* privdata                 ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
        if ( *filedata )
        {
                TSrcFileData* sd = (TSrcFileData*) *filedata;
                sd->handlers = *rhandlers;
                sd->privdata = privdata;
        }
}

/*---------------------------------------------------------------------------*/

UInt32 GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Start_Reading )( void** plugdata  ,
                                                 void** codecdata ,
                                                 void** filedata  ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    if ( GUCEF_NULL != filedata )
    {
        TSrcFileData* sd = (TSrcFileData*) *filedata;
        if ( GUCEF_NULL != sd )
        {
            /*
             * Do the actual parsing with Parsifal
             * Per docs:
             *      0 failure (parser->ErrorCode was set)
             *      1 success
             */
            int result = XMLParser_Parse( sd->parser      ,
                                          &ParsifalReader ,
                                          sd              ,
                                          NULL            );
            if ( 1 == result )
                return 0; /* no errorcode == ok for our API */

            LogParsifalError( sd->parser );
            return (UInt32) sd->parser->ErrorCode;
        }
    }
    return 1;
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Type )( const void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "xml";
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Name )( const void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
        static char buffer[ 164 ];
        sprintf( buffer, "gucefCORE DSTORE codec plugin with XML writing code and utilizing the Parsifal XML parser %s for reading", XMLParser_GetVersionString() );
        return buffer;
}

/*---------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Copyright )( const void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
        return "Copyright (C) Dinand Vanvelzen. 1998 - 2020. Licensed under the Apache License, Version 2.0";
}

/*---------------------------------------------------------------------------*/

const TVersion* GUCEF_PLUGIN_CALLSPEC_PREFIX
MODULE_API_FUNCTION( DSTOREPLUG_Version )( const void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
        static TVersion version;
        version.major = VERSION_MAJOR_FIELD;
        version.minor = VERSION_MINOR_FIELD;
        version.patch = VERSION_PATCH_FIELD;
        version.release = VERSION_RELEASE_FIELD;

        return &version;
}

/*---------------------------------------------------------------------------*/
