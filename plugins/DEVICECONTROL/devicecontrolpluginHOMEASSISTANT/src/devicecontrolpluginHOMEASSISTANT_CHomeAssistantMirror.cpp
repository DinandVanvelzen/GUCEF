/*
 *  devicecontrolpluginHOMEASSISTANT: Device control backend compatible with Home Assistant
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

#include <stdlib.h>

#include "devicecontrolpluginHOMEASSISTANT_CHomeAssistantMirror.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROLPLUGIN {
namespace HOMEASSISTANT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The member as text; null, absent and non-text members give an empty text */
CORE::CString
Text( const CORE::CDataNode& object, const char* name )
{GUCEF_TRACE;
    const CORE::CVariant& value = object.GetAttributeValue( name );
    if ( value.IsNULLOrEmpty() || value.IsNULL() )
        return CORE::CString::Empty;
    if ( value.IsString() )
        return value.AsString();
    return value.AsString();
}

/*-------------------------------------------------------------------------*/

bool
IsPresent( const CORE::CDataNode& object, const char* name )
{GUCEF_TRACE;
    const CORE::CVariant& value = object.GetAttributeValue( name );
    return !value.IsNULLOrEmpty() && !value.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
ToBool( const CORE::CVariant& value )
{GUCEF_TRACE;
    if ( value.IsBoolean() )
        return value.AsBool();
    CORE::CString text = value.AsString().Lowercase();
    return "true" == text || "1" == text;
}

/*-------------------------------------------------------------------------*/

bool
ParseNumber( const CORE::CString& text, Float64& number )
{GUCEF_TRACE;
    if ( text.IsNULLOrEmpty() )
        return false;
    const char* begin = text.C_String();
    char* end = GUCEF_NULL;
    number = strtod( begin, &end );
    return GUCEF_NULL != end && end != begin && '\0' == *end;
}

/*-------------------------------------------------------------------------*/

/** The bits of supported_features of a media player in Home Assistant */
enum EMediaPlayerFeature
{
    FEATURE_PAUSE = 1, FEATURE_VOLUME_SET = 4, FEATURE_VOLUME_MUTE = 8, FEATURE_PREVIOUS_TRACK = 16,
    FEATURE_NEXT_TRACK = 32, FEATURE_TURN_ON = 128, FEATURE_TURN_OFF = 256, FEATURE_SELECT_SOURCE = 2048,
    FEATURE_STOP = 4096, FEATURE_PLAY = 16384
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CHomeAssistantMirror::CEntityState::CEntityState( void )
    : entityId()
    , state()
    , attributes( GUCEF_DATATYPE_OBJECT )
    , lastChanged()
    , contextId()
    , parentContextId()
    , userId()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CHomeAssistantMirror::CHomeAssistantMirror( void )
    : m_backendName()
    , m_ignoredDomains()
    , m_ignoredEntities()
    , m_areas()
    , m_floors()
    , m_devices()
    , m_entities()
    , m_states()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::SetBackendName( const CORE::CString& name )
{GUCEF_TRACE;
    m_backendName = name;
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::SetIgnoredDomains( const CORE::CString::StringSet& domains )
{GUCEF_TRACE;
    m_ignoredDomains = domains;
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::TakeAreas( const CORE::CDataNode& result )
{GUCEF_TRACE;
    m_areas.clear();
    const CORE::CDataNode* entry = result.GetFirstChild();
    while ( GUCEF_NULL != entry )
    {
        CORE::CString id = Text( *entry, "area_id" );
        if ( !id.IsNULLOrEmpty() )
        {
            CAreaEntry& area = m_areas[ id ];
            area.name = Text( *entry, "name" );
            area.floorId = Text( *entry, "floor_id" );
        }
        entry = entry->GetNext();
    }
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::TakeFloors( const CORE::CDataNode& result )
{GUCEF_TRACE;
    m_floors.clear();
    const CORE::CDataNode* entry = result.GetFirstChild();
    while ( GUCEF_NULL != entry )
    {
        CORE::CString id = Text( *entry, "floor_id" );
        if ( !id.IsNULLOrEmpty() )
            m_floors[ id ] = Text( *entry, "name" );
        entry = entry->GetNext();
    }
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::TakeDevices( const CORE::CDataNode& result )
{GUCEF_TRACE;
    m_devices.clear();
    const CORE::CDataNode* entry = result.GetFirstChild();
    while ( GUCEF_NULL != entry )
    {
        CORE::CString id = Text( *entry, "id" );
        if ( !id.IsNULLOrEmpty() )
        {
            CDeviceEntry& device = m_devices[ id ];
            device.id = id;
            device.name = Text( *entry, "name_by_user" );
            if ( device.name.IsNULLOrEmpty() )
                device.name = Text( *entry, "name" );
            device.manufacturer = Text( *entry, "manufacturer" );
            device.model = Text( *entry, "model" );
            device.swVersion = Text( *entry, "sw_version" );
            device.areaId = Text( *entry, "area_id" );
            device.viaDeviceId = Text( *entry, "via_device_id" );
            device.disabled = IsPresent( *entry, "disabled_by" );
            CORE::CString::StringVector labels;
            DEVICECONTROL::ReadStringArray( entry->FindChild( "labels" ), labels );
            device.labels.clear();
            for ( size_t i=0; i<labels.size(); ++i )
                device.labels.insert( labels[ i ] );
        }
        entry = entry->GetNext();
    }
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::TakeEntities( const CORE::CDataNode& result )
{GUCEF_TRACE;
    m_entities.clear();
    const CORE::CDataNode* entry = result.GetFirstChild();
    while ( GUCEF_NULL != entry )
    {
        CORE::CString entityId = Text( *entry, "entity_id" );
        if ( !entityId.IsNULLOrEmpty() )
        {
            CEntityEntry& entity = m_entities[ entityId ];
            entity.entityId = entityId;
            entity.uniqueId = Text( *entry, "unique_id" );
            entity.platform = Text( *entry, "platform" );
            entity.deviceId = Text( *entry, "device_id" );
            entity.areaId = Text( *entry, "area_id" );
            entity.name = Text( *entry, "name" );
            entity.originalName = Text( *entry, "original_name" );
            entity.entityCategory = Text( *entry, "entity_category" );
            entity.disabled = IsPresent( *entry, "disabled_by" );
        }
        entry = entry->GetNext();
    }
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::TakeStates( const CORE::CDataNode& result )
{GUCEF_TRACE;
    m_states.clear();
    const CORE::CDataNode* entry = result.GetFirstChild();
    while ( GUCEF_NULL != entry )
    {
        CEntityState state;
        if ( ParseState( *entry, state ) )
            m_states[ state.entityId ] = state;
        entry = entry->GetNext();
    }
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::TakeState( const CORE::CString& entityId, const CORE::CDataNode* stateObject )
{GUCEF_TRACE;
    CEntityState state;
    if ( GUCEF_NULL == stateObject || !ParseState( *stateObject, state ) )
    {
        m_states.erase( entityId );
        return;
    }
    m_states[ entityId ] = state;
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::SetIgnoredEntities( const CORE::CString::StringSet& entities )
{GUCEF_TRACE;
    m_ignoredEntities = entities;
}

/*-------------------------------------------------------------------------*/

const CHomeAssistantMirror::CEntityState*
CHomeAssistantMirror::GetState( const CORE::CString& entityId ) const
{GUCEF_TRACE;
    std::map< CORE::CString, CEntityState >::const_iterator i = m_states.find( entityId );
    return i == m_states.end() ? GUCEF_NULL : &(*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CHomeAssistantMirror::IsMirrored( const CORE::CString& entityId ) const
{GUCEF_TRACE;
    if ( m_ignoredDomains.find( DomainOf( entityId ) ) != m_ignoredDomains.end() )
        return false;
    if ( m_ignoredEntities.find( entityId ) != m_ignoredEntities.end() )
        return false;
    std::map< CORE::CString, CEntityEntry >::const_iterator i = m_entities.find( entityId );
    if ( i != m_entities.end() )
    {
        const CEntityEntry& entity = (*i).second;
        if ( !entity.platform.IsNULLOrEmpty() &&
             ( m_ignoredEntities.find( entity.platform ) != m_ignoredEntities.end() ||
               ( !entity.uniqueId.IsNULLOrEmpty() && m_ignoredEntities.find( entity.platform + ":" + entity.uniqueId ) != m_ignoredEntities.end() ) ) )
            return false;
        return !entity.disabled;
    }
    return m_states.find( entityId ) != m_states.end();
}

/*-------------------------------------------------------------------------*/

DEVICECONTROL::CDeviceLocation
CHomeAssistantMirror::LocationOf( const CORE::CString& areaId ) const
{GUCEF_TRACE;
    DEVICECONTROL::CDeviceLocation location;
    std::map< CORE::CString, CAreaEntry >::const_iterator area = m_areas.find( areaId );
    if ( area == m_areas.end() )
        return location;
    std::map< CORE::CString, CORE::CString >::const_iterator floor = m_floors.find( (*area).second.floorId );
    if ( floor != m_floors.end() && !(*floor).second.IsNULLOrEmpty() )
        location.path.push_back( (*floor).second );
    location.path.push_back( (*area).second.name );
    return location;
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::BuildPlan( TDevicePlanMap& plan ) const
{GUCEF_TRACE;
    plan.clear();

    // every entity known by the registry or by a state
    CORE::CString::StringSet entityIds;
    std::map< CORE::CString, CEntityEntry >::const_iterator e = m_entities.begin();
    while ( e != m_entities.end() )
    {
        entityIds.insert( (*e).first );
        ++e;
    }
    std::map< CORE::CString, CEntityState >::const_iterator s = m_states.begin();
    while ( s != m_states.end() )
    {
        entityIds.insert( (*s).first );
        ++s;
    }

    CORE::CString::StringSet::const_iterator i = entityIds.begin();
    while ( i != entityIds.end() )
    {
        const CORE::CString& entityId = (*i);
        ++i;
        if ( !IsMirrored( entityId ) )
            continue;

        std::map< CORE::CString, CEntityEntry >::const_iterator registered = m_entities.find( entityId );
        const CEntityEntry* entity = registered != m_entities.end() ? &(*registered).second : GUCEF_NULL;
        const CEntityState* state = GetState( entityId );

        CCapabilityPlan capability;
        capability.entityId = entityId;
        DEVICECONTROL::CCapabilityDescription& description = capability.description;
        if ( GUCEF_NULL != entity && !entity->uniqueId.IsNULLOrEmpty() )
            description.capabilityId = m_backendName + ":entity:" + entity->platform + ":" + entity->uniqueId;
        else
            description.capabilityId = m_backendName + ":entity_id:" + entityId;
        description.type = DomainOf( entityId );
        description.backendCapabilityId = entityId;
        if ( GUCEF_NULL != entity && !entity->name.IsNULLOrEmpty() )
            description.name = entity->name;
        if ( description.name.IsNULLOrEmpty() && GUCEF_NULL != state )
            description.name = Text( state->attributes, "friendly_name" );
        if ( description.name.IsNULLOrEmpty() && GUCEF_NULL != entity )
            description.name = entity->originalName;
        if ( description.name.IsNULLOrEmpty() )
            description.name = entityId;
        if ( GUCEF_NULL != state )
            description.deviceClass = Text( state->attributes, "device_class" );
        if ( GUCEF_NULL != entity )
        {
            if ( "config" == entity->entityCategory )
                description.category = DEVICECONTROL::DEVICE_CATEGORY_CONFIG;
            else
            if ( "diagnostic" == entity->entityCategory )
                description.category = DEVICECONTROL::DEVICE_CATEGORY_DIAGNOSTIC;
        }

        const CDeviceEntry* device = GUCEF_NULL;
        if ( GUCEF_NULL != entity && !entity->deviceId.IsNULLOrEmpty() )
        {
            std::map< CORE::CString, CDeviceEntry >::const_iterator d = m_devices.find( entity->deviceId );
            if ( d != m_devices.end() && !(*d).second.disabled )
                device = &(*d).second;
        }

        CORE::CString deviceId = GUCEF_NULL != device ? m_backendName + ":" + device->id : description.capabilityId;
        description.deviceId = deviceId;

        CDevicePlan& devicePlan = plan[ deviceId ];
        if ( devicePlan.info.deviceId.IsNULLOrEmpty() )
        {
            DEVICECONTROL::CDeviceInfo& info = devicePlan.info;
            info.deviceId = deviceId;
            info.backendName = m_backendName;
            if ( GUCEF_NULL != device )
            {
                info.name = device->name.IsNULLOrEmpty() ? description.name : device->name;
                info.manufacturer = device->manufacturer;
                info.model = device->model;
                info.swVersion = device->swVersion;
                info.labels = device->labels;
                info.location = LocationOf( device->areaId );
                info.backendDeviceId = device->id;
                if ( !device->viaDeviceId.IsNULLOrEmpty() )
                    info.parentDeviceId = m_backendName + ":" + device->viaDeviceId;
            }
            else
            {
                info.name = description.name;
                info.backendDeviceId = entityId;
                if ( GUCEF_NULL != entity )
                    info.location = LocationOf( entity->areaId );
            }
        }
        // an entity placed in another area than its device: the location of the device stays, it is one place
        devicePlan.capabilities.push_back( capability );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHomeAssistantMirror::DomainOf( const CORE::CString& entityId )
{GUCEF_TRACE;
    Int32 dot = entityId.HasChar( '.' );
    if ( dot <= 0 )
        return CORE::CString::Empty;
    return entityId.SubstrToIndex( (UInt32) dot, true );
}

/*-------------------------------------------------------------------------*/

bool
CHomeAssistantMirror::ParseState( const CORE::CDataNode& stateObject, CEntityState& state )
{GUCEF_TRACE;
    if ( GUCEF_DATATYPE_OBJECT != stateObject.GetNodeType() )
        return false;
    state.entityId = Text( stateObject, "entity_id" );
    if ( state.entityId.IsNULLOrEmpty() )
        return false;
    state.state = Text( stateObject, "state" );
    const CORE::CDataNode* attributes = stateObject.FindChild( "attributes" );
    state.attributes.Clear();
    state.attributes.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL != attributes )
    {
        state.attributes.Copy( *attributes );
        state.attributes.SetName( CORE::CString::Empty );
    }
    if ( !state.lastChanged.FromIso8601DateTimeString( Text( stateObject, "last_changed" ) ) )
        state.lastChanged = CORE::CDateTime::NowUTCDateTime();
    const CORE::CDataNode* context = stateObject.FindChild( "context" );
    if ( GUCEF_NULL != context )
    {
        state.contextId = Text( *context, "id" );
        state.parentContextId = Text( *context, "parent_id" );
        state.userId = Text( *context, "user_id" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

DEVICECONTROL::CDeviceAvailability
CHomeAssistantMirror::ToAvailability( const CEntityState& state )
{GUCEF_TRACE;
    DEVICECONTROL::CDeviceAvailability availability;
    if ( "unavailable" == state.state )
    {
        availability.availability = DEVICECONTROL::DEVICE_AVAILABILITY_UNAVAILABLE;
        availability.reason = "Home Assistant reports it unavailable";
    }
    else
    {
        availability.availability = DEVICECONTROL::DEVICE_AVAILABILITY_AVAILABLE;
        availability.lastSeen = CORE::CDateTime::NowUTCDateTime();
    }
    return availability;
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::ToMediaPlayerState( const CEntityState& state, DEVICECONTROL::CMediaPlayerState& typed )
{GUCEF_TRACE;
    typedef DEVICECONTROL::CMediaPlayerState TState;
    const CORE::CDataNode& a = state.attributes;
    typed = TState();
    typed.state = DEVICECONTROL::MediaPlayerStateFromString( state.state );
    const CORE::CVariant& volume = a.GetAttributeValue( "volume_level" );
    typed.hasVolume = volume.IsNumber();
    typed.volume = typed.hasVolume ? (Float32) volume.AsFloat64() : 0.0f;
    typed.hasMuted = IsPresent( a, "is_volume_muted" );
    typed.isMuted = typed.hasMuted && ToBool( a.GetAttributeValue( "is_volume_muted" ) );
    typed.source = Text( a, "source" );
    DEVICECONTROL::ReadStringArray( a.FindChild( "source_list" ), typed.sources );
    typed.mediaTitle = Text( a, "media_title" );
    typed.mediaArtist = Text( a, "media_artist" );
    typed.mediaAlbum = Text( a, "media_album_name" );
    typed.mediaContentType = Text( a, "media_content_type" );

    UInt32 features = a.GetAttributeValue( "supported_features" ).AsUInt32( 0 );
    if ( 0 != ( features & FEATURE_TURN_ON ) ) typed.supportedCommands.insert( TState::CommandTurnOn );
    if ( 0 != ( features & FEATURE_TURN_OFF ) ) typed.supportedCommands.insert( TState::CommandTurnOff );
    if ( 0 != ( features & FEATURE_PLAY ) ) typed.supportedCommands.insert( TState::CommandPlay );
    if ( 0 != ( features & FEATURE_PAUSE ) ) typed.supportedCommands.insert( TState::CommandPause );
    if ( 0 != ( features & FEATURE_STOP ) ) typed.supportedCommands.insert( TState::CommandStop );
    if ( 0 != ( features & FEATURE_NEXT_TRACK ) ) typed.supportedCommands.insert( TState::CommandNextTrack );
    if ( 0 != ( features & FEATURE_PREVIOUS_TRACK ) ) typed.supportedCommands.insert( TState::CommandPreviousTrack );
    if ( 0 != ( features & FEATURE_VOLUME_SET ) ) typed.supportedCommands.insert( TState::CommandVolumeSet );
    if ( 0 != ( features & FEATURE_VOLUME_MUTE ) ) typed.supportedCommands.insert( TState::CommandVolumeMute );
    if ( 0 != ( features & FEATURE_SELECT_SOURCE ) ) typed.supportedCommands.insert( TState::CommandSelectSource );
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::ToLightState( const CEntityState& state, DEVICECONTROL::CLightState& typed )
{GUCEF_TRACE;
    typedef DEVICECONTROL::CLightState TState;
    const CORE::CDataNode& a = state.attributes;
    typed = TState();
    typed.isKnown = "on" == state.state || "off" == state.state;
    typed.isOn = "on" == state.state;
    const CORE::CVariant& brightness = a.GetAttributeValue( "brightness" );
    typed.hasBrightness = brightness.IsNumber();
    typed.brightness = typed.hasBrightness ? (UInt8) brightness.AsUInt32( 0 ) : 0;
    typed.colorMode = Text( a, "color_mode" );
    DEVICECONTROL::ReadStringArray( a.FindChild( "supported_color_modes" ), typed.supportedColorModes );
    const CORE::CVariant& kelvin = a.GetAttributeValue( "color_temp_kelvin" );
    typed.hasColorTemp = kelvin.IsNumber();
    typed.colorTempKelvin = typed.hasColorTemp ? kelvin.AsUInt32( 0 ) : 0;
    typed.minColorTempKelvin = a.GetAttributeValue( "min_color_temp_kelvin" ).AsUInt32( 0 );
    typed.maxColorTempKelvin = a.GetAttributeValue( "max_color_temp_kelvin" ).AsUInt32( 0 );
    const CORE::CDataNode* rgb = a.FindChild( "rgb_color" );
    if ( GUCEF_NULL != rgb )
    {
        CORE::CDataNode::TVariantVector values = rgb->GetChildrenValues();
        if ( 3 == values.size() )
        {
            typed.hasRgb = true;
            for ( UInt32 i=0; i<3; ++i )
                typed.rgb[ i ] = (UInt8) values[ i ].AsUInt32( 0 );
        }
    }
    typed.supportedCommands.insert( TState::CommandTurnOn );
    typed.supportedCommands.insert( TState::CommandTurnOff );
    typed.supportedCommands.insert( TState::CommandToggle );
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::ToSwitchState( const CEntityState& state, DEVICECONTROL::CSwitchState& typed )
{GUCEF_TRACE;
    typed = DEVICECONTROL::CSwitchState();
    typed.isKnown = "on" == state.state || "off" == state.state;
    typed.isOn = "on" == state.state;
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::ToSensorState( const CEntityState& state, DEVICECONTROL::CSensorState& typed )
{GUCEF_TRACE;
    typed = DEVICECONTROL::CSensorState();
    typed.hasValue = !state.state.IsNULLOrEmpty() && "unknown" != state.state && "unavailable" != state.state;
    if ( typed.hasValue )
    {
        typed.textValue = state.state;
        typed.isNumeric = ParseNumber( state.state, typed.numericValue );
    }
    typed.unit = Text( state.attributes, "unit_of_measurement" );
    typed.stateClass = Text( state.attributes, "state_class" );
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantMirror::ToBinarySensorState( const CEntityState& state, DEVICECONTROL::CBinarySensorState& typed )
{GUCEF_TRACE;
    typed = DEVICECONTROL::CBinarySensorState();
    typed.hasValue = "on" == state.state || "off" == state.state;
    typed.isOn = "on" == state.state;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace HOMEASSISTANT */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
