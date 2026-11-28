/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#include "TestScratchInstall.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PatcherTest {

/*-------------------------------------------------------------------------*/

CORE::CString
SDiskTree::Difference( const SDiskTree& other ) const
{GUCEF_TRACE;

    for ( TDiskFileMap::const_iterator i = files.begin(); i != files.end(); ++i )
    {
        TDiskFileMap::const_iterator n = other.files.find( (*i).first );
        if ( n == other.files.end() )
            return "the file \"" + (*i).first + "\" is only in the first tree";
        if ( (*n).second != (*i).second )
            return "the file \"" + (*i).first + "\" differs: \"" + (*i).second.content + "\" x=" + CORE::ToString( (*i).second.executable ) +
                   " versus \"" + (*n).second.content + "\" x=" + CORE::ToString( (*n).second.executable );
    }
    for ( TDiskFileMap::const_iterator i = other.files.begin(); i != other.files.end(); ++i )
        if ( files.find( (*i).first ) == files.end() )
            return "the file \"" + (*i).first + "\" is only in the second tree";
    for ( PATCHER::CReleaseDocumentRules::TPathSet::const_iterator i = dirs.begin(); i != dirs.end(); ++i )
        if ( other.dirs.find( (*i) ) == other.dirs.end() )
            return "the directory \"" + (*i) + "\" is only in the first tree";
    for ( PATCHER::CReleaseDocumentRules::TPathSet::const_iterator i = other.dirs.begin(); i != other.dirs.end(); ++i )
        if ( dirs.find( (*i) ) == dirs.end() )
            return "the directory \"" + (*i) + "\" is only in the second tree";
    return "no difference";
}

/*-------------------------------------------------------------------------*/

CScratchInstall::CScratchInstall( const CORE::CString& name )
    : m_dir( "gucefPATCHER_TestApp_" + name )
    , m_archiveName( TESTFW::UniqueTestName( "PatcherTestInstall" ) )
    , m_root( TESTFW::UniqueTestName( "patchtest" ) )
    , m_mounted( false )
{GUCEF_TRACE;

    m_mounted = VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( m_dir.GetPath(), m_archiveName, true, false, m_root );
}

/*-------------------------------------------------------------------------*/

CScratchInstall::~CScratchInstall()
{GUCEF_TRACE;

    if ( m_mounted )
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_archiveName );
}

/*-------------------------------------------------------------------------*/

