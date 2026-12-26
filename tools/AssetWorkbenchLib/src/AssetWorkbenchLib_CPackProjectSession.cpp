/*
 *  AssetWorkbenchLib: the open pack project of the workbench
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#include "gucefASSETSTORE_CAssetToolRoot.h"
#define GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLROOT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#include "AssetConverterLib_CAssetKindRegistry.h"
#define ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETKINDREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCACHE_H
#include "AssetConverterLib_CPackBuildCache.h"
#define ASSETCONVERTERLIB_CPACKBUILDCACHE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCACHE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFILEKEYSOURCE_H
#include "AssetConverterLib_CPackBuildFileKeySource.h"
#define ASSETCONVERTERLIB_CPACKBUILDFILEKEYSOURCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFILEKEYSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H
#include "AssetConverterLib_CPackBuildFolderSourceResolver.h"
#define ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDKEYCHAIN_H
#include "AssetConverterLib_CPackBuildKeyChain.h"
#define ASSETCONVERTERLIB_CPACKBUILDKEYCHAIN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDKEYCHAIN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANNER_H
#include "AssetConverterLib_CPackBuildPlanner.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANNER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANNER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H
#include "AssetConverterLib_CPackBuildPlanRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCERESOLVERCHAIN_H
#include "AssetConverterLib_CPackBuildSourceResolverChain.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCERESOLVERCHAIN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCERESOLVERCHAIN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H
#include "AssetConverterLib_CPackProjectFolderHost.h"
#define ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H
#include "AssetConverterLib_CPackProjectOperationRequest.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#include "AssetConverterLib_CPackProjectOperations.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSCRIPT_H
#include "AssetConverterLib_CPackProjectScript.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSCRIPT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSCRIPT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#include "AssetConverterLib_CPackProjectStorage.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H
#include "AssetStoreConverterHook_CStorePackConnection.h"
#define ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H
#endif /* ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CSTOREPACKSOURCERESOLVER_H
#include "AssetStoreConverterHook_CStorePackSourceResolver.h"
#define ASSETSTORECONVERTERHOOK_CSTOREPACKSOURCERESOLVER_H
#endif /* ASSETSTORECONVERTERHOOK_CSTOREPACKSOURCERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#include "AssetWorkbenchLib_CAssetLoadControl.h"
#define ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADCONTROL_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADER_H
#include "AssetWorkbenchLib_CAssetLoader.h"
#define ASSETWORKBENCHLIB_CASSETLOADER_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKCREDENTIALKEYSOURCE_H
#include "AssetWorkbenchLib_CPackCredentialKeySource.h"
#define ASSETWORKBENCHLIB_CPACKCREDENTIALKEYSOURCE_H
#endif /* ASSETWORKBENCHLIB_CPACKCREDENTIALKEYSOURCE_H ? */

#include "AssetWorkbenchLib_CPackProjectSession.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CPackProjectSession::ProjectChangedEvent = "GUCEF::ASSETWORKBENCH::CPackProjectSession::ProjectChangedEvent";
const CORE::CEvent CPackProjectSession::PlanChangedEvent = "GUCEF::ASSETWORKBENCH::CPackProjectSession::PlanChangedEvent";
const CORE::CEvent CPackProjectSession::LookingForChangedEvent = "GUCEF::ASSETWORKBENCH::CPackProjectSession::LookingForChangedEvent";
const CORE::CEvent CPackProjectSession::OperationFinishedEvent = "GUCEF::ASSETWORKBENCH::CPackProjectSession::OperationFinishedEvent";
const CORE::CEvent CPackProjectSession::MessageEvent = "GUCEF::ASSETWORKBENCH::CPackProjectSession::MessageEvent";
const CORE::CEvent CPackProjectSession::BuildChangedEvent = "GUCEF::ASSETWORKBENCH::CPackProjectSession::BuildChangedEvent";
const CORE::CEvent CPackProjectSession::PublishFinishedEvent = "GUCEF::ASSETWORKBENCH::CPackProjectSession::PublishFinishedEvent";
const CORE::CEvent CPackProjectSession::TrayChangedEvent = "GUCEF::ASSETWORKBENCH::CPackProjectSession::TrayChangedEvent";

