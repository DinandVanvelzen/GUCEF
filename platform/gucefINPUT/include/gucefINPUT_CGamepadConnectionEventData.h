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

#ifndef GUCEF_INPUT_CGAMEPADCONNECTIONEVENTDATA_H
#define GUCEF_INPUT_CGAMEPADCONNECTIONEVENTDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef GUCEF_INPUT_CGAMEPADDESCRIPTOR_H
#include "gucefINPUT_CGamepadDescriptor.h"
#define GUCEF_INPUT_CGAMEPADDESCRIPTOR_H
#endif /* GUCEF_INPUT_CGAMEPADDESCRIPTOR_H ? */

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

/** A gamepad attached or detached: CInputController::GamepadAttachedEvent and GamepadDetachedEvent */
class GUCEF_INPUT_PUBLIC_CPP CGamepadConnectionEventData : public CORE::CICloneable
{
    public:

    CGamepadConnectionEventData( Int32 deviceId, const CGamepadDescriptor& descriptor );

    virtual ~CGamepadConnectionEventData();

    Int32 GetDeviceId( void ) const;

    /** With the player index the controller gave the gamepad */
    const CGamepadDescriptor& GetDescriptor( void ) const;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    Int32 m_deviceId;
    CGamepadDescriptor m_descriptor;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CGAMEPADCONNECTIONEVENTDATA_H ? */
