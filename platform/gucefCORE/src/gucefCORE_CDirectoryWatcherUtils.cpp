/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string>

#ifndef GUCEF_CORE_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_ESSENTIALS_H
#endif /* GUCEF_CORE_ESSENTIALS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#include "gucefCORE_CDirectoryWatcherUtils.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/*-------------------------------------------------------------------------*/

std::string
ToStd( const CString& text )
{GUCEF_TRACE;

    return std::string( ToUtf8String( text ).C_String() );
}

/*-------------------------------------------------------------------------*/

CString
FromStd( const std::string& text )
{GUCEF_TRACE;

    return CString( text.c_str() );
}

/*-------------------------------------------------------------------------*/

char
FoldAscii( char c )
{
    return ( c >= 'A' && c <= 'Z' ) ? (char)( c - 'A' + 'a' ) : c;
}

/*-------------------------------------------------------------------------*/

bool
SameText( const std::string& a, const std::string& b, bool caseSensitive )
{GUCEF_TRACE;

    if ( a.size() != b.size() )
        return false;
    if ( caseSensitive )
        return a == b;
    for ( size_t i=0; i<a.size(); ++i )
        if ( FoldAscii( a[ i ] ) != FoldAscii( b[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The elements of the path, split at either separator, without empty and "." elements */
void
SplitPath( const std::string& path, GUCEF::vector< std::string >& elements )
{GUCEF_TRACE;

    std::string element;
    for ( size_t i=0; i<=path.size(); ++i )
    {
        if ( i == path.size() || '/' == path[ i ] || '\\' == path[ i ] )
        {
            if ( !element.empty() && element != "." )
                elements.push_back( element );
            element.clear();
        }
        else
            element += path[ i ];
    }
}

/*-------------------------------------------------------------------------*/

std::string
JoinPath( const GUCEF::vector< std::string >& elements, size_t count )
{GUCEF_TRACE;

    std::string path;
    for ( size_t i=0; i<count && i<elements.size(); ++i )
    {
        if ( i > 0 )
            path += '/';
        path += elements[ i ];
    }
    return path;
}

/*-------------------------------------------------------------------------*/

/** A file of the 'gone' or 'new' side of a diff, by the size and time a rename keeps */
typedef std::pair< UInt64, UInt64 > TSizeAndTime;
typedef GUCEF::map< TSizeAndTime, GUCEF::vector< CString > > TFilesBySizeAndTime;

/*-------------------------------------------------------------------------*/

void
TakeSnapshotOfDir( const CString& absDir                                    ,
                   const std::string& relDir                                ,
                   const CDirectoryWatcherUtils::CDirWatchOptions& options  ,
                   bool caseSensitive                                       ,
                   CDirectoryWatcherUtils::TDirSnapshot& snapshot           )
{GUCEF_TRACE;

    GUCEF::vector< std::string > subDirs;

    CFileSystemIterator i;
    if ( i.FindFirst( absDir ) )
    {
        do
        {
            const std::string name = ToStd( i.GetResourceName() );
            if ( name.empty() || name == "." || name == ".." )
                continue;
            const std::string relName = relDir.empty() ? name : relDir + "/" + name;

            // A symbolic link is an entry of its own, also when it points at a dir
            const bool isDir = i.IsADirectory() && !i.IsSymlink();
            if ( isDir && CDirectoryWatcherUtils::IsInIgnoredDir( options.ignoredDirs, FromStd( relName ), true, caseSensitive ) )
                continue;

            CDirectoryWatcherUtils::SEntryState state;
            state.isDir = isDir;
            CResourceMetaData metaData;
            if ( i.TryReadMetaData( metaData ) )
            {
                if ( !isDir && metaData.hasResourceSizeInBytes )
                    state.sizeInBytes = metaData.resourceSizeInBytes;
                if ( metaData.hasModifiedDateTime )
                    state.modifiedTime = metaData.modifiedDateTime.ToUnixEpochBasedTicksInMillisecs();
            }
            snapshot[ FromStd( relName ) ] = state;

            if ( isDir && options.watchSubTree )
                subDirs.push_back( name );
        }
        while ( i.FindNext() );
        i.FindClose();
    }

    for ( size_t s=0; s<subDirs.size(); ++s )
    {
        const std::string relName = relDir.empty() ? subDirs[ s ] : relDir + "/" + subDirs[ s ];
        TakeSnapshotOfDir( CombinePath( absDir, FromStd( subDirs[ s ] ) ), relName, options, caseSensitive, snapshot );
    }
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDirectoryWatcherUtils::SChange::SChange( void )
    : kind( CHANGE_FILE_MODIFIED )
    , name()
    , oldName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDirectoryWatcherUtils::SChange::SChange( EChangeKind changeKind, const CString& changeName, const CString& changeOldName )
    : kind( changeKind )
    , name( changeName )
    , oldName( changeOldName )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDirectoryWatcherUtils::SChange::operator==( const SChange& other ) const
{GUCEF_TRACE;

    return kind == other.kind && name == other.name && oldName == other.oldName;
}

/*-------------------------------------------------------------------------*/

CDirectoryWatcherUtils::SEntryState::SEntryState( void )
    : isDir( false )
    , sizeInBytes( 0 )
    , modifiedTime( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDirectoryWatcherUtils::SEntryState::SEntryState( bool entryIsDir, UInt64 entrySizeInBytes, UInt64 entryModifiedTime )
    : isDir( entryIsDir )
    , sizeInBytes( entrySizeInBytes )
    , modifiedTime( entryModifiedTime )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CString
CDirectoryWatcherUtils::NormalizeRelativePath( const CString& path )
{GUCEF_TRACE;

    GUCEF::vector< std::string > elements;
    SplitPath( ToStd( path ), elements );
    return FromStd( JoinPath( elements, elements.size() ) );
}

/*-------------------------------------------------------------------------*/

bool
CDirectoryWatcherUtils::MakeRelativePath( const CString& rootDir ,
                                          const CString& path    ,
                                          bool caseSensitive     ,
                                          CString& relativePath  )
{GUCEF_TRACE;

    GUCEF::vector< std::string > rootElements;
    GUCEF::vector< std::string > pathElements;
    SplitPath( ToStd( rootDir ), rootElements );
    SplitPath( ToStd( path ), pathElements );

    // An absolute path that is not below the root dir differs in an element; a leading separator is not an element,
    // so a POSIX root dir ("/") has none and holds every absolute path
    const std::string rootText = ToStd( rootDir );
    const std::string pathText = ToStd( path );
    const bool rootIsAbsolute = !rootText.empty() && ( '/' == rootText[ 0 ] || '\\' == rootText[ 0 ] );
    const bool pathIsAbsolute = !pathText.empty() && ( '/' == pathText[ 0 ] || '\\' == pathText[ 0 ] );
    if ( rootIsAbsolute != pathIsAbsolute )
        return false;

    if ( pathElements.size() < rootElements.size() )
        return false;
    for ( size_t i=0; i<rootElements.size(); ++i )
    {
        if ( !SameText( rootElements[ i ], pathElements[ i ], caseSensitive ) )
            return false;
    }

    GUCEF::vector< std::string > relElements( pathElements.begin() + rootElements.size(), pathElements.end() );
    relativePath = FromStd( JoinPath( relElements, relElements.size() ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDirectoryWatcherUtils::IsInIgnoredDir( const CString::StringSet& ignoredDirs ,
                                        const CString& relativePath           ,
                                        bool pathIsDir                        ,
                                        bool caseSensitive                    )
{GUCEF_TRACE;

    if ( ignoredDirs.empty() )
        return false;

    GUCEF::vector< std::string > elements;
    SplitPath( ToStd( relativePath ), elements );

    // the dirs the path is in, and the path itself when it is a dir
    size_t dirCount = elements.size();
    if ( !pathIsDir && dirCount > 0 )
        --dirCount;
    if ( 0 == dirCount )
        return false;

    CString::StringSet::const_iterator i = ignoredDirs.begin();
    while ( i != ignoredDirs.end() )
    {
        GUCEF::vector< std::string > ignoredElements;
        SplitPath( ToStd( (*i) ), ignoredElements );
        if ( 1 == ignoredElements.size() && ToStd( (*i) ).find_first_of( "/\\" ) == std::string::npos )
        {
            // a dir name, at any depth
            for ( size_t e=0; e<dirCount; ++e )
                if ( SameText( elements[ e ], ignoredElements[ 0 ], caseSensitive ) )
                    return true;
        }
        else
        if ( !ignoredElements.empty() && ignoredElements.size() <= dirCount )
        {
            // a path relative to the watched dir: the path is that dir or in it
            bool match = true;
            for ( size_t e=0; e<ignoredElements.size() && match; ++e )
                match = SameText( elements[ e ], ignoredElements[ e ], caseSensitive );
            if ( match )
                return true;
        }
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDirectoryWatcherUtils::ChangeToEvent( const CDirWatchOptions& options ,
                                       const SChange& change           ,
                                       CEvent& eventId                 ,
                                       CICloneable*& eventData         )
{GUCEF_TRACE;

    eventData = GUCEF_NULL;
    switch ( change.kind )
    {
        case CHANGE_FILE_CREATED:
        {
            if ( !options.watchForFileCreation )
                return false;
            eventId = CIDirectoryWatcher::FileCreatedEvent;
            eventData = GUCEF_NEW CIDirectoryWatcher::TFileCreatedEventData( change.name );
            return true;
        }
        case CHANGE_FILE_DELETED:
        {
            if ( !options.watchForFileDeletion )
                return false;
            eventId = CIDirectoryWatcher::FileDeletedEvent;
            eventData = GUCEF_NEW CIDirectoryWatcher::TFileDeletedEventData( change.name );
            return true;
        }
        case CHANGE_FILE_MODIFIED:
        {
            if ( !options.watchForFileModifications )
                return false;
            eventId = CIDirectoryWatcher::FileModifiedEvent;
            eventData = GUCEF_NEW CIDirectoryWatcher::TFileModifiedEventData( change.name );
            return true;
        }
        case CHANGE_FILE_RENAMED:
        {
            if ( !options.watchForFileRenames )
                return false;
            CIDirectoryWatcher::TFileRenamedEventData* data = GUCEF_NEW CIDirectoryWatcher::TFileRenamedEventData();
            data->GetData().oldFilename = change.oldName;
            data->GetData().newFilename = change.name;
            eventId = CIDirectoryWatcher::FileRenamedEvent;
            eventData = data;
            return true;
        }
        case CHANGE_DIR_CREATED:
        {
            if ( !options.watchForDirCreation )
                return false;
            eventId = CIDirectoryWatcher::DirCreatedEvent;
            eventData = GUCEF_NEW CIDirectoryWatcher::TDirCreatedEventData( change.name );
            return true;
        }
        case CHANGE_DIR_DELETED:
        {
            if ( !options.watchForDirDeletion )
                return false;
            eventId = CIDirectoryWatcher::DirDeletedEvent;
            eventData = GUCEF_NEW CIDirectoryWatcher::TDirDeletedEventData( change.name );
            return true;
        }
        case CHANGE_DIR_MODIFIED:
        {
            if ( !options.watchForDirModifications )
                return false;
            eventId = CIDirectoryWatcher::DirModifiedEvent;
            eventData = GUCEF_NEW CIDirectoryWatcher::TDirModifiedEventData( change.name );
            return true;
        }
        case CHANGE_DIR_RENAMED:
        {
            if ( !options.watchForDirRenames )
                return false;
            CIDirectoryWatcher::TDirRenamedEventData* data = GUCEF_NEW CIDirectoryWatcher::TDirRenamedEventData();
            data->GetData().oldDirName = change.oldName;
            data->GetData().newDirName = change.name;
            eventId = CIDirectoryWatcher::DirRenamedEvent;
            eventData = data;
            return true;
        }
        case CHANGE_RESCAN_NEEDED:
        {
            eventId = CIDirectoryWatcher::RescanNeededEvent;
            eventData = GUCEF_NEW CIDirectoryWatcher::TRescanNeededEventData( change.name );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDirectoryWatcherUtils::TakeSnapshot( const CString& rootDir          ,
                                      const CDirWatchOptions& options ,
                                      bool caseSensitive              ,
                                      TDirSnapshot& snapshot          )
{GUCEF_TRACE;

    snapshot.clear();
    if ( !DirExists( rootDir ) )
        return false;
    TakeSnapshotOfDir( rootDir, std::string(), options, caseSensitive, snapshot );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDirectoryWatcherUtils::DiffSnapshots( const TDirSnapshot& before ,
                                       const TDirSnapshot& after  ,
                                       TChangeVector& changes     )
{GUCEF_TRACE;

    // What is gone, what is new: an entry that turned from a file into a dir (or back) is both
    GUCEF::vector< TDirSnapshot::const_iterator > gone;
    GUCEF::vector< TDirSnapshot::const_iterator > added;
    GUCEF::vector< CString > modified;

    TDirSnapshot::const_iterator b = before.begin();
    while ( b != before.end() )
    {
        TDirSnapshot::const_iterator a = after.find( (*b).first );
        if ( a == after.end() || (*a).second.isDir != (*b).second.isDir )
            gone.push_back( b );
        else
        if ( !(*b).second.isDir &&
             ( (*a).second.sizeInBytes != (*b).second.sizeInBytes || (*a).second.modifiedTime != (*b).second.modifiedTime ) )
            modified.push_back( (*b).first );
        ++b;
    }
    TDirSnapshot::const_iterator a = after.begin();
    while ( a != after.end() )
    {
        TDirSnapshot::const_iterator o = before.find( (*a).first );
        if ( o == before.end() || (*o).second.isDir != (*a).second.isDir )
            added.push_back( a );
        ++a;
    }

    // A file that went and one that came with the same size and time, the only ones with that size and time, is a rename
    TFilesBySizeAndTime goneFiles;
    TFilesBySizeAndTime addedFiles;
    for ( size_t i=0; i<gone.size(); ++i )
        if ( !(*gone[ i ]).second.isDir && 0 != (*gone[ i ]).second.modifiedTime )
            goneFiles[ TSizeAndTime( (*gone[ i ]).second.sizeInBytes, (*gone[ i ]).second.modifiedTime ) ].push_back( (*gone[ i ]).first );
    for ( size_t i=0; i<added.size(); ++i )
        if ( !(*added[ i ]).second.isDir && 0 != (*added[ i ]).second.modifiedTime )
            addedFiles[ TSizeAndTime( (*added[ i ]).second.sizeInBytes, (*added[ i ]).second.modifiedTime ) ].push_back( (*added[ i ]).first );

    GUCEF::map< CString, CString > renamedFromTo;
    GUCEF::set< CString > renamedTo;
    TFilesBySizeAndTime::const_iterator g = goneFiles.begin();
    while ( g != goneFiles.end() )
    {
        TFilesBySizeAndTime::const_iterator n = addedFiles.find( (*g).first );
        if ( 1 == (*g).second.size() && n != addedFiles.end() && 1 == (*n).second.size() )
        {
            renamedFromTo[ (*g).second[ 0 ] ] = (*n).second[ 0 ];
            renamedTo.insert( (*n).second[ 0 ] );
        }
        ++g;
    }

    // Deletions, the deepest first: what was in a dir goes before the dir
    for ( size_t i=gone.size(); i>0; --i )
    {
        TDirSnapshot::const_iterator e = gone[ i-1 ];
        if ( renamedFromTo.find( (*e).first ) != renamedFromTo.end() )
            continue;
        changes.push_back( SChange( (*e).second.isDir ? CHANGE_DIR_DELETED : CHANGE_FILE_DELETED, (*e).first ) );
    }

    // Creations, the highest first: a dir comes before what is in it
    for ( size_t i=0; i<added.size(); ++i )
    {
        TDirSnapshot::const_iterator e = added[ i ];
        if ( renamedTo.find( (*e).first ) != renamedTo.end() )
            continue;
        changes.push_back( SChange( (*e).second.isDir ? CHANGE_DIR_CREATED : CHANGE_FILE_CREATED, (*e).first ) );
    }

    GUCEF::map< CString, CString >::const_iterator r = renamedFromTo.begin();
    while ( r != renamedFromTo.end() )
    {
        changes.push_back( SChange( CHANGE_FILE_RENAMED, (*r).second, (*r).first ) );
        ++r;
    }

    for ( size_t i=0; i<modified.size(); ++i )
        changes.push_back( SChange( CHANGE_FILE_MODIFIED, modified[ i ] ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
