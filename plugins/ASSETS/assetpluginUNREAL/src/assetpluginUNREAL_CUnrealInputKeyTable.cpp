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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTKEYTABLE_H
#include "assetpluginUNREAL_CUnrealInputKeyTable.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTKEYTABLE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTKEYTABLE_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct SKeyRule
{
    const char* key;
    const char* path;
};

/** The keys with a name of their own; the order does not matter */
const SKeyRule g_keys[] =
{
    /* mouse */
    { "MouseX", "mouse/delta/x" }, { "MouseY", "mouse/delta/y" }, { "Mouse2D", "mouse/delta" }, { "MouseWheelAxis", "mouse/scroll/y" },
    { "MouseScrollUp", "mouse/scroll/up" }, { "MouseScrollDown", "mouse/scroll/down" },
    { "LeftMouseButton", "mouse/leftButton" }, { "RightMouseButton", "mouse/rightButton" }, { "MiddleMouseButton", "mouse/middleButton" },
    { "ThumbMouseButton", "mouse/backButton" }, { "ThumbMouseButton2", "mouse/forwardButton" },

    /* keyboard */
    { "BackSpace", "keyboard/backspace" }, { "Tab", "keyboard/tab" }, { "Enter", "keyboard/enter" }, { "Pause", "keyboard/pause" },
    { "CapsLock", "keyboard/capsLock" }, { "Escape", "keyboard/escape" }, { "SpaceBar", "keyboard/space" },
    { "PageUp", "keyboard/pageUp" }, { "PageDown", "keyboard/pageDown" }, { "End", "keyboard/end" }, { "Home", "keyboard/home" },
    { "Left", "keyboard/leftArrow" }, { "Up", "keyboard/upArrow" }, { "Right", "keyboard/rightArrow" }, { "Down", "keyboard/downArrow" },
    { "Insert", "keyboard/insert" }, { "Delete", "keyboard/delete" },
    { "Zero", "keyboard/0" }, { "One", "keyboard/1" }, { "Two", "keyboard/2" }, { "Three", "keyboard/3" }, { "Four", "keyboard/4" },
    { "Five", "keyboard/5" }, { "Six", "keyboard/6" }, { "Seven", "keyboard/7" }, { "Eight", "keyboard/8" }, { "Nine", "keyboard/9" },
    { "NumPadZero", "keyboard/numpad0" }, { "NumPadOne", "keyboard/numpad1" }, { "NumPadTwo", "keyboard/numpad2" },
    { "NumPadThree", "keyboard/numpad3" }, { "NumPadFour", "keyboard/numpad4" }, { "NumPadFive", "keyboard/numpad5" },
    { "NumPadSix", "keyboard/numpad6" }, { "NumPadSeven", "keyboard/numpad7" }, { "NumPadEight", "keyboard/numpad8" },
    { "NumPadNine", "keyboard/numpad9" },
    { "Multiply", "keyboard/numpadMultiply" }, { "Add", "keyboard/numpadPlus" }, { "Subtract", "keyboard/numpadMinus" },
    { "Decimal", "keyboard/numpadPeriod" }, { "Divide", "keyboard/numpadDivide" },
    { "NumLock", "keyboard/numLock" }, { "ScrollLock", "keyboard/scrollLock" },
    { "LeftShift", "keyboard/leftShift" }, { "RightShift", "keyboard/rightShift" },
    { "LeftControl", "keyboard/leftCtrl" }, { "RightControl", "keyboard/rightCtrl" },
    { "LeftAlt", "keyboard/leftAlt" }, { "RightAlt", "keyboard/rightAlt" },
    { "LeftCommand", "keyboard/leftMeta" }, { "RightCommand", "keyboard/rightMeta" },
    { "Semicolon", "keyboard/semicolon" }, { "Equals", "keyboard/equals" }, { "Comma", "keyboard/comma" }, { "Hyphen", "keyboard/minus" },
    { "Period", "keyboard/period" }, { "Slash", "keyboard/slash" }, { "Tilde", "keyboard/backquote" }, { "LeftBracket", "keyboard/leftBracket" },
    { "Backslash", "keyboard/backslash" }, { "RightBracket", "keyboard/rightBracket" }, { "Apostrophe", "keyboard/quote" },

    /* gamepad */
    { "Gamepad_LeftX", "gamepad/leftStick/x" }, { "Gamepad_LeftY", "gamepad/leftStick/y" },
    { "Gamepad_RightX", "gamepad/rightStick/x" }, { "Gamepad_RightY", "gamepad/rightStick/y" },
    { "Gamepad_Left2D", "gamepad/leftStick" }, { "Gamepad_Right2D", "gamepad/rightStick" },
    { "Gamepad_LeftTriggerAxis", "gamepad/leftTrigger" }, { "Gamepad_RightTriggerAxis", "gamepad/rightTrigger" },
    { "Gamepad_LeftTrigger", "gamepad/leftTrigger" }, { "Gamepad_RightTrigger", "gamepad/rightTrigger" },
    { "Gamepad_LeftThumbstick", "gamepad/leftStickPress" }, { "Gamepad_RightThumbstick", "gamepad/rightStickPress" },
    { "Gamepad_Special_Left", "gamepad/select" }, { "Gamepad_Special_Right", "gamepad/start" },
    { "Gamepad_FaceButton_Bottom", "gamepad/buttonSouth" }, { "Gamepad_FaceButton_Right", "gamepad/buttonEast" },
    { "Gamepad_FaceButton_Left", "gamepad/buttonWest" }, { "Gamepad_FaceButton_Top", "gamepad/buttonNorth" },
    { "Gamepad_LeftShoulder", "gamepad/leftShoulder" }, { "Gamepad_RightShoulder", "gamepad/rightShoulder" },
    { "Gamepad_DPad_Up", "gamepad/dpad/up" }, { "Gamepad_DPad_Down", "gamepad/dpad/down" },
    { "Gamepad_DPad_Left", "gamepad/dpad/left" }, { "Gamepad_DPad_Right", "gamepad/dpad/right" },
    { "Gamepad_LeftStick_Up", "gamepad/leftStick/up" }, { "Gamepad_LeftStick_Down", "gamepad/leftStick/down" },
    { "Gamepad_LeftStick_Left", "gamepad/leftStick/left" }, { "Gamepad_LeftStick_Right", "gamepad/leftStick/right" },
    { "Gamepad_RightStick_Up", "gamepad/rightStick/up" }, { "Gamepad_RightStick_Down", "gamepad/rightStick/down" },
    { "Gamepad_RightStick_Left", "gamepad/rightStick/left" }, { "Gamepad_RightStick_Right", "gamepad/rightStick/right" },

    /* touch: Touch1 to Touch10 have their own rule below */
    { "Gesture_Pinch", "touch/gesture/pinch" }, { "Gesture_Flick", "touch/gesture/flick" }, { "Gesture_Rotate", "touch/gesture/rotate" },
    { "Gesture_SwipeLeft", "touch/gesture/swipeLeft" }, { "Gesture_SwipeRight", "touch/gesture/swipeRight" },
    { "Gesture_SwipeUp", "touch/gesture/swipeUp" }, { "Gesture_SwipeDown", "touch/gesture/swipeDown" },
    { "Gesture_Tap", "touch/gesture/tap" }, { "Gesture_LongPress", "touch/gesture/longPress" },

    /* motion sensors */
    { "Tilt", "sensor/tilt" }, { "RotationRate", "sensor/rotationRate" }, { "Gravity", "sensor/gravity" }, { "Acceleration", "sensor/acceleration" }
};

