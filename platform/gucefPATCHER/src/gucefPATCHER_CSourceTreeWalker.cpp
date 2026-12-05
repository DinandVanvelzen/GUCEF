/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#include "gucefPATCHER_CSourceTreeWalker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The most links followed while a path is resolved: what a file system allows is of that order too */
const UInt32 MaxLinksPerPath = 40;

/** The most errors listed under the policy error: the rest is counted */
const size_t MaxListedErrors = 50;

/*-------------------------------------------------------------------------*/

/** Native path text with '/' as separator */
CORE::CString
WithForwardSlashes( const CORE::CString& path )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return path.ReplaceChar( '\\', '/' );
    #else
    return path;
    #endif
}

/*-------------------------------------------------------------------------*/

/** The root of a path of '/' separators: "/" or a drive such as "C:/" or "C:"; empty for a relative path */
CORE::CString
RootOf( const CORE::CString& path )
{GUCEF_TRACE;

    const UInt32 bytes = path.ByteSize() > 0 ? path.ByteSize() - 1 : 0;
    const char* text = path.C_String();
    if ( bytes >= 1 && '/' == text[ 0 ] )
        return "/";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    if ( bytes >= 2 && ':' == text[ 1 ] )
        return bytes >= 3 && '/' == text[ 2 ] ? path.SubstrToIndex( 3, true ) : path.SubstrToIndex( 2, true );
    #endif
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
JoinSegments( const CORE::CString::StringVector& segments )
{GUCEF_TRACE;

    CORE::CString joined;
    for ( size_t i=0; i<segments.size(); ++i )
    {
        if ( i > 0 )
            joined += '/';
        joined += segments[ i ];
    }
    return joined;
}

/*-------------------------------------------------------------------------*/

/** Whether the resolved path is the other one or one of its parents */
bool
IsSameOrParent( const CORE::CString& parent, const CORE::CString& path )
{GUCEF_TRACE;

    if ( parent == path )
        return true;
    CORE::CString prefix = parent;
    if ( !prefix.EndsWith( "/" ) )
        prefix += '/';
    return path.StartsWith( prefix );
}

/*-------------------------------------------------------------------------*/

/** The native path of a path of the VFS, when a file system archive serves it */
bool
GetNative( VFS::CVFS& vfs, const CORE::CString& vfsPath, CORE::CString& nativePath )
{GUCEF_TRACE;

    return vfs.GetNativePath( vfsPath, nativePath, false ) && !nativePath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

/** Whether the path itself is a symbolic link; where it leads is the text of the link, as it was made */
bool
IsLinkAt( VFS::CVFS& vfs, const CORE::CString& vfsPath, CORE::CString& target )
{GUCEF_TRACE;

    CORE::CString nativePath;
    if ( !GetNative( vfs, vfsPath, nativePath ) || !CORE::IsSymbolicLink( nativePath ) )
        return false;
    target.Clear();
    CORE::ReadLink( nativePath, target );
    return true;
}

/*-------------------------------------------------------------------------*/

void
AddError( CSourceTreeWalker::SListing& listing, const CORE::CString& error )
{GUCEF_TRACE;

    if ( listing.errors.size() < MaxListedErrors )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "SourceTreeWalker: " << error );
        listing.errors.push_back( error );
    }
}

/*-------------------------------------------------------------------------*/

void
AddWarning( CSourceTreeWalker::SListing& listing, const CORE::CString& warning )
{GUCEF_TRACE;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "SourceTreeWalker: " << warning );
    listing.warnings.push_back( warning );
}

/*-------------------------------------------------------------------------*/

/**
 *  Lists one directory of the VFS, not what is below it: the files, the directories that are no links, and the links
 *  among the directories of the listing (what the file system lists as a directory and is a link, whether or not it
 *  leads anywhere). A listing that goes into the directories itself would go into links when the mount follows them
 *  and could go around in a circle; this class decides what is entered.
 */
