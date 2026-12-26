/*
 *  AssetConverter: converts asset packs into the engine-neutral intermediate and cooks it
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

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_AUDIO_CAUDIOGLOBAL_H
#include "gucefAUDIO_CAudioGlobal.h"
#define GUCEF_AUDIO_CAUDIOGLOBAL_H
#endif /* GUCEF_AUDIO_CAUDIOGLOBAL_H ? */

#ifndef GUCEF_OSMAIN_H
#include "gucef_osmain.h"
#define GUCEF_OSMAIN_H
#endif /* GUCEF_OSMAIN_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTCOMMANDLINE_H
#include "AssetConverterLib_CPackProjectCommandLine.h"
#define ASSETCONVERTERLIB_CPACKPROJECTCOMMANDLINE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTCOMMANDLINE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERAPP_H
#include "AssetConverterLib_CAssetConverterApp.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERAPP_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERAPP_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H
#include "AssetStoreConverterHook_CStorePackConnection.h"
#define ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H
#endif /* ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H ? */

#ifndef GUCEF_CORE_CSTANDARDOUTPUTWRITER_H
#include "gucefCORE_CStandardOutputWriter.h"
#define GUCEF_CORE_CSTANDARDOUTPUTWRITER_H
#endif /* GUCEF_CORE_CSTANDARDOUTPUTWRITER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A config file: the given file, the default name in the given folder, in the working folder or next to the program */
GUCEF::CORE::CString
LookForConfigFile( const GUCEF::CORE::CString& given, const GUCEF::CORE::CString& defaultName )
{GUCEF_TRACE;

    if ( !given.IsNULLOrEmpty() )
    {
        const GUCEF::CORE::CString path = GUCEF::CORE::RelativePath( given );
        if ( GUCEF::CORE::FileExists( path ) )
            return path;
        const GUCEF::CORE::CString inFolder = GUCEF::CORE::CombinePath( path, defaultName );
        if ( GUCEF::CORE::FileExists( inFolder ) )
            return inFolder;
        return GUCEF::CORE::CString::Empty;
    }
    const char* const folders[] = { "$CURWORKDIR$", "$MODULEDIR$" };
    for ( size_t i=0; i<sizeof( folders ) / sizeof( folders[ 0 ] ); ++i )
    {
        const GUCEF::CORE::CString path = GUCEF::CORE::RelativePath( GUCEF::CORE::CombinePath( folders[ i ], defaultName ) );
        if ( GUCEF::CORE::FileExists( path ) )
            return path;
    }
    return GUCEF::CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** Loads the plugins of the bootstrap file and the settings file */
bool
LoadConfiguration( const GUCEF::CORE::CString& bootstrapFile, const GUCEF::CORE::CString& configFile )
{GUCEF_TRACE;

    #ifdef GUCEF_DEBUG_MODE
    const GUCEF::CORE::CString bootstrapName = GUCEF::ASSETCONVERTER::CAssetConverterApp::AppName + "_bootstrap_d.ini";
    #else
    const GUCEF::CORE::CString bootstrapName = GUCEF::ASSETCONVERTER::CAssetConverterApp::AppName + "_bootstrap.ini";
    #endif
    GUCEF::CORE::CConfigStore& configStore = GUCEF::CORE::CCoreGlobal::Instance()->GetConfigStore();
    const GUCEF::CORE::CString bootstrapPath = LookForConfigFile( bootstrapFile, bootstrapName );
    const GUCEF::CORE::CString configPath = configFile.IsNULLOrEmpty() ? GUCEF::CORE::CString::Empty : LookForConfigFile( configFile, GUCEF::ASSETCONVERTER::CAssetConverterApp::AppName + ".json" );
    if ( !bootstrapPath.IsNULLOrEmpty() )
        configStore.SetBootstrapConfigFile( bootstrapPath );
    else
        GUCEF_WARNING_LOG( GUCEF::CORE::LOGLEVEL_IMPORTANT, GUCEF::ASSETCONVERTER::CAssetConverterApp::AppName << ": There is no " << bootstrapName << ", no plugins are loaded" );
    if ( !configPath.IsNULLOrEmpty() )
        configStore.SetConfigFile( configPath );
    if ( configStore.LoadConfig() )
        return true;
    GUCEF_CONSOLE_LOG( GUCEF::CORE::LOGLEVEL_IMPORTANT, "The config of the converter could not be loaded (" << bootstrapPath << ", " << configPath << ")" );
    return false;
}

/*-------------------------------------------------------------------------*/

/** What a verb gives, whole and alone: standard output is not used for anything else */
void
WriteOutput( const GUCEF::CORE::CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
        return;
    fwrite( text.C_String(), 1, text.ByteSize() > 0 ? text.ByteSize() - 1 : 0, stdout );
    if ( !text.EndsWith( "\n" ) )
        fwrite( "\n", 1, 1, stdout );
    fflush( stdout );
}

/*-------------------------------------------------------------------------*/

/** The verbs of the pack projects. The log goes to standard error */
GUCEF::Int32
RunPackCommand( int argc, char** argv )
{GUCEF_TRACE;

    using namespace GUCEF;

    CORE::CStandardOutputWriter::ClaimExclusive();
    CORE::CPlatformNativeConsoleLogger console;
    CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );
    CORE::CStandardOutputWriter::ReleaseClaim();

    ASSETCONVERTER::CPackProjectCommandLine command;
    CORE::CString reason;
    CORE::CString output;
    Int32 exitCode = ASSETCONVERTER::CPackProjectCommandLine::ExitUsage;
    CORE::CFileAccess logAccess;
    CORE::CStdLogger logger;
    bool hasFileLogger = false;
    if ( !command.Parse( argc, argv, reason ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, reason << "\n" << ASSETCONVERTER::CPackProjectCommandLine::GetUsage() );
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushBootstrapLogEntriesToLogs();
        WriteOutput( ASSETCONVERTER::CPackProjectCommandLine::MakeRefusal( argc, argv, reason, exitCode ) );
    }
    else
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().SetMinLogLevel( command.GetMinimalLogLevel() );
        if ( !command.GetLogFile().IsNULLOrEmpty() )
        {
            if ( logAccess.Open( CORE::RelativePath( command.GetLogFile() ), "w" ) )
            {
                logger.SetOutput( logAccess );
                CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );
                hasFileLogger = true;
            }
        }
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushBootstrapLogEntriesToLogs();
        if ( !command.GetStore().IsNULLOrEmpty() )
            ASSETSTORE::CAssetStoreGlobal::Instance();
        if ( !LoadConfiguration( command.GetBootstrapFile(), command.GetConfigFile() ) )
            exitCode = ASSETCONVERTER::CPackProjectCommandLine::ExitUnreadable;
        else
        {
            CORE::CCoreGlobal::Instance()->GetApplication().main( argc, argv, false );
            ASSETSTORECONVERTER::CStorePackConnection store;
            if ( !command.GetStore().IsNULLOrEmpty() && !store.Open( command.GetStore(), command.GetStoreSettingsFile(), reason ) )
            {
                GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, reason );
                exitCode = ASSETCONVERTER::CPackProjectCommandLine::ExitUnreadable;
                WriteOutput( ASSETCONVERTER::CPackProjectCommandLine::MakeRefusal( argc, argv, reason, exitCode ) );
            }
            else
            {
                command.SetStoreSource( command.GetStore().IsNULLOrEmpty() ? GUCEF_NULL : &store );
                exitCode = command.RunWithPulses( output );
                WriteOutput( output );
            }
            store.Close();
            CORE::CCoreGlobal::Instance()->GetApplication().Stop();
        }
    }
    if ( hasFileLogger )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( &logger );
        logAccess.Close();
    }
    CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( console.GetLogger() );
    return exitCode;
}

}

