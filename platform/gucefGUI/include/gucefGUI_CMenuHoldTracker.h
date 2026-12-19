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

#ifndef GUCEF_GUI_CMENUHOLDTRACKER_H
#define GUCEF_GUI_CMENUHOLDTRACKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The confirmation of a consequential menu item: a hold of the hold time (0.6 s by default, 0.3 to 1.5 s), or two presses
 *  of the same control within the press twice window (1.5 s). The tracker is given the presses and releases of a control
 *  (an id the caller chooses: a key, a button, a pointer id) with the time, and Update() with the time of every frame; it
 *  says what happened. Times are milliseconds of any clock that does not go back. No allocation.
 */
class GUCEF_GUI_PUBLIC_CPP CMenuHoldTracker
{
    public:

    enum EState
    {
        STATE_IDLE                  = 0 ,
        STATE_HOLDING               = 1 ,   /**< a hold runs */
        STATE_AWAITING_SECOND_PRESS = 2     /**< the first of two presses came */
    };

    enum EResult
    {
        RESULT_NONE         = 0 ,
        RESULT_STARTED      = 1 ,   /**< a hold started */
        RESULT_COMPLETED    = 2 ,   /**< the hold lasted the hold time: run the item */
        RESULT_CANCELED     = 3 ,   /**< the hold ended early */
        RESULT_ARMED        = 4 ,   /**< the first press of press twice: ask for the second */
        RESULT_CONFIRMED    = 5 ,   /**< the second press came in time: run the item */
        RESULT_EXPIRED      = 6     /**< the second press did not come in time */
    };

    static const Float32 DefaultHoldSeconds;
    static const Float32 MinimumHoldSeconds;
    static const Float32 MaximumHoldSeconds;
    static const UInt32 DefaultPressTwiceWindowMs;
    static const UInt32 ProgressSteps;          /**< the hold progress is reported in this many steps (64) */

    CMenuHoldTracker( void );

    /** Kept between MinimumHoldSeconds and MaximumHoldSeconds */
    void SetHoldSeconds( Float32 seconds );
    Float32 GetHoldSeconds( void ) const;

    void SetPressTwiceWindowMs( UInt32 milliseconds );
    UInt32 GetPressTwiceWindowMs( void ) const;

    /** A press of 'control' on 'item': starts a hold, or with 'pressTwice' arms or confirms two presses */
    EResult Press( Int32 item, UInt32 control, bool pressTwice, UInt64 nowMs );

    /** The release of 'control': a hold that is not complete is canceled */
    EResult Release( UInt32 control, UInt64 nowMs );

    /** A hold that lasted the hold time completes, a press twice that waited too long expires */
    EResult Update( UInt64 nowMs );

    /** Ends what runs (the pointer slid off the item, the focus moved, the menu closed): RESULT_CANCELED for a hold, else RESULT_NONE */
    EResult Cancel( void );

    EState GetState( void ) const;

    /** Whether a hold runs */
    bool IsHolding( void ) const;

    /** The item of the hold or of the first press, -1 when idle */
    Int32 GetItem( void ) const;

    UInt32 GetControl( void ) const;

    /** How far the hold is, 0 to 1, in ProgressSteps steps; 0 when no hold runs */
    Float32 GetProgress( UInt64 nowMs ) const;

    /** The step of the progress, 0 to ProgressSteps */
    UInt32 GetProgressStep( UInt64 nowMs ) const;

    private:

    UInt64 m_start;
    Int32 m_item;
    UInt32 m_control;
    UInt32 m_holdMs;
    UInt32 m_windowMs;
    EState m_state;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CMENUHOLDTRACKER_H ? */
