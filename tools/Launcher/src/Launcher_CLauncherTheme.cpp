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


/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CFONTRASTERIZERREGISTRY_H
#include "gucefGUI_CFontRasterizerRegistry.h"
#define GUCEF_GUI_CFONTRASTERIZERREGISTRY_H
#endif /* GUCEF_GUI_CFONTRASTERIZERREGISTRY_H ? */

#ifndef GUCEF_GUI_STANDARDTHEMES_H
#include "gucefGUI_StandardThemes.h"
#define GUCEF_GUI_STANDARDTHEMES_H
#endif /* GUCEF_GUI_STANDARDTHEMES_H ? */

#include "Launcher_CLauncherTheme.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CLauncherTheme::FontName = "launcher";
const char* CLauncherTheme::HeadingFontName = "launcher.heading";
const char* CLauncherTheme::TitleFontName = "launcher.title";

const char* CLauncherTheme::BackgroundColour = "16,18,24,255";
const char* CLauncherTheme::SurfaceColour = "26,29,37,255";
const char* CLauncherTheme::CardColour = "34,38,48,235";
const char* CLauncherTheme::HeroShadeColour = "8,10,14,150";
const char* CLauncherTheme::TextColour = "236,239,245,255";
const char* CLauncherTheme::MutedTextColour = "170,178,194,255";
const char* CLauncherTheme::NoticeColour = "244,196,92,255";
const char* CLauncherTheme::FailureColour = "255,140,128,255";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CDataNode*
AddStyle( CORE::CDataNode& theme, const char* type, const char* styleClass )
{GUCEF_TRACE;

    CORE::CDataNode* style = theme.AddChild( "Style" );
    style->SetAttribute( "type", type );
    if ( GUCEF_NULL != styleClass && '\0' != *styleClass )
        style->SetAttribute( "class", styleClass );
    return style;
}

/*-------------------------------------------------------------------------*/

