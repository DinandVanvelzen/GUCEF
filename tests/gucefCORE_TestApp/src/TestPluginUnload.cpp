/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdlib.h>
#include <string.h>

#if defined( GUCEF_LINUX_BUILD ) || defined( __APPLE__ )
#include <unistd.h>
#endif

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CONFIGSTORE_H
#include "CConfigStore.h"
#define GUCEF_CORE_CONFIGSTORE_H
#endif /* GUCEF_CORE_CONFIGSTORE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CIPLUGINLOADLOGIC_H
#include "gucefCORE_CIPluginLoadLogic.h"
#define GUCEF_CORE_CIPLUGINLOADLOGIC_H
#endif /* GUCEF_CORE_CIPLUGINLOADLOGIC_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_CORE_CICODECINSTANCE_H
#include "gucefCORE_CICodecInstance.h"
#define GUCEF_CORE_CICODECINSTANCE_H
#endif /* GUCEF_CORE_CICODECINSTANCE_H ? */

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_TEST_CHILD_PROCESS_H
#include "gucef_test_child_process.h"
#define GUCEF_TEST_CHILD_PROCESS_H
#endif /* GUCEF_TEST_CHILD_PROCESS_H ? */

#include "TestPluginUnload.h"

using namespace GUCEF;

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

const char* TestPluginGroup = "testplugin_tests";

bool
LoadTestPlugin( void )
{
    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString first = "$MODULEDIR$/gucefCORE_TestPlugin_d";
    const CORE::CString second = "$MODULEDIR$/gucefCORE_TestPlugin";
    #else
    const CORE::CString first = "$MODULEDIR$/gucefCORE_TestPlugin";
    const CORE::CString second = "$MODULEDIR$/gucefCORE_TestPlugin_d";
    #endif

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    return pluginControl.AddPluginFromDir( first, TestPluginGroup, true ) || pluginControl.AddPluginFromDir( second, TestPluginGroup, true );
}

/** How often the plugin was asked to load and to unload, as it counted */
int
Calls( const char* variable )
{
    const char* value = getenv( variable );
    return GUCEF_NULL != value ? atoi( value ) : 0;
}

/** The plugin is still known to the group, so it can be loaded again */
bool
IsKnownToGroup( void )
{
    CORE::CPluginControl::TStringSet modules;
    CORE::CCoreGlobal::Instance()->GetPluginControl().GetAvailablePluginsForGroup( TestPluginGroup, modules );
    return 1 == modules.size();
}

void
SetFlag( const char* variable, bool on )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    _putenv_s( variable, on ? "1" : "0" );
    #else
    setenv( variable, on ? "1" : "0", 1 );
    #endif
}

void
SetUnloadThrows( bool throws )
{
    SetFlag( "GUCEF_TESTPLUGIN_UNLOAD_THROWS", throws );
}

void
SetLoadThrows( bool throws )
{
    SetFlag( "GUCEF_TESTPLUGIN_LOAD_THROWS", throws );
}

void
SetLoadFails( bool fails )
{
    SetFlag( "GUCEF_TESTPLUGIN_LOAD_FAILS", fails );
}

void
SetLoadAddsFailingConfigurable( bool adds )
{
    SetFlag( "GUCEF_TESTPLUGIN_LOAD_ADDS_FAILING_CONFIGURABLE", adds );
}

/** The plugin does what the tests of this file ask of it, and nothing more */
void
ResetTestPluginFlags( void )
{
    SetUnloadThrows( false );
    SetLoadThrows( false );
    SetLoadFails( false );
    SetLoadAddsFailingConfigurable( false );
}

const char* const FailAllowedGroup = "testplugin_failallowed";

const CORE::CString&
TestPluginFilename( void )
{
    #ifdef GUCEF_DEBUG_MODE
    static const CORE::CString filename = "gucefCORE_TestPlugin_d";
    #else
    static const CORE::CString filename = "gucefCORE_TestPlugin";
    #endif
    return filename;
}

const CORE::CString&
TestPluginAltFilename( void )
{
    #ifdef GUCEF_DEBUG_MODE
    static const CORE::CString filename = "gucefCORE_TestPlugin";
    #else
    static const CORE::CString filename = "gucefCORE_TestPlugin_d";
    #endif
    return filename;
}

/** A plugin as the bootstrap config of an application lists it */
void
AddPluginBlock( CORE::CDataNode& group, const CORE::CString& filename, const CORE::CString& altFilename, bool loadFailAllowed, const CORE::CString& loaderLogic = CORE::CString::Empty )
{
    CORE::CDataNode* block = group.AddChild( "PluginMetaData" );
    block->SetAttribute( "Description", "plugin of the tests" );
    block->SetAttribute( "Path", "$MODULEDIR$" );
    block->SetAttribute( "Filename", filename );
    block->SetAttribute( "AltFilename", altFilename );
    block->SetAttribute( "Type", "GucefGenericPlugin" );
    block->SetAttribute( "LoadFailAllowed", loadFailAllowed ? "true" : "false" );
    if ( !loaderLogic.IsNULLOrEmpty() )
        block->SetAttribute( "LoaderLogicType", loaderLogic );
}

