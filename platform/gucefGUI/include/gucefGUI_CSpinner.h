/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
 *  Copyright (C) 2002 - 2008.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

#ifndef GUCEF_GUI_CSPINNER_H
#define GUCEF_GUI_CSPINNER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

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
 *  A number in a box the user steps up or down, types, or sets to its lowest or highest value. Properties:
 *  Value, Min, Max, Step, Decimals, Font, TextColour, BackgroundColour, Skin (the box) and
 *
 *    SpinButtons     where the step buttons are: "Sides" (the default: one down at the left and one up at the
 *                    right, each a quarter of the box), "Left" or "Right" (an up arrow above a down arrow at
 *                    that side of the box), "None"
 *    SpinButtonVisibility when the step and limit buttons are shown: "Always" (default), "OnFocus",
 *                    "OnHoverOrFocus", or "Auto" ("OnFocus" with a hardware keyboard, "Always" on touch)
 *    MinMaxButtons   two more buttons that set the value to Max and to Min, beside the step buttons and at
 *                    the outside of them: stacked like the arrows for "Left" and "Right" (and at the right
 *                    for "None"), one at each end for "Sides"
 *    ArrowWidth      the width of a button in logical pixels, 0 for a width that follows the box
 *    ArrowColour     the colour of the glyphs of the buttons, the text colour when not set
 *    ButtonSkin      the skin of each button, none by default
 *    ReadOnly        the number cannot be typed; the buttons, the wheel and the keys still step it
 *
 *  A left click on a step button adds or subtracts Step, a right click ten times Step. The wheel and
 *  Up / Down do the same while the box has the focus. Digits typed replace the number (a minus sign when
 *  Min is below 0, a point when Decimals is above 0); Backspace takes the last digit away, Enter or
 *  leaving the box takes what was typed as the value, clamped to Min and Max, Escape drops it. While
 *  typing the runtime property CaretVisible is true and Text holds what was typed.
 */
class GUCEF_GUI_PUBLIC_CPP CSpinner : public CWidget
{
    public:

    /** The parts of the box */
    enum EPart
    {
        PART_NONE = 0 ,
        PART_VALUE ,        /**< where the number is shown */
        PART_UP ,
        PART_DOWN ,
        PART_MAX ,
        PART_MIN
    };

    CSpinner( void );

    virtual ~CSpinner();

    virtual bool SetValueUInt32( const UInt32 value );

    virtual bool SetValueInt32( const Int32 value );

    virtual bool SetValueFloat32( const Float32 value );

    virtual UInt32 GetValueUInt32( void ) const;

    virtual Int32 GetValueInt32( void ) const;

    virtual Float32 GetValueFloat32( void ) const;

    /** Adds 'steps' times Step, clamped to Min and Max, as the user would */
    bool StepValue( Int32 steps );

    /** Sets the value to Max or to Min, as the user would with the Max and Min buttons */
    bool SetToLimit( bool maximum );

    /** The value as shown, with Decimals digits after the point */
    CString GetValueText( void ) const;

    /** What the box shows: what is being typed, otherwise the value */
    CString GetDisplayText( void ) const;

    /** Whether the user is typing a number that is not the value yet */
    bool IsTyping( void ) const;

    /** Takes what was typed as the value, clamped to Min and Max, as Enter does. False when nothing is typed */
    bool CommitTypedText( void );

    /** Drops what was typed, as Escape does: the box shows the value again */
    void CancelTypedText( void );

    /** Whether the step and limit buttons are currently visible according to SpinButtonVisibility */
    bool AreButtonsVisible( void ) const;

    /** The part currently under the pointer, PART_NONE when not hovering a part */
    EPart GetHoveredPart( void ) const;

    /** The part currently held down by the pointer, PART_NONE when not pressing a part */
    EPart GetPressedPart( void ) const;

    /** Where a part is in the box, in the coordinates of the box. False when the box does not show the part */
    bool GetPartRect( EPart part, CRect& rect ) const;

    /** The part at a position in the box, PART_NONE outside of it */
    EPart GetPartAt( Int32 localX, Int32 localY ) const;

    virtual bool GetNaturalSize( Int32& width, Int32& height ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name this widget type is registered under: what GetType() of the widgets of this class says */
    static const char* GetRegisteredTypeName( void ) { return "Spinner"; }

    static CWidget* Create( void );

    protected:

    virtual bool OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum EButtonLayout
    {
        LAYOUT_SIDES = 0 ,
        LAYOUT_LEFT ,
        LAYOUT_RIGHT ,
        LAYOUT_NONE
    };

    Float32 Clamp( Float32 value ) const;

    EButtonLayout GetButtonLayout( void ) const;

    /** The width of one button for a box of the size it has */
    Int32 GetButtonWidth( EButtonLayout layout, bool minMax ) const;

    bool TypeText( const CString& text );

    bool RemoveLastTyped( void );

    EPart m_hoveredPart;
    EPart m_pressedPart;
    bool m_suppressPointerClick;

    CSpinner( const CSpinner& src );
    CSpinner& operator=( const CSpinner& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CSPINNER_H ? */
