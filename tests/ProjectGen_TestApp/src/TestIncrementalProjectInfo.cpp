/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string>
#include <cstdio>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H
#include "gucefProjectGen_CDirCrawlingProjectInfoGatherer.h"
#define GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H
#endif /* GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H ? */

#ifndef GUCEF_PROJECTGEN_CINCREMENTALPROJECTINFO_H
#include "gucefProjectGen_CIncrementalProjectInfo.h"
#define GUCEF_PROJECTGEN_CINCREMENTALPROJECTINFO_H
#endif /* GUCEF_PROJECTGEN_CINCREMENTALPROJECTINFO_H ? */

#ifndef GUCEF_PROJECTGEN_CSCRATCHGENERATION_H
#include "gucefProjectGen_CScratchGeneration.h"
#define GUCEF_PROJECTGEN_CSCRATCHGENERATION_H
#endif /* GUCEF_PROJECTGEN_CSCRATCHGENERATION_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTGROUP_H
#include "gucefCORE_CFutureResultGroup.h"
#define GUCEF_CORE_CFUTURERESULTGROUP_H
#endif /* GUCEF_CORE_CFUTURERESULTGROUP_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestIncrementalProjectInfo.h"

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

namespace {

/*-------------------------------------------------------------------------*/

bool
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

bool
WriteTestFile( const CORE::CString& dir      ,
               const CORE::CString& filename ,
               const CORE::CString& content  )
{GUCEF_TRACE;

    if ( !CORE::CreateDirs( CORE::CombinePath( dir, "x" ) ) )
        return false;
    return CORE::WriteStringAsTextFile( CORE::CombinePath( dir, filename ), content );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ModuleInfoXml( const CORE::CString& name, const CORE::CString& type, const CORE::CString& dependencies )
{GUCEF_TRACE;

    CORE::CString deps;
    CORE::CString linker;
    CORE::CString::StringVector names = dependencies.ParseElements( ';', false );
    for ( size_t i=0; i<names.size(); ++i )
    {
        deps += "            <Dependency Name=\"" + names[ i ] + "\" />\n";
        linker += "            <Dependency Name=\"" + names[ i ] + "\" />\n";
    }
    return "<ModuleInfoEntry>\n"
           "    <Module Name=\"" + name + "\" Type=\"" + type + "\" Platform=\"All\" Tags=\"test\" >\n"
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

/** LibA <- LibB <- App */
bool
CreateFixture( const CORE::CString& rootDir )
{GUCEF_TRACE;

    return WriteTestFile( CORE::CombinePath( rootDir, "LibA" ), "ModuleInfo.xml", ModuleInfoXml( "LibA", "SharedLibrary", "" ) ) &&
           WriteTestFile( CORE::CombinePath( rootDir, "LibA/include" ), "LibA.h", "/* header */\n" ) &&
           WriteTestFile( CORE::CombinePath( rootDir, "LibA/src" ), "a.cpp", "/* source */\n" ) &&
           WriteTestFile( CORE::CombinePath( rootDir, "LibB" ), "ModuleInfo.xml", ModuleInfoXml( "LibB", "SharedLibrary", "LibA" ) ) &&
           WriteTestFile( CORE::CombinePath( rootDir, "LibB/src" ), "b.cpp", "/* source */\n" ) &&
           WriteTestFile( CORE::CombinePath( rootDir, "App" ), "ModuleInfo.xml", ModuleInfoXml( "App", "Executable", "LibB" ) ) &&
           WriteTestFile( CORE::CombinePath( rootDir, "App/src" ), "main.cpp", "/* source */\n" );
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CreateConfig( void )
{GUCEF_TRACE;

    CORE::CDataNode config( "ProjectGenerator" );
    CORE::CDataNode* platformDefs = config.AddChild( "PlatformDefinitions" );
    CORE::CDataNode* linux64 = platformDefs->AddChild( "linux64" );
    linux64->SetAttribute( "Aliases", "linux;linuxlike" );
    linux64->SetAttribute( "PlatformDirs", "linux64;linux" );
    CORE::CDataNode* win64 = platformDefs->AddChild( "win64" );
    win64->SetAttribute( "Aliases", "mswin;windows" );
    win64->SetAttribute( "PlatformDirs", "win64;mswin;windows" );
    return config;
}

/*-------------------------------------------------------------------------*/

/** The facts of the project that make up what generators write, as text lines in order */
CORE::CString
DescribeProjectInfo( const PROJECTGEN::CProjectInfoPtr& info )
{GUCEF_TRACE;

    std::string text;
    if ( info.IsNULL() )
        return "<no project information>";
    PROJECTGEN::TStringToModuleInfoEntryPtrMap::const_iterator e = info->modules.begin();
    while ( e != info->modules.end() )
    {
        const PROJECTGEN::CModuleInfoEntryPtr& entry = (*e).second;
        text.append( ( CORE::CString( "module " ) + (*e).first + " order=" + CORE::ToString( entry->GetBuildOrder( PROJECTGEN::KnownPlatforms::AllPlatforms ) ) +
                       " relroot=" + entry->GetProjectRelativePathToModuleRootDir() + "\n" ).C_String() );

        const PROJECTGEN::TModuleInfoPtrMap& perPlatform = entry->GetModulesPerPlatform();
        PROJECTGEN::TModuleInfoPtrMap::const_iterator p = perPlatform.begin();
        while ( p != perPlatform.end() )
        {
            const PROJECTGEN::CModuleInfoPtr& moduleInfo = (*p).second;
            text.append( ( CORE::CString( "" ) + "  platform " + (*p).first + " type=" + CORE::ToString( (Int32) moduleInfo->moduleType ) + "\n" ).C_String() );

            const PROJECTGEN::TStringSet& deps = moduleInfo->GetNamesOfDependencies();
            for ( PROJECTGEN::TStringSet::const_iterator d = deps.begin(); d != deps.end(); ++d )
                text.append( ( CORE::CString( "" ) + "    dep " + (*d) + "\n" ).C_String() );

            const PROJECTGEN::TStringSetMap& sources = moduleInfo->GetSourceDirs();
            for ( PROJECTGEN::TStringSetMap::const_iterator s = sources.begin(); s != sources.end(); ++s )
                for ( PROJECTGEN::TStringSet::const_iterator f = (*s).second.begin(); f != (*s).second.end(); ++f )
                    text.append( ( CORE::CString( "" ) + "    src " + (*s).first + "/" + (*f) + "\n" ).C_String() );

            const PROJECTGEN::TStringSetMap& includes = moduleInfo->GetIncludeDirs();
            for ( PROJECTGEN::TStringSetMap::const_iterator s = includes.begin(); s != includes.end(); ++s )
                for ( PROJECTGEN::TStringSet::const_iterator f = (*s).second.begin(); f != (*s).second.end(); ++f )
                    text.append( ( CORE::CString( "" ) + "    inc " + (*s).first + "/" + (*f) + "\n" ).C_String() );

            for ( PROJECTGEN::TStringSet::const_iterator d = moduleInfo->dependencyIncludeDirs.begin(); d != moduleInfo->dependencyIncludeDirs.end(); ++d )
                text.append( ( CORE::CString( "" ) + "    depinc " + (*d) + "\n" ).C_String() );
            ++p;
        }
        ++e;
    }
    return CORE::CString( text.c_str() );
}

/*-------------------------------------------------------------------------*/

PROJECTGEN::CProjectInfoPtr
GatherInFull( const CORE::CString& rootDir, const CORE::CDataNode& config, const CORE::CValueList& params )
{GUCEF_TRACE;

    PROJECTGEN::CProjectInfoPtr info = PROJECTGEN::CProjectInfo::CreateSharedObj();
    info->ApplyConfig( config );
    info->SetSetttings( params );
    PROJECTGEN::CDirCrawlingProjectInfoGatherer gatherer;
    PROJECTGEN::TStringVector rootDirs;
    rootDirs.push_back( rootDir );
    if ( !gatherer.GatherInfo( rootDirs, info, params ) )
        return PROJECTGEN::CProjectInfoPtr();
    return info;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FileContent( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString content;
    CORE::LoadTextFileAsString( path, content );
    return content;
}

/*-------------------------------------------------------------------------*/

/** The dir with the templates of the CMake generator: GUCEF_HOME or the repository the test program is in */
CORE::CString
FindCMakeTemplateDir( void )
{GUCEF_TRACE;

    CORE::CString candidates[ 2 ];
    candidates[ 0 ] = CORE::GetEnv( "GUCEF_HOME" );
    candidates[ 1 ] = CORE::RelativePath( "$MODULEDIR$", true );
    for ( int c=0; c<2; ++c )
    {
        CORE::CString dir = candidates[ c ];
        for ( int up=0; up<8 && !dir.IsNULLOrEmpty(); ++up )
        {
            CORE::CString templates = CORE::CombinePath( dir, "projects/CMake/ProjectGenTemplates" );
            if ( CORE::DirExists( templates ) )
                return templates;
            dir = CORE::StripFilename( dir );
        }
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformIncrementalProjectInfoTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "IncrementalProjectInfo" );

    const CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_Incremental" );
    const CORE::CString libADir = CORE::CombinePath( rootDir, "LibA" );
    const CORE::CString libBDir = CORE::CombinePath( rootDir, "LibB" );
    const CORE::CString appDir = CORE::CombinePath( rootDir, "App" );
    CORE::CDataNode config = CreateConfig();
    CORE::CValueList params;
    params.Set( "projectName", "Incremental" );
    params.Set( "dirsToIgnore", ".git;.svn" );

    PROJECTGEN::CIncrementalProjectInfo incremental;
    PROJECTGEN::TStringVector rootDirs;
    rootDirs.push_back( rootDir );
    bool ready = false;

    GUCEF_TESTFW_TESTCASE( "Incremental: the first gathering is the same as a full gathering" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );
        CORE::DeleteDir( rootDir, true );
        ASSERT_TRUE( CreateFixture( rootDir ) );

        incremental.SetConfig( config );
        incremental.SetParams( params );
        incremental.SetRootDirs( rootDirs );
        ASSERT_TRUE( incremental.Initialize() );
        ready = true;

        PROJECTGEN::CProjectInfoPtr info = incremental.GetProjectInfo();
        ASSERT_TRUE( !info.IsNULL() );
        ASSERT_TRUE( 1 == incremental.GetRevision() );
        ASSERT_TRUE( 3 == incremental.GetModuleDirs().size() );
        ASSERT_TRUE( 1 == incremental.GetGatherCount( libADir ) );
        ASSERT_TRUE( 1 == incremental.GetGatherCount( libBDir ) );
        ASSERT_TRUE( 1 == incremental.GetGatherCount( appDir ) );
        ASSERT_TRUE( !info->GetModuleInfoEntry( "LibA" ).IsNULL() );
        ASSERT_TRUE( !info->GetModuleInfoEntry( "App" ).IsNULL() );

        PROJECTGEN::CProjectInfoPtr full = GatherInFull( rootDir, config, params );
        ASSERT_TRUE( !full.IsNULL() );
        ASSERT_TRUE( DescribeProjectInfo( info ) == DescribeProjectInfo( full ) );
        ASSERT_TRUE( !DescribeProjectInfo( info ).IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    if ( !ready )
        return;

    GUCEF_TESTFW_TESTCASE( "Incremental: a new file in a module reads only that module again and gives the result of a full gathering" )
    try
    {
        PROJECTGEN::CProjectInfoPtr before = incremental.GetProjectInfo();
        const CORE::CString extra = CORE::CombinePath( libADir, "src/extra.cpp" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( extra, "/* source */\n" ) );
        ASSERT_TRUE( incremental.FindModuleDirForPath( extra ) == libADir );
        ASSERT_FALSE( incremental.HasPendingChanges() );
        incremental.MarkPathChanged( extra, false );
        ASSERT_TRUE( incremental.HasPendingChanges() );

        PROJECTGEN::CIncrementalRefreshReport report;
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_FALSE( incremental.HasPendingChanges() );
        ASSERT_FALSE( report.fullGather );
        ASSERT_FALSE( report.rediscovered );
        ASSERT_TRUE( report.projectInfoRebuilt );
        ASSERT_TRUE( 1 == report.regatheredModuleDirs.size() );
        ASSERT_TRUE( report.regatheredModuleDirs.find( libADir ) != report.regatheredModuleDirs.end() );
        ASSERT_TRUE( 2 == incremental.GetRevision() );
        ASSERT_TRUE( 2 == incremental.GetGatherCount( libADir ) );
        ASSERT_TRUE( 1 == incremental.GetGatherCount( libBDir ) );
        ASSERT_TRUE( 1 == incremental.GetGatherCount( appDir ) );

        // the earlier project information is not changed, the new one has the file
        PROJECTGEN::CProjectInfoPtr after = incremental.GetProjectInfo();
        ASSERT_TRUE( after.GetPointerAlways() != before.GetPointerAlways() );
        ASSERT_TRUE( DescribeProjectInfo( before ).HasSubstr( "extra.cpp" ) < 0 );
        ASSERT_TRUE( DescribeProjectInfo( after ).HasSubstr( "extra.cpp" ) >= 0 );

        PROJECTGEN::CProjectInfoPtr full = GatherInFull( rootDir, config, params );
        ASSERT_TRUE( !full.IsNULL() );
        ASSERT_TRUE( DescribeProjectInfo( after ) == DescribeProjectInfo( full ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Incremental: a change that is not an input, such as a generated build file, reads nothing" )
    try
    {
        const UInt64 revision = incremental.GetRevision();
        const CORE::CString generated = CORE::CombinePath( libADir, "CMakeLists.txt" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( generated, "# generated\n" ) );
        incremental.MarkPathChanged( generated, false );
        ASSERT_TRUE( incremental.HasPendingChanges() );

        PROJECTGEN::CIncrementalRefreshReport report;
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( 1 == report.modulesChecked );
        ASSERT_TRUE( report.regatheredModuleDirs.empty() );
        ASSERT_FALSE( report.projectInfoRebuilt );
        ASSERT_TRUE( revision == incremental.GetRevision() );
        ASSERT_TRUE( 2 == incremental.GetGatherCount( libADir ) );

        // paths outside the root dirs and in ignored dirs are no changes
        incremental.MarkPathChanged( CORE::CombinePath( CORE::TempDir(), "elsewhere/file.cpp" ), false );
        incremental.MarkPathChanged( CORE::CombinePath( libADir, ".git/index" ), false );
        ASSERT_FALSE( incremental.HasPendingChanges() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Incremental: a changed definition changes the dependencies of the project" )
    try
    {
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( appDir, "ModuleInfo.xml" ), ModuleInfoXml( "App", "Executable", "LibA" ) ) );
        incremental.MarkPathChanged( CORE::CombinePath( appDir, "ModuleInfo.xml" ), false );

        PROJECTGEN::CIncrementalRefreshReport report;
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( report.rediscovered );
        ASSERT_TRUE( report.addedModuleDirs.empty() );
        ASSERT_TRUE( report.removedModuleDirs.empty() );
        ASSERT_TRUE( 1 == report.regatheredModuleDirs.size() );
        ASSERT_TRUE( report.regatheredModuleDirs.find( appDir ) != report.regatheredModuleDirs.end() );

        PROJECTGEN::CProjectInfoPtr info = incremental.GetProjectInfo();
        PROJECTGEN::CModuleInfoEntryPtr app = info->GetModuleInfoEntry( "App" );
        ASSERT_TRUE( !app.IsNULL() );
        if ( !app.IsNULL() )
        {
            ASSERT_TRUE( app->HasDependency( PROJECTGEN::KnownPlatforms::AllPlatforms, "LibA" ) );
            ASSERT_FALSE( app->HasDependency( PROJECTGEN::KnownPlatforms::AllPlatforms, "LibB" ) );
        }
        PROJECTGEN::CProjectInfoPtr full = GatherInFull( rootDir, config, params );
        ASSERT_TRUE( !full.IsNULL() );
        ASSERT_TRUE( DescribeProjectInfo( info ) == DescribeProjectInfo( full ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Incremental: a module that appears and a module that goes" )
    try
    {
        const CORE::CString libCDir = CORE::CombinePath( rootDir, "LibC" );
        ASSERT_TRUE( WriteTestFile( libCDir, "ModuleInfo.xml", ModuleInfoXml( "LibC", "StaticLibrary", "LibA" ) ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( libCDir, "src" ), "c.cpp", "/* source */\n" ) );
        incremental.MarkPathChanged( libCDir, true );
        incremental.MarkPathChanged( CORE::CombinePath( libCDir, "ModuleInfo.xml" ), false );

        PROJECTGEN::CIncrementalRefreshReport report;
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( report.rediscovered );
        ASSERT_TRUE( 1 == report.addedModuleDirs.size() );
        ASSERT_TRUE( report.addedModuleDirs.find( libCDir ) != report.addedModuleDirs.end() );
        ASSERT_TRUE( report.removedModuleDirs.empty() );
        ASSERT_TRUE( 1 == report.regatheredModuleDirs.size() );
        ASSERT_TRUE( 4 == incremental.GetModuleDirs().size() );
        ASSERT_TRUE( !incremental.GetProjectInfo()->GetModuleInfoEntry( "LibC" ).IsNULL() );

        PROJECTGEN::CProjectInfoPtr full = GatherInFull( rootDir, config, params );
        ASSERT_TRUE( !full.IsNULL() );
        ASSERT_TRUE( DescribeProjectInfo( incremental.GetProjectInfo() ) == DescribeProjectInfo( full ) );

        ASSERT_TRUE( CORE::DeleteDir( libCDir, true ) );
        incremental.MarkPathChanged( libCDir, true );
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( 1 == report.removedModuleDirs.size() );
        ASSERT_TRUE( report.addedModuleDirs.empty() );
        ASSERT_TRUE( report.regatheredModuleDirs.empty() );
        ASSERT_TRUE( report.projectInfoRebuilt );
        ASSERT_TRUE( 3 == incremental.GetModuleDirs().size() );
        ASSERT_TRUE( incremental.GetProjectInfo()->GetModuleInfoEntry( "LibC" ).IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Incremental: a change that was not noted is found by a verification" )
    try
    {
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( libBDir, "src/silent.cpp" ), "/* source */\n" ) );
        ASSERT_FALSE( incremental.HasPendingChanges() );
        incremental.MarkVerifyAll();

        PROJECTGEN::CIncrementalRefreshReport report;
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( 3 == report.modulesChecked );
        ASSERT_TRUE( 1 == report.regatheredModuleDirs.size() );
        ASSERT_TRUE( report.regatheredModuleDirs.find( libBDir ) != report.regatheredModuleDirs.end() );
        ASSERT_TRUE( DescribeProjectInfo( incremental.GetProjectInfo() ).HasSubstr( "silent.cpp" ) >= 0 );

        // nothing changed since: nothing is read
        incremental.MarkVerifyAll();
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( report.regatheredModuleDirs.empty() );
        ASSERT_FALSE( report.projectInfoRebuilt );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Incremental: processing instructions apply to the dirs of other modules, so everything is read again" )
    try
    {
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( libADir, "src/ProjectGenInstructions.xml" ),
                          "<PROJECTGENERATOR>\n"
                          "    <EXCLUDES PLATFORM=\"ALL\">\n"
                          "        <ITEM NAME=\"extra.cpp\" TYPE=\"FILE\" />\n"
                          "    </EXCLUDES>\n"
                          "</PROJECTGENERATOR>\n" ) );
        incremental.MarkPathChanged( CORE::CombinePath( libADir, "src/ProjectGenInstructions.xml" ), false );

        PROJECTGEN::CIncrementalRefreshReport report;
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( report.fullGather );
        ASSERT_TRUE( 3 == report.regatheredModuleDirs.size() );
        ASSERT_TRUE( DescribeProjectInfo( incremental.GetProjectInfo() ).HasSubstr( "extra.cpp" ) < 0 );

        PROJECTGEN::CProjectInfoPtr full = GatherInFull( rootDir, config, params );
        ASSERT_TRUE( !full.IsNULL() );
        ASSERT_TRUE( DescribeProjectInfo( incremental.GetProjectInfo() ) == DescribeProjectInfo( full ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ScratchGeneration: the generators write to the scratch dir and are compared with the tree, which stays as it is" )
    try
    {
        const CORE::CString outputDir = CORE::CombinePath( rootDir, "out" );
        const CORE::CString scratchDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_Incremental_Scratch" );
        CORE::CreateDirs( CORE::CombinePath( outputDir, "x" ) );

        CORE::CValueList generatorParams = params;
        generatorParams.Set( "outputDir", outputDir );
        CORE::CString::StringVector generators;
        generators.push_back( "xml" );
        generators.push_back( "androidmake" );
        generators.push_back( "arduinocli" );
        const CORE::CString templateDir = FindCMakeTemplateDir();
        if ( !templateDir.IsNULLOrEmpty() )
        {
            generators.push_back( "cmake" );
            generatorParams.Set( "cmakegen:TemplateDir", templateDir );
        }

        PROJECTGEN::CScratchGeneration scratch;
        PROJECTGEN::CScratchGenerationResult result;
        CORE::CString problem;
        ASSERT_TRUE( scratch.Generate( incremental, generatorParams, generators, scratchDir, result, problem ) );
        ASSERT_TRUE( result.generated );
        ASSERT_TRUE( result.generatorsSkipped.size() == 1 && result.generatorsSkipped[ 0 ] == "arduinocli" );
        ASSERT_TRUE( result.filesCompared > 0 );
        ASSERT_TRUE( result.differences.size() > 0 );

        // nothing was written to the tree
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( outputDir, "Project.xml" ) ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( libADir, "Android.mk" ) ) );
        ASSERT_TRUE( FileContent( CORE::CombinePath( libADir, "CMakeLists.txt" ) ) == "# generated\n" ||
                     !templateDir.IsNULLOrEmpty() );

        bool xmlMissing = false;
        bool androidMissing = false;
        for ( size_t i=0; i<result.differences.size(); ++i )
        {
            const PROJECTGEN::CGeneratedFileDifference& difference = result.differences[ i ];
            ASSERT_TRUE( CORE::FileExists( difference.scratchPath ) );
            if ( difference.treePath == CORE::CombinePath( outputDir, "Project.xml" ) )
                xmlMissing = PROJECTGEN::CGeneratedFileDifference::KIND_MISSING == difference.kind;
            if ( difference.treePath == CORE::CombinePath( libADir, "Android.mk" ) )
                androidMissing = PROJECTGEN::CGeneratedFileDifference::KIND_MISSING == difference.kind && difference.moduleDir == libADir;
        }
        ASSERT_TRUE( xmlMissing );
        ASSERT_TRUE( androidMissing );

        // writing the differences makes the tree what the generators make of it
        CORE::CString::StringVector written;
        ASSERT_TRUE( PROJECTGEN::CScratchGeneration::WriteDifferencesToTree( result, GUCEF_NULL, written, problem ) );
        ASSERT_TRUE( written.size() == result.differences.size() );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( libADir, "Android.mk" ) ) );
        ASSERT_TRUE( scratch.Generate( incremental, generatorParams, generators, scratchDir, result, problem ) );
        ASSERT_TRUE( result.differences.empty() );

        // a new source file makes the build files of that module stale and only those, the stored ones stay as they are
        const CORE::CString androidBefore = FileContent( CORE::CombinePath( libBDir, "Android.mk" ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( libBDir, "src/new_source.cpp" ), "/* source */\n" ) );
        incremental.MarkPathChanged( CORE::CombinePath( libBDir, "src/new_source.cpp" ), false );
        ASSERT_TRUE( incremental.Refresh() );
        ASSERT_TRUE( scratch.Generate( incremental, generatorParams, generators, scratchDir, result, problem ) );
        ASSERT_TRUE( result.differences.size() >= 1 );
        bool libBAndroid = false;
        for ( size_t i=0; i<result.differences.size(); ++i )
        {
            const PROJECTGEN::CGeneratedFileDifference& difference = result.differences[ i ];
            if ( difference.treePath == CORE::CombinePath( libBDir, "Android.mk" ) )
            {
                libBAndroid = PROJECTGEN::CGeneratedFileDifference::KIND_DIFFERS == difference.kind && difference.firstDifferingLine > 0;
            }
            else
            {
                // the build files of the other modules are not affected
                ASSERT_TRUE( difference.moduleDir != libADir && difference.moduleDir != appDir );
            }
        }
        ASSERT_TRUE( libBAndroid );
        ASSERT_TRUE( androidBefore == FileContent( CORE::CombinePath( libBDir, "Android.mk" ) ) );

        // the scratch dir is refused when it is in the tree
        ASSERT_FALSE( scratch.Generate( incremental, generatorParams, generators, CORE::CombinePath( rootDir, "scratch" ), result, problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    CORE::DeleteDir( rootDir, true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/*-------------------------------------------------------------------------*/

UInt64
NowInMs( void )
{GUCEF_TRACE;

    return (UInt64) ( MT::PrecisionTickCount() / ( MT::PrecisionTimerResolution() / 1000.0 ) );
}

/*-------------------------------------------------------------------------*/

/** The incremental project information with a hook in the middle of the gathering: it can fail the reading or act during it */
class CHookedIncrementalProjectInfo : public PROJECTGEN::CIncrementalProjectInfo
{
    public:

    MT::CTAtomic< UInt32 > failReads;           // non zero: the reading of module dirs fails
    CORE::CString lateModuleDir;                // when it is read: a file is written in it and noted, once
    CORE::CString lateFile;
    bool lateNoteOnly;                          // the late file is only noted, not written: the note of a change undone during the reading
    MT::CTAtomic< UInt32 > lateFileWritten;

    CHookedIncrementalProjectInfo( void )
        : PROJECTGEN::CIncrementalProjectInfo()
        , failReads( 0 )
        , lateModuleDir()
        , lateFile()
        , lateNoteOnly( false )
        , lateFileWritten( 0 )
    {GUCEF_TRACE;
    }

    protected:

    virtual bool OnModuleDirsRead( const CORE::CStringSet& moduleDirs ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( 0 != failReads.Load() )
            return false;

        if ( !lateModuleDir.IsNULLOrEmpty() && 0 == lateFileWritten.Load() && moduleDirs.find( lateModuleDir ) != moduleDirs.end() )
        {
            // what the watching of a program reports while the refresh runs: after the fingerprint of the dir was taken
            lateFileWritten.Store( 1 );
            if ( !lateNoteOnly )
                CORE::WriteStringAsTextFile( lateFile, "/* source */\n" );
            MarkPathChanged( lateFile, false );
        }
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** Writes the file under another name first: it appears whole, the way an editor or a generator saves */
bool
WriteWholeFile( const CORE::CString& path, const CORE::CString& content )
{GUCEF_TRACE;

    const CORE::CString tmpPath = path + ".tmp";
    if ( !CORE::WriteStringAsTextFile( tmpPath, content ) )
        return false;
    return 0 == ::rename( tmpPath.C_String(), path.C_String() );
}

/*-------------------------------------------------------------------------*/

class CHammerState
{
    public:
    PROJECTGEN::CIncrementalProjectInfo* incremental;
    CORE::CString rootDir;
    MT::CTAtomic< UInt32 > stop;
    MT::CTAtomic< UInt32 > notes;

    CHammerState( void ) : incremental( GUCEF_NULL ), rootDir(), stop( 0 ), notes( 0 ) {}
};

/** Changes files of the tree and notes them until told to stop; makes a new module half way */
bool
HammerTask( CHammerState* state )
{GUCEF_TRACE;

    const char* moduleNames[ 3 ] = { "LibA", "LibB", "App" };
    UInt32 i = 0;
    while ( 0 == state->stop.Load() && i < 2000 )
    {
        CORE::CString dir = CORE::CombinePath( state->rootDir, moduleNames[ i % 3 ] );
        CORE::CString file = CORE::CombinePath( dir, "src/hammer" + CORE::ToString( i % 7 ) + ".cpp" );
        if ( 0 == ( i % 2 ) )
            CORE::WriteStringAsTextFile( file, "/* source */\n" );
        else
            CORE::DeleteFile( file );
        state->incremental->MarkPathChanged( file, false );
        state->notes.FetchAdd( 1 );

        if ( 25 == i )
        {
            const CORE::CString newDir = CORE::CombinePath( state->rootDir, "LibH" );
            WriteTestFile( CORE::CombinePath( newDir, "src" ), "h.cpp", "/* source */\n" );
            WriteWholeFile( CORE::CombinePath( newDir, "ModuleInfo.xml" ), ModuleInfoXml( "LibH", "StaticLibrary", "LibA" ) );
            state->incremental->MarkPathChanged( newDir, true );
            state->incremental->MarkPathChanged( CORE::CombinePath( newDir, "ModuleInfo.xml" ), false );
        }
        if ( i > 25 )
        {
            const CORE::CString hFile = CORE::CombinePath( state->rootDir, "LibH/src/late" + CORE::ToString( i % 5 ) + ".cpp" );
            CORE::WriteStringAsTextFile( hFile, "/* source */\n" );
            state->incremental->MarkPathChanged( hFile, false );
        }
        ++i;
        MT::PrecisionDelay( 1 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

class CBusyState
{
    public:
    MT::CTAtomic< UInt32 > running;
    MT::CTAtomic< UInt32 > release;

    CBusyState( void ) : running( 0 ), release( 0 ) {}
};

/** Work of others in a pool: it runs until released, at most 60 s */
bool
BusyTask( CBusyState* state )
{GUCEF_TRACE;

    state->running.Store( 1 );
    const UInt64 end = NowInMs() + 60000;
    while ( 0 == state->release.Load() && NowInMs() < end )
        MT::PrecisionDelay( 5 );
    state->running.Store( 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

class CRefreshFromTaskState
{
    public:
    PROJECTGEN::CIncrementalProjectInfo* incremental;
    CORE::CString threadPoolToUse;
    MT::CTAtomic< UInt32 > done;
    MT::CTAtomic< UInt32 > succeeded;
    MT::CTAtomic< UInt32 > regathered;

    CRefreshFromTaskState( void ) : incremental( GUCEF_NULL ), threadPoolToUse(), done( 0 ), succeeded( 0 ), regathered( 0 ) {}
};

bool
RefreshFromTask( CRefreshFromTaskState* state )
{GUCEF_TRACE;

    state->incremental->MarkEverythingChanged();
    PROJECTGEN::CIncrementalRefreshReport report;
    const bool success = state->incremental->Refresh( &report, state->threadPoolToUse );
    state->regathered.Store( (UInt32) report.regatheredModuleDirs.size() );
    state->succeeded.Store( success ? 1 : 0 );
    state->done.Store( 1 );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
AwaitFuture( const CORE::CFutureResult& future, Int32 timeoutInMs )
{GUCEF_TRACE;

    CORE::CFutureResultGroup group;
    group.Add( future );
    return group.AwaitAll( timeoutInMs );
}

/*-------------------------------------------------------------------------*/

CORE::ThreadPoolPtr
MakeTestPool( const CORE::CString& name, UInt32 threads )
{GUCEF_TRACE;

    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( name, true );
    if ( !pool.IsNULL() )
    {
        pool->SetDesiredMaxTotalNrOfThreads( (Int32) threads );
        pool->SetDesiredMinNrOfWorkerThreads( threads );
    }
    return pool;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformIncrementalProjectInfoRobustnessTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "IncrementalProjectInfoRobustness" );

    const CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_IncrementalRobust" );
    const CORE::CString libADir = CORE::CombinePath( rootDir, "LibA" );
    const CORE::CString libBDir = CORE::CombinePath( rootDir, "LibB" );
    const CORE::CString appDir = CORE::CombinePath( rootDir, "App" );
    CORE::CDataNode config = CreateConfig();
    CORE::CValueList params;
    params.Set( "projectName", "IncrementalRobust" );
    params.Set( "dirsToIgnore", ".git;.svn" );

    CHookedIncrementalProjectInfo incremental;
    PROJECTGEN::TStringVector rootDirs;
    rootDirs.push_back( rootDir );
    bool ready = false;

    GUCEF_TESTFW_TESTCASE( "Robustness: the first gathering" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );
        CORE::DeleteDir( rootDir, true );
        ASSERT_TRUE( CreateFixture( rootDir ) );

        incremental.SetConfig( config );
        incremental.SetParams( params );
        incremental.SetRootDirs( rootDirs );
        ASSERT_TRUE( incremental.Initialize() );
        ASSERT_TRUE( 3 == incremental.GetModuleDirs().size() );
        ready = true;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    if ( !ready )
        return;

    GUCEF_TESTFW_TESTCASE( "Robustness: a refresh that fails keeps its changes pending and the stored information as it was" )
    try
    {
        const UInt64 revision = incremental.GetRevision();
        const CORE::CString before = DescribeProjectInfo( incremental.GetProjectInfo() );
        const CORE::CString added = CORE::CombinePath( libADir, "src/failing.cpp" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( added, "/* source */\n" ) );
        incremental.MarkPathChanged( added, false );

        // the reading of the changed module fails: the change is kept for the next refresh
        incremental.failReads.Store( 1 );
        PROJECTGEN::CIncrementalRefreshReport report;
        ASSERT_FALSE( incremental.Refresh( &report ) );
        ASSERT_TRUE( incremental.HasPendingChanges() );
        ASSERT_TRUE( revision == incremental.GetRevision() );
        ASSERT_TRUE( 1 == incremental.GetGatherCount( libADir ) );
        ASSERT_TRUE( report.regatheredModuleDirs.empty() );

        // gathering everything fails: what was stored stays, also the module dirs
        incremental.MarkEverythingChanged();
        ASSERT_FALSE( incremental.Refresh( &report ) );
        ASSERT_TRUE( incremental.HasPendingChanges() );
        ASSERT_TRUE( 3 == incremental.GetModuleDirs().size() );
        ASSERT_TRUE( 3 == incremental.GetModuleDirCount() );
        ASSERT_TRUE( libADir == incremental.FindModuleDirForPath( added ) );
        ASSERT_TRUE( revision == incremental.GetRevision() );
        ASSERT_TRUE( before == DescribeProjectInfo( incremental.BuildProjectInfo() ) );

        // once the reading works again the changes that were kept are read
        incremental.failReads.Store( 0 );
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( report.projectInfoRebuilt );
        ASSERT_FALSE( incremental.HasPendingChanges() );
        ASSERT_TRUE( DescribeProjectInfo( incremental.GetProjectInfo() ).HasSubstr( "failing.cpp" ) >= 0 );
        PROJECTGEN::CProjectInfoPtr full = GatherInFull( rootDir, config, params );
        ASSERT_TRUE( !full.IsNULL() );
        ASSERT_TRUE( DescribeProjectInfo( incremental.GetProjectInfo() ) == DescribeProjectInfo( full ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Robustness: a module that goes in a refresh that fails is gone after the next refresh that works" )
    try
    {
        const CORE::CString libGDir = CORE::CombinePath( rootDir, "LibG" );
        ASSERT_TRUE( WriteTestFile( libGDir, "ModuleInfo.xml", ModuleInfoXml( "LibG", "StaticLibrary", "LibA" ) ) );
        incremental.MarkPathChanged( libGDir, true );
        ASSERT_TRUE( incremental.Refresh() );
        ASSERT_TRUE( !incremental.GetProjectInfo()->GetModuleInfoEntry( "LibG" ).IsNULL() );

        // LibG goes and a file of LibB changes; the reading of LibB fails after LibG was taken out
        ASSERT_TRUE( CORE::DeleteDir( libGDir, true ) );
        incremental.MarkPathChanged( libGDir, true );
        const CORE::CString changed = CORE::CombinePath( libBDir, "src/gone_with_g.cpp" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( changed, "/* source */\n" ) );
        incremental.MarkPathChanged( changed, false );
        incremental.failReads.Store( 1 );
        ASSERT_FALSE( incremental.Refresh() );
        ASSERT_TRUE( !incremental.GetProjectInfo()->GetModuleInfoEntry( "LibG" ).IsNULL() );

        // the file is taken away again: the next refresh has nothing to read, yet LibG is gone from the result
        ASSERT_TRUE( CORE::DeleteFile( changed ) );
        incremental.failReads.Store( 0 );
        PROJECTGEN::CIncrementalRefreshReport report;
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( report.projectInfoRebuilt );
        ASSERT_TRUE( incremental.GetProjectInfo()->GetModuleInfoEntry( "LibG" ).IsNULL() );
        PROJECTGEN::CProjectInfoPtr full = GatherInFull( rootDir, config, params );
        ASSERT_TRUE( !full.IsNULL() );
        ASSERT_TRUE( DescribeProjectInfo( incremental.GetProjectInfo() ) == DescribeProjectInfo( full ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Robustness: a change noted during a refresh in a module dir that is new in it is not lost" )
    try
    {
        const CORE::CString libDDir = CORE::CombinePath( rootDir, "LibD" );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( libDDir, "src" ), "d.cpp", "/* source */\n" ) );
        ASSERT_TRUE( WriteTestFile( libDDir, "ModuleInfo.xml", ModuleInfoXml( "LibD", "StaticLibrary", "LibA" ) ) );
        incremental.lateModuleDir = libDDir;
        incremental.lateFile = CORE::CombinePath( libDDir, "src/late.cpp" );
        incremental.MarkPathChanged( libDDir, true );

        PROJECTGEN::CIncrementalRefreshReport report;
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( 1 == incremental.lateFileWritten.Load() );
        ASSERT_TRUE( report.addedModuleDirs.find( libDDir ) != report.addedModuleDirs.end() );
        ASSERT_TRUE( libDDir == incremental.FindModuleDirForPath( incremental.lateFile ) );

        // the note of the late file reached the new module dir: the next refresh reads it
        ASSERT_TRUE( incremental.HasPendingChanges() );
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( report.regatheredModuleDirs.find( libDDir ) != report.regatheredModuleDirs.end() );
        ASSERT_TRUE( DescribeProjectInfo( incremental.GetProjectInfo() ).HasSubstr( "late.cpp" ) >= 0 );
        ASSERT_FALSE( incremental.HasPendingChanges() );
        PROJECTGEN::CProjectInfoPtr full = GatherInFull( rootDir, config, params );
        ASSERT_TRUE( !full.IsNULL() );
        ASSERT_TRUE( DescribeProjectInfo( incremental.GetProjectInfo() ) == DescribeProjectInfo( full ) );
        incremental.lateModuleDir.Clear();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Robustness: a module dir with a change noted while it was read is read again, also when its fingerprint is the same" )
    try
    {
        // A file that goes after the fingerprint of the dir was made and comes back after the dir was read leaves the
        // fingerprint the same while what was read lacks the file. The hook notes a path without changing it, the
        // way the notes of such a change arrive
        const CORE::CString libADir = CORE::CombinePath( rootDir, "LibA" );
        const CORE::CString abaFile = CORE::CombinePath( libADir, "src/aba.cpp" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( abaFile, "/* source */\n" ) );
        incremental.lateModuleDir = libADir;
        incremental.lateFile = CORE::CombinePath( libADir, "src/undone.cpp" );
        incremental.lateNoteOnly = true;
        incremental.lateFileWritten.Store( 0 );
        incremental.MarkPathChanged( abaFile, false );

        PROJECTGEN::CIncrementalRefreshReport report;
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( 1 == incremental.lateFileWritten.Load() );
        ASSERT_TRUE( report.regatheredModuleDirs.find( libADir ) != report.regatheredModuleDirs.end() );
        incremental.lateModuleDir.Clear();
        incremental.lateNoteOnly = false;

        ASSERT_TRUE( incremental.HasPendingChanges() );
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( report.regatheredModuleDirs.find( libADir ) != report.regatheredModuleDirs.end() );
        ASSERT_FALSE( incremental.HasPendingChanges() );

        // read once more, with nothing noted meanwhile: the fingerprint is compared again
        incremental.MarkPathChanged( abaFile, false );
        ASSERT_TRUE( incremental.Refresh( &report ) );
        ASSERT_TRUE( 1 == report.modulesChecked );
        ASSERT_TRUE( report.regatheredModuleDirs.empty() );

        ASSERT_TRUE( CORE::DeleteFile( abaFile ) );
        incremental.MarkPathChanged( abaFile, false );
        ASSERT_TRUE( incremental.Refresh( &report ) );
        PROJECTGEN::CProjectInfoPtr full = GatherInFull( rootDir, config, params );
        ASSERT_TRUE( !full.IsNULL() );
        ASSERT_TRUE( DescribeProjectInfo( incremental.GetProjectInfo() ) == DescribeProjectInfo( full ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Robustness: changes noted from another thread during refreshes end in the result of a full gathering" )
    try
    {
        CORE::ThreadPoolPtr pool = MakeTestPool( "ProjectGen_TestApp.Hammer", 2 );
        ASSERT_TRUE( !pool.IsNULL() );

        CHammerState hammer;
        hammer.incremental = &incremental;
        hammer.rootDir = rootDir;
        CORE::CASync async( pool );
        CORE::CFutureResult future = async.QueueCallback( &HammerTask, &hammer );
        ASSERT_FALSE( future.HasNoFuture() );

        UInt32 refreshes = 0;
        const UInt64 end = NowInMs() + 4000;
        while ( NowInMs() < end )
        {
            incremental.Refresh();
            ++refreshes;
        }
        hammer.stop.Store( 1 );
        ASSERT_TRUE( AwaitFuture( future, 60000 ) );
        ASSERT_TRUE( hammer.notes.Load() > 0 );
        ASSERT_TRUE( refreshes > 1 );

        // what was noted is read: a few refreshes, the last with nothing left
        for ( int i=0; i<5 && incremental.HasPendingChanges(); ++i )
            ASSERT_TRUE( incremental.Refresh() );
        ASSERT_FALSE( incremental.HasPendingChanges() );

        PROJECTGEN::CProjectInfoPtr full = GatherInFull( rootDir, config, params );
        ASSERT_TRUE( !full.IsNULL() );
        ASSERT_TRUE( !incremental.GetProjectInfo()->GetModuleInfoEntry( "LibH" ).IsNULL() );
        ASSERT_TRUE( DescribeProjectInfo( incremental.GetProjectInfo() ) == DescribeProjectInfo( full ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Robustness: the reading of module dirs waits for its own tasks, not for other work in the pool" )
    try
    {
        CORE::ThreadPoolPtr pool = MakeTestPool( "ProjectGen_TestApp.Shared", 3 );
        ASSERT_TRUE( !pool.IsNULL() );
        const Int32 poolSize = pool->GetDesiredMaxTotalNrOfThreads();

        CBusyState busy;
        CORE::CASync async( pool );
        CORE::CFutureResult busyFuture = async.QueueCallback( &BusyTask, &busy );
        ASSERT_FALSE( busyFuture.HasNoFuture() );
        const UInt64 startWait = NowInMs();
        while ( 0 == busy.running.Load() && NowInMs() - startWait < 10000 )
            MT::PrecisionDelay( 5 );
        ASSERT_TRUE( 1 == busy.running.Load() );

        incremental.MarkEverythingChanged();
        PROJECTGEN::CIncrementalRefreshReport report;
        const UInt64 start = NowInMs();
        ASSERT_TRUE( incremental.Refresh( &report, "ProjectGen_TestApp.Shared" ) );
        const UInt64 duration = NowInMs() - start;
        ASSERT_TRUE( duration < 20000 );
        ASSERT_TRUE( 1 == busy.running.Load() );
        ASSERT_TRUE( report.regatheredModuleDirs.size() >= 3 );

        // a pool that was given is not resized
        ASSERT_TRUE( poolSize == pool->GetDesiredMaxTotalNrOfThreads() );

        busy.release.Store( 1 );
        ASSERT_TRUE( AwaitFuture( busyFuture, 60000 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Robustness: a refresh from a task of the pool it reads with does not wait for itself" )
    try
    {
        // one thread: the task that refreshes occupies it, tasks queued to the pool would never run
        CORE::ThreadPoolPtr pool = MakeTestPool( "ProjectGen_TestApp.Single", 1 );
        ASSERT_TRUE( !pool.IsNULL() );

        CRefreshFromTaskState samePool;
        samePool.incremental = &incremental;
        samePool.threadPoolToUse = "ProjectGen_TestApp.Single";
        CORE::CASync async( pool );
        CORE::CFutureResult future = async.QueueCallback( &RefreshFromTask, &samePool );
        ASSERT_FALSE( future.HasNoFuture() );
        ASSERT_TRUE( AwaitFuture( future, 60000 ) );
        ASSERT_TRUE( 1 == samePool.done.Load() );
        ASSERT_TRUE( 1 == samePool.succeeded.Load() );
        ASSERT_TRUE( samePool.regathered.Load() >= 3 );

        // from a task of the pool with the default: the gathering has a pool of its own
        CRefreshFromTaskState defaultPool;
        defaultPool.incremental = &incremental;
        async.ClearChain();
        CORE::CFutureResult future2 = async.QueueCallback( &RefreshFromTask, &defaultPool );
        ASSERT_FALSE( future2.HasNoFuture() );
        ASSERT_TRUE( AwaitFuture( future2, 60000 ) );
        ASSERT_TRUE( 1 == defaultPool.succeeded.Load() );
        ASSERT_TRUE( defaultPool.regathered.Load() >= 3 );

        PROJECTGEN::CProjectInfoPtr full = GatherInFull( rootDir, config, params );
        ASSERT_TRUE( !full.IsNULL() );
        ASSERT_TRUE( DescribeProjectInfo( incremental.GetProjectInfo() ) == DescribeProjectInfo( full ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    CORE::DeleteDir( rootDir, true );
}

/*-------------------------------------------------------------------------*/
