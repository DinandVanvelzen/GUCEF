/*
 *  assetpluginUNITY: the layout groups of the UI as boxes with slots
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUILAYOUTMAPPER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUILAYOUTMAPPER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYRECTTRANSFORM_H
#include "assetpluginUNITY_CUnityRectTransform.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYRECTTRANSFORM_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYRECTTRANSFORM_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#include "assetpluginUNITY_CUnityUiComponent.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINODEINFO_H
#include "assetpluginUNITY_CUnityUiNodeInfo.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINODEINFO_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINODEINFO_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILDCONTEXT_H
#include "assetpluginUNITY_CUnityUiBuildContext.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILDCONTEXT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILDCONTEXT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The place a child of a layout group has in the box of the layout: what Unity's layout group decided for it, as the slot properties of
 *  the layout (SlotFill, SlotPadding, SlotHAlign, SlotVAlign) and the size the child has itself.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiSlot
{
    public:

    CORE::CString size;         /**< the Size of the child, empty for the natural size (a text takes the size of its text) */
    Float32 fill;               /**< SlotFill: 0 for none */
    CORE::CString padding;      /**< SlotPadding, empty for none */
    CORE::CString hAlign;       /**< SlotHAlign, empty for the placement of the position */
    CORE::CString vAlign;       /**< SlotVAlign */
    bool ignored;               /**< the LayoutElement ignores the layout: the child keeps its own rectangle */
    CORE::CString::StringMap facts; /**< what the slot cannot say, kept with the widget as facts */

    CUnityUiSlot( void );
};

/**
 *  The layout groups of the UI (HorizontalLayoutGroup, VerticalLayoutGroup, GridLayoutGroup) and the components that size a node by its
 *  content (ContentSizeFitter, LayoutElement) as HBox, VBox and Grid widgets with slots. What Unity's layout does that the boxes of
 *  the layout do not (the preferred size of a filling child adds to its share of the room, a smallest size of a LayoutElement, a
 *  grid whose cells do not fill its width, the start corner of a grid) is reported.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiLayoutMapper
{
    public:

    /** The widget type of a layout group: "HBox", "VBox" or "Grid" */
    static const char* GetBoxTypeName( EUnityUiKind kind );

    /** The padding of the group as left, top, right and bottom */
    static void GetPadding( const CUnityUiComponent& group, Int32 padding[ 4 ] );

    /** Whether the four sides of the padding are the same; 'padding' is that number */
    static bool IsUniformPadding( const CUnityUiComponent& group, Int32& padding );

    /** Whether the group is padded on any side */
    static bool HasPadding( const CUnityUiComponent& group );

    /**
     *  The children of the node that the group places (the active ones the layout does not ignore) and those it ignores, which keep their own
     *  rectangle. A disabled group places nothing.
     */
    static void GetChildren( CUnityUiBuildContext& context, UInt32 node, GUCEF::vector< UInt32 >& placed, GUCEF::vector< UInt32 >& ignored );

    /**
     *  Sets Spacing, Columns and, when 'padded' is true, the uniform Padding of the box widget of the group; 'placed' are the children
     *  the group places and 'rect' is the rectangle of the node, which tells the width a grid has. Reports what the box does not do
     *  as Unity's group does (the share of the room of the children that fill, the cells of a grid).
     */
    static void ApplyGroup( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& group, CORE::CDataNode& widget, bool padded, const GUCEF::vector< UInt32 >& placed, const CUnityRectTransform& rect );

    /** What the group decided for a child; reports what the slot cannot say */
    static void GetSlot( CUnityUiBuildContext& context, UInt32 groupNode, const CUnityUiComponent& group, UInt32 childNode, CUnityUiSlot& slot );

    /** Sets the slot properties on the widget of the child */
    static void ApplySlot( CUnityUiBuildContext& context, CORE::CDataNode& widget, const CUnityUiSlot& slot );

    /** The place of the children along the main axis of the group when none of them fills: 0 at the start, 1 in the middle, 2 at the end */
    static Int32 GetMainAlignment( const CUnityUiComponent& group );

    /** Whether any child of the group fills the room along its main axis (a weight, a forced expansion) */
    static bool HasFillingChild( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& group, const GUCEF::vector< UInt32 >& placed );

    /** Whether the ContentSizeFitter of the node makes its height follow its content */
    static bool HasHeightFit( const CUnityUiNodeInfo& info );

    /** Whether the ContentSizeFitter of the node makes its width follow its content */
    static bool HasWidthFit( const CUnityUiNodeInfo& info );

    /** Whether the children of the group are placed in the reverse order */
    static bool IsReversed( const CUnityUiComponent& group );

    private:

    CUnityUiLayoutMapper( void );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUILAYOUTMAPPER_H ? */
