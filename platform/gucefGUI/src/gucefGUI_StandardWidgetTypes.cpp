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

#include "gucefGUI_CWidgetTypeRegistry.h"
#include "gucefGUI_CWidget.h"
#include "gucefGUI_CPanel.h"
#include "gucefGUI_CWindow.h"
#include "gucefGUI_CGroupBox.h"
#include "gucefGUI_CScrollPanel.h"
#include "gucefGUI_CLabel.h"
#include "gucefGUI_CButton.h"
#include "gucefGUI_CPushButton.h"
#include "gucefGUI_CCheckbox.h"
#include "gucefGUI_CEditbox.h"
#include "gucefGUI_CSecretInput.h"
#include "gucefGUI_CTextbox.h"
#include "gucefGUI_CListBox.h"
#include "gucefGUI_CCombobox.h"
#include "gucefGUI_CSpinner.h"
#include "gucefGUI_CSlider.h"
#include "gucefGUI_CSplitter.h"
#include "gucefGUI_CFoldablePanel.h"
#include "gucefGUI_CProgressBar.h"
#include "gucefGUI_CImageFrame.h"
#include "gucefGUI_CDrawSurface.h"
#include "gucefGUI_CRenderContext.h"
#include "gucefGUI_CVideoView.h"
#include "gucefGUI_CWebPageView.h"
#include "gucefGUI_CAudioPlayer.h"
#include "gucefGUI_CTabControl.h"
#include "gucefGUI_CTabContentPane.h"
#include "gucefGUI_CTreeview.h"
#include "gucefGUI_CMenuBar.h"
#include "gucefGUI_CPopupMenu.h"
#include "gucefGUI_CGridView.h"
#include "gucefGUI_CChartView.h"
#include "gucefGUI_CChartPalette.h"
#include "gucefGUI_CBreadcrumbBar.h"
#include "gucefGUI_CCarousel.h"
#include "gucefGUI_CRichTextView.h"
#include "gucefGUI_CTicker.h"
#include "gucefGUI_CSpriteImage.h"
#include "gucefGUI_CScaledCanvas.h"
#include "gucefGUI_COverlayPanel.h"
#include "gucefGUI_CSizeBox.h"
#include "gucefGUI_CScaleBox.h"

#include "gucefGUI_StandardWidgetTypes.h"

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

typedef CPropertyDescriptor PD;

const UInt32 DEFAULTFLAGS = PD::FLAG_DEFAULT;
const UInt32 LAYOUTFLAGS = PD::FLAG_DEFAULT | PD::FLAG_AFFECTSLAYOUT;
const UInt32 RUNTIMEFLAGS = PD::FLAG_RUNTIME;

PD
Prop( EWidgetProperty property, PD::TValueType type, const char* defaultValue, UInt32 flags, const char* category, const char* description )
{
    return PD( property, type, defaultValue, flags, category, description );
}

PD
EnumProp( EWidgetProperty property, const char* defaultValue, const char* values, UInt32 flags, const char* category, const char* description )
{
    PD descriptor( property, PD::VALUETYPE_ENUM, defaultValue, flags, category, description );
    CString::StringVector parts = CString( values ).ParseElements( ',', false );
    for ( UInt32 i=0; i<(UInt32)parts.size(); ++i )
        descriptor.enumValues.push_back( parts[ i ] );
    return descriptor;
}

CWidgetTypeInfo
Type( const char* name, const char* base, const char* category, CWidgetTypeInfo::TWidgetCreator creator, const char* description )
{
    CWidgetTypeInfo info;
    info.typeName = name;
    info.baseTypeName = base;
    info.category = category;
    info.creator = creator;
    info.description = description;
    return info;
}

/** The text properties several types share */
void
AddTextProperties( CWidgetTypeInfo& info, const char* textColour )
{
    info.AddProperty( Prop( EWidgetProperty_Font, PD::VALUETYPE_FONT, "", LAYOUTFLAGS, "Text", "The font, a name registered with the context or known to the driver; empty for the driver's default" ) );
    info.AddProperty( Prop( EWidgetProperty_TextColour, PD::VALUETYPE_COLOUR, textColour, DEFAULTFLAGS, "Text", "The colour of the text" ) );
}

