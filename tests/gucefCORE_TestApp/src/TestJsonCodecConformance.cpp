/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#include <float.h>
#include <limits>
#include <string.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCanonicalText.h"
#include "TestJsonReader.h"
#include "TestDStoreCodecConformance.h"
#include "TestJsonCodecConformance.h"

using namespace CORETEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One document of a table. A struct: the tables are set up with aggregate initialisation */
struct SConformanceDocument
{
    const char* bytes;
    UInt32 byteCount;
    const char* expected;       /**< the canonical form of the data, NULL when CTestJsonReader is to tell */
};

// a document given as a string literal, which can hold null characters
#define DOCUMENT( text )                { text, (UInt32) sizeof( text ) - 1, GUCEF_NULL }
#define DOCUMENT_AS( text, expected )   { text, (UInt32) sizeof( text ) - 1, expected }
#define COUNT_OF( table )               ( (UInt32) ( sizeof( table ) / sizeof( table[ 0 ] ) ) )

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const SConformanceDocument ValidDocuments[] =
{
    // structure
    DOCUMENT_AS( "{}", "{}" ),
    DOCUMENT_AS( "[]", "[]" ),
    DOCUMENT_AS( "{\"a\":{},\"b\":[],\"c\":[[],{},[[]]]}", "{a:{},b:[],c:[[],{},[[],],],}" ),
    DOCUMENT_AS( "{\"b\":1,\"a\":[true,false,null]}", "{a:[true,false,null,],b:1,}" ),
    DOCUMENT( "[[1,[2,[3,[4,[5]]]]],{\"a\":{\"b\":{\"c\":{\"d\":[{\"e\":0}]}}}}]" ),
    DOCUMENT( "[{\"a\":1},{\"a\":2,\"b\":[]},{\"c\":{\"d\":null}}]" ),
    DOCUMENT( "{\"one\":{\"member\":\"x\"}}" ),
    DOCUMENT( "{\"one\":{\"one\":\"x\"}}" ),
    DOCUMENT( "{\"list\":[\"\",\"a\",\" \"],\"text\":\"\"}" ),
    DOCUMENT( "[[\"a\",1],[\"b\",2]]" ),
    DOCUMENT( "[0]" ),

    // white space
    DOCUMENT_AS( " \t\r\n{ \"a\" : [ 1 , 2 ] ,\r\n\t\"b\"\n:\n{ } } \n\r\t ", "{a:[1,2,],b:{},}" ),
    DOCUMENT_AS( "[\n]", "[]" ),
    DOCUMENT_AS( "{\t}", "{}" ),

    // member names
    DOCUMENT_AS( "{\"\":1}", "{:1,}" ),
    DOCUMENT_AS( "{\"\":{\"\":[]}}", "{:{:[],},}" ),
    DOCUMENT( "{\"a b\":1,\"a/b\":2,\"a.b\":3,\"$\":4,\"0\":5,\"a:b\":6,\"[x]\":7,\"<y>&\":8}" ),
    DOCUMENT( "{\"a/b\":{\"c.d\":{}},\"e f\":[1]}" ),
    DOCUMENT_AS( "{\"\\u0061\\n\\\"\":true}", "{a\\0A\\22:true,}" ),
    DOCUMENT( "{\"\xC3\xA9\xE2\x82\xAC\":\"\xF0\x9F\x98\x80\"}" ),
    DOCUMENT( "{\"A\":1,\"a\":2}" ),
    DOCUMENT( "{\"true\":true,\"null\":\"null\"}" ),

    // strings and escapes
    DOCUMENT_AS( "[\"\\\"\\\\\\/\\b\\f\\n\\r\\t\"]", "[\"\\22\\5C/\\08\\0C\\0A\\0D\\09\",]" ),
    DOCUMENT_AS( "[\"\\u0041\\u00e9\\u00E9\\u20AC\"]", "[\"A\\C3\\A9\\C3\\A9\\E2\\82\\AC\",]" ),
    DOCUMENT_AS( "[\"\\uD83D\\uDE00\",\"\\ud800\\udc00\",\"\\uDBFF\\uDFFF\"]", "[\"\\F0\\9F\\98\\80\",\"\\F0\\90\\80\\80\",\"\\F4\\8F\\BF\\BF\",]" ),
    DOCUMENT_AS( "[\"\\u0001\\u001f\\u007F\\u0080\"]", "[\"\\01\\1F\\7F\\C2\\80\",]" ),
    DOCUMENT_AS( "[\"\\u2028\\u2029\\uFEFF\\uFFFE\\uFFFF\"]", "[\"\\E2\\80\\A8\\E2\\80\\A9\\EF\\BB\\BF\\EF\\BF\\BE\\EF\\BF\\BF\",]" ),
    DOCUMENT_AS( "[\"a\\\\u0041\"]", "[\"a\\5Cu0041\",]" ),
    DOCUMENT( "[\"\xC2\x80\xDF\xBF\xE0\xA0\x80\xED\x9F\xBF\xEE\x80\x80\xEF\xBF\xBF\xF0\x90\x80\x80\xF4\x8F\xBF\xBF\"]" ),
    DOCUMENT( "[\"\x7F\",\"/* text */\",\"// text\",\"{[,:]}\",\"'\"]" ),
    DOCUMENT( "[\"1\",\"-1.5\",\"true\",\"null\",\"NaN\"]" ),
    DOCUMENT( "[\"  leading and trailing  \",\"line\\r\\nline\"]" ),

    // numbers
    DOCUMENT_AS( "[0,-0,1,-1,10,123456789]", "[0,0,1,-1,10,123456789,]" ),
    DOCUMENT_AS( "[1.0,1e2,1E2,1e+2,100e-2,-1.5E1,0.0,-0.0,0e0,0E+1]", "[1,100,100,100,1,-15,0,0,0,0,]" ),
    DOCUMENT( "[0.1,-0.1,0.30000000000000004,3.141592653589793,1e-7,1.5e300]" ),
    DOCUMENT( "[1.7976931348623157e308,-1.7976931348623157e308,2.2250738585072014e-308,5e-324]" ),
    DOCUMENT_AS( "[9007199254740991,-9007199254740991,2147483648,-2147483649,4294967296]", "[9007199254740991,-9007199254740991,2147483648,-2147483649,4294967296,]" ),
    DOCUMENT( "[1.5,100000000000000000000,0.5]" ),
    DOCUMENT( "[0.000000000000000000000000000000000000000000000000000000000000000000000000000000000000001]" ),
    DOCUMENT( "{\"a\":1.25,\"b\":-3,\"c\":0}" )
};

