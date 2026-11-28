/*
 *  PatchSetGenerator: command line publisher of gucefPATCHER releases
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEBLOBIO_H
#include "gucefPATCHER_CReleaseBlobIO.h"
#define GUCEF_PATCHER_CRELEASEBLOBIO_H
#endif /* GUCEF_PATCHER_CRELEASEBLOBIO_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHER_H
#include "gucefPATCHER_CReleasePublisher.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHER_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#include "gucefPATCHER_CReleaseSigningKey.h"
#define GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#endif /* GUCEF_PATCHER_CRELEASESIGNINGKEY_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#include "PatchSetGenerator_CPatchSetGeneratorApp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHSETGENERATOR {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CPatchSetGeneratorApp::AppName = "PatchSetGenerator";

namespace {

/** The options that stand alone; every other option takes the argument after it as its value */
const char* const FlagOptions[] = { "--deep", "--dry-run", "--help", "-h", "--case-sensitive" };

/** The options that take a value */
const char* const ValueOptions[] =
{
    "--private-key", "--public-key", "--public-key-hex", "--source", "--repository", "--product", "--channel",
    "--sequence", "--version", "--created-utc", "--expires-utc", "--platform", "--min-engine-version", "--include",
    "--exclude", "--settings", "--zlib-below", "--tree-from", "--threads", "--chunk", "--files-in-flight", "--keep",
    "--min-age", "--bootstrap", "--log", "--log-level"
};

const char* const Commands[] = { "keygen", "publish", "verify-repo", "prune", "show" };

/*-------------------------------------------------------------------------*/

