/*
 *  AssetWorkbenchLib: the opening of a folder, an archive or a file of the disk in the workbench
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H
#include "AssetWorkbenchLib_CWorkbenchMaterials.h"
#define ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H ? */

#include "AssetWorkbenchLib_CAssetOpener.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The formats of the archives that are offered in the dialogs, whether or not the plugin of the VFS that reads them is loaded */
const char* const ArchivePatterns[] =
{
    "*.zip", "*.7z", "*.rar", "*.tar", "*.tar.gz", "*.tgz", "*.tar.bz2", "*.tbz2", "*.tar.xz", "*.txz", "*.unitypackage"
};

void
AddExtensionPatterns( EAssetKind kind, CORE::CString::StringVector& patterns )
{
    CORE::CString::StringVector extensions;
    CAssetTypeResolver::GetExtensions( kind, extensions );
    for ( size_t i=0; i<extensions.size(); ++i )
        if ( CAssetTypeResolver::HasViewForExtension( kind, extensions[ i ] ) )
            patterns.push_back( "*." + extensions[ i ] );
}

/** The folder part of a path of the disk, without the '/' at the end; the path itself when it has no folder */
CORE::CString
FolderOfDiskPath( const CORE::CString& path )
{
    const Int32 slash = path.HasChar( '/', false );
    if ( slash < 0 )
        return path;
    return 0 == slash ? CORE::CString( "/" ) : path.SubstrFromRange( 0, (UInt32) slash );
}

