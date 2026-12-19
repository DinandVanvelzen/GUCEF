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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefGUI_StandardThemes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/**
 *  Adds a Style node; 'type', 'state' and 'styleClass' may be empty. Of the styles that select a widget
 *  equally well the last one wins, so the general ones come first.
 */
CORE::CDataNode*
AddStyle( CORE::CDataNode& theme, const char* type, const char* state = "", const char* styleClass = "" )
{
    CORE::CDataNode* style = theme.AddChild( "Style" );
    if ( '\0' != type[ 0 ] )
        style->SetAttribute( "type", type );
    if ( '\0' != state[ 0 ] )
        style->SetAttribute( "state", state );
    if ( '\0' != styleClass[ 0 ] )
        style->SetAttribute( "class", styleClass );
    return style;
}

/*-------------------------------------------------------------------------*/

void
SetStyleProperty( CORE::CDataNode& style, const char* name, const CString& value )
{
    CORE::CDataNode* property = style.AddChild( "Property" );
    property->SetAttribute( "name", name );
    property->SetAttribute( "value", value );
}

/*-------------------------------------------------------------------------*/

const char* const TextColour         = "226,229,236,255";
const char* const DimTextColour      = "150,156,170,255";
const char* const DisabledTextColour = "104,110,122,255";
const char* const WindowColour       = "24,26,32,250";
const char* const SurfaceColour      = "34,37,45,255";
const char* const ControlColour      = "48,53,64,255";
const char* const HoverColour        = "62,69,84,255";
const char* const PressedColour      = "40,44,54,255";
const char* const BorderColour       = "70,76,90,255";
const char* const AccentColour       = "74,136,232,255";
const char* const SelectionColour    = "52,92,160,255";

}

/*-------------------------------------------------------------------------*/

