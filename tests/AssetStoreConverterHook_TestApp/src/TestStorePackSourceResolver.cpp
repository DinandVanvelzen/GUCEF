/*
 *  AssetStoreConverterHook_TestApp: Tests of the sources of pack projects in a store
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETSTORECONVERTERHOOK_H
#include "AssetStoreConverterHook.h"
#define ASSETSTORECONVERTERHOOK_H
#endif /* ASSETSTORECONVERTERHOOK_H ? */

#ifndef GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#include "gucefASSETSTORE_CLocalAssetStoreService.h"
#define GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#define GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef TESTHOOKSUPPORT_H
#include "TestHookSupport.h"
#define TESTHOOKSUPPORT_H
#endif /* TESTHOOKSUPPORT_H ? */

#include "TestStorePackSourceResolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::CORE;
using namespace GUCEF::ASSETSTORE;
using namespace GUCEF::ASSETSTORECONVERTER;
using namespace HOOKTEST;

namespace {

const char* const Base = "storepacksource";
const char* const Model = "Models/SM_Tri_01.gltf";

/*-------------------------------------------------------------------------*/

/** One call of a resolver on the thread of a task */
class CResolverCall : public CTaskConsumer
{
    public:

    enum ECall
    {
        CALL_TRACE ,
        CALL_RESOLVE ,
        CALL_FETCH ,
        CALL_MAKE_INTERMEDIATE ,
        CALL_SUGGEST
    };

    static const CString TaskType;

    ECall call;
    CString mount;
    CString path;
    bool exactFile;
    ASSETCONVERTER::CPackProjectLink link;
    ASSETCONVERTER::CPackProjectItem item;
    ASSETCONVERTER::CIPackBuildObserver* observer;
    bool answer;
    CString reason;
    ASSETCONVERTER::CPackBuildSource source;
    ASSETCONVERTER::TPackBuildSourceCandidateVector candidates;

    explicit CResolverCall( ASSETCONVERTER::CIPackBuildSourceResolver& resolver );

    virtual ~CResolverCall() GUCEF_VIRTUAL_OVERRIDE;

