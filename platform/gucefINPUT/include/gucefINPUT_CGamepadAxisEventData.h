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

#ifndef GUCEF_INPUT_CGAMEPADAXISEVENTDATA_H
#define GUCEF_INPUT_CGAMEPADAXISEVENTDATA_H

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

/** An axis of a gamepad changed: CGamepad::GamepadAxisEvent. The value is raw: after mapping, before dead zones */
class GUCEF_INPUT_PUBLIC_CPP CGamepadAxisEventData : public CORE::CICloneable
{
    public:

    CGamepadAxisEventData( Int32 deviceId, EGamepadAxis axis, Float32 value, UInt64 timestampInMicroseconds );

    virtual ~CGamepadAxisEventData();

    Int32 GetDeviceId( void ) const;

    EGamepadAxis GetAxis( void ) const;

    Float32 GetValue( void ) const;

    /** The time of the driver, on the clock of CInputController::GetInputTimeInMicroseconds() */
    UInt64 GetTimestampInMicroseconds( void ) const;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    Int32 m_deviceId;
    EGamepadAxis m_axis;
    Float32 m_value;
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

#endif /* GUCEF_INPUT_CGAMEPADAXISEVENTDATA_H ? */