const UInt32 g_keyCount = sizeof( g_keys ) / sizeof( SKeyRule );

/** The prefixes of the keys of the hand controllers of the headsets */
const char* const g_headsetPrefixes[] = { "Vive_", "ValveIndex_", "OculusTouch_", "MixedReality_", "MotionController_", "Oculus_", "Daydream_", "GoogleDaydream_", "SteamVR_", "HoloLens_" };

const UInt32 g_headsetPrefixCount = sizeof( g_headsetPrefixes ) / sizeof( const char* );

/*-------------------------------------------------------------------------*/

/** The first letter in lower case: "Thumbstick" gives "thumbstick", "A" gives "a" */
CORE::CString
LowerFirst( const CORE::CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
        return text;
    return text.SubstrFromRange( 0, 1 ).Lowercase() + text.SubstrFromRange( 1, text.Length() );
}

/*-------------------------------------------------------------------------*/

/** The first letter in upper case: "pressed" gives "Pressed" */
CORE::CString
UpperFirst( const CORE::CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
        return text;
    return text.SubstrFromRange( 0, 1 ).Uppercase() + text.SubstrFromRange( 1, text.Length() );
}

/*-------------------------------------------------------------------------*/

/** The tokens from 'first' on as one name in camel case: "Left", "Stick", "Click" from 1 gives "stickClick" */
CORE::CString
CamelFrom( const CORE::CString::StringVector& tokens, size_t first )
{GUCEF_TRACE;

    CORE::CString name;
    for ( size_t i=first; i<tokens.size(); ++i )
        name += first == i ? LowerFirst( tokens[ i ] ) : UpperFirst( tokens[ i ] );
    return name;
}

/*-------------------------------------------------------------------------*/

bool
IsHand( const CORE::CString& token )
{GUCEF_TRACE;

    return "Left" == token || "Right" == token;
}

/*-------------------------------------------------------------------------*/

