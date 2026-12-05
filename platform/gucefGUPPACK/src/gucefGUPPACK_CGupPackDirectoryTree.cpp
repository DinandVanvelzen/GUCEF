/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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


#include "gucefGUPPACK_CGupPackDirectoryTree.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackDirectoryTree::CGupPackDirectoryTree( void )
    : m_dirs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackDirectoryTree::~CGupPackDirectoryTree()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackDirectoryTree::NormalizeDirectoryPath( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString result = path.ReplaceChar( '\\', '/' );
    while ( CGupPackFormat::ByteLength( result ) > 0 && result.C_String()[ 0 ] == '/' )
        result = result.CutChars( 1, true );
    while ( CGupPackFormat::ByteLength( result ) > 0 && result.C_String()[ CGupPackFormat::ByteLength( result ) - 1 ] == '/' )
        result = result.CutChars( 1, false );
    return result;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDirectoryTree::Clear( void )
{GUCEF_TRACE;

    m_dirs.clear();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDirectoryTree::DirectoryExists( const CORE::CString& path ) const
{GUCEF_TRACE;

    return m_dirs.find( NormalizeDirectoryPath( path ) ) != m_dirs.end();
}

/*-------------------------------------------------------------------------*/

const CGupPackDirectoryTree::TChildVector*
CGupPackDirectoryTree::GetChildren( const CORE::CString& directoryPath ) const
{GUCEF_TRACE;

    TDirMap::const_iterator d = m_dirs.find( NormalizeDirectoryPath( directoryPath ) );
    if ( d == m_dirs.end() )
        return GUCEF_NULL;
    return &(*d).second;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDirectoryTree::AddPath( const CORE::CString& name, bool isDirectoryEntry, UInt32 entryId )
{GUCEF_TRACE;

    if ( m_dirs.find( CORE::CString::Empty ) == m_dirs.end() )
        m_dirs[ CORE::CString::Empty ] = TChildVector();

    // register the directories on the way, then the file in the last of them (a directory entry is a directory itself)
    CORE::CString dirPath;
    UInt32 start = 0;
    const UInt32 length = CGupPackFormat::ByteLength( name );
    for ( UInt32 p = 0; p <= length; ++p )
    {
        if ( p < length && name.C_String()[ p ] != '/' )
            continue;
        const CORE::CString segment( name.C_String() + start, p - start );
        start = p + 1;

        if ( p == length && !isDirectoryEntry )
        {
            m_dirs[ dirPath ].push_back( CGupPackDirectoryChild( segment, false, entryId ) );
        }
        else
        {
            const CORE::CString subPath = dirPath.IsNULLOrEmpty() ? segment : dirPath + "/" + segment;
            if ( m_dirs.find( subPath ) == m_dirs.end() )
            {
                m_dirs[ subPath ] = TChildVector();
                m_dirs[ dirPath ].push_back( CGupPackDirectoryChild( segment, true, 0 ) );
            }
            dirPath = subPath;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CGupPackDirectoryTree::Build( const CGupPackSet& set )
{GUCEF_TRACE;

    m_dirs.clear();
    m_dirs[ CORE::CString::Empty ] = TChildVector();

    GUCEF::vector< UInt32 > visible;
    set.GetVisibleEntries( visible );
    for ( size_t v = 0; v < visible.size(); ++v )
    {
        // what a later pack of the set has replaced or hidden is not listed
        const UInt32 i = visible[ v ];
        const CGupPackIndex& index = set.GetIndexOf( i );
        const SGupPackEntry& entry = set.GetEntry( i );
        if ( 0 != ( entry.flags & CGupPackFormat::EntryFlagTombstone ) )
            continue;
        CORE::CString name;
        if ( !index.GetEntryName( entry, name ) )
            continue;

        AddPath( name, 0 != ( entry.flags & CGupPackFormat::EntryFlagDirectory ), i );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
