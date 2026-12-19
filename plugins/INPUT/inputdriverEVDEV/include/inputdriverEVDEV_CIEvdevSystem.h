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

#ifndef GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H
#define GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The calls of the operating system the evdev driver makes: file descriptors of event nodes, ioctl, the watch of the
 *  device directory, the monotonic clock and the environment. The driver makes every call through this interface, so
 *  tests replace the system with recorded devices.
 *
 *  Errors are returned as the negative errno value.
 */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CIEvdevSystem
{
    public:

    typedef CString::StringVector TStringVector;

    CIEvdevSystem( void );
    virtual ~CIEvdevSystem();

    /** Opens an event node, non-blocking; the file descriptor or -errno */
    virtual Int32 Open( const CString& path, const bool readWrite ) = 0;

    virtual void Close( const Int32 fd ) = 0;

    /** Reads what is queued, up to size bytes; the number of bytes, -EAGAIN when nothing is queued, -ENODEV when the device is gone */
    virtual Int32 Read( const Int32 fd, void* buffer, const UInt32 size ) = 0;

    /** The number of bytes written or -errno */
    virtual Int32 Write( const Int32 fd, const void* buffer, const UInt32 size ) = 0;

    /** An ioctl request on the file descriptor; its result (0 or more) or -errno */
    virtual Int32 Ioctl( const Int32 fd, const UInt64 request, void* argument ) = 0;

    /** The names of the entries of a directory */
    virtual bool ListDirectory( const CString& path, TStringVector& names ) = 0;

    /** Starts to watch a directory for entries that are made, change their attributes or go; a handle or -errno */
    virtual Int32 WatchDirectory( const CString& path ) = 0;

    /** The entries made or changed and those removed since the last call; false when the watch failed */
    virtual bool ReadDirectoryChanges( const Int32 watch, TStringVector& madeOrChanged, TStringVector& removed ) = 0;

    virtual void StopWatching( const Int32 watch ) = 0;

    /** The time of the clock the event time stamps are on */
    virtual UInt64 GetMonotonicTimeInMicroseconds( void ) = 0;

    /** The value of an environment variable, empty when it is not set */
    virtual CString GetEnvironmentVariable( const CString& name ) = 0;

    /** The text of an errno value for logs */
    virtual CString DescribeError( const Int32 errorNumber ) = 0;

    private:

    CIEvdevSystem( const CIEvdevSystem& src );              /**< not implemented */
    CIEvdevSystem& operator=( const CIEvdevSystem& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EVDEV */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H ? */
