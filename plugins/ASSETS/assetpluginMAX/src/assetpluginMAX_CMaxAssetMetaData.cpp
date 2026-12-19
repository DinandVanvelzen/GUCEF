/*
 *  assetpluginMAX: the asset records of the FileAssetMetaData3 stream of a 3ds Max file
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

#ifndef GUCEF_CORE_CUTF16STRING_H
#include "gucefCORE_CUtf16String.h"
#define GUCEF_CORE_CUTF16STRING_H
#endif /* GUCEF_CORE_CUTF16STRING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginMAX_CMaxAssetMetaData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Reads a string of the stream at the position and moves the position behind it; false when it does not fit */
bool
ReadString( const UInt8* data, UInt64 size, UInt64& position, CORE::CString& text )
{GUCEF_TRACE;

    if ( position + 4 > size )
        return false;
    const UInt32 characters = (UInt32) data[ position ] | ( (UInt32) data[ position + 1 ] << 8 ) | ( (UInt32) data[ position + 2 ] << 16 ) | ( (UInt32) data[ position + 3 ] << 24 );
    position += 4;
    // the characters and the NUL
    if ( (UInt64) characters + 1 > ( size - position ) / 2 )
        return false;
    GUCEF::vector< UInt16 > units;
    for ( UInt32 c=0; c<characters; ++c )
        units.push_back( (UInt16) ( data[ position + (UInt64) c * 2 ] | ( data[ position + (UInt64) c * 2 + 1 ] << 8 ) ) );
    position += ( (UInt64) characters + 1 ) * 2;
    text.Clear();
    if ( !units.empty() )
    {
        const CORE::CUtf16String utf16( &units[ 0 ], (UInt32) units.size(), false );
        text = CORE::CString( utf16.STL_String().c_str() );
    }
    return true;
}

}

/*-------------------------------------------------------------------------*/

CMaxAssetMetaData::CMaxAssetMetaData( void )
    : m_records()
    , m_types()
    , m_paths()
    , m_savedPaths()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaxAssetMetaData::Load( const CORE::CDynamicBuffer& stream, UInt32 pathsPerRecord )
{GUCEF_TRACE;

    m_records.clear();
    m_types.clear();
    m_paths.clear();
    m_savedPaths.clear();

    const UInt8* data = static_cast< const UInt8* >( stream.GetConstBufferPtr() );
    const UInt64 size = GUCEF_NULL == data ? 0 : stream.GetDataSize();
    UInt64 position = 0;
    while ( position < size )
    {
        if ( position + IdentifierSize > size )
            return false;
        const CORE::CString key = CORE::ConvertBytesToLowerHexString( data + position, IdentifierSize );
        position += IdentifierSize;
        CORE::CString type;
        CORE::CString path;
        CORE::CString savedPath;
        if ( !ReadString( data, size, position, type ) || !ReadString( data, size, position, path ) )
            return false;
        if ( pathsPerRecord > 1 && !ReadString( data, size, position, savedPath ) )
            return false;
        m_records[ key ] = (UInt32) m_types.size();
        m_types.push_back( type );
        m_paths.push_back( path );
        m_savedPaths.push_back( savedPath );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaxAssetMetaData::GetRecordCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_types.size();
}

/*-------------------------------------------------------------------------*/

bool
CMaxAssetMetaData::FindPaths( const UInt8* identifier, CORE::CString& type, CORE::CString& path, CORE::CString& savedPath ) const
{GUCEF_TRACE;

    TRecordMap::const_iterator found = m_records.find( CORE::ConvertBytesToLowerHexString( identifier, IdentifierSize ) );
    if ( found == m_records.end() )
        return false;
    type = m_types[ (*found).second ];
    path = m_paths[ (*found).second ];
    savedPath = m_savedPaths[ (*found).second ];
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
