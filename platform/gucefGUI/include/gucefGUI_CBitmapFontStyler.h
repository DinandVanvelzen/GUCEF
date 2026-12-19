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

#ifndef GUCEF_GUI_CBITMAPFONTSTYLER_H
#define GUCEF_GUI_CBITMAPFONTSTYLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CBITMAPFONT_H
#include "gucefGUI_CBitmapFont.h"
#define GUCEF_GUI_CBITMAPFONT_H
#endif /* GUCEF_GUI_CBITMAPFONT_H ? */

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
 *  Derives fonts from a font: a different letter spacing, and the logical metrics of a font that was rasterized for a
 *  render scale. The result is a new font, the source stays as it is; both share the atlas of the source.
 */
class GUCEF_GUI_PUBLIC_CPP CBitmapFontStyler
{
    public:

    /** The font with 'extraSpacing' pixels more between the glyphs (negative for less); shares the atlas */
    static TBitmapFontPtr WithSpacing( const CBitmapFont& font, Int32 extraSpacing );

    /**
     *  A font rasterized at 'density' times its logical size has its metrics in atlas pixels: this gives the font with
     *  the metrics (offsets, advance, line height, baseline, spacing, kerning) in logical pixels, rounded to whole pixels, and
     *  the density set, which is how CBitmapFont and the drivers draw a font made for a render scale. The glyphs keep what the
     *  rounding takes off their offsets and advance in their fractions, so the drivers place them on the atlas pixels.
     */
    static TBitmapFontPtr ToLogicalDensity( const CBitmapFont& font, UInt32 density );

    private:

    CBitmapFontStyler( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CBITMAPFONTSTYLER_H ? */
