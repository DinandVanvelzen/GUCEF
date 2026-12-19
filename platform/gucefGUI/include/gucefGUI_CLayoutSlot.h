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

#ifndef GUCEF_GUI_CLAYOUTSLOT_H
#define GUCEF_GUI_CLAYOUTSLOT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

class CWidget;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a child says about its place in the container that lays it out (HBox, VBox, Grid, Overlay, SizeBox, ScaleBox), read from the
 *  properties of the child:
 *  - SlotFill: the weight with which the child takes the room that is left along the main axis of an HBox or VBox, 0 for the natural size.
 *  - SlotPadding: "left,top,right,bottom" pixels (one number for all four) around the child inside its cell.
 *  - SlotHAlign, SlotVAlign: Fill (the child takes the cell), Left or Top, Center, Right or Bottom; empty for the placement the container
 *    gave a child before slots existed (the Position and Size of the child, the VAlign of a child of an HBox).
 *  The pixel values are multiplied by the layout scale of the child (CGUIContext::GetLayoutScale()).
 */
class GUCEF_GUI_PUBLIC_CPP CLayoutSlot
{
    public:

    enum EAlign
    {
        ALIGN_UNSET   = 0 ,     /**< the property is empty */
        ALIGN_FILL    = 1 ,
        ALIGN_BEGIN   = 2 ,     /**< Left or Top */
        ALIGN_CENTER  = 3 ,
        ALIGN_END     = 4       /**< Right or Bottom */
    };

    /** Reads the slot properties of the child; the pixel values are scaled by 'scaleX' and 'scaleY' */
    CLayoutSlot( const CWidget& child, Float32 scaleX, Float32 scaleY );

    CLayoutSlot( void );

    Float32 GetFill( void ) const;

    bool IsFilling( void ) const;

    Int32 GetPaddingLeft( void ) const;
    Int32 GetPaddingTop( void ) const;
    Int32 GetPaddingRight( void ) const;
    Int32 GetPaddingBottom( void ) const;

    EAlign GetHorizontalAlign( void ) const;
    EAlign GetVerticalAlign( void ) const;

    /** Whether the child has a slot property at all: a child without one is placed as the container always placed it */
    bool IsSet( void ) const;

    /**
     *  Places one axis of a child in a cell: the cell starts at 'cellStart' and is 'cellLength' long, 'before' and 'after' are the
     *  padding, 'contentLength' is the length the child has itself. Fill gives the child the cell less the padding, the others keep
     *  'contentLength' at the start, the centre or the end of that room (a child longer than the room is centred or ends on the end all the same).
     */
    static void AlignAxis( EAlign align, Int32 cellStart, Int32 cellLength, Int32 before, Int32 after, Int32 contentLength, Int32& start, Int32& length );

    /** The pixels multiplied by the scale and rounded to the nearest whole pixel (halves away from zero) */
    static Int32 ScaleLength( Int32 pixels, Float32 scale );

    /** The alignment a word names: "Fill", "Left" or "Top", "Center", "Right" or "Bottom"; ALIGN_UNSET for any other text */
    static EAlign ParseAlign( const CString& word );

    private:

    Float32 m_fill;
    Int32 m_left;
    Int32 m_top;
    Int32 m_right;
    Int32 m_bottom;
    EAlign m_horizontal;
    EAlign m_vertical;
    bool m_isSet;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CLAYOUTSLOT_H ? */
