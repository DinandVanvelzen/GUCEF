/*
 *  assetpluginBLEND: A struct inside a Blender file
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

#include "assetpluginBLEND_CBlendStructView.h"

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

/** Whether the type name of a numeric SDNA type is unsigned */
bool
IsUnsignedType( const CORE::CString& typeName )
{
    const char* t = typeName.C_String();
    return 'u' == t[ 0 ] || ( 'b' == t[ 0 ] && 'o' == t[ 1 ] );
}

}

/*-------------------------------------------------------------------------*/

CBlendStructView::CBlendStructView( void )
    : m_file( GUCEF_NULL )
    , m_offset( 0 )
    , m_structIndex( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlendStructView::CBlendStructView( const CBlendFile* file, UInt64 offset, Int32 structIndex )
    : m_file( file )
    , m_offset( offset )
    , m_structIndex( structIndex )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlendStructView
CBlendStructView::OfBlock( const CBlendFile& file, UInt32 blockIndex )
{GUCEF_TRACE;

    if ( blockIndex >= file.GetBlockCount() )
        return CBlendStructView();
    const CBlendBlock& block = file.GetBlock( blockIndex );
    if ( 0 == block.GetSdnaIndex() || block.GetSdnaIndex() >= file.GetSdna().GetStructCount() )
        return CBlendStructView();
    return CBlendStructView( &file, block.GetDataOffset(), (Int32) block.GetSdnaIndex() );
}

/*-------------------------------------------------------------------------*/

bool
CBlendStructView::IsValid( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_file || m_structIndex < 0 )
        return false;
    return GUCEF_NULL != m_file->GetBytes( m_offset, m_file->GetSdna().GetStructSize( (UInt32) m_structIndex ) );
}

/*-------------------------------------------------------------------------*/

