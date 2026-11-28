/*
 *  Launcher: product launcher and updater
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "Launcher_CLauncherCommandLine.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Whether a value that is expected looks like another option: "--" and a name */
static bool
LooksLikeOption( const CORE::CString& value )
{GUCEF_TRACE;

    return value.StartsWith( "--" );
}

/*-------------------------------------------------------------------------*/

/** A number of plain decimal digits only, in 1 to maximum */
static bool
ParseSizePart( const CORE::CString& text, UInt32 maximum, UInt32& value )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() || text.ByteSize() < 2 || text.ByteSize() > 6 )
        return false;
    UInt64 result = 0;
    const char* p = text.C_String();
    for ( UInt32 i=0; i<text.ByteSize()-1; ++i )
    {
        if ( p[ i ] < '0' || p[ i ] > '9' )
            return false;
        result = result * 10 + (UInt64) ( p[ i ] - '0' );
    }
    if ( result < 1 || result > maximum )
        return false;
    value = (UInt32) result;
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
ParseSize( const CORE::CString& text, UInt32& width, UInt32& height )
{GUCEF_TRACE;

    Int32 x = text.HasChar( 'x' );
    if ( x < 0 )
        x = text.HasChar( 'X' );
    if ( x <= 0 )
        return false;
    const CORE::CString first = text.SubstrToIndex( (UInt32) x, true );
    const CORE::CString second = text.SubstrFromRange( (UInt32) x + 1, text.Length() );
    UInt32 w = 0, h = 0;
    if ( !ParseSizePart( first, CLauncherCommandLine::MaxSize, w ) || !ParseSizePart( second, CLauncherCommandLine::MaxSize, h ) )
        return false;
    width = w;
    height = h;
    return true;
}

/*-------------------------------------------------------------------------*/

/** key=value, the key of a plain name only (an option and a path do not match) */
static bool
SplitKeyValue( const CORE::CString& argument, CORE::CString& key, CORE::CString& value )
{GUCEF_TRACE;

    const Int32 equals = argument.HasChar( '=' );
    if ( equals <= 0 )
        return false;
    key = argument.SubstrToIndex( (UInt32) equals, true );
    const char* p = key.C_String();
    for ( UInt32 i=0; i<key.ByteSize()-1; ++i )
    {
        const char c = p[ i ];
        if ( !( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) ) )
            return false;
    }
    value = argument.SubstrFromRange( (UInt32) equals + 1, argument.Length() );
    return true;
}

/*-------------------------------------------------------------------------*/

