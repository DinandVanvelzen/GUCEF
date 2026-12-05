/*
 *  gucefDEVICECONTROL: GUCEF module providing control of devices through backend plugins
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "gucefDEVICECONTROL_CDevice.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CDevice::ClassTypeName = "GUCEF::DEVICECONTROL::CDevice";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDevice::CDevice( const CDeviceInfo& info )
    : CIDevice()
    , m_deviceId( info.deviceId )
    , m_info( info )
    , m_capabilities()
    , m_lock()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDevice::~CDevice()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDevice::GetDeviceId( void ) const
{GUCEF_TRACE;
    return m_deviceId;
}

/*-------------------------------------------------------------------------*/

CDeviceInfo
CDevice::GetInfo( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_info;
}

/*-------------------------------------------------------------------------*/

CDeviceAvailability
CDevice::GetAvailability( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    if ( m_capabilities.empty() )
        return CDeviceAvailability( DEVICE_AVAILABILITY_UNKNOWN );

    CDeviceAvailability result( DEVICE_AVAILABILITY_UNKNOWN );
    for ( size_t i=0; i<m_capabilities.size(); ++i )
    {
        CDeviceAvailability availability = m_capabilities[ i ]->GetAvailability();
        if ( availability.lastSeen > result.lastSeen )
            result.lastSeen = availability.lastSeen;
        if ( availability.IsAvailable() )
            result.availability = DEVICE_AVAILABILITY_AVAILABLE;
        else
        if ( DEVICE_AVAILABILITY_UNAVAILABLE == availability.availability && DEVICE_AVAILABILITY_AVAILABLE != result.availability )
        {
            result.availability = DEVICE_AVAILABILITY_UNAVAILABLE;
            if ( result.reason.IsNULLOrEmpty() )
                result.reason = availability.reason;
        }
    }
    if ( result.IsAvailable() )
        result.reason.Clear();
    return result;
}

/*-------------------------------------------------------------------------*/

void
CDevice::GetCapabilities( TCapabilityVector& capabilities ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    capabilities = m_capabilities;
}

/*-------------------------------------------------------------------------*/

CICapabilityPtr
CDevice::GetCapability( const CORE::CString& capabilityId ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_capabilities.size(); ++i )
        if ( m_capabilities[ i ]->GetCapabilityId() == capabilityId )
            return m_capabilities[ i ];
    return CICapabilityPtr();
}

/*-------------------------------------------------------------------------*/

CICapabilityPtr
CDevice::GetCapabilityOfType( const CORE::CString& capabilityType ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_capabilities.size(); ++i )
        if ( m_capabilities[ i ]->GetType() == capabilityType )
            return m_capabilities[ i ];
    return CICapabilityPtr();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDevice::GetClassTypeName( void ) const
{GUCEF_TRACE;
    return ClassTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CDevice::SetInfo( const CDeviceInfo& info )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    CDeviceInfo updated( info );
    updated.deviceId = m_deviceId;
    if ( updated == m_info )
        return false;
    m_info = updated;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDevice::SetCapability( const CICapabilityPtr& capability )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_capabilities.size(); ++i )
    {
        if ( m_capabilities[ i ]->GetCapabilityId() == capability->GetCapabilityId() )
        {
            m_capabilities[ i ] = capability;
            return;
        }
    }
    m_capabilities.push_back( capability );
}

/*-------------------------------------------------------------------------*/

bool
CDevice::RemoveCapability( const CORE::CString& capabilityId )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    TCapabilityVector::iterator i = m_capabilities.begin();
    while ( i != m_capabilities.end() )
    {
        if ( (*i)->GetCapabilityId() == capabilityId )
        {
            m_capabilities.erase( i );
            return true;
        }
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CDevice::GetCapabilityCount( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_capabilities.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
