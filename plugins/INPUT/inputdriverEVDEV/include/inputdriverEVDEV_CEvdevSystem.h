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

#ifndef GUCEF_INPUT_EVDEV_CEVDEVSYSTEM_H
#define GUCEF_INPUT_EVDEV_CEVDEVSYSTEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H
#include "inputdriverEVDEV_CIEvdevSystem.h"
#define GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H
#endif /* GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H ? */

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

/** The calls of the evdev driver made to Linux: open, read, write, ioctl, inotify and clock_gettime */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CEvdevSystem : public CIEvdevSystem
{
    public:

    CEvdevSystem( void );
    virtual ~CEvdevSystem() GUCEF_VIRTUAL_OVERRIDE;

    virtual Int32 Open( const CString& path, const bool readWrite ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Close( const Int32 fd ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Int32 Read( const Int32 fd, void* buffer, const UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Int32 Write( const Int32 fd, const void* buffer, const UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Int32 Ioctl( const Int32 fd, const UInt64 request, void* argument ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ListDirectory( const CString& path, TStringVector& names ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Int32 WatchDirectory( const CString& path ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ReadDirectoryChanges( const Int32 watch, TStringVector& madeOrChanged, TStringVector& removed ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void StopWatching( const Int32 watch ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetMonotonicTimeInMicroseconds( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CString GetEnvironmentVariable( const CString& name ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CString DescribeError( const Int32 errorNumber ) GUCEF_VIRTUAL_OVERRIDE;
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

#endif /* GUCEF_INPUT_EVDEV_CEVDEVSYSTEM_H ? */
