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

#ifndef GUCEF_CORE_CDIRECTORYWATCHERUTILS_H
#define GUCEF_CORE_CDIRECTORYWATCHERUTILS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDIRECTORYWATCHER_H
#include "gucefCORE_CIDirectoryWatcher.h"
#define GUCEF_CORE_CIDIRECTORYWATCHER_H
#endif /* GUCEF_CORE_CIDIRECTORYWATCHER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The platform independent parts of the directory watchers: the relative names the events carry, the matching of
 *  CDirWatchOptions::ignoredDirs, the turning of a change into the event the options ask for, and the snapshots
 *  of a dir tree that the polling watcher compares.
 *
 *  The names in the events of a watch are paths relative to the watched dir, with '/' as separator, without a leading
 *  or trailing '/'. The data of a RescanNeededEvent is the absolute path of a dir, as the watcher was given it.
 *
 *  Comparisons that are not case sensitive fold the ASCII letters only.
 */
class GUCEF_CORE_PUBLIC_CPP CDirectoryWatcherUtils
{
    public:

    typedef CIDirectoryWatcher::CDirWatchOptions CDirWatchOptions;

    enum EChangeKind
    {
        CHANGE_FILE_CREATED     ,
        CHANGE_FILE_DELETED     ,
        CHANGE_FILE_MODIFIED    ,
        CHANGE_FILE_RENAMED     ,
        CHANGE_DIR_CREATED      ,
        CHANGE_DIR_DELETED      ,
        CHANGE_DIR_MODIFIED     ,
        CHANGE_DIR_RENAMED      ,
        CHANGE_RESCAN_NEEDED        /**< 'name' is the absolute path of the dir below which changes may have been missed */
    };

    struct GUCEF_CORE_PUBLIC_CPP SChange
    {
        EChangeKind kind;
        CString name;               /**< relative to the watched dir; for a rename the new name */
        CString oldName;            /**< for a rename the name it had */

        SChange( void );
        SChange( EChangeKind changeKind, const CString& changeName, const CString& changeOldName = CString::Empty );
        bool operator==( const SChange& other ) const;
    };
    typedef GUCEF::vector< SChange > TChangeVector;

    /** The state of a file or dir in a snapshot */
    struct GUCEF_CORE_PUBLIC_CPP SEntryState
    {
        bool isDir;
        UInt64 sizeInBytes;
        UInt64 modifiedTime;        /**< milliseconds since the Unix epoch, 0 when unknown */

        SEntryState( void );
        SEntryState( bool entryIsDir, UInt64 entrySizeInBytes, UInt64 entryModifiedTime );
    };

    /** The files and dirs of a watched dir, by relative name */
    typedef GUCEF::map< CString, SEntryState > TDirSnapshot;

    /**
     *  The path with '/' as separator, without empty and "." elements and so without a leading or trailing '/'.
     *  ".." elements are kept as they are.
     */
    static CString NormalizeRelativePath( const CString& path );

    /**
     *  The path relative to the root dir, normalized as NormalizeRelativePath() does. Both separators are accepted in
     *  either path. Returns false when the path is not the root dir or below it; the root dir itself gives an empty path.
     */
    static bool MakeRelativePath( const CString& rootDir      ,
                                  const CString& path         ,
                                  bool caseSensitive          ,
                                  CString& relativePath       );

    /**
     *  Whether the relative path is in a dir that 'ignoredDirs' names, or is such a dir itself when 'pathIsDir'.
     *  An entry without '/' is the name of a dir at any depth, an entry with '/' a path relative to the watched dir.
     */
    static bool IsInIgnoredDir( const CString::StringSet& ignoredDirs ,
                                const CString& relativePath           ,
                                bool pathIsDir                        ,
                                bool caseSensitive                    );

    /**
     *  The event the options ask for to tell the change, with its data. Returns false when the options do not ask for
     *  the change to be told; RescanNeeded changes are always told. The caller owns 'eventData' (GUCEF_DELETE).
     */
    static bool ChangeToEvent( const CDirWatchOptions& options ,
                               const SChange& change           ,
                               CEvent& eventId                 ,
                               CICloneable*& eventData         );

    /**
     *  Reads the files and dirs below the root dir, the whole tree with the option watchSubTree. The dirs that
     *  'ignoredDirs' names are left out with all that is in them. Symbolic links are entries of their own: the dirs
     *  they point at are not entered. Returns false when the root dir cannot be read.
     */
    static bool TakeSnapshot( const CString& rootDir         ,
                              const CDirWatchOptions& options ,
                              bool caseSensitive              ,
                              TDirSnapshot& snapshot          );

    /**
     *  The changes from one snapshot to the next: deletions (the deepest first), creations (the highest first), renames
     *  of files, then modifications of files (another size or time). A file that is gone and one that is new with the
     *  same size and time, where no other gone or new file has that size and time, is a rename. Other moves, renamed dirs
     *  included, are deletions and creations. Dirs are not reported as modified: their time changes with every change in them.
     */
    static void DiffSnapshots( const TDirSnapshot& before ,
                               const TDirSnapshot& after  ,
                               TChangeVector& changes     );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CDIRECTORYWATCHERUTILS_H ? */
