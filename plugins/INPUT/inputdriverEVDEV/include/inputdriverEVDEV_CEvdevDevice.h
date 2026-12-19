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

#ifndef GUCEF_INPUT_EVDEV_CEVDEVDEVICE_H
#define GUCEF_INPUT_EVDEV_CEVDEVDEVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#include "inputdriverpluginstructs.h"
#define GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#endif /* GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H ? */

#ifndef GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#include "gucefINPUT_CRawJoystickReporter.h"
#define GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#endif /* GUCEF_INPUT_CRAWJOYSTICKREPORTER_H ? */

#ifndef GUCEF_INPUT_EVDEV_CEVDEVCONTROLINDEX_H
#include "inputdriverEVDEV_CEvdevControlIndex.h"
#define GUCEF_INPUT_EVDEV_CEVDEVCONTROLINDEX_H
#endif /* GUCEF_INPUT_EVDEV_CEVDEVCONTROLINDEX_H ? */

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
 *  One opened event node: a gamepad with a mapping (from the mapping database or the kernel layout) or a raw joystick.
 *  ReadEvents() reads everything the kernel queued, without blocking, and reports the changes of each SYN_REPORT
 *  through the callbacks of the input context. After SYN_DROPPED the state is read again from the kernel.
 */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CEvdevDevice
{
    public:

    CEvdevDevice( CIEvdevSystem& system                         ,
                  const CString& path                           ,
                  const Int32 fd                                ,
                  const bool isWritable                         ,
                  const Int32 deviceId                          ,
                  const CEvdevDeviceCapabilities& capabilities  ,
                  const bool hasMonotonicTime                   );

    /** Closes the node; a rumble effect that was uploaded is removed first */
    ~CEvdevDevice();

    /** Makes the device a gamepad with the mapping; without a call it is a raw joystick */
    void SetMapping( const CGamepadMapping& mapping, const EGamepadLayoutSource layoutSource );

    bool IsGamepad( void ) const;
    Int32 GetDeviceId( void ) const;
    const CString& GetPath( void ) const;
    const CString& GetGuid( void ) const;
    const CEvdevDeviceCapabilities& GetCapabilities( void ) const;

    void FillDescriptor( TGamepadDescriptorC& descriptor ) const;

    /** Announces the device and reports what is held at that moment */
    void Attach( const TInputCallbacks& callbacks );

    /** Releases what the device holds and announces that it is gone */
    void Detach( const TInputCallbacks& callbacks );

    /** Reads and reports what is queued; false when the device is gone */
    bool ReadEvents( const TInputCallbacks& callbacks );

    /** Starts (or with zero strengths or duration stops) the rumble of both motors; false without force feedback */
    bool SetRumble( const Float32 lowFrequency, const Float32 highFrequency, const UInt32 durationInMilliseconds );

    private:

    CEvdevDevice( const CEvdevDevice& src );            /**< not implemented */
    CEvdevDevice& operator=( const CEvdevDevice& src ); /**< not implemented */

    void LoadRawFromCapabilities( void );
    void SetRawAbs( const UInt32 code, const Int32 value );

    CIEvdevSystem* m_system;
    CString m_path;
    Int32 m_fd;
    bool m_isWritable;
    Int32 m_deviceId;
    CEvdevDeviceCapabilities m_capabilities;
    CEvdevControlIndex m_index;
    bool m_hasMonotonicTime;
    EGamepadLayoutSource m_layoutSource;
    CString m_guid;
    bool m_isDropping;
    Int32 m_rumbleEffectId;
    Int32 m_hatValues[ CEvdevControlIndex::MaximumHatCount ][ 2 ];
    CRawJoystickReporter m_reporter;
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

#endif /* GUCEF_INPUT_EVDEV_CEVDEVDEVICE_H ? */
