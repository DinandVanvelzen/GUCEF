/*
 *  assetpluginUNITY: GUCEF asset converter plugin that reads Unity packages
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

#include <stdio.h>
#include <string.h>
#include <math.h>

#include "assetpluginUNITY_CUnitySerializedFileReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The strings the type trees share with the engine, at their byte offsets (with the terminating zero of each) */
const char* const CommonStrings[] = {
    "AABB", "AnimationClip", "AnimationCurve", "AnimationState", "Array", "Base", "BitField", "bitset", "bool", "char", "ColorRGBA",
    "Component", "data", "deque", "double", "dynamic_array", "FastPropertyName", "first", "float", "Font", "GameObject", "Generic Mono",
    "GradientNEW", "GUID", "GUIStyle", "int", "list", "long long", "map", "Matrix4x4f", "MdFour", "MonoBehaviour", "MonoScript",
    "m_ByteSize", "m_Curve", "m_EditorClassIdentifier", "m_EditorHideFlags", "m_Enabled", "m_ExtensionPtr", "m_GameObject", "m_Index",
    "m_IsArray", "m_IsStatic", "m_MetaFlag", "m_Name", "m_ObjectHideFlags", "m_PrefabInternal", "m_PrefabParentObject", "m_Script",
    "m_StaticEditorFlags", "m_Type", "m_Version", "Object", "pair", "PPtr<Component>", "PPtr<GameObject>", "PPtr<Material>",
    "PPtr<MonoBehaviour>", "PPtr<MonoScript>", "PPtr<Object>", "PPtr<Prefab>", "PPtr<Sprite>", "PPtr<TextAsset>", "PPtr<Texture>",
    "PPtr<Texture2D>", "PPtr<Transform>", "Prefab", "Quaternionf", "Rectf", "RectInt", "RectOffset", "second", "set", "short", "size",
    "SInt16", "SInt32", "SInt64", "SInt8", "staticvector", "string", "TextAsset", "TextMesh", "Texture", "Texture2D", "Transform",
    "TypelessData", "UInt16", "UInt32", "UInt64", "UInt8", "unsigned int", "unsigned long long", "unsigned short", "vector", "Vector2f",
    "Vector3f", "Vector4f", "m_ScriptingClassIdentifier", "Gradient", "Type*", "int2_storage", "int3_storage", "BoundsInt",
    "m_CorrespondingSourceObject", "m_PrefabInstance", "m_PrefabAsset", "FileSize", "Hash128"
};

const UInt32 MinFormatVersion = 9;
const UInt32 MaxFormatVersion = 64;
const UInt32 MaxDepth = 64;
const Int32 AlignFlag = 0x4000;
const UInt8 ArrayFlag = 0x01;

/** The bytes of the file, read with bounds: a read past the end sets 'failed' and gives zeros */
class CCursor
{
    public:

    CCursor( const UInt8* data, UInt32 size, bool littleEndian )
        : m_data( data ), m_size( size ), m_position( 0 ), m_little( littleEndian ), failed( false )
    {
    }

    bool Has( UInt64 count ) const { return !failed && (UInt64) m_position + count <= (UInt64) m_size; }
    UInt32 Position( void ) const { return m_position; }
    void Seek( UInt32 position ) { if ( position > m_size ) failed = true; else m_position = position; }
    void SetLittleEndian( bool little ) { m_little = little; }
    bool IsLittleEndian( void ) const { return m_little; }
    void Align( void ) { const UInt32 aligned = ( m_position + 3 ) & ~3u; if ( aligned > m_size ) failed = true; else m_position = aligned; }

    UInt64 Unsigned( UInt32 count )
    {
        if ( !Has( count ) )
        {
            failed = true;
            return 0;
        }
        UInt64 value = 0;
        for ( UInt32 i=0; i<count; ++i )
        {
            const UInt64 byte = m_data[ m_position + ( m_little ? i : count - 1 - i ) ];
            value |= byte << ( 8 * i );
        }
        m_position += count;
        return value;
    }

    UInt8 U8( void ) { return (UInt8) Unsigned( 1 ); }
    UInt16 U16( void ) { return (UInt16) Unsigned( 2 ); }
    UInt32 U32( void ) { return (UInt32) Unsigned( 4 ); }
    Int32 I32( void ) { return (Int32) U32(); }
    UInt64 U64( void ) { return Unsigned( 8 ); }
    Int64 I64( void ) { return (Int64) U64(); }