/** The bootstrap config with one group in it, of which the plugins can be added */
CORE::CDataNode*
AddPluginGroup( CORE::CDataNode& root )
{
    CORE::CDataNode* group = root.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", FailAllowedGroup );
    group->SetAttribute( "LoadImmediately", "true" );
    return group;
}

/** The plugin of the tests as the one plugin of the group, with the given way it can fail */
void
MakeConfigWithTestPlugin( CORE::CDataNode& root, bool loadFailAllowed, const CORE::CString& loaderLogic = CORE::CString::Empty )
{
    AddPluginBlock( *AddPluginGroup( root ), TestPluginFilename(), TestPluginAltFilename(), loadFailAllowed, loaderLogic );
}

/** The group goes, with what the plugin control knows of its plugins */
void
RemoveFailAllowedGroup( void )
{
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( FailAllowedGroup );
    pluginControl.ClearMetaDataFromGroup( FailAllowedGroup );
}

/** Loads and unloads modules as the default logic does, under a name that the test can make unknown to the plugin control again */
class CTestLoadLogic : public CORE::CIPluginLoadLogic
{
    public:

    virtual void* LoadPlugin( const CORE::CString& rootDir, const CORE::CString& moduleName, const CORE::CString& groupName, const CORE::TVersion* pluginVersion = 0 ) GUCEF_VIRTUAL_OVERRIDE
    {
        return CORE::LoadModuleDynamicly( CORE::RelativePath( CORE::CombinePath( rootDir, moduleName ) ) );
    }

    virtual void UnloadPlugin( void* modulePtr ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::UnloadModuleDynamicly( modulePtr );
    }

    virtual CORE::CString GetLoaderLogicTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return "TestLoadLogic";
    }
};

const char* const ProcessCaseGroup = "pluginprocesscase_tests";

/** Keeps the error messages logged while it exists */
class CErrorLogCapture : public CORE::CILogger
{
    public:

    CErrorLogCapture( void )
        : CORE::CILogger()
        , m_errors()
        , m_lock()
    {
        CORE::CLogManager& logManager = CORE::CCoreGlobal::Instance()->GetLogManager();
        logManager.AddLogger( this );
        logManager.FlushBootstrapLogEntriesToLogs();
        Clear();
    }

