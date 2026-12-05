/*
 *  vfspluginZIP: Generic GUCEF VFS plugin for ZIP archives
 *  Copyright (C) 2002 - 2008.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_DVMD5UTILS_H
#include "dvmd5utils.h"
#define GUCEF_CORE_DVMD5UTILS_H
#endif /* GUCEF_CORE_DVMD5UTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CSUBFILEACCESS_H
#include "gucefCORE_CSubFileAccess.h"
#define GUCEF_CORE_CSUBFILEACCESS_H
#endif /* GUCEF_CORE_CSUBFILEACCESS_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef VFSPLUGIN_ZIP_CZIPIOACCESSS_H
#include "vfspluginZIP_CZipIOAccess.h"
#define VFSPLUGIN_ZIP_CZIPIOACCESSS_H
#endif /* VFSPLUGIN_ZIP_CZIPIOACCESSS_H ? */

#include "vfspluginZIP_CZIPArchive.h"

// Include the zzip header last because it performs some funky type
// magic which will screw up types in other headers
#ifndef _ZZIP_ZZIP_H
#include "zzip.h"
#define _ZZIP_ZZIP_H
#endif /* _ZZIP_ZZIP_H ? */

#ifndef _ZZIP_PLUGIN_H
#include "zzip/plugin.h"
#endif /* _ZZIP_PLUGIN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace ZIP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const VFS::CString CZIPArchive::ZipArchiveTypeName = "zip";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/// Utility method to format out zzip errors
VFS::CString
getZzipErrorDescription( zzip_error_t zzipError )
{GUCEF_TRACE;

    VFS::CString errorMsg;
    switch ( zzipError )
    {
    case ZZIP_NO_ERROR:
        break;
    case ZZIP_OUTOFMEM:
        errorMsg = "Out of memory.";
        break;
    case ZZIP_DIR_OPEN:
    case ZZIP_DIR_STAT:
    case ZZIP_DIR_SEEK:
    case ZZIP_DIR_READ:
        errorMsg = "Unable to read zip file.";
        break;
    case ZZIP_UNSUPP_COMPR:
        errorMsg = "Unsupported compression format.";
        break;
    case ZZIP_CORRUPTED:
        errorMsg = "Corrupted archive.";
        break;
    case ZZIP_DIR_TOO_SHORT:
        errorMsg = "The data is too short to be a zip file.";
        break;
    case ZZIP_DIR_EDH_MISSING:
        errorMsg = "The end of the central directory of the zip file is missing.";
        break;
    case ZZIP_DIRSIZE:
        errorMsg = "The central directory of the zip file has an impossible size.";
        break;
    default:
        errorMsg = "Unknown error.";
        break;
    };

    return errorMsg;
}

/*-------------------------------------------------------------------------*/

/** A path in the archive with '/' between its parts and none at its start or end */
static CORE::CString
NormalizeZipPath( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString result = path.ReplaceChar( '\\', '/' );
    while ( result.Length() > 0 && '/' == result[ 0 ] )
        result = result.CutChars( 1, true );
    while ( result.Length() > 0 && '/' == result[ result.Length()-1 ] )
        result = result.CutChars( 1, false );
    return result;
}

/*-------------------------------------------------------------------------*/

/** The last part of a path in the archive */
static CORE::CString
LastPathSegment( const CORE::CString& path )
{GUCEF_TRACE;

    Int32 separator = path.HasChar( '/', false );
    if ( separator < 0 )
        return path;
    return path.CutChars( (UInt32) separator + 1, true );
}

/*-------------------------------------------------------------------------*/

/** The path of the folder a path in the archive is in, empty at the root */
static CORE::CString
ParentPath( const CORE::CString& path )
{GUCEF_TRACE;

    Int32 separator = path.HasChar( '/', false );
    if ( separator < 0 )
        return CORE::CString();
    return path.SubstrFromRange( 0, (UInt32) separator );
}