static CORE::CString::StringVector
MakeShotStates( void )
{GUCEF_TRACE;

    CORE::CString::StringVector states;
    states.push_back( "loading" );
    states.push_back( "product-list" );
    states.push_back( "update-available" );
    states.push_back( "downloading" );
    states.push_back( "applying" );
    states.push_back( "ready" );
    states.push_back( "running" );
    states.push_back( "failed" );
    states.push_back( "offline" );
    states.push_back( "store-managed" );
    states.push_back( "news-present" );
    states.push_back( "news-absent" );
    return states;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLauncherCommandLine::CLauncherCommandLine( void )
    : m_configPath()
    , m_bootstrapConfigPath()
    , m_logFile()
    , m_minimalLogLevel( -1 )
    , m_console( false )
    , m_language()
    , m_width( 0 )
    , m_height( 0 )
    , m_shotState()
    , m_shotFile()
    , m_productId()
    , m_play( false )
    , m_noGuiUpdate( false )
    , m_help( false )
    , m_selfUpdateTarget()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLauncherCommandLine::CLauncherCommandLine( const CLauncherCommandLine& src )
    : m_configPath( src.m_configPath )
    , m_bootstrapConfigPath( src.m_bootstrapConfigPath )
    , m_logFile( src.m_logFile )
    , m_minimalLogLevel( src.m_minimalLogLevel )
    , m_console( src.m_console )
    , m_language( src.m_language )
    , m_width( src.m_width )
    , m_height( src.m_height )
    , m_shotState( src.m_shotState )
    , m_shotFile( src.m_shotFile )
    , m_productId( src.m_productId )
    , m_play( src.m_play )
    , m_noGuiUpdate( src.m_noGuiUpdate )
    , m_help( src.m_help )
    , m_selfUpdateTarget( src.m_selfUpdateTarget )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLauncherCommandLine::~CLauncherCommandLine()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLauncherCommandLine&
CLauncherCommandLine::operator=( const CLauncherCommandLine& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_configPath = src.m_configPath;
        m_bootstrapConfigPath = src.m_bootstrapConfigPath;
        m_logFile = src.m_logFile;
        m_minimalLogLevel = src.m_minimalLogLevel;
        m_console = src.m_console;
        m_language = src.m_language;
        m_width = src.m_width;
        m_height = src.m_height;
        m_shotState = src.m_shotState;
        m_shotFile = src.m_shotFile;
        m_productId = src.m_productId;
        m_play = src.m_play;
        m_noGuiUpdate = src.m_noGuiUpdate;
        m_help = src.m_help;
        m_selfUpdateTarget = src.m_selfUpdateTarget;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherCommandLine::operator==( const CLauncherCommandLine& other ) const
{GUCEF_TRACE;

    return m_configPath == other.m_configPath && m_bootstrapConfigPath == other.m_bootstrapConfigPath && m_logFile == other.m_logFile &&
           m_minimalLogLevel == other.m_minimalLogLevel && m_console == other.m_console && m_language == other.m_language &&
           m_width == other.m_width && m_height == other.m_height && m_shotState == other.m_shotState && m_shotFile == other.m_shotFile &&
           m_productId == other.m_productId && m_play == other.m_play && m_noGuiUpdate == other.m_noGuiUpdate && m_help == other.m_help &&
           m_selfUpdateTarget == other.m_selfUpdateTarget;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherCommandLine::operator!=( const CLauncherCommandLine& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CLauncherCommandLine::GetShotStates( void )
{GUCEF_TRACE;

    static const CORE::CString::StringVector states = MakeShotStates();
    return states;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherCommandLine::IsKnownShotState( const CORE::CString& state )
{GUCEF_TRACE;

    const CORE::CString::StringVector& states = GetShotStates();
    for ( size_t i=0; i<states.size(); ++i )
        if ( states[ i ] == state )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherCommandLine::Parse( const CORE::CString::StringVector& arguments, CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    CLauncherCommandLine parsed;

    for ( size_t i=0; i<arguments.size(); ++i )
    {
        const CORE::CString argument = arguments[ i ].Trim( true ).Trim( false );
        if ( argument.IsNULLOrEmpty() )
            continue;

        if ( argument.StartsWith( "-" ) )
        {
            if ( argument == "--help" || argument == "-h" || argument == "-?" )
            {
                parsed.m_help = true;
                continue;
            }
            if ( argument == "--console" )
            {
                parsed.m_console = true;
                continue;
            }
            if ( argument == "--play" )
            {
                parsed.m_play = true;
                continue;
            }
            if ( argument == "--no-gui-update" )
            {
                parsed.m_noGuiUpdate = true;
                continue;
            }

            // the options with a value
            const bool isShot = argument == "--shot";
            if ( argument == "--config" || argument == "--bootstrap" || argument == "--log" || argument == "--language" || argument == "--size" ||
                 argument == "--product" || argument == "--apply-self-update" || isShot )
            {
                if ( i + 1 >= arguments.size() )
                {
                    error = "the option " + argument + " needs a value";
                    return false;
                }
                const CORE::CString value = arguments[ ++i ].Trim( true ).Trim( false );
                if ( value.IsNULLOrEmpty() || LooksLikeOption( value ) )
                {
                    error = "the option " + argument + " needs a value, not \"" + value + "\"";
                    return false;
                }
                if ( argument == "--config" )
                    parsed.m_configPath = value;
                else
                if ( argument == "--bootstrap" )
                    parsed.m_bootstrapConfigPath = value;
                else
                if ( argument == "--log" )
                    parsed.m_logFile = value;
                else
                if ( argument == "--language" )
                    parsed.m_language = value;
                else
                if ( argument == "--product" )
                    parsed.m_productId = value;
                else
                if ( argument == "--apply-self-update" )
                    parsed.m_selfUpdateTarget = value;
                else
                if ( argument == "--size" )
                {
                    if ( !ParseSize( value, parsed.m_width, parsed.m_height ) )
                    {
                        error = "the size \"" + value + "\" is not <width>x<height>, each 1 to " + CORE::UInt32ToString( MaxSize );
                        return false;
                    }
                }
                else
                {
                    // --shot <state> <file.png>: the second value
                    if ( !IsKnownShotState( value ) )
                    {
                        CORE::CString known;
                        const CORE::CString::StringVector& states = GetShotStates();
                        for ( size_t s=0; s<states.size(); ++s )
                            known += ( s > 0 ? ", " : "" ) + states[ s ];
                        error = "the state \"" + value + "\" of --shot is not known; the states are " + known;
                        return false;
                    }
                    if ( i + 1 >= arguments.size() )
                    {
                        error = "the option --shot needs the file to write after the state";
                        return false;
                    }
                    const CORE::CString file = arguments[ ++i ].Trim( true ).Trim( false );
                    if ( file.IsNULLOrEmpty() || LooksLikeOption( file ) )
                    {
                        error = "the option --shot needs the file to write, not \"" + file + "\"";
                        return false;
                    }
                    parsed.m_shotState = value;
                    parsed.m_shotFile = file;
                }
                continue;
            }
            error = "the option \"" + argument + "\" is not known";
            return false;
        }

        CORE::CString key;
        CORE::CString value;
        if ( SplitKeyValue( argument, key, value ) )
        {
            if ( value.IsNULLOrEmpty() )
            {
                error = "the setting \"" + key + "\" has no value";
                return false;
            }
            if ( key.Equals( "configPath", false ) )
                parsed.m_configPath = value;
            else
            if ( key.Equals( "bootstrapConfigPath", false ) )
                parsed.m_bootstrapConfigPath = value;
            else
            if ( key.Equals( "logFile", false ) )
                parsed.m_logFile = value;
            else
            if ( key.Equals( "minimalLogLevel", false ) )
            {
                parsed.m_minimalLogLevel = CORE::StringToInt32( value, -1 );
                if ( parsed.m_minimalLogLevel < 0 )
                {
                    error = "the minimalLogLevel \"" + value + "\" is not a number of 0 or more";
                    return false;
                }
            }
            else
            {
                error = "the setting \"" + key + "\" is not known";
                return false;
            }
            continue;
        }

        error = "the argument \"" + argument + "\" is not known";
        return false;
    }

    if ( parsed.m_play && parsed.m_productId.IsNULLOrEmpty() && !parsed.m_help )
    {
        error = "--play needs --product <id>";
        return false;
    }
    if ( !parsed.m_selfUpdateTarget.IsNULLOrEmpty() && !parsed.m_help &&
         ( !parsed.m_shotState.IsNULLOrEmpty() || parsed.m_play || !parsed.m_productId.IsNULLOrEmpty() ) )
    {
        error = "--apply-self-update is a mode of its own: it takes no --shot, --product or --play";
        return false;
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CLauncherCommandLine::ToArguments( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector arguments;
    if ( !m_configPath.IsNULLOrEmpty() )
    {
        arguments.push_back( "--config" );
        arguments.push_back( m_configPath );
    }
    if ( !m_bootstrapConfigPath.IsNULLOrEmpty() )
    {
        arguments.push_back( "--bootstrap" );
        arguments.push_back( m_bootstrapConfigPath );
    }
    if ( !m_logFile.IsNULLOrEmpty() )
    {
        arguments.push_back( "--log" );
        arguments.push_back( m_logFile );
    }
    if ( m_minimalLogLevel >= 0 )
        arguments.push_back( "minimalLogLevel=" + CORE::Int32ToString( m_minimalLogLevel ) );
    if ( m_console )
        arguments.push_back( "--console" );
    if ( !m_language.IsNULLOrEmpty() )
    {
        arguments.push_back( "--language" );
        arguments.push_back( m_language );
    }
    if ( HasSize() )
    {
        arguments.push_back( "--size" );
        arguments.push_back( CORE::UInt32ToString( m_width ) + 'x' + CORE::UInt32ToString( m_height ) );
    }
    if ( !m_shotState.IsNULLOrEmpty() )
    {
        arguments.push_back( "--shot" );
        arguments.push_back( m_shotState );
        arguments.push_back( m_shotFile );
    }
    if ( !m_productId.IsNULLOrEmpty() )
    {
        arguments.push_back( "--product" );
        arguments.push_back( m_productId );
    }
    if ( m_play )
        arguments.push_back( "--play" );
    if ( m_noGuiUpdate )
        arguments.push_back( "--no-gui-update" );
    if ( !m_selfUpdateTarget.IsNULLOrEmpty() )
    {
        arguments.push_back( "--apply-self-update" );
        arguments.push_back( m_selfUpdateTarget );
    }
    if ( m_help )
        arguments.push_back( "--help" );
    return arguments;
}

/*-------------------------------------------------------------------------*/

void
CLauncherCommandLine::GetUsageLines( CORE::CString::StringVector& lines )
{GUCEF_TRACE;

    lines.clear();
    lines.push_back( "Usage:" );
    lines.push_back( "  Launcher [options]" );
    lines.push_back( "Options:" );
    lines.push_back( "  --config <file>              the settings file (default: Launcher.json of the user)" );
    lines.push_back( "  --bootstrap <file>           the plugin list (default: Launcher_bootstrap.ini beside the program)" );
    lines.push_back( "  --log <file>                 write a log file; --console logs to the terminal" );
    lines.push_back( "  --language <code>            the language of the texts, over the settings" );
    lines.push_back( "  --size <W>x<H>               the size of the window, or of the capture of --shot" );
    lines.push_back( "  --shot <state> <file.png>    draw a state without a window, write the PNG and end" );
    {
        CORE::CString states = "                               states: ";
        const CORE::CString::StringVector& known = GetShotStates();
        for ( size_t i=0; i<known.size(); ++i )
            states += ( i > 0 ? ", " : "" ) + known[ i ];
        lines.push_back( states );
    }
    lines.push_back( "  --product <id> [--play]      select the product, with --play start it (what a shortcut does)" );
    lines.push_back( "  --no-gui-update              the launcher does not update itself in this run" );
    lines.push_back( "  --apply-self-update <target> the helper of the update of the launcher itself (started by the launcher)" );
    lines.push_back( "  configPath=<file> bootstrapConfigPath=<file> logFile=<file> minimalLogLevel=<n>   the forms the helper is started with" );
    lines.push_back( "  --help                       this text" );
    lines.push_back( "A second start forwards its command line to the running launcher and ends." );
    lines.push_back( "Exit codes: 0 done, 1 failed, 2 usage." );
}

/*-------------------------------------------------------------------------*/

const CORE::CString& CLauncherCommandLine::GetConfigPath( void ) const { return m_configPath; }
const CORE::CString& CLauncherCommandLine::GetBootstrapConfigPath( void ) const { return m_bootstrapConfigPath; }
const CORE::CString& CLauncherCommandLine::GetLogFile( void ) const { return m_logFile; }
Int32 CLauncherCommandLine::GetMinimalLogLevel( void ) const { return m_minimalLogLevel; }
bool CLauncherCommandLine::GetConsole( void ) const { return m_console; }
const CORE::CString& CLauncherCommandLine::GetLanguage( void ) const { return m_language; }
UInt32 CLauncherCommandLine::GetWidth( void ) const { return m_width; }
UInt32 CLauncherCommandLine::GetHeight( void ) const { return m_height; }
bool CLauncherCommandLine::HasSize( void ) const { return m_width > 0 && m_height > 0; }
const CORE::CString& CLauncherCommandLine::GetShotState( void ) const { return m_shotState; }
const CORE::CString& CLauncherCommandLine::GetShotFile( void ) const { return m_shotFile; }
bool CLauncherCommandLine::IsShot( void ) const { return !m_shotState.IsNULLOrEmpty(); }
const CORE::CString& CLauncherCommandLine::GetProductId( void ) const { return m_productId; }
bool CLauncherCommandLine::GetPlay( void ) const { return m_play; }
bool CLauncherCommandLine::GetNoGuiUpdate( void ) const { return m_noGuiUpdate; }
bool CLauncherCommandLine::GetHelp( void ) const { return m_help; }
bool CLauncherCommandLine::IsApplySelfUpdate( void ) const { return !m_selfUpdateTarget.IsNULLOrEmpty(); }
const CORE::CString& CLauncherCommandLine::GetSelfUpdateTarget( void ) const { return m_selfUpdateTarget; }

void CLauncherCommandLine::SetConfigPath( const CORE::CString& value ) { m_configPath = value; }
void CLauncherCommandLine::SetBootstrapConfigPath( const CORE::CString& value ) { m_bootstrapConfigPath = value; }
void CLauncherCommandLine::SetLogFile( const CORE::CString& value ) { m_logFile = value; }
void CLauncherCommandLine::SetMinimalLogLevel( Int32 value ) { m_minimalLogLevel = value; }
void CLauncherCommandLine::SetConsole( bool value ) { m_console = value; }
void CLauncherCommandLine::SetLanguage( const CORE::CString& value ) { m_language = value; }
void CLauncherCommandLine::SetSize( UInt32 width, UInt32 height ) { m_width = width; m_height = height; }
void CLauncherCommandLine::SetShot( const CORE::CString& state, const CORE::CString& file ) { m_shotState = state; m_shotFile = file; }
void CLauncherCommandLine::SetProductId( const CORE::CString& value ) { m_productId = value; }
void CLauncherCommandLine::SetPlay( bool value ) { m_play = value; }
void CLauncherCommandLine::SetNoGuiUpdate( bool value ) { m_noGuiUpdate = value; }
void CLauncherCommandLine::SetHelp( bool value ) { m_help = value; }
void CLauncherCommandLine::SetApplySelfUpdate( const CORE::CString& target ) { m_selfUpdateTarget = target; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
