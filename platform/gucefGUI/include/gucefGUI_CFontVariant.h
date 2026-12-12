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

#ifndef GUCEF_GUI_CFONTVARIANT_H
#define GUCEF_GUI_CFONTVARIANT_H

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

class CWidget;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How a widget wants its text to look, carried in the font name: a font name is "Family" for a font as it was
 *  registered with the context, and "Family|key=value|key=value" for that font with a size, a letter spacing, a style,
 *  an automatic fit, a shadow or an outline. The text of a widget is measured and drawn with the name, the
 *  context hands the bitmap font of the variant (CGUIContext::GetBitmapFont()) to every driver, and the painters
 *  draw what the variant adds to the glyphs (shadow, outline, underline, strike-through). A name that holds no
 *  '|' is a registered name, nothing is parsed.
 *
 *  Keys: s (size in logical pixels), ls (letter spacing in pixels), st (style words joined by '+': bold, italic,
 *  underline, strike, lower, upper, smallcaps), af (automatic fit: smallest and largest size, "min,max"), sh (shadow:
 *  "dx,dy,#rrggbbaa"), ol (outline: "width,#rrggbbaa").
 */
class GUCEF_GUI_PUBLIC_CPP CFontVariant
{
    public:

    enum EStyle
    {
        STYLE_NONE          = 0  ,
        STYLE_BOLD          = 1  ,  /**< the bold face of the family when it has one, else a synthetic one */
        STYLE_ITALIC        = 2  ,
        STYLE_UNDERLINE     = 4  ,
        STYLE_STRIKETHROUGH = 8  ,
        STYLE_LOWERCASE     = 16 ,
        STYLE_UPPERCASE     = 32 ,
        STYLE_SMALLCAPS     = 64    /**< drawn as upper case at the size of the text */
    };

    CString baseName;           /**< the registered font */
    UInt32 size;                /**< logical pixels per em, 0 for the font as it was registered */
    Int32 letterSpacing;        /**< extra pixels between glyphs */
    UInt32 style;               /**< EStyle flags */
    UInt32 fitMinimum;          /**< automatic fit: the text gets the largest size in [fitMinimum, fitMaximum] that fits its area; 0 for none */
    UInt32 fitMaximum;
    bool hasShadow;
    Int32 shadowOffsetX;
    Int32 shadowOffsetY;
    CColour shadowColour;
    Int32 outlineWidth;         /**< 0 for none */
    CColour outlineColour;

    CFontVariant( void );

    /** Whether the name carries a variant; a name without '|' does not and 'variant' only gets the base name */
    static bool Parse( const CString& fontName, CFontVariant& variant );

    /** The name of the variant; the base name alone when nothing is set */
    CString Format( void ) const;

    /** The name of what the font itself depends on (size, letter spacing, bold, italic): the key of the bitmap font of the variant, without shadow, outline, fit, underline, strike-through and case */
    CString FormatFont( void ) const;

    /** The name of the variant with a fixed size and without the automatic fit */
    CString FormatWithSize( UInt32 pixelSize ) const;

    /** Whether the font itself differs from the registered font */
    bool HasFontChanges( void ) const;

    /** Whether the painters add something to the glyphs: shadow, outline, underline, strike-through */
    bool HasEffects( void ) const;

    bool HasAutomaticFit( void ) const;

    /** "bold,italic,..." (case insensitive, separated by ',', '+', ';' or spaces) to flags; unknown words are skipped */
    static UInt32 ParseStyle( const CString& style );

    /** "bold+italic+..." */
    static CString FormatStyle( UInt32 style );

    /** The text with the case of the style applied (STYLE_LOWERCASE, STYLE_UPPERCASE, STYLE_SMALLCAPS); Latin, Greek and Cyrillic letters change case */
    static CString ApplyCase( const CString& text, UInt32 style );

    /**
     *  The font name to measure and draw the text of a widget with: its Font property, with the variant of its
     *  FontSize, LetterSpacing, TextStyle, AutoFit, TextShadow* and TextOutline* properties. 'storage' holds the name when
     *  there is a variant, else the returned reference is the Font property itself and nothing is built.
     */
    static const CString& NameOf( const CWidget& widget, CString& storage );

    private:

    static CString FormatColour( const CColour& colour );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CFONTVARIANT_H ? */