    virtual ~CErrorLogCapture()
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( this );
    }

    void Clear( void )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        m_errors.clear();
    }

    CORE::CString::StringVector GetErrors( void )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        return m_errors;
    }

    /** Whether an error that has the text was logged */
    bool HasError( const CORE::CString& text )
    {
        const CORE::CString::StringVector errors = GetErrors();
        for ( size_t i=0; i<errors.size(); ++i )
            if ( errors[ i ].HasSubstr( text, true ) >= 0 )
                return true;
        return false;
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CORE::LOG_ERROR != logMsgType )
            return;
        MT::CScopeMutex lock( m_lock );
        m_errors.push_back( logMessage );
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage, threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void FlushLog( void ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual void SetMinimalLogLevel( const Int32 logLevel ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual Int32 GetMinimalLogLevel( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::LOGLEVEL_EVERYTHING; }

    private:

    CORE::CString::StringVector m_errors;
    MT::CMutex m_lock;
};

/** The file name of a module next to the program, as this build names it */
CORE::CString
BuildModuleName( const CORE::CString& name )
{
    // the debug build has the postfix on every platform but Apple and Android (see GUCEFBuildSetup.cmake)
    #if defined( GUCEF_DEBUG_MODE ) && ( GUCEF_PLATFORM != GUCEF_PLATFORM_MACOS ) && ( GUCEF_PLATFORM != GUCEF_PLATFORM_ANDROID )
    return name + "_d";
    #else
    return name;
    #endif
}

bool
LoadProcessCasePlugin( const CORE::CString& name )
{
    return CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginFromDir( "$MODULEDIR$/" + BuildModuleName( name ), ProcessCaseGroup, true );
}

/** Loads the module with the given plugin type declared for it */
bool
LoadWithDeclaredType( const CORE::CString& name, const CORE::CString& pluginType, const CORE::CString& groupName )
{
    CORE::CPluginMetaData metaData;
    metaData.SetFullModulePath( CORE::RelativePath( "$MODULEDIR$" ) );
    metaData.SetModuleFilename( BuildModuleName( name ) );
    metaData.SetPluginType( pluginType );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginMetaData( metaData, groupName, true );
}

bool
HasDeflateCodec( void )
{
    return !CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( CORE::CoreCodecTypes::CompressionCodec, "deflate" ).IsNULL();
}

/** An instance of the deflate codec of the ZLib plugin, which keeps the plugin in use */
bool
MakeDeflateInstance( CORE::CICodecInstancePtr& instance )
{
    CORE::CCodecRegistry::TICodecPtr codec = CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( CORE::CoreCodecTypes::CompressionCodec, "deflate" );
    return !codec.IsNULL() && codec->CreateInstance( CORE::CValueList(), instance ) && !instance.IsNULL();
}

/** Calls into the code of the plugin through the instance */
bool
InstanceWorks( CORE::CICodecInstancePtr& instance )
{
    const char* text = "plugin code that is still needed stays";
    CORE::CDynamicBuffer output;
    return instance->Process( GUCEF_CODEC_PROCESS_ENCODE_MESSAGE, text, (UInt32) strlen( text ), GUCEF_NULL, output ) && output.GetDataSize() > 0;
}

int
RunShutdownWithPluginInUse( void )
{
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    CErrorLogCapture capture;
    if ( !LoadProcessCasePlugin( "codecspluginZLIB" ) )
        return 2;
    // on the heap: when the case fails the process goes without letting go of an instance whose module may be gone
    CORE::CICodecInstancePtr* instance = GUCEF_NEW CORE::CICodecInstancePtr();
    if ( !MakeDeflateInstance( *instance ) )
        return 3;
    capture.Clear();

    CORE::CCoreGlobal::Instance()->GetApplication().Stop( true );
    if ( !capture.GetErrors().empty() )
        return 4;
    if ( !HasDeflateCodec() || !InstanceWorks( *instance ) )
        return 5;

    // with its user gone the next unload takes the plugin
    GUCEF_DELETE instance;
    if ( !pluginControl.UnloadAll() )
        return 6;
    if ( HasDeflateCodec() )
        return 7;
    return capture.GetErrors().empty() ? 0 : 8;
}

int
RunGroupUnloadWithPluginInUse( void )
{
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !LoadProcessCasePlugin( "codecspluginZLIB" ) )
        return 2;
    CORE::CICodecInstancePtr* instance = GUCEF_NEW CORE::CICodecInstancePtr();
    if ( !MakeDeflateInstance( *instance ) )
        return 3;
    CErrorLogCapture capture;

    // asked for by the caller this is a failure, and it is reported as one
    if ( pluginControl.UnloadPluginGroup( ProcessCaseGroup ) )
        _exit( 4 );
    if ( capture.GetErrors().empty() )
        return 5;
    if ( !HasDeflateCodec() || !InstanceWorks( *instance ) )
        return 6;

    GUCEF_DELETE instance;
    capture.Clear();
    if ( !pluginControl.UnloadPluginGroup( ProcessCaseGroup ) )
        return 7;
    if ( HasDeflateCodec() )
        return 8;
    if ( !pluginControl.LoadPluginGroup( ProcessCaseGroup ) || !HasDeflateCodec() )
        return 9;
    return capture.GetErrors().empty() ? 0 : 10;
}

int
RunPluginTypeProbing( void )
{
    CErrorLogCapture capture;

    // asking for a codec that is not there is no error
    if ( HasDeflateCodec() || !capture.GetErrors().empty() )
        return 9;

    // a library without any plugin exports is offered to every plugin manager: only that none took it is an error
    if ( LoadProcessCasePlugin( "gucefMT" ) )
        return 2;
    if ( !capture.HasError( "with any plugin manager" ) )
        return 3;
    const CORE::CString::StringVector errors = capture.GetErrors();
    for ( size_t i=0; i<errors.size(); ++i )
        if ( 0 != errors[ i ].HasSubstr( "PluginControl:", true ) )
            return 4;

    // a declared type whose exports are not there is an error
    capture.Clear();
    if ( LoadWithDeclaredType( "gucefMT", "GucefDataStoreCodecPlugin", "pluginprocesscase_declared_dstore" ) ||
         !capture.HasError( "with plugin manager of type \"GucefDataStoreCodecPlugin\"" ) )
        return 5;
    capture.Clear();
    if ( LoadWithDeclaredType( "gucefMT", "GucefGenericPlugin", "pluginprocesscase_declared_generic" ) ||
         !capture.HasError( "with plugin manager of type \"GucefGenericPlugin\"" ) )
        return 6;

    // plugins without a declared type find their manager without an error
    capture.Clear();
    if ( !LoadProcessCasePlugin( "codecspluginZLIB" ) || !LoadProcessCasePlugin( "dstorepluginJSONPARSER" ) )
        return 7;
    return capture.GetErrors().empty() ? 0 : 8;
}

#if defined( GUCEF_LINUX_BUILD ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

