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

#ifndef GUCEF_GUI_CTICKERSTRIP_H
#define GUCEF_GUI_CTICKERSTRIP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CTICKERPLACEDITEM_H
#include "gucefGUI_CTickerPlacedItem.h"
#define GUCEF_GUI_CTICKERPLACEDITEM_H
#endif /* GUCEF_GUI_CTICKERPLACEDITEM_H ? */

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
 *  The motion and placement of a ticker without a widget, for code that paints a ticker itself (a strip of prices of a
 *  portfolio under a chart, headlines in a status bar). The strip knows the lengths of its items along its direction and
 *  nothing of what they show; the owner draws the items where GetPlacedItems() puts them.
 *
 *  The strip moves Speed pixels per second in its Direction (Left: the items go to the left, new ones come in from the right).
 *  With Loop it comes round again Spacing pixels behind its last item; without it, it comes in at the far edge, scrolls
 *  through once and is done (IsFinished()). It stands still while Paused or ReducedMotion is set and for a frame that took
 *  MAX_UPDATE_STEP_MS or longer. The wheel moves it ScrollStep pixels per notch (ScrollByWheel()).
 *
 *  Placed items are relative to the viewport origin given with SetViewport(); a horizontal strip centres its items of
 *  LineHeight on the height of the viewport. GetPlacedItems() and GetItemAt() allocate nothing once the caller's vector has
 *  its capacity.
 */
class GUCEF_GUI_PUBLIC_CPP CTickerStrip
{
    public:

    /** A frame that took this long or longer was not drawn: it does not count for the motion */
    enum ELimits
    {
        MAX_UPDATE_STEP_MS = 2000
    };

    enum EDirection
    {
        DIRECTION_LEFT = 0  ,
        DIRECTION_RIGHT     ,
        DIRECTION_UP        ,
        DIRECTION_DOWN
    };

    typedef TTickerPlacedItemVector TPlacedItemVector;

    CTickerStrip( void );

    ~CTickerStrip();

    void SetDirection( EDirection direction );

    EDirection GetDirection( void ) const;

    bool IsVertical( void ) const;

    /** Pixels per second; 0 or less stands still */
    void SetSpeed( Float32 pixelsPerSecond );

    Float32 GetSpeed( void ) const;

    void SetLoop( bool loop );

    bool GetLoop( void ) const;

    /** Pixels between two items, and between the end of a looping strip and its start; negative counts as 0 */
    void SetSpacing( Int32 spacing );

    Int32 GetSpacing( void ) const;

    /** No motion: the items stand where they start and only the wheel and SetOffset() move them */
    void SetReducedMotion( bool reducedMotion );

    bool IsMotionReduced( void ) const;

    void SetPaused( bool paused );

    bool GetPaused( void ) const;

    /** Pixels per notch of the wheel; 0 or less means 48 */
    void SetScrollStep( Int32 step );

    Int32 GetScrollStep( void ) const;

    /** The room of the strip; placed items are in these coordinates */
    void SetViewport( const CRect& viewport );

    const CRect& GetViewport( void ) const;

    /** The length of the viewport along the direction of the strip */
    Int32 GetViewportLength( void ) const;

    /** The height of an item across a horizontal strip; at least 1 */
    void SetLineHeight( Int32 lineHeight );

    Int32 GetLineHeight( void ) const;

    /** Removes the items; the capacity is kept and the offset stays where it is (see NormalizeOffset()) */
    void ClearItems( void );

    /** Adds an item of a length along the direction (negative counts as 0) */
    void AddItem( Int32 length );

    /** Changes the length of an item; false for an index that is no item */
    bool SetItemLength( UInt32 index, Int32 length );

    Int32 GetItemLength( UInt32 index ) const;

    UInt32 GetItemCount( void ) const;

    /** How far the strip has scrolled along its direction, in pixels (with Loop between 0 and GetCycleLength()) */
    Float32 GetOffset( void ) const;

    /** Puts the strip at an offset; the motion goes on from there */
    void SetOffset( Float32 offset );

    /**
     *  Brings the offset back into what the strip can scroll now: wrapped into a cycle with Loop, else between 0 and the end.
     *  Call it after the items or the configuration changed; the strip keeps its place where it can.
     */
    void NormalizeOffset( void );

    /** The length of all items and the gaps between them, along the direction */
    Int32 GetStripLength( void ) const;

    /** The strip and one gap: the distance after which a loop shows the same again; 0 without items */
    Int32 GetCycleLength( void ) const;

    /** Without Loop: every item has scrolled by */
    bool IsFinished( void ) const;

    /** Whether Update() would leave the strip where it is (Paused, reduced motion, no speed, no items, done) */
    bool IsStill( void ) const;

    /** Moves the strip by the time that passed, unless it stands still or the frame took MAX_UPDATE_STEP_MS or longer */
    void Update( UInt32 deltaInMs );

    /** Moves the strip by notches of the wheel; a notch up (positive) moves the items back the way they came from */
    void ScrollByWheel( Int32 notches );

    /** The items in view now, in the order they are drawn; with Loop an item may be there more than once. 'items' is cleared first */
    void GetPlacedItems( TPlacedItemVector& items ) const;

    /** The item at a point in viewport coordinates, -1 where there is none */
    Int32 GetItemAt( Int32 x, Int32 y ) const;

    private:

    typedef GUCEF::vector< Int32 > TLengthVector;

    /** Places the items in view; fills 'items' when given, and returns the index of the item at (x, y) when 'hitTest' is set */
    Int32 Place( TPlacedItemVector* items, bool hitTest, Int32 x, Int32 y ) const;

    private:

    EDirection m_direction;
    Float32 m_speed;
    bool m_loop;
    Int32 m_spacing;
    bool m_reducedMotion;
    bool m_paused;
    Int32 m_scrollStep;
    CRect m_viewport;
    Int32 m_lineHeight;
    TLengthVector m_lengths;
    Int32 m_strip;
    Float32 m_offset;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CTICKERSTRIP_H ? */
