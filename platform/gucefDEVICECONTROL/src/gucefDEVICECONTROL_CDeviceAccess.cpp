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

#include "gucefDEVICECONTROL_CDeviceAccess.h"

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

CDeviceAccess::CDeviceAccess( CDeviceRegistry& registry )
    : m_registry( registry )
    , m_policy()
    , m_lock()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDeviceAccess::~CDeviceAccess()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CDeviceAccess::SetPolicy( const CIDeviceAccessPolicyPtr& policy )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    m_policy = policy;
}

/*-------------------------------------------------------------------------*/

CIDeviceAccessPolicyPtr
CDeviceAccess::GetPolicy( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_policy;
}

/*-------------------------------------------------------------------------*/

EDeviceAccessDecision
CDeviceAccess::AuthorizeQuery( const CDeviceCaller& caller, const CIDevice& device, CORE::CString& reason ) const
{GUCEF_TRACE;
    CIDeviceAccessPolicyPtr policy = GetPolicy();
    if ( policy.IsNULL() )
        return DEVICE_ACCESS_HIDE;
    return policy->AuthorizeQuery( caller, device, reason );
}

/*-------------------------------------------------------------------------*/

void
CDeviceAccess::ListDevices( const CDeviceCaller& caller, TDeviceVector& devices ) const
{GUCEF_TRACE;
    TDeviceVector all;
    m_registry.GetDevices( all );
    devices.clear();
    for ( size_t i=0; i<all.size(); ++i )
    {
        CORE::CString reason;
        if ( DEVICE_ACCESS_HIDE != AuthorizeQuery( caller, *all[ i ], reason ) )
            devices.push_back( all[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDeviceAccess::GetDevice( const CDeviceCaller& caller, const CORE::CString& deviceId, CIDevicePtr& device, CORE::CString& error ) const
{GUCEF_TRACE;
    CIDevicePtr found = m_registry.GetDevice( deviceId );
    if ( found.IsNULL() )
    {
        error = "there is no device \"" + deviceId + "\"";
        return false;
    }
    CORE::CString reason;
    EDeviceAccessDecision decision = AuthorizeQuery( caller, *found, reason );
    if ( DEVICE_ACCESS_HIDE == decision )
    {
        error = "there is no device \"" + deviceId + "\"";
        return false;
    }
    if ( DEVICE_ACCESS_DENY == decision )
    {
        error = reason.IsNULLOrEmpty() ? CORE::CString( "you may not see this device" ) : reason;
        return false;
    }
    device = found;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceAccess::ResolveTarget( const CDeviceCaller& caller        ,
                              const CORE::CString& targetId      ,
                              const CORE::CString& command       ,
                              CIDevicePtr& device                ,
                              CICapabilityPtr& capability        ,
                              CORE::CString& error               ) const
{GUCEF_TRACE;
    CIDevicePtr foundDevice;
    CICapabilityPtr foundCapability;
    if ( !m_registry.FindCapability( targetId, foundDevice, foundCapability ) )
    {
        foundDevice = m_registry.GetDevice( targetId );
        if ( foundDevice.IsNULL() )
        {
            error = "there is no device or capability \"" + targetId + "\"";
            return false;
        }
    }

    CORE::CString reason;
    EDeviceAccessDecision decision = AuthorizeQuery( caller, *foundDevice, reason );
    if ( DEVICE_ACCESS_HIDE == decision )
    {
        error = "there is no device or capability \"" + targetId + "\"";
        return false;
    }
    if ( DEVICE_ACCESS_DENY == decision )
    {
        error = reason.IsNULLOrEmpty() ? CORE::CString( "you may not see this device" ) : reason;
        return false;
    }

    if ( foundCapability.IsNULL() )
    {
        // a device id: the capability that takes the command, the primary one first
        TCapabilityVector capabilities;
        foundDevice->GetCapabilities( capabilities );
        CICapabilityPtr secondary;
        for ( size_t i=0; i<capabilities.size() && foundCapability.IsNULL(); ++i )
        {
            CORE::CString::StringVector commands;
            capabilities[ i ]->GetCommandNames( commands );
            bool takes = command.IsNULLOrEmpty();
            for ( size_t c=0; c<commands.size() && !takes; ++c )
                takes = commands[ c ] == command;
            if ( !takes )
                continue;
            if ( DEVICE_CATEGORY_PRIMARY == capabilities[ i ]->GetCategory() )
                foundCapability = capabilities[ i ];
            else
            if ( secondary.IsNULL() )
                secondary = capabilities[ i ];
        }
        if ( foundCapability.IsNULL() )
            foundCapability = secondary;
        if ( foundCapability.IsNULL() )
        {
            error = "\"" + foundDevice->GetInfo().name + "\" has nothing that takes the command \"" + command + "\"";
            return false;
        }
    }

    device = foundDevice;
    capability = foundCapability;
    return true;
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CDeviceAccess::Execute( const CDeviceCaller& caller        ,
                        const CORE::CString& targetId      ,
                        const CORE::CString& command       ,
                        const CORE::CDataNode& params      ,
                        UInt32 timeoutInMs                 ,
                        CORE::CString& error               )
{GUCEF_TRACE;
    CIDevicePtr device;
    CICapabilityPtr capability;
    if ( !ResolveTarget( caller, targetId, command, device, capability, error ) )
        return CDeviceCommandHandlePtr();

    CIDeviceAccessPolicyPtr policy = GetPolicy();
    CORE::CString reason;
    EDeviceAccessDecision decision = policy.IsNULL() ? DEVICE_ACCESS_DENY : policy->AuthorizeCommand( caller, *device, *capability, command, reason );
    if ( DEVICE_ACCESS_ALLOW != decision )
    {
        error = reason.IsNULLOrEmpty() ? CORE::CString( "you may not give this command" ) : reason;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DeviceAccess: refused \"" + command + "\" on " + capability->GetCapabilityId() + " for " + caller.subject );
        return CDeviceCommandHandlePtr();
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DeviceAccess: \"" + command + "\" on " + capability->GetCapabilityId() + " for " + caller.subject );
    CICapabilityPtr target( capability );
    return target->Execute( command, params, caller, timeoutInMs );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
