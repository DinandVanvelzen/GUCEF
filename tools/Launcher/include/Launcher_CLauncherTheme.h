/*
 *  Launcher: product launcher and updater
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

#ifndef LAUNCHER_CLAUNCHERTHEME_H
#define LAUNCHER_CLAUNCHERTHEME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The look of the launcher: the dark theme of gucefGUI with the style classes of the shell (rail, top bar, bottom bar,
 *  hero, cards, the downloads panel) and the fonts of the theme. All sizes follow the text size setting: the pixel size
 *  of the base font is the text size in percent of 15 pixels, and the heights of the shell follow the line height of that font,
 *  so a larger text size makes a roomier shell. The text colours keep a contrast of at least 4.5 to 1 on their surfaces.
 */
class CLauncherTheme
{
    public:

    static const char* FontName;            /**< the text of every widget */
    static const char* HeadingFontName;     /**< the names of products and the titles of cards */
    static const char* TitleFontName;       /**< the name of the product over the hero art */

    static const char* BackgroundColour;    /**< behind everything */
    static const char* SurfaceColour;       /**< the bars and the rail */
    static const char* CardColour;          /**< news cards and the downloads panel */
    static const char* HeroShadeColour;     /**< the veil under the text over the hero art */
    static const char* TextColour;
    static const char* MutedTextColour;
    static const char* NoticeColour;        /**< offline, update available */
    static const char* FailureColour;

    /** The pixel size of the base font for a text size in percent (50 to 300, clamped) */
    static UInt32 ComputeBasePixelSize( UInt32 textScalePercent );

    /** The height of one line of text at the base pixel size: what the heights of the shell are made of */
    static Int32 ComputeLineHeight( UInt32 basePixelSize );

    /** Builds the theme tree for the pixel size */
    static void Build( CORE::CDataNode& theme, UInt32 basePixelSize );

    /**
     *  Mounts the data files of gucefGUI (its font), registers the three fonts at the pixel size and sets the theme. False
     *  with the reason when the font plugin is not loaded or the font file is not there
     */
    static bool Apply( GUI::CGUIContext& context, UInt32 textScalePercent, CORE::CString& problem );

    private:

    CLauncherTheme( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CLAUNCHERTHEME_H ? */