    const UInt8* Bytes( UInt32 count )
    {
        if ( !Has( count ) )
        {
            failed = true;
            return GUCEF_NULL;
        }
        const UInt8* bytes = m_data + m_position;
        m_position += count;
        return bytes;
    }

    CORE::CString CString( void )
    {
        UInt32 end = m_position;
        while ( end < m_size && 0 != m_data[ end ] )
            ++end;
        if ( end >= m_size )
        {
            failed = true;
            return CORE::CString::Empty;
        }
        const CORE::CString text( reinterpret_cast< const char* >( m_data + m_position ), end - m_position );
        m_position = end + 1;
        return text;
    }

    UInt32 Remaining( void ) const { return failed ? 0 : m_size - m_position; }

    private:

    const UInt8* m_data;
    UInt32 m_size;
    UInt32 m_position;
    bool m_little;

    public:

    bool failed;
};

/** A node of a type tree: its children by index */
struct STypeNode
{
    UInt16 version;
    UInt8 level;
    UInt8 flags;
    CORE::CString type;
    CORE::CString name;
    Int32 byteSize;
    Int32 metaFlags;
    GUCEF::vector< UInt32 > children;
};
typedef GUCEF::vector< STypeNode > TTypeTree;

struct SType
{
    Int32 classId;
    bool stripped;
    TTypeTree tree;
};

/** The places of the two names of a node of a type tree in its text, as they are in the file */
class SRawNodeNames
{
    public:
    UInt32 typeOffset;
    UInt32 nameOffset;
};

/** An entry of the table of the objects */
class SObject
{
    public:
    Int64 pathId;
    UInt64 start;
    UInt32 size;
    Int32 type;
};

struct SExternal
{
    CORE::CString guid;
    Int32 type;
};

CORE::CString
CommonString( UInt32 offset )
{
    UInt32 at = 0;
    for ( UInt32 i=0; i<sizeof( CommonStrings ) / sizeof( CommonStrings[ 0 ] ); ++i )
    {
        if ( at == offset )
            return CommonStrings[ i ];
        at += (UInt32) strlen( CommonStrings[ i ] ) + 1;
        if ( at > offset )
            break;
    }
    return CORE::CString::Empty;
}

/** The text of a Unity serialized float: the words NaN, Infinity and -Infinity, else the shortest text that reads back as the same number */
CORE::CString
FloatText( Float64 value, bool doublePrecision )
{
    if ( value != value )
        return "NaN";
    if ( value - value != 0.0 )
        return value > 0.0 ? "Infinity" : "-Infinity";
    return doublePrecision ? CORE::Float64ToRoundTripString( value ) : CORE::Float32ToRoundTripString( (Float32) value );
}

/** The size in bytes of a type that is a number, 0 for other types */
UInt32
NumberSize( const CORE::CString& type, bool& isFloat, bool& isSigned )
{
    isFloat = false;
    isSigned = false;
    if ( "bool" == type || "char" == type || "UInt8" == type )
        return 1;
    if ( "SInt8" == type )
    {
        isSigned = true;
        return 1;
    }
    if ( "SInt16" == type || "short" == type )
    {
        isSigned = true;
        return 2;
    }
    if ( "UInt16" == type || "unsigned short" == type )
        return 2;
    if ( "int" == type || "SInt32" == type )
    {
        isSigned = true;
        return 4;
    }
    if ( "unsigned int" == type || "UInt32" == type || "Type*" == type )
        return 4;
    if ( "float" == type )
    {
        isFloat = true;
        return 4;
    }
    if ( "SInt64" == type || "long long" == type )
    {
        isSigned = true;
        return 8;
    }
    if ( "UInt64" == type || "unsigned long long" == type || "FileSize" == type )
        return 8;
    if ( "double" == type )
    {
        isFloat = true;
        return 8;
    }
    return 0;
}

/** Reads the objects by their type trees into the nodes the YAML reader makes */
class CObjectReader
{
    public:

    CObjectReader( CCursor& cursor, const TTypeTree& tree, const GUCEF::vector< SExternal >& externals )
        : m_cursor( cursor ), m_tree( tree ), m_externals( externals )
    {
    }

