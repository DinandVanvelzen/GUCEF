/*
 *  gucefLOADER_TestApp: Tests of launching applications out of a platform tree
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

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef GUCEF_LOADER_H
#include "gucefLOADER.h"
#define GUCEF_LOADER_H
#endif /* GUCEF_LOADER_H ? */

#include "TestLoader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    #define TEST_MODULE_PREFIX ""
    #define TEST_MODULE_EXTENSION ".dll"
#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_IPHONEOS ) )
    #define TEST_MODULE_PREFIX "lib"
    #define TEST_MODULE_EXTENSION ".dylib"
#else
    #define TEST_MODULE_PREFIX "lib"
    #define TEST_MODULE_EXTENSION ".so"
#endif

/** A platform tree in a directory of its own, that goes with the object */
class CPlatformTree
{
    public:

    CPlatformTree( const char* name )
        : m_root()
    {GUCEF_TRACE;

        m_root = CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), CORE::CString( "gucefLOADER_TestTree_" ) + name );
        CORE::DeleteDir( m_root, true );
        CORE::CreateDirs( m_root );
    }

    ~CPlatformTree()
    {GUCEF_TRACE;

        CORE::DeleteDir( m_root, true );
    }

    const CORE::CString& GetRoot( void ) const { return m_root; }

    CORE::CString GetPath( const CORE::CString& relativePath ) const { return CORE::CombinePath( m_root, relativePath ); }

    bool AddDir( const CORE::CString& relativePath ) const { return CORE::CreateDirs( GetPath( relativePath ) ); }

    bool AddFile( const CORE::CString& relativeDir, const char* fileName, const CORE::CString& content ) const
    {GUCEF_TRACE;

        return AddDir( relativeDir ) && CORE::WriteStringAsTextFile( CORE::CombinePath( GetPath( relativeDir ), fileName ), content );
    }

    /**
     *  Adds a module of the build. It is a link where the system has them, so that the process has one instance of the module
     *  that the application itself is linked with
     */
    bool AddModule( const CORE::CString& relativeDir, const char* moduleName ) const
    {GUCEF_TRACE;

        if ( !AddDir( relativeDir ) ) return false;

        CORE::CString fileName = CORE::CString( TEST_MODULE_PREFIX ) + moduleName + TEST_MODULE_EXTENSION;
        CORE::CString debugFileName = CORE::CString( TEST_MODULE_PREFIX ) + moduleName + "_d" + TEST_MODULE_EXTENSION;
        CORE::CString destination = CORE::CombinePath( GetPath( relativeDir ), fileName );
        if ( CORE::FileExists( destination ) ) return true;

        const char* locations[] = { "$MODULEDIR$", "$MODULEDIR$/../lib", "$CURWORKDIR$/lib", "$CURWORKDIR$", "$CURWORKDIR$/bin" };
        for ( size_t i=0; i<sizeof(locations)/sizeof(locations[ 0 ]); ++i )
        {
            CORE::CString source = CORE::CombinePath( CORE::RelativePath( locations[ i ] ), fileName );
            if ( !CORE::FileExists( source ) )
            {
                // the modules of a debug build have a suffix
                source = CORE::CombinePath( CORE::RelativePath( locations[ i ] ), debugFileName );
                if ( !CORE::FileExists( source ) ) continue;
            }

            return CORE::CreateSymbolicLink( destination, source, false ) || CORE::CopyFile( source, destination, true );
        }
        return false;
    }

    private:

    CPlatformTree( const CPlatformTree& src );
    CPlatformTree& operator=( const CPlatformTree& src );

    CORE::CString m_root;
};

/*-------------------------------------------------------------------------*/

/** Adds the libraries and one version of an application */
bool
AddApp( const CPlatformTree& tree, const CORE::CString& appDir, const CORE::CString& mainParams, const CORE::CString& extraConfig )
{GUCEF_TRACE;

    return tree.AddModule( "libs/GUCEF/1.2/gucefCORE/0.1", "gucefCORE" ) &&
           tree.AddModule( appDir, "gucefCORE_TestPlugin" ) &&
           tree.AddFile( appDir, "LoaderConfig.txt",
                         "APPMODULE gucefCORE_TestPlugin\n"
                         "LOADMODULES GUCEF 1.2 gucefCORE\n"
                         + extraConfig +
                         "GUCEFMAIN false " + mainParams + "\n" );
}

/*-------------------------------------------------------------------------*/

