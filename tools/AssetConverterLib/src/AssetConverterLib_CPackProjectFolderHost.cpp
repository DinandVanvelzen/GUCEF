/*
 *  AssetConverterLib: a host of the operations on pack projects that works with folders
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H
#include "AssetConverterLib_CPackBuildFolderSourceResolver.h"
#define ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#include "AssetConverterLib_CPackBuildKeyRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#include "AssetConverterLib_CPackBuildReferenceIndex.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#include "AssetConverterLib_CPackProjectStorage.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "AssetConverterLib_CPackProjectFolderHost.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const DefaultOutputFolder = "build";
static const char* const DefaultCacheFolder = ".packcache";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectFolderHost::CPackProjectFolderHost( void )
    : m_projectFolders()
    , m_outputFolder()
    , m_cacheFolder()
    , m_publishFolder()
    , m_sourceResolver()
    , m_folderResolver()
    , m_keySource()
    , m_releaseKeysAllowed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectFolderHost::~CPackProjectFolderHost()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectFolderHost::IsBelow( const CORE::CString::StringVector& vfsFolders, const CORE::CString& vfsPath, CORE::CString& normalised )
{GUCEF_TRACE;

    if ( vfsPath.HasChar( ':', true ) >= 0 || !CPackBuildReferenceIndex::NormalisePath( CVfsPaths::Normalize( vfsPath ), normalised ) )
        return false;
    CORE::CString relative;
    for ( size_t f=0; f<vfsFolders.size(); ++f )
        if ( CVfsPaths::MakeRelative( CVfsPaths::Normalize( vfsFolders[ f ] ), normalised, relative ) && !relative.IsNULLOrEmpty() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectFolderHost::FindProject( const CORE::CString::StringVector& vfsFolders, const CORE::CString& project, CORE::CString& vfsPath, CORE::CString& reason )
{GUCEF_TRACE;

    vfsPath.Clear();
    reason.Clear();
    if ( vfsFolders.empty() )
    {
        reason = "There is no folder for pack projects: a setting of the host names them";
        return false;
    }
    const CORE::CString ending = "." + CPackProject::FileExtension;
    CORE::CString file = CVfsPaths::Normalize( project );
    if ( file.IsNULLOrEmpty() )
    {
        reason = "The project has no name";
        return false;
    }
    if ( !file.EndsWith( ending ) )
        file += ending;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString newPath;
    CORE::CString path;
    if ( IsBelow( vfsFolders, file, path ) )
    {
        if ( vfs.FileExists( path ) )
        {
            vfsPath = path;
            return true;
        }
        newPath = path;
    }
    bool isInside = !newPath.IsNULLOrEmpty();
    for ( size_t f=0; f<vfsFolders.size(); ++f )
    {
        // a path that leaves the folder is not taken for another one
        CORE::CString relative;
        if ( file.HasChar( ':', true ) >= 0 || !CPackBuildReferenceIndex::NormalisePath( file, relative ) )
            break;
        path = CVfsPaths::Join( CVfsPaths::Normalize( vfsFolders[ f ] ), relative );
        isInside = true;
        if ( vfs.FileExists( path ) )
        {
            vfsPath = path;
            return true;
        }
        if ( newPath.IsNULLOrEmpty() )
            newPath = path;
    }
    if ( !isInside )
    {
        reason = "The path \"" + project + "\" is not below a folder for pack projects";
        return false;
    }

    // a name without a folder
    CORE::CString found;
    for ( size_t f=0; f<vfsFolders.size() && file.HasChar( '/', true ) < 0; ++f )
    {
        VFS::CVFS::TStringVector files;
        vfs.GetFileList( files, vfsFolders[ f ], true, true, "*" + ending );
        for ( size_t i=0; i<files.size(); ++i )
        {
            const CORE::CString candidate = CVfsPaths::Normalize( files[ i ] );
            if ( CVfsPaths::NameOf( candidate ) != file || candidate == found )
                continue;
            if ( !found.IsNULLOrEmpty() )
            {
                reason = "There are several projects with the name \"" + project + "\": " + found + " and " + candidate;
                return false;
            }
            found = candidate;
        }
    }
    vfsPath = !found.IsNULLOrEmpty() ? found : newPath;
    return true;
}

/*-------------------------------------------------------------------------*/

