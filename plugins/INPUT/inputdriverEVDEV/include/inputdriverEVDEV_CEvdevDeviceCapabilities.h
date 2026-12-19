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

#ifndef GUCEF_INPUT_EVDEV_CEVDEVDEVICECAPABILITIES_H
#define GUCEF_INPUT_EVDEV_CEVDEVDEVICECAPABILITIES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <linux/input.h>

#ifndef GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H
#include "inputdriverEVDEV_CIEvdevSystem.h"
#define GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H
#endif /* GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H ? */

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
 *  What an event node reports about itself: its name, ids, the keys and absolute axes it has with their ranges, and
 *  whether it can rumble. Query() asks the kernel with EVIOCGNAME, EVIOCGID, EVIOCGBIT and EVIOCGABS.
 */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CEvdevDeviceCapabilities
{
    public:

    CEvdevDeviceCapabilities( void );

    /** Asks the kernel; false with the reason when the node is no input device */
    bool Query( CIEvdevSystem& system, const Int32 fd, CString& problem );

    /** Reads the keys that are down and the values of the axes again (after the kernel dropped events) */
    bool QueryState( CIEvdevSystem& system, const Int32 fd );

    const CString& GetName( void ) const;
    UInt16 GetBus( void ) const;
    UInt16 GetVendorId( void ) const;
    UInt16 GetProductId( void ) const;
    UInt16 GetVersion( void ) const;

    bool HasEventType( const UInt32 type ) const;
    bool HasKey( const UInt32 code ) const;
    bool HasAbs( const UInt32 code ) const;
    bool HasRumble( void ) const;

    /** Whether the key was down at the last query */
    bool IsKeyDown( const UInt32 code ) const;

    /** The range and the value at the last query of an absolute axis */
    Int32 GetAbsMinimum( const UInt32 code ) const;
    Int32 GetAbsMaximum( const UInt32 code ) const;
    Int32 GetAbsValue( const UInt32 code ) const;

    /** A raw value of an axis as -1 .. 1 over its range */
    Float32 NormaliseAbs( const UInt32 code, const Int32 value ) const;

    /** Whether the node follows the kernel gamepad specification (it has BTN_GAMEPAD) */
    bool IsKernelGamepad( void ) const;

    /** Whether the node is a joystick of some kind: joystick or gamepad buttons, or absolute X and Y with buttons and no touch */
    bool IsJoystick( void ) const;

    /** Used by tests and by drivers that know a device without asking the kernel */
    void SetIdentity( const CString& name, const UInt16 bus, const UInt16 vendorId, const UInt16 productId, const UInt16 version );
    void SetKey( const UInt32 code, const bool present );
    void SetAbs( const UInt32 code, const Int32 minimum, const Int32 maximum, const Int32 value );
    void SetRumble( const bool hasRumble );

    private:

    static bool TestBit( const UInt8* bits, const UInt32 bit );
    static void SetBit( UInt8* bits, const UInt32 bit, const bool value );

    CString m_name;
    UInt16 m_bus;
    UInt16 m_vendorId;
    UInt16 m_productId;
    UInt16 m_version;
    UInt8 m_eventBits[ EV_CNT / 8 + 1 ];
    UInt8 m_keyBits[ KEY_CNT / 8 + 1 ];
    UInt8 m_keyState[ KEY_CNT / 8 + 1 ];
    UInt8 m_absBits[ ABS_CNT / 8 + 1 ];
    UInt8 m_ffBits[ FF_CNT / 8 + 1 ];
    Int32 m_absMinimum[ ABS_CNT ];
    Int32 m_absMaximum[ ABS_CNT ];
    Int32 m_absValue[ ABS_CNT ];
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

#endif /* GUCEF_INPUT_EVDEV_CEVDEVDEVICECAPABILITIES_H ? */
