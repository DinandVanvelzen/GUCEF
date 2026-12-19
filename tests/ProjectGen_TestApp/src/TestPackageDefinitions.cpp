/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H
#include "gucefProjectGen_CDirCrawlingProjectInfoGatherer.h"
#define GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H
#endif /* GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTINFO_H
#include "gucefProjectGen_CProjectInfo.h"
#define GUCEF_PROJECTGEN_CPROJECTINFO_H
#endif /* GUCEF_PROJECTGEN_CPROJECTINFO_H ? */

#ifndef GUCEF_PROJECTGEN_CMODULEINFOENTRY_H
#include "gucefProjectGen_CModuleInfoEntry.h"
#define GUCEF_PROJECTGEN_CMODULEINFOENTRY_H
#endif /* GUCEF_PROJECTGEN_CMODULEINFOENTRY_H ? */

#ifndef GUCEF_PROJECTGEN_CPACKAGEREFERENCE_H
#include "gucefProjectGen_CPackageReference.h"
#define GUCEF_PROJECTGEN_CPACKAGEREFERENCE_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEREFERENCE_H ? */

#ifndef GUCEF_PROJECTGEN_CANDROIDGRADLEPROJECTGENERATOR_H
#include "gucefProjectGen_CAndroidGradleProjectGenerator.h"
#define GUCEF_PROJECTGEN_CANDROIDGRADLEPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CANDROIDGRADLEPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H
#include "gucefProjectGen_CCMakeProjectGenerator.h"
#define GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#include "gucefProjectGen_CPackageManager.h"
#define GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEMANAGER_H ? */

#ifndef GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H
#include "gucefProjectGen_CPackageProviderManager.h"
#define GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#include "gucefProjectGen_CProjectGenGlobal.h"
#define GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#endif /* GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestPackageDefinitions.h"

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

using namespace GUCEF;

/*-------------------------------------------------------------------------*/

static bool
EnsureXmlCodecIsAvailable( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal* coreGlobal = CORE::CCoreGlobal::Instance();
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr xmlCodec;
    if ( coreGlobal->GetDStoreCodecRegistry().TryLookup( "xml", xmlCodec, false ) )
        return true;

    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML";
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML";
    CORE::CString secondPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML_d";
    #endif

    CORE::CPluginControl& pluginControl = coreGlobal->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "test", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "test", true );

    return coreGlobal->GetDStoreCodecRegistry().TryLookup( "xml", xmlCodec, false );
}

/*-------------------------------------------------------------------------*/

