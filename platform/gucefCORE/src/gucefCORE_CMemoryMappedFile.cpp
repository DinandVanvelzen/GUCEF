/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_CORE_GUCEF_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_GUCEF_ESSENTIALS_H
#endif /* GUCEF_CORE_GUCEF_ESSENTIALS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
  #include <windows.h>
  #undef min
  #undef max
#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
  #include <unistd.h>
  #include <fcntl.h>
  #include <sys/types.h>
  #include <sys/stat.h>
  #include <sys/mman.h>
#endif

#include "gucefCORE_CMemoryMappedFile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

struct CMemoryMappedFile::SPlatformData
{
    HANDLE file;
    HANDLE mapping;

    SPlatformData( void ) : file( INVALID_HANDLE_VALUE ), mapping( GUCEF_NULL ) {}
};

#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

struct CMemoryMappedFile::SPlatformData
{
    int fd;

    SPlatformData( void ) : fd( -1 ) {}
};

#else

struct CMemoryMappedFile::SPlatformData
{
    int unused;

    SPlatformData( void ) : unused( 0 ) {}
};

#endif

/*-------------------------------------------------------------------------*/

CMemoryMappedFile::CView::CView( void* mappingBase  ,
                                 UInt64 mappingSize ,
                                 UInt64 delta       ,
                                 UInt64 size        ,
                                 UInt64 fileOffset  )
    : m_mappingBase( mappingBase )
    , m_mappingSize( mappingSize )
    , m_delta( delta )
    , m_size( size )
    , m_fileOffset( fileOffset )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMemoryMappedFile::CView::~CView()
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_mappingBase )
        return;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    ::UnmapViewOfFile( m_mappingBase );
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    ::munmap( m_mappingBase, (size_t) m_mappingSize );
    #endif
    m_mappingBase = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const void*
CMemoryMappedFile::CView::GetData( void ) const
{GUCEF_TRACE;

    return static_cast< const char* >( m_mappingBase ) + m_delta;
}

/*-------------------------------------------------------------------------*/

UInt64
CMemoryMappedFile::CView::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

UInt64
CMemoryMappedFile::CView::GetFileOffset( void ) const
{GUCEF_TRACE;

    return m_fileOffset;
}

/*-------------------------------------------------------------------------*/

void
CMemoryMappedFile::CView::PrefetchHint( void ) const
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    // PrefetchVirtualMemory exists from Windows 8 on and is not worth a dynamic lookup: the pages are faulted in on use
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    if ( GUCEF_NULL != m_mappingBase )
        ::madvise( m_mappingBase, (size_t) m_mappingSize, MADV_WILLNEED );
    #endif
}

/*-------------------------------------------------------------------------*/

void
CMemoryMappedFile::CView::DiscardHint( void ) const
{GUCEF_TRACE;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    // the mapping is read-only and file backed: the pages can always be read again from the file
    if ( GUCEF_NULL != m_mappingBase )
        ::madvise( m_mappingBase, (size_t) m_mappingSize, MADV_DONTNEED );
    #endif
}

/*-------------------------------------------------------------------------*/