CORE::CString
FileNameOfPath( const CORE::CString& path )
{
    const Int32 slash = path.HasChar( '/', false );
    return slash < 0 ? path : path.SubstrFromRange( (UInt32) slash+1, path.Length() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetOpener::SOpenResult::SOpenResult( void )
    : kind( OPENKIND_NONE )
    , diskPath()
    , mountPoint()
    , vfsFolder()
    , vfsAsset()
    , problem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetOpener::CAssetOpener( CAssetMounter& mounter )
    : m_mounter( mounter )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetOpener::~CAssetOpener()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetOpener::EOpenKind
CAssetOpener::Classify( const CORE::CString& diskPath )
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizeDiskPath( diskPath );
    if ( path.IsNULLOrEmpty() )
        return OPENKIND_NONE;
    if ( CORE::DirExists( path ) )
        return OPENKIND_FOLDER;
    if ( !CORE::FileExists( path ) )
        return OPENKIND_NONE;
    if ( !CAssetMounter::GetArchiveType( path ).IsNULLOrEmpty() )
        return OPENKIND_ARCHIVE;
    return CAssetTypeResolver::HasView( path ) ? OPENKIND_FILE : OPENKIND_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CAssetOpener::Open( const CORE::CString& diskPath, SOpenResult& result )
{GUCEF_TRACE;

    result = SOpenResult();
    result.diskPath = CAssetMounter::NormalizeDiskPath( diskPath );
    if ( result.diskPath.IsNULLOrEmpty() )
    {
        result.problem = "There is no place to open";
        return false;
    }
    result.kind = Classify( result.diskPath );

    switch ( result.kind )
    {
        case OPENKIND_FOLDER:
        case OPENKIND_ARCHIVE:
        {
            if ( !m_mounter.MountUnique( result.diskPath, result.mountPoint ) )
            {
                result.problem = result.diskPath + " cannot be mounted";
                result.kind = OPENKIND_NONE;
                return false;
            }
            result.vfsFolder = result.mountPoint;
            return true;
        }
        case OPENKIND_FILE:
        {
            // in a folder that is mounted already, else the folder of the file is mounted
            CORE::CString relative;
            const Int32 mounted = m_mounter.FindMountOfDiskPath( result.diskPath, relative );
            if ( mounted >= 0 )
            {
                result.mountPoint = m_mounter.GetMount( (UInt32) mounted ).mountPoint;
                result.vfsAsset = result.mountPoint + "/" + relative;
                const CORE::CString folder = FolderOfDiskPath( relative );
                result.vfsFolder = relative.Length() == folder.Length() || folder.IsNULLOrEmpty() ? result.mountPoint : result.mountPoint + "/" + folder;
                MountReferenceRoot( result );
                return true;
            }
            // a cooked mesh names its pictures and skeleton from an ancestor folder: that folder is mounted, so that one mount (one resource
            // group) holds all of it, also for the thumbnails of its folder
            const CORE::CString root = ProbeReferenceRoot( result.diskPath );
            if ( !root.IsNULLOrEmpty() && m_mounter.MountUnique( root, result.mountPoint ) )
            {
                const CORE::CString inRoot = result.diskPath.CutChars( root.Length() + 1, true, 0 );
                const CORE::CString folder = FolderOfDiskPath( inRoot );
                result.vfsAsset = result.mountPoint + "/" + inRoot;
                result.vfsFolder = folder.IsNULLOrEmpty() || folder == inRoot ? result.mountPoint : result.mountPoint + "/" + folder;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAssetOpener: The materials of " << result.diskPath << " name their pictures from " << root << ": that folder is mounted for it" );
                return true;
            }
            if ( !m_mounter.MountUnique( FolderOfDiskPath( result.diskPath ), result.mountPoint ) )
            {
                result.problem = "The folder of " + result.diskPath + " cannot be mounted";
                result.kind = OPENKIND_NONE;
                return false;
            }
            result.vfsFolder = result.mountPoint;
            result.vfsAsset = result.mountPoint + "/" + FileNameOfPath( result.diskPath );
            return true;
        }
        default:
        {
            result.problem = CORE::FileExists( result.diskPath ) ?
                result.diskPath + " is not an archive, pack or asset that the workbench has a view for" :
                result.diskPath + " is not there";
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetOpener::FindReferenceRoot( const CORE::CString& diskPath, const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    if ( "mesh" != CAssetTypeResolver::GetExtension( diskPath ).Lowercase() )
        return CORE::CString::Empty;
    // the names of the pictures of the material scripts beside the mesh
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TStringVector scripts;
    vfs.GetFileList( scripts, vfsFolder, false, true, "*.material" );
    GUCEF::set< CORE::CString > names;
    for ( size_t i=0; i<scripts.size(); ++i )
    {
        CORE::CDynamicBuffer buffer;
        if ( !vfs.LoadFile( buffer, scripts[ i ], "rb" ) || 0 == buffer.GetDataSize() )
            continue;
        const char* bytes = static_cast< const char* >( buffer.GetConstBufferPtr() );
        GUCEF::vector< char > text( bytes, bytes + buffer.GetDataSize() );
        text.push_back( '\0' );
        CWorkbenchMaterials::GetScriptTextureNames( CORE::CString( &text[ 0 ], (UInt32) text.size(), true ), names );
    }
    // the nearest ancestor of the folder of the mesh that holds a picture named with a folder in it
    const CORE::CString folder = FolderOfDiskPath( diskPath );
    for ( GUCEF::set< CORE::CString >::const_iterator n = names.begin(); n != names.end(); ++n )
    {
        if ( (*n).HasChar( '/' ) < 0 || CORE::FileExists( CORE::CombinePath( folder, *n ) ) )
            continue;
        CORE::CString ancestor = FolderOfDiskPath( folder );
        for ( UInt32 level=0; level<16 && !ancestor.IsNULLOrEmpty() && ancestor != folder; ++level )
        {
            if ( CORE::FileExists( CORE::CombinePath( ancestor, *n ) ) )
                return ancestor;
            const CORE::CString up = FolderOfDiskPath( ancestor );
            if ( up == ancestor )
                break;
            ancestor = up;
        }
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CAssetOpener::MountReferenceRoot( SOpenResult& result )
{GUCEF_TRACE;

    // the file is in a mount already, whose resource group it keeps: the folder its pictures are named from only has to be in the VFS
    const CORE::CString root = FindReferenceRoot( result.diskPath, result.vfsFolder );
    if ( root.IsNULLOrEmpty() )
        return;
    CORE::CString relative;
    if ( m_mounter.FindMountOfDiskPath( root + "/", relative ) >= 0 )
        return;
    CORE::CString mountPoint;
    if ( m_mounter.MountUnique( root, mountPoint ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAssetOpener: The materials of " << result.diskPath << " name their pictures from " << root << ": that folder is mounted as well" );
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CAssetOpener: " << root << ", the folder the materials of " << result.diskPath << " name their pictures from, cannot be mounted" );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetOpener::ProbeReferenceRoot( const CORE::CString& diskPath )
{GUCEF_TRACE;

    if ( "mesh" != CAssetTypeResolver::GetExtension( diskPath ).Lowercase() )
        return CORE::CString::Empty;
    // the folder of the mesh, mounted for a moment to read its material scripts through the VFS
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = FolderOfDiskPath( diskPath );
    const CORE::CString probeName = "AssetWorkbench/probe";
    const CORE::CString probeMount = "wbprobe";
    if ( !vfs.MountArchive( probeName, folder, VFS::CVFS::FileSystemArchiveTypeName, probeMount, false, false, folder ) )
        return CORE::CString::Empty;
    const CORE::CString root = FindReferenceRoot( diskPath, probeMount );
    vfs.UnmountArchiveByName( probeName );
    return root;
}

/*-------------------------------------------------------------------------*/

void
CAssetOpener::GetArchivePatterns( CORE::CString::StringVector& patterns )
{GUCEF_TRACE;

    for ( size_t i=0; i<sizeof( ArchivePatterns ) / sizeof( ArchivePatterns[ 0 ] ); ++i )
        patterns.push_back( ArchivePatterns[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CAssetOpener::GetModelPatterns( CORE::CString::StringVector& patterns )
{GUCEF_TRACE;

    AddExtensionPatterns( ASSETKIND_MODEL, patterns );
    AddExtensionPatterns( ASSETKIND_SCENE, patterns );
    AddExtensionPatterns( ASSETKIND_SKELETON, patterns );
    AddExtensionPatterns( ASSETKIND_MATERIAL, patterns );
    AddExtensionPatterns( ASSETKIND_PARTICLE, patterns );
}

/*-------------------------------------------------------------------------*/

void
CAssetOpener::GetTexturePatterns( CORE::CString::StringVector& patterns )
{GUCEF_TRACE;

    AddExtensionPatterns( ASSETKIND_IMAGE, patterns );
    AddExtensionPatterns( ASSETKIND_TEXTURE, patterns );
}

/*-------------------------------------------------------------------------*/

void
CAssetOpener::GetSupportedPatterns( CORE::CString::StringVector& patterns )
{GUCEF_TRACE;

    GetModelPatterns( patterns );
    GetTexturePatterns( patterns );
    GetArchivePatterns( patterns );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
