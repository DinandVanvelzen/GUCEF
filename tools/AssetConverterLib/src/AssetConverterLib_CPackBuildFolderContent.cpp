/*
 *  AssetConverterLib: the files of a folder that is the source of an item of a pack project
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

#include <algorithm>

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CPackBuildFolderContent.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackBuildFolderContent::ItemType = "folder";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildFolderContent::CPackBuildFolderContent( void )
    : m_files()
    , m_digests( "files", GUCEF_DATATYPE_OBJECT )
    , m_digest()
    , m_size( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildFolderContent::~CPackBuildFolderContent()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildFolderContent::Read( const CORE::CString& vfsFolder, const CORE::CString::StringVector& without, CORE::CString& reason )
{GUCEF_TRACE;

    *this = CPackBuildFolderContent();
    const VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = CVfsPaths::Normalize( vfsFolder );
    if ( !vfs.DirExists( folder ) )
    {
        reason = "There is no folder \"" + folder + "\"";
        return false;
    }
    VFS::CVFS::TStringVector found;
    vfs.GetFileList( found, folder, true, true, CORE::CString::Empty );
    for ( size_t f=0; f<found.size(); ++f )
    {
        CORE::CString path = CVfsPaths::Normalize( found[ f ] );
        CORE::CString relative;
        if ( CVfsPaths::MakeRelative( folder, path, relative ) )
            path = relative;
        bool isLeftOut = path.IsNULLOrEmpty();
        for ( size_t w=0; w<without.size() && !isLeftOut; ++w )
            isLeftOut = path.WildcardEquals( without[ w ], '*', true ) || CVfsPaths::NameOf( path ).WildcardEquals( without[ w ], '*', true );
        if ( !isLeftOut )
            m_files.push_back( path );
    }
    std::sort( m_files.begin(), m_files.end() );
    m_files.erase( std::unique( m_files.begin(), m_files.end() ), m_files.end() );
    if ( m_files.empty() )
    {
        reason = "The folder \"" + folder + "\" has no files" + ( found.empty() ? "" : " beside those that are left out" );
        return false;
    }

    CORE::CString all;
    for ( size_t f=0; f<m_files.size(); ++f )
    {
        const CORE::CString path = CVfsPaths::Join( folder, m_files[ f ] );
        const CORE::CString digest = CContentHash::HashFile( path );
        if ( digest.IsNULLOrEmpty() )
        {
            reason = "The file \"" + m_files[ f ] + "\" of the folder \"" + folder + "\" cannot be read";
            m_files.clear();
            return false;
        }
        m_digests.SetAttribute( m_files[ f ], digest );
        m_size += (UInt64) vfs.GetFileSize( path );
        all += m_files[ f ] + "\n" + digest + "\n";
    }
    m_digest = CContentHash::HashText( all );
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