    /** Reads the children of the root into 'body' */
    bool ReadRoot( CORE::CDataNode& body )
    {
        if ( m_tree.empty() )
            return false;
        const STypeNode& root = m_tree[ 0 ];
        if ( root.version > 1 )
            body.SetAttribute( "serializedVersion", CORE::UInt32ToString( root.version ) );
        for ( size_t c=0; c<root.children.size() && !m_cursor.failed; ++c )
            ReadValue( root.children[ c ], body, m_tree[ root.children[ c ] ].name, false, 1 );
        if ( 0 != ( root.metaFlags & AlignFlag ) )
            m_cursor.Align();
        return !m_cursor.failed;
    }

    private:

    /** Sets a scalar the way the YAML reader does: an attribute of a mapping, or an item of a sequence */
    static void SetScalar( CORE::CDataNode& parent, const CORE::CString& key, bool inSequence, const CORE::CString& value )
    {
        if ( inSequence )
            parent.AddValueAsChild( value );
        else
            parent.SetAttribute( key, value );
    }

    CORE::CString ReadNumber( UInt32 size, bool isFloat, bool isSigned )
    {
        const UInt64 bits = m_cursor.Unsigned( size );
        if ( isFloat )
        {
            if ( 4 == size )
            {
                const UInt32 bits32 = (UInt32) bits;
                Float32 value = 0.0f;
                memcpy( &value, &bits32, 4 );
                return FloatText( value, false );
            }
            Float64 value = 0.0;
            memcpy( &value, &bits, 8 );
            return FloatText( value, true );
        }
        if ( isSigned )
        {
            // sign extension of the narrower types
            const UInt32 shift = 64 - 8 * size;
            const Int64 value = (Int64) ( bits << shift ) >> shift;
            return CORE::Int64ToString( value );
        }
        return CORE::UInt64ToString( bits );
    }

    /** The node of the element of an array node: the second child of its "Array" child */
    const STypeNode* ArrayOf( const STypeNode& node, const STypeNode*& arrayNode ) const
    {
        if ( node.children.empty() )
            return GUCEF_NULL;
        const STypeNode& first = m_tree[ node.children[ 0 ] ];
        if ( 0 == ( first.flags & ArrayFlag ) && "Array" != first.type )
            return GUCEF_NULL;
        if ( first.children.size() < 2 )
            return GUCEF_NULL;
        arrayNode = &first;
        return &m_tree[ first.children[ 1 ] ];
    }

    /** The elements of an array of numbers as one binary node, little endian whatever the byte order of the file */
    void ReadBlob( const STypeNode& element, UInt32 elementSize, UInt32 count, CORE::CDataNode& parent, const CORE::CString& key )
    {
        const UInt64 byteCount = (UInt64) count * elementSize;
        if ( byteCount > m_cursor.Remaining() )
        {
            m_cursor.failed = true;
            return;
        }
        const UInt8* bytes = m_cursor.Bytes( (UInt32) byteCount );
        if ( GUCEF_NULL == bytes )
            return;
        CORE::CDataNode* blob = parent.AddChild( key, GUCEF_DATATYPE_BINARY_BLOB );
        if ( m_cursor.IsLittleEndian() )
            blob->SetValue( CORE::CVariant( bytes, (UInt32) byteCount, GUCEF_DATATYPE_BINARY_BLOB ) );
        else
        {
            GUCEF::vector< UInt8 > swapped( (size_t) byteCount );
            for ( UInt32 i=0; i<count; ++i )
                for ( UInt32 b=0; b<elementSize; ++b )
                    swapped[ (size_t) i * elementSize + b ] = bytes[ (size_t) i * elementSize + ( elementSize - 1 - b ) ];
            blob->SetValue( CORE::CVariant( &swapped[ 0 ], (UInt32) byteCount, GUCEF_DATATYPE_BINARY_BLOB ) );
        }
        blob->SetAttribute( "elementType", element.type );
        blob->SetAttribute( "count", CORE::UInt32ToString( count ) );
    }