/*-------------------------------------------------------------------------*/

/** Documents whose numbers are read exactly, and written as strings since a reader with doubles would round them */
static const SConformanceDocument LargeIntegerDocuments[] =
{
    DOCUMENT_AS( "[9007199254740993,-9007199254740993]", "[9007199254740993,-9007199254740993,]" ),
    DOCUMENT_AS( "{\"a\":9223372036854775807,\"b\":-9223372036854775807}", "{a:9223372036854775807,b:-9223372036854775807,}" )
};

/*-------------------------------------------------------------------------*/

/** Documents of a value that is no object or array */
static const SConformanceDocument ScalarDocuments[] =
{
    DOCUMENT_AS( "5", "5" ),
    DOCUMENT_AS( " -1.5 ", "double 13832806255468478464" ),
    DOCUMENT_AS( "\"text\"", "\"text\"" ),
    DOCUMENT_AS( "\"\"", "\"\"" ),
    DOCUMENT_AS( "true", "true" ),
    DOCUMENT_AS( "false\n", "false" ),
    DOCUMENT_AS( "null", "null" )
};

/*-------------------------------------------------------------------------*/

static const SConformanceDocument InvalidDocuments[] =
{
    // no value, more than one, and what is no JSON value
    DOCUMENT( "" ),
    DOCUMENT( " " ),
    DOCUMENT( "{}{}" ),
    DOCUMENT( "[] []" ),
    DOCUMENT( "{},{}" ),
    DOCUMENT( "[1]x" ),
    DOCUMENT( "[1]]" ),
    DOCUMENT( "{\"a\":1}}" ),
    DOCUMENT( "a" ),
    DOCUMENT( "[a]" ),
    DOCUMENT( "[True]" ),
    DOCUMENT( "[TRUE]" ),
    DOCUMENT( "[nul]" ),
    DOCUMENT( "[nulll]" ),
    DOCUMENT( "[truefalse]" ),
    DOCUMENT( "[undefined]" ),
    DOCUMENT( "<a/>" ),

    // arrays
    DOCUMENT( "[" ),
    DOCUMENT( "]" ),
    DOCUMENT( "[1" ),
    DOCUMENT( "[1," ),
    DOCUMENT( "[1,]" ),
    DOCUMENT( "[,1]" ),
    DOCUMENT( "[,]" ),
    DOCUMENT( "[1,,2]" ),
    DOCUMENT( "[1 2]" ),
    DOCUMENT( "[\"a\" \"b\"]" ),
    DOCUMENT( "[1:2]" ),
    DOCUMENT( "[1}" ),
    DOCUMENT( "[[]" ),
    DOCUMENT( "[1;2]" ),

    // objects
    DOCUMENT( "{" ),
    DOCUMENT( "}" ),
    DOCUMENT( "{\"a\"" ),
    DOCUMENT( "{\"a\"}" ),
    DOCUMENT( "{\"a\":}" ),
    DOCUMENT( "{\"a\":1" ),
    DOCUMENT( "{\"a\":1,}" ),
    DOCUMENT( "{\"a\":[],}" ),
    DOCUMENT( "{,\"a\":1}" ),
    DOCUMENT( "{,}" ),
    DOCUMENT( "{\"a\":1,,\"b\":2}" ),
    DOCUMENT( "{\"a\":1 \"b\":2}" ),
    DOCUMENT( "{\"a\" 1}" ),
    DOCUMENT( "{\"a\",1}" ),
    DOCUMENT( "{\"a\"::1}" ),
    DOCUMENT( "{\"a\":1:2}" ),
    DOCUMENT( "{:1}" ),
    DOCUMENT( "{1:1}" ),
    DOCUMENT( "{a:1}" ),
    DOCUMENT( "{'a':1}" ),
    DOCUMENT( "{null:1}" ),
    DOCUMENT( "{[]:1}" ),
    DOCUMENT( "{\"a\":1]" ),
    DOCUMENT( "{\"a\":{}" ),
    DOCUMENT( "{\"a\":\"b\"\"c\"}" ),

    // numbers
    DOCUMENT( "[-]" ),
    DOCUMENT( "[+1]" ),
    DOCUMENT( "[01]" ),
    DOCUMENT( "[-01]" ),
    DOCUMENT( "[00]" ),
    DOCUMENT( "[00.5]" ),
    DOCUMENT( "[.5]" ),
    DOCUMENT( "[-.5]" ),
    DOCUMENT( "[1.]" ),
    DOCUMENT( "[1.e1]" ),
    DOCUMENT( "[1e]" ),
    DOCUMENT( "[1e+]" ),
    DOCUMENT( "[1E-]" ),
    DOCUMENT( "[1e1.5]" ),
    DOCUMENT( "[1.2.3]" ),
    DOCUMENT( "[1+2]" ),
    DOCUMENT( "[1-]" ),
    DOCUMENT( "[--1]" ),
    DOCUMENT( "[- 1]" ),
    DOCUMENT( "[1 000]" ),
    DOCUMENT( "[1_000]" ),
    DOCUMENT( "[0x10]" ),
    DOCUMENT( "[1a]" ),
    DOCUMENT( "[1f]" ),
    DOCUMENT( "[NaN]" ),
    DOCUMENT( "[Infinity]" ),
    DOCUMENT( "[-Infinity]" ),
    DOCUMENT( "[inf]" ),
    DOCUMENT( "[nan]" ),
    DOCUMENT( "[\xEF\xBC\x91]" ),

    // strings
    DOCUMENT( "[\"a]" ),
    DOCUMENT( "[\"a\\\"]" ),
    DOCUMENT( "[\"a\\" ),
    DOCUMENT( "['a']" ),
    DOCUMENT( "[\"a\nb\"]" ),
    DOCUMENT( "[\"a\tb\"]" ),
    DOCUMENT( "[\"\x01\"]" ),
    DOCUMENT( "[\"\x1F\"]" ),
    DOCUMENT( "[\"a\0b\"]" ),
    DOCUMENT( "{\"a\nb\":1}" ),
    DOCUMENT( "[\"\\a\"]" ),
    DOCUMENT( "[\"\\x41\"]" ),
    DOCUMENT( "[\"\\'\"]" ),
    DOCUMENT( "[\"\\0\"]" ),
    DOCUMENT( "[\"\\\n\"]" ),
    DOCUMENT( "[\"\\U0041\"]" ),
    DOCUMENT( "[\"\\u\"]" ),
    DOCUMENT( "[\"\\u004\"]" ),
    DOCUMENT( "[\"\\u004G\"]" ),
    DOCUMENT( "[\"\\u{41}\"]" ),
    DOCUMENT( "[\"\\u+041\"]" ),
    DOCUMENT( "{\"\\q\":1}" ),
    DOCUMENT( "[\\u0041]" ),
    DOCUMENT( "[\"a\"b\"]" ),

    // bytes that are not UTF-8: a lone byte, an overlong form, a surrogate, above U+10FFFF, a sequence cut short
    DOCUMENT( "[\"\xE9\"]" ),
    DOCUMENT( "[\"\x80\"]" ),
    DOCUMENT( "[\"\xFF\"]" ),
    DOCUMENT( "[\"\xC0\xAF\"]" ),
    DOCUMENT( "[\"\xE0\x80\xAF\"]" ),
    DOCUMENT( "[\"\xED\xA0\x80\"]" ),
    DOCUMENT( "[\"\xF4\x90\x80\x80\"]" ),
    DOCUMENT( "[\"\xE2\x82\"]" ),
    DOCUMENT( "{\"\xE9\":1}" ),

    // white space and comments JSON does not have
    DOCUMENT( "[\v1]" ),
    DOCUMENT( "[\f1]" ),
    DOCUMENT( "[1]\f" ),
    DOCUMENT( "[\xC2\xA0" "1]" ),
    DOCUMENT( "[\xE2\x80\xA8" "1]" ),
    DOCUMENT( "[1]\0" ),
    DOCUMENT( "[1]\0x" ),
    DOCUMENT( "[\0" "1]" ),
    DOCUMENT( "{}\0{}" ),
    DOCUMENT( "[1]//x" ),
    DOCUMENT( "[1/*x*/]" ),
    DOCUMENT( "/**/[1]" ),
    DOCUMENT( "[1]#x" )
};

