/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestXmlDStoreCodec.h"

#include <string.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------*/

// the group the plugin is loaded in by these tests, its own so unloading it touches nothing else
static const char* XmlPluginGroup = "xmldstore_tests";
static bool g_loadedXmlPluginHere = false;

static bool
GetXmlCodec( CORE::CDStoreCodecRegistry::TDStoreCodecPtr& xmlCodec )
{GUCEF_TRACE;

    // Normally this would be managed via config however to keep the test self contained we do it programmatically
    CORE::CCoreGlobal* coreGlobal = CORE::CCoreGlobal::Instance();
    if ( coreGlobal->GetDStoreCodecRegistry().TryLookup( "xml", xmlCodec, false ) )
        return true;

    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML";
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML";
    CORE::CString secondPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML_d";
    #endif

    CORE::CPluginControl& pluginControl = coreGlobal->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, XmlPluginGroup, true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, XmlPluginGroup, true );

    g_loadedXmlPluginHere = coreGlobal->GetDStoreCodecRegistry().TryLookup( "xml", xmlCodec, false );
    return g_loadedXmlPluginHere;
}

/*-------------------------------------------------------------------------*/

static bool
BufferContains( const CORE::CDynamicBuffer& buffer, const char* needle )
{GUCEF_TRACE;

    // Byte based search on purpose: the test is about the exact bytes being written
    const char* data = buffer.AsConstTypePtr< char >();
    UInt32 dataSize = buffer.GetDataSize();
    UInt32 needleSize = (UInt32) strlen( needle );
    if ( GUCEF_NULL == data || needleSize > dataSize )
        return false;
    for ( UInt32 i=0; i<=dataSize-needleSize; ++i )
    {
        if ( 0 == memcmp( data+i, needle, needleSize ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** A copy of the value in the given byte order, types without a byte order are not changed */
static CORE::CVariant
InByteOrder( const CORE::CVariant& value, bool bigEndian )
{GUCEF_TRACE;

    CORE::CVariant copy( value );
    if ( bigEndian )
        copy.ToBigEndian();
    else
        copy.ToLittleEndian();
    return copy;
}

/*-------------------------------------------------------------------------*/

/** A variant of one of the types that are set from raw data */
static CORE::CVariant
RawVariant( const void* data, UInt32 size, UInt8 typeId )
{GUCEF_TRACE;

    CORE::CVariant value;
    ASSERT_TRUE( value.Set( data, size, typeId ) );
    return value;
}

/*-------------------------------------------------------------------------*/

/**
 *  Writes the value as an attribute of a node with a short name and checks the text of the attribute.
 *  The name is short so that nothing written before the value has made room for it
 */
static void
ExpectXmlAttribute( CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec, const CORE::CVariant& value, const CORE::CString& expected )
{GUCEF_TRACE;

    CORE::CDataNode sourceNode( "n" );
    ASSERT_TRUE( sourceNode.SetAttribute( "v", value ) );

    CORE::CDynamicBuffer xmlData;
    CORE::CDynamicBufferAccess xmlDataAccess( xmlData );
    ASSERT_TRUE( codec->StoreDataTree( &sourceNode, &xmlDataAccess ) );

    const CORE::CString needle = CORE::CString( "<n v=\"" ) + expected + "\" />";
    if ( !BufferContains( xmlData, needle.C_String() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "XmlVariantType: type id " << (int) value.GetTypeId() << " (" << value.GetTypeName() << ") is not written as " << needle << ": " << CORE::CString( static_cast< const char* >( xmlData.GetConstBufferPtr() ), xmlData.GetDataSize() ) );
    }
    ASSERT_TRUE( BufferContains( xmlData, needle.C_String() ) );
}

/*-------------------------------------------------------------------------*/

static void
ExpectXmlAttributeInBothOrders( CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec, const CORE::CVariant& value, const CORE::CString& expected )
{GUCEF_TRACE;

    ExpectXmlAttribute( codec, InByteOrder( value, false ), expected );
    ExpectXmlAttribute( codec, InByteOrder( value, true ), expected );
}

/*-------------------------------------------------------------------------*/

void
PerformXmlDStoreCodecTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING XML DStore Codec TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "XmlDStoreCodec" );

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr xmlCodec;
    if ( !GetXmlCodec( xmlCodec ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "XML DStore Codec TESTS skipped: the xml codec plugin is not available" );
        return;
    }

    // the writer writes UTF-8 as it is: escaping the raw byte 0xBB as "&#187;" would corrupt UTF-8 multi-byte
    // sequences such as "û" (C3 BB). The document is declared as UTF-8, not ISO-8859-1
    GUCEF_TESTFW_TESTCASE( "Test: UTF-8 text is written as-is and round trips" )
        try
        {
            // "Café û »" in UTF-8
            const CORE::CString utf8Value( "Caf\xC3\xA9 \xC3\xBB \xC2\xBB" );

            CORE::CDataNode sourceNode( "TestNode" );
            ASSERT_TRUE( sourceNode.SetAttribute( "text", utf8Value ) );

            CORE::CDynamicBuffer xmlData;
            CORE::CDynamicBufferAccess xmlDataAccess( xmlData );
            ASSERT_TRUE( xmlCodec->StoreDataTree( &sourceNode, &xmlDataAccess ) );

            ASSERT_TRUE( BufferContains( xmlData, "encoding=\"UTF-8\"" ) );
            ASSERT_TRUE( BufferContains( xmlData, "Caf\xC3\xA9 \xC3\xBB \xC2\xBB" ) );
            ASSERT_FALSE( BufferContains( xmlData, "&#187;" ) );

            xmlDataAccess.Setpos( 0 );
            CORE::CDataNode roundTripRoot;
            ASSERT_TRUE( xmlCodec->BuildDataTree( &roundTripRoot, &xmlDataAccess ) );
            const CORE::CDataNode* roundTripNode = roundTripRoot.Find( "TestNode" );
            ASSERT_TRUE( GUCEF_NULL != roundTripNode );
            if ( GUCEF_NULL != roundTripNode )
                ASSERT_TRUE( roundTripNode->GetAttributeValue( "text" ).AsString() == utf8Value );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: XML special characters are escaped and round trip" )
        try
        {
            const CORE::CString specialValue( "a<b>c&d'e\"f" );

            CORE::CDataNode sourceNode( "TestNode" );
            ASSERT_TRUE( sourceNode.SetAttribute( "text", specialValue ) );

            CORE::CDynamicBuffer xmlData;
            CORE::CDynamicBufferAccess xmlDataAccess( xmlData );
            ASSERT_TRUE( xmlCodec->StoreDataTree( &sourceNode, &xmlDataAccess ) );

            ASSERT_TRUE( BufferContains( xmlData, "a&lt;b&gt;c&amp;d&apos;e&quot;f" ) );

            xmlDataAccess.Setpos( 0 );
            CORE::CDataNode roundTripRoot;
            ASSERT_TRUE( xmlCodec->BuildDataTree( &roundTripRoot, &xmlDataAccess ) );
            const CORE::CDataNode* roundTripNode = roundTripRoot.Find( "TestNode" );
            ASSERT_TRUE( GUCEF_NULL != roundTripNode );
            if ( GUCEF_NULL != roundTripNode )
                ASSERT_TRUE( roundTripNode->GetAttributeValue( "text" ).AsString() == specialValue );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The text of a value is kept as written, white space included" )
        try
        {
            const char* values[] = { "two  spaces", " leading", "trailing ", " ", "   ", "\t", "\n", "\r\n", "\n\n",
                                     "lines\nof  text\n", "\n  indented\n    more  ", "\tcolumn\t", "a ]]> b ",
                                     "\nx\n", "\n  x", "x\n  ", " \r\n x \r\n ", "\n\nfirst\nsecond\n" };
            const UInt32 valueCount = (UInt32) ( sizeof( values ) / sizeof( values[ 0 ] ) );

            for ( UInt32 withChild=0; withChild<2; ++withChild )
            {
                for ( UInt32 i=0; i<valueCount; ++i )
                {
                    CORE::CDataNode sourceNode( "TestNode" );
                    CORE::CDataNode* item = sourceNode.AddChild( "item" );
                    item->SetValue( CORE::CVariant( CORE::CString( values[ i ] ) ) );
                    if ( 1 == withChild )
                        ASSERT_TRUE( GUCEF_NULL != item->AddChild( "child" ) );

                    CORE::CDynamicBuffer xmlData;
                    CORE::CDynamicBufferAccess xmlDataAccess( xmlData );
                    ASSERT_TRUE( xmlCodec->StoreDataTree( &sourceNode, &xmlDataAccess ) );

                    xmlDataAccess.Setpos( 0 );
                    CORE::CDataNode roundTripRoot;
                    ASSERT_TRUE( xmlCodec->BuildDataTree( &roundTripRoot, &xmlDataAccess ) );
                    const CORE::CDataNode* node = roundTripRoot.Find( "TestNode" );
                    ASSERT_TRUE( GUCEF_NULL != node );
                    if ( GUCEF_NULL == node )
                        continue;
                    ASSERT_TRUE( node->GetValue().AsString().IsNULLOrEmpty() );
                    const CORE::CDataNode* readItem = node->FindChild( "item" );
                    ASSERT_TRUE( GUCEF_NULL != readItem );
                    if ( GUCEF_NULL != readItem )
                        ASSERT_TRUE( readItem->GetValue().AsString() == CORE::CString( values[ i ] ) );
                }
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Indentation between elements is not text, the rest of a document is read as written" )
        try
        {
            const CORE::CString document(
                "<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\r\n"
                "<root>\r\n"
                "    <leaf>  two  spaces\r\n  and lines </leaf>\r\n"
                "    <empty>\r\n    </empty>\r\n"
                "    <blank>   </blank>\r\n"
                "    <mixed>\r\n        some  text\r\n        <child/>\r\n    </mixed>\r\n"
                "    <split>a <!-- note --> b<child/> c</split>\r\n"
                "    <cdata><![CDATA[\r\n  <x>  ]]></cdata>\r\n"
                "    <number>\r\n        5\r\n    </number>\r\n"
                "    <word>\n\ttrue  story\n</word>\n"
                "    <padded> x </padded>\r\n"
                "    <opening>\r\n        y </opening>\r\n"
                "    <closing> z\r\n    </closing>\r\n"
                "    <wrapped>\r\n        <![CDATA[a\r\nb]]>\r\n    </wrapped>\r\n"
                "    <block>\r\n  one\r\n  two\r\n</block>\r\n"
                "    <elements> <child/> <child/> </elements>\r\n"
                "</root>\r\n" );

            CORE::CDynamicBuffer xmlData;
            xmlData.CopyFrom( document.ByteSize(), document.C_String() );
            xmlData.SetDataSize( document.ByteSize()-1 );
            CORE::CDynamicBufferAccess xmlDataAccess( xmlData );
            CORE::CDataNode tree;
            ASSERT_TRUE( xmlCodec->BuildDataTree( &tree, &xmlDataAccess ) );

            const CORE::CDataNode* root = tree.Find( "root" );
            ASSERT_TRUE( GUCEF_NULL != root );
            if ( GUCEF_NULL != root )
            {
                const char* expected[][ 2 ] = { { "leaf", "  two  spaces\n  and lines " },
                                                { "empty", "" },
                                                { "blank", "   " },
                                                { "mixed", "some  text" },
                                                { "split", "a  b c" },
                                                { "cdata", "\n  <x>  " },
                                                { "number", "5" },
                                                { "word", "true  story" },
                                                { "padded", " x " },
                                                { "opening", "y " },
                                                { "closing", " z" },
                                                { "wrapped", "a\nb" },
                                                { "block", "\n  one\n  two\n" },
                                                { "elements", "" } };
                ASSERT_TRUE( root->GetValue().AsString().IsNULLOrEmpty() );
                for ( UInt32 i=0; i<sizeof( expected ) / sizeof( expected[ 0 ] ); ++i )
                {
                    const CORE::CDataNode* node = root->FindChild( expected[ i ][ 0 ] );
                    ASSERT_TRUE( GUCEF_NULL != node );
                    if ( GUCEF_NULL != node )
                        ASSERT_TRUE( node->GetValue().AsString() == CORE::CString( expected[ i ][ 1 ] ) );
                }
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // XML 1.0 has no way to write these, not as a character reference either
    GUCEF_TESTFW_TESTCASE( "Test: Control characters XML cannot carry are replaced and the document stays readable" )
        try
        {
            const CORE::CString given( "a\x01" "b\x1F" "c\x0C" "d" );
            const CORE::CString expected( "a\xEF\xBF\xBD" "b\xEF\xBF\xBD" "c\xEF\xBF\xBD" "d" );

            CORE::CDataNode sourceNode( "TestNode" );
            ASSERT_TRUE( sourceNode.SetAttribute( "text", given ) );
            CORE::CDataNode* child = sourceNode.AddChild( "child" );
            child->SetValue( CORE::CVariant( given ) );

            CORE::CDynamicBuffer xmlData;
            CORE::CDynamicBufferAccess xmlDataAccess( xmlData );
            ASSERT_TRUE( xmlCodec->StoreDataTree( &sourceNode, &xmlDataAccess ) );

            xmlDataAccess.Setpos( 0 );
            CORE::CDataNode roundTripRoot;
            ASSERT_TRUE( xmlCodec->BuildDataTree( &roundTripRoot, &xmlDataAccess ) );
            const CORE::CDataNode* roundTripNode = roundTripRoot.Find( "TestNode" );
            ASSERT_TRUE( GUCEF_NULL != roundTripNode );
            if ( GUCEF_NULL != roundTripNode )
            {
                ASSERT_TRUE( roundTripNode->GetAttributeValue( "text" ).AsString() == expected );
                const CORE::CDataNode* roundTripChild = roundTripNode->FindChild( "child" );
                ASSERT_TRUE( GUCEF_NULL != roundTripChild );
                if ( GUCEF_NULL != roundTripChild )
                    ASSERT_TRUE( roundTripChild->GetValue().AsString() == expected );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // An XML reader turns line breaks and tabs in attribute values into spaces unless they are character references
    GUCEF_TESTFW_TESTCASE( "Test: Line breaks and tabs in attribute values are written as character references and round trip" )
        try
        {
            const CORE::CString multiLine( "first\nsecond\r\nthird\tcolumn" );

            CORE::CDataNode sourceNode( "TestNode" );
            ASSERT_TRUE( sourceNode.SetAttribute( "text", multiLine ) );

            CORE::CDynamicBuffer xmlData;
            CORE::CDynamicBufferAccess xmlDataAccess( xmlData );
            ASSERT_TRUE( xmlCodec->StoreDataTree( &sourceNode, &xmlDataAccess ) );

            ASSERT_TRUE( BufferContains( xmlData, "first&#10;second&#13;&#10;third&#9;column" ) );

            xmlDataAccess.Setpos( 0 );
            CORE::CDataNode roundTripRoot;
            ASSERT_TRUE( xmlCodec->BuildDataTree( &roundTripRoot, &xmlDataAccess ) );
            const CORE::CDataNode* roundTripNode = roundTripRoot.Find( "TestNode" );
            ASSERT_TRUE( GUCEF_NULL != roundTripNode );
            if ( GUCEF_NULL != roundTripNode )
                ASSERT_TRUE( roundTripNode->GetAttributeValue( "text" ).AsString() == multiLine );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Every variant type is written as its value" )
        try
        {
            ExpectXmlAttribute( xmlCodec, CORE::CVariant( (Int8) -5 ), "-5" );
            ExpectXmlAttribute( xmlCodec, CORE::CVariant( (UInt8) 200 ), "200" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( (Int16) -300 ), "-300" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( (UInt16) 65000 ), "65000" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( (Int32) -100000 ), "-100000" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( (UInt32) 4000000000U ), "4000000000" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( (Int64) -5000000000LL ), "-5000000000" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( (UInt64) 18446744073709551615ULL ), "18446744073709551615" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( (Float32) 1.5f ), "1.5" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( (Float64) -2.25 ), "-2.25" );
            ExpectXmlAttribute( xmlCodec, CORE::CVariant( true ), "1" );

            const Int32 days = 19000;
            ExpectXmlAttributeInBothOrders( xmlCodec, RawVariant( &days, sizeof( days ), GUCEF_DATATYPE_LE_DATE_IN_DAYS_SINCE_UNIX_EPOCH ), "2022-01-08" );
            const Int64 micros = 1700000000123456LL;
            ExpectXmlAttributeInBothOrders( xmlCodec, RawVariant( &micros, sizeof( micros ), GUCEF_DATATYPE_LE_TIMESTAMP_IN_MICROS_SINCE_UNIX_EPOCH ), "2023-11-14T22:13:20.123456Z" );
            const Int64 ticks = 1700000000123LL;
            ExpectXmlAttributeInBothOrders( xmlCodec, RawVariant( &ticks, sizeof( ticks ), GUCEF_DATATYPE_LE_TIMESTAMP_IN_SECS_SINCE_UNIX_EPOCH ), "1700000000123" );
            ExpectXmlAttributeInBothOrders( xmlCodec, RawVariant( &ticks, sizeof( ticks ), GUCEF_DATATYPE_LE_TIMESTAMP_IN_MS_SINCE_UNIX_EPOCH ), "1700000000123" );
            ExpectXmlAttributeInBothOrders( xmlCodec, RawVariant( &ticks, sizeof( ticks ), GUCEF_DATATYPE_LE_TIMESTAMP_IN_NANOS_SINCE_UNIX_EPOCH ), "1700000000123" );

            ExpectXmlAttribute( xmlCodec, CORE::CVariant( CORE::CAsciiString( "a<b" ) ), "a&lt;b" );
            // text need not be null terminated
            ExpectXmlAttribute( xmlCodec, RawVariant( "abcdef", 3, GUCEF_DATATYPE_UTF8_STRING ), "abc" );
            ExpectXmlAttribute( xmlCodec, RawVariant( GUCEF_NULL, 0, GUCEF_DATATYPE_UTF8_STRING ), "" );
            ExpectXmlAttribute( xmlCodec, RawVariant( "2026-01-02", 11, GUCEF_DATATYPE_DATETIME_ISO8601_UTF8_STRING ), "2026-01-02" );
            ExpectXmlAttribute( xmlCodec, RawVariant( "true", 5, GUCEF_DATATYPE_BOOLEAN_UTF8_STRING ), "true" );

            const UInt16 utf16[] = { 'h', 0x00E9, 0xD83D, 0xDE00, 0 };
            const UInt32 utf32[] = { 'h', 0x00E9, 0x1F600, 0 };
            ExpectXmlAttributeInBothOrders( xmlCodec, RawVariant( utf16, sizeof( utf16 ), GUCEF_DATATYPE_UTF16_STRING ), "h\xC3\xA9\xF0\x9F\x98\x80" );
            ExpectXmlAttributeInBothOrders( xmlCodec, RawVariant( utf32, sizeof( utf32 ), GUCEF_DATATYPE_UTF32_STRING ), "h\xC3\xA9\xF0\x9F\x98\x80" );

            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( CORE::TInt32Fraction( -1, 3 ) ), "-1/3" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( CORE::TUInt32Fraction( 4000000000U, 3 ) ), "4000000000/3" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( CORE::TInt64Fraction( -9007199254740993LL, 7 ) ), "-9007199254740993/7" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( CORE::TUInt64Fraction( 18446744073709551615ULL, 7 ) ), "18446744073709551615/7" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( CORE::TInt64Int32Fraction( -9007199254740993LL, 5 ) ), "-9007199254740993/5" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( CORE::TUInt64UInt32Fraction( 9007199254740993ULL, 5 ) ), "9007199254740993/5" );
            ExpectXmlAttributeInBothOrders( xmlCodec, CORE::CVariant( CORE::CDecimal::Parse( "-12.50" ) ), "-12.50" );

            UInt8 bytes[ 256 ];
            for ( int i = 0; i < 256; ++i )
                bytes[ i ] = (UInt8) ( 255 - i );
            ExpectXmlAttribute( xmlCodec, RawVariant( bytes, sizeof( bytes ), GUCEF_DATATYPE_BINARY_BLOB ), CORE::Base64Encode( bytes, sizeof( bytes ) ) );
            ExpectXmlAttribute( xmlCodec, RawVariant( bytes, 4, GUCEF_DATATYPE_BINARY_BLOB ), CORE::Base64Encode( bytes, 4 ) );
            ExpectXmlAttribute( xmlCodec, RawVariant( bytes, GUCEF_VARIANT_BSOB_SIZE, GUCEF_DATATYPE_BINARY_BSOB ), CORE::Base64Encode( bytes, GUCEF_VARIANT_BSOB_SIZE ) );

            int something = 0;
            void* address = &something;
            ExpectXmlAttribute( xmlCodec, CORE::CVariant( address ), "" );
            ExpectXmlAttribute( xmlCodec, RawVariant( &address, sizeof( address ), GUCEF_DATATYPE_CONST_DATA_MEMORY_ADDRESS ), "" );
            ExpectXmlAttribute( xmlCodec, RawVariant( &address, sizeof( address ), GUCEF_DATATYPE_FUNCTION_MEMORY_ADDRESS ), "" );
            ExpectXmlAttribute( xmlCodec, RawVariant( GUCEF_NULL, 0, GUCEF_DATATYPE_NULL ), "" );
            ExpectXmlAttribute( xmlCodec, RawVariant( GUCEF_NULL, 0, GUCEF_DATATYPE_NIL ), "" );
            ExpectXmlAttribute( xmlCodec, RawVariant( GUCEF_NULL, 0, GUCEF_DATATYPE_VOID ), "" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Floating point values keep their value" )
        try
        {
            const Float64 values[ 4 ] = { 1e-07, 0.1, 1.7976931348623157e308, -123456789.012345678 };
            for ( int i = 0; i < 4; ++i )
            {
                CORE::CDataNode sourceNode( "n" );
                ASSERT_TRUE( sourceNode.SetAttribute( "d", CORE::CVariant( values[ i ] ) ) );
                ASSERT_TRUE( sourceNode.SetAttribute( "f", CORE::CVariant( (Float32) 1e-07f ) ) );
                CORE::CDynamicBuffer xmlData;
                CORE::CDynamicBufferAccess xmlDataAccess( xmlData );
                ASSERT_TRUE( xmlCodec->StoreDataTree( &sourceNode, &xmlDataAccess ) );

                xmlDataAccess.Setpos( 0 );
                CORE::CDataNode roundTripRoot;
                ASSERT_TRUE( xmlCodec->BuildDataTree( &roundTripRoot, &xmlDataAccess ) );
                const CORE::CDataNode* node = roundTripRoot.Find( "n" );
                ASSERT_TRUE( GUCEF_NULL != node );
                if ( GUCEF_NULL != node )
                {
                    ASSERT_TRUE( values[ i ] == node->GetAttributeValue( "d" ).AsFloat64() );
                    ASSERT_TRUE( 1e-07f == node->GetAttributeValue( "f" ).AsFloat32() );
                }
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Text of deeply nested elements stays with its element" )
        try
        {
            const UInt32 depth = 40;
            CORE::CDataNode sourceNode( "root" );
            CORE::CDataNode* parent = &sourceNode;
            for ( UInt32 i=0; i<depth; ++i )
            {
                parent = parent->AddChild( "level" );
                parent->SetValue( CORE::CVariant( CORE::ToString( i ) ) );
            }

            CORE::CDynamicBuffer xmlData;
            CORE::CDynamicBufferAccess xmlDataAccess( xmlData );
            ASSERT_TRUE( xmlCodec->StoreDataTree( &sourceNode, &xmlDataAccess ) );

            xmlDataAccess.Setpos( 0 );
            CORE::CDataNode roundTripRoot;
            ASSERT_TRUE( xmlCodec->BuildDataTree( &roundTripRoot, &xmlDataAccess ) );
            const CORE::CDataNode* node = roundTripRoot.Find( "root" );
            for ( UInt32 i=0; i<depth && GUCEF_NULL != node; ++i )
            {
                node = node->FindChild( "level" );
                ASSERT_TRUE( GUCEF_NULL != node );
                if ( GUCEF_NULL != node )
                    ASSERT_TRUE( node->GetValue().AsString() == CORE::ToString( i ) );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A node with attributes, a value and children round trips" )
        try
        {
            CORE::CDataNode sourceNode( "outer" );
            CORE::CDataNode* both = sourceNode.AddChild( "both" );
            ASSERT_TRUE( both->SetAttribute( "a", "1" ) );
            ASSERT_TRUE( both->SetAttribute( "b", "2" ) );
            both->SetValue( CORE::CVariant( (Int32) 1234567 ) );
            CORE::CDataNode* all = sourceNode.AddChild( "all" );
            ASSERT_TRUE( all->SetAttribute( "a", "3" ) );
            all->SetValue( CORE::CVariant( "text of all" ) );
            all->AddChild( "leaf" )->SetValue( CORE::CVariant( "leaf value" ) );
            CORE::CDataNode* mixed = sourceNode.AddChild( "mixed" );
            mixed->SetValue( CORE::CVariant( "text of mixed" ) );
            ASSERT_TRUE( mixed->AddChild( "empty" )->SetAttribute( "c", "4" ) );

            CORE::CDynamicBuffer xmlData;
            CORE::CDynamicBufferAccess xmlDataAccess( xmlData );
            ASSERT_TRUE( xmlCodec->StoreDataTree( &sourceNode, &xmlDataAccess ) );

            xmlDataAccess.Setpos( 0 );
            CORE::CDataNode roundTripRoot;
            ASSERT_TRUE( xmlCodec->BuildDataTree( &roundTripRoot, &xmlDataAccess ) );
            const CORE::CDataNode* outer = roundTripRoot.Find( "outer" );
            ASSERT_TRUE( GUCEF_NULL != outer );
            if ( GUCEF_NULL != outer )
            {
                UInt32 children = 0;
                for ( CORE::CDataNode::const_iterator i = outer->ConstBegin(); i != outer->ConstEnd(); ++i )
                    ++children;
                ASSERT_TRUE( 3 == children );
                const CORE::CDataNode* readBoth = outer->Find( "both" );
                const CORE::CDataNode* readAll = outer->Find( "all" );
                const CORE::CDataNode* readMixed = outer->Find( "mixed" );
                ASSERT_TRUE( GUCEF_NULL != readBoth && GUCEF_NULL != readAll && GUCEF_NULL != readMixed );
                if ( GUCEF_NULL != readBoth && GUCEF_NULL != readAll && GUCEF_NULL != readMixed )
                {
                    ASSERT_TRUE( readBoth->GetAttributeValue( "a" ).AsString() == "1" );
                    ASSERT_TRUE( readBoth->GetAttributeValue( "b" ).AsString() == "2" );
                    ASSERT_TRUE( readBoth->GetValue().AsString() == "1234567" );
                    ASSERT_TRUE( readAll->GetAttributeValue( "a" ).AsString() == "3" );
                    ASSERT_TRUE( readAll->GetValue().AsString() == "text of all" );
                    const CORE::CDataNode* leaf = readAll->Find( "leaf" );
                    ASSERT_TRUE( GUCEF_NULL != leaf );
                    if ( GUCEF_NULL != leaf )
                        ASSERT_TRUE( leaf->GetValue().AsString() == "leaf value" );
                    ASSERT_TRUE( readMixed->GetValue().AsString() == "text of mixed" );
                    const CORE::CDataNode* empty = readMixed->Find( "empty" );
                    ASSERT_TRUE( GUCEF_NULL != empty );
                    if ( GUCEF_NULL != empty )
                    {
                        ASSERT_TRUE( empty->GetAttributeValue( "c" ).AsString() == "4" );
                        ASSERT_TRUE( !empty->HasValue() || empty->GetValue().AsString().IsNULLOrEmpty() );
                    }
                }
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // A C plugin found by trial and error (no plugin type given) must still be unloaded through its plugin manager,
    // which takes its codec out of the registry, and it must load again afterwards
    if ( g_loadedXmlPluginHere )
    {
        GUCEF_TESTFW_TESTCASE( "Test: The xml plugin unloads cleanly and loads again" )
            try
            {
                CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
                CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
                xmlCodec.Unlink();

                ASSERT_TRUE( pluginControl.UnloadPluginGroup( XmlPluginGroup ) );
                CORE::CDStoreCodecRegistry::TDStoreCodecPtr gone;
                ASSERT_FALSE( registry.TryLookup( "xml", gone, false ) );

                ASSERT_TRUE( pluginControl.LoadPluginGroup( XmlPluginGroup ) );
                CORE::CDStoreCodecRegistry::TDStoreCodecPtr reloaded;
                ASSERT_TRUE( registry.TryLookup( "xml", reloaded, false ) );
                if ( !reloaded.IsNULL() )
                {
                    CORE::CDataNode sourceNode( "Again" );
                    sourceNode.SetAttribute( "value", "1" );
                    CORE::CDynamicBuffer xmlData;
                    CORE::CDynamicBufferAccess xmlDataAccess( xmlData );
                    ASSERT_TRUE( reloaded->StoreDataTree( &sourceNode, &xmlDataAccess ) );
                    ASSERT_TRUE( BufferContains( xmlData, "Again" ) );
                }
            }
            catch( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END
    }

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL XML DStore Codec TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