void
TestVersionSelection( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Loader: the newest version of a module or the release of a named patch is taken" )
        try
        {
            CPlatformTree tree( "versions" );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddDir( "libs/GroupA/1.2/ModA/0.7" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddDir( "libs/GroupA/1.2/ModA/3.1" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddDir( "libs/GroupA/1.2/ModA/3.4" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddDir( "libs/GroupA/1.2/ModA/12.2" ) );
            const CORE::CString moduleDir = tree.GetPath( "libs/GroupA/1.2/ModA" );

            char path[ 4096 ];
            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::GetSystemPathForModule( path, sizeof(path), "ModA", tree.GetRoot().C_String(), "GroupA", 1, 2, -1, -1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CORE::CombinePath( moduleDir, "12.2/ModA" ) == path );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::GetSystemPathForModule( path, sizeof(path), "ModA", tree.GetRoot().C_String(), "GroupA", 1, 2, 3, -1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CORE::CombinePath( moduleDir, "3.4/ModA" ) == path );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::GetSystemPathForModule( path, sizeof(path), "ModA", tree.GetRoot().C_String(), "GroupA", 1, 2, 3, 1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CORE::CombinePath( moduleDir, "3.1/ModA" ) == path );

            // no such patch and no such module
            GUCEF_TESTFW_ASSERT_TRUE( 1 == LOADER::GetSystemPathForModule( path, sizeof(path), "ModA", tree.GetRoot().C_String(), "GroupA", 1, 2, 5, -1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( 1 == LOADER::GetSystemPathForModule( path, sizeof(path), "ModB", tree.GetRoot().C_String(), "GroupA", 1, 2, -1, -1 ) );

            // a buffer that is too small
            GUCEF_TESTFW_ASSERT_TRUE( 2 == LOADER::GetSystemPathForModule( path, 4, "ModA", tree.GetRoot().C_String(), "GroupA", 1, 2, -1, -1 ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Loader: the newest version of an app is taken" )
        try
        {
            CPlatformTree tree( "appversions" );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddDir( "apps/AppA/1.9/0.1" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddDir( "apps/AppA/2.3/0.1" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddDir( "apps/AppA/2.10/0.1" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddDir( "apps/AppA/2.10/4.5" ) );

            char path[ 4096 ];
            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::GetSystemPathForAppModule( path, sizeof(path), "AppA", tree.GetRoot().C_String(), -1, -1, -1, -1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.GetPath( "apps/AppA/2.10/4.5" ) == path );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::GetSystemPathForAppModule( path, sizeof(path), "AppA", tree.GetRoot().C_String(), 1, 9, -1, -1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.GetPath( "apps/AppA/1.9/0.1" ) == path );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestLaunch( void )
{GUCEF_TRACE;

    char platformA[] = "launcher";
    char platformB[] = "platformB";
    char platformC[] = "platformC";
    char* platformArgv[] = { platformA, platformB, platformC };

    GUCEF_TESTFW_TESTCASE( "Loader: the app gets every platform argument, the arguments of its config and the paths" )
        try
        {
            CPlatformTree tree( "launch" );
            GUCEF_TESTFW_ASSERT_TRUE( AddApp( tree, "apps/AppA/1.0/0.3", "paramA paramB paramC", "" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddDir( "res" ) );
            const CORE::CString resRoot = tree.GetPath( "res" );

            CORE::GUCEFSetEnv( "argc", "" );
            CORE::GUCEFSetEnv( "argv", "" );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::LoadAndRunGucefPlatformApp( "AppA", tree.GetRoot().C_String(), resRoot.C_String(), tree.GetRoot().C_String(), 3, platformArgv, 0, GUCEF_NULL ) );

            const CORE::CString expected = CORE::CString( "launcher platformB platformC paramA paramB paramC LOADERAPPDIR=" ) + tree.GetPath( "apps/AppA/1.0/0.3" ) +
                                           " LOADERLIBDIR=" + tree.GetRoot() + " LOADERRESDIR=" + resRoot + " LOADERROOTDIR=" + tree.GetRoot();
            GUCEF_TESTFW_ASSERT_TRUE( CORE::CString( "10" ) == CORE::GUCEFGetEnv( "argc" ) );
            GUCEF_TESTFW_ASSERT_TRUE( expected == CORE::GUCEFGetEnv( "argv" ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Loader: an app can be launched after another one ended" )
        try
        {
            CPlatformTree tree( "again" );
            GUCEF_TESTFW_ASSERT_TRUE( AddApp( tree, "apps/AppA/1.0/0.3", "first", "" ) );
            GUCEF_TESTFW_ASSERT_TRUE( AddApp( tree, "apps/AppB/1.0/0.3", "second", "" ) );

            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::LoadAndRunGucefPlatformApp( "AppA", tree.GetRoot().C_String(), GUCEF_NULL, GUCEF_NULL, 1, platformArgv, 0, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == CORE::CString( CORE::GUCEFGetEnv( "argv" ) ).HasSubstr( "launcher first " ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::LoadAndRunGucefPlatformApp( "AppB", tree.GetRoot().C_String(), GUCEF_NULL, GUCEF_NULL, 1, platformArgv, 0, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == CORE::CString( CORE::GUCEFGetEnv( "argv" ) ).HasSubstr( "launcher second " ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Loader: the app that is named as the next one runs when the current one ended" )
        try
        {
            CPlatformTree tree( "chain" );
            GUCEF_TESTFW_ASSERT_TRUE( AddApp( tree, "apps/AppA/1.0/0.3", "first", "" ) );
            GUCEF_TESTFW_ASSERT_TRUE( AddApp( tree, "apps/AppB/1.0/0.3", "second", "" ) );

            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::SetNextGucefPlatformAppToLoadAndRun( "AppB", tree.GetRoot().C_String(), GUCEF_NULL, GUCEF_NULL, 2, platformArgv, 0, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::LoadAndRunGucefPlatformApp( "AppA", tree.GetRoot().C_String(), GUCEF_NULL, GUCEF_NULL, 1, platformArgv, 0, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == CORE::CString( CORE::GUCEFGetEnv( "argv" ) ).HasSubstr( "launcher platformB second " ) );

            // it runs once
            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::LoadAndRunGucefPlatformApp( "AppA", tree.GetRoot().C_String(), GUCEF_NULL, GUCEF_NULL, 1, platformArgv, 0, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == CORE::CString( CORE::GUCEFGetEnv( "argv" ) ).HasSubstr( "launcher first " ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Loader: the config of the app is found in the resource dir and beside the app module" )
        try
        {
            CPlatformTree tree( "config" );
            GUCEF_TESTFW_ASSERT_TRUE( AddApp( tree, "apps/AppA/1.0/0.3", "p", "APPCONFIG inres.ini ini\n" ) );
            GUCEF_TESTFW_ASSERT_TRUE( AddApp( tree, "apps/AppB/1.0/0.3", "p", "APPCONFIG inapp.ini ini\n" ) );
            GUCEF_TESTFW_ASSERT_TRUE( AddApp( tree, "apps/AppC/1.0/0.3", "p", "APPCONFIG nowhere.ini ini\n" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddFile( "res", "inres.ini", "[Section]\nKey=1\n" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddFile( "apps/AppB/1.0/0.3", "inapp.ini", "[Section]\nKey=1\n" ) );
            const CORE::CString resRoot = tree.GetPath( "res" );
            const CORE::CString root = tree.GetRoot();

            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::LoadAndRunGucefPlatformApp( "AppA", root.C_String(), resRoot.C_String(), root.C_String(), 1, platformArgv, 0, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::LoadAndRunGucefPlatformApp( "AppB", root.C_String(), resRoot.C_String(), root.C_String(), 1, platformArgv, 0, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_TRUE( -10 == LOADER::LoadAndRunGucefPlatformApp( "AppC", root.C_String(), resRoot.C_String(), root.C_String(), 1, platformArgv, 0, GUCEF_NULL ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Loader: what is missing of an app is told by the result" )
        try
        {
            CPlatformTree tree( "missing" );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddDir( "apps/NoConfig/1.0/0.3" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddFile( "apps/NoLib/1.0/0.3", "LoaderConfig.txt", "APPMODULE x\nLOADMODULES GUCEF 7.7 gucefCORE\nGUCEFMAIN false\n" ) );
            const CORE::CString root = tree.GetRoot();

            GUCEF_TESTFW_ASSERT_TRUE( -5 == LOADER::LoadAndRunGucefPlatformApp( "NoConfig", root.C_String(), GUCEF_NULL, GUCEF_NULL, 1, platformArgv, 0, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_TRUE( -6 == LOADER::LoadAndRunGucefPlatformApp( "NoLib", root.C_String(), GUCEF_NULL, GUCEF_NULL, 1, platformArgv, 0, GUCEF_NULL ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Loader: the commands of the first run are carried out once" )
        try
        {
            CPlatformTree tree( "firstrun" );
            GUCEF_TESTFW_ASSERT_TRUE( AddApp( tree, "apps/AppA/1.0/0.3", "p", "" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddFile( "", "a.txt", "a" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddFile( "", "b.txt", "b" ) );
            GUCEF_TESTFW_ASSERT_TRUE( tree.AddFile( "", "firstrun.txt", "COPYFILE a.txt acopy.txt\nMOVEFILE b.txt bmoved.txt\n" ) );

            GUCEF_TESTFW_ASSERT_TRUE( 0 == LOADER::LoadAndRunGucefPlatformApp( "AppA", tree.GetRoot().C_String(), GUCEF_NULL, GUCEF_NULL, 1, platformArgv, 0, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_TRUE( CORE::FileExists( tree.GetPath( "a.txt" ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( CORE::FileExists( tree.GetPath( "acopy.txt" ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( !CORE::FileExists( tree.GetPath( "b.txt" ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( CORE::FileExists( tree.GetPath( "bmoved.txt" ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( !CORE::FileExists( tree.GetPath( "firstrun.txt" ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( CORE::FileExists( tree.GetPath( "firstrun.completed.txt" ) ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace anonymous */

/*-------------------------------------------------------------------------*/

void
PerformLoaderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "Loader" );
    TestVersionSelection();
    TestLaunch();
}