    virtual CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTaskEnded( CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;

    bool HasEnded( void ) const;

    private:

    ASSETCONVERTER::CIPackBuildSourceResolver& m_resolver;
    mutable MT::CMutex m_lock;
    bool m_ended;
};

typedef CTSharedPtr< CResolverCall, MT::CMutex > TResolverCallPtr;

const CString CResolverCall::TaskType = "StorePackSourceResolverCall";

/*-------------------------------------------------------------------------*/

CResolverCall::CResolverCall( ASSETCONVERTER::CIPackBuildSourceResolver& resolver )
    : CTaskConsumer()
    , call( CALL_TRACE )
    , mount( "store" )
    , path()
    , exactFile( false )
    , link()
    , item()
    , observer( GUCEF_NULL )
    , answer( false )
    , reason()
    , source()
    , candidates()
    , m_resolver( resolver )
    , m_lock()
    , m_ended( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CResolverCall::~CResolverCall()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CString
CResolverCall::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

const CString&
CResolverCall::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

bool
CResolverCall::OnTaskCycle( CTaskPtr )
{GUCEF_TRACE;

    try
    {
        switch ( call )
        {
            case CALL_TRACE:                answer = m_resolver.Trace( mount, path, exactFile, link, reason ); break;
            case CALL_RESOLVE:              answer = m_resolver.Resolve( link, source ); break;
            case CALL_FETCH:                answer = m_resolver.Fetch( link, observer, source ); break;
            case CALL_MAKE_INTERMEDIATE:    answer = m_resolver.MakeIntermediate( link, observer, source ); break;
            case CALL_SUGGEST:              answer = m_resolver.Suggest( item, 5, candidates ); break;
        }
    }
    catch ( ... )
    {
        reason = "exception";
        answer = false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CResolverCall::OnTaskEnded( CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_ended = true;
    }
    CTaskConsumer::OnTaskEnded( task, wasForced );
}

/*-------------------------------------------------------------------------*/

bool
CResolverCall::HasEnded( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_ended;
}

/*-------------------------------------------------------------------------*/

/** Asks to stop from the start */
class CCancellingObserver : public ASSETCONVERTER::CIPackBuildObserver
{
    public:

    CCancellingObserver( void );

    virtual ~CCancellingObserver() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsCancelRequested( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnStepStateChanged( const CString& stepId, ASSETCONVERTER::EPackBuildStepState state, const CString& text ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnProgress( UInt32 stepsDone, UInt32 stepsTotal, const CString& activity ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

CCancellingObserver::CCancellingObserver( void )
    : ASSETCONVERTER::CIPackBuildObserver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCancellingObserver::~CCancellingObserver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCancellingObserver::IsCancelRequested( void )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CCancellingObserver::OnStepStateChanged( const CString&, ASSETCONVERTER::EPackBuildStepState, const CString& )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CCancellingObserver::OnProgress( UInt32, UInt32, const CString& )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

/** Runs the call as a task while this thread pulses, as a program with a local service does */
bool
Run( const TResolverCallPtr& call )
{GUCEF_TRACE;

    ThreadPoolPtr pool = CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "StorePackSourceResolverTest" );
    if ( pool.IsNULL() || pool->StartTaskWithConsumer( call ).HasNoFuture() )
        return false;
    for ( UInt32 waited=0; waited<120000 && !call->HasEnded(); waited+=5 )
        PumpFor( 5 );
    return call->HasEnded();
}

/*-------------------------------------------------------------------------*/

bool
Trace( ASSETCONVERTER::CIPackBuildSourceResolver& resolver, const CString& path, bool exactFile, ASSETCONVERTER::CPackProjectLink& link, CString& reason )
{GUCEF_TRACE;

    TResolverCallPtr call( GUCEF_NEW CResolverCall( resolver ) );
    call->path = path;
    call->exactFile = exactFile;
    if ( !Run( call ) )
        return false;
    link = call->link;
    reason = call->reason;
    return call->answer;
}

/*-------------------------------------------------------------------------*/

bool
Ask( ASSETCONVERTER::CIPackBuildSourceResolver& resolver, CResolverCall::ECall what, const ASSETCONVERTER::CPackProjectLink& link, ASSETCONVERTER::CPackBuildSource& source, ASSETCONVERTER::CIPackBuildObserver* observer = GUCEF_NULL )
{GUCEF_TRACE;

    TResolverCallPtr call( GUCEF_NEW CResolverCall( resolver ) );
    call->call = what;
    call->link = link;
    call->observer = observer;
    if ( !Run( call ) )
        return false;
    source = call->source;
    if ( !source.GetReason().IsNULLOrEmpty() )
        GUCEF_LOG( LOGLEVEL_NORMAL, "StorePackSourceResolverTest: " << source.GetReason() );
    return call->answer;
}

/*-------------------------------------------------------------------------*/

bool
LoadPlugin( const CString& name )
{GUCEF_TRACE;

    CPluginControl& pluginControl = CCoreGlobal::Instance()->GetPluginControl();
    #ifdef GUCEF_DEBUG_MODE
    return pluginControl.AddPluginFromDir( "$MODULEDIR$/" + name + "_d", "StorePackSourceResolverTest", true ) ||
           pluginControl.AddPluginFromDir( "$MODULEDIR$/" + name, "StorePackSourceResolverTest", true );
    #else
    return pluginControl.AddPluginFromDir( "$MODULEDIR$/" + name, "StorePackSourceResolverTest", true ) ||
           pluginControl.AddPluginFromDir( "$MODULEDIR$/" + name + "_d", "StorePackSourceResolverTest", true );
    #endif
}

/*-------------------------------------------------------------------------*/

CString
GetText( const CDataNode* node, const CString& name )
{GUCEF_TRACE;

    return GUCEF_NULL == node ? CString() : node->GetAttributeValueOrChildValueByName( name ).AsString( CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

/** A configuration of a store below the folder, as "local" makes it */
void
MakeConfiguration( const CString& locationFolder, CPipelineConverterHook& hook, CAssetStoreServiceConfig& config )
{GUCEF_TRACE;

    config.implementationId = CAssetStoreServiceConfig::LocalImplementationId;
    config.primaryStore.locations.clear();
    CAssetStorageLocation main;
    main.locationId = CPrimaryAssetStoreSettings::DefaultLocationId;
    main.name = "Main";
    main.vfsRoot = locationFolder;
    config.primaryStore.locations.push_back( main );
    config.primaryStore.defaultLocationId = main.locationId;
    config.primaryStore.database.backendName = "vfstables";
    config.primaryStore.database.database = locationFolder + "/catalogue";
    config.primaryStore.database.backendOptions.SetAllowMultipleValues( false );
    config.primaryStore.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
    config.loadDownloadQueue = false;
    config.startDownloads = false;
    config.converterHook = &hook;
}

/*-------------------------------------------------------------------------*/

/** Makes a source pack, takes it into the store and gives its folder below the areas */
bool
AddPack( CPrimaryAssetStore& store, const CString& name, const CString& licence, UInt32 modelCount, const CString& sourceId, CAssetPackRecord& pack )
{GUCEF_TRACE;

    const CString folder = CString( Base ) + "/source/" + name;
    if ( !WriteGltfPack( folder, name, licence, modelCount ) )
        return false;
    CAssetIngestRequest ingest;
    ingest.sourceId = sourceId;
    if ( "disk" != sourceId )
        ingest.itemId = "item-" + name;
    ingest.contentPath = folder;
    ingest.keep = "both";
    CAssetIngestResult ingested;
    const TAssetStoreStatus status = store.Ingest( ingest, ingested );
    if ( ASSETSTORE_STATUS_OK != status || ingested.packId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "StorePackSourceResolverTest: the ingest ended " << AssetStoreStatusToString( status ) << ": " << ingested.message );
        return false;
    }
    return ASSETSTORE_STATUS_OK == store.GetPack( ingested.packId, pack );
}

/*-------------------------------------------------------------------------*/

} /* namespace */

/*-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformStorePackSourceResolverTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetStoreConverterHook.StorePackSourceResolver" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    ASSETCONVERTER::CAssetPluginRegistry& plugins = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
    ASSETCONVERTER::TAssetCookerPtr ogreCooker;
    if ( !plugins.TryGetCooker( "ogre", ogreCooker ) )
        LoadPlugin( "assetcookerOGRE" );
    const bool cooker = plugins.TryGetCooker( "ogre", ogreCooker );
    const CString onDisk = MountFreshDirectory( "storepacksource", Base );
    const CString root = CString( Base ) + "/main";
    vfs.CreateDir( root );
    CString folder;
    CString unlicensed;
    CAssetPackRecord shapes;
    {
    CPipelineConverterHook hook;
    CConverterHookSettings hookSettings = hook.GetSettings();
    hookSettings.cookTarget = "ogre";
    hook.SetSettings( hookSettings );
    CAssetStoreServiceConfig config;
    MakeConfiguration( root, hook, config );
    CLocalAssetStoreService service( config );
    CStorePackSourceResolver resolver( service, "store" );

    GUCEF_TESTFW_TESTCASE( "Links picked in the original, the intermediate and the cooked stage trace to the same original" )
        try
        {
            ASSERT_TRUE( cooker );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.Open() );
            CPrimaryAssetStore& store = *service.GetPrimaryStore();
            ASSERT_TRUE( AddPack( store, "Shapes", "{ \"name\": \"CC BY 4.0\" }", 2, "disk", shapes ) );
            folder = CPackStorageLayout( shapes.m_rootPath ).GetPackFolder();
            ASSERT_TRUE( vfs.FileExists( root + "/original/" + folder + "/" + Model ) );
            const CString digest = ASSETCONVERTER::CContentHash::HashFile( root + "/original/" + folder + "/" + Model );

            CString reason;
            ASSETCONVERTER::CPackProjectLink original;
            ASSERT_TRUE( Trace( resolver, "original/" + folder + "/" + Model, false, original, reason ) );
            ASSERT_TRUE( "store" == original.GetMount() && folder == original.GetSourcePack() && Model == original.GetAssetPath() && digest == original.GetSha256() );
            ASSERT_TRUE( ASSETCONVERTER::PACKASSETSTAGE_ORIGINAL == original.GetPickedStage() && "CC BY 4.0" == original.GetLicence() );

            ASSETCONVERTER::CPackProjectLink link;
            ASSERT_TRUE( Trace( resolver, "intermediate/" + folder + "/Models/SM_Tri_01.gltf", false, link, reason ) );
            ASSERT_TRUE( folder == link.GetSourcePack() && Model == link.GetAssetPath() && digest == link.GetSha256() && "CC BY 4.0" == link.GetLicence() );
            ASSERT_TRUE( ASSETCONVERTER::PACKASSETSTAGE_INTERMEDIATE == link.GetPickedStage() && link.GetPickedTarget().IsNULLOrEmpty() );

            // every cooked file that belongs to this model alone, by its path below the store and by its VFS path
            VFS::CVFS::TStringVector cooked;
            vfs.GetFileList( cooked, root + "/gucef-ogre3d/" + folder, true, true, CString::EmptyStringSet, GUCEF_UINT32MAX );
            UInt32 meshes = 0;
            UInt32 others = 0;
            for ( size_t f=0; f<cooked.size(); ++f )
            {
                if ( cooked[ f ].HasSubstr( "SM_Tri_01" ) < 0 )
                    continue;
                CString below;
                ASSERT_TRUE( ASSETCONVERTER::CVfsPaths::MakeRelative( root, cooked[ f ], below ) );
                ASSERT_TRUE( Trace( resolver, 0 == ( f % 2 ) ? below : cooked[ f ], false, link, reason ) );
                ASSERT_TRUE( folder == link.GetSourcePack() && Model == link.GetAssetPath() && digest == link.GetSha256() );
                ASSERT_TRUE( ASSETCONVERTER::PACKASSETSTAGE_COOKED == link.GetPickedStage() && "ogre" == link.GetPickedTarget() && below == link.GetPickedPath() );
                meshes += cooked[ f ].EndsWith( ".mesh" ) ? 1 : 0;
                others += cooked[ f ].EndsWith( ".mesh" ) ? 0 : 1;
            }
            ASSERT_TRUE( meshes > 0 && others > 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A traced link resolves to the original, its current intermediate and the cooked files of the engine" )
        try
        {
            ASSETCONVERTER::CPackProjectLink link;
            CString reason;
            ASSERT_TRUE( Trace( resolver, "original/" + folder + "/" + Model, false, link, reason ) );
            ASSETCONVERTER::CPackBuildSource source;
            ASSERT_TRUE( Ask( resolver, CResolverCall::CALL_RESOLVE, link, source ) );
            ASSERT_TRUE( ASSETCONVERTER::PACKSOURCEAVAILABILITY_AVAILABLE == source.GetAvailability() && link.GetSha256() == source.GetOriginalSha256() );
            ASSERT_TRUE( root + "/original/" + folder + "/" + Model == source.GetOriginalVfsPath() && vfs.GetFileSize( source.GetOriginalVfsPath() ) == source.GetOriginalSize() );
            ASSERT_TRUE( root + "/intermediate/" + folder == source.GetIntermediateVfsFolder() && source.GetIntermediateVfsPath().EndsWith( ".gltf" ) && vfs.FileExists( source.GetIntermediateVfsPath() ) );
            ASSERT_FALSE( source.IsIntermediateStale() );
            ASSERT_TRUE( "CC BY 4.0" == source.GetLicence() );
            const CDataNode* ogre = source.GetCooked().FindChild( "ogre" );
            ASSERT_TRUE( GUCEF_NULL != ogre );
            ASSERT_TRUE( vfs.FileExists( GetText( ogre, "vfsPath" ) ) && "false" == GetText( ogre, "stale" ) );
            ASSERT_TRUE( 64 == GetText( ogre, "settingsHash" ).Length() && folder == GetText( ogre, "resourcePath" ) && "0" != GetText( ogre, "cookerVersion" ) );

            // the values survive a document
            CDataNode document;
            ASSERT_TRUE( source.Serialize( document ) );
            ASSETCONVERTER::CPackBuildSource read;
            ASSERT_TRUE( read.Deserialize( document ) );
            ASSERT_TRUE( read.GetLink().GetAssetPath() == source.GetLink().GetAssetPath() && read.GetAvailability() == source.GetAvailability() && read.GetOriginalSha256() == source.GetOriginalSha256() &&
                         read.GetOriginalSize() == source.GetOriginalSize() && read.GetIntermediateVfsPath() == source.GetIntermediateVfsPath() && GUCEF_NULL != read.GetCooked().FindChild( "ogre" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A folder resolver traces the same store without its service" )
        try
        {
            ASSETCONVERTER::CPackBuildFolderSourceResolver folders;
            ASSETCONVERTER::CPackProjectMount mount;
            mount.SetName( "store" );
            mount.SetKind( ASSETCONVERTER::PACKMOUNTKIND_FOLDER );
            folders.AddRoot( mount, root );
            ASSETCONVERTER::CPackProjectLink viaService, viaFolder;
            CString reason;
            const char* const picks[] = { "original/", "intermediate/", "gucef-ogre3d/" };
            for ( UInt32 p=0; p<3; ++p )
            {
                CString pick = CString( picks[ p ] ) + folder + "/" + Model;
                if ( 2 == p )
                {
                    ASSETCONVERTER::CPackBuildSource source;
                    ASSERT_TRUE( folders.Resolve( viaFolder, source ) && GUCEF_NULL != source.GetCooked().FindChild( "ogre" ) );
                    ASSERT_TRUE( ASSETCONVERTER::CVfsPaths::MakeRelative( root, GetText( source.GetCooked().FindChild( "ogre" ), "vfsPath" ), pick ) );
                }
                ASSERT_TRUE( Trace( resolver, pick, false, viaService, reason ) && folders.Trace( "store", pick, false, viaFolder, reason ) );
                ASSERT_TRUE( viaService.GetSourcePack() == viaFolder.GetSourcePack() && viaService.GetAssetPath() == viaFolder.GetAssetPath() && viaService.GetSha256() == viaFolder.GetSha256() &&
                             viaService.GetPickedStage() == viaFolder.GetPickedStage() && viaService.GetPickedTarget() == viaFolder.GetPickedTarget() && viaService.GetPickedPath() == viaFolder.GetPickedPath() );
            }
            // a file outside of the areas is its own original
            ASSERT_TRUE( WriteVfsFile( root + "/notes/readme.txt", CString( "text" ) ) );
            ASSERT_TRUE( folders.Trace( "store", "notes/readme.txt", false, viaFolder, reason ) );
            ASSERT_TRUE( viaFolder.GetSourcePack().IsNULLOrEmpty() && "notes/readme.txt" == viaFolder.GetAssetPath() && ASSETCONVERTER::PACKASSETSTAGE_ORIGINAL == viaFolder.GetPickedStage() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A cooked file without records, a file two models share and a file outside of the source packs are refused with their reason" )
        try
        {
            const CString stray = "gucef-ogre3d/" + folder + "/stray/unknown.mesh";
            ASSERT_TRUE( WriteVfsFile( root + "/" + stray, CString( "bytes" ) ) );
            ASSETCONVERTER::CPackProjectLink link;
            CString reason;
            ASSERT_FALSE( Trace( resolver, stray, false, link, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "unknown.mesh" ) >= 0 && !link.IsLinked() );
            // not even as an exact file: the store has no original to record for it
            ASSERT_FALSE( Trace( resolver, stray, true, link, reason ) );
            ASSERT_FALSE( Trace( resolver, "notes/readme.txt", false, link, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "not in a source pack" ) >= 0 );
            ASSERT_FALSE( Trace( resolver, "original/" + folder + "/Models/absent.gltf", false, link, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "absent.gltf" ) >= 0 );

            // of a folder the person can still take the bytes
            ASSETCONVERTER::CPackBuildFolderSourceResolver folders;
            ASSETCONVERTER::CPackProjectMount mount;
            mount.SetName( "files" );
            mount.SetKind( ASSETCONVERTER::PACKMOUNTKIND_FOLDER );
            folders.AddRoot( mount, root );
            ASSERT_FALSE( folders.Trace( "files", stray, false, link, reason ) );
            ASSERT_TRUE( folders.Trace( "files", stray, true, link, reason ) );
            ASSERT_TRUE( link.IsExactFile() && stray == link.GetAssetPath() && link.GetSourcePack().IsNULLOrEmpty() );
            ASSERT_FALSE( folders.Trace( "other", stray, true, link, reason ) );

            // two cache entries that name the same file
            const CString cache = root + "/intermediate/" + folder;
            ASSETCONVERTER::CAssetCacheEntry entry;
            for ( UInt32 m=1; m<=2; ++m )
            {
                const CString path = ASSETCONVERTER::CAssetCacheEntry::GetEntryPath( cache, "Models/SM_Tri_0" + ToString( m ) + ".gltf" );
                ASSERT_TRUE( entry.Load( path ) );
                ASSETCONVERTER::CConversionReportFile file;
                file.path = root + "/" + stray;
                file.profile = "desktop";
                file.target = "ogre";
                entry.m_files.push_back( file );
                ASSERT_TRUE( entry.Save( path ) );
            }
            ASSERT_FALSE( Trace( resolver, stray, false, link, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "SM_Tri_01" ) >= 0 && reason.HasSubstr( "SM_Tri_02" ) >= 0 );
            ASSERT_TRUE( vfs.DeleteFile( root + "/" + stray, true ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A changed original is told and makes its outputs stale; the store makes the intermediate again" )
        try
        {
            ASSETCONVERTER::CPackProjectLink link;
            CString reason;
            const CString path = root + "/original/" + folder + "/" + Model;
            ASSERT_TRUE( Trace( resolver, "original/" + folder + "/" + Model, false, link, reason ) );
            ASSERT_TRUE( WriteVfsFile( path, MakeTriangleGltf( "SM_Tri_01", "tex.png", "changed" ) ) );
            ASSETCONVERTER::CPackBuildSource source;
            ASSERT_TRUE( Ask( resolver, CResolverCall::CALL_RESOLVE, link, source ) );
            ASSERT_TRUE( ASSETCONVERTER::PACKSOURCEAVAILABILITY_CHANGED == source.GetAvailability() && source.GetOriginalSha256() != link.GetSha256() && !source.GetReason().IsNULLOrEmpty() );
            ASSERT_TRUE( source.IsIntermediateStale() && GUCEF_NULL != source.GetCooked().FindChild( "ogre" ) && "true" == GetText( source.GetCooked().FindChild( "ogre" ), "stale" ) );

            // cancelled at once: nothing is waited for
            CCancellingObserver cancelling;
            ASSERT_FALSE( Ask( resolver, CResolverCall::CALL_MAKE_INTERMEDIATE, link, source, &cancelling ) );
            ASSERT_TRUE( source.GetReason().HasSubstr( "Cancelled" ) >= 0 );
            PumpFor( 500 );

            ASSERT_TRUE( Trace( resolver, "original/" + folder + "/" + Model, false, link, reason ) );
            ASSERT_TRUE( Ask( resolver, CResolverCall::CALL_MAKE_INTERMEDIATE, link, source ) );
            ASSERT_TRUE( ASSETCONVERTER::PACKSOURCEAVAILABILITY_AVAILABLE == source.GetAvailability() && !source.IsIntermediateStale() && vfs.FileExists( source.GetIntermediateVfsPath() ) );
            ASSERT_TRUE( ReadVfsText( source.GetIntermediateVfsPath() ).ByteSize() > 1 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An original that is gone is known from the catalogue and the records of its conversion" )
        try
        {
            const CString path = root + "/original/" + folder + "/Models/SM_Tri_02.gltf";
            const CString digest = ASSETCONVERTER::CContentHash::HashFile( path );
            ASSETCONVERTER::CPackProjectLink link;
            ASSETCONVERTER::CPackProjectLink cooked;
            CString reason;
            ASSERT_TRUE( vfs.DeleteFile( path, true ) && !vfs.FileExists( path ) );
            ASSERT_TRUE( Trace( resolver, "original/" + folder + "/Models/SM_Tri_02.gltf", false, link, reason ) );
            ASSERT_TRUE( digest == link.GetSha256() && "Models/SM_Tri_02.gltf" == link.GetAssetPath() && "CC BY 4.0" == link.GetLicence() );
            ASSERT_TRUE( Trace( resolver, "intermediate/" + folder + "/Models/SM_Tri_02.gltf", false, cooked, reason ) );
            ASSERT_TRUE( digest == cooked.GetSha256() && "Models/SM_Tri_02.gltf" == cooked.GetAssetPath() );
            ASSETCONVERTER::CPackBuildSource source;
            ASSERT_TRUE( Ask( resolver, CResolverCall::CALL_RESOLVE, link, source ) );
            ASSERT_TRUE( ASSETCONVERTER::PACKSOURCEAVAILABILITY_UNAVAILABLE == source.GetAvailability() && source.GetOriginalVfsPath().IsNULLOrEmpty() && digest == source.GetOriginalSha256() && !source.GetReason().IsNULLOrEmpty() );
            ASSERT_FALSE( Ask( resolver, CResolverCall::CALL_FETCH, link, source ) );
            ASSERT_TRUE( source.GetReason().HasSubstr( "online store" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An original from an online store that is gone can be fetched; the reason of the store arrives when it refuses" )
        try
        {
            CAssetPackRecord pack;
            ASSERT_TRUE( AddPack( *service.GetPrimaryStore(), "Online", "{ \"name\": \"CC BY 4.0\" }", 1, "teststore", pack ) );
            const CString online = CPackStorageLayout( pack.m_rootPath ).GetPackFolder();
            ASSETCONVERTER::CPackProjectLink link;
            CString reason;
            ASSERT_TRUE( Trace( resolver, "original/" + online + "/" + Model, false, link, reason ) );
            ASSETCONVERTER::CPackBuildSource source;
            ASSERT_TRUE( Ask( resolver, CResolverCall::CALL_FETCH, link, source ) );
            ASSERT_TRUE( vfs.DeleteFile( root + "/original/" + online + "/" + Model, true ) );
            ASSERT_TRUE( Ask( resolver, CResolverCall::CALL_RESOLVE, link, source ) );
            ASSERT_TRUE( ASSETCONVERTER::PACKSOURCEAVAILABILITY_FETCHABLE == source.GetAvailability() && link.GetSha256() == source.GetOriginalSha256() );
            ASSERT_FALSE( Ask( resolver, CResolverCall::CALL_FETCH, link, source ) );
            ASSERT_TRUE( source.GetReason().HasSubstr( "teststore" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The refusal of the converter for a source pack without a licence reaches the source, which stays available for the build" )
        try
        {
            CAssetPackRecord pack;
            ASSERT_TRUE( AddPack( *service.GetPrimaryStore(), "Unlicensed", "{ \"name\": \"All rights reserved, no use\", \"spdx\": \"\" }", 1, "teststore", pack ) );
            unlicensed = CPackStorageLayout( pack.m_rootPath ).GetPackFolder();
            ASSETCONVERTER::CPackProjectLink link;
            CString reason;
            ASSERT_TRUE( Trace( resolver, "original/" + unlicensed + "/" + Model, false, link, reason ) );
            ASSETCONVERTER::CPackBuildSource source;
            const bool made = Ask( resolver, CResolverCall::CALL_MAKE_INTERMEDIATE, link, source );
            ASSERT_TRUE( ASSETCONVERTER::PACKSOURCEAVAILABILITY_AVAILABLE == source.GetAvailability() );
            ASSERT_TRUE( !made && source.GetIntermediateVfsPath().IsNULLOrEmpty() );
            ASSERT_TRUE( source.GetReason().HasSubstr( "icence" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The search of the store suggests sources by the name of the file in the pack" )
        try
        {
            TResolverCallPtr call( GUCEF_NEW CResolverCall( resolver ) );
            call->call = CResolverCall::CALL_SUGGEST;
            call->item.SetId( "item" );
            call->item.SetType( "model" );
            ASSETCONVERTER::CPackProjectPlacement placement;
            placement.SetPath( "ui/sm_tri_01.mesh" );
            call->item.GetPlacements().push_back( placement );
            ASSERT_TRUE( Run( call ) && call->answer && !call->candidates.empty() );
            bool found = false;
            for ( size_t c=0; c<call->candidates.size(); ++c )
            {
                const ASSETCONVERTER::CPackBuildSourceCandidate& candidate = call->candidates[ c ];
                ASSERT_TRUE( "model" == candidate.GetKind() && candidate.GetLink().IsLinked() && candidate.GetScore() >= 0.0 && candidate.GetScore() <= 1.0 );
                found = found || ( folder == candidate.GetLink().GetSourcePack() && Model == candidate.GetLink().GetAssetPath() );
            }
            ASSERT_TRUE( found );

            ASSETCONVERTER::CPackBuildFolderSourceResolver folders;
            ASSETCONVERTER::CPackProjectMount mount;
            mount.SetName( "files" );
            mount.SetKind( ASSETCONVERTER::PACKMOUNTKIND_FOLDER );
            folders.AddRoot( mount, root );
            ASSETCONVERTER::TPackBuildSourceCandidateVector candidates;
            ASSERT_TRUE( folders.Suggest( call->item, 2, candidates ) && !candidates.empty() && candidates.size() <= 2 );
            ASSERT_TRUE( 1.0 == candidates[ 0 ].GetScore() && "SM_Tri_01.gltf" == candidates[ 0 ].GetName() && 64 == candidates[ 0 ].GetLink().GetSha256().Length() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Another mount is not answered for" )
        try
        {
            ASSETCONVERTER::CPackProjectLink link;
            link.SetMount( "elsewhere" );
            link.SetAssetPath( "a.png" );
            ASSETCONVERTER::CPackBuildSource source;
            ASSERT_FALSE( Ask( resolver, CResolverCall::CALL_RESOLVE, link, source ) );
            ASSERT_FALSE( source.GetReason().IsNULLOrEmpty() );
            service.Close();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    }

    GUCEF_TESTFW_TESTCASE( "A program without a store service opens a store by its folder and builds links with it" )
        try
        {
            ASSERT_TRUE( CStorePackConnection::IsRemoteAddress( "server:4711" ) && CStorePackConnection::IsRemoteAddress( "10.0.0.1:80" ) );
            ASSERT_FALSE( CStorePackConnection::IsRemoteAddress( "folder" ) || CStorePackConnection::IsRemoteAddress( "/a/b:80" ) || CStorePackConnection::IsRemoteAddress( "C:\\store" ) ||
                          CStorePackConnection::IsRemoteAddress( ":80" ) || CStorePackConnection::IsRemoteAddress( "server:http" ) );
            CStorePackConnection connection;
            CString reason;
            ASSERT_FALSE( connection.Open( onDisk + "/absent", CString::Empty, reason ) );
            ASSERT_TRUE( !reason.IsNULLOrEmpty() && GUCEF_NULL == connection.GetService() );
            // a folder of files is not a store, and no catalogue is made in it
            ASSERT_FALSE( connection.Open( onDisk + "/source", CString::Empty, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "catalogue" ) >= 0 && !vfs.DirExists( CString( Base ) + "/source/catalogue" ) );
            ASSERT_FALSE( connection.Open( onDisk + "/main", onDisk + "/absent.json", reason ) );
            ASSERT_TRUE( reason.HasSubstr( "absent.json" ) >= 0 );
            // a device that is not paired
            ASSERT_FALSE( connection.Open( "127.0.0.1:9", CString::Empty, reason ) );
            ASSERT_TRUE( !reason.IsNULLOrEmpty() && GUCEF_NULL == connection.GetRemoteFiles() );

            ASSERT_TRUE( connection.Open( onDisk + "/main", CString::Empty, reason ) );
            ASSERT_TRUE( GUCEF_NULL != connection.GetService() );
            if ( GUCEF_NULL != connection.GetService() )
            {
                CStorePackSourceResolver resolver( *connection.GetService(), "store" );
                ASSETCONVERTER::CPackProjectLink link;
                ASSERT_TRUE( Trace( resolver, "original/" + folder + "/" + Model, false, link, reason ) );
                ASSERT_TRUE( folder == link.GetSourcePack() && Model == link.GetAssetPath() && "CC BY 4.0" == link.GetLicence() );

                // a store that is open for pack builds alone converts past the licence rules of the store
                ASSETCONVERTER::CPackBuildSource source;
                ASSERT_TRUE( Trace( resolver, "original/" + unlicensed + "/" + Model, false, link, reason ) );
                ASSERT_TRUE( Ask( resolver, CResolverCall::CALL_MAKE_INTERMEDIATE, link, source ) );
                ASSERT_TRUE( vfs.FileExists( source.GetIntermediateVfsPath() ) );
            }
            connection.Close();
            ASSERT_TRUE( GUCEF_NULL == connection.GetService() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    UnmountDirectory( "storepacksource" );
    ogreCooker.Unlink();
    CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "StorePackSourceResolverTest" );
}

/*-------------------------------------------------------------------------*/
