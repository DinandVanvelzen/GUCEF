/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#include <algorithm>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#include "gucefPRODMAN_CSelfUpdateHelper.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CSelfUpdateHelper::HelperDirName = ".patch/helper";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

VFS::CVFS&
Vfs( void )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs();
}

/*-------------------------------------------------------------------------*/

/** The path without a trailing separator, with '/' as the separator */
CORE::CString
Slashed( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString result = path.ReplaceChar( '\\', '/' );
    while ( result.Length() > 1 && result.HasChar( '/', false ) == (Int32) ( result.Length() - 1 ) )
        result = result.SubstrFromRange( 0, result.Length() - 1 );
    return result;
}

}

/*-------------------------------------------------------------------------*/

CSelfUpdateHelper::SSettings::SSettings( void )
    : executablePath()
    , arguments()
    , launchCommand()
    , launchOptions()
    , unitNamePrefix( "gup-self-update" )
    , copyToHelperDirectory( true )
    , launchTimeoutMs( 30000 )
    , keepCopies( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSelfUpdateHelper::CSelfUpdateHelper( void )
    : ISelfUpdateLauncher()
    , m_settings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSelfUpdateHelper::CSelfUpdateHelper( const SSettings& settings )
    : ISelfUpdateLauncher()
    , m_settings( settings )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSelfUpdateHelper::~CSelfUpdateHelper()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSelfUpdateHelper::SetSettings( const SSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
}

/*-------------------------------------------------------------------------*/

const CSelfUpdateHelper::SSettings&
CSelfUpdateHelper::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSelfUpdateHelper::GetOwnExecutablePath( void )
{GUCEF_TRACE;

    CORE::CString path;
    if ( !CORE::GetExeImagePathForProcessId( CORE::GetOwnProcessId(), path ) )
        return CORE::CString::Empty;

    // an executable that was replaced while it runs is reported with this suffix: the file is gone, the path is not
    const CORE::CString deleted = " (deleted)";
    if ( path.Length() > deleted.Length() && path.SubstrFromRange( path.Length() - deleted.Length(), path.Length() ) == deleted )
        path = path.SubstrFromRange( 0, path.Length() - deleted.Length() );
    return path;
}

/*-------------------------------------------------------------------------*/

void
CSelfUpdateHelper::PruneHelperCopies( const CORE::CString& installRoot, UInt32 keep )
{GUCEF_TRACE;

    VFS::CVFS& vfs = Vfs();
    const CORE::CString directory = PATCHER::CReleaseRepository::JoinVfsPath( PATCHER::CReleaseRepository::NormaliseVfsPath( installRoot ), HelperDirName );
    if ( !vfs.DirExists( directory ) )
        return;
    VFS::CVFS::TStringVector entries;
    vfs.GetDirList( entries, directory, false, false, CORE::CString::Empty );
    GUCEF::vector< CORE::CString > names;
    for ( VFS::CVFS::TStringVector::const_iterator i = entries.begin(); i != entries.end(); ++i )
        names.push_back( Slashed( (*i) ) );
    std::sort( names.begin(), names.end() );
    UInt32 kept = 0;
    for ( GUCEF::vector< CORE::CString >::const_reverse_iterator n = names.rbegin(); n != names.rend(); ++n )
    {
        if ( kept < keep )
        {
            ++kept;
            continue;
        }
        if ( !vfs.DeleteDir( PATCHER::CReleaseRepository::JoinVfsPath( directory, (*n) ), true ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "SelfUpdateHelper: The helper copy \"" << (*n) << "\" of \"" << installRoot << "\" cannot be removed" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSelfUpdateHelper::StageHelper( const CUpdateTargetSettings& target, CORE::CString& helperExecutable, CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    helperExecutable = m_settings.executablePath.IsNULLOrEmpty() ? GetOwnExecutablePath() : m_settings.executablePath;
    if ( helperExecutable.IsNULLOrEmpty() )
    {
        error = "the executable of the update service is not known";
        return false;
    }
    if ( !m_settings.copyToHelperDirectory )
        return true;

    VFS::CVFS& vfs = Vfs();
    const CORE::CString root = PATCHER::CReleaseRepository::NormaliseVfsPath( target.installRoot );

    // where the executable is in the VFS: below the install, or not at all (then nothing of it is replaced by the update)
    CORE::CString vfsExe;
    if ( !vfs.GetVfsPathForAbsolutePath( helperExecutable, vfsExe ) || vfsExe.IsNULLOrEmpty() )
        return true;
    CORE::CString rootPrefix = Slashed( root );
    while ( rootPrefix.StartsWith( "/" ) )
        rootPrefix = rootPrefix.SubstrFromRange( 1, rootPrefix.Length() );
    CORE::CString exe = Slashed( vfsExe );
    while ( exe.StartsWith( "/" ) )
        exe = exe.SubstrFromRange( 1, exe.Length() );
    if ( exe.Length() <= rootPrefix.Length() + 1 || exe.SubstrFromRange( 0, rootPrefix.Length() + 1 ) != rootPrefix + "/" )
        return true;

    // the first directory below the install holds the tree the executable belongs to
    const CORE::CString relative = exe.SubstrFromRange( rootPrefix.Length() + 1, exe.Length() );
    const Int32 slash = relative.HasChar( '/', true );
    if ( slash <= 0 )
        return true;
    const CORE::CString top = relative.SubstrFromRange( 0, (UInt32) slash );
    const CORE::CString rest = relative.SubstrFromRange( (UInt32) slash + 1, relative.Length() );
    if ( top == ".patch" )
        return true;    // the executable is a helper copy already

    PruneHelperCopies( root, m_settings.keepCopies );

    CORE::CString stamp = CORE::ToString( CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() );
    while ( stamp.Length() < 13 )
        stamp = "0" + stamp;
    const CORE::CString copyRoot = PATCHER::CReleaseRepository::JoinVfsPath( PATCHER::CReleaseRepository::JoinVfsPath( root, HelperDirName ), stamp );
    const CORE::CString sourceRoot = PATCHER::CReleaseRepository::JoinVfsPath( root, top );
    const CORE::CString copyTop = PATCHER::CReleaseRepository::JoinVfsPath( copyRoot, top );

    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, sourceRoot, true, true, CORE::CString::Empty );
    if ( files.empty() )
    {
        error = "the directory \"" + sourceRoot + "\" of the running executable holds no files to copy";
        return false;
    }
    // the listing may give the paths with a leading separator that the given path does not have
    CORE::CString sourcePrefix = Slashed( sourceRoot );
    while ( sourcePrefix.StartsWith( "/" ) )
        sourcePrefix = sourcePrefix.SubstrFromRange( 1, sourcePrefix.Length() );
    const UInt32 prefixLength = sourcePrefix.Length();
    for ( VFS::CVFS::TStringVector::const_iterator i = files.begin(); i != files.end(); ++i )
    {
        const CORE::CString file = Slashed( (*i) );
        CORE::CString listed = file;
        while ( listed.StartsWith( "/" ) )
            listed = listed.SubstrFromRange( 1, listed.Length() );
        const CORE::CString inside = listed.Length() > prefixLength ? listed.SubstrFromRange( prefixLength, listed.Length() ) : CORE::CString::Empty;
        if ( !vfs.CopyFile( file, copyTop + inside, true ) )
        {
            error = "the file \"" + file + "\" cannot be copied to \"" + copyTop + inside + "\"";
            vfs.DeleteDir( copyRoot, true );
            return false;
        }
        // the executable bit makes the copy runnable
        CORE::CResourceMetaData metaData;
        if ( vfs.GetFileMetaData( file, metaData ) && metaData.hasIsExecutable && metaData.isExecutable )
        {
            CORE::CResourceMetaData executable;
            executable.hasIsExecutable = true;
            executable.isExecutable = true;
            vfs.SetFileMetaData( copyTop + inside, executable );
        }
    }

    CORE::CString nativeCopy;
    if ( !vfs.GetActualFilePath( PATCHER::CReleaseRepository::JoinVfsPath( copyTop, rest ), nativeCopy ) || nativeCopy.IsNULLOrEmpty() )
    {
        error = "the helper copy \"" + copyTop + "\" has no path in the file system";
        return false;
    }
    helperExecutable = nativeCopy;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SelfUpdateHelper: The helper runs from the copy \"" << helperExecutable << "\" of " << (UInt32) files.size() << " files" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSelfUpdateHelper::LaunchSelfUpdate( const CUpdateTargetSettings& target, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CString helperExecutable;
    if ( !StageHelper( target, helperExecutable, error ) )
        return false;

    CORE::CProcess process;
    process.SetIsolateFromParent( true );
    CORE::CProcess::TStringVector arguments;
    CORE::CString command;
    if ( m_settings.launchCommand.IsNULLOrEmpty() )
    {
        command = helperExecutable;
    }
    else
    {
        command = m_settings.launchCommand;
        arguments.push_back( "--collect" );
        arguments.push_back( "--quiet" );
        CORE::CString unit = m_settings.unitNamePrefix.IsNULLOrEmpty() ? CORE::CString( "gup-self-update" ) : m_settings.unitNamePrefix;
        arguments.push_back( "--unit=" + unit + "-" + CORE::ToString( CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() ) );
        for ( size_t o=0; o<m_settings.launchOptions.size(); ++o )
            arguments.push_back( m_settings.launchOptions[ o ] );
        arguments.push_back( "--" );
        arguments.push_back( helperExecutable );
    }
    for ( size_t a=0; a<m_settings.arguments.size(); ++a )
        arguments.push_back( m_settings.arguments[ a ] == "{target}" ? target.id : m_settings.arguments[ a ] );

    if ( !process.Launch( command, arguments, CORE::CString::Empty, CORE::CProcess::TStringMap(), true ) )
    {
        error = "the helper cannot be started with \"" + command + "\"";
        return false;
    }
    if ( !m_settings.launchCommand.IsNULLOrEmpty() )
    {
        // the launch command hands the helper to the system and ends: its exit code says whether it did
        Int32 exitCode = -1;
        if ( !process.WaitForExit( m_settings.launchTimeoutMs, exitCode ) )
        {
            error = "the launch command \"" + command + "\" did not end in time";
            return false;
        }
        if ( 0 != exitCode )
        {
            error = "the launch command \"" + command + "\" failed with exit code " + CORE::ToString( exitCode );
            return false;
        }
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SelfUpdateHelper: The helper for the target \"" << target.id << "\" is started: " << helperExecutable );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
