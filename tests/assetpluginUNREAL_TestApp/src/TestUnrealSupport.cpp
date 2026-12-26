/*
 *  assetpluginUNREAL_TestApp: Support of the tests of the Unreal package reader: plugins, work folder, golden files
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

#include <stdlib.h>
#include <string.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "TestUnrealSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const TestPluginGroup = "assetpluginUNREAL_TestApp";
static const char* const WorkMountPoint = "work";
static const char* const WorkArchiveName = "assetpluginUNREAL_TestApp/work";
static CORE::CString g_workRoot;

/*-------------------------------------------------------------------------*/

static bool
LoadTestPlugin( const char* moduleName )
{
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + moduleName;
    return pluginControl.AddPluginFromDir( path + "_d", TestPluginGroup, true ) || pluginControl.AddPluginFromDir( path, TestPluginGroup, true );
}

/*-------------------------------------------------------------------------*/

bool
SetUpUnrealTests( void )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance();
    ASSETCONVERTER::CAssetConverterGlobal::Instance();

    // the zip archive plugin, then the plugin under test
    // libarchive reads the .mhpkg archives (64 bit zip); it is loaded first so that the zip plugin keeps the type "zip"
    bool loaded = LoadTestPlugin( "vfspluginLIBARCHIVE" );
    loaded = LoadTestPlugin( "vfspluginZIP" ) && loaded;
    loaded = LoadTestPlugin( "assetpluginUNREAL" ) && loaded;
    // the zlib codec inflates the chunked payloads of the UE 4 packages
    loaded = LoadTestPlugin( "codecspluginZLIB" ) && loaded;
    // the image codecs decode the PNG sources whose red and blue are exchanged; the plugin is built with C++14 or later
    LoadTestPlugin( "imgpluginFreeImage" );
    if ( !loaded )
        return false;

    // some tests write packages of tens of megabytes; the name can be set (GUCEF_TEST_UNREAL_WORK) so that several runs at
    // the same time do not share the work folder
    const char* workName = getenv( "GUCEF_TEST_UNREAL_WORK" );
    g_workRoot = CORE::CombinePath( CORE::CombinePath( CORE::TempDir(), "gucef_unreal_test" ), GUCEF_NULL != workName ? CORE::CString( workName ) : TESTFW::ProcessTestName( "work" ) );
    if ( CORE::DirExists( g_workRoot ) )
        CORE::DeleteDir( g_workRoot, true );
    CORE::CreateDirs( g_workRoot );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.MountArchive( WorkArchiveName, g_workRoot, VFS::CVFS::FileSystemArchiveTypeName, WorkMountPoint, true, false, g_workRoot ) )
        return false;

    ASSETCONVERTER::TAssetImporterPtr importer;
    return ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unreal", importer );
}

/*-------------------------------------------------------------------------*/

void
TearDownUnrealTests( void )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( WorkArchiveName );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( TestPluginGroup );
    if ( !g_workRoot.IsNULLOrEmpty() && CORE::DirExists( g_workRoot ) )
        CORE::DeleteDir( g_workRoot, true );
}

/*-------------------------------------------------------------------------*/

CORE::CString
WorkDiskPath( const CORE::CString& relativePath )
{GUCEF_TRACE;

    return CORE::CombinePath( g_workRoot, relativePath );
}

/*-------------------------------------------------------------------------*/

CORE::CString
WorkVfsPath( const CORE::CString& relativePath )
{GUCEF_TRACE;

    return CORE::CString( WorkMountPoint ) + "/" + relativePath;
}

/*-------------------------------------------------------------------------*/

bool
WriteWorkFile( const CORE::CString& relativePath, const GUCEF::vector< UInt8 >& bytes )
{GUCEF_TRACE;

    const CORE::CString path = WorkDiskPath( relativePath );
    CORE::CreateDirs( CORE::StripFilename( path ) );
    CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() )
        return false;
    UInt64 offset = 0;
    while ( offset < bytes.size() )
    {
        const UInt32 chunk = bytes.size() - offset > 0x10000000 ? 0x10000000 : (UInt32) ( bytes.size() - offset );
        if ( file.Write( &bytes[ (size_t) offset ], 1, chunk ) != chunk )
            return false;
        offset += chunk;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
DeleteWorkFile( const CORE::CString& relativePath )
{GUCEF_TRACE;

    CORE::DeleteFile( WorkDiskPath( relativePath ) );
}

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------*/

CNoOodleToolScope::CNoOodleToolScope( void )
    : m_had( false )
    , m_old()
{GUCEF_TRACE;

    const char* old = getenv( "GUCEF_OOZ_EXTRACT_PATH" );
    m_had = GUCEF_NULL != old;
    if ( m_had )
        m_old = old;
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    _putenv_s( "GUCEF_OOZ_EXTRACT_PATH", "no-such-tool-for-the-tests" );
    #else
    setenv( "GUCEF_OOZ_EXTRACT_PATH", "/no/such/tool/for/the/tests/ooz_extract", 1 );
    #endif
}

/*-------------------------------------------------------------------------*/

CNoOodleToolScope::~CNoOodleToolScope()
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    _putenv_s( "GUCEF_OOZ_EXTRACT_PATH", m_had ? m_old.C_String() : "" );
    #else
    if ( m_had )
        setenv( "GUCEF_OOZ_EXTRACT_PATH", m_old.C_String(), 1 );
    else
        unsetenv( "GUCEF_OOZ_EXTRACT_PATH" );
    #endif
}
