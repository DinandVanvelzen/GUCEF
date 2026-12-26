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

#ifndef GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H
#include "gucefProjectGen_CCMakeProjectGenerator.h"
#define GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CANDROIDMAKEFILEGENERATOR_H
#include "gucefProjectGen_CAndroidMakefileGenerator.h"
#define GUCEF_PROJECTGEN_CANDROIDMAKEFILEGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CANDROIDMAKEFILEGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CPREMAKE4PROJECTGENERATOR_H
#include "gucefProjectGen_CPremake4ProjectGenerator.h"
#define GUCEF_PROJECTGEN_CPREMAKE4PROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CPREMAKE4PROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CPREMAKE5PROJECTGENERATOR_H
#include "gucefProjectGen_CPremake5ProjectGenerator.h"
#define GUCEF_PROJECTGEN_CPREMAKE5PROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CPREMAKE5PROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CCPUSELECTION_H
#include "gucefProjectGen_CCpuSelection.h"
#define GUCEF_PROJECTGEN_CCPUSELECTION_H
#endif /* GUCEF_PROJECTGEN_CCPUSELECTION_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCpuInstruction.h"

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

/**
 *  Creates a library with source files for certain CPU architectures:
 *      src:       for MIPS only, for all but x86 (by two sections), and one that is only added for ARM
 *      src/simd:  a dir that is for amd64 and arm64 only, with a file in it that is not for arm64
 */
static bool
CreateCpuTestProject( const CORE::CString& rootDir )
{GUCEF_TRACE;

    CORE::CString libDir = CORE::CombinePath( rootDir, "LibCpu" );
    CORE::CString srcDir = CORE::CombinePath( libDir, "src" );
    CORE::CString simdDir = CORE::CombinePath( srcDir, "simd" );
    CORE::CString extraDir = CORE::CombinePath( rootDir, "extra" );

    return WriteTestFile( libDir, "ModuleInfo.xml",
                          "<ModuleInfoEntry>\n"
                          "    <Module Name=\"LibCpu\" Type=\"StaticLibrary\" Platform=\"All\" />\n"
                          "</ModuleInfoEntry>\n" ) &&
           WriteTestFile( CORE::CombinePath( libDir, "include" ), "LibCpu.h", "/* public header */\n" ) &&
           WriteTestFile( srcDir, "generic.c", "/* source */\n" ) &&
           WriteTestFile( srcDir, "fast_mips32.c", "/* source */\n" ) &&
           WriteTestFile( srcDir, "fast_mips_dsp.c", "/* source */\n" ) &&
           WriteTestFile( srcDir, "wide.c", "/* source */\n" ) &&
           WriteTestFile( srcDir, "never.c", "/* source */\n" ) &&
           WriteTestFile( srcDir, "typo.c", "/* source */\n" ) &&
           WriteTestFile( simdDir, "simd.c", "/* source */\n" ) &&
           WriteTestFile( simdDir, "sse.c", "/* source */\n" ) &&
           WriteTestFile( extraDir, "extra.c", "/* source */\n" ) &&
           WriteTestFile( srcDir, "ProjectGenInstructions.xml",
                          "<PROJECTGENERATOR>\n"
                          "    <EXCLUDES PLATFORM=\"All\" CPU=\"!mips\">\n"
                          "        <ITEM NAME=\"*_mips32.c\" TYPE=\"FILE\" />\n"
                          "        <ITEM NAME=\"*_mips_dsp.c\" TYPE=\"FILE\" />\n"
                          "        <ITEM NAME=\"never.c\" TYPE=\"FILE\" />\n"
                          "    </EXCLUDES>\n"
                          "    <EXCLUDES PLATFORM=\"All\" CPU=\"mips\">\n"
                          "        <ITEM NAME=\"never.c\" TYPE=\"FILE\" />\n"
                          "    </EXCLUDES>\n"
                          "    <EXCLUDES PLATFORM=\"All\" CPU=\"x86\">\n"
                          "        <ITEM NAME=\"wide.c\" TYPE=\"FILE\" />\n"
                          "    </EXCLUDES>\n"
                          "    <EXCLUDES PLATFORM=\"All\" CPU=\"ARM\">\n"
                          "        <ITEM NAME=\"wide.c\" TYPE=\"FILE\" />\n"
                          "    </EXCLUDES>\n"
                          "    <EXCLUDES PLATFORM=\"All\" CPU=\"!mipps\">\n"
                          "        <ITEM NAME=\"typo.c\" TYPE=\"FILE\" />\n"
                          "    </EXCLUDES>\n"
                          "    <EXCLUDES PLATFORM=\"All\" CPU=\"!amd64;!arm64\">\n"
                          "        <ITEM NAME=\"simd\" TYPE=\"DIR\" />\n"
                          "    </EXCLUDES>\n"
                          "    <INCLUDES PLATFORM=\"All\" CPU=\"arm\">\n"
                          "        <ITEM NAME=\"../../extra/extra.c\" TYPE=\"FILE\" />\n"
                          "        <ITEM NAME=\"generic.c\" TYPE=\"FILE\" />\n"
                          "    </INCLUDES>\n"
                          "</PROJECTGENERATOR>\n" ) &&
           WriteTestFile( simdDir, "ProjectGenInstructions.xml",
                          "<PROJECTGENERATOR>\n"
                          "    <EXCLUDES PLATFORM=\"All\" CPU=\"arm64\">\n"
                          "        <ITEM NAME=\"sse.c\" TYPE=\"FILE\" />\n"
                          "    </EXCLUDES>\n"
                          "</PROJECTGENERATOR>\n" );
}