/*-------------------------------------------------------------------------*/

/** Documents a codec may refuse or read, when it reads them the data is something it can write */
static const SConformanceDocument DocumentsLeftToTheCodec[] =
{
    // a byte order mark
    DOCUMENT( "\xEF\xBB\xBF[1]" ),
    // numbers a double cannot hold
    DOCUMENT( "[1e400,-1e400,1e-400]" ),
    DOCUMENT( "[123456789012345678901234567890123456789012345678901234567890]" ),
    DOCUMENT( "[1e99999999999999999999]" ),
    DOCUMENT( "[-9223372036854775808,18446744073709551615]" ),
    // a member given twice
    DOCUMENT( "{\"a\":1,\"a\":2}" ),
    DOCUMENT( "{\"a\":{\"b\":1},\"a\":{\"c\":2}}" ),
    DOCUMENT( "{\"a\":1,\"a\":[]}" ),
    // the null character
    DOCUMENT( "[\"a\\u0000b\"]" ),
    DOCUMENT( "{\"a\\u0000b\":1}" ),
    // UTF-16 and UTF-32
    DOCUMENT( "\xFF\xFE[\0" "1\0]\0" ),
    DOCUMENT( "\xFE\xFF\0[\0" "1\0]" ),
    DOCUMENT( "[\0" "1\0]\0" )
};