/*-------------------------------------------------------------------------*/
/**
 *  The resources that zip archives are read from, for the IO functions that zziplib calls. The name that is handed to
 *  zziplib is the key of a resource in this table, the number that zziplib gets as the handle of the file is the
 *  position in it plus one: zziplib takes a handle of 0 for none. A read looks the position up under the lock of the table and reads outside of it: the resource of a
 *  position is held by the table until zziplib closes the handle, and zziplib is only called with the lock of the archive.
 *  The table only grows when an archive is loaded, never when something is read.
 */
class CZipResourceTable
{
    public:
    CZipResourceTable( void )
        : m_lock()
        , m_slots()
        , m_nextKey( 1 )
    {GUCEF_TRACE;

    }

    /** Adds a resource, returns its key (never 0) */
    CORE::UInt32 Add( const VFS::TBasicVfsResourcePtr& resource, CORE::CIOAccess* access )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );

        size_t index = 0;
        while ( index < m_slots.size() && m_slots[ index ].inUse )
            ++index;
        if ( index == m_slots.size() )
            m_slots.push_back( TSlot() );

        TSlot& slot = m_slots[ index ];
        slot.inUse = true;
        slot.opened = false;
        slot.key = m_nextKey++;
        if ( 0 == m_nextKey )
            m_nextKey = 1;
        slot.access = access;
        slot.resource = resource;
        return slot.key;
    }

    /** Hands out the handle of the resource with the key: once per key */
    int Open( CORE::UInt32 key )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_slots.size(); ++i )
        {
            TSlot& slot = m_slots[ i ];
            if ( slot.inUse && slot.key == key && !slot.opened )
            {
                slot.opened = true;
                return (int) i + 1;
            }
        }
        return -1;
    }

    CORE::CIOAccess* Get( int handle ) const
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        if ( handle < 1 || (size_t) handle > m_slots.size() || !m_slots[ handle-1 ].inUse )
            return GUCEF_NULL;
        return m_slots[ handle-1 ].access;
    }

    /** Lets go of the resource of a handle that zziplib closed */
    void CloseHandle( int handle )
    {GUCEF_TRACE;

        VFS::TBasicVfsResourcePtr released;
        {
            MT::CScopeMutex lock( m_lock );
            if ( handle < 1 || (size_t) handle > m_slots.size() )
                return;
            TSlot& slot = m_slots[ handle-1 ];
            released = slot.resource;
            slot.Clear();
        }
        // the resource goes outside of the lock: it may take locks of its own
    }

    /** Lets go of the resource with the key when zziplib never opened it, as it does when it did not get to open the file */
    void Remove( CORE::UInt32 key )
    {GUCEF_TRACE;

        VFS::TBasicVfsResourcePtr released;
        {
            MT::CScopeMutex lock( m_lock );
            for ( size_t i=0; i<m_slots.size(); ++i )
            {
                TSlot& slot = m_slots[ i ];
                if ( slot.inUse && slot.key == key && !slot.opened )
                {
                    released = slot.resource;
                    slot.Clear();
                    return;
                }
            }
        }
    }

    private:

    struct SSlot
    {
        bool inUse;
        bool opened;
        CORE::UInt32 key;
        CORE::CIOAccess* access;
        VFS::TBasicVfsResourcePtr resource;

        SSlot( void ) : inUse( false ), opened( false ), key( 0 ), access( GUCEF_NULL ), resource() {}
        void Clear( void ) { inUse = false; opened = false; key = 0; access = GUCEF_NULL; resource.Unlink(); }
    };
    typedef struct SSlot TSlot;

    CZipResourceTable( const CZipResourceTable& src );
    CZipResourceTable& operator=( const CZipResourceTable& src );

    private:

    mutable MT::CMutex m_lock;
    GUCEF::vector< TSlot > m_slots;
    CORE::UInt32 m_nextKey;
};

static CZipResourceTable zipResourceTable;

/*-------------------------------------------------------------------------*/

/** The names that are handed to zziplib for a resource start with this, followed by the key in the table */
static const char* ZipResourceKeyPrefix = "gucef-zip-resource:";

