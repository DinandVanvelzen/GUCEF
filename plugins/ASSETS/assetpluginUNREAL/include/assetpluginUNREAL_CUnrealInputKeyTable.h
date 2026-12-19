/*
 *  assetpluginUNREAL: The keys of the Unreal input system as control paths of gucefINPUT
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTKEYTABLE_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTKEYTABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The names of the keys of Unreal (EKeys of InputCoreTypes, the FKey names of the mappings of the Enhanced Input assets) as the
 *  control paths of gucefINPUT (CInputControlPath), which use the names of the Unity Input System layouts.
 *
 *  - keyboard: letters and digits, the arrows (Up, Down, Left, Right), the numpad, the function keys F1 to F24, the modifiers,
 *    the punctuation keys that have a name in the vocabulary of gucefINPUT;
 *  - mouse: MouseX and MouseY (mouse/delta/x and y), Mouse2D (mouse/delta), the buttons, the wheel (mouse/scroll/y);
 *  - gamepad: the face buttons, shoulders, triggers (the axis and the button form), thumbstick axes (gamepad/leftStick/x), the
 *    two dimensional sticks (Gamepad_Left2D is gamepad/leftStick), the D-pad, the special buttons (select, start);
 *  - touch: Touch1 to Touch10 (touch/0/press to touch/9/press) and the gestures (touch/gesture/<name>);
 *  - xr: the hand controller keys of the headsets (Vive_, ValveIndex_, OculusTouch_, MixedReality_, MotionController_ followed
 *    by the hand): "<headset>_<hand>_<control>[_<form>]" is xr/<hand>/<control>, the form Axis is the control itself, Click adds
 *    "Pressed", Touch adds "Touched", X, Y, Up, Down, Left and Right are components. Keys of different headsets for the same
 *    control have one path;
 *  - other prefixes (Android_, Steam_, Virtual_, Tilt, ...): "<device>/<control>" with the device in lower case.
 *
 *  A key that no rule covers is kept as "unreal/<KeyName>".
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealInputKeyTable
{
    public:

    /**
     *  @param keyName the FKey name ("SpaceBar")
     *  @param path the control path ("keyboard/space"); "unreal/<keyName>" for a key that has no rule
     *  @param isInVocabulary true when the path is a name of the Unity vocabulary that gucefINPUT binds to a device (keyboard, mouse,
     *         gamepad, touch); false for the paths of the xr device, the gestures and the other prefixes, which are mapped by
     *         their rule but have no device behind them yet, and for a key without a rule
     *  @return false for a key without a rule, true for the others
     */
    static bool GetControlPath( const CORE::CString& keyName, CORE::CString& path, bool& isInVocabulary );

    private:

    CUnrealInputKeyTable( void );   /**< not implemented: only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTKEYTABLE_H ? */
