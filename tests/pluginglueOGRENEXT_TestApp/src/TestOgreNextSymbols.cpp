/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#include <stdio.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextSymbols.h"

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

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

namespace {

/** The text that the tool nm prints for the symbols that a module defines, demangled; empty when the tool cannot be run */
CORE::CString
ReadDefinedSymbols( const CORE::CString& modulePath )
{GUCEF_TRACE;

    const CORE::CString command = "nm -D -C --defined-only \"" + modulePath + "\" 2>/dev/null";
    FILE* pipe = popen( command.C_String(), "r" );
    if ( GUCEF_NULL == pipe )
        return CORE::CString::Empty;

    CORE::CDynamicBuffer text( true );
    char buffer[ 4096 ];
    size_t got = 0;
    while ( ( got = fread( buffer, 1, sizeof( buffer ), pipe ) ) > 0 )
        text.Append( buffer, (UInt32) got );
    text.Append( "", 1 );
    const int status = pclose( pipe );
    if ( 0 != status )
        return CORE::CString::Empty;
    return CORE::CString( static_cast< const char* >( text.GetConstBufferPtr() ) );
}

/*-------------------------------------------------------------------------*/

/** The path of a module of the test application, empty when it is not found */
CORE::CString
FindModule( const CORE::CString& baseName )
{GUCEF_TRACE;

    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString moduleName = "lib" + baseName + "_d.so";
    #else
    const CORE::CString moduleName = "lib" + baseName + ".so";
    #endif
    const CORE::CString modulePath = CORE::RelativePath( "$MODULEDIR$" );
    CORE::CString candidate = CORE::CombinePath( modulePath, moduleName );
    if ( CORE::FileExists( candidate ) )
        return candidate;
    candidate = CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( modulePath, ".." ), "lib" ), moduleName );
    if ( CORE::FileExists( candidate ) )
        return candidate;
    return CORE::CString::Empty;
}

}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/

void
PerformSymbolTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.Symbols" );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    GUCEF_TESTFW_TESTCASE( "Symbols: the symbols that the support library of OgreNext defines are in the namespaces of the OgreNext line and none is in a namespace of Ogre 1.x or of its plugin glue" )
        try
        {
            const CORE::CString modulePath = FindModule( "pluginglueOGRENEXT" );
            ASSERT_FALSE( modulePath.IsNULLOrEmpty() );
            const CORE::CString symbols = ReadDefinedSymbols( modulePath );
            if ( symbols.IsNULLOrEmpty() )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Symbols: the symbols of " << modulePath << " cannot be listed here (is nm installed?), the check is skipped" );
            }
            else
            {
                // the check is not vacuous: the classes of the line are there
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance" ) >= 0 );

                // the effect definitions are defined by gucefSFX only
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::SFX::CEffectDefinition::" ) < 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::SFX::CEffectLibrary::" ) < 0 );

                // none of the names of the other line
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::PLUGINGLUE::OGRE::" ) < 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::PLUGINGLUE::OGRECOMMON::" ) < 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::ANIMPLUGINOGRE::" ) < 0 );
                ASSERT_TRUE( symbols.HasSubstr( "Ogre::" ) < 0 );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Symbols: the symbols that the particle plugin of OgreNext defines are in the namespaces of the OgreNext line and none is in a namespace of Ogre 1.x or of its plugin glue" )
        try
        {
            const CORE::CString modulePath = FindModule( "OgreNextPlugin_GucefParticleFX" );
            ASSERT_FALSE( modulePath.IsNULLOrEmpty() );
            const CORE::CString symbols = ReadDefinedSymbols( modulePath );
            if ( symbols.IsNULLOrEmpty() )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Symbols: the symbols of " << modulePath << " cannot be listed here (is nm installed?), the check is skipped" );
            }
            else
            {
                // the check is not vacuous: the shared affectors and the classes of the plugin are there
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::PLUGINGLUE::OGRENEXT::CColourCurveAffector::" ) >= 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::PLUGINGLUE::OGRENEXT::CParticleAffectorUtils::" ) >= 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::PLUGINGLUE::OGRENEXT::COgreNextRibbonRenderer::" ) >= 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::PLUGINGLUE::OGRENEXT::COgreNextTrailRenderer::" ) >= 0 );

                // none of the names of the other line
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::PLUGINGLUE::OGRE::" ) < 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::PLUGINGLUE::OGRECOMMON::" ) < 0 );
                ASSERT_TRUE( symbols.HasSubstr( "Ogre::" ) < 0 );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */
}

/*-------------------------------------------------------------------------*/
