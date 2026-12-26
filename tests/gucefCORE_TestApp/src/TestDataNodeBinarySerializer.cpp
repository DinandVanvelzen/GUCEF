/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CDATANODEBINARYSERIALIZER_H
#include "gucefCORE_CDataNodeBinarySerializer.h"
#define GUCEF_CORE_CDATANODEBINARYSERIALIZER_H
#endif /* GUCEF_CORE_CDATANODEBINARYSERIALIZER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDataNodeBinarySerializer.h"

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

void
PerformDataNodeBinarySerializerTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING CDataNodeBinarySerializer TESTS" );
    
    GUCEF_TESTFW_SUITE_SCOPE( "CDataNodeBinarySerializer" );

    GUCEF_TESTFW_TESTCASE( "Test 1: Empty DOM serialization" )
        try
        {                              
            CORE::CDynamicBuffer buffer;
            CORE::CDataNode dom1, dom2;
            UInt32 bytesWritten = 0;
            UInt32 byteRead = 0;

            CORE::CDataNodeBinarySerializerOptions options;

            // test empty DOM
            dom1.Clear();
            buffer.Clear();
            bytesWritten = 0;
            ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Serialize( options, dom1, 0, buffer, bytesWritten ) );
            ASSERT_TRUE( bytesWritten == buffer.GetDataSize() );
            ASSERT_TRUE( bytesWritten > 0 );
            
            byteRead = 0;
            dom2.Clear();
            ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Deserialize( options, true, dom2, 0, buffer, byteRead ) );
            ASSERT_TRUE( byteRead == bytesWritten );
            ASSERT_TRUE( byteRead == buffer.GetDataSize() );
            ASSERT_TRUE( byteRead > 0 );
            ASSERT_TRUE( dom1 == dom2 );

            // Add rubbish at the end and see if that breaks it
            dom2.Clear();
            buffer.AppendValue( (UInt64) 1223345566 );
            byteRead = 0;
            ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Deserialize( options, true, dom2, 0, buffer, byteRead ) );
            ASSERT_TRUE( byteRead == bytesWritten );
            ASSERT_TRUE( byteRead + sizeof(UInt64) == buffer.GetDataSize() );
            ASSERT_TRUE( byteRead > 0 );
            ASSERT_TRUE( dom1 == dom2 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 2: Simple DOM with attributes" )
        try
        {
            CORE::CDynamicBuffer buffer;
            CORE::CDataNode dom1, dom2;
            UInt32 bytesWritten = 0;
            UInt32 byteRead = 0;
            CORE::CDataNodeBinarySerializerOptions options;

            // Hardcode generate a simple test DOM for a more in-depth test       
            dom1.Clear();
            dom2.Clear();
            buffer.Clear();
            ASSERT_TRUE( dom1.SetAttribute( "foo", "bar" ) );
            ASSERT_TRUE( dom1.SetAttribute( "fi", "fo" ) );
            ASSERT_TRUE( dom1.SetAttribute( "fa", "fum" ) );
            dom1.SetName( "test-root" );
            dom1.SetValue( "test-value" );

            // Try to serialize our generated DOM
            bytesWritten = 0;
            ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Serialize( options, dom1, 0, buffer, bytesWritten ) );
            ASSERT_TRUE( bytesWritten == buffer.GetDataSize() );
            ASSERT_TRUE( bytesWritten > 0 );

            // Now read it back again
            byteRead = 0;
            dom2.Clear();
            ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Deserialize( options, true, dom2, 0, buffer, byteRead ) );
            ASSERT_TRUE( byteRead == bytesWritten );
            ASSERT_TRUE( byteRead == buffer.GetDataSize() );
            ASSERT_TRUE( byteRead > 0 );
            ASSERT_TRUE( dom1 == dom2 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 3: DOM with array child" )
        try
        {
            CORE::CDynamicBuffer buffer;
            CORE::CDataNode dom1, dom2;
            UInt32 bytesWritten = 0;
            UInt32 byteRead = 0;
            CORE::CDataNodeBinarySerializerOptions options;

            // Hardcode generate a slightly more complex test DOM for a more in-depth test       
            dom1.Clear();
            dom2.Clear();
            buffer.Clear();
            ASSERT_TRUE( dom1.SetAttribute( "foo", "bar" ) );
            ASSERT_TRUE( dom1.SetAttribute( "fi", "fo" ) );
            ASSERT_TRUE( dom1.SetAttribute( "fa", "fum" ) );
            dom1.SetName( "test-root" );
            dom1.SetValue( "test-value" );
            CORE::CDataNode* numbersArray = dom1.AddChild( "numbers", GUCEF_DATATYPE_ARRAY );
            ASSERT_TRUE( GUCEF_NULL != numbersArray );
            for ( UInt32 i=0; i<10; ++i ) 
            { 
                ASSERT_TRUE( GUCEF_NULL != numbersArray->AddValueAsChild( 1 ) ); 
            }

            // Try to serialize our generated DOM
            bytesWritten = 0;
            ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Serialize( options, dom1, 0, buffer, bytesWritten ) );
            ASSERT_TRUE( bytesWritten == buffer.GetDataSize() );
            ASSERT_TRUE( bytesWritten > 0 );

            // Now read it back again
            byteRead = 0;
            dom2.Clear();
            ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Deserialize( options, true, dom2, 0, buffer, byteRead ) );
            ASSERT_TRUE( byteRead == bytesWritten );
            ASSERT_TRUE( byteRead == buffer.GetDataSize() );
            ASSERT_TRUE( byteRead > 0 );
            ASSERT_TRUE( dom1 == dom2 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 4: Complex deep tree DOM" )
        try
        {
            CORE::CDynamicBuffer buffer;
            CORE::CDataNode dom1, dom2;
            UInt32 bytesWritten = 0;
            UInt32 byteRead = 0;
            CORE::CDataNodeBinarySerializerOptions options;

            // Hardcode generate a more complex test DOM for a more in-depth test   
            dom1.Clear();
            dom2.Clear();
            buffer.Clear();
            ASSERT_TRUE( dom1.SetAttribute( "foo", "bar" ) );
            ASSERT_TRUE( dom1.SetAttribute( "fi", "fo" ) );
            ASSERT_TRUE( dom1.SetAttribute( "fa", "fum" ) );
            dom1.SetName( "test-root" );
            dom1.SetValue( "test-value" );
            CORE::CDataNode* numbersArray = dom1.AddChild( "numbers", GUCEF_DATATYPE_ARRAY );
            ASSERT_TRUE( GUCEF_NULL != numbersArray );
            for ( UInt32 i=0; i<10; ++i ) 
            { 
                ASSERT_TRUE( GUCEF_NULL != numbersArray->AddValueAsChild( 1 ) ); 
            }
            CORE::CDataNode* deepTree = dom1.AddChild( "childDeepTree", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNode* node = deepTree;
            ASSERT_TRUE( GUCEF_NULL != deepTree );
            for ( UInt32 i=0; i<100 && i+3<CORE::CDataNodeBinarySerializer::GetMaxLevels(); ++i ) 
            { 
                for ( UInt32 n=0; n<100; ++n )
                {
                    CORE::CDataNode* siblingNode = node->AddChild( "childDeepTree-SiblingNode-L" + CORE::ToString( i ) + "-Nr" + CORE::ToString( n ) );
                    ASSERT_TRUE( GUCEF_NULL != siblingNode );
                    siblingNode->SetValue( n );
                }
                
                node = node->AddChild( "childDeepTree-L" + CORE::ToString( i ) );
                ASSERT_TRUE( GUCEF_NULL != node ); 
            }

            // Try to serialize our generated DOM
            bytesWritten = 0;
            ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Serialize( options, dom1, 0, buffer, bytesWritten ) );
            ASSERT_TRUE( bytesWritten == buffer.GetDataSize() );
            ASSERT_TRUE( bytesWritten > 0 );

            // Now read it back again
            byteRead = 0;
            dom2.Clear();
            ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Deserialize( options, true, dom2, 0, buffer, byteRead ) );
            ASSERT_TRUE( byteRead == bytesWritten );
            ASSERT_TRUE( byteRead == buffer.GetDataSize() );
            ASSERT_TRUE( byteRead > 0 );
            ASSERT_TRUE( dom1 == dom2 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 5: A DOM read from and written to buffer positions that are not aligned for its integer fields" )
        try
        {
            // a node of an odd sized name and value, attributes and children: every count and type field it has lands on
            // an odd address when the DOM starts one byte into the buffer, as it does inside a larger message
            CORE::CDataNode dom1;
            dom1.SetName( "odd" );
            dom1.SetValue( "x" );
            ASSERT_TRUE( dom1.SetAttribute( "a", "bcd" ) );
            ASSERT_TRUE( dom1.SetAttribute( "ef", 7 ) );
            CORE::CDataNode* child = dom1.AddChild( "c", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( GUCEF_NULL != child );
            if ( GUCEF_NULL != child )
            {
                ASSERT_TRUE( child->SetAttribute( "k", "v" ) );
                ASSERT_TRUE( GUCEF_NULL != child->AddChild( "leaf" ) );
            }

            CORE::CDataNodeBinarySerializerOptions options;
            for ( UInt32 start=1; start<4; ++start )
            {
                CORE::CDynamicBuffer buffer;
                UInt8 prefix[ 3 ] = { 0xA5, 0xA5, 0xA5 };
                buffer.CopyFrom( start, prefix );
                UInt32 bytesWritten = 0;
                ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Serialize( options, dom1, start, buffer, bytesWritten ) );
                ASSERT_TRUE( bytesWritten + start == buffer.GetDataSize() );

                CORE::CDataNode dom2;
                UInt32 bytesRead = 0;
                ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Deserialize( options, false, dom2, start, buffer, bytesRead ) );
                ASSERT_TRUE( bytesRead == bytesWritten );
                ASSERT_TRUE( dom1 == dom2 );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 6: A DOM with an address in memory as a value or an attribute is refused" )
        try
        {
            Int32 pointee = 42;
            CORE::CDataNodeBinarySerializerOptions options;
            for ( UInt32 i=0; i<2; ++i )
            {
                CORE::CDataNode dom1;
                dom1.SetName( "node" );
                if ( 0 == i )
                    dom1.GetValue() = CORE::CVariant( static_cast< void* >( &pointee ) );
                else
                    ASSERT_TRUE( dom1.SetAttribute( "a", CORE::CVariant( static_cast< void* >( &pointee ) ) ) );
                CORE::CDynamicBuffer buffer;
                UInt32 bytesWritten = 0;
                ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Serialize( options, dom1, 0, buffer, bytesWritten ) );
                CORE::CDataNode dom2;
                UInt32 bytesRead = 0;
                ASSERT_FALSE( CORE::CDataNodeBinarySerializer::Deserialize( options, false, dom2, 0, buffer, bytesRead ) );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 7: A DOM of very many levels is refused, one within the limit is written and read" )
        try
        {
            // a node without a name, value or attributes, with one child
            static const UInt8 level[ 14 ] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0 };
            static const UInt8 lastLevel[ 14 ] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
            const UInt32 maxLevels = CORE::CDataNodeBinarySerializer::GetMaxLevels();
            const UInt32 levelCounts[ 3 ] = { maxLevels, maxLevels + 1, 100000 };
            for ( UInt32 i=0; i<3; ++i )
            {
                const UInt32 levels = levelCounts[ i ];
                CORE::CDynamicBuffer buffer( levels * 14, true );
                for ( UInt32 n=1; n<levels; ++n )
                    buffer.Append( level, sizeof( level ) );
                buffer.Append( lastLevel, sizeof( lastLevel ) );
                CORE::CDataNodeBinarySerializerOptions options;
                CORE::CDataNode dom;
                UInt32 bytesRead = 0;
                ASSERT_TRUE( ( 0 == i ) == CORE::CDataNodeBinarySerializer::Deserialize( options, false, dom, 0, buffer, bytesRead ) );
                ASSERT_TRUE( 0 != i || buffer.GetDataSize() == bytesRead );
            }

            // what can not be read back is not written either
            CORE::CDataNodeBinarySerializerOptions options;
            CORE::CDataNode root;
            CORE::CDataNode* deepest = &root;
            for ( UInt32 n=1; n<maxLevels; ++n )
                deepest = deepest->AddChild( "level" );
            CORE::CDynamicBuffer written( true );
            UInt32 bytes = 0;
            ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Serialize( options, root, 0, written, bytes ) );
            deepest->AddChild( "level" );
            bytes = 0;
            ASSERT_FALSE( CORE::CDataNodeBinarySerializer::Serialize( options, root, 0, written, bytes ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 8: Attribute values of a linked DOM outlive the read, whatever their alignment" )
        try
        {
            const CORE::CVariant text( CORE::CString( "a text that is too long to be kept in the variant itself" ) );
            static const char* const keys[ 8 ] = { "k", "k1", "k12", "k123", "k1234", "k12345", "k123456", "k1234567" };
            for ( UInt32 shift=0; shift<8; ++shift )
            {
                CORE::CDataNode dom( "root" );
                const CORE::CUtf16String utf16Text( text.AsUtf16String() );
                const CORE::CVariant value( utf16Text );
                dom.SetAttribute( CORE::CVariant( CORE::CString( keys[ shift ] ) ), value );
                CORE::CDynamicBuffer buffer( true );
                CORE::CDataNodeBinarySerializerOptions options;
                UInt32 bytes = 0;
                ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Serialize( options, dom, 0, buffer, bytes ) );
                CORE::CDataNode linked;
                bytes = 0;
                ASSERT_TRUE( CORE::CDataNodeBinarySerializer::Deserialize( options, true, linked, 0, buffer, bytes ) );
                ASSERT_TRUE( 1 == linked.GetAttCount() && (*linked.AttributeBegin()).second.AsString() == value.AsString() );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL CDataNodeBinarySerializer TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
