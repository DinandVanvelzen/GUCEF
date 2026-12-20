/*
 *  OgreLineCoexistence_TestApp: Test application for Ogre 1.x and OgreNext in one process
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

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#include "OgreLineCoexistenceTestSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The prefix of the names that the glue of OgreNext gives to the external threads it registers with the task manager */
const char* const OgreNextThreadNamePrefix = "OgreNext:thread#";

/** The plugin group of the NULL render system of OgreNext */
const char* const NullRenderSystemGroupName = "coexistencenullrendersystem";

CORE::CString
GetSupportGroupName( EOgreLine line )
{GUCEF_TRACE;

    return "coexistencesupport" + GetOgreLineName( line );
}

}

/*-------------------------------------------------------------------------*/

CORE::CString
GetOgreLineName( EOgreLine line )
{GUCEF_TRACE;

    return OGRELINE_OGRENEXT == line ? "OgreNext" : "Ogre";
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetOgreLineSupportModuleName( EOgreLine line )
{GUCEF_TRACE;

    return OGRELINE_OGRENEXT == line ? "pluginglueOGRENEXT" : "pluginglueOGRE";
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetOgreLinePluginType( EOgreLine line )
{GUCEF_TRACE;

    return OGRELINE_OGRENEXT == line ? "OgreNextPlugin" : "OgrePlugin";
}

/*-------------------------------------------------------------------------*/

void
AddBootstrapEntry( CORE::CDataNode& group             ,
                   const CORE::CString& pluginName    ,
                   const CORE::CString& pluginType    ,
                   bool loadFailAllowed               )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    if ( !pluginType.IsNULLOrEmpty() )
        entry->SetAttribute( "Type", pluginType );
    entry->SetAttribute( "LoadFailAllowed", loadFailAllowed );
}

/*-------------------------------------------------------------------------*/

void
ClearPluginEntries( const CORE::CString& groupName )
{GUCEF_TRACE;

    if ( !CORE::GetEnv( "GUCEF_TEST_KEEP_PLUGIN_ENTRIES" ).Equals( "1", true ) )
        CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( groupName );
}

/*-------------------------------------------------------------------------*/

bool
LoadOgreLine( EOgreLine line )
{GUCEF_TRACE;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", GetSupportGroupName( line ) );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, GetOgreLineSupportModuleName( line ), "GucefGenericPlugin", false );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );
}

/*-------------------------------------------------------------------------*/

bool
UnloadOgreLine( EOgreLine line )
{GUCEF_TRACE;

    const CORE::CString groupName = GetSupportGroupName( line );
    const bool unloaded = CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( groupName );
    ClearPluginEntries( groupName );
    return unloaded;
}

/*-------------------------------------------------------------------------*/

bool
LoadOgreNextNullPlugins( void )
{GUCEF_TRACE;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", NullRenderSystemGroupName );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, "OgreNextRenderSystem_NULL", GetOgreLinePluginType( OGRELINE_OGRENEXT ), false );
    AddBootstrapEntry( *group, "OgreNextPlugin_GucefVFS", GetOgreLinePluginType( OGRELINE_OGRENEXT ), false );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );
}

/*-------------------------------------------------------------------------*/

bool
UnloadOgreNextNullPlugins( void )
{GUCEF_TRACE;

    const bool unloaded = CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( NullRenderSystemGroupName );
    ClearPluginEntries( NullRenderSystemGroupName );
    return unloaded;
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetNoWindowReason( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( CORE::GetEnv( "GUCEF_TEST_RENDER_GPU" ).Equals( "0", true ) )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering cases";
    if ( CORE::GetEnv( "DISPLAY" ).IsNULLOrEmpty() )
        return "there is no display: the pair cases need an X server for tests such as Xvfb";
    if ( !CORE::GetEnv( "GUCEF_TEST_X11_WINDOWS" ).Equals( "1", true ) )
        return "windows on the X server of DISPLAY are made only with GUCEF_TEST_X11_WINDOWS=1 (a server for tests such as Xvfb)";
    return CORE::CString::Empty;
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    if ( CORE::GetEnv( "GUCEF_TEST_RENDER_GPU" ).Equals( "0", true ) )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering cases";
    return CORE::CString::Empty;
    #else
    return "the pair cases run on Linux and Windows";
    #endif
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetPlatformWindowBackendName( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return "Win32";
    #else
    return "XWinGL";
    #endif
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetPlatformWindowPluginName( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return "guidriverWin32";
    #else
    return "guidriverXWinGL";
    #endif
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetBuildModuleName( const CORE::CString& moduleName )
{GUCEF_TRACE;

    #ifdef GUCEF_DEBUG_MODE
    return moduleName + "_d";
    #else
    return moduleName;
    #endif
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetModuleFolder( void )
{GUCEF_TRACE;

    return CORE::RelativePath( "$MODULEDIR$" );
}

/*-------------------------------------------------------------------------*/

void*
LoadTestModule( const CORE::CString& moduleName )
{GUCEF_TRACE;

    const CORE::CString modulePath = GetModuleFolder();
    void* module = CORE::LoadModuleDynamicly( CORE::CombinePath( modulePath, moduleName ) );
    if ( GUCEF_NULL == module )
        module = CORE::LoadModuleDynamicly( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( modulePath, ".." ), "lib" ), moduleName ) );
    return module;
}

/*-------------------------------------------------------------------------*/

UInt32
CountOgreNextThreads( void )
{GUCEF_TRACE;

    CORE::CTaskManager::TThreadInfoMap infos;
    // false when a pool could not tell about one of its threads, the external threads are in the map in any case
    CORE::CCoreGlobal::Instance()->GetTaskManager().GetAllThreadInfo( infos );

    UInt32 count = 0;
    CORE::CTaskManager::TThreadInfoMap::const_iterator i = infos.begin();
    while ( i != infos.end() )
    {
        if ( (*i).second.GetIsExternal() && 0 == (*i).second.GetThreadName().HasSubstr( OgreNextThreadNamePrefix ) )
            ++count;
        ++i;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
WaitForOgreNextThreads( UInt32 wanted )
{GUCEF_TRACE;

    for ( UInt32 waited=0; waited<10000; waited+=5 )
    {
        if ( wanted == CountOgreNextThreads() )
            return true;
        MT::ThreadDelay( 5 );
    }
    return wanted == CountOgreNextThreads();
}

/*-------------------------------------------------------------------------*/
