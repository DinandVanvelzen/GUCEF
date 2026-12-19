/*
 *  assetpluginUNITY_TestApp: Synthetic SerializedFiles for the tests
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

#include "TestUnitySerializedFile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CTestBytes                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CTestBytes::Unsigned( UInt64 value, UInt32 count, bool bigEndian )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        bytes.push_back( (UInt8) ( ( value >> ( 8 * ( bigEndian ? count - 1 - i : i ) ) ) & 0xFF ) );
}

/*-------------------------------------------------------------------------*/

void
CTestBytes::Text( const char* text )
{GUCEF_TRACE;

    Append( text, strlen( text ) );
    bytes.push_back( 0 );
}

/*-------------------------------------------------------------------------*/

void
CTestBytes::String( const char* text )
{GUCEF_TRACE;

    Unsigned( (UInt32) strlen( text ), 4 );
    Append( text, strlen( text ) );
    Align();
}

/*-------------------------------------------------------------------------*/

void
CTestBytes::Float( Float32 value )
{GUCEF_TRACE;

    UInt32 bits = 0;
    memcpy( &bits, &value, 4 );
    Unsigned( bits, 4 );
}

/*-------------------------------------------------------------------------*/

void
CTestBytes::Align( void )
{GUCEF_TRACE;

    while ( 0 != ( bytes.size() & 3 ) )
        bytes.push_back( 0 );
}

/*-------------------------------------------------------------------------*/

void
CTestBytes::Zeros( UInt32 count )
{GUCEF_TRACE;

    bytes.insert( bytes.end(), count, 0 );
}

/*-------------------------------------------------------------------------*/

void
CTestBytes::Append( const char* characters, size_t count )
{GUCEF_TRACE;

    bytes.insert( bytes.end(), reinterpret_cast< const UInt8* >( characters ), reinterpret_cast< const UInt8* >( characters ) + count );
}

/*-------------------------------------------------------------------------*/

