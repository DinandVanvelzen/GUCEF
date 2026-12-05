/*
 *  AssetWorkbenchLib: the folders the asset tools of the workbench may name, upload folders above all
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETSOURCESPANE_H
#include "AssetWorkbenchLib_CAssetSourcesPane.h"
#define ASSETWORKBENCHLIB_CASSETSOURCESPANE_H
#endif /* ASSETWORKBENCHLIB_CASSETSOURCESPANE_H ? */

#include "AssetWorkbenchLib_CWorkbenchToolRoots.h"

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

const CORE::CString CWorkbenchToolRoots::VfsRootPrefix = "agentroots/";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

MT::CTAtomic< UInt32 > g_instances( 0 );

void
AddFolder( CORE::CString::StringVector& folders, const CORE::CString& folder )
{
    // a location of an object store has no folder of the disk
    if ( !folder.IsNULLOrEmpty() && folder.HasSubstr( "://" ) < 0 )
        folders.push_back( folder );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchToolRoots::CWorkbenchToolRoots( void )
    : m_protected()
    , m_roots()
    , m_mounts()
    , m_instance( ++g_instances )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchToolRoots::~CWorkbenchToolRoots()
{GUCEF_TRACE;

    Unmount();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRoots::SetProtectedFolders( const CORE::CString::StringVector& diskFolders )
{GUCEF_TRACE;

    m_protected = diskFolders;
}

/*-------------------------------------------------------------------------*/

const ASSETSTORE::TAssetToolRootVector&
CWorkbenchToolRoots::GetRoots( void ) const
{GUCEF_TRACE;

    return m_roots;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchToolRoots::Resolve( const CORE::CString& diskFolder )
{GUCEF_TRACE;

    CORE::CString resolved;
    if ( !CORE::ResolveRealPath( diskFolder, resolved ) )
        resolved = CORE::RelativePath( diskFolder );
    resolved = resolved.ReplaceChar( '\\', '/' );
    while ( resolved.Length() > 1 && resolved.EndsWith( "/" ) )
        resolved = resolved.CutChars( 1, false );
    return resolved;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolRoots::Overlaps( const CORE::CString& first, const CORE::CString& second )
{GUCEF_TRACE;

    if ( first.IsNULLOrEmpty() || second.IsNULLOrEmpty() )
        return false;
    const CORE::CString a = Resolve( first );
    const CORE::CString b = Resolve( second );
    const CORE::CString aPrefix = a.EndsWith( "/" ) ? a : a + "/";
    const CORE::CString bPrefix = b.EndsWith( "/" ) ? b : b + "/";
    return a == b || 0 == a.HasSubstr( bPrefix, true ) || 0 == b.HasSubstr( aPrefix, true );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolRoots::Mount( const ASSETSTORE::TAssetToolRootVector& roots, CORE::CString& problem )
{GUCEF_TRACE;

    Unmount();
    problem.Clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringSet ids;
    for ( size_t i=0; i<roots.size(); ++i )
    {
        ASSETSTORE::CAssetToolRoot root = roots[ i ];
        if ( root.vfsPath.IsNULLOrEmpty() )
            root.vfsPath = VfsRootPrefix + CORE::UInt32ToString( m_instance ) + "/" + root.id;
        const bool upload = ASSETSTORE::CAssetToolRoot::KindUpload == root.kind;
        CORE::CString why;
        if ( !root.IsValid( why ) )
        {
            // 'why' names the root
        }
        else
        if ( !ids.insert( root.id ).second )
        {
            why = "the root id " + root.id + " is used twice";
        }
        else
        if ( upload && root.diskPath.IsNULLOrEmpty() )
        {
            why = "the upload root " + root.id + " names no folder (diskPath)";
        }
        else
        if ( !root.diskPath.IsNULLOrEmpty() )
        {
            root.diskPath = CORE::RelativePath( root.diskPath );
            if ( !CORE::DirExists( root.diskPath ) && ( upload || !CORE::CreateDirs( root.diskPath ) ) )
                why = "the folder of the root " + root.id + " is not there: " + root.diskPath;
            for ( size_t p=0; upload && why.IsNULLOrEmpty() && p<m_protected.size(); ++p )
                if ( Overlaps( root.diskPath, m_protected[ p ] ) )
                    why = "the upload root " + root.id + " holds or lies in a folder where the workbench keeps store content or credentials: " + m_protected[ p ];
            if ( why.IsNULLOrEmpty() )
            {
                const CORE::CString name = "assetworkbench-toolroot-" + CORE::UInt32ToString( m_instance ) + "-" + root.id;
                const bool writable = root.AllowsWrites() || ASSETSTORE::CAssetToolRoot::KindIntermediate == root.kind ||
                                      ASSETSTORE::CAssetToolRoot::KindOutput == root.kind || ASSETSTORE::CAssetToolRoot::KindWork == root.kind;
                if ( !vfs.AddRoot( root.diskPath, name, writable, false, root.vfsPath ) )
                    why = "the folder of the root " + root.id + " cannot be mounted";
                else
                    m_mounts.push_back( name );
            }
        }
        if ( !why.IsNULLOrEmpty() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchToolRoots: A tool root is left out: " << why );
            problem = problem.IsNULLOrEmpty() ? why : problem + "; " + why;
            continue;
        }
        if ( upload )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchToolRoots: Agents may upload from " << root.diskPath << " as \"" << root.id << "\", licence class " << root.licenceClass );
        }
        m_roots.push_back( root );
    }
    return problem.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRoots::Unmount( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_mounts.size(); ++i )
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_mounts[ i ] );
    m_mounts.clear();
    m_roots.clear();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRoots::GetWorkbenchFolders( CWorkbenchShell& shell, CORE::CString::StringVector& diskFolders )
{GUCEF_TRACE;

    diskFolders.clear();
    AddFolder( diskFolders, shell.GetPackCacheFolder() );
    TWorkbenchChangeSetPtr changes = shell.GetChangeSet();
    if ( !changes.IsNULL() && changes->IsOpen() )
        AddFolder( diskFolders, changes->GetStore().GetDiskFolder() );
    CAssetSourcesPane* sources = shell.GetSources();
    if ( GUCEF_NULL == sources )
        return;
    const CAssetSourcesSettings& settings = sources->GetSettings();
    for ( size_t i=0; i<settings.primaryStore.locations.size(); ++i )
        AddFolder( diskFolders, settings.primaryStore.locations[ i ].fileSystemPath );
    AddFolder( diskFolders, settings.credentialFolder );
    AddFolder( diskFolders, sources->GetRemoteCacheBase() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
