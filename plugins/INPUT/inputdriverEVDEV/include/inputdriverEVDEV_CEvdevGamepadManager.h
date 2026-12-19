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

#ifndef GUCEF_INPUT_EVDEV_CEVDEVGAMEPADMANAGER_H
#define GUCEF_INPUT_EVDEV_CEVDEVGAMEPADMANAGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#include "gucefINPUT_CGamepadMappingDatabase.h"
#define GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H ? */

#ifndef GUCEF_INPUT_EVDEV_CEVDEVDEVICE_H
#include "inputdriverEVDEV_CEvdevDevice.h"
#define GUCEF_INPUT_EVDEV_CEVDEVDEVICE_H
#endif /* GUCEF_INPUT_EVDEV_CEVDEVDEVICE_H ? */

#ifndef GUCEF_INPUT_EVDEV_CEVDEVDEVICEFILTER_H
#include "inputdriverEVDEV_CEvdevDeviceFilter.h"
#define GUCEF_INPUT_EVDEV_CEVDEVDEVICEFILTER_H
#endif /* GUCEF_INPUT_EVDEV_CEVDEVDEVICEFILTER_H ? */

#ifndef GUCEF_INPUT_EVDEV_CEVDEVINPUTCONTEXT_H
#include "inputdriverEVDEV_CEvdevInputContext.h"
#define GUCEF_INPUT_EVDEV_CEVDEVINPUTCONTEXT_H
#endif /* GUCEF_INPUT_EVDEV_CEVDEVINPUTCONTEXT_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The gamepads and joysticks of the event nodes of a directory (/dev/input). Start() opens every node that is a
 *  joystick and watches the directory: nodes that are made, or whose access rights change, are opened, nodes that go
 *  are closed. A gamepad takes its mapping from the mapping database, else the kernel gamepad layout when the node has
 *  one; other joysticks are raw devices.
 *
 *  The devices report to the first input context; when it goes they report to the next one. Update() reads the queued
 *  events when it is called for that context.
 */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CEvdevGamepadManager
{
    public:

    static const char* DefaultDevicePath;
    static const Int32 FirstDeviceId = 0x01000000;

    /** The manager deletes the system when ownsSystem is set */
    CEvdevGamepadManager( CIEvdevSystem* system, const bool ownsSystem );

    /** Closes the devices without reports: the contexts are gone by then */
    ~CEvdevGamepadManager();

    void SetDevicePath( const CString& devicePath );
    const CString& GetDevicePath( void ) const;

    /** The mappings of gamepads without the kernel layout or whose layout is wrong; none when NULL */
    void SetMappingDatabase( const CGamepadMappingDatabase* database );

    void SetHotPlugEnabled( const bool enabled );
    bool IsHotPlugEnabled( void ) const;

    CEvdevDeviceFilter& GetFilter( void );

    /** Opens the nodes of the directory and starts to watch it */
    void Start( void );

    /** Closes the devices and stops the watch; reports the detach to the context the devices report to */
    void Stop( void );

    void AddContext( CEvdevInputContext* context );
    void RemoveContext( CEvdevInputContext* context );
    CEvdevInputContext* GetReportingContext( void ) const;

    /** Handles the changes of the directory and reads the events of the devices; only for the reporting context */
    void Update( CEvdevInputContext* context );

    bool SetRumble( const Int32 deviceId, const Float32 lowFrequency, const Float32 highFrequency, const UInt32 durationInMilliseconds );

    UInt32 GetDeviceCount( void ) const;
    const CEvdevDevice* GetDeviceByIndex( const UInt32 index ) const;
    const CEvdevDevice* FindDevice( const Int32 deviceId ) const;

    private:

    typedef GUCEF::vector< CEvdevDevice* > TDeviceVector;
    typedef GUCEF::vector< CEvdevInputContext* > TContextVector;
    typedef GUCEF::map< CString, Int32 > TPathErrorMap;

    CEvdevGamepadManager( const CEvdevGamepadManager& src );            /**< not implemented */
    CEvdevGamepadManager& operator=( const CEvdevGamepadManager& src ); /**< not implemented */

    static bool IsEventNodeName( const CString& name );
    CString MakePath( const CString& name ) const;
    Int32 FindDeviceIndexByPath( const CString& path ) const;

    /** 0 when the node is open or is no joystick; else the -errno of the failure */
    Int32 OpenNode( const CString& path );
    void LogOpenFailure( const CString& path, const Int32 error );
    void RemoveDeviceAt( const UInt32 index, const bool report );
    void HandleDirectoryChanges( void );

    CIEvdevSystem* m_system;
    bool m_ownsSystem;
    CString m_devicePath;
    const CGamepadMappingDatabase* m_mappingDatabase;
    bool m_hotPlugEnabled;
    CEvdevDeviceFilter m_filter;
    bool m_isStarted;
    Int32 m_watch;
    Int32 m_nextDeviceId;
    TDeviceVector m_devices;
    TContextVector m_contexts;
    TPathErrorMap m_failedPaths;
    CIEvdevSystem::TStringVector m_madeOrChanged;
    CIEvdevSystem::TStringVector m_removed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EVDEV */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_EVDEV_CEVDEVGAMEPADMANAGER_H ? */
