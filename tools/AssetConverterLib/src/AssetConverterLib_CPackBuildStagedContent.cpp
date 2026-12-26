/*
 *  AssetConverterLib: the files of an output before a pack format comes in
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

#include "AssetConverterLib_CPackBuildStagedContent.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The position of the first file whose path is not before the given one */
static size_t
FindPosition( const TPackBuildStagedFileVector& files, const CORE::CString& packPath )
{GUCEF_TRACE;

    size_t first = 0;
    size_t end = files.size();
    while ( first < end )
    {
        const size_t middle = first + ( end - first ) / 2;
        if ( files[ middle ].GetPackPath() < packPath )
            first = middle + 1;
        else
            end = middle;
    }
    return first;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildStagedContent::CPackBuildStagedContent( void )
    : m_files()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildStagedContent::~CPackBuildStagedContent()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildStagedContent::Add( const CPackBuildStagedFile& file, CORE::CString& reason )
{GUCEF_TRACE;

    const size_t at = FindPosition( m_files, file.GetPackPath() );
    if ( at < m_files.size() && m_files[ at ].GetPackPath() == file.GetPackPath() )
    {
        if ( m_files[ at ].GetSha256() == file.GetSha256() && m_files[ at ].GetSize() == file.GetSize() )
            return true;
        reason = "Two files with different content have the path \"" + file.GetPackPath() + "\"";
        return false;
    }
    m_files.insert( m_files.begin() + at, file );
    return true;
}

/*-------------------------------------------------------------------------*/

const TPackBuildStagedFileVector&
CPackBuildStagedContent::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

const CPackBuildStagedFile*
CPackBuildStagedContent::Find( const CORE::CString& packPath ) const
{GUCEF_TRACE;

    const size_t at = FindPosition( m_files, packPath );
    return at < m_files.size() && m_files[ at ].GetPackPath() == packPath ? &m_files[ at ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt64
CPackBuildStagedContent::GetTotalSize( void ) const
{GUCEF_TRACE;

    UInt64 total = 0;
    for ( size_t i=0; i<m_files.size(); ++i )
        total += m_files[ i ].GetSize();
    return total;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildStagedContent::Clear( void )
{GUCEF_TRACE;

    m_files.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
