/*
 *  gucefINPUT: GUCEF module providing input device interaction
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

#ifndef GUCEF_INPUT_CINPUTDRIVER_H
#define GUCEF_INPUT_CINPUTDRIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ESTRUCTS_H
#include "EStructs.h"
#define ESTRUCTS_H
#endif /* ESTRUCTS_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef CINPUTCONTEXT_H
#include "CInputContext.h"
#define CINPUTCONTEXT_H
#endif /* CINPUTCONTEXT_H ? */

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

#ifndef GUCEF_INPUT_CGAMEPADDESCRIPTOR_H
#include "gucefINPUT_CGamepadDescriptor.h"
#define GUCEF_INPUT_CGAMEPADDESCRIPTOR_H
#endif /* GUCEF_INPUT_CGAMEPADDESCRIPTOR_H ? */

#ifndef GUCEF_INPUT_CTOUCHPOINT_H
#include "gucefINPUT_CTouchPoint.h"
#define GUCEF_INPUT_CTOUCHPOINT_H
#endif /* GUCEF_INPUT_CTOUCHPOINT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF{ namespace CORE { class CValueList; } }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CInputContext;
class CInputController;

/*-------------------------------------------------------------------------*/

class GUCEF_INPUT_PUBLIC_CPP CInputDriver
{
    public:
    
    CInputDriver( void );

    virtual ~CInputDriver();        
    
    virtual const CORE::TVersion* GetVersion( void ) = 0;

    virtual CString GetName( void ) const = 0;

    /**
     *  Attempts to convert the given KeyCode into a unicode 
     *  compatible value.
     *
     *  @param keyCode the keyCode to translate into unicode
     *  @param keyModifiers placeholder for the key modifier flags
     *  @param unicode the output variable for the unicode translation
     *  @return whether the KeyCode could be converted 
     */
    virtual bool GetUnicodeForKeyCode( const KeyCode keyCode     ,
                                       const UInt32 keyModifiers ,
                                       UInt32& unicode           ) const;

    /**
     *  Whether a physical text keyboard (USB, Bluetooth, built in) is attached.
     *  Drivers that cannot tell keep the default: false.
     */
    virtual bool HasHardwareKeyboard( void ) const;

    /**
     *  Runs the motors of a gamepad of this driver (0..1 each) for a duration; 0 for every strength stops them.
     *  Drivers without rumble keep the default: false.
     */
    virtual bool SetGamepadRumble( const Int32 deviceID           ,
                                   const Float32 lowFrequency     ,
                                   const Float32 highFrequency    ,
                                   const Float32 leftTrigger      ,
                                   const Float32 rightTrigger     ,
                                   const UInt32 durationInMs      );

    /**
     *  Plays a pattern on the haptic actuator of the device itself (the vibrator of a phone).
     *  Drivers without one keep the default: false.
     */
    virtual bool PlayDeviceHaptic( const EDeviceHapticPattern pattern );

    /**
     *  Tells the driver that the devices of the system changed (WM_DEVICECHANGE on Windows), so it looks for new and
     *  removed devices now instead of at its next periodic check. Drivers that do not need it keep the default: false.
     */
    virtual bool NotifyDeviceChange( void );

    protected:
    friend class CInputController;
    
    virtual bool OnUpdate( const UInt64 tickcount               ,
                           const Float64 updateDeltaInMilliSecs ,
                           CInputContext* context               ) = 0;        
    
    virtual CInputContext* CreateContext( const CORE::CValueList& params ) = 0;
    
    virtual void DeleteContext( CInputContext* context ) = 0;

    protected:
    
    void InjectMouseButtonChange( const Int32 contextId    ,  
                                  const Int32 deviceIndex  ,
                                  const UInt32 buttonIndex ,
                                  const bool buttonPressed );

    void InjectMouseMove( const Int32 contextId   ,
                          const Int32 deviceIndex ,
                          const Int32 xPos        ,
                          const Int32 yPos        ,
                          const Int32 xDelta      ,
                          const Int32 yDelta      );

    void InjectKeyboardKeyChange( const Int32 contextId   ,
                                  const Int32 deviceIndex ,
                                  const KeyCode keyCode   ,
                                  const bool keyPressed   );

    /** A variable of a mouse changed, see CMouse::EMouseVariable (the wheel: 'valueDelta' notches, up is positive) */
    void InjectMouseVariableChange( const Int32 contextId     ,
                                    const Int32 deviceIndex   ,
                                    const UInt32 variableIndex ,
                                    const Int32 value         ,
                                    const Int32 valueDelta    );

    /** Text typed on a keyboard, UTF-8 */
    void InjectKeyboardText( const Int32 contextId   ,
                             const Int32 deviceIndex ,
                             const CString& utf8Text );

    void AddMouse( const Int32 deviceID );
    
    void RemoveMouse( const Int32 deviceID );
    
    void AddKeyboard( const Int32 deviceID );
    
    void RemoveKeyboard( const Int32 deviceID );
    
    void AddDevice( const Int32 deviceID );
    
    void RemoveDevice( const Int32 deviceID );

    /** A boolean control (button) of a raw device changed */
    void InjectDeviceBooleanChange( const Int32 deviceID, const UInt32 index, const bool state );

    /** A variable control (axis, slider, hat) of a raw device changed */
    void InjectDeviceVariableChange( const Int32 deviceID, const UInt32 index, const Float32 value );

    /** Adds a gamepad; the descriptor's device id is set to deviceID and the controller gives the player index */
    void AddGamepad( const Int32 deviceID, const CGamepadDescriptor& descriptor );

    /** Removes a gamepad after releasing every button and resting every axis */
    void RemoveGamepad( const Int32 deviceID );

    /** A button of a gamepad; timestamp in microseconds on the system's monotonic clock, 0 for the controller's clock */
    void InjectGamepadButtonChange( const Int32 deviceID, const EGamepadButton button, const bool pressed, const UInt64 timestamp );

    /** An axis of a gamepad: sticks -1..1 with Y positive down, triggers 0..1 */
    void InjectGamepadAxisChange( const Int32 deviceID, const EGamepadAxis axis, const Float32 value, const UInt64 timestamp );

    /** Adds a touch surface of an input context (window) */
    void AddTouchSurface( const Int32 deviceID, const Int32 contextId );

    /** Removes a touch surface after cancelling its contacts */
    void RemoveTouchSurface( const Int32 deviceID );

    /** A contact that changed in the frame in progress */
    void InjectTouchPoint( const Int32 deviceID, const CTouchPoint& point, const UInt64 timestamp );

    /** Ends the touch frame in progress */
    void InjectTouchFrameEnd( const Int32 deviceID, const UInt64 timestamp );
                          
    private:
    
    CInputController* m_controller;                              
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CInputDriver, MT::CMutex > TInputDriverPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
          
#endif /* GUCEF_INPUT_CINPUTDRIVER_H ? */