/*-------------------------------------------------------------------------*/

static void
SetTestPlatforms( PROJECTGEN::CProjectInfoPtr projectInfo )
{GUCEF_TRACE;

    CORE::CDataNode config( "ProjectGenerator" );
    CORE::CDataNode* platformDefs = config.AddChild( "PlatformDefinitions" );
    CORE::CDataNode* linux64 = platformDefs->AddChild( "linux64" );
    linux64->SetAttribute( "Aliases", "linux;linuxlike" );
    linux64->SetAttribute( "PlatformDirs", "linux64;linux" );
    CORE::CDataNode* win64 = platformDefs->AddChild( "win64" );
    win64->SetAttribute( "Aliases", "mswin;windows" );
    win64->SetAttribute( "PlatformDirs", "win64;mswin;windows" );
    projectInfo->ApplyConfig( config );
}

/*-------------------------------------------------------------------------*/

static PROJECTGEN::CModuleInfoPtr
FindCpuTestModule( PROJECTGEN::CProjectInfoPtr projectInfo )
{GUCEF_TRACE;

    PROJECTGEN::CModuleInfoEntryPtr entry = projectInfo->GetModuleInfoEntry( "LibCpu" );
    if ( entry.IsNULL() )
        return PROJECTGEN::CModuleInfoPtr();
    return entry->FindModuleInfoForPlatform( PROJECTGEN::KnownPlatforms::AllPlatforms );
}

/*-------------------------------------------------------------------------*/

/**
 *  The CPU architectures of the file as text, "absent" if the file is not part of the module
 */
static CORE::CString
CpusOfFile( const PROJECTGEN::CModuleInfoPtr& moduleInfo ,
            const CORE::CString& filename                )
{GUCEF_TRACE;

    PROJECTGEN::TStringSetMap::const_iterator i = moduleInfo->GetSourceDirs().begin();
    while ( i != moduleInfo->GetSourceDirs().end() )
    {
        if ( (*i).second.find( filename ) != (*i).second.end() )
            return PROJECTGEN::GetCpusOfFile( moduleInfo->GetSourceFileCpus(), (*i).first, filename ).ToString();
        ++i;
    }
    return "absent";
}

/*-------------------------------------------------------------------------*/

static void
CheckCpusOfFiles( const PROJECTGEN::CModuleInfoPtr& moduleInfo )
{GUCEF_TRACE;

    ASSERT_TRUE( CpusOfFile( moduleInfo, "generic.c" ) == "all" );
    ASSERT_TRUE( CpusOfFile( moduleInfo, "fast_mips32.c" ) == "mips" );
    ASSERT_TRUE( CpusOfFile( moduleInfo, "fast_mips_dsp.c" ) == "mips" );
    ASSERT_TRUE( CpusOfFile( moduleInfo, "wide.c" ) == "!arm;!x86" );
    ASSERT_TRUE( CpusOfFile( moduleInfo, "never.c" ) == "absent" );
    ASSERT_TRUE( CpusOfFile( moduleInfo, "typo.c" ) == "all" );
    ASSERT_TRUE( CpusOfFile( moduleInfo, "simd.c" ) == "amd64;arm64" );
    ASSERT_TRUE( CpusOfFile( moduleInfo, "sse.c" ) == "amd64" );
    ASSERT_TRUE( CpusOfFile( moduleInfo, "extra.c" ) == "arm" );
}

/*-------------------------------------------------------------------------*/

