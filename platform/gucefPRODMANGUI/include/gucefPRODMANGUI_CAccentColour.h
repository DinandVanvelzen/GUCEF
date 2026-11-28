/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_PRODMANGUI_CACCENTCOLOUR_H
#define GUCEF_PRODMANGUI_CACCENTCOLOUR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

#ifndef GUCEF_PRODMANGUI_MACROS_H
#include "gucefPRODMANGUI_macros.h"
#define GUCEF_PRODMANGUI_MACROS_H
#endif /* GUCEF_PRODMANGUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The accent colour of a product (the content pack gives it as text such as "#3366CC") and the colours of a control
 *  that has it as its fill, chosen so the control stays readable whatever the accent is: the text on the fill is the
 *  black or the white that has the higher contrast with it (never lower than 4.5 to 1, which is the least the better
 *  of the two reaches for any colour), the hover and pressed fills move away from the text colour so the contrast only
 *  rises, and the bar of a progress bar is lifted until it stands out from its track by 3 to 1.
 *
 *  Contrast is the one of the WCAG: (L1 + 0.05) / (L2 + 0.05) with the relative luminance of the sRGB colours.
 */
class GUCEF_PRODMANGUI_PUBLIC_CPP CAccentColour
{
    public:

    /** The least contrast text has with its fill (design: accessibility) */
    static const Float32 MinimumTextContrast;

    /** The least contrast a bar has with its track and a focus ring with its surface */
    static const Float32 MinimumShapeContrast;

    CAccentColour( void );

    explicit CAccentColour( const GUI::CColour& colour );

    CAccentColour( const CAccentColour& src );

    ~CAccentColour();

    CAccentColour& operator=( const CAccentColour& src );

    /** Whether an accent is set: without one the controls keep the colours of the theme */
    bool IsSet( void ) const;

    /** Takes "#rrggbb", "#rrggbbaa" or "r,g,b[,a]"; empty text clears the accent. False (and no change) for text that is none of these */
    bool SetFromText( const CORE::CString& text );

    void SetColour( const GUI::CColour& colour );

    void Clear( void );

    const GUI::CColour& GetColour( void ) const;

    /** Black or white, whichever has more contrast with the accent */
    GUI::CColour GetTextColour( void ) const;

    /** The contrast of GetTextColour() with the accent */
    Float32 GetTextContrast( void ) const;

    /** The fill under the pointer: the accent moved away from the text colour */
    GUI::CColour GetHoverColour( void ) const;

    /** The fill while pressed: moved further than the hover fill */
    GUI::CColour GetPressedColour( void ) const;

    /** The fill of a control that cannot be used: the accent taken down to a grey that still carries the (dim) text */
    GUI::CColour GetDisabledColour( void ) const;

    /** The colour of the bar of a progress bar on the track: the accent, lifted until the contrast with the track is 3 to 1 */
    GUI::CColour GetBarColour( const GUI::CColour& trackColour ) const;

    /** The relative luminance of a colour, 0 (black) to 1 (white) */
    static Float32 GetLuminance( const GUI::CColour& colour );

    /** The contrast of two colours, 1 (equal) to 21 (black on white) */
    static Float32 GetContrastRatio( const GUI::CColour& first, const GUI::CColour& second );

    /** Black or white text, whichever reads better on the background */
    static GUI::CColour GetReadableTextColour( const GUI::CColour& background );

    /** The colour of the ring that marks the focus on a surface: the black or white that has the higher contrast with it */
    static GUI::CColour GetFocusRingColour( const GUI::CColour& surface );

    /** The colour a part of the way (0 to 1) from the first to the second, alpha of the first */
    static GUI::CColour Mix( const GUI::CColour& first, const GUI::CColour& second, Float32 part );

    private:

    GUI::CColour m_colour;
    bool m_isSet;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_CACCENTCOLOUR_H ? */
