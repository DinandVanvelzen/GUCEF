/*
 *  AssetWorkbenchStageOGRE_TestApp: tests of the asset workbench and its stage on the Ogre engine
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#include <errno.h>
#include <string.h>
#include <Ogre.h>
#include <OgreMeshSerializer.h>

#include "CFileAccess.h"
#include "CPluginControl.h"
#include "gucefCORE_CCoreGlobal.h"
#include "CDynamicBufferAccess.h"
#include "gucefVFS_CIArchiveWriter.h"
#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchStageOGRE_COgreWorkbenchMaterials.h"
#include "AssetConverterLib.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CAssetCacheEntry.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CIAssetExporter.h"
#include "AssetConverterLib_CIAssetCooker.h"
#include "AssetConverterLib_CCookSettings.h"
#include "AssetConverterLib_CContentHash.h"
#include "AssetConverterLib_CVfsPaths.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchCookedOutput.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CCookedOutputResolver TResolver;

const char* const CookedLabel = "cooked Ogre v1 output (gucef-ogre3d)";

bool
Contains( const CORE::CString& text, const CORE::CString& part )
{
    return text.HasSubstr( part ) >= 0;
}

UInt64
NowInMs( void )
{
    return MT::PrecisionTickCount() * 1000 / MT::PrecisionTimerResolution();
}

/** A store location on the disk, mounted writable in the VFS: the three areas of the layout of version 2 around one pack, with one asset */
class CStore
{
    public:

    CORE::CString dir;
    CORE::CString mount;
    CORE::CString pack;
    CORE::CString asset;
    CORE::CString area;
    bool mounted;

    explicit CStore( const CORE::CString& name, const CORE::CString& cookedArea = "gucef-ogre3d" )
        : dir( MakeCleanTestDir( name ) ), mount( name ), pack( "disk/Props" ), asset( "box.gltf" ), area( cookedArea ), mounted( false )
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        mounted = vfs.MountArchive( "cookedtest/" + name, dir, VFS::CVFS::FileSystemArchiveTypeName, mount, true, false, dir );
        CORE::CreatePathDirectories( dir + "/original/" + pack + "/" );
        CORE::CreatePathDirectories( dir + "/intermediate/" + pack + "/.cache/" );
        CORE::CreatePathDirectories( dir + "/" + area + "/" + pack + "/desktop/Props/" );
    }

    ~CStore()
    {
        if ( mounted )
            VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( "cookedtest/" + mount );
    }

    CORE::CString SourceVfs( void ) const { return mount + "/original/" + pack + "/" + asset; }
    CORE::CString CookedVfs( void ) const { return mount + "/" + area + "/" + pack + "/desktop/Props/box.mesh"; }
    CORE::CString CookedRelative( void ) const { return area + "/" + pack + "/desktop/Props/box.mesh"; }
    CORE::CString EntryVfs( void ) const { return ASSETCONVERTER::CAssetCacheEntry::GetEntryPath( mount + "/intermediate/" + pack, asset ); }

    bool WriteSource( const CORE::CString& content ) const
    {
        return WriteTestFile( dir + "/original/" + pack + "/" + asset, content );
    }

    /** The cache entry of the converter: the key of the source as it is on the disk now, the plugins at their current versions (moved by 'versionShift') */
    bool WriteEntry( UInt32 versionShift, bool cookPending, bool withCooked, const CORE::CString& profile = "desktop" ) const
    {
        ASSETCONVERTER::CAssetCacheEntry entry;
        entry.m_assetPath = asset;
        entry.m_sourceHash = ASSETCONVERTER::CContentHash::HashFile( SourceVfs() );
        entry.m_settingsHash = "settings";
        entry.m_plugins[ "converter:AssetConverterLib" ] = ASSETCONVERTER::CAssetConverterGlobal::GetConverterVersion() + versionShift;
        ASSETCONVERTER::CConversionReportFile intermediate;
        intermediate.path = mount + "/intermediate/" + pack + "/box.glb";
        entry.m_files.push_back( intermediate );
        if ( withCooked )
        {
            ASSETCONVERTER::CConversionReportFile cooked;
            cooked.path = CookedVfs();
            cooked.profile = profile;
            entry.m_files.push_back( cooked );
        }
        entry.m_cookPending = cookPending;
        entry.ComputeKey();
        return entry.Save( EntryVfs() );
    }
};

/** A quad of four vertices, exported as the cooked mesh of the tests; the manual mesh is removed again, so that it is the file that gets read */
bool
WriteCookedQuad( COgreWorkbenchStage& stage, const CORE::CString& diskPath )
{
    Ogre::SceneManager* sceneManager = stage.GetSceneManager();
    Ogre::ManualObject* quad = sceneManager->createManualObject( "CookedQuadMaker" );
    quad->begin( COgreWorkbenchMaterials::VertexColoursMaterialName.STL_String(), Ogre::RenderOperation::OT_TRIANGLE_LIST );
    const float xs[ 4 ] = { -1.0f, 1.0f, 1.0f, -1.0f };
    const float ys[ 4 ] = { -1.0f, -1.0f, 1.0f, 1.0f };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad->position( xs[ i ], ys[ i ], 0.0f );
        quad->colour( 0.9f, 0.2f, 0.1f, 1.0f );
    }
    quad->quad( 0, 1, 2, 3 );
    quad->end();
    Ogre::MeshPtr mesh = quad->convertToMesh( "CookedQuadForTheFile", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
    sceneManager->destroyManualObject( quad );
    CORE::CreatePathDirectories( diskPath );
    bool written = false;
    try
    {
        // written through a handle of our own: the file is no resource of Ogre
        FILE* handle = fopen( diskPath.C_String(), "wb" );
        if ( GUCEF_NULL != handle )
        {
            Ogre::DataStreamPtr stream( OGRE_NEW Ogre::FileHandleDataStream( diskPath.STL_String(), handle, Ogre::DataStream::WRITE ) );
            Ogre::MeshSerializer serializer;
            serializer.exportMesh( mesh.get(), stream );
            stream->close();
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TestCookedOutput: The file " << diskPath << " cannot be opened for writing: " << strerror( errno ) );
        }
        written = CORE::FileExists( diskPath );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TestCookedOutput: The cooked mesh cannot be written: " << e.getFullDescription() );
    }
    Ogre::MeshManager::getSingleton().remove( mesh );
    return written;
}

UInt32 g_fakeImports = 0;
UInt32 g_fakeCooks = 0;
UInt32 g_fakeImporterVersion = 1;
CORE::CString g_fakeCookedMeshDisk;

class CFakeImporter : public ASSETCONVERTER::CIAssetImporter
{
    public:

    CORE::CString name;
    explicit CFakeImporter( const CORE::CString& importerName ) : name( importerName ) {}
    virtual CORE::CString GetName( void ) const { return name; }
    virtual UInt32 GetVersion( void ) const { return g_fakeImporterVersion; }
    virtual bool CanImport( const CORE::CString&, ASSETCONVERTER::CAssetPackContext& ) const { return true; }
    /** An archive file is no asset of the fake packs: what is in it belongs to the pack */
    virtual bool ConsumesArchive( const CORE::CString&, ASSETCONVERTER::CAssetPackContext& ) const { return false; }
    virtual bool Import( const CORE::CString&, ASSETCONVERTER::CAssetPackContext&, ASSETCONVERTER::CAssetScene&, ASSETCONVERTER::CConversionReport& )
    {
        ++g_fakeImports;
        return true;
    }
    virtual bool RecognisePack( const ASSETCONVERTER::CAssetPackListing& listing, ASSETCONVERTER::CAssetPackProfile& profile ) const
    {
        if ( !listing.HasFile( "pack.marker" ) )
            return false;
        profile.packType = "metahuman-package";
        profile.packTypeName = "metahuman-package";
        profile.confidence = 90;
        profile.showcaseCandidates.push_back( "Hero/Hero.uasset" );
        profile.noisePatterns.push_back( "*.marker" );
        return true;
    }
};

class CFakeGltfExporter : public ASSETCONVERTER::CIAssetExporter
{
    public:

    virtual CORE::CString GetName( void ) const { return "gltf"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool Export( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& vfsDir, ASSETCONVERTER::CConversionReport& report )
    {
        const CORE::CString path = ASSETCONVERTER::CVfsPaths::Join( vfsDir, scene.m_name + ".gltf" );
        const CORE::CString text = BuildTestGltf();
        CORE::CDynamicBuffer buffer;
        buffer.LinkTo( text.C_String(), text.Length() );
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( path, buffer, 0, true ) )
            return false;
        report.AddOutputFile( path, CORE::CString::StringVector() );
        return true;
    }
};

