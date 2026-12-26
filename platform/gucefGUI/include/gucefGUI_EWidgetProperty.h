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

#ifndef GUCEF_GUI_EWIDGETPROPERTY_H
#define GUCEF_GUI_EWIDGETPROPERTY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_ETYPES_H
#include "gucefGUI_ETypes.h"
#define GUCEF_GUI_ETYPES_H
#endif /* GUCEF_GUI_ETYPES_H ? */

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The standard properties of the widgets gucefGUI comes with: every property the stock widget types
 *  describe (CWidgetTypeRegistry) and the painters, the layout and the input read. A widget keeps the
 *  values of these in a table indexed by the id, the theme and the type descriptors are indexed the same
 *  way, so reading a property never compares text. The name of a property (the layout files, the
 *  theme, the editor property grid, the drivers) stays text: WidgetPropertyToString() and
 *  StringToWidgetProperty() convert, once, where text comes in or goes out.
 *
 *  A property that is not in this list (a hint for one backend, a property a newer layout carries, a
 *  property of a widget type an application registers) has the id EWidgetProperty_Unknown and is
 *  reached by name: the string overloads of CWidget keep working for every property and take the
 *  shortcut by themselves when the name is a standard one.
 *
 *  The ids are in the alphabetical order of the names (a byte by byte comparison, so upper case before
 *  lower case), and so are the changes a driver gets in a frame. The ids are not stored anywhere: they
 *  change when a property is added, text is what files hold.
 */
