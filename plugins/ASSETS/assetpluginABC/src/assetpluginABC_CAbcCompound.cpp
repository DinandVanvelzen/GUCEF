/*
 *  assetpluginABC: CAbcCompound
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#include "assetpluginABC_CAbcArchive.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H ? */

#ifndef GUCEF_MATH_CFLOAT16_H
#include "gucefMATH_CFloat16.h"
#define GUCEF_MATH_CFLOAT16_H
#endif /* GUCEF_MATH_CFLOAT16_H ? */

#include "assetpluginABC_CAbcCompound.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAbcCompound::CAbcCompound( void )
    : m_archive( GUCEF_NULL )
    , m_children()
    , m_headers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcCompound::~CAbcCompound()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAbcCompound::Open( const CAbcArchive& archive, UInt64 group, CORE::CString& error )
{GUCEF_TRACE;

    m_archive = &archive;
    m_children.clear();
    m_headers.clear();
    if ( !archive.GetFile().ReadGroup( group, m_children ) )
    {
        error = "A compound property lies outside the file";
        return false;
    }
    if ( m_children.empty() )
        return true;
    // the headers of the properties are the data after the last child; a compound without them has no properties
    if ( !COgawaFile::IsData( m_children.back() ) )
        return true;
    GUCEF::vector< UInt8 > bytes;
    if ( !archive.GetFile().ReadAllData( m_children.back(), bytes ) )
    {
        error = "The headers of a compound property lie outside the file";
        return false;
    }
    if ( !CAbcPropertyHeader::ReadHeaders( bytes, archive.GetIndexedMetaData(), archive.GetTimeSamplingCount(), m_headers, error ) )
    {
        m_headers.clear();
        return false;
    }
    if ( m_headers.size() + 1 > m_children.size() )
    {
        error = "A compound property has more headers than children";
        m_headers.clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcCompound::GetPropertyCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_headers.size();
}

/*-------------------------------------------------------------------------*/

const CAbcPropertyHeader&
CAbcCompound::GetHeader( UInt32 index ) const
{GUCEF_TRACE;

    return m_headers[ index ];
}

/*-------------------------------------------------------------------------*/

Int32
CAbcCompound::Find( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t h=0; h<m_headers.size(); ++h )
        if ( m_headers[ h ].GetName() == name )
            return (Int32) h;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CAbcCompound::Has( const char* name ) const
{GUCEF_TRACE;

    return Find( name ) >= 0;
}

/*-------------------------------------------------------------------------*/

bool
CAbcCompound::OpenChild( UInt32 index, CAbcCompound& out, CORE::CString& error ) const
{GUCEF_TRACE;

    if ( index >= m_headers.size() || !m_headers[ index ].IsCompound() )
    {
        error = "The property is not a compound property";
        return false;
    }
    return out.Open( *m_archive, m_children[ index ], error );
}

/*-------------------------------------------------------------------------*/

bool
CAbcCompound::OpenChild( const char* name, CAbcCompound& out, CORE::CString& error ) const
{GUCEF_TRACE;

    const Int32 index = Find( name );
    if ( index < 0 )
    {
        error = CORE::CString( "The compound property has no property " ) + name;
        return false;
    }
    return OpenChild( (UInt32) index, out, error );
}

/*-------------------------------------------------------------------------*/

const CAbcTimeSampling&
CAbcCompound::GetTimeSampling( UInt32 index ) const
{GUCEF_TRACE;

    return m_archive->GetTimeSampling( m_headers[ index ].GetTimeSamplingIndex() );
}

/*-------------------------------------------------------------------------*/

bool
CAbcCompound::ReadSampleBytes( UInt32 index, UInt64 sample, GUCEF::vector< UInt8 >& bytes ) const
{GUCEF_TRACE;

    bytes.clear();
    if ( index >= m_headers.size() || m_headers[ index ].IsCompound() )
        return false;
    const CAbcPropertyHeader& header = m_headers[ index ];
    UInt64 stored = 0;
    if ( !header.GetStoredIndex( sample, stored ) )
        return false;
    // an array property has the values and then the dimensions of every sample
    if ( header.IsArray() )
        stored *= 2;
    UInt64 data = 0;
    if ( !m_archive->GetFile().ReadChild( m_children[ index ], stored, data ) || !COgawaFile::IsData( data ) )
        return false;
    UInt64 size = 0;
    if ( !m_archive->GetFile().GetDataSize( data, size ) )
        return false;
    // a sample is a key of 16 bytes and the values; an empty array has no data at all
    if ( size < 16 )
        return 0 == size;
    bytes.resize( (size_t) ( size - 16 ) );
    if ( !bytes.empty() && !m_archive->GetFile().ReadData( data, 16, size - 16, &bytes[ 0 ] ) )
    {
        bytes.clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAbcCompound::ReadNumbers( UInt32 index, UInt64 sample, GUCEF::vector< Float64 >& values ) const
{GUCEF_TRACE;

    values.clear();
    if ( index >= m_headers.size() )
        return false;
    const CAbcPropertyHeader& header = m_headers[ index ];
    const UInt32 podSize = header.GetPodByteSize();
    if ( 0 == podSize )
        return false;
    GUCEF::vector< UInt8 > bytes;
    if ( !ReadSampleBytes( index, sample, bytes ) )
        return false;
    const size_t count = bytes.size() / podSize;
    values.resize( count );
    const UInt8* data = bytes.empty() ? GUCEF_NULL : &bytes[ 0 ];
    for ( size_t v=0; v<count; ++v )
    {
        const UInt8* item = data + v * podSize;
        Float64 value = 0.0;
        switch ( header.GetPod() )
        {
            case CAbcPropertyHeader::POD_BOOLEAN : value = 0 != item[ 0 ] ? 1.0 : 0.0; break;
            case CAbcPropertyHeader::POD_UINT8   : value = item[ 0 ]; break;
            case CAbcPropertyHeader::POD_INT8    : value = (Int8) item[ 0 ]; break;
            case CAbcPropertyHeader::POD_UINT16  : { UInt16 n; memcpy( &n, item, 2 ); value = n; break; }
            case CAbcPropertyHeader::POD_INT16   : { Int16 n; memcpy( &n, item, 2 ); value = n; break; }
            case CAbcPropertyHeader::POD_UINT32  : { UInt32 n; memcpy( &n, item, 4 ); value = n; break; }
            case CAbcPropertyHeader::POD_INT32   : { Int32 n; memcpy( &n, item, 4 ); value = n; break; }
            case CAbcPropertyHeader::POD_UINT64  : { UInt64 n; memcpy( &n, item, 8 ); value = (Float64) n; break; }
            case CAbcPropertyHeader::POD_INT64   : { Int64 n; memcpy( &n, item, 8 ); value = (Float64) n; break; }
            case CAbcPropertyHeader::POD_FLOAT16 : { UInt16 n; memcpy( &n, item, 2 ); value = MATH::CFloat16::FromBits( n ).ToFloat32(); break; }
            case CAbcPropertyHeader::POD_FLOAT32 : { Float32 n; memcpy( &n, item, 4 ); value = n; break; }
            default                              : { Float64 n; memcpy( &n, item, 8 ); value = n; break; }
        }
        values[ v ] = value;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAbcCompound::ReadNumbers( const char* name, UInt64 sample, GUCEF::vector< Float64 >& values ) const
{GUCEF_TRACE;

    const Int32 index = Find( name );
    return index >= 0 && ReadNumbers( (UInt32) index, sample, values );
}

/*-------------------------------------------------------------------------*/

bool
CAbcCompound::ReadStrings( UInt32 index, UInt64 sample, CORE::CString::StringVector& values ) const
{GUCEF_TRACE;

    values.clear();
    if ( index >= m_headers.size() || CAbcPropertyHeader::POD_STRING != m_headers[ index ].GetPod() )
        return false;
    GUCEF::vector< UInt8 > bytes;
    if ( !ReadSampleBytes( index, sample, bytes ) )
        return false;
    // the texts follow each other, each ended by a zero byte
    size_t start = 0;
    for ( size_t b=0; b<bytes.size(); ++b )
    {
        if ( 0 == bytes[ b ] )
        {
            values.push_back( CORE::CString( reinterpret_cast< const char* >( &bytes[ start ] ), (UInt32) ( b - start ) ) );
            start = b + 1;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
