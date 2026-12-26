/*
 *  AssetStoreConverterHook_TestApp: Tests of a pack built from a store with the converter and the cookers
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

#include <algorithm>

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

#include "TestStorePackBuild.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::CORE;
using namespace GUCEF::ASSETSTORE;
using namespace GUCEF::ASSETSTORECONVERTER;
using namespace GUCEF::ASSETCONVERTER;
using namespace HOOKTEST;

namespace {

const char* const Base = "storepackbuild";
const char* const Model = "Models/SM_Tri_01.gltf";
const char* const OgreVariant = "desktop/ogre";
const char* const NextVariant = "desktop/next";

/*-------------------------------------------------------------------------*/

/** Plans and builds on the thread of a task, as a program with a local store service does */
class CBuildCall : public CTaskConsumer
{
    public:

    static const CString TaskType;

    CPackBuildPlanRequest request;
    CPackBuildPlan plan;
    bool runs;
    CPackBuildRunOptions options;
    TPackBuildRecordVector records;
    TPackProjectProblemVector problems;
    bool planned;
    bool built;

    CBuildCall( void );

    virtual ~CBuildCall() GUCEF_VIRTUAL_OVERRIDE;

    virtual CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTaskEnded( CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;

    bool HasEnded( void ) const;

    private:

    mutable MT::CMutex m_lock;
    bool m_ended;
};

typedef CTSharedPtr< CBuildCall, MT::CMutex > TBuildCallPtr;

const CString CBuildCall::TaskType = "StorePackBuildCall";

/*-------------------------------------------------------------------------*/

CBuildCall::CBuildCall( void )
    : CTaskConsumer()
    , request()
    , plan()
    , runs( false )
    , options()
    , records()
    , problems()
    , planned( false )
    , built( false )
    , m_lock()
    , m_ended( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBuildCall::~CBuildCall()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CString
CBuildCall::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

const CString&
CBuildCall::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

bool
CBuildCall::OnTaskCycle( CTaskPtr )
{GUCEF_TRACE;

    try
    {
        CPackBuildPlanner planner;
        planned = planner.Plan( request, plan );
        if ( runs && planned )
        {
            CPackBuildRunRequest run;
            run.SetProject( request.GetProject() );
            run.SetPlan( &plan );
            run.SetProfiles( request.GetProfiles() );
            run.SetResolver( request.GetResolver() );
            run.SetCache( request.GetCache() );
            run.SetOptions( options );
            CPackBuildRun build;
            built = build.Run( run, records, problems );
        }
    }
    catch ( ... )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeStepFailed, "exception" ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBuildCall::OnTaskEnded( CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_ended = true;
    }
    CTaskConsumer::OnTaskEnded( task, wasForced );
}

/*-------------------------------------------------------------------------*/

bool
CBuildCall::HasEnded( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_ended;
}

/*-------------------------------------------------------------------------*/

void
LogProblems( const TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    for ( size_t p=0; p<problems.size(); ++p )
        GUCEF_LOG( LOGLEVEL_NORMAL, "StorePackBuildTest: " << PackProblemSeverityToString( problems[ p ].GetSeverity() ) << " " << problems[ p ].GetCode() << " " << problems[ p ].GetItemId() << " " << problems[ p ].GetVariant() << ": " << problems[ p ].GetText() );
}

/*-------------------------------------------------------------------------*/

bool
LoadPlugin( const CString& name )
{GUCEF_TRACE;

    CPluginControl& pluginControl = CCoreGlobal::Instance()->GetPluginControl();
    return pluginControl.AddPluginFromDir( "$MODULEDIR$/" + name + "_d", "StorePackBuildTest", true ) ||
           pluginControl.AddPluginFromDir( "$MODULEDIR$/" + name, "StorePackBuildTest", true );
}

/*-------------------------------------------------------------------------*/

/** Every file below a folder with its digest */
void
ReadFolder( const CString& folder, CDataNode& files )
{GUCEF_TRACE;

    files = CDataNode( "files", GUCEF_DATATYPE_OBJECT );
    VFS::CVFS::TStringVector paths;
    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( paths, folder, true, true, CString::EmptyStringSet, GUCEF_UINT32MAX );
    for ( size_t p=0; p<paths.size(); ++p )
        files.SetAttribute( paths[ p ], CContentHash::HashFile( paths[ p ] ) );
}

/*-------------------------------------------------------------------------*/

bool
IsSameFolder( const CString& folder, const CDataNode& files )
{GUCEF_TRACE;

    CDataNode present;
    ReadFolder( folder, present );
    return CCanonicalJson::Hash( present ) == CCanonicalJson::Hash( files );
}

/*-------------------------------------------------------------------------*/

/** A store with one converted and cooked source pack, and a project with the model of it for both engines */
class CStoreRig
{
    public:

    CString root;
    CString folder;          /**< of the source pack below the areas */
    CPackProject project;
    CPlatformProfileRegistry profiles;
    CPackBuildFolderSourceResolver folders;
    CPackBuildCache cache;
    CPackBuildPlan plan;
    TPackBuildRecordVector records;
    TPackProjectProblemVector problems;
    CIPackBuildSourceResolver* resolver;

    explicit CStoreRig( const CString& storeRoot );

    ~CStoreRig();

    bool SetUp( const CString& sourcePack );

    CPackBuildPlanRequest MakeRequest( const CString& variant );

    bool Plan( const CString& variant = CString::Empty );

    bool Build( const CString& outputFolder, const CString& variant = CString::Empty );

    const CPackBuildStep* FindStep( const CString& operation, const CString& variant ) const;

    CPackProjectPlacement& GetPlacement( void );

    private:

    CStoreRig( const CStoreRig& src );              /**< not implemented */
    CStoreRig& operator=( const CStoreRig& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

CStoreRig::CStoreRig( const CString& storeRoot )
    : root( storeRoot )
    , folder()
    , project()
    , profiles()
    , folders()
    , cache()
    , plan()
    , records()
    , problems()
    , resolver( GUCEF_NULL )
{GUCEF_TRACE;

    resolver = &folders;
}

/*-------------------------------------------------------------------------*/

CStoreRig::~CStoreRig()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectPlacement&
CStoreRig::GetPlacement( void )
{GUCEF_TRACE;

    return project.GetItems()[ 0 ].GetPlacements()[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CStoreRig::SetUp( const CString& sourcePack )
{GUCEF_TRACE;

    folder = sourcePack;
    CPackProjectMount mount;
    mount.SetName( "store" );
    mount.SetKind( PACKMOUNTKIND_ASSET_STORE );
    folders.AddRoot( mount, root );
    folders.SetAreaTarget( "gucef-ogre3d", "ogre" );
    folders.SetAreaTarget( "gucef-ogrenext", "ogrenext" );

    const char* const engines[] = { "ogre", "ogrenext", "none" };
    for ( UInt32 e=0; e<3; ++e )
    {
        CPlatformProfile profile;
        profile.SetId( CString( "test-" ) + engines[ e ] );
        profile.SetDisplayName( profile.GetId() );
        profile.SetDeviceClass( "pc" );
        profile.GetDefaults().SetNodeType( GUCEF_DATATYPE_OBJECT );
        profile.GetDefaults().SetAttribute( "engine", engines[ e ] );
        profile.GetDefaults().SetAttribute( "cookProfile", "desktop" );
        profiles.Register( profile );
    }
    project.SetName( "sample" );
    project.SetTitleId( "000102030405060708090a0b0c0d0e0f" );
    project.GetMounts().push_back( mount );
    CPackProjectTarget target;
    target.SetId( "desktop" );
    const char* const variants[] = { "ogre", "next" };
    CPackProjectPack pack;
    pack.SetId( "base" );
    pack.SetOutputName( "{pack}-{variant}.guppack" );
    pack.GetVariants().push_back( "*/*" );
    pack.SetConfiguration( CDataNode( "configuration", GUCEF_DATATYPE_OBJECT ) );
    pack.GetConfiguration().SetAttribute( "extends", "open" );
    for ( UInt32 v=0; v<2; ++v )
    {
        CPackProjectVariant variant;
        variant.SetId( variants[ v ] );
        variant.SetProfileId( CString( "test-" ) + engines[ v ] );
        target.GetVariants().push_back( variant );
        CPackProjectOutput output;
        output.SetVariant( CString( "desktop/" ) + variants[ v ] );
        output.SetPackId( CString( "100102030405060708090a0b0c0d0e0" ) + ToString( v + 1 ) );
        output.SetGeneration( 1 );
        pack.GetOutputs().push_back( output );
    }
    project.GetTargets().push_back( target );
    project.GetPacks().push_back( pack );
    CPackProjectItem item;
    item.SetId( "triangle" );
    item.SetType( "model" );
    CString reason;
    if ( !folders.Trace( "store", "original/" + folder + "/" + Model, false, item.GetLink(), reason ) )
        return false;
    CPackProjectPlacement placement;
    placement.SetPackId( "base" );
    placement.SetPath( "shapes/triangle/SM_Tri_01.mesh" );
    placement.SetFormat( CPackProjectPlacement::FormatAuto );
    item.GetPlacements().push_back( placement );
    project.GetItems().push_back( item );
    return cache.Open( CString( Base ) + "/cache", 0 );
}

/*-------------------------------------------------------------------------*/

CPackBuildPlanRequest
CStoreRig::MakeRequest( const CString& variant )
{GUCEF_TRACE;

    CPackBuildPlanRequest request;
    request.SetProject( &project );
    request.SetProfiles( &profiles );
    request.SetResolver( resolver );
    request.SetCache( &cache );
    if ( !variant.IsNULLOrEmpty() )
        request.GetVariants().push_back( variant );
    return request;
}

/*-------------------------------------------------------------------------*/

bool
CStoreRig::Plan( const CString& variant )
{GUCEF_TRACE;

    CPackBuildPlanner planner;
    const bool planned = planner.Plan( MakeRequest( variant ), plan );
    LogProblems( plan.GetProblems() );
    for ( size_t s=0; s<plan.GetSteps().size(); ++s )
        GUCEF_LOG( LOGLEVEL_NORMAL, "StorePackBuildTest: step " << plan.GetSteps()[ s ].GetId() << " " << PackBuildStepStateToString( plan.GetSteps()[ s ].GetState() ) << ": " << plan.GetSteps()[ s ].GetReason() );
    return planned;
}

/*-------------------------------------------------------------------------*/

bool
CStoreRig::Build( const CString& outputFolder, const CString& variant )
{GUCEF_TRACE;

    records.clear();
    problems.clear();
    TBuildCallPtr call( GUCEF_NEW CBuildCall() );
    call->request = MakeRequest( variant );
    call->runs = true;
    call->options.SetOutputVfsFolder( outputFolder );
    call->options.SetWritesRecord( true );
    call->options.SetMaxThreads( 2 );
    ThreadPoolPtr pool = CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "StorePackBuildTest" );
    if ( pool.IsNULL() || pool->StartTaskWithConsumer( call ).HasNoFuture() )
        return false;
    for ( UInt32 waited=0; waited<240000 && !call->HasEnded(); waited+=5 )
        PumpFor( 5 );
    if ( !call->HasEnded() )
        return false;
    plan = call->plan;
    records = call->records;
    problems = call->problems;
    LogProblems( plan.GetProblems() );
    LogProblems( problems );
    return call->built;
}

/*-------------------------------------------------------------------------*/

const CPackBuildStep*
CStoreRig::FindStep( const CString& operation, const CString& variant ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<plan.GetSteps().size(); ++s )
        if ( plan.GetSteps()[ s ].GetOperation() == operation && plan.GetSteps()[ s ].GetVariants().end() != std::find( plan.GetSteps()[ s ].GetVariants().begin(), plan.GetSteps()[ s ].GetVariants().end(), variant ) )
            return &plan.GetSteps()[ s ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CString
FindExampleFolder( void )
{GUCEF_TRACE;

    CString dir = RelativePath( "$MODULEDIR$" );
    for ( UInt32 level=0; level<8; ++level )
    {
        const CString path = CombinePath( dir, "tools/AssetConverterLib/data/packprojects/example" );
        if ( DirExists( path ) )
            return path;
        dir = RelativePath( CombinePath( dir, ".." ) );
    }
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
Is( const CPackBuildStep* step, EPackBuildStepState state )
{GUCEF_TRACE;

    return GUCEF_NULL != step && state == step->GetState();
}

/*-------------------------------------------------------------------------*/

bool
MountPack( const CString& descriptionPath, const CString& mountPath )
{GUCEF_TRACE;

    CPackBuildMountDescription description;
    if ( !description.Load( descriptionPath ) )
        return false;
    VFS::CArchiveSettings settings;
    settings.SetArchiveName( mountPath );
    settings.SetArchivePath( CVfsPaths::Join( CVfsPaths::FolderOf( descriptionPath ), description.GetFileName() ) );
    settings.SetMountPath( mountPath );
    settings.SetWriteableRequested( false );
    settings.SetAutoMountSubArchives( false );
    description.ApplyTo( settings );
    return VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( settings );
}

/*-------------------------------------------------------------------------*/

bool
Says( const CPackBuildStep* step, const CString& words )
{GUCEF_TRACE;

    return Is( step, PACKBUILDSTEPSTATE_WILL_RUN ) && step->GetReason().HasSubstr( words ) >= 0;
}

/*-------------------------------------------------------------------------*/

} /* namespace */

/*-------------------------------------------------------------------------*/

#define ERRORHERE GUCEF_TESTFW_ERRORHERE

/** Ends the test case at the first failure: what follows uses the result */
#define REQUIRE( expr ) \
    do { \
        if ( !( expr ) ) \
        { \
            ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #expr, __FILE__, __LINE__ ); \
            throw 1; \
        } \
    } while ( 0 )

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformStorePackBuildTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetStoreConverterHook.StorePackBuild" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CAssetPluginRegistry& plugins = CAssetConverterGlobal::Instance()->GetPluginRegistry();
    TAssetCookerPtr cooker;
    if ( !plugins.TryGetCooker( "ogre", cooker ) )
        LoadPlugin( "assetcookerOGRE" );
    if ( !plugins.TryGetCooker( "ogrenext", cooker ) )
        LoadPlugin( "assetcookerOGRENEXT" );
    LoadPlugin( "codecspluginZSTD" );
    LoadPlugin( "codecspluginMONOCYPHER" );
    LoadPlugin( "vfspluginGUPPACK" );
    const bool hasCookers = plugins.TryGetCooker( "ogre", cooker ) && plugins.TryGetCooker( "ogrenext", cooker );
    MountFreshDirectory( "storepackbuild", Base );
    const CString root = CString( Base ) + "/main";
    vfs.CreateDir( root );
    {
    CPipelineConverterHook hook;
    CConverterHookSettings hookSettings = hook.GetSettings();
    hookSettings.cookTarget = "ogre";
    hook.SetSettings( hookSettings );
    CAssetStoreServiceConfig config;
    config.implementationId = CAssetStoreServiceConfig::LocalImplementationId;
    config.primaryStore.locations.clear();
    CAssetStorageLocation main;
    main.locationId = CPrimaryAssetStoreSettings::DefaultLocationId;
    main.name = "Main";
    main.vfsRoot = root;
    config.primaryStore.locations.push_back( main );
    config.primaryStore.defaultLocationId = main.locationId;
    config.primaryStore.database.backendName = "vfstables";
    config.primaryStore.database.database = root + "/catalogue";
    config.primaryStore.database.backendOptions.SetAllowMultipleValues( false );
    config.primaryStore.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
    config.loadDownloadQueue = false;
    config.startDownloads = false;
    config.converterHook = &hook;
    CLocalAssetStoreService service( config );
    CStorePackSourceResolver storeResolver( service, "store" );
    CStoreRig rig( root );
    CString storePlace;

    GUCEF_TESTFW_TESTCASE( "Setup: a store with a source pack that was converted and cooked for one engine" )
        try
        {
            REQUIRE( hasCookers );
            REQUIRE( ASSETSTORE_STATUS_OK == service.Open() );
            const CString source = CString( Base ) + "/source/Shapes";
            REQUIRE( WriteGltfPack( source, "Shapes", "{ \"name\": \"CC BY 4.0\" }", 2 ) );
            CAssetIngestRequest ingest;
            ingest.sourceId = "disk";
            ingest.contentPath = source;
            ingest.keep = "both";
            CAssetIngestResult ingested;
            CAssetPackRecord pack;
            REQUIRE( ASSETSTORE_STATUS_OK == service.GetPrimaryStore()->Ingest( ingest, ingested ) );
            REQUIRE( ASSETSTORE_STATUS_OK == service.GetPrimaryStore()->GetPack( ingested.packId, pack ) );
            REQUIRE( rig.SetUp( CPackStorageLayout( pack.m_rootPath ).GetPackFolder() ) );

            CPackBuildSource source1;
            REQUIRE( rig.folders.Resolve( rig.project.GetItems()[ 0 ].GetLink(), source1 ) );
            const CDataNode* cooked = source1.GetCooked().FindChild( "ogre" );
            REQUIRE( GUCEF_NULL != cooked && !source1.GetIntermediateVfsPath().IsNULLOrEmpty() );
            REQUIRE( CVfsPaths::MakeRelative( root + "/gucef-ogre3d", CPackProject::ReadText( *cooked, "vfsPath" ), storePlace ) );
            VFS::CVFS::TStringVector files;
            vfs.GetFileList( files, CVfsPaths::Join( root + "/gucef-ogre3d", CVfsPaths::FolderOf( storePlace ) ), false, true, CString::EmptyStringSet, GUCEF_UINT32MAX );
            for ( size_t f=0; f<files.size(); ++f )
                if ( files[ f ].EndsWith( ".mesh" ) )
                    REQUIRE( CVfsPaths::MakeRelative( root + "/gucef-ogre3d", files[ f ], storePlace ) );
            GUCEF_LOG( LOGLEVEL_NORMAL, "StorePackBuildTest: the store has the mesh at " << storePlace );
            REQUIRE( storePlace.EndsWith( ".mesh" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A cooked file of the store is used when engine, settings and path fit, and is planned again for each that does not; planning writes nothing" )
        try
        {
            CDataNode before;
            ReadFolder( Base, before );

            // the place in the store is the place in the pack
            const CString elsewhere = rig.GetPlacement().GetPath();
            rig.GetPlacement().SetPath( storePlace );
            REQUIRE( rig.Plan() );
            REQUIRE( 2 == rig.plan.GetOutputs().size() );
            REQUIRE( Is( rig.FindStep( CPackBuildStep::OperationCook, OgreVariant ), PACKBUILDSTEPSTATE_EXISTS ) );
            REQUIRE( rig.FindStep( CPackBuildStep::OperationCook, OgreVariant )->GetResultVfsFolder() == root + "/gucef-ogre3d" );
            REQUIRE( rig.plan.GetOutputs()[ 0 ].AreDependenciesKnown() && rig.plan.GetOutputs()[ 0 ].GetEntries().size() > 1 );

            // another engine: the intermediate of the store is good for it
            const CPackBuildStep* next = rig.FindStep( CPackBuildStep::OperationCook, NextVariant );
            REQUIRE( Says( next, "another engine" ) );
            REQUIRE( Is( rig.FindStep( CPackBuildStep::OperationConvert, NextVariant ), PACKBUILDSTEPSTATE_EXISTS ) );
            REQUIRE( !( rig.plan.GetOutputs()[ 1 ].AreDependenciesKnown() ) );

            // other settings
            rig.project.GetTargets()[ 0 ].GetVariants()[ 0 ].GetOverrides().SetAttribute( "cookProfile", "mobile" );
            REQUIRE( rig.Plan( OgreVariant ) );
            const CPackBuildStep* cook = rig.FindStep( CPackBuildStep::OperationCook, OgreVariant );
            REQUIRE( Says( cook, "other settings" ) );
            rig.project.GetTargets()[ 0 ].GetVariants()[ 0 ].SetOverrides( CDataNode() );

            // another path
            rig.GetPlacement().SetPath( elsewhere );
            REQUIRE( rig.Plan( OgreVariant ) );
            cook = rig.FindStep( CPackBuildStep::OperationCook, OgreVariant );
            REQUIRE( Says( cook, "cooked again because of its path" ) );

            REQUIRE( IsSameFolder( Base, before ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A stale cook, a missing intermediate and a missing original become steps, or tell that the original is not there" )
        try
        {
            const CString elsewhere = rig.GetPlacement().GetPath();
            rig.GetPlacement().SetPath( storePlace );
            const CString original = root + "/original/" + rig.folder + "/" + Model;
            CDynamicBuffer bytes;
            REQUIRE( ReadVfsFile( original, bytes ) );
            const CPackProjectLink link = rig.project.GetItems()[ 0 ].GetLink();

            // the file of the person changed and was accepted
            REQUIRE( WriteVfsFile( original, MakeTriangleGltf( "SM_Tri_01", "tex.png", "changed" ) ) );
            REQUIRE( !( rig.Plan( OgreVariant ) ) );
            REQUIRE( "changed" == CPackProject::ReadText( rig.plan.GetItemStates(), "triangle" ) );
            rig.project.GetItems()[ 0 ].GetLink().SetSha256( CContentHash::HashFile( original ) );
            REQUIRE( rig.Plan( OgreVariant ) );
            const CPackBuildStep* cook = rig.FindStep( CPackBuildStep::OperationCook, OgreVariant );
            REQUIRE( Says( cook, "stale" ) );
            REQUIRE( Is( rig.FindStep( CPackBuildStep::OperationConvert, OgreVariant ), PACKBUILDSTEPSTATE_WILL_RUN ) );
            REQUIRE( WriteVfsFile( original, bytes ) );
            rig.project.GetItems()[ 0 ].SetLink( link );

            // an original that is gone is no loss while the store has the cook, and is one for another engine and path
            REQUIRE( vfs.DeleteFile( original, true ) );
            rig.GetPlacement().SetPath( elsewhere );
            CPackBuildSource gone;
            rig.folders.Resolve( link, gone );
            const bool hasIntermediate = !gone.IsIntermediateStale() && !gone.GetIntermediateVfsPath().IsNULLOrEmpty();
            REQUIRE( hasIntermediate == rig.Plan( OgreVariant ) );
            REQUIRE( vfs.MoveDir( root + "/intermediate/" + rig.folder, CString( Base ) + "/aside" ) );
            REQUIRE( !( rig.Plan( OgreVariant ) ) );
            REQUIRE( "unavailable" == CPackProject::ReadText( rig.plan.GetItemStates(), "triangle" ) );
            REQUIRE( Is( rig.FindStep( CPackBuildStep::OperationSource, OgreVariant ), PACKBUILDSTEPSTATE_MISSING_SOURCE ) );

            // with the original an intermediate that is missing is a step and no error
            REQUIRE( WriteVfsFile( original, bytes ) );
            REQUIRE( rig.Plan() );
            REQUIRE( Is( rig.FindStep( CPackBuildStep::OperationConvert, OgreVariant ), PACKBUILDSTEPSTATE_WILL_RUN ) );
            REQUIRE( "linked" == CPackProject::ReadText( rig.plan.GetItemStates(), "triangle" ) );
            REQUIRE( vfs.MoveDir( CString( Base ) + "/aside", root + "/intermediate/" + rig.folder ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "An original goes through the converter and both cookers into packs that are mounted and read back; the cooked areas of the store do not change" )
        try
        {
            CDataNode cookedBefore;
            ReadFolder( root + "/gucef-ogre3d", cookedBefore );
            const CString out = CString( Base ) + "/out";
            REQUIRE( rig.Build( out ) );
            REQUIRE( 2 == rig.records.size() );
            const char* const variants[] = { "ogre", "next" };
            CString digests[ 2 ];
            for ( UInt32 v=0; v<2; ++v )
            {
                const CString pack = out + "/base-" + variants[ v ] + ".guppack";
                REQUIRE( vfs.FileExists( pack ) && vfs.FileExists( CPackBuildRun::MakeRecordPath( pack ) ) );
                const CString mountPath = CString( "storepackbuild-" ) + variants[ v ];
                REQUIRE( MountPack( pack + ".mount.json", mountPath ) );
                REQUIRE( vfs.FileExists( mountPath + "/shapes/triangle/SM_Tri_01.mesh" ) );
                digests[ v ] = CContentHash::HashFile( mountPath + "/shapes/triangle/SM_Tri_01.mesh" );
                VFS::CVFS::TStringVector files;
                vfs.GetFileList( files, mountPath, true, true, CString::EmptyStringSet, GUCEF_UINT32MAX );
                bool hasTexture = false;
                bool hasMaterial = false;
                for ( size_t f=0; f<files.size(); ++f )
                {
                    GUCEF_LOG( LOGLEVEL_NORMAL, "StorePackBuildTest: the pack has " << files[ f ] );
                    hasTexture = hasTexture || files[ f ].EndsWith( ".dds" ) || files[ f ].EndsWith( ".png" ) || files[ f ].EndsWith( ".ktx" );
                    hasMaterial = hasMaterial || files[ f ].EndsWith( ".material" ) || files[ f ].HasSubstr( ".material." ) >= 0;
                }
                REQUIRE( hasTexture && hasMaterial );
                vfs.UnmountArchiveByName( mountPath );
            }
            REQUIRE( 64 == digests[ 0 ].Length() && 64 == digests[ 1 ].Length() && digests[ 0 ] != digests[ 1 ] );
            REQUIRE( IsSameFolder( root + "/gucef-ogre3d", cookedBefore ) );
            REQUIRE( !( vfs.DirExists( root + "/gucef-ogrenext/" + rig.folder ) ) );

            // the second time there is nothing left to do
            REQUIRE( rig.Plan() );
            for ( size_t s=0; s<rig.plan.GetSteps().size(); ++s )
                REQUIRE( PACKBUILDSTEPSTATE_EXISTS == rig.plan.GetSteps()[ s ].GetState() );
            REQUIRE( rig.plan.GetOutputs()[ 0 ].AreDependenciesKnown() && "ready" == CPackProject::ReadText( rig.plan.GetItemStates(), "triangle" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A cooked file that is removed, and then an intermediate, are made by the next build" )
        try
        {
            const CString pack = CString( Base ) + "/out/base-ogre.guppack";
            const CString digest = CContentHash::HashFile( pack );
            const CPackBuildStep* cook = rig.FindStep( CPackBuildStep::OperationCook, OgreVariant );
            REQUIRE( GUCEF_NULL != cook && !cook->GetResultFiles().empty() );
            const CString mesh = CVfsPaths::Join( cook->GetResultVfsFolder(), cook->GetResultFiles().front() );
            REQUIRE( vfs.DeleteFile( mesh, true ) );
            REQUIRE( vfs.DeleteFile( pack, true ) );
            REQUIRE( rig.Plan( OgreVariant ) && Is( rig.FindStep( CPackBuildStep::OperationCook, OgreVariant ), PACKBUILDSTEPSTATE_WILL_RUN ) );
            REQUIRE( rig.Build( CString( Base ) + "/out", OgreVariant ) );
            REQUIRE( digest == CContentHash::HashFile( pack ) && vfs.FileExists( mesh ) );

            // without the store's intermediate the build makes one, with the same cook from it
            REQUIRE( vfs.MoveDir( root + "/intermediate/" + rig.folder, CString( Base ) + "/aside" ) );
            REQUIRE( vfs.DeleteDir( CString( Base ) + "/cache", true ) && vfs.DeleteFile( pack, true ) );
            REQUIRE( rig.cache.Open( CString( Base ) + "/cache", 0 ) );
            REQUIRE( rig.Build( CString( Base ) + "/out", OgreVariant ) );
            REQUIRE( vfs.FileExists( pack ) );
            GUCEF_LOG( LOGLEVEL_NORMAL, "StorePackBuildTest: the pack from an own intermediate is " << ( digest == CContentHash::HashFile( pack ) ? "the same" : "another one" ) );
            REQUIRE( digest == CContentHash::HashFile( pack ) );

            // that intermediate goes: nothing needs it while the cook is there, and it is made again when it is needed
            REQUIRE( rig.Plan( OgreVariant ) );
            const CPackBuildStep* convert = rig.FindStep( CPackBuildStep::OperationConvert, OgreVariant );
            cook = rig.FindStep( CPackBuildStep::OperationCook, OgreVariant );
            REQUIRE( Is( convert, PACKBUILDSTEPSTATE_EXISTS ) && Is( cook, PACKBUILDSTEPSTATE_EXISTS ) );
            const CString cookFolder = CVfsPaths::FolderOf( cook->GetResultVfsFolder() );
            REQUIRE( vfs.DeleteDir( CVfsPaths::FolderOf( convert->GetResultVfsFolder() ), true ) );
            REQUIRE( rig.Plan( OgreVariant ) );
            REQUIRE( Is( rig.FindStep( CPackBuildStep::OperationCook, OgreVariant ), PACKBUILDSTEPSTATE_EXISTS ) );
            REQUIRE( Is( rig.FindStep( CPackBuildStep::OperationConvert, OgreVariant ), PACKBUILDSTEPSTATE_EXISTS ) );
            REQUIRE( vfs.DeleteDir( cookFolder, true ) );
            REQUIRE( vfs.DeleteFile( pack, true ) );
            REQUIRE( rig.Build( CString( Base ) + "/out", OgreVariant ) );
            REQUIRE( digest == CContentHash::HashFile( pack ) );
            REQUIRE( vfs.MoveDir( CString( Base ) + "/aside", root + "/intermediate/" + rig.folder ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Two builds with empty caches give the same packs for both engines" )
        try
        {
            CString digests[ 2 ][ 2 ];
            CPackBuildRecord first[ 2 ];
            for ( UInt32 b=0; b<2; ++b )
            {
                vfs.DeleteDir( CString( Base ) + "/cache", true );
                REQUIRE( rig.cache.Open( CString( Base ) + "/cache", 0 ) );
                const CString out = CString( Base ) + "/twice" + ToString( b );
                REQUIRE( rig.Build( out ) );
                digests[ b ][ 0 ] = CContentHash::HashFile( out + "/base-ogre.guppack" );
                digests[ b ][ 1 ] = CContentHash::HashFile( out + "/base-next.guppack" );
                REQUIRE( first[ b ].Load( CPackBuildRun::MakeRecordPath( out + "/base-next.guppack" ) ) );
                first[ b ].SetTiming( CDataNode() );
            }
            REQUIRE( 64 == digests[ 0 ][ 0 ].Length() && digests[ 0 ][ 0 ] == digests[ 1 ][ 0 ] );
            REQUIRE( 64 == digests[ 0 ][ 1 ].Length() && digests[ 0 ][ 1 ] == digests[ 1 ][ 1 ] );
            CDataNode one, other;
            REQUIRE( first[ 0 ].Serialize( one ) && first[ 1 ].Serialize( other ) && CCanonicalJson::ToJson( one ) == CCanonicalJson::ToJson( other ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A source pack without a licence record builds, and no state of a licence changes the plan" )
        try
        {
            const CString area = CString( Base ) + "/loose";
            CString plans[ 4 ];
            const char* const licences[] = { "", "{ \"name\": \"CC BY 4.0\" }", "{ \"name\": \"Reference only\", \"referenceOnly\": true }", "{ \"name\": \"Restricted\", \"restricted\": true, \"reviewed\": false }" };
            for ( UInt32 l=0; l<4; ++l )
            {
                // the same files at the same place, with another word on their use
                vfs.DeleteDir( CString( Base ) + "/cache", true );
                REQUIRE( rig.cache.Open( CString( Base ) + "/cache", 0 ) );
                vfs.DeleteDir( area, true );
                REQUIRE( WriteGltfPack( area + "/original/shapes/1", "Shapes", licences[ l ], 1 ) );
                CPackBuildFolderSourceResolver loose;
                CPackProjectMount mount;
                mount.SetName( "loose" );
                mount.SetKind( PACKMOUNTKIND_ASSET_STORE );
                loose.AddRoot( mount, area );
                CPackProject project( rig.project );
                project.GetMounts().push_back( mount );
                CString reason;
                REQUIRE( loose.Trace( "loose", CString( "original/shapes/1/" ) + Model, false, project.GetItems()[ 0 ].GetLink(), reason ) );
                project.GetItems()[ 0 ].GetLink().SetLicence( licences[ l ] );
                CPackBuildPlanRequest request = rig.MakeRequest( OgreVariant );
                request.SetProject( &project );
                request.SetResolver( &loose );
                CPackBuildPlan plan;
                CPackBuildPlanner planner;
                const bool planned = planner.Plan( request, plan );
                LogProblems( plan.GetProblems() );
                REQUIRE( planned );
                CDataNode document;
                REQUIRE( plan.Serialize( document ) );
                plans[ l ] = CCanonicalJson::ToJson( document );
                REQUIRE( plans[ l ] == plans[ 0 ] );
                if ( 0 != l )
                    continue;
                CPackBuildRunRequest run;
                run.SetProject( &project );
                run.SetPlan( &plan );
                run.SetProfiles( &rig.profiles );
                run.SetResolver( &loose );
                run.SetCache( &rig.cache );
                run.GetOptions().SetOutputVfsFolder( CString( Base ) + "/unlicensed" );
                run.GetOptions().SetWritesRecord( true );
                TPackBuildRecordVector records;
                TPackProjectProblemVector problems;
                CPackBuildRun build;
                const bool built = build.Run( run, records, problems );
                LogProblems( problems );
                REQUIRE( built && vfs.FileExists( CString( Base ) + "/unlicensed/base-ogre.guppack" ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "With a store service the intermediate is made in the store, and stays there for the next build" )
        try
        {
            const CString original = root + "/original/" + rig.folder + "/Models/SM_Tri_02.gltf";
            rig.resolver = &storeResolver;
            CString reason;
            REQUIRE( WriteVfsFile( original, MakeTriangleGltf( "SM_Tri_02", "tex.png", "renewed" ) ) );
            REQUIRE( rig.folders.Trace( "store", "original/" + rig.folder + "/Models/SM_Tri_02.gltf", false, rig.project.GetItems()[ 0 ].GetLink(), reason ) );
            CPackBuildSource source;
            REQUIRE( rig.folders.Resolve( rig.project.GetItems()[ 0 ].GetLink(), source ) && source.IsIntermediateStale() );
            REQUIRE( rig.Build( CString( Base ) + "/served" ) );
            REQUIRE( rig.folders.Resolve( rig.project.GetItems()[ 0 ].GetLink(), source ) && !source.IsIntermediateStale() );
            REQUIRE( vfs.FileExists( CString( Base ) + "/served/base-ogre.guppack" ) && vfs.FileExists( CString( Base ) + "/served/base-next.guppack" ) );
            rig.resolver = &rig.folders;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The example project of the library builds for both engines: model, block textures, sounds, a text and the index that names them" )
        try
        {
            const char* const codecs[] = { "imgcompresspluginSQUISH", "imgcompresspluginBC7ENC", "audiocodecpluginOGG" };
            for ( UInt32 c=0; c<3; ++c )
                REQUIRE( LoadPlugin( codecs[ c ] ) );
            const CString example = FindExampleFolder();
            REQUIRE( !example.IsNULLOrEmpty() && vfs.MountArchive( "storepackexample", example, VFS::CVFS::FileSystemArchiveTypeName, "storepackexample", false, false, example ) );
            CPackProject project;
            CPlatformProfileRegistry profiles;
            CString revision;
            TPackProjectProblemVector problems;
            REQUIRE( CPackProjectStorage::Load( "storepackexample/example.packproject.json", project, revision, problems ) );
            REQUIRE( 2 == profiles.LoadFolder( "storepackexample/profiles", problems ) );
            CPackBuildFolderSourceResolver resolver;
            resolver.AddRoot( project.GetMounts()[ 0 ], "storepackexample/articles" );
            CPackBuildCache cache;
            REQUIRE( cache.Open( CString( Base ) + "/examplecache", 0 ) );
            CPackBuildPlanRequest request;
            request.SetProject( &project );
            request.SetProfiles( &profiles );
            request.SetResolver( &resolver );
            request.SetCache( &cache );
            CPackBuildPlan plan;
            CPackBuildPlanner planner;
            const bool planned = planner.Plan( request, plan );
            LogProblems( plan.GetProblems() );
            REQUIRE( planned && 2 == plan.GetOutputs().size() );
            CPackBuildRunRequest run;
            run.SetProject( &project );
            run.SetPlan( &plan );
            run.SetProfiles( &profiles );
            run.SetResolver( &resolver );
            run.SetCache( &cache );
            run.GetOptions().SetOutputVfsFolder( CString( Base ) + "/example" );
            run.GetOptions().SetWritesRecord( true );
            TPackBuildRecordVector records;
            CPackBuildRun build;
            const bool built = build.Run( run, records, problems );
            LogProblems( problems );
            REQUIRE( built && 2 == records.size() );
            for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
            {
                const CString pack = run.GetOptions().GetOutputVfsFolder() + "/" + plan.GetOutputs()[ o ].GetFileName();
                problems.clear();
                REQUIRE( build.Verify( run, CPackBuildRun::MakeRecordPath( pack ), problems ) );
                REQUIRE( MountPack( pack + ".mount.json", "storepackbuild-example" ) );
                const char* const files[] = { "models/cube.mesh", "pictures/checker.dds", "pictures/frame.png", "sounds/click.ogg", "sounds/tone.ogg", "tables/resources.json", "texts/readme.txt" };
                for ( UInt32 f=0; f<7; ++f )
                    REQUIRE( vfs.FileExists( CString( "storepackbuild-example/" ) + files[ f ] ) );
                REQUIRE( ReadVfsText( "storepackbuild-example/tables/resources.json" ).HasSubstr( "articles:sounds/click.ogg", true ) >= 0 );
                vfs.UnmountArchiveByName( "storepackbuild-example" );
            }
            vfs.UnmountArchiveByName( "storepackexample" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    service.Close();
    }
    UnmountDirectory( "storepackbuild" );

    // what a failed case left mounted goes before the plugin that reads it
    const char* const mounts[] = { "storepackbuild-ogre", "storepackbuild-next", "storepackbuild-example", "storepackexample" };
    for ( UInt32 m=0; m<4; ++m )
        vfs.UnmountArchiveByName( mounts[ m ] );

    // the cookers hold what their plugins have to release before the program ends
    cooker.Unlink();
    CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "StorePackBuildTest" );
}

/*-------------------------------------------------------------------------*/