void
CTestBytes::Append( const CTestBytes& other )
{GUCEF_TRACE;

    bytes.insert( bytes.end(), other.bytes.begin(), other.bytes.end() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A node of a type tree of the blob form: its texts are offsets in the local buffer, or common strings (high bit) */
void
TreeNode( CTestBytes& out, UInt8 level, UInt8 flags, UInt32 typeOffset, UInt32 nameOffset, Int32 byteSize, Int32 metaFlags )
{GUCEF_TRACE;

    out.Unsigned( 1, 2 );
    out.Unsigned( level, 1 );
    out.Unsigned( flags, 1 );
    out.Unsigned( typeOffset, 4 );
    out.Unsigned( nameOffset, 4 );
    out.Unsigned( (UInt32) byteSize, 4 );
    out.Unsigned( 0, 4 );
    out.Unsigned( (UInt32) metaFlags, 4 );
    out.Unsigned( 0, 8 );
}

/** A type tree of the nodes, with the local strings but "m_Name" and "int", which come from the common strings */
void
TypeTree( CTestBytes& out, const STestNode* nodes, UInt32 count )
{GUCEF_TRACE;

    CTestBytes strings;
    GUCEF::vector< UInt32 > typeOffsets, nameOffsets;
    for ( UInt32 n=0; n<count; ++n )
    {
        const char* texts[ 2 ] = { nodes[ n ].type, nodes[ n ].name };
        for ( UInt32 t=0; t<2; ++t )
        {
            UInt32 offset = 0;
            if ( 0 == strcmp( texts[ t ], "m_Name" ) )
                offset = 0x80000000u | 427;
            else
            if ( 0 == strcmp( texts[ t ], "int" ) )
                offset = 0x80000000u | 222;
            else
            {
                offset = (UInt32) strings.bytes.size();
                strings.Text( texts[ t ] );
            }
            ( 0 == t ? typeOffsets : nameOffsets ).push_back( offset );
        }
    }
    out.Unsigned( count, 4 );
    out.Unsigned( (UInt32) strings.bytes.size(), 4 );
    for ( UInt32 n=0; n<count; ++n )
        TreeNode( out, nodes[ n ].level, nodes[ n ].flags, typeOffsets[ n ], nameOffsets[ n ], nodes[ n ].byteSize, nodes[ n ].metaFlags );
    out.Append( strings );
    out.Unsigned( 0, 4 );       // the dependencies of the type
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CTestSerializedFileBuilder                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestSerializedFileBuilder::CTestSerializedFileBuilder( void )
    : m_types()
    , m_typeCount( 0 )
    , m_externals()
    , m_externalCount( 0 )
    , m_pathIds()
    , m_typeIndices()
    , m_objects()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CTestSerializedFileBuilder::AddType( Int32 classId, bool isStripped, const STestNode* nodes, UInt32 nodeCount )
{GUCEF_TRACE;

    m_types.Unsigned( (UInt32) classId, 4 );
    m_types.Unsigned( isStripped ? 1 : 0, 1 );
    m_types.Unsigned( 0xFFFF, 2 );
    m_types.Zeros( 16 );
    TypeTree( m_types, nodes, nodeCount );
    return m_typeCount++;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestSerializedFileBuilder::AddExternal( const char* guidText, Int32 type )
{GUCEF_TRACE;

    // the text of a GUID has per byte the low then the high hexadecimal digit
    m_externals.Text( "" );
    for ( UInt32 b=0; b<16; ++b )
    {
        const char digits[ 2 ] = { guidText[ 2 * b ], guidText[ 2 * b + 1 ] };
        UInt32 values[ 2 ] = { 0, 0 };
        for ( UInt32 d=0; d<2; ++d )
            values[ d ] = digits[ d ] >= 'a' ? (UInt32) ( digits[ d ] - 'a' + 10 ) : (UInt32) ( digits[ d ] - '0' );
        m_externals.Unsigned( values[ 0 ] | ( values[ 1 ] << 4 ), 1 );
    }
    m_externals.Unsigned( (UInt32) type, 4 );
    m_externals.Text( "" );
    return ++m_externalCount;
}

/*-------------------------------------------------------------------------*/

void
CTestSerializedFileBuilder::AddObject( Int64 pathId, UInt32 typeIndex, const CTestBytes& data )
{GUCEF_TRACE;

    m_pathIds.push_back( pathId );
    m_typeIndices.push_back( typeIndex );
    m_objects.push_back( data );
}

/*-------------------------------------------------------------------------*/

GUCEF::vector< UInt8 >
CTestSerializedFileBuilder::Build( void ) const
{GUCEF_TRACE;

    CTestBytes metadata;
    metadata.Text( "2021.3.6f1" );
    metadata.Unsigned( (UInt32) -2, 4 );
    metadata.Unsigned( 1, 1 );                  // type trees
    metadata.Unsigned( m_typeCount, 4 );
    metadata.Append( m_types );

    // the data of the objects, each at a multiple of 8 after the metadata
    CTestBytes data;
    GUCEF::vector< UInt64 > offsets;
    for ( size_t o=0; o<m_objects.size(); ++o )
    {
        while ( 0 != ( data.bytes.size() & 7 ) )
            data.bytes.push_back( 0 );
        offsets.push_back( data.bytes.size() );
        data.Append( m_objects[ o ] );
    }

    metadata.Unsigned( (UInt32) m_objects.size(), 4 );
    for ( size_t o=0; o<m_objects.size(); ++o )
    {
        metadata.Align();
        metadata.Unsigned( (UInt64) m_pathIds[ o ], 8 );
        metadata.Unsigned( offsets[ o ], 8 );
        metadata.Unsigned( (UInt32) m_objects[ o ].bytes.size(), 4 );
        metadata.Unsigned( m_typeIndices[ o ], 4 );
    }
    metadata.Unsigned( 0, 4 );                  // scripts
    metadata.Unsigned( m_externalCount, 4 );
    metadata.Append( m_externals );
    metadata.Unsigned( 0, 4 );                  // reference types
    metadata.Text( "" );

    const UInt32 headerSize = 48;
    UInt64 dataOffset = headerSize + metadata.bytes.size();
    dataOffset = ( dataOffset + 15 ) & ~(UInt64) 15;

    CTestBytes header;
    header.Unsigned( 0, 4, true );
    header.Unsigned( 0, 4, true );
    header.Unsigned( 22, 4, true );
    header.Unsigned( 0, 4, true );
    header.Unsigned( 0, 1 );                    // little endian
    header.Zeros( 3 );
    header.Unsigned( (UInt32) metadata.bytes.size(), 4, true );
    header.Unsigned( dataOffset + data.bytes.size(), 8, true );
    header.Unsigned( dataOffset, 8, true );
    header.Unsigned( 0, 8, true );

    GUCEF::vector< UInt8 > file = header.bytes;
    file.insert( file.end(), metadata.bytes.begin(), metadata.bytes.end() );
    file.resize( (size_t) dataOffset, 0 );
    file.insert( file.end(), data.bytes.begin(), data.bytes.end() );
    return file;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF::vector< UInt8 >
MakeTestSerializedFile( void )
{GUCEF_TRACE;

    static const STestNode gameObject[] = {
        { 0, 0, "GameObject", "Base", -1, 0 },
        { 1, 0, "string", "m_Name", -1, 0x8000 },
        { 2, 1, "Array", "Array", -1, 0x4000 },
        { 3, 0, "int", "size", 4, 0 },
        { 3, 0, "char", "data", 1, 0 },
        { 1, 0, "UInt8", "m_IsActive", 1, 0x4000 },
        { 1, 0, "vector", "m_Component", -1, 0 },
        { 2, 1, "Array", "Array", -1, 0x4000 },
        { 3, 0, "int", "size", 4, 0 },
        { 3, 0, "ComponentPair", "data", 12, 0 },
        { 4, 0, "PPtr<Component>", "component", 12, 0 },
        { 5, 0, "int", "m_FileID", 4, 0 },
        { 5, 0, "SInt64", "m_PathID", 8, 0 },
        { 1, 0, "Vector3f", "m_Position", 12, 0 },
        { 2, 0, "float", "x", 4, 0 },
        { 2, 0, "float", "y", 4, 0 },
        { 2, 0, "float", "z", 4, 0 },
        { 1, 0, "map", "m_Floats", -1, 0 },
        { 2, 1, "Array", "Array", -1, 0x4000 },
        { 3, 0, "int", "size", 4, 0 },
        { 3, 0, "pair", "data", -1, 0 },
        { 4, 0, "string", "first", -1, 0x8000 },
        { 5, 1, "Array", "Array", -1, 0x4000 },
        { 6, 0, "int", "size", 4, 0 },
        { 6, 0, "char", "data", 1, 0 },
        { 4, 0, "float", "second", 4, 0 },
        { 1, 0, "PPtr<Material>", "m_Material", 12, 0 },
        { 2, 0, "int", "m_FileID", 4, 0 },
        { 2, 0, "SInt64", "m_PathID", 8, 0 }
    };
    static const STestNode stripped[] = {
        { 0, 0, "EditorExtension", "Base", -1, 0 },
        { 1, 0, "PPtr<PrefabInstance>", "m_PrefabInstance", 12, 0 },
        { 2, 0, "int", "m_FileID", 4, 0 },
        { 2, 0, "SInt64", "m_PathID", 8, 0 }
    };

    CTestSerializedFileBuilder builder;
    const UInt32 gameObjectType = builder.AddType( 1, false, gameObject, sizeof( gameObject ) / sizeof( gameObject[ 0 ] ) );
    const UInt32 strippedType = builder.AddType( 4, true, stripped, sizeof( stripped ) / sizeof( stripped[ 0 ] ) );
    builder.AddExternal( "01112131415161718191a1b1c1d1e1f1", 3 );

    CTestBytes first;
    first.String( "Box" );
    first.Unsigned( 1, 1 );
    first.Align();
    first.Unsigned( 1, 4 );
    first.Unsigned( 0, 4 );
    first.Unsigned( 4000, 8 );
    first.Float( 1.0f );
    first.Float( -2.5f );
    first.Float( 0.125f );
    first.Unsigned( 1, 4 );
    first.String( "_Glow" );
    first.Float( 0.5f );
    first.Unsigned( 1, 4 );
    first.Unsigned( 2100000, 8 );
    builder.AddObject( 100, gameObjectType, first );

    CTestBytes second;
    second.Unsigned( 0, 4 );
    second.Unsigned( 9000, 8 );
    builder.AddObject( 200, strippedType, second );
    return builder.Build();
}
