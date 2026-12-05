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

#ifndef GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H
#define GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_CGUPPACKSET_H
#include "gucefGUPPACK_CGupPackSet.h"
#define GUCEF_GUPPACK_CGUPPACKSET_H
#endif /* GUCEF_GUPPACK_CGUPPACKSET_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDIRECTORYCHILD_H
#include "gucefGUPPACK_CGupPackDirectoryChild.h"
#define GUCEF_GUPPACK_CGUPPACKDIRECTORYCHILD_H
#endif /* GUCEF_GUPPACK_CGUPPACKDIRECTORYCHILD_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The tree of directories and files that the entries of a pack set make: what a consumer that lists a pack sees.
 *  Only the entries that the set serves are in it (what a later pack of the chain replaced or hid is not), tombstones
 *  are left out, and a directory is made for every directory on the way to an entry and for every directory entry.
 *  Directories are named by their path without a leading or trailing separator, the root by an empty path.
 *
 *  Built once from a set that does not change any more; read only afterwards and safe to use from several threads.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackDirectoryTree
{
    public:

    typedef GUCEF::vector< CGupPackDirectoryChild > TChildVector;

    CGupPackDirectoryTree( void );

    ~CGupPackDirectoryTree();

    /** makes the tree of the visible entries of the set, replaces what the tree held */
    void Build( const CGupPackSet& set );

    /** adds a file or a directory by its canonical path, with the directories on the way; the tree is empty after Clear() and has its root after the first call */
    void AddPath( const CORE::CString& canonicalPath, bool isDirectory, UInt32 entryId );

    void Clear( void );

    /** whether the path names a directory of the tree; either separator, leading and trailing separators are ignored */
    bool DirectoryExists( const CORE::CString& path ) const;

    /** the children of a directory in the order of the set, a NULL pointer if there is no such directory */
    const TChildVector* GetChildren( const CORE::CString& directoryPath ) const;

    /** a directory path as the tree keys it: separators are '/', no leading and no trailing separator */
    static CORE::CString NormalizeDirectoryPath( const CORE::CString& path );

    private:

    CGupPackDirectoryTree( const CGupPackDirectoryTree& src );
    CGupPackDirectoryTree& operator=( const CGupPackDirectoryTree& src );

    typedef GUCEF::map< CORE::CString, TChildVector > TDirMap;

    private:

    TDirMap m_dirs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H ? */
