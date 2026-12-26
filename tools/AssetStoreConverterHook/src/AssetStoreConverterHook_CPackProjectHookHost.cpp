/*
 *  AssetStoreConverterHook: the host of the operations on pack projects for the asset store service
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

#include <algorithm>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTMOUNT_H
#include "AssetConverterLib_CPackProjectMount.h"
#define ASSETCONVERTERLIB_CPACKPROJECTMOUNT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTMOUNT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#include "AssetConverterLib_CPackProjectStorage.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H
#include "AssetConverterLib_CPackProjectFolderHost.h"
#define ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#include "AssetConverterLib_CPackProjectOperationResult.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFILEKEYSOURCE_H
#include "AssetConverterLib_CPackBuildFileKeySource.h"
#define ASSETCONVERTERLIB_CPACKBUILDFILEKEYSOURCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFILEKEYSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#include "AssetConverterLib_CPackBuildKeyRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCERESOLVERCHAIN_H
#include "AssetConverterLib_CPackBuildSourceResolverChain.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCERESOLVERCHAIN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCERESOLVERCHAIN_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#include "gucefASSETSTORE_CAssetToolRoot.h"
#define GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLROOT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#include "gucefASSETSTORE_CAssetRootedPath.h"
#define GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#endif /* GUCEF_ASSETSTORE_CASSETROOTEDPATH_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H
#include "AssetStoreConverterHook_CStorePackConnection.h"
#define ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H
#endif /* ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CSTOREPACKSOURCERESOLVER_H
#include "AssetStoreConverterHook_CStorePackSourceResolver.h"
#define ASSETSTORECONVERTERHOOK_CSTOREPACKSOURCERESOLVER_H
#endif /* ASSETSTORECONVERTERHOOK_CSTOREPACKSOURCERESOLVER_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKOPERATIONS_H
#include "AssetStoreConverterHook_CPackProjectHookOperations.h"
#define ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKOPERATIONS_H
#endif /* ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKOPERATIONS_H ? */

#include "AssetStoreConverterHook_CPackProjectHookHost.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackProjectHookHost::ProjectRootKinds = "manifests|work";

/*-------------------------------------------------------------------------*/

/** "<folder in its root>/<name>" of a project, so that projects with one name in several folders keep apart */
static CORE::CString
ProjectFolderName( const ASSETSTORE::TAssetToolRootVector& roots, const CORE::CString& projectVfsPath )
{GUCEF_TRACE;

    CORE::CString relative;
    const ASSETSTORE::CAssetToolRoot* root = ASSETSTORE::CAssetToolRoot::FindHolder( roots, projectVfsPath, CPackProjectHookHost::ProjectRootKinds, relative );
    const CORE::CString stem = ASSETCONVERTER::CVfsPaths::StemOf( projectVfsPath );
    if ( GUCEF_NULL == root )
        return stem;
    return ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::Join( root->id, ASSETCONVERTER::CVfsPaths::FolderOf( relative ) ), stem );
}

/*-------------------------------------------------------------------------*/

CPackProjectHookHost::CPackProjectHookHost( ASSETSTORE::CIAssetStoreService* service, const CPipelineOperationSettings& settings, CPackProjectHookOperations* operations )
    : ASSETCONVERTER::CIPackProjectHost()
    , m_service( service )
    , m_settings( settings )
    , m_operations( operations )
    , m_sourceResolver()
    , m_keySource()
    , m_isMachine( false )
    , m_isForLearning( false )
{GUCEF_TRACE;

    ASSETCONVERTER::CPackBuildFileKeySource* files = GUCEF_NEW ASSETCONVERTER::CPackBuildFileKeySource();
    m_keySource = ASSETCONVERTER::TIPackBuildKeySourcePtr( files );
    if ( !settings.packKeyFolder.IsNULLOrEmpty() )
        files->SetKeyFolder( CORE::RelativePath( settings.packKeyFolder ) );
    for ( CORE::CString::StringMap::const_iterator k = settings.packKeyFiles.begin(); k != settings.packKeyFiles.end(); ++k )
        files->AddKeyFile( (*k).first, CORE::RelativePath( (*k).second ) );
}

