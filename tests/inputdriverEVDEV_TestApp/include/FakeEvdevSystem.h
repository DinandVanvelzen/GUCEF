/*
 *  inputdriverEVDEV_TestApp: GUCEF test application for the evdev input driver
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

#ifndef GUCEF_INPUT_EVDEV_TESTAPP_FAKEEVDEVSYSTEM_H
#define GUCEF_INPUT_EVDEV_TESTAPP_FAKEEVDEVSYSTEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_EVDEV_TESTAPP_FAKEEVDEVNODE_H
#include "FakeEvdevNode.h"
#define GUCEF_INPUT_EVDEV_TESTAPP_FAKEEVDEVNODE_H
#endif /* GUCEF_INPUT_EVDEV_TESTAPP_FAKEEVDEVNODE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The operating system of a test: a device directory with fake event nodes, a watch of it whose changes the test
 *  queues, a manual clock and an environment of its own.
 */
class CFakeEvdevSystem : public INPUT::EVDEV::CIEvdevSystem
{
    public:

    static const char* DirectoryPath;

    CFakeEvdevSystem( void );
    virtual ~CFakeEvdevSystem();

    /** The system owns the node; it is listed in the directory */
    CFakeEvdevNode* AddNode( CFakeEvdevNode* node );

    /** A directory entry that is no event node ("js0", "by-id") */
    void AddOtherEntry( const CORE::CString& name );

    /** The node goes: reads fail with ENODEV, the directory no longer lists it and the watch reports it as removed */
    void RemoveNode( const CORE::CString& name );

    void QueueMadeOrChanged( const CORE::CString& name );
    void QueueRemoved( const CORE::CString& name );

    void SetWatchFails( bool watchFails );
    void SetEnvironmentValue( const CORE::CString& name, const CORE::CString& value );
    void SetTime( UInt64 timeInMicroseconds );

    UInt32 GetOpenFileCount( void ) const;
    UInt32 GetOpenCountOf( const CORE::CString& name ) const;
    bool IsOpen( const CORE::CString& name ) const;
    bool IsWatching( void ) const;

    virtual Int32 Open( const CORE::CString& path, const bool readWrite ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Close( const Int32 fd ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Int32 Read( const Int32 fd, void* buffer, const UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Int32 Write( const Int32 fd, const void* buffer, const UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Int32 Ioctl( const Int32 fd, const UInt64 request, void* argument ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ListDirectory( const CORE::CString& path, TStringVector& names ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Int32 WatchDirectory( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ReadDirectoryChanges( const Int32 watch, TStringVector& madeOrChanged, TStringVector& removed ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void StopWatching( const Int32 watch ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetMonotonicTimeInMicroseconds( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetEnvironmentVariable( const CORE::CString& name ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString DescribeError( const Int32 errorNumber ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::vector< CFakeEvdevNode* > TNodeVector;
    typedef GUCEF::map< Int32, CFakeEvdevNode* > TFileMap;
    typedef GUCEF::map< CORE::CString, CORE::CString > TEnvironmentMap;
    typedef GUCEF::map< CORE::CString, UInt32 > TCountMap;

    CFakeEvdevNode* FindListedNode( const CORE::CString& name ) const;
    CFakeEvdevNode* FindFile( const Int32 fd ) const;

    TNodeVector m_nodes;
    TNodeVector m_listedNodes;
    TStringVector m_otherEntries;
    TFileMap m_files;
    TCountMap m_openCounts;
    Int32 m_nextFd;
    TStringVector m_madeOrChanged;
    TStringVector m_removed;
    bool m_watchFails;
    bool m_isWatching;
    TEnvironmentMap m_environment;
    UInt64 m_time;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_EVDEV_TESTAPP_FAKEEVDEVSYSTEM_H ? */
