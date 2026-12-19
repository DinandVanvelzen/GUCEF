/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_INPUT_CGAMEPADSTATE_H
#define GUCEF_INPUT_CGAMEPADSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef GUCEF_INPUT_GAMEPADTYPES_H
#include "gucefINPUT_GamepadTypes.h"
#define GUCEF_INPUT_GAMEPADTYPES_H
#endif /* GUCEF_INPUT_GAMEPADTYPES_H ? */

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

/**
 *  The state of a gamepad in the standard layout: every button, every axis (after mapping, before dead zones), the
 *  sequence number of the last change and the time stamp of the driver of that change in microseconds.
 *  Fixed size: copying it allocates nothing. It is the event data of CGamepad::GamepadStateEvent.
 */
class GUCEF_INPUT_PUBLIC_CPP CGamepadState : public CORE::CICloneable
{
    public:

    CGamepadState( void );

    CGamepadState( const CGamepadState& src );

    virtual ~CGamepadState();

    CGamepadState& operator=( const CGamepadState& src );

    Int32 GetDeviceId( void ) const;
    void SetDeviceId( Int32 deviceId );

    bool IsButtonPressed( EGamepadButton button ) const;
    void SetButtonPressed( EGamepadButton button, bool pressed );

    Float32 GetAxis( EGamepadAxis axis ) const;
    void SetAxis( EGamepadAxis axis, Float32 value );

    /** Releases every button, centres the sticks and rests the triggers */
    void Reset( void );

    /** Whether nothing is pressed and every axis is within the given distance of its rest */
    bool IsAtRest( Float32 tolerance ) const;

    UInt64 GetSequenceNumber( void ) const;
    void SetSequenceNumber( UInt64 sequenceNumber );

    UInt64 GetTimestampInMicroseconds( void ) const;
    void SetTimestampInMicroseconds( UInt64 timestamp );

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    Int32 m_deviceId;
    bool m_buttons[ GAMEPADBUTTON_COUNT ];
    Float32 m_axes[ GAMEPADAXIS_COUNT ];
    UInt64 m_sequenceNumber;
    UInt64 m_timestamp;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CGAMEPADSTATE_H ? */
