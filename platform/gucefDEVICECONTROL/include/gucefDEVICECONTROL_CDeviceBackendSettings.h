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

#ifndef GUCEF_DEVICECONTROL_CDEVICEBACKENDSETTINGS_H
#define GUCEF_DEVICECONTROL_CDEVICEBACKENDSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_DEVICECONTROL_MACROS_H
#include "gucefDEVICECONTROL_macros.h"
#define GUCEF_DEVICECONTROL_MACROS_H
#endif /* GUCEF_DEVICECONTROL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One configured backend instance. Configuration:
 *
 *    <DeviceBackend type="homeassistant" name="home" settingsVersion="1" enabled="true">
 *        <Settings url="ws://homeassistant.local:8123/api/websocket" tokenFile="/run/secrets/ha_token" />
 *    </DeviceBackend>
 *
 *  'name' starts the ids of the devices of the instance, so it is to stay the same. The Settings node belongs to the
 *  backend type; its settingsVersion says which layout it has, a backend refuses a version it does not know.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceBackendSettings : public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;
    static const CORE::CString NodeName;            /**< "DeviceBackend" */

    CORE::CString backendType;
    CORE::CString name;
    UInt32 settingsVersion;
    bool enabled;
    CORE::CDataNode settings;                       /**< type specific, scalar settings are attributes */

    CDeviceBackendSettings( void );
    CDeviceBackendSettings( const CDeviceBackendSettings& src );
    virtual ~CDeviceBackendSettings();
    CDeviceBackendSettings& operator=( const CDeviceBackendSettings& src );

    /** A setting of the Settings node as text, 'defaultValue' when it is not there */
    CORE::CString GetSetting( const CORE::CString& settingName, const CORE::CString& defaultValue = CORE::CString::Empty ) const;

    UInt32 GetSettingAsUInt32( const CORE::CString& settingName, UInt32 defaultValue ) const;

    /** Whether the name can start a device id: letters, digits, '-' and '_' */
    bool IsNameValid( void ) const;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CDEVICEBACKENDSETTINGS_H ? */
