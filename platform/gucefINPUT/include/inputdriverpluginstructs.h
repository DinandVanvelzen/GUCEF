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

#ifndef GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#define GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
namespace GUCEF {
namespace INPUT {
#endif /* __cplusplus */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnMouseButtonDown )  ( void* userData, const Int32 deviceID, const UInt32 buttonindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnMouseButtonUp )    ( void* userData, const Int32 deviceID, const UInt32 buttonindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnMouseMove )        ( void* userData, const Int32 deviceID, const Int32 xPos, const Int32 yPos, const Int32 xDelta, const Int32 yDelta ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnMouseVarChanged )  ( void* userData, const Int32 deviceID, const UInt32 varIndex, const Int32 value, const Int32 valueDelta ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnKeyboardKeyDown )  ( void* userData, const Int32 deviceID, const KeyCode keyCode, const UInt32 keyModStates ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnKeyboardKeyUp )    ( void* userData, const Int32 deviceID, const KeyCode keyCode, const UInt32 keyModStates ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnDeviceBooleanOn )  ( void* userData, const Int32 deviceID, const UInt32 stateindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnDeviceBooleanOff ) ( void* userData, const Int32 deviceID, const UInt32 stateindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnDeviceVarChanged ) ( void* userData, const Int32 deviceID, const UInt32 stateindex, const Float32 value ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnMouseAttached ) ( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnKeyboardAttached ) ( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnDeviceAttached ) ( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnMouseDetached ) ( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnKeyboardDetached ) ( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnDeviceDetached ) ( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/** Text typed on a keyboard, as the keyboard layout and input method made it: UTF-8, null terminated */
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnKeyboardText ) ( void* userData, const Int32 deviceID, const char* utf8Text ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*-------------------------------------------------------------------------*/

/**
 *  A gamepad as a driver describes it when it attaches. A memory layout of the plugin boundary (a struct of plain
 *  values shared between modules built apart): members are only added at the end, and structSize tells which exist.
 */
struct SGamepadDescriptorC
{
    UInt32 structSize;          /**< sizeof( TGamepadDescriptorC ) of the driver */
    UInt16 bus;                 /**< EGamepadBus */
    UInt16 vendorId;
    UInt16 productId;
    UInt16 version;
    UInt32 family;              /**< EGamepadFamily */
    UInt32 layoutSource;        /**< EGamepadLayoutSource */
    UInt32 capabilities;        /**< EGamepadCapability flags */
    UInt32 paddleCount;
    char displayName[ 128 ];    /**< UTF-8, null terminated */
    char mappingGuid[ 33 ];     /**< 32 hexadecimal digits, null terminated; empty when unknown */
};
typedef struct SGamepadDescriptorC TGamepadDescriptorC;

/**
 *  A contact of a touch surface as a driver reports it. A memory layout of the plugin boundary: members are only
 *  added at the end.
 */
struct STouchPointC
{
    Int32 touchId;              /**< stable while the contact lasts */
    UInt32 phase;               /**< ETouchPhase */
    Float32 x;                  /**< window pixels */
    Float32 y;
    Float32 pressure;           /**< 0..1, -1 when unknown */
    Float32 majorAxisInMm;      /**< 0 when unknown */
    Float32 minorAxisInMm;
    UInt32 toolType;            /**< ETouchToolType */
    UInt32 flags;               /**< ETouchPointFlag */
};
typedef struct STouchPointC TTouchPointC;

/*
 *  Gamepads and touch. Time stamps are microseconds on the monotonic clock of the system (CLOCK_MONOTONIC on Linux, the
 *  performance counter on Windows); 0 lets the input controller stamp the event with its own clock.
 */
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnGamepadAttached ) ( void* userData, const Int32 deviceID, const TGamepadDescriptorC* descriptor ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnGamepadDetached ) ( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnGamepadButton ) ( void* userData, const Int32 deviceID, const UInt32 button, const UInt32 pressed, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnGamepadAxis ) ( void* userData, const Int32 deviceID, const UInt32 axis, const Float32 value, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnTouchSurfaceAttached ) ( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnTouchSurfaceDetached ) ( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnTouch ) ( void* userData, const Int32 deviceID, const TTouchPointC* point, const UInt64 timeUs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTCALLBACK_OnTouchFrame ) ( void* userData, const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*-------------------------------------------------------------------------*/

struct SInputCallbacks
{
    TINPUTCALLBACK_OnMouseButtonDown  onMouseButtonDown;
    TINPUTCALLBACK_OnMouseButtonUp    onMouseButtonUp;
    TINPUTCALLBACK_OnMouseMove        onMouseMove;
    TINPUTCALLBACK_OnMouseVarChanged  onMouseVarChanged;
    TINPUTCALLBACK_OnKeyboardKeyDown  onKeyboardKeyDown;
    TINPUTCALLBACK_OnKeyboardKeyUp    onKeyboardKeyUp;
    TINPUTCALLBACK_OnDeviceBooleanOn  onDeviceBooleanOn;
    TINPUTCALLBACK_OnDeviceBooleanOff onDeviceBooleanOff;
    TINPUTCALLBACK_OnDeviceVarChanged onDeviceVarChanged;
    TINPUTCALLBACK_OnMouseAttached    onMouseAttached;
    TINPUTCALLBACK_OnKeyboardAttached onKeyboardAttached;
    TINPUTCALLBACK_OnDeviceAttached   onDeviceAttached;
    TINPUTCALLBACK_OnMouseDetached    onMouseDetached;
    TINPUTCALLBACK_OnKeyboardDetached onKeyboardDetached;
    TINPUTCALLBACK_OnDeviceDetached   onDeviceDetached;        
    void* userData;

    /*
     *  Members added later come after userData, so drivers built before them still find every member they know
     *  at the same place. A driver checks for NULL before calling these.
     */
    TINPUTCALLBACK_OnKeyboardText     onKeyboardText;
    TINPUTCALLBACK_OnGamepadAttached  onGamepadAttached;
    TINPUTCALLBACK_OnGamepadDetached  onGamepadDetached;
    TINPUTCALLBACK_OnGamepadButton    onGamepadButton;
    TINPUTCALLBACK_OnGamepadAxis      onGamepadAxis;
    TINPUTCALLBACK_OnTouchSurfaceAttached onTouchSurfaceAttached;
    TINPUTCALLBACK_OnTouchSurfaceDetached onTouchSurfaceDetached;
    TINPUTCALLBACK_OnTouch            onTouch;
    TINPUTCALLBACK_OnTouchFrame       onTouchFrame;
};
typedef struct SInputCallbacks TInputCallbacks;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
}; /* namespace INPUT */
}; /* namespace GUCEF */
#endif /* __cplusplus */

/*-------------------------------------------------------------------------*/
          
#endif /* GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H ? */