static PROJECTGEN::CCpuSelection
Cpus( const char* text )
{GUCEF_TRACE;

    PROJECTGEN::CCpuSelection cpus;
    ASSERT_TRUE( cpus.FromString( text ) );
    return cpus;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Sum( const char* first, const char* second )
{GUCEF_TRACE;

    PROJECTGEN::CCpuSelection cpus = Cpus( first );
    cpus.Add( Cpus( second ) );
    return cpus.ToString();
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Difference( const char* first, const char* second )
{GUCEF_TRACE;

    PROJECTGEN::CCpuSelection cpus = Cpus( first );
    cpus.Remove( Cpus( second ) );
    return cpus.ToString();
}

/*-------------------------------------------------------------------------*/

void
PerformCpuInstructionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "CpuInstruction" );

    GUCEF_TESTFW_TESTCASE( "CCpuSelection: text, sum and difference" )
    try
    {
        ASSERT_TRUE( PROJECTGEN::CCpuSelection().IsEveryCpu() );
        ASSERT_TRUE( Cpus( "" ).IsEveryCpu() );
        ASSERT_TRUE( Cpus( "All" ).IsEveryCpu() );
        ASSERT_TRUE( Cpus( "none" ).IsNoCpu() );
        ASSERT_TRUE( Cpus( " MIPS64 ; mips" ).ToString() == "mips;mips64" );
        ASSERT_TRUE( Cpus( "!x86; !amd64" ).ToString() == "!amd64;!x86" );
        ASSERT_TRUE( Cpus( "!x86" ).IsAllExceptListed() );
        ASSERT_FALSE( Cpus( "x86" ).IsAllExceptListed() );

        PROJECTGEN::CCpuSelection cpus = Cpus( "arm" );
        ASSERT_FALSE( cpus.FromString( "mipps" ) );
        ASSERT_FALSE( cpus.FromString( "x86;!amd64" ) );
        ASSERT_FALSE( cpus.FromString( "!" ) );
        ASSERT_TRUE( cpus.ToString() == "arm" );

        ASSERT_TRUE( Sum( "x86", "arm" ) == "arm;x86" );
        ASSERT_TRUE( Sum( "!x86;!arm", "x86" ) == "!arm" );
        ASSERT_TRUE( Sum( "x86", "!x86;!arm" ) == "!arm" );
        ASSERT_TRUE( Sum( "!x86;!arm", "!x86;!mips" ) == "!x86" );
        ASSERT_TRUE( Sum( "mips", "!mips" ) == "all" );
        ASSERT_TRUE( Difference( "all", "!mips" ) == "mips" );
        ASSERT_TRUE( Difference( "all", "mips" ) == "!mips" );
        ASSERT_TRUE( Difference( "x86;arm", "arm;mips" ) == "x86" );
        ASSERT_TRUE( Difference( "!x86", "arm" ) == "!arm;!x86" );
        ASSERT_TRUE( Difference( "mips", "mips" ) == "none" );
        ASSERT_TRUE( Difference( "!x86", "!x86;!arm" ) == "arm" );

        ASSERT_TRUE( Cpus( "x86" ) != Cpus( "!x86" ) );
        ASSERT_TRUE( ( Cpus( "x86" ) < Cpus( "!x86" ) ) != ( Cpus( "!x86" ) < Cpus( "x86" ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CPU: files of the module and the conditions in the generated build files" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_CpuInstruction" );
        CORE::CString libDir = CORE::CombinePath( rootDir, "LibCpu" );
        ASSERT_TRUE( CreateCpuTestProject( rootDir ) );

        PROJECTGEN::CProjectInfoPtr projectInfo = PROJECTGEN::CProjectInfo::CreateSharedObj();
        SetTestPlatforms( projectInfo );
        PROJECTGEN::CDirCrawlingProjectInfoGatherer infoGatherer;
        CORE::CValueList params;
        PROJECTGEN::TStringVector rootDirs;
        rootDirs.push_back( rootDir );
        ASSERT_TRUE( infoGatherer.GatherInfo( rootDirs, projectInfo, params ) );

        PROJECTGEN::CModuleInfoPtr moduleInfo = FindCpuTestModule( projectInfo );
        ASSERT_TRUE( !moduleInfo.IsNULL() );
        if ( !moduleInfo.IsNULL() )
        {
            CheckCpusOfFiles( moduleInfo );

            // A copy and a merge keep what the files are for
            PROJECTGEN::CModuleInfoPtr mergedInfo = PROJECTGEN::CModuleInfo::CreateSharedObj();
            ASSERT_TRUE( mergedInfo->Merge( moduleInfo ) );
            CheckCpusOfFiles( mergedInfo );
        }

        // So does Project.xml
        CORE::CString projectXmlPath = CORE::CombinePath( rootDir, "Project.xml" );
        CORE::CDataNodeSerializableSettings settings;
        settings.levelOfDetail = CORE::CDataNodeSerializableSettings::DataNodeSerializableLod_MaximumDetails;
        ASSERT_TRUE( projectInfo->Serialize( projectXmlPath, settings ) );
        PROJECTGEN::CProjectInfoPtr restoredProjectInfo = PROJECTGEN::CProjectInfo::CreateSharedObj();
        SetTestPlatforms( restoredProjectInfo );
        ASSERT_TRUE( restoredProjectInfo->Deserialize( projectXmlPath ) );
        PROJECTGEN::CModuleInfoPtr restoredInfo = FindCpuTestModule( restoredProjectInfo );
        ASSERT_TRUE( !restoredInfo.IsNULL() );
        if ( !restoredInfo.IsNULL() )
            CheckCpusOfFiles( restoredInfo );
        CORE::DeleteFile( projectXmlPath );

        CORE::CString outputDir = CORE::CombinePath( rootDir, "out" );
        ASSERT_TRUE( CORE::CreateDirs( outputDir ) );
        params.Set( "cmakegen:TargetsDir", CORE::CombinePath( outputDir, "cmake" ) );
        params.Set( "premake4gen:TargetsDir", CORE::CombinePath( outputDir, "premake4" ) );
        params.Set( "premake5gen:TargetsDir", CORE::CombinePath( outputDir, "premake5" ) );
        params.Set( "androidmakegen:TargetsDir", CORE::CombinePath( outputDir, "android" ) );
        CORE::CString content;

        PROJECTGEN::CCMakeProjectGenerator cmakeGenerator;
        ASSERT_TRUE( cmakeGenerator.GenerateProject( *projectInfo, outputDir, false, params ) );
        ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( libDir, "CMakeLists.txt" ), content, true, "\n" ) );
        ASSERT_TRUE( content.HasSubstr( "set( SOURCE_FILES \n  src/generic.c\n  src/typo.c\n)\n" ) >= 0 );
        ASSERT_TRUE( content.HasSubstr( "GUCEF_add_cpu_sources( SOURCE_FILES ONLY mips FILES\n  src/fast_mips32.c\n  src/fast_mips_dsp.c\n)\n" ) >= 0 );
        ASSERT_TRUE( content.HasSubstr( "GUCEF_add_cpu_sources( SOURCE_FILES ONLY amd64 arm64 FILES\n  src/simd/simd.c\n)\n" ) >= 0 );
        ASSERT_TRUE( content.HasSubstr( "GUCEF_add_cpu_sources( SOURCE_FILES EXCEPT arm x86 FILES\n  src/wide.c\n)\n" ) >= 0 );

        const CORE::CString luaCondition = "\", \";\" .. ( os.getenv( \"GUCEF_TARGET_CPU\" ) or \"amd64\" ) .. \";\", 1, true ) ";
        for ( int version=4; version<=5; ++version )
        {
            PROJECTGEN::CPremake4ProjectGenerator premake4Generator;
            PROJECTGEN::CPremake5ProjectGenerator premake5Generator;
            PROJECTGEN::CIProjectGenerator* premakeGenerator = &premake4Generator;
            if ( 5 == version )
                premakeGenerator = &premake5Generator;
            ASSERT_TRUE( premakeGenerator->GenerateProject( *projectInfo, outputDir, false, params ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( libDir, 5 == version ? "premake5.lua" : "premake4.lua" ), content, true, "\n" ) );
            ASSERT_TRUE( content.HasSubstr( "files( {\n  \"src/generic.c\",\n  \"src/typo.c\"\n } )\n" ) >= 0 );
            ASSERT_TRUE( content.HasSubstr( "if ( string.find( \";mips;" + luaCondition + "~= nil ) then\nfiles( {\n  \"src/fast_mips32.c\",\n  \"src/fast_mips_dsp.c\"\n } )\n\nend\n" ) >= 0 );
            ASSERT_TRUE( content.HasSubstr( "if ( string.find( \";arm;x86;" + luaCondition + "== nil ) then\nfiles( {\n  \"src/wide.c\"\n } )\n\nend\n" ) >= 0 );
        }

        PROJECTGEN::CAndroidMakefileGenerator androidMakeGenerator;
        ASSERT_TRUE( androidMakeGenerator.GenerateProject( *projectInfo, outputDir, false, params ) );
        ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( libDir, "Android.mk" ), content, true, "\n" ) );
        ASSERT_TRUE( content.HasSubstr( "LOCAL_SRC_FILES := \\\n  src/generic.c \\\n  src/typo.c\n" ) >= 0 );
        ASSERT_TRUE( content.HasSubstr( "ifneq ($(filter mips,$(TARGET_ARCH)),)\nLOCAL_SRC_FILES += \\\n  src/fast_mips32.c \\\n  src/fast_mips_dsp.c\nendif\n" ) >= 0 );
        ASSERT_TRUE( content.HasSubstr( "ifneq ($(filter x86_64 arm64,$(TARGET_ARCH)),)\nLOCAL_SRC_FILES += \\\n  src/simd/simd.c\nendif\n" ) >= 0 );
        ASSERT_TRUE( content.HasSubstr( "ifeq ($(filter arm x86,$(TARGET_ARCH)),)\nLOCAL_SRC_FILES += \\\n  src/wide.c\nendif\n" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
