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

#include "gucefDEVICECONTROL_CIDevice.h"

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

CDeviceInfo::CDeviceInfo( void )
    : deviceId()
    , name()
    , manufacturer()
    , model()
    , swVersion()
    , parentDeviceId()
    , location()
    , labels()
    , backendName()
    , backendDeviceId()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CDeviceInfo::ToDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    node.SetAttribute( "deviceId", deviceId );
    node.SetAttribute( "name", name );
    if ( !manufacturer.IsNULLOrEmpty() )
        node.SetAttribute( "manufacturer", manufacturer );
    if ( !model.IsNULLOrEmpty() )
        node.SetAttribute( "model", model );
    if ( !swVersion.IsNULLOrEmpty() )
        node.SetAttribute( "swVersion", swVersion );
    if ( !parentDeviceId.IsNULLOrEmpty() )
        node.SetAttribute( "parentDeviceId", parentDeviceId );
    if ( !location.IsEmpty() )
        AddStringArray( node, "location", location.path );
    if ( !labels.empty() )
        AddStringArray( node, "labels", labels );
}

/*-------------------------------------------------------------------------*/

bool
CDeviceInfo::operator==( const CDeviceInfo& other ) const
{GUCEF_TRACE;
    return deviceId == other.deviceId && name == other.name && manufacturer == other.manufacturer &&
           model == other.model && swVersion == other.swVersion && parentDeviceId == other.parentDeviceId &&
           location == other.location && labels == other.labels && backendName == other.backendName &&
           backendDeviceId == other.backendDeviceId;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceInfo::operator!=( const CDeviceInfo& other ) const
{GUCEF_TRACE;
    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
