/*
 *  assetpluginUNREAL: The mesh description of a static mesh source: elements and attributes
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMESHDESCRIPTION_H
#include "assetpluginUNREAL_CUnrealMeshDescription.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMESHDESCRIPTION_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMESHDESCRIPTION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The bytes a value of an attribute type takes; 0 for the type name, which is a string */
static UInt32
BytesOfType( UInt32 type )
{GUCEF_TRACE;

    switch ( type )
    {
        case CUnrealMeshDescription::ATTRIBUTE_VECTOR4: return 16;
        case CUnrealMeshDescription::ATTRIBUTE_VECTOR3: return 12;
        case CUnrealMeshDescription::ATTRIBUTE_VECTOR2: return 8;
        case CUnrealMeshDescription::ATTRIBUTE_FLOAT: return 4;
        case CUnrealMeshDescription::ATTRIBUTE_INT32: return 4;
        case CUnrealMeshDescription::ATTRIBUTE_BOOL: return 1;
        default: return 0;
    }
}

/*-------------------------------------------------------------------------*/

/** A cursor over the payload that never reads outside it; the first failure stays */
class CCursor
{
    public:

    CCursor( const UInt8* bytes, UInt64 size ) : m_bytes( bytes ), m_size( size ), m_position( 0 ), m_error() {}

    bool Fail( const CORE::CString& reason )
    {
        if ( m_error.IsNULLOrEmpty() )
            m_error = reason + " (at offset " + CORE::UInt64ToString( m_position ) + ")";
        return false;
    }

    bool HasError( void ) const { return !m_error.IsNULLOrEmpty(); }
    const CORE::CString& GetError( void ) const { return m_error; }
    UInt64 GetRemaining( void ) const { return m_size - m_position; }

    UInt32 ReadUInt32( void )
    {
        if ( HasError() || m_size - m_position < 4 )
        {
            Fail( "The mesh description ends inside a number" );
            return 0;
        }
        const UInt8* p = m_bytes + m_position;
        m_position += 4;
        return (UInt32) p[ 0 ] | ( (UInt32) p[ 1 ] << 8 ) | ( (UInt32) p[ 2 ] << 16 ) | ( (UInt32) p[ 3 ] << 24 );
    }

    /** The number of the bytes ahead (from the current position, plus ahead) as it is stored; false when it lies outside the payload */
    bool PeekUInt32( UInt64 ahead, UInt32& value ) const
    {
        if ( HasError() || ahead + 4 > m_size - m_position )
            return false;
        const UInt8* p = m_bytes + m_position + ahead;
        value = (UInt32) p[ 0 ] | ( (UInt32) p[ 1 ] << 8 ) | ( (UInt32) p[ 2 ] << 16 ) | ( (UInt32) p[ 3 ] << 24 );
        return true;
    }

    /** Whether a string with the length prefix at the offset ahead is a plausible name: its length and a zero behind it */
    bool PlausibleString( UInt64 ahead ) const
    {
        UInt32 length = 0;
        if ( !PeekUInt32( ahead, length ) || length < 1 || length > 4096 || ahead + 4 + length > m_size - m_position )
            return false;
        return 0 == m_bytes[ m_position + ahead + 4 + length - 1 ];
    }

    bool ReadBytes( void* dest, UInt64 count )
    {
        if ( HasError() || count > m_size - m_position )
            return Fail( "The mesh description ends inside a block of values" );
        if ( count > 0 )
            memcpy( dest, m_bytes + m_position, (size_t) count );
        m_position += count;
        return true;
    }

    bool Skip( UInt64 count )
    {
        if ( HasError() || count > m_size - m_position )
            return Fail( "The mesh description ends inside a block of values" );
        m_position += count;
        return true;
    }

    bool ReadString( CORE::CString& text )
    {
        const UInt32 length = ReadUInt32();
        if ( HasError() )
            return false;
        if ( 0 == length || length > m_size - m_position )
            return Fail( "A name of the mesh description has a length that is not possible" );
        // the name of the attribute Position is stored with a blank behind it: trailing blanks are no part of a name
        UInt32 characters = length - 1;
        while ( characters > 0 && ' ' == (char) m_bytes[ m_position + characters - 1 ] )
            --characters;
        text = CORE::CString( reinterpret_cast< const char* >( m_bytes + m_position ), characters );
        m_position += length;
        return true;
    }

    private:
    const UInt8* m_bytes;
    UInt64 m_size;
    UInt64 m_position;
    CORE::CString m_error;
};

/*-------------------------------------------------------------------------*/

