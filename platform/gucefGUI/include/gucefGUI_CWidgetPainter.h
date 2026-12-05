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

#ifndef GUCEF_GUI_CWIDGETPAINTER_H
#define GUCEF_GUI_CWIDGETPAINTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#ifndef GUCEF_GUI_ETEXTOVERFLOW_H
#include "gucefGUI_ETextOverflow.h"
#define GUCEF_GUI_ETEXTOVERFLOW_H
#endif /* GUCEF_GUI_ETEXTOVERFLOW_H ? */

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

class CGUIContext;

/**
 *  How a widget looks, as 2D drawing commands (the same commands a CDrawSurface holds), in coordinates
 *  relative to the widget. Drivers that draw widgets themselves (RmlUi, the software renderer, LVGL ...)
 *  turn these commands into their own drawing, so a widget looks the same on every backend: the same
 *  pictures for the same states, text broken and aligned by the same rules.
 *
 *  Text: one COMMAND_TEXT per line, already placed. Pictures: COMMAND_IMAGE with the image name.
 */
class GUCEF_GUI_PUBLIC_CPP CWidgetPainter
{
    public:

    typedef CDrawSurface::TCommandVector TCommandVector;

    /** Adds the commands for the widget itself (not its children) */
    static void Paint( const CWidget& widget, CGUIContext& context, TCommandVector& commands );

    /**
     *  What is drawn over everything: the tooltip of the widget under the pointer and the cursor picture,
     *  in logical coordinates of the context
     */
    static void PaintOverlay( CGUIContext& context, TCommandVector& commands );

    /**
     *  Adds the commands for one block of text: broken into lines and aligned in 'area'. The text is shown as the display
     *  text transform of the context makes it (CGUIContext::GetDisplayText()); lines wider than the area are cut at its edge
     */
    static void PaintText( CGUIContext& context                ,
                           const CString& font                 ,
                           const CString& text                 ,
                           const CRect& area                   ,
                           const CString& hAlign               ,
                           const CString& vAlign               ,
                           bool wordWrap                       ,
                           const CColour& colour               ,
                           TCommandVector& commands            );

    /**
     *  As PaintText() with an overflow mode: a line wider than the area is shortened with "..." where the mode says (Clip:
     *  cut at the edge); with 'wordWrap' a word wider than the area is shortened and lines that do not fit in the height
     *  end with "..." on the last line that fits. The text commands get 'textFlags' (CDrawSurface::TEXTFLAG_*), plus
     *  TEXTFLAG_ELIDED where a line was shortened, and the area as their textArea. 'displayText' false says the text is
     *  already the display text (the transform of the context is not applied again). Returns whether a line was shortened
     */
    static bool PaintText( CGUIContext& context                ,
                           const CString& font                 ,
                           const CString& text                 ,
                           const CRect& area                   ,
                           const CString& hAlign               ,
                           const CString& vAlign               ,
                           bool wordWrap                       ,
                           const CColour& colour               ,
                           TCommandVector& commands            ,
                           ETextOverflow overflow              ,
                           UInt32 textFlags = CDrawSurface::TEXTFLAG_NONE ,
                           bool displayText = true             );

    /**
     *  The text as it fits in 'maxWidth' pixels of the font: the whole text when it fits, else the longest start of it
     *  followed by "..." that fits ('cut' true). A room too small even for "..." gives an empty text (also cut)
     */
    static CString FitText( CGUIContext& context, const CString& font, const CString& text, Int32 maxWidth, bool& cut );

    /**
     *  As FitText() with the "..." where the mode says: at the end (EllipsisEnd), at the start (EllipsisStart: the end of
     *  the text is kept) or in the middle (EllipsisMiddle: about 60 % of the room for the start; the last dot part of a
     *  file name, up to 8 characters, is kept whole at the end). Clip gives the text unchanged ('cut' false)
     */
    static CString FitText( CGUIContext& context, const CString& font, const CString& text, Int32 maxWidth, ETextOverflow mode, bool& cut );

    /**
     *  Whether the widget shows its own text shortened (a label, a button, a check box, a combo box, a group box caption,
     *  a window title, drawn with TEXTFLAG_ELIDED); 'fullText' is then the whole text, for its tooltip (CTooltipService)
     */
    static bool IsOwnTextElided( const CWidget& widget, CGUIContext& context, CString& fullText );

    /** Pixels between the edges of a button and its text, left and right */
    enum { ButtonTextPadding = 4 };

    /**
     *  Draws the skin that the widget names in a Skin property (Skin, TrackSkin ...) in 'area': the skin of the context of that name, vector or
     *  image. False when the widget has no such property or it is empty, the context has no skin of the name or the skin cannot draw; nothing
     *  was added then and the caller draws the plain look
     */
    static bool PaintSkin( const CWidget& widget, CGUIContext& context, EWidgetProperty property, const CRect& area, TCommandVector& commands );

    /** As above for a part of the widget that has a state of its own (CWidget::STATE_* flags): a row, a tab */
    static bool PaintSkin( const CWidget& widget, CGUIContext& context, EWidgetProperty property, const CRect& area, TCommandVector& commands, UInt32 state );

    /** Adds an image in nine parts (the corners as they are, the edges stretched in one direction, the middle in both); false when the image is not known. See ImageInsets */
    static bool PaintNineParts( TCommandVector& commands, CGUIContext& context, const CString& image, const CRect& target, const CRect& insets, const CColour& tint );

    /** The left of a text of 'textWidth' pixels in a cell from 'left' with 'width' pixels for an alignment (Left, Center, Right) and padding */
    static Int32 AlignText( Int32 left, Int32 width, Int32 textWidth, const CString& hAlign, Int32 padLeft, Int32 padRight );

    /** Where an image of the given size goes in 'area' for a ScaleMode */
    static CRect FitImage( Int32 imageWidth, Int32 imageHeight, const CRect& area, const CString& scaleMode );

    private:

    static void PaintBox( const CWidget& widget, const CRect& area, TCommandVector& commands );

    /** As PaintBox() for a context that knows the size of the background image, which the box can draw in nine parts (ImageInsets) */
    static void PaintBox( const CWidget& widget, CGUIContext& context, const CRect& area, TCommandVector& commands );
    static void PaintButton( const CWidget& widget, CGUIContext& context, const CRect& area, TCommandVector& commands );
    static void PaintEditbox( const CWidget& widget, CGUIContext& context, const CRect& area, TCommandVector& commands );
    static void PaintRows( const CWidget& widget, CGUIContext& context, const CRect& area, TCommandVector& commands );
    static void PaintImage( const CWidget& widget, CGUIContext& context, const CRect& area, TCommandVector& commands );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CWIDGETPAINTER_H ? */
