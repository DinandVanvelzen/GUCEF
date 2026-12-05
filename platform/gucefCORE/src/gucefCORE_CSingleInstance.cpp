/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

  #include <windows.h>
  #undef min
  #undef max

#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

  #include <errno.h>
  #include <fcntl.h>
  #include <unistd.h>
  #include <sys/types.h>
  #include <sys/stat.h>
  #include <sys/file.h>

#endif

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CSYSTEMUTCCLOCK_H
#include "gucefCORE_CSystemUtcClock.h"
#define GUCEF_CORE_CSYSTEMUTCCLOCK_H
#endif /* GUCEF_CORE_CSYSTEMUTCCLOCK_H ? */

#include "gucefCORE_CSingleInstance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The start of every record */
static const char* const RecordMagic = "GSI1";

/** The longest name of a program that is used in a file name */
static const UInt32 MaxNameLength = 100;

/*-------------------------------------------------------------------------*/

static Int64
NowUtcMs( void )
{GUCEF_TRACE;

    CSystemUtcClock clock;
    return clock.GetUtcTimeInMs();
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

static HANDLE
OpenNative( const CString& path, DWORD disposition )
{GUCEF_TRACE;

    std::wstring widePath = ToWString( path );
    return ::CreateFileW( widePath.c_str()                                          ,
                          GENERIC_READ | GENERIC_WRITE                              ,
                          FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE    ,
                          NULL                                                      ,
                          disposition                                               ,
                          FILE_ATTRIBUTE_NORMAL                                     ,
                          NULL                                                      );
}

/*-------------------------------------------------------------------------*/

/** Locks the first byte of a file: the lock of a program that is gone is released by the system */
static bool
LockNative( HANDLE file, bool wait )
{GUCEF_TRACE;

    OVERLAPPED overlapped;
    memset( &overlapped, 0, sizeof( overlapped ) );
    DWORD flags = LOCKFILE_EXCLUSIVE_LOCK;
    if ( !wait )
        flags |= LOCKFILE_FAIL_IMMEDIATELY;
    return TRUE == ::LockFileEx( file, flags, 0, 1, 0, &overlapped );
}

/*-------------------------------------------------------------------------*/

static void
UnlockNative( HANDLE file )
{GUCEF_TRACE;

    OVERLAPPED overlapped;
    memset( &overlapped, 0, sizeof( overlapped ) );
    ::UnlockFileEx( file, 0, 1, 0, &overlapped );
}

/*-------------------------------------------------------------------------*/

/** The size of a file, -1 when it is not there */
static Int64
SizeOfNative( const CString& path )
{GUCEF_TRACE;

    std::wstring widePath = ToWString( path );
    WIN32_FILE_ATTRIBUTE_DATA data;
    if ( !::GetFileAttributesExW( widePath.c_str(), GetFileExInfoStandard, &data ) )
        return -1;
    return ( (Int64) data.nFileSizeHigh << 32 ) | (Int64) data.nFileSizeLow;
}

#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

/** The size of a file, -1 when it is not there */
static Int64
SizeOfNative( const CString& path )
{GUCEF_TRACE;

    struct stat info;
    if ( 0 != ::stat( path.C_String(), &info ) )
        return -1;
    return (Int64) info.st_size;
}

/*-------------------------------------------------------------------------*/

/** Writes all of the bytes; false when that did not work */
static bool
WriteAllNative( int fd, const char* data, UInt32 size )
{GUCEF_TRACE;

    UInt32 done = 0;
    while ( done < size )
    {
        ssize_t written = ::write( fd, data + done, size - done );
        if ( written < 0 )
        {
            if ( EINTR == errno )
                continue;
            return false;
        }
        done += (UInt32) written;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Takes the lock of a file, waiting for it when asked to */
static bool
LockNative( int fd, bool wait )
{GUCEF_TRACE;

    for ( ;; )
    {
        if ( 0 == ::flock( fd, wait ? LOCK_EX : ( LOCK_EX | LOCK_NB ) ) )
            return true;
        if ( EINTR != errno )
            return false;
    }
}

#else

/** The size of a file, -1 when it is not there: this platform has no single instance support, so there is no command file */
static Int64
SizeOfNative( const CString& path )
{GUCEF_TRACE;

    return -1;
}

#endif

/*-------------------------------------------------------------------------*/

static bool
IsDigit( char c )
{
    return c >= '0' && c <= '9';
}

/*-------------------------------------------------------------------------*/

/** Reads a decimal number at the position; false when there is none or it does not fit */
static bool
ReadNumber( const char* data, UInt32 size, UInt32& pos, UInt64& value )
{
    if ( pos >= size || !IsDigit( data[ pos ] ) )
        return false;
    value = 0;
    UInt32 digits = 0;
    while ( pos < size && IsDigit( data[ pos ] ) )
    {
        if ( ++digits > 18 )
            return false;
        value = value * 10 + (UInt64) ( data[ pos ] - '0' );
        ++pos;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSingleInstance::CSingleInstance( const CString& name, const CString& lockFolderNativePath )
    : m_name( MakeFileSafeName( name ) )
    , m_folder( lockFolderNativePath )
    , m_lockFilePath()
    , m_commandFilePath()
    , m_folderGiven( !lockFolderNativePath.IsNULLOrEmpty() )
    , m_folderReady( false )
    , m_isPrimary( false )
    , m_lockHandle( -1 )
    , m_primaryStartUtcMs( 0 )
    , m_readBuffer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSingleInstance::~CSingleInstance()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

CString
CSingleInstance::MakeFileSafeName( const CString& name )
{GUCEF_TRACE;

    CString result;
    const UInt32 byteLength = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    const char* p = name.C_String();
    for ( UInt32 i=0; i<byteLength && i<MaxNameLength; ++i )
    {
        const char c = p[ i ];
        const bool plain = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || IsDigit( c ) || '.' == c || '-' == c || '_' == c;
        result.Append( plain ? &c : "_", 1 );
    }
    if ( result.IsNULLOrEmpty() || "." == result || ".." == result )
        return "instance";
    return result;
}

/*-------------------------------------------------------------------------*/

CString
CSingleInstance::MakeRecord( Int64 utcTimeInMs, const CProcess::TStringVector& args )
{GUCEF_TRACE;

    // GSI1 <time> <count> <length of each argument>\n<the arguments one after the other>\n
    CString record = RecordMagic;
    record += ' ';
    record += Int64ToString( utcTimeInMs );
    record += ' ';
    record += UInt64ToString( (UInt64) args.size() );
    for ( size_t i=0; i<args.size(); ++i )
    {
        record += ' ';
        record += UInt64ToString( args[ i ].ByteSize() > 0 ? args[ i ].ByteSize() - 1 : 0 );
    }
    record += '\n';
    for ( size_t i=0; i<args.size(); ++i )
        record += args[ i ];
    record += '\n';
    return record;
}

/*-------------------------------------------------------------------------*/

bool
CSingleInstance::EnsureFolder( void )
{GUCEF_TRACE;

    if ( m_folderReady )
        return true;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN ) )

    if ( !m_folderGiven )
    {
        // the runtime folder of the session belongs to the user and nobody else can use it
        CString runtimeDir = GetEnv( "XDG_RUNTIME_DIR" );
        if ( !runtimeDir.IsNULLOrEmpty() && DirExists( runtimeDir ) )
        {
            m_folder = runtimeDir;
        }
        else
        {
            CString userKey;
            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
            userKey = MakeFileSafeName( GetCurrentUserName() );
            #else
            userKey = UInt64ToString( (UInt64) ::geteuid() );
            #endif
            const CString folder = CombinePath( TempDir(), "gucef-instances-" + userKey );
            if ( !DirExists( folder ) )
            {
                CString problem;
                if ( !CreateOwnerOnlyDirectory( folder, problem ) && !DirExists( folder ) )
                {
                    GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CSingleInstance: Cannot make the folder " << folder << ": " << problem );
                    return false;
                }
            }
            #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
            // a folder that somebody else made first (or a link to one) is not trusted with the command lines of this user
            struct stat info;
            if ( 0 != ::lstat( folder.C_String(), &info ) || !S_ISDIR( info.st_mode ) || info.st_uid != ::geteuid() || 0 != ( info.st_mode & 0077 ) )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CSingleInstance: The folder " << folder << " is not a folder of this user alone: it is not used" );
                return false;
            }
            #endif
            m_folder = folder;
        }
    }
    else
    {
        if ( !DirExists( m_folder ) )
        {
            if ( !CreatePathDirectories( CombinePath( m_folder, "x" ) ) || !DirExists( m_folder ) )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CSingleInstance: Cannot make the folder " << m_folder );
                return false;
            }
        }
    }

    m_lockFilePath = CombinePath( m_folder, m_name + ".lock" );
    m_commandFilePath = CombinePath( m_folder, m_name + ".cmd" );
    m_folderReady = true;
    return true;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

const CString&
CSingleInstance::GetLockFilePath( void ) const
{GUCEF_TRACE;

    return m_lockFilePath;
}

/*-------------------------------------------------------------------------*/

const CString&
CSingleInstance::GetCommandFilePath( void ) const
{GUCEF_TRACE;

    return m_commandFilePath;
}

/*-------------------------------------------------------------------------*/

bool
CSingleInstance::IsPrimary( void ) const
{GUCEF_TRACE;

    return m_isPrimary;
}

/*-------------------------------------------------------------------------*/

bool
CSingleInstance::TryBecomePrimary( void )
{GUCEF_TRACE;

    if ( m_isPrimary )
        return true;
    if ( !EnsureFolder() )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    HANDLE file = OpenNative( m_lockFilePath, OPEN_ALWAYS );
    if ( INVALID_HANDLE_VALUE == file )
        return false;
    if ( !LockNative( file, false ) )
    {
        ::CloseHandle( file );
        return false;
    }
    m_lockHandle = (Int64) (INT_PTR) file;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    // close on exec: a program that this one starts must not keep the lock of this instance
    int fd = ::open( m_lockFilePath.C_String(), O_RDWR | O_CREAT | O_CLOEXEC, 0600 );
    if ( fd < 0 )
        return false;
    if ( !LockNative( fd, false ) )
    {
        ::close( fd );
        return false;
    }
    m_lockHandle = (Int64) fd;

    #else

    return false;

    #endif

    m_primaryStartUtcMs = NowUtcMs();
    m_isPrimary = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSingleInstance::Release( void )
{GUCEF_TRACE;

    if ( !m_isPrimary )
        return;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    HANDLE file = (HANDLE) (INT_PTR) m_lockHandle;
    UnlockNative( file );
    ::CloseHandle( file );

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    // the lock file stays: removing it would let two instances lock two different files of one name
    ::close( (int) m_lockHandle );

    #endif

    m_lockHandle = -1;
    m_isPrimary = false;
}

/*-------------------------------------------------------------------------*/

bool
CSingleInstance::ForwardArguments( const CProcess::TStringVector& args )
{GUCEF_TRACE;

    if ( args.size() > MaxArgumentsPerRecord || !EnsureFolder() )
        return false;

    const CString record = MakeRecord( NowUtcMs(), args );
    const UInt32 recordSize = record.ByteSize() > 0 ? record.ByteSize() - 1 : 0;
    if ( recordSize > MaxCommandFileSize )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    HANDLE file = OpenNative( m_commandFilePath, OPEN_ALWAYS );
    if ( INVALID_HANDLE_VALUE == file )
        return false;
    bool success = false;
    if ( LockNative( file, true ) )
    {
        LARGE_INTEGER zero;
        zero.QuadPart = 0;
        LARGE_INTEGER end;
        if ( ::SetFilePointerEx( file, zero, &end, FILE_END ) && end.QuadPart + (LONGLONG) recordSize <= (LONGLONG) MaxCommandFileSize )
        {
            DWORD written = 0;
            success = TRUE == ::WriteFile( file, record.C_String(), recordSize, &written, NULL ) && written == recordSize;
            if ( !success )
            {
                // do not leave a part of a record in front of the next one
                ::SetFilePointerEx( file, end, NULL, FILE_BEGIN );
                ::SetEndOfFile( file );
            }
        }
        UnlockNative( file );
    }
    ::CloseHandle( file );
    return success;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    int fd = ::open( m_commandFilePath.C_String(), O_RDWR | O_CREAT | O_CLOEXEC, 0600 );
    if ( fd < 0 )
        return false;
    bool success = false;
    if ( LockNative( fd, true ) )
    {
        // under the lock the end of the file is the end for good: the primary empties the file under the same lock
        off_t end = ::lseek( fd, 0, SEEK_END );
        if ( end >= 0 && (UInt64) end + recordSize <= (UInt64) MaxCommandFileSize )
        {
            success = WriteAllNative( fd, record.C_String(), recordSize );
            if ( !success )
            {
                // a part of a record in front of the next one would make that one unreadable
                if ( 0 != ::ftruncate( fd, end ) )
                    GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CSingleInstance: Cannot take back a part of a record" );
            }
        }
        ::flock( fd, LOCK_UN );
    }
    ::close( fd );
    return success;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CSingleInstance::ParseRecords( const char* data, UInt32 size, TArgumentsVector& received ) const
{GUCEF_TRACE;

    const UInt32 magicLength = (UInt32) strlen( RecordMagic );
    bool added = false;
    UInt32 pos = 0;
    while ( pos < size )
    {
        // header
        if ( size - pos < magicLength + 1 || 0 != memcmp( data + pos, RecordMagic, magicLength ) || ' ' != data[ pos + magicLength ] )
            break;
        pos += magicLength + 1;
        UInt64 utcMs = 0, count = 0;
        if ( !ReadNumber( data, size, pos, utcMs ) || pos >= size || ' ' != data[ pos ] )
            break;
        ++pos;
        if ( !ReadNumber( data, size, pos, count ) || count > MaxArgumentsPerRecord )
            break;
        GUCEF::vector< UInt32 > lengths;
        lengths.reserve( (size_t) count );
        bool good = true;
        UInt64 total = 0;
        for ( UInt64 i=0; i<count && good; ++i )
        {
            UInt64 length = 0;
            if ( pos >= size || ' ' != data[ pos ] )
            {
                good = false;
                break;
            }
            ++pos;
            good = ReadNumber( data, size, pos, length );
            total += length;
            if ( good && total > size )
                good = false;
            if ( good )
                lengths.push_back( (UInt32) length );
        }
        if ( !good || pos >= size || '\n' != data[ pos ] )
            break;
        ++pos;
        if ( total + 1 > (UInt64) ( size - pos ) || '\n' != data[ pos + total ] )
            break;

        // body: a record that a primary that is gone left behind is not a request of the person who is here now
        if ( (Int64) utcMs >= m_primaryStartUtcMs )
        {
            received.push_back( CProcess::TStringVector() );
            CProcess::TStringVector& args = received.back();
            UInt32 at = pos;
            for ( size_t i=0; i<lengths.size(); ++i )
            {
                CString argument;
                argument.Set( data + at, lengths[ i ], true );
                args.push_back( argument );
                at += lengths[ i ];
            }
            added = true;
        }
        pos += (UInt32) total + 1;
    }
    if ( pos < size )
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "CSingleInstance: The command file holds " << ( size - pos ) << " bytes that are not a record: dropped" );
    return added;
}

/*-------------------------------------------------------------------------*/

bool
CSingleInstance::PollForwardedArguments( TArgumentsVector& received )
{GUCEF_TRACE;

    if ( !m_isPrimary )
        return false;

    // idle: one look at the size
    if ( SizeOfNative( m_commandFilePath ) <= 0 )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    HANDLE file = OpenNative( m_commandFilePath, OPEN_EXISTING );
    if ( INVALID_HANDLE_VALUE == file )
        return false;
    UInt32 size = 0;
    if ( LockNative( file, true ) )
    {
        LARGE_INTEGER fileSize;
        if ( ::GetFileSizeEx( file, &fileSize ) && fileSize.QuadPart > 0 && fileSize.QuadPart <= (LONGLONG) MaxCommandFileSize )
        {
            m_readBuffer.resize( (size_t) fileSize.QuadPart );
            DWORD read = 0;
            if ( TRUE == ::ReadFile( file, &m_readBuffer[ 0 ], (DWORD) fileSize.QuadPart, &read, NULL ) )
                size = (UInt32) read;
        }
        // what was read is taken, what could not be read is not worth keeping either
        LARGE_INTEGER zero;
        zero.QuadPart = 0;
        ::SetFilePointerEx( file, zero, NULL, FILE_BEGIN );
        ::SetEndOfFile( file );
        UnlockNative( file );
    }
    ::CloseHandle( file );

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    int fd = ::open( m_commandFilePath.C_String(), O_RDWR | O_CLOEXEC );
    if ( fd < 0 )
        return false;
    UInt32 size = 0;
    if ( LockNative( fd, true ) )
    {
        struct stat info;
        if ( 0 == ::fstat( fd, &info ) && info.st_size > 0 && (UInt64) info.st_size <= (UInt64) MaxCommandFileSize )
        {
            m_readBuffer.resize( (size_t) info.st_size );
            UInt32 done = 0;
            while ( done < (UInt32) info.st_size )
            {
                ssize_t got = ::read( fd, &m_readBuffer[ done ], (size_t) info.st_size - done );
                if ( got < 0 && EINTR == errno )
                    continue;
                if ( got <= 0 )
                    break;
                done += (UInt32) got;
            }
            size = done;
        }
        // what was read is taken, what could not be read is not worth keeping either
        if ( 0 != ::ftruncate( fd, 0 ) )
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CSingleInstance: Cannot empty the command file" );
        ::flock( fd, LOCK_UN );
    }
    ::close( fd );

    #else

    UInt32 size = 0;

    #endif

    if ( 0 == size )
        return false;
    return ParseRecords( &m_readBuffer[ 0 ], size, received );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