const CBlendFile* CBlendStructView::GetFile( void ) const { GUCEF_TRACE; return m_file; }
UInt64 CBlendStructView::GetOffset( void ) const { GUCEF_TRACE; return m_offset; }
Int32 CBlendStructView::GetStructIndex( void ) const { GUCEF_TRACE; return m_structIndex; }

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBlendStructView::GetStructName( void ) const
{GUCEF_TRACE;

    static const CORE::CString none;
    return GUCEF_NULL == m_file || m_structIndex < 0 ? none : m_file->GetSdna().GetStructName( (UInt32) m_structIndex );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendStructView::GetIdName( void ) const
{GUCEF_TRACE;

    const CORE::CString full = GetIdCode().IsNULLOrEmpty() ? CORE::CString::Empty : ( Has( "id.name" ) ? GetString( "id.name" ) : GetString( "name" ) );
    return full.Length() > 2 ? CORE::CString( full.C_String() + 2 ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendStructView::GetIdCode( void ) const
{GUCEF_TRACE;

    const CORE::CString full = Has( "id.name" ) ? GetString( "id.name" ) : ( "ID" == GetStructName() ? GetString( "name" ) : CORE::CString::Empty );
    return full.Length() >= 2 ? CORE::CString( full.C_String(), 2 ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CBlendStructView
CBlendStructView::Element( UInt32 index ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_file || m_structIndex < 0 )
        return CBlendStructView();
    // an element has to be in the same block as the struct it is counted from
    const UInt64 size = m_file->GetSdna().GetStructSize( (UInt32) m_structIndex );
    const UInt64 available = m_file->GetBytesToBlockEnd( m_offset );
    if ( 0 == size || size * ( (UInt64) index + 1 ) > available )
        return CBlendStructView();
    return CBlendStructView( m_file, m_offset + size * index, m_structIndex );
}

/*-------------------------------------------------------------------------*/

bool
CBlendStructView::Locate( const CORE::CString& path, const CBlendField*& field, UInt64& offset ) const
{GUCEF_TRACE;

    field = GUCEF_NULL;
    if ( GUCEF_NULL == m_file || m_structIndex < 0 )
        return false;
    const CBlendSdna& sdna = m_file->GetSdna();
    UInt32 structIndex = (UInt32) m_structIndex;
    offset = m_offset;

    const char* text = path.C_String();
    const UInt32 length = path.Length();
    UInt32 start = 0;
    while ( start <= length )
    {
        UInt32 end = start;
        while ( end < length && '.' != text[ end ] )
            ++end;
        const CBlendField* f = sdna.FindField( structIndex, CORE::CString( text + start, end - start ) );
        if ( GUCEF_NULL == f )
            return false;
        offset += f->GetOffset();
        field = f;
        if ( end >= length )
            return true;
        if ( f->IsPointer() || f->GetStructIndex() < 0 )
            return false;
        structIndex = (UInt32) f->GetStructIndex();
        start = end + 1;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CBlendField*
CBlendStructView::FindField( const CORE::CString& path ) const
{GUCEF_TRACE;

    const CBlendField* field = GUCEF_NULL;
    UInt64 offset = 0;
    return Locate( path, field, offset ) ? field : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CBlendStructView::Has( const CORE::CString& path ) const
{GUCEF_TRACE;

    return GUCEF_NULL != FindField( path );
}

/*-------------------------------------------------------------------------*/

bool
CBlendStructView::ReadNumber( const CBlendField& field, UInt64 offset, Float64& value ) const
{GUCEF_TRACE;

    if ( field.IsPointer() || field.GetStructIndex() >= 0 )
        return false;
    const CORE::CString& type = field.GetTypeName();
    if ( "float" == type )
    {
        if ( GUCEF_NULL == m_file->GetBytes( offset, 4 ) )
            return false;
        value = m_file->ReadFloat32( offset );
        return true;
    }
    if ( "double" == type )
    {
        if ( GUCEF_NULL == m_file->GetBytes( offset, 8 ) )
            return false;
        value = m_file->ReadFloat64( offset );
        return true;
    }
    const UInt32 size = field.GetElementSize();
    if ( 0 == size || size > 8 || GUCEF_NULL == m_file->GetBytes( offset, size ) )
        return false;
    value = IsUnsignedType( type ) ? (Float64) m_file->ReadUnsigned( offset, size ) : (Float64) m_file->ReadSigned( offset, size );
    return true;
}

/*-------------------------------------------------------------------------*/

Int64
CBlendStructView::GetInt( const CORE::CString& path, Int64 fallback ) const
{GUCEF_TRACE;

    const CBlendField* field = GUCEF_NULL;
    UInt64 offset = 0;
    if ( !Locate( path, field, offset ) || field->IsPointer() || field->GetStructIndex() >= 0 )
        return fallback;
    const CORE::CString& type = field->GetTypeName();
    if ( "float" == type || "double" == type )
    {
        Float64 value = 0;
        return ReadNumber( *field, offset, value ) ? (Int64) value : fallback;
    }
    const UInt32 size = field->GetElementSize();
    if ( 0 == size || size > 8 || GUCEF_NULL == m_file->GetBytes( offset, size ) )
        return fallback;
    return IsUnsignedType( type ) ? (Int64) m_file->ReadUnsigned( offset, size ) : m_file->ReadSigned( offset, size );
}

/*-------------------------------------------------------------------------*/

Float64
CBlendStructView::GetFloat( const CORE::CString& path, Float64 fallback ) const
{GUCEF_TRACE;

    const CBlendField* field = GUCEF_NULL;
    UInt64 offset = 0;
    Float64 value = 0;
    if ( !Locate( path, field, offset ) || !ReadNumber( *field, offset, value ) )
        return fallback;
    return value;
}

/*-------------------------------------------------------------------------*/

bool
CBlendStructView::GetBool( const CORE::CString& path, bool fallback ) const
{GUCEF_TRACE;

    return 0 != GetInt( path, fallback ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendStructView::GetString( const CORE::CString& path ) const
{GUCEF_TRACE;

    const CBlendField* field = GUCEF_NULL;
    UInt64 offset = 0;
    if ( !Locate( path, field, offset ) || field->IsPointer() || 1 != field->GetElementSize() )
        return CORE::CString::Empty;
    const UInt8* bytes = m_file->GetBytes( offset, field->GetSize() );
    if ( GUCEF_NULL == bytes )
        return CORE::CString::Empty;
    UInt32 length = 0;
    while ( length < field->GetSize() && 0 != bytes[ length ] )
        ++length;
    return CORE::CString( reinterpret_cast< const char* >( bytes ), length );
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendStructView::GetFloats( const CORE::CString& path, Float32* values, UInt32 maxCount ) const
{GUCEF_TRACE;

    const CBlendField* field = GUCEF_NULL;
    UInt64 offset = 0;
    if ( !Locate( path, field, offset ) )
        return 0;
    const UInt32 count = field->GetElementCount() < maxCount ? field->GetElementCount() : maxCount;
    UInt32 read = 0;
    for ( ; read<count; ++read )
    {
        Float64 value = 0;
        if ( !ReadNumber( *field, offset + (UInt64) read * field->GetElementSize(), value ) )
            break;
        values[ read ] = (Float32) value;
    }
    return read;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendStructView::GetInts( const CORE::CString& path, Int32* values, UInt32 maxCount ) const
{GUCEF_TRACE;

    const CBlendField* field = GUCEF_NULL;
    UInt64 offset = 0;
    if ( !Locate( path, field, offset ) )
        return 0;
    const UInt32 count = field->GetElementCount() < maxCount ? field->GetElementCount() : maxCount;
    UInt32 read = 0;
    for ( ; read<count; ++read )
    {
        Float64 value = 0;
        if ( !ReadNumber( *field, offset + (UInt64) read * field->GetElementSize(), value ) )
            break;
        values[ read ] = (Int32) value;
    }
    return read;
}

/*-------------------------------------------------------------------------*/

UInt64
CBlendStructView::GetPointer( const CORE::CString& path ) const
{GUCEF_TRACE;

    const CBlendField* field = GUCEF_NULL;
    UInt64 offset = 0;
    if ( !Locate( path, field, offset ) || !field->IsPointer() )
        return 0;
    return m_file->ReadPointer( offset );
}

/*-------------------------------------------------------------------------*/

CBlendStructView
CBlendStructView::FromAddress( UInt64 address, Int32 fallbackStruct ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_file )
        return CBlendStructView();
    UInt64 dataOffset = 0, available = 0;
    UInt32 blockIndex = 0;
    if ( !m_file->ResolveAddress( address, dataOffset, available, blockIndex ) )
        return CBlendStructView();
    const UInt32 sdna = m_file->GetBlock( blockIndex ).GetSdnaIndex();
    const Int32 structIndex = 0 != sdna && sdna < m_file->GetSdna().GetStructCount() ? (Int32) sdna : fallbackStruct;
    if ( structIndex < 0 )
        return CBlendStructView();
    CBlendStructView view( m_file, dataOffset, structIndex );
    return view.IsValid() ? view : CBlendStructView();
}

/*-------------------------------------------------------------------------*/

CBlendStructView
CBlendStructView::Deref( const CORE::CString& path ) const
{GUCEF_TRACE;

    const CBlendField* field = GUCEF_NULL;
    UInt64 offset = 0;
    if ( !Locate( path, field, offset ) || !field->IsPointer() || field->IsFunctionPointer() )
        return CBlendStructView();
    const UInt64 address = m_file->ReadPointer( offset );
    if ( 0 == address )
        return CBlendStructView();
    return FromAddress( address, field->GetPointerDepth() < 2 ? field->GetStructIndex() : -1 );
}

/*-------------------------------------------------------------------------*/

CBlendStructView
CBlendStructView::Embedded( const CORE::CString& path ) const
{GUCEF_TRACE;

    const CBlendField* field = GUCEF_NULL;
    UInt64 offset = 0;
    if ( !Locate( path, field, offset ) || field->IsPointer() || field->GetStructIndex() < 0 )
        return CBlendStructView();
    CBlendStructView view( m_file, offset, field->GetStructIndex() );
    return view.IsValid() ? view : CBlendStructView();
}

/*-------------------------------------------------------------------------*/

bool
CBlendStructView::GetData( const CORE::CString& path, UInt64& dataOffset, UInt64& availableBytes ) const
{GUCEF_TRACE;

    const CBlendField* field = GUCEF_NULL;
    UInt64 offset = 0;
    if ( !Locate( path, field, offset ) || !field->IsPointer() )
        return false;
    UInt32 blockIndex = 0;
    return m_file->ResolveAddress( m_file->ReadPointer( offset ), dataOffset, availableBytes, blockIndex );
}

/*-------------------------------------------------------------------------*/

bool
CBlendStructView::GetList( const CORE::CString& path, TViewVector& items ) const
{GUCEF_TRACE;

    const CBlendStructView list = Embedded( path );
    if ( !list.IsValid() || !list.Has( "first" ) )
        return false;

    UInt64 address = list.GetPointer( "first" );
    const UInt32 limit = 1 << 22;
    for ( UInt32 n=0; 0 != address && n<limit; ++n )
    {
        CBlendStructView item = FromAddress( address );
        if ( !item.IsValid() )
            return false;
        items.push_back( item );
        address = m_file->ReadPointer( item.GetOffset() );             // the "next" pointer is the first field of a link
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendStructView::GetPointerArray( const CORE::CString& path, UInt32 count, TViewVector& items ) const
{GUCEF_TRACE;

    const CBlendField* field = GUCEF_NULL;
    UInt64 offset = 0;
    if ( !Locate( path, field, offset ) || !field->IsPointer() )
        return false;
    UInt64 arrayOffset = offset;
    UInt32 available = field->GetElementCount();
    if ( field->GetPointerDepth() >= 2 )
    {
        // a pointer to an array of pointers
        UInt64 bytes = 0;
        UInt32 blockIndex = 0;
        if ( !m_file->ResolveAddress( m_file->ReadPointer( offset ), arrayOffset, bytes, blockIndex ) )
            return false;
        available = (UInt32) ( bytes / m_file->GetPointerSize() );
    }
    if ( count > available )
        count = available;
    for ( UInt32 i=0; i<count; ++i )
    {
        const UInt64 address = m_file->ReadPointer( arrayOffset + (UInt64) i * m_file->GetPointerSize() );
        items.push_back( 0 == address ? CBlendStructView() : FromAddress( address, field->GetStructIndex() ) );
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