static bool
WriteTestFile( const CORE::CString& dir      ,
               const CORE::CString& filename ,
               const CORE::CString& content  )
{GUCEF_TRACE;

    if ( !CORE::CreateDirs( dir ) )
        return false;
    return CORE::WriteStringAsTextFile( CORE::CombinePath( dir, filename ), content );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
LoadFile( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString content;
    CORE::LoadTextFileAsString( path, content, true, "\n" );
    return content;
}

/*-------------------------------------------------------------------------*/

static bool
Has( const CORE::CString& content, const char* text )
{GUCEF_TRACE;

    return content.HasSubstr( text, true ) >= 0;
}

/*-------------------------------------------------------------------------*/

static PROJECTGEN::CProjectInfoPtr
GatherTestProject( const CORE::CString& rootDir, const CORE::CString& packagesOnGenerate = "lock" )
{GUCEF_TRACE;

    PROJECTGEN::CProjectInfoPtr projectInfo = PROJECTGEN::CProjectInfo::CreateSharedObj();
    CORE::CValueList params;
    params.Set( "projectName", "PackageDefinitionTest" );
    params.Set( "packagesOnGenerate", packagesOnGenerate );
    projectInfo->SetSetttings( params );

    CORE::CDataNode config( "ProjectGenerator" );
    CORE::CDataNode* platformDefs = config.AddChild( "PlatformDefinitions" );
    CORE::CDataNode* android32 = platformDefs->AddChild( "android32" );
    android32->SetAttribute( "Aliases", "android;linuxlike" );
    android32->SetAttribute( "PlatformDirs", "android;android32" );
    CORE::CDataNode* android64 = platformDefs->AddChild( "android64" );
    android64->SetAttribute( "Aliases", "android;linuxlike" );
    android64->SetAttribute( "PlatformDirs", "android;android64" );
    CORE::CDataNode* linux64 = platformDefs->AddChild( "linux64" );
    linux64->SetAttribute( "Aliases", "linux;linuxlike" );
    linux64->SetAttribute( "PlatformDirs", "linux64;linux" );
    projectInfo->ApplyConfig( config );

    PROJECTGEN::CDirCrawlingProjectInfoGatherer infoGatherer;
    PROJECTGEN::TStringVector rootDirs;
    rootDirs.push_back( rootDir );
    if ( !infoGatherer.GatherInfo( rootDirs, projectInfo, params ) )
        return PROJECTGEN::CProjectInfoPtr();
    return projectInfo;
}

/*-------------------------------------------------------------------------*/

/**
 *  A provider of a feed type that has the packages the test asks for: a package is a file with its name in it, the
 *  checksum of which Resolve() works out. It counts what the package manager does with it.
 */
class CFakeProvider : public PROJECTGEN::CIPackageProvider
{
    public:

    UInt32 resolves;
    UInt32 fetches;
    UInt32 unpacks;
    bool serves;

    CFakeProvider( void )
        : PROJECTGEN::CIPackageProvider()
        , resolves( 0 )
        , fetches( 0 )
        , unpacks( 0 )
        , serves( true )
        , m_feedType( "faketype" )
    {GUCEF_TRACE;
    }

    virtual const CORE::CString& GetFeedType( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return m_feedType;
    }

    virtual bool ServesPackageDefinitions( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return serves;
    }

    virtual bool Resolve( const PROJECTGEN::CPackageFeed& feed, const CORE::CString& snapshotId, const CORE::CString& workDir, PROJECTGEN::CPackageSnapshot& snapshot ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++resolves;
        PROJECTGEN::CPackageFeed::TRequirementVector::const_iterator r = feed.requirements.begin();
        while ( r != feed.requirements.end() )
        {
            PROJECTGEN::CPackageRecord record;
            record.name = (*r).packageName;
            record.version = (*r).version;
            record.location = record.name + "-" + record.version + ".pkg";
            CORE::CString probe = CORE::CombinePath( workDir, "probe.pkg" );
            CORE::WriteStringAsTextFile( probe, ContentOf( record ) );
            record.checksum = "sha256:" + CIPackageProvider::Sha256OfFile( probe );
            snapshot.packages.push_back( record );
            ++r;
        }
        snapshot.id = "fake";
        return true;
    }

    virtual bool Fetch( const PROJECTGEN::CPackageFeed& feed, const PROJECTGEN::CPackageRecord& package, const CORE::CString& destFilePath ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++fetches;
        return CORE::WriteStringAsTextFile( destFilePath, ContentOf( package ) );
    }

    virtual bool Unpack( const PROJECTGEN::CPackageFeed& feed, const PROJECTGEN::CPackageRecord& package, const CORE::CString& filePath, const CORE::CString& destDir ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++unpacks;
        return WriteTestFile( CORE::CombinePath( destDir, "data" ), "payload.txt", ContentOf( package ) );
    }

    virtual bool DescribePackage( const PROJECTGEN::CPackageFeed& feed, const PROJECTGEN::CPackageRecord& package, const PROJECTGEN::CPackageFeed::SRequirement& definition, const CORE::CString& packageDir ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // what a provider says about a package: paths relative to the dir of the package, with the token for the ABI of the build
        return WriteTestFile( packageDir, "ModuleInfo.xml",
                              "<ModuleInfoEntry>\n"
                              "    <Module Name=\"" + definition.definitionModule + "\" Type=\"BinaryPackage\" Platform=\"android\">\n"
                              "        <Includes Source=\"Self\">\n"
                              "            <Include Path=\"include\" />\n"
                              "        </Includes>\n"
                              "        <Linker LibPaths=\"libs/android.#$#TARGETABI#$#\">\n"
                              "            <Dependency Name=\"fakelib\" Type=\"StaticLibrary\" />\n"
                              "        </Linker>\n"
                              "        <Android>\n"
                              "            <MavenDependency Coordinate=\"" + package.name + ":" + package.version + "\" />\n"
                              "        </Android>\n"
                              "    </Module>\n"
                              "</ModuleInfoEntry>\n" );
    }

    virtual bool Describe( const PROJECTGEN::CPackageFeed& feed, const CORE::CString& destDir, PROJECTGEN::CPackageContent& content ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return true;
    }

    private:

    static CORE::CString ContentOf( const PROJECTGEN::CPackageRecord& package )
    {GUCEF_TRACE;
        return "package " + package.name + " " + package.version + "\n";
    }

    CORE::CString m_feedType;
};

/*-------------------------------------------------------------------------*/

static bool
WriteDefinitions( const CORE::CString& packagesDir, const CORE::CString& version, const CORE::CString& feedName, const CORE::CString& platform = "android" )
{GUCEF_TRACE;

    return WriteTestFile( packagesDir, "PackageFeeds.xml",
                          "<PackageFeeds>\n"
                          "  <Feed Name=\"fakefeed\" Type=\"faketype\" />\n"
                          "</PackageFeeds>\n" ) &&
           WriteTestFile( packagesDir, "ModuleInfo.xml",
                          "<root>\n"
                          "<ModuleInfoEntry>\n"
                          "    <Module Name=\"FakeAlias\" Type=\"BinaryPackage\" Platform=\"" + platform + "\">\n"
                          "        <Package Feed=\"" + feedName + "\" ExternalPackageName=\"org.example:fake-package\" Version=\"" + version + "\" Prefab=\"fake\" />\n"
                          "    </Module>\n"
                          "</ModuleInfoEntry>\n"
                          "</root>\n" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackageDefinitionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "PackageDefinitions" );

    GUCEF_TESTFW_TESTCASE( "Package reference: written and read back with its provider options, merged without replacing a set reference" )
    try
    {
        PROJECTGEN::CPackageReference reference;
        ASSERT_FALSE( reference.IsSet() );

        reference.feedName = "google-maven";
        reference.externalPackageName = "androidx.games:games-activity";
        reference.version = "4.4.2";
        reference.options[ "Prefab" ] = "game-activity";
        ASSERT_TRUE( reference.IsSet() );

        CORE::CDataNode node( "Module" );
        CORE::CDataNodeSerializableSettings serializableSettings;
        ASSERT_TRUE( reference.Serialize( node, serializableSettings ) );
        ASSERT_TRUE( node.Find( "Package" ) != GUCEF_NULL );

        PROJECTGEN::CPackageReference readBack;
        ASSERT_TRUE( readBack.Deserialize( node, serializableSettings ) );
        ASSERT_TRUE( readBack.IsSet() );
        ASSERT_TRUE( readBack.feedName == "google-maven" );
        ASSERT_TRUE( readBack.externalPackageName == "androidx.games:games-activity" );
        ASSERT_TRUE( readBack.version == "4.4.2" );
        ASSERT_TRUE( readBack.options.size() == 1 );
        ASSERT_TRUE( readBack.options[ "Prefab" ] == "game-activity" );

        // a reference that is set stays unless asked otherwise, an empty one is filled
        PROJECTGEN::CPackageReference other;
        other.feedName = "other";
        other.externalPackageName = "other:package";
        other.version = "1";
        PROJECTGEN::CPackageReference merged = readBack;
        ASSERT_TRUE( merged.Merge( other, true ) );
        ASSERT_TRUE( merged.feedName == "google-maven" );
        ASSERT_TRUE( merged.Merge( other, false ) );
        ASSERT_TRUE( merged.feedName == "other" );
        PROJECTGEN::CPackageReference empty;
        ASSERT_TRUE( empty.Merge( readBack, true ) );
        ASSERT_TRUE( empty.feedName == "google-maven" );

        // nothing is written for a reference that is not set, and one without a package name is refused
        PROJECTGEN::CPackageReference notSet;
        CORE::CDataNode emptyNode( "Module" );
        ASSERT_TRUE( notSet.Serialize( emptyNode, serializableSettings ) );
        ASSERT_TRUE( emptyNode.Find( "Package" ) == GUCEF_NULL );
        CORE::CDataNode incompleteNode( "Module" );
        incompleteNode.AddChild( "Package" )->SetAttribute( "Feed", "google-maven" );
        PROJECTGEN::CPackageReference incomplete;
        ASSERT_TRUE( incomplete.Deserialize( incompleteNode, serializableSettings ) );
        ASSERT_FALSE( incomplete.IsSet() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package reference: read from the ModuleInfo.xml of a BinaryPackage definition" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_PackageDefinition" );
        CORE::DeleteDir( rootDir, true );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( rootDir, "external" ), "ModuleInfo.xml",
                                    "<ModuleInfoEntry>\n"
                                    "    <Module Name=\"GameActivity\" Type=\"BinaryPackage\" Platform=\"android\">\n"
                                    "        <Package Feed=\"google-maven\" ExternalPackageName=\"androidx.games:games-activity\" Version=\"4.4.2\" Prefab=\"game-activity\" />\n"
                                    "    </Module>\n"
                                    "</ModuleInfoEntry>\n" ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( CORE::CombinePath( rootDir, "external" ), "include" ), "placeholder.h", "/* header */\n" ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( rootDir, "ConsumerLib" ), "ModuleInfo.xml",
                                    "<ModuleInfoEntry>\n"
                                    "    <Module Name=\"ConsumerLib\" Type=\"StaticLibrary\" Platform=\"All\">\n"
                                    "        <Dependencies>\n"
                                    "            <Dependency Name=\"GameActivity\" />\n"
                                    "        </Dependencies>\n"
                                    "    </Module>\n"
                                    "</ModuleInfoEntry>\n" ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( CORE::CombinePath( rootDir, "ConsumerLib" ), "src" ), "consumer.cpp", "/* source */\n" ) );

        PROJECTGEN::CProjectInfoPtr projectInfo = GatherTestProject( rootDir, "off" );
        ASSERT_TRUE( !projectInfo.IsNULL() );
        if ( projectInfo.IsNULL() )
            return;

        PROJECTGEN::CModuleInfoEntryPtr entry = projectInfo->GetModuleInfoEntry( "GameActivity" );
        ASSERT_TRUE( !entry.IsNULL() );
        if ( !entry.IsNULL() )
        {
            PROJECTGEN::CModuleInfoPtr android64 = entry->FindModuleInfoForPlatform( "android64" );
            ASSERT_TRUE( !android64.IsNULL() );
            if ( !android64.IsNULL() )
            {
                ASSERT_TRUE( android64->moduleType == PROJECTGEN::MODULETYPE_BINARY_PACKAGE );
                ASSERT_TRUE( android64->package.IsSet() );
                ASSERT_TRUE( android64->package.feedName == "google-maven" );
                ASSERT_TRUE( android64->package.externalPackageName == "androidx.games:games-activity" );
                ASSERT_TRUE( android64->package.version == "4.4.2" );
                ASSERT_TRUE( android64->package.options[ "Prefab" ] == "game-activity" );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package definitions: a package that a definition names is locked on first use, fetched into a dir of its own and only again when it changes" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString packagesDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_PackageDefinitionFetch" );
        CORE::DeleteDir( packagesDir, true );
        ASSERT_TRUE( WriteDefinitions( packagesDir, "1.0", "fakefeed" ) );

        CFakeProvider provider;
        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().RegisterPackageProvider( &provider );

        PROJECTGEN::CPackageManager manager( packagesDir );
        manager.SetTargetPlatforms( "android" );
        CORE::CStringSet wanted;
        wanted.insert( "FakeAlias" );
        CORE::CString lockPath = CORE::CombinePath( packagesDir, PROJECTGEN::CPackageManager::LockFileName );
        CORE::CString packageDir = manager.GetPackageDir( "fakefeed", "org.example:fake-package" );
        ASSERT_TRUE( packageDir == CORE::CombinePath( CORE::CombinePath( packagesDir, "fakefeed" ), "org.example_fake-package" ) );

        // a definition nobody depends on causes nothing
        CORE::CStringSet unrelated;
        unrelated.insert( "SomethingElse" );
        ASSERT_TRUE( manager.EnsureDefinitions( unrelated, true ) );
        ASSERT_TRUE( 0 == provider.resolves );
        ASSERT_FALSE( CORE::FileExists( lockPath ) );

        // not locked: refused when locking is not allowed
        ASSERT_FALSE( manager.EnsureDefinitions( wanted, false ) );
        ASSERT_FALSE( CORE::FileExists( lockPath ) );
        ASSERT_TRUE( 0 == provider.fetches );

        // locked and fetched on first use
        ASSERT_TRUE( manager.EnsureDefinitions( wanted, true ) );
        ASSERT_TRUE( 1 == provider.resolves );
        ASSERT_TRUE( 1 == provider.fetches );
        ASSERT_TRUE( 1 == provider.unpacks );
        ASSERT_TRUE( CORE::FileExists( lockPath ) );
        CORE::CString lock = LoadFile( lockPath );
        ASSERT_TRUE( Has( lock, "org.example:fake-package" ) );
        ASSERT_TRUE( Has( lock, "Version=\"1.0\"" ) );
        ASSERT_TRUE( Has( lock, "sha256:" ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( packageDir, "data" ), "payload.txt" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( packageDir, "ModuleInfo.xml" ) ) );

        // in the lock and in place: nothing happens, also when locking is not allowed
        ASSERT_TRUE( manager.EnsureDefinitions( wanted, false ) );
        ASSERT_TRUE( 1 == provider.resolves );
        ASSERT_TRUE( 1 == provider.fetches );

        // another version: refused without locking, locked and fetched again with it, the dir replaced
        ASSERT_TRUE( WriteDefinitions( packagesDir, "1.1", "fakefeed" ) );
        ASSERT_FALSE( manager.EnsureDefinitions( wanted, false ) );
        ASSERT_TRUE( manager.EnsureDefinitions( wanted, true ) );
        ASSERT_TRUE( 2 == provider.resolves );
        ASSERT_TRUE( 2 == provider.fetches );
        ASSERT_TRUE( Has( LoadFile( lockPath ), "Version=\"1.1\"" ) );
        ASSERT_FALSE( Has( LoadFile( lockPath ), "Version=\"1.0\"" ) );
        ASSERT_TRUE( Has( LoadFile( CORE::CombinePath( CORE::CombinePath( packageDir, "data" ), "payload.txt" ) ), "1.1" ) );

        // the content in place was lost: it is fetched again from what the lock pins, without resolving
        CORE::DeleteDir( packageDir, true );
        CORE::DeleteFile( CORE::CombinePath( CORE::CombinePath( packagesDir, "fakefeed" ), PROJECTGEN::CPackageManager::FeedMarkerFileName ) );
        ASSERT_TRUE( manager.EnsureDefinitions( wanted, false ) );
        ASSERT_TRUE( 2 == provider.resolves );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( packageDir, "ModuleInfo.xml" ) ) );

        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().UnregisterPackageProvider( &provider );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package definitions: a package that is for other platforms than the targets is not fetched, its description comes from the lock" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString packagesDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_PackageDefinitionPlatforms" );
        CORE::DeleteDir( packagesDir, true );
        ASSERT_TRUE( WriteDefinitions( packagesDir, "1.0", "fakefeed", "mswin" ) );

        CFakeProvider provider;
        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().RegisterPackageProvider( &provider );

        PROJECTGEN::CPackageManager manager( packagesDir );
        manager.SetTargetPlatforms( "android" );
        CORE::CStringSet wanted;
        wanted.insert( "FakeAlias" );
        CORE::CString lockPath = CORE::CombinePath( packagesDir, PROJECTGEN::CPackageManager::LockFileName );
        CORE::CString packageDir = manager.GetPackageDir( "fakefeed", "org.example:fake-package" );
        CORE::CString payloadPath = CORE::CombinePath( CORE::CombinePath( packageDir, "data" ), "payload.txt" );

        // locked for a platform that is no target: what the provider says about the package is in the lock and in the dir of the
        // package, the package itself is not there
        ASSERT_TRUE( manager.EnsureDefinitions( wanted, true ) );
        ASSERT_TRUE( 1 == provider.resolves );
        ASSERT_TRUE( Has( LoadFile( lockPath ), "Description=\"" ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( packageDir, "ModuleInfo.xml" ) ) );
        ASSERT_FALSE( CORE::FileExists( payloadPath ) );

        // the description is what a build for the other platform is generated from: nothing is fetched for it
        const UInt32 fetchesSoFar = provider.fetches;
        CORE::DeleteDir( packageDir, true );
        ASSERT_TRUE( manager.EnsureDefinitions( wanted, false ) );
        ASSERT_TRUE( fetchesSoFar == provider.fetches );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( packageDir, "ModuleInfo.xml" ) ) );
        ASSERT_FALSE( CORE::FileExists( payloadPath ) );

        // another platform among the targets, or a platform the definition names: fetched
        PROJECTGEN::CPackageManager windowsManager( packagesDir );
        windowsManager.SetTargetPlatforms( "win64" );
        ASSERT_TRUE( windowsManager.EnsureDefinitions( wanted, false ) );
        ASSERT_TRUE( CORE::FileExists( payloadPath ) );
        ASSERT_TRUE( fetchesSoFar + 1 == provider.fetches );

        // a lock without the description cannot serve a platform that is no target
        CORE::DeleteDir( packageDir, true );
        CORE::CString lock = LoadFile( lockPath );
        Int32 at = lock.HasSubstr( " Description=\"", true );
        ASSERT_TRUE( 0 <= at );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( lockPath, lock.SubstrFromRange( 0, at ) + " />\n  </Feed>\n</PackageLock>\n", false, "\n" ) );
        ASSERT_FALSE( manager.EnsureDefinitions( wanted, false ) );

        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().UnregisterPackageProvider( &provider );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package definitions: a process that finds the packages dir in use by another waits for it and gives up after the wait" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString packagesDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_PackageDefinitionLock" );
        CORE::DeleteDir( packagesDir, true );
        ASSERT_TRUE( WriteDefinitions( packagesDir, "1.0", "fakefeed" ) );

        CFakeProvider provider;
        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().RegisterPackageProvider( &provider );

        PROJECTGEN::CPackageManager manager( packagesDir );
        manager.SetTargetPlatforms( "android" );
        manager.SetLockWaitSeconds( 1 );
        CORE::CStringSet wanted;
        wanted.insert( "FakeAlias" );

        // another process holds the lock of the dir: nothing is resolved, locked or fetched
        {
            ASSERT_TRUE( CORE::CreateDirs( manager.GetLockFolder() ) );
            CORE::CSingleInstance other( PROJECTGEN::CPackageManager::LockName, manager.GetLockFolder() );
            ASSERT_TRUE( other.TryBecomePrimary() );
            ASSERT_FALSE( manager.EnsureDefinitions( wanted, true ) );
            ASSERT_TRUE( 0 == provider.resolves );
            ASSERT_TRUE( 0 == provider.fetches );
            ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( packagesDir, PROJECTGEN::CPackageManager::LockFileName ) ) );
        }

        // the other one is done: the same call works, and the dir is free again afterwards
        ASSERT_TRUE( manager.EnsureDefinitions( wanted, true ) );
        ASSERT_TRUE( 1 == provider.resolves );
        CORE::CSingleInstance after( PROJECTGEN::CPackageManager::LockName, manager.GetLockFolder() );
        ASSERT_TRUE( after.TryBecomePrimary() );

        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().UnregisterPackageProvider( &provider );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package definitions: a definition that names an unknown feed, or a feed whose provider does not serve definitions, is refused" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString packagesDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_PackageDefinitionRefused" );
        CORE::DeleteDir( packagesDir, true );

        CFakeProvider provider;
        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().RegisterPackageProvider( &provider );
        PROJECTGEN::CPackageManager manager( packagesDir );
        manager.SetTargetPlatforms( "android" );
        CORE::CStringSet wanted;
        wanted.insert( "FakeAlias" );

        ASSERT_TRUE( WriteDefinitions( packagesDir, "1.0", "nosuchfeed" ) );
        ASSERT_FALSE( manager.EnsureDefinitions( wanted, true ) );
        ASSERT_TRUE( 0 == provider.resolves );

        ASSERT_TRUE( WriteDefinitions( packagesDir, "1.0", "fakefeed" ) );
        provider.serves = false;
        ASSERT_FALSE( manager.EnsureDefinitions( wanted, true ) );
        ASSERT_TRUE( 0 == provider.fetches );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( packagesDir, PROJECTGEN::CPackageManager::LockFileName ) ) );

        // a definition without an exact version is refused
        provider.serves = true;
        ASSERT_TRUE( WriteTestFile( packagesDir, "ModuleInfo.xml",
                                    "<ModuleInfoEntry>\n"
                                    "    <Module Name=\"FakeAlias\" Type=\"BinaryPackage\" Platform=\"android\">\n"
                                    "        <Package Feed=\"fakefeed\" ExternalPackageName=\"org.example:fake-package\" />\n"
                                    "    </Module>\n"
                                    "</ModuleInfoEntry>\n" ) );
        ASSERT_FALSE( manager.EnsureDefinitions( wanted, true ) );

        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().UnregisterPackageProvider( &provider );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package definitions: a module that depends on the package gets its include dirs and library dirs relative to itself, with the ABI left to the build" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_PackageDefinitionPaths" );
        CORE::DeleteDir( rootDir, true );
        CORE::CString externalDir = CORE::CombinePath( rootDir, "external" );
        ASSERT_TRUE( WriteDefinitions( externalDir, "2.0", "fakefeed" ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( externalDir, "include" ), "placeholder.h", "/* header */\n" ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( rootDir, "ConsumerLib" ), "ModuleInfo.xml",
                                    "<ModuleInfoEntry>\n"
                                    "    <Module Name=\"ConsumerLib\" Type=\"SharedLibrary\" Platform=\"All\">\n"
                                    "    </Module>\n"
                                    "    <Module Platform=\"android\">\n"
                                    "        <Dependencies>\n"
                                    "            <Dependency Name=\"FakeAlias\" />\n"
                                    "        </Dependencies>\n"
                                    "        <Linker>\n"
                                    "            <Dependency Name=\"FakeAlias\" Type=\"StaticLibrary\" />\n"
                                    "        </Linker>\n"
                                    "    </Module>\n"
                                    "</ModuleInfoEntry>\n" ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( CORE::CombinePath( rootDir, "ConsumerLib" ), "src" ), "consumer.cpp", "/* source */\n" ) );

        CFakeProvider provider;
        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().RegisterPackageProvider( &provider );

        PROJECTGEN::CProjectInfoPtr projectInfo = GatherTestProject( rootDir );
        ASSERT_TRUE( !projectInfo.IsNULL() );
        if ( projectInfo.IsNULL() )
        {
            PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().UnregisterPackageProvider( &provider );
            return;
        }

        // the package was locked and fetched because a module depends on it
        ASSERT_TRUE( 1 == provider.fetches );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( externalDir, PROJECTGEN::CPackageManager::LockFileName ) ) );

        PROJECTGEN::CModuleInfoEntryPtr definition = projectInfo->GetModuleInfoEntry( "FakeAlias" );
        ASSERT_TRUE( !definition.IsNULL() );
        if ( !definition.IsNULL() )
        {
            PROJECTGEN::CModuleInfoPtr android64 = definition->FindModuleInfoForPlatform( "android64" );
            ASSERT_TRUE( !android64.IsNULL() );
            if ( !android64.IsNULL() )
            {
                // what the provider wrote is part of the module, as paths from the dir of the definition
                ASSERT_TRUE( android64->linkerSettings.GetLibraryPaths().end() != android64->linkerSettings.GetLibraryPaths().find( "fakefeed/org.example_fake-package/libs/android.#$#TARGETABI#$#" ) );
                ASSERT_TRUE( android64->androidSettings.mavenDependencies.size() == 1 );
                ASSERT_TRUE( android64->package.IsSet() );
            }
        }

        // the generated build file of the dependent has relative paths and leaves the ABI to the Android toolchain
        CORE::CValueList params;
        params.Set( "cmakegen:TargetsDir", CORE::CombinePath( rootDir, "targets" ) );
        PROJECTGEN::CCMakeProjectGenerator generator;
        ASSERT_TRUE( generator.GenerateProject( *projectInfo, rootDir, false, params ) );
        CORE::CString cmakeLists = LoadFile( CORE::CombinePath( CORE::CombinePath( rootDir, "ConsumerLib" ), "CMakeLists.txt" ) );
        ASSERT_FALSE( cmakeLists.IsNULLOrEmpty() );
        ASSERT_TRUE( Has( cmakeLists, "../external/fakefeed/org.example_fake-package/include" ) );
        ASSERT_TRUE( Has( cmakeLists, "link_directories( ../external/fakefeed/org.example_fake-package/libs/android.${ANDROID_ABI} )" ) );
        ASSERT_TRUE( Has( cmakeLists, "fakelib" ) );
        ASSERT_FALSE( Has( cmakeLists, rootDir.C_String() ) );

        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().UnregisterPackageProvider( &provider );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package definitions: the Maven coordinate of a package of a feed is a dependency of the Gradle project of the application that uses the package" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_PackageDefinitionGradle" );
        CORE::DeleteDir( rootDir, true );
        CORE::CString externalDir = CORE::CombinePath( rootDir, "external" );
        ASSERT_TRUE( WriteDefinitions( externalDir, "2.0", "fakefeed" ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( externalDir, "include" ), "placeholder.h", "/* header */\n" ) );
        CORE::CString appDir = CORE::CombinePath( rootDir, "AppLib" );
        ASSERT_TRUE( WriteTestFile( appDir, "ModuleInfo.xml",
                                    "<ModuleInfoEntry>\n"
                                    "    <Module Name=\"AppLib\" Type=\"SharedLibrary\" Platform=\"All\">\n"
                                    "    </Module>\n"
                                    "    <Module Platform=\"android\">\n"
                                    "        <Dependencies>\n"
                                    "            <Dependency Name=\"GlueLib\" />\n"
                                    "        </Dependencies>\n"
                                    "        <Linker>\n"
                                    "            <Dependency Name=\"GlueLib\" />\n"
                                    "        </Linker>\n"
                                    "        <Android>\n"
                                    "            <App ApplicationId=\"com.example.app\" Label=\"App\" />\n"
                                    "        </Android>\n"
                                    "    </Module>\n"
                                    "</ModuleInfoEntry>\n" ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( appDir, "src" ), "app.cpp", "/* source */\n" ) );
        // the package is used by a module the application depends on, not by the application itself
        CORE::CString glueDir = CORE::CombinePath( rootDir, "GlueLib" );
        ASSERT_TRUE( WriteTestFile( glueDir, "ModuleInfo.xml",
                                    "<ModuleInfoEntry>\n"
                                    "    <Module Name=\"GlueLib\" Type=\"SharedLibrary\" Platform=\"All\">\n"
                                    "    </Module>\n"
                                    "    <Module Platform=\"android\">\n"
                                    "        <Dependencies>\n"
                                    "            <Dependency Name=\"FakeAlias\" />\n"
                                    "        </Dependencies>\n"
                                    "        <Linker>\n"
                                    "            <Dependency Name=\"FakeAlias\" Type=\"StaticLibrary\" />\n"
                                    "        </Linker>\n"
                                    "    </Module>\n"
                                    "</ModuleInfoEntry>\n" ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( glueDir, "src" ), "glue.cpp", "/* source */\n" ) );
        ASSERT_TRUE( WriteTestFile( rootDir, "versions.properties",
                                    "ndkVersion=1.2.3\n"
                                    "compileSdk=37\n"
                                    "targetSdk=37\n"
                                    "minSdk=26\n"
                                    "cmakeVersion=3.30.4\n"
                                    "abis=arm64-v8a,x86_64\n"
                                    "agpVersion=9.5.3\n" ) );

        CFakeProvider provider;
        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().RegisterPackageProvider( &provider );

        PROJECTGEN::CProjectInfoPtr projectInfo = GatherTestProject( rootDir );
        ASSERT_TRUE( !projectInfo.IsNULL() );
        if ( projectInfo.IsNULL() )
        {
            PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().UnregisterPackageProvider( &provider );
            return;
        }

        CORE::CValueList params;
        params.Set( "androidgradlegen:OutputDir", CORE::CombinePath( rootDir, "gradle" ) );
        params.Set( "androidgradlegen:BuildDir", CORE::CombinePath( rootDir, "buildout" ) );
        params.Set( "androidgradlegen:VersionsFile", CORE::CombinePath( rootDir, "versions.properties" ) );
        PROJECTGEN::CAndroidGradleProjectGenerator generator;
        ASSERT_TRUE( generator.GenerateProject( *projectInfo, rootDir, false, params ) );

        CORE::CString build = LoadFile( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( rootDir, "gradle" ), "PackageDefinitionTest_exe_AppLib" ), "build.gradle.kts" ) );
        ASSERT_FALSE( build.IsNULLOrEmpty() );
        ASSERT_TRUE( Has( build, "implementation(\"org.example:fake-package:2.0\")" ) );

        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().UnregisterPackageProvider( &provider );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