/** Stands in for the Ogre cooker: writes the scene and the mesh (the file that the test exported) of the asset into the folder of the profile */
class CFakeOgreCooker : public ASSETCONVERTER::CIAssetCooker
{
    public:

    virtual CORE::CString GetTargetName( void ) const { return "ogre"; }
    virtual CORE::CString GetSceneFileName( void ) const { return "Hero.scene"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool Cook( const CORE::CString& intermediateDir, const CORE::CString& outDir, const ASSETCONVERTER::CCookSettings& settings, ASSETCONVERTER::CConversionReport& report )
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        for ( size_t a=0; a<settings.m_assets.size(); ++a )
        {
            ++g_fakeCooks;
            report.SelectAsset( settings.m_assets[ a ].assetPath );
            const CORE::CString folder = ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::Join( outDir, settings.m_packId ), "Hero" );
            CORE::CDynamicBuffer mesh;
            if ( !mesh.LoadContentFromFile( g_fakeCookedMeshDisk ) )
                return false;
            const CORE::CString meshPath = ASSETCONVERTER::CVfsPaths::Join( folder, "Hero.mesh" );
            const CORE::CString scenePath = ASSETCONVERTER::CVfsPaths::Join( folder, GetSceneFileName() );
            const CORE::CString sceneText = "<scene formatVersion=\"1.1\"><nodes><node name=\"Hero\"><entity name=\"HeroEntity\" meshFile=\"Hero.mesh\" /></node></nodes></scene>\n";
            CORE::CDynamicBuffer scene;
            scene.LinkTo( sceneText.C_String(), sceneText.Length() );
            if ( !vfs.StoreAsFile( meshPath, mesh, 0, true ) || !vfs.StoreAsFile( scenePath, scene, 0, true ) )
                return false;
            CORE::CString::StringVector references;
            report.AddOutputFile( meshPath, references, settings.m_profile.m_name );
            references.push_back( meshPath );
            report.AddOutputFile( scenePath, references, settings.m_profile.m_name );
        }
        return true;
    }
};

/** Stands in for the OgreNext cooker: the files of the fake of the Ogre cooker with the scene name of OgreNext, for the target ogrenext */
class CFakeOgreNextCooker : public CFakeOgreCooker
{
    public:

    virtual CORE::CString GetTargetName( void ) const { return "ogrenext"; }
    virtual CORE::CString GetSceneFileName( void ) const { return "Hero.scene.json"; }
};