    void ReadValue( UInt32 index, CORE::CDataNode& parent, const CORE::CString& key, bool inSequence, UInt32 depth )
    {
        if ( depth > MaxDepth )
        {
            m_cursor.failed = true;
            return;
        }
        const STypeNode& node = m_tree[ index ];
        bool isFloat = false, isSigned = false;
        const UInt32 numberSize = node.children.empty() ? NumberSize( node.type, isFloat, isSigned ) : 0;
        if ( numberSize > 0 )
        {
            SetScalar( parent, key, inSequence, ReadNumber( numberSize, isFloat, isSigned ) );
        }
        else
        if ( "string" == node.type )
        {
            const UInt32 length = m_cursor.U32();
            const UInt8* bytes = m_cursor.Bytes( length );
            SetScalar( parent, key, inSequence, GUCEF_NULL != bytes ? CORE::CString( reinterpret_cast< const char* >( bytes ), length ) : CORE::CString::Empty );
            m_cursor.Align();
            return;
        }
        else
        if ( "TypelessData" == node.type )
        {
            const UInt32 length = m_cursor.U32();
            const UInt8* bytes = m_cursor.Bytes( length );
            SetScalar( parent, key, inSequence, GUCEF_NULL != bytes ? CORE::ConvertBytesToLowerHexString( bytes, length ) : CORE::CString::Empty );
            m_cursor.Align();
            return;
        }
        else
        if ( "GUID" == node.type && 4 == node.children.size() )
        {
            const UInt8* bytes = m_cursor.Bytes( 16 );
            SetScalar( parent, key, inSequence, GUCEF_NULL != bytes ? CUnitySerializedFileReader::GuidToString( bytes ) : CORE::CString::Empty );
        }
        else
        if ( node.type.StartsWith( "PPtr<" ) && 2 == node.children.size() )
        {
            const Int32 fileIndex = m_cursor.I32();
            const Int64 pathId = 8 == m_tree[ node.children[ 1 ] ].byteSize ? m_cursor.I64() : (Int64) m_cursor.I32();
            CORE::CDataNode* reference = parent.AddChild( inSequence ? CORE::CString::Empty : key, GUCEF_DATATYPE_OBJECT );
            reference->SetAttribute( "fileID", CORE::Int64ToString( pathId ) );
            if ( fileIndex > 0 && (size_t) fileIndex <= m_externals.size() )
            {
                reference->SetAttribute( "guid", m_externals[ fileIndex - 1 ].guid );
                reference->SetAttribute( "type", CORE::Int32ToString( m_externals[ fileIndex - 1 ].type ) );
            }
        }
        else
        {
            const STypeNode* arrayNode = GUCEF_NULL;
            const STypeNode* element = ArrayOf( node, arrayNode );
            if ( GUCEF_NULL != element )
            {
                const UInt32 count = m_cursor.U32();
                bool elementFloat = false, elementSigned = false;
                const UInt32 elementSize = element->children.empty() ? NumberSize( element->type, elementFloat, elementSigned ) : 0;
                if ( 1 == elementSize && !elementFloat )
                {
                    // bytes, as the text form writes them: hexadecimal
                    const UInt8* bytes = m_cursor.Bytes( count );
                    SetScalar( parent, key, inSequence, GUCEF_NULL != bytes ? CORE::ConvertBytesToLowerHexString( bytes, count ) : CORE::CString::Empty );
                }
                else
                {
                    // an element takes a byte at least: a count above what is left is a broken file
                    if ( count > m_cursor.Remaining() )
                    {
                        m_cursor.failed = true;
                        return;
                    }
                    if ( elementSize > 1 && count >= CUnitySerializedFileReader::BlobArrayMinCount )
                    {
                        ReadBlob( *element, elementSize, count, parent, inSequence ? CORE::CString::Empty : key );
                        if ( 0 != ( arrayNode->metaFlags & AlignFlag ) )
                            m_cursor.Align();
                        if ( 0 != ( node.metaFlags & AlignFlag ) )
                            m_cursor.Align();
                        return;
                    }
                    CORE::CDataNode* sequence = parent.AddChild( inSequence ? CORE::CString::Empty : key, GUCEF_DATATYPE_ARRAY );
                    const UInt32 elementIndex = arrayNode->children[ 1 ];
                    for ( UInt32 i=0; i<count && !m_cursor.failed; ++i )
                        ReadValue( elementIndex, *sequence, CORE::CString::Empty, true, depth + 1 );
                }
                if ( 0 != ( arrayNode->metaFlags & AlignFlag ) )
                    m_cursor.Align();
            }
            else
            if ( "pair" == node.type && 2 == node.children.size() && "string" == m_tree[ node.children[ 0 ] ].type )
            {
                // a pair of a text and a value: a mapping with the text as its key ("- _MainTex: ...")
                CORE::CDataNode keyHolder( GUCEF_DATATYPE_OBJECT );
                ReadValue( node.children[ 0 ], keyHolder, "first", false, depth + 1 );
                const CORE::CString first = keyHolder.GetAttributeValueOrChildValueByName( "first" ).AsString();
                CORE::CDataNode* mapping = inSequence ? parent.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) : parent.AddChild( key, GUCEF_DATATYPE_OBJECT );
                ReadValue( node.children[ 1 ], *mapping, first, false, depth + 1 );
            }
            else
            {
                CORE::CDataNode* mapping = parent.AddChild( inSequence ? CORE::CString::Empty : key, GUCEF_DATATYPE_OBJECT );
                if ( node.version > 1 )
                    mapping->SetAttribute( "serializedVersion", CORE::UInt32ToString( node.version ) );
                for ( size_t c=0; c<node.children.size() && !m_cursor.failed; ++c )
                    ReadValue( node.children[ c ], *mapping, m_tree[ node.children[ c ] ].name, false, depth + 1 );
            }
        }
        if ( 0 != ( node.metaFlags & AlignFlag ) )
            m_cursor.Align();
    }

    CCursor& m_cursor;
    const TTypeTree& m_tree;
    const GUCEF::vector< SExternal >& m_externals;
};

