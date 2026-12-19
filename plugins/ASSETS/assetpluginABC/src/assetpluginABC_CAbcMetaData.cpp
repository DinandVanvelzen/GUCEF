/*
 *  assetpluginABC: CAbcMetaData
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

#include "assetpluginABC_CAbcMetaData.h"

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

CAbcMetaData::CAbcMetaData( void )
    : m_pairs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcMetaData::~CAbcMetaData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAbcMetaData::Parse( const char* text, UInt32 length )
{GUCEF_TRACE;

    m_pairs.clear();
    UInt32 start = 0;
    while ( start <= length )
    {
        UInt32 end = start;
        while ( end < length && ';' != text[ end ] )
            ++end;
        UInt32 assign = start;
        while ( assign < end && '=' != text[ assign ] )
            ++assign;
        // a part without "=" ends the parsing
        if ( assign >= end )
            return;
        const CORE::CString key( text + start, assign - start );
        if ( m_pairs.find( key ) == m_pairs.end() )
            m_pairs[ key ] = CORE::CString( text + assign + 1, end - assign - 1 );
        start = end + 1;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAbcMetaData::Has( const CORE::CString& key ) const
{GUCEF_TRACE;

    return m_pairs.find( key ) != m_pairs.end();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAbcMetaData::Get( const CORE::CString& key ) const
{GUCEF_TRACE;

    TPairMap::const_iterator found = m_pairs.find( key );
    return found != m_pairs.end() ? (*found).second : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcMetaData::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_pairs.size();
}

/*-------------------------------------------------------------------------*/

bool
CAbcMetaData::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_pairs.empty();
}

/*-------------------------------------------------------------------------*/

void
CAbcMetaData::CopyTo( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    for ( TPairMap::const_iterator i = m_pairs.begin(); i != m_pairs.end(); ++i )
        node.SetAttribute( (*i).first, (*i).second );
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
