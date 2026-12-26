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
#include "TestXmlReader.h"
#include "TestDStoreCodecConformance.h"
#include "TestXmlCodecConformance.h"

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
    const char* expected;       /**< the canonical form of the data, NULL when CTestXmlReader is to tell */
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
    // elements and attributes
    DOCUMENT_AS( "<a/>", "<a:>" ),
    DOCUMENT_AS( "<a></a>", "<a:>" ),
    DOCUMENT_AS( "<a b='1' c=\"2\"><d/><d e='3'/></a>", "<a,b=1,c=2:<d:><d,e=3:>>" ),
    DOCUMENT( "<a ><b\n/><c\t></c ></a\r\n>" ),
    DOCUMENT_AS( "<a b = '1'\n\tc='2' />", "<a,b=1,c=2:>" ),
    DOCUMENT_AS( "<a b=''/>", "<a,b=:>" ),
    DOCUMENT_AS( "<a b='\"' c=\"'\" d='>'/>", "<a,b=\\22,c=',d=\\3E:>" ),
    DOCUMENT( "<a><b><c><d><e>x</e></d></c></b></a>" ),
    DOCUMENT( "<a><b>1</b><b>2</b><b/></a>" ),

    // names
    DOCUMENT( "<_a.b-c1 _.-='x'/>" ),
    DOCUMENT( "<\xC3\xA9l\xC3\xA9ment \xCE\xB1='1'><\xE4\xB8\xAD\xE6\x96\x87/></\xC3\xA9l\xC3\xA9ment>" ),
    DOCUMENT( "<xmlish A='1' a='2'/>" ),

    // the declaration, comments and processing instructions
    DOCUMENT( "<?xml version='1.0'?><a/>" ),
    DOCUMENT( "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\" ?>\r\n<a/>\r\n" ),
    DOCUMENT( "<?xml version='1.0' encoding='utf-8'?><a>\xC3\xA9</a>" ),
    DOCUMENT( "\xEF\xBB\xBF<a>\xE2\x82\xAC</a>" ),
    DOCUMENT( "\xEF\xBB\xBF<?xml version='1.0' encoding='UTF-8'?><a/>" ),
    DOCUMENT_AS( "<!-- c --><!----><a><!-- <b/> & - --></a><!-- d -->", "<a:>" ),
    DOCUMENT_AS( "<a>x<!-- c -->y</a>", "<a:xy>" ),
    DOCUMENT_AS( "<a><!-- &x; ' --><?p &x; \" ?><![CDATA[&x;]]></a>", "<a:&x;>" ),
    DOCUMENT_AS( "<!--->--><a>x<!--->&#65;--><![CDATA[]>]]></a>", "<a:x\\5D\\3E>" ),
    DOCUMENT_AS( "<?p?><?p data ? > ?><a>x<?p <&?>y</a><?p?>", "<a:xy>" ),

    // text, references and CDATA sections
    DOCUMENT_AS( "<a>&lt;&gt;&amp;&apos;&quot;</a>", "<a:\\3C\\3E&'\\22>" ),
    DOCUMENT_AS( "<a b='&lt;&gt;&amp;&apos;&quot;'/>", "<a,b=\\3C\\3E&'\\22:>" ),
    DOCUMENT_AS( "<a>&#65;&#x41;&#xe9;&#xE9;&#8364;&#x1F600;&#x10FFFF;</a>", "<a:AA\\C3\\A9\\C3\\A9\\E2\\82\\AC\\F0\\9F\\98\\80\\F4\\8F\\BF\\BF>" ),
    DOCUMENT_AS( "<a>&#0065;&#38;lt;</a>", "<a:A&lt;>" ),
    DOCUMENT_AS( "<a>&amp;amp;</a>", "<a:&amp;>" ),
    DOCUMENT_AS( "<a><![CDATA[<b>&amp;]]&gt;</b>]]></a>", "<a:\\3Cb\\3E&amp;\\5D\\5D&gt;\\3C/b\\3E>" ),
    DOCUMENT_AS( "<a>x<![CDATA[y]]>z<![CDATA[]]></a>", "<a:xyz>" ),
    DOCUMENT_AS( "<a><![CDATA[]]]]><![CDATA[>]]></a>", "<a:\\5D\\5D\\3E>" ),
    DOCUMENT( "<a>a > b ]] ' \"</a>" ),
    DOCUMENT( "<a>\x7F\xC2\x85\xEE\x80\x80\xEF\xBF\xBD\xF0\x90\x80\x80</a>" ),

    // white space: kept in text, every line end is a line feed, and a space in attribute values
    DOCUMENT_AS( "<a>  x  y  </a>", "<a:  x  y  >" ),
    DOCUMENT_AS( "<a>1\r\n2\r3\n4</a>", "<a:1\\0A2\\0A3\\0A4>" ),
    DOCUMENT_AS( "<a>1&#13;&#10;2</a>", "<a:1\\0D\\0A2>" ),
    DOCUMENT_AS( "<a b='1\n2\t3\r\n4'/>", "<a,b=1 2 3 4:>" ),
    DOCUMENT_AS( "<a b='1&#10;2&#9;3&#13;4'/>", "<a,b=1\\0A2\\093\\0D4:>" ),
    DOCUMENT_AS( "<a b='  x  y  '/>", "<a,b=  x  y  :>" ),
    DOCUMENT( "<a>\n  <b>x</b>\n  <c/>\n</a>\n" ),

    // text beside elements
    DOCUMENT_AS( "<a>x<b>y</b>z</a>", "<a:xz<b:y>>" ),
    DOCUMENT( "<a>text<b/></a>" ),
    DOCUMENT( "<a b='1'>x<c d='2'>y</c></a>" ),

    // namespaces are names with a prefix and the attributes that declare it
    DOCUMENT_AS( "<a xmlns='urn:x'><b/></a>", "<a,xmlns=urn\\3Ax:<b:>>" ),
    DOCUMENT( "<p:a xmlns:p='urn:x' p:b='1' b='2'><p:c/><d xmlns:q='urn:y' q:e='3'/></p:a>" ),
    DOCUMENT( "<a xmlns='urn:x'><b xmlns=''/><p:c xmlns:p='urn:x'/></a>" ),
    DOCUMENT( "<a xml:lang='en' xml:space='preserve'/>" )
};

