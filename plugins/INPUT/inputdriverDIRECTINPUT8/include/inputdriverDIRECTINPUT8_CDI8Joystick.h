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

#ifndef GUCEF_INPUT_DI8_CDI8JOYSTICK_H
#define GUCEF_INPUT_DI8_CDI8JOYSTICK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_DI8_DIRECTINPUTHEADERS_H
#include "inputdriverDIRECTINPUT8_DirectInputHeaders.h"
#define GUCEF_INPUT_DI8_DIRECTINPUTHEADERS_H
#endif /* GUCEF_INPUT_DI8_DIRECTINPUTHEADERS_H ? */

#ifndef GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#include "gucefINPUT_CRawJoystickReporter.h"
#define GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#endif /* GUCEF_INPUT_CRAWJOYSTICKREPORTER_H ? */

#ifndef GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#include "gucefINPUT_CGamepadMappingDatabase.h"
#define GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H ? */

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
 *  One DirectInput game controller. It is read without a window (the default cooperative level of DirectInput:
 *  non-exclusive, in the background). With a mapping in the database it reports as a gamepad, else as a raw joystick.
 *  The raw controls are the axes the device has in the order of DIJOYSTATE2 (x, y, z, rx, ry, rz, the two sliders),
 *  the buttons in their order and the POVs as hats: the order the community mapping data uses for DirectInput.
 */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CDI8Joystick
{
    public:

    CDI8Joystick( Int32 deviceId );

    ~CDI8Joystick();

    /** Opens the device; false when it cannot be read */
    bool Open( IDirectInput8A* directInput                ,
               const DIDEVICEINSTANCEA& instance          ,
               const CGamepadMappingDatabase* database    );

    void Close( void );

    bool IsOpen( void ) const;

    const GUID& GetInstanceGuid( void ) const;

    Int32 GetDeviceId( void ) const;

    const CString& GetName( void ) const;

    /** Reads the state of the device; false when the device is gone */
    bool Poll( void );

    void Attach( const TInputCallbacks& callbacks );

    void Detach( const TInputCallbacks& callbacks );

    void Report( const TInputCallbacks& callbacks, UInt64 timeInMicroseconds );

    bool IsGamepad( void ) const;

    private:

    CDI8Joystick( const CDI8Joystick& src );                /**< not implemented */
    CDI8Joystick& operator=( const CDI8Joystick& src );     /**< not implemented */

    void FindAxes( void );
    void FindMapping( const DIDEVICEINSTANCEA& instance, const CGamepadMappingDatabase* database );

    IDirectInputDevice8A* m_device;
    GUID m_instanceGuid;
    CString m_name;
    UInt32 m_axisOffsets[ 8 ];
    UInt32 m_axisCount;
    UInt32 m_buttonCount;
    UInt32 m_povCount;
    CRawJoystickReporter m_reporter;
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

#endif /* GUCEF_INPUT_DI8_CDI8JOYSTICK_H ? */
