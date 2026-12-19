/*
 *  assetpluginABC: CAbcPropertyHeader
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

#include "assetpluginABC_CAbcPropertyHeader.h"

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

CAbcPropertyHeader::CAbcPropertyHeader( void )
    : m_name()
    , m_kind( KIND_COMPOUND )
    , m_pod( POD_UINT8 )
    , m_extent( 1 )
    , m_sampleCount( 0 )
    , m_firstChangedIndex( 0 )
    , m_lastChangedIndex( 0 )
    , m_timeSamplingIndex( 0 )
    , m_metaData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcPropertyHeader::~CAbcPropertyHeader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAbcPropertyHeader::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

CAbcPropertyHeader::EKind
CAbcPropertyHeader::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

CAbcPropertyHeader::EPod
CAbcPropertyHeader::GetPod( void ) const
{GUCEF_TRACE;

    return m_pod;
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcPropertyHeader::GetExtent( void ) const
{GUCEF_TRACE;

    return m_extent;
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcPropertyHeader::GetSampleCount( void ) const
{GUCEF_TRACE;

    return m_sampleCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcPropertyHeader::GetTimeSamplingIndex( void ) const
{GUCEF_TRACE;

    return m_timeSamplingIndex;
}

/*-------------------------------------------------------------------------*/

const CAbcMetaData&
CAbcPropertyHeader::GetMetaData( void ) const
{GUCEF_TRACE;

    return m_metaData;
}

/*-------------------------------------------------------------------------*/

bool
CAbcPropertyHeader::IsCompound( void ) const
{GUCEF_TRACE;

    return KIND_COMPOUND == m_kind;
}

/*-------------------------------------------------------------------------*/

bool
CAbcPropertyHeader::IsScalar( void ) const
{GUCEF_TRACE;

    return KIND_SCALAR == m_kind;
}

/*-------------------------------------------------------------------------*/

bool
CAbcPropertyHeader::IsArray( void ) const
{GUCEF_TRACE;

    return KIND_ARRAY == m_kind;
}

/*-------------------------------------------------------------------------*/