/** The exit code of a run of this program as the given case, -1 when it did not run or did not end */
Int32
RunProcessCaseInChild( const char* caseName )
{
    char exePath[ 4096 ];
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    ssize_t exePathLength = 0 == CORE::Module_Path( exePath, sizeof( exePath ) - 1 ) ? (ssize_t) strlen( exePath ) : 0;
    #else
    ssize_t exePathLength = readlink( "/proc/self/exe", exePath, sizeof( exePath ) - 1 );
    #endif
    if ( exePathLength <= 0 )
        return -1;
    exePath[ exePathLength ] = '\0';

    CORE::CProcess::TStringVector args;
    args.push_back( GUCEF_CORE_TESTAPP_PLUGIN_PROCESS_CASE_ARG );
    args.push_back( caseName );
    CORE::CProcess child;
    child.SetIsolateFromParent( true );
    if ( !child.Launch( exePath, args, CORE::CString(), TESTFW::ChildEnvironmentWithOwnExitCode() ) )
        return -1;

    Int32 exitCode = -1;
    if ( !child.WaitForExit( 120000, exitCode ) )
    {
        child.Terminate( false );
        return -1;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PluginUnload: the case \"" << caseName << "\" exited with " << exitCode );
    return exitCode;
}

#endif /* GUCEF_LINUX_BUILD || GUCEF_PLATFORM_MACOS ? */

}

/*-------------------------------------------------------------------------*/

