/*
 *  AssetWorkbenchLib: mounting of folders and archives in the VFS and the resource groups of the stage backend over them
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSSUBARCHIVELEASE_H
#include "gucefVFS_CVfsSubArchiveLease.h"
#define GUCEF_VFS_CVFSSUBARCHIVELEASE_H
#endif /* GUCEF_VFS_CVFSSUBARCHIVELEASE_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CNULLSTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchLib_CNullStageResourceLocations.h"
#define ASSETWORKBENCHLIB_CNULLSTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHLIB_CNULLSTAGERESOURCELOCATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#define ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H ? */

#include "AssetWorkbenchLib_CAssetMounter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

// the same root as ASSETSTORE::CPrimaryAssetStoreSettings::DefaultVfsRoot: spelled out here, a static of another library is not ready for the statics of this one
const CORE::CString CAssetMounter::LocalStoreRoot = "local-assetstore/local";
const CORE::CString CAssetMounter::LocalDiskMountRoot = "local-assetstore/local/disk";
const CORE::CString CAssetMounter::RemoteStoreRoot = "remote-assetstore";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxListedFiles = 0xFFFFFFFFU;

/** The folder part of a path, without the file name; empty for a file in the root */
CORE::CString
FolderOf( const CORE::CString& path )
{
    const Int32 slash = path.HasChar( '/', false );
    return slash <= 0 ? CORE::CString::Empty : path.SubstrFromRange( 0, (UInt32) slash );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetMounter::SMount::SMount( void )
    : mountPoint()
    , source()
    , archiveType()
    , archiveName()
    , groupName()
    , groupReady( false )
    , adopted( false )
    , remote( false )
    , storeLocation( false )
    , archiveFolders()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetMounter::CAssetMounter( void )
    : m_mounts()
    , m_locations( GUCEF_NULL )
    , m_otherTargets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetMounter::CAssetMounter( CIStageResourceLocations& locations )
    : m_mounts()
    , m_locations( &locations )
    , m_otherTargets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetMounter::~CAssetMounter()
{GUCEF_TRACE;

    UnmountAll();
}

/*-------------------------------------------------------------------------*/

CIStageResourceLocations&
CAssetMounter::GetResourceLocations( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_locations )
        return *m_locations;

    // the default backend can register after this mounter was made, so it is looked up at every use
    return CWorkbenchGlobal::GetDefaultResourceLocations();
}

/*-------------------------------------------------------------------------*/

