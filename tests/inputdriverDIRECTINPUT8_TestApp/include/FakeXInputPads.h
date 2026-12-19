/*
 *  inputdriverDIRECTINPUT8_TestApp: GUCEF test application for the DirectInput 8 and XInput input driver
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

#ifndef GUCEF_INPUT_DI8_TESTAPP_FAKEXINPUTPADS_H
#define GUCEF_INPUT_DI8_TESTAPP_FAKEXINPUTPADS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_DI8_XINPUTLAYOUT_H
#include "inputdriverDIRECTINPUT8_XInputLayout.h"
#define GUCEF_INPUT_DI8_XINPUTLAYOUT_H
#endif /* GUCEF_INPUT_DI8_XINPUTLAYOUT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The XInput library of a test: four slots whose pads and states the test sets, and a record of the calls */
class CFakeXInputPads
{
    public:

    CFakeXInputPads( void );

    INPUT::DI8::TXInputFunctions GetFunctions( void );

    void Plug( UInt32 slot );
    void Unplug( UInt32 slot );
    INPUT::DI8::TXInputGamepadLayout& Pad( UInt32 slot );

    /** A new packet number: the pad state changed */
    void Touch( UInt32 slot );

    UInt32 GetStateCallCount( UInt32 slot ) const;
    UInt32 GetSetStateCallCount( void ) const;
    UInt16 GetLeftMotor( UInt32 slot ) const;
    UInt16 GetRightMotor( UInt32 slot ) const;

    private:

    static UInt32 GetState( void* userData, UInt32 slot, INPUT::DI8::TXInputStateLayout* state );
    static UInt32 SetState( void* userData, UInt32 slot, UInt16 leftMotorSpeed, UInt16 rightMotorSpeed );

    bool m_plugged[ 4 ];
    INPUT::DI8::TXInputStateLayout m_states[ 4 ];
    UInt32 m_getStateCalls[ 4 ];
    UInt32 m_setStateCalls;
    UInt16 m_leftMotor[ 4 ];
    UInt16 m_rightMotor[ 4 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_DI8_TESTAPP_FAKEXINPUTPADS_H ? */