void
SetStyleProperty( CORE::CDataNode& style, const char* name, const CORE::CString& value )
{GUCEF_TRACE;

    CORE::CDataNode* property = style.AddChild( "Property" );
    property->SetAttribute( "name", name );
    property->SetAttribute( "value", value );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CLauncherTheme::ComputeBasePixelSize( UInt32 textScalePercent )
{GUCEF_TRACE;

    if ( textScalePercent < 50 )
        textScalePercent = 50;
    if ( textScalePercent > 300 )
        textScalePercent = 300;
    return ( 15 * textScalePercent + 50 ) / 100;
}

/*-------------------------------------------------------------------------*/

Int32
CLauncherTheme::ComputeLineHeight( UInt32 basePixelSize )
{GUCEF_TRACE;

    return (Int32) ( basePixelSize * 3 / 2 );
}

/*-------------------------------------------------------------------------*/

void
CLauncherTheme::Build( CORE::CDataNode& theme, UInt32 basePixelSize )
{GUCEF_TRACE;

    GUI::BuildDarkTheme( theme, FontName );

    CORE::CDataNode* style = AddStyle( theme, "Panel", "Launcher" );
    SetStyleProperty( *style, "BackgroundColour", BackgroundColour );
    SetStyleProperty( *style, "BorderWidth", "0" );
    style = AddStyle( theme, "Panel", "Bar" );
    SetStyleProperty( *style, "BackgroundColour", SurfaceColour );
    SetStyleProperty( *style, "BorderColour", "44,48,60,255" );
    SetStyleProperty( *style, "BorderWidth", "1" );
    style = AddStyle( theme, "Panel", "Rail" );
    SetStyleProperty( *style, "BackgroundColour", SurfaceColour );
    SetStyleProperty( *style, "BorderColour", "44,48,60,255" );
    SetStyleProperty( *style, "BorderWidth", "1" );
    style = AddStyle( theme, "Panel", "Hero" );
    SetStyleProperty( *style, "BackgroundColour", "20,23,30,255" );
    SetStyleProperty( *style, "BorderWidth", "0" );
    style = AddStyle( theme, "Panel", "HeroShade" );
    SetStyleProperty( *style, "BackgroundColour", HeroShadeColour );
    SetStyleProperty( *style, "BorderWidth", "0" );
    style = AddStyle( theme, "Panel", "Card" );
    SetStyleProperty( *style, "BackgroundColour", CardColour );
    SetStyleProperty( *style, "BorderColour", "62,68,84,255" );
    SetStyleProperty( *style, "BorderWidth", "1" );
    style = AddStyle( theme, "Panel", "Downloads" );
    SetStyleProperty( *style, "BackgroundColour", "24,27,35,245" );
    SetStyleProperty( *style, "BorderColour", "62,68,84,255" );
    SetStyleProperty( *style, "BorderWidth", "1" );

    style = AddStyle( theme, "Label", "Heading" );
    SetStyleProperty( *style, "Font", HeadingFontName );
    SetStyleProperty( *style, "TextColour", TextColour );
    style = AddStyle( theme, "Label", "ProductTitle" );
    SetStyleProperty( *style, "Font", TitleFontName );
    SetStyleProperty( *style, "TextColour", "255,255,255,255" );
    style = AddStyle( theme, "Label", "Muted" );
    SetStyleProperty( *style, "TextColour", MutedTextColour );
    style = AddStyle( theme, "Label", "Notice" );
    SetStyleProperty( *style, "TextColour", NoticeColour );
    style = AddStyle( theme, "Label", "Failure" );
    SetStyleProperty( *style, "TextColour", FailureColour );
    style = AddStyle( theme, "Label", "Badge" );
    SetStyleProperty( *style, "TextColour", "24,26,32,255" );
    SetStyleProperty( *style, "BackgroundColour", "150,190,240,255" );
    style = AddStyle( theme, "RichTextView", "" );
    SetStyleProperty( *style, "TextColour", TextColour );
    SetStyleProperty( *style, "BackgroundColour", "0,0,0,0" );
    SetStyleProperty( *style, "LinkColour", "140,190,255,255" );
    SetStyleProperty( *style, "HoverColour", "190,220,255,255" );

    // a request for room: the rows of the lists follow the font
    const CORE::CString rowHeight = CORE::ToString( (Int32) ( basePixelSize * 17 / 10 + 2 ) );
    style = AddStyle( theme, "Listbox", "" );
    SetStyleProperty( *style, "RowHeight", rowHeight );
    SetStyleProperty( *style, "TextOverflow", "Ellipsis" );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherTheme::Apply( GUI::CGUIContext& context, UInt32 textScalePercent, CORE::CString& problem )
{GUCEF_TRACE;

    GUI::CGuiGlobal* gui = GUI::CGuiGlobal::Instance();
    if ( !gui->MountData() )
    {
        problem = "the data files of gucefGUI (its font) are not next to the program (data/gucefGUI)";
        return false;
    }
    if ( !gui->GetFontRasterizerRegistry().HasRasterizers() )
    {
        problem = "no font rasterizer is registered: the font plugin (fontpluginFREETYPE) is not loaded";
        return false;
    }

    const UInt32 basePixelSize = ComputeBasePixelSize( textScalePercent );
    if ( !context.RegisterFont( FontName, GUI::CGuiGlobal::DefaultUiFontPath, basePixelSize ) ||
         !context.RegisterFont( HeadingFontName, GUI::CGuiGlobal::DefaultUiFontPath, ( basePixelSize * 13 + 5 ) / 10 ) ||
         !context.RegisterFont( TitleFontName, GUI::CGuiGlobal::DefaultUiFontPath, ( basePixelSize * 26 + 5 ) / 10 ) )
    {
        problem = "the fonts cannot be made from " + GUI::CGuiGlobal::DefaultUiFontPath;
        return false;
    }

    CORE::CDataNode theme;
    Build( theme, basePixelSize );
    if ( !context.SetTheme( theme ) )
    {
        problem = "the theme of the launcher is refused by the GUI context";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
