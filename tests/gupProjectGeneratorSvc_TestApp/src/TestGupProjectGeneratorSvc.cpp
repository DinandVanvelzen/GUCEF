/*
 *  gupProjectGeneratorSvc_TestApp: tests of gupProjectGeneratorSvc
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

#include <exception>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_AGENTIC_CMCPTOOLPROVIDER_H
#include "gucefAGENTIC_CMcpToolProvider.h"
#define GUCEF_AGENTIC_CMCPTOOLPROVIDER_H
#endif /* GUCEF_AGENTIC_CMCPTOOLPROVIDER_H ? */

#include "gupProjectGeneratorSvc_CService.h"
#include "TestGupProjectGeneratorSvc.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUPProjectGeneratorSvc;

namespace {

const char* ClientToken = "test-projectgen-token";

/*-------------------------------------------------------------------------*/

UInt64
NowInMs( void )
{
    return (UInt64) ( MT::PrecisionTickCount() / ( MT::PrecisionTimerResolution() / 1000.0 ) );
}

/*-------------------------------------------------------------------------*/

#define WAIT_UNTIL( condition, timeoutInMs )                                        \
    {                                                                               \
        UInt64 waitEnd_ = NowInMs() + (timeoutInMs);                               \
        while ( !( condition ) && NowInMs() < waitEnd_ )                            \
            MT::PrecisionDelay( 10 );                                               \
    }

/*-------------------------------------------------------------------------*/

CORE::CString
WorkDir( void )
{
    CORE::CString path = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( path, "gupProjectGeneratorSvc_TestApp_Work" );
    return path;
}

/*-------------------------------------------------------------------------*/

/** A file in the working directory with the text, readable by its owner only */
CORE::CString
WriteSecretFile( const CORE::CString& name, const CORE::CString& text )
{
    CORE::CString path = WorkDir();
    CORE::CreateDirs( CORE::CombinePath( path, "x" ) );
    path = CORE::CombinePath( path, name );
    CORE::WriteStringAsTextFile( path, text + "\n" );
    CORE::SetOwnerOnlyAccess( path );
    return path;
}

/*-------------------------------------------------------------------------*/

bool
WriteTestFile( const CORE::CString& dir, const CORE::CString& filename, const CORE::CString& content )
{
    if ( !CORE::CreateDirs( CORE::CombinePath( dir, "x" ) ) )
        return false;
    return CORE::WriteStringAsTextFile( CORE::CombinePath( dir, filename ), content );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ModuleInfoXml( const CORE::CString& name, const CORE::CString& type, const CORE::CString& dependency )
{
    CORE::CString deps;
    CORE::CString linker;
    if ( !dependency.IsNULLOrEmpty() )
    {
        deps = "            <Dependency Name=\"" + dependency + "\" />\n";
        linker = deps;
    }
    return "<ModuleInfoEntry>\n"
           "    <Module Name=\"" + name + "\" Type=\"" + type + "\" Platform=\"All\" Tags=\"fixture\" >\n"
           "        <Dependencies>\n" + deps + "        </Dependencies>\n"
           "        <Linker>\n" + linker + "        </Linker>\n"
           "    </Module>\n"
           "    <Module Platform=\"linux64\" >\n"
           "        <Preprocessor>\n"
           "            <Define String=\"FIXTURE_LINUX64\" />\n"
           "        </Preprocessor>\n"
           "    </Module>\n"
           "</ModuleInfoEntry>\n";
}

/*-------------------------------------------------------------------------*/

/** LibA <- LibB <- App below the root dir */
bool
CreateFixture( const CORE::CString& rootDir )
{
    return WriteTestFile( CORE::CombinePath( rootDir, "LibA" ), "ModuleInfo.xml", ModuleInfoXml( "LibA", "SharedLibrary", "" ) ) &&
           WriteTestFile( CORE::CombinePath( rootDir, "LibA/include" ), "LibA.h", "/* header */\n" ) &&
           WriteTestFile( CORE::CombinePath( rootDir, "LibA/src" ), "a.cpp", "/* source */\n" ) &&
           WriteTestFile( CORE::CombinePath( rootDir, "LibB" ), "ModuleInfo.xml", ModuleInfoXml( "LibB", "SharedLibrary", "LibA" ) ) &&
           WriteTestFile( CORE::CombinePath( rootDir, "LibB/src" ), "b.cpp", "/* source */\n" ) &&
           WriteTestFile( CORE::CombinePath( rootDir, "App" ), "ModuleInfo.xml", ModuleInfoXml( "App", "Executable", "LibB" ) ) &&
           WriteTestFile( CORE::CombinePath( rootDir, "App/src" ), "main.cpp", "/* source */\n" ) &&
           CORE::CreateDirs( CORE::CombinePath( rootDir, "out/x" ) );
}

/*-------------------------------------------------------------------------*/

/** The service on 127.0.0.1, pulsed on a thread of its own as the application loop does it in the program */
class CRunningService : public MT::CActiveObject
{
    public:

    CRunningService( void ) : m_pulseGenerator( CORE::CPulseGenerator::CreateSharedObj() ), m_service( GUCEF_NULL ), m_running( false ) {}

    virtual ~CRunningService()
    {
        Stop();
    }

    bool Start( const SServiceSettings& settings, CORE::CString& problem )
    {
        m_service = GUCEF_NEW CService( m_pulseGenerator );
        if ( !m_service->Start( settings, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gupProjectGeneratorSvc_TestApp: The service did not start: " + problem );
            return false;
        }
        m_running = true;
        return Activate( GUCEF_NULL, 1, 1 );
    }

    void Stop( void )
    {
        if ( m_running )
            Deactivate( false, true );
        m_running = false;
        if ( GUCEF_NULL != m_service )
        {
            m_service->Stop();
            GUCEF_DELETE m_service;
            m_service = GUCEF_NULL;
        }
    }

    CService& Get( void ) { return *m_service; }

    /** A tool provider as the chat hub makes one, with the token given */
    AGENTIC::CIAgentToolProviderPtr CreateProvider( const CORE::CString& token, bool allowChanges ) const
    {
        COM::CMcpClientSettings settings;
        settings.url = "http://127.0.0.1:" + CORE::UInt16ToString( m_service->GetBoundPort() ) + "/mcp";
        settings.tokenFile = WriteSecretFile( "client.token", token );
        settings.requestTimeoutMs = 120000;
        settings.clientName = "gupProjectGeneratorSvc_TestApp";
        COM::CMcpClientPtr client = COM::CMcpClient::Create();
        client->SetSettings( settings );
        return AGENTIC::CIAgentToolProviderPtr( GUCEF_NEW AGENTIC::CMcpToolProvider( client, allowChanges ) );
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_pulseGenerator->ForceDirectPulse();
        MT::PrecisionDelay( 1 );
        return false;
    }

    private:

    CORE::PulseGeneratorPtr m_pulseGenerator;
    CService* m_service;
    bool m_running;
};

/*-------------------------------------------------------------------------*/

SServiceSettings
SettingsFor( const CORE::CString& rootDir, const CORE::CString& scratchDir )
{
    SServiceSettings settings;
    settings.listen = "127.0.0.1:0";
    settings.tokenFile = WriteSecretFile( "server.token", ClientToken );
    settings.rootDirs.push_back( rootDir );
    settings.scratchDir = scratchDir;
    settings.params.Set( "outputDir", CORE::CombinePath( rootDir, "out" ) );
    settings.params.Set( "projectName", "Fixture" );
    // the generators that need no template files
    settings.generators.push_back( "xml" );
    settings.generators.push_back( "androidmake" );
    settings.debounceMs = 100;
    settings.verifyIntervalSecs = 0;
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
Call( AGENTIC::CIAgentToolProviderPtr provider, const char* tool, const CORE::CString& arguments, CORE::CString& output )
{
    AGENTIC::CToolCall call;
    call.id = "c1";
    call.name = tool;
    call.arguments = arguments;
    return provider->CallTool( call, GUCEF_NULL, output );
}

/*-------------------------------------------------------------------------*/

bool
Offers( const AGENTIC::TChatToolVector& tools, const char* name )
{
    for ( size_t i=0; i<tools.size(); ++i )
        if ( tools[ i ].name == name )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
Contains( const CORE::CString& text, const CORE::CString& part )
{
    return text.HasSubstr( part ) >= 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGupProjectGeneratorSvcTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "GupProjectGeneratorSvc" );

    WEB::CWebGlobal::Instance();
    const CORE::CString workDir = WorkDir();
    CORE::DeleteDir( workDir, true );
    const CORE::CString rootDir = CORE::CombinePath( workDir, "tree" );
    const CORE::CString scratchDir = CORE::CombinePath( workDir, "scratch" );
    bool ready = false;

    GUCEF_TESTFW_TESTCASE( "Test: settings that cannot work are refused before anything starts" )
        try
        {
            CORE::CString problem;
            ASSERT_TRUE( CService::LoadPlugins( problem ) );
            ASSERT_TRUE( CreateFixture( rootDir ) );
            ready = true;

            SServiceSettings settings = SettingsFor( rootDir, scratchDir );
            ASSERT_TRUE( settings.IsUsable( problem ) );
            ASSERT_FALSE( settings.allowTreeWrites );

            SServiceSettings noToken = settings;
            noToken.tokenFile.Clear();
            ASSERT_FALSE( noToken.IsUsable( problem ) );
            SServiceSettings noRoot = settings;
            noRoot.rootDirs.clear();
            ASSERT_FALSE( noRoot.IsUsable( problem ) );
            SServiceSettings missingRoot = settings;
            missingRoot.rootDirs[ 0 ] = CORE::CombinePath( workDir, "does-not-exist" );
            ASSERT_FALSE( missingRoot.IsUsable( problem ) );
            SServiceSettings noScratch = settings;
            noScratch.scratchDir.Clear();
            ASSERT_FALSE( noScratch.IsUsable( problem ) );
            // generated files are never made where the sources are
            SServiceSettings scratchInTree = settings;
            scratchInTree.scratchDir = CORE::CombinePath( rootDir, "scratch" );
            ASSERT_FALSE( scratchInTree.IsUsable( problem ) );
            SServiceSettings scratchHoldsTree = settings;
            scratchHoldsTree.scratchDir = workDir;
            ASSERT_FALSE( scratchHoldsTree.IsUsable( problem ) );
            SServiceSettings halfTls = settings;
            halfTls.tlsCert = "cert.pem";
            ASSERT_FALSE( halfTls.IsUsable( problem ) );

            CService service;
            ASSERT_FALSE( service.Start( scratchInTree, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_TRUE( 0 == service.GetBoundPort() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( !ready )
        return;

    GUCEF_TESTFW_TESTCASE( "Test: the tools answer questions about the project, for a client with the token only" )
        try
        {
            CRunningService service;
            CORE::CString problem;
            ASSERT_TRUE( service.Start( SettingsFor( rootDir, scratchDir ), problem ) );
            ASSERT_TRUE( service.Get().WaitUntilReady( 120000 ) );
            ASSERT_TRUE( service.Get().IsReady() );

            // another token, and none, get nothing
            AGENTIC::TChatToolVector tools;
            CORE::CString error;
            ASSERT_FALSE( service.CreateProvider( "not-the-token", true )->ListTools( tools, error ) );
            ASSERT_TRUE( tools.empty() );

            // regenerate only reports while the server is set to leave the tree alone: it changes nothing
            ASSERT_TRUE( service.CreateProvider( ClientToken, false )->ListTools( tools, error ) );
            ASSERT_TRUE( Offers( tools, "list_modules" ) && Offers( tools, "module_info" ) && Offers( tools, "dependency_closure" ) &&
                         Offers( tools, "dependents_of" ) && Offers( tools, "which_module_has_file" ) &&
                         Offers( tools, "generated_files_stale" ) && Offers( tools, "diff_since_commit" ) && Offers( tools, "regenerate" ) );

            AGENTIC::CIAgentToolProviderPtr provider = service.CreateProvider( ClientToken, false );
            CORE::CString output;
            ASSERT_TRUE( Call( provider, "list_modules", "{}", output ) );
            ASSERT_TRUE( Contains( output, "LibA" ) && Contains( output, "LibB" ) && Contains( output, "App" ) );
            ASSERT_TRUE( Call( provider, "list_modules", "{\"type\":\"executable\"}", output ) );
            ASSERT_TRUE( Contains( output, "App" ) && !Contains( output, "LibA" ) );
            ASSERT_TRUE( Call( provider, "list_modules", "{\"text\":\"liba\"}", output ) );
            ASSERT_TRUE( Contains( output, "LibA" ) && !Contains( output, "LibB" ) );

            ASSERT_TRUE( Call( provider, "module_info", "{\"module\":\"LibB\"}", output ) );
            ASSERT_TRUE( Contains( output, "LibA" ) && Contains( output, "App" ) && Contains( output, "SharedLibrary" ) );
            ASSERT_FALSE( Call( provider, "module_info", "{\"module\":\"NoSuchModule\"}", output ) && !Contains( output, "no module" ) );

            // the modules App needs, and those that need LibA
            ASSERT_TRUE( Call( provider, "dependency_closure", "{\"module\":\"App\"}", output ) );
            ASSERT_TRUE( Contains( output, "LibA" ) && Contains( output, "LibB" ) );
            ASSERT_TRUE( Call( provider, "dependency_closure", "{\"module\":\"LibA\"}", output ) );
            ASSERT_TRUE( !Contains( output, "LibB" ) && !Contains( output, "\"App\"" ) );
            ASSERT_TRUE( Call( provider, "dependents_of", "{\"module\":\"LibA\"}", output ) );
            ASSERT_TRUE( Contains( output, "LibB" ) && Contains( output, "App" ) );
            ASSERT_TRUE( Call( provider, "dependents_of", "{\"module\":\"LibA\",\"transitive\":false}", output ) );
            ASSERT_TRUE( Contains( output, "LibB" ) && !Contains( output, "\"App\"" ) );
            ASSERT_TRUE( Call( provider, "dependents_of", "{\"module\":\"App\"}", output ) );
            ASSERT_TRUE( Contains( output, "\"count\":0" ) || Contains( output, "\"count\": 0" ) );

            ASSERT_TRUE( Call( provider, "which_module_has_file", "{\"path\":\"LibB/src/b.cpp\"}", output ) );
            ASSERT_TRUE( Contains( output, "LibB" ) && !Contains( output, "LibA" ) );
            ASSERT_TRUE( Call( provider, "which_module_has_file", "{\"path\":\"Elsewhere/readme.txt\"}", output ) );
            ASSERT_TRUE( Contains( output, "false" ) );

            ASSERT_TRUE( Call( provider, "project_status", "{}", output ) );
            ASSERT_TRUE( Contains( output, "\"ready\":true" ) || Contains( output, "\"ready\": true" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a change on disk makes only the module it is in be read again, found by the watching" )
        try
        {
            CRunningService service;
            CORE::CString problem;
            ASSERT_TRUE( service.Start( SettingsFor( rootDir, scratchDir ), problem ) );
            ASSERT_TRUE( service.Get().WaitUntilReady( 120000 ) );
            ASSERT_TRUE( service.Get().GetStatus().watching );

            const CORE::CString libADir = CORE::RelativePath( CORE::CombinePath( rootDir, "LibA" ), true );
            const CORE::CString libBDir = CORE::RelativePath( CORE::CombinePath( rootDir, "LibB" ), true );
            const UInt64 revision = service.Get().GetStatus().revision;
            const UInt64 gathersBefore = service.Get().GetStatus().totalGatherCount;
            ASSERT_TRUE( 1 == service.Get().GetProjectState().GetGatherCount( libADir ) );

            // a new source file in a subdir of LibA
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "LibA/src/a2.cpp" ), "/* source */\n" ) );
            WAIT_UNTIL( service.Get().GetStatus().revision > revision, 30000 );
            ASSERT_TRUE( service.Get().GetStatus().revision > revision );
            ASSERT_TRUE( service.Get().WaitUntilUpToDate( 30000 ) );
            ASSERT_TRUE( service.Get().GetStatus().eventsSeen > 0 );
            ASSERT_TRUE( 2 == service.Get().GetProjectState().GetGatherCount( libADir ) );
            ASSERT_TRUE( 1 == service.Get().GetProjectState().GetGatherCount( libBDir ) );
            ASSERT_TRUE( gathersBefore + 1 == service.Get().GetStatus().totalGatherCount );
            ASSERT_TRUE( 1 == service.Get().GetStatus().lastRegatheredModuleDirs );

            // a file of a build tool in the module changes nothing the project is made of
            const UInt64 revisionAfterSource = service.Get().GetStatus().revision;
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "LibB/CMakeLists.txt" ), "# generated\n" ) );
            WAIT_UNTIL( service.Get().GetStatus().eventsSeen > 1, 10000 );
            ASSERT_TRUE( service.Get().WaitUntilUpToDate( 30000 ) );
            ASSERT_TRUE( revisionAfterSource == service.Get().GetStatus().revision );
            ASSERT_TRUE( 1 == service.Get().GetProjectState().GetGatherCount( libBDir ) );

            // a new module with a dependency on LibA
            const UInt64 revisionBeforeModule = service.Get().GetStatus().revision;
            ASSERT_TRUE( WriteTestFile( CORE::CombinePath( rootDir, "LibC" ), "ModuleInfo.xml", ModuleInfoXml( "LibC", "SharedLibrary", "LibA" ) ) );
            WAIT_UNTIL( service.Get().GetStatus().revision > revisionBeforeModule, 30000 );
            ASSERT_TRUE( service.Get().WaitUntilUpToDate( 30000 ) );
            AGENTIC::CIAgentToolProviderPtr provider = service.CreateProvider( ClientToken, false );
            CORE::CString output;
            ASSERT_TRUE( Call( provider, "dependents_of", "{\"module\":\"LibA\",\"transitive\":false}", output ) );
            ASSERT_TRUE( Contains( output, "LibC" ) && Contains( output, "LibB" ) );

            // a module that goes
            const UInt64 revisionBeforeRemoval = service.Get().GetStatus().revision;
            ASSERT_TRUE( CORE::DeleteDir( CORE::CombinePath( rootDir, "LibC" ), true ) );
            WAIT_UNTIL( service.Get().GetStatus().revision > revisionBeforeRemoval, 30000 );
            ASSERT_TRUE( service.Get().WaitUntilUpToDate( 30000 ) );
            ASSERT_TRUE( Call( provider, "dependents_of", "{\"module\":\"LibA\",\"transitive\":false}", output ) );
            ASSERT_TRUE( !Contains( output, "LibC" ) && Contains( output, "LibB" ) );

            // a dependency changed in the definition of a module changes what depends on what
            const UInt64 revisionBeforeDependency = service.Get().GetStatus().revision;
            ASSERT_TRUE( WriteTestFile( CORE::CombinePath( rootDir, "App" ), "ModuleInfo.xml", ModuleInfoXml( "App", "Executable", "LibA" ) ) );
            WAIT_UNTIL( service.Get().GetStatus().revision > revisionBeforeDependency, 30000 );
            ASSERT_TRUE( service.Get().WaitUntilUpToDate( 30000 ) );
            ASSERT_TRUE( Call( provider, "dependents_of", "{\"module\":\"LibB\"}", output ) );
            ASSERT_TRUE( !Contains( output, "\"App\"" ) );
            // restore
            ASSERT_TRUE( WriteTestFile( CORE::CombinePath( rootDir, "App" ), "ModuleInfo.xml", ModuleInfoXml( "App", "Executable", "LibB" ) ) );
            WAIT_UNTIL( service.Get().GetStatus().revision > revisionBeforeDependency + 0, 30000 );
            ASSERT_TRUE( service.Get().WaitUntilUpToDate( 30000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: without the watching, refresh finds the changes the tools ask for" )
        try
        {
            SServiceSettings settings = SettingsFor( rootDir, scratchDir );
            settings.watch = false;
            CRunningService service;
            CORE::CString problem;
            ASSERT_TRUE( service.Start( settings, problem ) );
            ASSERT_TRUE( service.Get().WaitUntilReady( 120000 ) );
            ASSERT_FALSE( service.Get().GetStatus().watching );

            ASSERT_TRUE( WriteTestFile( CORE::CombinePath( rootDir, "LibD" ), "ModuleInfo.xml", ModuleInfoXml( "LibD", "StaticLibrary", "" ) ) );
            AGENTIC::CIAgentToolProviderPtr provider = service.CreateProvider( ClientToken, false );
            CORE::CString output;
            ASSERT_TRUE( Call( provider, "list_modules", "{\"text\":\"libd\"}", output ) );
            ASSERT_FALSE( Contains( output, "LibD" ) );
            ASSERT_TRUE( Call( provider, "refresh", "{\"verify_all\":true}", output ) );
            ASSERT_TRUE( Contains( output, "LibD" ) );
            ASSERT_TRUE( Call( provider, "list_modules", "{\"text\":\"libd\"}", output ) );
            ASSERT_TRUE( Contains( output, "LibD" ) );
            service.Stop();
            ASSERT_TRUE( CORE::DeleteDir( CORE::CombinePath( rootDir, "LibD" ), true ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a watcher that may have missed changes makes the next refresh verify all module dirs" )
        try
        {
            SServiceSettings settings = SettingsFor( rootDir, scratchDir );
            settings.watch = false;
            CRunningService service;
            CORE::CString problem;
            ASSERT_TRUE( service.Start( settings, problem ) );
            ASSERT_TRUE( service.Get().WaitUntilReady( 120000 ) );
            ASSERT_TRUE( service.Get().WaitUntilUpToDate( 60000 ) );

            // a change nobody noted, as when the queue of the operating system overflowed
            const CORE::CString unnoted = CORE::CombinePath( rootDir, "LibB/src/unnoted.cpp" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( unnoted, "/* source */\n" ) );
            ASSERT_FALSE( service.Get().GetProjectState().HasPendingChanges() );

            service.Get().OnRescanNeeded( rootDir, rootDir );
            ASSERT_TRUE( 1 == service.Get().GetStatus().rescansNeeded );
            ASSERT_TRUE( service.Get().GetProjectState().HasPendingChanges() );
            ASSERT_TRUE( service.Get().WaitUntilUpToDate( 60000 ) );
            const UInt32 moduleDirs = service.Get().GetStatus().moduleDirCount;
            ASSERT_TRUE( moduleDirs >= 3 );

            PROJECTGEN::CProjectInfoPtr info = service.Get().GetProjectInfo();
            ASSERT_TRUE( !info.IsNULL() );
            PROJECTGEN::CModuleInfoEntryPtr libB = info->GetModuleInfoEntry( "LibB" );
            ASSERT_TRUE( !libB.IsNULL() );
            bool found = false;
            if ( !libB.IsNULL() )
            {
                const PROJECTGEN::TModuleInfoPtrMap& perPlatform = libB->GetModulesPerPlatform();
                for ( PROJECTGEN::TModuleInfoPtrMap::const_iterator p = perPlatform.begin(); p != perPlatform.end(); ++p )
                {
                    const PROJECTGEN::TStringSetMap& sources = (*p).second->GetSourceDirs();
                    for ( PROJECTGEN::TStringSetMap::const_iterator s = sources.begin(); s != sources.end(); ++s )
                        if ( (*s).second.find( "unnoted.cpp" ) != (*s).second.end() )
                            found = true;
                }
            }
            ASSERT_TRUE( found );
            service.Stop();
            ASSERT_TRUE( CORE::DeleteFile( unnoted ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: generated files that differ from regeneration are found, and regenerate leaves the tree alone by default" )
        try
        {
            CRunningService service;
            CORE::CString problem;
            ASSERT_TRUE( service.Start( SettingsFor( rootDir, scratchDir ), problem ) );
            ASSERT_TRUE( service.Get().WaitUntilReady( 120000 ) );
            AGENTIC::CIAgentToolProviderPtr provider = service.CreateProvider( ClientToken, false );
            CORE::CString output;

            const CORE::CString androidA = CORE::CombinePath( rootDir, "LibA/Android.mk" );
            ASSERT_FALSE( CORE::FileExists( androidA ) );
            ASSERT_TRUE( Call( provider, "generated_files_stale", "{}", output ) );
            ASSERT_TRUE( Contains( output, "LibA/Android.mk" ) && Contains( output, "missing" ) );
            ASSERT_TRUE( Contains( output, "LibB/Android.mk" ) );

            // the report names what would change; the tree is as it was
            ASSERT_TRUE( Call( provider, "regenerate", "{\"modules\":[\"LibA\"]}", output ) );
            ASSERT_TRUE( Contains( output, "LibA/Android.mk" ) && !Contains( output, "LibB/Android.mk" ) );
            ASSERT_FALSE( CORE::FileExists( androidA ) );
            ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( rootDir, "LibB/Android.mk" ) ) );
            ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( rootDir, "out/Project.xml" ) ) );
            // a failure of the work is an error result for the client
            const bool unknownModuleAccepted = Call( provider, "regenerate", "{\"modules\":[\"NoSuchModule\"]}", output );
            ASSERT_TRUE( !unknownModuleAccepted || Contains( output, "no module" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: with writes to the tree enabled regenerate writes the files of the modules asked for, and then nothing is stale" )
        try
        {
            SServiceSettings settings = SettingsFor( rootDir, scratchDir );
            settings.allowTreeWrites = true;
            CRunningService service;
            CORE::CString problem;
            ASSERT_TRUE( service.Start( settings, problem ) );
            ASSERT_TRUE( service.Get().WaitUntilReady( 120000 ) );
            ASSERT_TRUE( service.Get().GetStatus().treeWritesAllowed );

            // the client takes tools that change things
            AGENTIC::TChatToolVector tools;
            CORE::CString error;
            ASSERT_TRUE( service.CreateProvider( ClientToken, true )->ListTools( tools, error ) );
            ASSERT_TRUE( Offers( tools, "regenerate" ) );
            ASSERT_FALSE( Offers( tools, "nothing_like_it" ) );
            AGENTIC::CIAgentToolProviderPtr provider = service.CreateProvider( ClientToken, true );
            CORE::CString output;

            ASSERT_TRUE( Call( provider, "regenerate", "{\"modules\":[\"LibA\"]}", output ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( rootDir, "LibA/Android.mk" ) ) );
            ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( rootDir, "LibB/Android.mk" ) ) );
            ASSERT_TRUE( Call( provider, "generated_files_stale", "{}", output ) );
            ASSERT_TRUE( Contains( output, "LibB/Android.mk" ) && !Contains( output, "LibA/Android.mk" ) );

            ASSERT_TRUE( Call( provider, "regenerate", "{}", output ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( rootDir, "LibB/Android.mk" ) ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( rootDir, "App/Android.mk" ) ) );
            ASSERT_TRUE( service.Get().WaitUntilUpToDate( 30000 ) );
            ASSERT_TRUE( Call( provider, "generated_files_stale", "{}", output ) );
            ASSERT_TRUE( Contains( output, "\"stale\":false" ) || Contains( output, "\"stale\": false" ) );

            // a new source file makes the generated files of its module stale
            const UInt64 eventsBefore = service.Get().GetStatus().eventsSeen;
            const UInt64 revisionBefore = service.Get().GetStatus().revision;
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "LibB/src/b2.cpp" ), "/* source */\n" ) );
            WAIT_UNTIL( service.Get().GetStatus().revision > revisionBefore, 30000 );
            ASSERT_TRUE( service.Get().GetStatus().eventsSeen > eventsBefore );
            ASSERT_TRUE( service.Get().WaitUntilUpToDate( 30000 ) );
            ASSERT_TRUE( Call( provider, "generated_files_stale", "{}", output ) );
            ASSERT_TRUE( Contains( output, "LibB/Android.mk" ) && !Contains( output, "LibA/Android.mk" ) && !Contains( output, "App/Android.mk" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the modules changed since a commit, and what depends on them" )
        try
        {
            CRunningService service;
            CORE::CString problem;
            ASSERT_TRUE( service.Start( SettingsFor( rootDir, scratchDir ), problem ) );
            ASSERT_TRUE( service.Get().WaitUntilReady( 120000 ) );

            // the fixture is a repository of its own
            CORE::CString gitOutput;
            CORE::CString::StringVector args;
            args.push_back( "init" );
            if ( !service.Get().RunGit( args, gitOutput, problem ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gupProjectGeneratorSvc_TestApp: git is not available, diff_since_commit is not tried: " + problem );
            }
            else
            {
                args.clear();
                args.push_back( "add" );
                args.push_back( "-A" );
                ASSERT_TRUE( service.Get().RunGit( args, gitOutput, problem ) );
                args.clear();
                args.push_back( "-c" );
                args.push_back( "user.name=test" );
                args.push_back( "-c" );
                args.push_back( "user.email=test@example.invalid" );
                args.push_back( "-c" );
                args.push_back( "commit.gpgsign=false" );
                args.push_back( "commit" );
                args.push_back( "-q" );
                args.push_back( "-m" );
                args.push_back( "fixture" );
                ASSERT_TRUE( service.Get().RunGit( args, gitOutput, problem ) );

                AGENTIC::CIAgentToolProviderPtr provider = service.CreateProvider( ClientToken, false );
                CORE::CString output;
                ASSERT_TRUE( Call( provider, "diff_since_commit", "{\"ref\":\"HEAD\"}", output ) );
                ASSERT_TRUE( !Contains( output, "LibB/src" ) );

                // a changed file of LibA, a file of LibB git does not know yet and one outside all modules
                ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "LibA/src/a.cpp" ), "/* changed */\n" ) );
                ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "LibB/src/untracked.cpp" ), "/* new */\n" ) );
                ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "notes.txt" ), "notes\n" ) );
                ASSERT_TRUE( Call( provider, "diff_since_commit", "{\"ref\":\"HEAD\"}", output ) );
                ASSERT_TRUE( Contains( output, "LibA/src/a.cpp" ) && Contains( output, "LibB/src/untracked.cpp" ) && Contains( output, "notes.txt" ) );
                ASSERT_TRUE( Contains( output, "changedModules" ) );
                ASSERT_TRUE( !Contains( output, "App/src" ) );

                ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( rootDir, "LibB/src/untracked.cpp" ), "/* new */\n" ) );
                ASSERT_TRUE( Call( provider, "diff_since_commit", "{\"ref\":\"HEAD\",\"include_dependents\":true}", output ) );
                ASSERT_TRUE( Contains( output, "\"App\"" ) );

                // a ref git could read as an option is refused
                const bool refused = !Call( provider, "diff_since_commit", "{\"ref\":\"--output=/tmp/gup_should_not_exist\"}", output ) ||
                                     Contains( output, "not a name git can take" );
                ASSERT_TRUE( refused );
                ASSERT_FALSE( CORE::FileExists( "/tmp/gup_should_not_exist" ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::DeleteDir( workDir, true );
}
