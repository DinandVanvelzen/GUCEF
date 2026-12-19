/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CINPUTMODALITYTRACKER_H
#define GUCEF_GUI_CINPUTMODALITYTRACKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_INPUT_GAMEPADTYPES_H
#include "gucefINPUT_GamepadTypes.h"
#define GUCEF_INPUT_GAMEPADTYPES_H
#endif /* GUCEF_INPUT_GAMEPADTYPES_H ? */

#ifndef GUCEF_GUI_MENUTYPES_H
#include "gucefGUI_MenuTypes.h"
#define GUCEF_GUI_MENUTYPES_H
#endif /* GUCEF_GUI_MENUTYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT { class CInputControllerBridge; }
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The kind of device the person used last */
enum EInputModality
{
    INPUTMODALITY_MOUSE     = 0 ,
    INPUTMODALITY_TOUCH     = 1 ,
    INPUTMODALITY_PEN       = 2 ,
    INPUTMODALITY_KEYBOARD  = 3 ,
    INPUTMODALITY_GAMEPAD   = 4
};
typedef enum EInputModality TInputModality;

/** The set of prompts (key caps, pad glyphs, touch gestures) that goes with the modality */
enum EInputPromptFamily
{
    INPUTPROMPTFAMILY_KEYBOARD  = 0 ,   /**< keyboard and mouse: also while a mouse is used on a machine with a keyboard */
    INPUTPROMPTFAMILY_GAMEPAD   = 1 ,
    INPUTPROMPTFAMILY_TOUCH     = 2
};
typedef enum EInputPromptFamily TInputPromptFamily;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Follows which kind of device the person used last, so prompts show the keys, the pad glyphs or the touch gestures
 *  that fit, and a menu opens in the size that fits the device. The input is told by the code that has it
 *  (NoteInput(), NoteMouseMove(), NoteStick(), or PollBridge() for the devices of a CInputControllerBridge). Only
 *  deliberate input changes the modality: a key or button press, a mouse button or a move of more than 3 mm, a stick
 *  beyond its inner dead zone plus 0.2, a touch. ModalityChangedEvent is raised with the new modality
 *  (CORE::TCloneableInt32) when it changes.
 *
 *  Pointer input that a controller produces (the trackpads of a handheld, a pad driver that moves the mouse) is told
 *  with NotePointerInput( true ): it moves the pointer and leaves the modality as it is while that setting is on, so prompts of a handheld stay pad prompts.
 */
class GUCEF_GUI_PUBLIC_CPP CInputModalityTracker : public CORE::CNotifier
{
    public:

    static const CORE::CEvent ModalityChangedEvent;     /**< CORE::TCloneableInt32: the new TInputModality */

    static const Float32 MouseMoveThresholdInMillimeters;   /**< 3 */
    static const Float32 StickMarginOverInnerDeadZone;      /**< 0.2 */

    static void RegisterEvents( void );

    CInputModalityTracker( void );

    virtual ~CInputModalityTracker();

    /** The modality; mouse until input says otherwise */
    TInputModality GetModality( void ) const;

    /** Sets the modality as if input of that kind arrived; false when it was that already */
    bool SetModality( TInputModality modality );

    /** A key or button press, a touch: deliberate input of the modality */
    bool NoteInput( TInputModality modality );

    /** A mouse or pen button press: 'fromController' for pointer input that a controller makes (see the class description) */
    bool NotePointerInput( bool fromController );

    /** The mouse or pen moved by this distance; the modality changes once the moves add up to more than the threshold */
    bool NoteMouseMove( Float32 millimeters, TInputModality modality = INPUTMODALITY_MOUSE );

    /** A stick is at this deflection with this inner dead zone: gamepad when it is beyond the dead zone plus the margin */
    bool NoteStick( Float32 deflection, Float32 innerDeadZone );

    /**
     *  Takes the last deliberate input of the bridge when there was one since the previous call
     *  @return whether the modality changed
     */
    bool PollBridge( const INPUT::CInputControllerBridge& bridge );

    /** The glyph set that goes with the modality */
    TInputPromptFamily GetPromptFamily( void ) const;

    /** The family of the pad of the last gamepad input, generic until a pad was used */
    INPUT::EGamepadFamily GetGamepadFamily( void ) const;

    /** The size class a menu opens in when it is left to choose: pointer, gamepad or touch */
    TMenuSizeClass GetDefaultMenuSizeClass( void ) const;

    /** The class of device of a menu input that the modality stands for */
    TMenuInputDevice GetMenuInputDevice( void ) const;

    /** Whether pointer input of a controller leaves the modality at gamepad, on by default */
    void SetSteamPointerCountsAsGamepad( bool countsAsGamepad );

    bool GetSteamPointerCountsAsGamepad( void ) const;

    private:

    CInputModalityTracker( const CInputModalityTracker& src );
    CInputModalityTracker& operator=( const CInputModalityTracker& src );

    private:

    TInputModality m_modality;
    INPUT::EGamepadFamily m_gamepadFamily;
    Float32 m_mouseMoveAccumulated;
    UInt64 m_lastBridgeSerial;
    bool m_steamPointerCountsAsGamepad;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CINPUTMODALITYTRACKER_H ? */
