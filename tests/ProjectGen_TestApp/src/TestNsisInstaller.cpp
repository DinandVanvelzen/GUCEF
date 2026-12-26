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

#ifndef GUCEF_PROJECTGEN_CNSISINSTALLERGENERATOR_H
#include "gucefProjectGen_CNsisInstallerGenerator.h"
#define GUCEF_PROJECTGEN_CNSISINSTALLERGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CNSISINSTALLERGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CCHIHELPERGENERATOR_H
#include "gucefProjectGen_CCIHelperGenerator.h"
#define GUCEF_PROJECTGEN_CCHIHELPERGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CCHIHELPERGENERATOR_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestNsisInstaller.h"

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

static bool
EnsureNsisTestXmlCodecIsAvailable( void )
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
WriteNsisTestFile( const CORE::CString& dir      ,
                   const CORE::CString& filename ,
                   const CORE::CString& content  )
{GUCEF_TRACE;

    if ( !CORE::CreateDirs( dir ) )
        return false;
    return CORE::WriteStringAsTextFile( CORE::CombinePath( dir, filename ), content );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
MakeNsisTempDir( const char* testName )
{GUCEF_TRACE;

    CORE::CString dir = CORE::CombinePath( CORE::RelativePath( "$TEMPDIR$" ), "ProjectGen_NsisTest_" + CORE::CString( testName ) );
    CORE::DeleteDir( dir, true );
    CORE::CreateDirs( dir );
    return dir;
}

/*-------------------------------------------------------------------------*/

static bool
HasText( const CORE::CString& haystack, const char* needle )
{GUCEF_TRACE;

    return haystack.HasSubstr( needle, true ) >= 0;
}

/*-------------------------------------------------------------------------*/

static void
PopulateDefaultWinPlatforms( PROJECTGEN::CProjectInfo& projectInfo )
{GUCEF_TRACE;

    CORE::CDataNode config;
    CORE::CDataNode* defs = config.AddChild( "ProjectGenerator" )->AddChild( "PlatformDefinitions" );
    CORE::CDataNode* win32 = defs->AddChild( "win32" );
    win32->SetAttribute( "Aliases", "mswin;windows" );
    win32->SetAttribute( "PlatformDirs", "win32;mswin;windows" );
    CORE::CDataNode* win64 = defs->AddChild( "win64" );
    win64->SetAttribute( "Aliases", "mswin;windows" );
    win64->SetAttribute( "PlatformDirs", "win64;mswin;windows" );
    projectInfo.ApplyConfig( config );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformNsisInstallerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test 1: Optional RuntimeDependency parsing, merge, and XML round-trip" )
        try
        {
            ASSERT_TRUE( EnsureNsisTestXmlCodecIsAvailable() );

            PROJECTGEN::CModuleInfo a;
            a.AddNameOfRuntimeDependency( "PluginOpt", true );
            a.AddNameOfRuntimeDependency( "PluginReq", false );
            a.AddNameOfRuntimeDependency( "PluginConflict", true );
            ASSERT_TRUE( a.IsRuntimeDependencyOptional( "PluginOpt" ) );
            ASSERT_FALSE( a.IsRuntimeDependencyOptional( "PluginReq" ) );
            ASSERT_TRUE( a.IsRuntimeDependencyOptional( "PluginConflict" ) );

            PROJECTGEN::CModuleInfo b;
            b.AddNameOfRuntimeDependency( "PluginConflict", false );
            b.AddNameOfRuntimeDependency( "PluginOpt2", true );

            PROJECTGEN::CModuleInfoPtr bPtr = PROJECTGEN::CModuleInfo::CreateSharedObjWithParam( b );
            ASSERT_TRUE( a.Merge( bPtr ) );
            ASSERT_TRUE( a.IsRuntimeDependencyOptional( "PluginOpt" ) );
            ASSERT_TRUE( a.IsRuntimeDependencyOptional( "PluginOpt2" ) );
            ASSERT_FALSE( a.IsRuntimeDependencyOptional( "PluginReq" ) );
            ASSERT_FALSE( a.IsRuntimeDependencyOptional( "PluginConflict" ) );

            CORE::CString tempDir = MakeNsisTempDir( "OptRoundTrip" );
            CORE::CString modDir = CORE::CombinePath( tempDir, "MyApp" );
            ASSERT_TRUE( WriteNsisTestFile( modDir, "ModuleInfo.xml",
                "<ModuleInfoEntry>\n"
                "  <Module Name=\"MyApp\" Type=\"Executable\" Platform=\"All\">\n"
                "    <RuntimeDependencies>\n"
                "      <RuntimeDependency Name=\"OptPlugin\" Optional=\"true\" />\n"
                "      <RuntimeDependency Name=\"ReqPlugin\" />\n"
                "      <RuntimeDependency Name=\"MixedPlugin\" Optional=\"true\" />\n"
                "    </RuntimeDependencies>\n"
                "  </Module>\n"
                "  <Module Platform=\"win64\">\n"
                "    <RuntimeDependencies>\n"
                "      <RuntimeDependency Name=\"MixedPlugin\" />\n"
                "    </RuntimeDependencies>\n"
                "  </Module>\n"
                "</ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( modDir, "src" ), "main.cpp", "int main(){return 0;}\n" ) );

            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "OptPlugin" ), "ModuleInfo.xml",
                "<ModuleInfoEntry><Module Name=\"OptPlugin\" Type=\"SharedLibrary\" Platform=\"All\" /></ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "OptPlugin/src" ), "dummy.cpp", "void opt(){}\n" ) );

            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "ReqPlugin" ), "ModuleInfo.xml",
                "<ModuleInfoEntry><Module Name=\"ReqPlugin\" Type=\"SharedLibrary\" Platform=\"All\" /></ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "ReqPlugin/src" ), "dummy.cpp", "void req(){}\n" ) );

            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "MixedPlugin" ), "ModuleInfo.xml",
                "<ModuleInfoEntry><Module Name=\"MixedPlugin\" Type=\"SharedLibrary\" Platform=\"All\" /></ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "MixedPlugin/src" ), "dummy.cpp", "void mixed(){}\n" ) );

            PROJECTGEN::CProjectInfoPtr proj = PROJECTGEN::CProjectInfo::CreateSharedObj();
            PopulateDefaultWinPlatforms( *proj );
            CORE::CValueList params;
            params.Set( "projectName", "OptProj" );
            PROJECTGEN::CDirCrawlingProjectInfoGatherer gatherer;
            CORE::CValueList::TStringVector roots;
            roots.push_back( tempDir );
            proj->SetSetttings( params );
            gatherer.GatherInfo( roots, proj, params );

            PROJECTGEN::CModuleInfoEntryPtr entry = proj->GetModuleInfoEntry( "MyApp", PROJECTGEN::KnownPlatforms::Win64 );
            ASSERT_FALSE( entry.IsNULL() );
            PROJECTGEN::TStringSet optDeps;
            entry->GetModuleOptionalRuntimeDependencyNames( PROJECTGEN::KnownPlatforms::Win64, optDeps );
            ASSERT_TRUE( optDeps.find( "OptPlugin" ) != optDeps.end() );
            ASSERT_TRUE( optDeps.find( "ReqPlugin" ) == optDeps.end() );
            ASSERT_TRUE( optDeps.find( "MixedPlugin" ) == optDeps.end() );

            CORE::CString xmlPath = CORE::CombinePath( tempDir, "Project.xml" );
            CORE::CDataNodeSerializableSettings settings;
            settings.levelOfDetail = CORE::CDataNodeSerializableSettings::DataNodeSerializableLod_AverageDetails;
            ASSERT_TRUE( proj->Serialize( xmlPath, settings ) );

            CORE::CString xmlText;
            ASSERT_TRUE( CORE::LoadTextFileAsString( xmlPath, xmlText, true, "\n" ) );
            ASSERT_TRUE( HasText( xmlText, "Name=\"OptPlugin\" Optional=\"true\"" ) ||
                         HasText( xmlText, "Optional=\"true\"" ) );
            ASSERT_FALSE( HasText( xmlText, "Name=\"ReqPlugin\" Optional=\"true\"" ) );

            CORE::DeleteDir( tempDir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 2: CNsisInstallerGenerator groups, defaults, cross-deps, exclusive helper, and folding" )
        try
        {
            ASSERT_TRUE( EnsureNsisTestXmlCodecIsAvailable() );

            CORE::CString tempDir = MakeNsisTempDir( "NsisGen" );
            CORE::CString outDir = CORE::CombinePath( tempDir, "out" );
            CORE::CString scriptsDir = CORE::CombinePath( tempDir, "scripts" );

            ASSERT_TRUE( WriteNsisTestFile( scriptsDir, "install_svc.ps1", "# install\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( scriptsDir, "uninstall_svc.ps1", "# uninstall\n" ) );

            // ClientApp: links HardLinkedPlugin (even though marked Optional="true" -> must fold into core!)
            //            and has Optional plugins PluginA (depends on PluginB + HelperLib) and PluginB.
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "ClientApp" ), "ModuleInfo.xml",
                "<ModuleInfoEntry>\n"
                "  <Module Name=\"ClientApp\" Type=\"Executable\" Platform=\"All\" Tags=\"app\">\n"
                "    <ModuleMetaData><SemVer>1.2.3.0</SemVer><DescriptionHeadline>Client desktop app</DescriptionHeadline></ModuleMetaData>\n"
                "    <Dependencies><Dependency Name=\"HardLinkedPlugin\" /></Dependencies>\n"
                "    <Linker><Dependency Name=\"HardLinkedPlugin\" /></Linker>\n"
                "    <RuntimeDependencies>\n"
                "      <RuntimeDependency Name=\"HardLinkedPlugin\" Optional=\"true\" />\n"
                "      <RuntimeDependency Name=\"CorePlugin\" />\n"
                "      <RuntimeDependency Name=\"PluginA\" Optional=\"true\" />\n"
                "      <RuntimeDependency Name=\"PluginB\" Optional=\"true\" />\n"
                "    </RuntimeDependencies>\n"
                "  </Module>\n"
                "</ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "ClientApp/src" ), "main.cpp", "int main(){return 0;}\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "ClientApp/config" ), "ClientApp_bootstrap.ini", "[Bootstrap]\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "ClientApp/config" ), "ClientApp_bootstrap_d.ini", "[Bootstrap]\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "ClientApp/config" ), "ClientApp_bootstrap_android.ini", "[Bootstrap]\n" ) );

            // ServerApp: unchecked by default, optional PluginS
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "ServerApp" ), "ModuleInfo.xml",
                "<ModuleInfoEntry>\n"
                "  <Module Name=\"ServerApp\" Type=\"Executable\" Platform=\"All\" Tags=\"app\">\n"
                "    <ModuleMetaData><SemVer>1.2.3.0</SemVer><DescriptionHeadline>Server background service</DescriptionHeadline></ModuleMetaData>\n"
                "    <RuntimeDependencies>\n"
                "      <RuntimeDependency Name=\"CorePlugin\" />\n"
                "      <RuntimeDependency Name=\"PluginS\" Optional=\"true\" />\n"
                "    </RuntimeDependencies>\n"
                "  </Module>\n"
                "</ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "ServerApp/src" ), "main.cpp", "int main(){return 0;}\n" ) );

            // Plugins & helper library
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "HardLinkedPlugin" ), "ModuleInfo.xml",
                "<ModuleInfoEntry><Module Name=\"HardLinkedPlugin\" Type=\"SharedLibrary\" Platform=\"All\" Tags=\"plugin\" /></ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "CorePlugin" ), "ModuleInfo.xml",
                "<ModuleInfoEntry><Module Name=\"CorePlugin\" Type=\"SharedLibrary\" Platform=\"All\" Tags=\"plugin\" /></ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "HelperLib" ), "ModuleInfo.xml",
                "<ModuleInfoEntry><Module Name=\"HelperLib\" Type=\"SharedLibrary\" Platform=\"All\" Tags=\"library\" /></ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "PluginB" ), "ModuleInfo.xml",
                "<ModuleInfoEntry><Module Name=\"PluginB\" Type=\"SharedLibrary\" Platform=\"All\" Tags=\"plugin\">\n"
                "  <ModuleMetaData><DescriptionHeadline>Plugin B description</DescriptionHeadline></ModuleMetaData>\n"
                "</Module></ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "PluginA" ), "ModuleInfo.xml",
                "<ModuleInfoEntry><Module Name=\"PluginA\" Type=\"SharedLibrary\" Platform=\"All\" Tags=\"plugin\">\n"
                "  <ModuleMetaData><DescriptionHeadline>Plugin A description</DescriptionHeadline></ModuleMetaData>\n"
                "  <Dependencies><Dependency Name=\"PluginB\" /><Dependency Name=\"HelperLib\" /></Dependencies>\n"
                "  <Linker><Dependency Name=\"PluginB\" /><Dependency Name=\"HelperLib\" /></Linker>\n"
                "</Module></ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "PluginA/data" ), "sample.txt", "data\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "PluginS" ), "ModuleInfo.xml",
                "<ModuleInfoEntry><Module Name=\"PluginS\" Type=\"SharedLibrary\" Platform=\"All\" Tags=\"plugin\">\n"
                "  <ModuleMetaData><DescriptionHeadline>Server plugin S</DescriptionHeadline></ModuleMetaData>\n"
                "</Module></ModuleInfoEntry>\n" ) );

            PROJECTGEN::CProjectInfoPtr proj = PROJECTGEN::CProjectInfo::CreateSharedObj();
            PopulateDefaultWinPlatforms( *proj );
            CORE::CValueList params;
            params.Set( "projectName", "TestSuite" );
            params.Set( "nsisgen:OutputDir", outDir );
            params.Set( "nsisgen:Installers", "MySuite" );
            params.Set( "nsisgen:Installer:MySuite:DisplayName", "My Suite" );
            params.Set( "nsisgen:Installer:MySuite:Vendor", "Test Vendor" );
            params.Set( "nsisgen:Installer:MySuite:Groups", "client,server" );
            params.Set( "nsisgen:Installer:MySuite:Group:client:DisplayName", "Client" );
            params.Set( "nsisgen:Installer:MySuite:Group:client:Modules", "ClientApp" );
            params.Set( "nsisgen:Installer:MySuite:Group:client:DefaultSelected", "true" );
            params.Set( "nsisgen:Installer:MySuite:Group:client:Expanded", "true" );
            params.Set( "nsisgen:Installer:MySuite:Group:client:Shortcuts", "ClientApp:Client App" );
            params.Set( "nsisgen:Installer:MySuite:Group:client:ConfigDirs", "ClientApp:config" );
            params.Set( "nsisgen:Installer:MySuite:Group:server:DisplayName", "Server" );
            params.Set( "nsisgen:Installer:MySuite:Group:server:Modules", "ServerApp" );
            params.Set( "nsisgen:Installer:MySuite:Group:server:DefaultSelected", "false" );
            params.Set( "nsisgen:Installer:MySuite:Group:server:Expanded", "false" );
            params.Set( "nsisgen:Installer:MySuite:Group:server:InstallScript", CORE::CombinePath( scriptsDir, "install_svc.ps1" ) );
            params.Set( "nsisgen:Installer:MySuite:Group:server:UninstallScript", CORE::CombinePath( scriptsDir, "uninstall_svc.ps1" ) );
            params.Set( "nsisgen:Installer:MySuite:Group:server:ServiceName", "MyTestService" );

            PROJECTGEN::CDirCrawlingProjectInfoGatherer gatherer;
            CORE::CValueList::TStringVector roots;
            roots.push_back( tempDir );
            proj->SetSetttings( params );
            gatherer.GatherInfo( roots, proj, params );

            PROJECTGEN::CNsisInstallerGenerator gen;
            ASSERT_TRUE( gen.GenerateProject( *proj, tempDir, false, params ) );

            CORE::CString instDir = CORE::CombinePath( outDir, "MySuite" );
            CORE::CString cmakeText;
            CORE::CString installNsh;
            CORE::CString uninstallNsh;
            CORE::CString manifestText;
            ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( instDir, "CMakeLists.txt" ), cmakeText, true, "\n" ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( instDir, "installer-install.nsh" ), installNsh, true, "\n" ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( instDir, "installer-uninstall.nsh" ), uninstallNsh, true, "\n" ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( instDir, "installer-manifest.json" ), manifestText, true, "\n" ) );

            // HardLinkedPlugin must be folded into client_core, NOT a selectable plugin component
            ASSERT_FALSE( HasText( cmakeText, "client_plugin_HardLinkedPlugin" ) );
            ASSERT_TRUE( HasText( cmakeText, "HardLinkedPlugin.dll" ) );
            ASSERT_TRUE( HasText( cmakeText, "folded" ) || HasText( cmakeText, "bundled in client_core" ) );

            // PluginA must depend on client_core AND client_plugin_PluginB, and include HelperLib + data dir
            ASSERT_TRUE( HasText( cmakeText, "DEPENDS client_core client_plugin_PluginB" ) );
            ASSERT_TRUE( HasText( cmakeText, "HelperLib.dll" ) );
            ASSERT_TRUE( HasText( cmakeText, "COMPONENT client_plugin_PluginA" ) );
            ASSERT_TRUE( HasText( cmakeText, "data/PluginA" ) );

            // Client enabled by default (no DISABLED on client_core); Server DISABLED by default
            ASSERT_TRUE( HasText( cmakeText, "cpack_add_component( client_core\n    DISPLAY_NAME \"Client Core\"" ) );
            ASSERT_TRUE( HasText( cmakeText, "cpack_add_component( server_core" ) );
            ASSERT_TRUE( HasText( cmakeText, "GROUP server\n    DISABLED )" ) );
            ASSERT_TRUE( HasText( cmakeText, "DEPENDS server_core\n    DISABLED )" ) );

            // Conditional shortcuts and service hooks
            ASSERT_TRUE( HasText( installNsh, "IfFileExists \"$INSTDIR\\client\\bin\\ClientApp.exe\"" ) );
            ASSERT_TRUE( HasText( installNsh, "install_svc.ps1" ) );
            ASSERT_TRUE( HasText( installNsh, "MyTestService" ) );
            ASSERT_TRUE( HasText( uninstallNsh, "uninstall_svc.ps1" ) );

            // Registry view must clean any stale 64-bit shadow key and restore 32-bit view
            ASSERT_TRUE( HasText( installNsh, "SetRegView 64\n  DeleteRegKey HKLM \"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\MySuite\"\n  SetRegView 32" ) );
            ASSERT_TRUE( HasText( uninstallNsh, "SetRegView 64\n  DeleteRegKey HKLM \"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\MySuite\"\n  SetRegView 32" ) );
            ASSERT_TRUE( HasText( cmakeText, "set( CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON )" ) );
            // CMake reads the value twice (CMakeLists.txt, then CPackConfig.cmake), so every backslash is written as four
            ASSERT_TRUE( HasText( cmakeText, "set( CPACK_NSIS_INSTALLED_ICON_NAME \"client\\\\\\\\bin\\\\\\\\ClientApp.exe\" )" ) );

            // Manifest JSON lists both targets and folded plugin
            ASSERT_TRUE( HasText( manifestText, "\"TestSuite_exe_ClientApp\"" ) );
            ASSERT_TRUE( HasText( manifestText, "\"TestSuite_exe_ServerApp\"" ) );
            ASSERT_TRUE( HasText( manifestText, "\"HardLinkedPlugin\"" ) );

            // Default installer output and target build root follow GUCEF's common\bin convention
            CORE::CString buildPsText;
            ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( instDir, "build-installer.ps1" ), buildPsText, true, "\n" ) );
            ASSERT_TRUE( HasText( buildPsText, "common\\bin\\MySuite-windows-installer" ) );
            ASSERT_TRUE( HasText( buildPsText, "Join-Path $ProjectRoot \"common\\bin\"" ) );
            ASSERT_TRUE( HasText( buildPsText, "Join-Path $BuildRoot $target" ) );

            CORE::DeleteDir( tempDir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 3: CCIMatrixGenerator emits nsis job only when NsisInstallers=true" )
        try
        {
            ASSERT_TRUE( EnsureNsisTestXmlCodecIsAvailable() );

            CORE::CString tempDir = MakeNsisTempDir( "CiNsis" );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "App1" ), "ModuleInfo.xml",
                "<ModuleInfoEntry><Module Name=\"App1\" Type=\"Executable\" Platform=\"All\" Tags=\"app\" /></ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "App1/src" ), "main.cpp", "int main(){return 0;}\n" ) );

            PROJECTGEN::CProjectInfoPtr proj = PROJECTGEN::CProjectInfo::CreateSharedObj();
            PopulateDefaultWinPlatforms( *proj );
            CORE::CValueList params;
            params.Set( "projectName", "CiTest" );
            params.Set( "cihelpergen:Matrix:Enabled", "true" );
            params.Set( "cihelpergen:Matrix:WorkflowName", "citest-ci" );
            params.Set( "cihelpergen:Matrix:WorkflowRootDir", tempDir );
            params.Set( "cihelpergen:Matrix:PrepareCommand", "bash ../tools/ci-prepare.sh" );
            params.Set( "cihelpergen:Matrix:NsisInstallers", "false" );
            params.Set( "cihelpergen:GenerateGithubActionsWorkflowTargetsYml", "false" );
            params.Set( "cihelpergen:GenerateForgejoActionsWorkflowTargetsYml", "false" );
            params.Set( "cihelpergen:GenerateGlobPatternPathListPerTarget", "false" );

            PROJECTGEN::CDirCrawlingProjectInfoGatherer gatherer;
            CORE::CValueList::TStringVector roots;
            roots.push_back( tempDir );
            proj->SetSetttings( params );
            gatherer.GatherInfo( roots, proj, params );

            PROJECTGEN::CCIHelperGenerator ciGen;
            ASSERT_TRUE( ciGen.GenerateProject( *proj, tempDir, false, params ) );

            CORE::CString ymlOff;
            ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( tempDir, ".forgejo/workflows/citest-ci.yml" ), ymlOff, true, "\n" ) );
            ASSERT_FALSE( HasText( ymlOff, "\n  nsis:\n" ) );

            // Enable NsisInstallers with WindowsPrepareCommand
            params.Delete( "cihelpergen:Matrix:NsisInstallers" );
            params.Set( "cihelpergen:Matrix:NsisInstallers", "true" );
            params.Set( "cihelpergen:Matrix:NsisRunnerLabel", "gucef-windows" );
            params.Set( "cihelpergen:Matrix:WindowsPrepareCommand", "powershell -File ../tools/ci-prepare.ps1" );
            ASSERT_TRUE( ciGen.GenerateProject( *proj, tempDir, false, params ) );

            CORE::CString ymlOn;
            ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( tempDir, ".forgejo/workflows/citest-ci.yml" ), ymlOn, true, "\n" ) );
            ASSERT_TRUE( HasText( ymlOn, "\n  nsis:\n" ) );
            ASSERT_TRUE( HasText( ymlOn, "runs-on: gucef-windows" ) );
            ASSERT_TRUE( HasText( ymlOn, "shell: powershell" ) );
            ASSERT_TRUE( HasText( ymlOn, "powershell -File ../tools/ci-prepare.ps1" ) );
            ASSERT_TRUE( HasText( ymlOn, "ci_nsis.ps1" ) );

            // The bash PrepareCommand must NOT have been injected inside the nsis job
            CORE::Int32 nsisStart = ymlOn.HasSubstr( "\n  nsis:\n", true );
            ASSERT_TRUE( nsisStart >= 0 );
            CORE::CString nsisSection = ymlOn.CutChars( (CORE::UInt32) nsisStart, true );
            ASSERT_FALSE( HasText( nsisSection, "bash ../tools/ci-prepare.sh" ) );

            CORE::DeleteDir( tempDir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 4: CCIMatrixGenerator lets the plan job decide which packages and images a run makes" )
        try
        {
            ASSERT_TRUE( EnsureNsisTestXmlCodecIsAvailable() );

            CORE::CString tempDir = MakeNsisTempDir( "CiImages" );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "App1" ), "ModuleInfo.xml",
                "<ModuleInfoEntry><Module Name=\"App1\" Type=\"Executable\" Platform=\"All\" Tags=\"app\" /></ModuleInfoEntry>\n" ) );
            ASSERT_TRUE( WriteNsisTestFile( CORE::CombinePath( tempDir, "App1/src" ), "main.cpp", "int main(){return 0;}\n" ) );

            PROJECTGEN::CProjectInfoPtr proj = PROJECTGEN::CProjectInfo::CreateSharedObj();
            PopulateDefaultWinPlatforms( *proj );
            CORE::CValueList params;
            params.Set( "projectName", "CiTest" );
            params.Set( "cihelpergen:Matrix:Enabled", "true" );
            params.Set( "cihelpergen:Matrix:WorkflowName", "citest-ci" );
            params.Set( "cihelpergen:Matrix:WorkflowRootDir", tempDir );
            params.Set( "cihelpergen:GenerateGithubActionsWorkflowTargetsYml", "false" );
            params.Set( "cihelpergen:GenerateForgejoActionsWorkflowTargetsYml", "false" );
            params.Set( "cihelpergen:GenerateGlobPatternPathListPerTarget", "false" );

            PROJECTGEN::CDirCrawlingProjectInfoGatherer gatherer;
            CORE::CValueList::TStringVector roots;
            roots.push_back( tempDir );
            proj->SetSetttings( params );
            gatherer.GatherInfo( roots, proj, params );
            CORE::CString ymlPath = CORE::CombinePath( tempDir, ".forgejo/workflows/citest-ci.yml" );
            PROJECTGEN::CCIHelperGenerator ciGen;

            // Without package and image jobs the plan job knows nothing of them
            CORE::CString yml;
            ASSERT_TRUE( ciGen.GenerateProject( *proj, tempDir, false, params ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( ymlPath, yml, true, "\n" ) );
            ASSERT_FALSE( HasText( yml, "\n  packages:\n" ) );
            ASSERT_FALSE( HasText( yml, "\n  images:\n" ) );
            ASSERT_FALSE( HasText( yml, "CI_IMAGES" ) );
            ASSERT_FALSE( HasText( yml, "CI_PACKAGES" ) );

            // Packages only: no image is planned, and no registry login reaches the plan job
            params.Set( "cihelpergen:Matrix:DebianPackages", "true" );
            params.Set( "cihelpergen:Matrix:ConanPackages", "true" );
            ASSERT_TRUE( ciGen.GenerateProject( *proj, tempDir, false, params ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( ymlPath, yml, true, "\n" ) );
            ASSERT_TRUE( HasText( yml, "\n  packages:\n" ) );
            ASSERT_FALSE( HasText( yml, "\n  images:\n" ) );
            ASSERT_FALSE( HasText( yml, "CI_IMAGES_ENABLED" ) );
            ASSERT_FALSE( HasText( yml, "CI_IMAGE_REGISTRY_TOKEN" ) );
            ASSERT_TRUE( HasText( yml, "      packages: ${{ steps.plan.outputs.packages }}\n" ) );
            ASSERT_TRUE( HasText( yml, "          CI_PUBLISH_PACKAGES: ${{ vars.CI_PUBLISH_PACKAGES }}\n" ) );

            params.Set( "cihelpergen:Matrix:Images", "true" );
            ASSERT_TRUE( ciGen.GenerateProject( *proj, tempDir, false, params ) );
            ASSERT_TRUE( CORE::LoadTextFileAsString( ymlPath, yml, true, "\n" ) );
            CORE::Int32 packagesStart = yml.HasSubstr( "\n  packages:\n", true );
            CORE::Int32 imagesStart = yml.HasSubstr( "\n  images:\n", true );
            ASSERT_TRUE( packagesStart >= 0 );
            ASSERT_TRUE( imagesStart > packagesStart );

            // The plan job asks the registry and decides
            CORE::CString planSection = yml.SubstrFromRange( 0, (CORE::UInt32) packagesStart );
            ASSERT_TRUE( HasText( planSection, "      images: ${{ steps.plan.outputs.images }}\n" ) );
            ASSERT_TRUE( HasText( planSection, "          CI_IMAGES_ENABLED: 'true'\n" ) );
            ASSERT_TRUE( HasText( planSection, "          CI_IMAGES: ${{ inputs.images }}\n" ) );
            ASSERT_TRUE( HasText( planSection, "          CI_IMAGE_REGISTRY: ${{ vars.CI_IMAGE_REGISTRY }}\n" ) );

            // The other jobs run on what it decided, also when no matrix cell is built
            CORE::CString jobs = yml.CutChars( (CORE::UInt32) packagesStart, true );
            ASSERT_TRUE( HasText( jobs, "    if: always() && (needs.plan.outputs.packages != '' || needs.plan.outputs.images != '')\n" ) );
            ASSERT_TRUE( HasText( jobs, "    if: always() && needs.plan.outputs.packages != ''\n" ) );
            ASSERT_TRUE( HasText( jobs, "    if: always() && needs.plan.outputs.images != ''\n" ) );
            ASSERT_TRUE( HasText( jobs, "          CI_IMAGES: ${{ needs.plan.outputs.images }}\n" ) );
            ASSERT_TRUE( HasText( jobs, "          CI_IMAGE_REGISTRY_TOKEN: ${{ secrets.CI_IMAGE_REGISTRY_TOKEN }}\n" ) );
            // No run depends on the variable of the images or tells a manual run from the nightly one
            ASSERT_FALSE( HasText( yml, "CI_PUBLISH_IMAGES" ) );
            ASSERT_FALSE( HasText( yml, "&& inputs.images" ) );
            ASSERT_FALSE( HasText( yml, "&& inputs.packages" ) );

            CORE::DeleteDir( tempDir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