/** The workbench in a window with the fake plugins in the registry, a store location and the preferences of its own */
class CCookedFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUIDRIVEROGRE::COgreWindowContext* window;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CWorkbenchPreferences preferences;
    CORE::CString dir;
    CORE::CString cache;
    CORE::CString::StringVector importers;
    bool exporterRegistered;
    bool cookerRegistered;
    bool ready;

    explicit CCookedFixture( const CORE::CString& name )
        : contextPtr(), context( GUCEF_NULL ), window( GUCEF_NULL ), mounter(), capture( GUCEF_NULL ), shell( GUCEF_NULL ), preferences(), dir(), cache(), importers()
        , exporterRegistered( false ), cookerRegistered( false ), ready( false )
    {
        g_fakeImports = 0;
        g_fakeCooks = 0;
        g_fakeImporterVersion = 1;
        if ( GetMainTestWindow().IsNULL() )
            return;
        window = AsOgreWindow( GetMainTestWindow() );
        dir = MakeCleanTestDir( name );
        cache = MakeCleanTestDir( name + "_cache" );
        // the folders of the conversions of the workbench are next to the thumbnails: a run starts without those of an earlier one
        MakeCleanTestDir( name + "_cache_packs" );
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetOgreTestBackend() );
        if ( !capture->Initialize( 64 ) )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter );
        shell->SetPreferences( &preferences );
        ready = shell->Initialize( *context, capture, cache );
        shell->SetAsyncOpenEnabled( true );
    }

    ~CCookedFixture()
    {
        if ( GUCEF_NULL != shell )
        {
            shell->Shutdown();
            GUCEF_DELETE shell;
        }
        contextPtr.Unlink();
        if ( GUCEF_NULL != capture )
        {
            capture->Shutdown();
            GUCEF_DELETE capture;
        }
        mounter.UnmountAll();
        ASSETCONVERTER::CAssetPluginRegistry& plugins = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
        for ( size_t i=0; i<importers.size(); ++i )
            plugins.UnregisterImporter( importers[ i ] );
        if ( exporterRegistered )
            plugins.UnregisterExporter( "gltf" );
        if ( cookerRegistered )
            plugins.UnregisterCooker( "ogre" );
    }

    bool RegisterPlugins( void )
    {
        ASSETCONVERTER::CAssetPluginRegistry& plugins = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
        const char* const names[ 2 ] = { "unreal", "fakepacks" };
        for ( UInt32 i=0; i<2; ++i )
        {
            plugins.UnregisterImporter( names[ i ] );
            if ( !plugins.RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CFakeImporter( names[ i ] ) ) ) )
                return false;
            importers.push_back( names[ i ] );
        }
        plugins.UnregisterExporter( "gltf" );
        exporterRegistered = plugins.RegisterExporter( ASSETCONVERTER::TAssetExporterPtr( GUCEF_NEW CFakeGltfExporter() ) );
        plugins.UnregisterCooker( "ogre" );
        cookerRegistered = plugins.RegisterCooker( ASSETCONVERTER::TAssetCookerPtr( GUCEF_NEW CFakeOgreCooker() ) );
        return exporterRegistered && cookerRegistered;
    }

    void Frame( void )
    {
        shell->Update( 5 );
        window->RenderFrame( GUCEF_NULL );
    }

    void Frames( UInt32 count )
    {
        for ( UInt32 i=0; i<count; ++i )
        {
            Frame();
            MT::PrecisionDelay( 4 );
        }
    }

    void Click( GUI::CWidget* widget )
    {
        context->FlushChanges();
        const GUI::CRect rect = widget->GetRect();
        context->InjectMouseMove( rect.left + rect.width / 2, rect.top + rect.height / 2 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
    }

    /** Frames until nothing is opening any more, then a few more for the picture to settle */
    bool WaitIdle( UInt32 timeoutInMs = 40000 )
    {
        const UInt64 start = NowInMs();
        Frames( 2 );
        while ( shell->IsOpening() && NowInMs() - start < timeoutInMs )
        {
            Frame();
            MT::PrecisionDelay( 4 );
        }
        Frames( 12 );
        return !shell->IsOpening();
    }

    /** The store location is a mount of the workbench, like the location of the store the service mounted */
    bool Adopt( const CStore& store )
    {
        return mounter.Adopt( store.mount );
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestResolverTargets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cooked output: the resolver looks in the area of the cook target of the window: a store cooked for ogrenext is found with the target ogrenext and its area, and says that the target is not enabled when the store knows no area for it; the labels and the words follow the target" )
    try
    {
        // names and areas of the targets
        ASSERT_TRUE( "Ogre v1" == TResolver::GetCookTargetLabel( "ogre" ) && "OgreNext" == TResolver::GetCookTargetLabel( "ogrenext" ) && "other" == TResolver::GetCookTargetLabel( "other" ) );
        ASSERT_TRUE( "Ogre" == TResolver::GetCookTargetEngineName( "ogre" ) && "OgreNext" == TResolver::GetCookTargetEngineName( "ogrenext" ) );
        ASSERT_TRUE( "gucef-ogre3d" == TResolver::GetKnownArea( "ogre" ) && "gucef-ogrenext" == TResolver::GetKnownArea( "ogrenext" ) && "other" == TResolver::GetKnownArea( "other" ) );
        ASSERT_TRUE( CookedLabel == TResolver::GetCookedLabel() && CookedLabel == TResolver::GetCookedLabel( "ogre" ) );
        ASSERT_TRUE( "cooked OgreNext output (gucef-ogrenext)" == TResolver::GetCookedLabel( "ogrenext" ) );
        TResolver::SOptions defaults;
        ASSERT_TRUE( "ogre" == defaults.cookTarget && "gucef-ogre3d" == TResolver::GetCookedArea( defaults ) );
        TResolver::SOptions next;
        next.cookTarget = "ogrenext";
        ASSERT_TRUE( TResolver::GetCookedArea( next ).IsNULLOrEmpty() );
        next.cookedArea = "gucef-ogrenext";
        ASSERT_TRUE( "gucef-ogrenext" == TResolver::GetCookedArea( next ) );

        // a store with a cooked area of its own for ogrenext
        CStore store( "cookedtarget", "gucef-ogrenext" );
        ASSERT_TRUE( store.mounted );
        ASSERT_TRUE( store.WriteSource( BuildTestGltf() ) && WriteTestFile( store.dir + "/gucef-ogrenext/disk/Props/desktop/Props/box.mesh", "mesh" ) );
        ASSERT_TRUE( store.WriteEntry( 0, false, true ) );
        TResolver::SCookedOutput found;

        // the table of the store has the target disabled and the options name no area: nothing is looked for
        TResolver::SOptions disabled;
        disabled.cookTarget = "ogrenext";
        TResolver::LocateInStore( store.SourceVfs(), CORE::CString::Empty, disabled, found );
        ASSERT_TRUE( !found.IsLocated() && TResolver::STATE_ABSENT == found.state && Contains( found.reason, "ogrenext is not enabled" ) );

        // the area is given: the cooked files of that area are the output of the target
        TResolver::ResolveInStore( store.SourceVfs(), CORE::CString::Empty, next, found );
        ASSERT_TRUE( found.IsCurrent() && found.verified && "ogrenext" == found.cookTarget && "gucef-ogrenext" == found.cookedArea );
        ASSERT_TRUE( store.CookedVfs() == found.mainFile && Contains( found.cookedFolder, "/gucef-ogrenext/" ) && 1 == found.files.size() );
        ASSERT_TRUE( Contains( found.resourceRoot, "gucef-ogrenext" ) );

        // the scene of the SceneFormat goes before the mesh that it names, the document beside it is not a scene
        ASSERT_TRUE( store.WriteEntry( 0, false, true ) );
        {
            ASSETCONVERTER::CAssetCacheEntry entry;
            ASSERT_TRUE( entry.Load( store.EntryVfs() ) );
            const char* const endings[ 2 ] = { "box.scene.gucef.json", "box.scene.json" };
            for ( UInt32 e=0; e<2; ++e )
            {
                ASSETCONVERTER::CConversionReportFile cooked;
                cooked.path = ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::FolderOf( store.CookedVfs() ), endings[ e ] );
                cooked.profile = "desktop";
                entry.m_files.push_back( cooked );
                ASSERT_TRUE( WriteTestFile( store.dir + "/gucef-ogrenext/disk/Props/desktop/Props/" + endings[ e ], "{}" ) );
            }
            ASSERT_TRUE( entry.Save( store.EntryVfs() ) );
        }
        TResolver::LocateInStore( store.SourceVfs(), CORE::CString::Empty, next, found );
        ASSERT_TRUE( found.IsLocated() && 3 == found.files.size() && found.mainFile.EndsWith( "/box.scene.json" ) );
        ASSERT_TRUE( TResolver::IsCookedMainFile( found.mainFile ) && TResolver::IsCookedMainFile( "a/b.MESH" ) && TResolver::IsCookedMainFile( "b.scene" ) );
        ASSERT_FALSE( TResolver::IsCookedMainFile( "box.scene.gucef.json" ) || TResolver::IsCookedMainFile( "box.json" ) || TResolver::IsCookedMainFile( "box.gltf" ) );

        // a converted asset that was not cooked for the target says which target it waits for
        ASSERT_TRUE( store.WriteEntry( 0, false, false ) );
        TResolver::LocateInStore( store.SourceVfs(), CORE::CString::Empty, next, found );
        ASSERT_TRUE( !found.IsLocated() && Contains( found.reason, "not cooked for OgreNext yet" ) );
        TResolver::LocateInStore( store.SourceVfs(), CORE::CString::Empty, defaults, found );
        ASSERT_TRUE( !found.IsLocated() && Contains( found.reason, "not cooked for Ogre v1 yet" ) && "ogre" == found.cookTarget );

        // the pack is a pack of the store whichever area holds its cooked files
        CORE::CString root, packFolder, relative;
        ASSERT_TRUE( TResolver::SplitStorePath( store.SourceVfs(), root, packFolder, relative ) && "disk/Props" == packFolder && "box.gltf" == relative );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestResolver( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cooked output: the resolver finds the cooked files of an asset of a store through its cache entry, current when the key stands, and stale (with the reason) when the source or a plugin version changed, a cooked file is gone or the cook did not finish; absent when nothing was converted or cooked" )
    try
    {
        CStore store( "cookedres" );
        ASSERT_TRUE( store.mounted );
        ASSERT_TRUE( store.WriteSource( BuildTestGltf() ) && WriteTestFile( store.dir + "/gucef-ogre3d/disk/Props/desktop/Props/box.mesh", "mesh" ) );
        TResolver::SOptions options;
        TResolver::SCookedOutput found;

        // nothing converted yet
        TResolver::ResolveInStore( store.SourceVfs(), CORE::CString::Empty, options, found );
        ASSERT_TRUE( TResolver::STATE_ABSENT == found.state && !found.IsLocated() && Contains( found.reason, "not converted" ) );

        // a path that is no store layout
        TResolver::ResolveInStore( "elsewhere/box.gltf", CORE::CString::Empty, options, found );
        ASSERT_TRUE( TResolver::STATE_ABSENT == found.state && Contains( found.reason, "layout" ) );

        // converted, not cooked
        ASSERT_TRUE( store.WriteEntry( 0, false, false ) );
        TResolver::ResolveInStore( store.SourceVfs(), CORE::CString::Empty, options, found );
        ASSERT_TRUE( TResolver::STATE_ABSENT == found.state && Contains( found.reason, "not cooked" ) );

        // cooked for another profile only
        ASSERT_TRUE( store.WriteEntry( 0, false, true, "mobile" ) );
        TResolver::ResolveInStore( store.SourceVfs(), CORE::CString::Empty, options, found );
        ASSERT_TRUE( TResolver::STATE_ABSENT == found.state && Contains( found.reason, "profile desktop" ) );

        // cooked, key standing: current; located without hashing, verified with it
        ASSERT_TRUE( store.WriteEntry( 0, false, true ) );
        TResolver::LocateInStore( store.SourceVfs(), CORE::CString::Empty, options, found );
        ASSERT_TRUE( found.IsLocated() && !found.verified && TResolver::STATE_CURRENT == found.state );
        ASSERT_TRUE( store.CookedVfs() == found.mainFile && "store" == found.origin && 1 == found.files.size() );
        TResolver::Verify( found );
        ASSERT_TRUE( found.verified && found.sourceVerified && found.IsCurrent() );
        ASSERT_TRUE( Contains( TResolver::Describe( found ), "current" ) );
        // the same through the pack path and the asset path given
        TResolver::ResolveInStore( store.mount + "/original/" + store.pack, store.asset, options, found );
        ASSERT_TRUE( found.IsCurrent() && store.CookedVfs() == found.mainFile );

        // the source changed
        ASSERT_TRUE( store.WriteSource( BuildTestGltf() + " " ) );
        TResolver::ResolveInStore( store.SourceVfs(), CORE::CString::Empty, options, found );
        ASSERT_TRUE( TResolver::STATE_STALE == found.state && Contains( found.reason, "source" ) && !found.IsCurrent() );
        ASSERT_TRUE( Contains( TResolver::Describe( found ), "stale" ) );

        // a plugin of the stack has another version now
        ASSERT_TRUE( store.WriteSource( BuildTestGltf() ) && store.WriteEntry( 7, false, true ) );
        TResolver::ResolveInStore( store.SourceVfs(), CORE::CString::Empty, options, found );
        ASSERT_TRUE( TResolver::STATE_STALE == found.state && Contains( found.reason, "AssetConverterLib" ) );

        // the cook did not finish
        ASSERT_TRUE( store.WriteEntry( 0, true, true ) );
        TResolver::ResolveInStore( store.SourceVfs(), CORE::CString::Empty, options, found );
        ASSERT_TRUE( TResolver::STATE_STALE == found.state && Contains( found.reason, "did not finish" ) );

        // a cooked file is gone
        ASSERT_TRUE( store.WriteEntry( 0, false, true ) && CORE::DeleteFile( store.dir + "/gucef-ogre3d/disk/Props/desktop/Props/box.mesh" ) );
        TResolver::ResolveInStore( store.SourceVfs(), CORE::CString::Empty, options, found );
        ASSERT_TRUE( TResolver::STATE_STALE == found.state && Contains( found.reason, "is gone" ) );

        // the original is gone (a pack that kept only its converted files): the key cannot be compared with the source, the output is current as far as it can be told
        ASSERT_TRUE( WriteTestFile( store.dir + "/gucef-ogre3d/disk/Props/desktop/Props/box.mesh", "mesh" ) && CORE::DeleteFile( store.dir + "/original/disk/Props/box.gltf" ) );
        TResolver::ResolveInStore( store.SourceVfs(), CORE::CString::Empty, options, found );
        ASSERT_TRUE( found.IsCurrent() && found.verified && !found.sourceVerified );
        ASSERT_TRUE( Contains( TResolver::Describe( found ), "source is not there" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A zip file at a path of the file system with the members (names and contents of the same index); the zip plugin of the VFS writes it */
static bool
WriteZipWithMembers( const CORE::CString& path, const CORE::CString::StringVector& names, const GUCEF::vector< CORE::CDynamicBuffer >& contents )
{GUCEF_TRACE;

    VFS::CVFS::TArchiveWriterPtr writer = VFS::CVfsGlobal::Instance()->GetVfs().CreateArchiveWriter( "zip" );
    if ( writer.IsNULL() )
        return false;
    CORE::CreatePathDirectories( path );
    CORE::CFileAccess output( path, "wb" );
    if ( !output.IsValid() || !writer->Open( output ) )
        return false;
    VFS::CArchiveWriterEntrySettings settings;
    for ( size_t i=0; i<names.size(); ++i )
    {
        CORE::CDynamicBuffer data( contents[ i ] );
        CORE::CDynamicBufferAccess access( data );
        if ( !writer->AddFile( names[ i ], access, settings ) )
            return false;
    }
    return writer->Close();
}

/** A zip file with one member of the text */
static bool
WriteZipWithMember( const CORE::CString& path, const CORE::CString& memberName, const CORE::CString& content )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    names.push_back( memberName );
    GUCEF::vector< CORE::CDynamicBuffer > contents;
    CORE::CDynamicBuffer data;
    data.CopyFrom( content, 0, false );
    contents.push_back( data );
    return WriteZipWithMembers( path, names, contents );
}

/*-------------------------------------------------------------------------*/

/** The zip plugin, loaded after the plugin of libarchive (of two plugins that declare the type zip the one loaded last is used); once */
static bool
EnsureZipPluginLast( void )
{GUCEF_TRACE;

    static bool loaded = false;
    if ( loaded )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    loaded = pluginControl.AddPluginFromDir( "$MODULEDIR$/vfspluginZIP", "assetWorkbenchTestGuiPlugins", true ) ||
             pluginControl.AddPluginFromDir( "$MODULEDIR$/vfspluginZIP_d", "assetWorkbenchTestGuiPlugins", true );
    return loaded;
}

/*-------------------------------------------------------------------------*/

static void
TestResolverMember( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cooked output: a pack folder that holds a zip is presented: it is read on a thread of a pool first, then shown, and its summary lists what is inside the zip" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CCookedFixture fixture( "cooked_zipped_pack" );
        ASSERT_TRUE( fixture.ready && fixture.RegisterPlugins() );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( EnsureZipPluginLast() );
        ASSERT_TRUE( WriteTestFile( fixture.dir + "/packZ/pack.marker", "pack" ) && WriteTestFile( fixture.dir + "/packZ/Hero/Hero.uasset", "asset" ) );
        ASSERT_TRUE( WriteZipWithMember( fixture.dir + "/packZ/Extra.zip", "notes.txt", "in the zip" ) );
        ASSERT_TRUE( shell.OpenLocation( fixture.dir + "/packZ" ) );
        ASSERT_TRUE( shell.IsOpening() && !shell.HasPackPresentation() );
        ASSERT_TRUE( fixture.WaitIdle( 60000 ) );
        ASSERT_TRUE( shell.HasPackPresentation() && shell.GetPackSummary().IsRecognisedPack() );
        ASSERT_TRUE( shell.GetPackSummary().GetListing().HasFile( "Extra.zip/notes.txt" ) );
        VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().UnmountAll();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooked output: a member of a zip file of the pack is located under the twin folder of the zip, and verified against the bytes of the member (the zip is opened for the check), current while they stand and stale when they change" )
    try
    {
        CStore store( "cookedmember" );
        ASSERT_TRUE( store.mounted );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( EnsureZipPluginLast() && !vfs.CreateArchiveWriter( "zip" ).IsNULL() );
        const CORE::CString zipOnDisk = store.dir + "/original/" + store.pack + "/Species/Critter.zip";
        const CORE::CString asset = "Species/Critter.zip/box.gltf";
        const CORE::CString zipVfs = store.mount + "/original/" + store.pack + "/Species/Critter.zip";
        const CORE::CString sourceVfs = store.mount + "/original/" + store.pack + "/" + asset;
        const CORE::CString cookedRelative = "gucef-ogre3d/" + store.pack + "/desktop/Species/Critter.zip/box.mesh";
        ASSERT_TRUE( WriteZipWithMember( zipOnDisk, "box.gltf", BuildTestGltf() ) && WriteTestFile( store.dir + "/" + cookedRelative, "mesh" ) );

        // the entry of the converter for the member: the key of the member bytes, the cooked file under the twin folder
        CORE::CString folder;
        ASSERT_TRUE( vfs.OpenSubArchive( zipVfs, "test:writer", CORE::CString::Empty, folder ).IsSuccess() );
        ASSETCONVERTER::CAssetCacheEntry entry;
        entry.m_assetPath = asset;
        entry.m_sourceHash = ASSETCONVERTER::CContentHash::HashFile( sourceVfs );
        ASSERT_TRUE( !entry.m_sourceHash.IsNULLOrEmpty() );
        entry.m_settingsHash = "settings";
        entry.m_plugins[ "converter:AssetConverterLib" ] = ASSETCONVERTER::CAssetConverterGlobal::GetConverterVersion();
        ASSETCONVERTER::CConversionReportFile cooked;
        cooked.path = store.mount + "/" + cookedRelative;
        cooked.profile = "desktop";
        entry.m_files.push_back( cooked );
        entry.ComputeKey();
        ASSERT_TRUE( entry.Save( ASSETCONVERTER::CAssetCacheEntry::GetEntryPath( store.mount + "/intermediate/" + store.pack, asset ) ) );
        ASSERT_TRUE( vfs.CloseSubArchive( zipVfs, "test:writer" ).IsSuccess() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( VFS::CVfsSubArchiveHost::MountNamePrefix + "/" + zipVfs ) );
        CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
        ASSERT_TRUE( vfs.GetSubArchiveState( zipVfs, state ).IsSuccess() && CORE::SUBARCHIVESTATE_OPEN != state );

        TResolver::SOptions options;
        TResolver::SCookedOutput found;
        TResolver::LocateInStore( sourceVfs, CORE::CString::Empty, options, found );
        ASSERT_TRUE( found.IsLocated() && asset == found.assetPath && store.mount + "/" + cookedRelative == found.mainFile );
        TResolver::Verify( found );
        ASSERT_TRUE( found.verified && found.sourceVerified && found.IsCurrent() );
        ASSERT_TRUE( vfs.GetSubArchiveState( zipVfs, state ).IsSuccess() && CORE::SUBARCHIVESTATE_OPEN == state );

        // the member changed: another zip at the same place
        ASSERT_TRUE( WriteZipWithMember( zipOnDisk, "box.gltf", BuildTestGltf() + " " ) );
        TResolver::ResolveInStore( sourceVfs, CORE::CString::Empty, options, found );
        ASSERT_TRUE( found.sourceVerified && TResolver::STATE_STALE == found.state && Contains( found.reason, "source" ) );

        // a member of a zip inside the zip: both are opened for the check, the plugin that loads a zip from a resource is the one in use
        const CORE::CString innerOnDisk = store.dir + "/inner-made.zip";
        ASSERT_TRUE( WriteZipWithMember( innerOnDisk, "box.gltf", BuildTestGltf() + "  " ) );
        CORE::CDynamicBuffer innerBytes;
        ASSERT_TRUE( innerBytes.LoadContentFromFile( innerOnDisk ) );
        CORE::CDynamicBuffer plainBytes;
        plainBytes.CopyFrom( BuildTestGltf(), 0, false );
        CORE::CString::StringVector outerNames;
        outerNames.push_back( "box.gltf" );
        outerNames.push_back( "inner.zip" );
        GUCEF::vector< CORE::CDynamicBuffer > outerContents;
        outerContents.push_back( plainBytes );
        outerContents.push_back( innerBytes );
        ASSERT_TRUE( WriteZipWithMembers( zipOnDisk, outerNames, outerContents ) );
        const CORE::CString nestedAsset = "Species/Critter.zip/inner.zip/box.gltf";
        const CORE::CString nestedVfs = store.mount + "/original/" + store.pack + "/" + nestedAsset;
        const CORE::CString nestedCookedRelative = "gucef-ogre3d/" + store.pack + "/desktop/Species/Critter.zip/inner.zip/box.mesh";
        ASSERT_TRUE( WriteTestFile( store.dir + "/" + nestedCookedRelative, "mesh" ) );
        ASSERT_TRUE( vfs.OpenSubArchive( zipVfs, "test:writer", CORE::CString::Empty, folder ).IsSuccess() );
        ASSERT_TRUE( vfs.OpenSubArchive( zipVfs + "/inner.zip", "test:writer", CORE::CString::Empty, folder ).IsSuccess() );
        ASSETCONVERTER::CAssetCacheEntry nestedEntry;
        nestedEntry.m_assetPath = nestedAsset;
        nestedEntry.m_sourceHash = ASSETCONVERTER::CContentHash::HashFile( nestedVfs );
        ASSERT_TRUE( !nestedEntry.m_sourceHash.IsNULLOrEmpty() );
        nestedEntry.m_settingsHash = "settings";
        nestedEntry.m_plugins[ "converter:AssetConverterLib" ] = ASSETCONVERTER::CAssetConverterGlobal::GetConverterVersion();
        ASSETCONVERTER::CConversionReportFile nestedCooked;
        nestedCooked.path = store.mount + "/" + nestedCookedRelative;
        nestedCooked.profile = "desktop";
        nestedEntry.m_files.push_back( nestedCooked );
        nestedEntry.ComputeKey();
        ASSERT_TRUE( nestedEntry.Save( ASSETCONVERTER::CAssetCacheEntry::GetEntryPath( store.mount + "/intermediate/" + store.pack, nestedAsset ) ) );
        ASSERT_TRUE( vfs.CloseSubArchive( zipVfs + "/inner.zip", "test:writer" ).IsSuccess() && vfs.CloseSubArchive( zipVfs, "test:writer" ).IsSuccess() );
        vfs.UnmountArchiveByName( VFS::CVfsSubArchiveHost::MountNamePrefix + "/" + zipVfs + "/inner.zip" );
        vfs.UnmountArchiveByName( VFS::CVfsSubArchiveHost::MountNamePrefix + "/" + zipVfs );
        ASSERT_TRUE( vfs.GetSubArchiveState( zipVfs, state ).IsSuccess() && CORE::SUBARCHIVESTATE_OPEN != state );
        TResolver::ResolveInStore( nestedVfs, CORE::CString::Empty, options, found );
        ASSERT_TRUE( found.IsLocated() && nestedAsset == found.assetPath && found.sourceVerified && found.IsCurrent() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestShellModel( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cooked output: a model of a store opens from its current cooked mesh, labelled as the cooked Ogre v1 output; stale, absent or the setting off give the labelled quick look through the Assimp codec, with the hint Convert for Ogre; the console report says which" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CCookedFixture fixture( "cooked_model" );
        ASSERT_TRUE( fixture.ready );
        CStore store( "cookedmodel" );
        ASSERT_TRUE( store.mounted && fixture.Adopt( store ) );
        ASSERT_TRUE( store.WriteSource( BuildTestGltf() ) );
        ASSERT_TRUE( WriteCookedQuad( OgreStageOf( *fixture.shell ), store.dir + "/gucef-ogre3d/disk/Props/desktop/Props/box.mesh" ) );
        ASSERT_TRUE( store.WriteEntry( 0, false, true ) );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.IsCookedOutputPreferred() && fixture.preferences.preferCookedOutput );

        // current: the cooked mesh is the one that is loaded: its name, the four vertices of the cooked quad (the glTF has 30) and the label say so
        ASSERT_TRUE( shell.OpenAsset( store.SourceVfs() ) );
        CModelView& model = shell.GetModelView();
        ASSERT_TRUE( ASSETKIND_MODEL == shell.GetShownKind() && model.IsLoaded() );
        ASSERT_TRUE( store.CookedRelative() == model.GetMeshName() && 4 == model.GetStatistics().vertexCount );
        ASSERT_TRUE( "AssetWorkbench/" + store.mount == model.GetGroupName() );
        ASSERT_TRUE( CORE::CString( CookedLabel ) == shell.GetShownSourceDescription() );
        ASSERT_TRUE( shell.GetShownCookedOutput().IsCurrent() && store.SourceVfs() == shell.GetShownPath() );
        CORE::CDataNode inspected;
        model.WriteInspectorData( inspected );
        ASSERT_TRUE( Contains( shell.GetSourceReport(), CookedLabel ) && Contains( shell.GetSourceReport(), "current" ) && Contains( shell.GetSourceReport(), "Prefer cooked output is on" ) );

        // the same in the background
        shell.CloseAsset();
        ASSERT_TRUE( !shell.OpenAssetAsync( store.SourceVfs() ).HasNoFuture() && fixture.WaitIdle() );
        ASSERT_TRUE( CAssetLoader::OUTCOME_SUCCEEDED == shell.GetLoader().GetLastOutcome() && model.IsLoaded() );
        ASSERT_TRUE( store.CookedRelative() == model.GetMeshName() && 4 == model.GetStatistics().vertexCount && CORE::CString( CookedLabel ) == shell.GetShownSourceDescription() );

        // the picture of the model (a thumbnail of the content browser) is of the cooked mesh too: the cooked mesh is one quad, the glTF a cube
        // with a blue strip above it (the pixel at the top of the picture); with the setting off the picture is that of the glTF
        {
            IMAGE::TPixelMapPtr thumbnail;
            ASSERT_TRUE( fixture.capture->CaptureThumbnail( fixture.mounter, store.SourceVfs(), 64, thumbnail ) && !thumbnail.IsNULL() );
            UInt8 pixel[ 4 ] = { 0, 0, 0, 0 };
            GetPixel( thumbnail, 31, 14, pixel );
            ASSERT_TRUE( pixel[ 2 ] < 110 );
            DumpPicture( thumbnail, "cooked_thumbnail_cooked" );
            shell.SetCookedOutputPreferred( false );
            IMAGE::TPixelMapPtr quickLook;
            ASSERT_TRUE( fixture.capture->CaptureThumbnail( fixture.mounter, store.SourceVfs(), 64, quickLook ) && !quickLook.IsNULL() );
            GetPixel( quickLook, 31, 14, pixel );
            ASSERT_TRUE( pixel[ 2 ] > 150 && pixel[ 0 ] < 130 );
            DumpPicture( quickLook, "cooked_thumbnail_quicklook" );
            shell.SetCookedOutputPreferred( true );
        }

        // the setting off: the quick look of the original, with the label that says why
        shell.SetCookedOutputPreferred( false );
        ASSERT_TRUE( !fixture.preferences.preferCookedOutput );
        ASSERT_TRUE( shell.OpenAsset( store.SourceVfs() ) && model.IsLoaded() );
        ASSERT_TRUE( "original/" + store.pack + "/" + store.asset == model.GetMeshName() && TestGltfVertexCount == model.GetStatistics().vertexCount );
        ASSERT_TRUE( Contains( shell.GetShownSourceDescription(), "quick look" ) && Contains( shell.GetShownSourceDescription(), "Prefer cooked output is off" ) );
        // the title of the viewer says it in a line that fits a narrow window
        const CORE::CString brief = CCatalogWorkspace::GetBriefSourceDescription( shell.GetShownSourceDescription() );
        ASSERT_TRUE( "quick look, not converted; Prefer cooked output is off" == brief );
        ASSERT_TRUE( "quick look, not converted; use Convert for Ogre" ==
                     CCatalogWorkspace::GetBriefSourceDescription( "quick look: loaded at run time through the Assimp codec, not the converted output; cooked output: none (not converted yet), use Convert for Ogre" ) );
        ASSERT_TRUE( "cooked Ogre v1 output (gucef-ogre3d)" == CCatalogWorkspace::GetBriefSourceDescription( "cooked Ogre v1 output (gucef-ogre3d)" ) );
        ASSERT_TRUE( Contains( shell.GetSourceReport(), "Prefer cooked output is off" ) );
        shell.SetCookedOutputPreferred( true );

        // stale: the source changed after the cooking; the quick look is shown and says so, with the hint
        ASSERT_TRUE( store.WriteSource( BuildTestGltf() + " " ) );
        ASSERT_TRUE( shell.OpenAsset( store.SourceVfs() ) && model.IsLoaded() );
        ASSERT_TRUE( "original/" + store.pack + "/" + store.asset == model.GetMeshName() && TestGltfVertexCount == model.GetStatistics().vertexCount );
        const CORE::CString stale = shell.GetShownSourceDescription();
        ASSERT_TRUE( Contains( stale, "quick look" ) && Contains( stale, "stale" ) && Contains( stale, "Convert for Ogre" ) );
        ASSERT_TRUE( CCookedOutputResolver::STATE_STALE == shell.GetShownCookedOutput().state );
        ASSERT_TRUE( Contains( shell.GetSourceReport(), "stale" ) );

        // absent: nothing was cooked
        ASSERT_TRUE( store.WriteSource( BuildTestGltf() ) && CORE::DeleteFile( store.dir + "/intermediate/disk/Props/.cache/box.gltf.cache.json" ) );
        ASSERT_TRUE( shell.OpenAsset( store.SourceVfs() ) && model.IsLoaded() );
        ASSERT_TRUE( TestGltfVertexCount == model.GetStatistics().vertexCount );
        ASSERT_TRUE( Contains( shell.GetShownSourceDescription(), "quick look" ) && Contains( shell.GetShownSourceDescription(), "none" ) && Contains( shell.GetShownSourceDescription(), "Convert for Ogre" ) );
        ASSERT_TRUE( CCookedOutputResolver::STATE_ABSENT == shell.GetShownCookedOutput().state );

        // Convert for Ogre of an asset that is in no pack the service knows: not started, the reason is in the report, nothing breaks
        ASSERT_FALSE( shell.ConvertForOgre() );
        ASSERT_FALSE( shell.IsConvertForOgrePending() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestShellPack( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cooked output: a pack of a store presents its models from the cooked meshes when they are current (the presentation says so), and from the quick look when they are not" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CCookedFixture fixture( "cooked_pack" );
        ASSERT_TRUE( fixture.ready && fixture.RegisterPlugins() );
        CStore store( "cookedpack" );
        ASSERT_TRUE( store.mounted && fixture.Adopt( store ) );
        ASSERT_TRUE( store.WriteSource( BuildTestGltf() ) && WriteTestFile( store.dir + "/original/disk/Props/pack.marker", "pack" ) );
        ASSERT_TRUE( WriteCookedQuad( OgreStageOf( *fixture.shell ), store.dir + "/gucef-ogre3d/disk/Props/desktop/Props/box.mesh" ) );
        ASSERT_TRUE( store.WriteEntry( 0, false, true ) );
        CWorkbenchShell& shell = *fixture.shell;
        const CORE::CString packRoot = store.mount + "/original/" + store.pack;

        // current: the grid holds the cooked mesh
        ASSERT_TRUE( shell.OpenPack( packRoot, true ) && fixture.WaitIdle( 60000 ) );
        ASSERT_TRUE( CAssetLoader::OUTCOME_SUCCEEDED == shell.GetLoader().GetLastOutcome() );
        ASSERT_TRUE( CPackPresentation::KIND_MODEL_GRID == shell.GetPackPresentation().kind && 1 == shell.GetShowcase().GetModelCount() );
        ASSERT_TRUE( shell.GetPackPresentation().cooked && CORE::CString( CookedLabel ) == shell.GetPackPresentation().GetSourceDescription() );

        // stale: the quick look, labelled with the reason
        ASSERT_TRUE( store.WriteSource( BuildTestGltf() + " " ) );
        ASSERT_TRUE( shell.OpenPack( packRoot, true ) && fixture.WaitIdle( 60000 ) );
        ASSERT_TRUE( 1 == shell.GetShowcase().GetModelCount() && !shell.GetPackPresentation().cooked );
        const CORE::CString description = shell.GetPackPresentation().GetSourceDescription();
        ASSERT_TRUE( Contains( description, "quick look" ) && Contains( description, "stale" ) && Contains( description, "Convert for Ogre" ) );

        // the setting off: the output is current again, and still not used
        ASSERT_TRUE( store.WriteSource( BuildTestGltf() ) );
        shell.SetCookedOutputPreferred( false );
        ASSERT_TRUE( shell.OpenPack( packRoot, true ) && fixture.WaitIdle( 60000 ) );
        ASSERT_TRUE( !shell.GetPackPresentation().cooked && Contains( shell.GetPackPresentation().GetSourceDescription(), "quick look" ) );
        shell.SetCookedOutputPreferred( true );
        ASSERT_TRUE( shell.OpenPack( packRoot, true ) && fixture.WaitIdle( 60000 ) );
        ASSERT_TRUE( shell.GetPackPresentation().cooked );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestShellLocalConvert( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cooked output: a pack of a local source shows the quick look with the hint, Convert for Ogre converts and cooks it in the cache folder and switches the view to the cooked scene, the next open reuses the cooked output without converting, and a changed source makes it stale" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CCookedFixture fixture( "cooked_local" );
        ASSERT_TRUE( fixture.ready && fixture.RegisterPlugins() );
        CWorkbenchShell& shell = *fixture.shell;
        g_fakeCookedMeshDisk = fixture.dir + "/exported/Hero.mesh";
        ASSERT_TRUE( WriteCookedQuad( OgreStageOf( shell ), g_fakeCookedMeshDisk ) );
        ASSERT_TRUE( WriteTestFile( fixture.dir + "/packC/pack.marker", "pack" ) && WriteTestFile( fixture.dir + "/packC/Hero/Hero.uasset", "asset" ) );

        // nothing cooked: the quick look through the glTF of the conversion, and the hint
        ASSERT_TRUE( shell.OpenLocation( fixture.dir + "/packC" ) && fixture.WaitIdle( 60000 ) );
        ASSERT_TRUE( CAssetLoader::OUTCOME_SUCCEEDED == shell.GetLoader().GetLastOutcome() );
        ASSERT_TRUE( CPackPresentation::KIND_PORTRAIT == shell.GetPackPresentation().kind && !shell.GetPackPresentation().cooked );
        ASSERT_TRUE( Contains( shell.GetPackPresentation().GetSourceDescription(), "quick look" ) && Contains( shell.GetPackPresentation().GetSourceDescription(), "Convert for Ogre" ) );
        ASSERT_TRUE( ASSETKIND_MODEL == shell.GetShownKind() && 1 == g_fakeImports && 0 == g_fakeCooks );

        // Convert for Ogre: the job converts and cooks, the cooked scene is what is shown when it is done
        ASSERT_TRUE( shell.ConvertForOgre() && fixture.WaitIdle( 60000 ) );
        ASSERT_TRUE( CAssetLoader::OUTCOME_SUCCEEDED == shell.GetLoader().GetLastOutcome() );
        ASSERT_TRUE( 2 == g_fakeImports && 1 == g_fakeCooks );
        ASSERT_TRUE( shell.GetPackPresentation().cooked && CORE::CString( CookedLabel ) == shell.GetShownSourceDescription() );
        ASSERT_TRUE( ASSETKIND_SCENE == shell.GetShownKind() && shell.GetSceneView().IsLoaded() );

        // the next open finds the cooked output and uses it: nothing is converted or cooked again
        ASSERT_TRUE( shell.ShowPackPresentation( shell.GetPackRoot(), CORE::CString::Empty, false ) && fixture.WaitIdle( 60000 ) );
        ASSERT_TRUE( CAssetLoader::OUTCOME_SUCCEEDED == shell.GetLoader().GetLastOutcome() );
        ASSERT_TRUE( 2 == g_fakeImports && 1 == g_fakeCooks );
        ASSERT_TRUE( shell.GetPackPresentation().cooked && ASSETKIND_SCENE == shell.GetShownKind() && shell.GetSceneView().IsLoaded() );
        ASSERT_TRUE( CORE::CString( CookedLabel ) == shell.GetPackPresentation().GetSourceDescription() );

        // the setting off: the quick look again (a conversion of its own, the cooked output is left alone)
        shell.SetCookedOutputPreferred( false );
        ASSERT_TRUE( shell.ShowPackPresentation( shell.GetPackRoot(), CORE::CString::Empty, false ) && fixture.WaitIdle( 60000 ) );
        ASSERT_TRUE( !shell.GetPackPresentation().cooked && ASSETKIND_MODEL == shell.GetShownKind() );
        shell.SetCookedOutputPreferred( true );

        // the source changed: the cooked output is stale, the quick look is shown and says so
        ASSERT_TRUE( WriteTestFile( fixture.dir + "/packC/Hero/Hero.uasset", "asset changed" ) );
        ASSERT_TRUE( shell.ShowPackPresentation( shell.GetPackRoot(), CORE::CString::Empty, false ) && fixture.WaitIdle( 60000 ) );
        ASSERT_TRUE( !shell.GetPackPresentation().cooked && ASSETKIND_MODEL == shell.GetShownKind() );
        ASSERT_TRUE( Contains( shell.GetPackPresentation().GetSourceDescription(), "stale" ) && Contains( shell.GetPackPresentation().GetSourceDescription(), "Convert for Ogre" ) );

        // Convert for Ogre again: converted and cooked once more, the cooked scene is shown
        const UInt32 cooksBefore = g_fakeCooks;
        ASSERT_TRUE( shell.ConvertForOgre() && fixture.WaitIdle( 60000 ) );
        ASSERT_TRUE( cooksBefore + 1 == g_fakeCooks && shell.GetPackPresentation().cooked && ASSETKIND_SCENE == shell.GetShownKind() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static bool
HasPrefix( const CORE::CString& path, const CORE::CString& folder )
{
    return 0 == ASSETCONVERTER::CVfsPaths::Normalize( path ).HasSubstr( ASSETCONVERTER::CVfsPaths::Normalize( folder ) + "/", true );
}

/*-------------------------------------------------------------------------*/

/** One conversion of the fake asset of a pack through CPackAssetConverter: mounted, converted and unmounted */
static bool
ConvertFakeAsset( const CORE::CString& dir, const CORE::CString& id, const CORE::CString& cookTarget, const CORE::CString::StringVector& cookTargets, CPackAssetConverter::SResult& result, CPackAssetConverter::SRequest& request )
{
    request = CPackAssetConverter::SRequest();
    request.converter = "unreal";
    request.sourceDisk = dir + "/pack/Hero/Hero.uasset";
    request.assetPath = "Hero.uasset";
    request.cacheFolder = dir + "/cache_" + id;
    request.id = id;
    request.cookTarget = cookTarget;
    request.cookTargets = cookTargets;
    request.cook = true;
    if ( !CPackAssetConverter::Mount( request ) )
        return false;
    const bool converted = CPackAssetConverter::Convert( request, result, GUCEF_NULL );
    CPackAssetConverter::Unmount( request );
    return converted;
}

/*-------------------------------------------------------------------------*/

static void
TestPackConverterTargets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cooked output: the pack converter cooks each listed cook target into a folder of its own (ogre in desktop, any other target in desktop/<target>), by default every target that has a cooker, reports a listed target without a cooker and cooks the others, finds the cooked output of all targets current on the next request, and puts the target of the window first" )
    try
    {
        const CORE::CString dir = MakeCleanTestDir( "cooked_targets" );

        // the setting cookTargets is kept with the preferences: empty (every target with a cooker) by default
        CWorkbenchPreferences preferences;
        ASSERT_TRUE( preferences.cookTargets.empty() );
        preferences.cookTargets.push_back( "ogre" );
        preferences.cookTargets.push_back( "ogrenext" );
        CORE::CDataNode section;
        preferences.Save( section );
        CWorkbenchPreferences loaded;
        loaded.Load( section );
        ASSERT_TRUE( 2 == loaded.cookTargets.size() && "ogre" == loaded.cookTargets[ 0 ] && "ogrenext" == loaded.cookTargets[ 1 ] );
        preferences.cookTargets.clear();
        preferences.Save( section );
        loaded.Load( section );
        ASSERT_TRUE( loaded.cookTargets.empty() );
        ASSETCONVERTER::CAssetPluginRegistry& plugins = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
        plugins.UnregisterImporter( "unreal" );
        plugins.UnregisterExporter( "gltf" );
        plugins.UnregisterCooker( "ogre" );
        plugins.UnregisterCooker( "ogrenext" );
        g_fakeImports = 0;
        g_fakeCooks = 0;
        g_fakeImporterVersion = 1;
        g_fakeCookedMeshDisk = dir + "/exported/Hero.mesh";
        ASSERT_TRUE( WriteTestFile( g_fakeCookedMeshDisk, "mesh" ) && WriteTestFile( dir + "/pack/Hero/Hero.uasset", "asset" ) );
        ASSERT_TRUE( plugins.RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CFakeImporter( "unreal" ) ) ) );
        ASSERT_TRUE( plugins.RegisterExporter( ASSETCONVERTER::TAssetExporterPtr( GUCEF_NEW CFakeGltfExporter() ) ) );
        try
        {
            // only the cooker of the 1.x line: the targets are [ogre], and the output is where it always was
            ASSERT_TRUE( plugins.RegisterCooker( ASSETCONVERTER::TAssetCookerPtr( GUCEF_NEW CFakeOgreCooker() ) ) );
            CPackAssetConverter::SRequest request;
            CPackAssetConverter::SResult result;
            CORE::CString::StringVector none, targets, missing;
            ASSERT_TRUE( ConvertFakeAsset( dir, "one", "ogre", none, result, request ) );
            ASSERT_TRUE( 1 == g_fakeCooks && 1 == result.cookedTargets.size() && "ogre" == result.cookedTargets[ 0 ] && result.skippedTargets.empty() );
            ASSERT_TRUE( result.mainFile == result.cookedScenes[ 0 ] && HasPrefix( result.mainFile, CPackAssetConverter::GetCookOutputFolder( request, "ogre" ) ) );
            ASSERT_TRUE( CPackAssetConverter::GetCookOutputFolder( request, "ogre" ) == CPackAssetConverter::GetCacheMountPoint( request ) + "/out/desktop" );
            CPackAssetConverter::GetCookTargets( request, targets, missing );
            ASSERT_TRUE( 1 == targets.size() && "ogre" == targets[ 0 ] && missing.empty() );

            // the second cooker is registered by the test: both outputs are made, each in its own folder
            ASSERT_TRUE( plugins.RegisterCooker( ASSETCONVERTER::TAssetCookerPtr( GUCEF_NEW CFakeOgreNextCooker() ) ) );
            g_fakeCooks = 0;
            ASSERT_TRUE( ConvertFakeAsset( dir, "both", "ogre", none, result, request ) );
            ASSERT_TRUE( 2 == g_fakeCooks && 2 == result.cookedTargets.size() && "ogre" == result.cookedTargets[ 0 ] && "ogrenext" == result.cookedTargets[ 1 ] && result.skippedTargets.empty() );
            ASSERT_TRUE( CPackAssetConverter::GetCookOutputFolder( request, "ogrenext" ) == CPackAssetConverter::GetCacheMountPoint( request ) + "/out/desktop/ogrenext" );
            ASSERT_TRUE( HasPrefix( result.cookedScenes[ 0 ], CPackAssetConverter::GetCookOutputFolder( request, "ogre" ) ) && !HasPrefix( result.cookedScenes[ 0 ], CPackAssetConverter::GetCookOutputFolder( request, "ogrenext" ) ) );
            ASSERT_TRUE( HasPrefix( result.cookedScenes[ 1 ], CPackAssetConverter::GetCookOutputFolder( request, "ogrenext" ) ) && result.mainFile == result.cookedScenes[ 0 ] );
            ASSERT_TRUE( CORE::FileExists( dir + "/cache_both/out/desktop/wbpack_both/Hero/Hero.scene" ) && CORE::FileExists( dir + "/cache_both/out/desktop/ogrenext/wbpack_both/Hero/Hero.scene.json" ) );

            // the next request finds the cooked output of both targets current: nothing is cooked again
            g_fakeCooks = 0;
            ASSERT_TRUE( ConvertFakeAsset( dir, "both", "ogre", none, result, request ) );
            ASSERT_TRUE( 0 == g_fakeCooks && 2 == result.cookedTargets.size() && result.mainFile == result.cookedScenes[ 0 ] );
            ASSERT_TRUE( HasPrefix( result.cookedScenes[ 1 ], CPackAssetConverter::GetCookOutputFolder( request, "ogrenext" ) ) );

            // the setting lists one target: only that one is cooked, the window's target always
            g_fakeCooks = 0;
            CORE::CString::StringVector listed;
            listed.push_back( "ogrenext" );
            ASSERT_TRUE( ConvertFakeAsset( dir, "window", "ogre", listed, result, request ) );
            ASSERT_TRUE( 2 == g_fakeCooks && 2 == result.cookedTargets.size() );
            g_fakeCooks = 0;
            listed.clear();
            listed.push_back( "ogre" );
            ASSERT_TRUE( ConvertFakeAsset( dir, "only", "ogre", listed, result, request ) );
            ASSERT_TRUE( 1 == g_fakeCooks && 1 == result.cookedTargets.size() && "ogre" == result.cookedTargets[ 0 ] && result.skippedTargets.empty() );

            // a listed target without a cooker is reported and the others are cooked
            g_fakeCooks = 0;
            listed.push_back( "mystery" );
            ASSERT_TRUE( ConvertFakeAsset( dir, "missing", "ogre", listed, result, request ) );
            ASSERT_TRUE( 1 == g_fakeCooks && 1 == result.cookedTargets.size() && 1 == result.skippedTargets.size() && 0 == result.skippedTargets[ 0 ].HasSubstr( "mystery: " ) && result.warningCount >= 1 );

            // the window of the other target: its target is cooked first and its scene is the main file
            g_fakeCooks = 0;
            ASSERT_TRUE( ConvertFakeAsset( dir, "next", "ogrenext", none, result, request ) );
            ASSERT_TRUE( 2 == g_fakeCooks && 2 == result.cookedTargets.size() && "ogrenext" == result.cookedTargets[ 0 ] && "ogre" == result.cookedTargets[ 1 ] );
            ASSERT_TRUE( HasPrefix( result.mainFile, CPackAssetConverter::GetCookOutputFolder( request, "ogrenext" ) ) && result.mainFile == result.cookedScenes[ 0 ] );

            // a cooker of the window's target that is not there fails the request, as before
            ASSERT_TRUE( plugins.UnregisterCooker( "ogrenext" ) );
            ASSERT_TRUE( !ConvertFakeAsset( dir, "gone", "ogrenext", none, result, request ) && Contains( result.problem, "OgreNext cooker" ) );
        }
        catch ( ... )
        {
            plugins.UnregisterCooker( "ogre" );
            plugins.UnregisterCooker( "ogrenext" );
            plugins.UnregisterExporter( "gltf" );
            plugins.UnregisterImporter( "unreal" );
            throw;
        }
        plugins.UnregisterCooker( "ogre" );
        plugins.UnregisterCooker( "ogrenext" );
        plugins.UnregisterExporter( "gltf" );
        plugins.UnregisterImporter( "unreal" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSetting( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cooked output: the setting Prefer cooked output is on by default, is kept in the settings, has a check box with a tooltip on the General page that applies it, and the console command source tells and switches it" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        {
            CWorkbenchPreferences defaults;
            ASSERT_TRUE( defaults.preferCookedOutput );
            CWorkbenchPreferences off;
            off.preferCookedOutput = false;
            CORE::CDataNode section( "AssetWorkbench" );
            off.Save( section );
            CWorkbenchPreferences read;
            read.Load( section );
            ASSERT_TRUE( !read.preferCookedOutput );
            CWorkbenchPreferences missing;
            missing.Load( CORE::CDataNode( "AssetWorkbench" ) );
            ASSERT_TRUE( missing.preferCookedOutput );
        }
        {
            CCookedFixture fixture( "cooked_setting" );
            ASSERT_TRUE( fixture.ready );
            CWorkbenchShell& shell = *fixture.shell;
            CWorkbenchSettingsLayer layer( shell, fixture.preferences );
            ASSERT_TRUE( layer.Create() && layer.Open( "General" ) );
            fixture.Frames( 3 );
            CWorkbenchGeneralSettingsForm* page = layer.GetGeneralPage();
            ASSERT_TRUE( GUCEF_NULL != page );
            GUI::CWidget* check = page->GetWidget( "PreferCookedOutput" );
            ASSERT_TRUE( GUCEF_NULL != check && "Prefer cooked output" == check->GetProperty( GUI::EWidgetProperty_Text ) );
            ASSERT_TRUE( CORE::StringToBool( check->GetProperty( GUI::EWidgetProperty_Checked ), false ) );
            CWorkbenchTooltips tooltips;
            ASSERT_TRUE( !tooltips.FindText( "PreferCookedOutput" ).IsNULLOrEmpty() );
            // switched off in the window and applied: the preferences and the shell follow
            fixture.Click( check );
            ASSERT_TRUE( !check->GetBoolProperty( "Checked" ) );
            IMAGE::TPixelMapPtr general;
            fixture.window->RenderFrame( &general );
            DumpPicture( general, "cooked_settings_general" );
            // the engines a conversion makes files for: all, or one that has a cooker; a selection that has none of its own stays as a choice
            GUI::CWidget* engines = page->GetWidget( "ConvertTargets" );
            ASSERT_TRUE( GUCEF_NULL != engines && 0 == engines->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) );
            ASSERT_TRUE( 0 == engines->GetProperty( GUI::EWidgetProperty_Items ).HasSubstr( "Every engine with a converter" ) );
            fixture.preferences.cookTargets.push_back( "ogre" );
            fixture.preferences.cookTargets.push_back( "ogrenext" );
            page->ReadSettings();
            ASSERT_TRUE( engines->GetProperty( GUI::EWidgetProperty_Items ).HasSubstr( "Ogre and OgreNext" ) > 0 && engines->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) > 0 );
            // chosen by the user: only that is a change to apply
            engines->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "0" );
            check->ChangeValueByUser( GUI::EWidgetProperty_Checked, "false" );
            fixture.Click( layer.GetForm()->GetWidget( "Ok" ) );
            fixture.Frames( 2 );
            ASSERT_TRUE( fixture.preferences.cookTargets.empty() );
            ASSERT_TRUE( !fixture.preferences.preferCookedOutput && !shell.IsCookedOutputPreferred() );
            ASSERT_TRUE( Contains( shell.GetSourceReport(), "Prefer cooked output is off" ) );
            shell.SetCookedOutputPreferred( true );
            ASSERT_TRUE( shell.IsCookedOutputPreferred() && fixture.preferences.preferCookedOutput );
        }
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestResourceLocation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cooked output: the resource root of a pack of a store is its cooked area with the pack folder as the scope (one profile, or a folder per profile), and the folder of the profile for files of the earlier layout with the pack id" )
    try
    {
        const CORE::CString area = "store/main/gucef-ogre3d";
        const CORE::CString pack = "site/Alpha.zip";
        CCookedOutputResolver::SCookedOutput output;
        output.cookedFolder = area + "/" + pack;
        output.profile = "desktop";
        output.assetPath = "Species/Gribble.zip/Worm/model.glb";

        // the present layout, one profile: the files at the path of their asset below the folder of the pack
        output.mainFile = output.cookedFolder + "/Species/Gribble.zip/Worm/model/model.scene";
        CCookedOutputResolver::FindStoreResourceLocation( area, pack, output );
        ASSERT_TRUE( area == output.resourceRoot && pack == output.resourceScope );

        // several profiles: the folder of the profile is part of the scope
        output.mainFile = output.cookedFolder + "/desktop/Species/Gribble.zip/Worm/model/model.scene";
        CCookedOutputResolver::FindStoreResourceLocation( area, pack, output );
        ASSERT_TRUE( area == output.resourceRoot && pack + "/desktop" == output.resourceScope );

        // the earlier layout: "<profile>/<pack id>/<asset>", named relative to the folder of the profile
        output.mainFile = output.cookedFolder + "/desktop/pk0000000000000000001/Species/Gribble.zip/Worm/model/model.scene";
        CCookedOutputResolver::FindStoreResourceLocation( area, pack, output );
        ASSERT_TRUE( output.cookedFolder + "/desktop" == output.resourceRoot && output.resourceScope.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchCookedOutputTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbench.CookedOutput" );

    TestResolver();
    TestResolverTargets();
    TestResourceLocation();
    TestShellModel();
    TestShellPack();
    TestShellLocalConvert();
    TestPackConverterTargets();
    TestSetting();
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchMemberOutputTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbench.CookedOutputMembers" );

    TestResolverMember();
}

/*-------------------------------------------------------------------------*/
