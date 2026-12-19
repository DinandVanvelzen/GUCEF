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

#ifndef GUCEF_INPUT_DI8_CDI8DRIVER_H
#define GUCEF_INPUT_DI8_CDI8DRIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_DI8_CDI8GAMEPADMANAGER_H
#include "inputdriverDIRECTINPUT8_CDI8GamepadManager.h"
#define GUCEF_INPUT_DI8_CDI8GAMEPADMANAGER_H
#endif /* GUCEF_INPUT_DI8_CDI8GAMEPADMANAGER_H ? */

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

/** The data of the loaded driver: the DirectInput object, the gamepads and whether contexts read keyboard and mouse */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CDI8Driver
{
    public:

    CDI8Driver( void );

    ~CDI8Driver();

    /** Creates the DirectInput object; false when DirectInput 8 is not available */
    bool Init( HINSTANCE instance );

    void Shutdown( void );

    IDirectInput8A* GetDirectInput( void ) const;

    CDI8GamepadManager& GetGamepadManager( void );

    /** Whether contexts with a window read its keyboard and mouse ("Devices" "all"), or gamepads only ("gamepads") */
    void SetKeyboardAndMouseEnabled( bool keyboardAndMouseEnabled );

    bool IsKeyboardAndMouseEnabled( void ) const;

    private:

    CDI8Driver( const CDI8Driver& src );                /**< not implemented */
    CDI8Driver& operator=( const CDI8Driver& src );     /**< not implemented */

    IDirectInput8A* m_directInput;
    CDI8GamepadManager m_gamepads;
    bool m_keyboardAndMouseEnabled;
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

#endif /* GUCEF_INPUT_DI8_CDI8DRIVER_H ? */