CUnrealMeshDescription::SAttribute::SAttribute( void )
    : name()
    , type( 0 )
    , valuesPerId( 1 )
    , slotCount( 0 )
    , bytesPerValue( 0 )
    , blocks()
    , names()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CUnrealMeshDescription::SAttribute::GetFloat( UInt32 block, UInt32 id, UInt32 index, UInt32 component ) const
{GUCEF_TRACE;

    if ( block >= blocks.size() || id >= slotCount || index >= valuesPerId )
        return 0.0f;
    const size_t offset = ( (size_t) id * valuesPerId + index ) * bytesPerValue + (size_t) component * 4;
    if ( offset + 4 > blocks[ block ].size() )
        return 0.0f;
    Float32 value;
    memcpy( &value, &blocks[ block ][ offset ], 4 );
    return value;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMeshDescription::SAttribute::GetInt32( UInt32 block, UInt32 id, UInt32 index ) const
{GUCEF_TRACE;

    if ( block >= blocks.size() || id >= slotCount || index >= valuesPerId )
        return -1;
    const size_t offset = ( (size_t) id * valuesPerId + index ) * bytesPerValue;
    if ( offset + 4 > blocks[ block ].size() )
        return -1;
    Int32 value;
    memcpy( &value, &blocks[ block ][ offset ], 4 );
    return value;
}

/*-------------------------------------------------------------------------*/

CUnrealMeshDescription::SChannel::SChannel( void )
    : slotCount( 0 )
    , allocated()
    , attributes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CUnrealMeshDescription::SAttribute*
CUnrealMeshDescription::SChannel::Find( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<attributes.size(); ++i )
        if ( attributes[ i ].name == name )
            return &attributes[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMeshDescription::SChannel::IsAllocated( UInt32 id ) const
{GUCEF_TRACE;

    return id < allocated.size() && 0 != allocated[ id ];
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealMeshDescription::SChannel::GetAllocatedCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<allocated.size(); ++i )
        if ( 0 != allocated[ i ] )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

CUnrealMeshDescription::CUnrealMeshDescription( void )
    : m_elements()
    , m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealMeshDescription::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< CUnrealMeshDescription::SElement >&
CUnrealMeshDescription::GetElements( void ) const
{GUCEF_TRACE;

    return m_elements;
}

/*-------------------------------------------------------------------------*/

const CUnrealMeshDescription::SElement*
CUnrealMeshDescription::FindElement( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_elements.size(); ++i )
        if ( m_elements[ i ].name == name )
            return &m_elements[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

static bool
ReadAttribute( CCursor& cursor, UInt32 slotCount, CUnrealMeshDescription::SAttribute& attribute )
{GUCEF_TRACE;

    if ( !cursor.ReadString( attribute.name ) )
        return false;
    attribute.type = cursor.ReadUInt32();
    attribute.valuesPerId = cursor.ReadUInt32();
    attribute.slotCount = cursor.ReadUInt32();
    const UInt32 blockCount = cursor.ReadUInt32();
    if ( cursor.HasError() )
        return false;
    const UInt32 typeBytes = BytesOfType( attribute.type );
    if ( attribute.type > CUnrealMeshDescription::ATTRIBUTE_NAME || attribute.valuesPerId < 1 || attribute.valuesPerId > 64 || attribute.slotCount != slotCount || (UInt64) blockCount * 8 > cursor.GetRemaining() )
        return cursor.Fail( "The attribute " + attribute.name + " has a type, count or shape that is not known" );
    attribute.bytesPerValue = typeBytes;
    for ( UInt32 b=0; b<blockCount; ++b )
    {
        const UInt32 valuesPerId = cursor.ReadUInt32();
        const UInt32 valueBytes = CUnrealMeshDescription::ATTRIBUTE_NAME == attribute.type ? 0 : cursor.ReadUInt32();     // names have no size of a value
        const UInt32 valueCount = cursor.ReadUInt32();
        if ( cursor.HasError() )
            return false;
        if ( valuesPerId != attribute.valuesPerId || valueCount != (UInt64) slotCount * valuesPerId )
            return cursor.Fail( "The attribute " + attribute.name + " has a block whose value count does not fit its slots" );
        if ( ( CUnrealMeshDescription::ATTRIBUTE_NAME == attribute.type ) )
        {
            // two forms: one name per value (UE 5.3), or a table of the different names and what follows that: with a single
            // name all values have it (UE 5.6 and later); the form is told by what the next words are
            UInt32 first = 0;
            const bool tableForm = cursor.PeekUInt32( 0, first ) && first >= 1 && first <= valueCount && cursor.PlausibleString( 4 ) && !( first > 1 && cursor.PlausibleString( 0 ) );
            GUCEF::vector< CORE::CString > values;
            if ( tableForm )
            {
                const UInt32 unique = cursor.ReadUInt32();
                if ( unique > cursor.GetRemaining() / 5 )
                    return cursor.Fail( "The attribute " + attribute.name + " has more names than the payload can hold" );
                GUCEF::vector< CORE::CString > table;
                for ( UInt32 n=0; n<unique; ++n )
                {
                    CORE::CString text;
                    if ( !cursor.ReadString( text ) )
                        return false;
                    table.push_back( text );
                }
                if ( 1 == unique )
                    values.assign( valueCount, table[ 0 ] );
                else
                {
                    // the names of several different values are followed by the table index of every value (an inferred layout)
                    if ( (UInt64) valueCount * 4 > cursor.GetRemaining() )
                        return cursor.Fail( "The attribute " + attribute.name + " has more name indices than the payload can hold" );
                    for ( UInt32 v=0; v<valueCount; ++v )
                    {
                        const UInt32 index = cursor.ReadUInt32();
                        if ( index >= unique )
                            return cursor.Fail( "The attribute " + attribute.name + " has a name index outside its table" );
                        values.push_back( table[ index ] );
                    }
                }
            }
            else
            {
                if ( valueCount > cursor.GetRemaining() / 5 )
                    return cursor.Fail( "The attribute " + attribute.name + " has more names than the payload can hold" );
                values.reserve( valueCount );
                for ( UInt32 v=0; v<valueCount; ++v )
                {
                    CORE::CString text;
                    if ( !cursor.ReadString( text ) )
                        return false;
                    values.push_back( text );
                }
            }
            attribute.names.push_back( values );
            attribute.blocks.push_back( GUCEF::vector< UInt8 >() );
        }
        else
        {
            if ( valueBytes != typeBytes )
                return cursor.Fail( "The attribute " + attribute.name + " has values of " + CORE::UInt32ToString( valueBytes ) + " bytes where its type has " + CORE::UInt32ToString( typeBytes ) );
            const UInt64 total = (UInt64) valueCount * valueBytes;
            if ( total > cursor.GetRemaining() )
                return cursor.Fail( "The attribute " + attribute.name + " holds more values than the payload" );
            GUCEF::vector< UInt8 > data( (size_t) total );
            if ( total > 0 && !cursor.ReadBytes( &data[ 0 ], total ) )
                return false;
            attribute.blocks.push_back( data );
        }
    }
    // the default value, then the flags
    if ( ( CUnrealMeshDescription::ATTRIBUTE_NAME == attribute.type ) )
    {
        CORE::CString text;
        if ( !cursor.ReadString( text ) )
            return false;
    }
    else if ( !cursor.Skip( CUnrealMeshDescription::ATTRIBUTE_BOOL == attribute.type ? 4 : typeBytes ) )   // a boolean default is written as 32 bits like the engine writes booleans
        return false;
    cursor.ReadUInt32();
    return !cursor.HasError();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMeshDescription::Read( const UInt8* bytes, UInt64 size )
{GUCEF_TRACE;

    m_elements.clear();
    m_error.Clear();
    CCursor cursor( bytes, size );
    const UInt32 elementCount = cursor.ReadUInt32();
    if ( cursor.HasError() || elementCount < 1 || (UInt64) elementCount * 8 > cursor.GetRemaining() )
    {
        cursor.Fail( "The mesh description does not start with a plausible number of elements" );
        m_error = cursor.GetError();
        return false;
    }
    for ( UInt32 e=0; e<elementCount; ++e )
    {
        SElement element;
        if ( !cursor.ReadString( element.name ) )
            break;
        const UInt32 channelCount = cursor.ReadUInt32();
        if ( cursor.HasError() )
            break;
        if ( channelCount < 1 || (UInt64) channelCount * 16 > cursor.GetRemaining() )
        {
            cursor.Fail( "The element " + element.name + " has a number of channels that is not possible" );
            break;
        }
        for ( UInt32 c=0; c<channelCount; ++c )
        {
            SChannel channel;
            channel.slotCount = cursor.ReadUInt32();
            if ( cursor.HasError() )
                break;
            const UInt64 words = ( (UInt64) channel.slotCount + 31 ) / 32;
            if ( words * 4 > cursor.GetRemaining() )
            {
                cursor.Fail( "The element " + element.name + " has more slots than the payload can hold" );
                break;
            }
            channel.allocated.assign( channel.slotCount, 0 );
            for ( UInt64 w=0; w<words; ++w )
            {
                const UInt32 word = cursor.ReadUInt32();
                for ( UInt32 bit=0; bit<32; ++bit )
                {
                    const UInt64 slot = w * 32 + bit;
                    if ( slot < channel.slotCount && ( word & ( 1U << bit ) ) )
                        channel.allocated[ (size_t) slot ] = 1;
                }
            }
            const UInt32 freeCount = cursor.ReadUInt32();
            const UInt32 slotsAgain = cursor.ReadUInt32();
            const UInt32 attributeCount = cursor.ReadUInt32();
            if ( cursor.HasError() )
                break;
            if ( 0 != freeCount || slotsAgain != channel.slotCount || (UInt64) attributeCount * 20 > cursor.GetRemaining() )
            {
                cursor.Fail( "The element " + element.name + " has a list of free slots or a slot count that this reader does not know" );
                break;
            }
            for ( UInt32 a=0; a<attributeCount; ++a )
            {
                SAttribute attribute;
                if ( !ReadAttribute( cursor, channel.slotCount, attribute ) )
                    break;
                channel.attributes.push_back( attribute );
            }
            if ( cursor.HasError() )
                break;
            element.channels.push_back( channel );
        }
        if ( cursor.HasError() )
            break;
        m_elements.push_back( element );
    }
    if ( cursor.HasError() )
    {
        m_error = cursor.GetError();
        m_elements.clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A bit array of the UE 4 layout: the number of bits, then 32-bit words; the allocated ids and their number */
static bool
ReadUe4BitArray( CCursor& cursor, const char* what, GUCEF::vector< UInt8 >& allocated, UInt32& setCount )
{GUCEF_TRACE;

    setCount = 0;
    const UInt32 bits = cursor.ReadUInt32();
    if ( cursor.HasError() )
        return false;
    const UInt64 words = ( (UInt64) bits + 31 ) / 32;
    if ( bits > 0x7FFFFFF || words * 4 > cursor.GetRemaining() )
        return cursor.Fail( CORE::CString( "The " ) + what + " of the mesh description have more ids than the payload can hold" );
    allocated.assign( bits, 0 );
    for ( UInt64 w=0; w<words; ++w )
    {
        const UInt32 word = cursor.ReadUInt32();
        for ( UInt32 bit=0; bit<32; ++bit )
        {
            const UInt64 slot = w * 32 + bit;
            if ( slot < bits && ( word & ( 1U << bit ) ) )
            {
                allocated[ (size_t) slot ] = 1;
                ++setCount;
            }
        }
    }
    return !cursor.HasError();
}

/*-------------------------------------------------------------------------*/

/** An attribute of the UE 4 layout: name, type, id count, channels (size of a value, count, values; names as strings), default, flags */
static bool
ReadUe4Attribute( CCursor& cursor, UInt32 slotCount, CUnrealMeshDescription::SAttribute& attribute )
{GUCEF_TRACE;

    if ( !cursor.ReadString( attribute.name ) )
        return false;
    attribute.type = cursor.ReadUInt32();
    const UInt32 count = cursor.ReadUInt32();
    const UInt32 channelCount = cursor.ReadUInt32();
    if ( cursor.HasError() )
        return false;
    if ( attribute.type > CUnrealMeshDescription::ATTRIBUTE_NAME || count != slotCount || (UInt64) channelCount * 4 > cursor.GetRemaining() )
        return cursor.Fail( "The attribute " + attribute.name + " has a type, count or number of channels that is not known" );
    const UInt32 typeBytes = BytesOfType( attribute.type );
    attribute.valuesPerId = 1;
    attribute.slotCount = slotCount;
    attribute.bytesPerValue = typeBytes;
    for ( UInt32 c=0; c<channelCount; ++c )
    {
        if ( CUnrealMeshDescription::ATTRIBUTE_NAME == attribute.type )
        {
            const UInt32 valueCount = cursor.ReadUInt32();
            if ( cursor.HasError() )
                return false;
            if ( valueCount != slotCount || valueCount > cursor.GetRemaining() / 5 )
                return cursor.Fail( "The attribute " + attribute.name + " has a number of names that does not fit its ids" );
            GUCEF::vector< CORE::CString > values;
            values.reserve( valueCount );
            for ( UInt32 v=0; v<valueCount; ++v )
            {
                CORE::CString text;
                if ( !cursor.ReadString( text ) )
                    return false;
                values.push_back( text );
            }
            attribute.names.push_back( values );
            attribute.blocks.push_back( GUCEF::vector< UInt8 >() );
            continue;
        }
        const UInt32 valueBytes = cursor.ReadUInt32();
        const UInt32 valueCount = cursor.ReadUInt32();
        if ( cursor.HasError() )
            return false;
        if ( valueBytes != typeBytes || valueCount != slotCount )
            return cursor.Fail( "The attribute " + attribute.name + " has values of " + CORE::UInt32ToString( valueBytes ) + " bytes or a count that does not fit its type and ids" );
        const UInt64 total = (UInt64) valueCount * valueBytes;
        if ( total > cursor.GetRemaining() )
            return cursor.Fail( "The attribute " + attribute.name + " holds more values than the payload" );
        GUCEF::vector< UInt8 > data( (size_t) total );
        if ( total > 0 && !cursor.ReadBytes( &data[ 0 ], total ) )
            return false;
        attribute.blocks.push_back( data );
    }
    // the default value (a boolean as 32 bits), then the flags
    if ( CUnrealMeshDescription::ATTRIBUTE_NAME == attribute.type )
    {
        CORE::CString text;
        if ( !cursor.ReadString( text ) )
            return false;
    }
    else if ( !cursor.Skip( CUnrealMeshDescription::ATTRIBUTE_BOOL == attribute.type ? 4 : typeBytes ) )
        return false;
    cursor.ReadUInt32();
    return !cursor.HasError();
}

/*-------------------------------------------------------------------------*/

/** An attribute set of the UE 4 layout: the id count, the number of attributes, the attributes */
static bool
ReadUe4AttributeSet( CCursor& cursor, const char* what, CUnrealMeshDescription::SChannel& channel )
{GUCEF_TRACE;

    const UInt32 elementCount = cursor.ReadUInt32();
    const UInt32 attributeCount = cursor.ReadUInt32();
    if ( cursor.HasError() )
        return false;
    // the releases before 4.25 keep the values up to the highest allocated id: the ids behind it are free and get defaults
    UInt32 usedCount = channel.slotCount;
    while ( usedCount > 0 && !channel.IsAllocated( usedCount - 1 ) )
        --usedCount;
    if ( elementCount < usedCount || elementCount > channel.slotCount || (UInt64) attributeCount * 16 > cursor.GetRemaining() )
        return cursor.Fail( CORE::CString( "The attributes of the " ) + what + " are for " + CORE::UInt32ToString( elementCount ) + " ids where the element has " + CORE::UInt32ToString( channel.slotCount ) );
    for ( UInt32 a=0; a<attributeCount; ++a )
    {
        CUnrealMeshDescription::SAttribute attribute;
        if ( !ReadUe4Attribute( cursor, elementCount, attribute ) )
            return false;
        if ( elementCount < channel.slotCount )
        {
            attribute.slotCount = channel.slotCount;
            for ( size_t b=0; b<attribute.blocks.size(); ++b )
                if ( CUnrealMeshDescription::ATTRIBUTE_NAME != attribute.type )
                    attribute.blocks[ b ].resize( (size_t) channel.slotCount * attribute.valuesPerId * attribute.bytesPerValue, 0 );
            for ( size_t n=0; n<attribute.names.size(); ++n )
                attribute.names[ n ].resize( channel.slotCount );
        }
        channel.attributes.push_back( attribute );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** An int32 attribute with one value per id, all -1 until set */
static void
MakeIndexAttribute( const char* name, UInt32 slotCount, UInt32 valuesPerId, CUnrealMeshDescription::SAttribute& attribute )
{GUCEF_TRACE;

    attribute.name = name;
    attribute.type = CUnrealMeshDescription::ATTRIBUTE_INT32;
    attribute.valuesPerId = valuesPerId;
    attribute.slotCount = slotCount;
    attribute.bytesPerValue = 4;
    attribute.blocks.assign( 1, GUCEF::vector< UInt8 >( (size_t) slotCount * valuesPerId * 4, 0xFF ) );
}

/*-------------------------------------------------------------------------*/

static void
SetIndexValue( CUnrealMeshDescription::SAttribute& attribute, UInt32 id, UInt32 index, UInt32 value )
{
    memcpy( &attribute.blocks[ 0 ][ ( (size_t) id * attribute.valuesPerId + index ) * 4 ], &value, 4 );
}

/*-------------------------------------------------------------------------*/

namespace {

/** A channel of 'count' ids, all allocated */
CUnrealMeshDescription::SChannel
FullChannel( UInt32 count )
{
    CUnrealMeshDescription::SChannel channel;
    channel.slotCount = count;
    channel.allocated.assign( count, 1 );
    return channel;
}

/** An attribute of 'count' ids with one block per entry of 'blocks' */
CUnrealMeshDescription::SAttribute
MakeAttribute( const char* name, UInt32 type, UInt32 valuesPerId, UInt32 bytesPerValue, UInt32 count )
{
    CUnrealMeshDescription::SAttribute attribute;
    attribute.name = name;
    attribute.type = type;
    attribute.valuesPerId = valuesPerId;
    attribute.bytesPerValue = bytesPerValue;
    attribute.slotCount = count;
    return attribute;
}

/** The linear value of a colour byte in sRGB, as the engine converts a colour of a raw mesh */
Float32
SrgbToLinear( UInt8 value )
{
    const Float32 v = (Float32) value / 255.0f;
    return v <= 0.04045f ? v / 12.92f : powf( ( v + 0.055f ) / 1.055f, 2.4f );
}

}

/*-------------------------------------------------------------------------*/

bool
CUnrealMeshDescription::ReadRawMesh( const UInt8* bytes, UInt64 size, const GUCEF::vector< Int32 >& sectionMaterials )
{GUCEF_TRACE;

    m_elements.clear();
    m_error.Clear();
    UInt64 offset = 0;
    struct SArray
    {
        UInt64 offset;
        UInt32 count;
    };
    // an array: a count, then count elements of 'elementBytes' bytes, checked against what remains
    #define GUCEF_RAWMESH_ARRAY( target, elementBytes, label )                                                              \
        {                                                                                                                   \
            if ( offset + 4 > size )                                                                                        \
            {                                                                                                               \
                m_error = CORE::CString( "The raw mesh ends before the array " ) + label;                                   \
                return false;                                                                                               \
            }                                                                                                               \
            Int32 n = 0;                                                                                                    \
            memcpy( &n, bytes + offset, 4 );                                                                                \
            offset += 4;                                                                                                    \
            if ( n < 0 || (UInt64) n * (elementBytes) > size - offset )                                                     \
            {                                                                                                               \
                m_error = CORE::CString( "The raw mesh array " ) + label + " has a count that is not valid at " + CORE::UInt64ToString( offset - 4 ); \
                return false;                                                                                               \
            }                                                                                                               \
            target.offset = offset;                                                                                         \
            target.count = (UInt32) n;                                                                                      \
            offset += (UInt64) n * (elementBytes);                                                                          \
        }

    if ( size < 8 )
    {
        m_error = "The raw mesh is too small to hold its version";
        return false;
    }
    Int32 version = 0;
    memcpy( &version, bytes, 4 );
    offset = 8;
    SArray faceMaterials, smoothing, positions, wedges, tangentX, tangentY, tangentZ, uvs[ 8 ], colours, importMap;
    GUCEF_RAWMESH_ARRAY( faceMaterials, 4, "of face materials" );
    GUCEF_RAWMESH_ARRAY( smoothing, 4, "of smoothing masks" );
    GUCEF_RAWMESH_ARRAY( positions, 12, "of vertex positions" );
    GUCEF_RAWMESH_ARRAY( wedges, 4, "of wedge indices" );
    GUCEF_RAWMESH_ARRAY( tangentX, 12, "of tangents" );
    GUCEF_RAWMESH_ARRAY( tangentY, 12, "of binormals" );
    GUCEF_RAWMESH_ARRAY( tangentZ, 12, "of normals" );
    for ( UInt32 u=0; u<8; ++u )
        GUCEF_RAWMESH_ARRAY( uvs[ u ], 8, "of texture coordinates" );
    GUCEF_RAWMESH_ARRAY( colours, 4, "of colours" );
    if ( version >= 1 )
        GUCEF_RAWMESH_ARRAY( importMap, 4, "of import indices" );
    #undef GUCEF_RAWMESH_ARRAY
    if ( offset != size )
    {
        m_error = "The raw mesh has " + CORE::UInt64ToString( size - offset ) + " bytes after its last array (version " + CORE::Int32ToString( version ) + ")";
        return false;
    }

    const UInt32 wedgeCount = wedges.count;
    const UInt32 faceCount = wedgeCount / 3;
    if ( 0 != wedgeCount % 3 || faceMaterials.count != faceCount )
    {
        m_error = "The raw mesh has " + CORE::UInt32ToString( wedgeCount ) + " wedges for " + CORE::UInt32ToString( faceMaterials.count ) + " faces";
        return false;
    }
    for ( UInt32 w=0; w<wedgeCount; ++w )
    {
        UInt32 vertex = 0;
        memcpy( &vertex, bytes + wedges.offset + (UInt64) w * 4, 4 );
        if ( vertex >= positions.count )
        {
            m_error = "A wedge of the raw mesh refers to a vertex that does not exist";
            return false;
        }
    }
    const SArray* perWedge[] = { &tangentX, &tangentY, &tangentZ, &colours };
    for ( UInt32 a=0; a<4; ++a )
        if ( 0 != perWedge[ a ]->count && perWedge[ a ]->count != wedgeCount )
        {
            m_error = "A wedge attribute of the raw mesh does not have one value per wedge";
            return false;
        }

    // vertices
    SElement vertices;
    vertices.name = "Vertices";
    vertices.channels.push_back( FullChannel( positions.count ) );
    SAttribute position = MakeAttribute( "Position", ATTRIBUTE_VECTOR3, 1, 12, positions.count );
    position.blocks.push_back( GUCEF::vector< UInt8 >( bytes + positions.offset, bytes + positions.offset + (size_t) positions.count * 12 ) );
    vertices.channels[ 0 ].attributes.push_back( position );

    // vertex instances: one per wedge
    SElement instances;
    instances.name = "VertexInstances";
    instances.channels.push_back( FullChannel( wedgeCount ) );
    SAttribute vertexIndex = MakeAttribute( "VertexIndex", ATTRIBUTE_INT32, 1, 4, wedgeCount );
    vertexIndex.blocks.push_back( GUCEF::vector< UInt8 >( bytes + wedges.offset, bytes + wedges.offset + (size_t) wedgeCount * 4 ) );
    instances.channels[ 0 ].attributes.push_back( vertexIndex );
    if ( 0 != tangentZ.count )
    {
        SAttribute normal = MakeAttribute( "Normal", ATTRIBUTE_VECTOR3, 1, 12, wedgeCount );
        normal.blocks.push_back( GUCEF::vector< UInt8 >( bytes + tangentZ.offset, bytes + tangentZ.offset + (size_t) wedgeCount * 12 ) );
        instances.channels[ 0 ].attributes.push_back( normal );
    }
    if ( 0 != tangentX.count )
    {
        SAttribute tangent = MakeAttribute( "Tangent", ATTRIBUTE_VECTOR3, 1, 12, wedgeCount );
        tangent.blocks.push_back( GUCEF::vector< UInt8 >( bytes + tangentX.offset, bytes + tangentX.offset + (size_t) wedgeCount * 12 ) );
        instances.channels[ 0 ].attributes.push_back( tangent );
        if ( 0 != tangentY.count && 0 != tangentZ.count )
        {
            // the sign of the determinant of the tangent basis
            SAttribute sign = MakeAttribute( "BinormalSign", ATTRIBUTE_FLOAT, 1, 4, wedgeCount );
            sign.blocks.push_back( GUCEF::vector< UInt8 >( (size_t) wedgeCount * 4 ) );
            for ( UInt32 w=0; w<wedgeCount; ++w )
            {
                Float32 x[ 3 ], y[ 3 ], z[ 3 ];
                memcpy( x, bytes + tangentX.offset + (UInt64) w * 12, 12 );
                memcpy( y, bytes + tangentY.offset + (UInt64) w * 12, 12 );
                memcpy( z, bytes + tangentZ.offset + (UInt64) w * 12, 12 );
                const Float32 determinant = x[ 0 ] * ( y[ 1 ] * z[ 2 ] - y[ 2 ] * z[ 1 ] ) - x[ 1 ] * ( y[ 0 ] * z[ 2 ] - y[ 2 ] * z[ 0 ] ) + x[ 2 ] * ( y[ 0 ] * z[ 1 ] - y[ 1 ] * z[ 0 ] );
                const Float32 value = determinant < 0.0f ? -1.0f : 1.0f;
                memcpy( &sign.blocks[ 0 ][ (size_t) w * 4 ], &value, 4 );
            }
            instances.channels[ 0 ].attributes.push_back( sign );
        }
    }
    SAttribute uv = MakeAttribute( "TextureCoordinate", ATTRIBUTE_VECTOR2, 1, 8, wedgeCount );
    for ( UInt32 u=0; u<8; ++u )
    {
        if ( uvs[ u ].count != wedgeCount || 0 == wedgeCount )
            break;      // the sets in use come first
        uv.blocks.push_back( GUCEF::vector< UInt8 >( bytes + uvs[ u ].offset, bytes + uvs[ u ].offset + (size_t) wedgeCount * 8 ) );
    }
    if ( !uv.blocks.empty() )
        instances.channels[ 0 ].attributes.push_back( uv );
    if ( 0 != colours.count )
    {
        // a colour is four bytes, blue green red alpha; the engine takes it as sRGB
        SAttribute colour = MakeAttribute( "Color", ATTRIBUTE_VECTOR4, 1, 16, wedgeCount );
        colour.blocks.push_back( GUCEF::vector< UInt8 >( (size_t) wedgeCount * 16 ) );
        for ( UInt32 w=0; w<wedgeCount; ++w )
        {
            const UInt8* bgra = bytes + colours.offset + (UInt64) w * 4;
            const Float32 value[ 4 ] = { SrgbToLinear( bgra[ 2 ] ), SrgbToLinear( bgra[ 1 ] ), SrgbToLinear( bgra[ 0 ] ), (Float32) bgra[ 3 ] / 255.0f };
            memcpy( &colour.blocks[ 0 ][ (size_t) w * 16 ], value, 16 );
        }
        instances.channels[ 0 ].attributes.push_back( colour );
    }

    // triangles: one per face, its corners the wedges of the face, its polygon group the one of the material slot of the face.
    // The groups are numbered in the order of their slots, one per slot in use: the number of groups never exceeds the number
    // of faces, whatever the values of the slots are
    GUCEF::vector< Int32 > faceSlots( faceCount );
    GUCEF::map< Int32, UInt32 > groupOfSlot;
    for ( UInt32 f=0; f<faceCount; ++f )
    {
        Int32 material = 0;
        memcpy( &material, bytes + faceMaterials.offset + (UInt64) f * 4, 4 );
        if ( material >= 0 && (size_t) material < sectionMaterials.size() && sectionMaterials[ (size_t) material ] >= 0 )
            material = sectionMaterials[ (size_t) material ];
        if ( material < 0 )
            material = 0;
        faceSlots[ f ] = material;
        groupOfSlot[ material ] = 0;
    }
    UInt32 groupCount = 0;
    GUCEF::vector< Int32 > slotOfGroup;
    for ( GUCEF::map< Int32, UInt32 >::iterator i = groupOfSlot.begin(); i != groupOfSlot.end(); ++i )
    {
        (*i).second = groupCount++;
        slotOfGroup.push_back( (*i).first );
    }

    SElement triangles;
    triangles.name = "Triangles";
    triangles.channels.push_back( FullChannel( faceCount ) );
    SAttribute corners = MakeAttribute( "VertexInstanceIndex", ATTRIBUTE_INT32, 3, 4, faceCount );
    corners.blocks.push_back( GUCEF::vector< UInt8 >( (size_t) faceCount * 12 ) );
    SAttribute group = MakeAttribute( "PolygonGroupIndex", ATTRIBUTE_INT32, 1, 4, faceCount );
    group.blocks.push_back( GUCEF::vector< UInt8 >( (size_t) faceCount * 4 ) );
    for ( UInt32 f=0; f<faceCount; ++f )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const Int32 wedge = (Int32) ( f * 3 + c );
            memcpy( &corners.blocks[ 0 ][ (size_t) f * 12 + c * 4 ], &wedge, 4 );
        }
        const Int32 groupId = (Int32) groupOfSlot[ faceSlots[ f ] ];
        memcpy( &group.blocks[ 0 ][ (size_t) f * 4 ], &groupId, 4 );
    }
    triangles.channels[ 0 ].attributes.push_back( corners );
    triangles.channels[ 0 ].attributes.push_back( group );

    // the material slot of each group
    SElement groups;
    groups.name = "PolygonGroups";
    groups.channels.push_back( FullChannel( groupCount ) );
    SAttribute slotIndex = MakeAttribute( "MaterialSlotIndex", ATTRIBUTE_INT32, 1, 4, groupCount );
    slotIndex.blocks.push_back( GUCEF::vector< UInt8 >( (size_t) groupCount * 4 ) );
    for ( UInt32 g=0; g<groupCount; ++g )
        memcpy( &slotIndex.blocks[ 0 ][ (size_t) g * 4 ], &slotOfGroup[ g ], 4 );
    groups.channels[ 0 ].attributes.push_back( slotIndex );

    m_elements.push_back( vertices );
    m_elements.push_back( instances );
    m_elements.push_back( triangles );
    m_elements.push_back( groups );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMeshDescription::ReadUe4Layout( const UInt8* bytes, UInt64 size )
{GUCEF_TRACE;

    m_elements.clear();
    m_error.Clear();
    CCursor cursor( bytes, size );
    SElement vertices, instances, edges, polygons, triangles, groups;
    vertices.name = "Vertices";
    instances.name = "VertexInstances";
    edges.name = "Edges";
    polygons.name = "Polygons";
    triangles.name = "Triangles";
    groups.name = "PolygonGroups";
    SChannel vertexChannel, instanceChannel, edgeChannel, polygonChannel, triangleChannel, groupChannel;
    UInt32 setCount = 0;
    bool ok = true;

    // vertices: the allocated ids only
    ok = ok && ReadUe4BitArray( cursor, "vertices", vertexChannel.allocated, setCount );
    vertexChannel.slotCount = (UInt32) vertexChannel.allocated.size();

    // vertex instances: the vertex of each
    SAttribute vertexIndex;
    if ( ok )
        ok = ReadUe4BitArray( cursor, "vertex instances", instanceChannel.allocated, setCount );
    if ( ok )
    {
        instanceChannel.slotCount = (UInt32) instanceChannel.allocated.size();
        if ( (UInt64) setCount * 4 > cursor.GetRemaining() )
            ok = cursor.Fail( "The vertex instances of the mesh description hold more vertices than the payload" );
        MakeIndexAttribute( "VertexIndex", instanceChannel.slotCount, 1, vertexIndex );
        for ( UInt32 id=0; ok && id<instanceChannel.slotCount; ++id )
            if ( instanceChannel.IsAllocated( id ) )
                SetIndexValue( vertexIndex, id, 0, cursor.ReadUInt32() );
    }

    // edges: the two vertices of each (not used by the readers of the meshes)
    if ( ok )
        ok = ReadUe4BitArray( cursor, "edges", edgeChannel.allocated, setCount ) && cursor.Skip( (UInt64) setCount * 8 );
    edgeChannel.slotCount = (UInt32) edgeChannel.allocated.size();

    // polygons: the perimeter (empty in the packages; its vertex instances are passed over) and the polygon group of each
    GUCEF::vector< Int32 > groupOfPolygon;
    if ( ok )
        ok = ReadUe4BitArray( cursor, "polygons", polygonChannel.allocated, setCount );
    polygonChannel.slotCount = (UInt32) polygonChannel.allocated.size();
    if ( ok )
    {
        groupOfPolygon.assign( polygonChannel.slotCount, -1 );
        for ( UInt32 id=0; ok && id<polygonChannel.slotCount; ++id )
        {
            if ( !polygonChannel.IsAllocated( id ) )
                continue;
            const UInt32 perimeter = cursor.ReadUInt32();
            ok = !cursor.HasError() && ( (UInt64) perimeter * 4 <= cursor.GetRemaining() || cursor.Fail( "A polygon of the mesh description has a perimeter longer than the payload" ) );
            ok = ok && cursor.Skip( (UInt64) perimeter * 4 );
            groupOfPolygon[ id ] = (Int32) cursor.ReadUInt32();
            ok = ok && !cursor.HasError();
        }
    }

    // polygon groups: the allocated ids only
    if ( ok )
        ok = ReadUe4BitArray( cursor, "polygon groups", groupChannel.allocated, setCount );
    groupChannel.slotCount = (UInt32) groupChannel.allocated.size();

    // the attribute sets
    ok = ok && ReadUe4AttributeSet( cursor, "vertices", vertexChannel );
    ok = ok && ReadUe4AttributeSet( cursor, "vertex instances", instanceChannel );
    ok = ok && ReadUe4AttributeSet( cursor, "edges", edgeChannel );
    ok = ok && ReadUe4AttributeSet( cursor, "polygons", polygonChannel );
    ok = ok && ReadUe4AttributeSet( cursor, "polygon groups", groupChannel );

    // triangles: three vertex instances and the polygon of each; the polygon gives the group
    if ( ok )
        ok = ReadUe4BitArray( cursor, "triangles", triangleChannel.allocated, setCount );
    if ( ok )
    {
        triangleChannel.slotCount = (UInt32) triangleChannel.allocated.size();
        if ( (UInt64) setCount * 16 > cursor.GetRemaining() )
            ok = cursor.Fail( "The triangles of the mesh description hold more corners than the payload" );
        SAttribute corners, group;
        MakeIndexAttribute( "VertexInstanceIndex", triangleChannel.slotCount, 3, corners );
        MakeIndexAttribute( "PolygonGroupIndex", triangleChannel.slotCount, 1, group );
        for ( UInt32 id=0; ok && id<triangleChannel.slotCount; ++id )
        {
            if ( !triangleChannel.IsAllocated( id ) )
                continue;
            for ( UInt32 c=0; c<3; ++c )
                SetIndexValue( corners, id, c, cursor.ReadUInt32() );
            const UInt32 polygon = cursor.ReadUInt32();
            if ( polygon >= polygonChannel.slotCount || !polygonChannel.IsAllocated( polygon ) )
                ok = cursor.Fail( "A triangle of the mesh description refers to a polygon that does not exist" );
            else
                SetIndexValue( group, id, 0, (UInt32) groupOfPolygon[ polygon ] );
        }
        triangleChannel.attributes.push_back( corners );
        triangleChannel.attributes.push_back( group );
    }
    ok = ok && ReadUe4AttributeSet( cursor, "triangles", triangleChannel );
    if ( ok && 0 != cursor.GetRemaining() )
        ok = cursor.Fail( "The mesh description has " + CORE::UInt64ToString( cursor.GetRemaining() ) + " bytes behind the end of its layout" );
    if ( !ok || cursor.HasError() )
    {
        m_error = cursor.GetError();
        return false;
    }

    instanceChannel.attributes.insert( instanceChannel.attributes.begin(), vertexIndex );
    vertices.channels.push_back( vertexChannel );
    instances.channels.push_back( instanceChannel );
    edges.channels.push_back( edgeChannel );
    polygons.channels.push_back( polygonChannel );
    triangles.channels.push_back( triangleChannel );
    groups.channels.push_back( groupChannel );
    m_elements.push_back( vertices );
    m_elements.push_back( instances );
    m_elements.push_back( edges );
    m_elements.push_back( polygons );
    m_elements.push_back( triangles );
    m_elements.push_back( groups );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
