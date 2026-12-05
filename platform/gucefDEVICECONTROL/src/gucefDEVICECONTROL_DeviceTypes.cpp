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

#include "gucefDEVICECONTROL_DeviceTypes.h"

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

const CORE::CString CCapabilityTypeNames::MediaPlayer = "media_player";
const CORE::CString CCapabilityTypeNames::Light = "light";
const CORE::CString CCapabilityTypeNames::Switch = "switch";
const CORE::CString CCapabilityTypeNames::Sensor = "sensor";
const CORE::CString CCapabilityTypeNames::BinarySensor = "binary_sensor";
const CORE::CString CDeviceCaller::SystemSubject = "system";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
DeviceAvailabilityToString( EDeviceAvailability availability )
{GUCEF_TRACE;
    switch ( availability )
    {
        case DEVICE_AVAILABILITY_AVAILABLE: return "available";
        case DEVICE_AVAILABILITY_UNAVAILABLE: return "unavailable";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

const char*
DeviceCategoryToString( EDeviceCategory category )
{GUCEF_TRACE;
    switch ( category )
    {
        case DEVICE_CATEGORY_CONFIG: return "config";
        case DEVICE_CATEGORY_DIAGNOSTIC: return "diagnostic";
        default: return "primary";
    }
}

/*-------------------------------------------------------------------------*/

void
AddStringArray( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringVector& values )
{GUCEF_TRACE;
    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size(); ++i )
        array->AddValueAsChild( values[ i ] );
}

/*-------------------------------------------------------------------------*/

void
AddStringArray( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringSet& values )
{GUCEF_TRACE;
    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    CORE::CString::StringSet::const_iterator i = values.begin();
    while ( i != values.end() )
    {
        array->AddValueAsChild( (*i) );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
ReadStringArray( const CORE::CDataNode* arrayNode, CORE::CString::StringVector& values )
{GUCEF_TRACE;
    if ( GUCEF_NULL == arrayNode )
        return;
    const CORE::CDataNode* child = arrayNode->GetFirstChild();
    while ( GUCEF_NULL != child )
    {
        if ( child->HasValue() && !child->GetValue().IsNULL() )
            values.push_back( child->GetValue().AsString() );
        child = child->GetNext();
    }
}

/*-------------------------------------------------------------------------*/

CDeviceAvailability::CDeviceAvailability( void )
    : availability( DEVICE_AVAILABILITY_UNKNOWN )
    , lastSeen()
    , reason()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDeviceAvailability::CDeviceAvailability( EDeviceAvailability value, const CORE::CString& why )
    : availability( value )
    , lastSeen()
    , reason( why )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceAvailability::IsAvailable( void ) const
{GUCEF_TRACE;
    return DEVICE_AVAILABILITY_AVAILABLE == availability;
}

/*-------------------------------------------------------------------------*/

void
CDeviceAvailability::ToDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    node.SetAttribute( "availability", CORE::CString( DeviceAvailabilityToString( availability ) ) );
    if ( lastSeen != CORE::CDateTime() )
        node.SetAttribute( "lastSeen", lastSeen.ToIso8601DateTimeString( true, true ) );
    if ( !reason.IsNULLOrEmpty() )
        node.SetAttribute( "reason", reason );
}

/*-------------------------------------------------------------------------*/

bool
CDeviceAvailability::operator==( const CDeviceAvailability& other ) const
{GUCEF_TRACE;
    return availability == other.availability && lastSeen == other.lastSeen && reason == other.reason;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceAvailability::operator!=( const CDeviceAvailability& other ) const
{GUCEF_TRACE;
    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CDeviceLocation::IsEmpty( void ) const
{GUCEF_TRACE;
    return path.empty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDeviceLocation::ToString( void ) const
{GUCEF_TRACE;
    CORE::CString text;
    for ( size_t i=0; i<path.size(); ++i )
    {
        if ( i > 0 )
            text += " / ";
        text += path[ i ];
    }
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceLocation::Contains( const CORE::CString& placeName ) const
{GUCEF_TRACE;
    for ( size_t i=0; i<path.size(); ++i )
    {
        if ( path[ i ].Equals( placeName, false ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceLocation::operator==( const CDeviceLocation& other ) const
{GUCEF_TRACE;
    return path == other.path;
}

/*-------------------------------------------------------------------------*/

CDeviceCaller::CDeviceCaller( void )
    : subject()
    , roles()
    , isAuthenticated( false )
    , isSharedDevice( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDeviceCaller::CDeviceCaller( const CORE::CString& subjectName, bool authenticated )
    : subject( subjectName )
    , roles()
    , isAuthenticated( authenticated )
    , isSharedDevice( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceCaller::HasRole( const CORE::CString& role ) const
{GUCEF_TRACE;
    return roles.find( role ) != roles.end();
}

/*-------------------------------------------------------------------------*/

CDeviceCaller
CDeviceCaller::System( void )
{GUCEF_TRACE;
    CDeviceCaller caller( SystemSubject, true );
    caller.roles.insert( SystemSubject );
    return caller;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceStateCause::IsOurCommand( void ) const
{GUCEF_TRACE;
    return !commandId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CDeviceStateCause::ToDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    if ( !subject.IsNULLOrEmpty() )
        node.SetAttribute( "subject", subject );
    if ( !commandId.IsNULLOrEmpty() )
        node.SetAttribute( "commandId", commandId );
    if ( !backendContextId.IsNULLOrEmpty() )
        node.SetAttribute( "backendContextId", backendContextId );
    if ( !backendUserId.IsNULLOrEmpty() )
        node.SetAttribute( "backendUserId", backendUserId );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
