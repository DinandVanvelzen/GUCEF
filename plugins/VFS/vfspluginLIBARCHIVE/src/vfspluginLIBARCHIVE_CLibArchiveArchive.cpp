/*
 *  vfspluginLIBARCHIVE: Generic GUCEF VFS plugin for archives handled by libarchive
 *  Copyright (C) 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "archive.h"
#include "archive_entry.h"

#include "vfspluginLIBARCHIVE_CUtf8LocaleScope.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVMD5UTILS_H
#include "dvmd5utils.h"
#define GUCEF_CORE_DVMD5UTILS_H
#endif /* GUCEF_CORE_DVMD5UTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSHANDLE_H
#include "gucefVFS_CVFSHandle.h"
#define GUCEF_VFS_CVFSHANDLE_H
#endif /* GUCEF_VFS_CVFSHANDLE_H ? */

#include "vfspluginLIBARCHIVE_CLibArchiveResourceReader.h"
#include "vfspluginLIBARCHIVE_CLibArchiveEntryIOAccess.h"
#include "vfspluginLIBARCHIVE_CLibArchiveStoredEntryIOAccess.h"
#include "vfspluginLIBARCHIVE_CZipStoredEntryIndex.h"
#include "vfspluginLIBARCHIVE_CLibArchiveArchive.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace LIBARCHIVE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
GetEntryPath( struct archive_entry* entry )
{GUCEF_TRACE;

    const char* utf8Path = archive_entry_pathname_utf8( entry );
    if ( GUCEF_NULL != utf8Path )
        return CORE::CString( utf8Path );
    const char* path = archive_entry_pathname( entry );
    return CORE::CString( GUCEF_NULL != path ? path : "" );
}

/*-------------------------------------------------------------------------*/

