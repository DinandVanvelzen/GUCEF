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

#include <string.h>

#include "gucefGUI_EWidgetProperty.h"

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

/** The names in the order of the enumeration, which is the order of strcmp(): the lookup by name is a binary search */
const char* const g_propertyNames[ EWidgetProperty_Count ] =
{
    "",
    "ActionsText",
    "ActiveDotColour",
    "ActiveSlide",
    "ActiveTab",
    "ActiveTabColour",
    "ActiveTabSkin",
    "AdvanceInterval",
    "AnchorRow",
    "Angle",
    "AngularTakeover",
    "Announcements",
    "ArrowColour",
    "ArrowWidth",
    "AutoFit",
    "AutoHeight",
    "AutoPlay",
    "AxisColour",
    "AxisTextColour",
    "BackSound",
    "BackText",
    "BackgroundColour",
    "BackgroundImage",
    "BarColour",
    "BarImage",
    "BarSkin",
    "Bindings",
    "BoldFont",
    "BorderColour",
    "BorderWidth",
    "BottomPadding",
    "ButtonSkin",
    "Caption",
    "CaretVisible",
    "CellClipboard",
    "CellEditing",
    "CheckSkin",
    "Checked",
    "CheckedImage",
    "ClickSound",
    "Clip",
    "CloseItem",
    "CloseItemDirection",
    "CloseSound",
    "CloseText",
    "Collapsed",
    "Collapsible",
    "ColumnAlignments",
    "ColumnOrder",
    "ColumnWidths",
    "Columns",
    "ConfirmKeysText",
    "ConsequentialConfirm",
    "ConsequentialDirectPaths",
    "ConsequentialPointerConfirm",
    "CornerRadii",
    "CrosshairColour",
    "CrosshairTags",
    "CrosshairTooltip",
    "CrosshairVisible",
    "CycleText",
    "Decimals",
    "DefaultContextMenu",
    "DefaultSplitRatio",
    "Direction",
    "DisabledImage",
    "DisabledItems",
    "DisabledText",
    "DisabledTextColour",
    "Dock",
    "DotColour",
    "DotsHeight",
    "DoubleActivation",
    "DoubleClickText",
    "DpiCurve",
    "DragThreshold",
    "DropDownRows",
    "EmphasisColour",
    "EmphasisStyle",
    "EmphasizedRows",
    "EmptyText",
    "Enabled",
    "EnabledBy",
    "Expanded",
    "ExpandedItems",
    "FallColour",
    "FillAmount",
    "FillClockwise",
    "FillMethod",
    "FillOrigin",
    "FirstMinSize",
    "FitColumns",
    "FitMode",
    "FlickGestures",
    "FocusColour",
    "FocusImage",
    "FocusSound",
    "FocusSoundSources",
    "Focusable",
    "FocusedLink",
    "FoldButtonHoverColour",
    "FoldButtonHovered",
    "FoldButtonPressed",
    "FoldButtonPressedColour",
    "Font",
    "FontSize",
    "FrameColour",
    "FrozenColumns",
    "FrozenRows",
    "GamepadSelect",
    "GridColour",
    "GridLines",
    "HAlign",
    "HTextAlign",
    "HandleColour",
    "HandleSize",
    "Haptics",
    "HeaderColour",
    "HeadingFont",
    "HeightOverride",
    "HelpTopic",
    "HiddenColumns",
    "HintColour",
    "HoldCancelSound",
    "HoldCompleteSound",
    "HoldSeconds",
    "HoldSkin",
    "HoldSound",
    "HoldText",
    "HoldToConfirmText",
    "HorizontalScroll",
    "HoverColour",
    "HoverImage",
    "HoverIndex",
    "HubClick",
    "HubDiameter",
    "HubFont",
    "HubHintSize",
    "HubLabelFont",
    "HubLabelSize",
    "HubSkin",
    "HubSubjectSize",
    "IconDrawing",
    "Image",
    "ImageInsets",
    "IncludeZero",
    "Indent",
    "InputTransparent",
    "ItemBadges",
    "ItemColour",
    "ItemColours",
    "ItemSize",
    "ItemSkin",
    "Items",
    "KeyHints",
    "LabelColour",
    "LabelFont",
    "LabelMaxWidth",
    "LabelSize",
    "LabelSkin",
    "LegendPosition",
    "LegendVisible",
    "LetterSpacing",
    "LinkColour",
    "LintIgnore",
    "ListPanelSkin",
    "ListRowSkin",
    "ListSheetSkin",
    "LogScale",
    "Loop",
    "Markup",
    "Match",
    "Max",
    "MaxColumnWidth",
    "MaxLength",
    "MaxSize",
    "MenuRevision",
    "MenuScale",
    "Min",
    "MinMaxButtons",
    "MinSize",
    "MinimumTextScale",
    "Movable",
    "MovableColumns",
    "MultiSelect",
    "NavDown",
    "NavLeft",
    "NavRight",
    "NavUp",
    "NeutralSkin",
    "NormalImage",
    "Opacity",
    "OpenMenu",
    "OpenSound",
    "Orientation",
    "OutsideClick",
    "Padding",
    "PageSize",
    "PanelColour",
    "PauseOnHover",
    "Paused",
    "Peek",
    "Placement",
    "PlayMode",
    "Playing",
    "Position",
    "PositionInMs",
    "PressAgainText",
    "PressTwiceText",
    "PrimaryText",
    "PushedImage",
    "RadialStyle",
    "RangeSelectable",
    "ReadOnly",
    "ReducedMotion",
    "ReferenceSize",
    "RefuseSound",
    "RenderPivot",
    "RenderTransform",
    "ResizableColumns",
    "Revision",
    "RimColour",
    "RingRadius",
    "RiseColour",
    "RowHeaderWidth",
    "RowHeight",
    "RowSkin",
    "Rows",
    "RunSound",
    "ScaleFactor",
    "ScaleMode",
    "ScrollBarWidth",
    "ScrollBars",
    "ScrollPosition",
    "ScrollPositionX",
    "ScrollStep",
    "SecondMinSize",
    "SelectAllOnFocus",
    "SelectText",
    "Selected",
    "SelectedColumn",
    "SelectedIndex",
    "SelectedIndices",
    "SelectedItem",
    "SelectedRanges",
    "SelectedRow",
    "SelectedRows",
    "SelectionColour",
    "SelectionMode",
    "SelectionOutline",
    "SeriesColours",
    "ShowArrows",
    "ShowColumnChooser",
    "ShowCsvExport",
    "ShowDots",
    "ShowFooter",
    "ShowRowHeader",
    "ShowTether",
    "Size",
    "SizeClass",
    "Skin",
    "SkipOnInput",
    "SlideGap",
    "SlotFill",
    "SlotHAlign",
    "SlotPadding",
    "SlotVAlign",
    "Smooth",
    "SortAscending",
    "SortColumn",
    "Sortable",
    "Source",
    "Spacing",
    "Speed",
    "SpinButtonVisibility",
    "SpinButtons",
    "SplitRatio",
    "StatusColours",
    "Step",
    "Stretch",
    "StretchDirection",
    "StretchScale",
    "StyleClass",
    "SubRect",
    "TabBadges",
    "TabColour",
    "TabHeight",
    "TabIndex",
    "TabSizing",
    "TabSkin",
    "Tabs",
    "TetherSkin",
    "Text",
    "TextColour",
    "TextOutlineColour",
    "TextOutlineWidth",
    "TextOverflow",
    "TextShadowColour",
    "TextShadowOffset",
    "TextStyle",
    "ThumbColour",
    "ThumbHoverColour",
    "ThumbHovered",
    "ThumbImage",
    "ThumbPressedColour",
    "ThumbSize",
    "ThumbSkin",
    "Tint",
    "Title",
    "TitleBarColour",
    "TitleBarSkin",
    "TitleColour",
    "TitleHeight",
    "TitleVisible",
    "Tooltip",
    "TooltipColour",
    "TrackColour",
    "TrackEdgeColour",
    "TrackImage",
    "TrackSkin",
    "Transition",
    "TransitionDuration",
    "VAlign",
    "VTextAlign",
    "Value",
    "ValueAxisSide",
    "ValuePrefix",
    "ValueSuffix",
    "Visible",
    "Volume",
    "WarningColour",
    "WedgeInner",
    "WedgeOuter",
    "WedgeSkin",
    "WidthOverride",
    "WordWrap",
    "XAxisType",
    "XPanZoom",
    "ZebraColour"
};