static int
ZipResourceOpen( zzip_char_t* name, int flags, ... )
{GUCEF_TRACE;

    // only the exact key of a resource that was added is opened: zziplib also tries the name with its extensions
    const size_t prefixLength = strlen( ZipResourceKeyPrefix );
    if ( GUCEF_NULL == name || 0 != strncmp( name, ZipResourceKeyPrefix, prefixLength ) )
        return -1;

    const char* digits = name + prefixLength;
    if ( 0 == *digits )
        return -1;
    CORE::UInt64 key = 0;
    while ( *digits >= '0' && *digits <= '9' )
    {
        key = key * 10 + (CORE::UInt64) ( *digits - '0' );
        if ( key > 0xFFFFFFFFULL )
            return -1;
        ++digits;
    }
    if ( 0 != *digits )
        return -1;
    return zipResourceTable.Open( (CORE::UInt32) key );
}

static int
ZipResourceClose( int handle )
{GUCEF_TRACE;

    zipResourceTable.CloseHandle( handle );
    return 0;
}

static zzip_ssize_t
ZipResourceRead( int handle, void* buffer, zzip_size_t length )
{GUCEF_TRACE;

    CORE::CIOAccess* access = zipResourceTable.Get( handle );
    if ( GUCEF_NULL == access )
        return -1;
    if ( 0 == length )
        return 0;
    if ( length > 0x7FFFFFFF )
        length = 0x7FFFFFFF;

    // the elements are single bytes, the number of elements is the number of bytes
    return (zzip_ssize_t) access->Read( buffer, 1, (CORE::UInt32) length );
}

static zzip_off_t
ZipResourceSeek( int handle, zzip_off_t offset, int whence )
{GUCEF_TRACE;

    CORE::CIOAccess* access = zipResourceTable.Get( handle );
    if ( GUCEF_NULL == access )
        return -1;

    // zziplib asks for the position with a seek of nothing from the current one
    if ( SEEK_CUR == whence && 0 == offset )
        return (zzip_off_t) access->Tell();

    if ( 0 != access->Seek( (CORE::Int64) offset, whence ) )
        return -1;
    return (zzip_off_t) access->Tell();
}

static zzip_off_t
ZipResourceFileSize( int handle )
{GUCEF_TRACE;

    CORE::CIOAccess* access = zipResourceTable.Get( handle );
    if ( GUCEF_NULL == access )
        return -1;
    return (zzip_off_t) access->GetSize();
}

/** The IO functions of zziplib for a zip that is read from a resource: no mapping of memory (sys is 0), nothing is written */
static zzip_plugin_io_handlers zipResourceIo = { { &ZipResourceOpen, &ZipResourceClose, &ZipResourceRead, &ZipResourceSeek, &ZipResourceFileSize, 0, 1, GUCEF_NULL } };

/*-------------------------------------------------------------------------*/

CZIPArchive::CZIPArchive( void )    : CArchive()        ,
      m_archiveName()   ,
      m_archivePath()   ,
      m_zipRoot( GUCEF_NULL ) ,
      m_fileList()      ,
      m_dirs()          ,      m_lowercaseDirs() ,
      m_resource()      ,
      m_resourceKey( 0 ) ,
      m_loadFailureReason()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CZIPArchive::~CZIPArchive()
{GUCEF_TRACE;

    UnloadArchive();
}

/*-------------------------------------------------------------------------*/

VFS::TBasicVfsResourcePtr
CZIPArchive::GetFile( const VFS::CString& file      ,
                      const char* mode              ,
                      const VFS::UInt32 memLoadSize ,
                      const bool overwrite          )
{GUCEF_TRACE;

    // We only support read only modes
    if ( *mode != 'r' ) 
        return VFS::TBasicVfsResourcePtr();

    CORE::IOAccessPtr fileAccess = LoadFile( file, memLoadSize );
    if ( !fileAccess.IsNULL() )
    {
        // Create path to file
        CORE::CString filePath = m_archivePath;                
        CORE::AppendToPath( filePath, file );

        // Construct & return handle
        return VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( fileAccess, file, filePath ), this );
    }
    return VFS::TBasicVfsResourcePtr();
}

