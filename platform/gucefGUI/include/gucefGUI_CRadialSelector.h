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

#ifndef GUCEF_GUI_CRADIALSELECTOR_H
#define GUCEF_GUI_CRADIALSELECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CINPUTAXISSAMPLE_H
#include "gucefINPUT_CInputAxisSample.h"
#define GUCEF_INPUT_CINPUTAXISSAMPLE_H
#endif /* GUCEF_INPUT_CINPUTAXISSAMPLE_H ? */

#ifndef GUCEF_GUI_CRADIALLAYOUT_H
#include "gucefGUI_CRadialLayout.h"
#define GUCEF_GUI_CRADIALLAYOUT_H
#endif /* GUCEF_GUI_CRADIALLAYOUT_H ? */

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
 *  Maps a pointer position or a stick sample to an item of a radial layout. No allocation.
 *
 *  Pointer, pen and touch (SelectPointer()): inside the hub radius is the hub. Then the drawn body of an item and its label
 *  rectangle (plus LabelHitMargin) are that item, also beyond the outer limit and in a neutral zone. Beyond the outer limit is
 *  outside. In between the item whose sector holds the angle: its own sector, extended into empty neighbouring sectors by at
 *  most the angular takeover (22.5 degrees for tile and round, so an item owns at most 90 degrees; 0 for wedge). What no item
 *  owns is neutral: a press there neither runs nor closes. At an exact border between two takeovers the item whose own
 *  direction is nearer wins, at an equal angle the one earlier clockwise from north. The focused item keeps the focus until
 *  the angle is the angular hysteresis (8 degrees) past its border, so a pointer resting on a border does not flicker.
 *
 *  Stick (SelectStick(), one processed sample per input pulse): every direction belongs to the angularly nearest item (no
 *  neutral zone, no outside). The focus is taken when the processed magnitude reaches the take threshold (0.5) and kept down
 *  to the keep threshold (0.35); below it the stick is at rest and the focus stays (sticky focus). Samples flagged Releasing
 *  never change the focus. A new direction takes the focus after it was the selection for the dwell pulses (2) in a row,
 *  unless the stick comes from rest with a rising magnitude, which takes it at once; a stick that springs back through the
 *  centre right after a release is not at rest yet, so its overshoot on the other side needs the dwell and leaves the focus.
 */
class GUCEF_GUI_PUBLIC_CPP CRadialSelector
{
    public:

    static const Int32 HIT_HUB;         /**< -1 */
    static const Int32 HIT_NEUTRAL;     /**< -2 */
    static const Int32 HIT_OUTSIDE;     /**< -3 */

    static const Float32 LabelHitMargin;    /**< logical pixels around a label rectangle that count as the label */

    CRadialSelector( void );

    /** Takes the geometry of the layout (copied: the layout may change afterwards) */
    void Configure( const CRadialLayout& layout, Float32 angularTakeoverDegrees, Float32 angularHysteresisDegrees );

    /** Pointer: position relative to the hub centre; an item index, HIT_HUB, HIT_NEUTRAL or HIT_OUTSIDE */
    Int32 SelectPointer( Float32 dx, Float32 dy, Int32 currentFocus ) const;

    /** The item angularly nearest to the direction, whatever the distance (a flick, a stick); -1 for a ring without items or a null vector */
    Int32 SelectNearest( Float32 dx, Float32 dy ) const;

    /** Stick: one processed sample; keeps state for the hysteresis, the dwell and the release. The focus after the sample, -1 for none */
    Int32 SelectStick( const INPUT::CInputAxisSample& sample );

    /** Sets the focus the stick keeps and puts the stick at rest */
    void ResetStick( Int32 focus );

    /** Whether the stick is at rest (below the keep threshold) */
    bool IsStickAtRest( void ) const;

    /** Radial hysteresis of the stick, 0.5 and 0.35 by default */
    void SetStickThresholds( Float32 take, Float32 keep );

    /** Pulses a new direction must be selected before it takes the focus, 2 by default */
    void SetStickDwellPulses( UInt32 pulses );

    private:

    /** The angular distance between two angles, in [0, pi] */
    static Float32 AngularDistance( Float32 a, Float32 b );

    /** Whether the angle is in the area of the sector of an item: its own sector plus the takeover into empty neighbours, plus 'extra' */
    bool IsInItemArea( Int32 item, Float32 angle, Float32 extra ) const;

    /** The item that owns the angle by the pointer rules (takeover, tie-break), HIT_NEUTRAL for none */
    Int32 OwnerOf( Float32 angle ) const;

    private:

    Int32 m_sectorItem[ CRadialLayout::MAX_ITEMS ];
    Int32 m_itemSector[ CRadialLayout::MAX_ITEMS ];
    CRect m_itemRect[ CRadialLayout::MAX_ITEMS ];
    CRect m_labelRect[ CRadialLayout::MAX_ITEMS ];
    UInt32 m_itemCount;
    UInt32 m_sectorCount;
    Float32 m_sectorHalf;
    Float32 m_hubX;
    Float32 m_hubY;
    Float32 m_hubRadius;
    Float32 m_outerLimit;
    Float32 m_takeover;
    Float32 m_hysteresis;
    Float32 m_take;
    Float32 m_keep;
    UInt32 m_dwellPulses;
    Int32 m_stickFocus;
    Int32 m_candidate;
    UInt32 m_candidatePulses;
    bool m_atRest;
    bool m_released;            /**< a Releasing sample came and the stick has not been at rest without one since */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CRADIALSELECTOR_H ? */