void
CAssetMounter::SetResourceLocations( CIStageResourceLocations& locations )
{GUCEF_TRACE;

    m_locations = &locations;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::ParseSpec( const CORE::CString& text, CORE::CString& mountPoint, CORE::CString& source )
{GUCEF_TRACE;

    const Int32 equals = text.HasChar( '=', true );
    if ( equals <= 0 || equals+1 >= (Int32) text.Length() )
        return false;
    mountPoint = NormalizePath( text.SubstrFromRange( 0, (UInt32) equals ) );
    source = text.SubstrFromRange( (UInt32) equals+1, text.Length() );
    return !mountPoint.IsNULLOrEmpty() && !source.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetMounter::NormalizePath( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CString path = vfsPath.ReplaceChar( '\\', '/' );
    while ( path.Length() > 0 && '/' == path[ 0 ] )
        path = path.CutChars( 1, true );
    while ( path.Length() > 0 && '/' == path[ path.Length()-1 ] )
        path = path.CutChars( 1, false );
    return path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetMounter::GetArchiveType( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString extension = CAssetTypeResolver::GetExtension( path );
    if ( extension.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    if ( "gz" == extension && path.Lowercase().HasSubstr( ".tar.gz", false ) >= 0 )
        extension = "tar.gz";

    VFS::CVFS::TAbstractArchiveFactory::TKeySet types;
    VFS::CVfsGlobal::Instance()->GetVfs().GetListOfSupportedArchiveTypes( types );
    VFS::CVFS::TAbstractArchiveFactory::TKeySet::const_iterator i = types.begin();
    while ( i != types.end() )
    {
        if ( (*i) == extension )
            return extension;
        ++i;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::Mount( const CORE::CString& mountPointText, const CORE::CString& source )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString mountPoint = NormalizePath( mountPointText );
    if ( mountPoint.IsNULLOrEmpty() || source.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetMounter: A mount needs a mount point and a source" );
        return false;
    }
    for ( size_t i=0; i<m_mounts.size(); ++i )
    {
        if ( m_mounts[ i ].mountPoint == mountPoint )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetMounter: The mount point " << mountPoint << " is in use" );
            return false;
        }
    }

    SMount mount;
    mount.mountPoint = mountPoint;
    mount.source = source;
    mount.archiveName = "AssetWorkbench/" + mountPoint;
    mount.groupName = "AssetWorkbench/" + mountPoint;

    const CORE::CString nativePath = CORE::RelativePath( source );
    bool mounted = false;
    if ( CORE::DirExists( nativePath ) )
    {
        // a folder: read only, with the path the VFS reads from named so that it is not taken for a VFS path
        mount.archiveType = VFS::CVFS::FileSystemArchiveTypeName;
        mounted = vfs.MountArchive( mount.archiveName, nativePath, mount.archiveType, mountPoint, false, false, nativePath );
    }
    else
    if ( CORE::FileExists( nativePath ) )
    {
        mount.archiveType = GetArchiveType( nativePath );
        if ( mount.archiveType.IsNULLOrEmpty() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetMounter: " << source << " is no archive that the VFS can read (is the plugin of its format loaded?)" );
            return false;
        }
        mounted = vfs.MountArchive( mount.archiveName, nativePath, mount.archiveType, mountPoint, false, false, nativePath );
    }
    else
    {
        // not on the disk: the VFS path of an archive in a mount that was made before
        const CORE::CString vfsPath = NormalizePath( source );
        mount.archiveType = GetArchiveType( vfsPath );
        if ( vfs.FileExists( vfsPath ) && !mount.archiveType.IsNULLOrEmpty() )
        {
            VFS::TBasicVfsResourcePtr resource = vfs.GetFile( vfsPath, "rb", false );
            if ( !resource.IsNULL() )
                mounted = vfs.MountArchive( mount.archiveName, resource, mount.archiveType, mountPoint, false );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetMounter: " << source << " is neither a folder, a file nor an archive in a mount" );
            return false;
        }
    }

    if ( !mounted )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetMounter: " << source << " cannot be mounted at " << mountPoint << " as " << mount.archiveType );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAssetMounter: Mounted " << source << " at " << mountPoint << " as " << mount.archiveType );
    m_mounts.push_back( mount );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetMounter::NormalizeDiskPath( const CORE::CString& diskPath )
{GUCEF_TRACE;

    CORE::CString path = CORE::RelativePath( diskPath ).ReplaceChar( '\\', '/' );
    while ( path.Length() > 1 && '/' == path[ path.Length()-1 ] )
        path = path.CutChars( 1, false );
    return path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetMounter::MakeMountPointName( const CORE::CString& diskPath ) const
{GUCEF_TRACE;

    // the path of the disk as folders: the drive letter without its ':' (or nothing for the '/' of a root), then every folder and the name
    const CORE::CString::StringVector parts = NormalizeDiskPath( diskPath ).ParseElements( '/', false );
    CORE::CString base = LocalDiskMountRoot;
    bool anyPart = false;
    for ( size_t i=0; i<parts.size(); ++i )
    {
        const CORE::CString part = parts[ i ].RemoveChar( ':' );
        if ( part.IsNULLOrEmpty() || "." == part || ".." == part )
            continue;
        base += "/" + part;
        anyPart = true;
    }
    if ( !anyPart )
        base += "/mount";

    // a file and a directory of the same name may both exist in the VFS, so only mounts and directories make a mount point taken
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( UInt32 attempt=1; attempt<100000; ++attempt )
    {
        const CORE::CString candidate = 1 == attempt ? base : base + "_" + CORE::UInt32ToString( attempt );
        bool taken = false;
        for ( size_t m=0; m<m_mounts.size() && !taken; ++m )
            taken = m_mounts[ m ].mountPoint.Equals( candidate, false );
        if ( !taken && !vfs.DirExists( candidate ) )
            return candidate;
    }
    return base;
}

/*-------------------------------------------------------------------------*/

Int32
CAssetMounter::FindMountBySource( const CORE::CString& diskPath ) const
{GUCEF_TRACE;

    const CORE::CString path = NormalizeDiskPath( diskPath );
    for ( size_t i=0; i<m_mounts.size(); ++i )
        if ( !m_mounts[ i ].adopted && NormalizeDiskPath( m_mounts[ i ].source ) == path )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CAssetMounter::FindMountOfDiskPath( const CORE::CString& diskPath, CORE::CString& relativePath ) const
{GUCEF_TRACE;

    const CORE::CString path = NormalizeDiskPath( diskPath );
    Int32 best = -1;
    UInt32 bestLength = 0;
    for ( size_t i=0; i<m_mounts.size(); ++i )
    {
        if ( m_mounts[ i ].adopted || VFS::CVFS::FileSystemArchiveTypeName != m_mounts[ i ].archiveType )
            continue;
        const CORE::CString folder = NormalizeDiskPath( m_mounts[ i ].source );
        if ( !CORE::DirExists( folder ) || path.Length() < folder.Length() || path.SubstrFromRange( 0, folder.Length() ) != folder )
            continue;
        const bool isRoot = folder.Length() > 0 && '/' == folder[ folder.Length()-1 ];
        if ( path.Length() > folder.Length() && !isRoot && '/' != path[ folder.Length() ] )
            continue;
        if ( best < 0 || folder.Length() > bestLength )
        {
            best = (Int32) i;
            bestLength = folder.Length();
            relativePath = path.Length() > folder.Length() ? path.CutChars( isRoot ? folder.Length() : folder.Length()+1, true ) : CORE::CString::Empty;
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::MountUnique( const CORE::CString& diskPath, CORE::CString& mountPoint )
{GUCEF_TRACE;

    const Int32 existing = FindMountBySource( diskPath );
    if ( existing >= 0 )
    {
        mountPoint = m_mounts[ existing ].mountPoint;
        return true;
    }
    const CORE::CString name = MakeMountPointName( diskPath );
    if ( !Mount( name, NormalizeDiskPath( diskPath ) ) )
        return false;
    mountPoint = name;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::Adopt( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString mountPoint = NormalizePath( vfsFolder );
    if ( mountPoint.IsNULLOrEmpty() || !vfs.DirExists( mountPoint ) )
        return false;
    for ( size_t i=0; i<m_mounts.size(); ++i )
        if ( m_mounts[ i ].mountPoint == mountPoint )
            return false;
    SMount mount;
    mount.mountPoint = mountPoint;
    mount.source = mountPoint;
    mount.archiveType = VFS::CVFS::FileSystemArchiveTypeName;
    mount.groupName = "AssetWorkbench/" + mountPoint;
    mount.adopted = true;
    m_mounts.push_back( mount );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAssetMounter: Adopted the mounted folder " << mountPoint );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::AdoptStoreLocation( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    const bool adopted = Adopt( vfsFolder );
    const CORE::CString mountPoint = NormalizePath( vfsFolder );
    for ( size_t i=0; i<m_mounts.size(); ++i )
        if ( m_mounts[ i ].mountPoint == mountPoint && m_mounts[ i ].adopted )
            m_mounts[ i ].storeLocation = true;
    return adopted;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::AdoptRemote( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    // the caller mounted it: a folder of a remote store is not asked whether it exists. The root of a mount exists by construction, but the roots of several
    // locations lie below the one mount of the share, and the thread of the interface cannot wait for the answer for a folder that is not known yet
    const CORE::CString mountPoint = NormalizePath( vfsFolder );
    if ( mountPoint.IsNULLOrEmpty() )
        return false;
    for ( size_t i=0; i<m_mounts.size(); ++i )
    {
        if ( m_mounts[ i ].mountPoint == mountPoint )
        {
            // adopted already: it is marked as remote all the same
            m_mounts[ i ].remote = true;
            m_mounts[ i ].storeLocation = true;
            return false;
        }
    }
    SMount mount;
    mount.mountPoint = mountPoint;
    mount.source = mountPoint;
    mount.archiveType = VFS::CVFS::FileSystemArchiveTypeName;
    mount.groupName = "AssetWorkbench/" + mountPoint;
    mount.adopted = true;
    mount.remote = true;
    mount.storeLocation = true;
    m_mounts.push_back( mount );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAssetMounter: Adopted the mounted folder " << mountPoint << " of a remote store" );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetMounter::AdoptRemotePack( const CORE::CString& packFolder, const CORE::CString::StringVector& folders )
{GUCEF_TRACE;

    const CORE::CString mountPoint = NormalizePath( packFolder );
    if ( mountPoint.IsNULLOrEmpty() )
        return 0;
    bool known = false;
    for ( size_t i=0; i<m_mounts.size(); ++i )
        if ( m_mounts[ i ].mountPoint == mountPoint )
            known = true;
    if ( !known )
    {
        SMount mount;
        mount.mountPoint = mountPoint;
        mount.source = mountPoint;
        mount.archiveType = VFS::CVFS::FileSystemArchiveTypeName;
        mount.groupName = "AssetWorkbench/" + mountPoint;
        mount.adopted = true;
        mount.remote = true;
        m_mounts.push_back( mount );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAssetMounter: Adopted the remote pack folder " << mountPoint << " as a mount of its own" );
    }
    if ( !EnsureResourceGroup( mountPoint ) )
        return 0;
    UInt32 added = 0;
    for ( size_t f=0; f<folders.size(); ++f )
    {
        const CORE::CString folder = NormalizePath( folders[ f ] );
        if ( folder == mountPoint || 0 == folder.HasSubstr( mountPoint + "/", true ) )
            if ( AddResourceLocation( folder ) )
                ++added;
    }

    // and the folders of the pack that hold files that a model names (pictures, material libraries): the lists of the pack are known to the
    // cache by now (the transfer that fetched the files read them), so this does not wait for the service
    VFS::CVFS::TStringVector files;
    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, mountPoint, true, true, CORE::CString::Empty, MaxListedFiles );
    GUCEF::set< CORE::CString > listed;
    for ( size_t i=0; i<files.size(); ++i )
    {
        const CORE::CString file = NormalizePath( files[ i ] );
        const CORE::CString folder = FolderOf( file );
        if ( folder.IsNULLOrEmpty() || folder == mountPoint || 0 != folder.HasSubstr( mountPoint + "/", true ) )
            continue;
        if ( listed.insert( folder ).second && AddResourceLocation( folder ) )
            ++added;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAssetMounter: The remote pack " << mountPoint << " has " << added << " of " << (UInt32) folders.size() << " folders as places of its resource group" );
    return added;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::AddResourceLocation( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    CORE::CString relative;
    const CORE::CString group = GetResourceGroup( NormalizePath( vfsFolder ), relative );
    return AddResourceLocation( vfsFolder, group );
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::AddScopedResourceLocation( const CORE::CString& root, const CORE::CString& scope )
{GUCEF_TRACE;

    const CORE::CString folder = NormalizePath( root );
    const CORE::CString below = ASSETCONVERTER::CVfsPaths::Normalize( scope );
    if ( below.IsNULLOrEmpty() )
        return AddResourceLocation( folder );
    CORE::CString relative;
    const CORE::CString group = GetResourceGroup( NormalizePath( ASSETCONVERTER::CVfsPaths::Join( folder, below ) ), relative );
    if ( group.IsNULLOrEmpty() || folder.IsNULLOrEmpty() )
        return false;
    return GetResourceLocations().AddScopedLocation( group, folder, below );
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::AddResourceLocation( const CORE::CString& vfsFolder, const CORE::CString& group )
{GUCEF_TRACE;

    const CORE::CString folder = NormalizePath( vfsFolder );
    if ( group.IsNULLOrEmpty() || folder.IsNULLOrEmpty() )
        return false;
    return GetResourceLocations().AddLocation( group, folder, true );
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::Forget( const CORE::CString& mountPoint )
{GUCEF_TRACE;

    const CORE::CString name = NormalizePath( mountPoint );
    for ( size_t i=0; i<m_mounts.size(); ++i )
    {
        if ( m_mounts[ i ].mountPoint == name && m_mounts[ i ].adopted )
        {
            DropResourceGroup( m_mounts[ i ] );
            m_mounts.erase( m_mounts.begin() + i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetMounter::MountAll( const CORE::CString::StringVector& specs )
{GUCEF_TRACE;

    UInt32 mounted = 0;
    for ( size_t i=0; i<specs.size(); ++i )
    {
        CORE::CString mountPoint, source;
        if ( !ParseSpec( specs[ i ], mountPoint, source ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetMounter: \"" << specs[ i ] << "\" is no mount, which is <mountPoint>=<folder, archive or VFS path of an archive>" );
            continue;
        }
        if ( Mount( mountPoint, source ) )
            ++mounted;
    }
    return mounted;
}

/*-------------------------------------------------------------------------*/

void
CAssetMounter::DropResourceGroup( SMount& mount )
{GUCEF_TRACE;

    for ( size_t a=0; a<mount.archiveFolders.size(); ++a )
        RemoveGroupEverywhere( MakeGroupName( mount.archiveFolders[ a ] ) );
    mount.archiveFolders.clear();
    if ( !mount.groupReady )
        return;
    mount.groupReady = false;
    RemoveGroupEverywhere( mount.groupName );
}

/*-------------------------------------------------------------------------*/

void
CAssetMounter::RemoveGroupEverywhere( const CORE::CString& groupName )
{GUCEF_TRACE;

    GetResourceLocations().RemoveGroup( groupName );
    for ( CORE::CString::StringSet::const_iterator t=m_otherTargets.begin(); t!=m_otherTargets.end(); ++t )
    {
        CIStageResourceLocations* locations = FindOtherLocations( *t );
        if ( GUCEF_NULL != locations && locations->GroupExists( groupName ) )
            locations->RemoveGroup( groupName );
    }
}

/*-------------------------------------------------------------------------*/

CIStageResourceLocations*
CAssetMounter::FindOtherLocations( const CORE::CString& cookTarget ) const
{GUCEF_TRACE;

    CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
    CIWorkbenchStageBackend* backend = GUCEF_NULL != global ? global->GetStageBackendRegistry().TryGet( cookTarget ) : GUCEF_NULL;
    CIStageResourceLocations* locations = GUCEF_NULL != backend ? &backend->GetResourceLocations() : GUCEF_NULL;
    return locations != &GetResourceLocations() ? locations : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CAssetMounter::UnmountAll( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    while ( !m_mounts.empty() )
    {
        SMount& mount = m_mounts.back();
        DropResourceGroup( mount );
        if ( !mount.adopted )
            vfs.UnmountArchiveByName( mount.archiveName );
        m_mounts.pop_back();
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetMounter::GetMountCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_mounts.size();
}

/*-------------------------------------------------------------------------*/

const CAssetMounter::SMount&
CAssetMounter::GetMount( UInt32 index ) const
{GUCEF_TRACE;

    return m_mounts[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::FindMount( const CORE::CString& vfsPath, SMount& mount, CORE::CString& relativePath ) const
{GUCEF_TRACE;

    const CORE::CString path = NormalizePath( vfsPath );
    // the longest mount point that starts the path, as mount points can be nested
    Int32 best = -1;
    for ( size_t i=0; i<m_mounts.size(); ++i )
    {
        const CORE::CString& mountPoint = m_mounts[ i ].mountPoint;
        if ( path.Length() < mountPoint.Length() || path.SubstrFromRange( 0, mountPoint.Length() ) != mountPoint )
            continue;
        if ( path.Length() > mountPoint.Length() && '/' != path[ mountPoint.Length() ] )
            continue;
        if ( best < 0 || mountPoint.Length() > m_mounts[ best ].mountPoint.Length() )
            best = (Int32) i;
    }
    if ( best < 0 )
        return false;
    mount = m_mounts[ best ];
    relativePath = path.Length() > mount.mountPoint.Length() ? path.CutChars( mount.mountPoint.Length()+1, true ) : CORE::CString::Empty;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::EnsureResourceGroup( const CORE::CString& mountPoint )
{GUCEF_TRACE;

    SMount* mount = GUCEF_NULL;
    for ( size_t i=0; i<m_mounts.size(); ++i )
        if ( m_mounts[ i ].mountPoint == mountPoint )
            mount = &m_mounts[ i ];
    if ( GUCEF_NULL == mount )
        return false;
    if ( mount->groupReady )
        return true;
    if ( !GetResourceLocations().IsAvailable() )
        return false;

    GetResourceLocations().RemoveGroup( mount->groupName );

    // a mount of a remote store service is not listed for its folders: the packs that are opened add theirs (AdoptRemotePack())
    UInt32 folders = 0;
    if ( !AddAssetLocations( GetResourceLocations(), mount->groupName, mount->mountPoint, !mount->remote, folders ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetMounter: The resource group of " << mountPoint << " cannot be made" );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAssetMounter: Resource group " << mount->groupName << " has the mount and " << folders << " folders with assets" );
    mount->groupReady = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::EnsureGroupIn( CIWorkbenchStageBackend& backend, const CORE::CString& groupName )
{GUCEF_TRACE;

    CIStageResourceLocations& locations = backend.GetResourceLocations();
    if ( !locations.IsAvailable() )
        return false;
    if ( locations.GroupExists( groupName ) )
        return true;
    if ( &locations != &GetResourceLocations() )
        m_otherTargets.insert( backend.GetCookTarget() );
    UInt32 folders = 0;
    for ( size_t i=0; i<m_mounts.size(); ++i )
    {
        const SMount& mount = m_mounts[ i ];
        if ( mount.groupName == groupName )
            return AddAssetLocations( locations, groupName, mount.mountPoint, !mount.remote, folders );
        for ( size_t a=0; a<mount.archiveFolders.size(); ++a )
            if ( MakeGroupName( mount.archiveFolders[ a ] ) == groupName )
                return AddAssetLocations( locations, groupName, mount.archiveFolders[ a ], true, folders );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetMounter::MakeGroupName( const CORE::CString& folder )
{GUCEF_TRACE;

    return "AssetWorkbench/" + folder;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::AddAssetLocations( CIStageResourceLocations& locations, const CORE::CString& groupName, const CORE::CString& folder, bool withFolders, UInt32& folderCount )
{GUCEF_TRACE;

    folderCount = 0;

    // the folder as a whole: names relative to it
    if ( !locations.AddLocation( groupName, folder, true ) )
        return false;

    // and the folders with assets, for the names that a model gives the files next to it
    VFS::CVFS::TStringVector files;
    if ( withFolders )
        VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, folder + "/", true, true, CORE::CString::Empty, MaxListedFiles );
    GUCEF::set< CORE::CString > folders;
    for ( size_t i=0; i<files.size(); ++i )
    {
        CORE::CString file = NormalizePath( files[ i ] );
        if ( file.Length() > folder.Length() && file.SubstrFromRange( 0, folder.Length() ) == folder && '/' == file[ folder.Length() ] )
            file = file.CutChars( folder.Length()+1, true );
        const CORE::CString below = FolderOf( file );
        if ( !below.IsNULLOrEmpty() && CAssetTypeResolver::HasView( file ) )
            folders.insert( below );
    }
    for ( GUCEF::set< CORE::CString >::const_iterator f = folders.begin(); f != folders.end(); ++f )
        if ( !locations.AddLocation( groupName, folder + "/" + *f, false ) )
            return false;
    folderCount = (UInt32) folders.size();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::FindArchiveFolder( const SMount& mount, const CORE::CString& relativePath, CORE::CString& archiveFolder, CORE::CString& inside )
{GUCEF_TRACE;

    // what a remote store hands over is read as the files and folders it brings
    if ( mount.remote )
        return false;
    CORE::CString::StringVector passed;
    VFS::CVfsSubArchiveLease::GetArchiveFilesOfPath( relativePath, passed );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    bool found = false;
    for ( size_t a=0; a<passed.size(); ++a )
    {
        // a folder that is only named like an archive file has no state
        const CORE::CString file = mount.mountPoint + "/" + passed[ a ];
        CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
        if ( !vfs.GetSubArchiveState( "/" + file, state ).IsSuccess() || ( CORE::SUBARCHIVESTATE_CAN_OPEN != state && CORE::SUBARCHIVESTATE_OPEN != state ) )
            continue;
        archiveFolder = file;
        inside = relativePath.CutChars( passed[ a ].Length()+1, true );
        found = true;
        // what is inside is only known once it is open
        if ( a+1 < passed.size() && !vfs.DirExists( "/" + file + "/" ) )
            break;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetMounter::EnsureArchiveGroup( const CORE::CString& mountPoint, const CORE::CString& archiveFolder )
{GUCEF_TRACE;

    SMount* mount = GUCEF_NULL;
    for ( size_t i=0; i<m_mounts.size(); ++i )
        if ( m_mounts[ i ].mountPoint == mountPoint )
            mount = &m_mounts[ i ];
    if ( GUCEF_NULL == mount || !GetResourceLocations().IsAvailable() )
        return CORE::CString::Empty;
    const CORE::CString groupName = MakeGroupName( archiveFolder );
    bool known = false;
    for ( size_t a=0; a<mount->archiveFolders.size() && !known; ++a )
        known = mount->archiveFolders[ a ] == archiveFolder;
    if ( known && GetResourceLocations().GroupExists( groupName ) )
        return groupName;
    // opens the archive file; a thread that must not wait is answered no while that is under way, and no group is made of nothing
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().DirExists( "/" + archiveFolder + "/" ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CAssetMounter: The content of " << archiveFolder << " is not there (yet)" );
        return CORE::CString::Empty;
    }
    RemoveGroupEverywhere( groupName );
    InvalidateArchiveListings( archiveFolder );
    if ( !known )
        mount->archiveFolders.push_back( archiveFolder );
    UInt32 folders = 0;
    if ( !AddAssetLocations( GetResourceLocations(), groupName, archiveFolder, true, folders ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetMounter: The resource group of " << archiveFolder << " cannot be made" );
        return CORE::CString::Empty;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAssetMounter: Resource group " << groupName << " has the content of the archive file and " << folders << " folders with assets" );
    return groupName;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetMounter::InvalidateArchiveListings( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    UInt32 told = GetResourceLocations().InvalidateListings( vfsPath );
    for ( CORE::CString::StringSet::const_iterator t=m_otherTargets.begin(); t!=m_otherTargets.end(); ++t )
    {
        CIStageResourceLocations* locations = FindOtherLocations( *t );
        if ( GUCEF_NULL != locations )
            told += locations->InvalidateListings( vfsPath );
    }
    return told;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMounter::InvalidateResourceGroup( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    SMount found;
    CORE::CString relative;
    if ( !FindMount( vfsPath, found, relative ) )
        return false;
    // the group is made again from the listings of its archives: they have to list what is there now
    InvalidateArchiveListings( found.mountPoint );
    for ( size_t i=0; i<m_mounts.size(); ++i )
        if ( m_mounts[ i ].mountPoint == found.mountPoint )
            DropResourceGroup( m_mounts[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetMounter::GetResourceGroup( const CORE::CString& vfsPath, CORE::CString& relativePath )
{GUCEF_TRACE;

    SMount mount;
    if ( !FindMount( vfsPath, mount, relativePath ) )
        return CORE::CString::Empty;
    CORE::CString archiveFolder;
    CORE::CString inside;
    if ( FindArchiveFolder( mount, relativePath, archiveFolder, inside ) )
    {
        const CORE::CString groupName = EnsureArchiveGroup( mount.mountPoint, archiveFolder );
        if ( !groupName.IsNULLOrEmpty() )
            relativePath = inside;
        return groupName;
    }
    if ( !EnsureResourceGroup( mount.mountPoint ) )
        return CORE::CString::Empty;
    return mount.groupName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