/** the last segment of a normalized archive path, archive paths always use '/' regardless of the platform */
static CORE::CString
LastPathSegment( const CORE::CString& path )
{GUCEF_TRACE;

    Int32 lastSeparator = path.HasChar( '/', false );
    if ( lastSeparator < 0 )
        return path;
    return path.CutChars( (UInt32) lastSeparator + 1, true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLibArchiveArchive::CLibArchiveArchive( void )
    : VFS::CArchive()
    , m_files()
    , m_dirs()
    , m_rawEntries()
    , m_archiveName()
    , m_archivePath()
    , m_actualArchivePath()
    , m_resource()
    , m_loadFailureReason()
    , m_type()
    , m_loaded( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLibArchiveArchive::~CLibArchiveArchive()
{GUCEF_TRACE;

    UnloadArchive();
}

/*-------------------------------------------------------------------------*/

struct archive*
CLibArchiveArchive::OpenForReading( const CORE::CString& path )
{GUCEF_TRACE;

    struct archive* reader = archive_read_new();
    if ( GUCEF_NULL == reader )
        return GUCEF_NULL;

    // The format is detected from the content: libarchive tries the formats in turn and the one with the best claim on the content is used.
    // Note that an ISO image whose last bytes are a zip archive is read as that zip, since the end record of a zip is found first.
    archive_read_support_filter_all( reader );
    archive_read_support_format_all( reader );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    std::wstring widePath = CORE::ToWString( path );
    int result = archive_read_open_filename_w( reader, widePath.c_str(), 64 * 1024 );
    #else
    int result = archive_read_open_filename( reader, path.C_String(), 64 * 1024 );
    #endif

    if ( ARCHIVE_OK != result )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LibArchiveArchive: Unable to open archive \"" + path + "\": " + CORE::CString( archive_error_string( reader ) ? archive_error_string( reader ) : "" ) );
        archive_read_free( reader );
        return GUCEF_NULL;
    }
    return reader;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLibArchiveArchive::NormalizePath( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString normalized = path.ReplaceChar( '\\', '/' );
    while ( true )
    {
        if ( normalized.Length() >= 2 && '.' == normalized[ 0 ] && '/' == normalized[ 1 ] )
            normalized = normalized.CutChars( 2, true );
        else
        if ( normalized.Length() >= 1 && '/' == normalized[ 0 ] )
            normalized = normalized.CutChars( 1, true );
        else
            break;
    }
    while ( normalized.Length() > 0 && '/' == normalized[ normalized.Length()-1 ] )
        normalized = normalized.CutChars( 1, false );

    // some formats (disc images) name the root directory of the archive "." which is the archive itself and not a directory in it
    if ( 1 == normalized.Length() && '.' == normalized[ 0 ] )
        normalized.Clear();
    return normalized;
}

/*-------------------------------------------------------------------------*/

void
CLibArchiveArchive::AddParentDirs( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString dir = path;
    while ( true )
    {
        Int32 lastSeparator = dir.HasChar( '/', false );
        if ( lastSeparator <= 0 )
            break;
        dir = dir.SubstrToIndex( (UInt32) lastSeparator, true );
        m_dirs.insert( dir );
    }
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::IndexArchive( struct archive* reader       ,
                                  const CORE::CString& name    ,
                                  bool& isZip                  ,
                                  CORE::CString& failureReason )
{GUCEF_TRACE;

    // Index all entries, for regular files we remember their position for reading them later
    bool success = true;
    UInt32 index = 0;
    struct archive_entry* entry = GUCEF_NULL;
    while ( true )
    {
        int result = archive_read_next_header( reader, &entry );
        if ( ARCHIVE_EOF == result )
            break;
        if ( ARCHIVE_OK != result && ARCHIVE_WARN != result )
        {
            const CORE::CString error( archive_error_string( reader ) ? archive_error_string( reader ) : "" );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LibArchiveArchive: Error reading archive \"" << name << "\": " << error );
            failureReason = "\"" + name + "\" is not an archive that can be read: " + error;
            success = false;
            break;
        }

        CORE::CString rawPath = GetEntryPath( entry );
        CORE::CString path = NormalizePath( rawPath );
        const __LA_MODE_T fileType = archive_entry_filetype( entry );

        VFS::CArchive::SArchiveEntryInfo entryInfo;
        entryInfo.rawPath = rawPath;
        entryInfo.normalizedPath = path;
        entryInfo.size = archive_entry_size_is_set( entry ) ? (UInt64) archive_entry_size( entry ) : 0;
        entryInfo.isDirectory = ( AE_IFDIR == fileType );
        entryInfo.isRegularFile = ( AE_IFREG == fileType );
        entryInfo.isSymlink = ( AE_IFLNK == fileType );
        bool entryDataConsumed = false;

        if ( entryInfo.isSymlink )
        {
            const char* utf8Target = archive_entry_symlink_utf8( entry );
            const char* target = GUCEF_NULL != utf8Target ? utf8Target : archive_entry_symlink( entry );
            if ( GUCEF_NULL != target )
            {
                entryInfo.symlinkTarget = CORE::CString( target );
            }
            else if ( entryInfo.size > 0 && entryInfo.size <= 4096 )
            {
                std::vector< char > targetBytes( (size_t) entryInfo.size );
                la_ssize_t totalRead = 0;
                while ( (UInt64) totalRead < entryInfo.size )
                {
                    la_ssize_t got = archive_read_data( reader, &targetBytes[ (size_t) totalRead ], (size_t) ( entryInfo.size - (UInt64) totalRead ) );
                    if ( got <= 0 )
                        break;
                    totalRead += got;
                }
                if ( totalRead > 0 )
                    entryInfo.symlinkTarget.Set( &targetBytes[ 0 ], (UInt32) totalRead );
                entryDataConsumed = true;
            }
        }
        m_rawEntries.push_back( entryInfo );

        if ( !path.IsNULLOrEmpty() )
        {
            if ( entryInfo.isDirectory )
            {
                m_dirs.insert( path );
            }
            else
            if ( entryInfo.isRegularFile )
            {
                SEntry fileEntry;
                fileEntry.index = index;
                fileEntry.isStored = false;
                fileEntry.dataOffset = 0;
                fileEntry.size = entryInfo.size;
                fileEntry.hasModificationTime = 0 != archive_entry_mtime_is_set( entry );
                if ( fileEntry.hasModificationTime )
                {
                    UInt64 ticks = (UInt64) archive_entry_mtime( entry ) * 1000 + (UInt64) ( archive_entry_mtime_nsec( entry ) / 1000000 );
                    fileEntry.modificationTime.FromUnixEpochBasedTicksInMillisecs( ticks );
                }
                m_files[ path ] = fileEntry;
            }
            AddParentDirs( path );
        }

        if ( !entryDataConsumed )
            archive_read_data_skip( reader );
        ++index;
    }
    isZip = ARCHIVE_FORMAT_ZIP == ( archive_format( reader ) & ARCHIVE_FORMAT_BASE_MASK );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::LoadArchive( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    CUtf8LocaleScope utf8Locale;

    // We only support reading
    if ( settings.GetWriteableRequested() )
        return false;

    UnloadArchive();

    struct archive* reader = OpenForReading( settings.GetActualArchivePath() );
    if ( GUCEF_NULL == reader )
        return false;

    bool isZip = false;
    CORE::CString failureReason;
    bool success = IndexArchive( reader, settings.GetActualArchivePath(), isZip, failureReason );
    archive_read_free( reader );

    // libarchive reads entry data as a stream. Stored entries of a zip archive are read directly instead,
    // so that reading from the middle of a large entry does not read everything in front of it
    if ( success && isZip )
    {
        CZipStoredEntryIndex::TEntryMap stored;
        if ( CZipStoredEntryIndex::Load( settings.GetActualArchivePath(), stored ) )
        {
            UInt32 storedCount = 0;
            CZipStoredEntryIndex::TEntryMap::const_iterator s = stored.begin();
            while ( s != stored.end() )
            {
                TEntryMap::iterator f = m_files.find( NormalizePath( (*s).first ) );
                if ( f != m_files.end() && (*f).second.size == (*s).second.size )
                {
                    (*f).second.isStored = true;
                    (*f).second.dataOffset = (*s).second.dataOffset;
                    ++storedCount;
                }
                ++s;
            }
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "LibArchiveArchive: " << storedCount << " stored entries of \"" << settings.GetActualArchivePath() << "\" are read directly" );
        }
    }

    if ( !success )
    {
        UnloadArchive();
        return false;
    }

    m_archiveName = settings.GetArchiveName();
    m_archivePath = settings.GetArchivePath();
    m_actualArchivePath = settings.GetActualArchivePath();
    m_type = settings.GetArchiveType();
    m_loaded = true;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "LibArchiveArchive: Loaded archive \"" + m_actualArchivePath + "\" with " +
        CORE::ToString( (UInt32) m_files.size() ) + " files and " + CORE::ToString( (UInt32) m_dirs.size() ) + " directories" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::LoadFromResource( const VFS::CString& archiveName       ,
                                      const VFS::CString& archivePath       ,
                                      VFS::TBasicVfsResourcePtr vfsResource ,
                                      const bool writeableRequest           )
{GUCEF_TRACE;

    CUtf8LocaleScope utf8Locale;

    UnloadArchive();
    m_loadFailureReason.Clear();

    // We only support reading
    if ( writeableRequest )
        return false;

    CLibArchiveResourceReader reader;
    if ( !reader.Open( vfsResource, m_loadFailureReason ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LibArchiveArchive: Unable to load \"" << archiveName << "\" from a resource: " << m_loadFailureReason );
        m_loadFailureReason = "\"" + archiveName + "\": " + m_loadFailureReason;
        return false;
    }

    // The members are read through readers of their own: the stored entry shortcut of a zip needs a file and is not used
    bool isZip = false;
    if ( !IndexArchive( reader.GetArchive(), archiveName, isZip, m_loadFailureReason ) )
    {
        UnloadArchive();
        return false;
    }
    reader.Close();

    m_archiveName = archiveName;
    m_archivePath = archivePath;
    m_actualArchivePath.Clear();
    m_resource = vfsResource;
    m_loaded = true;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "LibArchiveArchive: Loaded archive \"" << archiveName << "\" from a resource with " <<
        (UInt32) m_files.size() << " files and " << (UInt32) m_dirs.size() << " directories" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::LoadArchive( const VFS::CString& archiveName       ,
                                 VFS::TBasicVfsResourcePtr vfsResource ,
                                 const bool writeableRequest           )
{GUCEF_TRACE;

    return LoadFromResource( archiveName, archiveName, vfsResource, writeableRequest );
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::LoadArchive( const VFS::CArchiveSettings& settings ,
                                 VFS::TBasicVfsResourcePtr vfsResource )
{GUCEF_TRACE;

    if ( !LoadFromResource( settings.GetArchiveName(), settings.GetArchivePath(), vfsResource, settings.GetWriteableRequested() ) )
        return false;

    m_type = settings.GetArchiveType();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::CanLoadFromResource( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLibArchiveArchive::GetLastLoadFailureReason( void ) const
{GUCEF_TRACE;

    return m_loadFailureReason;
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::UnloadArchive( void )
{GUCEF_TRACE;

    m_files.clear();
    m_dirs.clear();
    m_rawEntries.clear();
    m_resource.Unlink();
    m_loaded = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::GetRawArchiveEntries( TArchiveEntryInfoVector& outEntries ) const
{GUCEF_TRACE;

    outEntries = m_rawEntries;
    return m_loaded;
}

/*-------------------------------------------------------------------------*/

CORE::CIOAccess*
CLibArchiveArchive::CreateEntryAccess( const SEntry& entry ) const
{GUCEF_TRACE;

    if ( !m_resource.IsNULL() )
        return GUCEF_NEW CLibArchiveEntryIOAccess( m_resource, entry.index, entry.size );
    if ( entry.isStored )
        return GUCEF_NEW CLibArchiveStoredEntryIOAccess( m_actualArchivePath, entry.dataOffset, entry.size );
    return GUCEF_NEW CLibArchiveEntryIOAccess( m_actualArchivePath, entry.index, entry.size );
}

/*-------------------------------------------------------------------------*/

const CLibArchiveArchive::SEntry*
CLibArchiveArchive::FindEntry( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    TEntryMap::const_iterator i = m_files.find( NormalizePath( filePath ) );
    if ( i != m_files.end() )
        return &(*i).second;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

VFS::TBasicVfsResourcePtr
CLibArchiveArchive::GetFile( const VFS::CString& file      ,
                             const char* mode              ,
                             const VFS::UInt32 memLoadSize ,
                             const bool overwrite          )
{GUCEF_TRACE;

    // We only support read only modes
    if ( GUCEF_NULL == mode || 'r' != *mode )
        return VFS::TBasicVfsResourcePtr();

    const SEntry* entry = FindEntry( file );
    if ( GUCEF_NULL == entry )
        return VFS::TBasicVfsResourcePtr();

    CORE::CIOAccess* access = CreateEntryAccess( *entry );
    if ( !access->IsValid() )
    {
        GUCEF_DELETE access;
        return VFS::TBasicVfsResourcePtr();
    }

    CORE::IOAccessPtr fileAccess( access );
    CORE::CString filePath = m_archivePath;
    CORE::AppendToPath( filePath, file );
    return VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( fileAccess, file, filePath ), this );
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::StoreAsFile( const CORE::CString& filepath    ,
                                 const CORE::CDynamicBuffer& data ,
                                 const CORE::UInt64 offset        ,
                                 const bool overwrite             )
{GUCEF_TRACE;

    // Read only
    return false;
}

/*-------------------------------------------------------------------------*/

void
CLibArchiveArchive::GetFileList( TStringVector& outputList                   ,
                                 const VFS::CString& mountLocation           ,
                                 const VFS::CString& archiveLocation         ,
                                 bool recursive                              ,
                                 bool includePathInFilename                  ,
                                 const CORE::CString::StringSet& nameFilters ,
                                 UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    CORE::CString location = NormalizePath( archiveLocation );
    CORE::CString prefix = location.IsNULLOrEmpty() ? CORE::CString() : location + '/';

    TEntryMap::const_iterator i = m_files.begin();
    while ( i != m_files.end() && outputList.size() < maxListEntries )
    {
        const CORE::CString& path = (*i).first;
        if ( prefix.IsNULLOrEmpty() || path.HasSubstr( prefix, true ) == 0 )
        {
            CORE::CString remainder = path.CutChars( prefix.Length(), true );
            if ( recursive || remainder.HasChar( '/' ) < 0 )
            {
                CORE::CString filename = LastPathSegment( path );
                if ( VFS::CVFS::FilterValidation( filename, nameFilters ) )
                {
                    if ( includePathInFilename )
                        outputList.push_back( CORE::CombinePath( mountLocation, path ).ReplaceChar( '\\', '/' ) );
                    else
                        outputList.push_back( filename );
                }
            }
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CLibArchiveArchive::GetDirList( TStringVector& outputList                   ,
                                const VFS::CString& mountLocation           ,
                                const VFS::CString& archiveLocation         ,
                                bool recursive                              ,
                                bool includeParentDirInName                 ,
                                const CORE::CString::StringSet& nameFilters ,
                                UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    CORE::CString location = NormalizePath( archiveLocation );
    CORE::CString prefix = location.IsNULLOrEmpty() ? CORE::CString() : location + '/';

    TDirSet::const_iterator i = m_dirs.begin();
    while ( i != m_dirs.end() && outputList.size() < maxListEntries )
    {
        const CORE::CString& path = (*i);
        if ( prefix.IsNULLOrEmpty() || path.HasSubstr( prefix, true ) == 0 )
        {
            CORE::CString remainder = path.CutChars( prefix.Length(), true );
            if ( !remainder.IsNULLOrEmpty() && ( recursive || remainder.HasChar( '/' ) < 0 ) )
            {
                CORE::CString dirName = LastPathSegment( path );
                if ( VFS::CVFS::FilterValidation( dirName, nameFilters ) )
                {
                    if ( includeParentDirInName )
                        outputList.push_back( CORE::CombinePath( mountLocation, path ).ReplaceChar( '\\', '/' ) + '/' );
                    else
                        outputList.push_back( remainder + '/' );
                }
            }
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::DeleteFile( const VFS::CString& filePath )
{GUCEF_TRACE;

    // Read only
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::MoveFile( const VFS::CString& oldFilePath ,
                              const VFS::CString& newFilePath ,
                              const bool overwrite            )
{GUCEF_TRACE;

    // Read only
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::GetFileMetaData( const VFS::CString& filePath      ,
                                     CORE::CResourceMetaData& metaData ) const
{GUCEF_TRACE;

    metaData.Clear();
    const SEntry* entry = FindEntry( filePath );
    if ( GUCEF_NULL == entry )
        return false;

    metaData.resourceExists = true;
    metaData.name = LastPathSegment( NormalizePath( filePath ) );
    metaData.hasName = true;
    metaData.resourceSizeInBytes = entry->size;
    metaData.hasResourceSizeInBytes = true;
    metaData.modifiedDateTime = entry->modificationTime;
    metaData.hasModifiedDateTime = entry->hasModificationTime;
    metaData.isReadOnly = true;
    metaData.hasIsReadOnly = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::FileExists( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    return GUCEF_NULL != FindEntry( filePath );
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::DirExists( const VFS::CString& dirPath ) const
{GUCEF_TRACE;

    CORE::CString path = NormalizePath( dirPath );
    return path.IsNULLOrEmpty() || m_dirs.find( path ) != m_dirs.end();
}

/*-------------------------------------------------------------------------*/

VFS::UInt64
CLibArchiveArchive::GetFileSize( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    const SEntry* entry = FindEntry( filePath );
    return GUCEF_NULL != entry ? entry->size : 0;
}

/*-------------------------------------------------------------------------*/

CORE::CDateTime
CLibArchiveArchive::GetFileModificationTime( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    const SEntry* entry = FindEntry( filePath );
    if ( GUCEF_NULL != entry && entry->hasModificationTime )
        return entry->modificationTime;
    return CORE::CDateTime();
}

/*-------------------------------------------------------------------------*/

VFS::CString
CLibArchiveArchive::GetFileHash( const VFS::CString& file ) const
{GUCEF_TRACE;

    CUtf8LocaleScope utf8Locale;

    const SEntry* entry = FindEntry( file );
    if ( GUCEF_NULL == entry )
        return VFS::CString();

    // the data is read as a stream of the archive here, also for entries that can be read directly
    CORE::CIOAccess* access = m_resource.IsNULL() ? GUCEF_NEW CLibArchiveEntryIOAccess( m_actualArchivePath, entry->index, entry->size ) :
                                                    GUCEF_NEW CLibArchiveEntryIOAccess( m_resource, entry->index, entry->size );
    if ( !access->IsValid() )
    {
        GUCEF_DELETE access;
        return VFS::CString();
    }

    UInt8 digest[ 16 ];
    const bool hashed = 0 != CORE::md5fromfile( access->CStyleAccess(), digest );
    GUCEF_DELETE access;
    if ( hashed )
    {
        return CORE::MD5ToString( digest );
    }
    return VFS::CString();
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CLibArchiveArchive::GetArchiveName( void ) const
{GUCEF_TRACE;

    return m_archiveName;
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveArchive::IsWriteable( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CLibArchiveArchive::GetType( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

void
CLibArchiveArchive::DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const
{GUCEF_TRACE;

    GUCEF_DELETE objectToBeDestroyed;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LIBARCHIVE */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
