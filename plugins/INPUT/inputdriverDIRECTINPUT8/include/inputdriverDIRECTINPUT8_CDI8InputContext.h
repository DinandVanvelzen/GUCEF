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

#ifndef GUCEF_INPUT_DI8_CDI8INPUTCONTEXT_H
#define GUCEF_INPUT_DI8_CDI8INPUTCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_DI8_DIRECTINPUTHEADERS_H
#include "inputdriverDIRECTINPUT8_DirectInputHeaders.h"
#define GUCEF_INPUT_DI8_DIRECTINPUTHEADERS_H
#endif /* GUCEF_INPUT_DI8_DIRECTINPUTHEADERS_H ? */

#ifndef GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#include "inputdriverpluginstructs.h"
#define GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#endif /* GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H ? */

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
 *  An input context of the driver: the callbacks of the context and, when it has a window, the system keyboard and
 *  mouse read through DirectInput while the window has the focus (non-exclusive: the mouse stays with the system).
 *  Key codes are the DirectInput key codes, which the key codes of gucefINPUT are.
 */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CDI8InputContext
{
    public:

    static const Int32 KeyboardDeviceId = 0;
    static const Int32 MouseDeviceId = 0;
    static const UInt32 KeyCount = 256;
    static const UInt32 MouseButtonCount = 8;

    CDI8InputContext( const TInputCallbacks& callbacks );

    ~CDI8InputContext();

    /** Opens the keyboard and the mouse of the window; false when DirectInput refuses them */
    bool OpenKeyboardAndMouse( IDirectInput8A* directInput, HWND window );

    void Close( void );

    bool HasKeyboardAndMouse( void ) const;

    const TInputCallbacks* GetCallbacks( void ) const;

    /** Reads the keyboard and the mouse and reports what changed */
    void Update( void );

    /** The state of every key: 1 down, 0 up */
    const UInt8* GetKeyStates( void ) const;

    bool IsKeyDown( UInt32 keyIndex ) const;

    bool IsMouseButtonDown( UInt32 buttonIndex ) const;

    Int32 GetMouseX( void ) const;

    Int32 GetMouseY( void ) const;

    private:

    CDI8InputContext( const CDI8InputContext& src );                /**< not implemented */
    CDI8InputContext& operator=( const CDI8InputContext& src );     /**< not implemented */

    static const UInt32 KeyboardBufferSize = 64;
    static const UInt32 MouseBufferSize = 128;

    bool OpenKeyboard( void );
    bool OpenMouse( void );
    void ReadKeyboard( void );
    void ResyncKeyboard( void );
    void ReadMouse( void );
    void SetKey( UInt32 keyIndex, bool isDown );
    void UpdateModifiers( void );
    void ReportMouseMove( Int32 deltaX, Int32 deltaY );

    TInputCallbacks m_callbacks;
    IDirectInput8A* m_directInput;
    HWND m_window;
    IDirectInputDevice8A* m_keyboard;
    IDirectInputDevice8A* m_mouse;
    DIDEVICEOBJECTDATA m_keyboardBuffer[ KeyboardBufferSize ];
    DIDEVICEOBJECTDATA m_mouseBuffer[ MouseBufferSize ];
    UInt8 m_keyStates[ KeyCount ];
    bool m_mouseButtons[ MouseButtonCount ];
    UInt32 m_keyModifiers;
    Int32 m_mouseX;
    Int32 m_mouseY;
    Int32 m_wheelPosition;
    Int32 m_wheelRemainder;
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

#endif /* GUCEF_INPUT_DI8_CDI8INPUTCONTEXT_H ? */