void
BuildDarkTheme( CORE::CDataNode& theme, const CString& fontName )
{GUCEF_TRACE;

    theme.Clear();
    theme.SetName( "GUITheme" );

    CORE::CDataNode* style = AddStyle( theme, "Widget" );
    if ( !fontName.IsNULLOrEmpty() )
        SetStyleProperty( *style, "Font", fontName );
    SetStyleProperty( *style, "TextColour", TextColour );
    SetStyleProperty( *style, "DisabledTextColour", DisabledTextColour );
    SetStyleProperty( *style, "SelectionColour", SelectionColour );
    style = AddStyle( theme, "Widget", "disabled" );
    SetStyleProperty( *style, "TextColour", DisabledTextColour );

    style = AddStyle( theme, "Window" );
    SetStyleProperty( *style, "BackgroundColour", WindowColour );
    SetStyleProperty( *style, "BorderColour", BorderColour );
    SetStyleProperty( *style, "BorderWidth", "1" );
    SetStyleProperty( *style, "TitleHeight", "40" );
    SetStyleProperty( *style, "TitleBarColour", "32,35,44,255" );
    SetStyleProperty( *style, "TitleColour", "240,242,247,255" );

    style = AddStyle( theme, "Label" );
    SetStyleProperty( *style, "TextColour", TextColour );
    style = AddStyle( theme, "Label", "", "Dim" );
    SetStyleProperty( *style, "TextColour", DimTextColour );

    style = AddStyle( theme, "Button" );
    SetStyleProperty( *style, "BackgroundColour", ControlColour );
    SetStyleProperty( *style, "BorderColour", BorderColour );
    SetStyleProperty( *style, "BorderWidth", "1" );
    style = AddStyle( theme, "Button", "hover" );
    SetStyleProperty( *style, "BackgroundColour", HoverColour );
    style = AddStyle( theme, "Button", "pressed" );
    SetStyleProperty( *style, "BackgroundColour", PressedColour );
    style = AddStyle( theme, "Button", "focused" );
    SetStyleProperty( *style, "BorderColour", AccentColour );
    style = AddStyle( theme, "Button", "disabled" );
    SetStyleProperty( *style, "BackgroundColour", "40,43,51,255" );
    SetStyleProperty( *style, "TextColour", DisabledTextColour );
    style = AddStyle( theme, "Button", "", "Primary" );
    SetStyleProperty( *style, "BackgroundColour", "50,96,170,255" );
    SetStyleProperty( *style, "BorderColour", AccentColour );
    style = AddStyle( theme, "Button", "hover", "Primary" );
    SetStyleProperty( *style, "BackgroundColour", "62,112,192,255" );

    // a value that can be clicked to change it, like the control of a binding: a field rather than a button; ChipEmpty has no
    // value and stays in the background (the colour of the window, dim text) until the pointer is on it; ChipFixed is a value
    // that cannot be changed: darker than a field, its text dim
    style = AddStyle( theme, "Button", "", "Chip" );
    SetStyleProperty( *style, "BackgroundColour", SurfaceColour );
    SetStyleProperty( *style, "BorderColour", BorderColour );
    style = AddStyle( theme, "Button", "hover", "Chip" );
    SetStyleProperty( *style, "BorderColour", AccentColour );
    style = AddStyle( theme, "Button", "", "ChipEmpty" );
    SetStyleProperty( *style, "BackgroundColour", "28,30,37,255" );
    SetStyleProperty( *style, "BorderColour", SurfaceColour );
    SetStyleProperty( *style, "TextColour", DisabledTextColour );
    style = AddStyle( theme, "Button", "hover", "ChipEmpty" );
    SetStyleProperty( *style, "BackgroundColour", SurfaceColour );
    SetStyleProperty( *style, "BorderColour", AccentColour );
    SetStyleProperty( *style, "TextColour", TextColour );
    style = AddStyle( theme, "Button", "", "ChipFixed" );
    SetStyleProperty( *style, "BackgroundColour", "20,22,27,255" );
    SetStyleProperty( *style, "BorderColour", SurfaceColour );
    SetStyleProperty( *style, "TextColour", DimTextColour );
    style = AddStyle( theme, "Button", "disabled", "ChipFixed" );
    SetStyleProperty( *style, "BackgroundColour", "20,22,27,255" );
    SetStyleProperty( *style, "TextColour", DimTextColour );

    style = AddStyle( theme, "Checkbox" );
    SetStyleProperty( *style, "BackgroundColour", "0,0,0,0" );
    SetStyleProperty( *style, "BorderColour", "0,0,0,0" );
    style = AddStyle( theme, "Checkbox", "hover" );
    SetStyleProperty( *style, "BackgroundColour", "255,255,255,12" );
    style = AddStyle( theme, "Checkbox", "focused" );
    SetStyleProperty( *style, "BorderColour", AccentColour );

    style = AddStyle( theme, "Editbox" );
    SetStyleProperty( *style, "BackgroundColour", SurfaceColour );
    SetStyleProperty( *style, "BorderColour", BorderColour );
    style = AddStyle( theme, "Editbox", "focused" );
    SetStyleProperty( *style, "BorderColour", AccentColour );

    style = AddStyle( theme, "Combobox" );
    SetStyleProperty( *style, "BackgroundColour", ControlColour );
    SetStyleProperty( *style, "BorderColour", BorderColour );
    style = AddStyle( theme, "Combobox", "hover" );
    SetStyleProperty( *style, "BackgroundColour", HoverColour );
    style = AddStyle( theme, "Combobox", "focused" );
    SetStyleProperty( *style, "BorderColour", AccentColour );

    style = AddStyle( theme, "Listbox" );
    SetStyleProperty( *style, "BackgroundColour", SurfaceColour );
    SetStyleProperty( *style, "BorderColour", BorderColour );
    SetStyleProperty( *style, "HoverColour", AccentColour );

    // a menu opens over everything else: an opaque surface with a border, the row under the pointer marked
    style = AddStyle( theme, "PopupMenu" );
    SetStyleProperty( *style, "BackgroundColour", SurfaceColour );
    SetStyleProperty( *style, "BorderColour", BorderColour );
    SetStyleProperty( *style, "HoverColour", SelectionColour );

    style = AddStyle( theme, "Textbox" );
    SetStyleProperty( *style, "BackgroundColour", "16,18,22,255" );
    SetStyleProperty( *style, "BorderColour", BorderColour );

    style = AddStyle( theme, "RichTextView" );
    SetStyleProperty( *style, "BackgroundColour", "16,18,22,255" );
    SetStyleProperty( *style, "BorderColour", BorderColour );

    style = AddStyle( theme, "Slider" );
    SetStyleProperty( *style, "TrackColour", ControlColour );
    SetStyleProperty( *style, "ThumbColour", AccentColour );
    SetStyleProperty( *style, "ThumbSize", "14" );
    style = AddStyle( theme, "Slider", "disabled" );
    SetStyleProperty( *style, "ThumbColour", "80,86,100,255" );

    style = AddStyle( theme, "ProgressBar" );
    SetStyleProperty( *style, "BackgroundColour", SurfaceColour );
    SetStyleProperty( *style, "BorderColour", BorderColour );
    SetStyleProperty( *style, "BarColour", AccentColour );

    style = AddStyle( theme, "TabControl" );
    SetStyleProperty( *style, "TabHeight", "36" );
    SetStyleProperty( *style, "TabColour", "30,33,41,255" );
    SetStyleProperty( *style, "ActiveTabColour", ControlColour );
    SetStyleProperty( *style, "BackgroundColour", "28,31,38,255" );
    SetStyleProperty( *style, "BorderColour", BorderColour );

    style = AddStyle( theme, "TabContentPane" );
    SetStyleProperty( *style, "BackgroundColour", "28,31,38,255" );
}