/*-------------------------------------------------------------------------*/

/** Documents with a document type declaration */
static const SConformanceDocument DocumentTypeDocuments[] =
{
    DOCUMENT_AS( "<!DOCTYPE a><a/>", "<a:>" ),
    DOCUMENT_AS( "<?xml version='1.0'?>\n<!-- c -->\n<!DOCTYPE a >\n<a>x</a>", "<a:x>" )
};

/*-------------------------------------------------------------------------*/

/**
 *  Documents that declare entities, elements or attributes in themselves. A codec refuses them, a common measure against
 *  documents which expand or load other files, or reads them as what they hold: never without what is declared
 */
static const SConformanceDocument InternalSubsetDocuments[] =
{
    DOCUMENT_AS( "<?xml version='1.0'?>\n<!-- c -->\n<!DOCTYPE a [ ]>\n<a>x</a>", "<a:x>" ),
    DOCUMENT_AS( "<!DOCTYPE a [<!ELEMENT a (#PCDATA)><!ATTLIST a b CDATA #IMPLIED>]><a b='1'>x</a>", "<a,b=1:x>" ),
    DOCUMENT_AS( "<!DOCTYPE a [<!ENTITY e 'text'>]><a b='&e;'>&e;&e;</a>", "<a,b=text:texttext>" ),
    DOCUMENT_AS( "<!DOCTYPE a [<!ENTITY e '<b>x</b>'>]><a>&e;</a>", "<a:<b:x>>" ),
    DOCUMENT_AS( "<!DOCTYPE a [<!ENTITY e 'x'><!ENTITY f '&e;y'>]><a>&f;</a>", "<a:xy>" ),
    DOCUMENT_AS( "<!DOCTYPE a [<!ATTLIST a b CDATA 'default'>]><a/>", "<a,b=default:>" )
};

/*-------------------------------------------------------------------------*/

