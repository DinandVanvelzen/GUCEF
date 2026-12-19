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

#ifndef GUCEF_INPUT_EVDEV_CEVDEVCONTROLINDEX_H
#define GUCEF_INPUT_EVDEV_CEVDEVCONTROLINDEX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CGAMEPADMAPPING_H
#include "gucefINPUT_CGamepadMapping.h"
#define GUCEF_INPUT_CGAMEPADMAPPING_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPING_H ? */

#ifndef GUCEF_INPUT_EVDEV_CEVDEVDEVICECAPABILITIES_H
#include "inputdriverEVDEV_CEvdevDeviceCapabilities.h"
#define GUCEF_INPUT_EVDEV_CEVDEVDEVICECAPABILITIES_H
#endif /* GUCEF_INPUT_EVDEV_CEVDEVDEVICECAPABILITIES_H ? */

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
 *  The raw button, axis and hat numbers of an event node in the order the gamepad mapping text format counts them on
 *  Linux: buttons from BTN_JOYSTICK upwards and then the codes below it, axes in code order without the hats, hats from
 *  ABS_HAT0X in pairs. A mapping line ("a:b0,leftx:a0,dpup:h0.1") refers to these numbers.
 */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CEvdevControlIndex
{
    public:

    static const UInt32 MaximumButtonCount = 256;
    static const UInt32 MaximumHatCount = 4;

    CEvdevControlIndex( void );

    void Build( const CEvdevDeviceCapabilities& capabilities );

    /** The raw number of a key code, -1 for a code the node does not have */
    Int32 GetButtonIndex( const UInt32 code ) const;

    /** The raw number of an absolute axis that is no hat, -1 otherwise */
    Int32 GetAxisIndex( const UInt32 code ) const;

    /** The hat of an ABS_HAT code, -1 otherwise */
    Int32 GetHatIndex( const UInt32 code ) const;

    UInt32 GetButtonCount( void ) const;
    UInt32 GetAxisCount( void ) const;
    UInt32 GetHatCount( void ) const;

    /**
     *  The mapping of a node that follows the kernel gamepad specification: BTN_SOUTH .. BTN_WEST, the shoulders, the
     *  thumb buttons, select, start and mode, the D-pad as buttons or as the first hat, the grips as paddles, ABS_X and
     *  ABS_Y as the left stick, ABS_RX and ABS_RY as the right stick, ABS_Z and ABS_RZ (or BTN_TL2 and BTN_TR2) as the
     *  triggers
     *  @return false when the node is no kernel gamepad
     */
    bool BuildKernelGamepadMapping( const CEvdevDeviceCapabilities& capabilities, const CString& guid, CGamepadMapping& mapping ) const;

    private:

    void AddButton( CGamepadMapping& mapping, const UInt32 code, const EGamepadButton button ) const;
    void AddAxis( CGamepadMapping& mapping, const UInt32 code, const EGamepadAxis axis ) const;

    Int16 m_buttonIndexOfCode[ KEY_CNT ];
    Int16 m_axisIndexOfCode[ ABS_CNT ];
    UInt32 m_buttonCount;
    UInt32 m_axisCount;
    UInt32 m_hatCount;
    Int32 m_hatIndexOfPair[ MaximumHatCount ];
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

#endif /* GUCEF_INPUT_EVDEV_CEVDEVCONTROLINDEX_H ? */
