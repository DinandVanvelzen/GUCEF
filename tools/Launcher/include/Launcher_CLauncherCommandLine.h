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

#ifndef LAUNCHER_LAUNCHERCOMMANDLINE_H
#define LAUNCHER_LAUNCHERCOMMANDLINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The command line of the Launcher (PatcherLauncher design section 4):
 *
 *    Launcher [options]
 *      --config <file>                  the settings file (default: Launcher.json of the user, made from the defaults on the first start)
 *      --bootstrap <file>               the plugin list (default: Launcher_bootstrap.ini beside the program)
 *      --log <file>                     a log file
 *      --console                        log to the console
 *      --language <code>                the language of the texts ("en", "de", ...), over the settings
 *      --size <W>x<H>                   the size of the window, or of the capture of --shot
 *      --shot <state> <file.png>        draw one named state without a window, write it as PNG and end
 *      --product <id> [--play]          select the product; with --play start it (what a shortcut does)
 *      --no-gui-update                  the launcher does not update itself in this run
 *      --apply-self-update <target>     the helper of the update of the launcher itself (a mode of this program, started by it)
 *      --help                           the usage
 *
 *  The key=value forms that the helper of a self update is started with (configPath=, bootstrapConfigPath=, logFile=,
 *  minimalLogLevel=) are accepted next to --config, --bootstrap and --log. A second start of the program forwards its
 *  command line to the first (ToArguments() writes it down in the long forms; Parse() reads it back).
 *
 *  Plain data with accessors. Not thread safe.
 */
class CLauncherCommandLine
{
    public:

    CLauncherCommandLine( void );

    CLauncherCommandLine( const CLauncherCommandLine& src );

    ~CLauncherCommandLine();

    CLauncherCommandLine& operator=( const CLauncherCommandLine& src );

    bool operator==( const CLauncherCommandLine& other ) const;

    bool operator!=( const CLauncherCommandLine& other ) const;

    /**
     *  Reads the arguments after the program name. Refused with the reason: an unknown option, an option without its
     *  value, a value that looks like another option, --play without --product, a shot of a state that is not known,
     *  a size that is not <W>x<H> with both in 1 to 16384, --apply-self-update with another mode of work, a second
     *  positional argument. The state is only changed by a command line that is accepted.
     */
    bool Parse( const CORE::CString::StringVector& arguments, CORE::CString& error );

    /** The command line in the long forms; reads back with Parse() into an equal object */
    CORE::CString::StringVector ToArguments( void ) const;

    /** The lines of the usage text */
    static void GetUsageLines( CORE::CString::StringVector& lines );

    /** The states --shot can draw: loading, product-list, update-available, downloading, applying, ready, running, failed, offline, store-managed, news-present, news-absent */
    static const CORE::CString::StringVector& GetShotStates( void );

    static bool IsKnownShotState( const CORE::CString& state );

    /** The largest side of --size */
    static const UInt32 MaxSize = 16384;

    const CORE::CString& GetConfigPath( void ) const;
    const CORE::CString& GetBootstrapConfigPath( void ) const;
    const CORE::CString& GetLogFile( void ) const;
    /** The level of the log of minimalLogLevel=<n>, -1 when not given */
    Int32 GetMinimalLogLevel( void ) const;
    bool GetConsole( void ) const;
    const CORE::CString& GetLanguage( void ) const;
    /** The size asked for, 0 for none */
    UInt32 GetWidth( void ) const;
    UInt32 GetHeight( void ) const;
    bool HasSize( void ) const;
    /** --shot: the state and the file to write; empty without --shot */
    const CORE::CString& GetShotState( void ) const;
    const CORE::CString& GetShotFile( void ) const;
    bool IsShot( void ) const;
    const CORE::CString& GetProductId( void ) const;
    bool GetPlay( void ) const;
    bool GetNoGuiUpdate( void ) const;
    bool GetHelp( void ) const;
    /** --apply-self-update <target>: this run is the helper of a self update of the target */
    bool IsApplySelfUpdate( void ) const;
    const CORE::CString& GetSelfUpdateTarget( void ) const;

    void SetConfigPath( const CORE::CString& value );
    void SetBootstrapConfigPath( const CORE::CString& value );
    void SetLogFile( const CORE::CString& value );
    void SetMinimalLogLevel( Int32 value );
    void SetConsole( bool value );
    void SetLanguage( const CORE::CString& value );
    void SetSize( UInt32 width, UInt32 height );
    void SetShot( const CORE::CString& state, const CORE::CString& file );
    void SetProductId( const CORE::CString& value );
    void SetPlay( bool value );
    void SetNoGuiUpdate( bool value );
    void SetHelp( bool value );
    void SetApplySelfUpdate( const CORE::CString& target );

    private:

    CORE::CString m_configPath;
    CORE::CString m_bootstrapConfigPath;
    CORE::CString m_logFile;
    Int32 m_minimalLogLevel;
    bool m_console;
    CORE::CString m_language;
    UInt32 m_width;
    UInt32 m_height;
    CORE::CString m_shotState;
    CORE::CString m_shotFile;
    CORE::CString m_productId;
    bool m_play;
    bool m_noGuiUpdate;
    bool m_help;
    CORE::CString m_selfUpdateTarget;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_LAUNCHERCOMMANDLINE_H ? */