/*-------------------------------------------------------------------------*/

/** Half surrogate pairs: they stand for no character, so a codec refuses them or reads each as U+FFFD */
static const SConformanceDocument HalfSurrogateDocuments[] =
{
    DOCUMENT_AS( "[\"\\uD800\"]", "[\"\\EF\\BF\\BD\",]" ),
    DOCUMENT_AS( "[\"\\uDC00\"]", "[\"\\EF\\BF\\BD\",]" ),
    DOCUMENT_AS( "[\"\\uD800x\"]", "[\"\\EF\\BF\\BDx\",]" ),
    DOCUMENT_AS( "[\"\\uD800\\n\"]", "[\"\\EF\\BF\\BD\\0A\",]" ),
    DOCUMENT_AS( "[\"\\uD800\\u0041\"]", "[\"\\EF\\BF\\BDA\",]" ),
    DOCUMENT_AS( "[\"\\uD800\\uD800\"]", "[\"\\EF\\BF\\BD\\EF\\BF\\BD\",]" ),
    DOCUMENT_AS( "[\"\\uDE00\\uD83D\"]", "[\"\\EF\\BF\\BD\\EF\\BF\\BD\",]" ),
    DOCUMENT_AS( "{\"\\uDC00\":1}", "{\\EF\\BF\\BD:1,}" )
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Whether the codec gives the data of the document, which 'expected' holds in its canonical form */
static bool
ReadsAs( const TConformanceCodecPtr& codec, const char* bytes, UInt32 byteCount, const CORE::CString& expected )
{GUCEF_TRACE;

    CORE::CDataNode tree;
    if ( !ReadWithCodec( codec, bytes, byteCount, tree ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "JSON conformance: a valid document is refused: " << DocumentForLog( bytes, byteCount ) );
        return false;
    }
    const CORE::CString actual = CTestJsonReader::GetCanonicalForm( tree );
    if ( actual != expected )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "JSON conformance: read as " << actual << " and not as " << expected << ": " << DocumentForLog( bytes, byteCount ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
IsRefused( const TConformanceCodecPtr& codec, const char* bytes, UInt32 byteCount )
{GUCEF_TRACE;

    CORE::CDataNode tree;
    if ( !ReadWithCodec( codec, bytes, byteCount, tree ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "JSON conformance: an invalid document is read as " << CTestJsonReader::GetCanonicalForm( tree ) << ": " << DocumentForLog( bytes, byteCount ) );
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether the codec writes the tree as a strictly valid document. Gives the canonical form of what the document holds */
static bool
WritesValidDocument( const TConformanceCodecPtr& codec, const CORE::CDataNode& tree, CORE::CString& written )
{GUCEF_TRACE;

    CORE::CDynamicBuffer document;
    if ( !WriteWithCodec( codec, tree, document ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "JSON conformance: not written: " << CTestJsonReader::GetCanonicalForm( tree ) );
        return false;
    }
    const char* bytes = document.AsConstTypePtr< char >();
    if ( !CTestJsonReader::GetCanonicalForm( bytes, document.GetDataSize(), written ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "JSON conformance: an invalid document is written, " << written << ": " << DocumentForLog( bytes, document.GetDataSize() ) );
        return false;
    }

    // the codec takes what it writes
    CORE::CDataNode again;
    if ( !ReadWithCodec( codec, bytes, document.GetDataSize(), again ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "JSON conformance: the codec refuses what it wrote: " << DocumentForLog( bytes, document.GetDataSize() ) );
        return false;
    }
    const CORE::CString readAgain = CTestJsonReader::GetCanonicalForm( again );
    if ( readAgain != written )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "JSON conformance: written as " << written << ", read back as " << readAgain );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether the codec writes the tree as a strictly valid document that holds the same data */
static bool
RoundTrips( const TConformanceCodecPtr& codec, const CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CString written;
    if ( !WritesValidDocument( codec, tree, written ) )
        return false;
    const CORE::CString expected = CTestJsonReader::GetCanonicalForm( tree );
    if ( written != expected )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "JSON conformance: written as " << written << " and not as " << expected );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** An array in an array, 'depth' deep */
static CORE::CString
NestedArrays( UInt32 depth )
{GUCEF_TRACE;

    CORE::CString text;
    char* chars = text.Reserve( 2*depth+1, (Int32) ( 2*depth ) );
    memset( chars, '[', depth );
    memset( chars+depth, ']', depth );
    chars[ 2*depth ] = '\0';
    return text;
}

/*-------------------------------------------------------------------------*/

static void
PerformJsonReadConformanceTests( const TConformanceCodecPtr& codec )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "JSON conformance: the reader that judges the codecs agrees with the fixed data" )
        try
        {
            CORE::CString canonical;
            for ( UInt32 i=0; i<COUNT_OF( ValidDocuments ); ++i )
            {
                const SConformanceDocument& document = ValidDocuments[ i ];
                ASSERT_TRUE( CTestJsonReader::GetCanonicalForm( document.bytes, document.byteCount, canonical ) );
                ASSERT_TRUE( GUCEF_NULL == document.expected || canonical == document.expected );
            }
            for ( UInt32 i=0; i<COUNT_OF( ScalarDocuments ); ++i )
            {
                ASSERT_TRUE( CTestJsonReader::GetCanonicalForm( ScalarDocuments[ i ].bytes, ScalarDocuments[ i ].byteCount, canonical ) );
                ASSERT_TRUE( canonical == ScalarDocuments[ i ].expected );
            }
            for ( UInt32 i=0; i<COUNT_OF( InvalidDocuments ); ++i )
            {
                ASSERT_FALSE( CTestJsonReader::GetCanonicalForm( InvalidDocuments[ i ].bytes, InvalidDocuments[ i ].byteCount, canonical ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON conformance: valid documents are read as the data they hold" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( ValidDocuments ); ++i )
            {
                const SConformanceDocument& document = ValidDocuments[ i ];
                CORE::CString expected;
                ASSERT_TRUE( CTestJsonReader::GetCanonicalForm( document.bytes, document.byteCount, expected ) );
                ASSERT_TRUE( ReadsAs( codec, document.bytes, document.byteCount, expected ) );
            }
            for ( UInt32 i=0; i<COUNT_OF( LargeIntegerDocuments ); ++i )
            {
                ASSERT_TRUE( ReadsAs( codec, LargeIntegerDocuments[ i ].bytes, LargeIntegerDocuments[ i ].byteCount, LargeIntegerDocuments[ i ].expected ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON conformance: a document of one string, number, true, false or null is read and written" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( ScalarDocuments ); ++i )
            {
                const SConformanceDocument& document = ScalarDocuments[ i ];
                ASSERT_TRUE( ReadsAs( codec, document.bytes, document.byteCount, document.expected ) );
                CORE::CDataNode tree;
                ASSERT_TRUE( ReadWithCodec( codec, document.bytes, document.byteCount, tree ) );
                ASSERT_TRUE( RoundTrips( codec, tree ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON conformance: invalid documents are refused" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( InvalidDocuments ); ++i )
            {
                ASSERT_TRUE( IsRefused( codec, InvalidDocuments[ i ].bytes, InvalidDocuments[ i ].byteCount ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON conformance: every document cut short is refused" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( ValidDocuments ); ++i )
            {
                // up to the closing brace or bracket of the document
                UInt32 end = ValidDocuments[ i ].byteCount;
                while ( end > 0 && ']' != ValidDocuments[ i ].bytes[ end-1 ] && '}' != ValidDocuments[ i ].bytes[ end-1 ] )
                    --end;
                for ( UInt32 size=0; size<end; ++size )
                {
                    ASSERT_TRUE( IsRefused( codec, ValidDocuments[ i ].bytes, size ) );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON conformance: a document that is refused leaves the codec able to read the next one" )
        try
        {
            CORE::CDataNode tree;
            ASSERT_FALSE( ReadWithCodec( codec, "[1,{\"a\":", 9, tree ) );
            ASSERT_TRUE( ReadsAs( codec, "[1]", 3, "[1,]" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON conformance: what the standard leaves to the codec is refused or read as data that can be written" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( DocumentsLeftToTheCodec ); ++i )
            {
                const SConformanceDocument& document = DocumentsLeftToTheCodec[ i ];
                CORE::CDataNode tree;
                CORE::CString written;
                if ( ReadWithCodec( codec, document.bytes, document.byteCount, tree ) )
                {
                    ASSERT_TRUE( WritesValidDocument( codec, tree, written ) );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "JSON conformance: read as " << CTestJsonReader::GetCanonicalForm( tree ) << ", written as " << written << ": " << DocumentForLog( document.bytes, document.byteCount ) );
                }
                else
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "JSON conformance: refused, as the standard allows: " << DocumentForLog( document.bytes, document.byteCount ) );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON conformance: half a surrogate pair is not read as another character" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( HalfSurrogateDocuments ); ++i )
            {
                const SConformanceDocument& document = HalfSurrogateDocuments[ i ];
                CORE::CDataNode tree;
                if ( ReadWithCodec( codec, document.bytes, document.byteCount, tree ) )
                {
                    ASSERT_TRUE( ReadsAs( codec, document.bytes, document.byteCount, document.expected ) );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON conformance: deep nesting is read and written, without bound it is refused or read but never fatal" )
        try
        {
            const CORE::CString nested = NestedArrays( 500 );
            CORE::CString expected;
            ASSERT_TRUE( CTestJsonReader::GetCanonicalForm( nested.C_String(), 1000, expected ) );
            ASSERT_TRUE( ReadsAs( codec, nested.C_String(), 1000, expected ) );
            CORE::CDataNode tree;
            ASSERT_TRUE( ReadWithCodec( codec, nested.C_String(), 1000, tree ) );
            ASSERT_TRUE( RoundTrips( codec, tree ) );

            const CORE::CString endless = NestedArrays( 1000000 );
            const bool isRead = ReadWithCodec( codec, endless.C_String(), 2000000, tree );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "JSON conformance: 1000000 nested arrays are " << ( isRead ? "read" : "refused" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Text of every character from U+0001 to U+007F and characters from each range of UTF-8 sizes */
static CORE::CString
TextOfAllKinds( void )
{GUCEF_TRACE;

    char ascii[ 0x7F ];
    for ( UInt32 i=0; i<sizeof( ascii ); ++i )
        ascii[ i ] = (char) ( i+1 );
    return CORE::CString( ascii, (UInt32) sizeof( ascii ) ) + "\xC2\x80 \xC3\xA9 \xE2\x80\xA8 \xE2\x82\xAC \xEF\xBF\xBF \xF0\x9F\x98\x80 \xF4\x8F\xBF\xBF";
}

/*-------------------------------------------------------------------------*/

/** Bytes that are not UTF-8, as text of another encoding holds them */
static const char* const InvalidUtf8[] = { "caf\xE9", "\x80", "a\xFFz", "\xC0\xAF", "\xE0\x80\xAF", "\xED\xA0\x80", "\xF4\x90\x80\x80", "x\xE2\x82", "\xF0\x9F\x98" };

/*-------------------------------------------------------------------------*/

static void
PerformJsonWriteConformanceTests( const TConformanceCodecPtr& codec )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "JSON conformance: what is read is written as a strictly valid document with the same data" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( ValidDocuments ); ++i )
            {
                CORE::CDataNode tree;
                ASSERT_TRUE( ReadWithCodec( codec, ValidDocuments[ i ].bytes, ValidDocuments[ i ].byteCount, tree ) );
                ASSERT_TRUE( RoundTrips( codec, tree ) );
            }
            for ( UInt32 i=0; i<COUNT_OF( LargeIntegerDocuments ); ++i )
            {
                CORE::CDataNode tree;
                CORE::CString written;
                ASSERT_TRUE( ReadWithCodec( codec, LargeIntegerDocuments[ i ].bytes, LargeIntegerDocuments[ i ].byteCount, tree ) );
                ASSERT_TRUE( WritesValidDocument( codec, tree, written ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON conformance: every character is written valid, in values and in names" )
        try
        {
            const CORE::CString text = TextOfAllKinds();
            CORE::CDataNode tree;
            ASSERT_TRUE( tree.SetAttribute( text, text ) );
            CORE::CDataNode* object = tree.AddChild( "object " + text );
            ASSERT_TRUE( object->SetAttribute( text, text ) );
            CORE::CDataNode* list = tree.AddChild( "list " + text, GUCEF_DATATYPE_ARRAY );
            list->AddValueAsChild( text );
            ASSERT_TRUE( RoundTrips( codec, tree ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON conformance: bytes that are not UTF-8 are not passed on into the document" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( InvalidUtf8 ); ++i )
            {
                const CORE::CString text( InvalidUtf8[ i ] );
                CORE::CString written;
                CORE::CDataNode tree;
                ASSERT_TRUE( tree.SetAttribute( "value", text ) );
                ASSERT_TRUE( WritesValidDocument( codec, tree, written ) );
                // the reader of the document sees that something was there
                ASSERT_TRUE( written.HasSubstr( "\\EF\\BF\\BD" ) >= 0 );

                CORE::CDataNode named;
                ASSERT_TRUE( named.SetAttribute( text, 1 ) );
                named.AddChild( "child " + text )->SetAttribute( "a", 1 );
                ASSERT_TRUE( WritesValidDocument( codec, named, written ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON conformance: numbers at the limits of their types are written valid" )
        try
        {
            CORE::CDataNode tree;
            tree.SetAttribute( "max", CORE::CVariant( (Float64) DBL_MAX ) );
            tree.SetAttribute( "min", CORE::CVariant( (Float64) -DBL_MAX ) );
            tree.SetAttribute( "smallest", CORE::CVariant( (Float64) DBL_MIN ) );
            tree.SetAttribute( "third", CORE::CVariant( (Float64) ( 1.0 / 3.0 ) ) );
            tree.SetAttribute( "whole", CORE::CVariant( (Float64) 1e22 ) );
            tree.SetAttribute( "zero", CORE::CVariant( (Float64) 0.0 ) );
            tree.SetAttribute( "negativeZero", CORE::CVariant( (Float64) -0.0 ) );
            tree.SetAttribute( "int32", (Int32) -2147483647-1 );
            tree.SetAttribute( "uint32", (UInt32) 0xFFFFFFFFUL );
            tree.SetAttribute( "float", (Float32) 0.1f );
            tree.SetAttribute( "yes", true );
            tree.SetAttribute( "no", false );
            ASSERT_TRUE( RoundTrips( codec, tree ) );

            CORE::CString written;
            const Float64 infinity = std::numeric_limits< Float64 >::infinity();
            const Float64 nan = std::numeric_limits< Float64 >::quiet_NaN();
            CORE::CDataNode special;
            special.SetAttribute( "infinity", CORE::CVariant( infinity ) );
            special.SetAttribute( "negative", CORE::CVariant( -infinity ) );
            special.SetAttribute( "nan", CORE::CVariant( nan ) );
            special.SetAttribute( "int64", GUCEF_MT_INT64MIN );
            special.SetAttribute( "uint64", GUCEF_MT_UINT64MAX );
            CORE::CDataNode* list = special.AddChild( "list", GUCEF_DATATYPE_ARRAY );
            list->AddValueAsChild( CORE::CVariant( infinity ) );
            list->AddValueAsChild( CORE::CVariant( nan ) );
            ASSERT_TRUE( WritesValidDocument( codec, special, written ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON conformance: every shape of tree is written valid" )
        try
        {
            CORE::CString written;

            CORE::CDataNode empty;
            ASSERT_TRUE( RoundTrips( codec, empty ) );
            CORE::CDataNode emptyList( GUCEF_DATATYPE_ARRAY );
            ASSERT_TRUE( RoundTrips( codec, emptyList ) );

            // a node with a name, attributes, a value and children, and children with the same name
            CORE::CDataNode mixed( "root" );
            mixed.SetAttribute( "attribute", "x" );
            mixed.SetValue( CORE::CVariant( "value" ) );
            CORE::CDataNode* child = mixed.AddChild( "child" );
            child->SetValue( CORE::CVariant( "value" ) );
            child->SetAttribute( "attribute", 1 );
            child->AddChild( "grandchild" );
            mixed.AddChild( "child" )->SetValue( CORE::CVariant( "only a value" ) );
            mixed.AddChild( "valueAndChildren" )->SetValue( CORE::CVariant( 5 ) );
            mixed.FindChild( "valueAndChildren" )->AddChild( "last" )->SetAttribute( "a", 1 );
            mixed.AddChild( "" );
            ASSERT_TRUE( WritesValidDocument( codec, mixed, written ) );
            ASSERT_TRUE( written.HasSubstr( "only a value" ) >= 0 );
            ASSERT_TRUE( written.HasSubstr( "grandchild" ) >= 0 );
            ASSERT_TRUE( written.HasSubstr( "last" ) >= 0 );

            // lists of objects, of lists and of values
            CORE::CDataNode lists;
            CORE::CDataNode* list = lists.AddChild( "list", GUCEF_DATATYPE_ARRAY );
            list->AddChild( "", GUCEF_DATATYPE_OBJECT );
            list->AddChild( "", GUCEF_DATATYPE_ARRAY );
            list->AddChild( "", GUCEF_DATATYPE_OBJECT )->SetAttribute( "one", 1 );
            CORE::CDataNode* two = list->AddChild( "", GUCEF_DATATYPE_OBJECT );
            two->SetAttribute( "one", 1 );
            two->SetAttribute( "two", 2 );
            list->AddChild( "", GUCEF_DATATYPE_ARRAY )->AddValueAsChild( CORE::CVariant( 1 ) );
            list->AddValueAsChild( CORE::CVariant( "" ) );
            list->AddValueAsChild( CORE::CVariant( 1.5 ) );
            ASSERT_TRUE( RoundTrips( codec, lists ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformJsonCodecConformanceTests( const TConformanceCodecPtr& codec )
{GUCEF_TRACE;

    PerformJsonReadConformanceTests( codec );
    PerformJsonWriteConformanceTests( codec );
}

/*-------------------------------------------------------------------------*/