/** Documents in other encodings than UTF-8 */
static const SConformanceDocument EncodedDocuments[] =
{
    DOCUMENT_AS( "<?xml version='1.0' encoding='ISO-8859-1'?><a b='\xE9'>\xFC</a>", "<a,b=\\C3\\A9:\\C3\\BC>" ),
    DOCUMENT_AS( "<?xml version='1.0' encoding='US-ASCII'?><a>x</a>", "<a:x>" ),
    // UTF-16, which every XML processor has to read, with a byte order mark
    DOCUMENT_AS( "\xFF\xFE<\0a\0>\0\xE9\0\xAC\x20\x3D\xD8\x00\xDE<\0/\0a\0>\0", "<a:\\C3\\A9\\E2\\82\\AC\\F0\\9F\\98\\80>" ),
    DOCUMENT_AS( "\xFE\xFF\0<\0a\0>\0\xE9\x20\xAC\xD8\x3D\xDE\x00\0<\0/\0a\0>", "<a:\\C3\\A9\\E2\\82\\AC\\F0\\9F\\98\\80>" ),
    DOCUMENT_AS( "\xFF\xFE<\0?\0x\0m\0l\0 \0v\0e\0r\0s\0i\0o\0n\0=\0'\0" "1\0.\0" "0\0'\0 \0e\0n\0c\0o\0d\0i\0n\0g\0=\0'\0U\0T\0F\0-\0" "1\0" "6\0'\0?\0>\0<\0a\0/\0>\0", "<a:>" )
};

/*-------------------------------------------------------------------------*/

static const SConformanceDocument InvalidDocuments[] =
{
    // the document
    DOCUMENT( "" ),
    DOCUMENT( " " ),
    DOCUMENT( "text" ),
    DOCUMENT( "<!-- c -->" ),
    DOCUMENT( "<?xml version='1.0'?>" ),
    DOCUMENT( "<a/><b/>" ),
    DOCUMENT( "<a/>text" ),
    DOCUMENT( "text<a/>" ),
    DOCUMENT( "<a/>&#32;" ),
    DOCUMENT( "<a/><![CDATA[]]>" ),
    DOCUMENT( " <?xml version='1.0'?><a/>" ),
    DOCUMENT( "<a/><?xml version='1.0'?>" ),
    DOCUMENT( "<?xml?><a/>" ),
    DOCUMENT( "<?xml encoding='UTF-8'?><a/>" ),
    DOCUMENT( "<?xml version=1.0?><a/>" ),
    DOCUMENT( "<?xml version='1.0' standalone='maybe'?><a/>" ),
    DOCUMENT( "<?xml version='1.0' standalone='yes' encoding='UTF-8'?><a/>" ),
    DOCUMENT( "<?xml version='1.0' encoding='no such encoding'?><a/>" ),
    DOCUMENT( "<?xml version='1.0'><a/>" ),
    DOCUMENT( "{\"a\":1}" ),

    // tags
    DOCUMENT( "<a>" ),
    DOCUMENT( "</a>" ),
    DOCUMENT( "<a></b>" ),
    DOCUMENT( "<a></A>" ),
    DOCUMENT( "<a><b></a></b>" ),
    DOCUMENT( "<a></a></a>" ),
    DOCUMENT( "<a" ),
    DOCUMENT( "<a/" ),
    DOCUMENT( "<a / >" ),
    DOCUMENT( "< a/>" ),
    DOCUMENT( "<a></ a>" ),
    DOCUMENT( "<a></a b='1'>" ),
    DOCUMENT( "<a><></a>" ),
    DOCUMENT( "<1a/>" ),
    DOCUMENT( "<-a/>" ),
    DOCUMENT( "<.a/>" ),
    DOCUMENT( "<a&b/>" ),
    DOCUMENT( "<a\xC3\x97/>" ),
    DOCUMENT( "<a>a < b</a>" ),
    DOCUMENT( "<a><b</a>" ),

    // attributes
    DOCUMENT( "<a b/>" ),
    DOCUMENT( "<a b=/>" ),
    DOCUMENT( "<a b=1/>" ),
    DOCUMENT( "<a b='1/>" ),
    DOCUMENT( "<a b='1\"/>" ),
    DOCUMENT( "<a b='1'c='2'/>" ),
    DOCUMENT( "<a b='1' b='2'/>" ),
    DOCUMENT( "<a b='<'/>" ),
    DOCUMENT( "<a b='&'/>" ),
    DOCUMENT( "<a 1b='1'/>" ),
    DOCUMENT( "<a ='1'/>" ),
    DOCUMENT( "<a b='1',c='2'/>" ),

    // references
    DOCUMENT( "<a>&</a>" ),
    DOCUMENT( "<a>a & b</a>" ),
    DOCUMENT( "<a>&amp</a>" ),
    DOCUMENT( "<a>&;</a>" ),
    DOCUMENT( "<a>&unknown;</a>" ),
    DOCUMENT( "<a b='&unknown;'/>" ),
    DOCUMENT( "<a>&AMP;</a>" ),
    DOCUMENT( "<a>&#;</a>" ),
    DOCUMENT( "<a>&#x;</a>" ),
    DOCUMENT( "<a>&#xG;</a>" ),
    DOCUMENT( "<a>&#4A;</a>" ),
    DOCUMENT( "<a>&#X41;</a>" ),
    DOCUMENT( "<a>&#65</a>" ),
    DOCUMENT( "<a>&#0;</a>" ),
    DOCUMENT( "<a>&#1;</a>" ),
    DOCUMENT( "<a>&#x1F;</a>" ),
    DOCUMENT( "<a>&#xD800;</a>" ),
    DOCUMENT( "<a>&#xFFFE;</a>" ),
    DOCUMENT( "<a>&#xFFFF;</a>" ),
    DOCUMENT( "<a>&#x110000;</a>" ),
    DOCUMENT( "<a>&#4294967361;</a>" ),
    DOCUMENT( "<!DOCTYPE a [<!ENTITY e '&f;'><!ENTITY f '&e;'>]><a>&e;</a>" ),
    DOCUMENT( "<!DOCTYPE a [<!ENTITY e '<b>'>]><a>&e;</a>" ),

    // comments, processing instructions and CDATA sections
    DOCUMENT( "<a><!-- x</a>" ),
    DOCUMENT( "<a><!-- x -- y --></a>" ),
    DOCUMENT( "<a><!-- x ---></a>" ),
    DOCUMENT( "<a><!- x --></a>" ),
    DOCUMENT( "<a><?p</a>" ),
    DOCUMENT( "<a><? p?></a>" ),
    DOCUMENT( "<a><?xml x?></a>" ),
    DOCUMENT( "<a><![CDATA[x</a>" ),
    DOCUMENT( "<a><![cdata[x]]></a>" ),
    DOCUMENT( "<a>]]></a>" ),

    // characters XML does not allow and bytes that are not UTF-8
    DOCUMENT( "<a>\x01</a>" ),
    DOCUMENT( "<a>\x1F</a>" ),
    DOCUMENT( "<a>\f</a>" ),
    DOCUMENT( "<a>x\0y</a>" ),
    DOCUMENT( "<a/>\0" ),
    DOCUMENT( "<a b='\x01'/>" ),
    DOCUMENT( "<a><!--\x01--></a>" ),
    DOCUMENT( "<a>\xEF\xBF\xBE</a>" ),
    DOCUMENT( "<a>\xEF\xBF\xBF</a>" ),
    DOCUMENT( "<a>\xE9</a>" ),
    DOCUMENT( "<a>\x80</a>" ),
    DOCUMENT( "<a>\xFF</a>" ),
    DOCUMENT( "<a>\xC0\xAF</a>" ),
    DOCUMENT( "<a>\xE0\x80\xAF</a>" ),
    DOCUMENT( "<a>\xED\xA0\x80</a>" ),
    DOCUMENT( "<a>\xF4\x90\x80\x80</a>" ),
    DOCUMENT( "<a b='\xE9'/>" ),
    DOCUMENT( "<\xE9/>" )
};