const CORE::CString CPackProjectSession::ToolRootId = "packproject";
const CORE::CString CPackProjectSession::AuthorUser = "user";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ArchivePrefix = "PackProjectSession/";
const char* const OutputFolderName = "build";
const char* const CacheFolderName = ".packcache";
const char* const ProfileFolderName = "profiles";
const char* const OriginalArea = "original";
const char* const JobKind = "pack";
const size_t MaxHistory = 200;
const size_t MaxScriptSteps = 200;

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** What the history keeps of a state: everything but the items */
void
CopyWithoutItems( const CPackProject& project, CPackProject& copy )
{GUCEF_TRACE;

    copy.SetName( project.GetName() );
    copy.SetTitleId( project.GetTitleId() );
    copy.SetCacheLimitInBytes( project.GetCacheLimitInBytes() );
    copy.SetMounts( project.GetMounts() );
    copy.SetTargets( project.GetTargets() );
    copy.SetPacks( project.GetPacks() );
    copy.SetIndexes( project.GetIndexes() );
    copy.SetSaved( project.GetSaved() );
    copy.SetDiagrams( project.GetDiagrams() );
    copy.SetView( project.GetView() );
    copy.GetLicence() = project.GetLicence();
    copy.SetUnknownMembers( project.GetUnknownMembers() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ToText( const CPackProjectItem& item )
{GUCEF_TRACE;

    CORE::CDataNode node( "item", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    item.Serialize( node, settings );
    return CCanonicalJson::ToJson( node );
}

/*-------------------------------------------------------------------------*/

typedef GUCEF::map< CORE::CString, const CPackProjectItem* > TItemMap;

void
MapItems( const TPackProjectItemVector& items, TItemMap& byId )
{GUCEF_TRACE;

    for ( size_t i=0; i<items.size(); ++i )
        byId[ items[ i ].GetId() ] = &items[ i ];
}

/*-------------------------------------------------------------------------*/

/** A step of the history with only the items that the change touched */
void
MakeEdit( const CPackProject& before, const CPackProject& after, CPackProjectEdit& edit )
{GUCEF_TRACE;

    CopyWithoutItems( before, edit.GetBefore() );
    CopyWithoutItems( after, edit.GetAfter() );
    TItemMap earlier;
    TItemMap later;
    MapItems( before.GetItems(), earlier );
    MapItems( after.GetItems(), later );
    for ( TItemMap::const_iterator b = earlier.begin(); b != earlier.end(); ++b )
    {
        const TItemMap::const_iterator a = later.find( (*b).first );
        if ( a == later.end() )
            edit.GetBefore().GetItems().push_back( *(*b).second );
        else
        if ( ToText( *(*a).second ) != ToText( *(*b).second ) )
        {
            edit.GetBefore().GetItems().push_back( *(*b).second );
            edit.GetAfter().GetItems().push_back( *(*a).second );
        }
    }
    for ( TItemMap::const_iterator a = later.begin(); a != later.end(); ++a )
        if ( earlier.end() == earlier.find( (*a).first ) )
            edit.GetAfter().GetItems().push_back( *(*a).second );
}

/*-------------------------------------------------------------------------*/

/** For std::sort: the order that the document is written in */
bool
IsBefore( const CPackProjectItem& first, const CPackProjectItem& second )
{GUCEF_TRACE;

    return first.GetId() < second.GetId();
}

/*-------------------------------------------------------------------------*/

/** From the state 'from' of a step of the history to its state 'to' */
void
ApplyEdit( const CPackProject& from, const CPackProject& to, CPackProject& project )
{GUCEF_TRACE;

    CopyWithoutItems( to, project );
    TItemMap wanted;
    MapItems( to.GetItems(), wanted );
    CORE::CString::StringSet leaving;
    for ( size_t i=0; i<from.GetItems().size(); ++i )
        if ( wanted.end() == wanted.find( from.GetItems()[ i ].GetId() ) )
            leaving.insert( from.GetItems()[ i ].GetId() );
    size_t kept = 0;
    for ( size_t i=0; i<project.GetItems().size(); ++i )
    {
        if ( leaving.end() != leaving.find( project.GetItems()[ i ].GetId() ) )
            continue;
        const TItemMap::iterator w = wanted.find( project.GetItems()[ i ].GetId() );
        if ( w != wanted.end() )
        {
            project.GetItems()[ kept ] = *(*w).second;
            wanted.erase( w );
        }
        else
        if ( kept != i )
            project.GetItems()[ kept ] = project.GetItems()[ i ];
        ++kept;
    }
    project.GetItems().resize( kept );
    if ( wanted.empty() )
        return;
    for ( TItemMap::const_iterator w = wanted.begin(); w != wanted.end(); ++w )
        project.GetItems().push_back( *(*w).second );
    std::sort( project.GetItems().begin(), project.GetItems().end(), IsBefore );
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeAssetKey( const CORE::CString& mount, const CORE::CString& path )
{GUCEF_TRACE;

    return mount + ":" + path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
DescribeEdit( const CPackProjectEdit& edit )
{GUCEF_TRACE;

    return edit.GetAuthor().IsNULLOrEmpty() ? edit.GetDescription() : edit.GetDescription() + " (" + edit.GetAuthor() + ")";
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeUniqueName( const CORE::CString& wanted, const CORE::CString::StringSet& taken )
{GUCEF_TRACE;

    CORE::CString name = wanted;
    for ( UInt32 n=2; taken.end() != taken.find( name ); ++n )
        name = wanted + "-" + CORE::UInt32ToString( n );
    return name;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The host of one operation or plan. It has copies of what the session knows, so it can be used by another thread while the
 *  session goes on; the document itself comes from the session, which guards it.
 */
class CPackProjectSession::CCallHost : public CIPackProjectHost
{
    public:

    void SetSession( CPackProjectSession* value ) { m_session = value; }

    const CORE::CString& GetProjectPath( void ) const { return m_projectPath; }
    void SetProjectPath( const CORE::CString& value ) { m_projectPath = value; }

    const CORE::CString& GetProjectFolder( void ) const { return m_projectFolder; }
    void SetProjectFolder( const CORE::CString& value ) { m_projectFolder = value; }

    void SetSourceFolders( const CORE::CString::StringMap& value ) { m_sourceFolders = value; }

    void SetService( const ASSETSTORE::TAssetStoreServicePtr& value ) { m_service = value; }

    void SetRemoteFiles( const ASSETSTORE::CIRemoteFileSource* value ) { m_remoteFiles = value; }

    void SetPublishFolder( const CORE::CString& value ) { m_publishFolder = value; }

    void SetSharedKeySource( const TIPackBuildKeySourcePtr& value ) { m_keySource = value; }

    const TIPackBuildSourceResolverPtr& GetResolver( void ) const { return m_resolver; }

    CCallHost( void )
        : CIPackProjectHost()
        , m_session( GUCEF_NULL )
        , m_projectPath()
        , m_projectFolder()
        , m_sourceFolders()
        , m_service()
        , m_remoteFiles( GUCEF_NULL )
        , m_publishFolder()
        , m_publishReceiver()
        , m_keySource()
        , m_resolver()
    {GUCEF_TRACE;

    }

    virtual ~CCallHost() GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; }

    virtual bool ResolveProjectPath( const CORE::CString& project, CORE::CString& vfsPath, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( !m_projectPath.IsNULLOrEmpty() && ( project.IsNULLOrEmpty() || CVfsPaths::Normalize( project ) == m_projectPath ) )
        {
            vfsPath = m_projectPath;
            return true;
        }
        CORE::CString::StringVector folders;
        GetProjectFolders( folders );
        return CPackProjectFolderHost::FindProject( folders, project, vfsPath, reason );
    }

    virtual void GetProjectFolders( CORE::CString::StringVector& vfsFolders ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        vfsFolders.clear();
        if ( !m_projectFolder.IsNULLOrEmpty() )
            vfsFolders.push_back( m_projectFolder );
    }

    virtual bool GetOutputFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        vfsFolder = CVfsPaths::Join( CVfsPaths::FolderOf( projectVfsPath ), OutputFolderName );
        return true;
    }

    virtual bool GetCacheFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        vfsFolder = CVfsPaths::Join( CVfsPaths::FolderOf( projectVfsPath ), CacheFolderName );
        return true;
    }

    virtual bool GetPublishFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return ASSETSTORECONVERTER::CStorePackConnection::FindPublishFolder( m_service.GetPointerAlways(), m_publishFolder, vfsFolder, reason );
    }

    virtual CIPackPublishReceiver* GetPublishReceiver( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_publishReceiver.For( m_service.GetPointerAlways(), m_publishFolder );
    }

    virtual CIPackBuildSourceResolver* GetSourceResolver( const CPackProject& project, const CORE::CString& projectVfsPath ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CPackBuildSourceResolverChain* chain = GUCEF_NEW CPackBuildSourceResolverChain();
        m_resolver = TIPackBuildSourceResolverPtr( chain );
        CPackBuildFolderSourceResolver* folders = GUCEF_NEW CPackBuildFolderSourceResolver();
        const TIPackBuildSourceResolverPtr folderResolver( folders );
        for ( size_t m=0; m<project.GetMounts().size(); ++m )
        {
            const CPackProjectMount& mount = project.GetMounts()[ m ];
            if ( PACKMOUNTKIND_FOLDER == mount.GetKind() )
            {
                const CORE::CString::StringMap::const_iterator f = m_sourceFolders.find( mount.GetName() );
                if ( f == m_sourceFolders.end() )
                    continue;
                folders->AddRoot( mount, (*f).second );
                chain->AddResolver( mount.GetName(), folderResolver );
            }
            else
            if ( !m_service.IsNULL() )
            {
                ASSETSTORECONVERTER::CStorePackSourceResolver* store = GUCEF_NEW ASSETSTORECONVERTER::CStorePackSourceResolver( *m_service, mount.GetName() );
                store->SetRemoteFiles( m_remoteFiles );
                chain->AddResolver( mount.GetName(), TIPackBuildSourceResolverPtr( store ) );
            }
        }
        return chain;
    }

    virtual CIPackBuildKeySource* GetKeySource( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_keySource.GetPointerAlways();
    }

    /** The person at the workbench decides which keys a build uses: by the choice of the key and by starting the build */
    virtual bool MayUseKey( const CORE::CString& name, bool isDevelopment ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return !name.IsNULLOrEmpty();
    }

    virtual bool LoadProject( const CORE::CString& vfsPath, CPackProject& project, CORE::CString& revision, TPackProjectProblemVector& problems ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const size_t count = problems.size();
        if ( m_session->LoadProject( vfsPath, project, revision, problems ) )
            return true;
        return count == problems.size() && CPackProjectStorage::Load( vfsPath, project, revision, problems );
    }

    virtual bool StoreProject( const CORE::CString& vfsPath, const CPackProject& project, const CORE::CString& expectedRevision, const CORE::CString& author, const CORE::CString& description, CORE::CString& revision, TPackProjectProblemVector& problems ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const size_t count = problems.size();
        if ( m_session->StoreProject( vfsPath, project, expectedRevision, author, description, revision, problems ) )
            return true;
        return count == problems.size() && CPackProjectStorage::Save( vfsPath, project, expectedRevision, revision, problems );
    }

    private:

    CPackProjectSession* m_session;
    CORE::CString m_projectPath;
    CORE::CString m_projectFolder;
    CORE::CString::StringMap m_sourceFolders;
    ASSETSTORE::TAssetStoreServicePtr m_service;
    const ASSETSTORE::CIRemoteFileSource* m_remoteFiles;
    CORE::CString m_publishFolder;
    ASSETSTORECONVERTER::CStorePackPublishReceiver m_publishReceiver;
    TIPackBuildKeySourcePtr m_keySource;
    TIPackBuildSourceResolverPtr m_resolver;
};

/*-------------------------------------------------------------------------*/

namespace {

/** Cancelling of the loader for the planner */
class CPlanObserver : public CIPackBuildObserver
{
    public:

    explicit CPlanObserver( CAssetLoadControl& control )
        : CIPackBuildObserver()
        , m_control( &control )
    {GUCEF_TRACE;

    }

    virtual bool IsCancelRequested( void ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_control->IsCancelled(); }
    virtual void OnStepStateChanged( const CORE::CString& stepId, EPackBuildStepState state, const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; }
    virtual void OnProgress( UInt32 stepsDone, UInt32 stepsTotal, const CORE::CString& activity ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; }

    private:

    CPlanObserver( const CPlanObserver& src );              /**< not implemented */
    CPlanObserver& operator=( const CPlanObserver& src );   /**< not implemented */

    CAssetLoadControl* m_control;
};

}

/*-------------------------------------------------------------------------*/

/** Plans a copy of the project */
class CPackProjectSession::CPlanJob : public CIAssetLoadJob
{
    public:

    void SetSession( CPackProjectSession* value ) { m_session = value; }

    const CCallHost& GetHost( void ) const { return m_host; }
    CCallHost& GetHost( void ) { return m_host; }

    void SetProject( const CPackProject& value ) { m_project = value; }

    void SetRevision( const CORE::CString& value ) { m_revision = value; }

    CPlanJob( void )
        : CIAssetLoadJob()
        , m_session( GUCEF_NULL )
        , m_host()
        , m_project()
        , m_revision()
        , m_plan()
        , m_profiles()
    {GUCEF_TRACE;

    }

    virtual ~CPlanJob() GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; }

    virtual bool Prepare( CAssetLoadControl& control ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        TPackProjectProblemVector found;
        m_profiles.LoadShipped( found );
        const CORE::CString folder = CVfsPaths::Join( m_host.GetProjectFolder(), ProfileFolderName );
        if ( VFS::CVfsGlobal::Instance()->GetVfs().DirExists( folder ) )
            m_profiles.LoadFolder( folder, found );
        CPackBuildCache cache;
        CORE::CString cacheFolder;
        const bool hasCache = m_host.GetCacheFolder( m_host.GetProjectPath(), cacheFolder ) && cache.Open( cacheFolder, m_project.GetCacheLimitInBytes() );
        CPlanObserver observer( control );
        CPackBuildPlanRequest request;
        request.SetProject( &m_project );
        request.SetProfiles( &m_profiles );
        request.SetResolver( m_host.GetSourceResolver( m_project, m_host.GetProjectPath() ) );
        request.SetCache( hasCache ? &cache : GUCEF_NULL );
        request.SetObserver( &observer );
        request.SetProjectRevision( m_revision );
        request.SetProjectVfsFolder( m_host.GetProjectFolder() );
        CPackBuildPlanner planner;
        planner.Plan( request, m_plan );
        if ( control.IsCancelled() )
            return false;
        m_plan.GetProblems().insert( m_plan.GetProblems().end(), found.begin(), found.end() );
        TPackProjectProblemVector problems;
        CPackBuildPlanner::UpdateProject( m_plan, m_project, problems );
        return true;
    }

    virtual EStepResult Step( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // the stored workflows follow the plan. That is no edit: nobody asked for it, and it comes back with the next plan
        {
            MT::CScopeMutex lock( m_session->m_lock );
            if ( m_session->m_sharedRevision == m_revision && m_session->m_shared.GetItems().size() == m_project.GetItems().size() )
            {
                for ( size_t i=0; i<m_project.GetItems().size(); ++i )
                {
                    m_session->m_shared.GetItems()[ i ].SetWorkflow( m_project.GetItems()[ i ].GetWorkflow() );
                    m_session->m_project.GetItems()[ i ].SetWorkflow( m_project.GetItems()[ i ].GetWorkflow() );
                }
                m_session->m_shared.SetTargets( m_project.GetTargets() );
                m_session->m_project.SetTargets( m_project.GetTargets() );
            }
        }
        m_session->m_plan = m_plan;
        m_session->m_planRevision = m_revision;
        m_session->m_profiles = m_profiles;
        m_session->m_hasPlan = true;
        m_session->m_hasProfiles = true;
        m_session->NotifyObservers( PlanChangedEvent );
        return STEP_DONE;
    }

    virtual void Discard( void ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; }

    private:

    CPackProjectSession* m_session;
    CCallHost m_host;
    CPackProject m_project;
    CORE::CString m_revision;
    CPackBuildPlan m_plan;
    CPlatformProfileRegistry m_profiles;

    private:

    CPlanJob( const CPlanJob& src );              /**< not implemented */
    CPlanJob& operator=( const CPlanJob& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

/** An operation in the background, also a build */
class CPackProjectSession::COperationJob : public CIAssetLoadJob, public CIPackBuildObserver
{
    public:

    void SetSession( CPackProjectSession* value ) { m_session = value; }

    const CCallHost& GetHost( void ) const { return m_host; }
    CCallHost& GetHost( void ) { return m_host; }

    const CPackProjectOperationRequest& GetRequest( void ) const { return m_request; }
    CPackProjectOperationRequest& GetRequest( void ) { return m_request; }

    const CPackProjectOperationResult& GetResult( void ) const { return m_result; }

    void SetIsBuild( bool value ) { m_isBuild = value; }

    COperationJob( void )
        : CIAssetLoadJob()
        , CIPackBuildObserver()
        , m_session( GUCEF_NULL )
        , m_host()
        , m_request()
        , m_result()
        , m_isBuild( false )
        , m_control( GUCEF_NULL )
        , m_lock()
        , m_isCancelled( false )
    {GUCEF_TRACE;

    }

    virtual ~COperationJob() GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; }

    virtual bool ReportsProgress( void ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_isBuild; }

    virtual bool Prepare( CAssetLoadControl& control ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_control = &control;
        m_request.SetObserver( this );
        CPackProjectOperations( m_host ).Run( m_request, m_result );
        m_control = GUCEF_NULL;
        return true;
    }

    virtual EStepResult Step( void ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return STEP_DONE; }

    virtual void Discard( void ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; }

    void Cancel( void )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        m_isCancelled = true;
    }

    virtual bool IsCancelRequested( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        return m_isCancelled || ( GUCEF_NULL != m_control && m_control->IsCancelled() );
    }

    virtual void OnStepStateChanged( const CORE::CString& stepId, EPackBuildStepState state, const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( !m_isBuild )
            return;
        MT::CScopeMutex lock( m_session->m_buildLock );
        CStepState& step = m_session->m_buildSteps[ stepId ];
        step.SetState( state );
        step.SetText( text );
        m_session->m_buildChanged = true;
    }

    virtual void OnProgress( UInt32 stepsDone, UInt32 stepsTotal, const CORE::CString& activity ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( !m_isBuild )
            return;
        {
            MT::CScopeMutex lock( m_session->m_buildLock );
            m_session->m_buildDone = stepsDone;
            m_session->m_buildTotal = stepsTotal;
            m_session->m_buildActivity = activity;
            m_session->m_buildChanged = true;
        }
        if ( GUCEF_NULL != m_control && stepsTotal > 0 )
            m_control->SetProgress( (Float32) stepsDone / (Float32) stepsTotal );
    }

    private:

    CPackProjectSession* m_session;
    CCallHost m_host;
    CPackProjectOperationRequest m_request;
    CPackProjectOperationResult m_result;
    bool m_isBuild;

    private:

    COperationJob( const COperationJob& src );              /**< not implemented */
    COperationJob& operator=( const COperationJob& src );   /**< not implemented */

    CAssetLoadControl* m_control;
    MT::CMutex m_lock;
    bool m_isCancelled;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectSession::CPendingOperation::CPendingOperation( void )
    : m_id( 0 )
    , m_operation()
    , m_arguments( "arguments", GUCEF_DATATYPE_OBJECT )
    , m_author()
    , m_itemId()
    , m_userTrayId()
    , m_purpose( PURPOSE_CALL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectSession::CPackProjectSession( void )
    : CORE::CObservingNotifier()
    , CIPackProjectHost()
    , m_mounter( GUCEF_NULL )
    , m_service()
    , m_remoteFiles( GUCEF_NULL )
    , m_publishFolder()
    , m_publishReceiver()
    , m_credentials( GUCEF_NULL )
    , m_keySource()
    , m_resolver()
    , m_activity( GUCEF_NULL )
    , m_registry( GUCEF_NULL )
    , m_lock()
    , m_shared()
    , m_sharedPath()
    , m_sharedRevision()
    , m_agentName()
    , m_fileRevision()
    , m_revisionNumber( 0 )
    , m_sharedChanged( false )
    , m_undo()
    , m_redo()
    , m_savedDepth( 0 )
    , m_project()
    , m_plan()
    , m_profiles()
    , m_vfsPath()
    , m_diskPath()
    , m_revision()
    , m_planRevision()
    , m_lookingFor()
    , m_mountedArchives()
    , m_sourceFolders()
    , m_sourceDiskFolders()
    , m_assetMarks()
    , m_open( false )
    , m_hasPlan( false )
    , m_hasProfiles( false )
    , m_planRequested( false )
    , m_operationLoader( GUCEF_NULL )
    , m_planLoader( GUCEF_NULL )
    , m_buildLoader( GUCEF_NULL )
    , m_operations()
    , m_operationJob()
    , m_buildJob()
    , m_result()
    , m_buildResult()
    , m_publishResult()
    , m_publishArguments( "arguments", GUCEF_DATATYPE_OBJECT )
    , m_isPublishing( false )
    , m_nextOperationId( 1 )
    , m_buildLock()
    , m_buildSteps()
    , m_buildDone( 0 )
    , m_buildTotal( 0 )
    , m_buildActivity()
    , m_buildChanged( false )
    , m_userTray()
    , m_actions()
{GUCEF_TRACE;

    RegisterEvents();
    CAssetLoader::RegisterEvents();
    SetCredentialStore( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CPackProjectSession::~CPackProjectSession()
{GUCEF_TRACE;

    WaitForTasks();
    UnmountAll();
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::RegisterEvents( void )
{GUCEF_TRACE;

    ProjectChangedEvent.Initialize();
    PlanChangedEvent.Initialize();
    LookingForChangedEvent.Initialize();
    OperationFinishedEvent.Initialize();
    MessageEvent.Initialize();
    BuildChangedEvent.Initialize();
    PublishFinishedEvent.Initialize();
    TrayChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::SetMounter( const CAssetMounter* mounter )
{GUCEF_TRACE;

    m_mounter = mounter;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::SetStore( const ASSETSTORE::TAssetStoreServicePtr& service, const ASSETSTORE::CIRemoteFileSource* remoteFiles )
{GUCEF_TRACE;

    if ( HasStore( service, remoteFiles ) )
        return;
    WaitForTasks();
    m_resolver.Unlink();
    m_service = service;
    m_remoteFiles = remoteFiles;
    if ( m_open )
        RequestPlan();
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::SetPublishFolder( const CORE::CString& diskFolder )
{GUCEF_TRACE;

    m_publishFolder = diskFolder;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::HasStore( const ASSETSTORE::TAssetStoreServicePtr& service, const ASSETSTORE::CIRemoteFileSource* remoteFiles ) const
{GUCEF_TRACE;

    return m_service.GetPointerAlways() == service.GetPointerAlways() && m_remoteFiles == remoteFiles;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::SetCredentialStore( AUTH::ICredentialStore* store )
{GUCEF_TRACE;

    WaitForTasks();
    m_credentials = store;
    CPackBuildKeyChain* chain = GUCEF_NEW CPackBuildKeyChain();
    m_keySource = TIPackBuildKeySourcePtr( chain );
    if ( GUCEF_NULL != store )
        chain->AddSource( TIPackBuildKeySourcePtr( GUCEF_NEW CPackCredentialKeySource( *store ) ) );
    // the files that the environment names, as the command line takes them
    chain->AddSource( TIPackBuildKeySourcePtr( GUCEF_NEW CPackBuildFileKeySource() ) );
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::SetJobServices( GUI::CActivityService* activity, CWorkbenchJobRegistry* registry )
{GUCEF_TRACE;

    m_activity = activity;
    m_registry = registry;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::Shutdown( void )
{GUCEF_TRACE;

    WaitForTasks();
    Close();
    SetCredentialStore( GUCEF_NULL );
    m_service.Unlink();
    m_remoteFiles = GUCEF_NULL;
    m_mounter = GUCEF_NULL;
    m_activity = GUCEF_NULL;
    m_registry = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CAssetLoader&
CPackProjectSession::GetLoader( CAssetLoader*& loader, const char* poolName, const char* jobKind )
{GUCEF_TRACE;

    if ( GUCEF_NULL == loader )
    {
        loader = GUCEF_NEW CAssetLoader( m_activity );
        loader->SetThreadPoolName( poolName );
        loader->SetJobRegistry( m_registry, jobKind );
    }
    return *loader;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::WaitForTasks( void )
{GUCEF_TRACE;

    if ( !m_buildJob.IsNULL() )
        static_cast< COperationJob* >( m_buildJob.GetPointerAlways() )->Cancel();
    if ( !m_operationJob.IsNULL() )
        static_cast< COperationJob* >( m_operationJob.GetPointerAlways() )->Cancel();
    const bool wasBuilding = !m_buildJob.IsNULL();
    // a loader waits for its tasks when it goes
    GUCEF_DELETE m_planLoader;
    m_planLoader = GUCEF_NULL;
    GUCEF_DELETE m_buildLoader;
    m_buildLoader = GUCEF_NULL;
    GUCEF_DELETE m_operationLoader;
    m_operationLoader = GUCEF_NULL;
    m_operationJob.Unlink();
    m_buildJob.Unlink();
    m_operations.clear();
    if ( wasBuilding )
        m_buildResult.SetError( CPackProjectOperationResult::CodeCancelled, "The build was cancelled" );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::MountProjectFolder( const CORE::CString& diskFolder, CORE::CString& mountPoint, CORE::CString& reason )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !CORE::DirExists( diskFolder ) )
    {
        reason = "There is no folder \"" + diskFolder + "\"";
        return false;
    }
    const CORE::CString base = CPackProjectStorage::GetFolderMountPoint( diskFolder );
    mountPoint = base;
    for ( UInt32 n=2; vfs.DirExists( mountPoint ); ++n )
        mountPoint = base + "-" + CORE::UInt32ToString( n );
    if ( vfs.MountArchive( ArchivePrefix + mountPoint, diskFolder, VFS::CVFS::FileSystemArchiveTypeName, mountPoint, true, false, diskFolder ) )
        return true;
    reason = "The folder \"" + diskFolder + "\" cannot be used";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::UnmountAll( void )
{GUCEF_TRACE;

    while ( !m_mountedArchives.empty() )
    {
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_mountedArchives.back() );
        m_mountedArchives.pop_back();
    }
    m_sourceFolders.clear();
    m_sourceDiskFolders.clear();
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::MountSources( void )
{GUCEF_TRACE;

    const CORE::CString vfsFolder = CVfsPaths::FolderOf( m_vfsPath );
    const CORE::CString diskFolder = m_diskPath.IsNULLOrEmpty() ? CORE::CString::Empty : CAssetMounter::NormalizeDiskPath( CORE::StripFilename( m_diskPath ) );
    CORE::CString::StringMap folders;
    CORE::CString::StringMap diskFolders;
    for ( size_t m=0; m<m_project.GetMounts().size(); ++m )
    {
        const CPackProjectMount& mount = m_project.GetMounts()[ m ];
        if ( PACKMOUNTKIND_FOLDER != mount.GetKind() )
            continue;
        const CORE::CString disk = diskFolder.IsNULLOrEmpty() ? CORE::CString::Empty : CAssetMounter::NormalizeDiskPath( CORE::CombinePath( diskFolder, mount.GetPath() ) );
        CORE::CString inside;
        if ( disk.IsNULLOrEmpty() )
        {
            // only what the VFS has below the folder of the project
            const CORE::CString::StringVector roots( 1, vfsFolder );
            CORE::CString normalised;
            const CORE::CString folder = CVfsPaths::Join( vfsFolder, CVfsPaths::Normalize( mount.GetPath() ) );
            if ( folder == vfsFolder || CPackProjectFolderHost::IsBelow( roots, folder, normalised ) )
                folders[ mount.GetName() ] = folder == vfsFolder ? folder : normalised;
            else
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectSession: The folder of the mount \"" << mount.GetName() << "\" is outside of the project folder, whose place on the disk is not known" );
            continue;
        }
        diskFolders[ mount.GetName() ] = disk;
        const CORE::CString::StringMap::const_iterator present = m_sourceDiskFolders.find( mount.GetName() );
        if ( present != m_sourceDiskFolders.end() && (*present).second == disk && m_sourceFolders.end() != m_sourceFolders.find( mount.GetName() ) )
        {
            folders[ mount.GetName() ] = m_sourceFolders[ mount.GetName() ];
            continue;
        }
        if ( disk == diskFolder || CVfsPaths::MakeRelative( diskFolder, disk, inside ) )
        {
            folders[ mount.GetName() ] = disk == diskFolder ? vfsFolder : CVfsPaths::Join( vfsFolder, inside );
            continue;
        }
        const CORE::CString base = CPackProjectStorage::GetSourceMountPoint( vfsFolder, mount.GetName() );
        CORE::CString mountPoint = base;
        for ( UInt32 n=2; VFS::CVfsGlobal::Instance()->GetVfs().DirExists( mountPoint ); ++n )
            mountPoint = base + "-" + CORE::UInt32ToString( n );
        const CORE::CString archive = ArchivePrefix + mountPoint;
        if ( CORE::DirExists( disk ) && VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( archive, disk, VFS::CVFS::FileSystemArchiveTypeName, mountPoint, false, false, disk ) )
        {
            m_mountedArchives.push_back( archive );
            folders[ mount.GetName() ] = mountPoint;
        }
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectSession: The folder \"" << disk << "\" of the mount \"" << mount.GetName() << "\" cannot be used" );
    }
    m_sourceFolders = folders;
    m_sourceDiskFolders = diskFolders;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::CollectAssets( void )
{GUCEF_TRACE;

    m_assetMarks.clear();
    for ( size_t pass=0; pass<2; ++pass )
    {
        const size_t count = 0 == pass ? m_project.GetSaved().size() : m_project.GetItems().size();
        for ( size_t i=0; i<count; ++i )
        {
            const CPackProjectLink& link = 0 == pass ? m_project.GetSaved()[ i ].GetLink() : m_project.GetItems()[ i ].GetLink();
            if ( !link.IsLinked() )
                continue;
            const UInt32 mark = 0 == pass ? ASSETMARK_SAVED : ASSETMARK_LINKED;
            if ( !link.GetPickedPath().IsNULLOrEmpty() )
                m_assetMarks[ MakeAssetKey( link.GetMount(), link.GetPickedPath() ) ] = mark;
            const CORE::CString original = link.GetSourcePack().IsNULLOrEmpty() ? link.GetAssetPath() : CVfsPaths::Join( CVfsPaths::Join( OriginalArea, link.GetSourcePack() ), link.GetAssetPath() );
            m_assetMarks[ MakeAssetKey( link.GetMount(), original ) ] = mark;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::Open( const CORE::CString& vfsPath, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const CORE::CString path = CVfsPaths::Normalize( vfsPath );
    CPackProject project;
    CORE::CString revision;
    if ( !CPackProjectStorage::Load( path, project, revision, problems ) )
        return false;
    // the folders that OpenFile() mounted belong to the project it opens
    const CORE::CString::StringVector archives( m_mountedArchives );
    const CORE::CString diskPath = m_diskPath;
    if ( m_open )
        Close();
    else
    {
        WaitForTasks();
        m_mountedArchives = archives;
        m_diskPath = diskPath;
    }
    {
        MT::CScopeMutex lock( m_lock );
        m_shared = project;
        m_sharedPath = path;
        m_sharedRevision = revision;
        m_fileRevision = revision;
        m_sharedChanged = false;
        m_undo.clear();
        m_redo.clear();
        m_savedDepth = 0;
    }
    m_project = project;
    m_vfsPath = path;
    m_revision = revision;
    if ( m_diskPath.IsNULLOrEmpty() )
    {
        bool isStore = false;
        m_diskPath = GetDiskPath( path, isStore );
    }
    m_open = true;
    m_actions.clear();
    MountSources();
    CollectAssets();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackProjectSession: Opened " << path << " with " << (UInt64) project.GetItems().size() << " items" );
    NotifyObservers( ProjectChangedEvent );
    RequestPlan();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::OpenFile( const CORE::CString& diskPath, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const CORE::CString path = CPackProjectStorage::GetFullDiskPath( diskPath );
    CORE::CString mountPoint;
    CORE::CString reason;
    if ( !CORE::FileExists( path ) )
        reason = "There is no file \"" + path + "\"";
    if ( !reason.IsNULLOrEmpty() || !MountProjectFolder( CORE::StripFilename( path ), mountPoint, reason ) )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeUnreadable, reason ) );
        return false;
    }
    CORE::CString vfsPath = CVfsPaths::Join( mountPoint, CORE::ExtractFilename( path ) );
    // a project that cannot be read leaves the open one as it is
    CPackProject project;
    CORE::CString revision;
    if ( !CPackProjectStorage::Load( vfsPath, project, revision, problems ) )
    {
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( ArchivePrefix + mountPoint );
        return false;
    }
    Close();
    // the place of the project that was open is free: a folder has the same place each time, as the paths are a part of the keys of conversions
    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( ArchivePrefix + mountPoint );
    if ( !MountProjectFolder( CORE::StripFilename( path ), mountPoint, reason ) )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeUnreadable, reason ) );
        return false;
    }
    vfsPath = CVfsPaths::Join( mountPoint, CORE::ExtractFilename( path ) );
    m_mountedArchives.push_back( ArchivePrefix + mountPoint );
    m_diskPath = path;
    if ( Open( vfsPath, problems ) )
        return true;
    UnmountAll();
    m_diskPath.Clear();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::CreateFile( const CORE::CString& diskPath, const CORE::CString& name, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const CORE::CString ending = "." + CPackProject::FileExtension;
    CORE::CString path = CAssetMounter::NormalizeDiskPath( diskPath );
    if ( !path.EndsWith( ending ) )
        path += ending;
    CORE::CString mountPoint;
    CORE::CString reason;
    if ( CORE::FileExists( path ) )
        reason = "There is a file \"" + path + "\" already";
    if ( !reason.IsNULLOrEmpty() || !MountProjectFolder( CORE::StripFilename( path ), mountPoint, reason ) )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeOutput, reason ) );
        return false;
    }
    CCallHost host;
    host.SetSession( this );
    host.SetProjectPath( CVfsPaths::Join( mountPoint, CORE::ExtractFilename( path ) ) );
    host.SetProjectFolder( mountPoint );
    CPackProjectOperationRequest request;
    request.SetOperation( CPackProjectOperations::Create );
    request.SetArguments( CORE::CDataNode( "arguments", GUCEF_DATATYPE_OBJECT ) );
    request.GetArguments().SetAttribute( "project", host.GetProjectPath() );
    request.GetArguments().SetAttribute( "name", name.IsNULLOrEmpty() ? CORE::ExtractFilename( path ).SubstrToSubstr( ending ) : name );
    request.GetArguments().SetAttribute( "apply", true );
    request.SetAuthor( AuthorUser );
    request.SetMayWrite( true );
    CPackProjectOperationResult result;
    const bool isMade = CPackProjectOperations( host ).Run( request, result );
    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( ArchivePrefix + mountPoint );
    if ( isMade )
        return OpenFile( path, problems );
    if ( result.GetProblems().empty() )
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, result.GetCode(), result.GetMessage() ) );
    else
        problems.insert( problems.end(), result.GetProblems().begin(), result.GetProblems().end() );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::Save( TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    if ( !m_open )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeOutput, "No pack project is open" ) );
        return false;
    }
    Synchronise();
    {
        MT::CScopeMutex lock( m_lock );
        CORE::CString revision;
        if ( !CPackProjectStorage::Save( m_sharedPath, m_shared, m_fileRevision, revision, problems ) )
            return false;
        const bool isPlanned = m_planRevision == m_sharedRevision;
        m_fileRevision = revision;
        m_sharedRevision = revision;
        m_revision = revision;
        if ( isPlanned )
            m_planRevision = revision;
        m_savedDepth = (Int32) m_undo.size();
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackProjectSession: Saved " << m_vfsPath );
    NotifyObservers( ProjectChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::Close( void )
{GUCEF_TRACE;

    const bool wasOpen = m_open;
    WaitForTasks();
    {
        MT::CScopeMutex lock( m_lock );
        m_shared.Clear();
        m_sharedPath.Clear();
        m_sharedRevision.Clear();
        m_fileRevision.Clear();
        m_sharedChanged = false;
        m_undo.clear();
        m_redo.clear();
        m_savedDepth = 0;
    }
    m_resolver.Unlink();
    m_project.Clear();
    m_plan = CPackBuildPlan();
    m_profiles.Clear();
    m_vfsPath.Clear();
    m_diskPath.Clear();
    m_revision.Clear();
    m_planRevision.Clear();
    m_assetMarks.clear();
    m_open = false;
    m_hasPlan = false;
    m_hasProfiles = false;
    m_planRequested = false;
    m_buildResult = CPackProjectOperationResult();
    {
        MT::CScopeMutex lock( m_buildLock );
        m_buildSteps.clear();
        m_buildDone = 0;
        m_buildTotal = 0;
        m_buildActivity.Clear();
        m_buildChanged = false;
    }
    UnmountAll();
    if ( !wasOpen )
        return;
    SetLookingFor( CORE::CString::Empty );
    NotifyObservers( ProjectChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::IsOpen( void ) const
{GUCEF_TRACE;

    return m_open;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::IsModified( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_open && m_savedDepth != (Int32) m_undo.size();
}

/*-------------------------------------------------------------------------*/

const CPackProject&
CPackProjectSession::GetProject( void ) const
{GUCEF_TRACE;

    return m_project;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectSession::GetProjectPath( void ) const
{GUCEF_TRACE;

    return m_vfsPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectSession::GetProjectDiskPath( void ) const
{GUCEF_TRACE;

    return m_diskPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectSession::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

const CPlatformProfileRegistry&
CPackProjectSession::GetProfiles( void )
{GUCEF_TRACE;

    if ( !m_hasProfiles )
    {
        TPackProjectProblemVector problems;
        m_profiles.Clear();
        m_profiles.LoadShipped( problems );
        const CORE::CString folder = CVfsPaths::Join( CVfsPaths::FolderOf( m_vfsPath ), ProfileFolderName );
        if ( m_open && VFS::CVfsGlobal::Instance()->GetVfs().DirExists( folder ) )
            m_profiles.LoadFolder( folder, problems );
        m_hasProfiles = true;
    }
    return m_profiles;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::MakeCallHost( CCallHost& host ) const
{GUCEF_TRACE;

    host.SetSession( const_cast< CPackProjectSession* >( this ) );
    host.SetProjectPath( m_vfsPath );
    host.SetProjectFolder( CVfsPaths::FolderOf( m_vfsPath ) );
    host.SetSourceFolders( m_sourceFolders );
    host.SetService( m_service );
    host.SetRemoteFiles( m_remoteFiles );
    host.SetPublishFolder( m_publishFolder );
    host.SetSharedKeySource( m_keySource );
}

/*-------------------------------------------------------------------------*/

namespace {

/** The host of an edit on the thread of the user interface: without sources, so the stored workflows are left to the plan in the background */
class CEditHost : public CIPackProjectHost
{
    public:

    explicit CEditHost( CIPackProjectHost& host )
        : CIPackProjectHost()
        , m_host( &host )
    {GUCEF_TRACE;

    }

    virtual ~CEditHost() GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; }

    virtual bool ResolveProjectPath( const CORE::CString& project, CORE::CString& vfsPath, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_host->ResolveProjectPath( project, vfsPath, reason ); }
    virtual void GetProjectFolders( CORE::CString::StringVector& vfsFolders ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; m_host->GetProjectFolders( vfsFolders ); }
    virtual bool GetOutputFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_host->GetOutputFolder( projectVfsPath, vfsFolder, reason ); }
    virtual bool GetCacheFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_host->GetCacheFolder( projectVfsPath, vfsFolder ); }
    virtual bool GetPublishFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_host->GetPublishFolder( projectVfsPath, vfsFolder, reason ); }
    virtual CIPackPublishReceiver* GetPublishReceiver( void ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_host->GetPublishReceiver(); }
    virtual CIPackBuildSourceResolver* GetSourceResolver( const CPackProject& project, const CORE::CString& projectVfsPath ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return GUCEF_NULL; }
    virtual CIPackBuildKeySource* GetKeySource( void ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_host->GetKeySource(); }
    virtual bool MayUseKey( const CORE::CString& name, bool isDevelopment ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_host->MayUseKey( name, isDevelopment ); }
    virtual bool LoadProject( const CORE::CString& vfsPath, CPackProject& project, CORE::CString& revision, TPackProjectProblemVector& problems ) GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return m_host->LoadProject( vfsPath, project, revision, problems ); }
    virtual bool StoreProject( const CORE::CString& vfsPath, const CPackProject& project, const CORE::CString& expectedRevision, const CORE::CString& author, const CORE::CString& description, CORE::CString& revision, TPackProjectProblemVector& problems ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_host->StoreProject( vfsPath, project, expectedRevision, author, description, revision, problems );
    }

    private:

    CEditHost( const CEditHost& src );              /**< not implemented */
    CEditHost& operator=( const CEditHost& src );   /**< not implemented */

    CIPackProjectHost* m_host;
};

}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::SetAgentName( const CORE::CString& name )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_agentName = name;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::GetToolRoot( ASSETSTORE::CAssetToolRoot& root ) const
{GUCEF_TRACE;

    if ( !IsOpen() )
        return false;
    root = ASSETSTORE::CAssetToolRoot();
    root.id = ToolRootId;
    root.vfsPath = ASSETCONVERTER::CVfsPaths::FolderOf( GetProjectPath() );
    root.kind = ASSETSTORE::CAssetToolRoot::KindWork;
    root.writable = true;
    return !root.vfsPath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::NeedsSources( const CORE::CString& operation, const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    typedef CPackProjectOperations O;
    if ( O::ItemsEdit == operation )
    {
        const CORE::CDataNode* operations = arguments.FindChild( "operations" );
        if ( GUCEF_NULL == operations )
            return false;
        for ( CORE::CDataNode::const_iterator o = operations->ConstBegin(); o != operations->ConstEnd(); ++o )
        {
            const CORE::CString action = CPackProject::ReadText( *(*o), "action" );
            if ( "link" == action || "accept" == action || "pin" == action || !CPackProject::ReadText( *(*o), "path" ).IsNULLOrEmpty() )
                return true;
        }
        return false;
    }
    if ( O::Saved == operation )
        return "add" == CPackProject::ReadText( arguments, "action" );
    if ( O::Items == operation )
        return CPackProject::ReadFlag( arguments, "planned", true );
    return O::Plan == operation || O::Flow == operation || O::Tree == operation || O::Build == operation || O::Verify == operation || O::Publish == operation || O::WorkflowUpdate == operation ||
           O::IndexImport == operation || O::References == operation || O::SuggestSources == operation || O::CsvImport == operation;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::RunOperation( const CORE::CString& operation, const CORE::CDataNode& arguments, const CORE::CString& author, CPackProjectOperationResult& result )
{GUCEF_TRACE;

    CCallHost host;
    MakeCallHost( host );
    CPackProjectOperationRequest request;
    request.SetOperation( operation );
    request.SetArguments( arguments );
    request.GetArguments().SetNodeType( GUCEF_DATATYPE_OBJECT );
    request.SetAuthor( author );
    request.SetMayWrite( true );
    if ( m_open && !arguments.IsAttribute( "project" ) && CPackProjectOperations::List != operation && CPackProjectOperations::ProfileList != operation && CPackProjectOperations::ProfileGet != operation )
        request.GetArguments().SetAttribute( "project", m_vfsPath );
    bool success = false;
    if ( NeedsSources( operation, arguments ) )
        success = CPackProjectOperations( host ).Run( request, result );
    else
    {
        CEditHost editHost( host );
        success = CPackProjectOperations( editHost ).Run( request, result );
    }
    if ( success )
        AddAction( operation, request.GetArguments() );
    Synchronise();
    return success;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackProjectSession::Queue( CPendingOperation& operation )
{GUCEF_TRACE;

    if ( !m_open )
        return 0;
    operation.SetId( m_nextOperationId++ );
    if ( 0 == m_nextOperationId )
        m_nextOperationId = 1;
    operation.GetArguments().SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !operation.GetArguments().IsAttribute( "project" ) && CPackProjectOperations::List != operation.GetOperation() && CPackProjectOperations::ProfileList != operation.GetOperation() && CPackProjectOperations::ProfileGet != operation.GetOperation() )
        operation.GetArguments().SetAttribute( "project", m_vfsPath );
    m_operations.push_back( operation );
    StartNext();
    return operation.GetId();
}

/*-------------------------------------------------------------------------*/

UInt32
CPackProjectSession::BeginOperation( const CORE::CString& operation, const CORE::CDataNode& arguments, const CORE::CString& author )
{GUCEF_TRACE;

    CPendingOperation pending;
    pending.SetOperation( operation );
    pending.SetArguments( arguments );
    pending.SetAuthor( author );
    return Queue( pending );
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::StartNext( void )
{GUCEF_TRACE;

    if ( m_operations.empty() || !m_operationJob.IsNULL() )
        return;
    const CPendingOperation& next = m_operations.front();
    COperationJob* job = GUCEF_NEW COperationJob();
    m_operationJob = TAssetLoadJobPtr( job );
    job->SetSession( this );
    MakeCallHost( job->GetHost() );
    job->GetRequest().SetOperation( next.GetOperation() );
    job->GetRequest().SetArguments( next.GetArguments() );
    job->GetRequest().SetAuthor( next.GetAuthor() );
    job->GetRequest().SetMayWrite( true );
    CAssetLoader& loader = GetLoader( m_operationLoader, "PackProjectOperations", JobKind );
    loader.DescribeNext( JobKind, "edit", m_vfsPath );
    loader.Begin( m_operationJob, "Pack project" );
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::FinishOperation( void )
{GUCEF_TRACE;

    CPendingOperation done = m_operations.front();
    m_operations.erase( m_operations.begin() );
    if ( CAssetLoader::OUTCOME_SUCCEEDED == m_operationLoader->GetLastOutcome() )
        m_result = static_cast< COperationJob* >( m_operationJob.GetPointerAlways() )->GetResult();
    else
    {
        // the task of a request that was cancelled may still use its job
        m_result = CPackProjectOperationResult();
        m_result.SetError( CPackProjectOperationResult::CodeCancelled, m_operationLoader->GetLastProblem() );
    }
    m_operationJob.Unlink();
    if ( m_result.IsSuccess() )
        AddAction( done.GetOperation(), done.GetArguments() );
    Synchronise();

    if ( m_result.IsSuccess() && !done.GetUserTrayId().IsNULLOrEmpty() )
    {
        for ( size_t s=0; s<m_userTray.size(); ++s )
        {
            if ( m_userTray[ s ].GetId() != done.GetUserTrayId() )
                continue;
            m_userTray.erase( m_userTray.begin() + s );
            NotifyObservers( TrayChangedEvent );
            break;
        }
    }
    const CPackProjectItem* item = GUCEF_NULL;
    if ( PURPOSE_LINK == done.GetPurpose() )
        item = m_project.FindItem( done.GetItemId() );
    if ( PURPOSE_ADD == done.GetPurpose() && m_result.IsSuccess() )
    {
        // the change says which item is new
        const CORE::CDataNode* changes = m_result.GetDocument().FindChild( "changes" );
        if ( GUCEF_NULL != changes )
            for ( CORE::CDataNode::const_iterator c = changes->ConstBegin(); c != changes->ConstEnd(); ++c )
                if ( "added" == CPackProject::ReadText( *(*c), "change" ) && "item" == CPackProject::ReadText( *(*c), "kind" ) )
                    item = m_project.FindItem( CPackProject::ReadText( *(*c), "id" ) );
    }
    if ( PURPOSE_CALL != done.GetPurpose() )
    {
        CORE::CString message;
        if ( !m_result.IsSuccess() )
            message = ( PURPOSE_SAVE == done.GetPurpose() ? "Not saved: " : ( PURPOSE_ADD == done.GetPurpose() ? "Not added: " : "Not linked: " ) ) + m_result.GetMessage();
        else
        if ( PURPOSE_SAVE == done.GetPurpose() )
            message = "Saved for later in the project";
        else
        if ( GUCEF_NULL != item )
        {
            message = PURPOSE_ADD == done.GetPurpose() ? "Added as \"" + item->GetId() + "\"." : CORE::CString( "Linked." );
            message += " Traced to original " + CVfsPaths::NameOf( item->GetLink().GetAssetPath() );
            if ( !item->GetLink().GetSourcePack().IsNULLOrEmpty() )
                message += " (" + item->GetLink().GetSourcePack() + ")";
            if ( !item->GetLink().GetLicence().IsNULLOrEmpty() )
                message += ". Licence: " + item->GetLink().GetLicence();
        }
        else
            message = PURPOSE_ADD == done.GetPurpose() ? "Added to the project" : "Linked.";
        Tell( message );
    }
    if ( PURPOSE_LINK == done.GetPurpose() && m_result.IsSuccess() && done.GetItemId() == m_lookingFor && !StepLookingFor( true ) )
        SetLookingFor( CORE::CString::Empty );
    CORE::TCloneableUInt32 id( done.GetId() );
    NotifyObservers( OperationFinishedEvent, &id );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::EditItems( const CORE::CDataNode& operations, CORE::CString& message )
{GUCEF_TRACE;

    CORE::CDataNode arguments( "arguments", GUCEF_DATATYPE_OBJECT );
    arguments.SetAttribute( "apply", true );
    CORE::CDataNode changes( operations );
    changes.SetName( "operations" );
    arguments.AddChild( changes );
    if ( NeedsSources( CPackProjectOperations::ItemsEdit, arguments ) )
        return 0 != BeginOperation( CPackProjectOperations::ItemsEdit, arguments, AuthorUser );
    CPackProjectOperationResult result;
    const bool success = RunOperation( CPackProjectOperations::ItemsEdit, arguments, AuthorUser, result );
    message = result.GetMessage();
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::EditProject( const CORE::CDataNode& operations, CORE::CString& message )
{GUCEF_TRACE;

    CORE::CDataNode arguments( "arguments", GUCEF_DATATYPE_OBJECT );
    arguments.SetAttribute( "apply", true );
    CORE::CDataNode changes( operations );
    changes.SetName( "operations" );
    arguments.AddChild( changes );
    CPackProjectOperationResult result;
    const bool success = RunOperation( CPackProjectOperations::Edit, arguments, AuthorUser, result );
    message = result.GetMessage();
    return success;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::Tell( const CORE::CString& message )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackProjectSession: " << message );
    CORE::TCloneableString text( message );
    NotifyObservers( MessageEvent, &text );
}

/*-------------------------------------------------------------------------*/

const CPackProjectOperationResult&
CPackProjectSession::GetLastResult( void ) const
{GUCEF_TRACE;

    return m_result;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::HasOperations( void ) const
{GUCEF_TRACE;

    return !m_operations.empty();
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::AddAction( const CORE::CString& operation, const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    if ( !CPackProjectOperations::WritesFiles( operation, arguments ) && !CPackProjectOperations::IsJob( operation ) )
        return;
    CORE::CDataNode step( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    step.SetAttribute( "op", operation );
    CORE::CDataNode with( arguments );
    with.SetName( "with" );
    with.SetNodeType( GUCEF_DATATYPE_OBJECT );
    with.DelAttribute( "revision" );
    if ( with.IsAttribute( "project" ) )
        with.SetAttribute( "project", CORE::CString( "${project}" ) );
    step.AddChild( with );
    if ( MaxScriptSteps == m_actions.size() )
        m_actions.erase( m_actions.begin() );
    m_actions.push_back( step );
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::CopyLastActionsAsScript( CORE::CString& script ) const
{GUCEF_TRACE;

    script.Clear();
    if ( m_actions.empty() )
        return;
    CORE::CDataNode document( "script", GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "format", CPackProjectScript::FormatName );
    document.SetAttribute( "formatVersion", (UInt32) CPackProjectScript::FormatVersion );
    CORE::CDataNode* parameters = document.AddChild( "parameters", GUCEF_DATATYPE_OBJECT );
    parameters->SetAttribute( "project", CVfsPaths::NameOf( m_vfsPath ) );
    CORE::CDataNode* steps = document.AddChild( "steps", GUCEF_DATATYPE_ARRAY );
    for ( size_t s=0; s<m_actions.size(); ++s )
        steps->AddChild( m_actions[ s ] );
    script = CCanonicalJson::ToJson( document );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::StepHistory( TPackProjectEditVector& from, TPackProjectEditVector& to, bool isUndo )
{GUCEF_TRACE;

    Synchronise();
    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_open || from.empty() )
            return false;
        const CPackProjectEdit& edit = from.back();
        if ( isUndo )
            ApplyEdit( edit.GetAfter(), edit.GetBefore(), m_shared );
        else
            ApplyEdit( edit.GetBefore(), edit.GetAfter(), m_shared );
        to.push_back( edit );
        from.pop_back();
        m_sharedRevision = m_fileRevision + "+" + CORE::UInt32ToString( ++m_revisionNumber );
        m_sharedChanged = true;
    }
    Synchronise();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::Undo( void )
{GUCEF_TRACE;

    return StepHistory( m_undo, m_redo, true );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::Redo( void )
{GUCEF_TRACE;

    return StepHistory( m_redo, m_undo, false );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::CanUndo( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_undo.empty();
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::CanRedo( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_redo.empty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectSession::GetUndoText( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_undo.empty() ? CORE::CString() : DescribeEdit( m_undo.back() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectSession::GetRedoText( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_redo.empty() ? CORE::CString() : DescribeEdit( m_redo.back() );
}

/*-------------------------------------------------------------------------*/

const CPackBuildPlan&
CPackProjectSession::GetPlan( void ) const
{GUCEF_TRACE;

    return m_plan;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::IsPlanCurrent( void ) const
{GUCEF_TRACE;

    return m_hasPlan && m_planRevision == m_revision;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::RequestPlan( void )
{GUCEF_TRACE;

    m_planRequested = m_open;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::IsPlanning( void ) const
{GUCEF_TRACE;

    return m_planRequested || ( GUCEF_NULL != m_planLoader && m_planLoader->IsBusy() );
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::StartPlan( void )
{GUCEF_TRACE;

    m_planRequested = false;
    CPlanJob* job = GUCEF_NEW CPlanJob();
    const TAssetLoadJobPtr jobPtr( job );
    job->SetSession( this );
    MakeCallHost( job->GetHost() );
    job->SetProject( m_project );
    job->SetRevision( m_revision );
    CAssetLoader& loader = GetLoader( m_planLoader, "PackProjectPlan", JobKind );
    loader.DescribeNext( JobKind, "plan", m_vfsPath );
    loader.Begin( jobPtr, "Planning the packs" );
}

/*-------------------------------------------------------------------------*/

EPackItemStatus
CPackProjectSession::GetItemStatus( const CORE::CString& itemId ) const
{GUCEF_TRACE;

    const CPackProjectItem* item = m_project.FindItem( itemId );
    if ( GUCEF_NULL == item || !item->GetLink().IsLinked() )
        return PACKITEMSTATUS_OPEN;
    EPackItemStatus status = PACKITEMSTATUS_LINKED;
    if ( m_hasPlan )
        PackItemStatusFromString( CPackProject::ReadText( m_plan.GetItemStates(), itemId ), status );
    return PACKITEMSTATUS_OPEN == status ? PACKITEMSTATUS_LINKED : status;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::SetLookingFor( const CORE::CString& itemId )
{GUCEF_TRACE;

    if ( itemId == m_lookingFor )
        return;
    m_lookingFor = itemId;
    NotifyObservers( LookingForChangedEvent );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectSession::GetLookingFor( void ) const
{GUCEF_TRACE;

    return m_lookingFor;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::GetOpenItems( CORE::CString::StringVector& itemIds ) const
{GUCEF_TRACE;

    itemIds.clear();
    for ( size_t i=0; i<m_project.GetItems().size(); ++i )
        if ( !m_project.GetItems()[ i ].GetLink().IsLinked() )
            itemIds.push_back( m_project.GetItems()[ i ].GetId() );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::StepLookingFor( bool forward )
{GUCEF_TRACE;

    // the item that was looked for may have a source by then, so its place is that in the project
    Int32 at = -1;
    const Int32 count = (Int32) m_project.GetItems().size();
    for ( Int32 i=0; i<count && at < 0; ++i )
        if ( m_project.GetItems()[ i ].GetId() == m_lookingFor )
            at = i;
    if ( at < 0 && !forward )
        at = 0;
    for ( Int32 n=1; n<=count; ++n )
    {
        const Int32 i = forward ? ( at + n ) % count : ( at - n + count + count ) % count;
        if ( m_project.GetItems()[ i ].GetLink().IsLinked() || i == at )
            continue;
        SetLookingFor( m_project.GetItems()[ i ].GetId() );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectSession::GetDiskPath( const CORE::CString& vfsPath, bool& isStore ) const
{GUCEF_TRACE;

    isStore = false;
    if ( GUCEF_NULL == m_mounter )
        return CORE::CString::Empty;
    const CORE::CString path = CVfsPaths::Normalize( vfsPath );
    CORE::CString disk;
    for ( UInt32 m=0; m<m_mounter->GetMountCount(); ++m )
    {
        const CAssetMounter::SMount& mount = m_mounter->GetMount( m );
        CORE::CString relative;
        if ( !CVfsPaths::MakeRelative( mount.mountPoint, path, relative ) || relative.IsNULLOrEmpty() )
            continue;
        if ( mount.storeLocation || mount.remote )
            isStore = true;
        else
        if ( !mount.adopted && VFS::CVFS::FileSystemArchiveTypeName == mount.archiveType && disk.IsNULLOrEmpty() )
            disk = CAssetMounter::NormalizeDiskPath( mount.source ) + "/" + relative;
    }
    return disk;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::FindAsset( const CORE::CString& vfsPath, CORE::CString& mount, CORE::CString& path, CORE::CString& reason ) const
{GUCEF_TRACE;

    mount.Clear();
    path.Clear();
    reason.Clear();
    const CORE::CString wanted = CVfsPaths::Normalize( vfsPath );
    bool isStore = false;
    const CORE::CString disk = GetDiskPath( wanted, isStore );
    for ( size_t m=0; m<m_project.GetMounts().size(); ++m )
    {
        const CPackProjectMount& candidate = m_project.GetMounts()[ m ];
        CORE::CString relative;
        if ( PACKMOUNTKIND_ASSET_STORE == candidate.GetKind() )
        {
            if ( !isStore )
                continue;
            // below the folder of the location, which is the outermost mount that holds the path
            CORE::CString best;
            for ( UInt32 n=0; n<m_mounter->GetMountCount(); ++n )
            {
                const CAssetMounter::SMount& location = m_mounter->GetMount( n );
                if ( ( location.storeLocation || location.remote ) && CVfsPaths::MakeRelative( location.mountPoint, wanted, relative ) && relative.Length() > best.Length() )
                    best = relative;
            }
            mount = candidate.GetName();
            path = best;
            return true;
        }
        const CORE::CString::StringMap::const_iterator v = m_sourceFolders.find( candidate.GetName() );
        const CORE::CString::StringMap::const_iterator d = m_sourceDiskFolders.find( candidate.GetName() );
        if ( ( v != m_sourceFolders.end() && CVfsPaths::MakeRelative( (*v).second, wanted, relative ) && !relative.IsNULLOrEmpty() ) ||
             ( d != m_sourceDiskFolders.end() && !disk.IsNULLOrEmpty() && CVfsPaths::MakeRelative( (*d).second, disk, relative ) && !relative.IsNULLOrEmpty() ) )
        {
            mount = candidate.GetName();
            path = relative;
            return true;
        }
    }
    if ( isStore )
        reason = "The project has no mount for the asset store";
    else
        reason = "No mount of the project holds \"" + wanted + "\": add its folder on the page Configuration";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::LinkAsset( const CORE::CString& mount, const CORE::CString& path, const CORE::CString& itemId, CORE::CString& message )
{GUCEF_TRACE;

    if ( !m_open )
    {
        message = "No pack project is open";
        return false;
    }
    if ( GUCEF_NULL == m_project.FindItem( itemId ) )
    {
        message = itemId.IsNULLOrEmpty() ? CORE::CString( "No item is looked for" ) : "The project has no item \"" + itemId + "\"";
        return false;
    }
    CPendingOperation pending;
    pending.SetOperation( CPackProjectOperations::ItemsEdit );
    pending.SetAuthor( AuthorUser );
    pending.SetPurpose( PURPOSE_LINK );
    pending.SetItemId( itemId );
    pending.GetArguments().SetAttribute( "apply", true );
    CORE::CDataNode* change = pending.GetArguments().AddChild( "operations", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    change->SetAttribute( "action", CORE::CString( "link" ) );
    change->SetAttribute( "id", itemId );
    change->SetAttribute( "mount", mount );
    change->SetAttribute( "path", path );
    message = "Linking " + CVfsPaths::NameOf( path ) + " to \"" + itemId + "\"";
    return 0 != Queue( pending );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::PrepareShownAsset( const CORE::CString& vfsPath, CORE::CString& mount, CORE::CString& path, CORE::CString& message )
{GUCEF_TRACE;

    if ( !m_open )
    {
        message = "No pack project is open";
        return false;
    }
    if ( FindAsset( vfsPath, mount, path, message ) )
        return true;
    bool isStore = false;
    GetDiskPath( vfsPath, isStore );
    if ( !isStore )
        return false;

    // the store needs nothing but a name in the project
    CORE::CString::StringSet taken;
    for ( size_t m=0; m<m_project.GetMounts().size(); ++m )
        taken.insert( m_project.GetMounts()[ m ].GetName() );
    CORE::CDataNode arguments( "arguments", GUCEF_DATATYPE_OBJECT );
    arguments.SetAttribute( "apply", true );
    CORE::CDataNode* set = arguments.AddChild( "operations", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    set->SetAttribute( "set", CORE::CString( "mount" ) );
    set->SetAttribute( "id", MakeUniqueName( "store", taken ) );
    set->AddChild( "value", GUCEF_DATATYPE_OBJECT )->SetAttribute( "kind", CORE::CString( PackMountKindToString( PACKMOUNTKIND_ASSET_STORE ) ) );
    CPackProjectOperationResult result;
    if ( !RunOperation( CPackProjectOperations::Edit, arguments, AuthorUser, result ) )
    {
        message = result.GetMessage();
        return false;
    }
    return FindAsset( vfsPath, mount, path, message );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::LinkShownAsset( const CORE::CString& vfsPath, const CORE::CString& itemId, CORE::CString& message )
{GUCEF_TRACE;

    CORE::CString mount;
    CORE::CString path;
    return PrepareShownAsset( vfsPath, mount, path, message ) && LinkAsset( mount, path, itemId, message );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::QueueAdd( const CORE::CString& mount, const CORE::CString& path, const CORE::CString& packId, CORE::CString& message )
{GUCEF_TRACE;

    if ( m_project.GetPacks().empty() )
    {
        message = "The project has no pack to add an item to: make one on the page Configuration";
        return false;
    }
    CPendingOperation pending;
    pending.SetOperation( CPackProjectOperations::ItemsEdit );
    pending.SetAuthor( AuthorUser );
    pending.SetPurpose( PURPOSE_ADD );
    pending.GetArguments().SetAttribute( "apply", true );
    CORE::CDataNode* change = pending.GetArguments().AddChild( "operations", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    change->SetAttribute( "action", CORE::CString( "add" ) );
    change->SetAttribute( "mount", mount );
    change->SetAttribute( "path", path );
    CORE::CDataNode* item = change->AddChild( "item", GUCEF_DATATYPE_OBJECT );
    if ( !packId.IsNULLOrEmpty() && packId != m_project.GetPacks().front().GetId() )
    {
        CORE::CDataNode* placement = item->AddChild( "placements", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        placement->SetAttribute( "pack", packId );
        placement->SetAttribute( "path", CVfsPaths::NameOf( path ) );
    }
    message = "Adding " + CVfsPaths::NameOf( path );
    return 0 != Queue( pending );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::AddShownAssetAsItem( const CORE::CString& vfsPath, const CORE::CString& packId, CORE::CString& message )
{GUCEF_TRACE;

    CORE::CString mount;
    CORE::CString path;
    return PrepareShownAsset( vfsPath, mount, path, message ) && QueueAdd( mount, path, packId, message );
}

/*-------------------------------------------------------------------------*/

const CPackProjectSavedLink*
CPackProjectSession::FindSaved( const CORE::CString& savedId, CORE::CString& message ) const
{GUCEF_TRACE;

    const TPackProjectSavedLinkVector& tray = GetTray();
    for ( size_t s=0; s<tray.size(); ++s )
        if ( tray[ s ].GetId() == savedId )
            return &tray[ s ];
    message = "Nothing is saved with the id \"" + savedId + "\"";
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::LinkSavedAsset( const CORE::CString& savedId, const CORE::CString& itemId, CORE::CString& message )
{GUCEF_TRACE;

    const CPackProjectSavedLink* saved = FindSaved( savedId, message );
    return GUCEF_NULL != saved && LinkAsset( saved->GetLink().GetMount(), CORE::CString( saved->GetLink().GetPickedPath() ), itemId, message );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::AddSavedAssetAsItem( const CORE::CString& savedId, const CORE::CString& packId, CORE::CString& message )
{GUCEF_TRACE;

    const CPackProjectSavedLink* saved = FindSaved( savedId, message );
    if ( GUCEF_NULL != saved && !m_open )
        message = "No pack project is open";
    return GUCEF_NULL != saved && m_open && QueueAdd( saved->GetLink().GetMount(), CORE::CString( saved->GetLink().GetPickedPath() ), packId, message );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::QueueSave( const CORE::CString& mount, const CORE::CString& path, const CORE::CString& note, const CORE::CString& userTrayId, CORE::CString& message )
{GUCEF_TRACE;

    CPendingOperation pending;
    pending.SetOperation( CPackProjectOperations::Saved );
    pending.SetAuthor( AuthorUser );
    pending.SetPurpose( PURPOSE_SAVE );
    pending.SetUserTrayId( userTrayId );
    pending.GetArguments().SetAttribute( "action", CORE::CString( "add" ) );
    pending.GetArguments().SetAttribute( "apply", true );
    pending.GetArguments().SetAttribute( "mount", mount );
    pending.GetArguments().SetAttribute( "path", path );
    if ( !note.IsNULLOrEmpty() )
        pending.GetArguments().SetAttribute( "note", note );
    message = "Saving " + CVfsPaths::NameOf( path ) + " for later";
    return 0 != Queue( pending );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::SaveForLater( const CORE::CString& mount, const CORE::CString& path, const CORE::CString& note, CORE::CString& message )
{GUCEF_TRACE;

    if ( m_open )
        return QueueSave( mount, path, note, CORE::CString::Empty, message );
    return SaveShownAssetForLater( mount.IsNULLOrEmpty() ? path : CVfsPaths::Join( mount, path ), note, message );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::SaveShownAssetForLater( const CORE::CString& vfsPath, const CORE::CString& note, CORE::CString& message )
{GUCEF_TRACE;

    if ( m_open )
    {
        CORE::CString mount;
        CORE::CString path;
        return PrepareShownAsset( vfsPath, mount, path, message ) && QueueSave( mount, path, note, CORE::CString::Empty, message );
    }
    const CORE::CString path = CVfsPaths::Normalize( vfsPath );
    CORE::CString::StringSet taken;
    for ( size_t s=0; s<m_userTray.size(); ++s )
    {
        if ( m_userTray[ s ].GetLink().GetPickedPath() == path )
        {
            message = CVfsPaths::NameOf( path ) + " is saved already";
            return false;
        }
        taken.insert( m_userTray[ s ].GetId() );
    }
    CPackProjectSavedLink saved;
    saved.SetId( MakeUniqueName( CVfsPaths::StemOf( path ), taken ) );
    saved.GetLink().SetPickedPath( path );
    saved.SetNote( note );
    const CAssetKindRegistry& kinds = CAssetConverterGlobal::Instance()->GetPluginRegistry().GetKinds();
    saved.GetTypes().push_back( CAssetKindRegistry::GetKindId( kinds.GetKindOfPath( path ) ) );
    m_userTray.push_back( saved );
    message = "Saved " + CVfsPaths::NameOf( path ) + " for later in your settings: the next project that is opened can take it";
    NotifyObservers( TrayChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::RemoveSavedAsset( const CORE::CString& savedId, CORE::CString& message )
{GUCEF_TRACE;

    if ( m_open )
    {
        CORE::CDataNode arguments( "arguments", GUCEF_DATATYPE_OBJECT );
        arguments.SetAttribute( "action", CORE::CString( "remove" ) );
        arguments.SetAttribute( "id", savedId );
        arguments.SetAttribute( "apply", true );
        CPackProjectOperationResult result;
        const bool isRemoved = RunOperation( CPackProjectOperations::Saved, arguments, AuthorUser, result );
        message = result.GetMessage();
        return isRemoved;
    }
    for ( size_t s=0; s<m_userTray.size(); ++s )
    {
        if ( m_userTray[ s ].GetId() != savedId )
            continue;
        m_userTray.erase( m_userTray.begin() + s );
        NotifyObservers( TrayChangedEvent );
        return true;
    }
    message = "Nothing is saved with the id \"" + savedId + "\"";
    return false;
}

/*-------------------------------------------------------------------------*/

const TPackProjectSavedLinkVector&
CPackProjectSession::GetTray( void ) const
{GUCEF_TRACE;

    return m_open ? m_project.GetSaved() : m_userTray;
}

/*-------------------------------------------------------------------------*/

const TPackProjectSavedLinkVector&
CPackProjectSession::GetUserTray( void ) const
{GUCEF_TRACE;

    return m_userTray;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::SetUserTray( const TPackProjectSavedLinkVector& links )
{GUCEF_TRACE;

    m_userTray = links;
    NotifyObservers( TrayChangedEvent );
}

/*-------------------------------------------------------------------------*/

UInt32
CPackProjectSession::TakeOverUserTray( CORE::CString& message )
{GUCEF_TRACE;

    UInt32 count = 0;
    message.Clear();
    const TPackProjectSavedLinkVector tray( m_userTray );
    for ( size_t s=0; m_open && s<tray.size(); ++s )
    {
        CORE::CString mount;
        CORE::CString path;
        CORE::CString reason;
        if ( PrepareShownAsset( tray[ s ].GetLink().GetPickedPath(), mount, path, reason ) && QueueSave( mount, path, tray[ s ].GetNote(), tray[ s ].GetId(), reason ) )
            ++count;
        else
            message = reason;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::GetSourcePath( const CORE::CString& itemId, CORE::CString& vfsPath, CORE::CString& reason ) const
{GUCEF_TRACE;

    vfsPath.Clear();
    const CPackProjectItem* item = m_project.FindItem( itemId );
    if ( GUCEF_NULL == item || !item->GetLink().IsLinked() )
    {
        reason = "The item has no source";
        return false;
    }
    const CPackProjectLink& link = item->GetLink();
    const CORE::CString original = link.GetSourcePack().IsNULLOrEmpty() ? link.GetAssetPath() : CVfsPaths::Join( CVfsPaths::Join( OriginalArea, link.GetSourcePack() ), link.GetAssetPath() );
    const CORE::CString* const paths[] = { &link.GetPickedPath(), &original };

    // the folder of the mount, or each location of the store
    CORE::CString::StringVector folders;
    const CORE::CString::StringMap::const_iterator f = m_sourceFolders.find( link.GetMount() );
    if ( f != m_sourceFolders.end() )
        folders.push_back( (*f).second );
    else
    if ( GUCEF_NULL != m_mounter )
    {
        for ( UInt32 m=0; m<m_mounter->GetMountCount(); ++m )
            if ( m_mounter->GetMount( m ).storeLocation || m_mounter->GetMount( m ).remote )
                folders.push_back( m_mounter->GetMount( m ).mountPoint );
    }
    for ( size_t p=0; p<2; ++p )
    {
        for ( size_t d=0; d<folders.size() && !paths[ p ]->IsNULLOrEmpty(); ++d )
        {
            const CORE::CString path = CVfsPaths::Join( folders[ d ], *paths[ p ] );
            if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) )
                continue;
            vfsPath = path;
            return true;
        }
    }
    reason = "The source " + ( link.GetPickedPath().IsNULLOrEmpty() ? original : link.GetPickedPath() ) + " is not among the files of this workbench";
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectSession::GetProjectFilePath( const CORE::CString& diskPath ) const
{GUCEF_TRACE;

    CORE::CString relative;
    if ( !m_open || m_diskPath.IsNULLOrEmpty() ||
         !CVfsPaths::MakeRelative( CAssetMounter::NormalizeDiskPath( CORE::StripFilename( m_diskPath ) ), CAssetMounter::NormalizeDiskPath( diskPath ), relative ) || relative.IsNULLOrEmpty() )
        return CORE::CString();
    return CVfsPaths::Join( CVfsPaths::FolderOf( m_vfsPath ), relative );
}

/*-------------------------------------------------------------------------*/

CPackProjectSession::EAssetMark
CPackProjectSession::GetAssetMark( const CORE::CString& vfsPath ) const
{GUCEF_TRACE;

    if ( !m_open )
    {
        for ( size_t s=0; s<m_userTray.size(); ++s )
            if ( m_userTray[ s ].GetLink().GetPickedPath() == CVfsPaths::Normalize( vfsPath ) )
                return ASSETMARK_SAVED;
        return ASSETMARK_NONE;
    }
    if ( m_assetMarks.empty() )
        return ASSETMARK_NONE;
    CORE::CString mount;
    CORE::CString path;
    CORE::CString reason;
    if ( !FindAsset( vfsPath, mount, path, reason ) )
        return ASSETMARK_NONE;
    const TAssetKeyMap::const_iterator m = m_assetMarks.find( MakeAssetKey( mount, path ) );
    return m != m_assetMarks.end() ? (EAssetMark) (*m).second : ASSETMARK_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::BeginBuild( const CORE::CDataNode& arguments, CORE::CString& reason )
{GUCEF_TRACE;

    if ( !BeginJob( CPackProjectOperations::Build, arguments, "Building the packs of ", reason ) )
        return false;
    m_buildResult = CPackProjectOperationResult();
    CORE::CDataNode action( arguments );
    action.SetAttribute( "project", m_vfsPath );
    AddAction( CPackProjectOperations::Build, action );
    NotifyObservers( BuildChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::BeginPublish( const CORE::CDataNode& arguments, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CDataNode wanted( arguments );
    if ( !BeginJob( CPackProjectOperations::Publish, wanted, "Publishing ", reason ) )
        return false;
    m_publishResult = CPackProjectOperationResult();
    m_publishArguments = wanted;
    NotifyObservers( BuildChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::BeginReplacingPublish( CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CDataNode arguments( m_publishArguments );
    arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
    arguments.SetAttribute( "replace", true );
    return BeginPublish( arguments, reason );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::BeginJob( const CORE::CString& operation, const CORE::CDataNode& arguments, const CORE::CString& activity, CORE::CString& reason )
{GUCEF_TRACE;

    if ( !m_open || !m_buildJob.IsNULL() )
    {
        reason = !m_open ? "No pack project is open" : m_isPublishing ? "A publication is running" : "A build is running";
        return false;
    }
    {
        MT::CScopeMutex lock( m_buildLock );
        m_buildSteps.clear();
        m_buildDone = 0;
        m_buildTotal = 0;
        m_buildActivity.Clear();
        m_buildChanged = false;
    }
    const bool isPublish = CPackProjectOperations::Publish == operation;
    COperationJob* job = GUCEF_NEW COperationJob();
    m_buildJob = TAssetLoadJobPtr( job );
    job->SetSession( this );
    job->SetIsBuild( true );
    MakeCallHost( job->GetHost() );
    job->GetRequest().SetOperation( operation );
    job->GetRequest().SetArguments( arguments );
    job->GetRequest().GetArguments().SetNodeType( GUCEF_DATATYPE_OBJECT );
    job->GetRequest().GetArguments().SetAttribute( "project", m_vfsPath );
    job->GetRequest().SetAuthor( AuthorUser );
    job->GetRequest().SetMayWrite( true );
    m_isPublishing = isPublish;
    CAssetLoader& loader = GetLoader( m_buildLoader, "PackProjectBuild", JobKind );
    loader.DescribeNext( JobKind, isPublish ? "publish" : "build", m_vfsPath );
    loader.Begin( m_buildJob, activity + m_project.GetName() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::IsBuilding( void ) const
{GUCEF_TRACE;

    return !m_buildJob.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::IsPublishing( void ) const
{GUCEF_TRACE;

    return m_isPublishing;
}

/*-------------------------------------------------------------------------*/

const CPackProjectOperationResult&
CPackProjectSession::GetPublishResult( void ) const
{GUCEF_TRACE;

    return m_publishResult;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::CancelBuild( void )
{GUCEF_TRACE;

    if ( !m_buildJob.IsNULL() )
        static_cast< COperationJob* >( m_buildJob.GetPointerAlways() )->Cancel();
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::GetBuildProgress( UInt32& stepsDone, UInt32& stepsTotal, CORE::CString& activity ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_buildLock );
    stepsDone = m_buildDone;
    stepsTotal = m_buildTotal;
    activity = m_buildActivity;
}

/*-------------------------------------------------------------------------*/

const CPackProjectOperationResult&
CPackProjectSession::GetBuildResult( void ) const
{GUCEF_TRACE;

    return m_buildResult;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::GetBuildStepState( const CORE::CString& stepId, EPackBuildStepState& state, CORE::CString& text ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_buildLock );
    const TStepStateMap::const_iterator s = m_buildSteps.find( stepId );
    if ( s == m_buildSteps.end() )
        return false;
    state = (*s).second.GetState();
    text = (*s).second.GetText();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::GetBuildSteps( CORE::CString::StringVector& stepIds ) const
{GUCEF_TRACE;

    stepIds.clear();
    MT::CScopeMutex lock( m_buildLock );
    for ( TStepStateMap::const_iterator s = m_buildSteps.begin(); s != m_buildSteps.end(); ++s )
        stepIds.push_back( (*s).first );
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::Synchronise( void )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_open || !m_sharedChanged )
            return;
        m_sharedChanged = false;
        m_project = m_shared;
        m_revision = m_sharedRevision;
    }
    MountSources();
    CollectAssets();
    if ( !m_lookingFor.IsNULLOrEmpty() && GUCEF_NULL == m_project.FindItem( m_lookingFor ) )
        SetLookingFor( CORE::CString::Empty );
    RequestPlan();
    NotifyObservers( ProjectChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::Update( void )
{GUCEF_TRACE;

    if ( !m_open )
        return;
    Synchronise();
    if ( !m_operationJob.IsNULL() )
    {
        m_operationLoader->Update();
        if ( !m_operationLoader->IsBusy() )
        {
            FinishOperation();
            StartNext();
        }
    }
    // a plan while edits wait would be old when it is there
    if ( m_planRequested && m_operations.empty() )
        StartPlan();
    if ( GUCEF_NULL != m_planLoader )
        m_planLoader->Update();
    if ( !m_buildJob.IsNULL() )
    {
        m_buildLoader->Update();
        bool isChanged = false;
        {
            MT::CScopeMutex lock( m_buildLock );
            isChanged = m_buildChanged;
            m_buildChanged = false;
        }
        const bool isOver = !m_buildLoader->IsBusy();
        if ( isOver )
        {
            const COperationJob* job = static_cast< const COperationJob* >( m_buildJob.GetPointerAlways() );
            CPackProjectOperationResult& result = m_isPublishing ? m_publishResult : m_buildResult;
            if ( CAssetLoader::OUTCOME_SUCCEEDED == m_buildLoader->GetLastOutcome() )
                result = job->GetResult();
            else
                result.SetError( CPackProjectOperationResult::CodeCancelled, m_isPublishing ? "The publication was cancelled" : "The build was cancelled" );
            // a script has the publication that was done, not one that was refused before it
            if ( m_isPublishing && m_publishResult.IsSuccess() )
                AddAction( CPackProjectOperations::Publish, job->GetRequest().GetArguments() );
            m_buildJob.Unlink();
            if ( !m_isPublishing )
                RequestPlan();
        }
        if ( isOver || isChanged )
            NotifyObservers( BuildChangedEvent );
        if ( isOver && m_isPublishing )
            NotifyObservers( PublishFinishedEvent );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::IsBusy( void ) const
{GUCEF_TRACE;

    return HasOperations() || IsPlanning() || IsBuilding();
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::WaitUntilIdle( UInt32 timeoutInMs )
{GUCEF_TRACE;

    const UInt32 interval = 5;
    for ( UInt32 waited=0; ; waited+=interval )
    {
        Update();
        if ( !IsBusy() )
            return true;
        if ( waited >= timeoutInMs )
            return false;
        MT::ThreadDelay( interval );
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectSession::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPackProjectSession";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::ResolveProjectPath( const CORE::CString& project, CORE::CString& vfsPath, CORE::CString& reason )
{GUCEF_TRACE;

    CCallHost host;
    MakeCallHost( host );
    return host.ResolveProjectPath( project, vfsPath, reason );
}

/*-------------------------------------------------------------------------*/

void
CPackProjectSession::GetProjectFolders( CORE::CString::StringVector& vfsFolders ) const
{GUCEF_TRACE;

    CCallHost host;
    MakeCallHost( host );
    host.GetProjectFolders( vfsFolders );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::GetOutputFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason )
{GUCEF_TRACE;

    CCallHost host;
    return host.GetOutputFolder( projectVfsPath, vfsFolder, reason );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::GetCacheFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder )
{GUCEF_TRACE;

    CCallHost host;
    return host.GetCacheFolder( projectVfsPath, vfsFolder );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::GetPublishFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason )
{GUCEF_TRACE;

    CCallHost host;
    MakeCallHost( host );
    return host.GetPublishFolder( projectVfsPath, vfsFolder, reason );
}

/*-------------------------------------------------------------------------*/

CIPackPublishReceiver*
CPackProjectSession::GetPublishReceiver( void )
{GUCEF_TRACE;

    return m_publishReceiver.For( m_service.GetPointerAlways(), m_publishFolder );
}

/*-------------------------------------------------------------------------*/

CIPackBuildSourceResolver*
CPackProjectSession::GetSourceResolver( const CPackProject& project, const CORE::CString& projectVfsPath )
{GUCEF_TRACE;

    CCallHost host;
    MakeCallHost( host );
    host.GetSourceResolver( project, projectVfsPath );
    m_resolver = host.GetResolver();
    return m_resolver.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

CIPackBuildKeySource*
CPackProjectSession::GetKeySource( void )
{GUCEF_TRACE;

    return m_keySource.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::MayUseKey( const CORE::CString& name, bool isDevelopment ) const
{GUCEF_TRACE;

    return !name.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::LoadProject( const CORE::CString& vfsPath, CPackProject& project, CORE::CString& revision, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_sharedPath.IsNULLOrEmpty() || CVfsPaths::Normalize( vfsPath ) != m_sharedPath )
        return false;
    project = m_shared;
    revision = m_sharedRevision;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSession::StoreProject( const CORE::CString& vfsPath, const CPackProject& project, const CORE::CString& expectedRevision, const CORE::CString& author, const CORE::CString& description, CORE::CString& revision, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_sharedPath.IsNULLOrEmpty() || CVfsPaths::Normalize( vfsPath ) != m_sharedPath )
        return false;
    if ( expectedRevision != m_sharedRevision )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeRevision, "The open project changed since it was read" ) );
        return false;
    }
    m_undo.push_back( CPackProjectEdit() );
    CPackProjectEdit& edit = m_undo.back();
    const bool isAgent = !m_agentName.IsNULLOrEmpty() && 0 == author.HasSubstr( "local:", true );
    edit.SetAuthor( isAgent ? m_agentName : author );
    edit.SetDescription( description );
    MakeEdit( m_shared, project, edit );
    m_redo.clear();
    // the state of the file can no longer be reached by going back and forth
    if ( m_savedDepth >= (Int32) m_undo.size() )
        m_savedDepth = -1;
    if ( m_undo.size() > MaxHistory )
    {
        m_undo.erase( m_undo.begin() );
        m_savedDepth = m_savedDepth > 0 ? m_savedDepth - 1 : -1;
    }
    m_shared = project;
    m_sharedRevision = m_fileRevision + "+" + CORE::UInt32ToString( ++m_revisionNumber );
    m_sharedChanged = true;
    revision = m_sharedRevision;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