bool
CScratchInstall::IsMounted( void ) const
{GUCEF_TRACE;

    return m_mounted;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CScratchInstall::GetRoot( void ) const
{GUCEF_TRACE;

    return m_root;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CScratchInstall::VfsPath( const CORE::CString& relativePath ) const
{GUCEF_TRACE;

    return relativePath.IsNULLOrEmpty() ? m_root : m_root + '/' + relativePath;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CScratchInstall::DiskPath( const CORE::CString& relativePath ) const
{GUCEF_TRACE;

    if ( relativePath.IsNULLOrEmpty() )
        return m_dir.GetPath();
    return CORE::CombinePath( m_dir.GetPath(), relativePath.ReplaceChar( '/', GUCEF_DIRSEPCHAR ) );
}

/*-------------------------------------------------------------------------*/

bool
CScratchInstall::WriteFile( const CORE::CString& relativePath, const CORE::CString& content, bool executable )
{GUCEF_TRACE;

    const CORE::CString path = DiskPath( relativePath );
    if ( !CORE::CreateDirs( CORE::StripFilename( path ) ) )
        return false;
    {
        CORE::CFileAccess file;
        if ( !file.Open( path, "wb" ) )
            return false;
        const UInt32 size = content.ByteSize() > 0 ? content.ByteSize() - 1 : 0;
        if ( size > 0 && size != file.Write( content.C_String(), 1, size ) )
            return false;
        file.Close();
    }
    if ( PlatformHasExecutableBit() )
    {
        CORE::CResourceMetaData metaData;
        metaData.hasIsExecutable = true;
        metaData.isExecutable = executable;
        if ( !CORE::SetFileMetaData( path, metaData ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CScratchInstall::ReadFile( const CORE::CString& relativePath, CORE::CString& content ) const
{GUCEF_TRACE;

    content.Clear();
    const CORE::CString path = DiskPath( relativePath );
    if ( !CORE::FileExists( path ) )
        return false;
    if ( 0 == CORE::FileSize( path ) )
        return true;
    CORE::CDynamicBuffer buffer;
    if ( !buffer.LoadContentFromFile( path ) )
        return false;
    content = CORE::CString( buffer.AsConstTypePtr< char >(), buffer.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CScratchInstall::FileExists( const CORE::CString& relativePath ) const
{GUCEF_TRACE;

    return CORE::FileExists( DiskPath( relativePath ) );
}

/*-------------------------------------------------------------------------*/

bool
CScratchInstall::DirExists( const CORE::CString& relativePath ) const
{GUCEF_TRACE;

    return CORE::DirExists( DiskPath( relativePath ) );
}

/*-------------------------------------------------------------------------*/

bool
CScratchInstall::MakeDir( const CORE::CString& relativePath )
{GUCEF_TRACE;

    return CORE::CreateDirs( DiskPath( relativePath ) );
}

/*-------------------------------------------------------------------------*/

bool
CScratchInstall::IsExecutable( const CORE::CString& relativePath ) const
{GUCEF_TRACE;

    CORE::CResourceMetaData metaData;
    return CORE::GetFileMetaData( DiskPath( relativePath ), metaData ) && metaData.hasIsExecutable && metaData.isExecutable;
}

/*-------------------------------------------------------------------------*/

void
CScratchInstall::SnapshotDir( const CORE::CString& diskDir, const CORE::CString& relativeDir, bool top, bool withEngineDir, SDiskTree& tree ) const
{GUCEF_TRACE;

    CORE::CString::StringVector subDirs;
    CORE::CFileSystemIterator it;
    if ( it.FindFirst( diskDir ) )
    {
        do
        {
            const CORE::CString name = it.GetResourceName();
            if ( name.IsNULLOrEmpty() || "." == name || ".." == name )
                continue;
            if ( top && !withEngineDir && PATCHER::CReleaseDocumentRules::ReservedTopLevelSegment == name )
                continue;
            const CORE::CString relative = relativeDir.IsNULLOrEmpty() ? name : relativeDir + '/' + name;
            if ( it.IsADirectory() )
            {
                tree.dirs.insert( relative );
                subDirs.push_back( name );
            }
            else
            {
                CORE::CString content;
                const CORE::CString diskFile = CORE::CombinePath( diskDir, name );
                if ( 0 < CORE::FileSize( diskFile ) )
                {
                    CORE::CDynamicBuffer buffer;
                    buffer.LoadContentFromFile( diskFile );
                    content = CORE::CString( buffer.AsConstTypePtr< char >(), buffer.GetDataSize() );
                }
                CORE::CResourceMetaData metaData;
                const bool executable = CORE::GetFileMetaData( diskFile, metaData ) && metaData.hasIsExecutable && metaData.isExecutable;
                tree.files[ relative ] = SDiskFile( content, executable );
            }
        }
        while ( it.FindNext() );
        it.FindClose();
    }
    for ( CORE::CString::StringVector::const_iterator i = subDirs.begin(); i != subDirs.end(); ++i )
        SnapshotDir( CORE::CombinePath( diskDir, (*i) ), relativeDir.IsNULLOrEmpty() ? (*i) : relativeDir + '/' + (*i), false, withEngineDir, tree );
}

/*-------------------------------------------------------------------------*/

SDiskTree
CScratchInstall::Snapshot( const CORE::CString& relativeDir, bool withEngineDir ) const
{GUCEF_TRACE;

    SDiskTree tree;
    SnapshotDir( DiskPath( relativeDir ), CORE::CString::Empty, true, withEngineDir, tree );
    return tree;
}

/*-------------------------------------------------------------------------*/

bool
CScratchInstall::PlatformHasExecutableBit( void )
{GUCEF_TRACE;

    // the platform reports the bit for a file it has, or it has none
    static int hasBit = -1;
    if ( hasBit < 0 )
    {
        TESTFW::CScopedTestDir dir( "gucefPATCHER_TestApp_ExecutableBit" );
        const CORE::CString path = CORE::CombinePath( dir.GetPath(), "probe.txt" );
        CORE::CFileAccess file;
        file.Open( path, "wb" );
        file.Close();
        CORE::CResourceMetaData metaData;
        hasBit = CORE::GetFileMetaData( path, metaData ) && metaData.hasIsExecutable ? 1 : 0;
    }
    return 1 == hasBit;
}

/*-------------------------------------------------------------------------*/

} /* namespace PatcherTest */

/*-------------------------------------------------------------------------*/
