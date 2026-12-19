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

#ifndef GUCEF_INPUT_DI8_CXINPUTGAMEPADS_H
#define GUCEF_INPUT_DI8_CXINPUTGAMEPADS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#include "gucefINPUT_CRawJoystickReporter.h"
#define GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#endif /* GUCEF_INPUT_CRAWJOYSTICKREPORTER_H ? */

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
namespace INPUT {
namespace DI8 {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The four XInput slots as gamepads. A connected slot is read at every update; an empty slot is checked again only
 *  after the empty slot interval, one slot per update, because XInput is slow on empty slots. A pad that appears is
 *  attached with the XInput layout; a slot that fails is detached.
 *
 *  XInput has no rumble duration: the motors are stopped by the update after the duration.
 */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CXInputGamepads
{
    public:

    static const UInt32 SlotCount = 4;
    static const Int32 FirstDeviceId = 0x03000000;
    static const UInt32 DefaultEmptySlotIntervalInMilliseconds = 2000;

    /** The mapping text of the XInput layout: raw buttons are the bits of the button word, raw axes the sticks and triggers */
    static const char* XInputMappingText;

    /** The mapping GUID of XInput pads ("xinput" in its first bytes) */
    static const char* XInputMappingGuid;

    CXInputGamepads( void );
    ~CXInputGamepads();

    void SetFunctions( const TXInputFunctions& functions );
    bool HasFunctions( void ) const;

    void SetEmptySlotInterval( UInt32 milliseconds );

    /** Reads the slots that are due and reports to the callbacks; nowInMilliseconds is a monotonic clock */
    void Update( const TInputCallbacks* callbacks, UInt64 nowInMilliseconds, UInt64 timeInMicroseconds );

    /** Announces the connected pads with what they hold, to an input context that starts to get the reports */
    void AttachAll( const TInputCallbacks& callbacks );

    /** Announces that the connected pads are gone, to an input context that stops getting the reports */
    void DetachAll( const TInputCallbacks& callbacks );

    /** Rumble of the two motors; false when the device is no connected pad of these slots */
    bool SetRumble( Int32 deviceId, Float32 lowFrequency, Float32 highFrequency, UInt32 durationInMilliseconds, UInt64 nowInMilliseconds );

    bool IsConnected( UInt32 slot ) const;
    UInt32 GetConnectedCount( void ) const;
    bool IsDeviceOfThese( Int32 deviceId ) const;

    /** Stops the motors of every connected pad */
    void StopAllRumble( void );

    private:

    CXInputGamepads( const CXInputGamepads& src );              /**< not implemented */
    CXInputGamepads& operator=( const CXInputGamepads& src );   /**< not implemented */

    void ReadSlot( UInt32 slot, const TInputCallbacks* callbacks, UInt64 nowInMilliseconds, UInt64 timeInMicroseconds );
    void ApplyState( UInt32 slot, const TXInputStateLayout& state );
    void Connect( UInt32 slot, const TInputCallbacks* callbacks );
    void Disconnect( UInt32 slot, const TInputCallbacks* callbacks );

    TXInputFunctions m_functions;
    bool m_hasFunctions;
    UInt32 m_emptySlotInterval;
    CGamepadMapping m_mapping;
    bool m_connected[ SlotCount ];
    UInt32 m_lastPacket[ SlotCount ];
    UInt64 m_nextEmptyCheck[ SlotCount ];
    UInt64 m_rumbleEnd[ SlotCount ];
    bool m_isRumbling[ SlotCount ];
    UInt32 m_nextEmptySlot;
    CRawJoystickReporter m_reporters[ SlotCount ];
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

#endif /* GUCEF_INPUT_DI8_CXINPUTGAMEPADS_H ? */