CMemoryMappedFile::CMemoryMappedFile( void )
    : m_platform( GUCEF_NEW SPlatformData() )
    , m_fileSize( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMemoryMappedFile::~CMemoryMappedFile()
{GUCEF_TRACE;

    Close();
    GUCEF_DELETE m_platform;
    m_platform = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CMemoryMappedFile::Open( const CString& path )
{GUCEF_TRACE;

    Close();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // read sharing only: nobody else can write to the file while it is open
    std::wstring widePath = ToWString( path );
    HANDLE file = ::CreateFileW( widePath.c_str(), GENERIC_READ, FILE_SHARE_READ, GUCEF_NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, GUCEF_NULL );
    if ( INVALID_HANDLE_VALUE == file )
        return false;

    LARGE_INTEGER size;
    if ( !::GetFileSizeEx( file, &size ) || size.QuadPart < 0 )
    {
        ::CloseHandle( file );
        return false;
    }

    HANDLE mapping = GUCEF_NULL;
    if ( size.QuadPart > 0 )
    {
        mapping = ::CreateFileMappingW( file, GUCEF_NULL, PAGE_READONLY, 0, 0, GUCEF_NULL );
        if ( GUCEF_NULL == mapping )
        {
            ::CloseHandle( file );
            return false;
        }
    }
    m_platform->file = file;
    m_platform->mapping = mapping;
    m_fileSize = (UInt64) size.QuadPart;
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    int flags = O_RDONLY;
    #ifdef O_CLOEXEC
    flags |= O_CLOEXEC;
    #endif
    int fd = ::open( path.C_String(), flags );
    if ( fd < 0 )
        return false;

    struct stat info;
    if ( 0 != ::fstat( fd, &info ) || !S_ISREG( info.st_mode ) || info.st_size < 0 )
    {
        ::close( fd );
        return false;
    }
    m_platform->fd = fd;
    m_fileSize = (UInt64) info.st_size;
    return true;

    #else

    (void) path;
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

void
CMemoryMappedFile::Close( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    if ( GUCEF_NULL != m_platform->mapping )
        ::CloseHandle( m_platform->mapping );
    if ( INVALID_HANDLE_VALUE != m_platform->file )
        ::CloseHandle( m_platform->file );
    m_platform->mapping = GUCEF_NULL;
    m_platform->file = INVALID_HANDLE_VALUE;
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    if ( m_platform->fd >= 0 )
        ::close( m_platform->fd );
    m_platform->fd = -1;
    #endif
    m_fileSize = 0;
}

/*-------------------------------------------------------------------------*/

bool
CMemoryMappedFile::IsOpen( void ) const
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return INVALID_HANDLE_VALUE != m_platform->file;
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    return m_platform->fd >= 0;
    #else
    return false;
    #endif
}

/*-------------------------------------------------------------------------*/

UInt64
CMemoryMappedFile::GetFileSize( void ) const
{GUCEF_TRACE;

    return m_fileSize;
}

/*-------------------------------------------------------------------------*/

UInt64
CMemoryMappedFile::GetMappingGranularity( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    SYSTEM_INFO info;
    ::GetSystemInfo( &info );
    return info.dwAllocationGranularity;
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    long pageSize = ::sysconf( _SC_PAGESIZE );
    return pageSize > 0 ? (UInt64) pageSize : 4096;
    #else
    return 4096;
    #endif
}

/*-------------------------------------------------------------------------*/

CMemoryMappedFile::TViewPtr
CMemoryMappedFile::MapView( UInt64 offset, UInt64 size ) const
{GUCEF_TRACE;

    if ( !IsOpen() || size == 0 || offset > m_fileSize || size > m_fileSize - offset )
        return TViewPtr();

    // the system maps from a boundary of its granularity: start earlier and skip the bytes in front of the range
    const UInt64 granularity = GetMappingGranularity();
    const UInt64 delta = offset % granularity;
    const UInt64 mappingOffset = offset - delta;
    const UInt64 mappingSize = size + delta;

    // a size that does not fit the address space cannot be mapped
    if ( mappingSize != (UInt64) (size_t) mappingSize )
        return TViewPtr();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    void* base = ::MapViewOfFile( m_platform->mapping, FILE_MAP_READ, (DWORD) ( mappingOffset >> 32 ), (DWORD) ( mappingOffset & 0xFFFFFFFFu ), (SIZE_T) mappingSize );
    if ( GUCEF_NULL == base )
        return TViewPtr();
    return TViewPtr( GUCEF_NEW CView( base, mappingSize, delta, size, offset ) );

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    // a private mapping: nothing that this process does can write to the file through it
    void* base = ::mmap( GUCEF_NULL, (size_t) mappingSize, PROT_READ, MAP_PRIVATE, m_platform->fd, (off_t) mappingOffset );
    if ( MAP_FAILED == base )
        return TViewPtr();
    return TViewPtr( GUCEF_NEW CView( base, mappingSize, delta, size, offset ) );

    #else

    return TViewPtr();

    #endif
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