enum EWidgetProperty
{
    EWidgetProperty_Unknown = 0,
    EWidgetProperty_ActionsText,
    EWidgetProperty_ActiveDotColour,
    EWidgetProperty_ActiveSlide,
    EWidgetProperty_ActiveTab,
    EWidgetProperty_ActiveTabColour,
    EWidgetProperty_ActiveTabSkin,
    EWidgetProperty_AdvanceInterval,
    EWidgetProperty_AnchorRow,
    EWidgetProperty_Angle,
    EWidgetProperty_AngularTakeover,
    EWidgetProperty_Announcements,
    EWidgetProperty_ArrowColour,
    EWidgetProperty_ArrowWidth,
    EWidgetProperty_AutoFit,
    EWidgetProperty_AutoHeight,
    EWidgetProperty_AutoPlay,
    EWidgetProperty_AxisColour,
    EWidgetProperty_AxisTextColour,
    EWidgetProperty_BackSound,
    EWidgetProperty_BackText,
    EWidgetProperty_BackgroundColour,
    EWidgetProperty_BackgroundImage,
    EWidgetProperty_BarColour,
    EWidgetProperty_BarImage,
    EWidgetProperty_BarSkin,
    EWidgetProperty_Bindings,
    EWidgetProperty_BoldFont,
    EWidgetProperty_BorderColour,
    EWidgetProperty_BorderWidth,
    EWidgetProperty_BottomPadding,
    EWidgetProperty_ButtonSkin,
    EWidgetProperty_Caption,
    EWidgetProperty_CaretVisible,
    EWidgetProperty_CellClipboard,
    EWidgetProperty_CellEditing,
    EWidgetProperty_CheckSkin,
    EWidgetProperty_Checked,
    EWidgetProperty_CheckedImage,
    EWidgetProperty_ClickSound,
    EWidgetProperty_Clip,
    EWidgetProperty_CloseItem,
    EWidgetProperty_CloseItemDirection,
    EWidgetProperty_CloseSound,
    EWidgetProperty_CloseText,
    EWidgetProperty_Collapsed,
    EWidgetProperty_Collapsible,
    EWidgetProperty_ColumnAlignments,
    EWidgetProperty_ColumnOrder,
    EWidgetProperty_ColumnWidths,
    EWidgetProperty_Columns,
    EWidgetProperty_ConfirmKeysText,
    EWidgetProperty_ConsequentialConfirm,
    EWidgetProperty_ConsequentialDirectPaths,
    EWidgetProperty_ConsequentialPointerConfirm,
    EWidgetProperty_CornerRadii,
    EWidgetProperty_CrosshairColour,
    EWidgetProperty_CrosshairTags,
    EWidgetProperty_CrosshairTooltip,
    EWidgetProperty_CrosshairVisible,
    EWidgetProperty_CycleText,
    EWidgetProperty_Decimals,
    EWidgetProperty_DefaultContextMenu,
    EWidgetProperty_DefaultSplitRatio,
    EWidgetProperty_Direction,
    EWidgetProperty_DisabledImage,
    EWidgetProperty_DisabledItems,
    EWidgetProperty_DisabledText,
    EWidgetProperty_DisabledTextColour,
    EWidgetProperty_Dock,
    EWidgetProperty_DotColour,
    EWidgetProperty_DotsHeight,
    EWidgetProperty_DoubleActivation,
    EWidgetProperty_DoubleClickText,
    EWidgetProperty_DpiCurve,
    EWidgetProperty_DragThreshold,
    EWidgetProperty_DropDownRows,
    EWidgetProperty_EmphasisColour,
    EWidgetProperty_EmphasisStyle,
    EWidgetProperty_EmphasizedRows,
    EWidgetProperty_EmptyText,
    EWidgetProperty_Enabled,
    EWidgetProperty_EnabledBy,
    EWidgetProperty_Expanded,
    EWidgetProperty_ExpandedItems,
    EWidgetProperty_FallColour,
    EWidgetProperty_FillAmount,
    EWidgetProperty_FillClockwise,
    EWidgetProperty_FillMethod,
    EWidgetProperty_FillOrigin,
    EWidgetProperty_FirstMinSize,
    EWidgetProperty_FitColumns,
    EWidgetProperty_FitMode,
    EWidgetProperty_FlickGestures,
    EWidgetProperty_FocusColour,
    EWidgetProperty_FocusImage,
    EWidgetProperty_FocusSound,
    EWidgetProperty_FocusSoundSources,
    EWidgetProperty_Focusable,
    EWidgetProperty_FocusedLink,
    EWidgetProperty_FoldButtonHoverColour,
    EWidgetProperty_FoldButtonHovered,
    EWidgetProperty_FoldButtonPressed,
    EWidgetProperty_FoldButtonPressedColour,
    EWidgetProperty_Font,
    EWidgetProperty_FontSize,
    EWidgetProperty_FrameColour,
    EWidgetProperty_FrozenColumns,
    EWidgetProperty_FrozenRows,
    EWidgetProperty_GamepadSelect,
    EWidgetProperty_GridColour,
    EWidgetProperty_GridLines,
    EWidgetProperty_HAlign,
    EWidgetProperty_HTextAlign,
    EWidgetProperty_HandleColour,
    EWidgetProperty_HandleSize,
    EWidgetProperty_Haptics,
    EWidgetProperty_HeaderColour,
    EWidgetProperty_HeadingFont,
    EWidgetProperty_HeightOverride,
    EWidgetProperty_HelpTopic,
    EWidgetProperty_HiddenColumns,
    EWidgetProperty_HintColour,
    EWidgetProperty_HoldCancelSound,
    EWidgetProperty_HoldCompleteSound,
    EWidgetProperty_HoldSeconds,
    EWidgetProperty_HoldSkin,
    EWidgetProperty_HoldSound,
    EWidgetProperty_HoldText,
    EWidgetProperty_HoldToConfirmText,
    EWidgetProperty_HorizontalScroll,
    EWidgetProperty_HoverColour,
    EWidgetProperty_HoverImage,
    EWidgetProperty_HoverIndex,
    EWidgetProperty_HubClick,
    EWidgetProperty_HubDiameter,
    EWidgetProperty_HubFont,
    EWidgetProperty_HubHintSize,
    EWidgetProperty_HubLabelFont,
    EWidgetProperty_HubLabelSize,
    EWidgetProperty_HubSkin,
    EWidgetProperty_HubSubjectSize,
    EWidgetProperty_IconDrawing,
    EWidgetProperty_Image,
    EWidgetProperty_ImageInsets,
    EWidgetProperty_IncludeZero,
    EWidgetProperty_Indent,
    EWidgetProperty_InputTransparent,
    EWidgetProperty_ItemBadges,
    EWidgetProperty_ItemColour,
    EWidgetProperty_ItemColours,
    EWidgetProperty_ItemSize,
    EWidgetProperty_ItemSkin,
    EWidgetProperty_Items,
    EWidgetProperty_KeyHints,
    EWidgetProperty_LabelColour,
    EWidgetProperty_LabelFont,
    EWidgetProperty_LabelMaxWidth,
    EWidgetProperty_LabelSize,
    EWidgetProperty_LabelSkin,
    EWidgetProperty_LegendPosition,
    EWidgetProperty_LegendVisible,
    EWidgetProperty_LetterSpacing,
    EWidgetProperty_LinkColour,
    EWidgetProperty_LintIgnore,
    EWidgetProperty_ListPanelSkin,
    EWidgetProperty_ListRowSkin,
    EWidgetProperty_ListSheetSkin,
    EWidgetProperty_LogScale,
    EWidgetProperty_Loop,
    EWidgetProperty_Markup,
    EWidgetProperty_Match,
    EWidgetProperty_Max,
    EWidgetProperty_MaxColumnWidth,
    EWidgetProperty_MaxLength,
    EWidgetProperty_MaxSize,
    EWidgetProperty_MenuRevision,
    EWidgetProperty_MenuScale,
    EWidgetProperty_Min,
    EWidgetProperty_MinMaxButtons,
    EWidgetProperty_MinSize,
    EWidgetProperty_MinimumTextScale,
    EWidgetProperty_Movable,
    EWidgetProperty_MovableColumns,
    EWidgetProperty_MultiSelect,
    EWidgetProperty_NavDown,
    EWidgetProperty_NavLeft,
    EWidgetProperty_NavRight,
    EWidgetProperty_NavUp,
    EWidgetProperty_NeutralSkin,
    EWidgetProperty_NormalImage,
    EWidgetProperty_Opacity,
    EWidgetProperty_OpenMenu,
    EWidgetProperty_OpenSound,
    EWidgetProperty_Orientation,
    EWidgetProperty_OutsideClick,
    EWidgetProperty_Padding,
    EWidgetProperty_PageSize,
    EWidgetProperty_PanelColour,
    EWidgetProperty_PauseOnHover,
    EWidgetProperty_Paused,
    EWidgetProperty_Peek,
    EWidgetProperty_Placement,
    EWidgetProperty_PlayMode,
    EWidgetProperty_Playing,
    EWidgetProperty_Position,
    EWidgetProperty_PositionInMs,
    EWidgetProperty_PressAgainText,
    EWidgetProperty_PressTwiceText,
    EWidgetProperty_PrimaryText,
    EWidgetProperty_PushedImage,
    EWidgetProperty_RadialStyle,
    EWidgetProperty_RangeSelectable,
    EWidgetProperty_ReadOnly,
    EWidgetProperty_ReducedMotion,
    EWidgetProperty_ReferenceSize,
    EWidgetProperty_RefuseSound,
    EWidgetProperty_RenderPivot,
    EWidgetProperty_RenderTransform,
    EWidgetProperty_ResizableColumns,
    EWidgetProperty_Revision,
    EWidgetProperty_RimColour,
    EWidgetProperty_RingRadius,
    EWidgetProperty_RiseColour,
    EWidgetProperty_RowHeaderWidth,
    EWidgetProperty_RowHeight,
    EWidgetProperty_RowSkin,
    EWidgetProperty_Rows,
    EWidgetProperty_RunSound,
    EWidgetProperty_ScaleFactor,
    EWidgetProperty_ScaleMode,
    EWidgetProperty_ScrollBarWidth,
    EWidgetProperty_ScrollBars,
    EWidgetProperty_ScrollPosition,
    EWidgetProperty_ScrollPositionX,
    EWidgetProperty_ScrollStep,
    EWidgetProperty_SecondMinSize,
    EWidgetProperty_SelectAllOnFocus,
    EWidgetProperty_SelectText,
    EWidgetProperty_Selected,
    EWidgetProperty_SelectedColumn,
    EWidgetProperty_SelectedIndex,
    EWidgetProperty_SelectedIndices,
    EWidgetProperty_SelectedItem,
    EWidgetProperty_SelectedRanges,
    EWidgetProperty_SelectedRow,
    EWidgetProperty_SelectedRows,
    EWidgetProperty_SelectionColour,
    EWidgetProperty_SelectionMode,
    EWidgetProperty_SelectionOutline,
    EWidgetProperty_SeriesColours,
    EWidgetProperty_ShowArrows,
    EWidgetProperty_ShowColumnChooser,
    EWidgetProperty_ShowCsvExport,
    EWidgetProperty_ShowDots,
    EWidgetProperty_ShowFooter,
    EWidgetProperty_ShowRowHeader,
    EWidgetProperty_ShowTether,
    EWidgetProperty_Size,
    EWidgetProperty_SizeClass,
    EWidgetProperty_Skin,
    EWidgetProperty_SkipOnInput,
    EWidgetProperty_SlideGap,
    EWidgetProperty_SlotFill,
    EWidgetProperty_SlotHAlign,
    EWidgetProperty_SlotPadding,
    EWidgetProperty_SlotVAlign,
    EWidgetProperty_Smooth,
    EWidgetProperty_SortAscending,
    EWidgetProperty_SortColumn,
    EWidgetProperty_Sortable,
    EWidgetProperty_Source,
    EWidgetProperty_Spacing,
    EWidgetProperty_Speed,
    EWidgetProperty_SpinButtonVisibility,
    EWidgetProperty_SpinButtons,
    EWidgetProperty_SplitRatio,
    EWidgetProperty_StatusColours,
    EWidgetProperty_Step,
    EWidgetProperty_Stretch,
    EWidgetProperty_StretchDirection,
    EWidgetProperty_StretchScale,
    EWidgetProperty_StyleClass,
    EWidgetProperty_SubRect,
    EWidgetProperty_TabBadges,
    EWidgetProperty_TabColour,
    EWidgetProperty_TabHeight,
    EWidgetProperty_TabIndex,
    EWidgetProperty_TabSizing,
    EWidgetProperty_TabSkin,
    EWidgetProperty_Tabs,
    EWidgetProperty_TetherSkin,
    EWidgetProperty_Text,
    EWidgetProperty_TextColour,
    EWidgetProperty_TextOutlineColour,
    EWidgetProperty_TextOutlineWidth,
    EWidgetProperty_TextOverflow,
    EWidgetProperty_TextShadowColour,
    EWidgetProperty_TextShadowOffset,
    EWidgetProperty_TextStyle,
    EWidgetProperty_ThumbColour,
    EWidgetProperty_ThumbHoverColour,
    EWidgetProperty_ThumbHovered,
    EWidgetProperty_ThumbImage,
    EWidgetProperty_ThumbPressedColour,
    EWidgetProperty_ThumbSize,
    EWidgetProperty_ThumbSkin,
    EWidgetProperty_Tint,
    EWidgetProperty_Title,
    EWidgetProperty_TitleBarColour,
    EWidgetProperty_TitleBarSkin,
    EWidgetProperty_TitleColour,
    EWidgetProperty_TitleHeight,
    EWidgetProperty_TitleVisible,
    EWidgetProperty_Tooltip,
    EWidgetProperty_TooltipColour,
    EWidgetProperty_TrackColour,
    EWidgetProperty_TrackEdgeColour,
    EWidgetProperty_TrackImage,
    EWidgetProperty_TrackSkin,
    EWidgetProperty_Transition,
    EWidgetProperty_TransitionDuration,
    EWidgetProperty_VAlign,
    EWidgetProperty_VTextAlign,
    EWidgetProperty_Value,
    EWidgetProperty_ValueAxisSide,
    EWidgetProperty_ValuePrefix,
    EWidgetProperty_ValueSuffix,
    EWidgetProperty_Visible,
    EWidgetProperty_Volume,
    EWidgetProperty_WarningColour,
    EWidgetProperty_WedgeInner,
    EWidgetProperty_WedgeOuter,
    EWidgetProperty_WedgeSkin,
    EWidgetProperty_WidthOverride,
    EWidgetProperty_WordWrap,
    EWidgetProperty_XAxisType,
    EWidgetProperty_XPanZoom,
    EWidgetProperty_ZebraColour,


