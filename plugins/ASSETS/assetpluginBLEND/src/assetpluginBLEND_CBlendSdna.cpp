/*
 *  assetpluginBLEND: The struct catalogue of a Blender file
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginBLEND_CBlendSdna.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The reader of the numbers of the record: bounds checked, with the byte order of the file */
class CReader
{
    public:

    CReader( const UInt8* data, UInt64 size, bool isLittleEndian ) : m_data( data ), m_size( size ), m_position( 0 ), m_isLittleEndian( isLittleEndian ), m_isOk( true ) {}

    bool IsOk( void ) const { return m_isOk; }
    UInt64 GetPosition( void ) const { return m_position; }

    bool Match( const char* tag )
    {
        if ( m_position + 4 > m_size || 0 != memcmp( m_data + m_position, tag, 4 ) )
        {
            m_isOk = false;
            return false;
        }
        m_position += 4;
        return true;
    }

    UInt32 U32( void )
    {
        if ( m_position + 4 > m_size ) { m_isOk = false; return 0; }
        const UInt8* b = m_data + m_position;
        m_position += 4;
        return m_isLittleEndian ? ( (UInt32) b[ 0 ] | ( (UInt32) b[ 1 ] << 8 ) | ( (UInt32) b[ 2 ] << 16 ) | ( (UInt32) b[ 3 ] << 24 ) )
                                : ( (UInt32) b[ 3 ] | ( (UInt32) b[ 2 ] << 8 ) | ( (UInt32) b[ 1 ] << 16 ) | ( (UInt32) b[ 0 ] << 24 ) );
    }

    UInt32 U16( void )
    {
        if ( m_position + 2 > m_size ) { m_isOk = false; return 0; }
        const UInt8* b = m_data + m_position;
        m_position += 2;
        return m_isLittleEndian ? ( (UInt32) b[ 0 ] | ( (UInt32) b[ 1 ] << 8 ) ) : ( (UInt32) b[ 1 ] | ( (UInt32) b[ 0 ] << 8 ) );
    }

    /** A text that ends with a NUL */
    CORE::CString Text( void )
    {
        UInt64 end = m_position;
        while ( end < m_size && 0 != m_data[ end ] )
            ++end;
        if ( end >= m_size ) { m_isOk = false; return CORE::CString::Empty; }
        const CORE::CString text( reinterpret_cast< const char* >( m_data + m_position ), (UInt32) ( end - m_position ) );
        m_position = end + 1;
        return text;
    }

    void Align4( void )
    {
        m_position = ( m_position + 3 ) & ~(UInt64) 3;
        if ( m_position > m_size )
            m_isOk = false;
    }

    private:

    const UInt8* m_data;
    UInt64 m_size;
    UInt64 m_position;
    bool m_isLittleEndian;
    bool m_isOk;
};

}

/*-------------------------------------------------------------------------*/

CBlendSdna::CBlendSdna( void )
    : m_structNames()
    , m_structSizes()
    , m_structFields()
    , m_fieldIndices()
    , m_structIndices()
    , m_empty()
    , m_emptyField()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBlendSdna::Clear( void )
{GUCEF_TRACE;

    m_structNames.clear();
    m_structSizes.clear();
    m_structFields.clear();
    m_fieldIndices.clear();
    m_structIndices.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSdna::GetStructCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_structNames.size();
}

/*-------------------------------------------------------------------------*/