bool
IsOneOf( const CORE::CString& text, const char* const* list, size_t count )
{GUCEF_TRACE;

    for ( size_t i=0; i<count; ++i )
        if ( text == list[ i ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** Loads a plugin from the directory of the tool, the build of the tool first */
bool
LoadPlugin( const CORE::CString& pluginName )
{GUCEF_TRACE;

    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString first = "$MODULEDIR$/" + pluginName + "_d";
    const CORE::CString second = "$MODULEDIR$/" + pluginName;
    #else
    const CORE::CString first = "$MODULEDIR$/" + pluginName;
    const CORE::CString second = "$MODULEDIR$/" + pluginName + "_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    return pluginControl.AddPluginFromDir( first, "bootstrap", true ) || pluginControl.AddPluginFromDir( second, "bootstrap", true );
}

/*-------------------------------------------------------------------------*/

bool
IsDocumentCodecThere( const CORE::CString& codecName )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) && !codec.IsNULL();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPatchSetGeneratorApp::CPatchSetGeneratorApp( const CORE::CString::StringVector& arguments )
    : m_arguments( arguments )
    , m_command()
    , m_options()
    , m_mounts()
    , m_mountCounter( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatchSetGeneratorApp::~CPatchSetGeneratorApp()
{GUCEF_TRACE;

    Unmount();
}

/*-------------------------------------------------------------------------*/

void
CPatchSetGeneratorApp::LogUsage( void )
{GUCEF_TRACE;

    GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " publishes signed releases into a gucefPATCHER repository\n"
        "\n"
        "  " << AppName << " keygen --private-key <file> [--public-key <file>]\n"
        "  " << AppName << " publish --source <dir> --repository <dir> --product <id> --channel <id> --private-key <file>\n"
        "        [--sequence <n>] [--version <text>] [--created-utc <ms>] [--expires-utc <ms>] [--platform <os>[/<arch>]]...\n"
        "        [--min-engine-version <text>] [--include <glob>]... [--exclude <glob>]... [--case-sensitive]\n"
        "        [--settings <file.json>] [--zlib-below <bytes>] [--tree-from <bytes>] [--threads <n>] [--chunk <bytes>]\n"
        "        [--files-in-flight <n>]\n"
        "  " << AppName << " verify-repo --repository <dir> (--public-key <file> | --public-key-hex <hex>)... [--deep]\n"
        "  " << AppName << " prune --repository <dir> --keep <n> [--dry-run] [--min-age <seconds>]\n"
        "  " << AppName << " show --repository <dir>\n"
        "\n"
        "  Every command: [--bootstrap <ini>] [--log <file>] [--log-level <n>] [--help]\n"
        "  Exit codes: 0 done, 1 failed, 2 not a valid command line. See README.md beside the tool." );
}

/*-------------------------------------------------------------------------*/

bool
CPatchSetGeneratorApp::ParseCommandLine( void )
{GUCEF_TRACE;

    const size_t flagCount = sizeof( FlagOptions ) / sizeof( FlagOptions[ 0 ] );
    const size_t valueCount = sizeof( ValueOptions ) / sizeof( ValueOptions[ 0 ] );
    for ( size_t i=0; i<m_arguments.size(); ++i )
    {
        const CORE::CString& argument = m_arguments[ i ];
        if ( IsOneOf( argument, FlagOptions, flagCount ) )
        {
            m_options[ argument == "-h" ? CORE::CString( "--help" ) : argument ].push_back( "true" );
        }
        else
        if ( IsOneOf( argument, ValueOptions, valueCount ) )
        {
            if ( i + 1 >= m_arguments.size() )
            {
                GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": the option " << argument << " needs a value" );
                return false;
            }
            m_options[ argument ].push_back( m_arguments[ ++i ] );
        }
        else
        if ( m_command.IsNULLOrEmpty() && IsOneOf( argument, Commands, sizeof( Commands ) / sizeof( Commands[ 0 ] ) ) )
        {
            m_command = argument;
        }
        else
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": unknown command or option: " << argument );
            return false;
        }
    }
    if ( m_command.IsNULLOrEmpty() && !IsHelpRequested() )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": no command is given" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatchSetGeneratorApp::IsHelpRequested( void ) const
{GUCEF_TRACE;

    return HasOption( "--help" );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPatchSetGeneratorApp::GetBootstrapConfigFile( void ) const
{GUCEF_TRACE;

    const CORE::CString::StringVector& values = GetOptions( "--bootstrap" );
    return values.empty() ? CORE::CString::Empty : values.back();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPatchSetGeneratorApp::GetLogFile( void ) const
{GUCEF_TRACE;

    const CORE::CString::StringVector& values = GetOptions( "--log" );
    return values.empty() ? CORE::CString::Empty : values.back();
}

/*-------------------------------------------------------------------------*/

Int32
CPatchSetGeneratorApp::GetMinimalLogLevel( void ) const
{GUCEF_TRACE;

    return HasOption( "--log-level" ) ? CORE::StringToInt32( GetOption( "--log-level" ), CORE::LOGLEVEL_NORMAL ) : CORE::LOGLEVEL_NORMAL;
}

/*-------------------------------------------------------------------------*/

bool
CPatchSetGeneratorApp::HasOption( const CORE::CString& name ) const
{GUCEF_TRACE;

    return m_options.find( name ) != m_options.end();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPatchSetGeneratorApp::GetOption( const CORE::CString& name ) const
{GUCEF_TRACE;

    const CORE::CString::StringVector& values = GetOptions( name );
    return values.empty() ? CORE::CString::Empty : values.back();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CPatchSetGeneratorApp::GetOptions( const CORE::CString& name ) const
{GUCEF_TRACE;

    static const CORE::CString::StringVector none;
    TOptionMap::const_iterator i = m_options.find( name );
    return i == m_options.end() ? none : (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CPatchSetGeneratorApp::GetUInt64Option( const CORE::CString& name, UInt64 defaultValue, UInt64& value ) const
{GUCEF_TRACE;

    value = defaultValue;
    if ( !HasOption( name ) )
        return true;
    if ( !PATCHER::CReleaseDocumentRules::ParseDecimalUInt64( GetOption( name ), value ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": the value of " << name << " is not a number: " << GetOption( name ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatchSetGeneratorApp::RequireOptions( const char* const* names, UInt32 count ) const
{GUCEF_TRACE;

    bool ok = true;
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( !HasOption( names[ i ] ) || GetOption( names[ i ] ).IsNULLOrEmpty() )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " " << m_command << ": the option " << names[ i ] << " is needed" );
            ok = false;
        }
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPatchSetGeneratorApp::MakeAbsolute( const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CString resolved = CORE::RelativePath( path );
    if ( CORE::IsAbsolutePath( resolved ) )
        return resolved;
    return CORE::CombinePath( CORE::CurrentWorkingDir(), resolved );
}

/*-------------------------------------------------------------------------*/

bool
CPatchSetGeneratorApp::MountDirectory( const CORE::CString& directory, bool writeable, bool create, CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString absolute = MakeAbsolute( directory );
    if ( create && !CORE::DirExists( absolute ) )
        CORE::CreateDirs( absolute );
    if ( !CORE::DirExists( absolute ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": the directory \"" << absolute << "\" is not there" );
        return false;
    }
    const CORE::CString name = "patchsetgenerator" + CORE::ToString( ++m_mountCounter );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.AddRoot( absolute, name, writeable, false, name ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": the directory \"" << absolute << "\" cannot be mounted in the VFS" );
        return false;
    }
    m_mounts.push_back( name );
    vfsPath = name;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatchSetGeneratorApp::MountFileDirectory( const CORE::CString& file, bool writeable, CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString absolute = MakeAbsolute( file );
    CORE::CString directoryVfsPath;
    if ( !MountDirectory( CORE::StripFilename( absolute ), writeable, writeable, directoryVfsPath ) )
        return false;
    vfsPath = PATCHER::CReleaseRepository::JoinVfsPath( directoryVfsPath, CORE::ExtractFilename( absolute ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPatchSetGeneratorApp::Unmount( void )
{GUCEF_TRACE;

    if ( m_mounts.empty() )
        return;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( size_t i=0; i<m_mounts.size(); ++i )
        vfs.UnmountArchiveByName( m_mounts[ i ] );
    m_mounts.clear();
}

/*-------------------------------------------------------------------------*/

void
CPatchSetGeneratorApp::EnsurePlugins( void )
{GUCEF_TRACE;

    if ( !IsDocumentCodecThere( PATCHER::CReleasePublisherSettings::DefaultDocumentCodec ) && !LoadPlugin( "dstorepluginJSONPARSER" ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": dstorepluginJSONPARSER is not there: manifests cannot be read or written" );
    if ( !DRN::CDRNCrypto::IsSignatureAvailable() && !LoadPlugin( "codecspluginMONOCYPHER" ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": codecspluginMONOCYPHER is not there: nothing can be signed or verified" );
    if ( !PATCHER::CReleaseBlobIO::IsZlibAvailable() && !LoadPlugin( "codecspluginZLIB" ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": codecspluginZLIB is not there: blobs are stored as identity" );
}

/*-------------------------------------------------------------------------*/

bool
CPatchSetGeneratorApp::LoadTrustedKeys( PATCHER::CTrustedKeySet& keys )
{GUCEF_TRACE;

    const CORE::CString::StringVector& files = GetOptions( "--public-key" );
    for ( size_t i=0; i<files.size(); ++i )
    {
        CORE::CString vfsPath;
        CORE::CString error;
        if ( !MountFileDirectory( files[ i ], false, vfsPath ) ||
             !PATCHER::CReleaseSigningKey::ReadPublicKeyFile( VFS::CVfsGlobal::Instance()->GetVfs(), vfsPath, keys, error ) )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": " << ( error.IsNULLOrEmpty() ? "the public key file " + files[ i ] + " cannot be read" : error ) );
            return false;
        }
    }
    const CORE::CString::StringVector& hexKeys = GetOptions( "--public-key-hex" );
    for ( size_t i=0; i<hexKeys.size(); ++i )
    {
        if ( !keys.AddKey( hexKeys[ i ] ) )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": the public key " << hexKeys[ i ] << " is not 64 hex digits" );
            return false;
        }
    }
    if ( 0 == keys.GetKeyCount() )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " " << m_command << ": at least one --public-key or --public-key-hex is needed" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CPatchSetGeneratorApp::Run( void )
{GUCEF_TRACE;

    if ( IsHelpRequested() )
    {
        LogUsage();
        return ExitOk;
    }
    if ( m_command == "keygen" )
        return RunKeygen();
    if ( m_command == "publish" )
        return RunPublish();
    if ( m_command == "verify-repo" )
        return RunVerifyRepository();
    if ( m_command == "prune" )
        return RunPrune();
    if ( m_command == "show" )
        return RunShow();
    LogUsage();
    return ExitUsage;
}

/*-------------------------------------------------------------------------*/

Int32
CPatchSetGeneratorApp::RunKeygen( void )
{GUCEF_TRACE;

    static const char* const required[] = { "--private-key" };
    if ( !RequireOptions( required, 1 ) )
        return ExitUsage;

    const CORE::CString privateKeyFile = MakeAbsolute( GetOption( "--private-key" ) );
    const CORE::CString publicKeyFile = HasOption( "--public-key" ) ? MakeAbsolute( GetOption( "--public-key" ) ) : privateKeyFile + ".pub";
    if ( CORE::FileExists( privateKeyFile ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " keygen: \"" << privateKeyFile << "\" is there already: a key is never overwritten" );
        return ExitFailure;
    }

    CORE::CString privateSeedHex;
    CORE::CString publicKeyHex;
    if ( !PATCHER::CReleasePublisher::GenerateKeyPair( privateSeedHex, publicKeyHex ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " keygen: no key could be made: is codecspluginMONOCYPHER there?" );
        return ExitFailure;
    }
    CORE::CString error;
    const bool written = PATCHER::CReleaseSigningKey::WritePrivateKeyFile( privateKeyFile, privateSeedHex, error );
    CORE::SecureWipeString( privateSeedHex );
    if ( !written )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " keygen: " << error );
        return ExitFailure;
    }
    CORE::CString publicVfsPath;
    if ( !MountFileDirectory( publicKeyFile, true, publicVfsPath ) ||
         !PATCHER::CReleaseSigningKey::WritePublicKeyFile( VFS::CVfsGlobal::Instance()->GetVfs(), publicVfsPath, publicKeyHex, error ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " keygen: the public key file \"" << publicKeyFile << "\" cannot be written: " << error );
        return ExitFailure;
    }
    CORE::CString keyId;
    PATCHER::CTrustedKeySet::ComputeKeyId( publicKeyHex, keyId );
    GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " keygen: private key " << privateKeyFile << " (owner only), public key " << publicKeyFile
        << "\n  key id " << keyId << "\n  public key " << publicKeyHex );
    return ExitOk;
}

/*-------------------------------------------------------------------------*/

Int32
CPatchSetGeneratorApp::RunPublish( void )
{GUCEF_TRACE;

    static const char* const required[] = { "--source", "--repository", "--private-key" };
    if ( !RequireOptions( required, 3 ) )
        return ExitUsage;

    PATCHER::CReleasePublisherSettings settings;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( HasOption( "--settings" ) )
    {
        CORE::CString settingsVfsPath;
        CORE::CDataNode settingsNode;
        CORE::CDataNodeSerializableSettings serializerSettings;
        if ( !MountFileDirectory( GetOption( "--settings" ), false, settingsVfsPath ) ||
             !vfs.LoadFile( settingsNode, settingsVfsPath, PATCHER::CReleasePublisherSettings::DefaultDocumentCodec ) ||
             !settings.Deserialize( settingsNode, serializerSettings ) )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " publish: the settings file \"" << GetOption( "--settings" ) << "\" cannot be read" );
            return ExitUsage;
        }
    }

    // the command line goes over the settings file
    if ( HasOption( "--product" ) )
        settings.product = GetOption( "--product" );
    if ( HasOption( "--channel" ) )
        settings.channel = GetOption( "--channel" );
    if ( HasOption( "--version" ) )
        settings.version = GetOption( "--version" );
    if ( HasOption( "--min-engine-version" ) )
        settings.minimumEngineVersion = GetOption( "--min-engine-version" );
    if ( HasOption( "--include" ) )
        settings.includes = GetOptions( "--include" );
    if ( HasOption( "--exclude" ) )
        settings.excludes = GetOptions( "--exclude" );
    if ( HasOption( "--case-sensitive" ) )
        settings.caseSensitiveRules = true;
    if ( HasOption( "--platform" ) )
    {
        settings.platforms.clear();
        const CORE::CString::StringVector& platforms = GetOptions( "--platform" );
        for ( size_t i=0; i<platforms.size(); ++i )
        {
            Int32 slash = platforms[ i ].HasChar( '/', true );
            if ( slash < 0 )
                settings.platforms.push_back( PATCHER::CReleaseManifest::SPlatform( platforms[ i ], CORE::CString::Empty ) );
            else
                settings.platforms.push_back( PATCHER::CReleaseManifest::SPlatform( platforms[ i ].SubstrToIndex( (UInt32) slash, true ), platforms[ i ].CutChars( (UInt32) slash + 1, true ) ) );
        }
    }
    UInt64 number = 0;
    if ( !GetUInt64Option( "--sequence", settings.sequence, settings.sequence )                       ||
         !GetUInt64Option( "--created-utc", settings.createdUtc, settings.createdUtc )                ||
         !GetUInt64Option( "--expires-utc", settings.expiresUtc, settings.expiresUtc )                ||
         !GetUInt64Option( "--zlib-below", settings.zlibBelowBytes, settings.zlibBelowBytes )         ||
         !GetUInt64Option( "--tree-from", settings.treeSidecarFromBytes, settings.treeSidecarFromBytes ) )
        return ExitUsage;
    if ( !GetUInt64Option( "--threads", settings.cpuThreads, number ) || number > 1024 )
        return ExitUsage;
    settings.cpuThreads = (UInt32) number;
    if ( !GetUInt64Option( "--chunk", settings.readChunkBytes, number ) || number > GUCEF_UINT32MAX )
        return ExitUsage;
    settings.readChunkBytes = (UInt32) number;
    if ( !GetUInt64Option( "--files-in-flight", settings.maxFilesInFlight, number ) || number > 65536 )
        return ExitUsage;
    settings.maxFilesInFlight = (UInt32) number;

    if ( !MountDirectory( GetOption( "--source" ), false, false, settings.sourcePath ) ||
         !MountDirectory( GetOption( "--repository" ), true, true, settings.repositoryPath ) )
        return ExitFailure;
    CORE::CString problem;
    if ( !settings.IsValid( problem ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " publish: " << problem );
        return ExitUsage;
    }

    UInt8 seed[ PATCHER::CSignedDocument::PrivateKeySeedSize ];
    CORE::CString publicKeyHex;
    CORE::CString error;
    if ( !PATCHER::CReleaseSigningKey::ReadPrivateKeyFile( MakeAbsolute( GetOption( "--private-key" ) ), seed, publicKeyHex, error ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " publish: " << error );
        return ExitFailure;
    }

    PATCHER::CReleasePublisher publisher( vfs );
    PATCHER::CReleasePublishResult result;
    const bool published = publisher.Publish( settings, seed, result );
    CORE::SecureWipe( seed, sizeof( seed ) );

    for ( size_t i=0; i<result.warnings.size(); ++i )
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " publish: warning: " << result.warnings[ i ] );
    if ( !published )
    {
        for ( size_t i=0; i<result.errors.size(); ++i )
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " publish: error: " << result.errors[ i ] );
        return ExitFailure;
    }
    GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " publish: " << settings.product << "/" << settings.channel << " sequence " << result.sequence
        << " (was " << result.previousSequence << "), manifest " << result.manifestName << "\n  "
        << result.counters.filesTotal << " files, " << result.counters.bytesTotal << " bytes; "
        << result.counters.blobsWritten << " new blobs of " << result.counters.blobBytesWritten << " bytes, "
        << result.counters.blobsReused << " reused, " << result.counters.treesWritten << " leaf hash files" );
    return ExitOk;
}

/*-------------------------------------------------------------------------*/

Int32
CPatchSetGeneratorApp::RunVerifyRepository( void )
{GUCEF_TRACE;

    static const char* const required[] = { "--repository" };
    if ( !RequireOptions( required, 1 ) )
        return ExitUsage;
    PATCHER::CTrustedKeySet keys;
    if ( !LoadTrustedKeys( keys ) )
        return ExitUsage;
    CORE::CString repositoryVfsPath;
    if ( !MountDirectory( GetOption( "--repository" ), false, false, repositoryVfsPath ) )
        return ExitFailure;

    PATCHER::CRepositoryVerifier::SReport report;
    const bool ok = PATCHER::CReleasePublisher::VerifyRepository( VFS::CVfsGlobal::Instance()->GetVfs(), repositoryVfsPath, keys, HasOption( "--deep" ), report );
    for ( size_t i=0; i<report.issues.size(); ++i )
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " verify-repo: " << PATCHER::CRepositoryVerifier::IssueKindToString( report.issues[ i ].kind )
            << ": " << report.issues[ i ].path << ": " << report.issues[ i ].detail );
    GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " verify-repo: " << ( ok ? "ok" : "FAILED" ) << ": " << report.products << " products, "
        << report.pointersChecked << " pointers, " << report.manifestsChecked << " manifests, " << report.blobsChecked << " blobs"
        << ( HasOption( "--deep" ) ? " hashed" : "" ) << ", " << report.issues.size() << " issues"
        << ( report.temporaryFiles > 0 ? ", " + CORE::ToString( report.temporaryFiles ) + " temporary files" : CORE::CString::Empty ) );
    return ok ? ExitOk : ExitFailure;
}

/*-------------------------------------------------------------------------*/

Int32
CPatchSetGeneratorApp::RunPrune( void )
{GUCEF_TRACE;

    static const char* const required[] = { "--repository", "--keep" };
    if ( !RequireOptions( required, 2 ) )
        return ExitUsage;
    PATCHER::CRepositoryPruner::SSettings settings;
    UInt64 keep = 0;
    if ( !GetUInt64Option( "--keep", 0, keep ) || 0 == keep || keep > GUCEF_UINT32MAX ||
         !GetUInt64Option( "--min-age", settings.minimumAgeInSeconds, settings.minimumAgeInSeconds ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " prune: --keep must be a number of at least 1" );
        return ExitUsage;
    }
    settings.keepReleasesPerChannel = (UInt32) keep;
    settings.dryRun = HasOption( "--dry-run" );
    CORE::CString repositoryVfsPath;
    if ( !MountDirectory( GetOption( "--repository" ), !settings.dryRun, false, repositoryVfsPath ) )
        return ExitFailure;

    PATCHER::CRepositoryPruner::SReport report;
    const bool ok = PATCHER::CReleasePublisher::PruneRepository( VFS::CVfsGlobal::Instance()->GetVfs(), repositoryVfsPath, settings, report );
    const char* verb = settings.dryRun ? "would remove" : "removed";
    for ( size_t i=0; i<report.removedManifests.size(); ++i )
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " prune: " << verb << " " << report.removedManifests[ i ] );
    for ( size_t i=0; i<report.removedFiles.size(); ++i )
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " prune: " << verb << " " << report.removedFiles[ i ] );
    for ( size_t i=0; i<report.warnings.size(); ++i )
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " prune: warning: " << report.warnings[ i ] );
    for ( size_t i=0; i<report.errors.size(); ++i )
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " prune: error: " << report.errors[ i ] );
    GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " prune: " << ( ok ? "done" : "FAILED" ) << ( settings.dryRun ? " (dry run)" : "" ) << ": "
        << report.removedManifests.size() << " manifests, " << report.removedFiles.size() << " other files, " << report.bytesFreed << " bytes; kept "
        << report.keptManifests << " manifests, " << report.keptBlobs << " blob files; " << report.tooYoung << " too young to go" );
    return ok ? ExitOk : ExitFailure;
}

