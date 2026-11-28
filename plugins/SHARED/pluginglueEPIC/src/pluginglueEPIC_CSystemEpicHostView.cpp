/*
 *  pluginglueEPIC: Library that detects the Epic Games launcher, the games installed through it and how it started a game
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

#include "gucef_platform.h"

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

  #undef  WIN32_LEAN_AND_MEAN
  #include <windows.h>

#elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS )

  #include <crt_externs.h>

#endif

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#include "pluginglueEPIC_CSystemEpicHostView.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

/** The arguments as one command line text; the argument texts are wiped as they are used */
static CORE::CString
JoinArguments( CORE::CString::StringVector& arguments )
{GUCEF_TRACE;

    CORE::CString line;
    for ( size_t i=0; i<arguments.size(); ++i )
    {
        CORE::CString quoted = QuoteArgument( arguments[ i ] );
        if ( i > 0 )
            line += " ";
        line += quoted;
        CORE::SecureWipeString( quoted );
        CORE::SecureWipeString( arguments[ i ] );
    }
    return line;
}

#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSystemEpicHostView::CSystemEpicHostView( void )
    : IEpicHostView()
    , m_hasCommandLine( false )
    , m_commandLine()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSystemEpicHostView::~CSystemEpicHostView()
{GUCEF_TRACE;

    CORE::SecureWipeString( m_commandLine );
}

/*-------------------------------------------------------------------------*/

const CSystemEpicHostView&
CSystemEpicHostView::Instance( void )
{GUCEF_TRACE;

    static const CSystemEpicHostView view;
    return view;
}

/*-------------------------------------------------------------------------*/

TEpicHostPlatform
CSystemEpicHostView::GetPlatform( void ) const
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return EPICHOST_WINDOWS;
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    return EPICHOST_LINUX;
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS )
    return EPICHOST_MACOS;
    #else
    return EPICHOST_OTHER;
    #endif
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSystemEpicHostView::GetHomeDirectory( void ) const
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    CORE::CString home;
    if ( CORE::TryResolveSpecialDir( CORE::SPECIALDIR_HOME_DIR, home ) && !home.IsNULLOrEmpty() )
        return home;
    return CORE::GetEnv( "USERPROFILE" );
    #else
    // $HOME first: it is what the user's session says, and it is what a test points at a made up home
    CORE::CString home = CORE::GetEnv( "HOME" );
    if ( home.IsNULLOrEmpty() )
        CORE::TryResolveSpecialDir( CORE::SPECIALDIR_HOME_DIR, home );
    size_t bytes = strlen( home.C_String() );
    while ( bytes > 1 && '/' == home.C_String()[ bytes - 1 ] )
        --bytes;
    if ( bytes != strlen( home.C_String() ) )
        home = CORE::CString( home.C_String(), (UInt32) bytes );
    return home;
    #endif
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSystemEpicHostView::GetEnvironmentValue( const CORE::CString& name ) const
{GUCEF_TRACE;

    return CORE::GetEnv( name );
}

/*-------------------------------------------------------------------------*/

bool
CSystemEpicHostView::DirectoryExists( const CORE::CString& path ) const
{GUCEF_TRACE;

    return !path.IsNULLOrEmpty() && CORE::DirExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CSystemEpicHostView::FileExists( const CORE::CString& path ) const
{GUCEF_TRACE;

    return !path.IsNULLOrEmpty() && CORE::FileExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CSystemEpicHostView::ReadTextFile( const CORE::CString& path, UInt32 maxBytes, CORE::CString& content ) const
{GUCEF_TRACE;

    content.Clear();
    if ( path.IsNULLOrEmpty() || !CORE::FileExists( path ) )
        return false;
    // the size is looked at first: a file of any size is not read into memory
    const UInt32 size = CORE::FileSize( path );
    if ( size > maxBytes )
        return false;
    return CORE::LoadTextFileAsString( path, content, false );
}

/*-------------------------------------------------------------------------*/

bool
CSystemEpicHostView::ListDirectory( const CORE::CString& path, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    if ( path.IsNULLOrEmpty() || !CORE::DirExists( path ) )
        return false;

    CORE::CFileSystemIterator iterator;
    if ( iterator.FindFirst( path ) )
    {
        do
        {
            const CORE::CString name = iterator.GetResourceName();
            if ( !name.IsNULLOrEmpty() && "." != name && ".." != name )
                names.push_back( name );
        }
        while ( iterator.FindNext() );
        iterator.FindClose();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSystemEpicHostView::GetCommandLineText( void ) const
{GUCEF_TRACE;

    if ( m_hasCommandLine )
        return m_commandLine;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // the Win32 wide API forces a wide string at this boundary only
    const WCHAR* line = ::GetCommandLineW();
    if ( GUCEF_NULL == line )
        return CORE::CString::Empty;
    return CORE::ToUtf8String( std::wstring( line ) );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    // the arguments are null terminated strings, one after the other
    CORE::CDynamicBuffer data;
    if ( !data.LoadContentFromFile( "/proc/self/cmdline" ) )
        return CORE::CString::Empty;
    CORE::CString::StringVector arguments = data.ParseUtf8StringElements( '\0', false );
    CORE::CString line = JoinArguments( arguments );
    CORE::SecureWipe( data.GetBufferPtr(), data.GetDataSize() );
    return line;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS )

    const int argc = *_NSGetArgc();
    char** argv = *_NSGetArgv();
    CORE::CString::StringVector arguments;
    for ( int i=0; i<argc && GUCEF_NULL != argv; ++i )
        arguments.push_back( argv[ i ] );
    return JoinArguments( arguments );

    #else

    return CORE::CString::Empty;

    #endif
}

/*-------------------------------------------------------------------------*/

void
CSystemEpicHostView::SetCommandLine( const CORE::CString& commandLine )
{GUCEF_TRACE;

    CORE::SecureWipeString( m_commandLine );
    m_commandLine = commandLine;
    m_hasCommandLine = true;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
