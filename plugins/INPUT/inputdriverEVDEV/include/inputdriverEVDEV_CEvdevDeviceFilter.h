/*
 *  inputdriverEVDEV: GUCEF input driver for gamepads and joysticks through the event devices of Linux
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

#ifndef GUCEF_INPUT_EVDEV_CEVDEVDEVICEFILTER_H
#define GUCEF_INPUT_EVDEV_CEVDEVDEVICEFILTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H
#include "inputdriverEVDEV_CIEvdevSystem.h"
#define GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H
#endif /* GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace EVDEV {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The pads the driver leaves alone. Steam passes the vendor and product ids of the pads it reads itself (and offers as
 *  its virtual pad) in SDL_GAMECONTROLLER_IGNORE_DEVICES; SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT names the only pads
 *  to use. Both are lists of "0xVVVV/0xPPPP" separated by commas.
 */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CEvdevDeviceFilter
{
    public:

    static const char* IgnoreVariableName;          /**< "SDL_GAMECONTROLLER_IGNORE_DEVICES" */
    static const char* IgnoreExceptVariableName;    /**< "SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT" */

    CEvdevDeviceFilter( void );

    /** Reads the two variables from the environment */
    void LoadFromEnvironment( CIEvdevSystem& system );

    /** Sets the lists from their text form */
    void SetLists( const CString& ignoreList, const CString& ignoreExceptList );

    /** Whether the lists are applied; on by default (the option "ignore pads that Steam handles") */
    void SetEnabled( const bool enabled );
    bool IsEnabled( void ) const;

    bool IsIgnored( const UInt16 vendorId, const UInt16 productId ) const;

    private:

    typedef GUCEF::set< UInt32 > TDeviceKeySet;

    static void ParseList( const CString& text, TDeviceKeySet& keys );
    static UInt32 MakeKey( const UInt16 vendorId, const UInt16 productId );

    TDeviceKeySet m_ignored;
    TDeviceKeySet m_onlyThese;
    bool m_enabled;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EVDEV */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_EVDEV_CEVDEVDEVICEFILTER_H ? */
