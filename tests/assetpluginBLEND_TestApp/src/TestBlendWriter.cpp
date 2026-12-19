/*
 *  assetpluginBLEND_TestApp: Test application for the BLEND plugin of the asset converter (assetpluginBLEND)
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

#include <math.h>
#include <string.h>

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#include "TestBlendWriter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The size of the basic types of the SDNA; -1 for a type that is not basic */
Int32
BasicTypeSize( const CORE::CString& name )
{
    if ( "char" == name || "uchar" == name ) return 1;
    if ( "short" == name || "ushort" == name ) return 2;
    if ( "int" == name || "uint" == name || "float" == name ) return 4;
    if ( "double" == name || "int64_t" == name || "uint64_t" == name ) return 8;
    if ( "void" == name ) return 0;
    return -1;
}

void
PutNumber( GUCEF::vector< UInt8 >& bytes, UInt32 at, UInt64 value, UInt32 byteCount, bool isLittleEndian )
{
    for ( UInt32 i=0; i<byteCount; ++i )
        bytes[ at + ( isLittleEndian ? i : byteCount - 1 - i ) ] = (UInt8) ( ( value >> ( 8 * i ) ) & 0xFF );
}

void
AppendNumber( GUCEF::vector< UInt8 >& bytes, UInt64 value, UInt32 byteCount, bool isLittleEndian )
{
    const size_t at = bytes.size();
    bytes.resize( at + byteCount );
    PutNumber( bytes, (UInt32) at, value, byteCount, isLittleEndian );
}

void
AppendText( GUCEF::vector< UInt8 >& bytes, const CORE::CString& text )
{
    for ( UInt32 i=0; i<text.Length(); ++i )
        bytes.push_back( (UInt8) text.C_String()[ i ] );
    bytes.push_back( 0 );
}

void
Align4( GUCEF::vector< UInt8 >& bytes )
{
    while ( 0 != bytes.size() % 4 )
        bytes.push_back( 0 );
}

UInt32
FloatBits( Float32 value )
{
    UInt32 bits;
    memcpy( &bits, &value, 4 );
    return bits;
}

UInt64
DoubleBits( Float64 value )
{
    UInt64 bits;
    memcpy( &bits, &value, 8 );
    return bits;
}

}

/*-------------------------------------------------------------------------*/

CTestSdna::CTestSdna( UInt32 pointerSize )
    : m_pointerSize( pointerSize )
{
}

UInt32 CTestSdna::GetPointerSize( void ) const { return m_pointerSize; }

/*-------------------------------------------------------------------------*/

