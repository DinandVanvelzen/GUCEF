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

#ifndef GUCEF_GUI_MENUTYPES_H
#define GUCEF_GUI_MENUTYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  The types shared by the menu widgets (CRadialMenu, CListMenu) and their helper classes (CMenuMetrics, CRadialLayout,
 *  CRadialSelector, CMenuHoldTracker, CMenuEventData)
 */

/** The look of a radial menu: boxes on the ring, circles on the ring, or the ring cut into sectors */
enum ERadialMenuStyle
{
    RADIALSTYLE_TILE    = 0 ,
    RADIALSTYLE_ROUND   = 1 ,
    RADIALSTYLE_WEDGE   = 2
};
typedef enum ERadialMenuStyle TRadialMenuStyle;

/** Where the items of a radial menu go: on the fixed compass directions of the items, or evenly from north clockwise */
enum ERadialMenuPlacement
{
    RADIALPLACEMENT_COMPASS8    = 0 ,
    RADIALPLACEMENT_EVEN        = 1
};
typedef enum ERadialMenuPlacement TRadialMenuPlacement;

/** What opened a menu */
enum EMenuOpenTrigger
{
    MENUOPENTRIGGER_RELEASED    = 0 ,   /**< opened after the click or tap was complete: no drag gestures */
    MENUOPENTRIGGER_PRESSED     = 1 ,   /**< opened while the pointer is still down: a flick of the press runs an item */
    MENUOPENTRIGGER_KEY         = 2 ,
    MENUOPENTRIGGER_GAMEPAD     = 3
};
typedef enum EMenuOpenTrigger TMenuOpenTrigger;

/** The size class a menu is laid out in; chosen when it opens and kept while it is open */
enum EMenuSizeClass
{
    MENUSIZECLASS_AUTO              = 0 ,
    MENUSIZECLASS_POINTER           = 1 ,
    MENUSIZECLASS_GAMEPAD           = 2 ,
    MENUSIZECLASS_TOUCH             = 3 ,
    MENUSIZECLASS_TOUCHPORTRAIT     = 4 ,

    MENUSIZECLASS_COUNT             = 5
};
typedef enum EMenuSizeClass TMenuSizeClass;

/** The class of device an input of a menu came from */
enum EMenuInputDevice
{
    MENUINPUTDEVICE_NONE        = 0 ,
    MENUINPUTDEVICE_MOUSE       = 1 ,
    MENUINPUTDEVICE_TOUCH       = 2 ,
    MENUINPUTDEVICE_PEN         = 3 ,
    MENUINPUTDEVICE_KEYBOARD    = 4 ,
    MENUINPUTDEVICE_GAMEPAD     = 5
};
typedef enum EMenuInputDevice TMenuInputDevice;

/** What changed the focus of a menu */
enum EMenuFocusSource
{
    MENUFOCUSSOURCE_NONE        = 0 ,
    MENUFOCUSSOURCE_OPEN        = 1 ,   /**< the opening focus */
    MENUFOCUSSOURCE_POINTER     = 2 ,   /**< a mouse, pen or finger over the item */
    MENUFOCUSSOURCE_KEY         = 3 ,   /**< a directional key */
    MENUFOCUSSOURCE_STICK       = 4 ,
    MENUFOCUSSOURCE_DPAD        = 5 ,
    MENUFOCUSSOURCE_CYCLE       = 6 ,   /**< next or previous */
    MENUFOCUSSOURCE_SLOT        = 7 ,   /**< a compass slot action on an item it only focuses */
    MENUFOCUSSOURCE_FLICK       = 8 ,   /**< a flick on an item it only focuses */
    MENUFOCUSSOURCE_HOST        = 9     /**< the application (SetFocusedItem()) */
};
typedef enum EMenuFocusSource TMenuFocusSource;

/** How an item came to run */
enum EMenuActivationPath
{
    MENUACTIVATION_CLICK                = 0 ,
    MENUACTIVATION_TAP                  = 1 ,
    MENUACTIVATION_KEY                  = 2 ,   /**< accept from a keyboard */
    MENUACTIVATION_SLOT                 = 3 ,
    MENUACTIVATION_FLICK                = 4 ,
    MENUACTIVATION_ACCEPT               = 5 ,   /**< accept from a gamepad */
    MENUACTIVATION_HOLD                 = 6 ,
    MENUACTIVATION_PRESSTWICE           = 7 ,
    MENUACTIVATION_DOUBLEACTIVATION     = 8 ,
    MENUACTIVATION_HOLDRELEASE          = 9 ,
    MENUACTIVATION_SHORTCUT             = 10
};
typedef enum EMenuActivationPath TMenuActivationPath;