TIPackBuildSourceResolverPtr
CPackProjectFolderHost::MakeFolderResolver( const CPackProject& project, const CORE::CString& projectVfsPath, const CORE::CString::StringVector& vfsFolders )
{GUCEF_TRACE;

    CPackBuildFolderSourceResolver* resolver = GUCEF_NEW CPackBuildFolderSourceResolver();
    TIPackBuildSourceResolverPtr result( resolver );
    for ( size_t m=0; m<project.GetMounts().size(); ++m )
    {
        const CPackProjectMount& mount = project.GetMounts()[ m ];
        if ( PACKMOUNTKIND_FOLDER != mount.GetKind() )
            continue;
        const CORE::CString folder = CVfsPaths::Join( CVfsPaths::FolderOf( projectVfsPath ), CVfsPaths::Normalize( mount.GetPath() ) );
        CORE::CString normalised;
        const bool isProjectFolder = vfsFolders.end() != std::find( vfsFolders.begin(), vfsFolders.end(), folder );
        if ( isProjectFolder )
            normalised = folder;
        if ( isProjectFolder || IsBelow( vfsFolders, folder, normalised ) )
            resolver->AddRoot( mount, normalised );
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectFolderHost: The folder of the mount \"" << mount.GetName() << "\" is not below a folder for pack projects, so its files cannot be used" );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectFolderHost::AddProjectFolder( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    m_projectFolders.push_back( vfsFolder );
}

/*-------------------------------------------------------------------------*/

void
CPackProjectFolderHost::SetOutputFolder( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    m_outputFolder = vfsFolder;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectFolderHost::SetCacheFolder( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    m_cacheFolder = vfsFolder;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectFolderHost::SetPublishFolder( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    m_publishFolder = vfsFolder;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectFolderHost::SetSourceResolver( const TIPackBuildSourceResolverPtr& resolver )
{GUCEF_TRACE;

    m_sourceResolver = resolver;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectFolderHost::SetKeySource( const TIPackBuildKeySourcePtr& keySource )
{GUCEF_TRACE;

    m_keySource = keySource;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectFolderHost::SetReleaseKeysAllowed( bool allowed )
{GUCEF_TRACE;

    m_releaseKeysAllowed = allowed;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectFolderHost::ResolveProjectPath( const CORE::CString& project, CORE::CString& vfsPath, CORE::CString& reason )
{GUCEF_TRACE;

    return FindProject( m_projectFolders, project, vfsPath, reason );
}

/*-------------------------------------------------------------------------*/

void
CPackProjectFolderHost::GetProjectFolders( CORE::CString::StringVector& vfsFolders ) const
{GUCEF_TRACE;

    vfsFolders = m_projectFolders;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectFolderHost::GetOutputFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason )
{GUCEF_TRACE;

    vfsFolder = !m_outputFolder.IsNULLOrEmpty() ? m_outputFolder : CVfsPaths::Join( CVfsPaths::FolderOf( projectVfsPath ), DefaultOutputFolder );
    reason.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectFolderHost::GetCacheFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder )
{GUCEF_TRACE;

    vfsFolder = !m_cacheFolder.IsNULLOrEmpty() ? m_cacheFolder : CVfsPaths::Join( CVfsPaths::FolderOf( projectVfsPath ), DefaultCacheFolder );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectFolderHost::GetPublishFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason )
{GUCEF_TRACE;

    if ( m_publishFolder.IsNULLOrEmpty() )
        return CIPackProjectHost::GetPublishFolder( projectVfsPath, vfsFolder, reason );
    vfsFolder = m_publishFolder;
    return true;
}

/*-------------------------------------------------------------------------*/

CIPackBuildSourceResolver*
CPackProjectFolderHost::GetSourceResolver( const CPackProject& project, const CORE::CString& projectVfsPath )
{GUCEF_TRACE;

    if ( !m_sourceResolver.IsNULL() )
        return m_sourceResolver.GetPointerAlways();
    m_folderResolver = MakeFolderResolver( project, projectVfsPath, m_projectFolders );
    return m_folderResolver.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

CIPackBuildKeySource*
CPackProjectFolderHost::GetKeySource( void )
{GUCEF_TRACE;

    return m_keySource.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectFolderHost::MayUseKey( const CORE::CString& name, bool isDevelopment ) const
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || m_releaseKeysAllowed )
        return m_releaseKeysAllowed && !name.IsNULLOrEmpty();
    CPackBuildKeyRequest request;
    request.SetName( name );
    TIPackBuildKeySourcePtr keySource( m_keySource );
    return isDevelopment && !keySource.IsNULL() && keySource->IsDevelopmentKey( request );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectFolderHost::LoadProject( const CORE::CString& vfsPath, CPackProject& project, CORE::CString& revision, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    return CPackProjectStorage::Load( vfsPath, project, revision, problems );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectFolderHost::StoreProject( const CORE::CString& vfsPath, const CPackProject& project, const CORE::CString& expectedRevision, const CORE::CString& author, const CORE::CString& description, CORE::CString& revision, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    if ( expectedRevision.IsNULLOrEmpty() )
        VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( CVfsPaths::FolderOf( vfsPath ) );
    return CPackProjectStorage::Save( vfsPath, project, expectedRevision, revision, problems );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