Int32
CTestSdna::TypeIndex( const CORE::CString& name )
{
    for ( size_t i=0; i<m_types.size(); ++i )
        if ( m_types[ i ] == name )
            return (Int32) i;
    m_types.push_back( name );
    const Int32 basic = BasicTypeSize( name );
    m_typeSizes.push_back( basic < 0 ? 0 : (UInt32) basic );
    return (Int32) m_types.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
CTestSdna::FindStruct( const CORE::CString& name ) const
{
    for ( size_t s=0; s<m_structTypes.size(); ++s )
        if ( m_types[ m_structTypes[ s ] ] == name )
            return (Int32) s;
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestSdna::GetStructSize( const CORE::CString& name ) const
{
    const Int32 s = FindStruct( name );
    return s < 0 ? 0 : m_typeSizes[ m_structTypes[ s ] ];
}

/*-------------------------------------------------------------------------*/

void
CTestSdna::AddStruct( const CORE::CString& name, const CORE::CString& fields )
{
    // the basic types come first in the type list, as in a Blender file
    if ( m_types.empty() )
    {
        const char* const basics[] = { "char", "uchar", "short", "ushort", "int", "uint", "float", "double", "int64_t", "uint64_t", "void" };
        for ( size_t b=0; b<sizeof( basics ) / sizeof( basics[ 0 ] ); ++b )
            TypeIndex( basics[ b ] );
    }
    const Int32 structType = TypeIndex( name );
    GUCEF::vector< UInt32 > types, names, offsets, elementSizes, elementCounts;
    CORE::CString::StringVector plainNames;
    UInt32 offset = 0;
    const CORE::CString::StringVector declarations = fields.ParseElements( ';', false );
    for ( size_t d=0; d<declarations.size(); ++d )
    {
        // "type [*]name[dims]": the type is the text up to the first space, the rest is the name with its stars and brackets
        const char* raw = declarations[ d ].C_String();
        while ( ' ' == *raw )
            ++raw;
        if ( '\0' == *raw )
            continue;
        const char* typeEnd = raw;
        while ( '\0' != *typeEnd && ' ' != *typeEnd )
            ++typeEnd;
        const CORE::CString typeName( raw, (UInt32) ( typeEnd - raw ) );
        CORE::CString decorated;
        for ( const char* c = typeEnd; '\0' != *c; ++c )
            if ( ' ' != *c )
                decorated.Append( c, 1 );
        const Int32 typeIndex = TypeIndex( typeName );
        m_names.push_back( decorated );
        const UInt32 nameIndex = (UInt32) m_names.size() - 1;

        UInt32 pointerDepth = 0;
        const char* text = decorated.C_String();
        UInt32 at = 0;
        if ( '(' == text[ at ] )                    // a function pointer: "(*name)(arguments)"
            ++at;
        while ( '*' == text[ at ] ) { ++pointerDepth; ++at; }
        UInt32 end = at;
        while ( '\0' != text[ end ] && '[' != text[ end ] && ')' != text[ end ] )
            ++end;
        UInt32 count = 1;
        for ( UInt32 p=end; '[' == text[ p ]; )
        {
            UInt32 value = 0;
            ++p;
            while ( text[ p ] >= '0' && text[ p ] <= '9' )
                value = value * 10 + (UInt32) ( text[ p++ ] - '0' );
            ++p;
            count *= value;
        }
        const UInt32 elementSize = pointerDepth > 0 ? m_pointerSize : m_typeSizes[ typeIndex ];
        types.push_back( (UInt32) typeIndex );
        names.push_back( nameIndex );
        offsets.push_back( offset );
        elementSizes.push_back( elementSize );
        elementCounts.push_back( count );
        plainNames.push_back( CORE::CString( text + at, end - at ) );
        offset += elementSize * count;
    }
    m_typeSizes[ structType ] = offset;
    m_structTypes.push_back( structType );
    m_fieldTypes.push_back( types );
    m_fieldNames.push_back( names );
    m_fieldOffsets.push_back( offsets );
    m_fieldElementSizes.push_back( elementSizes );
    m_fieldElementCounts.push_back( elementCounts );
    m_fieldPlainNames.push_back( plainNames );
}

/*-------------------------------------------------------------------------*/

bool
CTestSdna::FindField( const CORE::CString& structName, const CORE::CString& path, UInt32& offset, UInt32& elementSize, UInt32& elementCount, CORE::CString& typeName ) const
{
    Int32 s = FindStruct( structName );
    offset = 0;
    const CORE::CString::StringVector parts = path.ParseElements( '.', false );
    for ( size_t p=0; p<parts.size(); ++p )
    {
        if ( s < 0 )
            return false;
        bool found = false;
        const Int32 current = s;
        for ( size_t f=0; f<m_fieldPlainNames[ current ].size() && !found; ++f )
        {
            if ( m_fieldPlainNames[ current ][ f ] != parts[ p ] )
                continue;
            found = true;
            offset += m_fieldOffsets[ current ][ f ];
            elementSize = m_fieldElementSizes[ current ][ f ];
            elementCount = m_fieldElementCounts[ current ][ f ];
            typeName = m_types[ m_fieldTypes[ current ][ f ] ];
            s = m_names[ m_fieldNames[ current ][ f ] ].C_String()[ 0 ] == '*' ? -1 : FindStruct( typeName );
        }
        if ( !found )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTestSdna::Serialize( CORE::CDynamicBuffer& out, bool isLittleEndian ) const
{
    GUCEF::vector< UInt8 > bytes;
    const char* const tag = "SDNA";
    for ( UInt32 i=0; i<4; ++i ) bytes.push_back( (UInt8) tag[ i ] );
    for ( UInt32 i=0; i<4; ++i ) bytes.push_back( (UInt8) "NAME"[ i ] );
    AppendNumber( bytes, m_names.size(), 4, isLittleEndian );
    for ( size_t n=0; n<m_names.size(); ++n )
        AppendText( bytes, m_names[ n ] );
    Align4( bytes );
    for ( UInt32 i=0; i<4; ++i ) bytes.push_back( (UInt8) "TYPE"[ i ] );
    AppendNumber( bytes, m_types.size(), 4, isLittleEndian );
    for ( size_t t=0; t<m_types.size(); ++t )
        AppendText( bytes, m_types[ t ] );
    Align4( bytes );
    for ( UInt32 i=0; i<4; ++i ) bytes.push_back( (UInt8) "TLEN"[ i ] );
    for ( size_t t=0; t<m_types.size(); ++t )
        AppendNumber( bytes, m_typeSizes[ t ], 2, isLittleEndian );
    Align4( bytes );
    for ( UInt32 i=0; i<4; ++i ) bytes.push_back( (UInt8) "STRC"[ i ] );
    AppendNumber( bytes, m_structTypes.size(), 4, isLittleEndian );
    for ( size_t s=0; s<m_structTypes.size(); ++s )
    {
        AppendNumber( bytes, (UInt32) m_structTypes[ s ], 2, isLittleEndian );
        AppendNumber( bytes, m_fieldTypes[ s ].size(), 2, isLittleEndian );
        for ( size_t f=0; f<m_fieldTypes[ s ].size(); ++f )
        {
            AppendNumber( bytes, m_fieldTypes[ s ][ f ], 2, isLittleEndian );
            AppendNumber( bytes, m_fieldNames[ s ][ f ], 2, isLittleEndian );
        }
    }
    out.CopyFrom( (UInt32) bytes.size(), &bytes[ 0 ] );
}

/*-------------------------------------------------------------------------*/

CTestStruct::CTestStruct( const CTestSdna& sdna, const CORE::CString& structName, bool isLittleEndian )
    : m_sdna( sdna )
    , m_structName( structName )
    , m_isLittleEndian( isLittleEndian )
    , m_bytes( sdna.GetStructSize( structName ), 0 )
{
}

const CORE::CString& CTestStruct::GetStructName( void ) const { return m_structName; }
const GUCEF::vector< UInt8 >& CTestStruct::GetBytes( void ) const { return m_bytes; }

void
CTestStruct::Put( UInt32 at, UInt64 value, UInt32 byteCount )
{
    if ( at + byteCount <= m_bytes.size() )
        PutNumber( m_bytes, at, value, byteCount, m_isLittleEndian );
}

CTestStruct&
CTestStruct::Int( const CORE::CString& path, Int64 value, UInt32 index )
{
    UInt32 offset = 0, size = 0, count = 0;
    CORE::CString type;
    if ( m_sdna.FindField( m_structName, path, offset, size, count, type ) && index < count )
        Put( offset + index * size, (UInt64) value, size );
    else
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTestStruct: no field " << path << " in " << m_structName );
    return *this;
}

CTestStruct&
CTestStruct::Float( const CORE::CString& path, Float64 value, UInt32 index )
{
    UInt32 offset = 0, size = 0, count = 0;
    CORE::CString type;
    if ( m_sdna.FindField( m_structName, path, offset, size, count, type ) && index < count )
        Put( offset + index * size, 4 == size ? (UInt64) FloatBits( (Float32) value ) : DoubleBits( value ), size );
    else
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTestStruct: no field " << path << " in " << m_structName );
    return *this;
}

CTestStruct&
CTestStruct::Floats( const CORE::CString& path, const Float32* values, UInt32 count )
{
    for ( UInt32 i=0; i<count; ++i )
        Float( path, values[ i ], i );
    return *this;
}

CTestStruct&
CTestStruct::Text( const CORE::CString& path, const CORE::CString& text )
{
    UInt32 offset = 0, size = 0, count = 0;
    CORE::CString type;
    if ( !m_sdna.FindField( m_structName, path, offset, size, count, type ) || text.Length() + 1 > count )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTestStruct: no room for " << text << " in " << path << " of " << m_structName );
        return *this;
    }
    for ( UInt32 i=0; i<text.Length(); ++i )
        m_bytes[ offset + i ] = (UInt8) text.C_String()[ i ];
    return *this;
}

CTestStruct&
CTestStruct::Pointer( const CORE::CString& path, UInt64 address, UInt32 index )
{
    return Int( path, (Int64) address, index );
}

/*-------------------------------------------------------------------------*/

CTestBytes::CTestBytes( bool isLittleEndian ) : m_isLittleEndian( isLittleEndian ) {}
const GUCEF::vector< UInt8 >& CTestBytes::GetBytes( void ) const { return m_bytes; }
void CTestBytes::Put( UInt64 value, UInt32 byteCount ) { AppendNumber( m_bytes, value, byteCount, m_isLittleEndian ); }
CTestBytes& CTestBytes::Byte( UInt32 value ) { Put( value, 1 ); return *this; }
CTestBytes& CTestBytes::Short( Int32 value ) { Put( (UInt64) (Int64) value, 2 ); return *this; }
CTestBytes& CTestBytes::Long( Int64 value ) { Put( (UInt64) value, 4 ); return *this; }
CTestBytes& CTestBytes::Float( Float32 value ) { Put( FloatBits( value ), 4 ); return *this; }
CTestBytes& CTestBytes::Pointer( UInt64 value, UInt32 pointerSize ) { Put( value, pointerSize ); return *this; }
CTestBytes& CTestBytes::Raw( const GUCEF::UInt8* bytes, UInt32 count ) { for ( UInt32 i=0; i<count; ++i ) m_bytes.push_back( bytes[ i ] ); return *this; }

/*-------------------------------------------------------------------------*/

CTestBlendFile::CTestBlendFile( UInt32 pointerSize, bool isLittleEndian, bool isLargeHeader, UInt32 version )
    : m_version( version )
    , m_isLittleEndian( isLittleEndian )
    , m_isLargeHeader( isLargeHeader )
    , m_sdna( pointerSize )
    , m_nextAddress( 0x1000 )
{
}

CTestSdna& CTestBlendFile::GetSdna( void ) { return m_sdna; }
const CTestSdna& CTestBlendFile::GetSdna( void ) const { return m_sdna; }
bool CTestBlendFile::IsLittleEndian( void ) const { return m_isLittleEndian; }
UInt32 CTestBlendFile::GetBlockCount( void ) const { return (UInt32) m_codes.size(); }

UInt64
CTestBlendFile::NewAddress( void )
{
    const UInt64 address = m_nextAddress;
    m_nextAddress += 0x1000;
    return address;
}

UInt64
CTestBlendFile::AddBlock( const char* code, const CORE::CString& structName, UInt64 count, const GUCEF::vector< UInt8 >& bytes, UInt64 address )
{
    const UInt64 old = 0 == address ? NewAddress() : address;
    m_codes.push_back( code );
    m_structNames.push_back( structName );
    m_addresses.push_back( old );
    m_counts.push_back( count );
    m_data.push_back( bytes );
    return old;
}

UInt64
CTestBlendFile::AddStruct( const char* code, const CTestStruct& item, UInt64 address )
{
    return AddBlock( code, item.GetStructName(), 1, item.GetBytes(), address );
}

UInt64
CTestBlendFile::AddRaw( const CTestBytes& bytes )
{
    return AddBlock( "DATA", CORE::CString::Empty, 1, bytes.GetBytes() );
}

UInt64
CTestBlendFile::AddStructs( const char* code, const GUCEF::vector< CTestStruct >& items )
{
    GUCEF::vector< UInt8 > bytes;
    for ( size_t i=0; i<items.size(); ++i )
        bytes.insert( bytes.end(), items[ i ].GetBytes().begin(), items[ i ].GetBytes().end() );
    return AddBlock( code, items.empty() ? CORE::CString::Empty : items[ 0 ].GetStructName(), items.size(), bytes );
}

/*-------------------------------------------------------------------------*/

void
CTestBlendFile::Serialize( CORE::CDynamicBuffer& out ) const
{
    GUCEF::vector< UInt8 > bytes;
    const UInt32 pointerSize = m_sdna.GetPointerSize();
    const char* const header = m_isLargeHeader ? "BLENDER17-01" : "BLENDER";
    for ( const char* h = header; '\0' != *h; ++h )
        bytes.push_back( (UInt8) *h );
    if ( !m_isLargeHeader )
        bytes.push_back( 4 == pointerSize ? '_' : '-' );
    bytes.push_back( m_isLittleEndian ? 'v' : 'V' );
    const CORE::CString digits = m_isLargeHeader ? CORE::CString( m_version < 1000 ? "0" : "" ) + CORE::UInt32ToString( m_version ) : CORE::UInt32ToString( m_version );
    for ( UInt32 i=0; i<digits.Length(); ++i )
        bytes.push_back( (UInt8) digits.C_String()[ i ] );

    GUCEF::vector< UInt8 > dna;
    {
        CORE::CDynamicBuffer record;
        m_sdna.Serialize( record, m_isLittleEndian );
        dna.assign( static_cast< const UInt8* >( record.GetConstBufferPtr() ), static_cast< const UInt8* >( record.GetConstBufferPtr() ) + record.GetDataSize() );
    }

    for ( size_t b=0; b<=m_codes.size() + 1; ++b )
    {
        const bool isDna = b == m_codes.size();
        const bool isEnd = b == m_codes.size() + 1;
        const char* code = isEnd ? "ENDB" : ( isDna ? "DNA1" : m_codes[ b ].C_String() );
        const UInt32 sdna = isDna || isEnd || m_structNames[ b ].IsNULLOrEmpty() ? 0 : (UInt32) m_sdna.FindStruct( m_structNames[ b ] );
        const GUCEF::vector< UInt8 >& data = isDna ? dna : ( isEnd ? dna : m_data[ b ] );
        const UInt64 length = isEnd ? 0 : data.size();
        const UInt64 old = isDna || isEnd ? 0 : m_addresses[ b ];
        const UInt64 count = isDna ? 1 : ( isEnd ? 0 : m_counts[ b ] );
        for ( UInt32 i=0; i<4; ++i )
            bytes.push_back( i < strlen( code ) ? (UInt8) code[ i ] : 0 );
        if ( m_isLargeHeader )
        {
            AppendNumber( bytes, sdna, 4, m_isLittleEndian );
            AppendNumber( bytes, old, 8, m_isLittleEndian );
            AppendNumber( bytes, length, 8, m_isLittleEndian );
            AppendNumber( bytes, count, 8, m_isLittleEndian );
        }
        else
        {
            AppendNumber( bytes, length, 4, m_isLittleEndian );
            AppendNumber( bytes, old, pointerSize, m_isLittleEndian );
            AppendNumber( bytes, sdna, 4, m_isLittleEndian );
            AppendNumber( bytes, count, 4, m_isLittleEndian );
        }
        if ( !isEnd )
            bytes.insert( bytes.end(), data.begin(), data.end() );
    }
    out.Clear( true );
    out.CopyFrom( (UInt32) bytes.size(), &bytes[ 0 ] );
}

/*-------------------------------------------------------------------------*/

CTestMeshData::CTestMeshData( void )
    : slotCount( 1 )
    , hasAutoSmooth( false )
    , smoothAngle( 3.14159265f )
    , hasVertexGroups( false )
    , groupNames()
    , vertexWeights()
    , key( 0 )
{
}

void
CTestMeshData::AddVertex( Float32 x, Float32 y, Float32 z )
{
    positions.push_back( x );
    positions.push_back( y );
    positions.push_back( z );
}

void
CTestMeshData::AddFace( UInt32 a, UInt32 b, UInt32 c, UInt32 d, Int32 slot )
{
    GUCEF::vector< UInt32 > face;
    face.push_back( a );
    face.push_back( b );
    face.push_back( c );
    if ( 0xFFFFFFFFu != d )
        face.push_back( d );
    faces.push_back( face );
    slots.push_back( slot );
    smooth.push_back( 0 );
}

UInt32
CTestMeshData::GetCornerCount( void ) const
{
    UInt32 count = 0;
    for ( size_t f=0; f<faces.size(); ++f )
        count += (UInt32) faces[ f ].size();
    return count;
}

CTestMeshData
CTestMeshData::Cube( void )
{
    CTestMeshData cube;
    for ( UInt32 v=0; v<8; ++v )
        cube.AddVertex( ( v & 1 ) ? 0.5f : -0.5f, ( v & 2 ) ? 0.5f : -0.5f, ( v & 4 ) ? 0.5f : -0.5f );
    // counter-clockwise seen from outside
    cube.AddFace( 0, 2, 3, 1 );     // -Z
    cube.AddFace( 4, 5, 7, 6 );     // +Z
    cube.AddFace( 0, 1, 5, 4 );     // -Y
    cube.AddFace( 2, 6, 7, 3 );     // +Y
    cube.AddFace( 0, 4, 6, 2 );     // -X
    cube.AddFace( 1, 3, 7, 5 );     // +X
    return cube;
}

CTestBlendOptions::CTestBlendOptions( void )
    : pointerSize( 8 )
    , isLittleEndian( true )
    , isLargeHeader( false )
    , version( 402 )
    , layout( MESHLAYOUT_ATTRIBUTE )
    , idNameLength( 66 )
    , hasLegacyScene( false )
{
}

/*-------------------------------------------------------------------------*/

CTestBlendBuilder::CTestBlendBuilder( const CTestBlendOptions& options )
    : m_options( options )
    , m_file( options.pointerSize, options.isLittleEndian, options.isLargeHeader, options.version )
    , m_objects()
    , m_objectSlots()
    , m_objectModifiers()
    , m_boneShapes()
    , m_layerCollections()
    , m_layerCollectionChildren()
    , m_hasScene( false )
    , m_sceneMaster( 0 )
    , m_sceneScale( 1.0f )
    , m_resolutionX( 0 )
    , m_resolutionY( 0 )
    , m_framesPerSecond( 0 )
    , m_frameRateBase( 1.0f )
{
    DefineStructs();
}

CTestBlendFile& CTestBlendBuilder::File( void ) { return m_file; }
const CTestBlendOptions& CTestBlendBuilder::GetOptions( void ) const { return m_options; }

/*-------------------------------------------------------------------------*/

void
CTestBlendBuilder::DefineStructs( void )
{
    CTestSdna& sdna = m_file.GetSdna();
    sdna.AddStruct( "Link", "void *next; void *prev;" );
    sdna.AddStruct( "ListBase", "void *first; void *last;" );
    sdna.AddStruct( "ID", "void *next; void *prev; ID *newid; Library *lib; char name[" + CORE::UInt32ToString( m_options.idNameLength ) + "]; short flag; int tag; int us;" );
    sdna.AddStruct( "Library", "ID id; char name[1024]; char filepath[1024];" );
    sdna.AddStruct( "CustomDataLayer", "int type; int offset; int flag; int active; char name[64]; void *data;" );
    sdna.AddStruct( "CustomData", "CustomDataLayer *layers; int totlayer; int maxlayer;" );
    sdna.AddStruct( "MVert", "float co[3]; short no[3]; char flag; char bweight;" );
    sdna.AddStruct( "MEdge", "int v1; int v2; char crease; char bweight; short flag;" );
    sdna.AddStruct( "MPoly", "int loopstart; int totloop; short mat_nr; char flag; char _pad;" );
    sdna.AddStruct( "MLoop", "int v; int e;" );
    sdna.AddStruct( "MLoopUV", "float uv[2]; int flag;" );
    sdna.AddStruct( "MFace", "uint v1; uint v2; uint v3; uint v4; short mat_nr; char edcode; char flag;" );
    sdna.AddStruct( "MTFace", "float uv[4][2]; void *tpage; char flag; char transp; short mode; short tile; short unwrap;" );
    sdna.AddStruct( "MDeformWeight", "int def_nr; float weight;" );
    sdna.AddStruct( "MDeformVert", "MDeformWeight *dw; int totweight; int flag;" );
    sdna.AddStruct( "bDeformGroup", "bDeformGroup *next; bDeformGroup *prev; char name[64]; char flag;" );
    sdna.AddStruct( "KeyBlock", "KeyBlock *next; KeyBlock *prev; float curval; short type; short relative; short flag; int totelem; void *data; char name[64]; char vgroup[64]; float slidermin; float slidermax;" );

    // animation: the data of the animated datablocks, the actions with their curves, the strips of the NLA. The layered actions
    // of Blender 4.2 (bindings), 4.4 and 5.0 (slots) have the arrays that the version names.
    const bool hasBindings = m_options.version >= 402 && m_options.version < 404;
    const bool hasSlots = m_options.version >= 404;
    const CORE::CString slotWord = hasBindings ? "binding" : "slot";
    const CORE::CString slotName = hasBindings ? "name" : "identifier";
    sdna.AddStruct( "FModifier", "FModifier *next; FModifier *prev; void *data; short type;" );
    sdna.AddStruct( "FMod_Cycles", "short before_mode; short after_mode; short before_cycles; short after_cycles;" );
    sdna.AddStruct( "BezTriple", "float vec[3][3]; float tilt; float weight; float radius; char ipo; char h1; char h2; char f1; char f2; char f3; char hide; char easing; float back; float amplitude; float period; char auto_handle_type; char _pad[3];" );
    sdna.AddStruct( "FPoint", "float vec[2]; int flag; int _pad;" );
    sdna.AddStruct( "bActionGroup", "bActionGroup *next; bActionGroup *prev; char name[64];" );
    sdna.AddStruct( "FCurve", "FCurve *next; FCurve *prev; bActionGroup *grp; char *rna_path; int array_index; short flag; short extend; int totvert; BezTriple *bezt; FPoint *fpt; ListBase modifiers;" );
    if ( hasBindings || hasSlots )
    {
        sdna.AddStruct( "ActionSlot", "int handle; char " + slotName + "[66];" );
        sdna.AddStruct( "ActionChannelbag", "int " + slotWord + "_handle; int fcurve_array_num; FCurve **fcurve_array;" );
        sdna.AddStruct( "ActionStripKeyframeData", "int channelbag_array_num; ActionChannelbag **channelbag_array;" );
        sdna.AddStruct( "ActionStrip", "int data_index; short type;" );
        sdna.AddStruct( "ActionLayer", "int strip_array_num; ActionStrip **strip_array;" );
        sdna.AddStruct( "bAction", "ID id; ListBase curves; int idroot; int " + slotWord + "_array_num; ActionSlot **" + slotWord + "_array; int layer_array_num; ActionLayer **layer_array; "
                                   "int strip_keyframe_data_array_num; ActionStripKeyframeData **strip_keyframe_data_array;" );
    }
    else
        sdna.AddStruct( "bAction", "ID id; ListBase curves; int idroot;" );
    sdna.AddStruct( "NlaStrip", "NlaStrip *next; NlaStrip *prev; bAction *act; float start; float end; float actstart; float actend; float scale; float repeat; short type; short blendmode; float influence; float blendin; float blendout; char name[64]; int action_slot_handle;" );
    sdna.AddStruct( "NlaTrack", "NlaTrack *next; NlaTrack *prev; ListBase strips;" );
    sdna.AddStruct( "AnimData", "bAction *action; int " + slotWord + "_handle; ListBase nla_tracks;" );
    sdna.AddStruct( "Key", "ID id; ListBase block; short type; AnimData *adt;" );

    // armatures: the bones as a tree, the pose with the channels that hold the values of the properties
    sdna.AddStruct( "Bone", "Bone *next; Bone *prev; Bone *parent; ListBase childbase; char name[64]; float arm_mat[4][4]; float head[3]; float tail[3]; float length; int flag;" );
    sdna.AddStruct( "bArmature", "ID id; ListBase bonebase;" );
    sdna.AddStruct( "RenderData", "short frs_sec; float frs_sec_base; int xsch; int ysch;" );
    sdna.AddStruct( "UnitSettings", "float scale_length; char system; char system_rotation; short flag;" );
    if ( MESHLAYOUT_ATTRIBUTE == m_options.layout )
        sdna.AddStruct( "Mesh", "ID id; Material **mat; int totvert; int totedge; int totpoly; int totloop; int *poly_offset_indices; CustomData vdata; CustomData edata; CustomData pdata; CustomData ldata; "
                                "short flag; short totcol; float smoothresh; char *active_color_attribute; Key *key; MDeformVert *dvert; ListBase vertex_group_names;" );
    else
    if ( MESHLAYOUT_POLYGON == m_options.layout )
        sdna.AddStruct( "Mesh", "ID id; Material **mat; int totvert; int totedge; int totpoly; int totloop; CustomData vdata; CustomData edata; CustomData pdata; CustomData ldata; "
                                "short flag; short totcol; float smoothresh; Key *key; MDeformVert *dvert; ListBase vertex_group_names;" );
    else
        sdna.AddStruct( "Mesh", "ID id; Material **mat; int totvert; int totedge; int totface; MVert *mvert; MEdge *medge; MFace *mface; MTFace *mtface; CustomData vdata; CustomData edata; CustomData fdata; "
                                "short flag; short totcol; float smoothresh; Key *key; ListBase vertex_group_names;" );
    sdna.AddStruct( "ModifierData", "ModifierData *next; ModifierData *prev; int type; int mode; char name[64];" );
    sdna.AddStruct( "ArmatureModifierData", "ModifierData modifier; Object *object;" );
    sdna.AddStruct( "SubsurfModifierData", "ModifierData modifier; short subdivType; short levels; short renderLevels; short flags;" );
    sdna.AddStruct( "MirrorModifierData", "ModifierData modifier; short axis; short flag; float tolerance; float bisect_threshold; Object *mirror_ob;" );
    sdna.AddStruct( "ArrayModifierData", "ModifierData modifier; Object *start_cap; Object *end_cap; Object *curve_ob; Object *offset_ob; float offset[3]; float scale[3]; float length; float merge_dist; int fit_type; int offset_type; int flags; int count;" );
    sdna.AddStruct( "SolidifyModifierData", "ModifierData modifier; char defgrp_name[64]; float offset; float offset_fac; float offset_fac_vg; int mode; int nonmanifold_offset_mode; int nonmanifold_boundary_mode; int flag;" );
    sdna.AddStruct( "WeightedNormalModifierData", "ModifierData modifier; char defgrp_name[64]; int mode; int flag; int weight; float thresh;" );
    sdna.AddStruct( "DisplaceModifierData", "ModifierData modifier; Tex *texture; Object *map_object; char defgrp_name[64]; char uvlayer_name[64]; int texmapping; float strength; int direction; float midlevel; int space; short flag;" );
    sdna.AddStruct( "Lamp", "ID id; short type; short flag; float r; float g; float b; float energy; float spotsize; float spotblend; short area_shape; short pad1; float area_size; float area_sizey; float radius;" );
    sdna.AddStruct( "Camera", "ID id; char type; char dtx; short flag; float clipsta; float clipend; float lens; float ortho_scale; float sensor_x; float sensor_y; float shiftx; float shifty; char sensor_fit; char pad[3];" );
    sdna.AddStruct( "bPoseChannel", "bPoseChannel *next; bPoseChannel *prev; Object *custom; char name[64]; float loc[3]; float scale[3]; float eul[3]; float quat[4]; float rotAxis[3]; float rotAngle; short rotmode;" );
    sdna.AddStruct( "bPose", "ListBase chanbase;" );
    sdna.AddStruct( "Object", "ID id; short type; short partype; void *data; Object *parent; Material **mat; char *matbits; int totcol; float loc[3]; float dloc[3]; float size[3]; float dscale[3]; "
                              "float rot[3]; float drot[3]; float quat[4]; float dquat[4]; float rotAxis[3]; float drotAxis[3]; float rotAngle; float drotAngle; float parentinv[4][4]; "
                              "short rotmode; short restrictflag; short transflag; ListBase modifiers; bPose *pose; Collection *instance_collection; char parsubstr[64]; AnimData *adt; ListBase defbase;" );
    sdna.AddStruct( "CollectionObject", "CollectionObject *next; CollectionObject *prev; Object *ob;" );
    sdna.AddStruct( "CollectionChild", "CollectionChild *next; CollectionChild *prev; Collection *collection;" );
    sdna.AddStruct( "Collection", "ID id; ListBase gobject; ListBase children; float instance_offset[3]; uchar flag;" );
    sdna.AddStruct( "LayerCollection", "LayerCollection *next; LayerCollection *prev; Collection *collection; short flag; ListBase layer_collections;" );
    sdna.AddStruct( "ViewLayer", "ViewLayer *next; ViewLayer *prev; char name[64]; ListBase layer_collections;" );
    if ( m_options.hasLegacyScene )
    {
        sdna.AddStruct( "Base", "Base *next; Base *prev; int lay; int selcol; int flag; short sx; short sy; Object *object;" );
        sdna.AddStruct( "Scene", "ID id; Object *camera; Scene *set; ListBase base; int lay; UnitSettings unit; RenderData r;" );
    }
    else
        sdna.AddStruct( "Scene", "ID id; Collection *master_collection; ListBase view_layers; UnitSettings unit; RenderData r;" );
    sdna.AddStruct( "PackedFile", "int size; int seek; void *data;" );
    sdna.AddStruct( "ImagePackedFile", "ImagePackedFile *next; ImagePackedFile *prev; PackedFile *packedfile; char filepath[1024];" );
    sdna.AddStruct( "ColorManagedColorspaceSettings", "char name[64];" );
    sdna.AddStruct( "Tex", "ID id; short imaflag; short flag; short type; short extend; float cropxmin; float cropymin; float cropxmax; float cropymax; short xrepeat; short yrepeat; float bright; float contrast; float saturation; float rfac; float gfac; float bfac; Image *ima; void *coba;" );
    sdna.AddStruct( "Image", "ID id; char filepath[1024]; short source; ListBase packedfiles; char alpha_mode; ColorManagedColorspaceSettings colorspace_settings;" );
    sdna.AddStruct( "bNodeSocketValueRGBA", "float value[4];" );
    sdna.AddStruct( "bNodeSocketValueFloat", "float value;" );
    sdna.AddStruct( "bNodeSocketValueVector", "int subtype; float value[3];" );
    sdna.AddStruct( "bNodeSocketValueInt", "int subtype; int value;" );
    sdna.AddStruct( "bNodeSocketValueBoolean", "char value;" );
    sdna.AddStruct( "bNodeSocket", "bNodeSocket *next; bNodeSocket *prev; char identifier[64]; char name[64]; void *default_value;" );
    sdna.AddStruct( "NodeTexImage", "int color_space; int projection; float projection_blend; int interpolation; int extension;" );
    sdna.AddStruct( "TexMapping", "float loc[3]; float rot[3]; float size[3]; int type;" );
    sdna.AddStruct( "NodeShaderMix", "char data_type; char factor_mode; char clamp_factor; char clamp_result; char blend_type;" );
    sdna.AddStruct( "NodeShaderNormalMap", "int space; char uv_map[64];" );
    sdna.AddStruct( "NodeShaderUVMap", "char uv_map[64];" );
    sdna.AddStruct( "bNode", "bNode *next; bNode *prev; char idname[64]; ListBase inputs; ListBase outputs; ID *id; int flag; short custom1; short custom2; void *storage;" );
    sdna.AddStruct( "bNodeLink", "bNodeLink *next; bNodeLink *prev; bNode *fromnode; bNode *tonode; bNodeSocket *fromsock; bNodeSocket *tosock;" );
    sdna.AddStruct( "bNodeTree", "ID id; ListBase nodes; ListBase links;" );
    sdna.AddStruct( "MTex", "short texco; short mapto; void *tex;" );
    sdna.AddStruct( "Material", "ID id; float r; float g; float b; float a; bNodeTree *nodetree; char use_nodes; short flag; char surface_render_method; float alpha_threshold; char blend_method; char blend_flag; float alpha; MTex *mtex[18];" );
}

/*-------------------------------------------------------------------------*/

CTestStruct
CTestBlendBuilder::IdStruct( const CORE::CString& structName, const char* code, const CORE::CString& name )
{
    CTestStruct item( m_file.GetSdna(), structName, m_options.isLittleEndian );
    item.Text( "id.name", CORE::CString( code ) + name );
    item.Int( "id.us", 1 );
    return item;
}

/*-------------------------------------------------------------------------*/

UInt64
CTestBlendBuilder::AddList( const char* code, GUCEF::vector< CTestStruct >& items, UInt64& last )
{
    GUCEF::vector< UInt64 > addresses;
    for ( size_t i=0; i<items.size(); ++i )
        addresses.push_back( m_file.NewAddress() );
    for ( size_t i=0; i<items.size(); ++i )
    {
        items[ i ].Pointer( "next", i + 1 < items.size() ? addresses[ i + 1 ] : 0 );
        items[ i ].Pointer( "prev", i > 0 ? addresses[ i - 1 ] : 0 );
        m_file.AddStruct( code, items[ i ], addresses[ i ] );
    }
    last = items.empty() ? 0 : addresses.back();
    return items.empty() ? 0 : addresses.front();
}

/*-------------------------------------------------------------------------*/

void
CTestBlendBuilder::AddCustomDataLayer( GUCEF::vector< CTestStruct >& layers, UInt32 type, const CORE::CString& name, UInt64 data )
{
    CTestStruct layer( m_file.GetSdna(), "CustomDataLayer", m_options.isLittleEndian );
    layer.Int( "type", type );
    layer.Text( "name", name );
    layer.Pointer( "data", data );
    layers.push_back( layer );
}

/*-------------------------------------------------------------------------*/

void
CTestBlendBuilder::SetCustomData( CTestStruct& mesh, const CORE::CString& field, const GUCEF::vector< CTestStruct >& layers )
{
    if ( layers.empty() )
        return;
    mesh.Pointer( field + ".layers", m_file.AddStructs( "DATA", layers ) );
    mesh.Int( field + ".totlayer", (Int64) layers.size() );
}

/*-------------------------------------------------------------------------*/

UInt64
CTestBlendBuilder::AddMesh( const CORE::CString& name, const CTestMeshData& mesh, const GUCEF::vector< UInt64 >& materials )
{
    const bool little = m_options.isLittleEndian;
    CTestStruct item = IdStruct( "Mesh", "ME", name );
    const UInt32 vertCount = (UInt32) mesh.positions.size() / 3;
    const UInt32 faceCount = (UInt32) mesh.faces.size();
    const UInt32 cornerCount = mesh.GetCornerCount();
    item.Int( "totvert", vertCount );
    item.Int( "totcol", (Int64) materials.size() );
    item.Int( "flag", mesh.hasAutoSmooth ? ( 1 << 5 ) : 0 );
    item.Float( "smoothresh", mesh.smoothAngle );
    if ( !materials.empty() )
    {
        CTestBytes pointers( little );
        for ( size_t m=0; m<materials.size(); ++m )
            pointers.Pointer( materials[ m ], m_options.pointerSize );
        item.Pointer( "mat", m_file.AddRaw( pointers ) );
    }

    // the unique edges of the faces, and the edge of every corner
    GUCEF::map< UInt64, UInt32 > edgeIndex;
    GUCEF::vector< UInt32 > edgeA, edgeB, cornerEdge;
    for ( UInt32 f=0; f<faceCount; ++f )
        for ( size_t c=0; c<mesh.faces[ f ].size(); ++c )
        {
            const UInt32 a = mesh.faces[ f ][ c ], b = mesh.faces[ f ][ ( c + 1 ) % mesh.faces[ f ].size() ];
            const UInt64 key = a < b ? ( (UInt64) a << 32 ) | b : ( (UInt64) b << 32 ) | a;
            if ( edgeIndex.find( key ) == edgeIndex.end() )
            {
                edgeIndex[ key ] = (UInt32) edgeA.size();
                edgeA.push_back( a );
                edgeB.push_back( b );
            }
            cornerEdge.push_back( edgeIndex[ key ] );
        }
    GUCEF::vector< UInt8 > edgeIsSharp( edgeA.size(), 0 );
    for ( size_t s=0; s+1<mesh.sharpEdges.size(); s+=2 )
    {
        const UInt32 a = mesh.sharpEdges[ s ], b = mesh.sharpEdges[ s + 1 ];
        const UInt64 key = a < b ? ( (UInt64) a << 32 ) | b : ( (UInt64) b << 32 ) | a;
        if ( edgeIndex.find( key ) != edgeIndex.end() )
            edgeIsSharp[ edgeIndex[ key ] ] = 1;
    }
    item.Int( "totedge", (Int64) edgeA.size() );

    GUCEF::vector< CTestStruct > vdata, edata, pdata, ldata, fdata;

    if ( MESHLAYOUT_ATTRIBUTE == m_options.layout )
    {
        item.Int( "totpoly", faceCount );
        item.Int( "totloop", cornerCount );
        CTestBytes positions( little );
        for ( size_t p=0; p<mesh.positions.size(); ++p )
            positions.Float( mesh.positions[ p ] );
        AddCustomDataLayer( vdata, 48, "position", m_file.AddRaw( positions ) );

        CTestBytes edgeVerts( little ), sharpEdge( little );
        bool anySharp = false;
        for ( size_t e=0; e<edgeA.size(); ++e )
        {
            edgeVerts.Long( edgeA[ e ] ).Long( edgeB[ e ] );
            sharpEdge.Byte( edgeIsSharp[ e ] );
            anySharp = anySharp || 0 != edgeIsSharp[ e ];
        }
        AddCustomDataLayer( edata, 46, ".edge_verts", m_file.AddRaw( edgeVerts ) );
        if ( anySharp )
            AddCustomDataLayer( edata, 50, "sharp_edge", m_file.AddRaw( sharpEdge ) );

        CTestBytes offsets( little ), slots( little ), flat( little ), cornerVerts( little );
        UInt32 at = 0;
        bool anyFlat = false, anySlot = false;
        for ( UInt32 f=0; f<faceCount; ++f )
        {
            offsets.Long( at );
            at += (UInt32) mesh.faces[ f ].size();
            slots.Long( mesh.slots[ f ] );
            flat.Byte( mesh.smooth[ f ] ? 0 : 1 );
            anyFlat = anyFlat || !mesh.smooth[ f ];
            anySlot = anySlot || 0 != mesh.slots[ f ];
            for ( size_t c=0; c<mesh.faces[ f ].size(); ++c )
                cornerVerts.Long( mesh.faces[ f ][ c ] );
        }
        offsets.Long( at );
        item.Pointer( "poly_offset_indices", m_file.AddRaw( offsets ) );
        if ( anySlot )
            AddCustomDataLayer( pdata, 11, "material_index", m_file.AddRaw( slots ) );
        if ( anyFlat )
            AddCustomDataLayer( pdata, 50, "sharp_face", m_file.AddRaw( flat ) );
        AddCustomDataLayer( ldata, 11, ".corner_vert", m_file.AddRaw( cornerVerts ) );

        for ( UInt32 set=0; set<2; ++set )
        {
            const GUCEF::vector< Float32 >& uvs = 0 == set ? mesh.uvs : mesh.uvs2;
            if ( uvs.empty() )
                continue;
            CTestBytes uv( little );
            for ( size_t i=0; i<uvs.size(); ++i )
                uv.Float( uvs[ i ] );
            AddCustomDataLayer( ldata, 49, 0 == set ? "UVMap" : "Second", m_file.AddRaw( uv ) );
        }
        for ( size_t set=0; set<mesh.moreUvs.size(); ++set )
        {
            CTestBytes uv( little );
            for ( size_t i=0; i<mesh.moreUvs[ set ].size(); ++i )
                uv.Float( mesh.moreUvs[ set ][ i ] );
            AddCustomDataLayer( ldata, 49, "Extra" + CORE::UInt32ToString( (UInt32) set ), m_file.AddRaw( uv ) );
        }
        if ( !mesh.customNormals.empty() )
        {
            CTestBytes normals( little );
            for ( size_t i=0; i<mesh.customNormals.size(); ++i )
                normals.Short( mesh.customNormals[ i ] );
            AddCustomDataLayer( ldata, 41, "", m_file.AddRaw( normals ) );
        }
        if ( !mesh.byteColours.empty() )
        {
            CTestBytes colours( little );
            colours.Raw( &mesh.byteColours[ 0 ], (UInt32) mesh.byteColours.size() );
            AddCustomDataLayer( ldata, 17, "Col", m_file.AddRaw( colours ) );
            CTestBytes active( little );
            active.Raw( reinterpret_cast< const UInt8* >( "Col" ), 4 );
            item.Pointer( "active_color_attribute", m_file.AddRaw( active ) );
        }
    }
    else
    if ( MESHLAYOUT_POLYGON == m_options.layout )
    {
        item.Int( "totpoly", faceCount );
        item.Int( "totloop", cornerCount );
        GUCEF::vector< CTestStruct > verts, edges, polys, loops;
        for ( UInt32 v=0; v<vertCount; ++v )
        {
            CTestStruct vert( m_file.GetSdna(), "MVert", little );
            vert.Floats( "co", &mesh.positions[ v * 3 ], 3 );
            verts.push_back( vert );
        }
        for ( size_t e=0; e<edgeA.size(); ++e )
        {
            CTestStruct edge( m_file.GetSdna(), "MEdge", little );
            edge.Int( "v1", edgeA[ e ] ).Int( "v2", edgeB[ e ] ).Int( "flag", edgeIsSharp[ e ] ? ( 1 << 9 ) : 0 );
            edges.push_back( edge );
        }
        UInt32 at = 0, corner = 0;
        for ( UInt32 f=0; f<faceCount; ++f )
        {
            CTestStruct poly( m_file.GetSdna(), "MPoly", little );
            poly.Int( "loopstart", at ).Int( "totloop", (Int64) mesh.faces[ f ].size() ).Int( "mat_nr", mesh.slots[ f ] ).Int( "flag", mesh.smooth[ f ] ? 1 : 0 );
            polys.push_back( poly );
            at += (UInt32) mesh.faces[ f ].size();
            for ( size_t c=0; c<mesh.faces[ f ].size(); ++c, ++corner )
            {
                CTestStruct loop( m_file.GetSdna(), "MLoop", little );
                loop.Int( "v", mesh.faces[ f ][ c ] ).Int( "e", cornerEdge[ corner ] );
                loops.push_back( loop );
            }
        }
        AddCustomDataLayer( vdata, 0, "", m_file.AddStructs( "DATA", verts ) );
        if ( !edges.empty() )
            AddCustomDataLayer( edata, 3, "", m_file.AddStructs( "DATA", edges ) );
        AddCustomDataLayer( pdata, 25, "", m_file.AddStructs( "DATA", polys ) );
        AddCustomDataLayer( ldata, 26, "", m_file.AddStructs( "DATA", loops ) );
        for ( UInt32 set=0; set<2; ++set )
        {
            const GUCEF::vector< Float32 >& uvs = 0 == set ? mesh.uvs : mesh.uvs2;
            if ( uvs.empty() )
                continue;
            GUCEF::vector< CTestStruct > loopUvs;
            for ( UInt32 c=0; c<cornerCount; ++c )
            {
                CTestStruct loopUv( m_file.GetSdna(), "MLoopUV", little );
                loopUv.Floats( "uv", &uvs[ c * 2 ], 2 );
                loopUvs.push_back( loopUv );
            }
            AddCustomDataLayer( ldata, 16, 0 == set ? "UVMap" : "Second", m_file.AddStructs( "DATA", loopUvs ) );
        }
        if ( !mesh.customNormals.empty() )
        {
            CTestBytes normals( little );
            for ( size_t i=0; i<mesh.customNormals.size(); ++i )
                normals.Short( mesh.customNormals[ i ] );
            AddCustomDataLayer( ldata, 41, "", m_file.AddRaw( normals ) );
        }
    }
    else
    {
        // tessellated faces: triangles and quads only
        item.Int( "totface", faceCount );
        GUCEF::vector< CTestStruct > verts, edges, faces, tfaces;
        for ( UInt32 v=0; v<vertCount; ++v )
        {
            CTestStruct vert( m_file.GetSdna(), "MVert", little );
            vert.Floats( "co", &mesh.positions[ v * 3 ], 3 );
            verts.push_back( vert );
        }
        for ( size_t e=0; e<edgeA.size(); ++e )
        {
            CTestStruct edge( m_file.GetSdna(), "MEdge", little );
            edge.Int( "v1", edgeA[ e ] ).Int( "v2", edgeB[ e ] ).Int( "flag", edgeIsSharp[ e ] ? ( 1 << 9 ) : 0 );
            edges.push_back( edge );
        }
        UInt32 corner = 0;
        for ( UInt32 f=0; f<faceCount; ++f )
        {
            CTestStruct face( m_file.GetSdna(), "MFace", little );
            const GUCEF::vector< UInt32 >& vs = mesh.faces[ f ];
            face.Int( "v1", vs[ 0 ] ).Int( "v2", vs[ 1 ] ).Int( "v3", vs[ 2 ] ).Int( "v4", vs.size() > 3 ? vs[ 3 ] : 0 ).Int( "mat_nr", mesh.slots[ f ] ).Int( "flag", mesh.smooth[ f ] ? 1 : 0 );
            faces.push_back( face );
            CTestStruct tface( m_file.GetSdna(), "MTFace", little );
            if ( !mesh.uvs.empty() )
                for ( size_t c=0; c<vs.size(); ++c )
                    tface.Float( "uv", mesh.uvs[ ( corner + c ) * 2 ], (UInt32) c * 2 ).Float( "uv", mesh.uvs[ ( corner + c ) * 2 + 1 ], (UInt32) c * 2 + 1 );
            tfaces.push_back( tface );
            corner += (UInt32) vs.size();
        }
        item.Pointer( "mvert", m_file.AddStructs( "DATA", verts ) );
        if ( !edges.empty() )
            item.Pointer( "medge", m_file.AddStructs( "DATA", edges ) );
        item.Pointer( "mface", m_file.AddStructs( "DATA", faces ) );
        if ( !mesh.uvs.empty() )
            item.Pointer( "mtface", m_file.AddStructs( "DATA", tfaces ) );
    }

    item.Pointer( "key", mesh.key );
    if ( !mesh.groupNames.empty() )
    {
        GUCEF::vector< CTestStruct > groups;
        for ( size_t g=0; g<mesh.groupNames.size(); ++g )
        {
            CTestStruct group( m_file.GetSdna(), "bDeformGroup", little );
            group.Text( "name", mesh.groupNames[ g ] );
            groups.push_back( group );
        }
        UInt64 last = 0;
        const UInt64 first = AddList( "DATA", groups, last );
        item.Pointer( "vertex_group_names.first", first ).Pointer( "vertex_group_names.last", last );
    }
    if ( !mesh.vertexWeights.empty() )
    {
        // one MDeformVert per vertex, each with the weights of the groups that it is in
        GUCEF::vector< CTestStruct > verts;
        for ( size_t v=0; v<mesh.vertexWeights.size(); ++v )
        {
            GUCEF::vector< CTestStruct > weights;
            for ( size_t g=0; g<mesh.vertexWeights[ v ].size(); ++g )
                if ( mesh.vertexWeights[ v ][ g ] > 0.0f )
                {
                    CTestStruct weight( m_file.GetSdna(), "MDeformWeight", little );
                    weight.Int( "def_nr", (Int64) g ).Float( "weight", mesh.vertexWeights[ v ][ g ] );
                    weights.push_back( weight );
                }
            CTestStruct vert( m_file.GetSdna(), "MDeformVert", little );
            vert.Int( "totweight", (Int64) weights.size() );
            if ( !weights.empty() )
                vert.Pointer( "dw", m_file.AddStructs( "DATA", weights ) );
            verts.push_back( vert );
        }
        const UInt64 dvert = m_file.AddStructs( "DATA", verts );
        if ( MESHLAYOUT_ATTRIBUTE == m_options.layout )
            AddCustomDataLayer( vdata, 2, "", dvert );
        else
            item.Pointer( "dvert", dvert );
    }

    SetCustomData( item, "vdata", vdata );
    SetCustomData( item, "edata", edata );
    SetCustomData( item, "pdata", pdata );
    SetCustomData( item, "ldata", ldata );
    if ( mesh.hasVertexGroups )
    {
        CTestBytes weights( little );
        weights.Long( 0 ).Long( 0 ).Long( 0 ).Long( 0 );
        item.Pointer( "dvert", m_file.AddRaw( weights ) );
    }
    return m_file.AddStruct( "ME", item );
}

/*-------------------------------------------------------------------------*/

UInt64
CTestBlendBuilder::AddImage( const CORE::CString& name, const CORE::CString& filePath, const GUCEF::vector< UInt8 >* packedBytes, Int32 alphaMode, const CORE::CString& colourSpace )
{
    CTestStruct image = IdStruct( "Image", "IM", name );
    if ( !colourSpace.IsNULLOrEmpty() )
        image.Text( "colorspace_settings.name", colourSpace );
    image.Int( "alpha_mode", alphaMode );
    image.Text( "filepath", filePath );
    image.Int( "source", 1 );
    if ( GUCEF_NULL != packedBytes )
    {
        CTestStruct packed( m_file.GetSdna(), "PackedFile", m_options.isLittleEndian );
        packed.Int( "size", (Int64) packedBytes->size() );
        CTestBytes content( m_options.isLittleEndian );
        content.Raw( &(*packedBytes)[ 0 ], (UInt32) packedBytes->size() );
        packed.Pointer( "data", m_file.AddBlock( "DATA", CORE::CString::Empty, packedBytes->size(), content.GetBytes() ) );
        CTestStruct entry( m_file.GetSdna(), "ImagePackedFile", m_options.isLittleEndian );
        entry.Text( "filepath", filePath );
        entry.Pointer( "packedfile", m_file.AddStruct( "DATA", packed ) );
        GUCEF::vector< CTestStruct > entries;
        entries.push_back( entry );
        UInt64 last = 0;
        const UInt64 first = AddList( "DATA", entries, last );
        image.Pointer( "packedfiles.first", first ).Pointer( "packedfiles.last", last );
    }
    return m_file.AddStruct( "IM", image );
}

/*-------------------------------------------------------------------------*/

UInt64
CTestBlendBuilder::AddMaterial( const CORE::CString& name, Float32 r, Float32 g, Float32 b, UInt64 image, bool useNodes )
{
    CTestStruct material = IdStruct( "Material", "MA", name );
    material.Float( "r", r ).Float( "g", g ).Float( "b", b ).Float( "a", 1.0 ).Float( "alpha", 1.0 );
    if ( 0 == image && !useNodes )
        return m_file.AddStruct( "MA", material );

    const bool little = m_options.isLittleEndian;
    // the Principled BSDF node with the sockets that are read, and an Image Texture node when there is an image
    GUCEF::vector< CTestStruct > sockets;
    const char* const names[ 3 ] = { "Base Color", "Metallic", "Roughness" };
    for ( UInt32 s=0; s<3; ++s )
    {
        CTestStruct socket( m_file.GetSdna(), "bNodeSocket", little );
        socket.Text( "identifier", names[ s ] ).Text( "name", names[ s ] );
        if ( 0 == s )
        {
            CTestStruct value( m_file.GetSdna(), "bNodeSocketValueRGBA", little );
            const Float32 rgba[ 4 ] = { r, g, b, 1.0f };
            value.Floats( "value", rgba, 4 );
            socket.Pointer( "default_value", m_file.AddStruct( "DATA", value ) );
        }
        else
        {
            CTestStruct value( m_file.GetSdna(), "bNodeSocketValueFloat", little );
            value.Float( "value", 1 == s ? 0.25 : 0.75 );
            socket.Pointer( "default_value", m_file.AddStruct( "DATA", value ) );
        }
        sockets.push_back( socket );
    }
    // the first socket gets its address before the list is written, to be the target of the link
    GUCEF::vector< UInt64 > socketAddresses;
    for ( size_t s=0; s<sockets.size(); ++s )
        socketAddresses.push_back( m_file.NewAddress() );
    for ( size_t s=0; s<sockets.size(); ++s )
    {
        sockets[ s ].Pointer( "next", s + 1 < sockets.size() ? socketAddresses[ s + 1 ] : 0 );
        sockets[ s ].Pointer( "prev", s > 0 ? socketAddresses[ s - 1 ] : 0 );
        m_file.AddStruct( "DATA", sockets[ s ], socketAddresses[ s ] );
    }
    CTestStruct principled( m_file.GetSdna(), "bNode", little );
    principled.Text( "idname", "ShaderNodeBsdfPrincipled" ).Pointer( "inputs.first", socketAddresses.front() ).Pointer( "inputs.last", socketAddresses.back() );
    GUCEF::vector< CTestStruct > nodes;
    nodes.push_back( principled );
    UInt64 imageNodeAddress = 0;
    if ( 0 != image )
    {
        CTestStruct textureNode( m_file.GetSdna(), "bNode", little );
        textureNode.Text( "idname", "ShaderNodeTexImage" ).Pointer( "id", image );
        nodes.push_back( textureNode );
    }
    UInt64 lastNode = 0;
    const UInt64 firstNode = AddList( "DATA", nodes, lastNode );
    imageNodeAddress = lastNode;

    CTestStruct tree( m_file.GetSdna(), "bNodeTree", little );
    tree.Pointer( "nodes.first", firstNode ).Pointer( "nodes.last", lastNode );
    if ( 0 != image )
    {
        CTestStruct link( m_file.GetSdna(), "bNodeLink", little );
        link.Pointer( "fromnode", imageNodeAddress ).Pointer( "tonode", firstNode ).Pointer( "tosock", socketAddresses.front() );
        GUCEF::vector< CTestStruct > links;
        links.push_back( link );
        UInt64 lastLink = 0;
        const UInt64 firstLink = AddList( "DATA", links, lastLink );
        tree.Pointer( "links.first", firstLink ).Pointer( "links.last", lastLink );
    }
    material.Pointer( "nodetree", m_file.AddStruct( "DATA", tree ) );
    material.Int( "use_nodes", 1 );
    return m_file.AddStruct( "MA", material );
}

/*-------------------------------------------------------------------------*/

UInt64
CTestBlendBuilder::AddNodeMaterial( const CORE::CString& name, Float32 r, Float32 g, Float32 b, UInt64 tree, Int32 blendMethod, Float32 alphaThreshold, Int32 blendFlag, Int32 surfaceRenderMethod )
{
    CTestStruct material = IdStruct( "Material", "MA", name );
    material.Float( "r", r ).Float( "g", g ).Float( "b", b ).Float( "a", 1.0 );
    material.Pointer( "nodetree", tree ).Int( "use_nodes", 1 );
    material.Int( "blend_method", blendMethod ).Float( "alpha_threshold", alphaThreshold ).Int( "blend_flag", blendFlag ).Int( "surface_render_method", surfaceRenderMethod );
    return m_file.AddStruct( "MA", material );
}

/*-------------------------------------------------------------------------*/

UInt64
CTestBlendBuilder::AddObject( const CORE::CString& name, Int32 type, UInt64 data, UInt64 parent )
{
    CTestStruct object = IdStruct( "Object", "OB", name );
    object.Int( "type", type ).Pointer( "data", data ).Pointer( "parent", parent );
    object.Int( "rotmode", 1 );
    const Float32 one[ 3 ] = { 1, 1, 1 };
    const Float32 quat[ 4 ] = { 1, 0, 0, 0 };
    object.Floats( "size", one, 3 ).Floats( "dscale", one, 3 ).Floats( "quat", quat, 4 ).Floats( "dquat", quat, 4 );
    const Float32 identity[ 16 ] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
    object.Floats( "parentinv", identity, 16 );
    const UInt64 address = m_file.NewAddress();
    m_objects.insert( std::make_pair( address, object ) );
    return address;
}

/*-------------------------------------------------------------------------*/

void
CTestBlendBuilder::PlaceObject( UInt64 object, const Float32* location, const Float32* rotation, Int32 rotationMode, const Float32* scale )
{
    CTestStruct& item = m_objects.find( object )->second;
    item.Floats( "loc", location, 3 ).Floats( "size", scale, 3 ).Int( "rotmode", rotationMode );
    if ( 0 == rotationMode )
        item.Floats( "quat", rotation, 4 );
    else
        item.Floats( "rot", rotation, 3 );
}

void CTestBlendBuilder::SetObjectRestriction( UInt64 object, Int32 restrictFlag ) { m_objects.find( object )->second.Int( "restrictflag", restrictFlag ); }
void CTestBlendBuilder::SetObjectModifiers( UInt64 object, UInt32 count ) { m_objectModifiers[ object ] = count; }
void CTestBlendBuilder::AddObjectModifier( UInt64 object, const CTestStruct& modifier ) { m_objectTypedModifiers[ object ].push_back( modifier ); }
void CTestBlendBuilder::SetResolution( Int32 width, Int32 height ) { m_resolutionX = width; m_resolutionY = height; }
void CTestBlendBuilder::SetParentInverse( UInt64 object, const Float32* columnMajor16 ) { m_objects.find( object )->second.Floats( "parentinv", columnMajor16, 16 ); }
void CTestBlendBuilder::SetBoneShape( UInt64 armature, UInt64 shape ) { m_boneShapes[ armature ] = shape; }
CTestStruct& CTestBlendBuilder::ObjectStruct( UInt64 object ) { return m_objects.find( object )->second; }

void
CTestBlendBuilder::SetObjectSlots( UInt64 object, const GUCEF::vector< UInt64 >& materials )
{
    CTestStruct& item = m_objects.find( object )->second;
    CTestBytes pointers( m_options.isLittleEndian ), flags( m_options.isLittleEndian );
    for ( size_t m=0; m<materials.size(); ++m )
    {
        pointers.Pointer( materials[ m ], m_options.pointerSize );
        flags.Byte( 1 );                           // the slot belongs to the object
    }
    item.Pointer( "mat", m_file.AddRaw( pointers ) ).Pointer( "matbits", m_file.AddRaw( flags ) ).Int( "totcol", (Int64) materials.size() );
}

/*-------------------------------------------------------------------------*/

UInt64
CTestBlendBuilder::AddCollection( const CORE::CString& name, const GUCEF::vector< UInt64 >& objects, const GUCEF::vector< UInt64 >& children, Int32 flag )
{
    CTestStruct collection = IdStruct( "Collection", "GR", name );
    collection.Int( "flag", flag );
    GUCEF::vector< CTestStruct > entries;
    for ( size_t o=0; o<objects.size(); ++o )
    {
        CTestStruct entry( m_file.GetSdna(), "CollectionObject", m_options.isLittleEndian );
        entry.Pointer( "ob", objects[ o ] );
        entries.push_back( entry );
    }
    UInt64 last = 0;
    UInt64 first = AddList( "DATA", entries, last );
    collection.Pointer( "gobject.first", first ).Pointer( "gobject.last", last );
    GUCEF::vector< CTestStruct > childEntries;
    for ( size_t c=0; c<children.size(); ++c )
    {
        CTestStruct entry( m_file.GetSdna(), "CollectionChild", m_options.isLittleEndian );
        entry.Pointer( "collection", children[ c ] );
        childEntries.push_back( entry );
    }
    first = AddList( "DATA", childEntries, last );
    collection.Pointer( "children.first", first ).Pointer( "children.last", last );
    return m_file.AddStruct( "GR", collection );
}

/*-------------------------------------------------------------------------*/

UInt64
CTestBlendBuilder::AddLayerCollection( UInt64 collection, Int32 flag, const GUCEF::vector< UInt64 >& children )
{
    CTestStruct item( m_file.GetSdna(), "LayerCollection", m_options.isLittleEndian );
    item.Pointer( "collection", collection ).Int( "flag", flag );
    const UInt64 address = m_file.NewAddress();
    m_layerCollections.insert( std::make_pair( address, item ) );
    m_layerCollectionChildren[ address ] = children;
    return address;
}

/*-------------------------------------------------------------------------*/

UInt64
CTestBlendBuilder::AddLibrary( const CORE::CString& path )
{
    CTestStruct library = IdStruct( "Library", "LI", "lib" );
    library.Text( "name", path ).Text( "filepath", path );
    return m_file.AddStruct( "LI", library );
}

UInt64
CTestBlendBuilder::AddLinkedPlaceholder( const char* code, const CORE::CString& name, UInt64 library )
{
    CTestStruct item( m_file.GetSdna(), "ID", m_options.isLittleEndian );
    item.Text( "name", CORE::CString( code ) + name ).Pointer( "lib", library );
    return m_file.AddStruct( "ID", item );
}

/*-------------------------------------------------------------------------*/

void
CTestBlendBuilder::SetFrameRate( Int32 framesPerSecond, Float32 base )
{
    m_framesPerSecond = framesPerSecond;
    m_frameRateBase = base;
}

/*-------------------------------------------------------------------------*/

void
CTestBlendBuilder::AddScene( const CORE::CString& name, UInt64 masterCollection, const GUCEF::vector< UInt64 >& topLayerCollections, Float32 scaleLength )
{
    m_hasScene = true;
    m_sceneName = name;
    m_sceneMaster = masterCollection;
    m_sceneTop = topLayerCollections;
    m_sceneScale = scaleLength;
}

/*-------------------------------------------------------------------------*/

UInt64
CTestBlendBuilder::AddInternalMaterial( const CORE::CString& name, Float32 r, Float32 g, Float32 b, Float32 alpha, UInt32 textureSlots )
{
    CTestStruct material = IdStruct( "Material", "MA", name );
    material.Float( "r", r ).Float( "g", g ).Float( "b", b ).Float( "a", 1.0 ).Float( "alpha", alpha );
    for ( UInt32 s=0; s<textureSlots && s<18; ++s )
    {
        CTestStruct slot( m_file.GetSdna(), "MTex", m_options.isLittleEndian );
        slot.Int( "texco", 16 );
        material.Pointer( "mtex", m_file.AddStruct( "DATA", slot ), s );
    }
    return m_file.AddStruct( "MA", material );
}

/*-------------------------------------------------------------------------*/

UInt64
CTestBlendBuilder::AddLegacyScene( const CORE::CString& name, const GUCEF::vector< UInt64 >& objects, const GUCEF::vector< UInt32 >& baseLayers, UInt32 sceneLayers, UInt64 setScene, UInt64 address )
{
    const bool little = m_options.isLittleEndian;
    GUCEF::vector< CTestStruct > bases;
    for ( size_t o=0; o<objects.size(); ++o )
    {
        CTestStruct base( m_file.GetSdna(), "Base", little );
        base.Int( "lay", o < baseLayers.size() ? (Int64) baseLayers[ o ] : 1 );
        base.Pointer( "object", objects[ o ] );
        bases.push_back( base );
    }
    UInt64 last = 0;
    const UInt64 first = bases.empty() ? 0 : AddList( "DATA", bases, last );

    CTestStruct scene = IdStruct( "Scene", "SC", name );
    scene.Pointer( "base.first", first ).Pointer( "base.last", last ).Pointer( "set", setScene );
    scene.Int( "lay", sceneLayers );
    scene.Float( "unit.scale_length", m_sceneScale );
    scene.Int( "r.xsch", m_resolutionX ).Int( "r.ysch", m_resolutionY );
    scene.Int( "r.frs_sec", m_framesPerSecond ).Float( "r.frs_sec_base", m_frameRateBase );
    return m_file.AddStruct( "SC", scene, address );
}

/*-------------------------------------------------------------------------*/

void
CTestBlendBuilder::Write( CORE::CDynamicBuffer& out )
{
    const bool little = m_options.isLittleEndian;

    // the objects, with the modifiers and the pose they were given
    for ( GUCEF::map< UInt64, CTestStruct >::iterator o = m_objects.begin(); o != m_objects.end(); ++o )
    {
        CTestStruct& object = (*o).second;
        GUCEF::map< UInt64, UInt32 >::const_iterator modifiers = m_objectModifiers.find( (*o).first );
        GUCEF::map< UInt64, GUCEF::vector< CTestStruct > >::iterator typed = m_objectTypedModifiers.find( (*o).first );
        if ( typed != m_objectTypedModifiers.end() )
        {
            // modifiers of their own struct: the list links are in the embedded ModifierData
            GUCEF::vector< UInt64 > addresses;
            for ( size_t m=0; m<(*typed).second.size(); ++m )
                addresses.push_back( m_file.NewAddress() );
            for ( size_t m=0; m<(*typed).second.size(); ++m )
            {
                CTestStruct& item = (*typed).second[ m ];
                const bool isEmbedded = "ModifierData" != item.GetStructName();
                item.Pointer( isEmbedded ? "modifier.next" : "next", m + 1 < addresses.size() ? addresses[ m + 1 ] : 0 );
                item.Pointer( isEmbedded ? "modifier.prev" : "prev", m > 0 ? addresses[ m - 1 ] : 0 );
                m_file.AddStruct( "DATA", item, addresses[ m ] );
            }
            if ( !addresses.empty() )
                object.Pointer( "modifiers.first", addresses.front() ).Pointer( "modifiers.last", addresses.back() );
        }
        else
        if ( modifiers != m_objectModifiers.end() )
        {
            GUCEF::vector< CTestStruct > items;
            for ( UInt32 m=0; m<(*modifiers).second; ++m )
            {
                CTestStruct plain( m_file.GetSdna(), "ModifierData", little );
                plain.Int( "mode", 3 );
                items.push_back( plain );
            }
            UInt64 last = 0;
            const UInt64 first = AddList( "DATA", items, last );
            object.Pointer( "modifiers.first", first ).Pointer( "modifiers.last", last );
        }
        GUCEF::map< UInt64, UInt64 >::const_iterator shape = m_boneShapes.find( (*o).first );
        if ( shape != m_boneShapes.end() )
        {
            CTestStruct channel( m_file.GetSdna(), "bPoseChannel", little );
            channel.Pointer( "custom", (*shape).second );
            GUCEF::vector< CTestStruct > channels;
            channels.push_back( channel );
            UInt64 last = 0;
            const UInt64 first = AddList( "DATA", channels, last );
            CTestStruct pose( m_file.GetSdna(), "bPose", little );
            pose.Pointer( "chanbase.first", first ).Pointer( "chanbase.last", last );
            object.Pointer( "pose", m_file.AddStruct( "DATA", pose ) );
        }
        m_file.AddStruct( "OB", object, (*o).first );
    }

    if ( m_hasScene )
    {
        // the layer collections: every one chains its children, the view layer chains the top ones
        for ( GUCEF::map< UInt64, CTestStruct >::iterator l = m_layerCollections.begin(); l != m_layerCollections.end(); ++l )
        {
            const GUCEF::vector< UInt64 >& children = m_layerCollectionChildren[ (*l).first ];
            for ( size_t c=0; c<children.size(); ++c )
            {
                CTestStruct& child = m_layerCollections.find( children[ c ] )->second;
                child.Pointer( "next", c + 1 < children.size() ? children[ c + 1 ] : 0 ).Pointer( "prev", c > 0 ? children[ c - 1 ] : 0 );
            }
            if ( !children.empty() )
                (*l).second.Pointer( "layer_collections.first", children.front() ).Pointer( "layer_collections.last", children.back() );
        }
        for ( size_t t=0; t<m_sceneTop.size(); ++t )
        {
            CTestStruct& top = m_layerCollections.find( m_sceneTop[ t ] )->second;
            top.Pointer( "next", t + 1 < m_sceneTop.size() ? m_sceneTop[ t + 1 ] : 0 ).Pointer( "prev", t > 0 ? m_sceneTop[ t - 1 ] : 0 );
        }
        for ( GUCEF::map< UInt64, CTestStruct >::iterator l = m_layerCollections.begin(); l != m_layerCollections.end(); ++l )
            m_file.AddStruct( "DATA", (*l).second, (*l).first );

        CTestStruct layer( m_file.GetSdna(), "ViewLayer", little );
        layer.Text( "name", "ViewLayer" );
        if ( !m_sceneTop.empty() )
            layer.Pointer( "layer_collections.first", m_sceneTop.front() ).Pointer( "layer_collections.last", m_sceneTop.back() );
        const UInt64 layerAddress = m_file.AddStruct( "DATA", layer );

        CTestStruct scene = IdStruct( "Scene", "SC", m_sceneName );
        scene.Pointer( "master_collection", m_sceneMaster ).Pointer( "view_layers.first", layerAddress ).Pointer( "view_layers.last", layerAddress );
        scene.Float( "unit.scale_length", m_sceneScale );
        scene.Int( "r.xsch", m_resolutionX ).Int( "r.ysch", m_resolutionY );
        scene.Int( "r.frs_sec", m_framesPerSecond ).Float( "r.frs_sec_base", m_frameRateBase );
        m_file.AddStruct( "SC", scene );
    }
    m_file.Serialize( out );
}

/*-------------------------------------------------------------------------*/

void
MakeBoxBlend( const CTestBlendOptions& options, const CTestMeshData& mesh, CORE::CDynamicBuffer& out, const CORE::CString& objectName )
{GUCEF_TRACE;

    CTestBlendBuilder builder( options );
    const UInt64 meshAddress = builder.AddMesh( "BoxMesh", mesh );
    const UInt64 object = builder.AddObject( objectName, 1, meshAddress, 0 );
    GUCEF::vector< UInt64 > objects, none;
    objects.push_back( object );
    const UInt64 collection = builder.AddCollection( "Collection", objects, none );
    GUCEF::vector< UInt64 > children;
    children.push_back( collection );
    const UInt64 master = builder.AddCollection( "Master", none, children );
    const UInt64 layer = builder.AddLayerCollection( collection, 0, none );
    GUCEF::vector< UInt64 > top;
    top.push_back( layer );
    builder.AddScene( "Scene", master, top, 1.0f );
    builder.Write( out );
}

/*-------------------------------------------------------------------------*/

bool
WrapGzip( const CORE::CDynamicBuffer& plain, CORE::CDynamicBuffer& wrapped )
{
    CORE::CCodecRegistry::TICodecPtrVector codecs;
    if ( !CORE::CCoreGlobal::Instance()->GetCodecRegistry().GetCodecs( CORE::CoreCodecTypes::CompressionCodec, "gzip", codecs ) || codecs.empty() )
        return false;
    CORE::CDynamicBuffer source( static_cast< const char* >( plain.GetConstBufferPtr() ), plain.GetDataSize(), false );
    CORE::CDynamicBufferAccess sourceAccess( &source, false );
    wrapped.Clear( true );
    CORE::CDynamicBufferAccess targetAccess( &wrapped, false );
    return codecs.front()->Encode( sourceAccess, targetAccess ) && wrapped.GetDataSize() > 2;
}

/*-------------------------------------------------------------------------*/

void
WrapZstdRaw( const CORE::CDynamicBuffer& plain, CORE::CDynamicBuffer& wrapped, UInt32 blockSize )
{
    GUCEF::vector< UInt8 > bytes;
    AppendNumber( bytes, 0xFD2FB528u, 4, true );                // the magic number of a frame
    bytes.push_back( 0xA0 );                                    // single segment, 4 bytes of content size, no checksum, no dictionary
    AppendNumber( bytes, plain.GetDataSize(), 4, true );
    const UInt8* content = static_cast< const UInt8* >( plain.GetConstBufferPtr() );
    UInt32 offset = 0;
    do
    {
        const UInt32 size = plain.GetDataSize() - offset < blockSize ? plain.GetDataSize() - offset : blockSize;
        const UInt32 header = ( size << 3 ) | ( offset + size >= plain.GetDataSize() ? 1 : 0 );     // a raw block
        AppendNumber( bytes, header, 3, true );
        bytes.insert( bytes.end(), content + offset, content + offset + size );
        offset += size;
    }
    while ( offset < plain.GetDataSize() );
    // a skippable frame behind the frame, as the seek table of seekable files
    AppendNumber( bytes, 0x184D2A5Eu, 4, true );
    AppendNumber( bytes, 8, 4, true );
    AppendNumber( bytes, 0, 4, true );
    AppendNumber( bytes, 0x8F92EAB1u, 4, true );
    wrapped.Clear( true );
    wrapped.CopyFrom( (UInt32) bytes.size(), &bytes[ 0 ] );
}

/*-------------------------------------------------------------------------*/
