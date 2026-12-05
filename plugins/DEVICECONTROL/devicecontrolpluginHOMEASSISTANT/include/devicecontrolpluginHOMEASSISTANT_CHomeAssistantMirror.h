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

#ifndef GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_CHOMEASSISTANTMIRROR_H
#define GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_CHOMEASSISTANTMIRROR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#include <vector>

#ifndef GUCEF_DEVICECONTROL_CIDEVICE_H
#include "gucefDEVICECONTROL_CIDevice.h"
#define GUCEF_DEVICECONTROL_CIDEVICE_H
#endif /* GUCEF_DEVICECONTROL_CIDEVICE_H ? */

#ifndef GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#include "gucefDEVICECONTROL_CStateCapabilities.h"
#define GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#endif /* GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H ? */

#ifndef GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_MACROS_H
#include "devicecontrolpluginHOMEASSISTANT_macros.h"
#define GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_MACROS_H
#endif /* GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the backend knows of a Home Assistant instance: its areas, floors, device and entity registries and the
 *  states, as its WebSocket API gives them, and the device tree made of it. All knowledge of the shape of Home
 *  Assistant's messages is here; members it does not know are ignored.
 *
 *  Ids, all starting with the backend name:
 *    device                      "<name>:<device id of the device registry>"
 *    entity with a unique id     "<name>:entity:<platform>:<unique_id>"      stays when the entity id is renamed
 *    entity without one          "<name>:entity_id:<entity_id>"             (YAML platforms) a rename makes a new one
 *  An entity without a device becomes a device of its own with the id of the entity.
 */
class CHomeAssistantMirror
{
    public:

    class CEntityState
    {
        public:

        CORE::CString entityId;
        CORE::CString state;
        CORE::CDataNode attributes;
        CORE::CDateTime lastChanged;
        CORE::CString contextId;
        CORE::CString parentContextId;
        CORE::CString userId;

        CEntityState( void );
    };

    class CCapabilityPlan
    {
        public:

        DEVICECONTROL::CCapabilityDescription description;
        CORE::CString entityId;
    };
    typedef std::vector< CCapabilityPlan > TCapabilityPlanVector;

    class CDevicePlan
    {
        public:

        DEVICECONTROL::CDeviceInfo info;
        TCapabilityPlanVector capabilities;
    };
    typedef std::map< CORE::CString, CDevicePlan > TDevicePlanMap;

    CHomeAssistantMirror( void );

    void SetBackendName( const CORE::CString& name );

    /** Domains that are not mirrored */
    void SetIgnoredDomains( const CORE::CString::StringSet& domains );

    /**
     *  Entities that are not mirrored, for devices another backend serves. Each item is an entity id
     *  ("media_player.living_room"), an integration with the unique id of an entity ("linkplay:FF970016A6FE22C1660AB4D8",
     *  stays right when the entity id is renamed) or a whole integration ("linkplay")
     */
    void SetIgnoredEntities( const CORE::CString::StringSet& entities );

    /** Take the result arrays of config/area_registry/list, config/floor_registry/list, config/device_registry/list, config/entity_registry/list, get_states */
    void TakeAreas( const CORE::CDataNode& result );
    void TakeFloors( const CORE::CDataNode& result );
    void TakeDevices( const CORE::CDataNode& result );
    void TakeEntities( const CORE::CDataNode& result );
    void TakeStates( const CORE::CDataNode& result );

    /** Takes a new state of an entity; GUCEF_NULL or a null node: the entity is gone */
    void TakeState( const CORE::CString& entityId, const CORE::CDataNode* stateObject );

    const CEntityState* GetState( const CORE::CString& entityId ) const;

    /** Whether the entity would be mirrored: known in the registry or by a state, not of an ignored domain and not ignored itself */
    bool IsMirrored( const CORE::CString& entityId ) const;

    /** The device tree as it should be in the device registry */
    void BuildPlan( TDevicePlanMap& plan ) const;

    static CORE::CString DomainOf( const CORE::CString& entityId );

    static bool ParseState( const CORE::CDataNode& stateObject, CEntityState& state );

    static DEVICECONTROL::CDeviceAvailability ToAvailability( const CEntityState& state );

    static void ToMediaPlayerState( const CEntityState& state, DEVICECONTROL::CMediaPlayerState& typed );
    static void ToLightState( const CEntityState& state, DEVICECONTROL::CLightState& typed );
    static void ToSwitchState( const CEntityState& state, DEVICECONTROL::CSwitchState& typed );
    static void ToSensorState( const CEntityState& state, DEVICECONTROL::CSensorState& typed );
    static void ToBinarySensorState( const CEntityState& state, DEVICECONTROL::CBinarySensorState& typed );

    private:

    class CEntityEntry
    {
        public:

        CORE::CString entityId;
        CORE::CString uniqueId;
        CORE::CString platform;
        CORE::CString deviceId;
        CORE::CString areaId;
        CORE::CString name;                 /**< set by a person; empty: the name the integration gave */
        CORE::CString originalName;
        CORE::CString entityCategory;
        bool disabled;
    };

    class CDeviceEntry
    {
        public:

        CORE::CString id;
        CORE::CString name;
        CORE::CString manufacturer;
        CORE::CString model;
        CORE::CString swVersion;
        CORE::CString areaId;
        CORE::CString viaDeviceId;
        CORE::CString::StringSet labels;
        bool disabled;
    };

    class CAreaEntry
    {
        public:

        CORE::CString name;
        CORE::CString floorId;
    };

    DEVICECONTROL::CDeviceLocation LocationOf( const CORE::CString& areaId ) const;

    CORE::CString m_backendName;
    CORE::CString::StringSet m_ignoredDomains;
    CORE::CString::StringSet m_ignoredEntities;
    std::map< CORE::CString, CAreaEntry > m_areas;
    std::map< CORE::CString, CORE::CString > m_floors;
    std::map< CORE::CString, CDeviceEntry > m_devices;
    std::map< CORE::CString, CEntityEntry > m_entities;
    std::map< CORE::CString, CEntityState > m_states;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace HOMEASSISTANT */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_CHOMEASSISTANTMIRROR_H ? */