Int32
CBlendSdna::FindStruct( const CORE::CString& name ) const
{GUCEF_TRACE;

    TNameMap::const_iterator i = m_structIndices.find( name );
    return i == m_structIndices.end() ? -1 : (*i).second;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBlendSdna::GetStructName( UInt32 structIndex ) const
{GUCEF_TRACE;

    return structIndex < m_structNames.size() ? m_structNames[ structIndex ] : m_empty;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSdna::GetStructSize( UInt32 structIndex ) const
{GUCEF_TRACE;

    return structIndex < m_structSizes.size() ? m_structSizes[ structIndex ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSdna::GetFieldCount( UInt32 structIndex ) const
{GUCEF_TRACE;

    return structIndex < m_structFields.size() ? (UInt32) m_structFields[ structIndex ].size() : 0;
}

/*-------------------------------------------------------------------------*/

const CBlendField&
CBlendSdna::GetField( UInt32 structIndex, UInt32 fieldIndex ) const
{GUCEF_TRACE;

    if ( structIndex < m_structFields.size() && fieldIndex < m_structFields[ structIndex ].size() )
        return m_structFields[ structIndex ][ fieldIndex ];
    return m_emptyField;
}

/*-------------------------------------------------------------------------*/

const CBlendField*
CBlendSdna::FindField( UInt32 structIndex, const CORE::CString& name ) const
{GUCEF_TRACE;

    if ( structIndex >= m_fieldIndices.size() )
        return GUCEF_NULL;
    TNameMap::const_iterator i = m_fieldIndices[ structIndex ].find( name );
    return i == m_fieldIndices[ structIndex ].end() ? GUCEF_NULL : &m_structFields[ structIndex ][ (*i).second ];
}

/*-------------------------------------------------------------------------*/

bool
CBlendSdna::ReadDecoratedName( const CORE::CString& decorated, CORE::CString& name, UInt32& pointerDepth, bool& isFunctionPointer, CBlendField::TDimensionVector& dimensions )
{GUCEF_TRACE;

    // forms: "x", "*x", "**x", "x[3]", "x[4][4]", "*x[2]", "(*func)()", "(*func[2])()", and the unnamed "[3]" of padding in old files
    const char* text = decorated.C_String();
    UInt32 length = decorated.Length();
    UInt32 start = 0;
    pointerDepth = 0;
    isFunctionPointer = false;
    dimensions.clear();

    if ( length > 0 && '(' == text[ 0 ] )
    {
        isFunctionPointer = true;
        start = 1;
    }
    while ( start < length && '*' == text[ start ] )
    {
        ++pointerDepth;
        ++start;
    }
    UInt32 end = start;
    while ( end < length && '[' != text[ end ] && ')' != text[ end ] )
        ++end;
    if ( end == start )
    {
        // old files hold padding without a name ("[3]"): the field takes room but no code can ask for it by name
        const bool hasBrackets = end < length && '[' == text[ end ];
        if ( !hasBrackets && 0 == pointerDepth )
            return false;
        name = CORE::CString::Empty;
    }
    else
        name = CORE::CString( text + start, end - start );

    // the array brackets (of a function pointer: those inside the first parentheses)
    UInt32 at = end;
    while ( at < length && '[' == text[ at ] )
    {
        UInt32 close = at + 1;
        UInt32 value = 0;
        bool hasDigits = false;
        while ( close < length && text[ close ] >= '0' && text[ close ] <= '9' )
        {
            value = value * 10 + (UInt32) ( text[ close ] - '0' );
            hasDigits = true;
            ++close;
        }
        if ( close >= length || ']' != text[ close ] || !hasDigits || 0 == value )
            return false;                     // a size by a name or a missing size is not a SDNA that a file can have
        dimensions.push_back( value );
        at = close + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendSdna::Parse( const UInt8* data, UInt64 size, UInt32 pointerSize, bool isLittleEndian, CORE::CString& error )
{GUCEF_TRACE;

    Clear();
    CReader reader( data, size, isLittleEndian );
    if ( !reader.Match( "SDNA" ) || !reader.Match( "NAME" ) )
    {
        error = "The DNA1 block does not start with SDNA and NAME";
        return false;
    }

    const UInt32 nameCount = reader.U32();
    if ( !reader.IsOk() || nameCount > size )
    {
        error = "The SDNA has a name count that does not fit in the block";
        return false;
    }
    CORE::CString::StringVector names;
    for ( UInt32 i=0; i<nameCount && reader.IsOk(); ++i )
        names.push_back( reader.Text() );
    reader.Align4();
    if ( !reader.IsOk() || !reader.Match( "TYPE" ) )
    {
        error = "The SDNA names are cut short or TYPE does not follow them";
        return false;
    }

    const UInt32 typeCount = reader.U32();
    if ( !reader.IsOk() || typeCount > size )
    {
        error = "The SDNA has a type count that does not fit in the block";
        return false;
    }
    CORE::CString::StringVector types;
    for ( UInt32 i=0; i<typeCount && reader.IsOk(); ++i )
        types.push_back( reader.Text() );
    reader.Align4();
    if ( !reader.IsOk() || !reader.Match( "TLEN" ) )
    {
        error = "The SDNA types are cut short or TLEN does not follow them";
        return false;
    }

    GUCEF::vector< UInt32 > typeSizes;
    for ( UInt32 i=0; i<typeCount && reader.IsOk(); ++i )
        typeSizes.push_back( reader.U16() );
    reader.Align4();
    if ( !reader.IsOk() || !reader.Match( "STRC" ) )
    {
        error = "The SDNA type sizes are cut short or STRC does not follow them";
        return false;
    }

    const UInt32 structCount = reader.U32();
    if ( !reader.IsOk() || structCount > size )
    {
        error = "The SDNA has a struct count that does not fit in the block";
        return false;
    }

    // the type index of every struct, so that a field of a struct type finds its struct
    GUCEF::vector< UInt32 > structTypes;
    GUCEF::vector< GUCEF::vector< UInt32 > > fieldTypes;
    GUCEF::vector< GUCEF::vector< UInt32 > > fieldNames;
    for ( UInt32 s=0; s<structCount; ++s )
    {
        const UInt32 typeIndex = reader.U16();
        const UInt32 fieldCount = reader.U16();
        if ( !reader.IsOk() || typeIndex >= typeCount )
        {
            error = "Struct " + CORE::UInt32ToString( s ) + " of the SDNA has a type that is not in the type list";
            return false;
        }
        GUCEF::vector< UInt32 > ft, fn;
        for ( UInt32 f=0; f<fieldCount; ++f )
        {
            const UInt32 t = reader.U16();
            const UInt32 n = reader.U16();
            if ( !reader.IsOk() || t >= typeCount || n >= nameCount )
            {
                error = "A field of struct " + types[ typeIndex ] + " in the SDNA names a type or a name that is not in the lists";
                return false;
            }
            ft.push_back( t );
            fn.push_back( n );
        }
        structTypes.push_back( typeIndex );
        fieldTypes.push_back( ft );
        fieldNames.push_back( fn );
    }

    GUCEF::vector< Int32 > structOfType( typeCount, -1 );
    for ( UInt32 s=0; s<structCount; ++s )
        structOfType[ structTypes[ s ] ] = (Int32) s;

    for ( UInt32 s=0; s<structCount; ++s )
    {
        const UInt32 structSize = typeSizes[ structTypes[ s ] ];
        TFieldVector fields;
        TNameMap indices;
        UInt32 offset = 0;
        for ( size_t f=0; f<fieldTypes[ s ].size(); ++f )
        {
            const UInt32 t = fieldTypes[ s ][ f ];
            CORE::CString name;
            UInt32 pointerDepth = 0;
            CBlendField::TDimensionVector dimensions;
            bool isFunctionPointer = false;
            if ( !ReadDecoratedName( names[ fieldNames[ s ][ f ] ], name, pointerDepth, isFunctionPointer, dimensions ) )
            {
                error = "The field name \"" + names[ fieldNames[ s ][ f ] ] + "\" of struct " + types[ structTypes[ s ] ] + " in the SDNA is not a name that Blender writes";
                return false;
            }
            const UInt32 elementSize = ( pointerDepth > 0 || isFunctionPointer ) ? pointerSize : typeSizes[ t ];
            UInt64 elements = 1;
            for ( size_t d=0; d<dimensions.size() && elements <= 0xFFFFFFFFULL; ++d )
                elements *= dimensions[ d ];
            const UInt64 fieldSize = elements > 0xFFFFFFFFULL ? 0xFFFFFFFFULL + 1 : (UInt64) elementSize * elements;
            if ( elements > 0xFFFFFFFFULL || (UInt64) offset + fieldSize > 0xFFFFFFFFULL )
            {
                error = "Struct " + types[ structTypes[ s ] ] + " in the SDNA is larger than 4 GiB";
                return false;
            }
            if ( !name.IsNULLOrEmpty() )
                indices[ name ] = (Int32) fields.size();
            fields.push_back( CBlendField( name, types[ t ], structOfType[ t ], offset, (UInt32) fieldSize, elementSize, pointerDepth, isFunctionPointer, dimensions ) );
            offset += (UInt32) fieldSize;
        }
        if ( offset > structSize )
        {
            error = "The fields of struct " + types[ structTypes[ s ] ] + " in the SDNA add up to " + CORE::UInt32ToString( offset ) + " bytes, more than its size of " + CORE::UInt32ToString( structSize );
            return false;
        }
        m_structNames.push_back( types[ structTypes[ s ] ] );
        m_structSizes.push_back( structSize );
        m_structFields.push_back( fields );
        m_fieldIndices.push_back( indices );
        m_structIndices[ types[ structTypes[ s ] ] ] = (Int32) s;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
