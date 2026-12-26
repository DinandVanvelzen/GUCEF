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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include <stdio.h>

#include "OgreLineCoexistenceTestSupport.h"
#include "OgreLineProbe.h"
#include "TestOgreLineSymbols.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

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

/** The C names that the linker adds to every shared library */
const char* const LinkerNames[] = { "_init", "_fini", "_edata", "_end", "__bss_start", "__data_start", "data_start", "_bss_end__", "__bss_end__", "_IO_stdin_used" };

/** The C names of the plugin entries of both lines */
const char* const PluginEntryNames[] = { "dllStartPlugin", "dllStopPlugin" };

/*-------------------------------------------------------------------------*/

bool
IsOneOf( const CORE::CString& name, const char* const* names, size_t nameCount )
{GUCEF_TRACE;

    for ( size_t i=0; i<nameCount; ++i )
        if ( name == names[ i ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The names that the tool nm prints for the symbols that a library defines and exports; false when the tool cannot be run */
bool
ReadExportedNames( const CORE::CString& libraryPath, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const CORE::CString command = "nm -D --defined-only \"" + libraryPath + "\" 2>/dev/null";
    FILE* pipe = popen( command.C_String(), "r" );
    if ( GUCEF_NULL == pipe )
        return false;

    CORE::CDynamicBuffer text( true );
    char buffer[ 4096 ];
    size_t got = 0;
    while ( ( got = fread( buffer, 1, sizeof( buffer ), pipe ) ) > 0 )
        text.Append( buffer, (UInt32) got );
    text.Append( "", 1 );
    if ( 0 != pclose( pipe ) )
        return false;

    // one symbol per line: address, type letter, name
    const CORE::CString output( static_cast< const char* >( text.GetConstBufferPtr() ) );
    const CORE::CString::StringVector lines = output.ParseElements( '\n', false );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        const CORE::CString::StringVector parts = lines[ i ].ParseElements( ' ', false );
        if ( parts.size() >= 3 )
            names.push_back( parts[ parts.size() - 1 ] );
    }
    return true;
    #else
    (void) libraryPath;
    (void) names;
    return false;
    #endif
}

/*-------------------------------------------------------------------------*/

/**
 *  The libraries of the two lines in a folder: every library whose name starts with Ogre (the names of OgreNext start with OgreNext), without
 *  the links that carry a version and without the fixture libraries of this test application, which export their own entries
 */
void
CollectEngineLibraries( const CORE::CString& folder, CORE::CString::StringVector& libraries )
{GUCEF_TRACE;

    CORE::CFileSystemIterator iterator;
    if ( !iterator.FindFirst( folder ) )
        return;
    do
    {
        const CORE::CString name = iterator.GetResourceName();
        if ( iterator.IsAFile() && 0 == name.HasSubstr( "libOgre" ) && name.HasSubstr( "libOgreLineFixture" ) < 0 && name.HasSubstr( ".so" ) > 0 && name.HasSubstr( ".so." ) < 0 )
            libraries.push_back( CORE::CombinePath( folder, name ) );
    }
    while ( iterator.FindNext() );
    iterator.FindClose();
}

}

/*-------------------------------------------------------------------------*/

void
PerformSymbolTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreLineCoexistence.Symbols" );

    GUCEF_TESTFW_TESTCASE( "T5 Symbols: the core library of each line has the singletons of its own namespace and not those of the other line" )
        try
        {
            ASSERT_TRUE( LoadOgreLine( OGRELINE_OGRE1X ) );
            ASSERT_TRUE( LoadOgreLine( OGRELINE_OGRENEXT ) );

            COgreLineProbe ogre1x( OGRELINE_OGRE1X );
            COgreLineProbe ogreNext( OGRELINE_OGRENEXT );
            ASSERT_TRUE( ogre1x.Attach() );
            ASSERT_TRUE( ogreNext.Attach() );

            const char* const singletonClasses[] = { "Root", "LogManager", "ResourceGroupManager", "MeshManager" };
            for ( size_t i=0; i<sizeof( singletonClasses ) / sizeof( singletonClasses[ 0 ] ); ++i )
            {
                const CORE::CString ogre1xName = ogre1x.MangleName( singletonClasses[ i ], "getSingleton", "v" );
                const CORE::CString ogreNextName = ogreNext.MangleName( singletonClasses[ i ], "getSingleton", "v" );
                ASSERT_TRUE( ogre1x.HasSymbol( ogre1xName ) );
                ASSERT_FALSE( ogre1x.HasSymbol( ogreNextName ) );
                ASSERT_TRUE( ogreNext.HasSymbol( ogreNextName ) );
                ASSERT_FALSE( ogreNext.HasSymbol( ogre1xName ) );
            }

            ogre1x.Detach();
            ogreNext.Detach();
            ASSERT_TRUE( UnloadOgreLine( OGRELINE_OGRENEXT ) );
            ASSERT_TRUE( UnloadOgreLine( OGRELINE_OGRE1X ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "T5 Symbols: the libraries of both lines in the module folders export no C names but the plugin entries and the names of the linker (the nm audit)" )
        try
        {
            CORE::CString::StringVector libraries;
            CollectEngineLibraries( GetModuleFolder(), libraries );
            CollectEngineLibraries( CORE::CombinePath( CORE::CombinePath( GetModuleFolder(), ".." ), "lib" ), libraries );
            ASSERT_TRUE( libraries.size() >= 4 );

            for ( size_t i=0; i<libraries.size(); ++i )
            {
                CORE::CString::StringVector names;
                if ( !ReadExportedNames( libraries[ i ], names ) )
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Symbol audit: the exported names of " << libraries[ i ] << " cannot be listed here (is nm installed?)" );
                    continue;
                }

                CORE::CString offenders;
                UInt32 entryCount = 0;
                for ( size_t n=0; n<names.size(); ++n )
                {
                    if ( 0 == names[ n ].HasSubstr( "_Z" ) )
                        continue;
                    if ( IsOneOf( names[ n ], PluginEntryNames, sizeof( PluginEntryNames ) / sizeof( PluginEntryNames[ 0 ] ) ) )
                        ++entryCount;
                    else if ( !IsOneOf( names[ n ], LinkerNames, sizeof( LinkerNames ) / sizeof( LinkerNames[ 0 ] ) ) )
                        offenders += " " + names[ n ];
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Symbol audit: " << libraries[ i ] << ": " << (UInt32) names.size() << " exported names, "
                    << entryCount << " plugin entries, C names that are neither:" << ( offenders.IsNULLOrEmpty() ? CORE::CString( " none" ) : offenders ) );
                ASSERT_TRUE( offenders.IsNULLOrEmpty() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