/** Reads a type tree of the blob form (format 12 and later) */
bool
ReadTypeTree( CCursor& cursor, UInt32 version, TTypeTree& tree )
{
    const UInt32 nodeCount = cursor.U32();
    const UInt32 stringSize = cursor.U32();
    const UInt32 nodeBytes = version >= 19 ? 32 : 24;
    if ( cursor.failed || (UInt64) nodeCount * nodeBytes + stringSize > cursor.Remaining() )
        return false;
    GUCEF::vector< SRawNodeNames > raw( nodeCount );
    tree.resize( nodeCount );
    for ( UInt32 n=0; n<nodeCount; ++n )
    {
        STypeNode& node = tree[ n ];
        node.version = cursor.U16();
        node.level = cursor.U8();
        node.flags = cursor.U8();
        raw[ n ].typeOffset = cursor.U32();
        raw[ n ].nameOffset = cursor.U32();
        node.byteSize = cursor.I32();
        cursor.I32();                       // index
        node.metaFlags = cursor.I32();
        if ( version >= 19 )
            cursor.U64();                   // the hash of a referenced type
    }
    const UInt8* strings = cursor.Bytes( stringSize );
    if ( cursor.failed )
        return false;
    for ( UInt32 n=0; n<nodeCount; ++n )
    {
        const UInt32 offsets[ 2 ] = { raw[ n ].typeOffset, raw[ n ].nameOffset };
        CORE::CString texts[ 2 ];
        for ( UInt32 t=0; t<2; ++t )
        {
            if ( 0 != ( offsets[ t ] & 0x80000000u ) )
                texts[ t ] = CommonString( offsets[ t ] & 0x7FFFFFFFu );
            else
            if ( offsets[ t ] < stringSize )
            {
                UInt32 end = offsets[ t ];
                while ( end < stringSize && 0 != strings[ end ] )
                    ++end;
                texts[ t ] = CORE::CString( reinterpret_cast< const char* >( strings + offsets[ t ] ), end - offsets[ t ] );
            }
        }
        tree[ n ].type = texts[ 0 ];
        tree[ n ].name = texts[ 1 ];
    }
    // the children by the levels
    GUCEF::vector< UInt32 > stack;
    for ( UInt32 n=0; n<nodeCount; ++n )
    {
        while ( !stack.empty() && tree[ stack.back() ].level >= tree[ n ].level )
            stack.pop_back();
        if ( !stack.empty() )
            tree[ stack.back() ].children.push_back( n );
        else
        if ( n > 0 )
            return false;                   // a second root
        stack.push_back( n );
    }
    return true;
}