/*-------------------------------------------------------------------------*/

CPackProjectHookHost::~CPackProjectHookHost()
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

void
CPackProjectHookHost::SetCaller( bool isMachine, bool isForLearning )
{GUCEF_TRACE;

    m_isMachine = isMachine;
    m_isForLearning = isForLearning;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectHookHost::MayWrite( const CORE::CString& vfsPath ) const
{GUCEF_TRACE;

    CORE::CString relative;
    const ASSETSTORE::CAssetToolRoot* root = ASSETSTORE::CAssetToolRoot::FindHolder( m_settings.roots, vfsPath, ProjectRootKinds, relative );
    return GUCEF_NULL != root && root->AllowsWrites();
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectHookHost::ResolveProjectPath( const CORE::CString& project, CORE::CString& vfsPath, CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CString::StringVector folders;
    GetProjectFolders( folders );
    if ( !ASSETCONVERTER::CPackProjectFolderHost::FindProject( folders, project, vfsPath, reason ) )
        return false;
    if ( ASSETCONVERTER::CVfsPaths::Normalize( project ) != vfsPath )
    {
        // two roots can have a project of the same name below them: only the whole path says which one
        reason = "The project \"" + project + "\" is not named with its root";
        return false;
    }
    CORE::CString relative;
    const ASSETSTORE::CAssetToolRoot* root = ASSETSTORE::CAssetToolRoot::FindHolder( m_settings.roots, vfsPath, ProjectRootKinds, relative );
    if ( GUCEF_NULL == root )
    {
        reason = "The project \"" + project + "\" is not in a root for pack projects";
        return false;
    }
    return ASSETSTORE::CAssetRootedPath::IsSafeRelativePath( relative, false, false, reason ) && ASSETSTORE::CAssetRootedPath::IsInsideRootOnDisk( *root, relative, reason );
}

/*-------------------------------------------------------------------------*/

void
CPackProjectHookHost::GetProjectFolders( CORE::CString::StringVector& vfsFolders ) const
{GUCEF_TRACE;

    vfsFolders.clear();
    for ( size_t r=0; r<m_settings.roots.size(); ++r )
    {
        const ASSETSTORE::CAssetToolRoot& root = m_settings.roots[ r ];
        if ( ASSETSTORE::CAssetToolRoot::KindManifests == root.kind || ASSETSTORE::CAssetToolRoot::KindWork == root.kind )
            vfsFolders.push_back( ASSETCONVERTER::CVfsPaths::Normalize( root.vfsPath ) );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectHookHost::GetWorkFolder( const CORE::CString& projectVfsPath, const CORE::CString& setting, const CORE::CString& name, const CORE::CString& rootKind ) const
{GUCEF_TRACE;

    if ( !setting.IsNULLOrEmpty() )
        return ASSETCONVERTER::CVfsPaths::Normalize( setting );
    if ( MayWrite( projectVfsPath ) )
        return ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::FolderOf( projectVfsPath ), name );
    for ( size_t r=0; r<m_settings.roots.size(); ++r )
    {
        const ASSETSTORE::CAssetToolRoot& root = m_settings.roots[ r ];
        if ( rootKind == root.kind && root.AllowsWrites() )
            return ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::Normalize( root.vfsPath ), "packprojects" ),
                                                    ASSETCONVERTER::CVfsPaths::Join( ProjectFolderName( m_settings.roots, projectVfsPath ), name ) );
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectHookHost::GetOutputFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason )
{GUCEF_TRACE;

    vfsFolder = GetWorkFolder( projectVfsPath, m_settings.packOutputVfsFolder, "build", ASSETSTORE::CAssetToolRoot::KindOutput );
    if ( !vfsFolder.IsNULLOrEmpty() )
        return true;
    reason = "There is no folder for the packs: the root of the project is read only, there is no root of the kind \"output\" that can be written, and no setting names a folder";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectHookHost::GetCacheFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder )
{GUCEF_TRACE;

    vfsFolder = GetWorkFolder( projectVfsPath, m_settings.packCacheVfsFolder, ".packcache", ASSETSTORE::CAssetToolRoot::KindOutput );
    return !vfsFolder.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectHookHost::GetPublishFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason )
{GUCEF_TRACE;

    return CStorePackConnection::FindPublishFolder( m_service, m_settings.packPublishFolder, vfsFolder, reason );
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CIPackBuildSourceResolver*
CPackProjectHookHost::GetSourceResolver( const ASSETCONVERTER::CPackProject& project, const CORE::CString& projectVfsPath )
{GUCEF_TRACE;

    CORE::CString::StringVector folders;
    GetProjectFolders( folders );
    ASSETCONVERTER::CPackBuildSourceResolverChain* chain = GUCEF_NEW ASSETCONVERTER::CPackBuildSourceResolverChain();
    m_sourceResolver = ASSETCONVERTER::TIPackBuildSourceResolverPtr( chain );
    const ASSETCONVERTER::TIPackBuildSourceResolverPtr folderResolver = ASSETCONVERTER::CPackProjectFolderHost::MakeFolderResolver( project, projectVfsPath, folders );
    for ( size_t m=0; m<project.GetMounts().size(); ++m )
    {
        const ASSETCONVERTER::CPackProjectMount& mount = project.GetMounts()[ m ];
        if ( ASSETCONVERTER::PACKMOUNTKIND_ASSET_STORE != mount.GetKind() )
        {
            chain->AddResolver( mount.GetName(), folderResolver );
            continue;
        }
        if ( GUCEF_NULL == m_service )
            continue;
        CStorePackSourceResolver* store = GUCEF_NEW CStorePackSourceResolver( *m_service, mount.GetName() );
        store->SetCaller( m_isMachine, m_isForLearning );
        chain->AddResolver( mount.GetName(), ASSETCONVERTER::TIPackBuildSourceResolverPtr( store ) );
    }
    return m_sourceResolver.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CIPackBuildKeySource*
CPackProjectHookHost::GetKeySource( void )
{GUCEF_TRACE;

    return m_keySource.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectHookHost::MayUseKey( const CORE::CString& name, bool isDevelopment ) const
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return false;
    if ( m_settings.packReleaseKeys.end() != std::find( m_settings.packReleaseKeys.begin(), m_settings.packReleaseKeys.end(), name ) )
        return true;
    ASSETCONVERTER::CPackBuildKeyRequest request;
    request.SetName( name );
    ASSETCONVERTER::TIPackBuildKeySourcePtr keySource( m_keySource );
    return isDevelopment && !keySource.IsNULL() && keySource->IsDevelopmentKey( request );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectHookHost::LoadProject( const CORE::CString& vfsPath, ASSETCONVERTER::CPackProject& project, CORE::CString& revision, ASSETCONVERTER::TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_operations )
    {
        bool isOpen = false;
        const bool isLoaded = m_operations->LoadOpenProject( vfsPath, project, revision, problems, isOpen );
        if ( isOpen )
            return isLoaded;
    }
    return ASSETCONVERTER::CPackProjectStorage::Load( vfsPath, project, revision, problems );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectHookHost::StoreProject( const CORE::CString& vfsPath, const ASSETCONVERTER::CPackProject& project, const CORE::CString& expectedRevision, const CORE::CString& author, const CORE::CString& description, CORE::CString& revision, ASSETCONVERTER::TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    if ( !MayWrite( vfsPath ) )
    {
        problems.push_back( ASSETCONVERTER::CPackProjectProblem::Make( ASSETCONVERTER::PACKPROBLEMSEVERITY_ERROR, ASSETCONVERTER::CPackProjectOperationResult::CodeRefused, "The root of the project cannot be written through the tools" ) );
        return false;
    }
    if ( GUCEF_NULL != m_operations )
        return m_operations->StoreProject( vfsPath, project, expectedRevision, author, description, revision, problems );
    return ASSETCONVERTER::CPackProjectStorage::Save( vfsPath, project, expectedRevision, revision, problems );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
