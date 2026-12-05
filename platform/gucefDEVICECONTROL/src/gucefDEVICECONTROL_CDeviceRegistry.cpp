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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDEVICECONTROL_CDeviceRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDeviceStateChange::CDeviceStateChange( void )
    : deviceId()
    , capabilityId()
    , capabilityType()
    , oldState( GUCEF_DATATYPE_OBJECT )
    , newState( GUCEF_DATATYPE_OBJECT )
    , cause()
    , changedAt()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CDeviceStateChange::ToDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    node.SetAttribute( "deviceId", deviceId );
    node.SetAttribute( "capabilityId", capabilityId );
    node.SetAttribute( "capabilityType", capabilityType );
    node.SetAttribute( "changedAt", changedAt.ToIso8601DateTimeString( true, true ) );
    CORE::CDataNode oldNode( oldState );
    oldNode.SetName( "oldState" );
    node.AddChild( oldNode );
    CORE::CDataNode newNode( newState );
    newNode.SetName( "newState" );
    node.AddChild( newNode );
    CORE::CDataNode* causeNode = node.AddChild( "cause", GUCEF_DATATYPE_OBJECT );
    cause.ToDataNode( *causeNode );
}

/*-------------------------------------------------------------------------*/

CDeviceRegistry::CDeviceRegistry( void )
    : TBase()
    , m_listeners()
    , m_listenerLock()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDeviceRegistry::~CDeviceRegistry()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CIDevicePtr
CDeviceRegistry::GetDevice( const CORE::CString& deviceId ) const
{GUCEF_TRACE;
    TRegisteredObjPtr device;
    if ( TryLookup( deviceId, device, false ) )
        return CIDevicePtr( device );
    return CIDevicePtr();
}

/*-------------------------------------------------------------------------*/

void
CDeviceRegistry::GetDevices( TDeviceVector& devices ) const
{GUCEF_TRACE;
    TRegisteredObjPtrVector all;
    GetRegisteredObjs( all );
    devices.clear();
    devices.reserve( all.size() );
    for ( size_t i=0; i<all.size(); ++i )
        devices.push_back( CIDevicePtr( all[ i ] ) );
}

/*-------------------------------------------------------------------------*/

bool
CDeviceRegistry::FindCapability( const CORE::CString& capabilityId, CIDevicePtr& device, CICapabilityPtr& capability ) const
{GUCEF_TRACE;
    TDeviceVector devices;
    GetDevices( devices );
    for ( size_t i=0; i<devices.size(); ++i )
    {
        CICapabilityPtr found = devices[ i ]->GetCapability( capabilityId );
        if ( !found.IsNULL() )
        {
            device = devices[ i ];
            capability = found;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceRegistry::RegisterDevice( const CIDevicePtr& device )
{GUCEF_TRACE;
    if ( device.IsNULL() || !TryRegister( device->GetDeviceId(), device ) )
        return false;

    MT::CScopeMutex lock( m_listenerLock );
    TListenerVector listeners( m_listeners );
    for ( size_t i=0; i<listeners.size(); ++i )
        listeners[ i ]->OnDeviceRegistered( device );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceRegistry::UnregisterDevice( const CORE::CString& deviceId )
{GUCEF_TRACE;
    if ( !TryUnregister( deviceId ) )
        return false;

    MT::CScopeMutex lock( m_listenerLock );
    TListenerVector listeners( m_listeners );
    for ( size_t i=0; i<listeners.size(); ++i )
        listeners[ i ]->OnDeviceUnregistered( deviceId );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDeviceRegistry::AddListener( CIDeviceEventListener* listener )
{GUCEF_TRACE;
    if ( GUCEF_NULL == listener )
        return;
    MT::CScopeMutex lock( m_listenerLock );
    for ( size_t i=0; i<m_listeners.size(); ++i )
        if ( m_listeners[ i ] == listener )
            return;
    m_listeners.push_back( listener );
}

/*-------------------------------------------------------------------------*/

void
CDeviceRegistry::RemoveListener( CIDeviceEventListener* listener )
{GUCEF_TRACE;
    // Notifications hold this lock: once this returns, no call to the listener is in progress
    MT::CScopeMutex lock( m_listenerLock );
    TListenerVector::iterator i = m_listeners.begin();
    while ( i != m_listeners.end() )
    {
        if ( (*i) == listener )
            i = m_listeners.erase( i );
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CDeviceRegistry::NotifyDeviceChanged( const CIDevicePtr& device )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_listenerLock );
    TListenerVector listeners( m_listeners );
    for ( size_t i=0; i<listeners.size(); ++i )
        listeners[ i ]->OnDeviceChanged( device );
}

/*-------------------------------------------------------------------------*/

void
CDeviceRegistry::NotifyStateChanged( const CDeviceStateChange& change )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_listenerLock );
    TListenerVector listeners( m_listeners );
    for ( size_t i=0; i<listeners.size(); ++i )
        listeners[ i ]->OnStateChanged( change );
}

/*-------------------------------------------------------------------------*/

void
CDeviceRegistry::NotifyAvailabilityChanged( const CORE::CString& deviceId, const CORE::CString& capabilityId, const CDeviceAvailability& availability )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_listenerLock );
    TListenerVector listeners( m_listeners );
    for ( size_t i=0; i<listeners.size(); ++i )
        listeners[ i ]->OnAvailabilityChanged( deviceId, capabilityId, availability );
}

/*-------------------------------------------------------------------------*/

void
CDeviceRegistry::NotifyBackendStatusChanged( const CORE::CString& backendName, EDeviceBackendStatus status, const CORE::CString& detail )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_listenerLock );
    TListenerVector listeners( m_listeners );
    for ( size_t i=0; i<listeners.size(); ++i )
        listeners[ i ]->OnBackendStatusChanged( backendName, status, detail );
}

/*-------------------------------------------------------------------------*/

CDeviceRegistry::TListenerVector
CDeviceRegistry::GetListeners( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_listenerLock );
    return m_listeners;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDeviceRegistry::GetClassTypeName( void ) const
{GUCEF_TRACE;
    static const CORE::CString typeName = "GUCEF::DEVICECONTROL::CDeviceRegistry";
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
