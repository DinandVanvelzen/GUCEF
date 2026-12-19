/*
 *  inputdriverEVDEV: GUCEF input driver for gamepads and joysticks through the event devices of Linux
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

#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <dirent.h>
#include <sys/ioctl.h>
#include <sys/inotify.h>

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "inputdriverEVDEV_CEvdevSystem.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace EVDEV {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEvdevSystem::CEvdevSystem( void )
    : CIEvdevSystem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEvdevSystem::~CEvdevSystem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32
CEvdevSystem::Open( const CString& path, const bool readWrite )
{GUCEF_TRACE;

    const int fd = ::open( path.C_String(), ( readWrite ? O_RDWR : O_RDONLY ) | O_NONBLOCK | O_CLOEXEC );
    return fd >= 0 ? (Int32) fd : -(Int32) errno;
}

/*-------------------------------------------------------------------------*/

void
CEvdevSystem::Close( const Int32 fd )
{GUCEF_TRACE;

    if ( fd >= 0 )
        ::close( fd );
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevSystem::Read( const Int32 fd, void* buffer, const UInt32 size )
{GUCEF_TRACE;

    const ssize_t result = ::read( fd, buffer, size );
    return result >= 0 ? (Int32) result : -(Int32) errno;
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevSystem::Write( const Int32 fd, const void* buffer, const UInt32 size )
{GUCEF_TRACE;

    const ssize_t result = ::write( fd, buffer, size );
    return result >= 0 ? (Int32) result : -(Int32) errno;
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevSystem::Ioctl( const Int32 fd, const UInt64 request, void* argument )
{GUCEF_TRACE;

    const int result = ::ioctl( fd, (unsigned long) request, argument );
    return result >= 0 ? (Int32) result : -(Int32) errno;
}

/*-------------------------------------------------------------------------*/

bool
CEvdevSystem::ListDirectory( const CString& path, TStringVector& names )
{GUCEF_TRACE;

    names.clear();
    DIR* directory = ::opendir( path.C_String() );
    if ( GUCEF_NULL == directory )
        return false;
    struct dirent* entry = GUCEF_NULL;
    while ( GUCEF_NULL != ( entry = ::readdir( directory ) ) )
    {
        if ( '.' != entry->d_name[ 0 ] )
            names.push_back( CString( entry->d_name ) );
    }
    ::closedir( directory );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevSystem::WatchDirectory( const CString& path )
{GUCEF_TRACE;

    const int fd = ::inotify_init1( IN_NONBLOCK | IN_CLOEXEC );
    if ( fd < 0 )
        return -(Int32) errno;
    if ( ::inotify_add_watch( fd, path.C_String(), IN_CREATE | IN_ATTRIB | IN_DELETE | IN_MOVED_FROM | IN_MOVED_TO ) < 0 )
    {
        const Int32 error = errno;
        ::close( fd );
        return -error;
    }
    return (Int32) fd;
}

/*-------------------------------------------------------------------------*/

bool
CEvdevSystem::ReadDirectoryChanges( const Int32 watch, TStringVector& madeOrChanged, TStringVector& removed )
{GUCEF_TRACE;

    madeOrChanged.clear();
    removed.clear();
    if ( watch < 0 )
        return false;

    // an inotify record is followed by its name; the buffer is aligned for the records
    union
    {
        struct inotify_event alignment;
        char bytes[ 4096 ];
    } buffer;

    while ( true )
    {
        const ssize_t length = ::read( watch, buffer.bytes, sizeof( buffer.bytes ) );
        if ( length < 0 )
            return EAGAIN == errno || EWOULDBLOCK == errno;
        if ( 0 == length )
            return true;

        ssize_t offset = 0;
        while ( offset + (ssize_t) sizeof( struct inotify_event ) <= length )
        {
            const struct inotify_event* record = reinterpret_cast< const struct inotify_event* >( buffer.bytes + offset );
            if ( record->len > 0 )
            {
                const CString name( record->name );
                if ( 0 != ( record->mask & ( IN_DELETE | IN_MOVED_FROM ) ) )
                    removed.push_back( name );
                else
                if ( 0 != ( record->mask & ( IN_CREATE | IN_ATTRIB | IN_MOVED_TO ) ) )
                    madeOrChanged.push_back( name );
            }
            offset += (ssize_t) sizeof( struct inotify_event ) + (ssize_t) record->len;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CEvdevSystem::StopWatching( const Int32 watch )
{GUCEF_TRACE;

    if ( watch >= 0 )
        ::close( watch );
}

/*-------------------------------------------------------------------------*/

UInt64
CEvdevSystem::GetMonotonicTimeInMicroseconds( void )
{GUCEF_TRACE;

    struct timespec now;
    if ( 0 != ::clock_gettime( CLOCK_MONOTONIC, &now ) )
        return 0;
    return (UInt64) now.tv_sec * 1000000 + (UInt64) now.tv_nsec / 1000;
}

/*-------------------------------------------------------------------------*/

CString
CEvdevSystem::GetEnvironmentVariable( const CString& name )
{GUCEF_TRACE;

    return CORE::GetEnv( name );
}

/*-------------------------------------------------------------------------*/

CString
CEvdevSystem::DescribeError( const Int32 errorNumber )
{GUCEF_TRACE;

    return CString( ::strerror( errorNumber < 0 ? -errorNumber : errorNumber ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EVDEV */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
