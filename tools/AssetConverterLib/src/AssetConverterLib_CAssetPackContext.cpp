/*
 *  AssetConverterLib: a pack while it is converted: its source, its files and its index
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CGLOBPATTERN_H
#include "gucefCORE_CGlobPattern.h"
#define GUCEF_CORE_CGLOBPATTERN_H
#endif /* GUCEF_CORE_CGLOBPATTERN_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CAssetPackContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A path in the pack that stays below the root of the source: no part of it is "." or ".." */
bool
StaysInSource( const CORE::CString& assetPath )
{
    const CORE::CString::StringVector parts = assetPath.ParseElements( '/', false );
    for ( size_t i=0; i<parts.size(); ++i )
        if ( "." == parts[ i ] || ".." == parts[ i ] )
            return false;
    return !parts.empty();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CAssetPackContext::MaxArchiveDepth = 8;

/*-------------------------------------------------------------------------*/

CAssetPackContext::CArchiveProblem::CArchiveProblem( void )
    : assetPath()
    , message()
    , limitReached( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetPackContext::CAssetPackContext( void )
    : m_manifest()
    , m_sourceRoot()
    , m_archiveFiles()
    , m_listedArchives()
    , m_archiveMembers()
    , m_nestedArchives()
    , m_archiveProblems()
    , m_archivesExpanded( false )
    , m_mountName()
    , m_files()
    , m_fileSet()
    , m_index()
    , m_nameIndex()
    , m_nameIndexBuilt( false )
    , m_indexLock()
    , m_open( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetPackContext::~CAssetPackContext()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackContext::Open( const CAssetPackManifest& manifest )
{GUCEF_TRACE;

    Close();
    m_manifest = manifest;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString source = manifest.GetSourcePath();
    if ( vfs.DirExists( source ) )
    {
        m_sourceRoot = source;
    }
    else
    if ( vfs.FileExists( source ) )
    {
        CORE::CString archiveType;
        if ( !vfs.TryGetArchiveTypeForFile( source, archiveType ) || archiveType.IsNULLOrEmpty() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetPackContext: The source " << source << " of pack " << manifest.m_id << " is no archive the VFS can read (is the plugin of its format loaded?)" );
            return false;
        }
        // by its path, which every archive type supports; else from the opened file, which works for archives in archives
        const CORE::CString mountName = "AssetConverter/" + manifest.m_id;
        const CORE::CString mountPoint = "assetpacks/" + manifest.m_id;
        bool mounted = vfs.MountArchive( mountName, source, archiveType, mountPoint, false, false );
        if ( !mounted )
        {
            VFS::TBasicVfsResourcePtr resource = vfs.GetFile( source, "rb", false );
            mounted = !resource.IsNULL() && vfs.MountArchive( mountName, resource, archiveType, mountPoint, false );
        }
        if ( !mounted )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetPackContext: The source " << source << " of pack " << manifest.m_id << " cannot be mounted as " << archiveType );
            return false;
        }
        m_mountName = mountName;
        m_sourceRoot = mountPoint;
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetPackContext: The source " << source << " of pack " << manifest.m_id << " is neither a folder nor a file of the VFS" );
        return false;
    }

    VFS::CVFS::TStringVector listed;
    vfs.GetFileList( listed, m_sourceRoot, true, true, CORE::CString::Empty, GUCEF_UINT32MAX );
    for ( size_t i=0; i<listed.size(); ++i )
    {
        CORE::CString assetPath;
        const CORE::CString path = CVfsPaths::Normalize( listed[ i ] );
        if ( !CVfsPaths::MakeRelative( m_sourceRoot, path, assetPath ) )
            assetPath = path;
        if ( assetPath.IsNULLOrEmpty() )
            continue;
        if ( IsContentArchive( assetPath ) )
            m_archiveFiles.push_back( assetPath );
        if ( manifest.IsIncluded( assetPath ) )
            AddFile( assetPath );
    }
    std::sort( m_archiveFiles.begin(), m_archiveFiles.end() );
    FilesChanged();
    m_open = true;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetPackContext: Pack " << manifest.m_id << " has " << (UInt32) m_files.size() << " files in " << m_sourceRoot );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackContext::Close( void )
{GUCEF_TRACE;

    // the archives the VFS opened inside a source that is mounted here go with the mount
    m_archiveFiles.clear();
    m_listedArchives.clear();
    m_archiveMembers.clear();
    m_nestedArchives.clear();
    m_archiveProblems.clear();
    m_archivesExpanded = false;
    if ( !m_mountName.IsNULLOrEmpty() )
    {
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_mountName );
        m_mountName.Clear();
    }
    m_sourceRoot.Clear();
    m_files.clear();
    m_fileSet.clear();
    {
        MT::CScopeMutex lock( m_indexLock );
        m_index.clear();
        m_nameIndex.clear();
        m_nameIndexBuilt = false;
    }
    m_open = false;
}

/*-------------------------------------------------------------------------*/

bool CAssetPackContext::IsOpen( void ) const { return m_open; }
const CAssetPackManifest& CAssetPackContext::GetManifest( void ) const { return m_manifest; }
const CORE::CString& CAssetPackContext::GetSourceRoot( void ) const { return m_sourceRoot; }
bool CAssetPackContext::IsArchiveMounted( void ) const { return !m_mountName.IsNULLOrEmpty(); }
const CORE::CString::StringVector& CAssetPackContext::GetFiles( void ) const { return m_files; }

/*-------------------------------------------------------------------------*/

bool
CAssetPackContext::HasFile( const CORE::CString& assetPath ) const
{GUCEF_TRACE;

    return m_fileSet.find( assetPath ) != m_fileSet.end();
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackContext::IsContentArchive( const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CString extension = CVfsPaths::ExtensionOf( path ).Lowercase();
    return "zip" == extension || "7z" == extension || "rar" == extension || "unitypackage" == extension || "mhpkg" == extension;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackContext::AddFile( const CORE::CString& assetPath )
{GUCEF_TRACE;

    if ( !m_fileSet.insert( assetPath ).second )
        return false;
    m_files.push_back( assetPath );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackContext::FilesChanged( void )
{GUCEF_TRACE;

    std::sort( m_files.begin(), m_files.end() );
    MT::CScopeMutex lock( m_indexLock );
    m_nameIndex.clear();
    m_nameIndexBuilt = false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackContext::AddArchiveFiles( const CORE::CString& archivePath, CORE::CString::StringVector& nested )
{GUCEF_TRACE;

    nested.clear();
    if ( m_listedArchives.end() != m_listedArchives.find( archivePath ) )
    {
        nested = m_nestedArchives[ archivePath ];
        return true;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    // the content of the archive file is the folder "a.zip/": listing it opens the archive on demand
    const CORE::CString vfsPath = ToVfsPath( archivePath );
    VFS::CVFS::TStringVector listed;
    bool complete = vfs.GetFileList( listed, vfsPath + "/", true, true, CORE::CString::Empty, GUCEF_UINT32MAX );
    VFS::CVfsCallResult result;
    if ( !complete )
        vfs.GetLastResult( result );
    else
    if ( listed.empty() && !vfs.DirExists( vfsPath + "/" ) )
    {
        complete = false;
        vfs.GetLastResult( result );
    }
    if ( !complete )
    {
        if ( result.IsSuccess() )
            result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_SUPPORTED, "the VFS does not open it on demand" );
        CArchiveProblem problem;
        problem.assetPath = archivePath;
        problem.message = "the archive file cannot be opened: " + result.ToString();
        problem.limitReached = CORE::FILESYSTEMACCESS_ARCHIVE_LIMIT_REACHED == result.result;
        m_archiveProblems.push_back( problem );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetPackContext: Pack " << m_manifest.m_id << ": " << archivePath << ": " << problem.message );
        return false;
    }
    m_listedArchives.insert( archivePath );
    for ( size_t i=0; i<listed.size(); ++i )
    {
        CORE::CString inside;
        const CORE::CString path = CVfsPaths::Normalize( listed[ i ] );
        if ( !CVfsPaths::MakeRelative( vfsPath, path, inside ) )
            inside = path;
        if ( inside.IsNULLOrEmpty() )
            continue;
        if ( !StaysInSource( inside ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetPackContext: Pack " << m_manifest.m_id << ": the member \"" << inside << "\" of " << archivePath << " is left out: its name leads outside of the archive" );
            continue;
        }
        const CORE::CString assetPath = archivePath + "/" + inside;
        m_archiveMembers.insert( assetPath );
        if ( IsContentArchive( assetPath ) )
            nested.push_back( assetPath );
        if ( m_manifest.IsIncluded( assetPath ) )
            AddFile( assetPath );
    }
    std::sort( nested.begin(), nested.end() );
    m_nestedArchives[ archivePath ] = nested;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackContext::ExpandArchives( const TImporterVector& importers )
{GUCEF_TRACE;

    if ( !m_open || m_archivesExpanded )
        return;
    m_archivesExpanded = true;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringVector queue = m_archiveFiles;
    GUCEF::vector< UInt32 > depths( queue.size(), 1 );
    for ( size_t q=0; q<queue.size(); ++q )
    {
        const CORE::CString archivePath = queue[ q ];
        CORE::CString archiveType;
        if ( !vfs.TryGetArchiveTypeForFile( ToVfsPath( archivePath ), archiveType ) )
            continue;
        bool leftClosed = false;
        for ( size_t e=0; e<m_manifest.m_exclude.size() && !leftClosed; ++e )
            leftClosed = CORE::CGlobPattern::IsMatch( m_manifest.m_exclude[ e ], archivePath, false );
        for ( size_t i=0; i<importers.size() && !leftClosed; ++i )
            leftClosed = importers[ i ]->ConsumesArchive( ToVfsPath( archivePath ), *this );
        if ( leftClosed )
            continue;
        if ( depths[ q ] > MaxArchiveDepth )
        {
            CArchiveProblem problem;
            problem.assetPath = archivePath;
            problem.message = "the archive file is inside more than " + CORE::ToString( MaxArchiveDepth ) + " archive files: it is not opened";
            m_archiveProblems.push_back( problem );
            continue;
        }
        const UInt32 depth = depths[ q ] + 1;
        CORE::CString::StringVector nested;
        if ( !AddArchiveFiles( archivePath, nested ) )
            continue;
        for ( size_t n=0; n<nested.size(); ++n )
        {
            queue.push_back( nested[ n ] );
            depths.push_back( depth );
        }
    }
    FilesChanged();
    if ( !m_listedArchives.empty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetPackContext: Pack " << m_manifest.m_id << ": " << (UInt32) m_listedArchives.size() << " archive files were looked into, with them the pack has " << (UInt32) m_files.size() << " files" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackContext::AreArchivesExpanded( void ) const
{GUCEF_TRACE;

    return m_archivesExpanded;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackContext::AddRequestedFile( const CORE::CString& assetPath, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    if ( !m_open )
    {
        problem = "the source of the pack is not open";
        return false;
    }
    const CORE::CString path = CVfsPaths::Normalize( assetPath );
    if ( !StaysInSource( path ) )
    {
        problem = "it is not a path in the pack";
        return false;
    }
    if ( HasFile( path ) )
        return true;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString vfsPath = ToVfsPath( path );
    if ( !vfs.FileExists( vfsPath ) )
    {
        // an archive file on the way that is not there or does not open is the reason
        CORE::CString::StringVector passed;
        VFS::CVfsSubArchiveLease::GetArchiveFilesOfPath( path, passed );
        for ( size_t a=0; a<passed.size(); ++a )
        {
            const CORE::CString file = ToVfsPath( passed[ a ] );
            if ( !vfs.FileExists( file ) )
            {
                if ( vfs.DirExists( file ) )
                    continue;       // a folder that is named like an archive file
                problem = "the source of the pack has no archive file " + passed[ a ];
                return false;
            }
            if ( !vfs.DirExists( file + "/" ) )
            {
                VFS::CVfsCallResult result;
                vfs.GetLastResult( result );
                problem = "the archive file " + passed[ a ] + " cannot be opened: " + result.ToString();
                return false;
            }
        }
        problem = vfs.DirExists( vfsPath ) ? CORE::CString( "it is a folder of the source, not a file" ) : CORE::CString( "the source of the pack has no such file" );
        return false;
    }
    if ( !m_manifest.IsIncluded( path ) )
    {
        problem = "the include and exclude globs of the manifest leave it out";
        return false;
    }
    AddFile( path );

    // what lies beside it in its archive files is there to be looked up
    CORE::CString::StringVector archiveFiles;
    VFS::CVfsSubArchiveLease::GetArchiveFilesOfPath( path, archiveFiles );
    for ( size_t a=0; a<archiveFiles.size(); ++a )
    {
        CORE::CString::StringVector nested;
        AddArchiveFiles( archiveFiles[ a ], nested );
    }
    FilesChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

const CAssetPackContext::TArchiveProblemVector&
CAssetPackContext::GetArchiveProblems( void ) const
{GUCEF_TRACE;

    return m_archiveProblems;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackContext::ListSourceFiles( const CORE::CString& vfsFolder, CORE::CString::StringVector& vfsPaths ) const
{GUCEF_TRACE;

    vfsPaths.clear();
    VFS::CVFS::TStringVector listed;
    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( listed, vfsFolder, true, true, CORE::CString::Empty, GUCEF_UINT32MAX );
    CORE::CString::StringSet unique;
    for ( size_t i=0; i<listed.size(); ++i )
    {
        const CORE::CString path = CVfsPaths::Normalize( listed[ i ] );
        if ( unique.insert( path ).second )
            vfsPaths.push_back( path );
    }
    for ( CORE::CString::StringSet::const_iterator m=m_archiveMembers.begin(); m!=m_archiveMembers.end(); ++m )
    {
        CORE::CString inside;
        const CORE::CString path = ToVfsPath( *m );
        if ( CVfsPaths::MakeRelative( vfsFolder, path, inside ) && unique.insert( path ).second )
            vfsPaths.push_back( path );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetPackContext::ToVfsPath( const CORE::CString& assetPath ) const
{GUCEF_TRACE;

    return CVfsPaths::Join( m_sourceRoot, assetPath );
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackContext::ToAssetPath( const CORE::CString& vfsPath, CORE::CString& assetPath ) const
{GUCEF_TRACE;

    return CVfsPaths::MakeRelative( m_sourceRoot, vfsPath, assetPath );
}

/*-------------------------------------------------------------------------*/

void
CAssetPackContext::SetIndexEntry( const CORE::CString& indexName, const CORE::CString& key, const CORE::CString& assetPath )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_indexLock );
    m_index[ indexName ][ key ] = assetPath;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackContext::TryResolve( const CORE::CString& indexName, const CORE::CString& key, CORE::CString& assetPath ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_indexLock );
    TIndexMap::const_iterator index = m_index.find( indexName );
    if ( index == m_index.end() )
        return false;
    TKeyMap::const_iterator entry = (*index).second.find( key );
    if ( entry == (*index).second.end() )
        return false;
    assetPath = (*entry).second;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetPackContext::GetIndexSize( const CORE::CString& indexName ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_indexLock );
    TIndexMap::const_iterator index = m_index.find( indexName );
    return index == m_index.end() ? 0 : (UInt32) (*index).second.size();
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackContext::FindFilesByName( const CORE::CString& fileName, CORE::CString::StringVector& vfsPaths ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_indexLock );
    if ( !m_nameIndexBuilt )
    {
        for ( size_t f=0; f<m_files.size(); ++f )
            m_nameIndex[ CVfsPaths::NameOf( m_files[ f ] ).Lowercase() ].push_back( ToVfsPath( m_files[ f ] ) );
        m_nameIndexBuilt = true;
    }
    TNameMap::const_iterator found = m_nameIndex.find( fileName.Lowercase() );
    if ( found == m_nameIndex.end() )
        return false;
    vfsPaths = (*found).second;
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