/*-------------------------------------------------------------------------*/

void
AddDefaultMenuSkins( CORE::CDataNode& theme, const CString& vfsFolder )
{GUCEF_TRACE;

    // the skins: name, drawing file, fit
    static const char* const skins[][ 3 ] = {
        { "gucefGUI.menu.item.tile", "item-tile.gupvgfx", "stretch" },
        { "gucefGUI.menu.item.round", "item-round.gupvgfx", "contain" },
        { "gucefGUI.menu.wedge", "item-wedge.gupvgfx", "units" },
        { "gucefGUI.menu.hub", "hub.gupvgfx", "contain" },
        { "gucefGUI.menu.label", "label.gupvgfx", "stretch" },
        { "gucefGUI.menu.hold", "hold.gupvgfx", "units" },
        { "gucefGUI.menu.tether", "tether.gupvgfx", "units" },
        { "gucefGUI.menu.icons", "icons.gupvgfx", "contain" },
        { "gucefGUI.menu.list.panel", "list-panel.gupvgfx", "stretch" },
        { "gucefGUI.menu.list.sheet", "list-sheet.gupvgfx", "stretch" },
        { "gucefGUI.menu.list.row", "list-row.gupvgfx", "stretch" } };
    for ( UInt32 i=0; i<sizeof( skins ) / sizeof( skins[ 0 ] ); ++i )
    {
        CORE::CDataNode* skin = theme.AddChild( "Skin" );
        skin->SetAttribute( "name", skins[ i ][ 0 ] );
        skin->SetAttribute( "kind", "vector" );
        skin->SetAttribute( "drawing", skins[ i ][ 0 ] );
        CString file = vfsFolder;
        if ( !file.IsNULLOrEmpty() && '/' != file[ file.Length() - 1 ] )
            file += '/';
        file += skins[ i ][ 1 ];
        skin->SetAttribute( "file", file );
        skin->SetAttribute( "fit", skins[ i ][ 2 ] );
    }

    CORE::CDataNode* style = AddStyle( theme, "RadialMenu" );
    SetStyleProperty( *style, "HubSkin", "gucefGUI.menu.hub" );
    SetStyleProperty( *style, "LabelSkin", "gucefGUI.menu.label" );
    SetStyleProperty( *style, "HoldSkin", "gucefGUI.menu.hold" );
    SetStyleProperty( *style, "TetherSkin", "gucefGUI.menu.tether" );
    SetStyleProperty( *style, "IconDrawing", "gucefGUI.menu.icons" );
    SetStyleProperty( *style, "ItemSkin", "gucefGUI.menu.item.tile" );
    style = AddStyle( theme, "RadialMenu", "", "Round" );
    SetStyleProperty( *style, "ItemSkin", "gucefGUI.menu.item.round" );
    style = AddStyle( theme, "RadialMenu", "", "Wedge" );
    SetStyleProperty( *style, "WedgeSkin", "gucefGUI.menu.wedge" );

    style = AddStyle( theme, "ListMenu" );
    SetStyleProperty( *style, "ListPanelSkin", "gucefGUI.menu.list.panel" );
    SetStyleProperty( *style, "ListSheetSkin", "gucefGUI.menu.list.sheet" );
    SetStyleProperty( *style, "ListRowSkin", "gucefGUI.menu.list.row" );
    SetStyleProperty( *style, "IconDrawing", "gucefGUI.menu.icons" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
