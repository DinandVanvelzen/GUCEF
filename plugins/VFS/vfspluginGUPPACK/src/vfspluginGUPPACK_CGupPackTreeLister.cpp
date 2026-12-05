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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H
#include "vfspluginGUPPACK_CGupPackTreeLister.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CGupPackTreeLister::Append( const PACKLIB::CGupPackDirectoryTree& tree          ,
                            TStringVector& outputList                    ,
                                const CORE::CString& dirKey                  ,
                                const CORE::CString& rootKey                 ,
                                const CORE::CString& relativePrefix          ,
                                const CORE::CString& mountLocation           ,
                                bool wantDirs                                ,
                                bool recursive                               ,
                                bool includePathInName                       ,
                                const CORE::CString::StringSet& nameFilters  ,
                            UInt32 maxListEntries                        )
{GUCEF_TRACE;

    const PACKLIB::CGupPackDirectoryTree::TChildVector* children = tree.GetChildren( dirKey );
    if ( GUCEF_NULL == children )
        return;

    for ( PACKLIB::CGupPackDirectoryTree::TChildVector::const_iterator c = children->begin(); c != children->end(); ++c )
    {
        if ( outputList.size() >= maxListEntries )
            return;

        const CORE::CString& childName = (*c).GetName();
        const CORE::CString relativePath = relativePrefix.IsNULLOrEmpty() ? childName : relativePrefix + "/" + childName;
        if ( (*c).IsDirectory() == wantDirs && VFS::CVFS::FilterValidation( childName, nameFilters ) )
        {
            // below the location that is listed a directory is named relative to that location, a file by its own name
            CORE::CString listed = wantDirs ? relativePath : childName;
            if ( includePathInName )
            {
                listed = CORE::CombinePath( mountLocation, rootKey.IsNULLOrEmpty() ? relativePath : rootKey + "/" + relativePath );
                listed = listed.ReplaceChar( '\\', '/' );
            }
            if ( wantDirs )
                listed += '/';
            outputList.push_back( listed );
        }
        if ( recursive && (*c).IsDirectory() )
        {
            const CORE::CString subKey = dirKey.IsNULLOrEmpty() ? childName : dirKey + "/" + childName;
            Append( tree, outputList, subKey, rootKey, relativePath, mountLocation, wantDirs, recursive, includePathInName, nameFilters, maxListEntries );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
