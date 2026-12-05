/*
 *  GucefArchiver: Tool to manipulate archives
 *
 *  Copyright (C) 1998 - 2024.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#include "gucefGUPPACK_CGupPackGlobal.h"
#define GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKGLOBAL_H ? */

#include "GucefArchiver.h"

#ifndef GUCEF_CORE_GUCEF_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_GUCEF_ESSENTIALS_H
#endif /* GUCEF_CORE_GUCEF_ESSENTIALS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

GucefArchiver::GucefArchiver( void )
    : CORE::CObservingNotifier()
    , m_workStartTrigger()
    , m_console( GUCEF_NULL )
    , m_params()
    , m_exitCode( 0 )
{GUCEF_TRACE;

    RegisterEventHandlers();
}

/*-------------------------------------------------------------------------*/

GucefArchiver::~GucefArchiver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
GucefArchiver::OnWorkStartTrigger( CORE::CNotifier* notifier    ,
                                   const CORE::CEvent& eventId  ,
                                   CORE::CICloneable* eventData )
{GUCEF_TRACE;

    PerformWork();
}

/*-------------------------------------------------------------------------*/

void 
GucefArchiver::RegisterEventHandlers( void )
{GUCEF_TRACE;

    // Get access to the systems this application depends on
    CORE::CGUCEFApplication& app = CORE::CCoreGlobal::Instance()->GetApplication();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    // Set our trigger criterea for starting work
    // depending on the application needs you want different systems to be ready and initialized before starting work
    m_workStartTrigger.SubscribeAndAddEventToTriggerCriterea( &app, CORE::CGUCEFApplication::FirstCycleEvent );
    m_workStartTrigger.SubscribeAndAddEventToTriggerCriterea( &vfs, VFS::CVFS::VfsInitializationCompletedEvent );
    
    // Now hook up the actual trigger for starting work
    TEventCallback callback( this, &GucefArchiver::OnWorkStartTrigger );
    SubscribeTo( &m_workStartTrigger                                 ,
                 CORE::CEventAggregateTrigger::AggregateTriggerEvent ,
                 callback                                            );
}

/*-------------------------------------------------------------------------*/

void 
GucefArchiver::SetConsoleAccess( CORE::CPlatformNativeConsoleLogger& console )
{GUCEF_TRACE;

    m_console = &console;
}

/*-------------------------------------------------------------------------*/

void 
GucefArchiver::SetParams( const CORE::CValueList& keyValueList )
{GUCEF_TRACE;

    m_params = keyValueList;
}

/*-------------------------------------------------------------------------*/

int
GucefArchiver::GetExitCode( void ) const
{GUCEF_TRACE;

    return m_exitCode;
}

/*-------------------------------------------------------------------------*/