/*-------------------------------------------------------------------------*/

VFS::TBasicVfsResourcePtr 
CZIPArchive::GetFileAs( const VFS::CString& file                ,
                        const CORE::CResourceMetaData& metaData ,
                        const char* mode                        ,
                        const UInt32 memLoadSize                ,
                        const bool overwrite                    )
{GUCEF_TRACE;

    // We dont currently support applying meta-data
    return VFS::TBasicVfsResourcePtr();
}

/*-------------------------------------------------------------------------*/

bool 
CZIPArchive::DeleteFile( const VFS::CString& filePath )
{GUCEF_TRACE;

    // Not implemented / supported at this time
    return false;
}

/*-------------------------------------------------------------------------*/

bool 
CZIPArchive::MoveFile( const VFS::CString& oldFilePath ,
                       const VFS::CString& newFilePath ,
                       const bool overwrite            )
{GUCEF_TRACE;

    // Not implemented / supported at this time
    return false;
}

/*-------------------------------------------------------------------------*/

bool 
CZIPArchive::StoreAsFile( const CORE::CString& filepath    ,
                          const CORE::CDynamicBuffer& data ,
                          const CORE::UInt64 offset        ,
                          const bool overwrite             )
{GUCEF_TRACE;

    // Not implemented / supported at this time
    return false;
}

/*-------------------------------------------------------------------------*/

void
CZIPArchive::GetFileList( TStringVector& outputList                   ,
                          const CORE::CString& mountLocation          , 
                          const CORE::CString& archiveLocation        ,
                          bool recursive                              ,
                          bool includePathInFilename                  ,
                          const CORE::CString::StringSet& nameFilters ,
                          UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    // the location is matched ignoring case, as the files are
    CORE::CString location = NormalizeZipPath( archiveLocation ).Lowercase();
    CORE::CString prefix = location.IsNULLOrEmpty() ? CORE::CString() : location + '/';

    TZipEntryVector::const_iterator i = m_fileList.begin();
    while ( i != m_fileList.end() && outputList.size() < maxListEntries )
    {
        const TZipEntry& entry = (*i);
        ++i;
        if ( entry.isDir )
            continue;
        CORE::CString path = NormalizeZipPath( entry.path );
        if ( !prefix.IsNULLOrEmpty() && 0 != path.Lowercase().HasSubstr( prefix, true ) )
            continue;
        CORE::CString remainder = path.CutChars( prefix.Length(), true );
        if ( !recursive && remainder.HasChar( '/' ) >= 0 )
            continue;
        CORE::CString filename = LastPathSegment( path );
        if ( !VFS::CVFS::FilterValidation( filename, nameFilters ) )
            continue;
        if ( includePathInFilename )
            outputList.push_back( CORE::CombinePath( mountLocation, path ).ReplaceChar( '\\', '/' ) );
        else
            outputList.push_back( filename );
    }
}

/*-------------------------------------------------------------------------*/

void
CZIPArchive::GetDirList( TStringVector& outputList                   ,
                         const CORE::CString& mountLocation          , 
                         const CORE::CString& archiveLocation        ,
                         bool recursive                              ,
                         bool includeParentDirInName                 ,
                         const CORE::CString::StringSet& nameFilters ,
                         UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    CORE::CString location = NormalizeZipPath( archiveLocation ).Lowercase();
    CORE::CString prefix = location.IsNULLOrEmpty() ? CORE::CString() : location + '/';

    TDirSet::const_iterator i = m_dirs.begin();
    while ( i != m_dirs.end() && outputList.size() < maxListEntries )
    {
        const CORE::CString& path = (*i);
        ++i;
        if ( !prefix.IsNULLOrEmpty() && 0 != path.Lowercase().HasSubstr( prefix, true ) )
            continue;
        CORE::CString remainder = path.CutChars( prefix.Length(), true );
        if ( remainder.IsNULLOrEmpty() || ( !recursive && remainder.HasChar( '/' ) >= 0 ) )
            continue;
        if ( !VFS::CVFS::FilterValidation( LastPathSegment( path ), nameFilters ) )
            continue;
        if ( includeParentDirInName )
            outputList.push_back( CORE::CombinePath( mountLocation, path ).ReplaceChar( '\\', '/' ) + '/' );
        else
            outputList.push_back( remainder + '/' );
    }
}