/*-------------------------------------------------------------------------*/

Int32
CPatchSetGeneratorApp::RunShow( void )
{GUCEF_TRACE;

    static const char* const required[] = { "--repository" };
    if ( !RequireOptions( required, 1 ) )
        return ExitUsage;
    CORE::CString repositoryVfsPath;
    if ( !MountDirectory( GetOption( "--repository" ), false, false, repositoryVfsPath ) )
        return ExitFailure;
    const PATCHER::CReleaseRepository repository( VFS::CVfsGlobal::Instance()->GetVfs(), repositoryVfsPath );
    const CORE::CString codec = PATCHER::CReleasePublisherSettings::DefaultDocumentCodec;

    CORE::CString::StringVector products;
    if ( !repository.ListProducts( products ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " show: the repository cannot be listed" );
        return ExitFailure;
    }
    GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << " show: " << GetOption( "--repository" ) << ": " << products.size()
        << " products (as the files say: run verify-repo to check the signatures)" );
    for ( size_t p=0; p<products.size(); ++p )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, "product " << products[ p ] );
        CORE::CString::StringVector channels;
        repository.ListChannels( products[ p ], channels );
        for ( size_t c=0; c<channels.size(); ++c )
        {
            CORE::CString pointerPath;
            CORE::CString error;
            CORE::CDynamicBuffer bytes;
            PATCHER::CChannelPointer pointer;
            PATCHER::CRepositoryLayout::GetPointerPath( products[ p ], channels[ c ], pointerPath );
            if ( repository.ReadDocument( pointerPath, bytes, error ) && PATCHER::CReleaseRepository::DocumentFromBytes( bytes, codec, pointer ) )
            {
                GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, "  channel " << channels[ c ] << ": sequence " << pointer.sequence << ", " << pointer.manifestName );
            }
            else
            {
                GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, "  channel " << channels[ c ] << ": the pointer cannot be read" );
            }
        }
        CORE::CString::StringVector manifestNames;
        repository.ListManifestNames( products[ p ], manifestNames );
        for ( size_t m=0; m<manifestNames.size(); ++m )
        {
            CORE::CString manifestPath;
            CORE::CString error;
            CORE::CDynamicBuffer bytes;
            PATCHER::CReleaseManifest manifest;
            PATCHER::CRepositoryLayout::GetManifestPath( products[ p ], manifestNames[ m ], manifestPath );
            if ( repository.ReadDocument( manifestPath, bytes, error ) && PATCHER::CReleaseRepository::DocumentFromBytes( bytes, codec, manifest ) )
            {
                GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, "  release " << manifest.channel << " sequence " << manifest.sequence << " version \"" << manifest.version
                    << "\": " << manifest.GetFileCount() << " files, " << manifest.GetTotalSize() << " bytes, " << manifest.components.size()
                    << " components, created " << manifest.createdUtc << " ms UTC, " << manifestNames[ m ] );
            }
            else
            {
                GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, "  release " << manifestNames[ m ] << ": the manifest cannot be read" );
            }
        }
    }
    return ExitOk;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHSETGENERATOR */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
