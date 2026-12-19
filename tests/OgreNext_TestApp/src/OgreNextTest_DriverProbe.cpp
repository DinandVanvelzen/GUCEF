/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "OgreNextTest_DriverProbe.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF::CORE::CString
FindLavapipeDriver( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    static const char* const directories[] = { "/usr/share/vulkan/icd.d", "/etc/vulkan/icd.d", "/usr/local/share/vulkan/icd.d" };
    for ( size_t i=0; i<sizeof( directories ) / sizeof( directories[ 0 ] ); ++i )
    {
        const GUCEF::CORE::CString path = GUCEF::CORE::CombinePath( directories[ i ], "lvp_icd.json" );
        if ( GUCEF::CORE::FileExists( path ) )
            return path;
    }
    #endif
    return GUCEF::CORE::CString();
}

/*-------------------------------------------------------------------------*/

GUCEF::CORE::CString
WhyNoRendering( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_LINUX )
    return "the cases of the native windows of OgreNext run on Linux only";
    #else
    if ( GUCEF::CORE::GetEnv( "GUCEF_TEST_RENDER_GPU" ) == "0" )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    return GUCEF::CORE::CString();
    #endif
}

/*-------------------------------------------------------------------------*/

GUCEF::CORE::CString
WhyNoX11Windows( void )
{GUCEF_TRACE;

    const GUCEF::CORE::CString renderingReason = WhyNoRendering();
    if ( !renderingReason.IsNULLOrEmpty() )
        return renderingReason;
    if ( GUCEF::CORE::GetEnv( "GUCEF_TEST_X11_WINDOWS" ) != "1" || GUCEF::CORE::GetEnv( "DISPLAY" ).IsNULLOrEmpty() )
        return "windows on the X server of DISPLAY are made only with GUCEF_TEST_X11_WINDOWS=1 (a server for tests such as Xvfb)";
    return GUCEF::CORE::CString();
}

/*-------------------------------------------------------------------------*/

GUCEF::CORE::CString
GetSkipReason( const GUCEF::CORE::CString& log )
{GUCEF_TRACE;

    const GUCEF::Int32 at = log.HasSubstr( "SKIP " );
    if ( at < 0 )
        return GUCEF::CORE::CString();
    GUCEF::CORE::CString rest = log.SubstrToIndex( (GUCEF::UInt32) at + 5, false );
    const GUCEF::Int32 lineEnd = rest.HasSubstr( "\n" );
    return lineEnd >= 0 ? rest.SubstrToIndex( (GUCEF::UInt32) lineEnd, true ) : rest;
}

/*-------------------------------------------------------------------------*/

bool
HasPassedCheck( const GUCEF::CORE::CString& log, const char* id )
{GUCEF_TRACE;

    return log.HasSubstr( GUCEF::CORE::CString( "CHECK " ) + id + " PASS " ) > -1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/