/*-------------------------------------------------------------------------*/

bool 
CZIPArchive::GetFileMetaData( const VFS::CString& filePath      ,
                              CORE::CResourceMetaData& metaData ) const
{GUCEF_TRACE;

    metaData.Clear();
    
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CZIPArchive: request for file size for file: " +  filePath );
    
    if ( GUCEF_NULL != m_zipRoot )
    {
        // Get uncompressed size too
        ZZIP_STAT zstat;
        if ( ZZIP_NO_ERROR != zzip_dir_stat( m_zipRoot, filePath.C_String(), &zstat, ZZIP_CASEINSENSITIVE ) )
            return false;

        metaData.resourceExists = true;
        metaData.resourceSizeInBytes = zstat.st_size;
        metaData.hasResourceSizeInBytes = true;
        metaData.name = zstat.d_name;
        metaData.hasName = true;

        return true;
    }

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CZIPArchive::FileExists( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    ZZIP_STAT zstat;
    int res = zzip_dir_stat( m_zipRoot, filePath.C_String(), &zstat, ZZIP_CASEINSENSITIVE );

    return (res == ZZIP_NO_ERROR);
}

/*-------------------------------------------------------------------------*/

bool 
CZIPArchive::DirExists( const VFS::CString& dirPath ) const
{GUCEF_TRACE;

    // the root of the archive is a folder of it
    if ( GUCEF_NULL != m_zipRoot && NormalizeZipPath( dirPath ).IsNULLOrEmpty() )
        return true;

    // also the folders that only exist in the paths of files, which have no entry of their own
    if ( m_lowercaseDirs.find( NormalizeZipPath( dirPath ).Lowercase() ) != m_lowercaseDirs.end() )
        return true;

    ZZIP_STAT zstat;
    int res = zzip_dir_stat( m_zipRoot, dirPath.C_String(), &zstat, ZZIP_CASEINSENSITIVE );

    return (res == ZZIP_NO_ERROR);
}

/*-------------------------------------------------------------------------*/

VFS::UInt64
CZIPArchive::GetFileSize( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_zipRoot )
    {
        // Get uncompressed size too
        ZZIP_STAT zstat;
        if ( ZZIP_NO_ERROR != zzip_dir_stat( m_zipRoot, filePath.C_String(), &zstat, ZZIP_CASEINSENSITIVE ) )
            return 0;

        return zstat.st_size;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

CORE::CDateTime
CZIPArchive::GetFileModificationTime( const VFS::CString& filePath ) const
{
    // @todo: makeme
    return CORE::CDateTime();
}

/*-------------------------------------------------------------------------*/

CORE::IOAccessPtr
CZIPArchive::LoadFile( const VFS::CString& file      ,
                       const VFS::UInt32 memLoadSize ) const
{GUCEF_TRACE;

    // Check for failed archive
    if ( GUCEF_NULL == m_zipRoot ) 
        return CORE::IOAccessPtr();

    // Get non const access, no worries, it wont be changed
    ZZIP_DIR* zipRoot = const_cast< ZZIP_DIR* >( m_zipRoot );

    // opening reads the entry through the handle that the open files share
    MT::CMutex& zipLock = const_cast< MT::CMutex& >( m_zipLock );
    MT::CScopeMutex lock( zipLock );

    // Format not used here (always binary)
    ZZIP_FILE* zipFile = zzip_file_open( zipRoot, file.C_String(), ZZIP_ONLYZIP | ZZIP_CASELESS );
    if ( GUCEF_NULL == zipFile )
    {
        int zerr = zzip_error( zipRoot );
        VFS::CString zzDesc = getZzipErrorDescription( (zzip_error_t)zerr );
        GUCEF_SYSTEM_LOG( 0, m_archiveName + ": - Unable to open file " + file + ", error was '" + zzDesc + "'" );

        // return null pointer
        return CORE::IOAccessPtr();
    }

    // Get uncompressed size too
    ZZIP_STAT zstat;
    zzip_dir_stat( zipRoot, file.C_String(), &zstat, ZZIP_CASEINSENSITIVE );

    CORE::IOAccessPtr fileAccess( GUCEF_NEW CZipIOAccess( zipFile, zstat.st_size, zipLock, zipRoot, file ) );

    // We will not load anything in memory for now (ignore memLoadSize)
    return fileAccess;
}

/*-------------------------------------------------------------------------*/

VFS::CString
CZIPArchive::GetFileHash( const VFS::CString& file ) const
{GUCEF_TRACE;

    CORE::IOAccessPtr fileAccess = LoadFile( file, 102400 );
    if ( !fileAccess.IsNULL() )
    {
        VFS::UInt8 digest[ 16 ];
        if ( 0 != CORE::md5fromfile( fileAccess->CStyleAccess() ,
                                     digest                     ) )
        {
            fileAccess.Unlink();

            char md5_str[ 48 ];
            CORE::md5tostring( digest, md5_str );
            VFS::CString md5Str;
            md5Str.Set( md5_str, 48 );
            return md5Str;
        }

        fileAccess.Unlink();
    }
    return VFS::CString();
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CZIPArchive::GetArchiveName( void ) const
{GUCEF_TRACE;

    return m_archiveName;
}

/*-------------------------------------------------------------------------*/

bool
CZIPArchive::IsWriteable( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CZIPArchive::CheckZzipError( int zzipError                 ,
                             const VFS::CString& operation ) const
{GUCEF_TRACE;

    if ( zzipError != ZZIP_NO_ERROR )
    {
        VFS::CString errorMsg = getZzipErrorDescription( static_cast<zzip_error_t>( zzipError ) );
        GUCEF_ERROR_LOG( 0, "Archive " + m_archiveName + ": - error whilst " + operation + ": " + errorMsg );
    }
}

/*-------------------------------------------------------------------------*/

void
CZIPArchive::CacheEntries( void )
{GUCEF_TRACE;

    // Cache names
    ZZIP_DIRENT zzipEntry;
    while ( zzip_dir_read( m_zipRoot, &zzipEntry ) )
    {
        TZipEntry info;

        // Get the entry name
        info.path = zzipEntry.d_name;

        // Get sizes
        info.compressedSize = static_cast<size_t>(zzipEntry.d_csize);
        info.uncompressedSize = static_cast<size_t>(zzipEntry.st_size);

        // Check for folder entries
        VFS::CString filename = CORE::ExtractFilename( info.path );
        if ( filename.Length() == 0 )
        {
            info.compressedSize = 0;
            info.isDir = true;
        }
        else
        {
            info.isDir = false;
        }

        m_fileList.push_back( info );

        // the folders of the entry: those above it, and itself when it is one
        CORE::CString folder = NormalizeZipPath( info.path );
        if ( !info.isDir )
            folder = ParentPath( folder );
        while ( !folder.IsNULLOrEmpty() && m_dirs.find( folder ) == m_dirs.end() )
        {
            m_dirs.insert( folder );
            m_lowercaseDirs.insert( folder.Lowercase() );
            folder = ParentPath( folder );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CZIPArchive::LoadArchive( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    // We do not support writable ZIP archives
    if ( settings.GetWriteableRequested() ) 
        return false;

    if ( GUCEF_NULL == m_zipRoot )
    {
        zzip_error_t zzipError;
        m_zipRoot = zzip_dir_open( settings.GetActualArchivePath().C_String(), &zzipError );
        CheckZzipError( zzipError, "opening archive" );

        if ( GUCEF_NULL == m_zipRoot )
        {
            return false;
        }

        m_archiveName = settings.GetArchiveName();
        m_archivePath = settings.GetArchivePath();

        CacheEntries();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CZIPArchive::LoadFromResource( const VFS::CString& archiveName       ,
                               const VFS::CString& archivePath       ,
                               VFS::TBasicVfsResourcePtr vfsResource ,
                               const bool writeableRequest           )
{GUCEF_TRACE;

    m_loadFailureReason.Clear();

    // We do not support writable ZIP archives
    if ( writeableRequest )
        return false;

    if ( GUCEF_NULL != m_zipRoot )
        return true;

    // no reason is given when the resource cannot be used at all: only a zip that is read and found wrong is damaged
    if ( vfsResource.IsNULL() )
        return false;
    CORE::IOAccessPtr access = vfsResource->GetAccess();
    if ( access.IsNULL() || !access->IsValid() )
        return false;

    const CORE::UInt32 key = zipResourceTable.Add( vfsResource, access.GetPointerAlways() );
    const CORE::CString resourceName = CORE::CString( ZipResourceKeyPrefix ) + CORE::UInt32ToString( key );

    // from here the table holds the resource, and gives it up when zziplib closes the zip
    zzip_error_t zzipError = ZZIP_NO_ERROR;
    {
        MT::CScopeMutex lock( m_zipLock );
        m_zipRoot = zzip_dir_open_ext_io( resourceName.C_String(), &zzipError, GUCEF_NULL, &zipResourceIo );
    }
    if ( GUCEF_NULL == m_zipRoot )
    {
        // when zziplib did not get to open the zip the table still has the resource
        zipResourceTable.Remove( key );

        if ( ZZIP_DIR_OPEN != zzipError )
        {
            m_loadFailureReason = "\"" + archiveName + "\" is not a zip archive that can be read: " + getZzipErrorDescription( zzipError ) +
                                  " (zziplib error " + CORE::Int32ToString( (CORE::Int32) zzipError ) + ")";
        }
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CZIPArchive: Failed to load \"" << archiveName << "\" from a resource, zziplib error: " << (CORE::Int32) zzipError );
        return false;
    }

    m_resource = vfsResource;
    m_resourceKey = key;
    m_archiveName = archiveName;
    m_archivePath = archivePath;
    CacheEntries();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CZIPArchive::LoadArchive( const VFS::CString& archiveName       ,
                          VFS::TBasicVfsResourcePtr vfsResource ,
                          const bool writeableRequest           )
{GUCEF_TRACE;

    return LoadFromResource( archiveName, archiveName, vfsResource, writeableRequest );
}

/*-------------------------------------------------------------------------*/

bool
CZIPArchive::LoadArchive( const VFS::CArchiveSettings& settings ,
                          VFS::TBasicVfsResourcePtr vfsResource )
{GUCEF_TRACE;

    return LoadFromResource( settings.GetArchiveName(), settings.GetArchivePath(), vfsResource, settings.GetWriteableRequested() );
}

/*-------------------------------------------------------------------------*/

bool
CZIPArchive::CanLoadFromResource( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CZIPArchive::GetLastLoadFailureReason( void ) const
{GUCEF_TRACE;

    return m_loadFailureReason;
}

/*-------------------------------------------------------------------------*/

bool
CZIPArchive::UnloadArchive( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_zipRoot )
    {
        MT::CScopeMutex lock( m_zipLock );
        zzip_dir_close( m_zipRoot );
        m_zipRoot = GUCEF_NULL;

        m_fileList.clear();        m_dirs.clear();        m_lowercaseDirs.clear();
        // the table lets go of the resource when zziplib closed the zip, which is at the last member that was open when the zip has one
        m_resource.Unlink();
        m_resourceKey = 0;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const VFS::CString& 
CZIPArchive::GetType( void ) const
{GUCEF_TRACE;

    return ZipArchiveTypeName;
}

/*-------------------------------------------------------------------------*/

void
CZIPArchive::DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const
{GUCEF_TRACE;

    delete objectToBeDestroyed;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ZIP */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
