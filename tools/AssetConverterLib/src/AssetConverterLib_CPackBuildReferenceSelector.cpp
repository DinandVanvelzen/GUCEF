/*
 *  AssetConverterLib: selects the places of references in an index file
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "AssetConverterLib_CPackBuildReferenceSelector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildReferenceSelector::CPackBuildReferenceSelector( void )
    : m_segments()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildReferenceSelector::~CPackBuildReferenceSelector()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceSelector::Parse( const CORE::CString& select, CORE::CString& reason )
{GUCEF_TRACE;

    m_segments.clear();
    const char* text = select.C_String();
    const size_t length = select.ByteSize() > 0 ? select.ByteSize() - 1 : 0;
    size_t start = 0;
    for ( size_t i=0; i<=length; ++i )
    {
        if ( i < length && '/' != text[ i ] )
            continue;
        const bool isAttribute = i > start && '@' == text[ start ];
        if ( i == start || ( isAttribute && ( i != length || i == start + 1 ) ) )
        {
            m_segments.clear();
            reason = "The selection \"" + select + "\" is not a path of names, with \"@name\" at the end only";
            return false;
        }
        GUCEF::vector< char > segment( text + start, text + i );
        segment.push_back( '\0' );
        m_segments.push_back( CORE::CString( &segment[ 0 ] ) );
        start = i + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CPackBuildReferenceSelector::GetSegments( void ) const
{GUCEF_TRACE;

    return m_segments;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceSelector::Matches( const CORE::CString::StringVector& path ) const
{GUCEF_TRACE;

    if ( path.size() != m_segments.size() || m_segments.empty() )
        return false;
    for ( size_t i=0; i<path.size(); ++i )
        if ( m_segments[ i ] != "*" && m_segments[ i ] != path[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