/** Reads a type of the metadata; false when it cannot be read */
bool
ReadType( CCursor& cursor, UInt32 version, bool typeTrees, bool referenceType, SType& type )
{
    type.classId = cursor.I32();
    type.stripped = version >= 16 && 0 != cursor.U8();
    if ( version >= 17 )
        cursor.U16();                       // the index of the script type
    if ( version >= 13 )
    {
        if ( referenceType || ( version < 16 && type.classId < 0 ) || ( version >= 16 && 114 == type.classId ) )
            cursor.Bytes( 16 );             // the ID of the script
        cursor.Bytes( 16 );                 // the hash of the type
    }
    if ( typeTrees )
    {
        if ( version < 12 && 10 != version )
            return false;                   // the older recursive form of the trees is not read
        if ( !ReadTypeTree( cursor, version, type.tree ) )
            return false;
        if ( version >= 21 )
        {
            if ( referenceType )
            {
                cursor.CString();           // class name
                cursor.CString();           // namespace
                cursor.CString();           // assembly
            }
            else
            {
                const UInt32 dependencies = cursor.U32();
                if ( dependencies > cursor.Remaining() / 4 )
                    return false;
                for ( UInt32 d=0; d<dependencies; ++d )
                    cursor.I32();
            }
        }
    }
    return !cursor.failed;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CUnitySerializedFileReader::GuidToString( const UInt8* bytes )
{GUCEF_TRACE;

    static const char digits[] = "0123456789abcdef";
    char text[ 33 ];
    for ( UInt32 i=0; i<16; ++i )
    {
        text[ 2 * i ] = digits[ bytes[ i ] & 15 ];
        text[ 2 * i + 1 ] = digits[ bytes[ i ] >> 4 ];
    }
    text[ 32 ] = '\0';
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CUnitySerializedFileReader::IsSerializedFile( const char* data, UInt32 byteSize )
{GUCEF_TRACE;

    if ( GUCEF_NULL == data || byteSize < 20 )
        return false;
    CCursor header( reinterpret_cast< const UInt8* >( data ), byteSize, false );
    const UInt32 metadataSize = header.U32();
    const UInt32 fileSize = header.U32();
    const UInt32 version = header.U32();
    const UInt32 dataOffset = header.U32();
    if ( version < MinFormatVersion || version > MaxFormatVersion )
        return false;
    if ( version >= 22 )
    {
        header.U8();
        header.Bytes( 3 );
        const UInt32 largeMetadataSize = header.U32();
        const UInt64 largeFileSize = header.U64();
        const UInt64 largeDataOffset = header.U64();
        return !header.failed && largeFileSize == (UInt64) byteSize && largeDataOffset <= largeFileSize && largeMetadataSize < byteSize;
    }
    return fileSize == byteSize && dataOffset <= fileSize && metadataSize < byteSize;
}

/*-------------------------------------------------------------------------*/

bool
CUnitySerializedFileReader::Parse( const char* data, UInt32 byteSize, CUnityYamlFile& file, CORE::CString& problem )
{GUCEF_TRACE;

    file.Clear();
    problem.Clear();
    if ( !IsSerializedFile( data, byteSize ) )
    {
        problem = "the file is not a SerializedFile of Unity";
        return false;
    }

    // the header, big endian
    CCursor cursor( reinterpret_cast< const UInt8* >( data ), byteSize, false );
    cursor.U32();
    cursor.U32();
    const UInt32 version = cursor.U32();
    UInt64 dataOffset = cursor.U32();
    bool littleEndian = false;
    if ( version >= 9 )
    {
        littleEndian = 0 == cursor.U8();
        cursor.Bytes( 3 );
    }
    if ( version >= 22 )
    {
        cursor.U32();
        cursor.U64();
        dataOffset = cursor.U64();
        cursor.U64();
    }
    cursor.SetLittleEndian( littleEndian );

    // the metadata
    if ( version >= 7 )
        cursor.CString();                   // the version of Unity
    if ( version >= 8 )
        cursor.I32();                       // the platform
    bool typeTrees = true;
    if ( version >= 13 )
        typeTrees = 0 != cursor.U8();
    if ( !typeTrees )
    {
        problem = "the SerializedFile has no type trees (a player build): its objects cannot be read";
        return false;
    }
    const UInt32 typeCount = cursor.U32();
    if ( cursor.failed || typeCount > cursor.Remaining() )
    {
        problem = "the types of the SerializedFile cannot be read";
        return false;
    }
    GUCEF::vector< SType > types( typeCount );
    for ( UInt32 t=0; t<typeCount; ++t )
    {
        if ( !ReadType( cursor, version, typeTrees, false, types[ t ] ) )
        {
            problem = "the type " + CORE::UInt32ToString( t ) + " of the SerializedFile cannot be read (format version " + CORE::UInt32ToString( version ) + ")";
            return false;
        }
    }

    if ( version >= 7 && version < 14 )
        cursor.I32();                       // big IDs
    const UInt32 objectCount = cursor.U32();
    if ( cursor.failed || objectCount > cursor.Remaining() / 12 )
    {
        problem = "the objects of the SerializedFile cannot be read";
        return false;
    }
    GUCEF::vector< SObject > objects( objectCount );
    for ( UInt32 o=0; o<objectCount; ++o )
    {
        SObject& object = objects[ o ];
        if ( version >= 14 )
        {
            cursor.Align();
            object.pathId = cursor.I64();
        }
        else
            object.pathId = cursor.I32();
        object.start = version >= 22 ? cursor.U64() : (UInt64) cursor.U32();
        object.start += dataOffset;
        object.size = cursor.U32();
        object.type = cursor.I32();
        if ( version < 16 )
        {
            // the class ID, and before 11 the destroyed flag; 15 and 16 the stripped flag
            cursor.U16();
            if ( version < 11 )
                cursor.U16();
            if ( version >= 11 && version < 17 )
                cursor.U16();
            if ( 15 == version || 16 == version )
                cursor.U8();
        }
    }
    if ( version >= 11 )
    {
        const UInt32 scripts = cursor.U32();
        if ( scripts > cursor.Remaining() / 8 )
            cursor.failed = true;
        for ( UInt32 s=0; s<scripts && !cursor.failed; ++s )
        {
            cursor.I32();
            if ( version >= 14 )
            {
                cursor.Align();
                cursor.I64();
            }
            else
                cursor.I32();
        }
    }
    GUCEF::vector< SExternal > externals;
    const UInt32 externalCount = cursor.U32();
    if ( cursor.failed || externalCount > cursor.Remaining() / 20 )
    {
        problem = "the external files of the SerializedFile cannot be read";
        return false;
    }
    for ( UInt32 e=0; e<externalCount && !cursor.failed; ++e )
    {
        SExternal external;
        if ( version >= 6 )
            cursor.CString();
        if ( version >= 5 )
        {
            const UInt8* guid = cursor.Bytes( 16 );
            external.guid = GUCEF_NULL != guid ? GuidToString( guid ) : CORE::CString::Empty;
            external.type = cursor.I32();
        }
        else
            external.type = 0;
        cursor.CString();                   // the path
        externals.push_back( external );
    }
    if ( cursor.failed )
    {
        problem = "the external files of the SerializedFile cannot be read";
        return false;
    }

    // the objects, each by the tree of its type
    bool ok = true;
    for ( UInt32 o=0; o<objectCount; ++o )
    {
        SObject object = objects[ o ];
        if ( version < 16 )
        {
            // before format 16 an object names the class ID of its type
            Int32 found = -1;
            for ( size_t t=0; t<types.size() && found < 0; ++t )
                if ( types[ t ].classId == object.type )
                    found = (Int32) t;
            object.type = found;
        }
        if ( object.type < 0 || (size_t) object.type >= types.size() || object.start + object.size > byteSize )
        {
            if ( ok )
                problem = "the object &" + CORE::Int64ToString( object.pathId ) + " lies outside the SerializedFile or has no type";
            ok = false;
            continue;
        }
        const SType& type = types[ object.type ];
        CUnityYamlDocument& document = file.AddDocument( type.classId, object.pathId, type.stripped );
        document.typeName = type.tree.empty() ? CORE::CString::Empty : type.tree[ 0 ].type;
        document.body = CORE::CDataNode( document.typeName, GUCEF_DATATYPE_OBJECT );
        CCursor objectCursor( reinterpret_cast< const UInt8* >( data ) + object.start, object.size, littleEndian );
        CObjectReader reader( objectCursor, type.tree, externals );
        if ( !reader.ReadRoot( document.body ) || objectCursor.Position() != object.size )
        {
            if ( ok )
                problem = "the object &" + CORE::Int64ToString( object.pathId ) + " (class " + CORE::Int32ToString( type.classId ) + ") does not fit its type tree: what was read of it is kept";
            ok = false;
        }
    }
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