/** Why a menu closed */
enum EMenuCloseReason
{
    MENUCLOSE_RUN               = 0 ,
    MENUCLOSE_CANCELKEY         = 1 ,
    MENUCLOSE_OUTSIDE           = 2 ,
    MENUCLOSE_HUB               = 3 ,
    MENUCLOSE_SECONDARYCLICK    = 4 ,
    MENUCLOSE_REPLACED          = 5 ,
    MENUCLOSE_NOROOM            = 6 ,
    MENUCLOSE_HOST              = 7
};
typedef enum EMenuCloseReason TMenuCloseReason;

/** The sound cues a menu raises; the application plays them */
enum EMenuSoundCue
{
    MENUSOUND_OPEN              = 0 ,
    MENUSOUND_CLOSE             = 1 ,
    MENUSOUND_FOCUS             = 2 ,
    MENUSOUND_RUN               = 3 ,
    MENUSOUND_REFUSE            = 4 ,
    MENUSOUND_HOLD              = 5 ,   /**< lasts the hold; stopped by MENUSOUND_HOLDCANCEL */
    MENUSOUND_HOLDCOMPLETE      = 6 ,
    MENUSOUND_HOLDCANCEL        = 7 ,
    MENUSOUND_BACK              = 8 ,

    MENUSOUND_COUNT             = 9
};
typedef enum EMenuSoundCue TMenuSoundCue;

/** What an announcement for speech is about */
enum EMenuAnnouncementKind
{
    MENUANNOUNCE_OPEN       = 0 ,
    MENUANNOUNCE_FOCUS      = 1 ,
    MENUANNOUNCE_REFUSAL    = 2 ,
    MENUANNOUNCE_HOLD       = 3
};
typedef enum EMenuAnnouncementKind TMenuAnnouncementKind;

/** The phase of a pointer input given to a menu */
enum EMenuPointerPhase
{
    MENUPOINTER_DOWN    = 0 ,
    MENUPOINTER_MOVE    = 1 ,
    MENUPOINTER_UP      = 2 ,
    MENUPOINTER_CANCEL  = 3     /**< the contact ended without a release (the platform cancelled it) */
};
typedef enum EMenuPointerPhase TMenuPointerPhase;

/** The haptic feedback a menu asks for; the application or the input layer plays it on the device of the last input */
enum EMenuHapticKind
{
    MENUHAPTIC_TICK     = 0 ,   /**< the focus changed */
    MENUHAPTIC_PULSE    = 1 ,   /**< a hold completed */
    MENUHAPTIC_REFUSE   = 2     /**< a disabled item was refused */
};
typedef enum EMenuHapticKind TMenuHapticKind;

/** What a compass slot action, a flick and a hold-release do with a consequential item */
enum EMenuDirectPathPolicy
{
    MENUDIRECTPATH_FOCUSONLY    = 0 ,
    MENUDIRECTPATH_RUN          = 1
};
typedef enum EMenuDirectPathPolicy TMenuDirectPathPolicy;

/** How a mouse or pen click confirms a consequential item */
enum EMenuPointerConfirm
{
    MENUPOINTERCONFIRM_CLICK        = 0 ,
    MENUPOINTERCONFIRM_HOLD         = 1 ,
    MENUPOINTERCONFIRM_PRESSTWICE   = 2
};
typedef enum EMenuPointerConfirm TMenuPointerConfirm;

/** Whether key badges and key hints are shown */
enum EMenuKeyHints
{
    MENUKEYHINTS_AUTO   = 0 ,   /**< only while the last input was a keyboard or a mouse */
    MENUKEYHINTS_ALWAYS = 1 ,
    MENUKEYHINTS_NEVER  = 2
};
typedef enum EMenuKeyHints TMenuKeyHints;

/** Which inputs make the focus sound */
enum EMenuFocusSoundSources
{
    MENUFOCUSSOUND_KEYSANDGAMEPAD   = 0 ,
    MENUFOCUSSOUND_ALL              = 1 ,
    MENUFOCUSSOUND_NONE             = 2
};
typedef enum EMenuFocusSoundSources TMenuFocusSoundSources;

/** A setting that follows the preferences of the user unless the menu sets it */
enum EMenuTriState
{
    MENUTRISTATE_AUTO   = 0 ,
    MENUTRISTATE_ON     = 1 ,
    MENUTRISTATE_OFF    = 2
};
typedef enum EMenuTriState TMenuTriState;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_MENUTYPES_H ? */