bool
ListOneDirectory( VFS::CVFS& vfs                            ,
                  const CORE::CString& vfsDirectory         ,
                  CORE::CString::StringVector& files        ,
                  CORE::CString::StringVector& directories  )
{GUCEF_TRACE;

    CORE::CString::StringVector listedFiles;
    if ( !vfs.GetFileList( listedFiles, vfsDirectory, false, true, CORE::CString::EmptyStringSet ) )
        return false;
    CReleaseRepository::MakeRelativeList( listedFiles, vfsDirectory, files );

    CORE::CString::StringVector listedDirectories;
    vfs.GetDirList( listedDirectories, vfsDirectory, false, true, CORE::CString::EmptyStringSet );
    CReleaseRepository::MakeRelativeList( listedDirectories, vfsDirectory, directories );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
WalkDirectory( VFS::CVFS& vfs                                       ,
               const CORE::CString& vfsDirectory                    ,
               const CORE::CString& relativePrefix                  ,
               UInt32 linkDepth                                     ,
               CReleasePublisherSettings::TSymlinkPolicy policy     ,
               UInt32 maxLinkDepth                                  ,
               CSourceTreeWalker::SListing& listing                 )
{GUCEF_TRACE;

    CORE::CString::StringVector files;
    CORE::CString::StringVector directories;
    if ( !ListOneDirectory( vfs, vfsDirectory, files, directories ) )
    {
        AddError( listing, "\"" + vfsDirectory + "\" cannot be listed" );
        return false;
    }

    bool ok = true;
    for ( size_t f=0; f<files.size(); ++f )
    {
        const CORE::CString fullPath = CReleaseRepository::JoinVfsPath( vfsDirectory, files[ f ] );
        const CORE::CString path = relativePrefix + files[ f ];
        CORE::CString target;
        if ( IsLinkAt( vfs, fullPath, target ) )
        {
            if ( CReleasePublisherSettings::SYMLINKS_ERROR == policy )
            {
                AddError( listing, "\"" + path + "\" is a link to the file \"" + target + "\": the policy of links is error" );
                ok = false;
                continue;
            }
            if ( CReleasePublisherSettings::SYMLINKS_SKIP == policy )
            {
                listing.skipped.push_back( CSourceTreeWalker::SSkipped( path, CSourceTreeWalker::SKIP_FILE_LINK, "link to " + target ) );
                continue;
            }
            ++listing.linkedFiles;
        }
        listing.files.push_back( path );
    }

    for ( size_t d=0; d<directories.size(); ++d )
    {
        const CORE::CString fullPath = CReleaseRepository::JoinVfsPath( vfsDirectory, directories[ d ] );
        const CORE::CString path = relativePrefix + directories[ d ];
        CORE::CString target;
        if ( !IsLinkAt( vfs, fullPath, target ) )
        {
            if ( vfs.DirExists( fullPath ) )
            {
                // a directory of the tree
                if ( !WalkDirectory( vfs, fullPath, path + "/", linkDepth, policy, maxLinkDepth, listing ) )
                    ok = false;
            }
            else
            {
                listing.skipped.push_back( CSourceTreeWalker::SSkipped( path, CSourceTreeWalker::SKIP_SPECIAL_FILE, "neither a regular file nor a directory" ) );
                AddWarning( listing, "\"" + path + "\" is neither a regular file nor a directory: it is skipped" );
            }
            continue;
        }

        // a link among the directories: to a directory that is there, or to nothing
        if ( !vfs.DirExists( fullPath ) )
        {
            if ( CReleasePublisherSettings::SYMLINKS_ERROR == policy )
            {
                AddError( listing, "\"" + path + "\" is a link that leads nowhere (\"" + target + "\"): the policy of links is error" );
                ok = false;
                continue;
            }
            listing.skipped.push_back( CSourceTreeWalker::SSkipped( path, CSourceTreeWalker::SKIP_BROKEN_LINK, "link to " + target + ", which is not there" ) );
            AddWarning( listing, "\"" + path + "\" is a link that leads nowhere (\"" + target + "\"): it is skipped" );
            continue;
        }
        if ( CReleasePublisherSettings::SYMLINKS_ERROR == policy )
        {
            AddError( listing, "\"" + path + "\" is a link to the directory \"" + target + "\": the policy of links is error" );
            ok = false;
            continue;
        }
        if ( CReleasePublisherSettings::SYMLINKS_SKIP == policy )
        {
            listing.skipped.push_back( CSourceTreeWalker::SSkipped( path, CSourceTreeWalker::SKIP_DIRECTORY_LINK, "link to " + target ) );
            continue;
        }

        if ( linkDepth >= maxLinkDepth )
        {
            listing.skipped.push_back( CSourceTreeWalker::SSkipped( path, CSourceTreeWalker::SKIP_LINK_TOO_DEEP, "link to " + target + ", in " + CORE::ToString( linkDepth ) + " links already" ) );
            AddWarning( listing, "\"" + path + "\" is a link in " + CORE::ToString( linkDepth ) + " links, the most that are followed: it is skipped" );
            continue;
        }

        // a link to the directory that holds it, or to a parent of it, would be walked without end
        CORE::CString nativeLink;
        CORE::CString resolvedTarget;
        CORE::CString resolvedHolder;
        const bool resolved = GetNative( vfs, fullPath, nativeLink ) &&
                              CSourceTreeWalker::ResolveLinks( nativeLink, resolvedTarget ) &&
                              CSourceTreeWalker::ResolveLinks( CORE::StripFilename( nativeLink ), resolvedHolder );
        if ( !resolved || IsSameOrParent( resolvedTarget, resolvedHolder ) )
        {
            listing.skipped.push_back( CSourceTreeWalker::SSkipped( path, CSourceTreeWalker::SKIP_LINK_CYCLE,
                                                                    "link to " + target + ( resolved ? ", which holds the link or is a parent of it" : ", which cannot be resolved" ) ) );
            AddWarning( listing, "\"" + path + "\" is a link to the directory \"" + target + "\", which " +
                                 ( resolved ? "holds the link or is a parent of it: the link is a cycle and is skipped" : "cannot be resolved: it is skipped" ) );
            continue;
        }

        ++listing.linkedDirectories;
        if ( !WalkDirectory( vfs, fullPath, path + "/", linkDepth + 1, policy, maxLinkDepth, listing ) )
            ok = false;
    }
    return ok;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSourceTreeWalker::SSkipped::SSkipped( void )
    : path()
    , kind( SKIP_BROKEN_LINK )
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSourceTreeWalker::SSkipped::SSkipped( const CORE::CString& skippedPath, TSkipKind skippedKind, const CORE::CString& skippedDetail )
    : path( skippedPath )
    , kind( skippedKind )
    , detail( skippedDetail )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSourceTreeWalker::SListing::SListing( void )
    : files()
    , skipped()
    , errors()
    , warnings()
    , linkedFiles( 0 )
    , linkedDirectories( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CSourceTreeWalker::SkipKindToString( TSkipKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case SKIP_FILE_LINK:        return "file link";
        case SKIP_DIRECTORY_LINK:   return "directory link";
        case SKIP_BROKEN_LINK:      return "broken link";
        case SKIP_LINK_CYCLE:       return "link cycle";
        case SKIP_LINK_TOO_DEEP:    return "link too deep";
        case SKIP_SPECIAL_FILE:     return "special file";
        default:                    return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CSourceTreeWalker::ResolveLinks( const CORE::CString& nativePath, CORE::CString& resolvedPath )
{GUCEF_TRACE;

    resolvedPath.Clear();
    CORE::CString text = WithForwardSlashes( nativePath );
    CORE::CString root = RootOf( text );
    CORE::CString::StringVector pending = text.CutChars( root.Length(), true ).ParseElements( '/', false );
    CORE::CString::StringVector resolved;
    UInt32 links = 0;

    while ( !pending.empty() )
    {
        const CORE::CString segment = pending.front();
        pending.erase( pending.begin() );
        if ( segment == "." )
            continue;
        if ( segment == ".." )
        {
            if ( !resolved.empty() )
                resolved.pop_back();
            continue;
        }

        CORE::CString candidate = root + JoinSegments( resolved );
        if ( !resolved.empty() || ( !root.IsNULLOrEmpty() && !root.EndsWith( "/" ) ) )
            candidate += '/';
        candidate += segment;
        if ( !CORE::IsSymbolicLink( candidate ) )
        {
            resolved.push_back( segment );
            continue;
        }

        CORE::CString target;
        if ( ++links > MaxLinksPerPath || !CORE::ReadLink( candidate, target ) || target.IsNULLOrEmpty() )
            return false;
        target = WithForwardSlashes( target );
        const CORE::CString targetRoot = RootOf( target );
        CORE::CString::StringVector targetSegments = target.CutChars( targetRoot.Length(), true ).ParseElements( '/', false );
        if ( !targetRoot.IsNULLOrEmpty() )
        {
            root = targetRoot;
            resolved.clear();
        }
        pending.insert( pending.begin(), targetSegments.begin(), targetSegments.end() );
    }

    resolvedPath = root + JoinSegments( resolved );
    if ( resolvedPath.IsNULLOrEmpty() )
        resolvedPath = ".";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSourceTreeWalker::List( VFS::CVFS& vfs                                         ,
                         const CORE::CString& sourceVfsPath                     ,
                         CReleasePublisherSettings::TSymlinkPolicy policy       ,
                         UInt32 maxLinkDepth                                    ,
                         SListing& listing                                      )
{GUCEF_TRACE;

    listing = SListing();
    const CORE::CString source = CReleaseRepository::NormaliseVfsPath( sourceVfsPath );
    const bool ok = WalkDirectory( vfs, source, CORE::CString::Empty, 0, policy, maxLinkDepth, listing );
    if ( listing.errors.size() >= MaxListedErrors )
        listing.errors.push_back( "there are more links than are listed here" );
    if ( listing.linkedFiles > 0 || listing.linkedDirectories > 0 )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SourceTreeWalker: " << listing.linkedFiles << " links to files and " << listing.linkedDirectories << " links to directories are published as copies" );
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