    EWidgetProperty_Count               /**< the number of ids, not a property */
};
typedef enum EWidgetProperty TWidgetProperty;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The name of a standard property, as the layout files, the theme and the drivers know it.
 *  EWidgetProperty_Unknown and a value outside the enumeration give an empty string. The string lives as long as the module.
 */
GUCEF_GUI_PUBLIC_CPP const CString& WidgetPropertyToString( EWidgetProperty property );

/**
 *  The standard property with the name: the comparison is case sensitive, as the property names are everywhere.
 *  Names that are not standard give EWidgetProperty_Unknown; such a property is reached by its name.
 *  Does not allocate and does not compare more than a handful of names.
 */
GUCEF_GUI_PUBLIC_CPP EWidgetProperty StringToWidgetProperty( const CString& name );

GUCEF_GUI_PUBLIC_CPP EWidgetProperty StringToWidgetProperty( const char* name );

/** True for every id of the enumeration except EWidgetProperty_Unknown */
GUCEF_GUI_PUBLIC_CPP bool IsStandardWidgetProperty( EWidgetProperty property );

/**
 *  The state a theme selects on (Visible, Enabled, Checked): they are never taken from the theme
 */
GUCEF_GUI_PUBLIC_CPP bool IsWidgetStateProperty( EWidgetProperty property );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_EWIDGETPROPERTY_H ? */