/*-------------------------------------------------------------------------*/

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    // the systems whose plugins the bootstrap config loads
    GUCEF::CORE::CCoreGlobal::Instance();
    GUCEF::VFS::CVfsGlobal::Instance();
    GUCEF::IMAGE::CImageGlobal::Instance();
    GUCEF::AUDIO::CAudioGlobal::Instance();
    GUCEF::ASSETCONVERTER::CAssetConverterGlobal::Instance();

    if ( GUCEF::ASSETCONVERTER::CPackProjectCommandLine::IsPackCommandLine( argc, argv ) )
        return RunPackCommand( argc, argv );

    // the console, as the GUCEF_CONSOLE_LOGGER environment variable allows
    GUCEF::CORE::CPlatformNativeConsoleLogger console;
    GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

    GUCEF::Int32 exitCode = GUCEF::ASSETCONVERTER::CAssetConverterApp::ExitUsage;
    {
        GUCEF::ASSETCONVERTER::CAssetConverterApp converter( argc, argv );
        if ( !converter.ParseCommandLine() )
        {
            GUCEF::ASSETCONVERTER::CAssetConverterApp::LogUsage();
            GUCEF_CONSOLE_LOG( GUCEF::CORE::LOGLEVEL_IMPORTANT, GUCEF::ASSETCONVERTER::CPackProjectCommandLine::GetUsage() );
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().FlushBootstrapLogEntriesToLogs();
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( console.GetLogger() );
            return exitCode;
        }

        // the plugins and the settings
        if ( !LoadConfiguration( converter.GetBootstrapConfigFile(), converter.GetConfigFile() ) )
        {
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( console.GetLogger() );
            return GUCEF::ASSETCONVERTER::CAssetConverterApp::ExitConfig;
        }

        // the log file of the run
        GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().SetMinLogLevel( converter.GetMinimalLogLevel() );
        GUCEF::CORE::CFileAccess* logAccess = GUCEF_NULL;
        GUCEF::CORE::CStdLogger* logger = GUCEF_NULL;
        if ( !converter.GetLogFile().IsNULLOrEmpty() )
        {
            logAccess = new GUCEF::CORE::CFileAccess( GUCEF::CORE::RelativePath( converter.GetLogFile() ), "w" );
            logger = new GUCEF::CORE::CStdLogger( *logAccess );
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( logger );
        }
        GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().FlushBootstrapLogEntriesToLogs();

        // the application runs while the pipeline does: its tasks are on the threads of the pool, this thread waits for them
        GUCEF::CORE::CCoreGlobal::Instance()->GetApplication().main( argc, argv, false );
        exitCode = converter.Run();
        converter.Unmount();
        GUCEF::CORE::CCoreGlobal::Instance()->GetApplication().Stop();

        if ( GUCEF_NULL != logger )
        {
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( logger );
            delete logger;
            delete logAccess;
        }
    }
    GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( console.GetLogger() );
    return exitCode;
}
GUCEF_OSMAIN_END