/** The names as strings, made once; the enumeration order */
struct SPropertyStrings
{
    CString names[ EWidgetProperty_Count ];

    SPropertyStrings( void )
    {
        for ( UInt32 i=0; i<(UInt32)EWidgetProperty_Count; ++i )
            names[ i ] = g_propertyNames[ i ];
    }
};

/** Binary search over the sorted names, 1 .. Count-1 */
EWidgetProperty
FindPropertyByName( const char* name )
{
    if ( GUCEF_NULL == name || '\0' == name[ 0 ] )
        return EWidgetProperty_Unknown;

    Int32 low = 1;
    Int32 high = (Int32) EWidgetProperty_Count - 1;
    while ( low <= high )
    {
        Int32 middle = ( low + high ) / 2;
        const char* candidate = g_propertyNames[ middle ];

        // the first byte decides almost always, without a call
        Int32 order = (Int32)(unsigned char) name[ 0 ] - (Int32)(unsigned char) candidate[ 0 ];
        if ( 0 == order )
            order = strcmp( name, candidate );
        if ( 0 == order )
            return (EWidgetProperty) middle;
        if ( order < 0 )
            high = middle - 1;
        else
            low = middle + 1;
    }
    return EWidgetProperty_Unknown;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString&
WidgetPropertyToString( EWidgetProperty property )
{GUCEF_TRACE;

    // made on first use, which is the first widget made or the first layout read; the order of the static initializers of the modules never matters
    static const SPropertyStrings strings;
    if ( (UInt32) property >= (UInt32) EWidgetProperty_Count )
        return CString::Empty;
    return strings.names[ property ];
}

/*-------------------------------------------------------------------------*/

EWidgetProperty
StringToWidgetProperty( const CString& name )
{GUCEF_TRACE;

    return FindPropertyByName( name.C_String() );
}

/*-------------------------------------------------------------------------*/

EWidgetProperty
StringToWidgetProperty( const char* name )
{GUCEF_TRACE;

    return FindPropertyByName( name );
}

/*-------------------------------------------------------------------------*/

bool
IsStandardWidgetProperty( EWidgetProperty property )
{GUCEF_TRACE;

    return (UInt32) property > (UInt32) EWidgetProperty_Unknown && (UInt32) property < (UInt32) EWidgetProperty_Count;
}

/*-------------------------------------------------------------------------*/

bool
IsWidgetStateProperty( EWidgetProperty property )
{GUCEF_TRACE;

    return EWidgetProperty_Visible == property || EWidgetProperty_Enabled == property || EWidgetProperty_Checked == property;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
