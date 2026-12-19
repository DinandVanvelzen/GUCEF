/*
 *  inputdriverDIRECTINPUT8: GUCEF input driver for DirectInput 8 and XInput devices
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

#ifndef GUCEF_INPUT_DI8_CDI8JOYSTICKCONVERTER_H
#define GUCEF_INPUT_DI8_CDI8JOYSTICKCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#include "gucefINPUT_CRawJoystickReporter.h"
#define GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#endif /* GUCEF_INPUT_CRAWJOYSTICKREPORTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace DI8 {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a DirectInput joystick reports, as the controls of the raw joystick reporter: the eight axes of DIJOYSTATE2
 *  (x, y, z, rotation x, y and z, the two sliders) with the range the driver sets (-32768..32767), the POV hats in
 *  hundredths of degrees, the buttons with their high bit set while pressed.
 */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CDI8JoystickConverter
{
    public:

    static const UInt32 AxisCount = 8;
    static const UInt32 PovCount = 4;
    static const UInt32 ButtonCount = 128;
    static const Int32 AxisMinimum = -32768;
    static const Int32 AxisMaximum = 32767;

    /** Writes the state into the reporter, which has room for AxisCount axes */
    static void Apply( const Int32* axes, const UInt32* povs, const UInt8* buttons, CRawJoystickReporter& reporter );

    /** Whether a device path (DIPROP_GUIDANDPATH) is that of a pad XInput also reads: such paths hold "IG_" */
    static bool IsXInputDevicePath( const CString& devicePath );

    /** The mapping GUID of a DirectInput device: guidProduct holds the product id in its high and the vendor id in its low word */
    static CString BuildMappingGuid( UInt32 productGuidData1, const CString& name );

    static UInt16 GetVendorId( UInt32 productGuidData1 );
    static UInt16 GetProductId( UInt32 productGuidData1 );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DI8 */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_DI8_CDI8JOYSTICKCONVERTER_H ? */
