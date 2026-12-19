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
#include <time.h>
#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "inputdriverEVDEV_CEvdevGamepadManager.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CEvdevGamepadManager::DefaultDevicePath = "/dev/input";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Orders node names by length first, so event2 comes before event10 */
bool
IsNodeNameBefore( const CString& left, const CString& right )
{GUCEF_TRACE;

    if ( left.Length() != right.Length() )
        return left.Length() < right.Length();
    return left < right;
}

/*-------------------------------------------------------------------------*/

const char*
DescribeLayoutSource( const CEvdevDevice& device )
{GUCEF_TRACE;

    if ( !device.IsGamepad() )
        return "raw joystick";
    TGamepadDescriptorC descriptor;
    device.FillDescriptor( descriptor );
    return GAMEPADLAYOUTSOURCE_DATABASE == descriptor.layoutSource ? "gamepad, mapping of the database" : "gamepad, kernel layout";
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEvdevGamepadManager::CEvdevGamepadManager( CIEvdevSystem* system, const bool ownsSystem )
    : m_system( system )
    , m_ownsSystem( ownsSystem )
    , m_devicePath( DefaultDevicePath )
    , m_mappingDatabase( GUCEF_NULL )
    , m_hotPlugEnabled( true )
    , m_filter()
    , m_isStarted( false )
    , m_watch( -1 )
    , m_nextDeviceId( FirstDeviceId )
    , m_devices()
    , m_contexts()
    , m_failedPaths()
    , m_madeOrChanged()
    , m_removed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEvdevGamepadManager::~CEvdevGamepadManager()
{GUCEF_TRACE;

    while ( !m_devices.empty() )
        RemoveDeviceAt( (UInt32) m_devices.size() - 1, false );
    if ( m_watch >= 0 )
        m_system->StopWatching( m_watch );
    m_watch = -1;
    if ( m_ownsSystem )
        delete m_system;
    m_system = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CEvdevGamepadManager::SetDevicePath( const CString& devicePath )
{GUCEF_TRACE;

    m_devicePath = devicePath;
}

/*-------------------------------------------------------------------------*/

const CString&
CEvdevGamepadManager::GetDevicePath( void ) const
{GUCEF_TRACE;

    return m_devicePath;
}

/*-------------------------------------------------------------------------*/

void
CEvdevGamepadManager::SetMappingDatabase( const CGamepadMappingDatabase* database )
{GUCEF_TRACE;

    m_mappingDatabase = database;
}

/*-------------------------------------------------------------------------*/

void
CEvdevGamepadManager::SetHotPlugEnabled( const bool enabled )
{GUCEF_TRACE;

    m_hotPlugEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
CEvdevGamepadManager::IsHotPlugEnabled( void ) const
{GUCEF_TRACE;

    return m_hotPlugEnabled;
}

/*-------------------------------------------------------------------------*/

CEvdevDeviceFilter&
CEvdevGamepadManager::GetFilter( void )
{GUCEF_TRACE;

    return m_filter;
}

/*-------------------------------------------------------------------------*/

bool
CEvdevGamepadManager::IsEventNodeName( const CString& name )
{GUCEF_TRACE;

    if ( name.Length() <= 5 || !name.StartsWith( "event" ) )
        return false;
    for ( UInt32 i=5; i<name.Length(); ++i )
        if ( name[ i ] < '0' || name[ i ] > '9' )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CEvdevGamepadManager::MakePath( const CString& name ) const
{GUCEF_TRACE;

    if ( m_devicePath.IsNULLOrEmpty() || m_devicePath.EndsWith( "/" ) )
        return m_devicePath + name;
    return m_devicePath + "/" + name;
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevGamepadManager::FindDeviceIndexByPath( const CString& path ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_devices.size(); ++i )
        if ( m_devices[ i ]->GetPath() == path )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CEvdevGamepadManager::Start( void )
{GUCEF_TRACE;

    if ( m_isStarted )
        return;
    m_isStarted = true;

    if ( m_hotPlugEnabled )
    {
        m_watch = m_system->WatchDirectory( m_devicePath );
        if ( m_watch < 0 )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: Cannot watch " << m_devicePath << " for gamepads that are plugged in: " <<
                               m_system->DescribeError( m_watch ) );
        }
    }

    CIEvdevSystem::TStringVector names;
    if ( !m_system->ListDirectory( m_devicePath, names ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: Cannot read the directory " << m_devicePath );
        return;
    }
    std::sort( names.begin(), names.end(), IsNodeNameBefore );

    UInt32 nodeCount = 0;
    UInt32 deniedCount = 0;
    for ( UInt32 i=0; i<(UInt32)names.size(); ++i )
    {
        if ( !IsEventNodeName( names[ i ] ) )
            continue;
        ++nodeCount;
        const CString path = MakePath( names[ i ] );
        const Int32 error = OpenNode( path );
        if ( 0 == error )
            continue;
        m_failedPaths[ path ] = error;
        if ( -EACCES == error || -EPERM == error )
            ++deniedCount;
        else
            LogOpenFailure( path, error );
    }

    if ( deniedCount > 0 )
    {
        // keyboards and mice are among them as well: the node of a gamepad is not known before it is opened
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: " << deniedCount << " of the " << nodeCount << " event nodes of " << m_devicePath <<
                   " cannot be opened (no access): gamepads among them are not seen. The device rules of the system give access to"
                   " gamepads; else the user needs to be in the group of the nodes" );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: " << (UInt32) m_devices.size() << " gamepads and joysticks found in " << m_devicePath );
}

/*-------------------------------------------------------------------------*/

void
CEvdevGamepadManager::Stop( void )
{GUCEF_TRACE;

    while ( !m_devices.empty() )
        RemoveDeviceAt( (UInt32) m_devices.size() - 1, true );
    if ( m_watch >= 0 )
        m_system->StopWatching( m_watch );
    m_watch = -1;
    m_failedPaths.clear();
    m_isStarted = false;
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevGamepadManager::OpenNode( const CString& path )
{GUCEF_TRACE;

    if ( FindDeviceIndexByPath( path ) >= 0 )
        return 0;

    // writing is needed for rumble only; read access alone is enough for input
    bool isWritable = true;
    Int32 fd = m_system->Open( path, true );
    if ( -EACCES == fd || -EPERM == fd || -EROFS == fd )
    {
        isWritable = false;
        fd = m_system->Open( path, false );
    }
    if ( fd < 0 )
        return fd;

    CEvdevDeviceCapabilities capabilities;
    CString problem;
    if ( !capabilities.Query( *m_system, fd, problem ) )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: " << path << " is no event node: " << problem );
        m_system->Close( fd );
        return 0;
    }
    if ( !capabilities.IsJoystick() )
    {
        m_system->Close( fd );
        return 0;
    }
    if ( m_filter.IsIgnored( capabilities.GetVendorId(), capabilities.GetProductId() ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: " << path << " (" << capabilities.GetName() << ") is on the list of devices to ignore" );
        m_system->Close( fd );
        return 0;
    }

    // time stamps on the clock the input controller uses; without it the controller stamps the events
    int clockId = CLOCK_MONOTONIC;
    const bool hasMonotonicTime = m_system->Ioctl( fd, EVIOCSCLOCKID, &clockId ) >= 0;
    capabilities.QueryState( *m_system, fd );

    CEvdevDevice* device = new CEvdevDevice( *m_system, path, fd, isWritable, m_nextDeviceId, capabilities, hasMonotonicTime );
    ++m_nextDeviceId;

    const CGamepadMapping* mapping = GUCEF_NULL != m_mappingDatabase ? m_mappingDatabase->FindMapping( device->GetGuid() ) : GUCEF_NULL;
    if ( GUCEF_NULL != mapping )
    {
        device->SetMapping( *mapping, GAMEPADLAYOUTSOURCE_DATABASE );
    }
    else
    if ( capabilities.IsKernelGamepad() )
    {
        CGamepadMapping kernelMapping;
        CEvdevControlIndex index;
        index.Build( capabilities );
        if ( index.BuildKernelGamepadMapping( capabilities, device->GetGuid(), kernelMapping ) )
            device->SetMapping( kernelMapping, GAMEPADLAYOUTSOURCE_DRIVER );
    }

    m_devices.push_back( device );
    m_failedPaths.erase( path );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: " << path << ": " << capabilities.GetName() << " (" << DescribeLayoutSource( *device ) <<
               ( isWritable ? "" : ", read only: no rumble" ) << ") is device " << device->GetDeviceId() << ", mapping GUID " << device->GetGuid() );

    CEvdevInputContext* context = GetReportingContext();
    if ( GUCEF_NULL != context )
        device->Attach( context->GetCallbacks() );
    return 0;
}

/*-------------------------------------------------------------------------*/

void
CEvdevGamepadManager::LogOpenFailure( const CString& path, const Int32 error )
{GUCEF_TRACE;

    TPathErrorMap::iterator i = m_failedPaths.find( path );
    if ( i != m_failedPaths.end() && (*i).second == error )
        return;
    m_failedPaths[ path ] = error;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: Cannot open " << path << ": " << m_system->DescribeError( error ) );
}

/*-------------------------------------------------------------------------*/

void
CEvdevGamepadManager::RemoveDeviceAt( const UInt32 index, const bool report )
{GUCEF_TRACE;

    if ( index >= (UInt32) m_devices.size() )
        return;
    CEvdevDevice* device = m_devices[ index ];
    m_devices.erase( m_devices.begin() + index );

    CEvdevInputContext* context = GetReportingContext();
    if ( report && GUCEF_NULL != context )
        device->Detach( context->GetCallbacks() );
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: Closed " << device->GetPath() << " (device " << device->GetDeviceId() << ")" );
    delete device;
}

/*-------------------------------------------------------------------------*/

void
CEvdevGamepadManager::AddContext( CEvdevInputContext* context )
{GUCEF_TRACE;

    if ( GUCEF_NULL == context )
        return;
    m_contexts.push_back( context );
    if ( 1 == m_contexts.size() )
    {
        for ( UInt32 i=0; i<(UInt32)m_devices.size(); ++i )
            m_devices[ i ]->Attach( context->GetCallbacks() );
    }
}

/*-------------------------------------------------------------------------*/

void
CEvdevGamepadManager::RemoveContext( CEvdevInputContext* context )
{GUCEF_TRACE;

    TContextVector::iterator found = std::find( m_contexts.begin(), m_contexts.end(), context );
    if ( found == m_contexts.end() )
        return;

    const bool wasReporting = found == m_contexts.begin();
    if ( wasReporting )
    {
        for ( UInt32 i=0; i<(UInt32)m_devices.size(); ++i )
            m_devices[ i ]->Detach( context->GetCallbacks() );
    }
    m_contexts.erase( found );

    CEvdevInputContext* next = GetReportingContext();
    if ( wasReporting && GUCEF_NULL != next )
    {
        for ( UInt32 i=0; i<(UInt32)m_devices.size(); ++i )
            m_devices[ i ]->Attach( next->GetCallbacks() );
    }
}

/*-------------------------------------------------------------------------*/

CEvdevInputContext*
CEvdevGamepadManager::GetReportingContext( void ) const
{GUCEF_TRACE;

    return m_contexts.empty() ? GUCEF_NULL : m_contexts.front();
}

/*-------------------------------------------------------------------------*/

void
CEvdevGamepadManager::HandleDirectoryChanges( void )
{GUCEF_TRACE;

    m_madeOrChanged.clear();
    m_removed.clear();
    if ( !m_system->ReadDirectoryChanges( m_watch, m_madeOrChanged, m_removed ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: The watch of " << m_devicePath << " failed: gamepads that are plugged in are not seen" );
        m_system->StopWatching( m_watch );
        m_watch = -1;
        return;
    }

    for ( UInt32 i=0; i<(UInt32)m_removed.size(); ++i )
    {
        const CString path = MakePath( m_removed[ i ] );
        const Int32 index = FindDeviceIndexByPath( path );
        if ( index >= 0 )
            RemoveDeviceAt( (UInt32) index, true );
        m_failedPaths.erase( path );
    }
    for ( UInt32 i=0; i<(UInt32)m_madeOrChanged.size(); ++i )
    {
        if ( !IsEventNodeName( m_madeOrChanged[ i ] ) )
            continue;
        const CString path = MakePath( m_madeOrChanged[ i ] );
        if ( FindDeviceIndexByPath( path ) >= 0 )
            continue;
        const Int32 error = OpenNode( path );
        if ( 0 != error )
            LogOpenFailure( path, error );
    }
}

/*-------------------------------------------------------------------------*/

void
CEvdevGamepadManager::Update( CEvdevInputContext* context )
{GUCEF_TRACE;

    if ( GUCEF_NULL == context || context != GetReportingContext() )
        return;

    if ( m_watch >= 0 )
        HandleDirectoryChanges();

    const TInputCallbacks& callbacks = context->GetCallbacks();
    UInt32 i = (UInt32) m_devices.size();
    while ( i > 0 )
    {
        --i;
        if ( !m_devices[ i ]->ReadEvents( callbacks ) )
            RemoveDeviceAt( i, true );
    }
}

/*-------------------------------------------------------------------------*/

bool
CEvdevGamepadManager::SetRumble( const Int32 deviceId                     ,
                                 const Float32 lowFrequency               ,
                                 const Float32 highFrequency              ,
                                 const UInt32 durationInMilliseconds      )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_devices.size(); ++i )
        if ( m_devices[ i ]->GetDeviceId() == deviceId )
            return m_devices[ i ]->SetRumble( lowFrequency, highFrequency, durationInMilliseconds );
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CEvdevGamepadManager::GetDeviceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_devices.size();
}

/*-------------------------------------------------------------------------*/

const CEvdevDevice*
CEvdevGamepadManager::GetDeviceByIndex( const UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_devices.size() ? m_devices[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CEvdevDevice*
CEvdevGamepadManager::FindDevice( const Int32 deviceId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_devices.size(); ++i )
        if ( m_devices[ i ]->GetDeviceId() == deviceId )
            return m_devices[ i ];
    return GUCEF_NULL;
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