int
RunPluginProcessCase( const char* caseName )
{GUCEF_TRACE;

    if ( 0 == strcmp( caseName, "shutdown" ) )
        return RunShutdownWithPluginInUse();
    if ( 0 == strcmp( caseName, "unload" ) )
        return RunGroupUnloadWithPluginInUse();
    if ( 0 == strcmp( caseName, "probe" ) )
        return RunPluginTypeProbing();
    return 100;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPluginUnloadTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefCORE.PluginUnload" );

    GUCEF_TESTFW_TESTCASE( "LoadModuleDynamicly: A module that is not there is reported with the reason of the operating system, one that is there loads without a reason" )
    try
    {
        CORE::CString reason;
        void* missing = CORE::LoadModuleDynamicly( "gucefCORE_NoSuchModule.so.99", reason );
        ASSERT_TRUE( GUCEF_NULL == missing );
        ASSERT_FALSE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( reason.HasSubstr( "gucefCORE_NoSuchModule" ) >= 0 );

        // the variant without a reason keeps working as before
        ASSERT_TRUE( GUCEF_NULL == CORE::LoadModuleDynamicly( "gucefCORE_NoSuchModule.so.99" ) );

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        reason = "stale";
        void* present = CORE::LoadModuleDynamicly( "libc.so.6", reason );
        ASSERT_TRUE( GUCEF_NULL != present );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        CORE::UnloadModuleDynamicly( present );
        #endif
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GetModulePointer: gives the module that is loaded, and null for one that is not, without loading it" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != CORE::GetModulePointer( CORE::CString::Empty ) );        // the program itself
        ASSERT_TRUE( GUCEF_NULL == CORE::GetModulePointer( "gucefCORE_NoSuchModule" ) );
        ASSERT_TRUE( GUCEF_NULL == CORE::GetModulePointer( "gucefCORE_NoSuchModule.so.99" ) );

        const CORE::CString* names[ 2 ] = { &TestPluginFilename(), &TestPluginAltFilename() };
        CORE::CString path;
        void* loaded = GUCEF_NULL;
        bool loadedByOthers = false;    // by the suites before this one
        for ( UInt32 i=0; i<2 && GUCEF_NULL == loaded; ++i )
        {
            path = CORE::CombinePath( CORE::RelativePath( "$MODULEDIR$" ), *names[ i ] );
            loadedByOthers = GUCEF_NULL != CORE::GetModulePointer( path );
            loaded = CORE::LoadModuleDynamicly( path );
        }
        if ( GUCEF_NULL != loaded )
        {
            // the same module, as often as is asked for: no reference is taken and none is given up
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( loaded == CORE::GetModulePointer( path ) );
            ASSERT_TRUE( loaded == CORE::GetModulePointer( CORE::ExtractFilename( path ) ) );
            ASSERT_TRUE( GUCEF_NULL != CORE::GetFunctionAddress( loaded, "GUCEFPlugin_Load", 0 ).funcPtr );
            CORE::UnloadModuleDynamicly( loaded );
            ASSERT_TRUE( loadedByOthers == ( GUCEF_NULL != CORE::GetModulePointer( path ) ) );
        }
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GetModulePointer test: gucefCORE_TestPlugin is not available" );
        }

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        // a library of the operating system that no program needs: asking for it does not load it
        const CORE::CString systemLibrary = "libBrokenLocale.so.1";
        ASSERT_TRUE( GUCEF_NULL == CORE::GetModulePointer( systemLibrary ) );
        ASSERT_TRUE( GUCEF_NULL == CORE::GetModulePointer( systemLibrary ) );
        loaded = CORE::LoadModuleDynamicly( systemLibrary );
        if ( GUCEF_NULL != loaded )
        {
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( loaded == CORE::GetModulePointer( systemLibrary ) );
            CORE::UnloadModuleDynamicly( loaded );
            ASSERT_TRUE( GUCEF_NULL == CORE::GetModulePointer( systemLibrary ) );
        }
        #endif
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    if ( !LoadTestPlugin() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Plugin unload TESTS skipped: gucefCORE_TestPlugin is not available" );
        return;
    }

    GUCEF_TESTFW_TESTCASE( "PluginUnload: A generic plugin unloads and loads again" )
    try
    {
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        const int loads = Calls( "GUCEF_TESTPLUGIN_LOADS" ), unloads = Calls( "GUCEF_TESTPLUGIN_UNLOADS" );
        ASSERT_TRUE( loads >= 1 );
        ASSERT_TRUE( pluginControl.UnloadPluginGroup( TestPluginGroup ) );
        ASSERT_TRUE( unloads + 1 == Calls( "GUCEF_TESTPLUGIN_UNLOADS" ) );
        ASSERT_TRUE( IsKnownToGroup() );
        ASSERT_TRUE( pluginControl.LoadPluginGroup( TestPluginGroup ) );
        ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PluginUnload: A plugin that is added after its group was unloaded is in the group once, in its place, and a config loads an unloaded plugin only when it lists it" )
    try
    {
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        const char* const groupName = "unload_and_add";
        ASSERT_TRUE( pluginControl.UnloadPluginGroup( TestPluginGroup ) );
        CORE::CPluginControl::TStringVector modules;
        for ( UInt32 round=0; round<3; ++round )
        {
            const int loads = Calls( "GUCEF_TESTPLUGIN_LOADS" ), unloads = Calls( "GUCEF_TESTPLUGIN_UNLOADS" );
            CORE::CDataNode config( "Config" );
            CORE::CDataNode* group = config.AddChild( "PluginGroup" );
            group->SetAttribute( "GroupName", groupName );
            group->SetAttribute( "LoadImmediately", "true" );
            AddPluginBlock( *group, TestPluginFilename(), TestPluginAltFilename(), false );
            AddPluginBlock( *group, "unload_and_add_missing", CORE::CString::Empty, true );
            ASSERT_TRUE( pluginControl.LoadConfig( config ) );
            ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
            modules.clear();
            pluginControl.GetPluginsInLoadOrder( groupName, modules );
            ASSERT_TRUE( 2 == modules.size() && TestPluginFilename() == modules[ 0 ] );

            // the same config once more: the plugin is loaded already
            ASSERT_TRUE( pluginControl.LoadConfig( config ) );
            ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
            ASSERT_TRUE( pluginControl.UnloadPluginGroup( groupName ) );
            ASSERT_TRUE( unloads + 1 == Calls( "GUCEF_TESTPLUGIN_UNLOADS" ) );
        }

        // the config of another group leaves the unloaded plugin alone
        const int loads = Calls( "GUCEF_TESTPLUGIN_LOADS" ), unloads = Calls( "GUCEF_TESTPLUGIN_UNLOADS" );
        CORE::CDataNode other( "Config" );
        CORE::CDataNode* otherGroup = other.AddChild( "PluginGroup" );
        otherGroup->SetAttribute( "GroupName", "unload_and_add_other" );
        otherGroup->SetAttribute( "LoadImmediately", "true" );
        AddPluginBlock( *otherGroup, "unload_and_add_missing_too", CORE::CString::Empty, true );
        ASSERT_TRUE( pluginControl.LoadConfig( other ) );
        ASSERT_TRUE( loads == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );

        // added by an application, at once: loaded, once, and unloaded once
        CORE::CPluginMetaData metaData;
        CORE::CDataNode added( "Config" );
        AddPluginBlock( added, TestPluginFilename(), TestPluginAltFilename(), false );
        ASSERT_TRUE( metaData.LoadConfig( **added.Begin() ) );
        ASSERT_TRUE( pluginControl.AddPluginMetaData( metaData, groupName, true ) );
        ASSERT_TRUE( pluginControl.AddPluginMetaData( metaData, groupName, false ) );
        ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        modules.clear();
        pluginControl.GetPluginsInLoadOrder( groupName, modules );
        ASSERT_TRUE( 2 == modules.size() && TestPluginFilename() == modules[ 0 ] );
        ASSERT_TRUE( pluginControl.UnloadPluginGroup( groupName ) );
        ASSERT_TRUE( unloads + 1 == Calls( "GUCEF_TESTPLUGIN_UNLOADS" ) );

        // a file that is not there does not take the place of the plugin that the group knows
        CORE::CPluginMetaData broken( metaData );
        broken.SetFullModulePath( "/no/such/directory" );
        ASSERT_FALSE( pluginControl.AddPluginMetaData( broken, groupName, true ) );
        pluginControl.LoadPluginGroup( groupName );
        ASSERT_TRUE( loads + 2 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        ASSERT_TRUE( pluginControl.UnloadPluginGroup( groupName ) );
        pluginControl.ClearMetaDataFromGroup( groupName );
        pluginControl.ClearMetaDataFromGroup( "unload_and_add_other" );
        ASSERT_TRUE( pluginControl.LoadPluginGroup( TestPluginGroup ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PluginUnload: A plugin whose Unload throws is still unloaded, is not called again, and loads again" )
    try
    {
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        const int loads = Calls( "GUCEF_TESTPLUGIN_LOADS" ), unloads = Calls( "GUCEF_TESTPLUGIN_UNLOADS" );
        SetUnloadThrows( true );
        pluginControl.UnloadPluginGroup( TestPluginGroup );        // reports the broken plugin, it must not take the process down
        SetUnloadThrows( false );
        ASSERT_TRUE( unloads + 1 == Calls( "GUCEF_TESTPLUGIN_UNLOADS" ) );    // asked once, not again by the plugin object

        ASSERT_TRUE( IsKnownToGroup() );
        ASSERT_TRUE( pluginControl.LoadPluginGroup( TestPluginGroup ) );
        ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        ASSERT_TRUE( pluginControl.UnloadPluginGroup( TestPluginGroup ) );
    }
    catch ( ... )
    {
        SetUnloadThrows( false );
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PluginUnload: A plugin whose Load throws is reported as not loaded, and loads once it works" )
    try
    {
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        const int loads = Calls( "GUCEF_TESTPLUGIN_LOADS" );
        SetLoadThrows( true );
        ASSERT_FALSE( pluginControl.LoadPluginGroup( TestPluginGroup ) );
        SetLoadThrows( false );
        ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        ASSERT_TRUE( IsKnownToGroup() );

        ASSERT_TRUE( pluginControl.LoadPluginGroup( TestPluginGroup ) );
        ASSERT_TRUE( loads + 2 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        ASSERT_TRUE( pluginControl.UnloadPluginGroup( TestPluginGroup ) );
    }
    catch ( ... )
    {
        SetLoadThrows( false );
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PluginLoadFailAllowed: A plugin that is not there does not fail the load of the config when it may fail, and does when it may not" )
    try
    {
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();

        CORE::CDataNode allowed( "Config" );
        AddPluginBlock( *AddPluginGroup( allowed ), "gucefCORE_NoSuchPlugin_zz", "gucefCORE_NoSuchPlugin_zz_alt", true );
        ASSERT_TRUE( pluginControl.LoadConfig( allowed ) );
        RemoveFailAllowedGroup();

        CORE::CDataNode strict( "Config" );
        AddPluginBlock( *AddPluginGroup( strict ), "gucefCORE_NoSuchPlugin_zz", "gucefCORE_NoSuchPlugin_zz_alt", false );
        ASSERT_FALSE( pluginControl.LoadConfig( strict ) );
        RemoveFailAllowedGroup();
    }
    catch ( ... )
    {
        RemoveFailAllowedGroup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PluginLoadFailAllowed: A plugin that does not register, or throws when it does, does not fail the load of the config when it may fail, and does when it may not" )
    try
    {
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();

        // Load() says it failed: the plugin is loaded as a module and refuses to register
        const int loads = Calls( "GUCEF_TESTPLUGIN_LOADS" );
        SetLoadFails( true );
        CORE::CDataNode refusesAllowed( "Config" );
        MakeConfigWithTestPlugin( refusesAllowed, true );
        ASSERT_TRUE( pluginControl.LoadConfig( refusesAllowed ) );
        ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        RemoveFailAllowedGroup();

        CORE::CDataNode refusesStrict( "Config" );
        MakeConfigWithTestPlugin( refusesStrict, false );
        ASSERT_FALSE( pluginControl.LoadConfig( refusesStrict ) );
        ASSERT_TRUE( loads + 2 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        RemoveFailAllowedGroup();
        SetLoadFails( false );

        // Load() throws
        SetLoadThrows( true );
        CORE::CDataNode throwsAllowed( "Config" );
        MakeConfigWithTestPlugin( throwsAllowed, true );
        ASSERT_TRUE( pluginControl.LoadConfig( throwsAllowed ) );
        RemoveFailAllowedGroup();

        CORE::CDataNode throwsStrict( "Config" );
        MakeConfigWithTestPlugin( throwsStrict, false );
        ASSERT_FALSE( pluginControl.LoadConfig( throwsStrict ) );
        RemoveFailAllowedGroup();
        SetLoadThrows( false );

        // and the same plugin works when it can
        const int unloads = Calls( "GUCEF_TESTPLUGIN_UNLOADS" );
        CORE::CDataNode works( "Config" );
        MakeConfigWithTestPlugin( works, true );
        ASSERT_TRUE( pluginControl.LoadConfig( works ) );
        RemoveFailAllowedGroup();
        ASSERT_TRUE( unloads + 1 == Calls( "GUCEF_TESTPLUGIN_UNLOADS" ) );
    }
    catch ( ... )
    {
        ResetTestPluginFlags();
        RemoveFailAllowedGroup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PluginLoadFailAllowed: Loading a group, or all plugins of a type, or everything, goes on past a plugin that may fail and reports success" )
    try
    {
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        const CORE::CString genericType = "GucefGenericPlugin";

        // the group of the other cases knows the plugin as well: loading all plugins would load it from there too
        pluginControl.UnloadPluginGroup( TestPluginGroup );
        pluginControl.ClearMetaDataFromGroup( TestPluginGroup );

        // the plugins are known, none is loaded yet: the group does not load immediately
        CORE::CDataNode config( "Config" );
        CORE::CDataNode* group = AddPluginGroup( config );
        group->SetAttribute( "LoadImmediately", "false" );
        AddPluginBlock( *group, "gucefCORE_NoSuchPlugin_zz", "gucefCORE_NoSuchPlugin_zz_alt", true );
        AddPluginBlock( *group, TestPluginFilename(), TestPluginAltFilename(), true );
        int loads = Calls( "GUCEF_TESTPLUGIN_LOADS" );
        ASSERT_TRUE( pluginControl.LoadConfig( config ) );
        ASSERT_TRUE( loads == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );

        // loading the group, whatever order the plugins are in: the one that is there is loaded, the group is loaded
        ASSERT_TRUE( pluginControl.LoadPluginGroup( FailAllowedGroup ) );
        ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        ASSERT_TRUE( pluginControl.UnloadPluginGroup( FailAllowedGroup ) );

        loads = Calls( "GUCEF_TESTPLUGIN_LOADS" );
        ASSERT_TRUE( pluginControl.LoadAllPluginsOfTypeInGroup( genericType, FailAllowedGroup ) );
        ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        ASSERT_TRUE( pluginControl.UnloadPluginGroup( FailAllowedGroup ) );

        loads = Calls( "GUCEF_TESTPLUGIN_LOADS" );
        ASSERT_TRUE( pluginControl.LoadAllPluginsOfType( genericType ) );
        ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        ASSERT_TRUE( pluginControl.UnloadPluginGroup( FailAllowedGroup ) );

        loads = Calls( "GUCEF_TESTPLUGIN_LOADS" );
        ASSERT_TRUE( pluginControl.LoadAll( true, false ) );
        ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        ASSERT_TRUE( pluginControl.UnloadPluginGroup( FailAllowedGroup ) );

        // with a plugin that registers late and refuses to, the steps that follow loading report success as well
        SetLoadFails( true );
        ASSERT_TRUE( pluginControl.LoadAll( false, false ) );
        ASSERT_TRUE( pluginControl.RegisterAll( false ) );
        SetLoadFails( false );
        RemoveFailAllowedGroup();

        // a plugin that may not fail does fail the group, and the one after it is loaded all the same
        CORE::CDataNode strictConfig( "Config" );
        CORE::CDataNode* strictGroup = AddPluginGroup( strictConfig );
        strictGroup->SetAttribute( "LoadImmediately", "false" );
        AddPluginBlock( *strictGroup, "gucefCORE_NoSuchPlugin_zz", "gucefCORE_NoSuchPlugin_zz_alt", false );
        AddPluginBlock( *strictGroup, TestPluginFilename(), TestPluginAltFilename(), true );
        ASSERT_TRUE( pluginControl.LoadConfig( strictConfig ) );
        loads = Calls( "GUCEF_TESTPLUGIN_LOADS" );
        ASSERT_FALSE( pluginControl.LoadPluginGroup( FailAllowedGroup ) );
        ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        RemoveFailAllowedGroup();
    }
    catch ( ... )
    {
        ResetTestPluginFlags();
        RemoveFailAllowedGroup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PluginLoadFailAllowed: A plugin that cannot be unloaded does not fail the unload when it may fail, and does when it may not" )
    try
    {
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        CTestLoadLogic loadLogic;
        pluginControl.RegisterPluginLoadLogic( &loadLogic );

        // the plugin is loaded by a logic that is not there when it is time to unload: it cannot be unloaded
        CORE::CDataNode allowed( "Config" );
        MakeConfigWithTestPlugin( allowed, true, "TestLoadLogic" );
        const int loads = Calls( "GUCEF_TESTPLUGIN_LOADS" ), unloads = Calls( "GUCEF_TESTPLUGIN_UNLOADS" );
        ASSERT_TRUE( pluginControl.LoadConfig( allowed ) );
        ASSERT_TRUE( loads + 1 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        pluginControl.UnregisterPluginLoadLogic( "TestLoadLogic" );
        ASSERT_TRUE( pluginControl.UnloadPluginGroup( FailAllowedGroup ) );
        ASSERT_TRUE( unloads + 1 == Calls( "GUCEF_TESTPLUGIN_UNLOADS" ) );
        pluginControl.ClearMetaDataFromGroup( FailAllowedGroup );

        pluginControl.RegisterPluginLoadLogic( &loadLogic );
        CORE::CDataNode strict( "Config" );
        MakeConfigWithTestPlugin( strict, false, "TestLoadLogic" );
        ASSERT_TRUE( pluginControl.LoadConfig( strict ) );
        ASSERT_TRUE( loads + 2 == Calls( "GUCEF_TESTPLUGIN_LOADS" ) );
        pluginControl.UnregisterPluginLoadLogic( "TestLoadLogic" );
        ASSERT_FALSE( pluginControl.UnloadPluginGroup( FailAllowedGroup ) );
        pluginControl.ClearMetaDataFromGroup( FailAllowedGroup );
    }
    catch ( ... )
    {
        CORE::CCoreGlobal::Instance()->GetPluginControl().UnregisterPluginLoadLogic( "TestLoadLogic" );
        RemoveFailAllowedGroup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PluginLoadFailAllowed: The config of the application loads with a plugin that may fail, also when it brings a global that cannot load its config" )
    try
    {
        CORE::CConfigStore& configStore = CORE::CCoreGlobal::Instance()->GetConfigStore();
        const CORE::CString previousBootstrap = configStore.GetBootstrapConfigFile();
        const CORE::CString::StringVector previousConfigFiles = configStore.GetConfigFiles();
        const CORE::CString path = CORE::CombinePath( CORE::RelativePath( "$TEMPDIR$" ), TESTFW::UniqueTestName( "gucefCORE_TestApp_FailAllowed" ) + ".ini" );
        configStore.SetConfigFiles( CORE::CString::StringVector() );

        // the plugin starts a global, as the plugins that start the module they are for do: its config fails
        SetLoadAddsFailingConfigurable( true );
        const CORE::CString ini = "[Bootstrap\\PluginGroup]\n"
                                  "\"GroupName\"=\"" + CORE::CString( FailAllowedGroup ) + "\"\n"
                                  "\"LoadImmediately\"=\"true\"\n"
                                  "\n"
                                  "[Bootstrap\\PluginGroup\\PluginMetaData]\n"
                                  "\"Description\"=\"plugin of the tests\"\n"
                                  "\"Path\"=\"$MODULEDIR$\"\n"
                                  "\"Filename\"=\"" + TestPluginFilename() + "\"\n"
                                  "\"AltFilename\"=\"" + TestPluginAltFilename() + "\"\n"
                                  "\"Type\"=\"GucefGenericPlugin\"\n";

        ASSERT_TRUE( CORE::WriteStringAsTextFile( path, ini + "\"LoadFailAllowed\"=\"true\"\n" ) );
        configStore.SetBootstrapConfigFile( path );
        const bool allowedLoaded = configStore.LoadConfig();
        RemoveFailAllowedGroup();

        // the same plugin that may not fail is a plugin that does
        ASSERT_TRUE( CORE::WriteStringAsTextFile( path, ini + "\"LoadFailAllowed\"=\"false\"\n" ) );
        const bool strictLoaded = configStore.LoadConfig();
        RemoveFailAllowedGroup();

        SetLoadAddsFailingConfigurable( false );
        configStore.SetBootstrapConfigFile( previousBootstrap );
        configStore.SetConfigFiles( previousConfigFiles );
        CORE::DeleteFile( path );
        ASSERT_TRUE( allowedLoaded );
        ASSERT_FALSE( strictLoaded );
    }
    catch ( ... )
    {
        ResetTestPluginFlags();
        RemoveFailAllowedGroup();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if defined( GUCEF_LINUX_BUILD ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    // these are about the stop of the whole application, or need the modules not to be loaded yet

    GUCEF_TESTFW_TESTCASE( "PluginInUse: The application stops while a codec of a plugin is in use: no error, the plugin stays until its user is gone" )
    try
    {
        ASSERT_TRUE( 0 == RunProcessCaseInChild( "shutdown" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PluginInUse: The unload of a codec plugin in use fails and leaves its module loaded" )
    try
    {
        ASSERT_TRUE( 0 == RunProcessCaseInChild( "unload" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PluginProbing: A plugin type that does not match is no error, a module of no type or without the exports of its declared type is" )
    try
    {
        ASSERT_TRUE( 0 == RunProcessCaseInChild( "probe" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif /* GUCEF_LINUX_BUILD || GUCEF_PLATFORM_MACOS ? */
}

/*-------------------------------------------------------------------------*/
