/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#include "vfspluginGUPPACK_macros.h"
#define GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_MACROS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H
#include "gucefGUPPACK_CGupPackDirectoryTree.h"
#define GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H
#endif /* GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

namespace PACKLIB = ::GUCEF::GUPPACK;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns the directories of a tree of a pack (or of a delta pack) into the lists of names that the VFS archive
 *  interface returns, with the name filters and the limit on the number of entries that the interface has.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackTreeLister
{
    public:

    typedef VFS::CArchive::TStringVector TStringVector;

    /**
     *  @param dirKey the directory that is listed, as the tree keys it
     *  @param rootKey the directory that the listing started in, which a name that includes the path is relative to
     *  @param relativePrefix the path from the root key to the directory that is listed now
     */
    static void Append( const PACKLIB::CGupPackDirectoryTree& tree          ,
                        TStringVector& outputList                           ,
                        const CORE::CString& dirKey                         ,
                        const CORE::CString& rootKey                        ,
                        const CORE::CString& relativePrefix                 ,
                        const CORE::CString& mountLocation                  ,
                        bool wantDirs                                       ,
                        bool recursive                                      ,
                        bool includePathInName                              ,
                        const CORE::CString::StringSet& nameFilters         ,
                        UInt32 maxListEntries                               );

    private:

    CGupPackTreeLister( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H ? */