/** "Vive_Right_Thumbstick_X" gives "xr/right/thumbstick/x" */
bool
MapHeadsetKey( const CORE::CString& keyName, CORE::CString& path )
{GUCEF_TRACE;

    bool hasPrefix = false;
    for ( UInt32 i=0; i<g_headsetPrefixCount && !hasPrefix; ++i )
        hasPrefix = keyName.StartsWith( g_headsetPrefixes[ i ] );
    if ( !hasPrefix )
        return false;

    CORE::CString::StringVector tokens = keyName.ParseElements( '_', false );
    if ( tokens.size() < 3 || !IsHand( tokens[ 1 ] ) )
        return false;
    CORE::CString component;
    CORE::CString suffix;
    size_t last = tokens.size();
    const CORE::CString& tail = tokens[ last - 1 ];
    if ( last > 3 )
    {
        if ( "Axis" == tail ) { --last; }
        else if ( "Click" == tail ) { suffix = "Pressed"; --last; }
        else if ( "Touch" == tail ) { suffix = "Touched"; --last; }
        else if ( "X" == tail || "Y" == tail || "Up" == tail || "Down" == tail || "Left" == tail || "Right" == tail ) { component = tail.Lowercase(); --last; }
    }
    if ( last <= 2 )
        return false;
    CORE::CString::StringVector control( tokens.begin() + 2, tokens.begin() + last );
    path = "xr/" + tokens[ 1 ].Lowercase() + "/" + CamelFrom( control, 0 ) + suffix;
    if ( !component.IsNULLOrEmpty() )
        path += "/" + component;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Touch1 to Touch10: touch/0/press to touch/9/press */
bool
MapTouchKey( const CORE::CString& keyName, CORE::CString& path )
{GUCEF_TRACE;

    if ( !keyName.StartsWith( "Touch" ) || keyName.Length() < 6 || keyName.Length() > 7 )
        return false;
    const CORE::CString number = keyName.SubstrFromRange( 5, keyName.Length() );
    for ( UInt32 i=0; i<number.Length(); ++i )
        if ( number[ i ] < '0' || number[ i ] > '9' )
            return false;
    const Int32 index = CORE::StringToInt32( number );
    if ( index < 1 )
        return false;
    path = "touch/" + CORE::Int32ToString( index - 1 ) + "/press";
    return true;
}

/*-------------------------------------------------------------------------*/

/** A..Z and F1..F24; the function keys above F15 have a path but no name in the vocabulary of gucefINPUT */
bool
MapLetterOrFunctionKey( const CORE::CString& keyName, CORE::CString& path, bool& isInVocabulary )
{GUCEF_TRACE;

    isInVocabulary = false;

    if ( 1 == keyName.Length() )
    {
        const UInt32 c = keyName[ 0 ];
        if ( c >= 'A' && c <= 'Z' )
        {
            path = "keyboard/" + keyName.Lowercase();
            isInVocabulary = true;
            return true;
        }
        return false;
    }
    if ( 'F' == keyName[ 0 ] && keyName.Length() <= 3 )
    {
        const CORE::CString number = keyName.SubstrFromRange( 1, keyName.Length() );
        for ( UInt32 i=0; i<number.Length(); ++i )
            if ( number[ i ] < '0' || number[ i ] > '9' )
                return false;
        const Int32 index = CORE::StringToInt32( number );
        if ( index < 1 || index > 24 )
            return false;
        path = "keyboard/f" + number;
        isInVocabulary = index <= 15;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** "Android_Back" gives "android/back", "Steam_Touch_0" gives "steam/touch0" */
bool
MapPrefixedKey( const CORE::CString& keyName, CORE::CString& path )
{GUCEF_TRACE;

    static const char* const prefixes[] = { "Android_", "Steam_", "Virtual_", "Platform_" };
    for ( UInt32 i=0; i<sizeof( prefixes ) / sizeof( const char* ); ++i )
        if ( keyName.StartsWith( prefixes[ i ] ) )
        {
            CORE::CString::StringVector tokens = keyName.ParseElements( '_', false );
            if ( tokens.size() < 2 )
                return false;
            path = tokens[ 0 ].Lowercase() + "/" + CamelFrom( tokens, 1 );
            return true;
        }
    return false;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealInputKeyTable::GetControlPath( const CORE::CString& keyName, CORE::CString& path, bool& isInVocabulary )
{GUCEF_TRACE;

    isInVocabulary = false;
    for ( UInt32 i=0; i<g_keyCount; ++i )
        if ( keyName == g_keys[ i ].key )
        {
            path = g_keys[ i ].path;
            isInVocabulary = !path.StartsWith( "touch/gesture/" ) && !path.StartsWith( "sensor/" );
            return true;
        }

    bool isLetterInVocabulary = false;
    if ( MapLetterOrFunctionKey( keyName, path, isLetterInVocabulary ) )
    {
        isInVocabulary = isLetterInVocabulary;
        return true;
    }
    if ( MapTouchKey( keyName, path ) )
    {
        isInVocabulary = true;
        return true;
    }
    if ( MapHeadsetKey( keyName, path ) || MapPrefixedKey( keyName, path ) )
        return true;

    path = "unreal/" + keyName;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