bool
CAbcPropertyHeader::IsConstant( void ) const
{GUCEF_TRACE;

    return 0 == m_firstChangedIndex || m_sampleCount <= 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcPropertyHeader::GetPodByteSize( void ) const
{GUCEF_TRACE;

    switch ( m_pod )
    {
        case POD_BOOLEAN : case POD_UINT8 : case POD_INT8 : return 1;
        case POD_UINT16 : case POD_INT16 : case POD_FLOAT16 : return 2;
        case POD_UINT32 : case POD_INT32 : case POD_FLOAT32 : return 4;
        case POD_UINT64 : case POD_INT64 : case POD_FLOAT64 : return 8;
        default : return 0;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAbcPropertyHeader::GetStoredIndex( UInt64 sampleIndex, UInt64& storedIndex ) const
{GUCEF_TRACE;

    if ( sampleIndex >= m_sampleCount )
        return false;
    if ( sampleIndex < m_firstChangedIndex || ( 0 == m_firstChangedIndex && 0 == m_lastChangedIndex ) )
        storedIndex = 0;
    else if ( sampleIndex >= m_lastChangedIndex )
        storedIndex = (UInt64) m_lastChangedIndex - m_firstChangedIndex + 1;
    else
        storedIndex = sampleIndex - m_firstChangedIndex + 1;
    return true;
}

/*-------------------------------------------------------------------------*/

namespace {

/** A number of 1, 2 or 4 bytes as the size hint of the header says */
bool
ReadHintedUInt32( const GUCEF::vector< UInt8 >& bytes, UInt32 hint, size_t& position, UInt32& value )
{
    const UInt32 size = 0 == hint ? 1 : ( 1 == hint ? 2 : ( 2 == hint ? 4 : 0 ) );
    if ( 0 == size || position + size > bytes.size() )
        return false;
    value = 0;
    for ( UInt32 b=0; b<size; ++b )
        value |= ( (UInt32) bytes[ position + b ] ) << ( 8 * b );
    position += size;
    return true;
}

}

/*-------------------------------------------------------------------------*/

bool
CAbcPropertyHeader::ReadHeaders( const GUCEF::vector< UInt8 >& bytes, const GUCEF::vector< CAbcMetaData >& indexedMetaData, UInt32 timeSamplingCount, GUCEF::vector< CAbcPropertyHeader >& headers, CORE::CString& error )
{GUCEF_TRACE;

    headers.clear();
    size_t position = 0;
    while ( position < bytes.size() )
    {
        if ( position + 4 > bytes.size() )
        {
            error = "A property header starts past the end of its data";
            return false;
        }
        UInt32 info = 0;
        memcpy( &info, &bytes[ position ], 4 );
        position += 4;

        CAbcPropertyHeader header;
        const UInt32 type = info & 0x0003;
        // the type 3 does not exist: it is read as an array
        header.m_kind = 0 == type ? KIND_COMPOUND : ( 1 == type ? KIND_SCALAR : KIND_ARRAY );
        const UInt32 hint = ( info & 0x000C ) >> 2;

        if ( KIND_COMPOUND != header.m_kind )
        {
            const UInt32 pod = ( info & 0x00F0 ) >> 4;
            if ( pod > (UInt32) POD_WSTRING )
            {
                error = "A property header has the type of values " + CORE::UInt32ToString( pod ) + ", which does not exist";
                return false;
            }
            header.m_pod = (EPod) pod;
            header.m_extent = ( info & 0xFF000 ) >> 12;
            UInt32 next = 0;
            if ( !ReadHintedUInt32( bytes, hint, position, next ) )
            {
                error = "A property header ends inside its sample count";
                return false;
            }
            header.m_sampleCount = next;
            if ( 0 != ( info & 0x0200 ) )
            {
                if ( !ReadHintedUInt32( bytes, hint, position, header.m_firstChangedIndex ) || !ReadHintedUInt32( bytes, hint, position, header.m_lastChangedIndex ) )
                {
                    error = "A property header ends inside its first and last changed sample";
                    return false;
                }
            }
            else if ( 0 != ( info & 0x0800 ) )
            {
                header.m_firstChangedIndex = 0;
                header.m_lastChangedIndex = 0;
            }
            else
            {
                header.m_firstChangedIndex = 1;
                header.m_lastChangedIndex = next > 0 ? next - 1 : 0;
            }
            if ( 0 != ( info & 0x0100 ) )
            {
                if ( !ReadHintedUInt32( bytes, hint, position, header.m_timeSamplingIndex ) )
                {
                    error = "A property header ends inside its time sampling index";
                    return false;
                }
                if ( header.m_timeSamplingIndex >= timeSamplingCount )
                {
                    error = "A property header names the time sampling " + CORE::UInt32ToString( header.m_timeSamplingIndex ) + ", which the archive does not have";
                    return false;
                }
            }
        }

        UInt32 nameSize = 0;
        if ( !ReadHintedUInt32( bytes, hint, position, nameSize ) || 0 == nameSize || position + nameSize > bytes.size() )
        {
            error = "A property header has no name or a name that runs past its data";
            return false;
        }
        header.m_name = CORE::CString( reinterpret_cast< const char* >( &bytes[ position ] ), nameSize );
        position += nameSize;

        const UInt32 metaIndex = ( info & 0xFF00000 ) >> 20;
        if ( 0xFF == metaIndex )
        {
            UInt32 metaSize = 0;
            if ( !ReadHintedUInt32( bytes, hint, position, metaSize ) || position + metaSize > bytes.size() )
            {
                error = "A property header has meta data that runs past its data";
                return false;
            }
            if ( metaSize > 0 )
                header.m_metaData.Parse( reinterpret_cast< const char* >( &bytes[ position ] ), metaSize );
            position += metaSize;
        }
        else if ( metaIndex < indexedMetaData.size() )
        {
            header.m_metaData = indexedMetaData[ metaIndex ];
        }
        else
        {
            error = "A property header names the meta data " + CORE::UInt32ToString( metaIndex ) + ", which the archive does not have";
            return false;
        }
        headers.push_back( header );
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
