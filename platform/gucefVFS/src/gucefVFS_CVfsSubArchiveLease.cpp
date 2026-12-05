/*
 *  gucefVFS: GUCEF module implementing a Virtual File System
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "gucefVFS_CVfsSubArchiveLease.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
TrimmedPath( const CORE::CString& path )
{
    CORE::CString trimmed = path.ReplaceChar( '\\', '/' );
    while ( !trimmed.IsNULLOrEmpty() && '/' == trimmed.C_String()[ 0 ] )
        trimmed = trimmed.CutChars( 1, true );
    while ( !trimmed.IsNULLOrEmpty() && trimmed.EndsWith( "/" ) )
        trimmed = trimmed.CutChars( 1, false );
    return trimmed;
}

CORE::CString
JoinPath( const CORE::CString& left, const CORE::CString& right )
{
    const CORE::CString a = TrimmedPath( left );
    const CORE::CString b = TrimmedPath( right );
    if ( a.IsNULLOrEmpty() )
        return b;
    if ( b.IsNULLOrEmpty() )
        return a;
    return a + "/" + b;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CVfsSubArchiveLease::CVfsSubArchiveLease( const CORE::CString& leaseOwner )
    : m_leaseOwner( leaseOwner )
    , m_openFiles()
    , m_openSet()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVfsSubArchiveLease::~CVfsSubArchiveLease()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveLease::GetArchiveFilesOfPath( const CORE::CString& relativePath, CORE::CString::StringVector& archiveFiles )
{GUCEF_TRACE;

    archiveFiles.clear();
    const CORE::CString::StringVector parts = TrimmedPath( relativePath ).ParseElements( '/', false );
    CVFS& vfs = CVfsGlobal::Instance()->GetVfs();
    CORE::CString prefix;
    for ( size_t i=0; i+1<parts.size(); ++i )
    {
        if ( parts[ i ].HasChar( '*' ) >= 0 || parts[ i ].HasChar( '?' ) >= 0 )
            break;
        prefix = JoinPath( prefix, parts[ i ] );
        CORE::CString archiveType;
        if ( vfs.TryGetArchiveTypeForFile( prefix, archiveType ) )
            archiveFiles.push_back( prefix );
    }
}

/*-------------------------------------------------------------------------*/

CVfsCallResult
CVfsSubArchiveLease::Open( const CORE::CString& filePath )
{GUCEF_TRACE;

    if ( m_openSet.end() != m_openSet.find( filePath ) )
        return CVfsCallResult();

    CVFS& vfs = CVfsGlobal::Instance()->GetVfs();
    CORE::CString folder;
    const CVfsCallResult result = vfs.OpenSubArchive( filePath, m_leaseOwner, CORE::CString::Empty, folder );
    if ( CORE::FILESYSTEMACCESS_NOT_A_FILE == result.result && vfs.DirExists( filePath ) )
    {
        // a place that shows an archive file that is open as its folder has no file to open again: the folder is there to be read, which is what the
        // lease is for
        return CVfsCallResult();
    }
    if ( result.IsSuccess() )
    {
        m_openFiles.push_back( filePath );
        m_openSet.insert( filePath );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CVfsCallResult
CVfsSubArchiveLease::OpenPath( const CORE::CString& rootFolder, const CORE::CString& relativePath, CORE::CString& failedFile )
{GUCEF_TRACE;

    failedFile.Clear();
    CORE::CString::StringVector archiveFiles;
    GetArchiveFilesOfPath( relativePath, archiveFiles );
    for ( size_t f=0; f<archiveFiles.size(); ++f )
    {
        const CVfsCallResult result = Open( JoinPath( rootFolder, archiveFiles[ f ] ) );
        if ( !result.IsSuccess() )
        {
            failedFile = archiveFiles[ f ];
            return result;
        }
    }
    return CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveLease::Close( void )
{GUCEF_TRACE;

    if ( !m_openFiles.empty() )
    {
        CVFS& vfs = CVfsGlobal::Instance()->GetVfs();
        for ( size_t i=m_openFiles.size(); i>0; --i )
            vfs.CloseSubArchive( m_openFiles[ i - 1 ], m_leaseOwner );
    }
    m_openFiles.clear();
    m_openSet.clear();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CVfsSubArchiveLease::GetOpenFiles( void ) const
{GUCEF_TRACE;

    return m_openFiles;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
