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
CTestMayaBinary::BeginForm( const char* type )
{
    PutTag( 4 == m_word ? "FOR4" : "FOR8" );
    if ( 8 == m_word )
        PutNumber( 0, 4 );
    m_forms.push_back( m_bytes.size() );
    PutNumber( 0, m_word );
    // the type of a form is four bytes whatever the word size
    PutTag( type );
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
    // the data of a chunk is padded to the word size from the start of the data
    for ( size_t b=data.size(); 0 != b % m_word; ++b )
        m_bytes.push_back( 0 );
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

static void
PutNumber32( vector< UInt8 >& data, UInt32 value )
{
    for ( UInt32 b=0; b<4; ++b )
        data.push_back( (UInt8) ( value >> ( 8 * ( 3 - b ) ) ) );
}

static void
PutDouble( vector< UInt8 >& data, Float64 value )
{
    UInt64 bits = 0;
    memcpy( &bits, &value, 8 );
    for ( UInt32 b=0; b<8; ++b )
        data.push_back( (UInt8) ( bits >> ( 8 * ( 7 - b ) ) ) );
}

static void
PutFloat( vector< UInt8 >& data, Float32 value )
{
    UInt32 bits = 0;
    memcpy( &bits, &value, 4 );
    PutNumber32( data, bits );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::BeginScene( const CORE::CString& version )
{
    BeginForm( "Maya" );
    BeginForm( "HEAD" );
    vector< UInt8 > data;
    PutString( data, version );
    Chunk( "VERS", data );
    data.clear(); PutString( data, "centimeter" ); Chunk( "LUNI", data );
    data.clear(); PutString( data, "degree" ); Chunk( "AUNI", data );
    data.clear(); PutString( data, "film" ); Chunk( "TUNI", data );
    data.clear(); PutString( data, "application" ); PutString( data, "maya" ); Chunk( "FINF", data );
    EndForm();
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::BeginNode( const char* code, const CORE::CString& name, const CORE::CString& parent, bool shared, bool withNodeId )
{
    BeginForm( code );
    vector< UInt8 > data;
    // bit 7: no parent (files with node ids), bit 3 and 2: node kinds, bit 0: shared
    data.push_back( (UInt8) ( ( parent.IsNULLOrEmpty() && withNodeId ? 0x80 : 0x0C ) | ( shared ? 0x01 : 0x00 ) ) );
    PutString( data, name );
    if ( !parent.IsNULLOrEmpty() )
        PutString( data, parent );
    if ( withNodeId )
    {
        for ( UInt32 b=0; b<16; ++b )
            data.push_back( (UInt8) ( 0x90 + b ) );
    }
    Chunk( "CREA", data );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::BeginSelect( const CORE::CString& name )
{
    BeginForm( "SLCT" );
    vector< UInt8 > data;
    PutString( data, name );
    Chunk( "SLCT", data );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::BeginConnections( void )
{
    BeginForm( "CONS" );
    BeginForm( "CONN" );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Connect( const CORE::CString& source, const CORE::CString& destination, bool nextAvailable )
{
    vector< UInt8 > data;
    data.push_back( nextAvailable ? 1 : 0 );
    PutString( data, source );
    PutString( data, destination );
    Chunk( "CWFL", data );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::EndConnections( void )
{
    EndForm();
    EndForm();
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Attribute( const char* tag, const CORE::CString& plug, UInt8 flags, const vector< UInt8 >& value )
{
    vector< UInt8 > data;
    PutString( data, plug );
    data.push_back( flags );
    data.insert( data.end(), value.begin(), value.end() );
    Chunk( tag, data );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Doubles( const char* tag, const CORE::CString& plug, const vector< Float64 >& values )
{
    vector< UInt8 > value;
    for ( size_t v=0; v<values.size(); ++v )
        PutDouble( value, values[ v ] );
    Attribute( tag, plug, 0x20, value );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Floats( const char* tag, const CORE::CString& plug, const vector< Float32 >& values )
{
    vector< UInt8 > value;
    for ( size_t v=0; v<values.size(); ++v )
        PutFloat( value, values[ v ] );
    Attribute( tag, plug, 0x20, value );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::String( const CORE::CString& plug, const CORE::CString& text )
{
    vector< UInt8 > value;
    PutString( value, text );
    Attribute( "STR ", plug, 0x20, value );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Matrix( const CORE::CString& plug, const vector< Float64 >& values )
{
    vector< UInt8 > value;
    for ( size_t v=0; v<values.size(); ++v )
        PutDouble( value, values[ v ] );
    Attribute( "MATR", plug, 0x20, value );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Size( const CORE::CString& plug, UInt32 size )
{
    vector< UInt8 > value;
    PutNumber32( value, size );
    Attribute( "FLGS", plug, 0x28, value );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Ticks( const CORE::CString& plug, Int32 ticks )
{
    vector< UInt8 > value;
    PutNumber32( value, (UInt32) ticks );
    Attribute( "DBLE", plug, 0x20, value );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Keys( const CORE::CString& plug, const vector< Int32 >& ticks, const vector< Float64 >& values )
{
    vector< UInt8 > value;
    for ( size_t k=0; k<ticks.size(); ++k )
    {
        PutNumber32( value, (UInt32) ticks[ k ] );
        PutDouble( value, values[ k ] );
    }
    Attribute( "CMPD", plug, 0x20, value );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Compound( const CORE::CString& plug, UInt32 size )
{
    vector< UInt8 > value;
    for ( UInt32 b=0; b<size; ++b )
        value.push_back( (UInt8) ( 0x5A + b ) );
    Attribute( "CMPD", plug, 0x20, value );
}

/*-------------------------------------------------------------------------*/

void
CTestMayaBinary::Mesh( const vector< Float32 >& vertices, const vector< UInt32 >& edges, const vector< Int32 >& faceEdges, const vector< UInt32 >& faceSizes,
                       const vector< Float32 >& normals, const CORE::CString& uvSetName, const vector< Float32 >& uvs, const vector< UInt32 >& uvIds, UInt32 uvSets )
{
    vector< UInt8 > value;
    PutNumber32( value, (UInt32) vertices.size() );
    for ( size_t v=0; v<vertices.size(); ++v )
        PutFloat( value, vertices[ v ] );
    // edges: start (top bit: hard edge), end
    PutNumber32( value, (UInt32) ( edges.size() / 3 * 2 ) );
    for ( size_t e=0; e+2<edges.size(); e+=3 )
    {
        PutNumber32( value, edges[ e ] | ( 0 == edges[ e + 2 ] ? 0x80000000u : 0u ) );
        PutNumber32( value, edges[ e + 1 ] );
    }
    // the edges of the faces: bit 31 reversed, bits 30 and 29 the last edge of a face
    PutNumber32( value, (UInt32) faceEdges.size() );
    size_t at = 0;
    for ( size_t f=0; f<faceSizes.size(); ++f )
    {
        for ( UInt32 e=0; e<faceSizes[ f ]; ++e, ++at )
        {
            const Int32 edge = faceEdges[ at ];
            UInt32 word = edge < 0 ? ( (UInt32) ( -edge - 1 ) | 0x80000000u ) : (UInt32) edge;
            if ( e + 1 == faceSizes[ f ] )
                word |= 0x60000000u;
            PutNumber32( value, word );
        }
    }
    PutNumber32( value, (UInt32) normals.size() );
    for ( size_t n=0; n<normals.size(); ++n )
        PutFloat( value, normals[ n ] );
    if ( !normals.empty() )
        PutNumber32( value, 0 );
    PutNumber32( value, uvSets );
    if ( uvSets > 0 )
    {
        PutNumber32( value, 0 );
        PutString( value, uvSetName );
        PutNumber32( value, (UInt32) uvs.size() );
        for ( size_t u=0; u<uvs.size(); ++u )
            PutFloat( value, uvs[ u ] );
        PutNumber32( value, (UInt32) uvIds.size() );
        for ( size_t u=0; u<uvIds.size(); ++u )
            PutNumber32( value, uvIds[ u ] );
    }
    for ( UInt32 z=0; z<4; ++z )
        PutNumber32( value, 0 );
    Attribute( "MESH", "o", 0x20, value );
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