/*-------------------------------------------------------------------------*/

/** Documents that are not valid in the encoding they are in, or declare another one */
static const SConformanceDocument InvalidEncodedDocuments[] =
{
    // UTF-16 with half a unit, half a surrogate pair and the wrong halves
    DOCUMENT( "\xFF\xFE<\0a\0/\0>\0x" ),
    DOCUMENT( "\xFF\xFE<\0a\0>\0\x3D\xD8<\0/\0a\0>\0" ),
    DOCUMENT( "\xFF\xFE<\0a\0>\0\x00\xDE\x3D\xD8<\0/\0a\0>\0" ),
    DOCUMENT( "\xFE\xFF\0<\0a\0>\xD8\x3D" ),
    DOCUMENT( "\xFF\xFE<\0a\0>\0\xFF\xFF<\0/\0a\0>\0" ),
    // bytes that are not ASCII in a document that says it is UTF-8
    DOCUMENT( "<?xml version='1.0' encoding='UTF-8'?><a>\xE9</a>" ),
    // 8 bit text that says it is UTF-16
    DOCUMENT( "\xEF\xBB\xBF<?xml version='1.0' encoding='UTF-16'?><a/>" )
};

/*-------------------------------------------------------------------------*/

/** Documents a codec may refuse or read, when it reads them the data is something it can write */
static const SConformanceDocument DocumentsLeftToTheCodec[] =
{
    // well-formed XML 1.0 that is not namespace-well-formed
    DOCUMENT( "<p:a/>" ),
    DOCUMENT( "<a p:b='1'/>" ),
    DOCUMENT( "<a:b:c/>" ),
    DOCUMENT( "<a xmlns:p='urn:x' xmlns:q='urn:x' p:b='1' q:b='2'/>" ),
    // XML 1.1
    DOCUMENT( "<?xml version='1.1'?><a/>" ),
    // an external entity is not loaded or not found
    DOCUMENT( "<!DOCTYPE a SYSTEM 'no_such_file.dtd'><a/>" ),
    DOCUMENT( "<!DOCTYPE a [<!ENTITY e SYSTEM 'no_such_file.txt'>]><a>&e;</a>" ),
    // names of the fifth edition of XML 1.0
    DOCUMENT( "<\xF0\x90\x80\x80/>" )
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
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: a valid document is refused: " << DocumentForLog( bytes, byteCount ) );
        return false;
    }
    const CORE::CString actual = CTestXmlReader::GetCanonicalForm( tree );
    if ( actual != expected )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: read as " << actual << " and not as " << expected << ": " << DocumentForLog( bytes, byteCount ) );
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
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: an invalid document is read as " << CTestXmlReader::GetCanonicalForm( tree ) << ": " << DocumentForLog( bytes, byteCount ) );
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
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: not written: " << CTestXmlReader::GetCanonicalForm( tree ) );
        return false;
    }
    const char* bytes = document.AsConstTypePtr< char >();
    if ( !CTestXmlReader::GetCanonicalForm( bytes, document.GetDataSize(), written ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: an invalid document is written, " << written << ": " << DocumentForLog( bytes, document.GetDataSize() ) );
        return false;
    }

    // the codec takes what it writes
    CORE::CDataNode again;
    if ( !ReadWithCodec( codec, bytes, document.GetDataSize(), again ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: the codec refuses what it wrote: " << DocumentForLog( bytes, document.GetDataSize() ) );
        return false;
    }
    const CORE::CString readAgain = CTestXmlReader::GetCanonicalForm( again );
    if ( readAgain != written )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: written as " << written << ", read back as " << readAgain );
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
    const CORE::CString expected = CTestXmlReader::GetCanonicalForm( tree );
    if ( written != expected )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: written as " << written << " and not as " << expected );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether the codec writes the tree as a strictly valid document and gives the same tree for it. The names in the document can differ */
static bool
ComesBack( const TConformanceCodecPtr& codec, const CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CDynamicBuffer document;
    if ( !WriteWithCodec( codec, tree, document ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: not written: " << CTestXmlReader::GetCanonicalForm( tree ) );
        return false;
    }
    const char* bytes = document.AsConstTypePtr< char >();
    CORE::CString written;
    if ( !CTestXmlReader::GetCanonicalForm( bytes, document.GetDataSize(), written ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: an invalid document is written, " << written << ": " << DocumentForLog( bytes, document.GetDataSize() ) );
        return false;
    }
    return ReadsAs( codec, bytes, document.GetDataSize(), CTestXmlReader::GetCanonicalForm( tree ) );
}

/*-------------------------------------------------------------------------*/

/** An element in an element, 'depth' deep */
static CORE::CString
NestedElements( UInt32 depth )
{GUCEF_TRACE;

    CORE::CString text;
    char* chars = text.Reserve( 7*depth+1, (Int32) ( 7*depth ) );
    for ( UInt32 i=0; i<depth; ++i )
    {
        memcpy( chars+3*i, "<a>", 3 );
        memcpy( chars+3*depth+4*i, "</a>", 4 );
    }
    chars[ 7*depth ] = '\0';
    return text;
}

/*-------------------------------------------------------------------------*/

static void
PerformXmlReadConformanceTests( const TConformanceCodecPtr& codec )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "XML conformance: the reader that judges the codecs agrees with the fixed data" )
        try
        {
            CORE::CString canonical;
            for ( UInt32 i=0; i<COUNT_OF( ValidDocuments ); ++i )
            {
                const SConformanceDocument& document = ValidDocuments[ i ];
                ASSERT_TRUE( CTestXmlReader::GetCanonicalForm( document.bytes, document.byteCount, canonical ) );
                ASSERT_TRUE( GUCEF_NULL == document.expected || canonical == document.expected );
            }
            for ( UInt32 i=0; i<COUNT_OF( InvalidDocuments ); ++i )
            {
                ASSERT_FALSE( CTestXmlReader::GetCanonicalForm( InvalidDocuments[ i ].bytes, InvalidDocuments[ i ].byteCount, canonical ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML conformance: well-formed documents are read as the data they hold" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( ValidDocuments ); ++i )
            {
                const SConformanceDocument& document = ValidDocuments[ i ];
                CORE::CString expected;
                ASSERT_TRUE( CTestXmlReader::GetCanonicalForm( document.bytes, document.byteCount, expected ) );
                ASSERT_TRUE( ReadsAs( codec, document.bytes, document.byteCount, expected ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML conformance: documents with a document type declaration are read as the data they hold" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( DocumentTypeDocuments ); ++i )
            {
                ASSERT_TRUE( ReadsAs( codec, DocumentTypeDocuments[ i ].bytes, DocumentTypeDocuments[ i ].byteCount, DocumentTypeDocuments[ i ].expected ) );
            }
            for ( UInt32 i=0; i<COUNT_OF( InternalSubsetDocuments ); ++i )
            {
                const SConformanceDocument& document = InternalSubsetDocuments[ i ];
                CORE::CDataNode tree;
                if ( ReadWithCodec( codec, document.bytes, document.byteCount, tree ) )
                {
                    ASSERT_TRUE( ReadsAs( codec, document.bytes, document.byteCount, document.expected ) );
                }
                else
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: a document with declarations in itself is refused: " << DocumentForLog( document.bytes, document.byteCount ) );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML conformance: documents in other encodings are read as the data they hold" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( EncodedDocuments ); ++i )
            {
                ASSERT_TRUE( ReadsAs( codec, EncodedDocuments[ i ].bytes, EncodedDocuments[ i ].byteCount, EncodedDocuments[ i ].expected ) );
            }
            for ( UInt32 i=0; i<COUNT_OF( InvalidEncodedDocuments ); ++i )
            {
                ASSERT_TRUE( IsRefused( codec, InvalidEncodedDocuments[ i ].bytes, InvalidEncodedDocuments[ i ].byteCount ) );
            }

            // longer than what a codec reads at a time, with sequences of 1 to 4 bytes at every offset
            CORE::CString text;
            CORE::CDynamicBuffer utf16;
            utf16.Append( "\xFF\xFE<\0a\0>\0", 8 );
            for ( UInt32 i=0; i<5000; ++i )
            {
                text += "x\xC3\xA9\xE2\x82\xAC\xF0\x9F\x98\x80";
                utf16.Append( "x\0\xE9\0\xAC\x20\x3D\xD8\x00\xDE", 10 );
            }
            utf16.Append( "<\0/\0a\0>\0", 8 );
            ASSERT_TRUE( ReadsAs( codec, utf16.AsConstTypePtr< char >(), utf16.GetDataSize(), "<a:" + CanonicalText( text ) + ">" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML conformance: documents that are not well-formed are refused" )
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

    GUCEF_TESTFW_TESTCASE( "XML conformance: every document cut short is refused" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( ValidDocuments ); ++i )
            {
                // the root element ends at the last '>', unless a comment or a processing instruction follows it
                const SConformanceDocument& document = ValidDocuments[ i ];
                UInt32 end = document.byteCount;
                while ( end > 0 && '>' != document.bytes[ end-1 ] )
                    --end;
                if ( end < 2 || '-' == document.bytes[ end-2 ] || '?' == document.bytes[ end-2 ] )
                    continue;
                for ( UInt32 size=0; size<end; ++size )
                {
                    ASSERT_TRUE( IsRefused( codec, document.bytes, size ) );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML conformance: a document that is refused leaves the codec able to read the next one" )
        try
        {
            CORE::CDataNode tree;
            ASSERT_FALSE( ReadWithCodec( codec, "<a><b>x", 7, tree ) );
            ASSERT_TRUE( ReadsAs( codec, "<a/>", 4, "<a:>" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML conformance: what the standard leaves to the codec is refused or read as data that can be written" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( DocumentsLeftToTheCodec ); ++i )
            {
                const SConformanceDocument& document = DocumentsLeftToTheCodec[ i ];
                CORE::CDataNode tree;
                if ( ReadWithCodec( codec, document.bytes, document.byteCount, tree ) )
                {
                    ASSERT_TRUE( ComesBack( codec, tree ) );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: read as " << CTestXmlReader::GetCanonicalForm( tree ) << ": " << DocumentForLog( document.bytes, document.byteCount ) );
                }
                else
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: refused, as the standard allows: " << DocumentForLog( document.bytes, document.byteCount ) );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML conformance: deep nesting is read and written, without bound it is refused or read but never fatal" )
        try
        {
            const CORE::CString nested = NestedElements( 500 );
            CORE::CString expected;
            ASSERT_TRUE( CTestXmlReader::GetCanonicalForm( nested.C_String(), 3500, expected ) );
            ASSERT_TRUE( ReadsAs( codec, nested.C_String(), 3500, expected ) );
            CORE::CDataNode tree;
            ASSERT_TRUE( ReadWithCodec( codec, nested.C_String(), 3500, tree ) );
            ASSERT_TRUE( RoundTrips( codec, tree ) );

            const CORE::CString endless = NestedElements( 1000000 );
            const bool isRead = ReadWithCodec( codec, endless.C_String(), 7000000, tree );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "XML conformance: 1000000 nested elements are " << ( isRead ? "read" : "refused" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML conformance: a small document that expands to gigabytes with its entities is refused" )
        try
        {
            CORE::CString document = "<!DOCTYPE a [<!ENTITY e0 'xxxxxxxxxxxxxxxxxxxx'>";
            for ( UInt32 i=1; i<=9; ++i )
            {
                const CORE::CString reference = CORE::CString( "&e" ) + CORE::ToString( i-1 ) + ";";
                document += CORE::CString( "<!ENTITY e" ) + CORE::ToString( i ) + " '";
                for ( UInt32 n=0; n<10; ++n )
                    document += reference;
                document += "'>";
            }
            const CORE::CString inText = document + "]><a>&e9;</a>";
            ASSERT_TRUE( IsRefused( codec, inText.C_String(), inText.ByteSize()-1 ) );
            const CORE::CString inAttribute = document + "]><a b='&e9;'/>";
            ASSERT_TRUE( IsRefused( codec, inAttribute.C_String(), inAttribute.ByteSize()-1 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformXmlWriteConformanceTests( const TConformanceCodecPtr& codec )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "XML conformance: what is read is written as a well-formed document with the same data" )
        try
        {
            for ( UInt32 i=0; i<COUNT_OF( ValidDocuments ); ++i )
            {
                CORE::CDataNode tree;
                ASSERT_TRUE( ReadWithCodec( codec, ValidDocuments[ i ].bytes, ValidDocuments[ i ].byteCount, tree ) );
                ASSERT_TRUE( RoundTrips( codec, tree ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML conformance: every character XML has is written well-formed, in values and in attributes" )
        try
        {
            char ascii[ 0x7F-0x20+1 ];
            for ( UInt32 i=0; i<sizeof( ascii ); ++i )
                ascii[ i ] = (char) ( 0x20+i );
            const CORE::CString text = CORE::CString( "x\t\r\n" ) + CORE::CString( ascii, (UInt32) sizeof( ascii ) ) +
                                       "]]> <![CDATA[ &amp; \xC2\x80 \xC2\x85 \xC3\xA9 \xE2\x80\xA8 \xE2\x82\xAC \xEF\xBF\xBD \xF0\x9F\x98\x80 \xF4\x8F\xBF\xBF";
            CORE::CDataNode tree( "root" );
            ASSERT_TRUE( tree.SetAttribute( "attribute", text ) );
            tree.AddChild( "leaf" )->SetValue( CORE::CVariant( text ) );
            CORE::CDataNode* both = tree.AddChild( "both" );
            both->SetValue( CORE::CVariant( text ) );
            both->SetAttribute( "attribute", text );
            ASSERT_TRUE( RoundTrips( codec, tree ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML conformance: characters XML does not have and bytes that are not UTF-8 are not passed on into the document" )
        try
        {
            static const char* const texts[] = { "\x01", "a\x1Fz", "\x0B\x0C", "\xEF\xBF\xBE", "a\xEF\xBF\xBFz", "caf\xE9", "\x80", "a\xFFz",
                                                 "\xC0\xAF", "\xE0\x80\xAF", "\xED\xA0\x80", "\xF4\x90\x80\x80", "x\xE2\x82", "\xF0\x9F\x98" };
            for ( UInt32 i=0; i<COUNT_OF( texts ); ++i )
            {
                CORE::CString written;
                CORE::CDataNode tree( "root" );
                ASSERT_TRUE( tree.SetAttribute( "attribute", texts[ i ] ) );
                ASSERT_TRUE( WritesValidDocument( codec, tree, written ) );
                ASSERT_TRUE( written.HasSubstr( "\\EF\\BF\\BD" ) >= 0 );

                CORE::CDataNode leaf( "leaf" );
                leaf.SetValue( CORE::CVariant( texts[ i ] ) );
                ASSERT_TRUE( WritesValidDocument( codec, leaf, written ) );
                ASSERT_TRUE( written.HasSubstr( "\\EF\\BF\\BD" ) >= 0 );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML conformance: names XML does not allow are written well-formed and come back as they were" )
        try
        {
            static const char* const names[] = { "a b", "0", "1st", "-a", ".", "a/b", "a&b", "<a>", "a\"b", "a'b", "a=b", "a\nb", "a\tb", "$", "a[0]", "\xC2\xA0", "\xC3\x97",
                                                 "\xF0\x9F\x98\x80", "a::b", ":", "a:b", "_x0020_", "a_x0020_b", "_x", "_x00e9_", "_x0041_", "_x005F_", "_x_x0020_", "a:0", "a:b:c", "a_", "_", "xml", "Xmlns", "\xC3\xA9", "a.b-c_d" };
            for ( UInt32 i=0; i<COUNT_OF( names ); ++i )
            {
                CORE::CDataNode leaf( names[ i ] );
                ASSERT_TRUE( ComesBack( codec, leaf ) );

                CORE::CDataNode value( names[ i ] );
                value.SetValue( CORE::CVariant( "value" ) );
                ASSERT_TRUE( ComesBack( codec, value ) );

                CORE::CDataNode tree( names[ i ] );
                ASSERT_TRUE( tree.SetAttribute( names[ i ], "value" ) );
                tree.AddChild( names[ i ] )->AddChild( "leaf" );
                ASSERT_TRUE( ComesBack( codec, tree ) );
            }

            // names of characters that cannot be written
            CORE::CString written;
            CORE::CDataNode tree( "a\xE9" );
            tree.SetAttribute( "\x01", "value" );
            tree.AddChild( "\xEF\xBF\xBF" );
            CORE::CDynamicBuffer document;
            ASSERT_TRUE( WriteWithCodec( codec, tree, document ) );
            ASSERT_TRUE( CTestXmlReader::GetCanonicalForm( document.AsConstTypePtr< char >(), document.GetDataSize(), written ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML conformance: every shape of tree is written well-formed" )
        try
        {
            CORE::CString written;

            // nodes without a name, and lists
            CORE::CDataNode unnamed;
            ASSERT_TRUE( WritesValidDocument( codec, unnamed, written ) );
            unnamed.SetAttribute( "", "value" );
            unnamed.AddChild( "" )->SetValue( CORE::CVariant( "value" ) );
            CORE::CDataNode* list = unnamed.AddChild( "list", GUCEF_DATATYPE_ARRAY );
            list->AddValueAsChild( CORE::CVariant( 1 ) );
            list->AddValueAsChild( CORE::CVariant( 1.5 ) );
            list->AddValueAsChild( CORE::CVariant( true ) );
            list->AddValueAsChild( CORE::CVariant( "text" ) );
            list->AddChild( "", GUCEF_DATATYPE_ARRAY );
            list->AddChild( "", GUCEF_DATATYPE_OBJECT )->SetAttribute( "one", 1 );
            ASSERT_TRUE( WritesValidDocument( codec, unnamed, written ) );
            ASSERT_TRUE( written.HasSubstr( "text" ) >= 0 );

            // a node with attributes, a value and children
            CORE::CDataNode mixed( "root" );
            mixed.SetAttribute( "a", "" );
            mixed.SetAttribute( "b", 5 );
            mixed.SetValue( CORE::CVariant( "value" ) );
            CORE::CDataNode* child = mixed.AddChild( "child" );
            child->SetValue( CORE::CVariant( "value" ) );
            child->AddChild( "grandchild" )->SetValue( CORE::CVariant( "" ) );
            mixed.AddChild( "child" );
            ASSERT_TRUE( RoundTrips( codec, mixed ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformXmlCodecConformanceTests( const TConformanceCodecPtr& codec )
{GUCEF_TRACE;

    PerformXmlReadConformanceTests( codec );
    PerformXmlWriteConformanceTests( codec );
}

/*-------------------------------------------------------------------------*/