/** What a text widget can ask of its text beyond the font and the colour: a size, spacing, a style, shadow and outline */
void
AddTextStyleProperties( CWidgetTypeInfo& info )
{
    info.AddProperty( Prop( EWidgetProperty_FontSize, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Text", "The size of the font in logical pixels per em: the font is rasterized at this size (a font registered from an outline font or a .gupfont file); 0 for the font as it is registered" ) );
    info.AddProperty( Prop( EWidgetProperty_LetterSpacing, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Text", "Extra pixels between two glyphs, on top of the spacing of the font; negative for less" ) );
    info.AddProperty( Prop( EWidgetProperty_TextStyle, PD::VALUETYPE_STRING, "", LAYOUTFLAGS, "Text", "Style words separated by ',': Bold, Italic (the face of the family, a synthetic one when the font has none), Underline, Strike, Lower, Upper, SmallCaps (drawn as upper case)" ) );
    info.AddProperty( Prop( EWidgetProperty_AutoFit, PD::VALUETYPE_STRING, "", LAYOUTFLAGS, "Text", "\"min,max\": the text gets the largest font size in pixels from min to max at which it fits its area (the FontSize is then not used); empty for none" ) );
    info.AddProperty( Prop( EWidgetProperty_TextShadowColour, PD::VALUETYPE_COLOUR, "", DEFAULTFLAGS, "Text", "The colour of the shadow of the text; empty for no shadow" ) );
    info.AddProperty( Prop( EWidgetProperty_TextShadowOffset, PD::VALUETYPE_STRING, "1,1", DEFAULTFLAGS, "Text", "Where the shadow is drawn relative to the text: \"x,y\" in pixels" ) );
    info.AddProperty( Prop( EWidgetProperty_TextOutlineColour, PD::VALUETYPE_COLOUR, "", DEFAULTFLAGS, "Text", "The colour of the outline around the text; empty for no outline" ) );
    info.AddProperty( Prop( EWidgetProperty_TextOutlineWidth, PD::VALUETYPE_INT, "1", DEFAULTFLAGS, "Text", "The width of the outline in pixels" ) );
}

void
AddRowProperties( CWidgetTypeInfo& info )
{
    info.AddProperty( Prop( EWidgetProperty_RowHeight, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Rows", "Height of a row in pixels; 0 for the line height of the font" ) );
    info.AddProperty( Prop( EWidgetProperty_ScrollPosition, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Rows", "The first row shown" ) );
    info.AddProperty( Prop( EWidgetProperty_SelectionColour, PD::VALUETYPE_COLOUR, "60,90,160,255", DEFAULTFLAGS, "Rows", "Background of the selected row" ) );
    info.AddProperty( Prop( EWidgetProperty_HoverColour, PD::VALUETYPE_COLOUR, "", DEFAULTFLAGS, "Rows", "Outline of the row under the pointer; empty for none" ) );
    info.AddProperty( Prop( EWidgetProperty_HoverIndex, PD::VALUETYPE_INT, "-1", RUNTIMEFLAGS, "State", "The row under the pointer" ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
RegisterStandardWidgetTypes( CWidgetTypeRegistry& registry )
{GUCEF_TRACE;

    CWidgetTypeInfo widget = Type( "Widget", "", "Base", GUCEF_NULL, "What every widget has" );
    widget.AddProperty( Prop( EWidgetProperty_Visible, PD::VALUETYPE_BOOL, "true", LAYOUTFLAGS, "Common", "Whether the widget and its children are shown" ) );
    widget.AddProperty( Prop( EWidgetProperty_Enabled, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Common", "Whether the widget reacts to input" ) );
    widget.AddProperty( Prop( EWidgetProperty_EnabledBy, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Common", "The name of a check box in the same tree: the widget is enabled while it is checked, as an option that depends on another" ) );
    widget.AddProperty( Prop( EWidgetProperty_Position, PD::VALUETYPE_UVECTOR, "0,0 0,0", LAYOUTFLAGS, "Layout", "Position in the parent: per axis a part of the parent's size plus pixels" ) );
    widget.AddProperty( Prop( EWidgetProperty_Size, PD::VALUETYPE_UVECTOR, "", LAYOUTFLAGS, "Layout", "Size: per axis a part of the parent's size plus pixels; empty for the natural size" ) );
    widget.AddProperty( EnumProp( EWidgetProperty_HAlign, "Left", "Left,Center,Right", LAYOUTFLAGS, "Layout", "Which part of the widget is at the horizontal position" ) );
    widget.AddProperty( EnumProp( EWidgetProperty_VAlign, "Top", "Top,Center,Bottom", LAYOUTFLAGS, "Layout", "Which part of the widget is at the vertical position" ) );
    widget.AddProperty( Prop( EWidgetProperty_Clip, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Layout", "Children are cut off at the edge of the widget" ) );
    widget.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus" ) );
    widget.AddProperty( Prop( EWidgetProperty_TabIndex, PD::VALUETYPE_INT, "-1", DEFAULTFLAGS, "Input", "Place in the Tab order; -1 for after the numbered ones, in tree order" ) );
    widget.AddProperty( Prop( EWidgetProperty_NavUp, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Input", "The widget (name or path) the focus moves to on Up" ) );
    widget.AddProperty( Prop( EWidgetProperty_NavDown, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Input", "The widget the focus moves to on Down" ) );
    widget.AddProperty( Prop( EWidgetProperty_NavLeft, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Input", "The widget the focus moves to on Left" ) );
    widget.AddProperty( Prop( EWidgetProperty_NavRight, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Input", "The widget the focus moves to on Right" ) );
    widget.AddProperty( Prop( EWidgetProperty_InputTransparent, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Input", "Pointer input goes to what is below the widget" ) );
    widget.AddProperty( Prop( EWidgetProperty_Tooltip, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Common", "Text shown when the pointer rests on the widget" ) );
    widget.AddProperty( Prop( EWidgetProperty_HelpTopic, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Common", "The id of the help topic of the widget and of what is in it: the tooltip is the brief of the topic when the widget has no tooltip of its own, and a help key opens the topic (the help source of the tooltip service of the context)" ) );
    widget.AddProperty( Prop( EWidgetProperty_StyleClass, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Common", "Theme classes, separated by spaces" ) );
    widget.AddProperty( Prop( EWidgetProperty_Opacity, PD::VALUETYPE_FLOAT, "1", DEFAULTFLAGS, "Common", "1 opaque, 0 invisible" ) );
    widget.AddProperty( Prop( EWidgetProperty_BackgroundColour, PD::VALUETYPE_COLOUR, "", DEFAULTFLAGS, "Look", "Fills the widget; empty for none" ) );
    widget.AddProperty( Prop( EWidgetProperty_Skin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Look", "The name of the skin (a vector drawing or pictures, registered with the context or defined by a Skin node of the theme) that draws the box of the widget in place of its plain look; empty for the plain look" ) );
    widget.AddProperty( Prop( EWidgetProperty_LintIgnore, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Layout", "Layout lint rules (ids such as L01 or names such as Overlap) not reported for the widget and what is in it: an intended case, with its reason where it is set" ) );
    widget.AddProperty( Prop( EWidgetProperty_Bindings, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Events", "Event bindings, one per entry: \"Event=Handler(argument,...)\". The handler is looked up by name in the event bindings of the form; events are Clicked, Activated, MouseClick, DoubleClicked, MouseDown, MouseUp, MouseEnter, MouseLeave, ValueChanged, ItemActivated, KeyDown, KeyUp, TextInput, FocusReceived, FocusLost and PropertyChanged" ) );
    widget.AddProperty( Prop( EWidgetProperty_SlotFill, PD::VALUETYPE_FLOAT, "0", LAYOUTFLAGS, "Slot", "In a HBox or VBox: the weight with which the widget shares the room left along the box after the natural sizes; 0 for the natural size" ) );
    widget.AddProperty( Prop( EWidgetProperty_SlotPadding, PD::VALUETYPE_STRING, "", LAYOUTFLAGS, "Slot", "Pixels around the widget inside its slot: \"left,top,right,bottom\" or one number for all four; scaled by the layout scale" ) );
    widget.AddProperty( Prop( EWidgetProperty_SlotHAlign, PD::VALUETYPE_STRING, "", LAYOUTFLAGS, "Slot", "Horizontal place of the widget in its slot: Fill, Left, Center or Right; empty for the placement of the position and the HAlign" ) );
    widget.AddProperty( Prop( EWidgetProperty_SlotVAlign, PD::VALUETYPE_STRING, "", LAYOUTFLAGS, "Slot", "Vertical place of the widget in its slot: Fill, Top, Center or Bottom; empty for the placement of the position and the VAlign" ) );
    widget.AddProperty( Prop( EWidgetProperty_RenderTransform, PD::VALUETYPE_STRING, "", LAYOUTFLAGS, "Layout", "Applied after the layout, to the widget and what is in it: \"translateX,translateY,scaleX,scaleY,shear,angle\" (translation in pixels, scale 1 for none); shear and angle are kept but not drawn" ) );
    widget.AddProperty( Prop( EWidgetProperty_RenderPivot, PD::VALUETYPE_STRING, "0.5,0.5", LAYOUTFLAGS, "Layout", "The point the render transform scales around: \"x,y\" as a part of the widget" ) );
    widget.AddProperty( Prop( EWidgetProperty_CornerRadii, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Look", "Round corners of the background and the border: \"topLeft,topRight,bottomRight,bottomLeft\" in pixels or one number for all four; empty for square corners" ) );
    registry.RegisterType( widget );

    CWidgetTypeInfo panel = Type( "Panel", "Widget", "Containers", &CPanel::Create, "A rectangle holding other widgets" );
    panel.AddProperty( Prop( EWidgetProperty_BackgroundImage, PD::VALUETYPE_IMAGE, "", LAYOUTFLAGS, "Look", "A picture filling the panel" ) );
    panel.AddProperty( Prop( EWidgetProperty_ImageInsets, PD::VALUETYPE_RECT, "", LAYOUTFLAGS, "Look", "With a background picture: the width of its left part, the height of its top part, the width of its right part and the height of its bottom part (left, top, width and height of the rectangle) in logical pixels of the picture; the picture is then drawn in nine parts, the corners as they are and the rest stretched, so one picture fits any size" ) );
    panel.AddProperty( Prop( EWidgetProperty_BorderColour, PD::VALUETYPE_COLOUR, "", DEFAULTFLAGS, "Look", "Colour of the border; empty for none" ) );
    panel.AddProperty( Prop( EWidgetProperty_BorderWidth, PD::VALUETYPE_INT, "1", DEFAULTFLAGS, "Look", "Width of the border in pixels" ) );
    registry.RegisterType( panel );

    registry.RegisterType( Type( "Form", "Panel", "Containers", &CPanel::Create, "The usual root of a layout" ) );

    CWidgetTypeInfo hbox = Type( "HBox", "Panel", "Containers", &CPanel::Create, "Places its children side by side, left to right" );
    hbox.AddProperty( Prop( EWidgetProperty_Padding, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Layout", "Pixels between the edge and the children" ) );
    hbox.AddProperty( Prop( EWidgetProperty_Spacing, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Layout", "Pixels between two children" ) );
    hbox.AddProperty( Prop( EWidgetProperty_AutoHeight, PD::VALUETYPE_BOOL, "false", LAYOUTFLAGS, "Layout", "The height is what the children need (HBox and VBox, the group box has it on), the width comes from Size" ) );
    registry.RegisterType( hbox );

    CWidgetTypeInfo vbox = hbox;
    vbox.typeName = "VBox";
    vbox.description = "Places its children below each other, top to bottom";
    registry.RegisterType( vbox );

    CWidgetTypeInfo grid = hbox;
    grid.typeName = "Grid";
    grid.description = "Places its children in rows of equal columns";
    grid.AddProperty( Prop( EWidgetProperty_Columns, PD::VALUETYPE_INT, "1", LAYOUTFLAGS, "Layout", "The number of columns" ) );
    registry.RegisterType( grid );

    CWidgetTypeInfo margin = hbox;
    margin.typeName = "Margin";
    margin.description = "Gives every child its area less the padding";
    registry.RegisterType( margin );

    CWidgetTypeInfo scaledCanvas = Type( "ScaledCanvas", "Panel", "Containers", &CScaledCanvas::Create, "Scales what is inside it with the size of the canvas: a reference size and a mode give a factor that is applied to the pixel parts of the sizes, positions, paddings and fonts of the widgets inside" );
    scaledCanvas.AddProperty( EnumProp( EWidgetProperty_ScaleMode, "ScreenMatch", "Constant,ScreenMatch,ScreenExpand,ScreenShrink,DpiCurve", LAYOUTFLAGS, "Scale", "Constant: the ScaleFactor. ScreenMatch: the width and height ratios to the reference size, blended by Match. ScreenExpand: the smaller ratio. ScreenShrink: the larger ratio. DpiCurve: the curve of the shortest side" ) );
    scaledCanvas.AddProperty( Prop( EWidgetProperty_ReferenceSize, PD::VALUETYPE_STRING, "1920,1080", LAYOUTFLAGS, "Scale", "The size the layout was designed for: \"width,height\"" ) );
    scaledCanvas.AddProperty( Prop( EWidgetProperty_Match, PD::VALUETYPE_FLOAT, "0.5", LAYOUTFLAGS, "Scale", "ScreenMatch: 0 follows the width, 1 the height, in between blends the two logarithmically" ) );
    scaledCanvas.AddProperty( Prop( EWidgetProperty_ScaleFactor, PD::VALUETYPE_FLOAT, "1", LAYOUTFLAGS, "Scale", "Constant: the factor" ) );
    scaledCanvas.AddProperty( Prop( EWidgetProperty_DpiCurve, PD::VALUETYPE_STRINGLIST, "", LAYOUTFLAGS, "Scale", "DpiCurve: points \"shortestSide:factor\" between which the factor is interpolated linearly" ) );
    scaledCanvas.AddProperty( Prop( EWidgetProperty_Padding, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Layout", "Pixels between the edge and the children" ) );
    registry.RegisterType( scaledCanvas );

    CWidgetTypeInfo overlay = Type( "Overlay", "Panel", "Containers", &COverlayPanel::Create, "Places every child over the whole area, one on top of the other, each by its slot alignment and padding" );
    overlay.AddProperty( Prop( EWidgetProperty_Padding, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Layout", "Pixels between the edge and the children" ) );
    registry.RegisterType( overlay );

    CWidgetTypeInfo sizeBox = Type( "SizeBox", "Panel", "Containers", &CSizeBox::Create, "Gives its child a size: fixed width or height overrides, with a smallest and a largest size" );
    sizeBox.AddProperty( Prop( EWidgetProperty_WidthOverride, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Layout", "The width of the box in pixels (scaled by the layout scale); 0 for the width of the Size or the child" ) );
    sizeBox.AddProperty( Prop( EWidgetProperty_HeightOverride, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Layout", "The height of the box in pixels (scaled by the layout scale); 0 for the height of the Size or the child" ) );
    sizeBox.AddProperty( Prop( EWidgetProperty_MinSize, PD::VALUETYPE_UVECTOR, "", LAYOUTFLAGS, "Layout", "The smallest size of the box: per axis pixels (and a part of the parent), 0 or empty for no limit" ) );
    sizeBox.AddProperty( Prop( EWidgetProperty_MaxSize, PD::VALUETYPE_UVECTOR, "", LAYOUTFLAGS, "Layout", "The largest size of the box: per axis pixels (and a part of the parent), 0 or empty for no limit" ) );
    sizeBox.AddProperty( Prop( EWidgetProperty_Padding, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Layout", "Pixels between the edge and the child" ) );
    registry.RegisterType( sizeBox );

    CWidgetTypeInfo scaleBox = Type( "ScaleBox", "Panel", "Containers", &CScaleBox::Create, "Lays its child out at the size the child was designed for and scales the child to the box" );
    scaleBox.AddProperty( EnumProp( EWidgetProperty_Stretch, "ScaleToFit", "None,Fill,ScaleToFit,ScaleToFitX,ScaleToFitY,UserSpecified", LAYOUTFLAGS, "Scale", "None: no scaling. Fill: both axes to the box. ScaleToFit: the same factor on both, the child fits. ScaleToFitX and ScaleToFitY: the factor of one axis. UserSpecified: the StretchScale" ) );
    scaleBox.AddProperty( EnumProp( EWidgetProperty_StretchDirection, "Both", "Both,DownOnly,UpOnly", LAYOUTFLAGS, "Scale", "Whether the child may be scaled up, down or both" ) );
    scaleBox.AddProperty( Prop( EWidgetProperty_StretchScale, PD::VALUETYPE_FLOAT, "1", LAYOUTFLAGS, "Scale", "UserSpecified: the factor" ) );
    scaleBox.AddProperty( Prop( EWidgetProperty_Padding, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Layout", "Pixels between the edge and the child" ) );
    registry.RegisterType( scaleBox );

    CWidgetTypeInfo groupBox = Type( "GroupBox", "VBox", "Containers", &CGroupBox::Create, "A frame around related widgets, its caption in a gap of the top line; the children are placed below each other in it" );
    groupBox.AddProperty( Prop( EWidgetProperty_Caption, PD::VALUETYPE_STRING, "", LAYOUTFLAGS, "Text", "What the group is about, in a gap of the top line" ) );
    groupBox.AddProperty( EnumProp( EWidgetProperty_TextOverflow, "EllipsisEnd", "Clip,Ellipsis,EllipsisEnd,EllipsisStart,EllipsisMiddle", DEFAULTFLAGS, "Text", "A caption wider than the frame: cut at the frame, or shortened with \"...\" at its end, start or middle (the tooltip then shows the whole caption)" ) );
    AddTextProperties( groupBox, "255,255,255,255" );
    groupBox.AddProperty( Prop( EWidgetProperty_FrameColour, PD::VALUETYPE_COLOUR, "120,120,130,255", DEFAULTFLAGS, "Look", "The colour of the frame" ) );
    groupBox.AddProperty( Prop( EWidgetProperty_AutoHeight, PD::VALUETYPE_BOOL, "true", LAYOUTFLAGS, "Layout", "The height is what the caption and the children need, the width comes from Size" ) );
    groupBox.AddProperty( Prop( EWidgetProperty_Padding, PD::VALUETYPE_INT, "10", LAYOUTFLAGS, "Layout", "Pixels between the frame and the children (the caption adds its height at the top)" ) );
    groupBox.AddProperty( Prop( EWidgetProperty_Spacing, PD::VALUETYPE_INT, "4", LAYOUTFLAGS, "Layout", "Pixels between two children" ) );
    registry.RegisterType( groupBox );

    CWidgetTypeInfo window = Type( "Window", "Panel", "Containers", &CWindow::Create, "A panel with a title bar" );
    window.AddProperty( Prop( EWidgetProperty_Title, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Window", "The text in the title bar" ) );
    window.AddProperty( Prop( EWidgetProperty_TitleVisible, PD::VALUETYPE_BOOL, "true", LAYOUTFLAGS, "Window", "Whether the title bar is shown" ) );
    window.AddProperty( Prop( EWidgetProperty_TitleHeight, PD::VALUETYPE_INT, "20", LAYOUTFLAGS, "Window", "Height of the title bar" ) );
    window.AddProperty( Prop( EWidgetProperty_TitleBarColour, PD::VALUETYPE_COLOUR, "40,60,110,255", DEFAULTFLAGS, "Window", "Colour of the title bar" ) );
    window.AddProperty( Prop( EWidgetProperty_TitleBarSkin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Window", "The name of the skin that draws the title bar; empty for its colour" ) );
    window.AddProperty( Prop( EWidgetProperty_TitleColour, PD::VALUETYPE_COLOUR, "255,255,255,255", DEFAULTFLAGS, "Window", "Colour of the title" ) );
    window.AddProperty( EnumProp( EWidgetProperty_TextOverflow, "EllipsisEnd", "Clip,Ellipsis,EllipsisEnd,EllipsisStart,EllipsisMiddle", DEFAULTFLAGS, "Text", "A title wider than the title bar: cut, or shortened with \"...\" at its end, start or middle (the tooltip then shows the whole title)" ) );
    window.AddProperty( Prop( EWidgetProperty_Movable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Window", "Whether the user can move the window by its title bar" ) );
    window.AddProperty( Prop( EWidgetProperty_Collapsible, PD::VALUETYPE_BOOL, "true", LAYOUTFLAGS, "Window", "Whether the user can fold the window into its title bar (the fold button, a double click on the title bar)" ) );
    window.AddProperty( Prop( EWidgetProperty_Collapsed, PD::VALUETYPE_BOOL, "false", LAYOUTFLAGS, "Window", "Whether the window is folded into its title bar: its children are not shown and take no input" ) );
    window.AddProperty( Prop( EWidgetProperty_MinSize, PD::VALUETYPE_UVECTOR, "", LAYOUTFLAGS, "Window", "The smallest size the layout gives the window: per axis pixels (and a part of the parent), 0 or empty for no limit" ) );
    window.AddProperty( Prop( EWidgetProperty_MaxSize, PD::VALUETYPE_UVECTOR, "", LAYOUTFLAGS, "Window", "The largest size the layout gives the window: per axis pixels (and a part of the parent), 0 or empty for no limit" ) );
    window.AddProperty( Prop( EWidgetProperty_FoldButtonHoverColour, PD::VALUETYPE_COLOUR, "255,255,255,30", DEFAULTFLAGS, "Window", "Fill of the fold button while the pointer is on it" ) );
    window.AddProperty( Prop( EWidgetProperty_FoldButtonPressedColour, PD::VALUETYPE_COLOUR, "255,255,255,60", DEFAULTFLAGS, "Window", "Fill of the fold button while it is pressed" ) );
    window.AddProperty( Prop( EWidgetProperty_FoldButtonHovered, PD::VALUETYPE_BOOL, "false", RUNTIMEFLAGS, "State", "The pointer is on the fold button" ) );
    window.AddProperty( Prop( EWidgetProperty_FoldButtonPressed, PD::VALUETYPE_BOOL, "false", RUNTIMEFLAGS, "State", "The fold button is pressed" ) );
    registry.RegisterType( window );

    CWidgetTypeInfo splitter = Type( "Splitter", "Panel", "Containers", &CSplitter::Create, "Two panes with a handle between them that the user drags; the first two children are the panes" );
    splitter.AddProperty( EnumProp( EWidgetProperty_Orientation, "Horizontal", "Horizontal,Vertical", LAYOUTFLAGS, "Splitter", "Horizontal puts the panes side by side, Vertical above each other" ) );
    splitter.AddProperty( Prop( EWidgetProperty_SplitRatio, PD::VALUETYPE_FLOAT, "0.5", LAYOUTFLAGS, "Splitter", "The part of the room (less the handle) that the first pane has, 0 to 1" ) );
    splitter.AddProperty( Prop( EWidgetProperty_DefaultSplitRatio, PD::VALUETYPE_FLOAT, "0.5", DEFAULTFLAGS, "Splitter", "The ratio a double click on the handle goes back to" ) );
    splitter.AddProperty( Prop( EWidgetProperty_FirstMinSize, PD::VALUETYPE_INT, "32", LAYOUTFLAGS, "Splitter", "The least pixels the first pane keeps along the splitter" ) );
    splitter.AddProperty( Prop( EWidgetProperty_SecondMinSize, PD::VALUETYPE_INT, "32", LAYOUTFLAGS, "Splitter", "The least pixels the second pane keeps along the splitter" ) );
    splitter.AddProperty( Prop( EWidgetProperty_HandleSize, PD::VALUETYPE_INT, "6", LAYOUTFLAGS, "Splitter", "The thickness of the handle in pixels" ) );
    splitter.AddProperty( Prop( EWidgetProperty_HandleColour, PD::VALUETYPE_COLOUR, "52,56,68,255", DEFAULTFLAGS, "Look", "The colour of the handle" ) );
    splitter.AddProperty( Prop( EWidgetProperty_HoverColour, PD::VALUETYPE_COLOUR, "86,124,196,255", DEFAULTFLAGS, "Look", "The colour of the handle under the pointer or while it is dragged" ) );
    splitter.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus (the arrow keys then move the handle)" ) );
    splitter.AddProperty( Prop( EWidgetProperty_ThumbHovered, PD::VALUETYPE_BOOL, "false", RUNTIMEFLAGS, "State", "The pointer is on the handle" ) );
    registry.RegisterType( splitter );

    CWidgetTypeInfo foldable = Type( "FoldablePanel", "Panel", "Containers", &CFoldablePanel::Create, "A panel with a header that folds into a thin strip at one edge of its parent, showing only its title" );
    foldable.AddProperty( Prop( EWidgetProperty_Title, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Panel", "The text of the header and of the strip" ) );
    foldable.AddProperty( Prop( EWidgetProperty_TitleHeight, PD::VALUETYPE_INT, "24", LAYOUTFLAGS, "Panel", "The thickness of the header and of the folded strip" ) );
    foldable.AddProperty( Prop( EWidgetProperty_TitleBarColour, PD::VALUETYPE_COLOUR, "40,44,56,255", DEFAULTFLAGS, "Panel", "Colour of the header" ) );
    foldable.AddProperty( Prop( EWidgetProperty_TitleColour, PD::VALUETYPE_COLOUR, "220,224,234,255", DEFAULTFLAGS, "Panel", "Colour of the title" ) );
    foldable.AddProperty( EnumProp( EWidgetProperty_Dock, "Top", "Left,Right,Top,Bottom", LAYOUTFLAGS, "Panel", "The edge of the parent the panel sits at: where the folded strip is" ) );
    foldable.AddProperty( Prop( EWidgetProperty_Collapsed, PD::VALUETYPE_BOOL, "false", LAYOUTFLAGS, "Panel", "Whether the panel is folded into its strip: its children are not shown and take no input" ) );
    foldable.AddProperty( EnumProp( EWidgetProperty_TextOverflow, "EllipsisEnd", "Clip,Ellipsis,EllipsisEnd,EllipsisStart,EllipsisMiddle", DEFAULTFLAGS, "Text", "A title wider than the header: cut, or shortened with \"...\"" ) );
    foldable.AddProperty( Prop( EWidgetProperty_FoldButtonHoverColour, PD::VALUETYPE_COLOUR, "255,255,255,30", DEFAULTFLAGS, "Panel", "Fill of the fold button while the pointer is on it" ) );
    foldable.AddProperty( Prop( EWidgetProperty_FoldButtonHovered, PD::VALUETYPE_BOOL, "false", RUNTIMEFLAGS, "State", "The pointer is on the fold button" ) );
    registry.RegisterType( foldable );

    CWidgetTypeInfo scrollPanel = Type( "ScrollPanel", "Panel", "Containers", &CScrollPanel::Create, "A panel that cuts its children off at its edge and scrolls them vertically with a scroll bar" );
    scrollPanel.AddProperty( Prop( EWidgetProperty_Clip, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Layout", "Children are cut off at the edge of the widget" ) );
    scrollPanel.AddProperty( Prop( EWidgetProperty_ScrollPosition, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Scrolling", "How many pixels of the content are scrolled out at the top" ) );
    scrollPanel.AddProperty( Prop( EWidgetProperty_ScrollStep, PD::VALUETYPE_INT, "48", DEFAULTFLAGS, "Scrolling", "Pixels the content moves for a notch of the mouse wheel" ) );
    scrollPanel.AddProperty( Prop( EWidgetProperty_ScrollBarWidth, PD::VALUETYPE_INT, "16", LAYOUTFLAGS, "Scrolling", "Width of the scroll bar at the right edge of the column, kept free of children also when everything fits" ) );
    scrollPanel.AddProperty( Prop( EWidgetProperty_MaxColumnWidth, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Scrolling", "The widest the column of the children and the scroll bar gets, in the middle of the panel; 0 is the whole panel. The margins at the sides scroll it too" ) );
    scrollPanel.AddProperty( Prop( EWidgetProperty_BottomPadding, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Scrolling", "Pixels of room below the lowest child at the end of the content" ) );
    scrollPanel.AddProperty( Prop( EWidgetProperty_TrackColour, PD::VALUETYPE_COLOUR, "18,20,26,255", DEFAULTFLAGS, "Look", "The colour of the scroll bar track" ) );
    scrollPanel.AddProperty( Prop( EWidgetProperty_TrackEdgeColour, PD::VALUETYPE_COLOUR, "58,64,78,255", DEFAULTFLAGS, "Look", "The colour of the line along the left edge of the scroll bar track" ) );
    scrollPanel.AddProperty( Prop( EWidgetProperty_ThumbColour, PD::VALUETYPE_COLOUR, "96,106,134,255", DEFAULTFLAGS, "Look", "The colour of the scroll bar thumb" ) );
    scrollPanel.AddProperty( Prop( EWidgetProperty_ThumbHoverColour, PD::VALUETYPE_COLOUR, "138,152,188,255", DEFAULTFLAGS, "Look", "The colour of the thumb while the pointer is on it" ) );
    scrollPanel.AddProperty( Prop( EWidgetProperty_ThumbPressedColour, PD::VALUETYPE_COLOUR, "176,192,232,255", DEFAULTFLAGS, "Look", "The colour of the thumb while it is held" ) );
    scrollPanel.AddProperty( Prop( EWidgetProperty_ThumbHovered, PD::VALUETYPE_BOOL, "false", RUNTIMEFLAGS, "State", "The pointer is on the thumb" ) );
    registry.RegisterType( scrollPanel );

    CWidgetTypeInfo label = Type( "Label", "Widget", "Common", &CLabel::Create, "Text" );
    label.AddProperty( Prop( EWidgetProperty_Text, PD::VALUETYPE_STRING, "", LAYOUTFLAGS, "Text", "The text, '\\n' breaks a line" ) );
    AddTextProperties( label, "255,255,255,255" );
    AddTextStyleProperties( label );
    label.AddProperty( EnumProp( EWidgetProperty_HTextAlign, "Left", "Left,Center,Right", DEFAULTFLAGS, "Text", "Horizontal place of the text in the label" ) );
    label.AddProperty( EnumProp( EWidgetProperty_VTextAlign, "Top", "Top,Center,Bottom", DEFAULTFLAGS, "Text", "Vertical place of the text in the label" ) );
    label.AddProperty( Prop( EWidgetProperty_WordWrap, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Text", "Lines too wide for the label are broken between words" ) );
    label.AddProperty( EnumProp( EWidgetProperty_TextOverflow, "EllipsisEnd", "Clip,Ellipsis,EllipsisEnd,EllipsisStart,EllipsisMiddle", DEFAULTFLAGS, "Text", "A line wider than the label: cut at the edge, or shortened with \"...\" at its end, start or middle (EllipsisMiddle for paths); wrapped text that is too high ends with \"...\". The tooltip then shows the whole text" ) );
    registry.RegisterType( label );

    CWidgetTypeInfo button = Type( "Button", "Widget", "Common", &CButton::Create, "A button with text, pictures or both" );
    button.AddProperty( Prop( EWidgetProperty_Text, PD::VALUETYPE_STRING, "", LAYOUTFLAGS, "Text", "The text on the button" ) );
    AddTextProperties( button, "255,255,255,255" );
    AddTextStyleProperties( button );
    button.AddProperty( Prop( EWidgetProperty_NormalImage, PD::VALUETYPE_IMAGE, "", LAYOUTFLAGS, "Look", "The picture of the button" ) );
    button.AddProperty( Prop( EWidgetProperty_ImageInsets, PD::VALUETYPE_RECT, "", LAYOUTFLAGS, "Look", "The pictures of the button in nine parts: the width of the left part, the height of the top part, the width of the right part and the height of the bottom part (left, top, width and height of the rectangle) in logical pixels of the picture; the corners stay as they are and the rest is stretched" ) );
    button.AddProperty( Prop( EWidgetProperty_BorderColour, PD::VALUETYPE_COLOUR, "", DEFAULTFLAGS, "Look", "Colour of the border (a frame: the fill is the BackgroundColour, none when that is see-through); empty for the border of the theme" ) );
    button.AddProperty( Prop( EWidgetProperty_BorderWidth, PD::VALUETYPE_INT, "1", DEFAULTFLAGS, "Look", "Width of the border in pixels" ) );
    button.AddProperty( Prop( EWidgetProperty_HoverImage, PD::VALUETYPE_IMAGE, "", DEFAULTFLAGS, "Look", "The picture while the pointer is on the button" ) );
    button.AddProperty( Prop( EWidgetProperty_PushedImage, PD::VALUETYPE_IMAGE, "", DEFAULTFLAGS, "Look", "The picture while the button is pressed" ) );
    button.AddProperty( Prop( EWidgetProperty_DisabledImage, PD::VALUETYPE_IMAGE, "", DEFAULTFLAGS, "Look", "The picture while the button is disabled" ) );
    button.AddProperty( Prop( EWidgetProperty_ClickSound, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Common", "A sound id for the application to play when the button is activated" ) );
    button.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus" ) );
    button.AddProperty( EnumProp( EWidgetProperty_TextOverflow, "EllipsisEnd", "Clip,Ellipsis,EllipsisEnd,EllipsisStart,EllipsisMiddle", DEFAULTFLAGS, "Text", "A text wider than the button (inside its padding): cut, or shortened with \"...\" at its end, start or middle (the tooltip then shows the whole text)" ) );
    registry.RegisterType( button );

    registry.RegisterType( Type( "PushButton", "Button", "Common", &CPushButton::Create, "A button (the same as Button)" ) );

    CWidgetTypeInfo checkbox = Type( "Checkbox", "Button", "Common", &CCheckbox::Create, "A button that is on or off" );
    checkbox.AddProperty( Prop( EWidgetProperty_Checked, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Common", "Whether it is on" ) );
    checkbox.AddProperty( Prop( EWidgetProperty_CheckedImage, PD::VALUETYPE_IMAGE, "", DEFAULTFLAGS, "Look", "The picture while it is on" ) );
    checkbox.AddProperty( Prop( EWidgetProperty_CheckSkin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Look", "The name of the skin that draws the box of the check box (its checked state is the checked state of the skin); empty for the plain look" ) );
    registry.RegisterType( checkbox );

    CWidgetTypeInfo editbox = Type( "Editbox", "Widget", "Common", &CEditbox::Create, "One line of text the user types" );
    editbox.AddProperty( Prop( EWidgetProperty_Text, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Text", "The text" ) );
    AddTextProperties( editbox, "255,255,255,255" );
    editbox.AddProperty( Prop( EWidgetProperty_BackgroundImage, PD::VALUETYPE_IMAGE, "", LAYOUTFLAGS, "Look", "The picture of the box, drawn in nine parts with ImageInsets" ) );
    editbox.AddProperty( Prop( EWidgetProperty_FocusImage, PD::VALUETYPE_IMAGE, "", LAYOUTFLAGS, "Look", "The picture of the box while it has the focus, drawn in nine parts with ImageInsets" ) );
    editbox.AddProperty( Prop( EWidgetProperty_ImageInsets, PD::VALUETYPE_RECT, "", LAYOUTFLAGS, "Look", "The width of the left part, the height of the top part, the width of the right part and the height of the bottom part (left, top, width and height of the rectangle) of the pictures of the box in logical pixels, which are then drawn in nine parts" ) );
    editbox.AddProperty( Prop( EWidgetProperty_MaxLength, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Text", "Most characters the text may have; 0 for no limit" ) );
    editbox.AddProperty( Prop( EWidgetProperty_ReadOnly, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Text", "The user cannot change the text" ) );
    editbox.AddProperty( Prop( EWidgetProperty_SelectAllOnFocus, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Text", "The text is selected when the box gets the focus, so typing replaces it" ) );
    editbox.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus" ) );
    editbox.AddProperty( Prop( EWidgetProperty_CaretVisible, PD::VALUETYPE_BOOL, "false", RUNTIMEFLAGS, "State", "Whether the blinking caret is shown now" ) );
    editbox.AddProperty( Prop( EWidgetProperty_Selected, PD::VALUETYPE_BOOL, "false", RUNTIMEFLAGS, "State", "Whether the text is selected" ) );
    registry.RegisterType( editbox );

    CWidgetTypeInfo secretInput = Type( "SecretInput", "Editbox", "Common", &CSecretInput::Create, "One line the user types a secret in: draws mask characters and keeps the value out of the properties" );
    secretInput.AddProperty( Prop( EWidgetProperty_Text, PD::VALUETYPE_STRING, "", RUNTIMEFLAGS, "State", "What is drawn: mask characters, never the value" ) );
    registry.RegisterType( secretInput );

    CWidgetTypeInfo textbox = Type( "Textbox", "Widget", "Common", &CTextbox::Create, "Several lines of text, with scrolling" );
    textbox.AddProperty( Prop( EWidgetProperty_Text, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Text", "The text, '\\n' breaks a line" ) );
    AddTextProperties( textbox, "255,255,255,255" );
    textbox.AddProperty( Prop( EWidgetProperty_WordWrap, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Text", "Lines too wide are broken between words" ) );
    textbox.AddProperty( Prop( EWidgetProperty_RowHeight, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Rows", "Height of a line in pixels; 0 for the line height of the font" ) );
    textbox.AddProperty( Prop( EWidgetProperty_ScrollPosition, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Rows", "The first line shown" ) );
    registry.RegisterType( textbox );

    CWidgetTypeInfo listbox = Type( "Listbox", "Widget", "Lists", &CListbox::Create, "A list of text rows to choose from" );
    listbox.AddProperty( Prop( EWidgetProperty_Items, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Items", "The rows" ) );
    listbox.AddProperty( Prop( EWidgetProperty_SelectedIndex, PD::VALUETYPE_INT, "-1", DEFAULTFLAGS, "Items", "The selected row, -1 for none" ) );
    listbox.AddProperty( Prop( EWidgetProperty_MultiSelect, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Items", "Whether several rows can be selected (SelectedIndices)" ) );
    listbox.AddProperty( Prop( EWidgetProperty_SelectedIndices, PD::VALUETYPE_INTLIST, "", DEFAULTFLAGS, "Items", "The selected rows when MultiSelect is on" ) );
    listbox.AddProperty( Prop( EWidgetProperty_DisabledItems, PD::VALUETYPE_INTLIST, "", DEFAULTFLAGS, "Items", "Rows that cannot be chosen" ) );
    listbox.AddProperty( PD( EWidgetProperty_ItemColours, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Items", "Per row an \"r,g,b,a\" colour: the row gets a marker of that colour at its left and its text in it; an empty entry is a plain row" ) );
    listbox.AddProperty( EnumProp( EWidgetProperty_TextOverflow, "Clip", "Clip,Ellipsis", DEFAULTFLAGS, "Text", "A row wider than the list: cut at the edge, or cut with \"...\" (the tooltip then shows the whole text)" ) );
    listbox.AddProperty( Prop( EWidgetProperty_RowSkin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Rows", "The name of the skin that draws every row (selected is its checked state, under the pointer its hover state); empty for the plain rows" ) );
    AddTextProperties( listbox, "255,255,255,255" );
    listbox.AddProperty( Prop( EWidgetProperty_DisabledTextColour, PD::VALUETYPE_COLOUR, "128,128,128,255", DEFAULTFLAGS, "Text", "The colour of the text of a disabled row" ) );
    listbox.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus" ) );
    AddRowProperties( listbox );
    registry.RegisterType( listbox );

    CWidgetTypeInfo combobox = Type( "Combobox", "Widget", "Lists", &CCombobox::Create, "One choice of a list that drops down" );
    combobox.AddProperty( Prop( EWidgetProperty_Items, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Items", "The choices" ) );
    combobox.AddProperty( Prop( EWidgetProperty_SelectedIndex, PD::VALUETYPE_INT, "-1", DEFAULTFLAGS, "Items", "The choice, -1 for none" ) );
    combobox.AddProperty( Prop( EWidgetProperty_Text, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Text", "The text shown, the chosen item" ) );
    combobox.AddProperty( EnumProp( EWidgetProperty_TextOverflow, "EllipsisEnd", "Clip,Ellipsis,EllipsisEnd,EllipsisStart,EllipsisMiddle", DEFAULTFLAGS, "Text", "A chosen item wider than the box: cut at the arrow, or shortened with \"...\" at its end, start or middle (the tooltip then shows the whole text)" ) );
    combobox.AddProperty( Prop( EWidgetProperty_DropDownRows, PD::VALUETYPE_INT, "8", DEFAULTFLAGS, "Items", "Most rows the open list shows" ) );
    AddTextProperties( combobox, "255,255,255,255" );
    combobox.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus" ) );
    combobox.AddProperty( Prop( EWidgetProperty_Expanded, PD::VALUETYPE_BOOL, "false", RUNTIMEFLAGS, "State", "Whether the list is open" ) );
    registry.RegisterType( combobox );

    CWidgetTypeInfo spinner = Type( "Spinner", "Widget", "Common", &CSpinner::Create, "A number in a box that is stepped up and down, typed, or set to its lowest or highest value" );
    spinner.AddProperty( Prop( EWidgetProperty_Value, PD::VALUETYPE_FLOAT, "0", DEFAULTFLAGS, "Value", "The number" ) );
    spinner.AddProperty( Prop( EWidgetProperty_Min, PD::VALUETYPE_FLOAT, "0", DEFAULTFLAGS, "Value", "The lowest value" ) );
    spinner.AddProperty( Prop( EWidgetProperty_Max, PD::VALUETYPE_FLOAT, "100", DEFAULTFLAGS, "Value", "The highest value" ) );
    spinner.AddProperty( Prop( EWidgetProperty_Step, PD::VALUETYPE_FLOAT, "1", DEFAULTFLAGS, "Value", "How much one step changes the value" ) );
    spinner.AddProperty( Prop( EWidgetProperty_Decimals, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Value", "Digits shown after the point" ) );
    spinner.AddProperty( Prop( EWidgetProperty_ReadOnly, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Value", "The number cannot be typed; the buttons, the wheel and the keys still step it" ) );
    spinner.AddProperty( EnumProp( EWidgetProperty_SpinButtons, "Sides", "Sides,Left,Right,None", LAYOUTFLAGS, "Look", "Where the step buttons are: one down at the left and one up at the right of the number (Sides), an up arrow above a down arrow at the left or at the right of the box, or none" ) );
    spinner.AddProperty( EnumProp( EWidgetProperty_SpinButtonVisibility, "Always", "Always,OnFocus,OnHoverOrFocus,Auto", LAYOUTFLAGS, "Look", "When the step and limit buttons are shown: Always, OnFocus, OnHoverOrFocus, or Auto (OnFocus with a hardware keyboard, Always on touch)" ) );
    spinner.AddProperty( Prop( EWidgetProperty_MinMaxButtons, PD::VALUETYPE_BOOL, "false", LAYOUTFLAGS, "Look", "Two more buttons that set the value to Max and to Min, beside the step buttons at the outside of them" ) );
    spinner.AddProperty( Prop( EWidgetProperty_ArrowWidth, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Look", "Width of a button in logical pixels; 0 for a width that follows the size of the box" ) );
    spinner.AddProperty( Prop( EWidgetProperty_ArrowColour, PD::VALUETYPE_COLOUR, "", DEFAULTFLAGS, "Look", "Colour of the glyphs of the buttons; the colour of the text when not set" ) );
    spinner.AddProperty( Prop( EWidgetProperty_ButtonSkin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Look", "The name of the skin that draws each button; empty for buttons that are their glyph alone" ) );
    spinner.AddProperty( Prop( EWidgetProperty_Text, PD::VALUETYPE_STRING, "", RUNTIMEFLAGS, "State", "What the user typed and did not enter yet" ) );
    spinner.AddProperty( Prop( EWidgetProperty_CaretVisible, PD::VALUETYPE_BOOL, "false", RUNTIMEFLAGS, "State", "Whether the user is typing a number: the box then shows Text with a caret, not the value" ) );
    AddTextProperties( spinner, "255,255,255,255" );
    spinner.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus" ) );
    registry.RegisterType( spinner );

    CWidgetTypeInfo slider = Type( "Slider", "Widget", "Common", &CSlider::Create, "A value picked by dragging a thumb" );
    slider.AddProperty( Prop( EWidgetProperty_Value, PD::VALUETYPE_FLOAT, "0", DEFAULTFLAGS, "Value", "The value" ) );
    slider.AddProperty( Prop( EWidgetProperty_Min, PD::VALUETYPE_FLOAT, "0", DEFAULTFLAGS, "Value", "The lowest value" ) );
    slider.AddProperty( Prop( EWidgetProperty_Max, PD::VALUETYPE_FLOAT, "100", DEFAULTFLAGS, "Value", "The highest value" ) );
    slider.AddProperty( Prop( EWidgetProperty_Step, PD::VALUETYPE_FLOAT, "1", DEFAULTFLAGS, "Value", "Values are multiples of the step from Min; 0 for any value" ) );
    slider.AddProperty( EnumProp( EWidgetProperty_Orientation, "Horizontal", "Horizontal,Vertical", DEFAULTFLAGS, "Look", "Direction of the track" ) );
    slider.AddProperty( Prop( EWidgetProperty_ThumbSize, PD::VALUETYPE_INT, "12", DEFAULTFLAGS, "Look", "Length of the thumb in pixels" ) );
    slider.AddProperty( Prop( EWidgetProperty_TrackColour, PD::VALUETYPE_COLOUR, "80,80,80,255", DEFAULTFLAGS, "Look", "Colour of the track" ) );
    slider.AddProperty( Prop( EWidgetProperty_ThumbColour, PD::VALUETYPE_COLOUR, "200,200,200,255", DEFAULTFLAGS, "Look", "Colour of the thumb" ) );
    slider.AddProperty( Prop( EWidgetProperty_TrackImage, PD::VALUETYPE_IMAGE, "", DEFAULTFLAGS, "Look", "Picture of the track" ) );
    slider.AddProperty( Prop( EWidgetProperty_ThumbImage, PD::VALUETYPE_IMAGE, "", DEFAULTFLAGS, "Look", "Picture of the thumb" ) );
    slider.AddProperty( Prop( EWidgetProperty_TrackSkin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Look", "The name of the skin that draws the track; empty for the colour or picture of the track" ) );
    slider.AddProperty( Prop( EWidgetProperty_ThumbSkin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Look", "The name of the skin that draws the thumb; empty for the colour or picture of the thumb" ) );
    slider.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus" ) );
    registry.RegisterType( slider );

    CWidgetTypeInfo scrollbar = Type( "Scrollbar", "Slider", "Common", &CSlider::CreateScrollbar, "A slider whose thumb shows the visible part of a range" );
    scrollbar.AddProperty( Prop( EWidgetProperty_PageSize, PD::VALUETYPE_FLOAT, "10", DEFAULTFLAGS, "Value", "How much of the range is visible; sets the length of the thumb" ) );
    scrollbar.AddProperty( EnumProp( EWidgetProperty_Orientation, "Vertical", "Horizontal,Vertical", DEFAULTFLAGS, "Look", "Direction of the track" ) );
    registry.RegisterType( scrollbar );

    CWidgetTypeInfo progress = Type( "ProgressBar", "Widget", "Common", &CProgressBar::Create, "Shows how far something is" );
    progress.AddProperty( Prop( EWidgetProperty_Value, PD::VALUETYPE_FLOAT, "0", DEFAULTFLAGS, "Value", "How far" ) );
    progress.AddProperty( Prop( EWidgetProperty_Min, PD::VALUETYPE_FLOAT, "0", DEFAULTFLAGS, "Value", "Nothing done" ) );
    progress.AddProperty( Prop( EWidgetProperty_Max, PD::VALUETYPE_FLOAT, "100", DEFAULTFLAGS, "Value", "All done" ) );
    progress.AddProperty( EnumProp( EWidgetProperty_FillMethod, "None", "None,Horizontal,Vertical,Radial90,Radial180,Radial360", DEFAULTFLAGS, "Fill", "With a bar picture: how the part that is done is cut from it: a part of the width or the height, or a pie; None keeps the bar picture stretched over the part that is done" ) );
    progress.AddProperty( Prop( EWidgetProperty_FillOrigin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Fill", "Where the fill starts, as for the image frame; empty for the first" ) );
    progress.AddProperty( Prop( EWidgetProperty_FillClockwise, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Fill", "Radial fills grow clockwise; off for counter clockwise" ) );
    progress.AddProperty( Prop( EWidgetProperty_BarColour, PD::VALUETYPE_COLOUR, "60,140,60,255", DEFAULTFLAGS, "Look", "Colour of the bar" ) );
    progress.AddProperty( Prop( EWidgetProperty_BarImage, PD::VALUETYPE_IMAGE, "", DEFAULTFLAGS, "Look", "Picture of the bar" ) );
    progress.AddProperty( Prop( EWidgetProperty_TrackSkin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Look", "The name of the skin that draws what is behind the bar; empty for the background colour" ) );
    progress.AddProperty( Prop( EWidgetProperty_BarSkin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Look", "The name of the skin that draws the bar; empty for the colour or picture of the bar" ) );
    registry.RegisterType( progress );

    CWidgetTypeInfo carousel = Type( "Carousel", "Widget", "Containers", &CCarousel::Create, "One slide at a time out of the slides of a model, with dots and arrows to go to the others; slides change by a timer, a swipe, the keys or the arrows" );
    carousel.AddProperty( Prop( EWidgetProperty_ActiveSlide, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Items", "The slide that is shown, or that is slid or faded to" ) );
    carousel.AddProperty( Prop( EWidgetProperty_AdvanceInterval, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Motion", "Milliseconds before the carousel goes to the next slide by itself; 0 for not at all. It waits while the pointer or the focus is in the carousel" ) );
    carousel.AddProperty( EnumProp( EWidgetProperty_Transition, "Slide", "Slide,Fade,None", DEFAULTFLAGS, "Motion", "How the carousel goes from one slide to another: the slides move (and follow a swipe), the slide fades into the next, or the next is there at once" ) );
    carousel.AddProperty( Prop( EWidgetProperty_TransitionDuration, PD::VALUETYPE_INT, "400", DEFAULTFLAGS, "Motion", "Milliseconds a transition takes" ) );
    carousel.AddProperty( Prop( EWidgetProperty_Loop, PD::VALUETYPE_BOOL, "true", LAYOUTFLAGS, "Items", "The first slide follows the last one, and the last the first" ) );
    carousel.AddProperty( Prop( EWidgetProperty_Peek, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Layout", "Pixels of the slides next to the one shown that show on both sides of it; 0 for none" ) );
    carousel.AddProperty( Prop( EWidgetProperty_SlideGap, PD::VALUETYPE_INT, "8", LAYOUTFLAGS, "Layout", "Pixels between two slides" ) );
    carousel.AddProperty( Prop( EWidgetProperty_ShowArrows, PD::VALUETYPE_BOOL, "true", LAYOUTFLAGS, "Look", "The arrows left and right of the slides (with more than one slide)" ) );
    carousel.AddProperty( Prop( EWidgetProperty_ShowDots, PD::VALUETYPE_BOOL, "true", LAYOUTFLAGS, "Look", "The dots below the slides, one per slide, the one of the active slide lit (with more than one slide)" ) );
    carousel.AddProperty( Prop( EWidgetProperty_ArrowWidth, PD::VALUETYPE_INT, "36", LAYOUTFLAGS, "Look", "Width of the room of an arrow" ) );
    carousel.AddProperty( Prop( EWidgetProperty_DotsHeight, PD::VALUETYPE_INT, "24", LAYOUTFLAGS, "Look", "Height of the strip of dots" ) );
    carousel.AddProperty( Prop( EWidgetProperty_DragThreshold, PD::VALUETYPE_INT, "8", DEFAULTFLAGS, "Input", "Pixels the pointer moves before a press in the slides is a swipe" ) );
    carousel.AddProperty( Prop( EWidgetProperty_ReducedMotion, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Motion", "No automatic advance and no transitions: a slide changes at once and only when the user asks" ) );
    carousel.AddProperty( Prop( EWidgetProperty_Paused, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Motion", "Holds the automatic advance, as an application does while its window is hidden" ) );
    carousel.AddProperty( Prop( EWidgetProperty_ArrowColour, PD::VALUETYPE_COLOUR, "220,224,234,255", DEFAULTFLAGS, "Look", "Colour of the arrows" ) );
    carousel.AddProperty( Prop( EWidgetProperty_DotColour, PD::VALUETYPE_COLOUR, "120,126,142,255", DEFAULTFLAGS, "Look", "Colour of the dots" ) );
    carousel.AddProperty( Prop( EWidgetProperty_ActiveDotColour, PD::VALUETYPE_COLOUR, "255,255,255,255", DEFAULTFLAGS, "Look", "Colour of the dot of the active slide" ) );
    carousel.AddProperty( Prop( EWidgetProperty_Clip, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Layout", "Slides are cut off at the edge of the widget" ) );
    carousel.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus: Left, Right, Home and End then change the slide" ) );
    registry.RegisterType( carousel );

    CWidgetTypeInfo richText = Type( "RichTextView", "Widget", "Common", &CRichTextView::Create, "Scrolling, wrapping text with emphasis and links, read from a markup string" );
    richText.AddProperty( Prop( EWidgetProperty_Markup, PD::VALUETYPE_STRING, "", LAYOUTFLAGS, "Text", "The text in the markup-light format: # headings, - bullets, Term :: definitions, | a | b | rows, > notes, **bold** and [[target|label]] links" ) );
    richText.AddProperty( Prop( EWidgetProperty_Text, PD::VALUETYPE_STRING, "", LAYOUTFLAGS, "Text", "The text the reader sees, without markup; setting it shows that text as it is" ) );
    AddTextProperties( richText, "255,255,255,255" );
    richText.AddProperty( Prop( EWidgetProperty_BoldFont, PD::VALUETYPE_FONT, "", LAYOUTFLAGS, "Text", "The font of bold text; empty draws the font twice, a pixel apart" ) );
    richText.AddProperty( Prop( EWidgetProperty_HeadingFont, PD::VALUETYPE_FONT, "", LAYOUTFLAGS, "Text", "The font of headings; empty takes the bold font" ) );
    richText.AddProperty( Prop( EWidgetProperty_TitleColour, PD::VALUETYPE_COLOUR, "235,238,246,255", DEFAULTFLAGS, "Text", "The colour of headings" ) );
    richText.AddProperty( Prop( EWidgetProperty_LinkColour, PD::VALUETYPE_COLOUR, "110,170,255,255", DEFAULTFLAGS, "Text", "The colour of links" ) );
    richText.AddProperty( Prop( EWidgetProperty_HoverColour, PD::VALUETYPE_COLOUR, "170,205,255,255", DEFAULTFLAGS, "Text", "The colour of the link under the pointer" ) );
    richText.AddProperty( Prop( EWidgetProperty_SelectionColour, PD::VALUETYPE_COLOUR, "60,90,160,255", DEFAULTFLAGS, "Text", "Background of the selected text" ) );
    richText.AddProperty( Prop( EWidgetProperty_Padding, PD::VALUETYPE_INT, "4", LAYOUTFLAGS, "Layout", "Pixels between the edge and the text" ) );
    richText.AddProperty( Prop( EWidgetProperty_ScrollPosition, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Scrolling", "How many pixels of the text are scrolled out at the top" ) );
    richText.AddProperty( Prop( EWidgetProperty_ScrollStep, PD::VALUETYPE_INT, "48", DEFAULTFLAGS, "Scrolling", "Pixels the text moves for a notch of the mouse wheel" ) );
    richText.AddProperty( Prop( EWidgetProperty_ScrollBarWidth, PD::VALUETYPE_INT, "16", LAYOUTFLAGS, "Scrolling", "Width of the scroll bar at the right edge, kept free of text also when everything fits" ) );
    richText.AddProperty( Prop( EWidgetProperty_TrackColour, PD::VALUETYPE_COLOUR, "18,20,26,255", DEFAULTFLAGS, "Look", "The colour of the scroll bar track" ) );
    richText.AddProperty( Prop( EWidgetProperty_TrackEdgeColour, PD::VALUETYPE_COLOUR, "58,64,78,255", DEFAULTFLAGS, "Look", "The colour of the line along the left edge of the scroll bar track" ) );
    richText.AddProperty( Prop( EWidgetProperty_ThumbColour, PD::VALUETYPE_COLOUR, "96,106,134,255", DEFAULTFLAGS, "Look", "The colour of the scroll bar thumb" ) );
    richText.AddProperty( Prop( EWidgetProperty_ThumbHoverColour, PD::VALUETYPE_COLOUR, "138,152,188,255", DEFAULTFLAGS, "Look", "The colour of the thumb while the pointer is on it" ) );
    richText.AddProperty( Prop( EWidgetProperty_ThumbPressedColour, PD::VALUETYPE_COLOUR, "176,192,232,255", DEFAULTFLAGS, "Look", "The colour of the thumb while it is held" ) );
    richText.AddProperty( Prop( EWidgetProperty_ThumbHovered, PD::VALUETYPE_BOOL, "false", RUNTIMEFLAGS, "State", "The pointer is on the thumb" ) );
    richText.AddProperty( Prop( EWidgetProperty_HoverIndex, PD::VALUETYPE_INT, "-1", RUNTIMEFLAGS, "State", "The link under the pointer" ) );
    richText.AddProperty( Prop( EWidgetProperty_FocusedLink, PD::VALUETYPE_INT, "-1", RUNTIMEFLAGS, "State", "The link the keyboard is on (Enter opens it); -1 for none" ) );
    richText.AddProperty( Prop( EWidgetProperty_Clip, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Layout", "The text is cut off at the edge of the widget" ) );
    richText.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus: the keys scroll, Tab goes through the links" ) );
    registry.RegisterType( richText );

    CWidgetTypeInfo ticker = Type( "Ticker", "Widget", "Common", &CTicker::Create, "A strip of items that scrolls by itself: prices, headlines, announcements" );
    ticker.AddProperty( EnumProp( EWidgetProperty_Direction, "Left", "Left,Right,Up,Down", LAYOUTFLAGS, "Motion", "The way the items move" ) );
    ticker.AddProperty( Prop( EWidgetProperty_Speed, PD::VALUETYPE_FLOAT, "60", DEFAULTFLAGS, "Motion", "Pixels per second" ) );
    ticker.AddProperty( Prop( EWidgetProperty_PauseOnHover, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Motion", "The strip stands still while the pointer is on it" ) );
    ticker.AddProperty( Prop( EWidgetProperty_Loop, PD::VALUETYPE_BOOL, "true", LAYOUTFLAGS, "Motion", "The strip comes round again behind its last item; off: it scrolls through once" ) );
    ticker.AddProperty( Prop( EWidgetProperty_Spacing, PD::VALUETYPE_INT, "32", LAYOUTFLAGS, "Layout", "Pixels between two items" ) );
    ticker.AddProperty( Prop( EWidgetProperty_ReducedMotion, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Motion", "The strip does not move by itself; the wheel moves it" ) );
    ticker.AddProperty( Prop( EWidgetProperty_Paused, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Motion", "Holds the strip" ) );
    ticker.AddProperty( Prop( EWidgetProperty_ScrollStep, PD::VALUETYPE_INT, "48", DEFAULTFLAGS, "Motion", "Pixels the strip moves for a notch of the mouse wheel" ) );
    AddTextProperties( ticker, "255,255,255,255" );
    ticker.AddProperty( Prop( EWidgetProperty_BoldFont, PD::VALUETYPE_FONT, "", LAYOUTFLAGS, "Text", "The font of bold items; empty draws the font twice, a pixel apart" ) );
    ticker.AddProperty( Prop( EWidgetProperty_LinkColour, PD::VALUETYPE_COLOUR, "110,170,255,255", DEFAULTFLAGS, "Text", "The colour of items with a link and no colour of their own" ) );
    ticker.AddProperty( Prop( EWidgetProperty_HoverColour, PD::VALUETYPE_COLOUR, "170,205,255,255", DEFAULTFLAGS, "Text", "The colour of the item with a link under the pointer" ) );
    ticker.AddProperty( Prop( EWidgetProperty_Padding, PD::VALUETYPE_INT, "2", LAYOUTFLAGS, "Layout", "Pixels between the edge and the items" ) );
    ticker.AddProperty( Prop( EWidgetProperty_HoverIndex, PD::VALUETYPE_INT, "-1", RUNTIMEFLAGS, "State", "The item under the pointer" ) );
    ticker.AddProperty( Prop( EWidgetProperty_Clip, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Layout", "The items are cut off at the edge of the widget" ) );
    registry.RegisterType( ticker );

    CWidgetTypeInfo image = Type( "ImageFrame", "Widget", "Media", &CImageFrame::Create, "A picture, still or animated" );
    image.AddProperty( Prop( EWidgetProperty_Image, PD::VALUETYPE_IMAGE, "", LAYOUTFLAGS, "Look", "The picture: a name registered with the context or a VFS path" ) );
    image.AddProperty( Prop( EWidgetProperty_SubRect, PD::VALUETYPE_RECT, "", LAYOUTFLAGS, "Look", "The part of the picture shown, in logical pixels of the picture; empty for all of it" ) );
    image.AddProperty( EnumProp( EWidgetProperty_ScaleMode, "Stretch", "Stretch,None,Fit,Integer,Center,Tile", DEFAULTFLAGS, "Look", "How the picture fills the frame; Tile repeats it at its own size" ) );
    image.AddProperty( EnumProp( EWidgetProperty_FillMethod, "None", "None,Horizontal,Vertical,Radial90,Radial180,Radial360", DEFAULTFLAGS, "Fill", "Only a part of the picture is shown, by FillAmount: a part of the width or the height, or a pie around a point of the frame" ) );
    image.AddProperty( Prop( EWidgetProperty_FillAmount, PD::VALUETYPE_FLOAT, "1", DEFAULTFLAGS, "Fill", "The part of the picture shown, 0 to 1" ) );
    image.AddProperty( Prop( EWidgetProperty_FillOrigin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Fill", "Where the fill starts: Left or Right (Horizontal), Bottom or Top (Vertical), BottomLeft, TopLeft, TopRight or BottomRight (Radial90), Bottom, Left, Top or Right (Radial180 and Radial360); empty for the first" ) );
    image.AddProperty( Prop( EWidgetProperty_FillClockwise, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Fill", "Radial fills grow clockwise; off for counter clockwise" ) );
    image.AddProperty( Prop( EWidgetProperty_Tint, PD::VALUETYPE_COLOUR, "255,255,255,255", DEFAULTFLAGS, "Look", "Multiplies the colours of the picture" ) );
    image.AddProperty( Prop( EWidgetProperty_Smooth, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Look", "Bilinear filtering when scaled; off keeps pixels sharp" ) );
    registry.RegisterType( image );

    CWidgetTypeInfo video = Type( "VideoView", "ImageFrame", "Media", &CVideoView::Create, "Plays a movie" );
    video.AddProperty( Prop( EWidgetProperty_Source, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Media", "The movie file, a VFS path" ) );
    video.AddProperty( Prop( EWidgetProperty_Loop, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Media", "Starts again at the end" ) );
    video.AddProperty( Prop( EWidgetProperty_SkipOnInput, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Media", "A click or a key ends the movie" ) );
    video.AddProperty( Prop( EWidgetProperty_AutoPlay, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Media", "Plays as soon as Source is set" ) );
    video.AddProperty( Prop( EWidgetProperty_Playing, PD::VALUETYPE_BOOL, "false", RUNTIMEFLAGS, "State", "Whether the movie plays" ) );
    video.AddProperty( EnumProp( EWidgetProperty_ScaleMode, "Fit", "Stretch,None,Fit,Integer,Center", DEFAULTFLAGS, "Look", "How the picture fills the frame" ) );
    registry.RegisterType( video );

    CWidgetTypeInfo sprite = Type( "SpriteImage", "ImageFrame", "Media", &CSpriteImage::Create, "Plays an animated sprite sheet in the size that suits the screen" );
    sprite.AddProperty( Prop( EWidgetProperty_Source, PD::VALUETYPE_STRING, "", LAYOUTFLAGS, "Media", "The sidecar of any size of the sprite, a VFS path" ) );
    sprite.AddProperty( EnumProp( EWidgetProperty_PlayMode, "Auto", "Auto,Once,Loop,PingPong", DEFAULTFLAGS, "Motion", "Once stops at the last frame, Loop starts again, PingPong goes back and forth; Auto does what the sheet says" ) );
    sprite.AddProperty( Prop( EWidgetProperty_Speed, PD::VALUETYPE_FLOAT, "1", DEFAULTFLAGS, "Motion", "How fast it plays: 1 as it was made, 2 twice as fast, 0 not at all" ) );
    sprite.AddProperty( Prop( EWidgetProperty_Angle, PD::VALUETYPE_FLOAT, "0", DEFAULTFLAGS, "Motion", "Degrees the subject is turned counter clockwise, seen from above; the nearest direction of the sprite shows" ) );
    sprite.AddProperty( Prop( EWidgetProperty_Paused, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Motion", "Holds the frame that shows" ) );
    sprite.AddProperty( Prop( EWidgetProperty_ReducedMotion, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Motion", "The first frame as a still" ) );
    sprite.AddProperty( EnumProp( EWidgetProperty_ScaleMode, "Fit", "Stretch,None,Fit,Integer,Center", DEFAULTFLAGS, "Look", "How the picture fills the frame" ) );
    sprite.AddProperty( Prop( EWidgetProperty_Image, PD::VALUETYPE_IMAGE, "", RUNTIMEFLAGS, "State", "The page the frame that shows is on" ) );
    sprite.AddProperty( Prop( EWidgetProperty_SubRect, PD::VALUETYPE_RECT, "", RUNTIMEFLAGS, "State", "Where the frame that shows is on its page" ) );
    registry.RegisterType( sprite );

    CWidgetTypeInfo webPage = Type( "WebPageView", "ImageFrame", "Media", &CWebPageView::Create, "Shows a page of a web view and passes the pointer, wheel, keys and text to it" );
    webPage.AddProperty( EnumProp( EWidgetProperty_ScaleMode, "Stretch", "Stretch,None,Fit,Integer,Center", DEFAULTFLAGS, "Look", "How the page fills the widget while a frame of another size is shown" ) );
    webPage.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the page can get the keyboard focus" ) );
    registry.RegisterType( webPage );

    CWidgetTypeInfo audio = Type( "AudioPlayer", "Widget", "Media", &CAudioPlayer::Create, "Plays a sound file, with a play / pause control" );
    audio.AddProperty( Prop( EWidgetProperty_Source, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Media", "The sound file, a VFS path" ) );
    audio.AddProperty( Prop( EWidgetProperty_Volume, PD::VALUETYPE_FLOAT, "1", DEFAULTFLAGS, "Media", "0 silent to 1 full" ) );
    audio.AddProperty( Prop( EWidgetProperty_Loop, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Media", "Plays until stopped" ) );
    audio.AddProperty( Prop( EWidgetProperty_AutoPlay, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Media", "Plays as soon as Source is set" ) );
    AddTextProperties( audio, "255,255,255,255" );
    audio.AddProperty( Prop( EWidgetProperty_BarColour, PD::VALUETYPE_COLOUR, "60,140,60,255", DEFAULTFLAGS, "Look", "Colour of the control" ) );
    audio.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus" ) );
    audio.AddProperty( Prop( EWidgetProperty_Playing, PD::VALUETYPE_BOOL, "false", RUNTIMEFLAGS, "State", "Whether the sound plays" ) );
    audio.AddProperty( Prop( EWidgetProperty_PositionInMs, PD::VALUETYPE_INT, "0", RUNTIMEFLAGS, "State", "How far it has played" ) );
    registry.RegisterType( audio );

    CWidgetTypeInfo draw = Type( "DrawSurface", "Widget", "Media", &CDrawSurface::Create, "Drawn by the application with 2D commands" );
    draw.AddProperty( Prop( EWidgetProperty_Clip, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Layout", "Nothing is drawn outside the widget" ) );
    draw.AddProperty( Prop( EWidgetProperty_Revision, PD::VALUETYPE_INT, "0", RUNTIMEFLAGS, "State", "Goes up with every committed drawing" ) );
    registry.RegisterType( draw );

    registry.RegisterType( Type( "RenderContext", "DrawSurface", "Media", &CRenderContext::Create, "A draw surface under its older name" ) );

    CWidgetTypeInfo tabs = Type( "TabControl", "Widget", "Containers", &CTabControl::Create, "Pages with tabs" );
    tabs.AddProperty( Prop( EWidgetProperty_TabSkin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Look", "The name of the skin that draws the tabs that are not active; empty for the colour of the tabs" ) );
    tabs.AddProperty( Prop( EWidgetProperty_ActiveTabSkin, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Look", "The name of the skin that draws the active tab; empty for the colour of the active tab" ) );
    tabs.AddProperty( Prop( EWidgetProperty_Tabs, PD::VALUETYPE_STRINGLIST, "", LAYOUTFLAGS, "Items", "The tab titles, one per page" ) );
    tabs.AddProperty( Prop( EWidgetProperty_ActiveTab, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Items", "The page shown" ) );
    tabs.AddProperty( Prop( EWidgetProperty_TabHeight, PD::VALUETYPE_INT, "20", LAYOUTFLAGS, "Look", "Height of the tabs" ) );
    tabs.AddProperty( Prop( EWidgetProperty_TabColour, PD::VALUETYPE_COLOUR, "50,50,50,255", DEFAULTFLAGS, "Look", "Colour of a tab" ) );
    tabs.AddProperty( Prop( EWidgetProperty_ActiveTabColour, PD::VALUETYPE_COLOUR, "90,90,90,255", DEFAULTFLAGS, "Look", "Colour of the active tab" ) );
    AddTextProperties( tabs, "255,255,255,255" );
    tabs.AddProperty( EnumProp( EWidgetProperty_TextOverflow, "Clip", "Clip,Ellipsis", DEFAULTFLAGS, "Text", "A title wider than its tab: cut at the tab, or cut with \"...\" (the tooltip then shows the whole title)" ) );
    tabs.AddProperty( EnumProp( EWidgetProperty_TabSizing, "Equal", "Equal,Content", LAYOUTFLAGS, "Look", "Equal: the tabs share the width; Content: every tab as wide as its title and badge, with an overflow button that lists every tab when they do not fit (titles are never cut)" ) );
    tabs.AddProperty( PD( EWidgetProperty_TabBadges, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Items", "Per tab a badge at its right end: empty for none, \"*\" for a dot, any other text (a count) in a pill" ) );
    tabs.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus" ) );
    registry.RegisterType( tabs );

    registry.RegisterType( Type( "TabContentPane", "Panel", "Containers", &CTabContentPane::Create, "A page of a tab control" ) );

    CWidgetTypeInfo tree = Type( "Treeview", "Widget", "Lists", &CTreeview::Create, "A tree of items" );
    tree.AddProperty( Prop( EWidgetProperty_Items, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Items", "One path per item, levels separated by '/'" ) );
    tree.AddProperty( Prop( EWidgetProperty_ExpandedItems, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Items", "The paths that are open" ) );
    tree.AddProperty( Prop( EWidgetProperty_SelectedItem, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Items", "The path of the selected item" ) );
    tree.AddProperty( Prop( EWidgetProperty_Indent, PD::VALUETYPE_INT, "12", DEFAULTFLAGS, "Look", "Pixels per level" ) );
    tree.AddProperty( PD( EWidgetProperty_ItemBadges, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Items", "Badges of items, one \"path=badge\" per entry: \"*\" for a dot, any other text (a count) in a pill at the right end of the row" ) );
    AddTextProperties( tree, "255,255,255,255" );
    tree.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus" ) );
    AddRowProperties( tree );
    registry.RegisterType( tree );

    CWidgetTypeInfo menubar = Type( "MenuBar", "Widget", "Menus", &CMenuBar::Create, "A bar of menus" );
    menubar.AddProperty( Prop( EWidgetProperty_Items, PD::VALUETYPE_STRINGLIST, "", LAYOUTFLAGS, "Items", "One \"Menu/Item\" path per menu item" ) );
    AddTextProperties( menubar, "255,255,255,255" );
    menubar.AddProperty( Prop( EWidgetProperty_HoverColour, PD::VALUETYPE_COLOUR, "70,70,70,255", DEFAULTFLAGS, "Look", "Background of the menu under the pointer" ) );
    menubar.AddProperty( Prop( EWidgetProperty_OpenMenu, PD::VALUETYPE_INT, "-1", RUNTIMEFLAGS, "State", "The open menu" ) );
    menubar.AddProperty( Prop( EWidgetProperty_HoverIndex, PD::VALUETYPE_INT, "-1", RUNTIMEFLAGS, "State", "The menu under the pointer" ) );
    registry.RegisterType( menubar );

    CWidgetTypeInfo popup = Type( "PopupMenu", "Widget", "Menus", &CPopupMenu::Create, "A menu on top of everything" );
    popup.AddProperty( Prop( EWidgetProperty_Items, PD::VALUETYPE_STRINGLIST, "", LAYOUTFLAGS, "Items", "The items; \"-\" is a separator" ) );
    popup.AddProperty( Prop( EWidgetProperty_DisabledItems, PD::VALUETYPE_INTLIST, "", DEFAULTFLAGS, "Items", "Items that cannot be chosen" ) );
    AddTextProperties( popup, "255,255,255,255" );
    popup.AddProperty( Prop( EWidgetProperty_DisabledTextColour, PD::VALUETYPE_COLOUR, "128,128,128,255", DEFAULTFLAGS, "Text", "The colour of a disabled item" ) );
    popup.AddProperty( Prop( EWidgetProperty_RowHeight, PD::VALUETYPE_INT, "0", LAYOUTFLAGS, "Rows", "Height of an item; 0 for the line height of the font" ) );
    popup.AddProperty( Prop( EWidgetProperty_HoverColour, PD::VALUETYPE_COLOUR, "60,90,160,255", DEFAULTFLAGS, "Look", "Background of the item under the pointer" ) );
    popup.AddProperty( Prop( EWidgetProperty_BackgroundColour, PD::VALUETYPE_COLOUR, "30,30,30,255", DEFAULTFLAGS, "Look", "Fills the menu" ) );
    popup.AddProperty( Prop( EWidgetProperty_HoverIndex, PD::VALUETYPE_INT, "-1", RUNTIMEFLAGS, "State", "The item under the pointer" ) );
    registry.RegisterType( popup );

    CWidgetTypeInfo gridview = Type( "GridView", "Widget", "Lists", &CGridView::Create, "A table of text cells" );
    gridview.AddProperty( Prop( EWidgetProperty_Columns, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Items", "The column titles" ) );
    gridview.AddProperty( Prop( EWidgetProperty_ColumnWidths, PD::VALUETYPE_INTLIST, "", DEFAULTFLAGS, "Items", "Widths of the columns in pixels; empty for equal widths" ) );
    gridview.AddProperty( PD( EWidgetProperty_ColumnAlignments, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Items", "Per column where its title and cells stand: Left, Center or Right (numbers right); a column without an entry is Left" ) );
    gridview.AddProperty( Prop( EWidgetProperty_FitColumns, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Items", "The widths of the columns are relative to each other: together they are as wide as the grid" ) );
    gridview.AddProperty( Prop( EWidgetProperty_Rows, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Items", "One entry per row, the cells separated by a tab" ) );
    gridview.AddProperty( Prop( EWidgetProperty_SelectedRow, PD::VALUETYPE_INT, "-1", DEFAULTFLAGS, "Items", "The selected row (the cursor of a multiple selection), -1 for none" ) );
    gridview.AddProperty( Prop( EWidgetProperty_MultiSelect, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Items", "Whether several rows can be selected (Ctrl and Shift with clicks and keys)" ) );
    gridview.AddProperty( Prop( EWidgetProperty_SelectedRows, PD::VALUETYPE_INTLIST, "", DEFAULTFLAGS, "Items", "The selected rows when MultiSelect is on" ) );
    gridview.AddProperty( Prop( EWidgetProperty_EmphasizedRows, PD::VALUETYPE_INTLIST, "", DEFAULTFLAGS, "Items", "The rows that stand out because they need the player, such as the games where it is the player's turn" ) );
    gridview.AddProperty( Prop( EWidgetProperty_EmphasisColour, PD::VALUETYPE_COLOUR, "150,198,255,255", DEFAULTFLAGS, "Rows", "Text colour of the rows that stand out" ) );
    gridview.AddProperty( PD( EWidgetProperty_ItemColours, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Rows", "Per row an \"r,g,b,a\" colour: the row gets a marker of that colour at its left and its text in it; an empty entry is a plain row" ) );
    gridview.AddProperty( Prop( EWidgetProperty_AnchorRow, PD::VALUETYPE_INT, "-1", RUNTIMEFLAGS, "State", "Where a Shift selection starts" ) );
    gridview.AddProperty( Prop( EWidgetProperty_Sortable, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Items", "Whether a click on a column title sorts the rows by that column" ) );
    gridview.AddProperty( Prop( EWidgetProperty_SortColumn, PD::VALUETYPE_INT, "-1", DEFAULTFLAGS, "Items", "The column the rows are sorted by, -1 for none (shows the arrow in the header)" ) );
    gridview.AddProperty( Prop( EWidgetProperty_SortAscending, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Items", "Whether the sort goes up" ) );
    gridview.AddProperty( Prop( EWidgetProperty_HeaderColour, PD::VALUETYPE_COLOUR, "50,50,50,255", DEFAULTFLAGS, "Look", "Background of the header row" ) );
    gridview.AddProperty( EnumProp( EWidgetProperty_TextOverflow, "Clip", "Clip,Ellipsis", DEFAULTFLAGS, "Text", "A cell wider than its column: cut at the column, or cut with \"...\" (the tooltip then shows the whole text)" ) );
    gridview.AddProperty( EnumProp( EWidgetProperty_SelectionMode, "Row", "Row,Cell", DEFAULTFLAGS, "Selection", "What a click selects: a row (the default), or a cell: a cell cursor, ranges of cells (drag, Shift and Ctrl with click and keys) and whole rows and columns through the headers" ) );
    gridview.AddProperty( Prop( EWidgetProperty_SelectedColumn, PD::VALUETYPE_INT, "-1", RUNTIMEFLAGS, "State", "The column of the cell cursor when SelectionMode is Cell, -1 for none; SelectedRow is its row" ) );
    gridview.AddProperty( Prop( EWidgetProperty_SelectedRanges, PD::VALUETYPE_STRINGLIST, "", RUNTIMEFLAGS, "State", "The selected ranges of cells when SelectionMode is Cell: one \"firstRow,firstColumn,lastRow,lastColumn\" per range, the places of the shown columns; whole rows have the columns 0,-1 and whole columns the rows 0,-1" ) );
    gridview.AddProperty( Prop( EWidgetProperty_ShowRowHeader, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Layout", "A column at the left with the number of every row, or the row title of the model" ) );
    gridview.AddProperty( Prop( EWidgetProperty_RowHeaderWidth, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Layout", "Width of the row header in pixels; 0 for the width the numbers need" ) );
    gridview.AddProperty( Prop( EWidgetProperty_HorizontalScroll, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Layout", "The columns keep their widths (100 pixels for a column without one) and the grid scrolls sideways when they are wider than the grid; Shift + wheel scrolls, keys and clicks bring the cell into view" ) );
    gridview.AddProperty( Prop( EWidgetProperty_ScrollPositionX, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Layout", "The pixels the columns are scrolled to the left (HorizontalScroll)" ) );
    gridview.AddProperty( Prop( EWidgetProperty_ResizableColumns, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Layout", "Dragging the border of a column title changes the width of the column, a double click on it fits the column to its content" ) );
    gridview.AddProperty( Prop( EWidgetProperty_MovableColumns, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Layout", "Dragging a column title moves the column" ) );
    gridview.AddProperty( Prop( EWidgetProperty_ColumnOrder, PD::VALUETYPE_INTLIST, "", DEFAULTFLAGS, "Layout", "The columns in the order they are shown; columns that are not in the list follow in their own order" ) );
    gridview.AddProperty( Prop( EWidgetProperty_HiddenColumns, PD::VALUETYPE_INTLIST, "", DEFAULTFLAGS, "Layout", "The columns that are not shown" ) );
    gridview.AddProperty( Prop( EWidgetProperty_FrozenColumns, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Layout", "The first shown columns that do not scroll sideways" ) );
    gridview.AddProperty( Prop( EWidgetProperty_FrozenRows, PD::VALUETYPE_INT, "0", DEFAULTFLAGS, "Layout", "The first rows that do not scroll up and down" ) );
    gridview.AddProperty( Prop( EWidgetProperty_ShowFooter, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Layout", "The footer row of the model (totals) below the rows" ) );
    gridview.AddProperty( Prop( EWidgetProperty_ScrollBars, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Layout", "Thin indicators at the right and bottom edge that show where the rows and columns shown are in all of them" ) );
    gridview.AddProperty( Prop( EWidgetProperty_CellEditing, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Editing", "Cells of a model that are not read only can be edited in place (SelectionMode Cell): F2, Enter, a double click or typing opens an editor for the type of the column, a check box is toggled by a click or Space; Enter, Tab and Escape commit, move and cancel; the model validates and applies the value" ) );
    gridview.AddProperty( Prop( EWidgetProperty_CellClipboard, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Editing", "Ctrl+C, Ctrl+X and Ctrl+V copy, cut and paste the selected cells as tab separated text, Ctrl+D and Ctrl+R fill down and right (SelectionMode Cell); pasting goes through the validation of the model cell by cell" ) );
    gridview.AddProperty( Prop( EWidgetProperty_ShowColumnChooser, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Columns", "A button at the top right of the grid that opens the column chooser: show, hide and reorder the columns out of all the columns the grid has, and reset them to the default; the choice is applied at once and kept by the preference store of the grid" ) );
    gridview.AddProperty( Prop( EWidgetProperty_ShowCsvExport, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Columns", "A button at the top right of the grid that saves the table as the user sees it (the shown columns in their order, the rows after filter and sort) as a CSV file, at a place chosen in the file save dialog" ) );
    gridview.AddProperty( Prop( EWidgetProperty_DefaultContextMenu, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "The standard context menu of a table: copy a cell, rows or all of it, and export it as a CSV file (a right click, the menu key, Shift+F10 for a grid without a context menu provider; Ctrl+C copies the selected rows in SelectionMode Row). Off: the grid offers none of it" ) );
    gridview.AddProperty( EnumProp( EWidgetProperty_FitMode, "Proportional", "Proportional,Fill,Content", DEFAULTFLAGS, "Layout", "How the widths of the columns are chosen: Proportional (FitColumns and HorizontalScroll decide); Fill (every column at least its nominal or content width, the room left to the growing columns up to their maximum, shrinking by priority to the minimum and scrolling sideways beyond); Content (as Fill, the room left stays free)" ) );
    gridview.AddProperty( PD( EWidgetProperty_StatusColours, PD::VALUETYPE_STRINGLIST, "", DEFAULTFLAGS, "Look", "The colours of the statuses of cells, one \"name=r,g,b,a\" per entry (muted, attention, negative, positive, estimate, unknown, link); a status without an entry has its default colour" ) );
    gridview.AddProperty( EnumProp( EWidgetProperty_EmphasisStyle, "Row", "Row,Bar", DEFAULTFLAGS, "Rows", "How a row that stands out is drawn: Row (a tint over the row, a bar at its left and its text in EmphasisColour) or Bar (only the bar; the cells keep their own colours)" ) );
    gridview.AddProperty( Prop( EWidgetProperty_SelectionOutline, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Rows", "The selected rows get an outline in the text colour besides the selection colour, so the selection stays visible on rows that stand out or have coloured cells" ) );
    gridview.AddProperty( Prop( EWidgetProperty_ZebraColour, PD::VALUETYPE_COLOUR, "", DEFAULTFLAGS, "Look", "Background of every second row; empty for none" ) );
    gridview.AddProperty( EnumProp( EWidgetProperty_GridLines, "None", "None,Horizontal,Vertical,Both", DEFAULTFLAGS, "Look", "The lines between the rows and the columns" ) );
    gridview.AddProperty( Prop( EWidgetProperty_GridColour, PD::VALUETYPE_COLOUR, "70,70,76,255", DEFAULTFLAGS, "Look", "The colour of the grid lines" ) );
    AddTextProperties( gridview, "255,255,255,255" );
    gridview.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus" ) );
    AddRowProperties( gridview );
    registry.RegisterType( gridview );

    // the default series colours: the palette for dark surfaces, as the text of the property
    CString seriesColours;
    const CChartPalette::TColourVector& palette = CChartPalette::GetDarkPalette();
    for ( UInt32 i=0; i<(UInt32)palette.size(); ++i )
    {
        if ( i > 0 )
            seriesColours += '\n';
        seriesColours += palette[ i ].ToString();
    }

    CWidgetTypeInfo chart = Type( "ChartView", "DrawSurface", "Media", &CChartView::Create, "A chart of series over time or a number: lines, areas, (stacked) bars and candles with axes, a legend and a crosshair" );
    chart.AddProperty( Prop( EWidgetProperty_Title, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Chart", "A line above the plot" ) );
    AddTextProperties( chart, "240,239,236,255" );
    chart.AddProperty( Prop( EWidgetProperty_AxisTextColour, PD::VALUETYPE_COLOUR, "137,135,129,255", DEFAULTFLAGS, "Look", "The colour of the tick labels" ) );
    chart.AddProperty( Prop( EWidgetProperty_BackgroundColour, PD::VALUETYPE_COLOUR, "26,26,25,255", DEFAULTFLAGS, "Look", "The chart surface" ) );
    chart.AddProperty( Prop( EWidgetProperty_AxisColour, PD::VALUETYPE_COLOUR, "56,56,53,255", DEFAULTFLAGS, "Look", "The baseline and axis lines, the border of the tooltip" ) );
    chart.AddProperty( Prop( EWidgetProperty_GridColour, PD::VALUETYPE_COLOUR, "44,44,42,255", DEFAULTFLAGS, "Look", "The grid lines at the value ticks" ) );
    chart.AddProperty( Prop( EWidgetProperty_CrosshairColour, PD::VALUETYPE_COLOUR, "137,135,129,255", DEFAULTFLAGS, "Look", "The vertical line of the crosshair" ) );
    chart.AddProperty( Prop( EWidgetProperty_TooltipColour, PD::VALUETYPE_COLOUR, "38,38,36,245", DEFAULTFLAGS, "Look", "The box of the tooltip" ) );
    chart.AddProperty( PD( EWidgetProperty_SeriesColours, PD::VALUETYPE_STRINGLIST, seriesColours, DEFAULTFLAGS, "Look", "The colours of the series in their order, one \"r,g,b,a\" per entry; a series with a colour of its own keeps it" ) );
    chart.AddProperty( Prop( EWidgetProperty_CrosshairVisible, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Chart", "The pointer moves a crosshair with a tooltip over the plot" ) );
    chart.AddProperty( Prop( EWidgetProperty_RangeSelectable, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Chart", "A drag with the left button over the plot chooses a range of x (RangeSelectedEvent); a click still activates a marker" ) );
    chart.AddProperty( Prop( EWidgetProperty_CrosshairTags, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Chart", "The crosshair is dashed, with a line across the plot at the value of the first series, a tag with its x on the x axis and one with its value on the value axis" ) );
    chart.AddProperty( Prop( EWidgetProperty_CrosshairTooltip, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Chart", "The crosshair has a tooltip with the values of the series at its x" ) );
    chart.AddProperty( Prop( EWidgetProperty_XPanZoom, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Chart", "The wheel zooms the x view around the pointer, a drag over the plot pans it (unless RangeSelectable is set), and Left, Right, +, -, Home and End pan and zoom it while the chart has the keyboard focus (the markers then take Ctrl with the arrow keys, Home and End)" ) );
    chart.AddProperty( EnumProp( EWidgetProperty_ValueAxisSide, "Left", "Left,Right", DEFAULTFLAGS, "Chart", "The side of the plot with the value labels and the tags of the value axis" ) );
    chart.AddProperty( Prop( EWidgetProperty_RiseColour, PD::VALUETYPE_COLOUR, "38,166,154,255", DEFAULTFLAGS, "Look", "Candles that rise, in a series without a rise colour of its own" ) );
    chart.AddProperty( Prop( EWidgetProperty_FallColour, PD::VALUETYPE_COLOUR, "239,83,80,255", DEFAULTFLAGS, "Look", "Candles that fall, in a series without a fall colour of its own" ) );
    chart.AddProperty( Prop( EWidgetProperty_LegendVisible, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Chart", "The legend, shown when two or more series are visible" ) );
    chart.AddProperty( EnumProp( EWidgetProperty_LegendPosition, "Top", "Top,Bottom", DEFAULTFLAGS, "Chart", "Where the legend is" ) );
    chart.AddProperty( EnumProp( EWidgetProperty_XAxisType, "Time", "Time,Numeric,Date", DEFAULTFLAGS, "Chart", "Time: x values are milliseconds since the Unix epoch in UTC; Numeric: plain integers; Date: as Time, with no ticks finer than a day" ) );
    chart.AddProperty( Prop( EWidgetProperty_EmptyText, PD::VALUETYPE_STRING, "No data", DEFAULTFLAGS, "Chart", "Shown in the middle of the plot when no visible series has a point, instead of axes and ticks; empty for nothing" ) );
    chart.AddProperty( Prop( EWidgetProperty_LogScale, PD::VALUETYPE_BOOL, "false", DEFAULTFLAGS, "Chart", "A logarithmic value axis (values at or below 0 are not drawn)" ) );
    chart.AddProperty( Prop( EWidgetProperty_IncludeZero, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Chart", "The automatic value range includes 0" ) );
    chart.AddProperty( Prop( EWidgetProperty_ValuePrefix, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Chart", "Text before value labels, for example $" ) );
    chart.AddProperty( Prop( EWidgetProperty_ValueSuffix, PD::VALUETYPE_STRING, "", DEFAULTFLAGS, "Chart", "Text after value labels, for example %" ) );
    chart.AddProperty( Prop( EWidgetProperty_Decimals, PD::VALUETYPE_INT, "-1", DEFAULTFLAGS, "Chart", "Digits after the point of the value labels; -1 picks them from the tick step (the tooltip then shows 2)" ) );
    chart.AddProperty( Prop( EWidgetProperty_EmphasisColour, PD::VALUETYPE_COLOUR, "232,170,50,255", DEFAULTFLAGS, "Look", "The markers without a colour of their own or of their style class" ) );
    chart.AddProperty( Prop( EWidgetProperty_SelectionColour, PD::VALUETYPE_COLOUR, "240,239,236,255", DEFAULTFLAGS, "Look", "The ring around the selected marker and the frame of the plot while the chart has the keyboard focus" ) );
    registry.RegisterType( chart );

    CWidgetTypeInfo breadcrumbs = Type( CBreadcrumbBar::GetRegisteredTypeName(), "DrawSurface", "Menus", &CBreadcrumbBar::Create, "A path of clickable items (a breadcrumb trail); leading items collapse into a menu when it is narrow" );
    AddTextProperties( breadcrumbs, "240,239,236,255" );
    breadcrumbs.AddProperty( Prop( EWidgetProperty_SelectionColour, PD::VALUETYPE_COLOUR, "120,170,255,255", DEFAULTFLAGS, "Look", "The colour of the items that can be clicked" ) );
    breadcrumbs.AddProperty( Prop( EWidgetProperty_HoverColour, PD::VALUETYPE_COLOUR, "255,255,255,30", DEFAULTFLAGS, "Look", "Behind the item under the pointer" ) );
    breadcrumbs.AddProperty( Prop( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", DEFAULTFLAGS, "Input", "Whether the widget can get the keyboard focus" ) );
    breadcrumbs.AddProperty( Prop( EWidgetProperty_HoverIndex, PD::VALUETYPE_INT, "-1", RUNTIMEFLAGS, "State", "The item under the pointer" ) );
    registry.RegisterType( breadcrumbs );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
