/*
 *  assetpluginMAYA_TestApp: writer of synthetic Maya binary scene files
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

#include <string.h>
#include "TestMayaSupport.h"
#include "TestMayaBinary.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestMayaBinary::CTestMayaBinary( UInt32 wordSize )
    : m_word( wordSize )
    , m_bytes()
    , m_forms()
{

}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::PutTag( const char* tag )
{
    for ( UInt32 c=0; c<4; ++c )
        m_bytes.push_back( (UInt8) tag[ c ] );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::PutNumber( UInt64 value, UInt32 width )
{
    for ( UInt32 b=0; b<width; ++b )
        m_bytes.push_back( (UInt8) ( value >> ( 8 * ( width - 1 - b ) ) ) );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Pad( void )
{
    while ( 0 != m_bytes.size() % m_word )
        m_bytes.push_back( 0 );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::BeginForm( const char* type )
{
    PutTag( 4 == m_word ? "FOR4" : "FOR8" );
    if ( 8 == m_word )
        PutNumber( 0, 4 );
    m_forms.push_back( m_bytes.size() );
    PutNumber( 0, m_word );
    PutTag( type );
    if ( 8 == m_word )
        PutNumber( 0, 4 );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::EndForm( void )
{
    const size_t sizeAt = m_forms.back();
    m_forms.pop_back();
    const UInt64 size = m_bytes.size() - sizeAt - m_word;
    for ( UInt32 b=0; b<m_word; ++b )
        m_bytes[ sizeAt + b ] = (UInt8) ( size >> ( 8 * ( m_word - 1 - b ) ) );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Chunk( const char* tag, const vector< UInt8 >& data )
{
    PutTag( tag );
    if ( 8 == m_word )
        PutNumber( 0, 4 );
    PutNumber( data.size(), m_word );
    m_bytes.insert( m_bytes.end(), data.begin(), data.end() );
    Pad();
}

/*-------------------------------------------------------------------------*/

static void
PutString( vector< UInt8 >& data, const CORE::CString& text )
{
    const UInt32 length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    for ( UInt32 c=0; c<length; ++c )
        data.push_back( (UInt8) text.C_String()[ c ] );
    data.push_back( 0 );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Text( const char* tag, const CORE::CString& first, const CORE::CString& second, const CORE::CString& third, UInt32 count )
{
    vector< UInt8 > data;
    PutString( data, first );
    if ( count >= 2 )
        PutString( data, second );
    if ( count >= 3 )
        PutString( data, third );
    Chunk( tag, data );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Create( const CORE::CString& type, const CORE::CString& name, const CORE::CString& parent )
{
    Text( "CREA", type, name, parent, parent.IsNULLOrEmpty() ? 2 : 3 );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Select( const CORE::CString& name )
{
    Text( "SLCT", name );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Connect( const CORE::CString& source, const CORE::CString& destination )
{
    Text( "CONN", source, destination, CORE::CString::Empty, 2 );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::AttributeNumbers( const CORE::CString& plug, const CORE::CString& type, const vector< Float64 >& values )
{
    vector< UInt8 > data;
    PutString( data, plug );
    PutString( data, type );
    const bool isArray = type == "doubleArray" || type == "floatArray" || type == "Int32Array" || type == "vectorArray" || type == "pointArray";
    const bool isFloat = type == "float" || type == "float2" || type == "float3" || type == "floatArray";
    const bool isInteger = type == "long" || type == "long2" || type == "long3" || type == "Int32Array" || type == "int";
    const bool isShort = type == "short" || type == "short2" || type == "short3";
    const UInt32 perElement = type == "vectorArray" ? 3 : ( type == "pointArray" ? 4 : 1 );
    if ( isArray )
    {
        const UInt32 count = (UInt32) ( values.size() / perElement );
        for ( UInt32 b=0; b<4; ++b )
            data.push_back( (UInt8) ( count >> ( 8 * ( 3 - b ) ) ) );
    }
    for ( size_t v=0; v<values.size(); ++v )
    {
        if ( isFloat )
        {
            const Float32 value = (Float32) values[ v ];
            UInt32 bits = 0;
            memcpy( &bits, &value, 4 );
            for ( UInt32 b=0; b<4; ++b )
                data.push_back( (UInt8) ( bits >> ( 8 * ( 3 - b ) ) ) );
        }
        else if ( isInteger )
        {
            const UInt32 bits = (UInt32) (Int32) values[ v ];
            for ( UInt32 b=0; b<4; ++b )
                data.push_back( (UInt8) ( bits >> ( 8 * ( 3 - b ) ) ) );
        }
        else if ( isShort )
        {
            const UInt32 bits = (UInt32) (Int32) values[ v ];
            data.push_back( (UInt8) ( bits >> 8 ) );
            data.push_back( (UInt8) bits );
        }
        else
        {
            UInt64 bits = 0;
            memcpy( &bits, &values[ v ], 8 );
            for ( UInt32 b=0; b<8; ++b )
                data.push_back( (UInt8) ( bits >> ( 8 * ( 7 - b ) ) ) );
        }
    }
    Chunk( "ATTR", data );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::AttributeString( const CORE::CString& plug, const CORE::CString& text )
{
    vector< UInt8 > data;
    PutString( data, plug );
    PutString( data, "string" );
    PutString( data, text );
    Chunk( "ATTR", data );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::AttributeOpaque( const CORE::CString& plug, const CORE::CString& type, UInt32 size )
{
    vector< UInt8 > data;
    PutString( data, plug );
    PutString( data, type );
    for ( UInt32 b=0; b<size; ++b )
        data.push_back( (UInt8) ( 0x5A + b ) );
    Chunk( "ATTR", data );
}

/*-------------------------------------------------------------------------*/

const vector< UInt8 >&
CTestMayaBinary::GetBytes( void ) const
{
    return m_bytes;
}

/*-------------------------------------------------------------------------*/

bool
CTestMayaBinary::WriteBytes( const CORE::CString& relativePath, const vector< UInt8 >& bytes )
{
    return WriteWorkFile( relativePath, bytes.empty() ? GUCEF_NULL : &bytes[ 0 ], (UInt32) bytes.size() );
}

/*-------------------------------------------------------------------------*/

bool
CTestMayaBinary::WriteToFile( const CORE::CString& relativePath ) const
{
    return WriteBytes( relativePath, m_bytes );
}

/*-------------------------------------------------------------------------*/