bool
GucefArchiver::CreateArchive( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    CORE::CString archivePath = m_params.GetValueAlways( "create" ).AsString().Trim( true ).Trim( false );
    CORE::CString inputDir = m_params.GetValueAlways( "input" ).AsString().Trim( true ).Trim( false );
    if ( archivePath.IsNULLOrEmpty() || inputDir.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: Creating an archive needs the parameters create=<archive file> and input=<directory>" );
        return false;
    }

    CORE::CString archiveType = m_params.GetValueAlways( "archiveType" ).AsString().Trim( true ).Trim( false );
    if ( archiveType.IsNULLOrEmpty() )
        archiveType = CORE::ExtractFileExtention( archivePath ).Lowercase();

    VFS::CVFS::TArchiveWriterPtr writer = vfs.CreateArchiveWriter( archiveType );
    if ( writer.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: There is no archive writer for the archive type \"" + archiveType + "\"" );
        return false;
    }

    // the files of the input directory, with paths relative to it
    const CORE::CString rootAlias = "archiverinput";
    if ( !vfs.AddRoot( inputDir, "ArchiverInput", false, false, rootAlias ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: The input directory cannot be used: " + inputDir );
        return false;
    }
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, rootAlias, true, true, CORE::CString::EmptyStringSet );

    // the compression of the entries
    VFS::CArchiveWriterEntrySettings entrySettings;
    const CORE::CString compressionParam = m_params.GetValueAlways( "compression" ).AsString().Trim( true ).Trim( false );
    const CORE::CString compression = compressionParam.Lowercase();
    if ( compression == "deflate" )
        entrySettings.compression = VFS::CArchiveWriterEntrySettings::COMPRESSION_DEFLATE;
    else if ( 0 <= compressionParam.HasChar( '/', true ) )
        entrySettings.compressionCodecName = compressionParam;
    entrySettings.compressionLevel = m_params.GetValueAlways( "compressionLevel", -1 ).AsInt32( -1 );
    const CORE::CString scope = m_params.GetValueAlways( "scope" ).AsString().Trim( true ).Trim( false ).Lowercase();
    if ( !scope.IsNULLOrEmpty() )
        entrySettings.compressionCodecParameters[ "guppack.scope" ] = scope;

    CORE::CFileAccess output( archivePath, "wb" );
    if ( !output.Opened() || !writer->Open( output ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: The archive file cannot be written: " + archivePath );
        return false;
    }

    const CORE::CString prefix = "/" + rootAlias + "/";
    CORE::UInt32 added = 0;
    for ( VFS::CVFS::TStringVector::const_iterator i = files.begin(); i != files.end(); ++i )
    {
        CORE::CString name = (*i).ReplaceChar( '\\', '/' );
        if ( 0 == name.HasSubstr( prefix, true ) )
            name = name.CutChars( prefix.Length(), true );
        const CORE::CString filePath = CORE::CombinePath( inputDir, name );
        if ( !writer->AddFileFromPath( name, filePath, entrySettings ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: The file cannot be added: " + name );
            writer->Close();
            return false;
        }
        ++added;
    }
    const bool closed = writer->Close();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GucefArchiver: Created " + archivePath + " of type " + archiveType + " with " + CORE::ToString( added ) + " entries" );
    return closed;
}

/*-------------------------------------------------------------------------*/

bool 
GucefArchiver::PerformWork( void )
{GUCEF_TRACE;

    if ( m_params.HasKey( "help" ) || m_params.HasKey( "-help" ) || m_params.HasKey( "?" ) )
    {
        PrintHelp();
        CORE::CCoreGlobal::Instance()->GetApplication().Stop();
        return true;
    }
    if ( m_params.HasKey( "delta" ) )
    {
        const bool made = DeltaArchive();
        m_exitCode = made ? 0 : 1;
        GUPPACK::CGupPackGlobal::Deinstance();
        CORE::CCoreGlobal::Instance()->GetApplication().Stop();
        return made;
    }
    if ( m_params.HasKey( "apply" ) )
    {
        const bool applied = ApplyDelta();
        m_exitCode = applied ? 0 : 1;
        GUPPACK::CGupPackGlobal::Deinstance();
        CORE::CCoreGlobal::Instance()->GetApplication().Stop();
        return applied;
    }
    if ( m_params.HasKey( "compact" ) )
    {
        const bool compacted = CompactPack();
        m_exitCode = compacted ? 0 : 1;
        GUPPACK::CGupPackGlobal::Deinstance();
        CORE::CCoreGlobal::Instance()->GetApplication().Stop();
        return compacted;
    }
    if ( m_params.HasKey( "recover" ) )
    {
        const bool recovered = RecoverUpdate();
        m_exitCode = recovered ? 0 : 1;
        GUPPACK::CGupPackGlobal::Deinstance();
        CORE::CCoreGlobal::Instance()->GetApplication().Stop();
        return recovered;
    }
    if ( m_params.HasKey( "inspect" ) )
    {
        const bool inspected = InspectArchive();
        m_exitCode = inspected ? 0 : 1;
        GUPPACK::CGupPackGlobal::Deinstance();
        CORE::CCoreGlobal::Instance()->GetApplication().Stop();
        return inspected;
    }
    if ( m_params.HasKey( "create" ) )
    {
        // the application ends when the work is done, whether it worked or not
        const bool created = CreateArchive();
        m_exitCode = created ? 0 : 1;
        CORE::CCoreGlobal::Instance()->GetApplication().Stop();
        return created;
    }

    CORE::CString outputDir = m_params.GetValueAlways( "outputDir" );

    CORE::CString archivePath = m_params.GetValueAlways( "archive" );
    archivePath = archivePath.Trim( true ).Trim( false );
    if ( !archivePath.IsNULLOrEmpty() )
    {
        CORE::CString archiveType = m_params.GetValueAlways( "archiveType" );
        if ( archiveType.IsNULLOrEmpty() )
        {
            archiveType = CORE::ExtractFileExtention( archivePath ).Lowercase();
        }
        archiveType = archiveType.Trim( true ).Trim( false );

        bool listArchiveContents = m_params.GetValueAlways( "list", true ).AsBool();
        bool extractArchiveContents = m_params.GetValueAlways( "extract", false ).AsBool();
        bool overwrite = m_params.GetValueAlways( "overwrite", false ).AsBool();

        CORE::CString archiveFilename = CORE::ExtractFilename( archivePath );
        CORE::CString archiveDir = CORE::StripFilename( archivePath );

        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

        if ( archiveDir.IsNULLOrEmpty() )
        {
            archiveDir = CORE::RelativePath( "$CURWORKDIR$" );
        }

        // Add the archive dir as a VFS root named root
        vfs.AddRoot( archiveDir, "root", false, false );

        VFS::CVFS::TStringVector archiveFileNames;
        if ( -1 < archiveFilename.HasChar( '*' ) )
        {
            // Use the filename as a filter
            vfs.GetFileList( archiveFileNames, CORE::CString::Empty, false, false, archiveFilename );
        }
        else
        {
            // directly use the filename
            archiveFileNames.push_back( archiveFilename );
        }

        // Batch extract each of the archives
        VFS::CVFS::TStringVector::iterator n = archiveFileNames.begin();
        while ( n != archiveFileNames.end() )
        {
            archiveFilename = (*n);

            if ( vfs.FileExists( archiveFilename ) )
            {
                CORE::CString mount = '[' + archiveFilename + ']';

                // Mount the archive
                if ( vfs.MountArchive( mount, archiveFilename, archiveType, mount, false, false ) )
                {
                    if ( listArchiveContents )
                    {
                        // Get the contents of the archive
                        VFS::CVFS::TStringVector archiveFileContent;
                        vfs.GetFileList( archiveFileContent, mount, true, true, CORE::CString::Empty );

                        // Write the contents to the log which includes the console
                        if ( GUCEF_NULL != m_console && GUCEF_NULL != m_console->GetLogger() )
                        {
                            m_console->GetLogger()->SetFormatAsConsoleUI( true );
                            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_NORMAL, "***** BEGIN ARCHIVE CONTENTS *****" );
                            CORE::UInt32 n=1;
                            VFS::CVFS::TStringVector::iterator i = archiveFileContent.begin();
                            while ( i != archiveFileContent.end() )
                            {
                                GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_NORMAL, CORE::UInt32ToString( n ) + ": " + (*i) );
                                ++i; ++n;
                            }
                            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_NORMAL, "***** END ARCHIVE CONTENTS *****" );
                            m_console->GetLogger()->SetFormatAsConsoleUI( false );
                        }
                    }

                    if ( extractArchiveContents )
                    {
                        // Get the contents of the archive
                        VFS::CVFS::TStringVector archiveFileContent;
                        vfs.GetFileList( archiveFileContent, mount, true, true, CORE::CString::Empty );

                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "archive contains " + CORE::ToString( archiveFileContent.size() ) + " entries" );

                        // prepare the output folder
                        CORE::CString archiveOutputDir = archiveFilename.ReplaceChar( '.', '_' );
                        archiveOutputDir = CORE::CombinePath( outputDir, archiveOutputDir );
                        if ( CORE::CreateDirs( archiveOutputDir ) )
                        {
                            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Output path " + archiveOutputDir + " is available for extraction" );

                            // Obtain access to each of the resources in the archive and extract it
                            VFS::CVFS::TStringVector::iterator i = archiveFileContent.begin();
                            while ( i != archiveFileContent.end() )
                            {
                                CORE::CString filename = CORE::ExtractFilename( (*i) );
                                CORE::CString vfsFilePath = CORE::CombinePath( mount, filename );

                                CORE::CString extractedFilePath = filename;
                                extractedFilePath = CORE::CombinePath( archiveOutputDir, extractedFilePath );

                                if ( !overwrite )
                                {
                                    // Check if destination file already exists
                                    if ( CORE::FileExists( extractedFilePath ) )
                                    {
                                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Skipping extraction of file since the destination path already exists and 'overwrite=false'. Path: " + extractedFilePath );
                                        ++i;
                                        continue;
                                    }
                                }

                                VFS::TBasicVfsResourcePtr file = vfs.GetFile( vfsFilePath, "rb", false );
                                if ( !file.IsNULL() )
                                {
                                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Obtained access to resource: " + (*i) );

                                    CORE::CFileAccess extractedFile;
                                    if ( extractedFile.Open( extractedFilePath, "wb" ) )
                                    {
                                        CORE::IOAccessPtr fileAccess = file->GetAccess();
                                        CORE::UInt64 fileSize = fileAccess->GetSize();
                                        CORE::UInt64 bytesExtracted = extractedFile.Write( *fileAccess );
                                        extractedFile.Close();

                                        if ( fileSize == bytesExtracted )
                                        {
                                            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Extracted " + CORE::ToString( bytesExtracted ) + " bytes into file: " + extractedFilePath );
                                        }
                                        else
                                        {
                                            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Extracted " + CORE::ToString( bytesExtracted ) + " bytes instead of " +
                                                        CORE::ToString( fileSize ) + " expected bytes into file: " + extractedFilePath + ". The file is probably corrupt" );
                                        }
                                    }
                                    else
                                    {
                                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Unable to open target file for writing: " + extractedFilePath );
                                    }
                                }
                                else
                                {
                                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Unable to obtain access to resource: " + filename );
                                }
                                ++i;
                            }
                        }
                    }

                    if ( !vfs.UnmountArchiveByName( mount ) )
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Unable to unmount archive" );
                        break;
                    }
                }
                else
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Failed to mount archive" );
                }
            }
            else
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Archive file does not exist, cannot proceed" );
            }

            ++n;
        }
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Missing minimal param \"archive\" thus no idea which archive to use" );
    }

    CORE::CCoreGlobal::Instance()->GetApplication().Stop();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
